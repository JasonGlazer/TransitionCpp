// EnergyPlus 3.1.0 to 4.0.0
#include "../core/Transition.h"

namespace {

class V3_1_0_to_V4_0_0 final : public Transition
{
    using This = V3_1_0_to_V4_0_0;

public:
    V3_1_0_to_V4_0_0() : Transition("3.1.0", "4.0.0")
    {
        custom("coilCoolingWaterToAirHeatPumpEquationFit", &This::coilCoolingWaterToAirHeatPumpEquationFit);
        custom("coilHeatingWaterToAirHeatPumpEquationFit", &This::coilHeatingWaterToAirHeatPumpEquationFit);
        custom("outputReports", &This::outputReports);
        custom("scheduleTypeLimits", &This::scheduleTypeLimits);

    }

private:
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
};

} // namespace

std::unique_ptr<Transition> makeV3_1_0_to_V4_0_0() { return std::make_unique<V3_1_0_to_V4_0_0>(); }
