// EnergyPlus 8.7.0 to 8.8.0
#include "../core/Transition.h"

namespace {

class V8_7_0_to_V8_8_0 final : public Transition
{
    using This = V8_7_0_to_V8_8_0;

public:
    V8_7_0_to_V8_8_0() : Transition("8.7.0", "8.8.0")
    {
        custom("buildingSurfaceDetailed", &This::buildingSurfaceDetailed);
        custom("floorDetailed", &This::floorDetailed);
        custom("windowMaterialBlindEquivalentLayer", &This::windowMaterialBlindEquivalentLayer);
    }

private:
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
};

} // namespace

std::unique_ptr<Transition> makeV8_7_0_to_V8_8_0() { return std::make_unique<V8_7_0_to_V8_8_0>(); }
