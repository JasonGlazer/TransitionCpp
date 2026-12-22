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
        on("AirflowNetwork:MultiZone:ExternalNode", &This::airflowNetworkMultiZoneExternalNode);
        on("AirflowNetwork:MultiZone:WindPressureCoefficientArray", &This::airflowNetworkMultiZoneWindPressureCoefficientArray);
        on("AirflowNetwork:MultiZone:WindPressureCoefficientValues", &This::airflowNetworkMultiZoneWindPressureCoefficientValues);
        on("AirflowNetwork:SimulationControl", &This::airflowNetworkSimulationControl);
        on("AirTerminal:SingleDuct:VAV:Reheat", &This::airTerminalSingleDuctVavReheat);
        on("Boiler:HotWater:SPARK", &This::boilerHotWaterSpark);
        on("Branch", &This::branch);
        on("Chiller:Electric:SPARK", &This::chillerElectricSpark);
        on("Controller:MechanicalVentilation", &This::controllerMechanicalVentilation);
        on("Fan:OnOff", &This::fanOnOff);
        on("Output:Reports", &This::outputReports);
        on("PlantEquipmentList", &This::plantEquipmentList);
        on("Refrigeration:CompressorRack", &This::refrigerationCompressorRack);
        on("RoomAirSettings:UnderFloorAirDistributionExterior", &This::roomAirSettingsUnderFloorAirDistributionExterior);
        on("RoomAirSettings:UnderFloorAirDistributionInterior", &This::roomAirSettingsUnderFloorAirDistributionInterior);
        on("SurfaceProperty:OtherSideConditionsModel", &This::surfacePropertyOtherSideConditionsModel);
        on("WindowProperty:ShadingControl", &This::windowPropertyShadingControl);
        on("ZoneHVAC:VentilatedSlab", &This::zoneHVACVentilatedSlab);

        rename("ZoneInfiltration", "ZoneInfiltration:DesignFlowRate");

        drop("AirflowNetwork:MultiZone:SiteWindConditions");
    }

private:
    void preprocess() override { replacePlantLoopConnections(namesFrom30); }

    // AirflowNetwork:MultiZone:ExternalNode
    void airflowNetworkMultiZoneExternalNode()
    {
        out(1, 2) = in(1, 2);
        out[3] = in[1] + "_WPCValue";
        nFields = 3;
    }

    // AirflowNetwork:MultiZone:WindPressureCoefficientArray
    void airflowNetworkMultiZoneWindPressureCoefficientArray()
    {
        out[1] = in[1];
        out(2, nFields - 1) = in(3, nFields);
        --nFields;
    }

    // AirflowNetwork:MultiZone:WindPressureCoefficientValues
    void airflowNetworkMultiZoneWindPressureCoefficientValues()
    {
        out[2] = in[1];
        out[1] = in[2] + "_WPCValue";
        out(3, nFields) = in(3, nFields);
    }

    // AirflowNetwork:SimulationControl
    void airflowNetworkSimulationControl()
    {
        out(1, 4) = in(1, 4);
        out[5] = "ExternalNode";
        out(6, 10) = in(5, 9);
        out(11, 13) = in(12, 14);
        nFields = 13;
    }

    // AirTerminal:SingleDuct:VAV:Reheat
    void airTerminalSingleDuctVavReheat()
    {
        out(1, 5) = in(1, 5);
        out[6] = "Constant";
        out[7] = in[6];
        out[8] = "";
        out(9, 16) = in(7, 14);
        nFields = 16;
    }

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

    // Branch
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "CHILLER:ELECTRIC:SPARK")) {
                out[arg] = "Chiller:ConstantCOP";
                changed = true;
            } else if (same(out[arg], "BOILER:HOTWATER:SPARK")) {
                out[arg] = "Boiler:HotWater";
                changed = true;
            }
        }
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

    // Fan:OnOff
    void fanOnOff()
    {
        out(1, 9) = in(1, 9);
        out(10, 11) = " ";
        out[12] = in[10];
        nFields = 12;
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

    // PlantEquipmentList
    void plantEquipmentList()
    {
        copyUnchanged();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same(out[arg], "CHILLER:ELECTRIC:SPARK")) {
                out[arg] = "Chiller:ConstantCOP";
                changed = true;
            } else if (same(out[arg], "BOILER:HOTWATER:SPARK")) {
                out[arg] = "Boiler:HotWater";
                changed = true;
            }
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

    // RoomAirSettings:UnderFloorAirDistributionExterior
    void roomAirSettingsUnderFloorAirDistributionExterior()
    {
        out[1] = in[1];
        out(2, 3) = "autocalculate";
        out(4, 5) = in(4, 5);
        if (same(in[4], "autosize")) out[4] = "autocalculate";
        if (same(in[5], "autosize")) out[5] = "autocalculate";
        out(6, 8) = in(7, 9);
        if (same(in[10], "Displacement")) {
            out[9] = "HorizontalSwirl";
        } else {
            out[9] = in[10];
        }
        out[10] = in[11];
        if (same(in[11], "autosize")) out[10] = "autocalculate";
        out(11, 15) = "autocalculate";
        nFields = 15;
    }

    // RoomAirSettings:UnderFloorAirDistributionInterior
    void roomAirSettingsUnderFloorAirDistributionInterior()
    {
        out[1] = in[1];
        out(2, 3) = "autocalculate";
        out(4, 5) = in(5, 6);
        if (same(in[5], "autosize")) out[4] = "autocalculate";
        if (same(in[6], "autosize")) out[5] = "autocalculate";
        out(6, 8) = in(8, 10);
        if (same(in[11], "Displacement")) {
            out[9] = "HorizontalSwirl";
        } else {
            out[9] = in[11];
        }
        out[10] = in[12];
        if (same(in[12], "autosize")) out[10] = "autocalculate";
        out(11, 15) = "autocalculate";
        nFields = 15;
    }

    // SurfaceProperty:OtherSideConditionsModel
    void surfacePropertyOtherSideConditionsModel()
    {
        out[1] = in[1];
        out[2] = "GapConvectionRadiation";
        nFields = 2;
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

    // ZoneHVAC:VentilatedSlab
    void zoneHVACVentilatedSlab()
    {
        out(1, 10) = in(1, 10);
        out[11] = in[14];
        out(12, 14) = in(11, 13);
        out(15, 38) = in(15, 38);
    }
};

} // namespace

std::unique_ptr<Transition> makeV3_0_0_to_V3_1_0() { return std::make_unique<V3_0_0_to_V3_1_0>(); }
