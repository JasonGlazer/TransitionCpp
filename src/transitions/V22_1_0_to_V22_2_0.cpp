// EnergyPlus 22.1.0 to 22.2.0
#include "../core/Transition.h"

namespace {

class V22_1_0_to_V22_2_0 final : public Transition
{
    using This = V22_1_0_to_V22_2_0;

public:
    V22_1_0_to_V22_2_0() : Transition("22.1.0", "22.2.0")
    {
        custom("coilCoolingDxMultiSpeed", &This::coilCoolingDxMultiSpeed);
        custom("coilHeatingDxMultiSpeed", &This::coilHeatingDxMultiSpeed);
    }

private:
    // Coil:Cooling:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        // Manipulate out for all speeds, regardless of nFields count
        out(1, 23) = in(1, 23);
        out[24] = ""; // new field speed 1
        out(25, 43) = in(24, 42);
        out[44] = ""; // new field speed 2
        out(45, 63) = in(43, 61);
        out[64] = ""; // new field speed 3
        out(65, 83) = in(62, 80);
        out[84] = ""; // new field speed 4
        out(85, nFields + 4) = in(81, nFields);
        // But then only modify the nFields based on the original size of the object
        if (nFields >= 23) { // This will always do speed 1
            ++nFields;
        }
        if (nFields >= 42) { // Only do speed 2 if we have that many input args
            ++nFields;
        }
        if (nFields >= 61) { // Only do speed 3 if we have that many input args
            ++nFields;
        }
        if (nFields >= 80) { // Only do speed 4 if we have that many input args
            ++nFields;
        }
    }

    // Coil:Heating:DX:MultiSpeed
    void coilHeatingDxMultiSpeed()
    {
        // Manipulate out for all speeds, regardless of nFields count
        out(1, 22) = in(1, 22);
        out[23] = ""; // new field speed 1
        out(24, 34) = in(23, 33);
        out[35] = ""; // new field speed 2
        out(36, 46) = in(34, 44);
        out[47] = ""; // new field speed 3
        out(48, 58) = in(45, 55);
        out[59] = ""; // new field speed 4
        out(60, nFields + 4) = in(56, nFields);
        // But then only modify the nFields based on the original size of the object
        if (nFields >= 22) { // This will always do speed 1
            ++nFields;
        }
        if (nFields >= 33) { // Only do speed 2 if we have that many input args
            ++nFields;
        }
        if (nFields >= 44) { // Only do speed 3 if we have that many input args
            ++nFields;
        }
        if (nFields >= 55) { // Only do speed 4 if we have that many input args
            ++nFields;
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV22_1_0_to_V22_2_0() { return std::make_unique<V22_1_0_to_V22_2_0>(); }
