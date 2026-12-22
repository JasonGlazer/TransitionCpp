// Rules that are described in a .json file instead of a function.  docs/rules.md explains the format.
#include "EmbeddedFiles.h"
#include "Transition.h"
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <stdexcept>

std::string Transition::rulesFolder;
std::set<std::string> Transition::rulesUsed;

void Transition::loadDataRules()
{
    if (!data_.members.empty()) return;
    std::ifstream file(rulesFolder + "/" + oldVersion_ + " to " + newVersion_ + ".json", std::ios::binary);
    if (!file) return;
    std::string text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    data_ = Json::parse(text);
    for (Json const &rule : data_.find("rules")->items) {
        if (rule.has("custom")) continue; // there is a function for it
        Json const &object = *rule.find("object");
        if (object.kind == Json::String) dataRules_[upper(object.text)] = &rule;
        for (Json const &name : object.items) dataRules_[upper(name.text)] = &rule;
    }
}

void Transition::applyData(Json const &rule)
{
    dataNames_.clear();
    dataObjects_.clear();
    copyFields();
    if (Json const *cases = rule.find("cases")) {
        for (Json const &c : cases->items) {
            Json const *when = c.find("when");
            if (when && !holds(*when)) continue;
            Json const &chosen = c;
            applyData(chosen);
            return;
        }
        return;
    }
    Json const *flag = rule.find("changed");
    changed = !flag || flag->truth;
    if (Json const *name = rule.find("rename")) become(name->text);
    if (Json const *name = rule.find("definition")) newObject.load(*newSchema_, name->text); // the name stays
    if (Json const *steps = rule.find("changes")) change(*steps);
    if (rule.has("delete")) return skip();
    if (Json const *list = rule.find("createBefore")) createObjects(*list);
    Json const *keep = rule.find("keep"), *create = rule.find("create");
    if (!keep && !create) return;
    if (!keep) write();
    if (create) createObjects(*create);
    written();
}

void Transition::createObjects(Json const &list)
{
    for (Json const &object : list.items) {
        Json const *when = object.find("when");
        if (when && !holds(*when)) continue;
        temp.clear();
        int n = 0;
        for (Json const &f : object.find("fields")->items) temp[++n] = value(f);
        write(object.find("object")->text, n, temp);
    }
}

// ---- values ----

std::string Transition::value(Json const &v)
{
    if (v.kind != Json::Object) return fill(v.text);
    return value(*v.find(holds(*v.find("when")) ? "then" : "else"));
}

// Fills in the parts of a text between braces.
std::string Transition::fill(std::string_view text)
{
    std::string result;
    for (size_t i = 0; i < text.size(); ++i) {
        if ((text[i] == '{' || text[i] == '}') && i + 1 < text.size() && text[i + 1] == text[i]) result += text[i++];
        else if (text[i] != '{') result += text[i];
        else {
            size_t end = text.find('}', i);
            std::string item(text.substr(i + 1, end - i - 1)), how;
            i = end;
            size_t bar = item.find('|');
            if (bar != std::string::npos) {
                how = item.substr(bar + 1);
                item.resize(bar);
            }
            auto is = [&item](std::string_view start) { return item.compare(0, start.size(), start) == 0; };
            auto number = [&item, this](size_t start) { return (item[start] == '+' ? loopField_ : 0) + std::atoi(item.c_str() + start); };
            std::string part;
            if (is("old name of ")) part = oldObject.name(number(12)).str();
            else if (is("old default ")) part = oldObject.defaultValue(number(12)).str();
            else if (is("old version")) part = oldVersion();
            else if (is("old ")) part = in[number(4)].str();
            else if (is("field ")) part = out[item == "field last" ? nFields : number(6)].str();
            else if (is("name of ")) part = newObject.name(number(8)).str();
            else if (is("default ")) part = newObject.defaultValue(number(8)).str();
            else if (is("counter ")) part = integer(dataCounters_[item.substr(8)], 2);
            else if (item == "new version") part = newVersion();
            else if (item == "title") part = title();
            else if (item == "object") part = objectName.str();
            else if (item == "file") part = fileName();
            else if (item.find('.') != std::string::npos) { // name.alpha 3
                size_t dot = item.find('.'), space = item.find(' ', dot);
                IdfObject const &o = *dataObjects_.at(item.substr(0, dot));
                FieldList const &list = item.compare(dot + 1, 5, "alpha") == 0 ? o.alphas : o.numbers;
                part = list[std::atoi(item.c_str() + space)].str();
            } else {
                auto it = dataNames_.find(item);
                if (it == dataNames_.end()) throw std::runtime_error("rule with an unknown value {" + item + "}");
                part = it->second;
            }
            if (how == "upper") part = upper(part);
            else if (how == "new object name") {
                bool found;
                Json names;
                names.kind = Json::String;
                names.text = "object names";
                part = replacement(names, part, found);
            } else if (how.compare(0, 6, "first ") == 0) part = sub(part, 1, std::atoi(how.c_str() + 6));
            result += part;
        }
    }
    return result;
}

int Transition::fieldNumber(Json const &field) const
{
    if (field.kind == Json::Number) return field.integer();
    if (field.text == "last") return nFields;
    return (field.text[0] == '+' ? loopField_ : 0) + std::atoi(field.text.c_str());
}

Text Transition::fieldValue(Json const &field) const
{
    if (field.kind == Json::String && field.text.compare(0, 4, "old ") == 0) {
        Json number;
        number.text = field.text.substr(4);
        return in.get(fieldNumber(number));
    }
    return out.get(fieldNumber(field));
}

std::string Transition::replacement(Json const &table, Text const &old, bool &found)
{
    found = true;
    if (table.kind == Json::String && table.text == "object names") {
        if (objectNames_.empty()) { // first line: number of names; then old and new name with a tab between them
            std::string_view file = embeddedFile("3.0.0 object names.txt");
            for (size_t start = file.find('\n') + 1, end; start < file.size(); start = end + 1) {
                end = std::min(file.find('\n', start), file.size());
                std::string_view line = file.substr(start, end - start);
                if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
                size_t tab = line.find('\t');
                if (tab != std::string_view::npos) objectNames_.emplace(upper(rtrim(line.substr(0, tab))), rtrim(ltrim(line.substr(tab + 1))));
            }
        }
        auto it = objectNames_.find(upper(old));
        if (it != objectNames_.end()) return it->second;
    } else {
        Json const &values = table.kind == Json::String ? *data_.find("values")->find(table.text) : table;
        for (auto const &m : values.members) if (same(old, fill(m.first))) return fill(m.second.text);
    }
    found = false;
    return old.str();
}

// ---- conditions ----

static bool compare(double a, std::string_view test) // ">= 10"
{
    size_t space = test.find(' ');
    std::string_view op = test.substr(0, space);
    double b = std::atof(std::string(test.substr(space + 1)).c_str());
    return op == "<" ? a < b : op == ">" ? a > b : op == "<=" ? a <= b : op == ">=" ? a >= b : op == "==" ? a == b : a != b;
}

bool Transition::holds(Json const &c)
{
    if (Json const *all = c.find("all")) {
        for (Json const &x : all->items) if (!holds(x)) return false;
        return true;
    }
    if (Json const *any = c.find("any")) {
        for (Json const &x : any->items) if (holds(x)) return true;
        return false;
    }
    if (Json const *no = c.find("not")) return !holds(*no);
    if (Json const *count = c.find("count")) return compare(nFields, count->text);
    if (Json const *file = c.find("file")) return file->text == "imf" ? macros() : hasRvi();
    Json const *text = c.find("text");
    Text v = text ? Text(fill(text->text)) : fieldValue(*c.find("field"));
    if (Json const *n = c.find("number")) return compare(static_cast<float>(number(v)), n->text);
    if (Json const *start = c.find("startsWith")) return sameStart(v, fill(start->text));
    const bool exact = c.has("exact");
    auto equal = [&](Json const &x) { std::string t = fill(x.text); return exact ? v.sv() == t : same(v, t); };
    Json const &is = *c.find("is");
    if (is.kind != Json::Array) return equal(is);
    for (Json const &x : is.items) if (equal(x)) return true;
    return false;
}

// ---- changes ----

void Transition::change(Json const &steps)
{
    for (Json const &s : steps.items) changeOne(s);
}

static void range(std::string const &text, int &first, int &last) // "4-7"
{
    first = std::atoi(text.c_str());
    size_t dash = text.find('-');
    last = dash == std::string::npos ? first : dash + 1 == text.size() ? -1 : std::atoi(text.c_str() + dash + 1);
}

void Transition::changeOne(Json const &s)
{
    std::string const &what = s.members[0].first;
    Json const &arg = s.members[0].second;
    constexpr int Beyond = 20; // rules may use some fields after the last one
    const int end = nFields + Beyond;
    if (what == "insert") {
        const int at = arg.integer();
        Json const &v = *s.find("value");
        std::vector<Text> values;
        if (v.kind == Json::Array) for (Json const &x : v.items) values.push_back(value(x));
        else values.push_back(value(v));
        const int n = static_cast<int>(values.size());
        if (end >= at) out(at + n, end + n) = out(at, end);
        for (int i = 0; i < n; ++i) out[at + i] = values[i];
        nFields += n;
    } else if (what == "remove") {
        const int at = arg.integer(), n = s.has("fields") ? s.find("fields")->integer() : 1;
        out(at, end) = out(at + n, end + n);
        nFields -= n;
    } else if (what == "set") {
        Json const &v = *s.find("value");
        if (arg.kind == Json::String && arg.text.find('-') != std::string::npos && arg.text[0] != '+') {
            int first, last, from, to;
            range(arg.text, first, last);
            if (v.text.compare(0, 5, "{old ") == 0 && v.text.find('-') != std::string::npos) {
                range(v.text.substr(5), from, to);
                out(first, last) = in(from, from + last - first);
            } else out(first, last) = Text(value(v));
        } else {
            Text t = value(v);
            out[fieldNumber(arg)] = t;
        }
    } else if (what == "replace") {
        const bool marks = s.has("changed");
        auto replaceIn = [&](int field) {
            bool found;
            std::string t = replacement(*s.find("values"), out[field], found);
            if (!found) return;
            out[field] = t;
            if (marks) changed = true;
        };
        if (Json const *every = s.find("every")) {
            for (int i = arg.integer(); i <= nFields; i += every->integer()) replaceIn(i);
        } else replaceIn(fieldNumber(arg));
    } else if (what == "when") {
        if (holds(arg)) {
            if (Json const *then = s.find("then")) change(*then);
        } else if (Json const *otherwise = s.find("else")) change(*otherwise);
    } else if (what == "layout") {
        extra.clear();
        int n = 0;
        for (Json const &item : arg.items) {
            if (item.text.compare(0, 5, "{old ") == 0 && item.text.find('-') != std::string::npos) {
                int first, last;
                range(item.text.substr(5), first, last);
                if (item.text[item.text.size() - 2] == '-') last = nFields;
                for (int i = first; i <= last; ++i) extra[++n] = in[i];
            } else extra[++n] = value(item);
        }
        out = extra;
        extra.clear();
        nFields = n;
    } else if (what == "length") nFields = arg.integer();
    else if (what == "atLeast") nFields = std::max(nFields, arg.integer());
    else if (what == "atMost") nFields = std::min(nFields, arg.integer());
    else if (what == "adjustLength") nFields += arg.integer();
    else if (what == "fillDefaults") {
        const int last = arg.kind == Json::Number ? arg.integer() : newObject.minFields;
        addDefaults(nFields + 1, last);
        nFields = arg.kind == Json::Number ? std::max(nFields, last) : last;
    } else if (what == "trimBlanks") {
        while (nFields > arg.integer() && out[nFields].empty()) --nFields;
    } else if (what == "multiply" || what == "divide" || what == "add") {
        Text &field = out[fieldNumber(arg)];
        bool error = false;
        float x = static_cast<float>(number(field, error)), by = static_cast<float>(s.find("by")->number);
        if (error) return change(*s.find("ifNotNumber"));
        x = what == "multiply" ? x * by : what == "divide" ? x / by : x + by;
        field = trimZeros(x);
        if (Json const *then = s.find("then")) change(*then);
    } else if (what == "forEach") {
        const int step = arg.find("every")->integer();
        for (loopField_ = arg.find("from")->integer(); loopField_ <= nFields; loopField_ += step) change(*s.find("do"));
        loopField_ = 0;
    } else if (what == "find") dataObjects_[s.find("as")->text] = &idf.item(arg.text, s.find("number")->integer());
    else if (what == "uniqueName") dataNames_[arg.text] = newName(fill(s.find("base")->text), s.find("suffix")->text, s.has("suffixFirst"));
    else if (what == "let") dataNames_[arg.text] = value(*s.find("value"));
    else if (what == "count") ++dataCounters_[arg.text];
    else if (what == "outputName") {
        std::string const &kind = s.find("kind")->text;
        Output k = kind == "Variable" ? Output::Variable : kind == "Meter" ? Output::Meter : kind == "TimeBin" ? Output::TimeBin : Output::Other;
        if (!updateOutputName(arg.integer(), k)) skip();
    } else if (what == "outputNames") {
        std::string const &kind = s.find("kind")->text;
        updateOutputNames(kind == "Monthly" ? Table::Monthly : kind == "CustomMeter" ? Table::CustomMeter : Table::DecrementMeter, arg.integer(),
                          s.find("every")->integer());
    } else if (what == "changed") changed = arg.truth;
    else if (what == "rename") become(arg.text);
    else if (what == "warning") warning(fill(arg.text));
    else if (what == "severe") severe(fill(arg.text));
    else if (what == "detail") detail(fill(arg.text));
    else if (what == "message") message(s.find("severity")->text, fill(arg.text));
    else if (what == "comment") writeLine(fill(arg.text));
    else throw std::runtime_error("rule with an unknown change \"" + what + "\"");
}
