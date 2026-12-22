// EnergyPlus 1.0.2 to 1.0.3
#include "../core/Transition.h"

namespace {

class V1_0_2_to_V1_0_3 final : public Transition
{
    using This = V1_0_2_to_V1_0_3;

public:
    V1_0_2_to_V1_0_3() : Transition("1.0.2", "1.0.3")
    {
        on("COOLING TOWER:SINGLE SPEED", &This::coolingTowerSingleSpeed);
        on("COOLING TOWER:TWO SPEED", &This::coolingTowerTwoSpeed);
        on("DAYLIGHTING", &This::daylighting);
        on("LOAD RANGE BASED OPERATION", &This::loadRangeBasedOperation);
        on("PHOTOVOLTAICS", &This::photovoltaics);
        on("RunPeriod", &This::runPeriod);
        on("WindowShadingControl", &This::windowShadingControl);
    }

private:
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

    // COOLING TOWER:SINGLE SPEED
    void coolingTowerSingleSpeed()
    {
        if (nFields < 10) { // Version 1.0.2 input
            copyFields();
            for (int arg = nFields + 1; arg <= 9; ++arg) { out[arg] = ""; }
            out[10] = "UA and Design Water Flow Rate";
            nFields = 10;
        }
    }

    // COOLING TOWER:TWO SPEED
    void coolingTowerTwoSpeed()
    {
        if (nFields < 13) { // Version 1.0.2 input
            copyFields();
            for (int arg = nFields + 1; arg <= 12; ++arg) { out[arg] = ""; }
            out[13] = "UA and Design Water Flow Rate";
            nFields = 13;
        }
    }

    // DAYLIGHTING
    void daylighting()
    {
        if (nFields > 5) { // Detailed Daylighting
            newObject = definition("DAYLIGHTING:DETAILED");
            objectName = "Daylighting:Detailed";
            out[1] = in[1];
            out(2, nFields - 3) = in(5, nFields);
            nFields -= 3;
        } else {
            newObject = definition("DAYLIGHTING:SIMPLE");
            objectName = "Daylighting:Simple";
            out(1, 4) = in(1, 4);
            nFields = 4;
        }
    }

    // LOAD RANGE BASED OPERATION
    void loadRangeBasedOperation()
    {
        copyFields();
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
            severe("Object LOAD RANGE BASED OPERATION=" + out[1] + " needs hand transition.");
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
    }

    // PHOTOVOLTAICS
    void photovoltaics()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(in[36], error);
        if (!error) {
            if (std::abs(saveNumber) > 1.0f) {
                warning("Photovoltaics=" + out[1] + " invalid number, field 36=" + in[36]);
                out[36] = "invalid number, ! Originally=" + in[36];
            }
        } else {
            warning("Photovoltaics=" + out[1] + " invalid number, field 36=" + in[36]);
            // Already invalid number, just leave as is
        }
        // Obsolete objects.  Need new names
    }

    // RunPeriod
    void runPeriod()
    {
        if (nFields < 8) { // Version 1.0.2 input
            copyFields();
            for (int arg = nFields + 1; arg <= 7; ++arg) { out[arg] = ""; }
            out[8] = "No";
            nFields = 8;
        }
    }

    // WindowShadingControl
    void windowShadingControl()
    {
        copyFields();
        if (same("InteriorNonInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorNonInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("InteriorInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("Schedule", in[4])) out[4] = "OnIfScheduleAllows";
        if (same("SolarOnWindow", in[4])) out[4] = "OnIfHighSolarOnWindow";
        if (same("HorizontalSolar", in[4])) out[4] = "OnIfHighHorizontalSolar";
        if (same("OutsideAirTemp", in[4])) out[4] = "OnIfHighOutsideAirTemp";
        if (same("ZoneAirTemp", in[4])) out[4] = "OnIfHighZoneAirTemp";
        if (same("ZoneCooling", in[4])) out[4] = "OnIfHighZoneCooling";
        if (same("Glare", in[4])) out[4] = "OnIfHighGlare";
        if (same("DaylightIlluminance", in[4])) out[4] = "MeetDaylightIlluminanceSetpoint";
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_0_2_to_V1_0_3() { return std::make_unique<V1_0_2_to_V1_0_3>(); }
