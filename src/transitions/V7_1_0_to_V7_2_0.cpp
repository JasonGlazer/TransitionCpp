// EnergyPlus 7.1.0 to 7.2.0
#include "../core/Transition.h"

namespace {

class V7_1_0_to_V7_2_0 final : public Transition
{
    using This = V7_1_0_to_V7_2_0;

public:
    V7_1_0_to_V7_2_0() : Transition("7.1.0", "7.2.0")
    {
        custom("externalInterfaceFunctionalMockupUnit", &This::externalInterfaceFunctionalMockupUnit);
        custom("functionalMockupUnitFromVariable", &This::functionalMockupUnitFromVariable);
        custom("externalInterfaceFunctionalMockupUnitToActuator", &This::externalInterfaceFunctionalMockupUnitToActuator);
        custom("externalInterfaceFunctionalMockupUnitToSchedule", &This::externalInterfaceFunctionalMockupUnitToSchedule);
        custom("functionalMockupUnitToVariable", &This::functionalMockupUnitToVariable);
        custom("windowMaterialGas", &This::windowMaterialGas);
    }

private:
    // ExternalInterface:FunctionalMockupUnit
    void externalInterfaceFunctionalMockupUnit() { become("ExternalInterface:FunctionalMockupUnitImport"); }

    // ExternalInterface:FunctionalMockupUnit:From:Variable
    void functionalMockupUnitFromVariable()
    {
        become("ExternalInterface:FunctionalMockupUnitImport:From:Variable");
        copyUnchanged();
        if (out[1].empty()) {
            out[1] = "*";
            changed = true;
        }
        if (!updateOutputName(2, Output::Other)) skip();
    }

    // ExternalInterface:FunctionalMockupUnit:To:Actuator
    void externalInterfaceFunctionalMockupUnitToActuator() { become("ExternalInterface:FunctionalMockupUnitImport:To:Actuator"); }

    // ExternalInterface:FunctionalMockupUnit:To:Schedule
    void externalInterfaceFunctionalMockupUnitToSchedule() { become("ExternalInterface:FunctionalMockupUnitImport:To:Schedule"); }

    // ExternalInterface:FunctionalMockupUnit:To:Variable
    void functionalMockupUnitToVariable()
    {
        become("ExternalInterface:FunctionalMockupUnitImport:To:Variable");
        copyUnchanged();
        if (out[1].empty()) {
            out[1] = "*";
            changed = true;
        }
        if (!updateOutputName(2, Output::Other)) skip();
    }

    // WindowMaterial:Gas
    void windowMaterialGas()
    {
        if (nFields >= 5) {
            ++nFields;
            out(1, 5) = in(1, 5);
            out[6] = "0.0";
        } else {
            copyFields();
        }
        if (nFields > 6) {
            ++nFields;
            out(7, 8) = in(6, 7);
            out[9] = "0.0";
        }
        if (nFields > 9) {
            ++nFields;
            out(10, 11) = in(8, 9);
            out[12] = "0.0";
        }
        if (nFields >= 13) out[13] = in[10];
        if (nFields >= 14) out[14] = in[11];
    }
};

} // namespace

std::unique_ptr<Transition> makeV7_1_0_to_V7_2_0() { return std::make_unique<V7_1_0_to_V7_2_0>(); }
