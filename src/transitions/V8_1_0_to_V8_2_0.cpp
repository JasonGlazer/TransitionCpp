// EnergyPlus 8.1.0 to 8.2.0
#include "../core/Transition.h"

namespace {

class V8_1_0_to_V8_2_0 final : public Transition
{
    using This = V8_1_0_to_V8_2_0;

public:
    V8_1_0_to_V8_2_0() : Transition("8.1.0", "8.2.0")
    {
        on("CondenserLoop", &This::plantLoop);
        on("HVACTemplate:Plant:ChilledWaterLoop", &This::hvacTemplatePlantChilledWaterLoop);
        on("HVACTemplate:Plant:HotWaterLoop", &This::hvacTemplatePlantHotWaterLoop);
        on("HVACTemplate:Plant:MixedWaterLoop", &This::hvacTemplatePlantMixedWaterLoop);
        on("PlantLoop", &This::plantLoop);
        on("Sizing:System", &This::sizingSystem);
        on("ZoneHVAC:Baseboard:Convective:Electric", &This::zoneHVACBaseboardConvectiveElectric);
        on("ZoneHVAC:Baseboard:Convective:Water", &This::zoneHVACBaseboardConvectiveWater);
        on("ZoneHVAC:Baseboard:RadiantConvective:Electric", &This::zoneHVACBaseboardRadiantConvectiveElectric);
        on("ZoneHVAC:Baseboard:RadiantConvective:Steam", &This::zoneHVACBaseboardRadiantConvectiveSteam);
        on("ZoneHVAC:Baseboard:RadiantConvective:Water", &This::zoneHVACBaseboardRadiantConvectiveWater);
        on("ZoneHVAC:HighTemperatureRadiant", &This::zoneHVACHighTemperatureRadiant);
        on("ZoneHVAC:LowTemperatureRadiant:Electric", &This::zoneHVACLowTemperatureRadiantElectric);
        on("ZoneHVAC:LowTemperatureRadiant:VariableFlow", &This::zoneHVACLowTemperatureRadiantVariableFlow);
        on("ZoneHVAC:UnitHeater", &This::zoneHVACUnitHeater);
        on("ZoneHVAC:UnitVentilator", &This::zoneHVACUnitVentilator);
    }

private:
    // HVACTemplate:Plant:ChilledWaterLoop
    void hvacTemplatePlantChilledWaterLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 32, the chw loop load distribution type and make a decision:
        if (same(in[32], "SEQUENTIAL")) {
            out[32] = "SequentialLoad";
        } else if (same(in[32], "UNIFORM")) {
            out[32] = "UniformLoad";
        } else {
            out[32] = in[32]; // Redundant, but clear
        }
        // then check the value of 33, the cond loop load distribution type and make a decision:
        if (same(in[33], "SEQUENTIAL")) {
            out[33] = "SequentialLoad";
        } else if (same(in[33], "UNIFORM")) {
            out[33] = "UniformLoad";
        } else {
            out[33] = in[33]; // Redundant, but clear
        }
    }

    // HVACTemplate:Plant:HotWaterLoop
    void hvacTemplatePlantHotWaterLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 21, the load distribution type and make a decision:
        if (same(in[21], "SEQUENTIAL")) {
            out[21] = "SequentialLoad";
        } else if (same(in[21], "UNIFORM")) {
            out[21] = "UniformLoad";
        } else {
            out[21] = in[21]; // Redundant, but clear
        }
    }

    // HVACTemplate:Plant:MixedWaterLoop
    void hvacTemplatePlantMixedWaterLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 17, the load distribution type and make a decision:
        if (same(in[17], "SEQUENTIAL")) {
            out[17] = "SequentialLoad";
        } else if (same(in[17], "UNIFORM")) {
            out[17] = "UniformLoad";
        } else {
            out[17] = in[17]; // Redundant, but clear
        }
    }

    // PlantLoop
    // CondenserLoop
    void plantLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 19 and make a decision:
        if (same(in[19], "SEQUENTIAL")) {
            out[19] = "SequentialLoad";
        } else if (same(in[19], "UNIFORM")) {
            out[19] = "UniformLoad";
        } else {
            out[19] = in[19]; // Redundant, but clear
        }
    }

    // Sizing:System
    void sizingSystem()
    {
        // nothing for fields 1 - 17
        out(1, 17) = in(1, 17);
        // add three more fields for air flow rate entry options
        out(18, 20) = "";
        nFields += 3;
        // just shift the next 2 fields
        out(21, 22) = in(18, 19);
        // then insert 4 new fields
        out(23, 26) = "";
        nFields += 4;
        // then shift the next 2 fields
        out(27, 28) = in(20, 21);
        // although there are new fields added to the end, they dont need to be filled out, so dont worry about them
    }

    // ZoneHVAC:Baseboard:Convective:Electric
    void zoneHVACBaseboardConvectiveElectric()
    {
        // nothing for fields 1-2
        out(1, 2) = in(1, 2);
        // the new field 3 is a switch and the old 4 is moved into the new 4
        out[3] = "HeatingDesignCapacity";
        out[4] = in[3];
        out(5, 6) = "";
        out[7] = in[4];
        nFields += 3;
    }

    // ZoneHVAC:Baseboard:Convective:Water
    void zoneHVACBaseboardConvectiveWater()
    {
        // nothing for fields 1-4
        out(1, 4) = in(1, 4);
        // the new field 5 is a switch and there wasn't an entry before, so leave 6 blank (autosize)
        out[5] = "HeatingDesignCapacity";
        out[6] = "Autosize";
        out(7, 8) = "";
        out(9, 11) = in(5, 7);
        nFields += 4;
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Electric
    void zoneHVACBaseboardRadiantConvectiveElectric()
    {
        // nothing for fields 1-6
        out(1, 2) = in(1, 2);
        // the new field 3 is a switch and the old 4 is moved into the new 4
        out[3] = "HeatingDesignCapacity";
        out[4] = in[3];
        out(5, 6) = "";
        out(7, 209) = in(4, 206);
        nFields += 3;
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Steam
    void zoneHVACBaseboardRadiantConvectiveSteam()
    {
        // nothing for fields 1-4
        out(1, 4) = in(1, 4);
        // the new field 5 is a switch and there wasn't an entry before, so leave 6 blank (autosize)
        out[5] = "HeatingDesignCapacity";
        out[6] = "Autosize";
        out(7, 8) = "";
        out(9, 213) = in(5, 209);
        nFields += 4;
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Water
    void zoneHVACBaseboardRadiantConvectiveWater()
    {
        // nothing for fields 1-6
        out(1, 6) = in(1, 6);
        // the new field 7 is a switch and the old 6 is moved into the new 8
        out[7] = "HeatingDesignCapacity";
        out[8] = in[7];
        out(9, 10) = "";
        out(11, 214) = in(8, 211);
        nFields += 3;
    }

    // ZoneHVAC:HighTemperatureRadiant
    void zoneHVACHighTemperatureRadiant()
    {
        // nothing for fields 1-3
        out(1, 3) = in(1, 3);
        // the new field 4 is a switch and the old 4 is moved into the new 5
        out[4] = "HeatingDesignCapacity";
        out[5] = in[4];
        out(6, 7) = "";
        out(8, 216) = in(5, 213);
        nFields += 3;
    }

    // ZoneHVAC:LowTemperatureRadiant:Electric
    void zoneHVACLowTemperatureRadiantElectric()
    {
        // nothing for fields 1-4
        out(1, 4) = in(1, 4);
        // the new field 5 is a switch and the old 5 is moved into the new 6
        out[5] = "HeatingDesignCapacity";
        out[6] = in[5];
        out(7, 8) = "";
        out(9, 11) = in(6, 8);
        nFields += 3;
    }

    // ZoneHVAC:LowTemperatureRadiant:VariableFlow
    void zoneHVACLowTemperatureRadiantVariableFlow()
    {
        // nothing for fields 1-7
        out(1, 7) = in(1, 7);
        // the new field 8 is a switch and there wasn't an entry before, so leave 9 blank (autosize)
        out[8] = "HeatingDesignCapacity";
        out[9] = "Autosize";
        out(10, 11) = "";
        nFields += 4;
        // shift 8-12 to 12-16
        out(12, 16) = in(8, 12);
        // the new field 17 is a switch and there wasn't an entry before, so leave 18 blank (autosize)
        out[17] = "CoolingDesignCapacity";
        out[18] = "Autosize";
        out(19, 20) = "";
        nFields += 4;
        out(21, 29) = in(13, 21);
    }

    // ZoneHVAC:UnitHeater
    void zoneHVACUnitHeater()
    {
        out(1, 7) = in(1, 7);
        // delete field 8
        // ..nothing with in[8] then
        // move fields 9 and 10 to now be 8 and 9
        out(8, 9) = in(9, 10);
        // add blank for the optional schedule
        out[10] = "";
        // conditionally apply field 11 (A10)
        if (same(in[8], "ONOFF")) {
            out[11] = "No";
        } else if (same(in[8], "CONTINUOUS")) {
            out[11] = "Yes";
        } else {
            warning("Invalid fan control type in original v8.1 idf...expected onoff or continuous...assuming onoff");
            out[11] = "No";
        }
        // the net effect here is the addition of 1 field
        out(12, 15) = in(11, 14);
        ++nFields;
    }

    // ZoneHVAC:UnitVentilator
    void zoneHVACUnitVentilator()
    {
        out(1, 16) = in(1, 16);
        if (nFields > 16) {
            out[17] = "";
            if (nFields > 17) out(18, nFields + 1) = in(17, nFields);
        }
        ++nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_1_0_to_V8_2_0() { return std::make_unique<V8_1_0_to_V8_2_0>(); }
