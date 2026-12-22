// EnergyPlus 2.0.0 to 2.1.0
#include "../core/Transition.h"

namespace {

class V2_0_0_to_V2_1_0 final : public Transition
{
    using This = V2_0_0_to_V2_1_0;

public:
    V2_0_0_to_V2_1_0() : Transition("2.0.0", "2.1.0")
    {
        custom("compactHvacZoneUnitary", &This::compactHvacZoneUnitary);
        custom("compactHvacZoneVav", &This::compactHvacZoneVav);
        custom("compactHvacZoneVavFanPowered", &This::compactHvacZoneVavFanPowered);
        custom("domesticHotWater", &This::domesticHotWater);
        custom("heatExchangerDesiccantBalancedflowPerformanceDataType1", &This::heatExchangerDesiccantBalancedflowPerformanceDataType1);
    }

private:
    // COMPACT HVAC:ZONE:UNITARY
    void compactHvacZoneUnitary()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        out[6] = in[5];
        if (same(in[5], "FLOW/PERSON")) {
            out[7] = in[6];
        } else {
            out[7] = "0.0";
        }
        if (same(in[5], "FLOW/AREA")) {
            out[8] = in[6];
        } else {
            out[8] = "0.0";
        }
        if (same(in[5], "FLOW/ZONE")) {
            out[9] = in[6];
        } else {
            out[9] = "0.0";
        }
        out(10, 11) = in(7, 8);
        addDefaults(12, 14);
        nFields = 14;
    }

    // COMPACT HVAC:ZONE:VAV
    void compactHvacZoneVav()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        out[6] = in[5];
        out[7] = in[6];
        if (same(in[6], "FLOW/PERSON")) {
            out[8] = in[7];
        } else {
            out[8] = "0.0";
        }
        if (same(in[6], "FLOW/AREA")) {
            out[9] = in[7];
        } else {
            out[9] = "0.0";
        }
        if (same(in[6], "FLOW/ZONE")) {
            out[10] = in[7];
        } else {
            out[10] = "0.0";
        }
        out(11, 15) = in(8, 12);
        addDefaults(16, 18);
        nFields = 18;
    }

    // COMPACT HVAC:ZONE:VAV:FAN POWERED
    void compactHvacZoneVavFanPowered()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        out(6, 10) = in(5, 9);
        if (same(in[9], "FLOW/PERSON")) {
            out[11] = in[10];
        } else {
            out[11] = "0.0";
        }
        if (same(in[9], "FLOW/AREA")) {
            out[12] = in[10];
        } else {
            out[12] = "0.0";
        }
        if (same(in[9], "FLOW/ZONE")) {
            out[13] = in[10];
        } else {
            out[13] = "0.0";
        }
        out(14, 20) = in(11, 17);
        addDefaults(21, 23);
        nFields = 23;
    }

    // DOMESTIC HOT WATER
    void domesticHotWater()
    {
        changed = false;
        // Transition to new object name=> Water Use Equipment
        // Put Water connections object first..
        if (!in[2].empty() || !in[3].empty()) {
            out[1] = in[1];
            out(2, 3) = in(2, 3);
            out(4, 6) = "";
            out[7] = in[6];
            out(8, 10) = "";
            out[11] = in[1];
            nFields = 11;
            write("WATER USE CONNECTIONS", nFields, out);
        }
        out[1] = in[1];
        out[2] = in[7];
        out[3] = in[4];
        out[4] = in[5];
        out(5, 6) = "";
        out[7] = in[6];
        nFields = 7;
        write("WATER USE EQUIPMENT", nFields, out);
        written();
    }

    // HEAT EXCHANGER:DESICCANT:BALANCEDFLOW:PERFORMANCE DATA TYPE 1
    void heatExchangerDesiccantBalancedflowPerformanceDataType1()
    {
        copyFields();
        for (int arg = 25; arg <= 28; ++arg) {
            bool error = false;
            float saveNumber = number(out[arg], error);
            if (error) {
                severe("Invalid Number, HEAT EXCHANGER:DESICCANT:BALANCEDFLOW:PERFORMANCE DATA TYPE 1 field" + trimDigits(arg) + ", Name=" + out[1]);
                writeLine("  ! Invalid Number, field " + trimDigits(arg) + " {" + newObject.name(arg) + "} contents=" + out[arg]);
            } else {
                saveNumber = saveNumber * 100.0f;
                out[arg] = roundDigits(saveNumber, 1);
            }
        }
        for (int arg = 49; arg <= 52; ++arg) {
            bool error = false;
            float saveNumber = number(out[arg], error);
            if (error) {
                severe("Invalid Number, HEAT EXCHANGER:DESICCANT:BALANCEDFLOW:PERFORMANCE DATA TYPE 1 field" + trimDigits(arg) + ", Name=" + out[1]);
                writeLine("  ! Invalid Number, field " + trimDigits(arg) + " {" + newObject.name(arg) + "} contents=" + out[arg]);
            } else {
                saveNumber = saveNumber * 100.0f;
                out[arg] = roundDigits(saveNumber, 1);
            }
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV2_0_0_to_V2_1_0() { return std::make_unique<V2_0_0_to_V2_1_0>(); }
