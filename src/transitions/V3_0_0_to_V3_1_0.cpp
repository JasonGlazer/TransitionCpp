// EnergyPlus 3.0.0 to 3.1.0
#include "../core/Transition.h"
#include "PlantLoopConnection.h"

namespace {

class V3_0_0_to_V3_1_0 final : public PlantLoopConnectionTransition
{
    using This = V3_0_0_to_V3_1_0;

public:
    V3_0_0_to_V3_1_0() : PlantLoopConnectionTransition("3.0.0", "3.1.0")
    {
        custom("boilerHotWaterSpark", &This::boilerHotWaterSpark);
        custom("chillerElectricSpark", &This::chillerElectricSpark);
        custom("controllerMechanicalVentilation", &This::controllerMechanicalVentilation);
        custom("outputReports", &This::outputReports);
        custom("refrigerationCompressorRack", &This::refrigerationCompressorRack);

    }

private:
    void preprocess() override { replacePlantLoopConnections(namesFrom30); }

    // Boiler:HotWater:SPARK
    void boilerHotWaterSpark()
    {
        become("Boiler:HotWater");
        out(1, 4) = in(1, 4);
        out[5] = in[1] + " Efficiency Curve";
        out(6, 10) = in(5, 9);
        out(11, 16) = in(13, 18);
        nFields = 16;
        if (out[16].empty()) nFields = 15;
        write();
        newObject = definition("Curve:Quadratic");
        out[1] = out[5];
        out(2, 4) = in(10, 12);
        out[5] = "0";
        out[6] = "1";
        nFields = 6;
        write("Curve:Quadratic", nFields, out, newObject);
        writeLine("   Output:PreprocessorMessage," + title() + ", Warning,");
        writeLine("   Boiler:HotWater:SPARK=>,");
        writeLine("   Boiler:HotWater:\"" + in[1] + "\";");
        writeLine(" ");
        written();
    }

    // Chiller:Electric:SPARK
    void chillerElectricSpark()
    {
        become("Chiller:ConstantCOP");
        out[1] = in[1];
        out[2] = in[11]; // use optimal capacity as nominal capacity
        out[3] = "2.5";  // default nominal COP
        out[4] = in[12];
        out[5] = in[13];
        out(6, 9) = in(3, 6);
        out[10] = in[2];
        out[11] = in[8];
        out[12] = "1.0";
        nFields = 12;
        write();
        writeLine("   Output:PreprocessorMessage," + title() + ", Warning,");
        writeLine("   Chiller:Electric:SPARK=>,");
        writeLine("   Chiller:ConstantCOP:\"" + in[1] + "\";");
        writeLine(" ");
        written();
    }

    // Controller:MechanicalVentilation
    void controllerMechanicalVentilation()
    {
        out(1, 2) = in(1, 2);
        out[3] = "Sum";
        out[4] = "ZoneSum";
        int inNum2 = 5;
        for (int inNum = 3; inNum <= nFields; inNum += 3) {
            out(inNum2, inNum2 + 2) = in(inNum, inNum + 2);
            out(inNum2 + 3, inNum2 + 4) = "1";
            out[inNum2 + 5] = "";
            inNum2 += 6;
        }
        nFields = inNum2 - 1;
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
            writeLine("Output:PreprocessorMessage," + title() + ", Severe,");
            writeLine("Output:Reports: Cannot transition=" + in[1] + ",");
            writeLine("first field=" + in[2] + ";");
            return skip();
        }
    }

    // Refrigeration:CompressorRack
    void refrigerationCompressorRack()
    {
        out(1, 24) = in(1, 24);
        out[25] = in[1] + "CaseList";
        write(objectName, 25, out, newObject);
        // add new object
        become("Refrigeration:CaseList");
        out[1] = in[1] + "CaseList";
        int arg = 1;
        for (int inNum = 25; inNum <= nFields; ++inNum) {
            ++arg;
            out[arg] = in[inNum];
        }
        nFields = arg;
        write();
        written();
    }
};

} // namespace

std::unique_ptr<Transition> makeV3_0_0_to_V3_1_0() { return std::make_unique<V3_0_0_to_V3_1_0>(); }
