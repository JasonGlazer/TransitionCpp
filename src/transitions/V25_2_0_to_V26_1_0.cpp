// EnergyPlus 25.2.0 to 26.1.0
#include "../core/Transition.h"

namespace {

class V25_2_0_to_V26_1_0 final : public Transition
{
    using This = V25_2_0_to_V26_1_0;

public:
    V25_2_0_to_V26_1_0() : Transition("25.2.0", "26.1.0")
    {
        on("AirTerminal:SingleDuct:ParallelPIU:Reheat", &This::airTerminalSingleDuctParallelPIUReheat);
        on("AirTerminal:SingleDuct:SeriesPIU:Reheat", &This::airTerminalSingleDuctSeriesPIUReheat);
    }

private:
    // AirTerminal:SingleDuct:ParallelPIU:Reheat
    void airTerminalSingleDuctParallelPIUReheat()
    {
        out(1, 9) = in(1, 9);
        // in[10] is deleted
        out(10, nFields - 1) = in(11, nFields);
        --nFields;
    }

    // AirTerminal:SingleDuct:SeriesPIU:Reheat
    void airTerminalSingleDuctSeriesPIUReheat()
    {
        out(1, 8) = in(1, 8);
        // in[9] is deleted
        out(9, nFields - 1) = in(10, nFields);
        --nFields;
        // TODO: not sure if need to keep all of this...
    }
};

} // namespace

std::unique_ptr<Transition> makeV25_2_0_to_V26_1_0() { return std::make_unique<V25_2_0_to_V26_1_0>(); }
