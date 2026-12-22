// OutputVariables: which output variables and meters got a new name in a version.
//
// The names come from data/variables/<old> to <new>.csv ("old name,new name,caution").  A name that ends
// in * stands for all names that start with it, <DELETE> as the new name means that the variable was
// dropped, and an old name on two or three lines in a row was split into several new ones.
#pragma once
#include "Text.h"
#include <string>
#include <unordered_map>
#include <vector>

struct OutputVariable
{
    std::string oldName, newName, caution;
    std::string prefix;          // old name in upper case, without the *
    bool wildcard = false;

    bool deleted() const { return newName == "<DELETE>"; }
    bool onlyForSome() const { return sameStart(caution, "Forkeq"); } // which name to use depends on the equipment in the file
};

class OutputVariables
{
public:
    static OutputVariables const &between(std::string_view oldVersion, std::string_view newVersion);

    // Index of the first entry that applies to a name, or -1.
    int find(std::string_view name) const;
    int findPrefix(std::string_view name) const; // up to 2.2 even names without a * were taken as the start of a name
    int findExact(std::string_view name) const;  // for .rvi and .mvi files, where the * is ignored
    OutputVariable const &operator[](int i) const { return list_[i]; }
    int size() const { return static_cast<int>(list_.size()); } // the list ends with two blank entries

    static bool validUnits(std::string_view units); // "W/m2", "C", ...

private:
    std::vector<OutputVariable> list_;
    std::vector<int> wildcards_;
    std::unordered_map<std::string, int> exact_, stripped_;
    void read(std::string_view csv);
};
