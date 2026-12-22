// IdfWriter: formats objects the way they appear in the converted file.
#pragma once
#include "Fields.h"
#include "Messages.h"
#include "Schema.h"
#include <string>

struct WriteOptions
{
    bool units = true;       // add {units} to the field names
    bool fieldNames = true;  // add "!- field name" (switched off between the steps of a multi-step conversion)
    int version = 0;         // version being written: 900 for 9.0.0, 2210 for 22.1.0
    std::string program;     // name used in Output:PreprocessorMessage, "Conversion 8.9 => 9.0"
};

class IdfWriter
{
public:
    std::string text; // the new file
    WriteOptions options;

    void line(std::string_view s) { text.append(rtrim(s)); text += '\n'; }

    void object(std::string_view name, int nFields, Fields const &fields, ObjectDefinition const &definition);
    void objectAsComments(std::string_view name, int nFields, Fields const &fields, ObjectDefinition const &definition, bool namesKnown = true);

    // Objects with a layout of their own: schedules, surfaces with vertices, tables of properties, and
    // short objects on one line.  Returns false (writing nothing) for all others.  Also tidies up a few
    // values, such as a number of vertices that is not a number.
    bool specialObject(std::string_view name, int nFields, Fields &fields, ObjectDefinition const &definition, Messages &messages);

    // A message for the person who runs the converted file.
    void preprocessorMessage(std::string_view severity, std::string_view message);

private:
    void fields(const char *indent, int first, int last, bool complete, Fields const &f, ObjectDefinition const &d, bool names, bool namesKnown);
    void partial(std::string_view name, int nFields, Fields const &fields, ObjectDefinition const &definition);
    void singleLine(std::string_view name, int nFields, Fields const &fields);
    void vertices(std::string_view name, int countField, int nFields, Fields &fields, ObjectDefinition const &definition, Messages &messages);
    void compactSchedule(std::string_view name, int nFields, Fields const &fields, ObjectDefinition const &definition);
    void valueTable(std::string_view name, int nNamed, int perLine, int nFields, Fields const &fields, ObjectDefinition const &definition);
    void finishLine(size_t start, std::string_view fieldName, std::string_view units, const char *separator = "  !- ");
};
