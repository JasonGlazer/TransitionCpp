// EnergyPlus 9.5.0 to 9.6.0
#include "../core/Transition.h"

namespace {

class V9_5_0_to_V9_6_0 final : public Transition
{
    using This = V9_5_0_to_V9_6_0;

public:
    V9_5_0_to_V9_6_0() : Transition("9.5.0", "9.6.0")
    {
        custom("groundHeatExchangerSystem", &This::groundHeatExchangerSystem);
    }

private:
    // GroundHeatExchanger:System
    void groundHeatExchangerSystem()
    {
        out(1, 9) = in(1, 9);
        if (nFields > 9) {
            out(11, nFields + 1) = in(10, nFields);
            if (in[9].empty()) out[10] = "UHFCALC";
            ++nFields;
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_5_0_to_V9_6_0() { return std::make_unique<V9_5_0_to_V9_6_0>(); }
