#include "IdfWriter.h"
#include "Numbers.h"
#include <unordered_map>

static constexpr size_t NameColumn = 29; // field names start in column 30, or later after a long value

// Adds "!- name {units}" to the line that starts at text[start], and ends the line.
void IdfWriter::finishLine(size_t start, std::string_view fieldName, std::string_view units, const char *separator)
{
    size_t length = text.size() - start;
    if (length > NameColumn) text += separator;
    else {
        text.append(NameColumn - length, ' ');
        text += "!- ";
    }
    text += fieldName;
    while (text.back() == ' ') text.pop_back();
    if (!units.empty()) {
        text += " {";
        text += units;
        text += '}';
    }
    if (text.size() - start > size_t(MaxFieldLength)) text.resize(start + MaxFieldLength);
    while (text.size() > start && text.back() == ' ') text.pop_back();
    text += '\n';
}

void IdfWriter::fields(const char *indent, int first, int last, bool complete, Fields const &f, ObjectDefinition const &d, bool names, bool namesKnown)
{
    for (int i = first; i <= last; ++i) {
        size_t start = text.size();
        text += indent;
        text += f.get(i).sv();
        text += complete && i == last ? ';' : ',';
        if (!names) {
            if (text.size() - start > size_t(MaxFieldLength)) text.resize(start + MaxFieldLength);
            text += '\n';
        } else if (!namesKnown) finishLine(start, "", "");
        else if (d.has(i)) finishLine(start, d.name(i), options.units ? d.units(i).sv() : std::string_view());
        else finishLine(start, "Extended Field", "");
    }
}

void IdfWriter::object(std::string_view name, int nFields, Fields const &f, ObjectDefinition const &d)
{
    text += "  ";
    text += rtrim(name);
    text += ",\n";
    fields("    ", 1, nFields, true, f, d, options.fieldNames, true);
    text += '\n';
}

void IdfWriter::objectAsComments(std::string_view name, int nFields, Fields const &f, ObjectDefinition const &d, bool namesKnown)
{
    line("!  " + rtrim(name) + ",");
    fields("!    ", 1, nFields, true, f, d, true, namesKnown);
    text += '\n';
}

void IdfWriter::partial(std::string_view name, int nFields, Fields const &f, ObjectDefinition const &d)
{
    text += "  ";
    text += rtrim(name);
    text += ",\n";
    fields("    ", 1, nFields, false, f, d, options.fieldNames, true);
}

void IdfWriter::singleLine(std::string_view name, int nFields, Fields const &f)
{
    text += "  ";
    text += rtrim(name);
    text += ',';
    for (int i = 1; i <= nFields; ++i) {
        text += f.get(i).sv();
        text += i < nFields ? ',' : ';';
    }
    text += "\n\n";
}

// name, ..., number of vertices, x1,y1,z1, x2,y2,z2, ...
void IdfWriter::vertices(std::string_view name, int countField, int nFields, Fields &f, ObjectDefinition const &d, Messages &messages)
{
    int count = (nFields - countField) / 3;
    if (!f[countField].empty() && !same(f[countField], "AUTOCALCULATE")) {
        bool wrong;
        double typed = number(f[countField], wrong);
        if (wrong) {
            f[countField] = "Autocalculate";
            messages.warning("For " + rtrim(name) + " named '" + f[1].str() + "', Number of vertices is not a number, defaulting to Autocalculate (N=" +
                             std::to_string(count) + ")");
        } else {
            count = static_cast<int>(typed);
            f[countField] = std::to_string(count);
        }
    }
    partial(name, countField, f, d);
    for (int v = 1; v <= count; ++v) {
        int i = countField + 1 + (v - 1) * 3;
        text += "    ";
        text += f.get(i).sv();
        text += ',';
        text += f.get(i + 1).sv();
        text += ',';
        text += f.get(i + 2).sv();
        text += v < count ? ',' : ';';
        if (options.fieldNames) {
            text += "  !- X,Y,Z ==> Vertex " + std::to_string(v);
            std::string_view units = options.units ? d.units(i).sv() : std::string_view();
            if (!units.empty()) {
                text += " {";
                text += units;
                text += '}';
            }
        }
        text += '\n';
    }
    text += '\n';
}

void IdfWriter::compactSchedule(std::string_view name, int nFields, Fields const &f, ObjectDefinition const &d)
{
    bool cutShort = false;
    partial(name, 2, f, d);
    for (int i = 3; i <= nFields;) {
        size_t start = text.size();
        bool until = sameStart(f.get(i), "Until");
        text += "    ";
        text += f.get(i).sv();
        if (until) { // the time and the value go on the same line
            text += ',';
            text += f.get(i + 1).sv();
            cutShort = cutShort || i == nFields;
        }
        text += i >= nFields - (until ? 1 : 0) ? ';' : ',';
        if (options.fieldNames) finishLine(start, d.has(i) ? d.name(i) : "Extended Field", "", " !- ");
        else text += '\n';
        i += until ? 2 : 1;
    }
    text += '\n';
    if (cutShort) preprocessorMessage("Warning", "Compact Schedule object=\"" + f.get(1) + "\" terminated early.  Check for accuracy.");
}

// The first nNamed fields one per line, then rows of numbers without names.
void IdfWriter::valueTable(std::string_view name, int nNamed, int perLine, int nFields, Fields const &f, ObjectDefinition const &d)
{
    partial(name, nNamed, f, d);
    for (int i = nNamed + 1; i <= nFields; i += perLine) {
        int last = std::min(i + perLine - 1, nFields);
        size_t start = text.size();
        text += "    ";
        for (int k = i; k <= last; ++k) {
            text += f.get(k).sv();
            text += k < last ? "," : last < nFields ? "," : ";";
        }
        if (text.size() - start > size_t(MaxFieldLength)) text.resize(start + MaxFieldLength);
        text += '\n';
    }
    text += '\n';
}

namespace {
enum class Layout { Building, OldAlgorithm, SingleLine, OutputVariable, Vertices, CompactSchedule, Table };
struct Special { Layout layout; int a = 0, b = 0; };
using SpecialObjects = std::unordered_map<std::string, Special>;

// Objects with a layout of their own before version 3.0 ...
SpecialObjects const oldNames = {
    {"BUILDING", {Layout::Building}},
    {"SOLUTION ALGORITHM", {Layout::OldAlgorithm, 1}},
    {"OUTSIDE CONVECTION ALGORITHM", {Layout::OldAlgorithm, 2}},
    {"INSIDE CONVECTION ALGORITHM", {Layout::OldAlgorithm, 2}},
    {"REPORT VARIABLE", {Layout::OutputVariable}},
    {"SURFACE:HEATTRANSFER", {Layout::Vertices, 10}},
    {"SURFACE:HEATTRANSFER:SUB", {Layout::Vertices, 10}},
    {"SURFACE:SHADING:DETACHED", {Layout::Vertices, 3}},
    {"SURFACE:SHADING:DETACHED:FIXED", {Layout::Vertices, 3}},
    {"SURFACE:SHADING:DETACHED:BUILDING", {Layout::Vertices, 3}},
    {"SURFACE:SHADING:ATTACHED", {Layout::Vertices, 4}},
    {"WINDOWGLASSSPECTRALDATA", {Layout::Table, 1, 4}},
    {"FLUIDPROPERTYTEMPERATURES", {Layout::Table, 1, 7}},
    {"FLUIDPROPERTYSATURATED", {Layout::Table, 4, 7}},
    {"FLUIDPROPERTYSUPERHEATED", {Layout::Table, 4, 7}},
    {"FLUIDPROPERTYCONCENTRATION", {Layout::Table, 4, 7}},
};

// ... and since then.  The number of vertices of some surfaces moved in 9.0 and 9.6, see specialObject.
SpecialObjects const newNames = {
    {"VERSION", {Layout::SingleLine}},
    {"SURFACECONVECTIONALGORITHM:INSIDE", {Layout::SingleLine}},
    {"SURFACECONVECTIONALGORITHM:OUTSIDE", {Layout::SingleLine}},
    {"HEATBALANCEALGORITHM", {Layout::SingleLine}},
    {"ZONECAPACITANCEMULTIPLIER", {Layout::SingleLine}},
    {"TIMESTEP", {Layout::SingleLine}},
    {"SITE:GROUNDTEMPERATURE:BUILDINGSURFACE", {Layout::SingleLine}},
    {"SITE:GROUNDTEMPERATURE:FCFACTORMETHOD", {Layout::SingleLine}},
    {"SITE:GROUNDTEMPERATURE:SHALLOW", {Layout::SingleLine}},
    {"SITE:GROUNDTEMPERATURE:DEEP", {Layout::SingleLine}},
    {"SITE:GROUNDREFLECTANCE", {Layout::SingleLine}},
    {"OUTPUT:METER", {Layout::SingleLine}},
    {"OUTPUT:METER:METERFILEONLY", {Layout::SingleLine}},
    {"OUTPUT:METER:CUMULATIVE", {Layout::SingleLine}},
    {"OUTPUT:METER:CUMULATIVE:METERFILEONLY", {Layout::SingleLine}},
    {"OUTPUT:VARIABLEDICTIONARY", {Layout::SingleLine}},
    {"OUTPUT:SURFACES:LIST", {Layout::SingleLine}},
    {"OUTPUT:SURFACES:DRAWING", {Layout::SingleLine}},
    {"OUTPUT:SCHEDULES", {Layout::SingleLine}},
    {"OUTPUT:CONSTRUCTIONS", {Layout::SingleLine}},
    {"SCHEDULE:CONSTANT", {Layout::SingleLine}},
    {"SCHEDULE:COMPACT", {Layout::CompactSchedule}},
    {"OUTPUT:VARIABLE", {Layout::OutputVariable}},
    {"BUILDINGSURFACE:DETAILED", {Layout::Vertices, 10, 960}},
    {"FENESTRATIONSURFACE:DETAILED", {Layout::Vertices, 10, -900}},
    {"WALL:DETAILED", {Layout::Vertices, 9, 960}},
    {"ROOFCEILING:DETAILED", {Layout::Vertices, 9, 960}},
    {"FLOOR:DETAILED", {Layout::Vertices, 9, 960}},
    {"SHADING:SITE:DETAILED", {Layout::Vertices, 3}},
    {"SHADING:BUILDING:DETAILED", {Layout::Vertices, 3}},
    {"SHADING:ZONE:DETAILED", {Layout::Vertices, 4}},
    {"MATERIALPROPERTY:GLAZINGSPECTRALDATA", {Layout::Table, 1, 4}},
    {"FLUIDPROPERTIES:TEMPERATURES", {Layout::Table, 1, 7}},
    {"FLUIDPROPERTIES:SATURATED", {Layout::Table, 4, 7}},
    {"FLUIDPROPERTIES:SUPERHEATED", {Layout::Table, 4, 7}},
    {"FLUIDPROPERTIES:CONCENTRATION", {Layout::Table, 4, 7}},
};
} // namespace

bool IdfWriter::specialObject(std::string_view name, int nFields, Fields &f, ObjectDefinition const &d, Messages &messages)
{
    SpecialObjects const &special = options.version < 300 ? oldNames : newNames;
    auto it = special.find(upper(name));
    if (it == special.end()) return false;
    Special const &s = it->second;
    switch (s.layout) {
    case Layout::Building: // numbers used to stand for words
        if (f[3] == "1") f[3] = "Country";
        if (f[3] == "2") f[3] = "Suburbs";
        if (f[3] == "3") f[3] = "City";
        if (f[6] == "-1") f[6] = "MinimalShadowing";
        if (f[6] == "0") f[6] = "FullExterior";
        if (f[6] == "1") f[6] = "FullInteriorAndExterior";
        if (nFields == 8 && (same(f[8], "YES") || same(f[8], "NO"))) {
            if (same(f[8], "YES")) f[6] = f[6] + "WithReflections";
            f[8] = "";
            nFields = 7;
        }
        object(name, nFields, f, d);
        break;
    case Layout::OldAlgorithm:
        if (s.a == 1) {
            if (f[1] == "0" || same(f[1], "DEFAULT")) f[1] = "CTF";
            if (f[1] == "2") f[1] = "EMPD";
            if (f[1] == "3") f[1] = "MTF";
        } else {
            if (f[1] == "0") f[1] = "Simple";
            if (f[1] == "1") f[1] = "Detailed";
        }
        singleLine(name, nFields, f);
        break;
    case Layout::SingleLine:
        singleLine(name, nFields, f);
        break;
    case Layout::OutputVariable:
        if (f[1].empty()) f[1] = "*";
        singleLine(name, nFields, f);
        break;
    case Layout::Vertices: {
        int countField = s.a;
        if (s.b > 0 && options.version >= s.b) ++countField;  // a field was added in front of it in that version
        if (s.b < 0 && options.version >= -s.b) --countField; // a field was removed
        vertices(rtrim(name) == "SURFACE:SHADING:DETACHED" ? "SURFACE:SHADING:DETACHED:FIXED" : name, countField, nFields, f, d, messages);
        break;
    }
    case Layout::CompactSchedule:
        compactSchedule(name, nFields, f, d);
        break;
    case Layout::Table:
        valueTable(name, s.a, s.b, nFields, f, d);
        break;
    }
    return true;
}

// The message is split into fields of up to 95 characters, without breaking words or quoted text.
void IdfWriter::preprocessorMessage(std::string_view severity, std::string_view message)
{
    constexpr int PerLine = 95;
    if (options.version >= 300) line(" Output:PreprocessorMessage," + options.program + "," + rtrim(severity) + ",");
    else line("Preprocessor Message," + options.program + "," + rtrim(severity) + ",");

    std::string m = rtrim(cut(message, 1000));
    for (char &c : m) if (c == ',' || c == ';') c = '.';
    int length = static_cast<int>(m.size());
    auto at = [&m, length](int i) { return i >= 1 && i <= length ? m[i - 1] : ' '; };
    auto piece = [&](int first, int last, char mark) { text += m.substr(first - 1, std::max(0, std::min(last, length) - first + 1)); text += mark; text += '\n'; };

    int start = 1, end = start + PerLine;
    if (end > length) {
        piece(start, length, ';');
        return;
    }
    while (true) {
        while (at(end) != ' ') {
            if (--end == start) {
                end = std::min(start + PerLine, length);
                break;
            }
        }
        if (end < length) {
            int quote1 = find(sub(m, start, length), "\"");
            if (quote1 > 0) {
                int quote2 = start + quote1 <= end ? find(sub(m, start + quote1 + 1, length), "\"") : 0;
                if (start + quote1 - 1 <= end && start + quote1 + quote2 > end) end = start + quote1 - 2;
                else end = start + quote1 + quote2;
            }
        }
        piece(start, end, end < length ? ',' : ';');
        start = end + 1;
        end = start + PerLine;
        if (start > length) break;
        if (end > length) end = length;
        if (end - start + 1 <= PerLine) {
            piece(start, end, ';');
            break;
        }
    }
}
