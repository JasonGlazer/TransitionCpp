// EnergyPlus 26.2.0 to 27.1.0
#include "../core/Transition.h"

namespace {

class V26_2_0_to_V27_1_0 final : public Transition
{
    using This = V26_2_0_to_V27_1_0;

public:
    V26_2_0_to_V27_1_0() : Transition("26.2.0", "27.1.0")
    {
        custom("zoneHVACEvaporativeCoolerUnit", &This::zoneHVACEvaporativeCoolerUnit);

    }

private:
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
