#include "IddFile.h"
#include "../src/core/Numbers.h"
#include "../src/core/Text.h"
#include <cfloat>
#include <cstdio>
#include <stdexcept>
#include <unordered_set>

namespace {
enum { MaxLine = 500, MaxFieldName = 140, MaxShort = 20 };

std::string readWholeFile(std::string const &path)
{
    FILE *f = std::fopen(path.c_str(), "rb");
    if (!f) throw std::runtime_error("Cannot open " + path);
    std::fseek(f, 0, SEEK_END);
    std::string s(std::ftell(f), 0);
    std::rewind(f);
    size_t n = std::fread(&s[0], 1, s.size(), f);
    std::fclose(f);
    s.resize(n);
    return s;
}

class Reader
{
public:
    explicit Reader(std::string const &path) : text_(readWholeFile(path)) {}
    IddFile read();

private:
    void readLine(bool withAttributes);
    void attribute(int pos, bool withAttributes);
    void limitOrDefault(std::string_view line); // \minimum, \maximum, \default, \units, \autosizable...
    void applyTo(IddField &f, bool last);
    void object(std::string_view proposedName, int pos);
    void check(IddObject const &o, bool &bad);
    void severe(std::string const &s) { out_.messages.push_back("S " + s); }
    void warning(std::string const &s) { out_.messages.push_back("W " + s); }
    void more(std::string const &s) { out_.messages.push_back("C " + s); }
    std::string_view at(int first) const { return line_.size() >= size_t(first) ? line_.substr(first - 1) : std::string_view(); }
    int scan(int from, std::string_view set) const // position of the first character of set at or after from, up to length_
    {
        for (int i = from; i <= length_ && i <= int(line_.size()); ++i)
            if (set.find(line_[i - 1]) != std::string_view::npos) return i;
        return 0;
    }

    IddFile out_;
    std::string text_;
    size_t next_ = 0, start_ = 0;
    std::string_view line_;
    int length_ = 0; // up to and including the comment or attribute marker
    bool blank_ = false, eof_ = false;
    std::unordered_set<std::string> names_;

    // attribute state, which carries over from line to line as in the original program
    std::string fieldName_, replacement_, currentObject_;
    bool fieldSet_ = false, requiredField_ = false, requiredObject_ = false, uniqueObject_ = false, extensible_ = false, obsolete_ = false;
    int extensibleFields_ = 0, minFields_ = 0;
    bool isLimit_ = false, isDefault_ = false, isUnits_ = false, isAutosize_ = false, isAutocalculate_ = false, errors_ = false;
    int kind_ = 0;      // 1 >=, 2 >, 3 <=, 4 <, 5 default, 6 units, 7 autosize/autocalculate
    int level_ = 0;     // severity of the last problem
    std::string limitText_, value_;
    double limit_ = 0;
};

void Reader::readLine(bool withAttributes)
{
    start_ = next_;
    if (next_ >= text_.size()) { line_ = {}; length_ = 0; blank_ = false; eof_ = true; return; }
    size_t end = text_.find('\n', next_);
    if (end == std::string::npos) end = text_.size();
    size_t n = end - next_;
    if (n > 0 && text_[next_ + n - 1] == '\r') --n;
    if (n > MaxLine) n = MaxLine;
    for (size_t i = next_; i < next_ + n; ++i) if (text_[i] == '\t') text_[i] = ' ';
    line_ = std::string_view(text_).substr(next_, n);
    while (!line_.empty() && line_.back() == ' ') line_.remove_suffix(1);
    next_ = end + 1;
    blank_ = line_.empty();
    length_ = int(line_.size());
    size_t marker = line_.find_first_of("!\\");
    if (marker == std::string_view::npos) return;
    length_ = int(marker) + 1;
    if (line_.find_first_not_of(' ') == marker) blank_ = true;
    if (line_[marker] == '\\') attribute(length_, withAttributes);
}

void Reader::attribute(int pos, bool withAttributes)
{
    std::string_view a = at(pos);
    auto word = [&](std::string_view w) { return sameStart(a, w) && (a.size() == w.size() || a[w.size()] == ' '); };
    bool failed = false;
    fieldSet_ = sameStart(a, "\\field");
    if (fieldSet_) {
        std::string s = ltrim(a.substr(6));
        fieldName_ = rtrim(std::string_view(s).substr(0, s.find('!')));
    }
    if (sameStart(a, "\\required-field")) requiredField_ = true;
    if (sameStart(a, "\\required-object")) requiredObject_ = true;
    if (sameStart(a, "\\unique-object")) uniqueObject_ = true;
    if (sameStart(a, "\\extensible")) {
        extensible_ = true;
        if (a.size() < 12 || (a[11] != ':' && a[11] != '=')) throw std::runtime_error("Illegal definition for extensible object, should be \\extensible:<num>");
        std::string_view n = a.substr(12);
        extensibleFields_ = int(number(n.substr(0, n.find_first_of(" !")), failed));
        if (failed) severe("IP: IDD Illegal Number for \\extensible:<num>");
    }
    if (word("\\min-fields")) {
        std::string s = ltrim(a.substr(11));
        if (s.empty()) {
            severe("Need number for \\Min-Fields");
            failed = true;
            minFields_ = 0;
        } else {
            minFields_ = int(number(std::string_view(s).substr(0, s.find_first_of(" !")), failed));
            if (failed) severe("Illegal Number for \\Min-Fields");
        }
    }
    if (word("\\obsolete")) {
        size_t arrow = a.find("=>");
        if (arrow == std::string_view::npos) {
            severe("Need replacement object for \\Obsolete objects");
            failed = true;
        } else {
            std::string_view r = a.substr(arrow + 2);
            // the original keeps a leading blank here, which shows in its messages
            replacement_ = rtrim(r.substr(0, r.find('!')));
            obsolete_ = true;
        }
    }
    if (withAttributes) {
        isLimit_ = sameStart(a, "\\minimum") || sameStart(a, "\\maximum");
        isDefault_ = sameStart(a, "\\default");
        isAutosize_ = sameStart(a, "\\autos");
        isAutocalculate_ = sameStart(a, "\\autoc");
        isUnits_ = sameStart(a, "\\units") && !sameStart(a, "\\unitsbasedonfield");
        if (isLimit_ || isDefault_ || isAutosize_ || isAutocalculate_ || isUnits_) {
            limitOrDefault(a);
            if (isLimit_ && level_ > 0) { severe("Error in Minimum/Maximum designation -- invalid number=" + upper(a)); failed = true; }
            if (isDefault_ && level_ > 1) { more("Blank Default Field Encountered"); failed = true; }
            if (isAutosize_ && level_ > 0) { severe("Error in Autosize designation -- invalid number=" + upper(a)); failed = true; }
            if (isAutocalculate_ && level_ > 0) { severe("Error in Autocalculate designation -- invalid number=" + upper(a)); failed = true; }
            if (isUnits_ && level_ > 1) more("Blank units occurred in object=" + currentObject_);
        }
        if (failed) errors_ = true;
    }
}

void Reader::limitOrDefault(std::string_view a)
{
    level_ = 0;
    size_t pos = a.find(' ');
    if (pos == std::string_view::npos) pos = a.size();
    if (sameStart(a, "\\min")) {
        size_t p = a.find('>');
        kind_ = p == std::string_view::npos ? 1 : 2;
        limitText_ = kind_ == 1 ? ">=" : ">";
        if (kind_ == 2) pos = p + 1;
    } else if (sameStart(a, "\\max")) {
        size_t p = a.find('<');
        kind_ = p == std::string_view::npos ? 3 : 4;
        limitText_ = kind_ == 3 ? "<=" : "<";
        if (kind_ == 4) pos = p + 1;
    } else {
        kind_ = sameStart(a, "\\def") ? 5 : sameStart(a, "\\uni") ? 6 : 7;
        limitText_.clear();
    }
    std::string s = ltrim(a.substr(pos));
    if (s.empty()) {
        if (kind_ < 6) { severe("Min/Max/Default field cannot be blank -- must have value"); level_ = 2; }
        else if (kind_ == 6) { warning("Units Field Blank -- should have value"); level_ = 2; }
        else limit_ = -99999.0;
        return;
    }
    size_t end = s.find_first_of(" !");
    std::string token = s.substr(0, end == std::string::npos ? end : end + 1);
    limitText_ = cut(limitText_ + rtrim(token), MaxShort);
    bool bad;
    limit_ = number(token, bad);
    if (bad) level_ = 1;
    value_ = rtrim(std::string_view(s).substr(0, s.find('!')));
    if (value_.empty()) {
        if (kind_ == 7) limit_ = -99999.0;
        else if (kind_ != 6) { severe("Min/Max/Default field cannot be blank -- must have value"); level_ = 2; }
        else { warning("Units Field blank -- should have value"); level_ = 2; }
    }
}

// Applies the attributes on the current line to the field they follow.
void Reader::applyTo(IddField &f, bool last)
{
    if (isDefault_) { f.defaultValue = cut(value_, f.alpha ? MaxFieldName : MaxShort); f.hasDefault = true; }
    if (f.alpha && !last) return;
    if (isLimit_) {
        f.hasRange = true;
        if (kind_ <= 2) { f.lowKind = kind_; f.lowText = limitText_; f.low = limit_; }
        else { f.highKind = kind_ - 2; f.highText = limitText_; f.high = limit_; }
    }
    if (f.alpha) return;
    if (isUnits_) f.units = cut(value_, MaxShort);
    if (isAutosize_) f.autosize = true;
    if (isAutocalculate_) f.autocalculate = true;
}

void Reader::object(std::string_view proposedName, int pos)
{
    IddObject o;
    o.name = ltrim(proposedName);
    bool bad = false;
    if (o.name.empty()) { severe("IP: IDD Object name is blank."); bad = true; }
    else if (names_.count(upper(o.name))) { severe("Already an Object called " + o.name + ". This definition ignored."); bad = true; }
    currentObject_ = o.name;
    isLimit_ = isDefault_ = isUnits_ = isAutosize_ = isAutocalculate_ = errors_ = false;
    obsolete_ = uniqueObject_ = requiredObject_ = extensible_ = false;
    minFields_ = extensibleFields_ = 0;
    int nAlpha = 0;
    IddField beforeFirst; // attributes seen before any field are ignored

    bool done = false;
    auto finishField = [&] {
        if (errors_) { bad = true; errors_ = false; }
        if (requiredField_ && !o.fields.empty()) { o.fields.back().required = true; minFields_ = std::max(int(o.fields.size()), minFields_); }
    };
    while (!eof_ && !done) {
        if (pos > length_) { readLine(false); pos = 1; continue; }
        int letter = scan(pos, "ANan");
        if (letter == 0) {
            readLine(true);
            pos = 1;
            applyTo(o.fields.empty() ? beforeFirst : o.fields.back(), false);
            finishField();
            continue;
        }
        requiredField_ = false;
        o.fields.emplace_back();
        IddField &f = o.fields.back();
        f.alpha = upperChar(line_[letter - 1]) == 'A';
        if (fieldSet_) f.name = cut(fieldName_, MaxFieldName);
        if (f.alpha && ++nAlpha == 1 && upper(fieldName_).find("NAME") != std::string::npos) o.named = true;
        pos = letter + 1;
        int separator = scan(pos, ",;");
        if (separator == 0) { readLine(false); pos = 1; continue; }
        if (line_[separator - 1] == ';') done = true;
        pos = separator + 1;
    }
    // attributes after the last field, up to the next object
    do {
        if (eof_) break;
        readLine(true);
        if (!o.fields.empty()) applyTo(o.fields.back(), true);
        if (errors_) { bad = true; errors_ = false; }
    } while (blank_ && !eof_);
    if (!eof_ && !blank_) next_ = start_; // read this line again as the start of the next object
    if (requiredField_ && !o.fields.empty()) { o.fields.back().required = true; minFields_ = std::max(int(o.fields.size()), minFields_); }

    o.minFields = minFields_;
    if (obsolete_) o.obsolete = replacement_;
    o.required = requiredObject_;
    o.unique = uniqueObject_;
    o.extensible = extensible_ ? extensibleFields_ : 0;
    check(o, bad);
    if (bad) {
        more("Errors occured in ObjectDefinition for Class=" + o.name + ", Object not available for IDF processing.");
    } else {
        names_.insert(upper(o.name));
        out_.objects.push_back(std::move(o));
    }
}

// A definition whose limits or defaults contradict each other is rejected.
void Reader::check(IddObject const &o, bool &bad)
{
    for (size_t i = 0; i < o.fields.size(); ++i) {
        IddField const &f = o.fields[i];
        if (f.alpha) continue;
        std::string const fieldNumber = std::to_string(i + 1);
        if (f.hasRange && f.lowKind && f.highKind) {
            bool conflict = f.lowKind == 1 && f.highKind == 1 ? f.low > f.high
                          : f.lowKind == 1                    ? f.low == f.high || f.high - DBL_MIN < f.low
                          : f.highKind == 1                   ? f.low + DBL_MIN > f.high || f.high == f.low
                                                              : f.low + DBL_MIN == f.high || f.high - DBL_MIN == f.low;
            if (conflict) { severe("Field #" + fieldNumber + " conflict in Min/Max specifications/values, in class=" + o.name); bad = true; }
        }
        if (f.hasDefault) {
            if (f.autosize && same(f.defaultValue, "autosize")) continue;
            if (f.autocalculate && same(f.defaultValue, "autocalculate")) continue;
            bool wrong = false;
            double v = number(f.defaultValue, wrong);
            if ((f.lowKind == 1 && v < f.low) || (f.lowKind == 2 && v <= f.low) || (f.highKind == 1 && v > f.high) || (f.highKind == 2 && v >= f.high)) wrong = true;
            if (wrong) {
                // the original only knows the field number of fields that have limits
                severe("Field #" + (f.hasRange ? fieldNumber : std::string("0")) + " default is invalid for Min/Max values, in class=" + o.name);
                bad = true;
            }
        }
    }
}

IddFile Reader::read()
{
    while (!eof_) {
        readLine(false);
        if (blank_ || eof_) continue;
        int pos = scan(1, ",;");
        if (pos == 0) { severe(", or ; expected on this line"); continue; }
        if (line_[pos - 1] == ';') {
            std::string name = ltrim(line_.substr(0, pos - 1));
            bool known = false;
            for (auto &s : out_.sections) known = known || same(s, name);
            if (known) severe(" Already a Section called " + name + ". This definition ignored.");
            else if (name.empty()) severe("Blank Sections not allowed.  Review audit.out file.");
            else out_.sections.push_back(name);
        } else {
            object(line_.substr(0, pos - 1), pos);
        }
    }
    return std::move(out_);
}
} // namespace

IddFile readIdd(std::string const &path) { return Reader(path).read(); }
