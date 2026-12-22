// EnergyPlus 7.0.0 to 7.1.0
#include "../core/Transition.h"

namespace {

class V7_0_0_to_V7_1_0 final : public Transition
{
    using This = V7_0_0_to_V7_1_0;

public:
    V7_0_0_to_V7_1_0() : Transition("7.0.0", "7.1.0")
    {
        on("AirLoopHVAC:OutdoorAirSystem:EquipmentList", &This::airLoopHVACOutdoorAirSystemEquipmentList);
        on("AirLoopHVAC:ReturnPlenum", &This::airLoopHVACReturnPlenum);
        on("Branch", &This::branch);
        on("Coil:Heating:DX:SingleSpeed", &This::coilHeatingDxSingleSpeed);
        on("Controller:MechanicalVentilation", &This::controllerMechanicalVentilation);
        on("Sizing:Zone", &This::sizingZone);
        on("SizingPeriod:DesignDay", &This::sizingPeriodDesignDay);
        on("WindowMaterial:Shade", &This::windowMaterialShade);
        on("ZoneHVAC:OutdoorAirUnit:EquipmentList", &This::zoneHVACOutdoorAirUnitEquipmentList);

        rename("AirLoopHVAC:UnitaryCoolOnly", "CoilSystem:Cooling:DX");
    }

private:
    // AirLoopHVAC:OutdoorAirSystem:EquipmentList
    void airLoopHVACOutdoorAirSystemEquipmentList()
    {
        copyFields();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (!same(out[arg], "AirLoopHVAC:UnitaryCoolOnly")) continue;
            out[arg] = "CoilSystem:Cooling:DX";
        }
    }

    // AirLoopHVAC:ReturnPlenum
    void airLoopHVACReturnPlenum()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // Branch
    void branch()
    {
        copyFields();
        // field 4 and every 5 thereafter is object type
        for (int arg = 4; arg <= nFields; arg += 5) {
            if (!same(out[arg], "AirLoopHVAC:UnitaryCoolOnly")) continue;
            out[arg] = "CoilSystem:Cooling:DX";
        }
    }

    // Coil:Heating:DX:SingleSpeed
    void coilHeatingDxSingleSpeed()
    {
        out(1, 5) = in(1, 5);
        out[6] = "";
        out(7, 15) = in(6, 14);
        out[16] = "";
        out(17, 23) = in(15, 21);
        if (nFields > 21) {
            out[24] = "";
            out[25] = in[22];
            nFields = 25;
        } else {
            nFields = 23;
        }
    }

    // Controller:MechanicalVentilation
    void controllerMechanicalVentilation()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        int nArgs = nFields;
        int nOut = 6;
        for (int arg = 5; arg <= nArgs; arg += 5) {
            out[nOut] = in[arg];
            ++nOut;
            out[nOut] = in[arg + 1];
            ++nOut;
            out[nOut] = "CM DSZAD " + in[arg];
            ++nOut;
        }
        --nOut;
        if (nOut < newObject.minFields) {
            out(nOut + 1, newObject.minFields) = "";
            nOut = newObject.minFields;
        }
        write(objectName, nOut, out, newObject);
        // create new object DesignSpecification:ZoneAirDistribution
        become("DesignSpecification:ZoneAirDistribution");
        for (int arg = 5; arg <= nArgs; arg += 5) {
            out[1] = "CM DSZAD " + in[arg];
            out[2] = in[arg + 2];
            out[3] = in[arg + 3];
            out[4] = in[arg + 4];
            nOut = 4;
            write(objectName, nOut, out, newObject);
        }
        written();
    }

    // Sizing:Zone
    void sizingZone()
    {
        out(1, 18) = in(1, 18);
        int nOut = 0;
        if (!in[19].empty() || !in[20].empty()) {
            out[19] = "SZ DZAD " + in[1];
            nOut = 19;
        } else {
            nOut = 18;
        }
        write(objectName, nOut, out, newObject);
        if (!in[19].empty() || !in[20].empty()) {
            become("DesignSpecification:ZoneAirDistribution");
            out[1] = "SZ DZAD " + in[1];
            out[2] = in[19];
            out[3] = in[20];
            if (out[3].empty()) {
                nOut = 2;
            } else {
                nOut = 3;
            }
            write(objectName, nOut, out, newObject);
        }
        written();
    }

    // SizingPeriod:DesignDay
    void sizingPeriodDesignDay()
    {
        out[1] = in[1];
        out[2] = in[12];
        out[3] = in[11];
        out[4] = in[13];
        out[5] = in[2];
        out[6] = in[3];
        if (nFields >= 17) {
            out[7] = in[17];
        } else {
            out[7] = "";
        }
        if (nFields >= 18) {
            out[8] = in[18];
        } else {
            out[8] = "";
        }
        out[9] = in[15];
        bool error = false;
        float testValue = 0;
        if (same(out[9], "Wetbulb") || same(out[9], "Wet-bulb") || out[9].empty()) {
            out[9] = "Wetbulb";
            out[10] = in[4];
            out[11] = in[16];
            out[12] = ""; // new field
            out[13] = ""; // new field
        } else if (same(out[9], "Dewpoint")) {
            out[10] = in[4];
            out[11] = in[16];
            out[12] = ""; // new field
            out[13] = ""; // new field
        } else if (same(out[9], "HumidityRatio")) {
            out[10] = "";
            out[11] = in[16];
            out[12] = in[4]; // new field
            out[13] = "";    // new field
        } else if (same(out[9], "Enthalpy")) {
            out[10] = "";
            out[11] = in[16];
            out[12] = ""; // new field
            testValue = number(in[4], error);
            if (!error) {
                testValue = testValue * 1000.0f;
                out[13] = roundDigits(testValue, 2);
            } else {
                out[13] = "invalid";
            }
        } else if (same(out[9], "Schedule")) {
            out[9] = "RelativeHumiditySchedule";
            out(10, 13) = "";
            out[11] = in[16];
        } else if (same(out[9], "WetBulbProfileMultiplierSchedule") || same(out[9], "WetBulbProfileDifferenceSchedule") ||
                   same(out[9], "WetBulbProfileDefaultMultipliers")) {
            out[10] = in[4];
            out[11] = in[16];
            out(12, 13) = "";
        }
        if (nFields >= 24) {
            out[14] = in[24];
        } else {
            out[14] = "";
        }
        out[15] = in[5];
        out[16] = in[6];
        out[17] = in[7];
        testValue = number(in[9], error);
        if (testValue == 0.0f) {
            out[18] = "No";
        } else if (testValue == 1.0f) {
            out[18] = "Yes";
        } else if (in[9].empty()) {
            out[18] = "";
        } else {
            out[18] = "invalid";
        }
        testValue = number(in[10], error);
        if (testValue == 0.0f) {
            out[19] = "No";
        } else if (testValue == 1.0f) {
            out[19] = "Yes";
        } else if (in[10].empty()) {
            out[19] = "";
        } else {
            out[19] = "invalid";
        }
        testValue = number(in[14], error);
        if (testValue == 0.0f) {
            out[20] = "No";
        } else if (testValue == 1.0f) {
            out[20] = "Yes";
        } else if (in[14].empty()) {
            out[20] = "";
        } else {
            out[20] = "invalid";
        }
        if (nFields >= 19) {
            out[21] = in[19];
        } else {
            out[21] = "ASHRAEClearSky";
        }
        if (nFields >= 20) {
            out[22] = in[20];
        } else {
            out[22] = "";
        }
        if (nFields >= 21) {
            out[23] = in[21];
        } else {
            out[23] = "";
        }
        if (nFields >= 22) {
            out[24] = in[22];
        } else {
            out[24] = "";
        }
        if (nFields >= 23) {
            out[25] = in[23];
        } else {
            out[25] = "";
        }
        if (same(out[21], "ASHRAEClearSky") || same(out[21], "ZhangHuang")) {
            out[26] = in[8];
            nFields = 26;
        } else {
            int arg = 25;
            if (!in[8].empty()) {
                message("Warning", "SizingPeriod:DesignDay object=\"" + out[1] + "\" " + newObject.name(21) + "=\"" + out[21] + "\" does not use " +
                                       newObject.name(26) + " but prior input was not blank. Copied to new field.");
                out[26] = in[8];
                arg = 26;
            }
            for (nFields = arg; nFields >= 21; --nFields) {
                if (!out[nFields].empty()) break;
            }
        }
    }

    // WindowMaterial:Shade
    void windowMaterialShade()
    {
        copyFields();
        if (out[7].empty()) out[7] = "0.0";
        if (out[8].empty()) out[8] = "0.003";
        if (out[9].empty()) out[9] = "0.1";
    }

    // ZoneHVAC:OutdoorAirUnit:EquipmentList
    void zoneHVACOutdoorAirUnitEquipmentList()
    {
        copyFields();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (!same(out[arg], "AirLoopHVAC:UnitaryCoolOnly")) continue;
            out[arg] = "CoilSystem:Cooling:DX";
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV7_0_0_to_V7_1_0() { return std::make_unique<V7_0_0_to_V7_1_0>(); }
