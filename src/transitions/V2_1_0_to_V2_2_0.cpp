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
        custom("airConditionerWindowCycling", &This::airConditionerWindowCycling);
        custom("domesticHotWater", &This::domesticHotWater);
        custom("electricLoadCenterGenerators", &This::electricLoadCenterGenerators);
        custom("generatorPvEquivalentOneDiode", &This::generatorPvEquivalentOneDiode);
        custom("packagedterminalHeatpumpAirtoair", &This::packagedterminalHeatpumpAirtoair);
        custom("unitarySystemHeatPumpWaterToAir", &This::unitarySystemHeatPumpWaterToAir);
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
};

} // namespace

std::unique_ptr<Transition> makeV2_1_0_to_V2_2_0() { return std::make_unique<V2_1_0_to_V2_2_0>(); }
