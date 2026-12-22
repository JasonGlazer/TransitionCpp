// EnergyPlus 2.0.0 to 2.1.0
#include "../core/Transition.h"

namespace {

class V2_0_0_to_V2_1_0 final : public Transition
{
    using This = V2_0_0_to_V2_1_0;

public:
    V2_0_0_to_V2_1_0() : Transition("2.0.0", "2.1.0")
    {
        on("BRANCH", &This::branch);
        on("COMPACT HVAC:ZONE:FAN COIL", &This::compactHvacZoneFanCoil);
        on("COMPACT HVAC:ZONE:UNITARY", &This::compactHvacZoneUnitary);
        on("COMPACT HVAC:ZONE:VAV", &This::compactHvacZoneVav);
        on("COMPACT HVAC:ZONE:VAV:FAN POWERED", &This::compactHvacZoneVavFanPowered);
        on("COMPRESSOR RACK:REFRIGERATED CASE", &This::compressorRackRefrigeratedCase);
        on("DOMESTIC HOT WATER", &This::domesticHotWater);
        on("HEAT EXCHANGER:DESICCANT:BALANCEDFLOW", &This::heatExchangerDesiccantBalancedflow);
        on("HEAT EXCHANGER:DESICCANT:BALANCEDFLOW:PERFORMANCE DATA TYPE 1", &This::heatExchangerDesiccantBalancedflowPerformanceDataType1);
        on("SYSTEM SIZING", &This::systemSizing);
        on("WATER HEATER:MIXED", &This::waterHeaterMixed);
        on("WATER HEATER:STRATIFIED", &This::waterHeaterStratified);
        on("WindowShadingControl", &This::windowShadingControl);
    }

private:
    // BRANCH
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "DOMESTIC HOT WATER")) {
                out[arg] = "Water Use Connections";
                changed = true;
            }
        }
    }

    // COMPACT HVAC:ZONE:FAN COIL
    void compactHvacZoneFanCoil()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out[5] = in[4];
        if (same(in[4], "FLOW/PERSON")) {
            out[6] = in[5];
        } else {
            out[6] = "0.0";
        }
        if (same(in[4], "FLOW/AREA")) {
            out[7] = in[5];
        } else {
            out[7] = "0.0";
        }
        if (same(in[4], "FLOW/ZONE")) {
            out[8] = in[5];
        } else {
            out[8] = "0.0";
        }
        out(9, 19) = in(6, 16);
        nFields = 19;
    }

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

    // COMPRESSOR RACK:REFRIGERATED CASE
    void compressorRackRefrigeratedCase()
    {
        out(1, 7) = in(1, 7);
        out(8, 15) = "";
        out(16, nFields + 8) = in(8, nFields);
        nFields += 8;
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

    // HEAT EXCHANGER:DESICCANT:BALANCEDFLOW
    void heatExchangerDesiccantBalancedflow()
    {
        copyUnchanged();
        if (same(out[7], "HEAT EXCHANGER:DESICCANT:BALANCED:PERFORMANCE DATA TYPE 1")) {
            changed = true;
            out[7] = "HEAT EXCHANGER:DESICCANT:BALANCEDFLOW:PERFORMANCE DATA TYPE 1";
        } else {
            changed = false;
        }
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

    // SYSTEM SIZING
    void systemSizing()
    {
        out(1, 5) = in(1, 5);
        out[6] = ".008";
        out[7] = "11.0";
        out[8] = ".008";
        out(9, nFields + 3) = in(6, nFields);
        nFields += 3;
    }

    // WATER HEATER:MIXED
    void waterHeaterMixed()
    {
        copyUnchanged();
        if (nFields >= 31) {
            out(1, 39) = "";
            copyFields();
            out[37] = "";
            out[38] = "";
            out[39] = "";
            nFields = 39;
            changed = true;
        }
    }

    // WATER HEATER:STRATIFIED
    void waterHeaterStratified()
    {
        copyUnchanged();
        if (nFields >= 37) {
            out(1, 57) = "";
            out(1, 48) = in(1, 48);
            out[49] = "";
            out[50] = "";
            out[51] = "";
            out(52, nFields + 3) = in(49, nFields);
            nFields += 3;
            changed = true;
        }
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

std::unique_ptr<Transition> makeV2_0_0_to_V2_1_0() { return std::make_unique<V2_0_0_to_V2_1_0>(); }
