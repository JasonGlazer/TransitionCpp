// EnergyPlus 1.2.0 to 1.2.1
#include "../core/Transition.h"

namespace {

class V1_2_0_to_V1_2_1 final : public Transition
{
    using This = V1_2_0_to_V1_2_1;

public:
    V1_2_0_to_V1_2_1() : Transition("1.2.0", "1.2.1")
    {
        on("BUILDING", &This::building);
        on("DESICCANT DEHUMIDIFIER:SOLID", &This::desiccantDehumidifierSolid);
        on("GROUND HEAT EXCHANGER:POND", &This::groundHeatExchangerPond);
        on("GROUND HEAT EXCHANGER:SURFACE", &This::groundHeatExchangerSurface);
        on("HEAT EXCHANGER:HYDRONIC:FREE COOLING", &This::heatExchangerHydronicFreeCooling);
        on("SET POINT MANAGER:SINGLE ZONE MAX HUM", &This::setPointManagerSingleZoneMinHum);
        on("SET POINT MANAGER:SINGLE ZONE MIN HUM", &This::setPointManagerSingleZoneMinHum);
        on("WindowShadingControl", &This::windowShadingControl);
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

    // DESICCANT DEHUMIDIFIER:SOLID
    void desiccantDehumidifierSolid()
    {
        copyFields();
        if (same(out[14], "FAN:SIMPLE:CONSTVOLUME") && same(out[16], "DEFAULT")) {
            writeLine(" ! Following Object (field 14) needs to be \"Fan:Simple:VariableVolume\" with coefficients (0,1,0,0,0) or changed");
            warning("Desiccant Dehumidifier:Solid " + out[1] + " needs change.  See resultant input file for explanation.");
        }
    }

    // GROUND HEAT EXCHANGER:POND
    void groundHeatExchangerPond()
    {
        copyUnchanged();
        if (!same(out[4], "WATER")) {
            writeLine(" Following Object may need manual manipulation to work");
            warning("Ground Heat Exchanger:Pond=\"" + out[1] + "\" may need manual change to work.");
            changed = true;
        }
    }

    // GROUND HEAT EXCHANGER:SURFACE
    void groundHeatExchangerSurface()
    {
        copyUnchanged();
        if (!same(out[5], "WATER")) {
            writeLine(" Following Object may need manual manipulation to work");
            warning("Ground Heat Exchanger:Surface=\"" + out[1] + "\" may need manual change to work.");
            changed = true;
        }
    }

    // HEAT EXCHANGER:HYDRONIC:FREE COOLING
    void heatExchangerHydronicFreeCooling()
    {
        copyUnchanged();
        if (!same(out[9], "WATER") || !same(out[10], "WATER")) {
            writeLine(" Following Object may need manual manipulation to work");
            warning("Heat Exchanger:Hydronic:Free Cooling=\"" + out[1] + "\" may need manual change to work.");
            changed = true;
        }
    }

    // SET POINT MANAGER:SINGLE ZONE MIN HUM
    // SET POINT MANAGER:SINGLE ZONE MAX HUM
    void setPointManagerSingleZoneMinHum()
    {
        copyFields();
        out(2, 3) = "";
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

std::unique_ptr<Transition> makeV1_2_0_to_V1_2_1() { return std::make_unique<V1_2_0_to_V1_2_1>(); }
