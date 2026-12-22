// EnergyPlus 1.1.1 to 1.2.0
#include "../core/Transition.h"

namespace {

class V1_1_1_to_V1_2_0 final : public Transition
{
    using This = V1_1_1_to_V1_2_0;

public:
    V1_1_1_to_V1_2_0() : Transition("1.1.1", "1.2.0")
    {
        on("AIR CONDITIONER:WINDOW:CYCLING", &This::airConditionerWindowCycling);
        on("COIL:DX:CoolingBypassFactorEmpirical", &This::coilDxCoolingBypassFactorEmpirical);
        on("CONDENSER LOOP", &This::condenserLoop);
        on("DESICCANT DEHUMIDIFIER:SOLID", &This::desiccantDehumidifierSolid);
        on("ELECTRIC LOAD CENTER:GENERATORS", &This::electricLoadCenterGenerators);
        on("GENERATOR:PHOTOVOLTAICS", &This::generatorPhotovoltaics);
        on("PLANT LOOP", &This::plantLoop);
        on("WATERHEATER:SIMPLE", &This::waterheaterSimple);
        on("WindowShadingControl", &This::windowShadingControl);
    }

private:
    struct CoilData
    {
        Text name_;
        Text cType;
    };
    List<CoilData> coils;
    int numCoils = 0;

    void preprocess() override
    {
        numCoils = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(sub(idf[i].name, 1, 5), "COIL:")) continue;
            ++numCoils;
        }
        coils = List<CoilData>(numCoils);
        numCoils = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(sub(idf[i].name, 1, 5), "COIL:")) continue;
            ++numCoils;
            coils[numCoils].cType = idf[i].name;
            coils[numCoils].name_ = idf[i].alphas[1];
        }
    }

    // AIR CONDITIONER:WINDOW:CYCLING
    void airConditionerWindowCycling()
    {
        copyFields();
        out[15] = "Unknown";
        nFields = 15;
    }

    // COIL:DX:CoolingBypassFactorEmpirical
    void coilDxCoolingBypassFactorEmpirical()
    {
        copyUnchanged();
        if (same(out[14], "VARFANVARCOMP") || same(out[14], "VARFANUNLOADCOMP")) {
            out[14] = "ContFanCycComp";
            changed = true;
        } else {
            changed = false;
        }
    }

    // CONDENSER LOOP
    void condenserLoop()
    {
        copyUnchanged();
        if (in[4] == "AIR" || in[4] == "GROUND") {
            changed = false;
        } else {
            out[4] = in[11];
            changed = true;
            // Need to write this out plus one more object....
            write();
            // Add Setpoint Manager: Scheduled'
            newObject = definition("SET POINT MANAGER:SCHEDULED");
            nFields = 4;
            out[1] = in[1] + " Setpoint Manager";
            out[2] = "TEMP";
            out[3] = in[4];
            out[4] = in[11];
            write("SET POINT MANAGER:SCHEDULED", nFields, out, newObject);
            written();
        }
    }

    // DESICCANT DEHUMIDIFIER:SOLID
    void desiccantDehumidifierSolid()
    {
        out(1, 10) = in(1, 10);
        out[11] = in[16];
        out[12] = " unknown ";
        out[13] = in[17];
        out[14] = " unknown ";
        out[15] = in[18];
        out[16] = in[19];
        if (!same(in[19], "DEFAULT")) {
            int vArgS = 17;
            for (int xCount = 20; xCount <= nFields; ++xCount) {
                out[vArgS] = in[xCount];
                ++vArgS;
            }
            nFields = nFields - 5 + 2;
        } else {
            nFields = 16;
        }
        for (int xCount = 1; xCount <= idf.size(); ++xCount) {
            if (!same(sub(idf[xCount].name, 1, 4), "COIL")) continue;
            if (same(idf[xCount].alphas[1], in[17])) {
                out[12] = idf[xCount].name;
                break;
            }
        }
        for (int xCount = 1; xCount <= idf.size(); ++xCount) {
            if (!same(sub(idf[xCount].name, 1, 3), "FAN")) continue;
            if (same(idf[xCount].alphas[1], in[18])) {
                out[14] = idf[xCount].name;
                break;
            }
        }
    }

    // ELECTRIC LOAD CENTER:GENERATORS
    void electricLoadCenterGenerators()
    {
        copyFields();
        for (int xCount = 3; xCount <= nFields; xCount += 4) {
            if (same(out[xCount], "GENERATOR:PHOTOVOLTAICS")) out[xCount] = "GENERATOR:PV:EQUIVALENT ONE-DIODE";
        }
    }

    // GENERATOR:PHOTOVOLTAICS
    void generatorPhotovoltaics()
    {
        newObject = definition("GENERATOR:PV:EQUIVALENT ONE-DIODE");
        objectName = "GENERATOR:PV:EQUIVALENT ONE-DIODE";
        copyFields();
    }

    // PLANT LOOP
    void plantLoop()
    {
        copyFields();
        out[4] = in[11];
        // Need to write this out plus one more object....
        write();
        // Add Setpoint Manager: Scheduled'
        newObject = definition("SET POINT MANAGER:SCHEDULED");
        nFields = 4;
        out[1] = in[1] + " Setpoint Manager";
        out[2] = "TEMP";
        out[3] = in[4];
        out[4] = in[11];
        write("SET POINT MANAGER:SCHEDULED", nFields, out, newObject);
        written();
    }

    // WATERHEATER:SIMPLE
    void waterheaterSimple()
    {
        newObject = definition("WATER HEATER:SIMPLE");
        objectName = "WATER HEATER:SIMPLE";
        copyFields();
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

std::unique_ptr<Transition> makeV1_1_1_to_V1_2_0() { return std::make_unique<V1_1_1_to_V1_2_0>(); }
