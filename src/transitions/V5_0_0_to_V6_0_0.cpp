// EnergyPlus 5.0.0 to 6.0.0
#include "../core/Transition.h"

namespace {

class V5_0_0_to_V6_0_0 final : public Transition
{
    using This = V5_0_0_to_V6_0_0;

public:
    V5_0_0_to_V6_0_0() : Transition("5.0.0", "6.0.0")
    {
        custom("componentCostLineItem", &This::componentCostLineItem);
        custom("plantEquipmentOperationOutdoorDewpointDifference", &This::plantEquipmentOperationOutdoorDewpointDifference);
        custom("plantEquipmentOperationOutdoorDryBulbDifference", &This::plantEquipmentOperationOutdoorDryBulbDifference);
        custom("plantEquipmentOperationOutdoorWetBulbDifference", &This::plantEquipmentOperationOutdoorWetBulbDifference);
        custom("surfacePropertyConvectionCoefficients", &This::surfacePropertyConvectionCoefficients);
    }

private:
    // ComponentCost:LineItem
    void componentCostLineItem()
    {
        copyFields();
        if (nFields > 13) {
            for (int arg = 14; arg <= nFields; ++arg) {
                if (!in[arg].empty()) {
                    writeLine("Output:PreprocessorMessage," + title() + ",warning,Non-used Fields in the ComponentCost:LineItem have been deleted;");
                    break;
                }
            }
        }
        nFields = std::min(13, nFields);
    }

    // PlantEquipmentOperation:OutdoorDewpointDifference
    void plantEquipmentOperationOutdoorDewpointDifference()
    {
        out(1, 2) = in(1, 2);
        int nOut = 2;
        for (int arg = 3; arg <= nFields; arg += 4) {
            if (same(in[arg + 2], "ON")) {
                ++nOut;
                out[nOut] = in[arg];
                ++nOut;
                out[nOut] = in[arg + 1];
                ++nOut;
                out[nOut] = in[arg + 3];
            }
        }
    }

    // PlantEquipmentOperation:OutdoorDryBulbDifference
    void plantEquipmentOperationOutdoorDryBulbDifference()
    {
        out(1, 2) = in(1, 2);
        int nOut = 2;
        for (int arg = 3; arg <= nFields; arg += 4) {
            if (same(in[arg + 2], "ON")) {
                ++nOut;
                out[nOut] = in[arg];
                ++nOut;
                out[nOut] = in[arg + 1];
                ++nOut;
                out[nOut] = in[arg + 3];
            }
        }
    }

    // PlantEquipmentOperation:OutdoorWetBulbDifference
    void plantEquipmentOperationOutdoorWetBulbDifference()
    {
        out(1, 2) = in(1, 2);
        int nOut = 2;
        for (int arg = 3; arg <= nFields; arg += 4) {
            if (same(in[arg + 2], "ON")) {
                ++nOut;
                out[nOut] = in[arg];
                ++nOut;
                out[nOut] = in[arg + 1];
                ++nOut;
                out[nOut] = in[arg + 3];
            }
        }
    }

    // SurfaceProperty:ConvectionCoefficients
    // SurfaceProperty:ConvectionCoefficients:MultipleSurface
    void surfacePropertyConvectionCoefficients()
    {
        out(1, 2) = in(1, 2);
        out[3] = in[3];
        if (same(out[3], "Detailed")) {
            out[3] = "TARP";
        } else if (same(out[3], "BLAST")) {
            out[3] = "TARP";
        } else if (same(out[2], "Outside") && same(out[3], "Simple")) {
            out[3] = "SimpleCombined";
        }
        out(4, 5) = in(4, 5);
        out[6] = "";
        if (nFields > 5) {
            out[7] = in[6];
            out[8] = in[7];
            if (same(out[8], "Detailed")) {
                out[8] = "TARP";
            } else if (same(out[8], "BLAST")) {
                out[8] = "TARP";
            } else if (same(out[7], "Outside") && same(out[8], "Simple")) {
                out[8] = "SimpleCombined";
            }
            out[9] = in[8];
            out[10] = "";
            ++nFields;
        }
        ++nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV5_0_0_to_V6_0_0() { return std::make_unique<V5_0_0_to_V6_0_0>(); }
