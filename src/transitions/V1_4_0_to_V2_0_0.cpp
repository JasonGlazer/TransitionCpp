// EnergyPlus 1.4.0 to 2.0.0
#include "../core/Transition.h"

namespace {

class V1_4_0_to_V2_0_0 final : public Transition
{
    using This = V1_4_0_to_V2_0_0;

public:
    V1_4_0_to_V2_0_0() : Transition("1.4.0", "2.0.0")
    {
        on("BRANCH", &This::branch);
        on("BUILDING", &This::building);
        on("CHILLER:COMBUSTION TURBINE", &This::chillerCombustionTurbine);
        on("CHILLER:CONST COP", &This::chillerConstCop);
        on("CHILLER:DIRECT FIRED ABSORPTION", &This::chillerDirectFiredAbsorption);
        on("CHILLER:ELECTRIC", &This::chillerElectric);
        on("CHILLER:ELECTRIC:EIR", &This::chillerElectricEir);
        on("CHILLER:ENGINEDRIVEN", &This::chillerEnginedriven);
        on("CHILLER:SPARK:ECHILLER", &This::chillerSparkEchiller);
        on("COIL:DX:CoolingBypassFactorEmpirical", &This::coilDxCoolingBypassFactorEmpirical);
        on("COIL:DX:CoolingHeatExchangerAssisted", &This::coilDxCoolingHeatExchangerAssisted);
        on("COIL:DX:MultiSpeed:CoolingEmpirical", &This::coilDxMultiSpeedCoolingEmpirical);
        on("COIL:Water:CoolingHeatExchangerAssisted", &This::coilWaterCoolingHeatExchangerAssisted);
        on("CoilPerformance:DX:CoolingBypassFactorEmpirical", &This::coilPerformanceDxCoolingBypassFactorEmpirical);
        on("COMPRESSOR RACK:REFRIGERATED CASE", &This::compressorRackRefrigeratedCase);
        on("DOMESTIC HOT WATER", &This::domesticHotWater);
        on("FURNACE:BLOWTHRU:HEATCOOL", &This::furnaceBlowthruHeatcool);
        on("FURNACE:BLOWTHRU:HEATONLY", &This::furnaceBlowthruHeatonly);
        on("UNIT VENTILATOR", &This::unitVentilator);
        on("UNITARYSYSTEM:BLOWTHRU:HEATCOOL", &This::furnaceBlowthruHeatcool);
        on("UNITARYSYSTEM:BLOWTHRU:HEATONLY", &This::furnaceBlowthruHeatonly);
        on("UNITARYSYSTEM:HEATPUMP:AIRTOAIR", &This::unitarysystemHeatpumpAirtoair);
        on("UnitarySystem:HeatPump:WaterToAir", &This::unitarySystemHeatPumpWaterToAir);
        on("WindowShadingControl", &This::windowShadingControl);
        on("ZONE SIZING", &This::zoneSizing);
    }

private:
    // BRANCH
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "FURNACE:BLOWTHRU:HEATONLY")) {
                out[arg] = "Furnace:HeatOnly";
                changed = true;
            } else if (same(out[arg], "UNITARYSYSTEM:BLOWTHRU:HEATONLY")) {
                out[arg] = "UnitarySystem:HeatOnly";
                changed = true;
            } else if (same(out[arg], "FURNACE:BLOWTHRU:HEATCOOL")) {
                out[arg] = "Furnace:HeatCool";
                changed = true;
            } else if (same(out[arg], "UNITARYSYSTEM:BLOWTHRU:HEATCOOL")) {
                out[arg] = "UnitarySystem:HeatCool";
                changed = true;
            } else if (same(out[arg], "DOMESTIC HOT WATER")) {
                out[arg] = "Water Use Connections";
                changed = true;
            }
        }
    }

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

    // CHILLER:COMBUSTION TURBINE
    void chillerCombustionTurbine()
    {
        copyFields();
        if (!same(in[2], "WATER COOLED") && !same(in[2], "WATER-COOLED")) {
            if (out[7].empty()) out[7] = in[1] + " CONDENSER INLET NODE";
            if (out[8].empty()) out[8] = in[1] + " CONDENSER OUTLET NODE";
            // Make outside air node...
            write("CHILLER:COMBUSTION TURBINE", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[7];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            return skip();
        }
        changed = false;
    }

    // CHILLER:CONST COP
    void chillerConstCop()
    {
        copyFields();
        if (!same(in[10], "WATER COOLED") && !same(in[10], "WATER-COOLED")) {
            if (out[8].empty()) out[8] = in[1] + " CONDENSER INLET NODE";
            if (out[9].empty()) out[9] = in[1] + " CONDENSER OUTLET NODE";
            // Make outside air node...
            write("CHILLER:CONST COP", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[8];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            return skip();
        }
        changed = false;
    }

    // CHILLER:DIRECT FIRED ABSORPTION
    void chillerDirectFiredAbsorption()
    {
        copyUnchanged();
        if (!same(in[30], "WATER COOLED") && !same(in[30], "WATER-COOLED")) {
            if (out[10].empty()) out[10] = in[1] + " CONDENSER INLET NODE";
            // Make outside air node...
            write("CHILLER:DIRECT FIRED ABSORPTION", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[10];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            written();
        } else {
            changed = false;
        }
    }

    // CHILLER:ELECTRIC
    void chillerElectric()
    {
        copyFields();
        if (!same(in[2], "WATER COOLED") && !same(in[2], "WATER-COOLED")) {
            if (out[7].empty()) out[7] = in[1] + " CONDENSER INLET NODE";
            if (out[8].empty()) out[8] = in[1] + " CONDENSER OUTLET NODE";
            // Make outside air node...
            write("CHILLER:ELECTRIC", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[7];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            return skip();
        }
        changed = false;
    }

    // CHILLER:ELECTRIC:EIR
    void chillerElectricEir()
    {
        copyFields();
        if (!same(in[19], "WATER COOLED") && !same(in[19], "WATER-COOLED")) {
            if (out[17].empty()) out[17] = in[1] + " CONDENSER INLET NODE";
            if (out[18].empty()) out[18] = in[1] + " CONDENSER OUTLET NODE";
            // Make outside air node...
            write("CHILLER:ELECTRIC:EIR", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[17];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            return skip();
        }
        changed = false;
    }

    // CHILLER:ENGINEDRIVEN
    void chillerEnginedriven()
    {
        copyFields();
        if (!same(in[2], "WATER COOLED") && !same(in[2], "WATER-COOLED")) {
            if (out[7].empty()) out[7] = in[1] + " CONDENSER INLET NODE";
            if (out[8].empty()) out[8] = in[1] + " CONDENSER OUTLET NODE";
            // Make outside air node...
            write("CHILLER:ENGINEDRIVEN", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[7];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            return skip();
        }
        changed = false;
    }

    // CHILLER:SPARK:ECHILLER
    void chillerSparkEchiller()
    {
        copyUnchanged();
        if (!same(in[2], "WATER COOLED") && !same(in[2], "WATER-COOLED")) {
            if (out[5].empty()) out[5] = in[1] + " CONDENSER INLET NODE";
            // Make outside air node...
            write("CHILLER:SPARK:ECHILLER", nFields, out, newObject);
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[5];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
            written();
        } else {
            changed = false;
        }
    }

    // COIL:DX:CoolingBypassFactorEmpirical
    void coilDxCoolingBypassFactorEmpirical()
    {
        changed = false;
        out(1, 18) = in(1, 18);
        // min args = 14
        if (nFields > 18) {
            out[19] = "Cooling Bypass DX Cooling Coil " + in[1] + " Condenser Node";
            out(20, 26) = in(19, 25);
            ++nFields;
        }
        write("COIL:DX:COOLINGBYPASSFACTOREMPIRICAL", nFields, out, newObject);
        if (nFields > 18) {
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = "Cooling Bypass DX Cooling Coil " + in[1] + " Condenser Node";
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
        }
        written();
    }

    // COIL:DX:CoolingHeatExchangerAssisted
    void coilDxCoolingHeatExchangerAssisted()
    {
        out[1] = in[1];
        out(2, 5) = in(4, 7);
        nFields = 5;
    }

    // COIL:DX:MultiSpeed:CoolingEmpirical
    void coilDxMultiSpeedCoolingEmpirical()
    {
        changed = false;
        out(1, 20) = in(1, 20);
        // min args = 20
        if (nFields > 20) {
            out[21] = "Multispeed Cooling DX Cooling Coil " + in[1] + " Condenser Node";
            out(22, 30) = in(21, 29);
            ++nFields;
        }
        write("COIL:DX:MULTISPEED:COOLINGEMPIRICAL", nFields, out, newObject);
        if (nFields > 20) {
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = "Multispeed Cooling DX Cooling Coil " + in[1] + " Condenser Node";
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
        }
        written();
    }

    // COIL:Water:CoolingHeatExchangerAssisted
    void coilWaterCoolingHeatExchangerAssisted()
    {
        out[1] = in[1];
        out(2, 5) = in(4, 7);
        nFields = 5;
    }

    // CoilPerformance:DX:CoolingBypassFactorEmpirical
    void coilPerformanceDxCoolingBypassFactorEmpirical()
    {
        changed = false;
        out(1, 16) = in(1, 16);
        // min args = 12
        if (nFields > 16) {
            out[17] = "CoilPerformance:DX " + in[1] + " Condenser Node";
            out(22, 30) = in(21, 29);
            ++nFields;
        }
        write("COILPERFORMANCE:DX:COOLINGBYPASSFACTOREMPIRICAL", nFields, out, newObject);
        if (nFields > 16) {
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = "CoilPerformance:DX " + in[1] + " Condenser Node";
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
        }
        written();
    }

    // COMPRESSOR RACK:REFRIGERATED CASE
    void compressorRackRefrigeratedCase()
    {
        out(1, 6) = in(1, 6);
        out[7] = "Air Cooled";
        out(8, 14) = "";
        if (same(out[2], "OUTDOORS")) {
            out[15] = "COMPRESSOR RACK:REFRIGERATED CASE " + out[1] + " Condenser Node";
        } else {
            out[15] = "";
        }
        out[16] = "General";
        out(17, nFields + 10) = in(7, nFields);
        nFields += 10;
        write("COMPRESSOR RACK:REFRIGERATED CASE", nFields, out, newObject);
        if (same(out[2], "OUTDOORS")) {
            newObject = definition("OUTSIDE AIR NODE");
            out[1] = out[15];
            nFields = 2;
            out[2] = "-1";
            write("OUTSIDE AIR NODE", nFields, out, newObject);
        }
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

    // FURNACE:BLOWTHRU:HEATCOOL
    // UNITARYSYSTEM:BLOWTHRU:HEATCOOL
    void furnaceBlowthruHeatcool()
    {
        Text newName;
        if (same(idf[num].name, "FURNACE:BLOWTHRU:HEATCOOL")) {
            newName = "FURNACE:HEATCOOL";
            newObject = definition(newName);
        } else {
            newName = "UNITARYSYSTEM:HEATCOOL";
            newObject = definition(newName);
        }
        out(1, 4) = in(1, 4);
        bool allzeroes = false;
        if (same(in[5], "CYCFANCYCCOIL")) {
            out[5] = newName + " " + in[1] + " Cycling Schedule";
            allzeroes = true;
        } else if (same(in[5], "CONTFANCYCCOIL")) {
            out[5] = newName + " " + in[1] + " Continuous Schedule";
            allzeroes = false;
        } else {
            out[5] = "Invalid option " + in[5];
            allzeroes = true;
        }
        out(6, 7) = in(7, 8);
        out[8] = in[8];
        if (allzeroes) {
            out[9] = "0";
        } else {
            out[9] = in[8];
        }
        out(10, 13) = in(9, 12);
        out[14] = "blow through";
        out(15, 16) = in(14, 15);
        out(17, 18) = in(18, 19);
        if (same(in[22], "NO")) {
            in[22] = "None";
        } else if (same(in[22], "YES")) {
            in[22] = "CoolReheat";
        } else {
            in[22] = "";
        }
        out(19, 21) = in(22, 24);
        nFields = 21;
        write(newName, nFields, out, newObject);
        if (sub(out[5], 1, 7) == "Invalid") return skip();
        // Add ScheduleType
        newObject = definition("SCHEDULETYPE");
        out[1] = out[5] + " Type";
        nFields = 1;
        write("SCHEDULETYPE", nFields, out, newObject);
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = out[5];
        out[2] = out[5] + " Type";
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
        return skip();
    }

    // FURNACE:BLOWTHRU:HEATONLY
    // UNITARYSYSTEM:BLOWTHRU:HEATONLY
    void furnaceBlowthruHeatonly()
    {
        Text newName;
        if (same(idf[num].name, "FURNACE:BLOWTHRU:HEATONLY")) {
            newName = "FURNACE:HEATONLY";
            newObject = definition(newName);
        } else {
            newName = "UNITARYSYSTEM:HEATONLY";
            newObject = definition(newName);
        }
        out(1, 4) = in(1, 4);
        bool allzeroes = false;
        if (same(in[5], "CYCFANCYCCOIL")) {
            out[5] = newName + " " + in[1] + " Cycling Schedule";
            allzeroes = true;
        } else if (same(in[5], "CONTFANCYCCOIL")) {
            out[5] = newName + " " + in[1] + " Continuous Schedule";
            allzeroes = false;
        } else {
            out[5] = "Invalid option " + in[5];
            allzeroes = true;
        }
        out(6, 11) = in(7, 12);
        out[12] = "blow through";
        out(13, 14) = in(14, 15);
        nFields = 14;
        // Need to write this out plus one more object....
        write(newName, nFields, out, newObject);
        if (sub(out[5], 1, 7) == "Invalid") return skip();
        // Add ScheduleType
        newObject = definition("SCHEDULETYPE");
        out[1] = out[5] + " Type";
        nFields = 1;
        write("SCHEDULETYPE", nFields, out, newObject);
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = out[5];
        out[2] = out[5] + " Type";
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

    // UNIT VENTILATOR
    void unitVentilator()
    {
        out(1, 2) = in(1, 2);
        out(9, 11) = in(3, 5);
        out[15] = in[6];
        out(3, 4) = in(7, 8);
        out[6] = in[9];
        out[8] = in[10];
        out(12, 14) = in(11, 13);
        out[7] = in[14];
        out[5] = in[15];
        if (!in[28].empty()) {
            out[16] = "Heating and Cooling";
        } else {
            out[16] = "Heating";
        }
        out(17, 18) = in(16, 17);
        out(19, 20) = in(20, 21);
        out[22] = in[22];
        out(23, 24) = in(26, 27);
        out[21] = in[28];
        nFields = 24;
        write("UNIT VENTILATOR", nFields, out, newObject);
        newObject = definition("OUTSIDE AIR NODE");
        out[1] = out[9];
        nFields = 2;
        out[2] = "-1";
        write("OUTSIDE AIR NODE", nFields, out, newObject);
        written();
    }

    // UNITARYSYSTEM:HEATPUMP:AIRTOAIR
    void unitarysystemHeatpumpAirtoair()
    {
        out(1, 4) = in(1, 4);
        out(5, 6) = in[5];
        if (same(in[25], "CYCFANCYCCOMP")) {
            out[7] = "0";
        } else if (same(in[25], "CONTFANCYCCOMP")) {
            out[7] = in[5];
        } else {
            out[7] = "";
        }
        out(8, 13) = in(6, 11);
        out(14, 15) = in(15, 16);
        out(16, 17) = in(19, 20);
        out(18, 20) = in(22, 24);
        bool allzeroes = false;
        if (same(in[25], "CYCFANCYCCOMP")) {
            out[21] = "UNITARYSYSTEM:HEATPUMP:AIRTOAIR " + in[1] + " Cycling Schedule";
            allzeroes = true;
        } else if (same(in[25], "CONTFANCYCCOMP")) {
            out[21] = "UNITARYSYSTEM:HEATPUMP:AIRTOAIR " + in[1] + " Continuous Schedule";
            allzeroes = false;
        } else {
            out[21] = "Invalid option " + in[25];
            allzeroes = true;
        }
        nFields = 21;
        write("UNITARYSYSTEM:HEATPUMP:AIRTOAIR", nFields, out, newObject);
        if (sub(out[21], 1, 7) == "Invalid") return skip();
        // Add ScheduleType
        newObject = definition("SCHEDULETYPE");
        out[1] = out[21] + " Type";
        nFields = 1;
        write("SCHEDULETYPE", nFields, out, newObject);
        // Add Compact Schedule
        newObject = definition("SCHEDULE:COMPACT");
        out[1] = out[21];
        out[2] = out[21] + " Type";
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
        changed = false;
        out(1, 23) = in(1, 23);
        out[24] = "Water to Air HP " + in[1] + " Condenser Node";
        out(25, 26) = in(24, 25);
        nFields = 26;
        write("UNITARYSYSTEM:HEATPUMP:WATERTOAIR", nFields, out, newObject);
        newObject = definition("OUTSIDE AIR NODE");
        out[1] = "Water to Air HP " + in[1] + " Condenser Node";
        nFields = 2;
        out[2] = "-1";
        write("OUTSIDE AIR NODE", nFields, out, newObject);
        written();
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
        // Old -- constant changes.
    }

    // ZONE SIZING
    void zoneSizing()
    {
        out(1, 7) = in(1, 7);
        out[8] = "0.0";
        out(9, 12) = in(8, 11);
        out(13, 15) = "  ";
        out(16, 17) = in(12, 13);
        out(18, 20) = "  ";
        nFields = 20;
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_4_0_to_V2_0_0() { return std::make_unique<V1_4_0_to_V2_0_0>(); }
