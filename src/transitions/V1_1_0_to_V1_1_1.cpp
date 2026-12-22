// EnergyPlus 1.1.0 to 1.1.1
#include "../core/Transition.h"

namespace {

class V1_1_0_to_V1_1_1 final : public Transition
{
    using This = V1_1_0_to_V1_1_1;

public:
    V1_1_0_to_V1_1_1() : Transition("1.1.0", "1.1.1")
    {
        custom("loadRangeBasedOperation", &This::loadRangeBasedOperation);
        custom("loadRangeEquipmentList", &This::loadRangeEquipmentList);
        for (const char *name : {"COOLING TOWER:SINGLE SPEED", "COOLING TOWER:TWO SPEED", "GROUND HEAT EXCHANGER:VERTICAL",
                                 "GROUND HEAT EXCHANGER:SURFACE", "GROUND HEAT EXCHANGER:POND"})
            condEqStrings.add(std::string(name));
    }

private:
    static constexpr int numCondEq = 5;
    List<Text> condEqStrings;

    void preprocess() override
    {
        // Operation schemes refer to load range objects by type and name.  "Load Range Based Operation" was split
        // into a heating and a cooling type.  Like the original program this always picks the heating type,
        // because it looks for the minus signs of cooling ranges in the wrong place.
        List<Text> name;
        List<const char *> type;
        for (int i = 1; i <= idf.size(); ++i) {
            bool cooling = idf[i].is("COOLING LOAD RANGE BASED OPERATION");
            if (!cooling && !idf[i].is("HEATING LOAD RANGE BASED OPERATION") && !idf[i].is("LOAD RANGE BASED OPERATION")) continue;
            name.add(idf[i].alphas[1]);
            type.add(cooling ? "COOLING LOAD RANGE BASED OPERATION" : "HEATING LOAD RANGE BASED OPERATION");
        }
        for (int i = 1; i <= idf.size(); ++i) {
            if (!idf[i].is("PLANT OPERATION SCHEMES") && !idf[i].is("CONDENSER OPERATION SCHEMES")) continue;
            FieldList &fields = idf[i].alphas;
            for (int k = 2; k <= fields.size(); k += 3) {
                if (!same(fields[k], "LOAD RANGE BASED OPERATION")) continue;
                int scheme = position(fields[k + 1], name);
                if (scheme > 0) fields.set(k, std::string(type[scheme]));
            }
        }
    }

    // LOAD RANGE BASED OPERATION
    void loadRangeBasedOperation()
    {
        copyUnchanged();
        bool fField = true;
        bool mxField = false;
        bool minus = false;
        for (int arg = 2; arg <= nFields; arg += 3) {
            int pos = 0;
            if (fField) {
                fField = false;
            } else {
                pos = find(out[arg], "-");
                if (pos > 0) {
                    minus = true;
                } else if (minus) {
                    mxField = true;
                }
            }
            pos = find(out[arg + 1], "-");
            if (pos > 0) {
                minus = true;
            } else if (minus) {
                mxField = true;
            }
        }
        if (mxField) { // Mixed is an error, this will be caught with V1.0.1
            writeLine(" ! Next object is obsolete, needs hand transition to new");
        } else if (!minus) {
            objectName = "Heating Load Range Based Operation";
        } else {
            objectName = "Cooling Load Range Based Operation";
            for (int arg = 2; arg <= nFields; arg += 3) {
                int pos = find(out[arg], "-");
                if (pos > 0) out[arg] = sub(out[arg], 1, pos - 1) + " " + sub(out[arg], pos + 1);
                pos = find(out[arg + 1], "-");
                if (pos > 0) out[arg + 1] = sub(out[arg + 1], 1, pos - 1) + " " + sub(out[arg + 1], pos + 1);
            }
        }
        // Changes for this version
    }

    // LOAD RANGE EQUIPMENT LIST
    void loadRangeEquipmentList()
    {
        bool mxField = false;
        Text newObjName;
        int matchEq = 0;
        for (int arg = 2; arg <= nFields; arg += 2) {
            Text ucLineName = upper(in[arg]);
            for (int vArg = 1; vArg <= numCondEq; ++vArg) {
                if (ucLineName == condEqStrings[vArg]) {
                    matchEq = 1;
                    newObjName = "CONDENSER EQUIPMENT LIST";
                    break;
                }
            }
        }
        if (matchEq != 1) newObjName = "PLANT EQUIPMENT LIST";
        for (int arg = 2; arg <= nFields; arg += 2) {
            Text ucLineName = upper(in[arg]);
            int found = position(ucLineName, condEqStrings);
            if (found != 0) {
                if (!newObjName.empty() && newObjName != "CONDENSER EQUIPMENT LIST") {
                    mxField = true;
                } else {
                    newObjName = "CONDENSER EQUIPMENT LIST";
                }
            } else {
                if (!newObjName.empty() && newObjName != "PLANT EQUIPMENT LIST") {
                    mxField = true;
                } else {
                    newObjName = "PLANT EQUIPMENT LIST";
                }
            }
        }
        if (newObjName.empty() || mxField) { // was an error
            newObjName = "LOAD RANGE EQUIPMENT LIST";
        }
        newObject = definition(newObjName);
        copyFields();
        if (mxField) { // Mixed is an error, this will be caught with V1.0.1
            warning("Object LOAD RANGE EQUIPMENT LIST=" + out[1] + " has mixed Plant and Condenser Equipment.  Needs hand transition.");
            writeLine(" ! Next object is obsolete and has Mixed Plant and Condenser Equipment, needs hand transition to new");
        }
        objectName = newObjName;
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_1_0_to_V1_1_1() { return std::make_unique<V1_1_0_to_V1_1_1>(); }
