// EnergyPlus 9.0.0 to 9.1.0
#include "../core/Transition.h"

namespace {

class V9_0_0_to_V9_1_0 final : public Transition
{
    using This = V9_0_0_to_V9_1_0;

public:
    V9_0_0_to_V9_1_0() : Transition("9.0.0", "9.1.0")
    {
        on("HybridModel:Zone", &This::hybridModelZone);
        on("ZoneHVAC:EquipmentList", &This::zoneHVACEquipmentList);
    }

private:
    // HybridModel:Zone
    void hybridModelZone()
    {
        out(1, 4) = in(1, 4);
        out[5] = "No";
        out[6] = in[5];
        out(7, 16) = "";
        out(17, 20) = in(6, 9);
        nFields = 20;
    }

    // ZoneHVAC:EquipmentList
    void zoneHVACEquipmentList()
    {
        out[1] = in[1];
        out[2] = in[2];
        for (int i = 1; i <= (nFields - 2) / 4; ++i) {
            out[(i - 1) * 6 + 3] = in[(i - 1) * 4 + 3];
            out[(i - 1) * 6 + 4] = in[(i - 1) * 4 + 4];
            out[(i - 1) * 6 + 5] = in[(i - 1) * 4 + 5];
            out[(i - 1) * 6 + 6] = in[(i - 1) * 4 + 6];
            out[(i - 1) * 6 + 7] = "";
            out[(i - 1) * 6 + 8] = "";
        }
        nFields = (nFields - 2) / 4 * 6 + 2;
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_0_0_to_V9_1_0() { return std::make_unique<V9_0_0_to_V9_1_0>(); }
