// EnergyPlus 1.3.0 to 1.4.0
#include "../core/Transition.h"

namespace {

class V1_3_0_to_V1_4_0 final : public Transition
{
    using This = V1_3_0_to_V1_4_0;

public:
    V1_3_0_to_V1_4_0() : Transition("1.3.0", "1.4.0")
    {
        custom("building", &This::building);

    }

private:
    // BUILDING
    void building()
    {
        copyUnchanged();
        if (nFields == 8) {
            changed = true;
            if (same(out[8], "YES")) {
                out[6] = out[6] + "WithReflections";
                out[8] = "";
                nFields = 7;
            } else if (same(out[8], "NO")) {
                out[8] = "";
                nFields = 7;
            }
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_3_0_to_V1_4_0() { return std::make_unique<V1_3_0_to_V1_4_0>(); }
