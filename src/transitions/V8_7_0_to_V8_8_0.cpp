// EnergyPlus 8.7.0 to 8.8.0
#include "../core/Transition.h"

namespace {

class V8_7_0_to_V8_8_0 final : public Transition
{
    using This = V8_7_0_to_V8_8_0;

public:
    V8_7_0_to_V8_8_0() : Transition("8.7.0", "8.8.0")
    {
        on("AvailabilityManager:NightCycle", &This::availabilityManagerNightCycle);
        on("BuildingSurface:Detailed", &This::buildingSurfaceDetailed);
        on("Coil:Cooling:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("Coil:Cooling:DX:SingleSpeed", &This::coilCoolingDxSingleSpeed);
        on("Coil:Cooling:DX:TwoSpeed", &This::coilCoolingDxTwoSpeed);
        on("Coil:Cooling:DX:TwoStageWithHumidityControlMode", &This::coilCoolingDxTwoStageWithHumidityControlMode);
        on("Coil:Cooling:DX:VariableSpeed", &This::coilCoolingDxVariableSpeed);
        on("Floor:Detailed", &This::floorDetailed);
        on("Foundation:Kiva:Settings", &This::foundationKivaSettings);
        on("Output:Surfaces:List", &This::outputSurfacesList);
        on("SurfaceProperty:ExposedFoundationPerimeter", &This::surfacePropertyExposedFoundationPerimeter);
        on("Table:TwoIndependentVariables", &This::tableTwoIndependentVariables);
        on("UnitarySystemPerformance:Multispeed", &This::unitarySystemPerformanceMultispeed);
        on("WindowMaterial:Blind:EquivalentLayer", &This::windowMaterialBlindEquivalentLayer);
        on("ZoneControl:ContaminantController", &This::zoneControlContaminantController);
        on("ZoneHVAC:IdealLoadsAirSystem", &This::zoneHVACIdealLoadsAirSystem);
        on("ZoneHVAC:PackagedTerminalHeatPump", &This::zoneHVACPackagedTerminalHeatPump);
    }

private:
    // AvailabilityManager:NightCycle
    void availabilityManagerNightCycle()
    {
        out(1, 5) = in(1, 5);
        out[6] = "FixedRunTime";
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
    }

    // BuildingSurface:Detailed
    void buildingSurfaceDetailed()
    {
        if (same(in[5], "Foundation") && same(in[2], "Floor")) {
            int numPerimObjs = idf.count("SURFACEPROPERTY:EXPOSEDFOUNDATIONPERIMETER");
            int perimNum = 0;
            for (int xCount = 1; xCount <= numPerimObjs; ++xCount) {
                IdfObject &item = idf.item("SURFACEPROPERTY:EXPOSEDFOUNDATIONPERIMETER", xCount);
                if (same(item.alphas[1], in[1])) {
                    perimNum = xCount;
                    break;
                }
            }
            if (perimNum == 0) {
                // Create new SURFACEPROPERTY:EXPOSEDFOUNDATIONPERIMETER object
                int pArgs = (nFields - 10) / 3 + 4;
                extra[1] = in[1];
                extra[2] = "BySegment";
                extra[3] = "";
                extra[4] = "";
                for (int xCount = 1; xCount <= (nFields - 10) / 3; ++xCount) { extra[4 + xCount] = "Yes"; }
                write("SurfaceProperty:ExposedFoundationPerimeter", pArgs, extra);
                warning("Foundation floors now require a SurfaceProperty:ExposedFoundationPerimeter object. One was added with each segment of the "
                        "floor surface exposed. Please check your inputs to make sure this reflects your foundation.");
            }
        }
        copyFields();
    }

    // Coil:Cooling:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        out(1, 6) = in(1, 6); // No change
        out[7] = "";          // Add 1 New Input Field, blank
        out(8, nFields + 1) = in(7, nFields);
        ++nFields;
    }

    // Coil:Cooling:DX:SingleSpeed
    void coilCoolingDxSingleSpeed()
    {
        out(1, 14) = in(1, 14); // No change
        out[15] = "";           // Add 1 New Input Field, blank
        out(16, nFields + 1) = in(15, nFields);
        ++nFields;
    }

    // Coil:Cooling:DX:TwoSpeed
    void coilCoolingDxTwoSpeed()
    {
        out(1, 22) = in(1, 22); // No change
        out[23] = "";           // Add 1 New Input Field, blank
        out(24, nFields + 1) = in(23, nFields);
        ++nFields;
    }

    // Coil:Cooling:DX:TwoStageWithHumidityControlMode
    void coilCoolingDxTwoStageWithHumidityControlMode()
    {
        out(1, 18) = in(1, 18); // No change
        out[19] = "";           // Add 1 New Input Field, blank
        out(20, nFields + 1) = in(19, nFields);
        ++nFields;
    }

    // Coil:Cooling:DX:VariableSpeed
    void coilCoolingDxVariableSpeed()
    {
        out(1, 15) = in(1, 15); // No change
        out[16] = "";           // Add 1 New Input Field, blank
        out(17, nFields + 1) = in(16, nFields);
        ++nFields;
    }

    // Floor:Detailed
    void floorDetailed()
    {
        if (same(in[4], "Foundation")) {
            int perimNum = idf.itemNumber("SURFACEPROPERTY:EXPOSEDFOUNDATIONPERIMETER", in[1]);
            if (perimNum == 0) {
                // Create new SURFACEPROPERTY:EXPOSEDFOUNDATIONPERIMETER object
                int pArgs = (nFields - 9) / 3 + 4;
                extra[1] = in[1];
                extra[2] = "BySegment";
                extra[3] = "";
                extra[4] = "";
                for (int xCount = 1; xCount <= (nFields - 9) / 3; ++xCount) { extra[4 + xCount] = "Yes"; }
                write("SurfaceProperty:ExposedFoundationPerimeter", pArgs, extra);
                warning("Foundation floors now require a SurfaceProperty:ExposedFoundationPerimeter object. One was added with each segment of the "
                        "floor surface exposed. Please check your inputs to make sure this reflects your foundation.");
            }
        }
        copyFields();
    }

    // Foundation:Kiva:Settings
    void foundationKivaSettings()
    {
        copyFields();
        if (same(in[8], "Autocalculate")) out[8] = "Autoselect";
    }

    // Output:Surfaces:List
    void outputSurfacesList()
    {
        objectName = "Output:Surfaces:List";
        copyFields();
        if (same(in[1], "DecayCurvesfromZoneComponentLoads")) out[1] = "DecayCurvesFromComponentLoadsSummary";
    }

    // SurfaceProperty:ExposedFoundationPerimeter
    void surfacePropertyExposedFoundationPerimeter()
    {
        out[1] = in[1];       // No change
        out[2] = "BySegment"; // Add 1 New Input Field, "BySegment"
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Table:TwoIndependentVariables
    void tableTwoIndependentVariables()
    {
        objectName = "Table:TwoIndependentVariables";
        out(1, 13) = in(1, 13); // No change
        out[14] = "";           // Add 1 New Input Field, blank
        out(15, nFields + 1) = in(14, nFields);
        ++nFields;
    }

    // UnitarySystemPerformance:Multispeed
    void unitarySystemPerformanceMultispeed()
    {
        out(1, 4) = in(1, 4); // No change
        out[5] = "";          // Add 1 New Input Field, blank
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // WindowMaterial:Blind:EquivalentLayer
    void windowMaterialBlindEquivalentLayer()
    {
        objectName = "WindowMaterial:Blind:EquivalentLayer";
        copyUnchanged();
        bool error = false;
        float saveNumber = number(out[6], error);
        if (error) {
            severe("Invalid Number, WINDOWMATERIAL:BLIND:EQUIVALENTLAYER field 6, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 6 {" + newObject.name(6) + "} value=" + out[6]);
        } else {
            if (saveNumber >= 90) {
                saveNumber = 90.0f - saveNumber;
                out[6] = trimZeros(saveNumber);
            }
        }
    }

    // ZoneControl:ContaminantController
    void zoneControlContaminantController()
    {
        changed = false;
        if (nFields > 4) {
            changed = true;
            out(1, 5) = in(1, 5);
            out[6] = "";
            out(7, nFields + 1) = in(6, nFields);
            ++nFields;
        } else {
            copyUnchanged();
        }
    }

    // ZoneHVAC:IdealLoadsAirSystem
    void zoneHVACIdealLoadsAirSystem()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // ZoneHVAC:PackagedTerminalHeatPump
    void zoneHVACPackagedTerminalHeatPump()
    {
        out(1, 17) = in(1, 17);                 // No change
        out(18, nFields - 1) = in(19, nFields); // remove redundant field, shifting all fields up
        --nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_7_0_to_V8_8_0() { return std::make_unique<V8_7_0_to_V8_8_0>(); }
