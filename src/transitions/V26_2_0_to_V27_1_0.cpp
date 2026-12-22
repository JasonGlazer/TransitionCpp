// EnergyPlus 26.2.0 to 27.1.0
#include "../core/Transition.h"

namespace {

class V26_2_0_to_V27_1_0 final : public Transition
{
    using This = V26_2_0_to_V27_1_0;

public:
    V26_2_0_to_V27_1_0() : Transition("26.2.0", "27.1.0")
    {
        on("AirLoopHVAC:OutdoorAirSystem:EquipmentList", &This::airLoopHVACOutdoorAirSystemEquipmentList);
        on("Branch", &This::branch);
        on("Fan:SystemModel", &This::fanSystemModel);
        on("FanPerformance:NightVentilation", &This::fanPerformanceNightVentilation);
        on("HeatPump:AirToWater", &This::heatPumpAirToWater);
        on("ZoneControl:Thermostat", &This::zoneControlThermostat);
        on("ZoneHVAC:EvaporativeCoolerUnit", &This::zoneHVACEvaporativeCoolerUnit);

        rename("EvaporativeCooler:Direct:ResearchSpecial", "EvaporativeCooler:Direct:UserEffectiveness");
        rename("EvaporativeCooler:Indirect:ResearchSpecial", "EvaporativeCooler:Indirect:UserEffectiveness");
    }

private:
    // AirLoopHVAC:OutdoorAirSystem:EquipmentList
    void airLoopHVACOutdoorAirSystemEquipmentList()
    {
        copyUnchanged();
        for (int i = 2; i <= nFields; i += 2) {
            if (same(out[i], "EVAPORATIVECOOLER:DIRECT:RESEARCHSPECIAL")) {
                out[i] = "EvaporativeCooler:Direct:UserEffectiveness";
                changed = true;
            } else if (same(out[i], "EVAPORATIVECOOLER:INDIRECT:RESEARCHSPECIAL")) {
                out[i] = "EvaporativeCooler:Indirect:UserEffectiveness";
                changed = true;
            }
        }
    }

    // Branch
    void branch()
    {
        copyUnchanged();
        for (int i = 3; i <= nFields; i += 4) {
            if (same(out[i], "EVAPORATIVECOOLER:DIRECT:RESEARCHSPECIAL")) {
                out[i] = "EvaporativeCooler:Direct:UserEffectiveness";
                changed = true;
            } else if (same(out[i], "EVAPORATIVECOOLER:INDIRECT:RESEARCHSPECIAL")) {
                out[i] = "EvaporativeCooler:Indirect:UserEffectiveness";
                changed = true;
            }
        }
    }

    // Fan:SystemModel
    void fanSystemModel()
    {
        changed = false;
        if (nFields <= 16) {
            copyFields();
        } else {
            changed = true;
            out(1, 16) = in(1, 16);
            out[17] = "";
            out[18] = in[17];
            if (nFields <= 18) {
                nFields = 18;
            } else {
                out(19, 20) = "";
                out(21, nFields + 2) = in(19, nFields);
                nFields += 2;
            }
        }
    }

    // FanPerformance:NightVentilation
    void fanPerformanceNightVentilation()
    {
        if (!in[4].empty()) {
            warning("For FanPerformance:NightVentilation=\"" + in[1] + "\", Maximum Flow Rate was removed; input value \"" + in[4] +
                    "\" was discarded.");
        }
        out(1, 3) = in(1, 3);
        out(4, nFields - 1) = in(5, nFields);
        --nFields;
    }

    // HeatPump:AirToWater
    void heatPumpAirToWater()
    {
        out(1, 7) = in(1, 7);
        out[8] = "";
        out(9, nFields + 1) = in(8, nFields);
        ++nFields;
    }

    // ZoneControl:Thermostat
    void zoneControlThermostat()
    {
        out(1, 3) = in(1, 3);
        if (nFields == 12) {
            out[4] = in[nFields];
            out(5, nFields) = in(4, nFields - 1);
        } else {
            out[4] = "";
            out(5, nFields + 1) = in(4, nFields);
            ++nFields;
        }
    }

    // ZoneHVAC:EvaporativeCoolerUnit
    void zoneHVACEvaporativeCoolerUnit()
    {
        copyUnchanged();
        for (int i = 14; i <= std::min(nFields, 16); i += 2) {
            if (same(out[i], "EVAPORATIVECOOLER:DIRECT:RESEARCHSPECIAL")) {
                out[i] = "EvaporativeCooler:Direct:UserEffectiveness";
                changed = true;
            } else if (same(out[i], "EVAPORATIVECOOLER:INDIRECT:RESEARCHSPECIAL")) {
                out[i] = "EvaporativeCooler:Indirect:UserEffectiveness";
                changed = true;
            }
        }
        // TODO: not sure if need to keep all of this...
    }
};

} // namespace

std::unique_ptr<Transition> makeV26_2_0_to_V27_1_0() { return std::make_unique<V26_2_0_to_V27_1_0>(); }
