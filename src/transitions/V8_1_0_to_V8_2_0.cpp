// EnergyPlus 8.1.0 to 8.2.0
#include "../core/Transition.h"

namespace {

class V8_1_0_to_V8_2_0 final : public Transition
{
    using This = V8_1_0_to_V8_2_0;

public:
    V8_1_0_to_V8_2_0() : Transition("8.1.0", "8.2.0")
    {
        custom("zoneHVACBaseboardRadiantConvectiveElectric", &This::zoneHVACBaseboardRadiantConvectiveElectric);
        custom("zoneHVACBaseboardRadiantConvectiveSteam", &This::zoneHVACBaseboardRadiantConvectiveSteam);
        custom("zoneHVACBaseboardRadiantConvectiveWater", &This::zoneHVACBaseboardRadiantConvectiveWater);
        custom("zoneHVACHighTemperatureRadiant", &This::zoneHVACHighTemperatureRadiant);
    }

private:
    // ZoneHVAC:Baseboard:RadiantConvective:Electric
    void zoneHVACBaseboardRadiantConvectiveElectric()
    {
        // nothing for fields 1-6
        out(1, 2) = in(1, 2);
        // the new field 3 is a switch and the old 4 is moved into the new 4
        out[3] = "HeatingDesignCapacity";
        out[4] = in[3];
        out(5, 6) = "";
        out(7, 209) = in(4, 206);
        nFields += 3;
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Steam
    void zoneHVACBaseboardRadiantConvectiveSteam()
    {
        // nothing for fields 1-4
        out(1, 4) = in(1, 4);
        // the new field 5 is a switch and there wasn't an entry before, so leave 6 blank (autosize)
        out[5] = "HeatingDesignCapacity";
        out[6] = "Autosize";
        out(7, 8) = "";
        out(9, 213) = in(5, 209);
        nFields += 4;
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Water
    void zoneHVACBaseboardRadiantConvectiveWater()
    {
        // nothing for fields 1-6
        out(1, 6) = in(1, 6);
        // the new field 7 is a switch and the old 6 is moved into the new 8
        out[7] = "HeatingDesignCapacity";
        out[8] = in[7];
        out(9, 10) = "";
        out(11, 214) = in(8, 211);
        nFields += 3;
    }

    // ZoneHVAC:HighTemperatureRadiant
    void zoneHVACHighTemperatureRadiant()
    {
        // nothing for fields 1-3
        out(1, 3) = in(1, 3);
        // the new field 4 is a switch and the old 4 is moved into the new 5
        out[4] = "HeatingDesignCapacity";
        out[5] = in[4];
        out(6, 7) = "";
        out(8, 216) = in(5, 213);
        nFields += 3;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_1_0_to_V8_2_0() { return std::make_unique<V8_1_0_to_V8_2_0>(); }
