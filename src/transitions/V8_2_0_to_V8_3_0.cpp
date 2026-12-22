// EnergyPlus 8.2.0 to 8.3.0
#include "../core/Transition.h"

namespace {

class V8_2_0_to_V8_3_0 final : public Transition
{
    using This = V8_2_0_to_V8_3_0;

public:
    V8_2_0_to_V8_3_0() : Transition("8.2.0", "8.3.0")
    {
        on("Chiller:Electric:ReformulatedEIR", &This::chillerElectricReformulatedEIR);
        on("EvaporativeCooler:Direct:ResearchSpecial", &This::evaporativeCoolerDirectResearchSpecial);
        on("EvaporativeCooler:Indirect:ResearchSpecial", &This::evaporativeCoolerIndirectResearchSpecial);
        on("GroundHeatExchanger:Vertical", &This::groundHeatExchangerVertical);

        rename("Site:GroundDomain", "Site:GroundDomain:Slab");
    }

private:
    // Chiller:Electric:ReformulatedEIR
    void chillerElectricReformulatedEIR()
    {
        // fields 1-9 aren't affected
        out(1, 9) = in(1, 9);
        // add the new curve type field
        out[10] = "LeavingCondenserWaterTemperature";
        // then we just push the rest of the fields down 1
        out(11, nFields + 1) = in(10, nFields);
        ++nFields;
    }

    // EvaporativeCooler:Direct:ResearchSpecial
    void evaporativeCoolerDirectResearchSpecial()
    {
        // data center hvac changes
        // keep the same first few fields
        out(1, 3) = in(1, 3);
        // Add a blank
        out[4] = "";
        // shift down one field
        out[5] = in[4];
        // add two blanks
        out(6, 7) = "";
        // shift the rest
        out(8, 13) = in(5, 10);
        // there are some additional new fields, but they are optional and intentionally blank
        nFields += 3;
    }

    // EvaporativeCooler:Indirect:ResearchSpecial
    void evaporativeCoolerIndirectResearchSpecial()
    {
        // data center hvac changes
        // no change from F1-F3
        out(1, 3) = in(1, 3);
        // remove old F4
        // new F4, 5, 6 are blank
        out(4, 6) = "";
        // new F7 is old F5
        out[7] = in[5];
        // new F8, F9 are blank
        out(8, 9) = "";
        // new F10 is old F6
        out[10] = in[6];
        // new F11 is 1.0
        out[11] = "1.0";
        // Now we need to read the values of fields 7 and 8 for calculation, so need to cast to real
        // Numerics should be enforced by the input processor, so I'm not going to validate much here
        float indirectOldFieldFive = number(in[7]);
        float indirectOldFieldSix = number(in[8]);
        // new F12 is just an autosize field
        out[12] = "Autosize";
        // Calculate a new 13 from old 7 and 8
        // Again relying on the input processor to protect from NaN
        float indirectNewFieldThirteen = indirectOldFieldSix / indirectOldFieldFive;
        Text indirectNewFieldString = fixed(indirectNewFieldThirteen, 10, 5);
        out[13] = ltrim(indirectNewFieldString);
        // new F14 is just blank
        out[14] = "";
        // new F15,16 are shifted
        out(15, 16) = in(9, 10);
        // new F17 is just autosize
        out[17] = "Autosize";
        // new F17,19 are shifted, old F11 is removed entirely
        out(18, 19) = in(12, 13);
        // new F20 is a new outlet node...hopefully not needed
        out[20] = "";
        // new fields F21-25 are shifted
        out(21, 25) = in(14, 18);
        // there are some additional new fields, but they are optional and intentionally blank
        nFields += 7;
    }

    // GroundHeatExchanger:Vertical
    void groundHeatExchangerVertical()
    {
        // Remove Max flow rate field
        out(1, 3) = in(1, 3);
        out[4] = in[11];
        out(5, 10) = in(5, 10);
        out(11, nFields - 1) = in(12, nFields);
        --nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_2_0_to_V8_3_0() { return std::make_unique<V8_2_0_to_V8_3_0>(); }
