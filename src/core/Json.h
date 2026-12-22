// A small JSON reader.  Objects keep the order of their members.
#pragma once
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct Json
{
    enum Kind { Null, Bool, Number, String, Array, Object } kind = Null;
    bool truth = false;
    double number = 0;
    std::string text;                                  // String, and the key of a member
    std::vector<Json> items;                           // Array
    std::vector<std::pair<std::string, Json>> members; // Object

    Json const *find(std::string_view name) const
    {
        for (auto const &m : members) if (m.first == name) return &m.second;
        return nullptr;
    }
    bool has(std::string_view name) const { return find(name) != nullptr; }
    int integer() const { return static_cast<int>(number); }

    static Json parse(std::string_view text); // throws std::runtime_error with the line number
};
