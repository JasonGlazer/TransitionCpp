// Schema: what the Energy+.idd files say about every object, for every version.
//
// The program does not read .idd files while it converts.  tools/schema_tool turns them into
// data/schema.txt (readable, and shared between versions so that only differences take space) and the
// build turns that into a table inside the program.  The structs below are that table; they are used
// exactly as stored, so opening a schema costs nothing.
#pragma once
#include "Text.h"
#include <cstdint>
#include <string_view>

struct SchemaRange // limits of a numeric field
{
    double low, high;
    uint32_t lowText, highText; // as shown in messages, for example ">=0"
    uint8_t lowKind, highKind;  // 0 none, 1 inclusive, 2 exclusive
    uint8_t pad[6];
};

struct SchemaField
{
    enum Flag : uint8_t { Alpha = 1, Required = 2, AutoSize = 4, AutoCalculate = 8 };
    uint32_t name, defaultValue, units, range;
    uint8_t flags;
    uint8_t pad[3];
    bool alpha() const { return flags & Alpha; }
    bool required() const { return flags & Required; }
};

struct SchemaObject
{
    enum Flag : uint8_t { Named = 1, Unique = 2, Required = 4 };
    uint32_t name, obsolete, firstField;
    uint16_t nFields, minFields, extensible; // extensible: number of fields that repeat, 0 if none
    uint8_t flags;
    uint8_t pad;
    bool has(Flag f) const { return flags & f; }
};

struct SchemaVersion
{
    uint32_t firstObject, nObjects;     // sorted by upper-case name
    uint32_t firstInOrder;              // the same objects in .idd order
    uint32_t firstSection, nSections;
    uint32_t name;
};

// The description of one field of an object, including repeated fields past the end of the definition.
struct FieldInfo
{
    std::string_view name, defaultValue, units;
    bool alpha = true, required = false, autosizable = false, autocalculatable = false;
    SchemaRange const *range = nullptr;
};

// The objects of one EnergyPlus version.
class Schema
{
public:
    static Schema const &version(std::string_view name); // for example "9.0.0"

    SchemaObject const *find(std::string_view name) const; // nullptr if there is no such object
    std::string_view name(SchemaObject const &o) const { return text(o.name); }
    std::string_view obsolete(SchemaObject const &o) const { return text(o.obsolete); }
    SchemaField const &rawField(SchemaObject const &o, int i) const { return fields_[index_[o.firstField + i - 1]]; }
    bool alpha(SchemaObject const &o, int i) const
    {
        if (i > o.nFields) i = o.nFields - o.extensible + 1 + (i - o.nFields - 1) % o.extensible;
        return rawField(o, i).alpha();
    }
    FieldInfo field(SchemaObject const &o, int i) const; // past nFields only for extensible objects
    std::string_view text(uint32_t offset) const
    {
        auto p = reinterpret_cast<uint16_t const *>(strings_ + offset * 2);
        return {reinterpret_cast<char const *>(p + 1), *p};
    }

    int nObjects() const { return static_cast<int>(v_->nObjects); }
    SchemaObject const &inOrder(int i) const { return objects_[index_[v_->firstInOrder + i]]; }
    SchemaObject const &sorted(int i) const { return objects_[index_[v_->firstObject + i]]; }
    int number(SchemaObject const &o) const { return static_cast<int>(&o - objects_); } // unique, below totalObjects()
    static int totalObjects();
    int nSections() const { return static_cast<int>(v_->nSections); }
    std::string_view section(int i) const { return text(index_[v_->firstSection + i]); }

private:
    SchemaVersion const *v_ = nullptr;
    SchemaObject const *objects_ = nullptr;
    SchemaField const *fields_ = nullptr;
    SchemaRange const *ranges_ = nullptr;
    uint32_t const *index_ = nullptr;
    char const *strings_ = nullptr;
};

// The definition of an object as seen by the rules.  Fields past the end have no name, units or default.
class ObjectDefinition
{
public:
    int nFields = 0, minFields = 0;

    // Looks up an object.  An unknown name leaves the definition as it was.
    bool load(Schema const &schema, std::string_view objectName)
    {
        SchemaObject const *o = schema.find(objectName);
        if (o) load(schema, *o);
        return o != nullptr;
    }
    void load(Schema const &schema, SchemaObject const &o)
    {
        schema_ = &schema;
        object_ = &o;
        nFields = o.nFields;
        minFields = o.minFields;
    }
    Text name(int i) const { std::string_view s = info(i).name; return Text::view(s.empty() && has(i) ? "<none>" : s); }
    Text units(int i) const { return Text::view(info(i).units); }
    Text defaultValue(int i) const { return Text::view(info(i).defaultValue); }
    bool alpha(int i) const { return info(i).alpha; }
    bool required(int i) const { return info(i).required; }
    bool has(int i) const { return object_ && i >= 1 && i <= object_->nFields; }

private:
    Schema const *schema_ = nullptr;
    SchemaObject const *object_ = nullptr;
    FieldInfo info(int i) const { return has(i) ? schema_->field(*object_, i) : FieldInfo(); }
};

struct SchemaHeader
{
    char magic[8];
    uint32_t versions, nVersions, objects, nObjects, fields, ranges, index, strings; // byte offsets and counts
};

// The table the build generates from data/schema.txt.
extern "C" uint64_t const schemaTable[];
