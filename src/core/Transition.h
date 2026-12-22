// Transition: base class of the conversion from one EnergyPlus version to the next.
//
// Each file in src/transitions defines one class derived from this one.  Its constructor lists the
// objects that changed and the function that handles each of them:
//
//     on("OUTDOORAIR:NODE", &This::outdoorAirNode);   // calls outdoorAirNode() for every such object
//     rename("OLD:NAME", "New:Name");                 // new name, same fields
//     drop("OLD:OBJECT");                             // object is left out
//
// Objects that are not listed are copied, with new default values if they need more fields than before,
// or written as comments if the new version does not have them.
//
// Inside such a function
//     in[1], in[2] ...    are the fields the user entered (in[i] is blank when there is no field i)
//     out[1], out[2] ...  are the fields of the new object; all blank at first
//     nFields             is the number of fields: of the old object at first, set it to the new number
// and the object in out is written when the function returns, unless it calls skip() or written().
#pragma once
#include "Fields.h"
#include "IdfFile.h"
#include "IdfWriter.h"
#include "Messages.h"
#include "Numbers.h"
#include "OutputVariables.h"
#include "Schema.h"
#include "Json.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

struct ConversionOptions
{
    bool changesOnly = false; // write only the objects that changed
    bool units = true;        // add units to the field names
    bool leaveBlank = true;   // keep blank fields instead of filling in the default
    bool fieldNames = true;   // false between the steps of a longer conversion, to save time
};

// One input file and the .rvi and .mvi files that go with it.
struct InputFiles
{
    std::string path; // without extension
    bool macros = false; // .imf instead of .idf
    std::string idf;
    std::optional<std::string> rvi, mvi;
};

struct ConversionStopped { std::string reason; }; // thrown when the file cannot be converted at all

class Transition
{
public:
    // The transition that starts at a version, or nothing if that is the latest version.
    static std::unique_ptr<Transition> from(std::string_view oldVersion);
    static std::vector<std::string> versions(); // all of them, oldest first

    virtual ~Transition() = default;
    std::string const &oldVersion() const { return oldVersion_; }
    std::string const &newVersion() const { return newVersion_; }
    std::string const &title() const { return title_; } // "Conversion 9.0 => 9.1"

    // Converts the files.  Returns false, and changes nothing, if they already have the new version.
    bool convert(InputFiles &files, ConversionOptions const &options, Messages &messages);

protected:
    Transition(std::string oldVersion, std::string newVersion);

    // ---- the list of changes ----
    template <class T> void on(const char *objectName, void (T::*function)()) { rules_[upper(objectName)].function = static_cast<Function>(function); }
    void rename(const char *objectName, const char *newName) { rules_[upper(objectName)] = Rule{&Transition::renameObject, newName}; }
    void drop(const char *objectName) { rules_[upper(objectName)].function = &Transition::skip; }

    // ---- things a transition may add ----
    virtual void preprocess() {}   // looks at the whole file (idf) before the first object is converted
    virtual void beforeObject() {} // for changes that apply to all objects
    virtual void afterLastObject() {}
    virtual void renameMeter(int inField, int outField) { (void)inField; (void)outField; } // after the name of an output variable or meter was updated

    // ---- the whole file ----
    IdfFile idf;      // idf[i] is object number i, idf.item("ZONE", 2) the second zone
    int num = 0;      // number of the object that is being converted

    // ---- the object that is being converted ----
    Fields in, out;
    int nFields = 0;
    Text objectName;             // name for the new object
    bool changed = false;        // the object is different: true at the start of a function, set it to false if it is not
    ObjectDefinition oldObject;  // definition of the object in the old version: oldObject.name(3), .units(3), .defaultValue(3)
    ObjectDefinition newObject;  // and in the new version

    void become(std::string_view newName); // the object gets another name (and definition)
    void copyFields() { out(1, nFields) = in(1, nFields); }
    void copyUnchanged() { copyFields(); changed = false; } // same object, until something sets changed to true
    void skip() { written_ = true; }       // do not write the object
    void written() { written_ = true; }    // the function wrote what is needed itself
    void addDefaults(int first, int last) { for (int i = first; i <= last; ++i) out[i] = newObject.defaultValue(i); }

    // ---- extra objects ----
    Fields temp, extra;          // work areas: temp is blank for each object, extra keeps its values
    ObjectDefinition extraObject; // definition of the extra object
    ObjectDefinition definition(std::string_view name) const;
    void write(std::string_view name, int nFields, Fields const &fields, ObjectDefinition const &definition);
    void write(std::string_view name, int nFields, Fields const &fields) { write(name, nFields, fields, definition(name)); }
    void write() { write(objectName, nFields, out, newObject); } // the current object as it is now
    void writeAsComments(Fields const &fields, ObjectDefinition const &definition);
    void writeLine(std::string_view line) { writer_.line(line); }

    // ---- messages ----
    void warning(std::string_view text) { messages_->warning(text); }
    void severe(std::string_view text) { messages_->severe(text); }
    void detail(std::string_view text) { messages_->more(text); }
    void fatal(std::string_view text) { messages_->fatal(text, true); } // the conversion goes on, but the file needs repairs
    void audit(std::string_view text) { messages_->auditLine(text); }
    void display(std::string_view text) { messages_->display(text); }
    // An Output:PreprocessorMessage object, which EnergyPlus shows when it runs the new file.
    void message(std::string_view severity, std::string_view text) { writer_.preprocessorMessage(severity, text); }
    void notInNewVersion(); // writes the object as comments

    // ---- output variables ----
    enum class Output { Variable, Meter, TimeBin, Other };
    // Updates the name in out[field].  Returns false if the variable was deleted.
    bool updateOutputName(int field, Output kind, bool warnWhenSplit = false);
    // For objects with pairs of (variable or meter name, something that goes with it).
    enum class Table { Monthly, CustomMeter, DecrementMeter };
    void updateOutputNames(Table kind, int firstField, int fieldsPerName = 2);

    // The objects that have output variable names.  These are handled the same way in all versions, so they
    // need not be listed.
    void outputVariable();
    void outputMeter();
    void outputTimeBins();
    void outputMonthly();
    void customMeter();
    void customDecrementMeter();
    void externalInterfaceFromVariable();
    void energyManagementSensor();
    void meterInField2();
    void electricLoadCenterDistribution();

    // Equipment that decides between two names for a variable (8.0)
    int nChillers = 0, nChillerHeaters = 0;

    // ---- other ----
    int &counter(const char *name) { return dataCounters_[name]; } // shared by the functions and the .json rules
    std::string const &fileName() const { return files_->path; }
    bool macros() const { return files_->macros; }          // it is an .imf file
    bool changesOnly() const { return options_.changesOnly; }
    bool units() const { return options_.units; }           // are units shown after the field names?
    bool hasRvi() const { return files_->rvi.has_value(); }
    int version() const { return version_; } // the new version: 900 for 9.0.0, 2210 for 22.1.0
    std::string newName(std::string_view base, std::string_view suffix, bool suffixFirst = false); // unique name: "Zone 1 Lights 1"

public:
    static std::string rulesFolder; // use the .json rules in this folder instead of the functions, where there is one
    static std::set<std::string> rulesUsed; // "9.0.0 BRANCH"
    int rulesFromData = 0, rulesFromCode = 0; // for reports: objects converted by each

private:
    using Function = void (Transition::*)();
    struct Rule { Function function = nullptr; std::string newName; };

    std::string oldVersion_, newVersion_, title_, shortVersion_;
    int version_;
    Schema const *oldSchema_, *newSchema_;
    OutputVariables const *variables_;
    std::unordered_map<std::string, Rule> rules_;
    std::unordered_map<SchemaObject const *, Rule const *> byDefinition_;
    Rule const *rule_ = nullptr;
    bool written_ = false, alreadyConverted_ = false, outputNamesChanged_ = false;
    std::map<std::string, int> nameCounts_;
    std::vector<char> cautioned_[6]; // which cautions were already given, for each kind of object

    IdfWriter writer_;
    Messages *messages_ = nullptr;
    ConversionOptions options_;
    InputFiles *files_ = nullptr;

    void convertObject();

    // Rules that are described in a .json file (DataRules.cpp)
    Json data_;
    std::unordered_map<std::string, Json const *> dataRules_;
    std::map<std::string, std::string> dataNames_;   // values that a rule gave a name
    std::map<std::string, int> dataCounters_;
    std::map<std::string, IdfObject *> dataObjects_; // objects that a rule looked up
    std::unordered_map<std::string, std::string> objectNames_;
    int loopField_ = 0;
    void loadDataRules();
    void applyData(Json const &rule);
    void change(Json const &steps);
    void changeOne(Json const &step);
    bool holds(Json const &condition);
    int fieldNumber(Json const &field) const;
    Text fieldValue(Json const &field) const;
    std::string fill(std::string_view text);
    std::string value(Json const &v);
    void createObjects(Json const &list);
    std::string replacement(Json const &table, Text const &old, bool &found);
    void versionObject();
    void renameObject();
    void copyObject();
    void writeOrSpecial();
    void caution(int kind, int entry, std::string const &oldText, std::string const &newText);
    std::string replaced(int entry, bool wildcard, int prefixLength, Text const &current) const;
    std::string convertVariableList(std::string const &text) const; // .rvi or .mvi file
};
