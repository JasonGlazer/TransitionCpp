// EnergyPlus 7.1.0 to 7.2.0
#include "../core/Transition.h"

namespace {

class V7_1_0_to_V7_2_0 final : public Transition
{
    using This = V7_1_0_to_V7_2_0;

public:
    V7_1_0_to_V7_2_0() : Transition("7.1.0", "7.2.0")
    {
        on("AirConditioner:VariableRefrigerantFlow", &This::airConditionerVariableRefrigerantFlow);
        on("Coil:Cooling:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("Coil:Cooling:DX:TwoSpeed", &This::coilCoolingDxTwoSpeed);
        on("ConstructionProperty:UseHBAlgorithmCondFDDetailed", &This::constructionPropertyUseHBAlgorithmCondFDDetailed);
        on("ExternalInterface", &This::externalInterface);
        on("ExternalInterface:FunctionalMockupUnit", &This::externalInterfaceFunctionalMockupUnit);
        on("ExternalInterface:FunctionalMockupUnit:From:Variable", &This::functionalMockupUnitFromVariable);
        on("ExternalInterface:FunctionalMockupUnit:To:Actuator", &This::externalInterfaceFunctionalMockupUnitToActuator);
        on("ExternalInterface:FunctionalMockupUnit:To:Schedule", &This::externalInterfaceFunctionalMockupUnitToSchedule);
        on("ExternalInterface:FunctionalMockupUnit:To:Variable", &This::functionalMockupUnitToVariable);
        on("HeatBalanceAlgorithm", &This::heatBalanceAlgorithm);
        on("Sizing:Zone", &This::sizingZone);
        on("WindowMaterial:Gas", &This::windowMaterialGas);

        rename("SurfaceContaminantSourceAndSink:GenericContaminant:BoudaryLayerDiffusion",
               "SurfaceContaminantSourceAndSink:Generic:BoundaryLayerDiffusion");
        rename("SurfaceContaminantSourceAndSink:GenericContaminant:DepositionVelocitySink",
               "SurfaceContaminantSourceAndSink:Generic:DepositionVelocitySink");
        rename("SurfaceContaminantSourceAndSink:GenericContaminant:PressureDriven", "SurfaceContaminantSourceAndSink:Generic:PressureDriven");
        rename("ZoneContaminantSourceAndSink:GenericContaminant:Constant", "ZoneContaminantSourceAndSink:Generic:Constant");
        rename("ZoneContaminantSourceAndSink:GenericContaminant:CutoffModel", "ZoneContaminantSourceAndSink:Generic:CutoffModel");
        rename("ZoneContaminantSourceAndSink:GenericContaminant:DecaySource", "ZoneContaminantSourceAndSink:Generic:DecaySource");
        rename("ZoneContaminantSourceAndSink:GenericContaminant:DepositionRateSink", "ZoneContaminantSourceAndSink:Generic:DepositionRateSink");
    }

private:
    // AirConditioner:VariableRefrigerantFlow
    void airConditionerVariableRefrigerantFlow()
    {
        out(1, 17) = in(1, 17);
        out[18] = "";
        if (nFields <= 55) {
            out(19, nFields + 1) = in(18, nFields);
            ++nFields;
        } else {
            out(19, 56) = in(18, 55);
            out[57] = in[56];
            out[58] = "";
            out[59] = "";
            out(60, nFields + 4) = in(57, nFields);
            nFields += 4;
        }
    }

    // Coil:Cooling:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        out(1, 21) = in(1, 21);
        out[22] = "";
        out(23, 40) = in(22, 39);
        out[41] = "";
        out(42, 55) = in(40, 53);
        if (nFields > 53) {
            out(56, 59) = in(54, 57);
            out[60] = "";
            out(61, 74) = in(58, 71);
        }
        if (nFields > 71) {
            out(75, 78) = in(72, 75);
            out[79] = "";
            out(80, 93) = in(76, 89);
            nFields += 4;
        } else {
            if (nFields > 53) {
                nFields += 3;
            } else {
                nFields += 2;
            }
        }
    }

    // Coil:Cooling:DX:TwoSpeed
    void coilCoolingDxTwoSpeed()
    {
        out(1, 6) = in(1, 6);
        out[7] = "";
        out(8, nFields + 1) = in(7, nFields);
        ++nFields;
    }

    // ConstructionProperty:UseHBAlgorithmCondFDDetailed
    void constructionPropertyUseHBAlgorithmCondFDDetailed()
    {
        become("SurfaceProperty:HeatTransferAlgorithm:Construction");
        out[1] = "";
        out[2] = "ConductionFiniteDifference";
        out[3] = in[1];
        nFields = 3;
    }

    // ExternalInterface
    void externalInterface()
    {
        copyFields();
        if (same(out[1], "FunctionalMockupUnit")) out[1] = "FunctionalMockupUnitImport";
    }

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

    // HeatBalanceAlgorithm
    void heatBalanceAlgorithm()
    {
        changed = false;
        changed = true;
        copyFields();
        if (same(in[1], "ConductionFiniteDifferenceSimplified")) {
            out[1] = "ConductionTransferFunction";
        } else {
            changed = false;
        }
    }

    // Sizing:Zone
    void sizingZone()
    {
        // minfields goes from 18 to 22
        out[1] = in[1];
        out[2] = "SupplyAirTemperature";
        out[3] = in[2];
        out[4] = "";
        out[5] = "SupplyAirTemperature";
        out[6] = in[3];
        out[7] = "";
        out(8, nFields + 4) = in(4, nFields);
        nFields += 4;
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
