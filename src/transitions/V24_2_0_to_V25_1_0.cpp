// EnergyPlus 24.2.0 to 25.1.0
#include "../core/Transition.h"

namespace {

class V24_2_0_to_V25_1_0 final : public Transition
{
    using This = V24_2_0_to_V25_1_0;

public:
    V24_2_0_to_V25_1_0() : Transition("24.2.0", "25.1.0") {}

private:
};

} // namespace

std::unique_ptr<Transition> makeV24_2_0_to_V25_1_0() { return std::make_unique<V24_2_0_to_V25_1_0>(); }
