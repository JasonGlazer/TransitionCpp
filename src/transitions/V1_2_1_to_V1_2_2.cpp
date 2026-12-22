// EnergyPlus 1.2.1 to 1.2.2
#include "../core/Transition.h"

namespace {

class V1_2_1_to_V1_2_2 final : public Transition
{
    using This = V1_2_1_to_V1_2_2;

public:
    V1_2_1_to_V1_2_2() : Transition("1.2.1", "1.2.2")
    {
        on("BUILDING", &This::building);
        on("COIL:WaterToAirHP:Cooling", &This::coilWaterToAirHPCooling);
        on("COIL:WaterToAirHP:Heating", &This::coilWaterToAirHPHeating);
        on("DESICCANT DEHUMIDIFIER:SOLID", &This::desiccantDehumidifierSolid);
        on("DOMESTIC HOT WATER", &This::domesticHotWater);
        on("PLANT LOAD PROFILE", &This::plantLoadProfile);
        on("UNITARYSYSTEM:HEATPUMP:WATERTOAIR", &This::unitarysystemHeatpumpWatertoair);
        on("WindowShadingControl", &This::windowShadingControl);
    }

private:
    // BUILDING
    void building()
    {
        copyUnchanged();
        if (nFields == 8) {
            changed = true;
            if (same(out[8], "YES")) {
                out[6] = out[6] + "WithReflections";
                out[8] = "";
                nFields = 7;
            } else if (same(out[8], "NO")) {
                out[8] = "";
                nFields = 7;
            }
        }
    }

    // COIL:WaterToAirHP:Cooling
    void coilWaterToAirHPCooling()
    {
        out(1, 2) = in(1, 2);
        out[3] = "Water";
        out[4] = "R22";
        out(5, 6) = in(3, 4);
        out[7] = "0";
        out[8] = "0";
        out(9, 14) = in(5, 10);
        out[15] = in[13];
        out[16] = in[12];
        out(17, 22) = in(14, 19);
        out[23] = in[11];
        out[24] = "";
        nFields = 24;
    }

    // COIL:WaterToAirHP:Heating
    void coilWaterToAirHPHeating()
    {
        out(1, 2) = in(1, 2);
        out[3] = "Water";
        out[4] = "R22";
        out(5, 12) = in(3, 10);
        out[13] = in[12];
        out(14, 19) = in(13, 18);
        out[20] = in[11];
        out[21] = "";
        nFields = 21;
    }

    // DESICCANT DEHUMIDIFIER:SOLID
    void desiccantDehumidifierSolid()
    {
        copyUnchanged();
        if (out[7] == "LEAVING HUMRAT:BYPASS") {
            changed = true;
            out[7] = "FIXED LEAVING HUMRAT SETPOINT:BYPASS";
        }
    }

    // DOMESTIC HOT WATER
    void domesticHotWater()
    {
        out(1, 3) = in(1, 3);
        out[4] = "1.0";
        out[5] = in[4];
        out[5] = in[1] + ":FRF Sch";
        nFields = 6;
        // Need to write this out plus one more object....
        write();
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = in[1] + ":FRF Sch";
        out[2] = "";
        out[3] = "Through: 12/31";
        out[4] = "For: AllDays";
        out[5] = "Until: 24:00";
        out[6] = in[5];
        nFields = 6;
        write("SCHEDULE:COMPACT", nFields, out, newObject);
        written();
    }

    // PLANT LOAD PROFILE
    void plantLoadProfile()
    {
        out(1, 4) = in(1, 4);
        out[5] = "1.0";
        out[6] = in[5];
        nFields = 6;
    }

    // UNITARYSYSTEM:HEATPUMP:WATERTOAIR
    void unitarysystemHeatpumpWatertoair()
    {
        out(1, 11) = in(1, 11);
        out(12, 13) = in(13, 14);
        out[14] = "2.5";
        out[15] = "60";
        out[16] = "0.01";
        out[17] = "60";
        out(18, 24) = in(16, 22);
        nFields = 24;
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

std::unique_ptr<Transition> makeV1_2_1_to_V1_2_2() { return std::make_unique<V1_2_1_to_V1_2_2>(); }
