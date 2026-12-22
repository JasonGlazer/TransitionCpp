// EnergyPlus 1.2.1 to 1.2.2
#include "../core/Transition.h"

namespace {

class V1_2_1_to_V1_2_2 final : public Transition
{
    using This = V1_2_1_to_V1_2_2;

public:
    V1_2_1_to_V1_2_2() : Transition("1.2.1", "1.2.2")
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

std::unique_ptr<Transition> makeV1_2_1_to_V1_2_2() { return std::make_unique<V1_2_1_to_V1_2_2>(); }
