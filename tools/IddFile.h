// Reads an Energy+.idd file, following the original program line by line (including its quirks).
#pragma once
#include <string>
#include <vector>

struct IddField
{
    bool alpha = true, required = false, autosize = false, autocalculate = false, hasDefault = false, hasRange = false;
    std::string name, defaultValue, units;
    int lowKind = 0, highKind = 0;
    std::string lowText, highText;
    double low = 0, high = 0;
    bool operator==(IddField const &o) const
    {
        return alpha == o.alpha && required == o.required && autosize == o.autosize && autocalculate == o.autocalculate && name == o.name &&
               defaultValue == o.defaultValue && units == o.units && lowKind == o.lowKind && highKind == o.highKind && lowText == o.lowText &&
               highText == o.highText && low == o.low && high == o.high;
    }
};
struct IddObject
{
    std::string name, obsolete;
    bool named = false, unique = false, required = false;
    int extensible = 0, minFields = 0;
    std::vector<IddField> fields;
    bool operator==(IddObject const &o) const
    {
        return name == o.name && obsolete == o.obsolete && named == o.named && unique == o.unique && required == o.required &&
               extensible == o.extensible && minFields == o.minFields && fields == o.fields;
    }
};
struct IddFile
{
    std::vector<IddObject> objects;
    std::vector<std::string> sections;
    std::vector<std::string> messages; // "S text" severe, "W text" warning, "C text" continuation
};
IddFile readIdd(std::string const &path);
