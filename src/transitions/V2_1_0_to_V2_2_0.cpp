// EnergyPlus 2.1.0 to 2.2.0
#include "../core/Transition.h"
#include "PlantLoopConnection.h"

namespace {

class V2_1_0_to_V2_2_0 final : public PlantLoopConnectionTransition
{
    using This = V2_1_0_to_V2_2_0;

public:
    V2_1_0_to_V2_2_0() : PlantLoopConnectionTransition("2.1.0", "2.2.0")
    {
        on("AIR CONDITIONER:WINDOW:CYCLING", &This::airConditionerWindowCycling);
        on("BRANCH", &This::branch);
        on("COMPACT HVAC:SYSTEM:UNITARY", &This::compactHvacSystemUnitary);
        on("COMPACT HVAC:SYSTEM:VAV", &This::compactHvacSystemVav);
        on("CONTROLLER:OUTSIDE AIR", &This::controllerOutsideAir);
        on("CONTROLLER:STAND ALONE ERV", &This::controllerStandAloneErv);
        on("CROSS MIXING", &This::mixing);
        on("DOMESTIC HOT WATER", &This::domesticHotWater);
        on("ELECTRIC EQUIPMENT", &This::electricEquipment);
        on("ELECTRIC LOAD CENTER:GENERATORS", &This::electricLoadCenterGenerators);
        on("ENERGY RECOVERY VENTILATOR:STAND ALONE", &This::energyRecoveryVentilatorStandAlone);
        on("GAS EQUIPMENT", &This::electricEquipment);
        on("GENERATOR:PV:EQUIVALENT ONE-DIODE", &This::generatorPvEquivalentOneDiode);
        on("HOT WATER EQUIPMENT", &This::electricEquipment);
        on("INFILTRATION", &This::infiltration);
        on("LIGHTS", &This::lights);
        on("MIXING", &This::mixing);
        on("OTHER EQUIPMENT", &This::electricEquipment);
        on("PACKAGEDTERMINAL:HEATPUMP:AIRTOAIR", &This::packagedterminalHeatpumpAirtoair);
        on("PEOPLE", &This::people);
        on("STEAM EQUIPMENT", &This::electricEquipment);
        on("UnitarySystem:HeatPump:WaterToAir", &This::unitarySystemHeatPumpWaterToAir);
        on("VENTILATION", &This::ventilation);
        on("WindowShadingControl", &This::windowShadingControl);
    }

private:
    bool allzeroes = false;

    void preprocess() override { replacePlantLoopConnections(namesBefore30); }

    // AIR CONDITIONER:WINDOW:CYCLING
    void airConditionerWindowCycling()
    {
        copyFields();
        if (same(in[12], "CYCFANCYCCOMP")) {
            out[12] = "Air Conditioner:Window " + in[1] + " Cycling Fan Schedule";
            allzeroes = true;
        } else if (same(in[12], "CONTFANCYCCOMP")) {
            out[12] = "Air Conditioner:Window " + in[1] + " Continuous Fan Schedule";
            allzeroes = false;
        } else {
            out[12] = "Invalid Supply air fan operating mode " + in[12];
        }
        // Need to write this out plus more objects....
        write();
        if (sub(out[12], 1, 7) == "Invalid") return skip();
        // Add ScheduleType
        newObject = definition("SCHEDULETYPE");
        out[1] = out[12] + " Type";
        nFields = 1;
        write("SCHEDULETYPE", nFields, out, newObject);
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = out[12];
        out[2] = out[12] + " Type";
        out[3] = "Through: 12/31";
        out[4] = "For: AllDays";
        out[5] = "Until: 24:00";
        if (allzeroes) {
            out[6] = "0";
        } else {
            out[6] = "1";
        }
        nFields = 6;
        write("SCHEDULE:COMPACT", nFields, out, newObject);
        written();
    }

    // BRANCH
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "DOMESTIC HOT WATER")) {
                out[arg] = "Water Use Connections";
                changed = true;
            }
        }
    }

    // COMPACT HVAC:SYSTEM:UNITARY
    void compactHvacSystemUnitary()
    {
        copyFields();
        for (int arg = 25; arg <= 27; ++arg) {
            if (number(out[arg]) == 0.0f) out[arg] = "";
        }
    }

    // COMPACT HVAC:SYSTEM:VAV
    void compactHvacSystemVav()
    {
        copyFields();
        for (int arg = 31; arg <= 33; ++arg) {
            if (number(out[arg]) == 0.0f) out[arg] = "";
        }
    }

    // CONTROLLER:OUTSIDE AIR
    void controllerOutsideAir()
    {
        out(1, 13) = in(1, 13);
        for (int arg = 11; arg <= 13; ++arg) {
            if (number(out[arg]) == 0.0f) out[arg] = "";
        }
        out(14, 15) = "";
        out(16, 19) = in(14, 17);
        nFields += 2;
    }

    // CONTROLLER:STAND ALONE ERV
    void controllerStandAloneErv()
    {
        out[1] = in[1];
        out(2, 4) = in(3, 5);
        --nFields;
        for (int arg = 2; arg <= 4; ++arg) {
            if (number(out[arg]) == 0.0f) out[arg] = "";
        }
        out(5, 6) = "";
        out(7, 8) = in(8, 9);
    }

    // DOMESTIC HOT WATER
    void domesticHotWater()
    {
        changed = false;
        // Transition to new object name=> Water Use Equipment
        // Put Water connections object first..
        if (!in[2].empty() || !in[3].empty()) {
            out[1] = in[1];
            out(2, 3) = in(2, 3);
            out(4, 6) = "";
            out[7] = in[6];
            out(8, 10) = "";
            out[11] = in[1];
            nFields = 11;
            write("WATER USE CONNECTIONS", nFields, out);
        }
        out[1] = in[1];
        out[2] = in[7];
        out[3] = in[4];
        out[4] = in[5];
        out(5, 6) = "";
        out[7] = in[6];
        nFields = 7;
        write("WATER USE EQUIPMENT", nFields, out);
        written();
    }

    // ELECTRIC EQUIPMENT
    // GAS EQUIPMENT
    // HOT WATER EQUIPMENT
    // STEAM EQUIPMENT
    // OTHER EQUIPMENT
    void electricEquipment()
    {
        out(1, 3) = in(1, 3);
        out[4] = "equipment level";
        out[5] = in[4];
        out(6, 7) = "";
        out(8, 11) = in(5, 8);
        for (int var = 11; var >= 1; --var) {
            if (out[var].empty()) continue;
            nFields = var;
            break;
        }
    }

    // ELECTRIC LOAD CENTER:GENERATORS
    void electricLoadCenterGenerators()
    {
        out[1] = in[1];
        int numSets = 0;
        int arg = 0;
        for (arg = 2; arg <= nFields; arg += 4) {
            if (!in[arg].empty()) ++numSets;
        }
        int oArg = 2;
        arg = 2;
        for (int setNum = 1; setNum <= numSets; ++setNum) {
            out(oArg, oArg + 3) = in(arg, arg + 3);
            out[oArg + 4] = "";
            oArg += 5;
            arg += 4;
        }
        nFields = oArg - 1;
    }

    // ENERGY RECOVERY VENTILATOR:STAND ALONE
    void energyRecoveryVentilatorStandAlone()
    {
        out(1, 4) = in(1, 4);
        out[5] = in[7];
        out(6, 8) = in(10, 12);
        nFields -= 4;
    }

    // GENERATOR:PV:EQUIVALENT ONE-DIODE
    void generatorPvEquivalentOneDiode()
    {
        out(1, 3) = in(1, 3);
        bool error = false;
        int saveNumber = static_cast<int>(number(in[4], error));
        if (!error) {
            if (saveNumber == 1) {
                out[4] = "Decoupled NOCT Conditions";
            } else if (saveNumber == 2) {
                out[4] = "Decoupled Ulleberg Dynamic";
            } else {
                out[4] = "";
            }
        } else {
            out[4] = "";
        }
        out(5, 24) = in(5, 24);
        out[25] = "1.0";
        out[26] = "1.E+6";
        nFields = 26;
    }

    // INFILTRATION
    void infiltration()
    {
        out(1, 3) = in(1, 3);
        out[4] = "flow/zone";
        out[5] = in[4];
        out(6, 8) = "";
        out(9, 12) = in(5, 8);
        for (int var = 12; var >= 1; --var) {
            if (out[var].empty()) continue;
            nFields = var;
            break;
        }
    }

    // LIGHTS
    void lights()
    {
        out(1, 3) = in(1, 3);
        out[4] = "lighting level";
        out[5] = in[4];
        out(6, 7) = "";
        out(8, 15) = in(5, 12);
        for (int var = 15; var >= 1; --var) {
            if (out[var].empty()) continue;
            nFields = var;
            break;
        }
    }

    // MIXING
    // CROSS MIXING
    void mixing()
    {
        out(1, 3) = in(1, 3);
        out[4] = "flow/zone";
        out[5] = in[4];
        out(6, 8) = "";
        out(9, 12) = in(5, 8);
        for (int var = 12; var >= 1; --var) {
            if (out[var].empty()) continue;
            nFields = var;
            break;
        }
    }

    // PACKAGEDTERMINAL:HEATPUMP:AIRTOAIR
    void packagedterminalHeatpumpAirtoair()
    {
        out(1, 4) = in(1, 4);
        out(5, 25) = in(7, 27);
        nFields -= 2;
        if (same(in[28], "CYCFANCYCCOMP")) {
            out[26] = "PackagedTerminal:HeatPump:AirToAir " + in[1] + " Cycling Fan Schedule";
            allzeroes = true;
        } else if (same(in[28], "CONTFANCYCCOMP")) {
            out[26] = "PackagedTerminal:HeatPump:AirToAir " + in[1] + " Continuous Fan Schedule";
            allzeroes = false;
        } else {
            out[26] = "Invalid Supply air fan operating mode " + in[28];
        }
        // Need to write this out plus more objects....
        write();
        if (sub(out[28], 1, 7) == "Invalid") return skip();
        // Add ScheduleType
        newObject = definition("SCHEDULETYPE");
        out[1] = out[26] + " Type";
        nFields = 1;
        write("SCHEDULETYPE", nFields, out, newObject);
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = out[26];
        out[2] = out[26] + " Type";
        out[3] = "Through: 12/31";
        out[4] = "For: AllDays";
        out[5] = "Until: 24:00";
        if (allzeroes) {
            out[6] = "0";
        } else {
            out[6] = "1";
        }
        nFields = 6;
        write("SCHEDULE:COMPACT", nFields, out, newObject);
        written();
    }

    // PEOPLE
    void people()
    {
        out(1, 2) = in(1, 2);
        out[3] = in[4];
        out[4] = "people";
        out[5] = in[3];
        out(6, 7) = "";
        out[8] = in[5];
        if (nFields >= 15) { // user sensible fraction
            out[9] = in[15];
        } else {
            out[9] = "";
        }
        out[10] = in[6];
        if (nFields >= 16) { // ashrae comfort
            out[11] = in[16];
        } else {
            out[11] = "";
        }
        out[12] = in[7];
        out(13, 19) = in(8, 14);
        for (int var = 19; var >= 1; --var) {
            if (out[var].empty()) continue;
            nFields = var;
            break;
        }
    }

    // UnitarySystem:HeatPump:WaterToAir
    void unitarySystemHeatPumpWaterToAir()
    {
        out(1, 25) = in(1, 25);
        if (same(in[26], "CYCFANCYCCOMP")) {
            out[26] = "UnitarySystem:HeatPump:WaterToAir " + in[1] + " Cycling Fan Schedule";
            allzeroes = true;
        } else if (same(in[26], "CONTFANCYCCOMP")) {
            out[26] = "UnitarySystem:HeatPump:WaterToAir " + in[1] + " Continuous Fan Schedule";
            allzeroes = false;
        } else {
            out[26] = "Invalid Supply air fan operating mode " + in[26];
        }
        // Need to write this out plus more objects....
        write();
        if (sub(out[26], 1, 7) == "Invalid") return skip();
        // Add ScheduleType
        newObject = definition("SCHEDULETYPE");
        out[1] = out[26] + " Type";
        nFields = 1;
        write("SCHEDULETYPE", nFields, out, newObject);
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = out[26];
        out[2] = out[26] + " Type";
        out[3] = "Through: 12/31";
        out[4] = "For: AllDays";
        out[5] = "Until: 24:00";
        if (allzeroes) {
            out[6] = "0";
        } else {
            out[6] = "1";
        }
        nFields = 6;
        write("SCHEDULE:COMPACT", nFields, out, newObject);
        written();
    }

    // VENTILATION
    void ventilation()
    {
        out(1, 3) = in(1, 3);
        out[4] = "flow/zone";
        out[5] = in[4];
        out(6, 8) = "";
        out(9, 15) = in(7, 13);
        out[16] = in[5];
        out[17] = "";
        out[18] = in[14];
        out[19] = "";
        out[20] = in[6];
        out[21] = "";
        out[22] = in[15];
        out[23] = "";
        out[24] = in[16];
        out[25] = "";
        out[26] = in[17];
        for (int var = 26; var >= 1; --var) {
            if (out[var].empty()) continue;
            nFields = var;
            break;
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

std::unique_ptr<Transition> makeV2_1_0_to_V2_2_0() { return std::make_unique<V2_1_0_to_V2_2_0>(); }
