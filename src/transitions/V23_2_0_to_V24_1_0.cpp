// EnergyPlus 23.2.0 to 24.1.0
#include "../core/Transition.h"

namespace {

class V23_2_0_to_V24_1_0 final : public Transition
{
    using This = V23_2_0_to_V24_1_0;

public:
    V23_2_0_to_V24_1_0() : Transition("23.2.0", "24.1.0")
    {
        on("AirLoopHVAC:UnitarySystem", &This::airLoopHVACUnitarySystem);
        on("ComfortViewFactorAngles", &This::comfortViewFactorAngles);
        on("HeatExchanger:AirToAir:SensibleAndLatent", &This::heatExchangerAirToAirSensibleAndLatent);
        on("People", &This::people);
        on("ZoneHVAC:PackagedTerminalAirConditioner", &This::zoneHVACPackagedTerminalAirConditioner);
        on("ZoneHVAC:PackagedTerminalHeatPump", &This::zoneHVACPackagedTerminalHeatPump);
        on("ZoneHVAC:WaterToAirHeatPump", &This::zoneHVACWaterToAirHeatPump);
    }

private:
    bool tableAdded = false;
    bool tableIndependentVarAdded = false;

    // AirLoopHVAC:UnitarySystem
    void airLoopHVACUnitarySystem()
    {
        copyFields();
        // out[39] is added. If existing coil is VS DX cooling or heating coil then set YES, otherwise set NO
        if (nFields > 38) {
            if (same(in[12], "Coil:Heating:DX:VariableSpeed") || same(in[15], "Coil:Cooling:DX:VariableSpeed")) {
                out[39] = "Yes";
            } else {
                out[39] = "No";
            }
            out(40, nFields + 1) = in(39, nFields);
            ++nFields;
        }
    }

    // ComfortViewFactorAngles
    void comfortViewFactorAngles()
    {
        out[1] = in[1];
        // in[2] is deleted
        out(2, nFields - 1) = in(3, nFields);
        --nFields;
    }

    // HeatExchanger:AirToAir:SensibleAndLatent
    void heatExchangerAirToAirSensibleAndLatent()
    {
        // read in 8 reference value for the effectiveness at 75% and 100%
        // Sensible Effectiveness at 75% Heating Air Flow
        List<Text> hxEffectAt75Airflow;
        hxEffectAt75Airflow[1] = cut(fieldOrDefault(in[6], oldObject.defaultValue(6)), 20);
        // Latent Effectiveness at 75% Heating Air Flow
        hxEffectAt75Airflow[2] = cut(fieldOrDefault(in[7], oldObject.defaultValue(7)), 20);
        // Sensible Effectiveness at 75% Cooling Air Flow
        hxEffectAt75Airflow[3] = cut(fieldOrDefault(in[10], oldObject.defaultValue(10)), 20);
        // Latent Effectiveness at 75% Cooling Air Flow
        hxEffectAt75Airflow[4] = cut(fieldOrDefault(in[11], oldObject.defaultValue(11)), 20);
        // Sensible Effectiveness at 100% Heating Air Flow
        List<Text> hxEffectAt100Airflow;
        hxEffectAt100Airflow[1] = cut(fieldOrDefault(in[4], oldObject.defaultValue(4)), 20);
        // Latent Effectiveness at 100% Heating Air Flow
        hxEffectAt100Airflow[2] = cut(fieldOrDefault(in[5], oldObject.defaultValue(5)), 20);
        // Sensible Effectiveness at 100% Cooling Air Flow
        hxEffectAt100Airflow[3] = cut(fieldOrDefault(in[8], oldObject.defaultValue(8)), 20);
        // Latent Effectiveness at 100% Cooling Air Flow
        hxEffectAt100Airflow[4] = cut(fieldOrDefault(in[9], oldObject.defaultValue(9)), 20);
        // Remove the 4 fields for 75% airflow and adjust the index of the fields
        out(1, 5) = in(1, 5);
        out[6] = in[8];
        out[7] = in[9];
        out(8, 19) = in(12, 23);
        // Fill in table names
        List<Text> hxTableName;
        for (int i = 1; i <= 4; ++i) {
            float effect75 = number(hxEffectAt75Airflow[i]);
            float effect100 = number(hxEffectAt100Airflow[i]);
            if (effect75 != effect100) {
                Text tableID = std::to_string(i);
                hxTableName[i] = in[1] + "_" + tableID;
                out[19 + i] = hxTableName[i]; // table name
            } else {
                out[19 + i] = ""; // empty table name
            }
        }
        // removed 4 fields and added 4 fields, no change to nFields
        write("HeatExchanger:AirToAir:SensibleAndLatent", nFields, out, newObject);
        // create table object
        for (int i = 1; i <= 4; ++i) {
            float effect75 = number(hxEffectAt75Airflow[i]);
            float effect100 = number(hxEffectAt100Airflow[i]);
            if (effect75 != effect100) {
                // create new object Table:Lookup,
                become("Table:Lookup");
                out[1] = hxTableName[i];
                out[2] = "effectiveness_IndependentVariableList";
                out[3] = "DivisorOnly";            // Normalization Method
                out[4] = hxEffectAt100Airflow[i];  // Normalization Divisor
                out[5] = "0.0";                    // Minimum Output
                out[6] = "10.0";                   // Maximum Output
                out[7] = "Dimensionless";          // Output Unit Type
                out[8] = "";                       // External File Name
                out[9] = "";                       // External File Column Number
                out[10] = "";                      // External File Starting Row Number
                out[11] = hxEffectAt75Airflow[i];  // Output Value 1
                out[12] = hxEffectAt100Airflow[i]; // Output Value 2
                nFields = 12;
                tableAdded = true;
                write();
            }
        }
        // add independent variables used in the tables
        if (tableAdded && !tableIndependentVarAdded) {
            tableIndependentVarAdded = true;
            become("Table:IndependentVariableList");
            out[1] = "effectiveness_IndependentVariableList";
            out[2] = "HxAirFlowRatio";
            nFields = 2;
            write();
            become("Table:IndependentVariable");
            out[1] = "HxAirFlowRatio"; // Name
            out[2] = "Linear";         // Interpolation Method
            out[3] = "Linear";         // Extrapolation Method
            out[4] = "0.0";            // Minimum Value
            out[5] = "10.0";           // Maximum Value
            out[6] = "";               // Normalization Reference Value
            out[7] = "Dimensionless";  // Unit Type
            out[8] = "";               // External File Name
            out[9] = "";               // External File Column Number
            out[10] = "";              // External File Starting Row Number
            out[11] = "0.75";          // Value 1
            out[12] = "1.0";           // Value 2
            nFields = 12;
            write();
        }
        written();
    }

    // People
    void people()
    {
        copyFields();
        if (same(out[13], "ZoneAveraged")) out[13] = "EnclosureAveraged";
    }

    // ZoneHVAC:PackagedTerminalAirConditioner
    void zoneHVACPackagedTerminalAirConditioner()
    {
        out(1, 9) = in(1, 9);
        // out[10] is added. If existing coil is VS DX cooling or heating coil then set Yes, otherwise set No
        if (same(in[17], "Coil:Cooling:DX:VariableSpeed")) {
            out[10] = "Yes";
        } else {
            out[10] = "No";
        }
        out(11, nFields + 1) = in(10, nFields);
        ++nFields;
    }

    // ZoneHVAC:PackagedTerminalHeatPump
    void zoneHVACPackagedTerminalHeatPump()
    {
        out(1, 9) = in(1, 9);
        // out[10] is added. If existing coil is VS DX cooling or heating coil then set Yes, otherwise set No
        if (same(in[15], "Coil:Heating:DX:VariableSpeed") || same(in[18], "Coil:Cooling:DX:VariableSpeed")) {
            out[10] = "Yes";
        } else {
            out[10] = "No";
        }
        out(11, nFields + 1) = in(10, nFields);
        ++nFields;
    }

    // ZoneHVAC:WaterToAirHeatPump
    void zoneHVACWaterToAirHeatPump()
    {
        out(1, 9) = in(1, 9);
        // Coil:*:WaterToAirHeatPump:VariableSpeedEquationFit was not previously used to set no load air flow rate
        out[10] = "No";
        out(11, nFields + 1) = in(10, nFields);
        ++nFields;
        // TODO: not sure if need to keep all of this...
    }

    static Text fieldOrDefault(Text const &field, Text const &defaultValue) { return field.empty() ? defaultValue : field; }
};

} // namespace

std::unique_ptr<Transition> makeV23_2_0_to_V24_1_0() { return std::make_unique<V23_2_0_to_V24_1_0>(); }
