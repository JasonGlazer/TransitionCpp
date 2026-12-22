// EnergyPlus 1.2.2 to 1.2.3
#include "../core/Transition.h"

namespace {

class V1_2_2_to_V1_2_3 final : public Transition
{
    using This = V1_2_2_to_V1_2_3;

public:
    V1_2_2_to_V1_2_3() : Transition("1.2.2", "1.2.3")
    {
        custom("building", &This::building);
        custom("heatpumpWatertowaterCooling", &This::heatpumpWatertowaterCooling);
        custom("heatpumpWatertowaterHeating", &This::heatpumpWatertowaterHeating);
        custom("waterHeaterSimple", &This::waterHeaterSimple);
    }

private:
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
};

} // namespace

std::unique_ptr<Transition> makeV1_2_2_to_V1_2_3() { return std::make_unique<V1_2_2_to_V1_2_3>(); }
