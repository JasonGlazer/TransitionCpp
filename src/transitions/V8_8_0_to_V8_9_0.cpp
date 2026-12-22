// EnergyPlus 8.8.0 to 8.9.0
#include "../core/Transition.h"

namespace {

class V8_8_0_to_V8_9_0 final : public Transition
{
    using This = V8_8_0_to_V8_9_0;

public:
    V8_8_0_to_V8_9_0() : Transition("8.8.0", "8.9.0")
    {
        on("AirConditioner:VariableRefrigerantFlow", &This::airConditionerVariableRefrigerantFlow);
        on("Boiler:HotWater", &This::boilerHotWater);
        on("Boiler:Steam", &This::boilerSteam);
        on("Branch", &This::branch);
        on("Chiller:Absorption", &This::chillerAbsorption);
        on("Chiller:Absorption:Indirect", &This::chillerAbsorptionIndirect);
        on("Chiller:CombustionTurbine", &This::chillerCombustionTurbine);
        on("Chiller:ConstantCOP", &This::chillerConstantCOP);
        on("Chiller:Electric", &This::chillerElectric);
        on("Chiller:Electric:EIR", &This::chillerElectricEir);
        on("Chiller:Electric:ReformulatedEIR", &This::chillerElectricReformulatedEIR);
        on("Chiller:EngineDriven", &This::chillerEngineDriven);
        on("ChillerHeater:Absorption:DirectFired", &This::chillerHeaterAbsorptionDirectFired);
        on("CondenserEquipmentList", &This::condenserEquipmentList);
        on("ElectricEquipment:ITE:AirCooled", &This::electricEquipmentIteAirCooled);
        on("FuelFactors", &This::fuelFactors);
        on("Generator:CombustionTurbine", &This::generatorCombustionTurbine);
        on("Generator:InternalCombustionEngine", &This::generatorInternalCombustionEngine);
        on("Generator:MicroTurbine", &This::generatorMicroTurbine);
        on("Generator:WindTurbine", &This::generatorWindTurbine);
        on("GroundHeatExchanger:Vertical", &This::groundHeatExchangerVertical);
        on("HeatBalanceAlgorithm", &This::heatBalanceAlgorithm);
        on("Output:Constructions", &This::outputConstructions);
        on("Output:Table:SummaryReports", &This::outputTableSummaryReports);
        on("Schedule:Compact", &This::scheduleCompact);
        on("Schedule:Day:Interval", &This::scheduleDayInterval);
        on("Schedule:Day:List", &This::scheduleDayList);
        on("SizingPeriod:DesignDay", &This::sizingPeriodDesignDay);
        on("WaterHeater:Mixed", &This::waterHeaterMixed);
        on("WaterHeater:Stratified", &This::waterHeaterStratified);
        on("Zone", &This::zone);
        on("ZoneAirHeatBalanceAlgorithm", &This::zoneAirHeatBalanceAlgorithm);
        on("ZoneHVAC:EquipmentList", &This::zoneHVACEquipmentList);
    }

private:
    // AirConditioner:VariableRefrigerantFlow
    void airConditionerVariableRefrigerantFlow()
    {
        copyFields();
        if (nFields >= 67) fixFuelType(out[67]);
    }

    // Boiler:HotWater
    void boilerHotWater()
    {
        copyFields();
        if (nFields >= 2) fixFuelType(out[2]);
        if (nFields >= 15 && same(in[15], "VariableFlow")) out[15] = "LeavingSetpointModulated";
    }

    // Boiler:Steam
    void boilerSteam()
    {
        copyFields();
        if (nFields >= 2) fixFuelType(out[2]);
    }

    // Branch
    void branch()
    {
        copyUnchanged();
        // replace GLHE object type name
        // object types are on fields: 3, 7, 11, 15, ...
        int i = 0;
        while (true) {
            ++i;
            int curField = 4 * (i - 1) + 3;
            if (curField > nFields) break;
            if (same(in[curField], "GroundHeatExchanger:Vertical")) out[curField] = "GroundHeatExchanger:System";
        }
    }

    // Chiller:Absorption
    void chillerAbsorption()
    {
        copyFields();
        if (nFields >= 23 && same(in[23], "VariableFlow")) out[23] = "LeavingSetpointModulated";
    }

    // Chiller:Absorption:Indirect
    void chillerAbsorptionIndirect()
    {
        copyFields();
        if (nFields >= 16 && same(in[16], "VariableFlow")) out[16] = "LeavingSetpointModulated";
    }

    // Chiller:CombustionTurbine
    void chillerCombustionTurbine()
    {
        copyFields();
        if (nFields >= 54 && same(in[54], "VariableFlow")) out[54] = "LeavingSetpointModulated";
        if (nFields >= 55) fixFuelType(out[55]);
    }

    // Chiller:ConstantCOP
    void chillerConstantCOP()
    {
        copyFields();
        if (nFields >= 11 && same(in[11], "VariableFlow")) out[11] = "LeavingSetpointModulated";
    }

    // Chiller:Electric
    void chillerElectric()
    {
        copyFields();
        if (nFields >= 27 && same(in[27], "VariableFlow")) out[27] = "LeavingSetpointModulated";
    }

    // Chiller:Electric:EIR
    void chillerElectricEir()
    {
        copyFields();
        if (nFields >= 23 && same(in[23], "VariableFlow")) out[23] = "LeavingSetpointModulated";
    }

    // Chiller:Electric:ReformulatedEIR
    void chillerElectricReformulatedEIR()
    {
        copyFields();
        if (nFields >= 22 && same(in[22], "VariableFlow")) out[22] = "LeavingSetpointModulated";
    }

    // Chiller:EngineDriven
    void chillerEngineDriven()
    {
        copyFields();
        if (nFields >= 36) fixFuelType(out[36]);
        if (nFields >= 41 && same(in[41], "VariableFlow")) out[41] = "LeavingSetpointModulated";
    }

    // ChillerHeater:Absorption:DirectFired
    void chillerHeaterAbsorptionDirectFired()
    {
        copyFields();
        if (nFields >= 33) fixFuelType(out[33]);
    }

    // CondenserEquipmentList
    void condenserEquipmentList()
    {
        copyUnchanged();
        // replace GLHE object type name
        // object types are on fields: 2, 4, 6, 8, ...
        int i = 0;
        while (true) {
            ++i;
            int curField = 2 * (i - 1) + 2;
            if (curField > nFields) break;
            if (same(in[curField], "GroundHeatExchanger:Vertical")) out[curField] = "GroundHeatExchanger:System";
        }
    }

    // ElectricEquipment:ITE:AirCooled
    void electricEquipmentIteAirCooled()
    {
        out(1, 2) = in(1, 2);
        out[3] = "FlowFromSystem";
        out(4, nFields + 1) = in(3, nFields);
        ++nFields;
    }

    // FuelFactors
    void fuelFactors()
    {
        copyFields();
        if (nFields >= 1) {
            fixFuelType(out[1]);
            // For fuelfactors, the current IDD choice is Propane, so override that here until #5941 is resolved (standardize fuel types)
            if (same(out[1], "PropaneGas")) out[1] = "Propane";
        }
    }

    // Generator:CombustionTurbine
    void generatorCombustionTurbine()
    {
        copyFields();
        if (nFields >= 22) fixFuelType(out[22]);
    }

    // Generator:InternalCombustionEngine
    void generatorInternalCombustionEngine()
    {
        copyFields();
        if (nFields >= 20) fixFuelType(out[20]);
    }

    // Generator:MicroTurbine
    void generatorMicroTurbine()
    {
        copyFields();
        if (nFields >= 12) fixFuelType(out[12]);
    }

    // Generator:WindTurbine
    void generatorWindTurbine()
    {
        copyFields();
        if (nFields >= 3) {
            if (same(in[3], "HAWT")) {
                out[3] = "HorizontalAxisWindTurbine";
            } else if (same(in[3], "None")) {
                out[3] = "HorizontalAxisWindTurbine";
            } else if (same(in[3], "VAWT")) {
                out[3] = "VerticalAxisWindTurbine";
            }
        }
        if (nFields >= 4) {
            if (same(in[4], "FSFP")) {
                out[4] = "FixedSpeedFixedPitch";
            } else if (same(in[4], "FSVP")) {
                out[4] = "FixedSpeedVariablePitch";
            } else if (same(in[4], "VSFP")) {
                out[4] = "VariableSpeedFixedPitch";
            } else if (same(in[4], "VSVP")) {
                out[4] = "VariableSpeedVariablePitch";
            } else if (same(in[4], "None")) {
                out[4] = "VariableSpeedVariablePitch";
            }
        }
    }

    // GroundHeatExchanger:Vertical
    void groundHeatExchangerVertical()
    {
        objectName = "GroundHeatExchanger:System";
        // store the date for later
        temp = in;
        int tempArgsNum = nFields;
        // write the GLHE:System object
        become(objectName);
        out(1, 4) = temp(1, 4); // no change
        out[5] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        out[6] = temp[1] + " Ground Temps";
        out(7, 8) = temp(8, 9);
        out[9] = temp[1] + " Response Factors";
        nFields = 9;
        write();
        // write the GLHE:Props object
        become("GroundHeatExchanger:Vertical:Properties");
        out[1] = temp[1] + " Properties";
        out[2] = "1";
        out[3] = temp[6];
        float glheTempVal = number(temp[7]);
        out[4] = toWideText(glheTempVal * 2);
        out[5] = temp[11];
        out[6] = "3.90E+06";
        out[7] = temp[12];
        out[8] = "1.77E+06";
        out[9] = temp[13];
        out[10] = temp[15];
        out[11] = temp[14];
        nFields = 11;
        write();
        // write the ground temps object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = temp[1] + " Ground Temps";
        out[2] = temp[8];
        out[3] = "920";
        glheTempVal = 0.0f;
        glheTempVal = number(temp[9]);
        out[4] = toWideText(glheTempVal / 920);
        out[5] = temp[10];
        out[6] = "3.2";
        out[7] = "8";
        nFields = 7;
        write();
        become("GroundHeatExchanger:ResponseFactors");
        out[1] = temp[1] + " Response Factors";
        out[2] = temp[1] + " Properties";
        out[3] = temp[5];
        out[4] = temp[17];
        nFields = 4;
        int i = 0;
        while (true) {
            ++i;
            int curField = 2 * (i - 1) + 19;
            if (curField > tempArgsNum) break;
            out[nFields + 1] = temp[curField];
            out[nFields + 2] = temp[curField + 1];
            nFields += 2;
        }
        write();
        // already written
        written();
    }

    // HeatBalanceAlgorithm
    void heatBalanceAlgorithm()
    {
        copyFields();
        if (nFields >= 1) {
            if (same(in[1], "Default")) {
                out[1] = "ConductionTransferFunction";
            } else if (same(in[1], "CTF")) {
                out[1] = "ConductionTransferFunction";
            } else if (same(in[1], "EMPD")) {
                out[1] = "MoisturePenetrationDepthConductionTransferFunction";
            } else if (same(in[1], "CondFD")) {
                out[1] = "ConductionFiniteDifference";
            } else if (same(in[1], "CONDUCTIONFINITEDIFFERENCEDETAILED")) {
                out[1] = "ConductionFiniteDifference";
            } else if (same(in[1], "HAMT")) {
                out[1] = "CombinedHeatAndMoistureFiniteElement";
            }
        }
    }

    // Output:Constructions
    void outputConstructions()
    {
        copyFields();
        if (nFields >= 1) {
            if (same(sub(in[1], 1, 3), "Con")) {
                out[1] = "Constructions";
            } else if (same(sub(in[1], 1, 3), "Mat")) {
                out[1] = "Materials";
            }
        }
        if (nFields >= 2) {
            if (same(sub(in[2], 1, 3), "Con")) {
                out[2] = "Constructions";
            } else if (same(sub(in[2], 1, 3), "Mat")) {
                out[2] = "Materials";
            }
        }
    }

    // Output:Table:SummaryReports
    void outputTableSummaryReports()
    {
        changed = false;
        int curField = 0;
        for (int tempArgsNum = 1; tempArgsNum <= nFields; ++tempArgsNum) {
            // Skip blank fields
            if (!in[tempArgsNum].empty()) {
                ++curField;
                out[curField] = in[tempArgsNum];
            }
        }
        if (curField < nFields) {
            changed = true;
            nFields = curField;
        }
    }

    // Schedule:Compact
    void scheduleCompact()
    {
        objectName = "Schedule:Compact";
        copyFields();
        for (int arg = 3; arg <= nFields; ++arg) {
            Text upperInArg = upper(in[arg]);
            if (find(upperInArg, "INTERPOLATE") > 0 && find(upperInArg, "YES") > 0) out[arg] = "Interpolate:Average";
        }
    }

    // Schedule:Day:Interval
    void scheduleDayInterval()
    {
        objectName = "Schedule:Day:Interval";
        copyFields();
        if (same(in[3], "YES")) out[3] = "Average";
    }

    // Schedule:Day:List
    void scheduleDayList()
    {
        objectName = "Schedule:Day:List";
        copyFields();
        if (same(in[3], "YES")) out[3] = "Average";
    }

    // SizingPeriod:DesignDay
    void sizingPeriodDesignDay()
    {
        copyFields();
        if (nFields >= 18) {
            if (same(in[18], "0")) {
                out[18] = "No";
            } else if (same(in[18], "1")) {
                out[18] = "Yes";
            }
        }
        if (nFields >= 19) {
            if (same(in[19], "0")) {
                out[19] = "No";
            } else if (same(in[19], "1")) {
                out[19] = "Yes";
            }
        }
        if (nFields >= 20) {
            if (same(in[20], "0")) {
                out[20] = "No";
            } else if (same(in[20], "1")) {
                out[20] = "Yes";
            }
        }
    }

    // WaterHeater:Mixed
    void waterHeaterMixed()
    {
        copyFields();
        if (nFields >= 11) fixFuelType(out[11]);
        if (nFields >= 15) fixFuelType(out[15]);
        if (nFields >= 18) fixFuelType(out[18]);
    }

    // WaterHeater:Stratified
    void waterHeaterStratified()
    {
        copyFields();
        if (nFields >= 17) fixFuelType(out[17]);
        if (nFields >= 20) fixFuelType(out[20]);
        if (nFields >= 24) fixFuelType(out[24]);
    }

    // Zone
    void zone()
    {
        copyFields();
        if (nFields >= 12) {
            if (same(in[12], "DOE2")) out[12] = "DOE-2";
        }
    }

    // ZoneAirHeatBalanceAlgorithm
    void zoneAirHeatBalanceAlgorithm()
    {
        copyFields();
        if (nFields >= 1) {
            if (same(in[1], "3RDORDERBACKWARDDIFFERENCE")) out[1] = "ThirdOrderBackwardDifference";
        }
    }

    // ZoneHVAC:EquipmentList
    void zoneHVACEquipmentList()
    {
        out[1] = in[1];
        out[2] = "SequentialLoad";
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    void fixFuelType(Text &fuel)
    {
        static const char *const names[][2] = {
            {"Electric", "Electricity"},   {"Elec", "Electricity"},         {"Gas", "NaturalGas"},          {"Natural Gas", "NaturalGas"},
            {"Propane", "PropaneGas"},     {"LPG", "PropaneGas"},           {"Propane Gas", "PropaneGas"},  {"Fuel Oil #1", "FuelOil#1"},
            {"Fuel Oil", "FuelOil#1"},     {"Distillate Oil", "FuelOil#1"}, {"DistillateOil", "FuelOil#1"}, {"Fuel Oil #2", "FuelOil#2"},
            {"Residual Oil", "FuelOil#2"}, {"ResidualOil", "FuelOil#2"},
        };
        for (auto const &n : names) {
            if (!same(fuel, n[0])) continue;
            fuel = std::string(n[1]);
            changed = true;
            return;
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_8_0_to_V8_9_0() { return std::make_unique<V8_8_0_to_V8_9_0>(); }
