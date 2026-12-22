// EnergyPlus 1.2.2 to 1.2.3
#include "../core/Transition.h"

namespace {

class V1_2_2_to_V1_2_3 final : public Transition
{
    using This = V1_2_2_to_V1_2_3;

public:
    V1_2_2_to_V1_2_3() : Transition("1.2.2", "1.2.3")
    {
        on("BASEBOARD HEAT", &This::baseboardHeat);
        on("BRANCH", &This::branch);
        on("BUILDING", &This::building);
        on("CROSS MIXING", &This::crossMixing);
        on("ELECTRIC EQUIPMENT", &This::electricEquipment);
        on("GAS EQUIPMENT", &This::gasEquipment);
        on("HEATPUMP:WATERTOWATER COOLING", &This::heatpumpWatertowaterCooling);
        on("HEATPUMP:WATERTOWATER HEATING", &This::heatpumpWatertowaterHeating);
        on("HOT WATER EQUIPMENT", &This::hotWaterEquipment);
        on("INFILTRATION", &This::infiltration);
        on("LIGHTS", &This::lights);
        on("MIXING", &This::mixing);
        on("OTHER EQUIPMENT", &This::otherEquipment);
        on("PEOPLE", &This::people);
        on("PLANT EQUIPMENT LIST", &This::plantEquipmentList);
        on("STEAM EQUIPMENT", &This::steamEquipment);
        on("VENTILATION", &This::ventilation);
        on("WATER HEATER:SIMPLE", &This::waterHeaterSimple);
        on("WindowShadingControl", &This::windowShadingControl);
    }

private:
    // BASEBOARD HEAT
    void baseboardHeat()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "BBHt");
        out[1] = newNameField;
    }

    // BRANCH
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "HEATPUMP:WATERTOWATER COOLING")) {
                out[arg] = "HeatPump:WatertoWater:ParameterEstimation:Cooling";
                changed = true;
            } else if (same(out[arg], "HEATPUMP:WATERTOWATER HEATING")) {
                out[arg] = "HeatPump:WatertoWater:ParameterEstimation:Heating";
                changed = true;
            } else if (same(out[arg], "WATER HEATER:SIMPLE")) {
                out[arg] = "Water Heater:Mixed";
                changed = true;
            }
        }
    }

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

    // CROSS MIXING
    void crossMixing()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "XMixng");
        out[1] = newNameField;
    }

    // ELECTRIC EQUIPMENT
    void electricEquipment()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "ElecEq");
        out[1] = newNameField;
    }

    // GAS EQUIPMENT
    void gasEquipment()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "GasEq");
        out[1] = newNameField;
    }

    // HEATPUMP:WATERTOWATER COOLING
    void heatpumpWatertowaterCooling()
    {
        copyFields();
        write("HeatPump:WatertoWater:ParameterEstimation:Cooling", nFields, out);
        written();
    }

    // HEATPUMP:WATERTOWATER HEATING
    void heatpumpWatertowaterHeating()
    {
        copyFields();
        write("HeatPump:WatertoWater:ParameterEstimation:Heating", nFields, out);
        written();
    }

    // HOT WATER EQUIPMENT
    void hotWaterEquipment()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "HWEq");
        out[1] = newNameField;
    }

    // INFILTRATION
    void infiltration()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "Infil");
        out[1] = newNameField;
    }

    // LIGHTS
    void lights()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "Lights");
        out[1] = newNameField;
    }

    // MIXING
    void mixing()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "Mixng");
        out[1] = newNameField;
    }

    // OTHER EQUIPMENT
    void otherEquipment()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "OthEq");
        out[1] = newNameField;
    }

    // PEOPLE
    void people()
    {
        out(2, 6) = in(1, 5);
        out(7, nFields + 1) = in(7, nFields);
        if (in[6].empty()) {
            Text newNameField = newName(in[1], "People");
            out[1] = newNameField;
        } else {
            out[1] = in[6];
        }
        if (nFields < 6) nFields = 6;
    }

    // PLANT EQUIPMENT LIST
    void plantEquipmentList()
    {
        copyUnchanged();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same(out[arg], "HEATPUMP:WATERTOWATER COOLING")) {
                out[arg] = "HeatPump:WatertoWater:ParameterEstimation:Cooling";
                changed = true;
            } else if (same(out[arg], "HEATPUMP:WATERTOWATER HEATING")) {
                out[arg] = "HeatPump:WatertoWater:ParameterEstimation:Heating";
                changed = true;
            } else if (same(out[arg], "WATER HEATER:SIMPLE")) {
                out[arg] = "Water Heater:Mixed";
                changed = true;
            }
        }
    }

    // STEAM EQUIPMENT
    void steamEquipment()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "StmEq");
        out[1] = newNameField;
    }

    // VENTILATION
    void ventilation()
    {
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
        Text newNameField = newName(in[1], "Ventl");
        out[1] = newNameField;
    }

    // WATER HEATER:SIMPLE
    void waterHeaterSimple()
    {
        out[1] = in[1];
        out[11] = in[2];
        out[7] = in[3];
        out[2] = in[4];
        out[12] = in[5];
        out[23] = in[6];
        out[25] = in[6];
        Text newNameField = newName(in[7], "WHM:Sch", true);
        out[29] = newNameField;
        // create schedule name from in[7], use it in out[29]
        out[27] = in[8];
        out[28] = in[9];
        out[3] = in[10];
        out[21] = in[11];
        out[30] = in[12];
        out[31] = in[13];
        out[32] = in[14];
        out[33] = in[15];
        out[34] = in[16];
        out[35] = in[17];
        // New fields (no similar in old)
        out[4] = "";
        out[5] = "100";
        out[6] = "Modulate";
        out[8] = "0";
        out(9, 10) = "";
        out(13, 14) = "";
        out[15] = out[11];
        out[16] = "1.0";
        out(17, 19) = "";
        out[20] = "Schedule";
        out[22] = "";
        out[24] = "";
        out[26] = "";
        nFields = 35;
        // Need to write this out plus one more object....
        write("WATER HEATER:MIXED", nFields, out);
        // Add Compact Schedule
        out[1] = newNameField;
        out[2] = "";
        out[3] = "Through: 12/31";
        out[4] = "For: AllDays";
        out[5] = "Until: 24:00";
        out[6] = in[7];
        nFields = 6;
        write("SCHEDULE:COMPACT", nFields, out);
        written();
    }

    // WindowShadingControl
    void windowShadingControl()
    {
        copyFields();
        if (same("InteriorNonInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorNonInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("InteriorInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("Schedule", in[4])) out[4] = "OnIfScheduleAllows";
        if (same("SolarOnWindow", in[4])) out[4] = "OnIfHighSolarOnWindow";
        if (same("HorizontalSolar", in[4])) out[4] = "OnIfHighHorizontalSolar";
        if (same("OutsideAirTemp", in[4])) out[4] = "OnIfHighOutsideAirTemp";
        if (same("ZoneAirTemp", in[4])) out[4] = "OnIfHighZoneAirTemp";
        if (same("ZoneCooling", in[4])) out[4] = "OnIfHighZoneCooling";
        if (same("Glare", in[4])) out[4] = "OnIfHighGlare";
        if (same("DaylightIlluminance", in[4])) out[4] = "MeetDaylightIlluminanceSetpoint";
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_2_2_to_V1_2_3() { return std::make_unique<V1_2_2_to_V1_2_3>(); }
