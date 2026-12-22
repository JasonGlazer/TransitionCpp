// EnergyPlus 8.6.0 to 8.7.0
#include "../core/Transition.h"

namespace {

class V8_6_0_to_V8_7_0 final : public Transition
{
    using This = V8_6_0_to_V8_7_0;

public:
    V8_6_0_to_V8_7_0() : Transition("8.6.0", "8.7.0")
    {
        on("AirflowNetwork:Distribution:Component:Duct", &This::airflowNetworkDistributionComponentDuct);
        on("AirflowNetwork:SimulationControl", &This::airflowNetworkSimulationControl);
        on("Coil:Cooling:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("Coil:Heating:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("CoolingTower:SingleSpeed", &This::coolingTowerSingleSpeed);
        on("CoolingTower:TwoSpeed", &This::coolingTowerTwoSpeed);
        on("CoolingTower:VariableSpeed:Merkel", &This::coolingTowerVariableSpeedMerkel);
        on("WaterHeater:HeatPump:WrappedCondenser", &This::waterHeaterHeatPumpWrappedCondenser);
        on("ZoneCapacitanceMultiplier:ResearchSpecial", &This::zoneCapacitanceMultiplierResearchSpecial);
    }

private:
    // AirflowNetwork:Distribution:Component:Duct
    void airflowNetworkDistributionComponentDuct()
    {
        objectName = "AirflowNetwork:Distribution:Component:Duct";
        out(1, 6) = in(1, 6);
        float afnDuctUVal = number(in[7]);
        const float afnDuctFracRcond = 0.815384615f;
        out[7] = fixed(afnDuctUVal / afnDuctFracRcond, 10, 6);
        out[8] = in[8];
        const float afnDuctFracRout = 0.153846154f;
        out[9] = fixed(afnDuctUVal / afnDuctFracRout, 10, 6);
        const float afnDuctFracRin = 0.030769231f;
        out[10] = fixed(afnDuctUVal / afnDuctFracRin, 10, 6);
        nFields += 2;
    }

    // AirflowNetwork:SimulationControl
    void airflowNetworkSimulationControl()
    {
        objectName = "AirflowNetwork:SimulationControl";
        out(1, 3) = in(1, 3);
        out(4, (nFields - 1)) = in(5, nFields);
        --nFields;
    }

    // Coil:Cooling:DX:MultiSpeed
    // Coil:Heating:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        copyFields();
        if (same(in[16], "")) {
            out[16] = "NaturalGas";
        } else if (same(in[16], "PropaneGas")) {
            out[16] = "Propane";
        }
    }

    // CoolingTower:SingleSpeed
    void coolingTowerSingleSpeed()
    {
        objectName = "CoolingTower:SingleSpeed";
        out(1, 16) = in(1, 16); // No change
        out(17, 20) = "";       // Added 4 New Input Fields, Set
        out(21, nFields + 4) = in(17, nFields);
        nFields += 4;
    }

    // CoolingTower:TwoSpeed
    void coolingTowerTwoSpeed()
    {
        objectName = "CoolingTower:TwoSpeed";
        out(1, 24) = in(1, 24); // No change
        out(25, 28) = "";       // Added 4 New Input Fields, Set
        out(29, nFields + 4) = in(25, nFields);
        nFields += 4;
    }

    // CoolingTower:VariableSpeed:Merkel
    void coolingTowerVariableSpeedMerkel()
    {
        objectName = "CoolingTower:VariableSpeed:Merkel";
        out(1, 24) = in(1, 24); // No change
        out(25, 28) = "";       // Added 4 New Input Fields, Set
        out(29, nFields + 4) = in(25, nFields);
        nFields += 4;
    }

    // WaterHeater:HeatPump:WrappedCondenser
    void waterHeaterHeatPumpWrappedCondenser()
    {
        objectName = "WaterHeater:HeatPump:WrappedCondenser";
        copyFields();
        if (same(in[35], "MutuallyExlcusive")) out[35] = "MutuallyExclusive";
    }

    // ZoneCapacitanceMultiplier:ResearchSpecial
    void zoneCapacitanceMultiplierResearchSpecial()
    {
        objectName = "ZoneCapacitanceMultiplier:ResearchSpecial";
        out[1] = "Multiplier"; // Add new Name field
        out[2] = "";           // Add new Zone Name Field
        out(3, nFields + 2) = in(1, nFields);
        nFields += 2;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_6_0_to_V8_7_0() { return std::make_unique<V8_6_0_to_V8_7_0>(); }
