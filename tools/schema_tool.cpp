// Maintains data/schema.txt, the readable list of every object in every EnergyPlus version.
//
//   schema_tool import data/schema.txt 27.1.0 path/to/Energy+.idd   add or replace one version
//   schema_tool compile data/schema.txt output.cpp                  used by the build
//
// Each distinct definition of an object appears once, with the versions that use it.  Two versions of
// the same object are listed one after the other, so the file shows what changed.
#include "../src/core/Schema.h"
#include "../src/core/Text.h"
#include "IddFile.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace {
struct Definition
{
    IddObject object;
    std::map<int, int> positions; // version index -> position in that version's .idd
};
struct Book
{
    std::vector<std::string> versions; // in order
    std::map<std::string, std::vector<std::string>> sections;
    std::map<std::string, std::vector<Definition>> objects; // by upper-case name
};

std::vector<int> versionNumbers(std::string const &v)
{
    std::vector<int> r;
    std::stringstream s(v);
    for (std::string part; std::getline(s, part, '.');) r.push_back(std::atoi(part.c_str()));
    return r;
}

// ---- writing and reading the text form ----
std::string number17(double v) { char s[40]; std::snprintf(s, sizeof s, "%.17g", v); return s; }

void write(Book const &book, std::string const &path)
{
    std::ofstream f(path, std::ios::binary);
    f << "# Objects of every EnergyPlus version.  Maintained with schema_tool; see README.md.\n"
         "#   object <name>     then one line per field:  A (text) or N (number), name, and its attributes\n"
         "#   in <version>=<position in that version's Energy+.idd> ...\n";
    for (auto &v : book.versions) {
        f << "version " << v;
        auto it = book.sections.find(v);
        if (it != book.sections.end()) for (auto &s : it->second) f << "\t" << s;
        f << "\n";
    }
    for (auto &entry : book.objects) {
        for (auto &d : entry.second) {
            IddObject const &o = d.object;
            f << "\nobject " << o.name << "\n in";
            for (auto &p : d.positions) f << " " << book.versions[p.first] << "=" << p.second;
            f << "\n";
            if (o.minFields) f << " min-fields " << o.minFields << "\n";
            if (o.extensible) f << " extensible " << o.extensible << "\n";
            if (o.named) f << " named\n";
            if (o.unique) f << " unique\n";
            if (o.required) f << " required\n";
            if (!o.obsolete.empty()) f << " obsolete" << o.obsolete << "\n";
            for (auto &x : o.fields) {
                f << (x.alpha ? "  A " : "  N ") << x.name;
                if (!x.units.empty()) f << "\t{" << x.units << "}";
                if (x.required) f << "\trequired";
                if (!x.defaultValue.empty()) f << "\tdefault " << x.defaultValue;
                if (x.lowKind) f << "\tlow " << x.lowKind << " " << x.lowText << (number17(x.low) == x.lowText.substr(3 - x.lowKind) ? "" : "\tlowvalue " + number17(x.low));
                if (x.highKind) f << "\thigh " << x.highKind << " " << x.highText << (number17(x.high) == x.highText.substr(3 - x.highKind) ? "" : "\thighvalue " + number17(x.high));
                if (x.autosize) f << "\tautosizable";
                if (x.autocalculate) f << "\tautocalculatable";
                f << "\n";
            }
        }
    }
}

bool take(std::string const &s, char const *word, std::string &rest)
{
    size_t n = std::strlen(word);
    if (s.compare(0, n, word) != 0) return false;
    rest = s.substr(n);
    return true;
}
std::vector<std::string> split(std::string const &s, char separator)
{
    std::vector<std::string> r;
    std::stringstream in(s);
    for (std::string part; std::getline(in, part, separator);) r.push_back(part);
    return r;
}

Book read(std::string const &path)
{
    Book book;
    std::ifstream f(path, std::ios::binary);
    if (!f) return book;
    std::map<std::string, int> versionIndex;
    Definition d;
    auto finish = [&] {
        if (!d.object.name.empty()) book.objects[upper(d.object.name)].push_back(d);
        d = Definition();
    };
    std::string line, rest;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        if (take(line, "version ", rest)) {
            auto parts = split(rest, '\t');
            versionIndex[parts[0]] = int(book.versions.size());
            book.versions.push_back(parts[0]);
            book.sections[parts[0]].assign(parts.begin() + 1, parts.end());
        } else if (take(line, "object ", rest)) {
            finish();
            d.object.name = rest;
        } else if (take(line, " in ", rest)) {
            for (auto &p : split(rest, ' ')) {
                size_t e = p.find('=');
                d.positions[versionIndex.at(p.substr(0, e))] = std::atoi(p.c_str() + e + 1);
            }
        } else if (take(line, " min-fields ", rest)) d.object.minFields = std::atoi(rest.c_str());
        else if (take(line, " extensible ", rest)) d.object.extensible = std::atoi(rest.c_str());
        else if (line == " named") d.object.named = true;
        else if (line == " unique") d.object.unique = true;
        else if (line == " required") d.object.required = true;
        else if (take(line, " obsolete", rest)) d.object.obsolete = rest;
        else if (line.compare(0, 4, "  A ") == 0 || line.compare(0, 4, "  N ") == 0) {
            IddField x;
            x.alpha = line[2] == 'A';
            auto parts = split(line.substr(4), '\t');
            if (!parts.empty()) x.name = parts[0];
            for (size_t i = 1; i < parts.size(); ++i) {
                std::string const &p = parts[i];
                if (p[0] == '{') x.units = p.substr(1, p.size() - 2);
                else if (p == "required") x.required = true;
                else if (p == "autosizable") x.autosize = true;
                else if (p == "autocalculatable") x.autocalculate = true;
                else if (take(p, "default ", rest)) x.defaultValue = rest;
                else if (take(p, "lowvalue ", rest)) x.low = std::strtod(rest.c_str(), nullptr);
                else if (take(p, "highvalue ", rest)) x.high = std::strtod(rest.c_str(), nullptr);
                else if (take(p, "low ", rest)) { x.lowKind = rest[0] - '0'; x.lowText = rest.substr(2); x.low = std::strtod(x.lowText.c_str() + 3 - x.lowKind, nullptr); }
                else if (take(p, "high ", rest)) { x.highKind = rest[0] - '0'; x.highText = rest.substr(2); x.high = std::strtod(x.highText.c_str() + 3 - x.highKind, nullptr); }
                else throw std::runtime_error("Not understood in " + path + ": " + line);
            }
            d.object.fields.push_back(std::move(x));
        } else throw std::runtime_error("Not understood in " + path + ": " + line);
    }
    finish();
    return book;
}

// ---- adding a version ----
void import(Book &book, std::string const &version, std::string const &iddPath)
{
    IddFile idd = readIdd(iddPath);
    if (!idd.messages.empty()) {
        for (auto &m : idd.messages) std::cerr << m << "\n";
        throw std::runtime_error(iddPath + " has problems; fix them first");
    }
    auto it = std::find(book.versions.begin(), book.versions.end(), version);
    int index = int(it - book.versions.begin());
    if (it == book.versions.end()) {
        while (index > 0 && versionNumbers(version) < versionNumbers(book.versions[index - 1])) --index;
        book.versions.insert(book.versions.begin() + index, version);
        for (auto &entry : book.objects)
            for (auto &d : entry.second) {
                std::map<int, int> moved;
                for (auto &p : d.positions) moved[p.first + (p.first >= index)] = p.second;
                d.positions.swap(moved);
            }
    } else {
        for (auto &entry : book.objects) for (auto &d : entry.second) d.positions.erase(index);
    }
    book.sections[version] = idd.sections;
    int position = 0;
    for (auto &o : idd.objects) {
        ++position;
        for (auto &x : o.fields) for (char &c : x.name) if (c == '\t') c = ' ';
        auto &definitions = book.objects[upper(o.name)];
        auto same = std::find_if(definitions.begin(), definitions.end(), [&](Definition const &d) { return d.object == o; });
        if (same == definitions.end()) { definitions.push_back({o, {}}); same = definitions.end() - 1; }
        same->positions[index] = position;
    }
    for (auto e = book.objects.begin(); e != book.objects.end();) {
        auto &d = e->second;
        d.erase(std::remove_if(d.begin(), d.end(), [](Definition const &x) { return x.positions.empty(); }), d.end());
        std::stable_sort(d.begin(), d.end(), [](Definition const &a, Definition const &b) { return a.positions.begin()->first < b.positions.begin()->first; });
        e = d.empty() ? book.objects.erase(e) : std::next(e);
    }
}

// ---- compiling to the table used by the program (see Schema.h) ----
class Compiler
{
public:
    void compile(Book const &book, std::string const &path);

private:
    uint32_t string(std::string const &s)
    {
        auto it = known_.find(s);
        if (it != known_.end()) return it->second;
        uint32_t offset = uint32_t(strings_.size() / 2);
        uint16_t n = uint16_t(s.size());
        strings_.append(reinterpret_cast<char const *>(&n), 2).append(s);
        if (strings_.size() % 2) strings_ += '\0';
        return known_[s] = offset;
    }
    template <class T> static uint32_t unique(std::vector<T> &all, std::map<std::string, uint32_t> &seen, T const &item)
    {
        std::string key(reinterpret_cast<char const *>(&item), sizeof item);
        auto it = seen.find(key);
        if (it != seen.end()) return it->second;
        all.push_back(item);
        return seen[key] = uint32_t(all.size() - 1);
    }
    template <class T> uint32_t append(std::vector<T> const &v) { return append(v.data(), v.size() * sizeof(T)); }
    uint32_t append(void const *p, size_t n)
    {
        while (out_.size() % 8) out_ += '\0';
        uint32_t offset = uint32_t(out_.size());
        out_.append(static_cast<char const *>(p), n);
        return offset;
    }

    std::string out_, strings_;
    std::unordered_map<std::string, uint32_t> known_;
};

void Compiler::compile(Book const &book, std::string const &path)
{
    std::vector<SchemaObject> objects;
    std::vector<SchemaField> fields;
    std::vector<SchemaRange> ranges(1);
    std::vector<uint32_t> index;
    std::map<std::string, uint32_t> seenFields, seenRanges, seenLists;
    std::memset(&ranges[0], 0, sizeof ranges[0]);
    string("");
    size_t n = book.versions.size();
    std::vector<std::vector<uint32_t>> sorted(n);
    std::vector<std::map<int, uint32_t>> ordered(n);

    for (auto &entry : book.objects) {
        for (auto &d : entry.second) {
            std::vector<uint32_t> list;
            for (auto &x : d.object.fields) {
                SchemaField f;
                std::memset(&f, 0, sizeof f);
                f.name = string(x.name);
                f.defaultValue = string(x.defaultValue);
                f.units = string(x.units);
                f.flags = uint8_t((x.alpha ? SchemaField::Alpha : 0) | (x.required ? SchemaField::Required : 0) | (x.autosize ? SchemaField::AutoSize : 0) | (x.autocalculate ? SchemaField::AutoCalculate : 0));
                if (x.lowKind || x.highKind) {
                    SchemaRange r;
                    std::memset(&r, 0, sizeof r);
                    r.low = x.low; r.high = x.high;
                    r.lowText = string(x.lowText); r.highText = string(x.highText);
                    r.lowKind = uint8_t(x.lowKind); r.highKind = uint8_t(x.highKind);
                    f.range = unique(ranges, seenRanges, r);
                }
                list.push_back(unique(fields, seenFields, f));
            }
            SchemaObject o;
            std::memset(&o, 0, sizeof o);
            o.name = string(d.object.name);
            o.obsolete = string(d.object.obsolete);
            std::string key(reinterpret_cast<char const *>(list.data()), list.size() * 4);
            auto it = seenLists.find(key);
            if (it == seenLists.end()) {
                it = seenLists.emplace(key, uint32_t(index.size())).first;
                index.insert(index.end(), list.begin(), list.end());
            }
            o.firstField = it->second;
            o.nFields = uint16_t(list.size());
            o.minFields = uint16_t(d.object.minFields);
            o.extensible = uint16_t(d.object.extensible);
            o.flags = uint8_t((d.object.named ? SchemaObject::Named : 0) | (d.object.unique ? SchemaObject::Unique : 0) | (d.object.required ? SchemaObject::Required : 0));
            for (auto &p : d.positions) {
                sorted[p.first].push_back(uint32_t(objects.size()));
                ordered[p.first][p.second] = uint32_t(objects.size());
            }
            objects.push_back(o);
        }
    }
    std::vector<SchemaVersion> versions;
    for (size_t i = 0; i < n; ++i) {
        SchemaVersion v;
        std::memset(&v, 0, sizeof v);
        v.name = string(book.versions[i]);
        v.nObjects = uint32_t(sorted[i].size());
        v.firstObject = uint32_t(index.size());
        index.insert(index.end(), sorted[i].begin(), sorted[i].end());
        v.firstInOrder = uint32_t(index.size());
        for (auto &p : ordered[i]) index.push_back(p.second);
        auto &sections = book.sections.at(book.versions[i]);
        v.firstSection = uint32_t(index.size());
        v.nSections = uint32_t(sections.size());
        for (auto &s : sections) index.push_back(string(s));
        versions.push_back(v);
    }

    SchemaHeader h;
    std::memset(&h, 0, sizeof h);
    std::memcpy(h.magic, "IDFSCHEM", 8);
    append(&h, sizeof h);
    h.nVersions = uint32_t(versions.size());
    h.nObjects = uint32_t(objects.size());
    h.versions = append(versions);
    h.objects = append(objects);
    h.fields = append(fields);
    h.ranges = append(ranges);
    h.index = append(index);
    h.strings = append(strings_.data(), strings_.size());
    append(nullptr, 0);
    std::memcpy(&out_[0], &h, sizeof h);

    std::string code = "// Generated from data/schema.txt by schema_tool.\n#include <cstdint>\nextern \"C\" uint64_t const schemaTable[];\nuint64_t const schemaTable[] = {";
    char s[32];
    for (size_t i = 0; i < out_.size(); i += 8) {
        uint64_t v;
        std::memcpy(&v, &out_[i], 8);
        std::snprintf(s, sizeof s, i % 128 ? "0x%llx," : "\n0x%llx,", static_cast<unsigned long long>(v));
        code += s;
    }
    code += "\n};\n";
    std::ofstream(path, std::ios::binary) << code;
    std::cout << "schema: " << n << " versions, " << objects.size() << " object definitions, " << out_.size() / 1024 << " KB\n";
}
} // namespace

int main(int argc, char **argv)
{
    try {
        std::string command = argc > 1 ? argv[1] : "";
        if (command == "import" && argc >= 5 && argc % 2 == 1) {
            Book book = read(argv[2]);
            for (int i = 3; i + 1 < argc; i += 2) import(book, argv[i], argv[i + 1]);
            write(book, argv[2]);
        } else if (command == "compile" && argc == 4) {
            Compiler().compile(read(argv[2]), argv[3]);
        } else {
            std::cerr << "usage: schema_tool import data/schema.txt <version> <Energy+.idd> [...]\n       schema_tool compile data/schema.txt <output.cpp>\n";
            return 2;
        }
    } catch (std::exception const &e) {
        std::cerr << "schema_tool: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
