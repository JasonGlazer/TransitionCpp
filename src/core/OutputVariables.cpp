#include "OutputVariables.h"
#include "EmbeddedFiles.h"
#include <algorithm>
#include <cstdlib>
#include <map>

std::string_view embeddedFile(std::string_view name)
{
    for (size_t i = 0; i < nEmbeddedFiles; ++i) {
        EmbeddedFile const &f = embeddedFiles[i];
        if (name == f.name) return {reinterpret_cast<const char *>(f.data), f.size};
    }
    return {};
}

OutputVariables const &OutputVariables::between(std::string_view oldVersion, std::string_view newVersion)
{
    static std::map<std::string, OutputVariables> tables;
    std::string name = std::string(oldVersion) + " to " + std::string(newVersion) + ".csv";
    auto it = tables.find(name);
    if (it == tables.end()) {
        it = tables.emplace(name, OutputVariables()).first;
        it->second.read(embeddedFile(name));
    }
    return it->second;
}

static std::string clean(std::string_view s)
{
    std::string r(s);
    for (char &c : r) if (c == '"' || c == '\'') c = ' ';
    return ltrim(r);
}

void OutputVariables::read(std::string_view csv)
{
    auto nextLine = [&csv] {
        size_t end = csv.find('\n');
        std::string_view line = csv.substr(0, end);
        csv.remove_prefix(end == std::string_view::npos ? csv.size() : end + 1);
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        return line.substr(0, 200);
    };
    nextLine();                                      // the versions
    int count = std::atoi(std::string(nextLine()).c_str()); // number of lines to use, column headings included
    for (int i = 0; i < count; ++i) {
        std::string_view line = nextLine();
        OutputVariable v;
        size_t comma = line.find(',');
        v.oldName = clean(line.substr(0, comma));
        std::string_view rest = comma == std::string_view::npos ? line : line.substr(comma + 1);
        comma = rest.find(',');
        v.newName = clean(rest.substr(0, comma));
        size_t last = line.rfind(',');
        v.caution = clean(last == std::string_view::npos ? line : line.substr(last + 1));
        v.prefix = upper(v.oldName);
        if (!v.prefix.empty() && v.prefix.back() == '*') {
            v.wildcard = true;
            v.prefix = rtrim(v.prefix.substr(0, v.prefix.size() - 1));
            wildcards_.push_back(i);
        } else exact_.emplace(v.prefix, i);
        stripped_.emplace(v.prefix, i);
        list_.push_back(v);
    }
    list_.resize(count + 2);
}

int OutputVariables::findExact(std::string_view name) const
{
    auto it = stripped_.find(upper(name));
    return it == stripped_.end() ? -1 : it->second;
}

int OutputVariables::find(std::string_view name) const
{
    auto it = exact_.find(upper(name));
    int found = it == exact_.end() ? -1 : it->second;
    for (int i : wildcards_) {
        if (found >= 0 && i > found) break;
        if (sameStart(name, list_[i].prefix)) return i;
    }
    return found;
}

int OutputVariables::findPrefix(std::string_view name) const
{
    for (int i = 0; i < size() - 2; ++i) if (sameStart(name, list_[i].prefix)) return i;
    return -1;
}

bool OutputVariables::validUnits(std::string_view units)
{
    static const char *const valid[] = {"%", "A", "ach", "Ah", "C", "cd/m2", "deg", "deltaC", "hr", "J", "J/kg", "J/kgWater", "J/m2", "K/m",
                                        "kg", "kg/kg", "kg/m3", "kg/s", "kgWater/kgDryAir", "kgWater/s", "kmol/s", "L", "lum/W", "lux", "m",
                                        "m/s", "m2", "m3", "m3/s", "Pa", "ppm", "rad", "s", "units", "V", "W", "W/K", "W/m2", "W/m2-C",
                                        "W/m2-K", "W/W"};
    for (const char *v : valid) if (same(units, v)) return true;
    return false;
}
