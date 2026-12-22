// EnergyPlus 22.2.0 to 23.1.0
#include "../core/Transition.h"

namespace {

class V22_2_0_to_V23_1_0 final : public Transition
{
    using This = V22_2_0_to_V23_1_0;

public:
    V22_2_0_to_V23_1_0() : Transition("22.2.0", "23.1.0") {}

private:
};

} // namespace

std::unique_ptr<Transition> makeV22_2_0_to_V23_1_0() { return std::make_unique<V22_2_0_to_V23_1_0>(); }
