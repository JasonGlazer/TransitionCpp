// EnergyPlus 5.0.0 to 6.0.0
#include "../core/Transition.h"

namespace {

class V5_0_0_to_V6_0_0 final : public Transition
{
    using This = V5_0_0_to_V6_0_0;

public:
    V5_0_0_to_V6_0_0() : Transition("5.0.0", "6.0.0")
    {
        on("AirLoopHVAC:Unitary:Furnace:HeatCool", &This::airLoopHVACUnitaryFurnaceHeatCool);
        on("AirLoopHVAC:Unitary:Furnace:HeatOnly", &This::airLoopHVACUnitaryFurnaceHeatOnly);
        on("AirLoopHVAC:UnitaryHeatCool", &This::airLoopHVACUnitaryHeatCool);
        on("AirLoopHVAC:UnitaryHeatOnly", &This::airLoopHVACUnitaryHeatOnly);
        on("AirLoopHVAC:UnitaryHeatPump:AirToAir", &This::airLoopHVACUnitaryHeatPumpAirToAir);
        on("AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed", &This::airLoopHVACUnitaryHeatPumpAirToAirMultiSpeed);
        on("AirLoopHVAC:UnitaryHeatPump:WaterToAir", &This::airLoopHVACUnitaryHeatPumpWaterToAir);
        on("AirTerminal:SingleDuct:VAV:Reheat", &This::airTerminalSingleDuctVavReheat);
        on("Coil:Cooling:DX:MultiSpeed", &This::coilCoolingDxMultiSpeed);
        on("Coil:Heating:Desuperheater", &This::coilHeatingDesuperheater);
        on("Coil:Heating:Water", &This::coilHeatingWater);
        on("Coil:WaterHeating:Desuperheater", &This::coilWaterHeatingDesuperheater);
        on("ComponentCost:LineItem", &This::componentCostLineItem);
        on("Construction:UseHBAlgorithmCondFDDetailed", &This::constructionUseHBAlgorithmCondFDDetailed);
        on("CoolingTower:SingleSpeed", &This::coolingTowerSingleSpeed);
        on("CoolingTower:TwoSpeed", &This::coolingTowerTwoSpeed);
        on("CoolingTower:VariableSpeed", &This::coolingTowerVariableSpeed);
        on("Fan:VariableVolume", &This::fanVariableVolume);
        on("GasEquipment", &This::gasEquipment);
        on("HVACTemplate:Zone:FanCoil", &This::hvacTemplateZoneFanCoil);
        on("HVACTemplate:Zone:PTAC", &This::hvacTemplateZonePtac);
        on("HVACTemplate:Zone:PTHP", &This::hvacTemplateZonePthp);
        on("HVACTemplate:Zone:Unitary", &This::hvacTemplateZoneUnitary);
        on("HVACTemplate:Zone:VAV", &This::hvacTemplateZoneVav);
        on("HVACTemplate:Zone:VAV:FanPowered", &This::hvacTemplateZoneVavFanPowered);
        on("HVACTemplate:Zone:WaterToAirHeatPump", &This::hvacTemplateZoneWaterToAirHeatPump);
        on("People", &This::people);
        on("PlantEquipmentOperation:OutdoorDewpointDifference", &This::plantEquipmentOperationOutdoorDewpointDifference);
        on("PlantEquipmentOperation:OutdoorDryBulbDifference", &This::plantEquipmentOperationOutdoorDryBulbDifference);
        on("PlantEquipmentOperation:OutdoorWetBulbDifference", &This::plantEquipmentOperationOutdoorWetBulbDifference);
        on("Refrigeration:Condenser:AirCooled", &This::refrigerationCondenserAirCooled);
        on("Refrigeration:Condenser:EvaporativeCooled", &This::refrigerationCondenserEvaporativeCooled);
        on("Sizing:Parameters", &This::sizingParameters);
        on("Sizing:Zone", &This::sizingZone);
        on("SurfaceConvectionAlgorithm:Inside", &This::surfaceConvectionAlgorithmInside);
        on("SurfaceConvectionAlgorithm:Outside", &This::surfaceConvectionAlgorithmOutside);
        on("SurfaceProperty:ConvectionCoefficients", &This::surfacePropertyConvectionCoefficients);
        on("SurfaceProperty:ConvectionCoefficients:MultipleSurface", &This::surfacePropertyConvectionCoefficients);
        on("WindowProperty:ShadingControl", &This::windowPropertyShadingControl);
        on("Zone", &This::zone);
        on("ZoneAirHeatBalanceAlgorithm", &This::zoneAirHeatBalanceAlgorithm);
        on("ZoneCapacitanceMultiplier", &This::zoneCapacitanceMultiplier);
        on("ZoneHVAC:FourPipeFanCoil", &This::zoneHVACFourPipeFanCoil);
    }

private:
    // AirLoopHVAC:Unitary:Furnace:HeatCool
    void airLoopHVACUnitaryFurnaceHeatCool()
    {
        out(1, 10) = in(1, 10);
        out(11, nFields - 1) = in(12, nFields);
        --nFields;
    }

    // AirLoopHVAC:Unitary:Furnace:HeatOnly
    void airLoopHVACUnitaryFurnaceHeatOnly()
    {
        out(1, 8) = in(1, 8);
        out(9, nFields - 1) = in(10, nFields);
        --nFields;
    }

    // AirLoopHVAC:UnitaryHeatCool
    void airLoopHVACUnitaryHeatCool()
    {
        out(1, 10) = in(1, 10);
        out(11, nFields - 1) = in(12, nFields);
        --nFields;
    }

    // AirLoopHVAC:UnitaryHeatOnly
    void airLoopHVACUnitaryHeatOnly()
    {
        out(1, 8) = in(1, 8);
        out(9, nFields - 1) = in(10, nFields);
        --nFields;
    }

    // AirLoopHVAC:UnitaryHeatPump:AirToAir
    void airLoopHVACUnitaryHeatPumpAirToAir()
    {
        out(1, 8) = in(1, 8);
        out(9, nFields - 1) = in(10, nFields);
        --nFields;
    }

    // AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed
    void airLoopHVACUnitaryHeatPumpAirToAirMultiSpeed()
    {
        out(1, 5) = in(1, 5);
        out(6, nFields - 1) = in(7, nFields);
        --nFields;
    }

    // AirLoopHVAC:UnitaryHeatPump:WaterToAir
    void airLoopHVACUnitaryHeatPumpWaterToAir()
    {
        out(1, 6) = in(1, 6);
        out(7, nFields - 1) = in(8, nFields);
        --nFields;
    }

    // AirTerminal:SingleDuct:VAV:Reheat
    void airTerminalSingleDuctVavReheat()
    {
        copyFields();
        if (nFields >= 19) {
            out[19] = "";
            out[20] = in[19];
            nFields = 20;
        }
    }

    // Coil:Cooling:DX:MultiSpeed
    void coilCoolingDxMultiSpeed()
    {
        out(1, 12) = in(1, 12);
        out(13, 15) = "";
        out(16, nFields + 3) = in(13, nFields);
        nFields += 3;
    }

    // Coil:Heating:Desuperheater
    void coilHeatingDesuperheater()
    {
        copyFields();
        if (same(in[6], "Refrigeration:Condenser")) out[6] = "Refrigeration:Condenser:AirCooled";
    }

    // Coil:Heating:Water
    void coilHeatingWater() { copyFields(); }

    // Coil:WaterHeating:Desuperheater
    void coilWaterHeatingDesuperheater()
    {
        copyFields();
        if (same(in[14], "Refrigeration:Condenser")) out[14] = "Refrigeration:Condenser:AirCooled";
    }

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

    // Construction:UseHBAlgorithmCondFDDetailed
    void constructionUseHBAlgorithmCondFDDetailed()
    {
        become("ConstructionProperty:UseHBAlgorithmCondFDDetailed");
        out[1] = in[1];
    }

    // CoolingTower:SingleSpeed
    void coolingTowerSingleSpeed()
    {
        out(1, 24) = in(1, 24);
        if (nFields <= 9) out[10] = "UFactorTimesAreaAndDesignWaterFlowRate";
        if (nFields >= 25) {
            out(25, 28) = "";
            out(29, nFields + 4) = in(25, nFields);
            nFields += 4;
        }
    }

    // CoolingTower:TwoSpeed
    void coolingTowerTwoSpeed()
    {
        out(1, 27) = in(1, 27);
        if (nFields <= 12) out[13] = "UFactorTimesAreaAndDesignWaterFlowRate";
        if (nFields >= 28) {
            out(28, 31) = "";
            out(32, nFields + 4) = in(28, nFields);
            nFields += 4;
        }
    }

    // CoolingTower:VariableSpeed
    void coolingTowerVariableSpeed()
    {
        out(1, 25) = in(1, 25);
        if (nFields >= 26) {
            out(26, 29) = "";
            out(30, nFields + 4) = in(26, nFields);
            nFields += 4;
        }
    }

    // Fan:VariableVolume
    void fanVariableVolume()
    {
        out(1, 5) = in(1, 5);
        if (same(in[6], "autosize")) {
            out[6] = "Fraction";
            out[7] = "0.25";
            out[8] = "";
        } else {
            out[6] = "FixedFlowRate";
            out[7] = "";
            out[8] = in[6];
        }
        out(9, nFields + 2) = in(7, nFields);
        nFields += 2;
    }

    // GasEquipment
    void gasEquipment()
    {
        copyFields();
        if (nFields >= 11) {
            out[11] = "";
            out(12, nFields + 1) = in(11, nFields);
            ++nFields;
        }
    }

    // HVACTemplate:Zone:FanCoil
    void hvacTemplateZoneFanCoil()
    {
        out(1, 4) = in(1, 4);
        out[5] = in[4];
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // HVACTemplate:Zone:PTAC
    void hvacTemplateZonePtac()
    {
        out(1, 6) = in(1, 6);
        out[7] = in[6];
        out(8, nFields + 1) = in(7, nFields);
        ++nFields;
    }

    // HVACTemplate:Zone:PTHP
    void hvacTemplateZonePthp()
    {
        out(1, 6) = in(1, 6);
        out[7] = in[6];
        out(8, nFields + 1) = in(7, nFields);
        ++nFields;
    }

    // HVACTemplate:Zone:Unitary
    void hvacTemplateZoneUnitary()
    {
        out(1, 5) = in(1, 5);
        out[6] = in[5];
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
    }

    // HVACTemplate:Zone:VAV
    void hvacTemplateZoneVav()
    {
        out(1, 5) = in(1, 5);
        out[6] = in[5];
        out[7] = "Constant";
        out[8] = in[6];
        out(9, 10) = "";
        out(11, 17) = in(7, 13);
        out(18, 21) = "";
        out(22, 26) = in(14, 18);
        nFields = 26;
    }

    // HVACTemplate:Zone:VAV:FanPowered
    void hvacTemplateZoneVavFanPowered()
    {
        out(1, 5) = in(1, 5);
        out[6] = in[5];
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
    }

    // HVACTemplate:Zone:WaterToAirHeatPump
    void hvacTemplateZoneWaterToAirHeatPump()
    {
        out(1, 6) = in(1, 6);
        out[7] = in[6];
        out(8, nFields + 1) = in(7, nFields);
        ++nFields;
    }

    // People
    void people()
    {
        copyFields();
        if (nFields >= 11) {
            out[11] = "";
            out(12, nFields + 1) = in(11, nFields);
            ++nFields;
        }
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

    // Refrigeration:Condenser:AirCooled
    void refrigerationCondenserAirCooled()
    {
        out(1, 5) = in(1, 5);
        out[6] = "";
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
    }

    // Refrigeration:Condenser:EvaporativeCooled
    void refrigerationCondenserEvaporativeCooled()
    {
        out(1, 5) = in(1, 5);
        out[6] = "";
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
    }

    // Sizing:Parameters
    void sizingParameters()
    {
        out[1] = in[1];
        out[2] = in[1];
        if (nFields > 1) out[3] = in[2];
        ++nFields;
    }

    // Sizing:Zone
    void sizingZone()
    {
        out(1, 10) = in(1, 10);
        out[11] = in[10];
        out(12, nFields + 1) = in(11, nFields);
        ++nFields;
    }

    // SurfaceConvectionAlgorithm:Inside
    void surfaceConvectionAlgorithmInside()
    {
        copyFields();
        if (same(out[1], "Detailed")) out[1] = "TARP";
    }

    // SurfaceConvectionAlgorithm:Outside
    void surfaceConvectionAlgorithmOutside()
    {
        copyFields();
        if (same(out[1], "Detailed")) {
            out[1] = "TARP";
        } else if (same(out[1], "BLAST")) {
            out[1] = "TARP";
        } else if (same(out[1], "Simple")) {
            out[1] = "SimpleCombined";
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

    // Zone
    void zone()
    {
        copyFields();
        if (nFields >= 10) {
            if (same(out[10], "Detailed")) out[10] = "TARP";
        }
        if (nFields >= 11) {
            if (same(out[11], "Detailed")) {
                out[11] = "TARP";
            } else if (same(out[11], "BLAST")) {
                out[11] = "TARP";
            } else if (same(out[11], "Simple")) {
                out[11] = "SimpleCombined";
            }
        }
    }

    // ZoneAirHeatBalanceAlgorithm
    void zoneAirHeatBalanceAlgorithm()
    {
        out[1] = in[1];
        if (sub(out[1], 1, 1) == "3") out[1] = "ThirdOrderBackwardDifference";
    }

    // ZoneCapacitanceMultiplier
    void zoneCapacitanceMultiplier()
    {
        become("ZoneCapacitanceMultiplier:ResearchSpecial");
        out(1, 3) = in[1];
        nFields = 3;
    }

    // ZoneHVAC:FourPipeFanCoil
    void zoneHVACFourPipeFanCoil()
    {
        out(1, 2) = in(1, 2);
        out[3] = "ConstantFanVariableFlow";
        out[4] = in[3];
        out(5, 6) = "";
        out[7] = in[4];
        out[8] = "";
        out(9, 12) = in(5, 8);
        out(13, nFields + 2) = in(11, nFields);
        nFields += 2;
    }
};

} // namespace

std::unique_ptr<Transition> makeV5_0_0_to_V6_0_0() { return std::make_unique<V5_0_0_to_V6_0_0>(); }
