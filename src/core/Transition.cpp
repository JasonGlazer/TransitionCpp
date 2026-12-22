#include "Transition.h"
#include <cstdio>

static int versionNumber(std::string const &v) // "9.0.0" -> 900, "22.1.0" -> 2210
{
    int parts[3] = {0, 0, 0}, n = 0;
    for (char c : v) {
        if (c == '.') ++n;
        else if (n < 3) parts[n] = parts[n] * 10 + (c - '0');
    }
    return parts[0] * 100 + parts[1] * 10 + parts[2];
}

static std::string shortVersion(std::string const &v) { return v.size() > 2 && v.compare(v.size() - 2, 2, ".0") == 0 ? v.substr(0, v.size() - 2) : v; }

Transition::Transition(std::string oldVersion, std::string newVersion) : oldVersion_(std::move(oldVersion)), newVersion_(std::move(newVersion))
{
    shortVersion_ = shortVersion(newVersion_);
    title_ = "Conversion " + shortVersion(oldVersion_) + " => " + shortVersion_;
    version_ = versionNumber(newVersion_);
    oldSchema_ = &Schema::version(oldVersion_);
    newSchema_ = &Schema::version(newVersion_);
    variables_ = &OutputVariables::between(oldVersion_, newVersion_);

    on("VERSION", &Transition::versionObject);
    if (version_ <= 300) {
        on("REPORT VARIABLE", &Transition::outputVariable);
        for (const char *name : {"REPORT METER", "REPORT METERFILEONLY", "REPORT CUMULATIVE METER", "REPORT CUMULATIVE METERFILEONLY"}) on(name, &Transition::outputMeter);
        on("REPORT:TABLE:TIMEBINS", &Transition::outputTimeBins);
        on("REPORT:TABLE:MONTHLY", &Transition::outputMonthly);
    } else {
        on("OUTPUT:VARIABLE", &Transition::outputVariable);
        for (const char *name : {"OUTPUT:METER", "OUTPUT:METER:METERFILEONLY", "OUTPUT:METER:CUMULATIVE", "OUTPUT:METER:CUMULATIVE:METERFILEONLY"}) on(name, &Transition::outputMeter);
        on("OUTPUT:TABLE:TIMEBINS", &Transition::outputTimeBins);
        on("OUTPUT:TABLE:MONTHLY", &Transition::outputMonthly);
    }
    if (version_ >= 400) {
        on("ENERGYMANAGEMENTSYSTEM:SENSOR", &Transition::energyManagementSensor);
        on("METER:CUSTOM", &Transition::customMeter);
        on("METER:CUSTOMDECREMENT", &Transition::customDecrementMeter);
    }
    if (version_ >= 800) {
        on("EXTERNALINTERFACE:FUNCTIONALMOCKUPUNITIMPORT:FROM:VARIABLE", &Transition::externalInterfaceFromVariable);
        on("EXTERNALINTERFACE:FUNCTIONALMOCKUPUNITEXPORT:FROM:VARIABLE", &Transition::externalInterfaceFromVariable);
    }
    if (version_ >= 940) {
        on("DEMANDMANAGERASSIGNMENTLIST", &Transition::meterInField2);
        on("UTILITYCOST:TARIFF", &Transition::meterInField2);
        on("ELECTRICLOADCENTER:DISTRIBUTION", &Transition::electricLoadCenterDistribution);
    }
}

// ---- converting a file ----

bool Transition::convert(InputFiles &files, ConversionOptions const &options, Messages &messages)
{
    files_ = &files;
    options_ = options;
    messages_ = &messages;
    macroInput = files.macros;
    writer_.options.units = options.units;
    writer_.options.fieldNames = options.fieldNames;
    writer_.options.version = version_;
    writer_.options.program = title_;
    writer_.text.clear();
    writer_.text.reserve(files.idf.size() * 2 + 100000);
    for (auto &c : cautioned_) c.assign(variables_->size(), 0);
    byDefinition_.clear();
    for (auto const &r : rules_) {
        if (SchemaObject const *o = oldSchema_->find(r.first)) byDefinition_[o] = &r.second;
    }

    ReadOptions readOptions;
    readOptions.leaveBlank = options.leaveBlank;
    idf.read(files.idf, *oldSchema_, readOptions, messages);

    if (!rulesFolder.empty()) loadDataRules();
    preprocess();
    for (int i = 1; i <= idf.size(); ++i) {
        if (!idf[i].deleted) continue;
        if (version_ < 800) writeLine("! Deleting: " + idf[i].name + ":" + idf[i].alphas[1]);
        else writeLine("! Deleting: " + idf[i].name + "=\"" + idf[i].alphas[1] + "\".");
    }

    display("Processing IDF -- Processing idf objects . . .");
    bool hasVersion = idf.count("VERSION") > 0;
    std::vector<Text> const &comments = idf.comments();
    int lastComment = 0;
    for (num = 1; num <= idf.size(); ++num) {
        IdfObject const &object = idf[num];
        lastComment = object.commentEnd;
        if (object.deleted) continue;
        for (int i = object.commentStart + 1; i <= object.commentEnd; ++i) writeLine(comments[i - 1]);
        if (object.commentEnd > object.commentStart) writeLine("");
        if (!hasVersion && num == 1) {
            newObject.load(*newSchema_, "VERSION");
            out[1] = shortVersion_;
            if (version_ >= 940) warning("No version found in file, defaulting to " + shortVersion_);
            writer_.objectAsComments(version_ < 300 ? "VERSION" : "Version", 1, out, newObject);
        }
        convertObject();
        if (alreadyConverted_) return false;
    }
    display("Processing IDF -- Processing idf objects complete.");
    if (!rulesFolder.empty() && !messages.quiet) std::printf("%d objects by data, %d by code\n", rulesFromData, rulesFromCode);
    for (int i = lastComment + 1; i <= static_cast<int>(comments.size()); ++i) writeLine(comments[i - 1]);

    if (version_ >= 300 && idf.hasSection("Report Variable Dictionary")) {
        out[1] = Text::view(version_ == 300 ? "VariableDictionary" : "Regular");
        const char *name = version_ == 300 ? "Output:Reports" : "Output:VariableDictionary";
        write(name, 1, out, definition(name));
    }
    afterLastObject();

    if (version_ >= 700 || outputNamesChanged_) {
        if (files.rvi) {
            audit(" Processing rvi -- " + files.path + ".rvi");
            files.rvi = convertVariableList(*files.rvi);
        }
        if (files.mvi) {
            audit(" Processing mvi -- " + files.path + ".mvi");
            files.mvi = convertVariableList(*files.mvi);
        }
    }
    files.idf.swap(writer_.text);
    return true;
}

void Transition::convertObject()
{
    IdfObject const &object = idf[num];
    objectName = object.name;
    SchemaObject const &d = *object.definition;
    oldObject.load(*oldSchema_, d);
    in.clear();
    out.clear();
    temp.clear();
    nFields = object.alphas.size() + object.numbers.size();
    int nAlphas = 0, nNumbers = 0;
    for (int i = 1; i <= nFields; ++i) in[i] = oldSchema_->alpha(d, i) ? object.alphas[++nAlphas] : object.numbers[++nNumbers];

    beforeObject();
    changed = false;
    written_ = false;
    bool isNew = newObject.load(*newSchema_, objectName);
    bool otherMinimum = isNew && oldObject.minFields != newObject.minFields;

    auto it = byDefinition_.find(&d);
    if (!dataRules_.empty()) {
        auto data = dataRules_.find(upper(objectName));
        if (data != dataRules_.end()) {
            ++rulesFromData;
            rulesUsed.insert(newVersion_ + " " + data->first);
            changed = true;
            applyData(*data->second);
            if (written_) return;
            it = byDefinition_.end();
            goto finish;
        }
        if (it != byDefinition_.end()) ++rulesFromCode;
    }
    if (it != byDefinition_.end()) {
        rule_ = it->second;
        changed = true;
        (this->*rule_->function)();
        if (alreadyConverted_) return;
    } else copyObject();

    if (written_) return;
finish:
    if (otherMinimum && !changed) { // the object is the same, but needs more fields than before
        newObject.load(*newSchema_, objectName);
        copyFields();
        changed = true;
        addDefaults(nFields + 1, newObject.minFields);
        nFields = std::max(nFields, newObject.minFields);
    }
    if (!changed && options_.changesOnly) return;
    writeOrSpecial();
}

void Transition::writeOrSpecial()
{
    if (!writer_.specialObject(objectName, nFields, out, newObject, *messages_)) writer_.object(objectName, nFields, out, newObject);
}

void Transition::copyObject()
{
    if (!newSchema_->find(objectName)) notInNewVersion();
    else copyUnchanged();
}

void Transition::notInNewVersion()
{
    audit("Object=\"" + objectName + "\" is not in the \"new\" IDD.");
    audit("... will be listed as comments on the new output file.");
    writeAsComments(in, oldObject);
    written_ = true;
}

void Transition::versionObject()
{
    if (in[1].sv().substr(0, shortVersion_.size()) == shortVersion_) {
        warning("File is already at latest version.  No new diff file made.");
        alreadyConverted_ = true;
        return;
    }
    out[1] = shortVersion_;
}

void Transition::renameObject()
{
    become(rule_->newName);
    copyFields();
}

// ---- helpers for the rules ----

void Transition::become(std::string_view newName)
{
    objectName = newName;
    newObject.load(*newSchema_, newName);
}

ObjectDefinition Transition::definition(std::string_view name) const
{
    ObjectDefinition d;
    d.load(*newSchema_, name);
    return d;
}

void Transition::write(std::string_view name, int n, Fields const &fields, ObjectDefinition const &d) { writer_.object(name, n, fields, d); }
void Transition::writeAsComments(Fields const &fields, ObjectDefinition const &d) { writer_.objectAsComments(objectName, nFields, fields, d); }

std::string Transition::newName(std::string_view base, std::string_view suffix, bool suffixFirst)
{
    std::string name = suffixFirst ? rtrim(suffix) + "_" + rtrim(base) : rtrim(base) + " " + rtrim(suffix);
    name = cut(name, 60);
    return name + " " + std::to_string(++nameCounts_[upper(name)]);
}

// ---- output variables ----

// The new name; for names with a * the rest of the old name is kept.
std::string Transition::replaced(int entry, bool wildcard, int prefixLength, Text const &current) const
{
    std::string const &name = (*variables_)[entry].newName;
    return wildcard ? name + sub(current, prefixLength + 1) : name;
}

void Transition::caution(int kind, int entry, std::string const &oldText, std::string const &newText)
{
    OutputVariable const &v = (*variables_)[entry];
    if (v.caution.empty() || cautioned_[kind][entry]) return;
    message("Warning", oldText + v.newName + newText + "\" has the following caution \"" + v.caution + "\".");
    writeLine("");
    cautioned_[kind][entry] = 1;
}

bool Transition::updateOutputName(int field, Output kind, bool warnWhenSplit)
{
    OutputVariables const &variables = *variables_;
    Text &name = out[field];
    int close = rfind(name, "]"), open = rfind(name, "[");
    if (close > 0 && close == name.size() && open > 0) { // take off the units
        std::string units = sub(name, open + 1, close - 1);
        if (units.empty() || OutputVariables::validUnits(units)) name = sub(name, 1, open - 1);
    }
    written_ = false;
    int entry = variables.find(name);
    if (entry < 0) return true;
    OutputVariable const &v = variables[entry];
    const int length = static_cast<int>(v.prefix.size());
    const bool split = v.oldName == variables[entry + 1].oldName;
    const bool splitInThree = v.oldName == variables[entry + 2].oldName;

    auto giveCaution = [&](int i) {
        if (kind == Output::Other) return;
        caution(static_cast<int>(kind), i, objectName + " (old)=\"" + variables[i].oldName + "\" conversion to " + objectName + " (new)=\"", "");
    };
    auto useName = [&](int i) {
        name = replaced(i, v.wildcard, length, name);
        changed = outputNamesChanged_ = true;
    };
    auto writeNow = [&] {
        written_ = writer_.specialObject(objectName, nFields, out, newObject, *messages_);
        if (!written_) writer_.object(objectName, nFields, out, newObject);
    };
    auto splitWarning = [&](const char *text) {
        if (!warnWhenSplit) return;
        message("Severe", objectName + " (old)=\"" + v.oldName + "\" conversion to " + objectName + " (new)=\"" + v.newName + text);
        writeLine("");
    };

    if (!v.deleted()) {
        useName(entry);
        if (version_ == 800 && kind != Output::Meter && v.prefix == "CONDFD NODAL TEMPERATURE") {
            // "CondFD Nodal Temperature" for "<surface>:Node#<n>" became one variable for each node
            std::string nodeVariable = v.newName.substr(0, std::max(0, rfind(v.newName, "<") - 1));
            Text &key = out[field - 1];
            if (key.empty() || key == "*") {
                for (int node = 1; node <= 10; ++node) {
                    name = nodeVariable + std::to_string(node);
                    writeNow();
                }
                written_ = true;
            } else {
                int pound = rfind(key, "#");
                name = nodeVariable + sub(key, pound + 1);
                key = sub(key, 1, pound - 6);
            }
        }
        if (!v.onlyForSome()) giveCaution(entry);
    } else outputNamesChanged_ = true;

    if (split) {
        if (!v.onlyForSome()) {
            writeNow();
            splitWarning("\"due to variable rename - may not be accurate & cause fatal errors.");
            useName(entry + 1);
            if (!variables[entry + 1].onlyForSome()) giveCaution(entry + 1);
        } else if (version_ == 800 && nChillerHeaters > 0) {
            if (nChillers > 0) writeNow();
            useName(entry + 1);
            if (!variables[entry + 1].onlyForSome()) giveCaution(entry + 1);
        }
    }
    if (splitInThree) {
        writeNow();
        splitWarning("\" due to variable rename - may not be accurate & cause fatal errors.");
        useName(entry + 2);
        giveCaution(entry + 2);
    }
    return !v.deleted();
}

void Transition::updateOutputNames(Table kind, int firstField, int fieldsPerName)
{
    OutputVariables const &variables = *variables_;
    const bool monthly = kind == Table::Monthly;
    const bool cautions = version_ >= 400;
    auto giveCaution = [&](int entry, int i, bool splitName) {
        if (!cautions) return;
        std::string oldText = monthly ? "Output Table Monthly" : kind == Table::CustomMeter ? "Custom Meter" : "Custom Decrement Meter";
        std::string newText = monthly ? "Output Table Monthly" : kind == Table::DecrementMeter && splitName ? "Custom Decrement Meter" : "Custom Meter";
        caution(3 + static_cast<int>(kind), i, oldText + " (old)=\"" + variables[entry].oldName + "\" conversion to " + newText + " (new)=\"", "");
    };

    int to = firstField;
    const int nOld = nFields;
    for (int from = firstField; from <= nOld; from += fieldsPerName) {
        auto copyRest = [&] { for (int i = 1; i < fieldsPerName; ++i) out[to + i] = in[from + i]; };
        out[to] = in[from];
        out[to + 1] = in[from + 1];
        int bracket = find(in[from], "[");
        if (bracket > 0) {
            out[to] = sub(in[from], 1, bracket - 1);
            copyRest();
        }
        bool deleted = false;
        int entry = version_ < 300 ? variables.findPrefix(out[to]) : variables.find(out[to]);
        if (entry >= 0) {
            OutputVariable const &v = variables[entry];
            const int length = static_cast<int>(v.prefix.size());
            auto useName = [&](int i) {
                out[to] = replaced(i, v.wildcard, length, out[to]);
                copyRest();
                changed = true;
            };
            deleted = v.deleted();
            if (!deleted) {
                useName(entry);
                if (!v.onlyForSome()) giveCaution(entry, entry, false);
            }
            if (v.oldName == variables[entry + 1].oldName) {
                if (version_ < 400 || !v.onlyForSome()) {
                    to += fieldsPerName;
                    useName(entry + 1);
                    if (monthly || !variables[entry + 1].onlyForSome()) giveCaution(entry, entry + 1, true);
                } else if (version_ == 800 && nChillerHeaters > 0) {
                    if (nChillers > 0) to += fieldsPerName;
                    useName(entry + 1);
                    if (!monthly || !variables[entry + 1].onlyForSome()) giveCaution(entry, entry + 1, true);
                }
            }
            if (v.oldName == variables[entry + 2].oldName) {
                to += fieldsPerName;
                useName(entry + 2);
                giveCaution(entry, entry + 2, false);
            }
        }
        if (!deleted) {
            renameMeter(from, to);
            to += fieldsPerName;
        }
    }
    if (monthly) {
        nFields = to - 1;
    } else {
        nFields = to;
        while (nFields > 0 && out[nFields].empty()) --nFields;
    }
}

void Transition::outputVariable()
{
    copyUnchanged();
    if (out[1].empty()) {
        out[1] = "*";
        changed = true;
    }
    if (!updateOutputName(2, Output::Variable)) skip();
}

void Transition::outputMeter()
{
    copyUnchanged();
    if (!updateOutputName(1, Output::Meter)) return skip();
    if (nFields >= 1) renameMeter(1, 1);
}

void Transition::outputTimeBins()
{
    copyUnchanged();
    if (out[1].empty()) {
        out[1] = "*";
        changed = true;
    }
    if (!updateOutputName(2, Output::TimeBin)) return skip();
    if (nFields >= 2) renameMeter(2, 2);
}

void Transition::outputMonthly()
{
    copyUnchanged();
    if (version_ < 300 && out[1].empty()) {
        out[1] = "*";
        changed = true;
    }
    updateOutputNames(Table::Monthly, 3);
}

void Transition::customMeter()
{
    copyUnchanged();
    updateOutputNames(Table::CustomMeter, 4);
}

void Transition::customDecrementMeter()
{
    copyUnchanged();
    updateOutputNames(Table::DecrementMeter, 4);
}

void Transition::externalInterfaceFromVariable()
{
    copyUnchanged();
    if (out[1].empty()) {
        out[1] = "*";
        changed = true;
    }
    if (!updateOutputName(2, Output::Other)) skip();
}

void Transition::energyManagementSensor()
{
    copyUnchanged();
    if (!updateOutputName(3, Output::Other, true)) return skip();
    if (nFields >= 3) renameMeter(3, 3);
}

void Transition::meterInField2()
{
    copyUnchanged();
    updateOutputName(2, Output::Meter);
    if (nFields >= 2) renameMeter(2, 2);
}

void Transition::electricLoadCenterDistribution()
{
    copyUnchanged();
    for (int field : {6, 12}) {
        updateOutputName(field, Output::Meter);
        if (nFields >= field) renameMeter(field, field);
    }
}

// .rvi and .mvi files list the variables or meters to report: two lines with file names, then one name
// per line, possibly with a key in front ("key,name") and a comment after it.
std::string Transition::convertVariableList(std::string const &text) const
{
    OutputVariables const &variables = *variables_;
    std::string result;
    size_t next = 0;
    auto write = [&result](std::string const &line) { result += rtrim(line) + "\n"; };
    for (int lineNumber = 1; next < text.size() || lineNumber <= 2; ++lineNumber) {
        size_t end = std::min(text.find('\n', next), text.size());
        std::string line = next < text.size() ? text.substr(next, end - next) : std::string();
        next = end + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        line = cut(line, 1020);
        if (lineNumber <= 2) {
            write(line);
            continue;
        }

        std::string key, comment;
        size_t comma = line.find(',');
        bool hasKey = comma != std::string::npos;
        if (hasKey) {
            key = cut(line.substr(0, comma), 530);
            line = line.substr(comma + 1);
        }
        size_t mark = line.find('!');
        bool hasComment = mark != std::string::npos;
        if (hasComment) {
            comment = cut(line.substr(mark), 250);
            line = line.substr(0, mark);
            if (mark == 0) {
                write(comment);
                continue;
            }
        }
        line = line.substr(0, line.find('[')); // units
        for (char &c : line) if (c == '\t') c = ' ';
        line = ltrim(line);

        auto writeName = [&](std::string const &name) {
            std::string s = hasKey ? rtrim(key) + "," + rtrim(name) : rtrim(name);
            if (hasComment) s = !hasKey && s.empty() ? comment : s + "     " + comment;
            write(s);
        };
        int entry = line.empty() ? -1 : variables.findExact(cut(line, MaxFieldLength));
        if (entry < 0) {
            writeName(line);
            continue;
        }
        OutputVariable const &v = variables[entry];
        if (v.deleted()) continue;
        if (version_ == 800 && v.prefix == "CONDFD NODAL TEMPERATURE") {
            std::string nodeVariable = v.newName.substr(0, std::max(0, rfind(v.newName, "<") - 1));
            if (!hasKey) {
                for (int node = 1; node < 10; ++node) writeName(nodeVariable + std::to_string(node));
                line = nodeVariable + "10";
            } else {
                int pound = rfind(key, "#");
                line = nodeVariable + sub(key, pound + 1);
                key = sub(key, 1, pound - 1);
            }
        } else if (v.wildcard) line = v.newName;
        else line = v.newName.substr(0, v.newName.find('<')); // <x> is a wildcard for ReadVarsESO
        writeName(line);
        if (v.oldName == variables[entry + 1].oldName) writeName(variables[entry + 1].newName);
    }
    return result;
}
