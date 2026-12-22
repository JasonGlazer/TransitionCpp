// EnergyPlus 8.4.0 to 8.5.0
#include "../core/Transition.h"

namespace {

class V8_4_0_to_V8_5_0 final : public Transition
{
    using This = V8_4_0_to_V8_5_0;

public:
    V8_4_0_to_V8_5_0() : Transition("8.4.0", "8.5.0")
    {
        custom("unitarySystemPerformanceMultispeed", &This::unitarySystemPerformanceMultispeed);
    }

private:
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
