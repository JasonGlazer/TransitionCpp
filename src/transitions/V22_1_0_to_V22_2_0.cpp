// EnergyPlus 22.1.0 to 22.2.0
#include "../core/Transition.h"

namespace {

class V22_1_0_to_V22_2_0 final : public Transition
{
    using This = V22_1_0_to_V22_2_0;

public:
    V22_1_0_to_V22_2_0() : Transition("22.1.0", "22.2.0")
    {
        on("Coil:Cooling:DX:CurveFit:Speed", &This::coilCoolingDxCurveFitSpeed);
        on("Coil:Cooling:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("Coil:Cooling:DX:SingleSpeed", &This::coilCoolingDxSingleSpeed);
        on("Coil:Cooling:WaterToAirHeatPump:EquationFit", &This::coilCoolingWaterToAirHeatPumpEquationFit);
        on("Coil:Heating:DX:MultiSpeed", &This::coilHeatingDxMultiSpeed);
        on("Coil:Heating:DX:SingleSpeed", &This::coilHeatingDxSingleSpeed);
        on("Coil:Heating:WaterToAirHeatPump:EquationFit", &This::coilHeatingWaterToAirHeatPumpEquationFit);
        on("FuelFactors", &This::fuelFactors);
        on("Space", &This::space);
    }

private:
    // Coil:Cooling:DX:CurveFit:Speed
    void coilCoolingDxCurveFitSpeed()
    {
        out(1, 8) = in(1, 8);
        out[9] = ""; // new 2023 rated field
        out(10, nFields + 1) = in(9, nFields);
        ++nFields;
    }

    // Coil:Cooling:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        // Manipulate out for all speeds, regardless of nFields count
        out(1, 23) = in(1, 23);
        out[24] = ""; // new field speed 1
        out(25, 43) = in(24, 42);
        out[44] = ""; // new field speed 2
        out(45, 63) = in(43, 61);
        out[64] = ""; // new field speed 3
        out(65, 83) = in(62, 80);
        out[84] = ""; // new field speed 4
        out(85, nFields + 4) = in(81, nFields);
        // But then only modify the nFields based on the original size of the object
        if (nFields >= 23) { // This will always do speed 1
            ++nFields;
        }
        if (nFields >= 42) { // Only do speed 2 if we have that many input args
            ++nFields;
        }
        if (nFields >= 61) { // Only do speed 3 if we have that many input args
            ++nFields;
        }
        if (nFields >= 80) { // Only do speed 4 if we have that many input args
            ++nFields;
        }
    }

    // Coil:Cooling:DX:SingleSpeed
    void coilCoolingDxSingleSpeed()
    {
        out(1, 7) = in(1, 7);
        out[8] = ""; // new 2023 rated field
        out(9, nFields + 1) = in(8, nFields);
        ++nFields;
    }

    // Coil:Cooling:WaterToAirHeatPump:EquationFit
    void coilCoolingWaterToAirHeatPumpEquationFit()
    {
        out(1, 10) = in(1, 10);
        out[11] = "30.0";
        out[12] = "27.0";
        out[13] = "19.0";
        out(14, nFields + 3) = in(11, nFields);
        nFields += 3;
        warning("For " + objectName +
                ", rated temperature from ISO 13256-1:1988 for water loop application are used, make sure that they align with your application.");
    }

    // Coil:Heating:DX:MultiSpeed
    void coilHeatingDxMultiSpeed()
    {
        // Manipulate out for all speeds, regardless of nFields count
        out(1, 22) = in(1, 22);
        out[23] = ""; // new field speed 1
        out(24, 34) = in(23, 33);
        out[35] = ""; // new field speed 2
        out(36, 46) = in(34, 44);
        out[47] = ""; // new field speed 3
        out(48, 58) = in(45, 55);
        out[59] = ""; // new field speed 4
        out(60, nFields + 4) = in(56, nFields);
        // But then only modify the nFields based on the original size of the object
        if (nFields >= 22) { // This will always do speed 1
            ++nFields;
        }
        if (nFields >= 33) { // Only do speed 2 if we have that many input args
            ++nFields;
        }
        if (nFields >= 44) { // Only do speed 3 if we have that many input args
            ++nFields;
        }
        if (nFields >= 55) { // Only do speed 4 if we have that many input args
            ++nFields;
        }
    }

    // Coil:Heating:DX:SingleSpeed
    void coilHeatingDxSingleSpeed()
    {
        out(1, 5) = in(1, 5);
        out[6] = ""; // new 2023 rated field
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
    }

    // Coil:Heating:WaterToAirHeatPump:EquationFit
    void coilHeatingWaterToAirHeatPumpEquationFit()
    {
        out(1, 9) = in(1, 9);
        out[10] = "20.0";
        out[11] = "20.0";
        out[12] = "1.0";
        out(13, nFields + 3) = in(10, nFields);
        nFields += 3;
        warning("For " + objectName +
                ", rated temperature from ISO 13256-1:1988 for water loop application are used, make sure that they align with your application.");
    }

    // FuelFactors
    void fuelFactors()
    {
        out[1] = in[1];
        out(2, nFields - 2) = in(4, nFields);
        nFields -= 2;
    }

    // Space
    void space()
    {
        out(1, 2) = in(1, 2);
        out(3, 4) = "autocalculate";
        out(5, nFields + 2) = in(3, nFields);
        nFields += 2;
    }
};

} // namespace

std::unique_ptr<Transition> makeV22_1_0_to_V22_2_0() { return std::make_unique<V22_1_0_to_V22_2_0>(); }
