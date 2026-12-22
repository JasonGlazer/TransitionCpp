// EnergyPlus 4.0.0 to 5.0.0
#include "../core/Transition.h"

namespace {

class V4_0_0_to_V5_0_0 final : public Transition
{
    using This = V4_0_0_to_V5_0_0;

public:
    V4_0_0_to_V5_0_0() : Transition("4.0.0", "5.0.0")
    {
        on("AirTerminal:SingleDuct:VAV:NoReheat", &This::airTerminalSingleDuctVavNoReheat);
        on("AirTerminal:SingleDuct:VAV:Reheat", &This::airTerminalSingleDuctVavReheat);
        on("Coil:Cooling:DX:SingleSpeed", &This::coilCoolingDxSingleSpeed);
        on("Coil:Cooling:Water:DetailedGeometry", &This::coilCoolingWaterDetailedGeometry);
        on("Coil:Cooling:WaterToAirHeatPump:ParameterEstimation", &This::coilCoolingWaterToAirHeatPumpParameterEstimation);
        on("Coil:Heating:WaterToAirHeatPump:ParameterEstimation", &This::coilHeatingWaterToAirHeatPumpParameterEstimation);
        on("CoolingTower:SingleSpeed", &This::coolingTowerSingleSpeed);
        on("CoolingTower:TwoSpeed", &This::coolingTowerTwoSpeed);
        on("GroundHeatExchanger:Vertical", &This::groundHeatExchangerVertical);
        on("Refrigeration:Case", &This::refrigerationCase);
        on("Refrigeration:SecondarySystem", &This::refrigerationSecondarySystem);
        on("SizingPeriod:DesignDay", &This::sizingPeriodDesignDay);
        on("UtilityCost:Variable", &This::utilityCostVariable);
        on("WindowProperty:ShadingControl", &This::windowPropertyShadingControl);
        on("ZoneHVAC:LowTemperatureRadiant:VariableFlow", &This::zoneHVACLowTemperatureRadiantVariableFlow);

        rename("ZoneVentilation", "ZoneVentilation:DesignFlowRate");
    }

private:
    // AirTerminal:SingleDuct:VAV:NoReheat
    void airTerminalSingleDuctVavNoReheat()
    {
        out(1, 5) = in(1, 5);
        out[6] = "Constant";
        out[7] = in[6];
        nFields = 7;
    }

    // AirTerminal:SingleDuct:VAV:Reheat
    void airTerminalSingleDuctVavReheat()
    {
        if (nFields > 7) {
            out(1, 7) = in(1, 7);
            out[8] = "";
            int inNum = 8;
            if (nFields >= 8) {
                out[9] = in[8];
                inNum = 9;
            }
            if (nFields > 9) {
                out(10, nFields) = in(10, nFields);
                inNum = nFields;
            }
            nFields = inNum;
        } else {
            copyFields();
        }
    }

    // Coil:Cooling:DX:SingleSpeed
    void coilCoolingDxSingleSpeed()
    {
        out(1, 6) = in(1, 6);
        out[7] = "";
        out(8, nFields + 1) = in(7, nFields);
        ++nFields;
    }

    // Coil:Cooling:Water:DetailedGeometry
    void coilCoolingWaterDetailedGeometry()
    {
        out(1, 12) = in(1, 12);
        bool error = false;
        double fielda = number(in[13], error);
        if (error) {
            severe("Invalid Number, Coil:Cooling:Water:DetailedGeometry field 13, [" + in[13] + "], Name=" + out[1]);
            writeLine("  ! Invalid Number, field 13 {" + oldObject.name(13) + "} value=" + in[13]);
        } else {
            if (fielda < 1.0e0) {
                fielda = fielda * 1000.0e0;
                out[13] = roundDigits(fielda, 4);
            } else {
                out[13] = in[13];
            }
        }
        error = false;
        fielda = number(in[14], error);
        if (error) {
            severe("Invalid Number, Coil:Cooling:Water:DetailedGeometry field 14, [" + in[14] + "], Name=" + out[1]);
            writeLine("  ! Invalid Number, field 14 {" + oldObject.name(14) + "} value=" + in[14]);
        } else {
            if (fielda < 1.0e0) {
                fielda = fielda * 1000.0e0;
                out[14] = roundDigits(fielda, 4);
            } else {
                out[14] = in[14];
            }
        }
        out(15, nFields) = in(15, nFields);
    }

    // Coil:Cooling:WaterToAirHeatPump:ParameterEstimation
    void coilCoolingWaterToAirHeatPumpParameterEstimation()
    {
        out(1, 19) = in(1, 19);
        bool wtoAHPRecip = false;
        bool wtoAHPRotary = false;
        bool wtoAHPScroll = false;
        if (same(in[2], "Reciprocating")) {
            wtoAHPRecip = true;
        } else if (same(in[2], "Rotary")) {
            wtoAHPRotary = true;
        } else if (same(in[2], "Scroll")) {
            wtoAHPScroll = true;
        } else {
            writeLine("Output:PreprocessorMessage," + title() + ",warning,Coil:Cooling:WaterToAirHeatPump:ParameterEstimation=" + in[1] +
                      ", does not appear to have a valid Compressor Type;");
        }
        if (wtoAHPRecip) {
            out[20] = in[20];
            out[21] = in[21];
            out[22] = in[22];
            out[23] = "";
            out[24] = "";
            out[25] = "";
        } else if (wtoAHPRotary) {
            out[20] = in[20];
            out[21] = in[21];
            out[22] = "";
            out[23] = "";
            out[24] = "";
            out[25] = "";
        } else if (wtoAHPScroll) {
            out[20] = "";
            out[21] = "";
            out[22] = "";
            out[23] = in[20];
            out[24] = in[21];
            out[25] = in[22];
        } else {
            out[20] = "";
            out[21] = "";
            out[22] = "";
            out[23] = "";
            out[24] = "";
            out[25] = "";
        }
        if (same(in[3], "Water")) {
            out[26] = in[23];
            out[27] = "";
            out[28] = "";
        } else {
            out[26] = "";
            out[27] = in[23];
            out[28] = in[24];
        }
        nFields = 28;
    }

    // Coil:Heating:WaterToAirHeatPump:ParameterEstimation
    void coilHeatingWaterToAirHeatPumpParameterEstimation()
    {
        out(1, 16) = in(1, 16);
        bool wtoAHPRecip = false;
        bool wtoAHPRotary = false;
        bool wtoAHPScroll = false;
        if (same(in[2], "Reciprocating")) {
            wtoAHPRecip = true;
        } else if (same(in[2], "Rotary")) {
            wtoAHPRotary = true;
        } else if (same(in[2], "Scroll")) {
            wtoAHPScroll = true;
        } else {
            writeLine("Output:PreprocessorMessage," + title() + ",warning,Coil:Heating:WaterToAirHeatPump:ParameterEstimation=" + in[1] +
                      ", does not appear to have a valid Compressor Type;");
        }
        if (wtoAHPRecip) {
            out[17] = in[17];
            out[18] = in[18];
            out[19] = in[19];
            out[20] = "";
            out[21] = "";
            out[22] = "";
        } else if (wtoAHPRotary) {
            out[17] = in[17];
            out[18] = in[18];
            out[19] = "";
            out[20] = "";
            out[21] = "";
            out[22] = "";
        } else if (wtoAHPScroll) {
            out[17] = "";
            out[18] = "";
            out[19] = "";
            out[20] = in[17];
            out[21] = in[18];
            out[22] = in[19];
        } else {
            out[17] = "";
            out[18] = "";
            out[19] = "";
            out[20] = "";
            out[21] = "";
            out[22] = "";
        }
        if (same(in[3], "Water")) {
            out[23] = in[20];
            out[24] = "";
            out[25] = "";
        } else {
            out[23] = "";
            out[24] = in[20];
            out[25] = in[21];
        }
        nFields = 25;
    }

    // CoolingTower:SingleSpeed
    void coolingTowerSingleSpeed()
    {
        changed = false;
        changed = true;
        copyFields();
        if (nFields > 12) {
            out(1, 12) = in(1, 12);
            out(13, 15) = "";
            out(16, nFields + 3) = in(13, nFields);
            nFields += 3;
        } else {
            changed = false;
        }
    }

    // CoolingTower:TwoSpeed
    void coolingTowerTwoSpeed()
    {
        changed = false;
        changed = true;
        copyFields();
        if (nFields > 16) {
            out(1, 16) = in(1, 16);
            out(17, 19) = "";
            out(20, nFields + 3) = in(17, nFields);
            nFields += 3;
        } else {
            changed = false;
        }
    }

    // GroundHeatExchanger:Vertical
    void groundHeatExchangerVertical()
    {
        out(1, 21) = in(1, 21);
        out[22] = "";
        out(23, nFields + 1) = in(22, nFields);
    }

    // Refrigeration:Case
    void refrigerationCase()
    {
        out(1, 15) = in(1, 15);
        out[16] = "";
        out(17, 36) = in(16, 35);
        ++nFields;
    }

    // Refrigeration:SecondarySystem
    void refrigerationSecondarySystem()
    {
        // min fields is 6 in V4
        if (nFields < 18) in(nFields + 1, 18) = "";
        out(1, 13) = in(1, 13);
        out[14] = "";
        out[15] = "";
        out[16] = "";
        if (same(in[14], "Yes")) {
            out[17] = "1.0";
        } else {
            out[17] = "";
        }
        out(18, 19) = in(15, 16);
        out(20, 21) = "";
        out(22, 23) = in(17, 18);
        if (nFields >= 14) nFields = 23;
    }

    // SizingPeriod:DesignDay
    void sizingPeriodDesignDay()
    {
        changed = false;
        changed = true;
        copyFields();
        // default multipliers was missed in original V3.0 transition
        if (nFields < 17) {
            changed = false;
        } else {
            if (same(in[17], "Default Multipliers")) out[17] = "DefaultMultipliers";
        }
    }

    // UtilityCost:Variable
    void utilityCostVariable()
    {
        out(1, 2) = in(1, 2);
        out[3] = "Dimensionless";
        out(4, nFields + 1) = in(3, nFields);
    }

    // WindowProperty:ShadingControl
    void windowPropertyShadingControl()
    {
        copyFields();
        if (same("InteriorNonInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorNonInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("InteriorInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("Schedule", in[4])) out[4] = "OnIfScheduleAllows";
        if (same("SolarOnWindow", in[4])) out[4] = "OnIfHighSolarOnWindow";
        if (same("HorizontalSolar", in[4])) out[4] = "OnIfHighHorizontalSolar";
        if (same("OutsideAirTemp", in[4])) out[4] = "OnIfHighOutdoorAirTemperature";
        if (same("ZoneAirTemp", in[4])) out[4] = "OnIfHighZoneAirTemperature";
        if (same("ZoneCooling", in[4])) out[4] = "OnIfHighZoneCooling";
        if (same("Glare", in[4])) out[4] = "OnIfHighGlare";
        if (same("DaylightIlluminance", in[4])) out[4] = "MeetDaylightIlluminanceSetpoint";
    }

    // ZoneHVAC:LowTemperatureRadiant:VariableFlow
    void zoneHVACLowTemperatureRadiantVariableFlow()
    {
        copyFields();
        if (nFields > 9) {
            if (out[9].empty() && out[10].empty()) {
                out[11] = "";
            } else if (!in[11].empty()) {
                double fielda = number(in[11]);
                if (fielda < 0.5e0) out[11] = ".5";
            }
        }
        if (nFields > 14) {
            if (out[14].empty() && out[15].empty()) {
                out[16] = "";
            } else if (!in[16].empty()) {
                double fielda = number(in[16]);
                if (fielda < 0.5e0) out[16] = ".5";
            }
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV4_0_0_to_V5_0_0() { return std::make_unique<V4_0_0_to_V5_0_0>(); }
