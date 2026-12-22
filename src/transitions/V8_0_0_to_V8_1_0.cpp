// EnergyPlus 8.0.0 to 8.1.0
#include "../core/Transition.h"

namespace {

class V8_0_0_to_V8_1_0 final : public Transition
{
    using This = V8_0_0_to_V8_1_0;

public:
    V8_0_0_to_V8_1_0() : Transition("8.0.0", "8.1.0")
    {
        on("CoolingTower:SingleSpeed", &This::coolingTowerSingleSpeed);
        on("CoolingTower:TwoSpeed", &This::coolingTowerTwoSpeed);
        on("EvaporativeFluidCooler:SingleSpeed", &This::evaporativeFluidCoolerSingleSpeed);
        on("EvaporativeFluidCooler:TwoSpeed", &This::evaporativeFluidCoolerTwoSpeed);
        on("FluidCooler:TwoSpeed", &This::fluidCoolerTwoSpeed);
        on("HeatPump:WaterToWater:EquationFit:Cooling", &This::heatPumpWaterToWaterEquationFitCooling);
        on("HeatPump:WaterToWater:EquationFit:Heating", &This::heatPumpWaterToWaterEquationFitHeating);
        on("HeatPump:WaterToWater:ParameterEstimation:Cooling", &This::heatPumpWaterToWaterParameterEstimationCooling);
        on("HeatPump:WaterToWater:ParameterEstimation:Heating", &This::heatPumpWaterToWaterParameterEstimationHeating);
        on("HVACTemplate:System:Unitary", &This::hvacTemplateSystemUnitary);
        on("HVACTemplate:System:UnitaryHeatPump:AirToAir", &This::hvacTemplateSystemUnitaryHeatPumpAirToAir);
        on("HVACTemplate:Zone:PTAC", &This::hvacTemplateZonePtac);
        on("HVACTemplate:Zone:PTHP", &This::hvacTemplateZonePthp);
        on("HVACTemplate:Zone:WaterToAirHeatPump", &This::hvacTemplateZoneWaterToAirHeatPump);
        on("People", &This::people);
    }

private:
    bool scheduleTypeLimitsAnyNumber = false;

    // CoolingTower:SingleSpeed
    void coolingTowerSingleSpeed()
    {
        // output min-fields 16
        out(1, 8) = in(1, 8);
        if (same(out[8], "autosize")) out[8] = "autocalculate";
        out[9] = "";
        out[10] = in[9];
        if (same(out[10], "autosize")) out[10] = "autocalculate";
        out[11] = "";
        out[12] = in[10];
        out[13] = "";
        out(14, 15) = in(11, 12);
        out[16] = "";
        if (nFields > 12) out(17, nFields + 4) = in(13, nFields);
        nFields += 4;
    }

    // CoolingTower:TwoSpeed
    void coolingTowerTwoSpeed()
    {
        // output min-fields 24
        out(1, 8) = in(1, 8);
        if (same(out[8], "autosize")) out[8] = "autocalculate";
        out[9] = "";
        out[10] = in[9];
        if (same(out[10], "autosize")) out[10] = "autocalculate";
        out[11] = "";
        out[12] = in[10];
        out[13] = "";
        out[14] = in[11];
        if (same(out[14], "autosize")) out[14] = "autocalculate";
        out[15] = "";
        out[16] = in[12];
        if (same(out[16], "autosize")) out[16] = "autocalculate";
        out[17] = "";
        out[18] = in[13];
        out[19] = "";
        out(20, 21) = in(14, 15);
        out[22] = "";
        out[23] = in[16];
        out[24] = "";
        if (nFields > 16) out(25, nFields + 8) = in(17, nFields);
        nFields += 8;
    }

    // EvaporativeFluidCooler:SingleSpeed
    void evaporativeFluidCoolerSingleSpeed()
    {
        // output min-fields 10
        out(1, 8) = in(1, 8);
        out[9] = "";
        if (nFields > 8) out(10, nFields + 1) = in(9, nFields);
        ++nFields;
    }

    // EvaporativeFluidCooler:TwoSpeed
    void evaporativeFluidCoolerTwoSpeed()
    {
        // output min-fields 23
        out(1, 6) = in(1, 6);
        if (same(out[6], "autosize")) out[6] = "autocalculate";
        out[7] = "";
        out[8] = in[7];
        if (same(out[8], "autosize")) out[8] = "autocalculate";
        out[9] = "";
        out(10, 12) = in(8, 10);
        out[13] = "";
        out(14, 15) = in(11, 12);
        out[16] = "";
        out(17, 18) = in(13, 14);
        if (same(out[18], "autosize")) out[18] = "autocalculate";
        out[19] = "";
        out(20, 22) = in(15, 17);
        out[23] = "";
        if (nFields > 17) out(24, nFields + 6) = in(18, nFields);
        nFields += 6;
    }

    // FluidCooler:TwoSpeed
    void fluidCoolerTwoSpeed()
    {
        // output min-fields 20
        out(1, 6) = in(1, 6);
        if (same(out[6], "autosize")) out[6] = "autocalculate";
        out[7] = "";
        out(8, 9) = in(7, 8);
        out[10] = "";
        out(11, 17) = in(9, 15);
        if (same(out[17], "autosize")) out[17] = "autocalculate";
        out[18] = "";
        out[19] = in[16];
        if (same(out[19], "autosize")) out[19] = "autocalculate";
        out[20] = "";
        if (nFields > 16) out[21] = in[17];
        nFields += 4;
    }

    // HeatPump:WaterToWater:EquationFit:Cooling
    void heatPumpWaterToWaterEquationFitCooling()
    {
        // output min-fields 19
        out(1, 19) = in(1, 19);
        if (nFields < 19) out(nFields + 1, 19) = "";
        nFields = 19;
    }

    // HeatPump:WaterToWater:EquationFit:Heating
    void heatPumpWaterToWaterEquationFitHeating()
    {
        // output min-fields 19
        out(1, 19) = in(1, 19);
        if (nFields < 19) out(nFields + 1, 19) = "";
        nFields = 19;
    }

    // HeatPump:WaterToWater:ParameterEstimation:Cooling
    void heatPumpWaterToWaterParameterEstimationCooling()
    {
        // output min-fields 20
        copyFields();
        if (nFields < 20) out(nFields + 1, 20) = "";
        if (nFields == 23) nFields = 22;
    }

    // HeatPump:WaterToWater:ParameterEstimation:Heating
    void heatPumpWaterToWaterParameterEstimationHeating()
    {
        // output min-fields 20
        copyFields();
        if (nFields < 20) out(nFields + 1, 20) = "";
        if (nFields == 23) nFields = 22;
    }

    // HVACTemplate:System:Unitary
    void hvacTemplateSystemUnitary()
    {
        bool cycling = false;
        bool continuous = false;
        copyFields();
        Text outScheduleName;
        if (same(out[5], "Cycling")) {
            out[5] = "HVACTemplate:System:Unitary" + sub(out[1], 1, std::min(out[1].size(), 54)) + "CyclingFanSchedule";
            outScheduleName = out[5];
            cycling = true;
        } else if (same(out[5], "Continuous")) {
            out[5] = "HVACTemplate:System:Unitary" + sub(out[1], 1, std::min(out[1].size(), 51)) + "ContinuousFanSchedule";
            outScheduleName = out[5];
            continuous = true;
        }
        write();
        if (!scheduleTypeLimitsAnyNumber) {
            newObject = definition("ScheduleTypeLimits");
            out[1] = "Any Number";
            nFields = 1;
            write("ScheduleTypeLimits", nFields, out, newObject);
        }
        if (cycling || continuous) {
            newObject = definition("Schedule:Constant");
            out[1] = outScheduleName;
            out[2] = "Any Number";
            nFields = 3;
            if (cycling) out[3] = "0";
            if (continuous) out[3] = "1";
            write("Schedule:Constant", nFields, out, newObject);
        }
        return skip();
    }

    // HVACTemplate:System:UnitaryHeatPump:AirToAir
    void hvacTemplateSystemUnitaryHeatPumpAirToAir()
    {
        bool cycling = false;
        bool continuous = false;
        copyFields();
        Text outScheduleName;
        if (same(out[7], "Cycling")) {
            out[7] = "HVACTemplate:System:UnitaryHeatPump:AirToAir" + sub(out[1], 1, std::min(out[1].size(), 37)) + "CyclingFanSchedule";
            outScheduleName = out[7];
            cycling = true;
        } else if (same(out[7], "Continuous")) {
            out[7] = "HVACTemplate:System:UnitaryHeatPump:AirToAir" + sub(out[1], 1, std::min(out[1].size(), 34)) + "ContinuousFanSchedule";
            outScheduleName = out[7];
            continuous = true;
        }
        write();
        if (!scheduleTypeLimitsAnyNumber) {
            newObject = definition("ScheduleTypeLimits");
            out[1] = "Any Number";
            nFields = 1;
            write("ScheduleTypeLimits", nFields, out, newObject);
        }
        if (cycling || continuous) {
            newObject = definition("Schedule:Constant");
            out[1] = outScheduleName;
            out[2] = "Any Number";
            nFields = 3;
            if (cycling) out[3] = "0";
            if (continuous) out[3] = "1";
            write("Schedule:Constant", nFields, out, newObject);
        }
        return skip();
    }

    // HVACTemplate:Zone:PTAC
    void hvacTemplateZonePtac()
    {
        bool cycling = false;
        bool continuous = false;
        copyFields();
        Text outScheduleName;
        if (same(out[13], "Cycling")) {
            out[13] = "HVACTemplate:Zone:PTAC" + sub(out[1], 1, std::min(out[1].size(), 59)) + "CyclingFanSchedule";
            outScheduleName = out[13];
            cycling = true;
        } else if (same(out[13], "Continuous")) {
            out[13] = "HVACTemplate:Zone:PTAC" + sub(out[1], 1, std::min(out[1].size(), 56)) + "ContinuousFanSchedule";
            outScheduleName = out[13];
            continuous = true;
        }
        write();
        if (!scheduleTypeLimitsAnyNumber) {
            newObject = definition("ScheduleTypeLimits");
            out[1] = "Any Number";
            nFields = 1;
            write("ScheduleTypeLimits", nFields, out, newObject);
        }
        if (cycling || continuous) {
            newObject = definition("Schedule:Constant");
            out[1] = outScheduleName;
            out[2] = "Any Number";
            nFields = 3;
            if (cycling) out[3] = "0";
            if (continuous) out[3] = "1";
            write("Schedule:Constant", nFields, out, newObject);
        }
        return skip();
    }

    // HVACTemplate:Zone:PTHP
    void hvacTemplateZonePthp()
    {
        bool cycling = false;
        bool continuous = false;
        copyFields();
        Text outScheduleName;
        if (same(out[13], "Cycling")) {
            out[13] = "HVACTemplate:Zone:PTHP" + sub(out[1], 1, std::min(out[1].size(), 59)) + "CyclingFanSchedule";
            outScheduleName = out[13];
            cycling = true;
        } else if (same(out[13], "Continuous")) {
            out[13] = "HVACTemplate:Zone:PTHP" + sub(out[1], 1, std::min(out[1].size(), 56)) + "ContinuousFanSchedule";
            outScheduleName = out[13];
            continuous = true;
        }
        write();
        if (!scheduleTypeLimitsAnyNumber) {
            newObject = definition("ScheduleTypeLimits");
            out[1] = "Any Number";
            nFields = 1;
            write("ScheduleTypeLimits", nFields, out, newObject);
        }
        if (cycling || continuous) {
            newObject = definition("Schedule:Constant");
            out[1] = outScheduleName;
            out[2] = "Any Number";
            nFields = 3;
            if (cycling) out[3] = "0";
            if (continuous) out[3] = "1";
            write("Schedule:Constant", nFields, out, newObject);
        }
        return skip();
    }

    // HVACTemplate:Zone:WaterToAirHeatPump
    void hvacTemplateZoneWaterToAirHeatPump()
    {
        bool cycling = false;
        bool continuous = false;
        copyFields();
        Text outScheduleName;
        if (same(out[13], "Cycling")) {
            out[13] = "HVACTemplate:Zone:WaterToAirHeatPump" + sub(out[1], 1, std::min(out[1].size(), 45)) + "CyclingFanSchedule";
            outScheduleName = out[13];
            cycling = true;
        } else if (same(out[13], "Continuous")) {
            out[13] = "HVACTemplate:Zone:WaterToAirHeatPump" + sub(out[1], 1, std::min(out[1].size(), 42)) + "ContinuousFanSchedule";
            outScheduleName = out[13];
            continuous = true;
        }
        write();
        if (!scheduleTypeLimitsAnyNumber) {
            newObject = definition("ScheduleTypeLimits");
            out[1] = "Any Number";
            nFields = 1;
            write("ScheduleTypeLimits", nFields, out, newObject);
        }
        if (cycling || continuous) {
            newObject = definition("Schedule:Constant");
            out[1] = outScheduleName;
            out[2] = "Any Number";
            nFields = 3;
            if (cycling) out[3] = "0";
            if (continuous) out[3] = "1";
            write("Schedule:Constant", nFields, out, newObject);
        }
        return skip();
    }

    // People
    void people()
    {
        copyFields();
        if (nFields > 15) {
            out[16] = "ClothingInsulationSchedule";
            out[17] = "";
            out(18, nFields + 2) = in(16, nFields);
            nFields += 2;
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_0_0_to_V8_1_0() { return std::make_unique<V8_0_0_to_V8_1_0>(); }
