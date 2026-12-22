// EnergyPlus 26.1.0 to 26.2.0
#include "../core/Transition.h"

namespace {

class V26_1_0_to_V26_2_0 final : public Transition
{
    using This = V26_1_0_to_V26_2_0;

public:
    V26_1_0_to_V26_2_0() : Transition("26.1.0", "26.2.0")
    {
        on("CentralHeatPumpSystem", &This::centralHeatPumpSystem);
        on("ChillerHeaterPerformance:Electric:EIR", &This::chillerHeaterPerformanceElectricEir);
        on("Coil:Cooling:DX:CurveFit:OperatingMode", &This::coilCoolingDxCurveFitOperatingMode);
        on("Space", &This::space);
    }

private:
    // CentralHeatPumpSystem
    void centralHeatPumpSystem()
    {
        out(1, 1) = in(1, 1);
        out(2, nFields - 1) = in(3, nFields);
        --nFields;
    }

    // ChillerHeaterPerformance:Electric:EIR
    void chillerHeaterPerformanceElectricEir()
    {
        out(1, 17) = in(1, 17);
        out(18, nFields - 1) = in(19, nFields);
        --nFields;
    }

    // Coil:Cooling:DX:CurveFit:OperatingMode
    void coilCoolingDxCurveFitOperatingMode()
    {
        out(1, 8) = in(1, 8);
        out[9] = ""; // new Apply Part Load Fraction to Speeds Greater than 1 field
        out(10, nFields + 1) = in(9, nFields);
        ++nFields;
    }

    // Space
    void space()
    {
        out(1, 6) = in(1, 6); // Name, Zone Name, Ceiling Height, Volume, Floor Area, Space Type
        if (nFields > 6) {
            out[7] = "";                          // new Construction Assignment Set Name field (blank)
            out(8, nFields + 1) = in(7, nFields); // shift Tag fields up by one
            ++nFields;
        }
        // TODO: not sure if need to keep all of this...
    }
};

} // namespace

std::unique_ptr<Transition> makeV26_1_0_to_V26_2_0() { return std::make_unique<V26_1_0_to_V26_2_0>(); }
