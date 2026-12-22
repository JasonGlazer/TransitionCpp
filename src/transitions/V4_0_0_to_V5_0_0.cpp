// EnergyPlus 4.0.0 to 5.0.0
#include "../core/Transition.h"

namespace {

class V4_0_0_to_V5_0_0 final : public Transition
{
    using This = V4_0_0_to_V5_0_0;

public:
    V4_0_0_to_V5_0_0() : Transition("4.0.0", "5.0.0")
    {
        custom("coilCoolingWaterDetailedGeometry", &This::coilCoolingWaterDetailedGeometry);
        custom("coilCoolingWaterToAirHeatPumpParameterEstimation", &This::coilCoolingWaterToAirHeatPumpParameterEstimation);
        custom("coilHeatingWaterToAirHeatPumpParameterEstimation", &This::coilHeatingWaterToAirHeatPumpParameterEstimation);
        custom("refrigerationSecondarySystem", &This::refrigerationSecondarySystem);
        custom("zoneHVACLowTemperatureRadiantVariableFlow", &This::zoneHVACLowTemperatureRadiantVariableFlow);

    }

private:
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
