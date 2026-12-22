// EnergyPlus 1.3.0 to 1.4.0
#include "../core/Transition.h"

namespace {

class V1_3_0_to_V1_4_0 final : public Transition
{
    using This = V1_3_0_to_V1_4_0;

public:
    V1_3_0_to_V1_4_0() : Transition("1.3.0", "1.4.0")
    {
        on("BUILDING", &This::building);
        on("CHILLER:ELECTRIC:EIR", &This::chillerElectricEir);
        on("COOLING TOWER:VARIABLE SPEED", &This::coolingTowerVariableSpeed);
        on("SET POINT MANAGER:OUTSIDE AIR PRETREAT", &This::setPointManagerOutsideAirPretreat);
        on("WATER HEATER:MIXED", &This::waterHeaterMixed);
        on("WindowShadingControl", &This::windowShadingControl);

        drop("Airflow Model");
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

    // CHILLER:ELECTRIC:EIR
    void chillerElectricEir()
    {
        out(1, 19) = in(1, 19);
        for (int arg = 21; arg <= nFields; ++arg) { out[arg - 1] = in[arg]; }
        --nFields;
    }

    // COOLING TOWER:VARIABLE SPEED
    void coolingTowerVariableSpeed()
    {
        out(1, 17) = in(1, 17);
        out[20] = in[18];
        out[23] = in[19];
        out[18] = "Saturated Exit";
        out[19] = "";
        out[21] = "Scheduled Rate";
        out[22] = "";
        nFields = 23;
    }

    // SET POINT MANAGER:OUTSIDE AIR PRETREAT
    void setPointManagerOutsideAirPretreat()
    {
        changed = false;
        out(1, 4) = in(1, 4);
        if (number(in[5]) == 0.0f) {
            changed = true;
            out[5] = "0.00001";
        } else {
            out[5] = in[5];
        }
        if (number(in[6]) == 0.0f) {
            changed = true;
            out[6] = "0.00001";
        } else {
            out[6] = in[6];
        }
        out(7, nFields) = in(7, nFields);
    }

    // WATER HEATER:MIXED
    void waterHeaterMixed()
    {
        out(1, 19) = in(1, 19);
        if (same(in[20], "EXTERIOR")) {
            out[20] = "Outside Air Node";
        } else {
            out[20] = in[20];
        }
        out(21, 22) = in(21, 22);
        if (same(in[20], "EXTERIOR")) {
            out[23] = in[1] + " OA Node";
        } else {
            out[23] = "";
        }
        for (int arg = 23; arg <= nFields; ++arg) { out[arg + 1] = in[arg]; }
        ++nFields;
        // Need to write this out plus one more object....
        write("WATER HEATER:MIXED", nFields, out, newObject);
        // Add outside air node
        newObject = definition("OUTSIDE AIR NODE");
        out[1] = in[1] + " OA Node";
        nFields = 1;
        write("OUTSIDE AIR NODE", nFields, out, newObject);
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

std::unique_ptr<Transition> makeV1_3_0_to_V1_4_0() { return std::make_unique<V1_3_0_to_V1_4_0>(); }
