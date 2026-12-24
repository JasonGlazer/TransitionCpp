// EnergyPlus 8.0.0 to 8.1.0
#include "../core/Transition.h"

namespace {

class V8_0_0_to_V8_1_0 final : public Transition
{
    using This = V8_0_0_to_V8_1_0;

public:
    V8_0_0_to_V8_1_0() : Transition("8.0.0", "8.1.0")
    {
        custom("hvacTemplateSystemUnitary", &This::hvacTemplateSystemUnitary);
        custom("hvacTemplateSystemUnitaryHeatPumpAirToAir", &This::hvacTemplateSystemUnitaryHeatPumpAirToAir);
        custom("hvacTemplateZonePtac", &This::hvacTemplateZonePtac);
        custom("hvacTemplateZonePthp", &This::hvacTemplateZonePthp);
        custom("hvacTemplateZoneWaterToAirHeatPump", &This::hvacTemplateZoneWaterToAirHeatPump);
    }

private:
    bool scheduleTypeLimitsAnyNumber = false; // the file already has these limits

    void preprocess() override
    {
        for (int i = 1; i <= idf.count("ScheduleTypeLimits"); ++i) {
            if (same(idf.item("ScheduleTypeLimits", i).alphas[1], "Any Number")) scheduleTypeLimitsAnyNumber = true;
        }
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
};

} // namespace

std::unique_ptr<Transition> makeV8_0_0_to_V8_1_0() { return std::make_unique<V8_0_0_to_V8_1_0>(); }
