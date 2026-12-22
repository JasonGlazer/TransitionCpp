#include "IdfFile.h"
#include "Numbers.h"
#include <algorithm>

// The reader works line by line, like the original program, so that it reports the same problems for
// files that are not quite right.
class IdfReader
{
public:
    IdfReader(IdfFile &file, std::string &buffer, Schema const &schema, ReadOptions const &options, Messages &messages)
        : file_(file), next_(buffer.data()), end_(buffer.data() + buffer.size()), schema_(schema), options_(options), messages_(messages)
    {
    }
    void run();

private:
    struct NumberField { double value; bool blank; };
    static constexpr int ContextLines = 10, ContextWidth = 300;

    IdfFile &file_;
    char *next_, *end_;
    Schema const &schema_;
    ReadOptions const &options_;
    Messages &messages_;

    std::string_view line_;  // current line without trailing blanks, comment included
    int length_ = 0;         // characters to look at: up to and including the start of the comment
    int lineNumber_ = 0;
    int commentStart_ = 0;
    int outOfRange_ = 0, blankRequired_ = 0, otherProblems_ = 0;
    bool anyBadObject_ = false;

    // lines of the current object, for messages
    std::string_view firstLine_, recent_[ContextLines];
    int firstLineNumber_ = 0, nRecent_ = 0, lastRecent_ = 0;

    std::vector<NumberField> values_;

    bool readLine(bool &blank); // false at the end of the file
    void section(std::string_view proposed);
    void object(std::string_view proposed, int pos);
    void addObjectFromSection(SchemaObject const &definition);
    void fillToMinimum(IdfObject &o, SchemaObject const &d, int nFields, bool &bad);
    void checkRange(IdfObject const &o, SchemaObject const &d);
    void showContext();
    std::string atLine() const { return "IP: IDF line~" + std::to_string(lineNumber_); }
    std::string described(IdfObject const &o, SchemaObject const &d) const
    {
        std::string s(schema_.name(d));
        if (d.has(SchemaObject::Named)) s += ", name=" + o.alphas[1].str();
        return s;
    }
};

static std::string_view trimmedView(std::string_view s)
{
    while (!s.empty() && s.back() == ' ') s.remove_suffix(1);
    while (!s.empty() && s.front() == ' ') s.remove_prefix(1);
    return s;
}

bool IdfReader::readLine(bool &blank)
{
    if (next_ >= end_) return false;
    char *begin = next_;
    char *stop = static_cast<char *>(std::memchr(begin, '\n', end_ - begin));
    if (!stop) stop = end_;
    next_ = stop + 1;
    if (stop - begin > MaxFieldLength) stop = begin + MaxFieldLength;
    if (stop > begin && stop[-1] == '\r') --stop;
    for (char *t = begin; (t = static_cast<char *>(std::memchr(t, '\t', stop - t))) != nullptr; ++t) *t = ' ';
    while (stop > begin && stop[-1] == ' ') --stop;
    line_ = std::string_view(begin, stop - begin);
    ++lineNumber_;

    length_ = static_cast<int>(line_.size());
    blank = length_ == 0;
    if (blank) return true;
    // A comment starts at "!" or "##" (macro commands of .imf files are kept as comments).
    size_t marker = line_.find('!');
    size_t pound = line_.find('#');
    if (pound != std::string_view::npos && pound + 1 < line_.size() && line_[pound + 1] == '#') marker = std::min(marker, pound);
    if (marker != std::string_view::npos) {
        length_ = static_cast<int>(marker) + 1;
        blank = line_.find_first_not_of(' ') == marker;
        if (blank) file_.comments_.push_back(Text::view(line_));
    }
    return true;
}

void IdfReader::run()
{
    bool blank;
    while (readLine(blank)) {
        if (blank) continue;
        size_t pos = line_.find_first_of(",;");
        if (pos == std::string_view::npos) {
            messages_.note("IDF Line=" + std::to_string(lineNumber_) + " " + std::string(line_), true);
            messages_.severe(", or ; expected on this line");
        } else if (line_[pos] == ';') {
            section(line_.substr(0, pos));
        } else {
            object(line_.substr(0, pos), static_cast<int>(pos));
            commentStart_ = static_cast<int>(file_.comments_.size());
        }
    }

    if (anyBadObject_) {
        messages_.severe("Possible incorrect IDD File");
        messages_.more("Possible Invalid Numerics or other problems");
    }
    if (file_.size() > 0) {
        for (int i = 0; i < schema_.nObjects(); ++i) {
            SchemaObject const &d = schema_.inOrder(i);
            if (d.has(SchemaObject::Required) && file_.found_[&d] == 0) {
                messages_.severe("No items found for Required Object=" + std::string(schema_.name(d)));
                ++otherProblems_;
            }
        }
    }
    if (outOfRange_) messages_.severe("Out of \"range\" values found in input");
    if (blankRequired_) messages_.severe("Blank \"required\" fields found in input");
    if (otherProblems_) messages_.severe("Other miscellaneous errors found in input");
    if (outOfRange_ + blankRequired_ + otherProblems_ > 0) messages_.severe("Out of \"range\" values and/or blank required fields found in input");
}

// "Something;" is a section heading, an object without any fields, or the end of the simulation data.
void IdfReader::section(std::string_view proposed)
{
    std::string_view name = trimmedView(proposed);
    if (!sameStart(name, "END")) {
        bool known = false;
        for (int i = 0; i < schema_.nSections() && !known; ++i) known = same(schema_.section(i), name);
        if (known) file_.sections_.push_back(Text::view(name));
        else if (SchemaObject const *d = schema_.find(name)) addObjectFromSection(*d);
    }
    file_.comments_.push_back(rtrim(proposed) + ";");
}

void IdfReader::addObjectFromSection(SchemaObject const &d)
{
    IdfObject o;
    o.name = Text::view(schema_.name(d));
    o.definition = &d;
    ++file_.found_[&d];
    if (d.minFields > d.nFields) {
        messages_.severe(atLine() + " Object \\min-fields > number of fields specified, Object=" + std::string(schema_.name(d)));
        messages_.more("..\\min-fields=" + std::to_string(d.minFields) + ", total number of fields in object definition=" + std::to_string(d.nFields));
    } else {
        for (int i = 1; i <= d.minFields; ++i) {
            FieldInfo f = schema_.field(d, i);
            Text value = Text::view(f.defaultValue);
            if (!f.alpha && f.autosizable && same(f.defaultValue, "autosize")) value = "autosize";
            else if (!f.alpha && f.autocalculatable && same(f.defaultValue, "autocalculate")) value = "autocalculate";
            else if (f.defaultValue.empty()) {
                if (f.required) messages_.severe(atLine() + " Object=" + described(o, d) + ", Required Field=[" + std::string(f.name) + "] was blank.");
                else if (!f.alpha) value = "0.0";
            }
            FieldList &list = f.alpha ? o.alphas : o.numbers;
            list.set(list.size() + 1, value);
        }
    }
    file_.byType_[&d].push_back(file_.size());
    file_.objects_.push_back(o);
}

void IdfReader::object(std::string_view proposed, int pos)
{
    std::string_view name = trimmedView(proposed);
    SchemaObject const *definition = schema_.find(name);
    bool bad = false;
    IdfObject o;
    if (!definition) {
        messages_.severe(atLine() + " Did not find \"" + std::string(name) + "\" in list of Objects");
        bad = true;
    } else {
        o.name = Text::view(name);
        o.definition = definition;
        int found = ++file_.found_[definition];
        if (definition->has(SchemaObject::Unique) && found > 1) {
            messages_.severe(atLine() + " Multiple occurrences of Unique Object=" + std::string(name));
            ++otherProblems_;
        }
        std::string_view replacement = schema_.obsolete(*definition);
        if (!replacement.empty()) {
            std::string text = atLine() + " Obsolete object=" + std::string(name) + ", encountered.  ";
            if (same(replacement, "deleted")) messages_.warning(text + "It will be removed in the future.");
            else messages_.warning(text + "Should be replaced with new object=" + std::string(replacement));
        }
    }

    values_.clear();
    int nFields = 0, limit = definition ? definition->nFields : 0;
    bool extensible = definition && definition->extensible > 0;
    int nAlphas = 0, nNumbers = 0;
    ++pos; // first character after the comma
    firstLine_ = line_;
    firstLineNumber_ = lineNumber_;
    nRecent_ = lastRecent_ = 0;

    for (bool endOfObject = false; !endOfObject;) {
        if (pos >= length_) {
            bool blank;
            if (!readLine(blank)) break;
            pos = 0;
            lastRecent_ = lastRecent_ % ContextLines + 1;
            recent_[lastRecent_ - 1] = line_;
            nRecent_ = std::min(nRecent_ + 1, ContextLines);
            continue;
        }

        // The next field ends at a comma or semicolon, or (with a warning) at the end of the line.
        std::string_view rest = line_.substr(pos, length_ - pos);
        size_t end = rest.find_first_of(",;");
        std::string_view typed;
        if (end != std::string_view::npos) {
            typed = rest.substr(0, end);
            endOfObject = rest[end] == ';';
            pos += static_cast<int>(end) + 1;
        } else {
            typed = line_[length_ - 1] == '!' ? rest.substr(0, rest.size() - 1) : rest;
            pos = length_;
            if (typed.find_first_not_of(' ') == std::string_view::npos) continue;
            showContext();
            messages_.warning("Comma being inserted after:\"" + std::string(typed) + "\" in Object=" + std::string(name));
        }
        if (bad) continue;
        Text value = Text::view(trimmedView(typed));

        if (nFields == limit && !extensible) {
            showContext();
            messages_.severe(atLine() + " Error detected for Object=" + std::string(schema_.name(*definition)));
            messages_.more(" Maximum arguments reached for this object, trying to process ->" + value.str() + "<-");
            bad = true;
            continue;
        }
        ++nFields;
        bool isAlpha = schema_.alpha(*definition, nFields);
        if (isAlpha) {
            ++nAlphas;
            if (value.empty() && nFields <= limit) {
                FieldInfo f = schema_.field(*definition, nFields);
                if (!f.defaultValue.empty()) {
                    if (!options_.leaveBlank) value = Text::view(f.defaultValue);
                } else if (f.required) {
                    showContext();
                    bool showName = definition->has(SchemaObject::Named) && nAlphas != 1;
                    messages_.severe("Error detected in Object=" + (showName ? described(o, *definition) : std::string(schema_.name(*definition))));
                    messages_.more("Field [" + std::string(f.name) + "] is required but was blank");
                    ++blankRequired_;
                }
            }
            o.alphas.set(nAlphas, value);
            continue;
        }

        ++nNumbers;
        NumberField number{0.0, false};
        if (!value.empty()) {
            bool wrong;
            number.value = ::number(value, wrong);
            if (wrong && value.data()[0] != '=') {
                FieldInfo f = schema_.field(*definition, nFields);
                std::string text = "Invalid Number in Numeric Field#" + std::to_string(nNumbers);
                if (!f.name.empty()) text += " (" + std::string(f.name) + ")";
                text += ", value=" + value.str() + ", in " + std::string(schema_.name(*definition));
                if (definition->has(SchemaObject::Named)) text += "=" + o.alphas[1].str();
                showContext();
                messages_.warning(cut(text, ContextWidth));
            }
        } else {
            FieldInfo f = schema_.field(*definition, nFields);
            if (!f.defaultValue.empty()) {
                if (options_.leaveBlank) number.blank = true;
                else if (same(f.defaultValue, "autosize")) value = "Autosize";
                else if (same(f.defaultValue, "autocalculate")) value = "Autocalculate";
                else if (!f.autocalculatable) value = Text::view(f.defaultValue);
                number.value = ::number(value);
            } else {
                if (f.required) {
                    showContext();
                    messages_.severe("Error detected in Object=" + described(o, *definition));
                    messages_.more("Field [" + std::string(f.name) + "] is required but was blank");
                    ++blankRequired_;
                }
                number.blank = true;
            }
        }
        o.numbers.set(nNumbers, value);
        values_.push_back(number);
    }

    if (!bad && nFields < definition->minFields) fillToMinimum(o, *definition, nFields, bad);
    if (bad) {
        anyBadObject_ = true;
        return;
    }
    o.commentStart = commentStart_;
    o.commentEnd = static_cast<int>(file_.comments_.size());
    file_.byType_[definition].push_back(file_.size());
    file_.objects_.push_back(o);
    if (nNumbers > 0 || !values_.empty()) checkRange(o, *definition);
}

void IdfReader::fillToMinimum(IdfObject &o, SchemaObject const &d, int nFields, bool &bad)
{
    messages_.warning("Object=" + described(o, d) + ", entered with less than minimum number of fields.");
    messages_.more("Attempting fill to minimum.");
    for (int i = nFields + 1; i <= d.minFields; ++i) {
        FieldInfo f = schema_.field(d, i);
        Text value;
        if (!f.defaultValue.empty()) {
            if (!options_.leaveBlank) {
                value = Text::view(f.defaultValue);
                if (!f.alpha && same(f.defaultValue, "autosize")) value = "Autosize";
                if (!f.alpha && same(f.defaultValue, "autocalculate")) value = "AutoCalculate";
            }
        } else if (f.required) {
            messages_.severe("Object=" + described(o, d) + ", Required Field=[" + std::string(f.name) + "] was blank.");
            bad = true;
        }
        FieldList &list = f.alpha ? o.alphas : o.numbers;
        list.set(list.size() + 1, value);
        if (!f.alpha) values_.push_back({number(value), value.empty()});
    }
}

void IdfReader::checkRange(IdfObject const &o, SchemaObject const &d)
{
    int n = 0;
    for (int i = 1; i <= d.nFields && n < o.numbers.size(); ++i) {
        SchemaField const &raw = schema_.rawField(d, i);
        if (raw.alpha()) continue;
        ++n;
        if (!raw.range || values_[n - 1].blank) continue;
        FieldInfo f = schema_.field(d, i);
        Text text = o.numbers[n];
        if (f.autosizable && same(text, "AUTOSIZE")) continue;
        if (f.autocalculatable && same(text, "AUTOCALCULATE")) continue;
        if (!text.empty() && text.data()[0] == '=') continue;
        double value = values_[n - 1].value;
        SchemaRange const &r = *f.range;
        bool wrong = (r.lowKind == 1 && value < r.low) || (r.lowKind == 2 && value <= r.low) || (r.highKind == 1 && value > r.high) ||
                     (r.highKind == 2 && value >= r.high);
        if (!wrong) continue;
        if ((f.autosizable || f.autocalculatable) && value == -99999.0) continue;
        if (macroInput && value == 99999.0) continue;
        ++outOfRange_;
        std::string m = "Out of range value Numeric Field#" + std::to_string(n);
        if (!f.name.empty()) m += " (" + std::string(f.name) + ")";
        m += ", value=" + ltrim(fixed(value, 20, 5)) + ", range={";
        if (r.lowKind) m += schema_.text(r.lowText);
        if (r.lowKind && r.highKind) m += " and ";
        if (r.highKind) m += schema_.text(r.highText);
        m += "}, in " + std::string(schema_.name(d));
        if (d.has(SchemaObject::Named)) m += "=" + o.alphas[1].str();
        messages_.severe(cut(m, ContextWidth));
    }
}

// Shows the lines that lead up to a problem.
void IdfReader::showContext()
{
    auto show = [this](int number, std::string_view text) {
        std::string s = " " + (number <= 99999 ? integer(number, 5) : std::to_string(number)) + " " + cut(rtrim(cut(text, ContextWidth)), ContextWidth);
        messages_.note(cut(s, ContextWidth));
    };
    messages_.note("IDF Context for following error/warning message:");
    messages_.note("Note -- lines truncated at 300 characters, if necessary...");
    show(firstLineNumber_, firstLine_);
    messages_.note("Only last " + std::to_string(nRecent_) + " lines before error line shown.....");
    int number = lineNumber_ - nRecent_ + 1;
    int slot = nRecent_ == ContextLines ? lastRecent_ % ContextLines : 0;
    for (int i = 0; i < nRecent_; ++i) {
        show(number++, recent_[slot]);
        slot = (slot + 1) % ContextLines;
    }
}

void IdfFile::read(std::string &buffer, Schema const &schema, ReadOptions const &options, Messages &messages)
{
    objects_.clear();
    comments_.clear();
    sections_.clear();
    byType_.clear();
    found_.clear();
    schema_ = &schema;
    IdfReader(*this, buffer, schema, options, messages).run();
}

int IdfFile::count(std::string_view objectName) const
{
    auto it = found_.find(schema_->find(objectName));
    return it == found_.end() ? 0 : it->second;
}

IdfObject &IdfFile::item(std::string_view objectName, int number)
{
    auto it = byType_.find(schema_->find(objectName));
    if (it == byType_.end() || number < 1 || number > static_cast<int>(it->second.size())) return none_ = IdfObject();
    return objects_[it->second[number - 1]];
}

int IdfFile::itemNumber(std::string_view objectName, std::string_view name) const
{
    auto it = byType_.find(schema_->find(objectName));
    if (it == byType_.end()) return 0;
    int n = 0;
    for (int i : it->second) {
        ++n;
        if (same(objects_[i].alphas[1], name)) break;
    }
    return n;
}

bool IdfFile::has(std::string_view objectName, std::string_view name) const
{
    auto it = byType_.find(schema_->find(objectName));
    if (it == byType_.end()) return false;
    for (int i : it->second) if (same(objects_[i].alphas[1], name)) return true;
    return false;
}

bool IdfFile::hasSection(std::string_view name) const
{
    for (Text const &s : sections_) if (same(s, name)) return true;
    return false;
}
