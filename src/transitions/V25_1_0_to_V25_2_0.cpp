// EnergyPlus 25.1.0 to 25.2.0
#include "../core/Transition.h"

namespace {

class V25_1_0_to_V25_2_0 final : public Transition
{
    using This = V25_1_0_to_V25_2_0;

public:
    V25_1_0_to_V25_2_0() : Transition("25.1.0", "25.2.0")
    {
        on("AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed", &This::airLoopHVACUnitaryHeatPumpAirToAirMultiSpeed);
        on("Coil:Cooling:DX:VariableSpeed", &This::coilCoolingDxVariableSpeed);
        on("Coil:Cooling:WaterToAirHeatPump:EquationFit", &This::coilCoolingWaterToAirHeatPumpEquationFit);
        on("Coil:Cooling:WaterToAirHeatPump:ParameterEstimation", &This::coilCoolingWaterToAirHeatPumpParameterEstimation);
        on("Coil:Cooling:WaterToAirHeatPump:VariableSpeedEquationFit", &This::coilCoolingWaterToAirHeatPumpVariableSpeedEquationFit);
        on("Coil:Heating:DX:VariableSpeed", &This::coilHeatingDxVariableSpeed);
        on("Coil:Heating:WaterToAirHeatPump:EquationFit", &This::coilHeatingWaterToAirHeatPumpEquationFit);
        on("Coil:Heating:WaterToAirHeatPump:ParameterEstimation", &This::coilHeatingWaterToAirHeatPumpParameterEstimation);
        on("Coil:Heating:WaterToAirHeatPump:VariableSpeedEquationFit", &This::coilHeatingWaterToAirHeatPumpVariableSpeedEquationFit);
        on("Coil:WaterHeating:AirToWaterHeatPump:Pumped", &This::coilWaterHeatingAirToWaterHeatPumpPumped);
        on("Coil:WaterHeating:AirToWaterHeatPump:VariableSpeed", &This::coilWaterHeatingAirToWaterHeatPumpVariableSpeed);
        on("Coil:WaterHeating:AirToWaterHeatPump:Wrapped", &This::coilWaterHeatingAirToWaterHeatPumpWrapped);
        on("GroundHeatExchanger:System", &This::groundHeatExchangerSystem);
    }

private:
    // AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed
    void airLoopHVACUnitaryHeatPumpAirToAirMultiSpeed()
    {
        out(1, 11) = in(1, 11);
        out[12] = "";
        out(13, nFields) = in(13, nFields);
    }

    // Coil:Cooling:DX:VariableSpeed
    void coilCoolingDxVariableSpeed()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Cooling:WaterToAirHeatPump:EquationFit
    void coilCoolingWaterToAirHeatPumpEquationFit()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Cooling:WaterToAirHeatPump:ParameterEstimation
    void coilCoolingWaterToAirHeatPumpParameterEstimation()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Cooling:WaterToAirHeatPump:VariableSpeedEquationFit
    void coilCoolingWaterToAirHeatPumpVariableSpeedEquationFit()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Heating:DX:VariableSpeed
    void coilHeatingDxVariableSpeed()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Heating:WaterToAirHeatPump:EquationFit
    void coilHeatingWaterToAirHeatPumpEquationFit()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Heating:WaterToAirHeatPump:ParameterEstimation
    void coilHeatingWaterToAirHeatPumpParameterEstimation()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:Heating:WaterToAirHeatPump:VariableSpeedEquationFit
    void coilHeatingWaterToAirHeatPumpVariableSpeedEquationFit()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:WaterHeating:AirToWaterHeatPump:Pumped
    void coilWaterHeatingAirToWaterHeatPumpPumped()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:WaterHeating:AirToWaterHeatPump:VariableSpeed
    void coilWaterHeatingAirToWaterHeatPumpVariableSpeed()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Coil:WaterHeating:AirToWaterHeatPump:Wrapped
    void coilWaterHeatingAirToWaterHeatPumpWrapped()
    {
        out(1, 1) = in(1, 1);
        out[2] = ""; // new Availability Schedule Name field
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // GroundHeatExchanger:System
    void groundHeatExchangerSystem()
    {
        changed = false;
        if (nFields > 10) {
            changed = true;
            out(1, 10) = in(1, 10);
            out[11] = "";
            out[12] = "";
            out(13, nFields + 2) = in(11, nFields);
            nFields += 2;
        } else {
            copyUnchanged();
        }
        // TODO: not sure if need to keep all of this...
    }
};

} // namespace

std::unique_ptr<Transition> makeV25_1_0_to_V25_2_0() { return std::make_unique<V25_1_0_to_V25_2_0>(); }
