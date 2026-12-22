// EnergyPlus 7.2.0 to 8.0.0
#include "../core/Transition.h"

namespace {

class V7_2_0_to_V8_0_0 final : public Transition
{
    using This = V7_2_0_to_V8_0_0;

public:
    V7_2_0_to_V8_0_0() : Transition("7.2.0", "8.0.0")
    {
        custom("coilHeatingDxMultiSpeed", &This::coilHeatingDxMultiSpeed);
        custom("energyManagementSystemMeteredOutputVariable", &This::energyManagementSystemMeteredOutputVariable);
        custom("energyManagementSystemOutputVariable", &This::energyManagementSystemOutputVariable);
        custom("heatExchangerHydronic", &This::heatExchangerHydronic);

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
};

} // namespace

std::unique_ptr<Transition> makeV7_2_0_to_V8_0_0() { return std::make_unique<V7_2_0_to_V8_0_0>(); }
