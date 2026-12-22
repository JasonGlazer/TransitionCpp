// EnergyPlus 8.4.0 to 8.5.0
#include "../core/Transition.h"

namespace {

class V8_4_0_to_V8_5_0 final : public Transition
{
    using This = V8_4_0_to_V8_5_0;

public:
    V8_4_0_to_V8_5_0() : Transition("8.4.0", "8.5.0")
    {
        on("AirTerminal:SingleDuct:ConstantVolume:FourPipeInduction", &This::airTerminalSingleDuctConstantVolumeFourPipeInduction);
        on("AirTerminal:SingleDuct:ConstantVolume:Reheat", &This::airTerminalSingleDuctConstantVolumeReheat);
        on("AirTerminal:SingleDuct:ParallelPIU:Reheat", &This::airTerminalSingleDuctParallelPIUReheat);
        on("AirTerminal:SingleDuct:SeriesPIU:Reheat", &This::airTerminalSingleDuctSeriesPIUReheat);
        on("AirTerminal:SingleDuct:VAV:HeatAndCool:Reheat", &This::airTerminalSingleDuctVavHeatAndCoolReheat);
        on("AirTerminal:SingleDuct:VAV:Reheat:VariableSpeedFan", &This::airTerminalSingleDuctVavReheatVariableSpeedFan);
        on("EnergyManagementSystem:Actuator", &This::energyManagementSystemActuator);
        on("UnitarySystemPerformance:Multispeed", &This::unitarySystemPerformanceMultispeed);
    }

private:
    // AirTerminal:SingleDuct:ConstantVolume:FourPipeInduction
    void airTerminalSingleDuctConstantVolumeFourPipeInduction()
    {
        // Removed Input Field !- Hot Water Inlet Node Name, Cold Water Inlet Node Name
        out(1, 7) = in(1, 7); // F1-F7  No Change
        // Old input fields F8 - F9 removed
        out(8, nFields - 2) = in(10, nFields); // Move up old Fields F10 - F20
        nFields -= 2;
    }

    // AirTerminal:SingleDuct:ConstantVolume:Reheat
    void airTerminalSingleDuctConstantVolumeReheat()
    {
        // Removed Input Field !- Hot Water or Steam Inlet Node Name
        out(1, 5) = in(1, 5); // F1-F5  No Change
        // Old input field F6 removed
        out(6, nFields - 1) = in(7, nFields); // Move up old F7 - F12
        --nFields;
    }

    // AirTerminal:SingleDuct:ParallelPIU:Reheat
    void airTerminalSingleDuctParallelPIUReheat()
    {
        out(1, 16) = in(1, 16);   // No change at all
        out(17, 17) = in(18, 18); // Moved up
        nFields = std::max(nFields - 1, 14);
    }

    // AirTerminal:SingleDuct:SeriesPIU:Reheat
    void airTerminalSingleDuctSeriesPIUReheat()
    {
        out(1, 15) = in(1, 15);   // No change at all
        out(16, 16) = in(17, 17); // Moved up
        nFields = std::max(nFields - 1, 13);
    }

    // AirTerminal:SingleDuct:VAV:HeatAndCool:Reheat
    void airTerminalSingleDuctVavHeatAndCoolReheat()
    {
        // Removed Input Field !- Hot Water or Steam Inlet Node Name
        out(1, 6) = in(1, 6); // F1-F6  No Change
        // Old input field F7 removed
        out(7, nFields - 1) = in(8, nFields); // Move up old F8 - F14
        --nFields;
    }

    // AirTerminal:SingleDuct:VAV:Reheat:VariableSpeedFan
    void airTerminalSingleDuctVavReheatVariableSpeedFan()
    {
        // Removed Input Fields
        // Air Inlet Node Name, Air Outlet Node Name, Heating Coil Air Inlet Node Name, & Hot Water or Steam Inlet Node Name
        out(1, 7) = in(1, 7); // F1-F7  No Change
        // Old input Fields F8 - F9 removed
        out(8, nFields - 2) = in(10, nFields); // Move up old F10 - F16
        nFields -= 2;
    }

    // EnergyManagementSystem:Actuator
    void energyManagementSystemActuator()
    {
        copyUnchanged();
        if (same(in[4], "OUTDOOR AIR DRYBLUB TEMPERATURE")) {
            copyUnchanged();
            out[4] = "Outdoor Air Drybulb Temperature";
        } else if (same(in[4], "OUTDOOR AIR WETBLUB TEMPERATURE")) {
            copyUnchanged();
            out[4] = "Outdoor Air Wetbulb Temperature";
        }
    }

    // UnitarySystemPerformance:Multispeed
    void unitarySystemPerformanceMultispeed()
    {
        out(1, 3) = in(1, 3); // No change at all
        out[4] = "No";
        out(5, 12) = in(4, 11); // Moved down
        ++nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_4_0_to_V8_5_0() { return std::make_unique<V8_4_0_to_V8_5_0>(); }
