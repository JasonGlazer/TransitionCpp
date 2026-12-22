// EnergyPlus 1.0.3 to 1.1.0
#include "../core/Transition.h"

namespace {

class V1_0_3_to_V1_1_0 final : public Transition
{
    using This = V1_0_3_to_V1_1_0;

public:
    V1_0_3_to_V1_1_0() : Transition("1.0.3", "1.1.0")
    {
        on("BRANCH", &This::branch);
        on("CHILLER:GAS ABSORPTION", &This::chillerGasAbsorption);
        on("CHILLER:GAS TURBINE", &This::chillerGasTurbine);
        on("DAYLIGHTING", &This::daylighting);
        on("ELECTRIC LOAD CENTER:DISTRIBUTION", &This::electricLoadCenterDistribution);
        on("ELECTRIC LOAD CENTER:GENERATORS", &This::electricLoadCenterGenerators);
        on("FURNACE:BLOWTHRU:HEATCOOL", &This::furnaceBlowthruHeatcool);
        on("GENERATOR:DIESEL", &This::generatorDiesel);
        on("GENERATOR:GAS TURBINE", &This::generatorGasTurbine);
        on("LOAD RANGE BASED OPERATION", &This::loadRangeBasedOperation);
        on("LOAD RANGE EQUIPMENT LIST", &This::loadRangeEquipmentList);
        on("SKY RADIANCE DISTRIBUTION", &This::skyRadianceDistribution);
        on("UNITARYSYSTEM:BLOWTHRU:HEATCOOL", &This::furnaceBlowthruHeatcool);
        on("WindowShadingControl", &This::windowShadingControl);

        rename("Surface:Shading:Detached", "SURFACE:SHADING:DETACHED:FIXED");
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

    // BRANCH
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "CHILLER:GAS TURBINE")) {
                out[arg] = "CHILLER:COMBUSTION TURBINE";
                changed = true;
            } else if (same(out[arg], "CHILLER:GAS ABSORPTION")) {
                out[arg] = "CHILLER:DIRECT FIRED ABSORPTION";
                changed = true;
            }
        }
        changed = true;
    }

    // CHILLER:GAS ABSORPTION
    void chillerGasAbsorption()
    {
        become("CHILLER:DIRECT FIRED ABSORPTION");
        copyFields();
        if (nFields < 33) addDefaults(nFields + 1, 33);
        out[34] = newObject.defaultValue(34);
        nFields = 34;
    }

    // CHILLER:GAS TURBINE
    void chillerGasTurbine()
    {
        become("CHILLER:COMBUSTION TURBINE");
        copyFields();
        if (nFields < 54) addDefaults(nFields + 1, 54);
        out[55] = newObject.defaultValue(55);
        nFields = 55;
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

    // ELECTRIC LOAD CENTER:DISTRIBUTION
    void electricLoadCenterDistribution()
    {
        copyFields();
        out[3] = "BASELOAD";
        out[4] = "0.0";
        nFields = 4;
    }

    // ELECTRIC LOAD CENTER:GENERATORS
    void electricLoadCenterGenerators()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 4) {
            if (same(out[arg], "GENERATOR:DIESEL")) {
                out[arg] = "GENERATOR:IC ENGINE";
                changed = true;
            } else if (same(out[arg], "GENERATOR:GAS TURBINE")) {
                out[arg] = "GENERATOR:COMBUSTION TURBINE";
                changed = true;
            }
        }
        changed = true;
    }

    // FURNACE:BLOWTHRU:HEATCOOL
    // UNITARYSYSTEM:BLOWTHRU:HEATCOOL
    void furnaceBlowthruHeatcool()
    {
        out(1, 16) = in(1, 16);
        out[17] = newObject.defaultValue(17);
        out(18, nFields + 1) = in(17, nFields);
        ++nFields;
    }

    // GENERATOR:DIESEL
    void generatorDiesel()
    {
        become("GENERATOR:IC ENGINE");
        copyFields();
        if (nFields < 19) addDefaults(nFields + 1, 19);
        out[20] = newObject.defaultValue(20);
        nFields = 20;
    }

    // GENERATOR:GAS TURBINE
    void generatorGasTurbine()
    {
        become("GENERATOR:COMBUSTION TURBINE");
        copyFields();
        if (nFields < 21) addDefaults(nFields + 1, 21);
        out[22] = newObject.defaultValue(22);
        nFields = 22;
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

    // LOAD RANGE EQUIPMENT LIST
    void loadRangeEquipmentList()
    {
        copyUnchanged();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same(out[arg], "CHILLER:GAS TURBINE")) {
                out[arg] = "CHILLER:COMBUSTION TURBINE";
                changed = true;
            } else if (same(out[arg], "CHILLER:GAS ABSORPTION")) {
                out[arg] = "CHILLER:DIRECT FIRED ABSORPTION";
                changed = true;
            }
        }
        changed = true;
    }

    // SKY RADIANCE DISTRIBUTION
    void skyRadianceDistribution()
    {
        if (changesOnly()) warning("Sky Radiance Distribution Object is Obsolete -- is deleted from new file.");
        skip();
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

std::unique_ptr<Transition> makeV1_0_3_to_V1_1_0() { return std::make_unique<V1_0_3_to_V1_1_0>(); }
