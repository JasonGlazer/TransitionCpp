// IdfFile: the objects and comments of one input file (.idf or .imf), checked against the schema of
// the version it was written for.
#pragma once
#include "Fields.h"
#include "Messages.h"
#include "Schema.h"
#include <string>
#include <unordered_map>
#include <vector>

struct IdfObject
{
    Text name;                        // as typed by the user
    SchemaObject const *definition = nullptr;
    FieldList alphas, numbers;        // text fields and numeric fields, each numbered from 1
    int commentStart = 0, commentEnd = 0; // comments commentStart+1 .. commentEnd come before the object
    bool deleted = false;             // set by a transition: leave the object out of the new file

    bool is(std::string_view objectName) const { return same(name, objectName); }
};

struct ReadOptions
{
    bool leaveBlank = true; // keep blank fields blank instead of filling in the default value
};

class IdfFile
{
public:
    // Reads the text.  Fields refer to characters in buffer, which must outlive this object; tabs in
    // it are replaced by blanks.
    void read(std::string &buffer, Schema const &schema, ReadOptions const &options, Messages &messages);

    // Objects are numbered from 1 in the order they appear in the file.
    int size() const { return static_cast<int>(objects_.size()); }
    IdfObject &operator[](int i) { return i >= 1 && i <= size() ? objects_[i - 1] : (none_ = IdfObject()); }

    // Objects of one type, also numbered from 1.
    int count(std::string_view objectName) const;                // how many are in the file
    IdfObject &item(std::string_view objectName, int number);    // empty object if there is no such item
    int itemNumber(std::string_view objectName, std::string_view name) const; // the last one if not found

    bool has(std::string_view objectName, std::string_view name) const; // is there one with this name?

    std::vector<Text> const &comments() const { return comments_; }
    bool hasSection(std::string_view name) const;

private:
    friend class IdfReader;
    std::vector<IdfObject> objects_;
    std::vector<Text> comments_;
    std::vector<Text> sections_;
    std::unordered_map<SchemaObject const *, std::vector<int>> byType_;
    std::unordered_map<SchemaObject const *, int> found_; // includes objects that could not be used
    Schema const *schema_ = nullptr;
    IdfObject none_;
};
