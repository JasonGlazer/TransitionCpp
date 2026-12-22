// EnergyPlus 3.1.0 to 4.0.0
#include "../core/Transition.h"

namespace {

class V3_1_0_to_V4_0_0 final : public Transition
{
    using This = V3_1_0_to_V4_0_0;

public:
    V3_1_0_to_V4_0_0() : Transition("3.1.0", "4.0.0")
    {
        on("Branch", &This::branch);
        on("Coil:Cooling:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("Coil:Cooling:DX:SingleSpeed", &This::coilCoolingDxSingleSpeed);
        on("Coil:Cooling:DX:TwoSpeed", &This::coilCoolingDxTwoSpeed);
        on("Coil:Cooling:WaterToAirHeatPump:EquationFit", &This::coilCoolingWaterToAirHeatPumpEquationFit);
        on("Coil:Heating:DX:MultiSpeed", &This::coilHeatingDxMultiSpeed);
        on("Coil:Heating:DX:SingleSpeed", &This::coilHeatingDxSingleSpeed);
        on("Coil:Heating:WaterToAirHeatPump:EquationFit", &This::coilHeatingWaterToAirHeatPumpEquationFit);
        on("CoilPerformance:DX:Cooling", &This::coilPerformanceDxCooling);
        on("Output:Reports", &This::outputReports);
        on("Refrigeration:Compressor", &This::refrigerationCompressor);
        on("Refrigeration:System", &This::refrigerationSystem);
        on("RunPeriod", &This::runPeriod);
        on("ScheduleTypeLimits", &This::scheduleTypeLimits);
        on("WindowProperty:ShadingControl", &This::windowPropertyShadingControl);

        rename("Refrigeration:CaseList", "Refrigeration:CaseAndWalkInList");
    }

private:
    // Branch
    void branch()
    {
        out(1, 2) = in(1, 2);
        out[3] = "";
        out(4, nFields + 1) = in(3, nFields);
        ++nFields;
    }

    // Coil:Cooling:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        out(1, 4) = in(1, 4);
        out(5, nFields - 1) = in(6, nFields);
        --nFields;
    }

    // Coil:Cooling:DX:SingleSpeed
    void coilCoolingDxSingleSpeed()
    {
        out(1, 13) = in(1, 13);
        out(14, nFields - 1) = in(15, nFields);
        --nFields;
    }

    // Coil:Cooling:DX:TwoSpeed
    void coilCoolingDxTwoSpeed()
    {
        out(1, 13) = in(1, 13);
        out(14, nFields - 1) = in(15, nFields);
        --nFields;
    }

    // Coil:Cooling:WaterToAirHeatPump:EquationFit
    void coilCoolingWaterToAirHeatPumpEquationFit()
    {
        out(1, 9) = in(1, 9);
        // calculate COP
        bool error = false;
        double fielda = number(in[8], error);
        if (error) {
            severe("Invalid Number, Coil:Cooling:WaterToAirHeatPump:EquationFit field 8 [" + in[8] + "], Name=" + out[1]);
            writeLine("  ! Invalid Number, field 8 {" + oldObject.name(8) + "} value=" + in[8]);
        }
        double fieldb = number(in[10], error);
        if (error) {
            severe("Invalid Number, Coil:Cooling:WaterToAirHeatPump:EquationFit field 10 [" + in[10] + "], Name=" + out[1]);
            writeLine("  ! Invalid Number, field 10 {" + oldObject.name(10) + "} value=" + in[10]);
        }
        double outFieldc = safeDivide(fielda, fieldb);
        out[10] = roundDigits(outFieldc, 4);
        out(11, nFields) = in(11, nFields);
    }

    // Coil:Heating:DX:MultiSpeed
    void coilHeatingDxMultiSpeed()
    {
        out(1, 4) = in(1, 4);
        out(5, nFields - 1) = in(6, nFields);
        --nFields;
    }

    // Coil:Heating:DX:SingleSpeed
    void coilHeatingDxSingleSpeed()
    {
        out(1, 13) = in(1, 13);
        out(14, nFields - 1) = in(15, nFields);
        --nFields;
    }

    // Coil:Heating:WaterToAirHeatPump:EquationFit
    void coilHeatingWaterToAirHeatPumpEquationFit()
    {
        out(1, 8) = in(1, 8);
        // calculate COP
        bool error = false;
        double fielda = number(in[8], error);
        if (error) {
            severe("Invalid Number, Coil:Cooling:WaterToAirHeatPump:EquationFit field 8 [" + in[8] + "], Name=" + out[1]);
            writeLine("  ! Invalid Number, field 8 {" + oldObject.name(8) + "} value=" + in[8]);
        }
        double fieldb = number(in[9], error);
        if (error) {
            severe("Invalid Number, Coil:Cooling:WaterToAirHeatPump:EquationFit field 9 [" + in[9] + "], Name=" + out[1]);
            writeLine("  ! Invalid Number, field 9 {" + oldObject.name(9) + "} value=" + in[9]);
        }
        double outFieldc = safeDivide(fielda, fieldb);
        out[9] = roundDigits(outFieldc, 4);
        out(10, nFields) = in(10, nFields);
    }

    // CoilPerformance:DX:Cooling
    void coilPerformanceDxCooling()
    {
        out(1, 11) = in(1, 11);
        out(12, nFields - 1) = in(13, nFields);
        --nFields;
    }

    // Output:Reports
    void outputReports()
    {
        if (same(in[1], "VARIABLEDICTIONARY")) {
            become("Output:VariableDictionary");
            if (same(in[2], "IDF")) {
                out[1] = "IDF";
            } else {
                out[1] = "Regular";
            }
            nFields = 1;
        } else if (same(in[1], "SURFACES")) {
            // Depends on first Alpha
            if (same(in[2], "DXF") || same(in[2], "DXF:WIREFRAME") || same(in[2], "VRML")) {
                become("Output:Surfaces:Drawing");
                out[1] = in[2];
                nFields = 1;
                if (!in[3].empty()) {
                    ++nFields;
                    out[2] = in[3];
                }
                if (!in[4].empty()) {
                    ++nFields;
                    out[3] = in[4];
                }
            } else if (same(in[2], "LINES") || same(in[2], "DETAILS") || same(in[2], "VERTICES") || same(in[2], "DETAILSWITHVERTICES") ||
                       same(in[2], "VIEWFACTORINFO") || same(in[2], "COSTINFO")) {
                become("Output:Surfaces:List");
                out[1] = in[2];
                nFields = 1;
                if (!in[3].empty()) {
                    ++nFields;
                    out[2] = in[3];
                }
            } else {
                severe("Output:Reports object cannot transition.  See resultant IDF.");
                writeLine("Output:PreprocessorMessage," + title() + ", Severe,");
                writeLine("Output:Reports: Cannot transition=" + in[1] + ",");
                writeLine("first field=" + in[2] + ",");
                writeLine("second field=" + in[3] + ";");
                return skip();
            }
        } else if (same(in[1], "CONSTRUCTIONS") || same(in[1], "CONSTRUCTION")) {
            become("Output:Constructions");
            out[1] = "Constructions";
            nFields = 1;
        } else if (same(in[1], "MATERIALS") || same(in[1], "MATERIAL")) {
            become("Output:Constructions");
            out[1] = "Materials";
            nFields = 1;
        } else if (same(in[1], "SCHEDULES")) {
            become("Output:Schedules");
            out[1] = in[2];
            nFields = 1;
        } else {
            severe("Output:Reports object cannot transition.  See resultant IDF.");
            writeLine("Output:PreprocessorMessage," + title() + ", Severe,");
            writeLine("Output:Reports: Cannot transition=" + in[1] + ",");
            writeLine("first field=" + in[2] + ";");
            return skip();
        }
    }

    // Refrigeration:Compressor
    void refrigerationCompressor()
    {
        out(1, 3) = in(1, 3);
        if (same(in[4], "RatedSuperHeat")) {
            out[4] = in[5];
            out[5] = "";
        } else if (same(in[4], "RatedReturnGasTemperature")) {
            out[4] = "";
            out[5] = in[5];
        } else {
            severe("Invalid phrase, Refrigeration:Compressor field 4, Name=" + out[1]);
            writeLine("  ! Invalid phrase, field 4 {" + oldObject.name(4) + "} value=" + in[4]);
        }
        if (same(in[6], "RatedSubcooling")) {
            out[6] = "";
            out[7] = in[7];
        } else if (same(in[6], "RatedLiquidTemperature")) {
            out[6] = in[7];
            out[7] = "";
        } else {
            severe("Invalid phrase, Refrigeration:Compressor field 6, Name=" + out[1]);
            writeLine("  ! Invalid phrase, field 6 {" + oldObject.name(6) + "} value=" + in[6]);
        }
        out[8] = in[8];
    }

    // Refrigeration:System
    void refrigerationSystem()
    {
        out(1, 2) = in(1, 2);
        out[3] = "";
        out(4, nFields + 1) = in(3, nFields);
        if (nFields > 9) {
            nFields += 2;
            out[nFields] = in[10];
            out[11] = "";
            out[12] = "";
        } else {
            ++nFields;
        }
    }

    // RunPeriod
    void runPeriod()
    {
        out[1] = "";
        out(2, nFields + 1) = in(1, nFields);
        ++nFields;
    }

    // ScheduleTypeLimits
    void scheduleTypeLimits()
    {
        out[1] = in[1];
        if (in[2].empty()) {
            out(2, 3) = "";
        } else {
            int pos = find(in[2], ":");
            if (pos > 1) {
                out[2] = sub(in[2], 1, pos - 1);
                out[3] = ltrim(sub(in[2], pos + 1));
            } else {
                severe("Invalid range, ScheduleTypeLimits field 2, Name=" + out[1]);
                writeLine("  ! Invalid range, field 2 {" + oldObject.name(2) + "} value=" + in[2]);
                out(2, 3) = "";
            }
        }
        out[4] = in[3];
        if (nFields > 1) ++nFields;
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
};

} // namespace

std::unique_ptr<Transition> makeV3_1_0_to_V4_0_0() { return std::make_unique<V3_1_0_to_V4_0_0>(); }
