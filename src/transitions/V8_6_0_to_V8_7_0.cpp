// EnergyPlus 8.6.0 to 8.7.0
#include "../core/Transition.h"

namespace {

class V8_6_0_to_V8_7_0 final : public Transition
{
    using This = V8_6_0_to_V8_7_0;

public:
    V8_6_0_to_V8_7_0() : Transition("8.6.0", "8.7.0")
    {
        custom("airflowNetworkDistributionComponentDuct", &This::airflowNetworkDistributionComponentDuct);
    }

private:
    // AirflowNetwork:Distribution:Component:Duct
    void airflowNetworkDistributionComponentDuct()
    {
        objectName = "AirflowNetwork:Distribution:Component:Duct";
        out(1, 6) = in(1, 6);
        float afnDuctUVal = number(in[7]);
        const float afnDuctFracRcond = 0.815384615f;
        out[7] = fixed(afnDuctUVal / afnDuctFracRcond, 10, 6);
        out[8] = in[8];
        const float afnDuctFracRout = 0.153846154f;
        out[9] = fixed(afnDuctUVal / afnDuctFracRout, 10, 6);
        const float afnDuctFracRin = 0.030769231f;
        out[10] = fixed(afnDuctUVal / afnDuctFracRin, 10, 6);
        nFields += 2;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_6_0_to_V8_7_0() { return std::make_unique<V8_6_0_to_V8_7_0>(); }
