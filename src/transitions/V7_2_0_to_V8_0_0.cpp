// EnergyPlus 7.2.0 to 8.0.0
#include "../core/Transition.h"

namespace {

class V7_2_0_to_V8_0_0 final : public Transition
{
    using This = V7_2_0_to_V8_0_0;

public:
    V7_2_0_to_V8_0_0() : Transition("7.2.0", "8.0.0")
    {
        on("AirConditioner:VariableRefrigerantFlow", &This::airConditionerVariableRefrigerantFlow);
        on("AirLoopHVAC:UnitaryHeatPump:WaterToAir", &This::airLoopHVACUnitaryHeatPumpWaterToAir);
        on("Boiler:HotWater", &This::boilerHotWater);
        on("Branch", &This::branch);
        on("BuildingSurface:Detailed", &This::buildingSurfaceDetailed);
        on("Chiller:Absorption", &This::chillerAbsorption);
        on("Chiller:Absorption:Indirect", &This::chillerAbsorptionIndirect);
        on("Chiller:CombustionTurbine", &This::chillerCombustionTurbine);
        on("Chiller:ConstantCOP", &This::chillerConstantCOP);
        on("Chiller:Electric", &This::chillerElectric);
        on("Chiller:Electric:EIR", &This::chillerElectricEir);
        on("Chiller:Electric:ReformulatedEIR", &This::chillerElectricReformulatedEIR);
        on("Chiller:EngineDriven", &This::chillerEngineDriven);
        on("Coil:Heating:DX:MultiSpeed", &This::coilHeatingDxMultiSpeed);
        on("CondenserEquipmentList", &This::plantEquipmentList);
        on("EnergyManagementSystem:MeteredOutputVariable", &This::energyManagementSystemMeteredOutputVariable);
        on("EnergyManagementSystem:OutputVariable", &This::energyManagementSystemOutputVariable);
        on("FenestrationSurface:Detailed", &This::fenestrationSurfaceDetailed);
        on("Floor:Detailed", &This::wallDetailed);
        on("HeatExchanger:Hydronic", &This::heatExchangerHydronic);
        on("HeatExchanger:Plate", &This::heatExchangerPlate);
        on("HeatExchanger:WatersideEconomizer", &This::heatExchangerWatersideEconomizer);
        on("PlantEquipmentList", &This::plantEquipmentList);
        on("RoofCeiling:Detailed", &This::wallDetailed);
        on("Shading:Building:Detailed", &This::shadingSiteDetailed);
        on("Shading:Site:Detailed", &This::shadingSiteDetailed);
        on("Shading:Zone:Detailed", &This::shadingZoneDetailed);
        on("ShadowCalculation", &This::shadowCalculation);
        on("Wall:Detailed", &This::wallDetailed);
        on("ZoneHVAC:HighTemperatureRadiant", &This::zoneHVACHighTemperatureRadiant);
        on("ZoneHVAC:WaterToAirHeatPump", &This::zoneHVACWaterToAirHeatPump);

        rename("AirflowNetwork:Distribution:Component:ConstantVolumeFan", "AirflowNetwork:Distribution:Component:Fan");
    }

private:
    void preprocess() override
    {
        // Some output variables get another name for chillers than for chiller heaters.
        for (const char *name : {"Chiller:Electric:EIR", "Chiller:Electric:ReformulatedEIR", "Chiller:Electric", "Chiller:Absorption:Indirect",
                                 "Chiller:Absorption", "Chiller:ConstantCOP", "Chiller:EngineDriven", "Chiller:CombustionTurbine"}) {
            nChillers += idf.count(name);
        }
        for (const char *name : {"ChillerHeater:Absorption:DirectFired", "ChillerHeater:Absorption:DoubleEffect"}) nChillerHeaters += idf.count(name);
    }

    void afterLastObject() override
    {
        if (!hasRvi()) return;
        message("Warning", "rvi file associated with this input is being processed. Review for accuracy.");
        writeLine("");
    }

    // AirConditioner:VariableRefrigerantFlow
    void airConditionerVariableRefrigerantFlow()
    {
        copyFields();
        if (same(out[67], "electric")) out[67] = "Electricity";
    }

    // AirLoopHVAC:UnitaryHeatPump:WaterToAir
    void airLoopHVACUnitaryHeatPumpWaterToAir()
    {
        copyFields();
        message(
            "Warning",
            objectName + "=\"" + out[1] +
                "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference document for details.");
    }

    // Boiler:HotWater
    void boilerHotWater()
    {
        copyUnchanged();
        if (same(out[15], "VariableFlow")) {
            message("Warning", objectName + "=\"" + out[1] +
                                   "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference "
                                   "document for details.");
            out[15] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Branch
    void branch()
    {
        // to new HeatExchanger:FluidToFluid
        copyFields();
        // field 4 and every 5 thereafter is object type
        for (int arg = 4; arg <= nFields; arg += 5) {
            if (same(out[arg], "HeatExchanger:WaterSideEconomizer")) out[arg] = "HeatExchanger:FluidToFluid";
            if (same(out[arg], "HeatExchanger:Hydronic")) out[arg] = "HeatExchanger:FluidToFluid";
            if (same(out[arg], "HeatExchanger:Plate")) out[arg] = "HeatExchanger:FluidToFluid";
        }
    }

    // BuildingSurface:Detailed
    void buildingSurfaceDetailed()
    {
        // not strictly a transition problem but made first 3 vertices required.
        // in general, blank vertex fields should be 0
        copyFields();
        for (int arg = 12; arg <= nFields; ++arg) {
            if (out[arg].empty()) out[arg] = "0.0";
        }
    }

    // Chiller:Absorption
    void chillerAbsorption()
    {
        copyUnchanged();
        if (same(out[23], "VariableFlow")) {
            message("Warning",
                    objectName + "=\"" + out[1] + "\" defaults for this object have changed. See InputOutputReference document for details.");
            out[23] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:Absorption:Indirect
    void chillerAbsorptionIndirect()
    {
        copyUnchanged();
        if (same(out[16], "VariableFlow")) {
            message("Warning",
                    objectName + "=\"" + out[1] + "\" defaults for this object have changed. See InputOutputReference document for details.");
            out[16] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:CombustionTurbine
    void chillerCombustionTurbine()
    {
        copyUnchanged();
        if (same(out[54], "VariableFlow")) {
            message("Warning", objectName + "=\"" + out[1] +
                                   "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference "
                                   "document for details.");
            out[54] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:ConstantCOP
    void chillerConstantCOP()
    {
        copyUnchanged();
        if (same(out[11], "VariableFlow")) {
            message("Warning", objectName + "=\"" + out[1] +
                                   "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference "
                                   "document for details.");
            out[11] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:Electric
    void chillerElectric()
    {
        copyUnchanged();
        if (same(out[27], "VariableFlow")) {
            message("Warning", objectName + "=\"" + out[1] +
                                   "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference "
                                   "document for details.");
            out[27] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:Electric:EIR
    void chillerElectricEir()
    {
        copyUnchanged();
        if (same(out[23], "VariableFlow")) {
            message("Warning",
                    objectName + "=\"" + out[1] + "\" defaults for this object have changed. See InputOutputReference document for details.");
            out[23] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:Electric:ReformulatedEIR
    void chillerElectricReformulatedEIR()
    {
        copyUnchanged();
        if (same(out[21], "VariableFlow")) {
            message("Warning",
                    objectName + "=\"" + out[1] + "\" defaults for this object have changed. See InputOutputReference document for details.");
            out[21] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Chiller:EngineDriven
    void chillerEngineDriven()
    {
        copyUnchanged();
        if (same(out[41], "VariableFlow")) {
            message("Warning", objectName + "=\"" + out[1] +
                                   "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference "
                                   "document for details.");
            out[41] = "LeavingSetpointModulated";
            changed = true;
        }
    }

    // Coil:Heating:DX:MultiSpeed
    void coilHeatingDxMultiSpeed()
    {
        out(1, 5) = in(1, 5);
        out[6] = "";
        out(7, 16) = in(6, 15);
        out[17] = "";
        out(18, 21) = in(16, 19);
        out[22] = "";
        out(23, 32) = in(20, 29);
        out[33] = "";
        out(34, 40) = in(30, 36);
        int nOut = nFields + 4;
        if (nFields > 36) {
            out(41, 43) = in(37, 39);
            out[44] = "";
            out(45, 51) = in(40, 46);
            ++nOut;
        }
        if (nFields > 46) {
            out(52, 54) = in(47, 49);
            out[55] = "";
            out(56, 62) = in(50, 56);
            ++nOut;
        }
        nFields = nOut;
    }

    // EnergyManagementSystem:MeteredOutputVariable
    void energyManagementSystemMeteredOutputVariable()
    {
        // The units moved from the end of the name to a field of their own.
        if (macros()) {
            copyUnchanged();
            message("Warning", objectName + "=\"" + out[1] + "\" is in imf file and might be a macro. Not converted.");
            return;
        }
        copyFields();
        int close = rfind(out[1], "]"), open = rfind(out[1], "[");
        out[9] = "";
        if (close > 0 && close == out[1].size()) {
            out[9] = ltrim(cut(sub(out[1], open + 1, close - 1), 15));
            out[1] = sub(out[1], 1, open - 1);
        }
        nFields = 9;
    }

    // EnergyManagementSystem:OutputVariable
    void energyManagementSystemOutputVariable()
    {
        // The units moved from the end of the name to a field of their own.
        if (macros()) {
            copyUnchanged();
            message("Warning", objectName + "=\"" + out[1] + "\" is in imf file and might be a macro. Not converted.");
            return;
        }
        copyFields();
        int close = rfind(out[1], "]"), open = rfind(out[1], "[");
        out[6] = "";
        if (close > 0 && close == out[1].size()) {
            out[6] = ltrim(cut(sub(out[1], open + 1, close - 1), 15));
            out[1] = sub(out[1], 1, open - 1);
        }
        nFields = 6;
    }

    // FenestrationSurface:Detailed
    void fenestrationSurfaceDetailed()
    {
        // not strictly a transition problem but made first 3 vertices required.
        // in general, blank vertex fields should be 0
        copyFields();
        for (int arg = 11; arg <= nFields; ++arg) {
            if (out[arg].empty()) out[arg] = "0.0";
        }
    }

    // HeatExchanger:Hydronic
    void heatExchangerHydronic()
    {
        become("HeatExchanger:FluidToFluid");
        out[1] = in[1];
        out[2] = "";
        out[3] = in[5];
        out[4] = in[6];
        out[5] = in[13];
        out[6] = in[7];
        out[7] = in[8];
        out[8] = in[14];
        out[9] = in[11];
        if (same(out[9], "UFactorTimesAreaEffectiveness")) out[9] = "CrossFlowBothUnMixed";
        out[10] = in[12];
        out[11] = "CoolingSetpointOnOffWithComponentOverride";
        out[12] = in[8];
        out[13] = "0.0";
        out[14] = "FreeCooling";
        out[15] = in[17];
        out[16] = in[15];
        out[17] = in[9];
        nFields = 17;
        write();
        // create new object SetpointManager:Scheduled
        become("SetpointManager:Scheduled");
        out[1] = pad(in[1], 500) + " Setpoint Manager";
        out[2] = "Temperature";
        out[3] = in[4];
        out[4] = in[8];
        nFields = 4;
        write();
        written();
    }

    // HeatExchanger:Plate
    void heatExchangerPlate()
    {
        become("HeatExchanger:FluidToFluid");
        out[1] = in[1];
        out[2] = "";
        out[3] = in[4];
        out[4] = in[5];
        out[5] = in[10];
        out[6] = in[6];
        out[7] = in[7];
        out[8] = in[11];
        out[9] = in[8];
        if (same(out[9], "UFactorTimesAreaEffectiveness")) out[9] = "CrossFlowBothUnMixed";
        out[10] = in[9];
        out[11] = "UncontrolledOn";
        out[12] = "";
        out[13] = "";
        out[14] = "LoopToLoop";
        out[15] = "";
        out[16] = "";
        out[17] = "";
        nFields = 17;
    }

    // HeatExchanger:WatersideEconomizer
    void heatExchangerWatersideEconomizer()
    {
        become("HeatExchanger:FluidToFluid");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = in[6];
        out[4] = in[7];
        out[5] = in[9];
        out[6] = in[4];
        out[7] = in[5];
        out[8] = in[8];
        out[9] = in[2];
        if (same(out[9], "PlateFrame")) out[9] = "CrossFlowBothUnMixed";
        out[10] = in[10];
        out[11] = "CoolingDifferentialOnOff";
        out[12] = "";
        out[13] = in[11];
        out[14] = "FreeCooling";
        nFields = 14;
    }

    // PlantEquipmentList
    // CondenserEquipmentList
    void plantEquipmentList()
    {
        // to new HeatExchanger:FluidToFluid
        copyFields();
        // field 2 and every 2nd thereafter is object type
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same(out[arg], "HeatExchanger:WaterSideEconomizer")) out[arg] = "HeatExchanger:FluidToFluid";
            if (same(out[arg], "HeatExchanger:Hydronic")) out[arg] = "HeatExchanger:FluidToFluid";
            if (same(out[arg], "HeatExchanger:Plate")) out[arg] = "HeatExchanger:FluidToFluid";
        }
    }

    // Shading:Site:Detailed
    // Shading:Building:Detailed
    void shadingSiteDetailed()
    {
        // not strictly a transition problem but made first 3 vertices required.
        // in general, blank vertex fields should be 0
        copyFields();
        for (int arg = 4; arg <= nFields; ++arg) {
            if (out[arg].empty()) out[arg] = "0.0";
        }
    }

    // Shading:Zone:Detailed
    void shadingZoneDetailed()
    {
        // not strictly a transition problem but made first 3 vertices required.
        // in general, blank vertex fields should be 0
        copyFields();
        for (int arg = 5; arg <= nFields; ++arg) {
            if (out[arg].empty()) out[arg] = "0.0";
        }
    }

    // ShadowCalculation
    void shadowCalculation()
    {
        out[1] = "AverageOverDaysInFrequency";
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
    }

    // Wall:Detailed
    // RoofCeiling:Detailed
    // Floor:Detailed
    void wallDetailed()
    {
        // not strictly a transition problem but made first 3 vertices required.
        // in general, blank vertex fields should be 0
        copyFields();
        for (int arg = 10; arg <= nFields; ++arg) {
            if (out[arg].empty()) out[arg] = "0.0";
        }
    }

    // ZoneHVAC:HighTemperatureRadiant
    void zoneHVACHighTemperatureRadiant()
    {
        copyFields();
        if (same(out[5], "electric")) out[5] = "Electricity";
        if (same(out[5], "gas")) out[5] = "NaturalGas";
    }

    // ZoneHVAC:WaterToAirHeatPump
    void zoneHVACWaterToAirHeatPump()
    {
        copyFields();
        message(
            "Warning",
            objectName + "=\"" + out[1] +
                "\" defaults for this object have changed. Results may be different than previous. See InputOutputReference document for details.");
    }
};

} // namespace

std::unique_ptr<Transition> makeV7_2_0_to_V8_0_0() { return std::make_unique<V7_2_0_to_V8_0_0>(); }
