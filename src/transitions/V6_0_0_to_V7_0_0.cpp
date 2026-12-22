// EnergyPlus 6.0.0 to 7.0.0
#include "../core/Transition.h"

namespace {

class V6_0_0_to_V7_0_0 final : public Transition
{
    using This = V6_0_0_to_V7_0_0;

public:
    V6_0_0_to_V7_0_0() : Transition("6.0.0", "7.0.0")
    {
        on("AirLoopHVAC:UnitaryHeatCool:VAVChangeoverBypass", &This::airLoopHVACUnitaryHeatCoolVAVChangeoverBypass);
        on("AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed", &This::airLoopHVACUnitaryHeatPumpAirToAirMultiSpeed);
        on("Boiler:HotWater", &This::boilerHotWater);
        on("Chiller:Absorption", &This::chillerElectricEir);
        on("Chiller:Absorption:Indirect", &This::chillerElectricEir);
        on("Chiller:CombustionTurbine", &This::chillerElectricEir);
        on("Chiller:ConstantCOP", &This::chillerElectricEir);
        on("Chiller:Electric", &This::chillerElectricEir);
        on("Chiller:Electric:EIR", &This::chillerElectricEir);
        on("Chiller:Electric:ReformulatedEIR", &This::chillerElectricEir);
        on("Chiller:EngineDriven", &This::chillerElectricEir);
        on("ChillerHeater:Absorption:DirectFired", &This::chillerElectricEir);
        on("Coil:Cooling:WaterToAirHeatPump:ParameterEstimation", &This::coilCoolingWaterToAirHeatPumpParameterEstimation);
        on("Coil:Heating:WaterToAirHeatPump:ParameterEstimation", &This::coilHeatingWaterToAirHeatPumpParameterEstimation);
        on("CondenserLoop", &This::condenserLoop);
        on("Controller:MechanicalVentilation", &This::controllerMechanicalVentilation);
        on("FluidCooler:SingleSpeed", &This::fluidCoolerSingleSpeed);
        on("FluidCooler:TwoSpeed", &This::fluidCoolerTwoSpeed);
        on("FluidProperties:GlycolConcentrations", &This::fluidPropertiesGlycolConcentrations);
        on("FluidProperties:Names", &This::fluidPropertiesNames);
        on("GroundHeatExchanger:Pond", &This::groundHeatExchangerPond);
        on("GroundHeatExchanger:Surface", &This::groundHeatExchangerSurface);
        on("GroundHeatExchanger:Vertical", &This::groundHeatExchangerVertical);
        on("HeatExchanger:Hydronic", &This::heatExchangerHydronic);
        on("HeatExchanger:Plate", &This::heatExchangerPlate);
        on("HeatExchanger:WatersideEconomizer", &This::heatExchangerWatersideEconomizer);
        on("HVACTemplate:System:Unitary", &This::hvacTemplateSystemUnitary);
        on("HVACTemplate:System:UnitaryHeatPump:AirToAir", &This::hvacTemplateSystemUnitaryHeatPumpAirToAir);
        on("HVACTemplate:System:VAV", &This::hvacTemplateSystemVav);
        on("Pipe:Indoor", &This::pipeIndoor);
        on("Pipe:Outdoor", &This::pipeOutdoor);
        on("Pipe:Underground", &This::pipeUnderground);
        on("PlantLoop", &This::plantLoop);
        on("Sizing:Zone", &This::sizingZone);
        on("Zone", &This::zone);
        on("ZoneHVAC:FourPipeFanCoil", &This::zoneHVACFourPipeFanCoil);
        on("ZoneHVAC:IdealLoadsAirSystem", &This::zoneHVACIdealLoadsAirSystem);
        on("ZoneHVAC:PackagedTerminalAirConditioner", &This::zoneHVACPackagedTerminalAirConditioner);
        on("ZoneHVAC:PackagedTerminalHeatPump", &This::zoneHVACPackagedTerminalHeatPump);
        on("ZoneHVAC:UnitHeater", &This::zoneHVACUnitHeater);
        on("ZoneHVAC:UnitVentilator", &This::zoneHVACUnitVentilator);
        on("ZoneHVAC:WaterToAirHeatPump", &This::zoneHVACWaterToAirHeatPump);
        on("ZoneHVAC:WindowAirConditioner", &This::zoneHVACWindowAirConditioner);
    }

private:
    struct FanData
    {
        Text name_;
        Text fType;
    };
    struct NodeListData
    {
        Text name_;
        List<Text> nodeNames;
        int numNodes = 0;
    };
    struct FluidLoop
    {
        Text loopName;
        Text loopFluid;
        Text setpointNode;
        bool isPlant = true;
        bool hasFluidCoolers = false;
        int numTotalFluids = 0;
        List<Text> fluidComponentType;
        List<Text> fluidComponentName;
        List<Text> fluidChangeName;
        List<Text> inletNode;
        List<Text> outletNode;
    };
    struct Component
    {
        Text type;
        Text name_;
        Text fluid1;
        Text fluid2;
        Text inletNode1;
        Text inletNode2;
        Text outletNode1;
        Text outletNode2;
    };
    struct SetpointTemperatureManagedNodes
    {
        Text compType;
        Text name_;
        int nodeNumField = 0;
        int nodeListNum = 0;
        Text nodeName;
        Text plantLoopName;
    };
    struct VariableFlowEquipment
    {
        Text compType;
        Text compName;
        Text outletNodeName;
        Text plantLoopName;
        Text spNameInsert;
    };
    int fanCount = 0;
    List<FanData> fansInIDF;
    int numPlantCondLoops = 0;
    int numVFEquipment = 0;
    List<FluidLoop> plantCondLoops;
    int spManCount = 0;
    List<SetpointTemperatureManagedNodes> setpointManagedNodes;
    List<VariableFlowEquipment> vfEquipment;

    void preprocess() override
    {
        int numNodeLists = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(idf[i].name, "NODELIST")) continue;
            ++numNodeLists;
        }
        List<NodeListData> nodeLists(numNodeLists);
        int numNodeListCount = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(idf[i].name, "NODELIST")) continue;
            ++numNodeListCount;
            nodeLists[numNodeListCount].name_ = idf[i].alphas[1];
            for (int n1 = 1; n1 <= idf[i].alphas.size() - 1; ++n1) { nodeLists[numNodeListCount].nodeNames[n1] = idf[i].alphas[n1 + 1]; }
            nodeLists[numNodeListCount].numNodes = idf[i].alphas.size() - 1;
            if (numNodeListCount == numNodeLists) break;
        }
        // SetpointManager:Scheduled - a2
        // SetpointManager:Scheduled:DualSetpoint - a2
        // SetpointManager:OutdoorAirReset - a2
        // SetpointManager:SingleZone:Reheat - a2
        // SetpointManager:SingleZone:Heating - a2
        // SetpointManager:SingleZone:Cooling - a2
        // SetpointManager:MixedAir - a2
        // SetpointManager:OutdoorAirPretreat - a2
        // SetpointManager:Warmest - a2
        // SetpointManager:Coldest - a2
        // SetpointManager:WarmestTemperatureFlow - a2
        // SetpointManager:MultiZone:Heating:Average - no field
        // SetpointManager:MultiZone:Cooling:Average - no field
        spManCount = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(sub(idf[i].name, 1, 16), "SETPOINTMANAGER:")) continue;
            if (!same(idf[i].name, "SetpointManager:Scheduled") && !same(idf[i].name, "SetpointManager:Scheduled:DualSetpoint") &&
                !same(idf[i].name, "SetpointManager:OutdoorAirReset") && !same(idf[i].name, "SetpointManager:SingleZone:Reheat") &&
                !same(idf[i].name, "SetpointManager:SingleZone:Heating") && !same(idf[i].name, "SetpointManager:SingleZone:Cooling") &&
                !same(idf[i].name, "SetpointManager:MixedAir") && !same(idf[i].name, "SetpointManager:OutdoorAirPretreat") &&
                !same(idf[i].name, "SetpointManager:Warmest") && !same(idf[i].name, "SetpointManager:Coldest") &&
                !same(idf[i].name, "SetpointManager:WarmestTemperatureFlow") && !same(idf[i].name, "SetpointManager:MultiZone:Heating:Average") &&
                !same(idf[i].name, "SetpointManager:MultiZone:Cooling:Average")) {
                continue;
            }
            if (!same(idf[i].name, "SetpointManager:MultiZone:Heating:Average") && !same(idf[i].name, "SetpointManager:MultiZone:Cooling:Average")) {
                if (same(idf[i].alphas[2], "Temperature")) ++spManCount;
            } else {
                ++spManCount;
            }
        }
        setpointManagedNodes = List<SetpointTemperatureManagedNodes>(spManCount);
        int spProcCount = 0;
        if (spManCount > 0) {
            for (int i = 1; i <= idf.size(); ++i) {
                if (!same(sub(idf[i].name, 1, 16), "SETPOINTMANAGER:")) continue;
                if (!same(idf[i].name, "SetpointManager:Scheduled") && !same(idf[i].name, "SetpointManager:Scheduled:DualSetpoint") &&
                    !same(idf[i].name, "SetpointManager:OutdoorAirReset") && !same(idf[i].name, "SetpointManager:SingleZone:Reheat") &&
                    !same(idf[i].name, "SetpointManager:SingleZone:Heating") && !same(idf[i].name, "SetpointManager:SingleZone:Cooling") &&
                    !same(idf[i].name, "SetpointManager:MixedAir") && !same(idf[i].name, "SetpointManager:OutdoorAirPretreat") &&
                    !same(idf[i].name, "SetpointManager:Warmest") && !same(idf[i].name, "SetpointManager:Coldest") &&
                    !same(idf[i].name, "SetpointManager:WarmestTemperatureFlow") && !same(idf[i].name, "SetpointManager:MultiZone:Heating:Average") &&
                    !same(idf[i].name, "SetpointManager:MultiZone:Cooling:Average")) {
                    continue;
                }
                if (!same(idf[i].name, "SetpointManager:MultiZone:Heating:Average") &&
                    !same(idf[i].name, "SetpointManager:MultiZone:Cooling:Average")) {
                    if (!same(idf[i].alphas[2], "Temperature")) continue;
                }
                ++spProcCount;
                // Now, know they are all temperature controlled.
                if (same(idf[i].name, "SETPOINTMANAGER:SCHEDULED")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[4];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 4;
                } else if (same(idf[i].name, "SETPOINTMANAGER:SCHEDULED:DUALSETPOINT")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[5];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 5;
                } else if (same(idf[i].name, "SETPOINTMANAGER:OUTDOORAIRRESET")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[3];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 7;
                } else if (same(idf[i].name, "SETPOINTMANAGER:SINGLEZONE:REHEAT")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[6];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 8;
                } else if (same(idf[i].name, "SETPOINTMANAGER:SINGLEZONE:HEATING")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[6];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 8;
                } else if (same(idf[i].name, "SETPOINTMANAGER:SINGLEZONE:COOLING")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[6];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 8;
                } else if (same(idf[i].name, "SETPOINTMANAGER:MIXEDAIR")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[6];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 6;
                } else if (same(idf[i].name, "SETPOINTMANAGER:OUTDOORAIRPRETREAT")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[7];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 11;
                } else if (same(idf[i].name, "SETPOINTMANAGER:WARMEST")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[5];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 7;
                } else if (same(idf[i].name, "SETPOINTMANAGER:COLDEST")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[5];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 7;
                } else if (same(idf[i].name, "SETPOINTMANAGER:WARMESTTEMPERATUREFLOW")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[5];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 7;
                } else if (same(idf[i].name, "SETPOINTMANAGER:MULTIZONE:HEATING:AVERAGE")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[3];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 5;
                } else if (same(idf[i].name, "SETPOINTMANAGER:MULTIZONE:COOLING:AVERAGE")) {
                    setpointManagedNodes[spProcCount].name_ = idf[i].alphas[1];
                    setpointManagedNodes[spProcCount].nodeName = idf[i].alphas[3];
                    setpointManagedNodes[spProcCount].compType = idf[i].name;
                    setpointManagedNodes[spProcCount].nodeNumField = 5;
                }
                if (numNodeLists > 0) {
                    int pfound = position(setpointManagedNodes[spProcCount].nodeName, nodeLists, &NodeListData::name_);
                    if (pfound > 0) setpointManagedNodes[spProcCount].nodeListNum = pfound;
                }
                if (spProcCount == spManCount) break;
            }
        }
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(idf[i].name, "PLANTLOOP")) continue;
            int pfound = position(idf[i].alphas[4], setpointManagedNodes, &SetpointTemperatureManagedNodes::nodeName);
            if (pfound > 0) {
                setpointManagedNodes[pfound].plantLoopName = idf[i].alphas[1];
            } else {
                for (int n2 = 1; n2 <= spProcCount; ++n2) {
                    if (setpointManagedNodes[n2].nodeListNum > 0) {
                        int n3 = position(idf[i].alphas[4], nodeLists[setpointManagedNodes[n2].nodeListNum].nodeNames);
                        if (n3 > 0) setpointManagedNodes[n2].plantLoopName = idf[i].alphas[1];
                    }
                }
            }
        }
        // Boiler:HotWater - a6 ON- a5
        // Chiller:Electric:EIR - a10 ON-a6
        // Chiller:Electric:ReformulatedEIR - a9 ON-a6
        // Chiller:Electric - a7 ON-a4
        // Chiller:Absorption:Indirect - a6 ON-a3
        // Chiller:Absorption - a8 ON-a3
        // Chiller:ConstantCOP - a7 ON a3
        // Chiller:EngineDriven - a15 ON a4
        // Chiller:CombustionTurbine - a9 ON a4
        // ChillerHeater:Absorption:DirectFired - a17 ON a3
        // Boiler:Steam - no field for VF ON- a4
        numVFEquipment = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(idf[i].name, "Boiler:HotWater") && !same(idf[i].name, "Boiler:Steam") && !same(idf[i].name, "Chiller:Electric:EIR") &&
                !same(idf[i].name, "Chiller:Electric:ReformulatedEIR") && !same(idf[i].name, "Chiller:Electric") &&
                !same(idf[i].name, "Chiller:Absorption:Indirect") && !same(idf[i].name, "Chiller:Absorption") &&
                !same(idf[i].name, "Chiller:ConstantCOP") && !same(idf[i].name, "Chiller:EngineDriven") &&
                !same(idf[i].name, "Chiller:CombustionTurbine") && !same(idf[i].name, "ChillerHeater:Absorption:DirectFired")) {
                continue;
            }
            if (same(idf[i].name, "Boiler:HotWater")) {
                if (same(idf[i].alphas[6], "VariableFlow") || idf[i].alphas[6].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Boiler:Steam")) ++numVFEquipment;
            if (same(idf[i].name, "Chiller:Electric:EIR")) {
                if (same(idf[i].alphas[10], "VariableFlow") || idf[i].alphas[10].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:Electric:ReformulatedEIR")) {
                if (same(idf[i].alphas[9], "VariableFlow") || idf[i].alphas[9].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:Electric")) {
                if (same(idf[i].alphas[7], "VariableFlow") || idf[i].alphas[7].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:Absorption:Indirect")) {
                if (same(idf[i].alphas[6], "VariableFlow") || idf[i].alphas[6].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:Absorption")) {
                if (same(idf[i].alphas[8], "VariableFlow") || idf[i].alphas[8].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:ConstantCOP")) {
                if (same(idf[i].alphas[7], "VariableFlow") || idf[i].alphas[7].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:EngineDriven")) {
                if (same(idf[i].alphas[15], "VariableFlow") || idf[i].alphas[15].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "Chiller:CombustionTurbine")) {
                if (same(idf[i].alphas[9], "VariableFlow") || idf[i].alphas[9].empty()) ++numVFEquipment;
            }
            if (same(idf[i].name, "ChillerHeater:Absorption:DirectFired")) {
                if (same(idf[i].alphas[17], "VariableFlow") || idf[i].alphas[17].empty()) numVFEquipment += 2;
            }
        }
        vfEquipment = List<VariableFlowEquipment>(numVFEquipment);
        int numVFCount = 0;
        if (numVFEquipment > 0) {
            for (int i = 1; i <= idf.size(); ++i) {
                if (!same(idf[i].name, "Boiler:HotWater") && !same(idf[i].name, "Boiler:Steam") && !same(idf[i].name, "Chiller:Electric:EIR") &&
                    !same(idf[i].name, "Chiller:Electric:ReformulatedEIR") && !same(idf[i].name, "Chiller:Electric") &&
                    !same(idf[i].name, "Chiller:Absorption:Indirect") && !same(idf[i].name, "Chiller:Absorption") &&
                    !same(idf[i].name, "Chiller:ConstantCOP") && !same(idf[i].name, "Chiller:EngineDriven") &&
                    !same(idf[i].name, "Chiller:CombustionTurbine") && !same(idf[i].name, "ChillerHeater:Absorption:DirectFired")) {
                    continue;
                }
                if (same(idf[i].name, "Boiler:HotWater")) {
                    if (same(idf[i].alphas[6], "VariableFlow") || idf[i].alphas[6].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[5];
                    }
                }
                if (same(idf[i].name, "Boiler:Steam")) {
                    ++numVFCount;
                    vfEquipment[numVFCount].compType = idf[i].name;
                    vfEquipment[numVFCount].compName = idf[i].alphas[1];
                    vfEquipment[numVFCount].outletNodeName = idf[i].alphas[4];
                }
                if (same(idf[i].name, "Chiller:Electric:EIR")) {
                    if (same(idf[i].alphas[10], "VariableFlow") || idf[i].alphas[10].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[6];
                    }
                }
                if (same(idf[i].name, "Chiller:Electric:ReformulatedEIR")) {
                    if (same(idf[i].alphas[9], "VariableFlow") || idf[i].alphas[9].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[6];
                    }
                }
                if (same(idf[i].name, "Chiller:Electric")) {
                    if (same(idf[i].alphas[7], "VariableFlow") || idf[i].alphas[7].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[4];
                    }
                }
                if (same(idf[i].name, "Chiller:Absorption:Indirect")) {
                    if (same(idf[i].alphas[6], "VariableFlow") || idf[i].alphas[6].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[3];
                    }
                }
                if (same(idf[i].name, "Chiller:Absorption")) {
                    if (same(idf[i].alphas[8], "VariableFlow") || idf[i].alphas[8].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[3];
                    }
                }
                if (same(idf[i].name, "Chiller:ConstantCOP")) {
                    if (same(idf[i].alphas[7], "VariableFlow") || idf[i].alphas[7].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[3];
                    }
                }
                if (same(idf[i].name, "Chiller:EngineDriven")) {
                    if (same(idf[i].alphas[15], "VariableFlow") || idf[i].alphas[15].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[4];
                    }
                }
                if (same(idf[i].name, "Chiller:CombustionTurbine")) {
                    if (same(idf[i].alphas[9], "VariableFlow") || idf[i].alphas[9].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[4];
                    }
                }
                if (same(idf[i].name, "ChillerHeater:Absorption:DirectFired")) {
                    if (same(idf[i].alphas[17], "VariableFlow") || idf[i].alphas[17].empty()) {
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[3];
                        vfEquipment[numVFCount].spNameInsert = "CW";
                        ++numVFCount;
                        vfEquipment[numVFCount].compType = idf[i].name;
                        vfEquipment[numVFCount].compName = idf[i].alphas[1];
                        vfEquipment[numVFCount].outletNodeName = idf[i].alphas[7];
                        vfEquipment[numVFCount].spNameInsert = "HW";
                    }
                }
                if (numVFCount == numVFEquipment) break;
            }
        }
        numPlantCondLoops = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (same(idf[i].name, "PLANTLOOP")) ++numPlantCondLoops;
            if (same(idf[i].name, "CONDENSERLOOP")) ++numPlantCondLoops;
        }
        plantCondLoops = List<FluidLoop>(numPlantCondLoops);
        int plantCondNum = 0;
        if (numPlantCondLoops > 0) {
            for (int i = 1; i <= idf.size(); ++i) { // find plant/condenser loop
                if (same(idf[i].name, "PlantLoop") || same(idf[i].name, "CondenserLoop")) {
                    ++plantCondNum;
                    plantCondLoops[plantCondNum].loopName = idf[i].alphas[1];
                    plantCondLoops[plantCondNum].loopFluid = idf[i].alphas[2];
                    if (same(idf[i].name, "PlantLoop")) {
                        plantCondLoops[plantCondNum].isPlant = true;
                        plantCondLoops[plantCondNum].setpointNode = idf[i].alphas[5];
                    }
                    if (same(idf[i].name, "CondenserLoop")) plantCondLoops[plantCondNum].isPlant = false;
                    for (int passLoop = 1; passLoop <= 2; ++passLoop) {
                        // Run down supply side first, branchlist then connector list
                        int branchListPtr = 0;
                        int connectorListPtr = 0;
                        if (passLoop == 1) {
                            branchListPtr = 7;
                            connectorListPtr = 8;
                        } else {
                            branchListPtr = 11;
                            connectorListPtr = 12;
                        }
                        for (int n1 = 1; n1 <= idf.size(); ++n1) {
                            if (!same(idf[n1].name, "BranchList")) continue;
                            if (!same(idf[i].alphas[branchListPtr], idf[n1].alphas[1])) continue;
                            // found plant side branch list.  now must traverse each branch
                            for (int n2 = 2; n2 <= idf[n1].alphas.size(); ++n2) { // IDFRecords(Num1)%Alphas(Num2) is branch name
                                for (int n3 = 1; n3 <= idf.size(); ++n3) {
                                    if (!same(idf[n3].name, "Branch")) continue;
                                    if (!same(idf[n1].alphas[n2], idf[n3].alphas[1])) continue;
                                    // found branch.  traverse branch looking for our fluid change items.
                                    for (int bNum = 3; bNum <= idf[n3].alphas.size(); bNum += 5) {
                                        if (!same(idf[n3].alphas[bNum], "Boiler:HotWater") && !same(idf[n3].alphas[bNum], "Boiler:Steam") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:Electric:EIR") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:Electric:ReformulatedEIR") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:Electric") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:Absorption:Indirect") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:Absorption") && !same(idf[n3].alphas[bNum], "Chiller:ConstantCOP") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:EngineDriven") &&
                                            !same(idf[n3].alphas[bNum], "Chiller:CombustionTurbine") &&
                                            !same(idf[n3].alphas[bNum], "ChillerHeater:Absorption:DirectFired")) {
                                            continue;
                                        }
                                        for (int n4 = 1; n4 <= numVFEquipment; ++n4) {
                                            if (!same(vfEquipment[n4].compType, idf[n3].alphas[bNum])) continue;
                                            if (!same(vfEquipment[n4].compName, idf[n3].alphas[bNum + 1])) continue;
                                            if (!same(vfEquipment[n4].outletNodeName, idf[n3].alphas[bNum + 3])) continue;
                                            // Found it
                                            vfEquipment[n4].plantLoopName = plantCondLoops[plantCondNum].loopName;
                                        }
                                    }
                                }
                            }
                        }
                        if (!idf[i].alphas[connectorListPtr].empty()) {
                            for (int n1 = 1; n1 <= idf.size(); ++n1) {
                                if (!same(idf[n1].name, "ConnectorList")) continue;
                                if (!same(idf[i].alphas[connectorListPtr], idf[n1].alphas[1])) continue;
                                // found plant side connector list.  must find connectors and then branch
                                // IDFRecords(Num1)%Alphas(2) is connector type
                                for (int passLoop1 = 1; passLoop1 <= 2; ++passLoop1) {
                                    int cListPtr = 0;
                                    if (passLoop1 == 1) {
                                        cListPtr = 2;
                                    } else {
                                        cListPtr = 4;
                                    }
                                    for (int n2 = 1; n2 <= idf.size(); ++n2) { // IDFRecords(Num1)%Alphas(3) is connector type name
                                        if (!same(idf[n2].name, idf[n1].alphas[cListPtr])) continue;
                                        if (!same(idf[n2].alphas[1], idf[n1].alphas[cListPtr + 1])) continue;
                                        for (int n3 = 2; n3 <= idf[n2].alphas.size(); ++n3) {
                                            for (int n4 = 1; n4 <= idf.size(); ++n4) {
                                                if (!same(idf[n4].name, "Branch")) continue;
                                                if (!same(idf[n2].alphas[n3], idf[n4].alphas[1])) continue;
                                                // found branch.  traverse branch looking for our fluid change items.
                                                for (int bNum = 3; bNum <= idf[n3].alphas.size(); bNum += 5) {
                                                    if (!same(idf[n3].alphas[bNum], "Boiler:HotWater") &&
                                                        !same(idf[n3].alphas[bNum], "Boiler:Steam") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:Electric:EIR") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:Electric:ReformulatedEIR") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:Electric") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:Absorption:Indirect") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:Absorption") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:ConstantCOP") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:EngineDriven") &&
                                                        !same(idf[n3].alphas[bNum], "Chiller:CombustionTurbine") &&
                                                        !same(idf[n3].alphas[bNum], "ChillerHeater:Absorption:DirectFired")) {
                                                        continue;
                                                    }
                                                    for (int n5 = 1; n5 <= numVFEquipment; ++n5) {
                                                        if (!same(vfEquipment[n5].compType, idf[n3].alphas[bNum])) continue;
                                                        if (!same(vfEquipment[n5].compName, idf[n3].alphas[bNum + 1])) continue;
                                                        if (!same(vfEquipment[n4].outletNodeName, idf[n3].alphas[bNum + 3])) continue;
                                                        // Found it
                                                        vfEquipment[n4].plantLoopName = plantCondLoops[plantCondNum].loopName;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        // trim(VFEquipment(Num)%CompName)
        // trim(VFEquipment(Num)%OutletNodeName)
        bool doFluidScan = false;
        numPlantCondLoops = 0;
        int numFluids = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (same(idf[i].name, "COIL:COOLING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION")) {
                if (!same(idf[i].alphas[3], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "COIL:HEATING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION")) {
                if (!same(idf[i].alphas[3], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "FLUIDCOOLER:SINGLESPEED")) {
                if (!same(idf[i].alphas[13], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "FLUIDCOOLER:TWOSPEED")) {
                if (!same(idf[i].alphas[17], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "GROUNDHEATEXCHANGER:POND")) {
                if (!same(idf[i].alphas[4], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "GROUNDHEATEXCHANGER:SURFACE")) {
                if (!same(idf[i].alphas[5], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "HEATEXCHANGER:HYDRONIC")) {
                if (!same(idf[i].alphas[9], "Water")) doFluidScan = true;
                if (!same(idf[i].alphas[10], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "HEATEXCHANGER:PLATE")) {
                if (!same(idf[i].alphas[8], "Water")) doFluidScan = true;
                if (!same(idf[i].alphas[9], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "HEATEXCHANGER:WATERSIDEECONOMIZER")) {
                if (!same(idf[i].alphas[8], "Water")) doFluidScan = true;
                if (!same(idf[i].alphas[9], "Water")) doFluidScan = true;
                ++numFluids;
            }
            if (same(idf[i].name, "PLANTLOOP")) ++numPlantCondLoops;
            if (same(idf[i].name, "CONDENSERLOOP")) ++numPlantCondLoops;
        }
        if (doFluidScan && numPlantCondLoops > 0) {
            List<Component> fluidComponent(numFluids);
            int numFluidComponents = 0;
            for (int i = 1; i <= idf.size(); ++i) {
                if (same(idf[i].name, "COIL:COOLING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[3];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[6];
                }
                if (same(idf[i].name, "COIL:HEATING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[3];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[6];
                }
                if (same(idf[i].name, "FLUIDCOOLER:SINGLESPEED")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[2];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[3];
                }
                if (same(idf[i].name, "FLUIDCOOLER:TWOSPEED")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[2];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[3];
                }
                if (same(idf[i].name, "GROUNDHEATEXCHANGER:POND")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[4];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[2];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[3];
                }
                if (same(idf[i].name, "GROUNDHEATEXCHANGER:SURFACE")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[3];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[4];
                }
                if (same(idf[i].name, "HEATEXCHANGER:HYDRONIC")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[9];
                    fluidComponent[numFluidComponents].fluid2 = idf[i].alphas[10];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[6];
                    fluidComponent[numFluidComponents].inletNode2 = idf[i].alphas[7];
                    fluidComponent[numFluidComponents].outletNode2 = idf[i].alphas[8];
                }
                if (same(idf[i].name, "HEATEXCHANGER:PLATE")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[8];
                    fluidComponent[numFluidComponents].fluid2 = idf[i].alphas[9];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[4];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].inletNode2 = idf[i].alphas[6];
                    fluidComponent[numFluidComponents].outletNode2 = idf[i].alphas[7];
                }
                if (same(idf[i].name, "HEATEXCHANGER:WATERSIDEECONOMIZER")) {
                    ++numFluidComponents;
                    fluidComponent[numFluidComponents].type = upper(idf[i].name);
                    fluidComponent[numFluidComponents].name_ = idf[i].alphas[1];
                    fluidComponent[numFluidComponents].fluid1 = idf[i].alphas[8];
                    fluidComponent[numFluidComponents].fluid2 = idf[i].alphas[9];
                    fluidComponent[numFluidComponents].inletNode1 = idf[i].alphas[4];
                    fluidComponent[numFluidComponents].outletNode1 = idf[i].alphas[5];
                    fluidComponent[numFluidComponents].inletNode2 = idf[i].alphas[6];
                    fluidComponent[numFluidComponents].outletNode2 = idf[i].alphas[7];
                }
            }
            // trim(FluidComponent(Num)%Name)
            for (int i = 1; i <= numPlantCondLoops; ++i) {
                plantCondLoops[i].fluidComponentType.clear();
                plantCondLoops[i].fluidComponentName.clear();
                plantCondLoops[i].fluidChangeName.clear();
                plantCondLoops[i].inletNode.clear();
                plantCondLoops[i].outletNode.clear();
            }
            plantCondNum = 0;
            for (int i = 1; i <= idf.size(); ++i) { // find plant/condenser loop
                if (same(idf[i].name, "PlantLoop") || same(idf[i].name, "CondenserLoop")) {
                    ++plantCondNum;
                    plantCondLoops[plantCondNum].loopName = idf[i].alphas[1];
                    plantCondLoops[plantCondNum].loopFluid = idf[i].alphas[2];
                    if (same(idf[i].name, "PlantLoop")) plantCondLoops[plantCondNum].isPlant = true;
                    if (same(idf[i].name, "CondenserLoop")) plantCondLoops[plantCondNum].isPlant = false;
                    for (int passLoop = 1; passLoop <= 2; ++passLoop) {
                        // Run down supply side first, branchlist then connector list
                        int branchListPtr = 0;
                        int connectorListPtr = 0;
                        if (passLoop == 1) {
                            branchListPtr = 7;
                            connectorListPtr = 8;
                        } else {
                            branchListPtr = 11;
                            connectorListPtr = 12;
                        }
                        for (int n1 = 1; n1 <= idf.size(); ++n1) {
                            if (!same(idf[n1].name, "BranchList")) continue;
                            if (!same(idf[i].alphas[branchListPtr], idf[n1].alphas[1])) continue;
                            // found plant side branch list.  now must traverse each branch
                            for (int n2 = 2; n2 <= idf[n1].alphas.size(); ++n2) { // IDFRecords(Num1)%Alphas(Num2) is branch name
                                for (int n3 = 1; n3 <= idf.size(); ++n3) {
                                    if (!same(idf[n3].name, "Branch")) continue;
                                    if (!same(idf[n1].alphas[n2], idf[n3].alphas[1])) continue;
                                    // found branch.  traverse branch looking for our fluid change items.
                                    for (int bNum = 3; bNum <= idf[n3].alphas.size(); bNum += 5) {
                                        if (same(idf[n3].alphas[bNum], "COIL:COOLING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION") ||
                                            same(idf[n3].alphas[bNum], "COIL:HEATING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION") ||
                                            same(idf[n3].alphas[bNum], "FLUIDCOOLER:SINGLESPEED") ||
                                            same(idf[n3].alphas[bNum], "FLUIDCOOLER:TWOSPEED") ||
                                            same(idf[n3].alphas[bNum], "GROUNDHEATEXCHANGER:POND") ||
                                            same(idf[n3].alphas[bNum], "GROUNDHEATEXCHANGER:SURFACE") ||
                                            same(idf[n3].alphas[bNum], "HEATEXCHANGER:HYDRONIC") ||
                                            same(idf[n3].alphas[bNum], "HEATEXCHANGER:PLATE") ||
                                            same(idf[n3].alphas[bNum], "HEATEXCHANGER:WATERSIDEECONOMIZER")) {
                                            // find item in previous structure
                                            for (int n5 = 1; n5 <= numFluidComponents; ++n5) {
                                                if (!same(idf[n3].alphas[bNum], fluidComponent[n5].type)) continue;
                                                if (!same(idf[n3].alphas[bNum + 1], fluidComponent[n5].name_)) continue;
                                                int fPtr = 0;
                                                if (!same(idf[n3].alphas[bNum], "HEATEXCHANGER:HYDRONIC") &&
                                                    !same(idf[n3].alphas[bNum], "HEATEXCHANGER:PLATE") &&
                                                    !same(idf[n3].alphas[bNum], "HEATEXCHANGER:WATERSIDEECONOMIZER")) {
                                                    if (!same(idf[n3].alphas[bNum + 2], fluidComponent[n5].inletNode1)) continue;
                                                    if (!same(idf[n3].alphas[bNum + 3], fluidComponent[n5].outletNode1)) continue;
                                                    fPtr = 1;
                                                } else {
                                                    if (same(idf[n3].alphas[bNum + 2], fluidComponent[n5].inletNode1) &&
                                                        same(idf[n3].alphas[bNum + 3], fluidComponent[n5].outletNode1)) {
                                                        fPtr = 1;
                                                    } else if (same(idf[n3].alphas[bNum + 2], fluidComponent[n5].inletNode2) &&
                                                               same(idf[n3].alphas[bNum + 3], fluidComponent[n5].outletNode2)) {
                                                        fPtr = 2;
                                                    } else {
                                                        continue;
                                                    }
                                                }
                                                ++plantCondLoops[plantCondNum].numTotalFluids;
                                                plantCondLoops[plantCondNum].fluidComponentType[plantCondLoops[plantCondNum].numTotalFluids] =
                                                    fluidComponent[n5].type;
                                                plantCondLoops[plantCondNum].fluidComponentName[plantCondLoops[plantCondNum].numTotalFluids] =
                                                    fluidComponent[n5].name_;
                                                if (fPtr == 1) {
                                                    plantCondLoops[plantCondNum].fluidChangeName[plantCondLoops[plantCondNum].numTotalFluids] =
                                                        fluidComponent[n5].fluid1;
                                                } else {
                                                    plantCondLoops[plantCondNum].fluidChangeName[plantCondLoops[plantCondNum].numTotalFluids] =
                                                        fluidComponent[n5].fluid2;
                                                }
                                                if (same(idf[n3].alphas[bNum], "FLUIDCOOLER:SINGLESPEED") ||
                                                    same(idf[n3].alphas[bNum], "FLUIDCOOLER:TWOSPEED")) {
                                                    plantCondLoops[plantCondNum].hasFluidCoolers = true;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (!idf[i].alphas[connectorListPtr].empty()) {
                            for (int n1 = 1; n1 <= idf.size(); ++n1) {
                                if (!same(idf[n1].name, "ConnectorList")) continue;
                                if (!same(idf[i].alphas[connectorListPtr], idf[n1].alphas[1])) continue;
                                // found plant side connector list.  must find connectors and then branch
                                // IDFRecords(Num1)%Alphas(2) is connector type
                                for (int passLoop1 = 1; passLoop1 <= 2; ++passLoop1) {
                                    int cListPtr = 0;
                                    if (passLoop1 == 1) {
                                        cListPtr = 2;
                                    } else {
                                        cListPtr = 4;
                                    }
                                    for (int n2 = 1; n2 <= idf.size(); ++n2) { // IDFRecords(Num1)%Alphas(3) is connector type name
                                        if (!same(idf[n2].name, idf[n1].alphas[cListPtr])) continue;
                                        if (!same(idf[n2].alphas[1], idf[n1].alphas[cListPtr + 1])) continue;
                                        for (int n3 = 2; n3 <= idf[n2].alphas.size(); ++n3) {
                                            for (int n4 = 1; n4 <= idf.size(); ++n4) {
                                                if (!same(idf[n4].name, "Branch")) continue;
                                                if (!same(idf[n2].alphas[n3], idf[n4].alphas[1])) continue;
                                                // found branch.  traverse branch looking for our fluid change items.
                                                for (int bNum = 3; bNum <= idf[n3].alphas.size(); bNum += 5) {
                                                    if (same(idf[n3].alphas[bNum], "COIL:COOLING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION") ||
                                                        same(idf[n3].alphas[bNum], "COIL:HEATING:WATERTOAIRHEATPUMP:PARAMETERESTIMATION") ||
                                                        same(idf[n3].alphas[bNum], "FLUIDCOOLER:SINGLESPEED") ||
                                                        same(idf[n3].alphas[bNum], "FLUIDCOOLER:TWOSPEED") ||
                                                        same(idf[n3].alphas[bNum], "GROUNDHEATEXCHANGER:POND") ||
                                                        same(idf[n3].alphas[bNum], "GROUNDHEATEXCHANGER:SURFACE") ||
                                                        same(idf[n3].alphas[bNum], "HEATEXCHANGER:HYDRONIC") ||
                                                        same(idf[n3].alphas[bNum], "HEATEXCHANGER:PLATE") ||
                                                        same(idf[n3].alphas[bNum], "HEATEXCHANGER:WATERSIDEECONOMIZER")) {
                                                        // find item in previous structure
                                                        for (int n5 = 1; n5 <= numFluidComponents; ++n5) {
                                                            if (!same(idf[n3].alphas[bNum], fluidComponent[n5].type)) continue;
                                                            if (!same(idf[n3].alphas[bNum + 1], fluidComponent[n5].name_)) continue;
                                                            int fPtr = 0;
                                                            if (!same(idf[n3].alphas[bNum], "HEATEXCHANGER:HYDRONIC") &&
                                                                !same(idf[n3].alphas[bNum], "HEATEXCHANGER:PLATE") &&
                                                                !same(idf[n3].alphas[bNum], "HEATEXCHANGER:WATERSIDEECONOMIZER")) {
                                                                if (!same(idf[n3].alphas[bNum + 2], fluidComponent[n5].inletNode1)) continue;
                                                                if (!same(idf[n3].alphas[bNum + 3], fluidComponent[n5].outletNode1)) continue;
                                                                fPtr = 1;
                                                            } else {
                                                                if (same(idf[n3].alphas[bNum + 2], fluidComponent[n5].inletNode1) &&
                                                                    same(idf[n3].alphas[bNum + 3], fluidComponent[n5].outletNode1)) {
                                                                    fPtr = 1;
                                                                } else if (same(idf[n3].alphas[bNum + 2], fluidComponent[n5].inletNode2) &&
                                                                           same(idf[n3].alphas[bNum + 3], fluidComponent[n5].outletNode2)) {
                                                                    fPtr = 2;
                                                                } else {
                                                                    continue;
                                                                }
                                                            }
                                                            ++plantCondLoops[plantCondNum].numTotalFluids;
                                                            plantCondLoops[plantCondNum]
                                                                .fluidComponentType[plantCondLoops[plantCondNum].numTotalFluids] =
                                                                fluidComponent[n5].type;
                                                            plantCondLoops[plantCondNum]
                                                                .fluidComponentName[plantCondLoops[plantCondNum].numTotalFluids] =
                                                                fluidComponent[n5].name_;
                                                            if (fPtr == 1) {
                                                                plantCondLoops[plantCondNum]
                                                                    .fluidChangeName[plantCondLoops[plantCondNum].numTotalFluids] =
                                                                    fluidComponent[n5].fluid1;
                                                            } else {
                                                                plantCondLoops[plantCondNum]
                                                                    .fluidChangeName[plantCondLoops[plantCondNum].numTotalFluids] =
                                                                    fluidComponent[n5].fluid2;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            // now scan the plant cond loop for differing fluids.
            for (int n1 = 1; n1 <= numPlantCondLoops; ++n1) {
                bool diffFluidFlag = false;
                bool diffFluidLoopFlag = false;
                Text runningLoopFluidName;
                for (int n2 = 1; n2 <= plantCondLoops[n1].numTotalFluids; ++n2) {
                    if (runningLoopFluidName.empty()) runningLoopFluidName = plantCondLoops[n1].fluidChangeName[n2];
                    if (!same(plantCondLoops[n1].fluidChangeName[n2], plantCondLoops[n1].loopFluid)) diffFluidLoopFlag = true;
                    if (!same(runningLoopFluidName, plantCondLoops[n1].fluidChangeName[n2])) diffFluidFlag = true;
                }
                if (diffFluidLoopFlag) {
                    if (plantCondLoops[n1].isPlant) {
                        message("Warning", "Fluid for PlantLoop=\"" + plantCondLoops[n1].loopName +
                                               "\" is changed due to fluid type of components on the loop. New fluid type will likely be \"" +
                                               runningLoopFluidName + "\"");
                    } else {
                        message("Warning", "Fluid for CondenserLoop=\"" + plantCondLoops[n1].loopName +
                                               "\" is changed due to fluid type of components on the loop. New fluid type will likely be \"" +
                                               runningLoopFluidName + "\"");
                    }
                    plantCondLoops[n1].loopFluid = runningLoopFluidName;
                }
                if (diffFluidFlag) {
                    if (plantCondLoops[n1].isPlant) {
                        message("Warning", "Components on PlantLoop=\"" + plantCondLoops[n1].loopName +
                                               " have differing fluid types. Loop fluid type will be changed to first fluid type encountered.");
                    } else {
                        message("Warning", "Components on CondenserLoop=\"" + plantCondLoops[n1].loopName +
                                               " have differing fluid types. Loop fluid type will be changed to first fluid type encountered.");
                    }
                }
            }
        }
        fanCount = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!same(sub(idf[i].name, 1, 3), "Fan")) continue;
            // note does not include: FanPerformance:NightVentilation but this is not one of the transition fans
            ++fanCount;
        }
        fansInIDF = List<FanData>(fanCount);
        if (fanCount > 0) {
            int xCount = 0;
            for (int i = 1; i <= idf.size(); ++i) {
                if (!same(sub(idf[i].name, 1, 3), "Fan")) continue;
                ++xCount;
                fansInIDF[xCount].fType = idf[i].name;
                fansInIDF[xCount].name_ = idf[i].alphas[1];
            }
        }
    }

    // AirLoopHVAC:UnitaryHeatCool:VAVChangeoverBypass
    void airLoopHVACUnitaryHeatCoolVAVChangeoverBypass()
    {
        out(1, 13) = in(1, 13);
        out[14] = "OutdoorAir:Mixer";
        out(15, nFields + 1) = in(14, nFields);
        ++nFields;
    }

    // AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed
    void airLoopHVACUnitaryHeatPumpAirToAirMultiSpeed()
    {
        copyFields();
        message("Warning",
                " Check the values for heating and cooling speeds for AirloopHVAC:UnitaryHeatPump:AirToAir:Multispeed -  Name=\"" + out[1] + "\"");
        int xCount = static_cast<int>(number(in[26])); // number of speeds for heating.
        if (xCount == 4) {
            out(28, 31) = in(28, 31);
        } else if (xCount == 3) {
            out(28, 30) = in(28, 30);
            out[31] = "";
        } else if (xCount == 2) {
            out(28, 29) = in(28, 29);
            out(30, 31) = "";
        }
        int xcount1 = static_cast<int>(number(in[27])); // number of speeds for cooling.
        if (xCount == 4 && xcount1 == 4) out(32, 35) = in(32, 35);
        if (xcount1 == 4 && in[35].empty()) {
            if (xCount == 2) {
                out(32, 35) = in(30, 33);
                nFields = 35;
            } else if (xCount == 3) {
                out(32, 35) = in(31, 34);
                nFields = 35;
            } else if (xCount == 2) {
                out(32, 35) = in(30, 33);
                nFields = 35;
            }
        }
        if (xcount1 == 3 && in[34].empty()) {
            if (xCount == 2) {
                out(32, 34) = in(30, 32);
                nFields = 34;
            } else if (xCount == 3) {
                out(32, 34) = in(31, 33);
                nFields = 34;
            } else if (xCount == 2) {
                out(32, 34) = in(30, 32);
                nFields = 34;
            }
        }
        if (xcount1 == 2 && in[32].empty()) {
            if (xCount == 2) {
                out(32, 33) = in(30, 31);
                nFields = 33;
            } else if (xCount == 3) {
                out(32, 33) = in(31, 32);
                nFields = 33;
            } else if (xCount == 2) {
                out(32, 33) = in(30, 31);
                nFields = 33;
            }
        }
    }

    // Boiler:HotWater
    void boilerHotWater()
    {
        out(1, 4) = in(1, 4);
        out[5] = "LeavingBoiler";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
        if (nFields < newObject.minFields) {
            out(nFields + 1, newObject.minFields) = "";
            nFields = newObject.minFields;
        }
        write();
        // Check setpoint for variable flow
        int n4 = position(in[1], vfEquipment, &VariableFlowEquipment::compName);
        if (n4 > 0) {
            // Is variable flow, is outlet node already in setpoint manage?
            int n3 = position(vfEquipment[n4].outletNodeName, setpointManagedNodes, &SetpointTemperatureManagedNodes::nodeName);
            if (n3 == 0) { // nope, have to create one
                int n2 = position(vfEquipment[n4].plantLoopName, setpointManagedNodes, &SetpointTemperatureManagedNodes::plantLoopName);
                if (n2 > 0 && !vfEquipment[n4].plantLoopName.empty()) {
                    for (int n1 = 1; n1 <= idf.size(); ++n1) {
                        if (!same(idf[n1].name, setpointManagedNodes[n2].compType)) continue;
                        if (!same(idf[n1].alphas[1], setpointManagedNodes[n2].name_)) continue;
                        // Just duplicate this item
                        become(idf[n1].name);
                        nFields = idf[n1].alphas.size() + idf[n1].numbers.size();
                        out.clear();
                        int na = 0;
                        int nn = 0;
                        for (int arg = 1; arg <= nFields; ++arg) {
                            if (newObject.alpha(arg)) {
                                ++na;
                                out[arg] = idf[n1].alphas[na];
                            } else {
                                ++nn;
                                out[arg] = idf[n1].numbers[nn];
                            }
                        }
                        if (vfEquipment[n4].spNameInsert.empty()) {
                            out[1] = in[1] + " Setpoint Manager";
                        } else {
                            out[1] = in[1] + " " + vfEquipment[n4].spNameInsert + " Setpoint Manager";
                        }
                        out[setpointManagedNodes[n2].nodeNumField] = vfEquipment[n4].outletNodeName;
                    }
                    write();
                } else {
                    message("Warning", "Could not create setpoint manager for VariableFlow Boiler:HotWater=\"" + out[1] + "\"");
                }
            }
        }
        written();
    }

    // Chiller:Electric:EIR
    // Chiller:Electric:ReformulatedEIR
    // Chiller:Electric
    // Chiller:Absorption:Indirect
    // Chiller:Absorption
    // Chiller:ConstantCOP
    // Chiller:EngineDriven
    // Chiller:CombustionTurbine
    // ChillerHeater:Absorption:DirectFired
    void chillerElectricEir()
    {
        copyFields();
        write();
        // Check setpoint for variable flow
        int n4 = position(in[1], vfEquipment, &VariableFlowEquipment::compName);
        if (n4 > 0) {
            // Is variable flow, is outlet node already in setpoint manage?
            int n3 = position(vfEquipment[n4].outletNodeName, setpointManagedNodes, &SetpointTemperatureManagedNodes::nodeName);
            if (n3 == 0) { // nope, have to create one
                int n2 = position(vfEquipment[n4].plantLoopName, setpointManagedNodes, &SetpointTemperatureManagedNodes::plantLoopName);
                if (n2 > 0 && !vfEquipment[n4].plantLoopName.empty()) {
                    for (int n1 = 1; n1 <= idf.size(); ++n1) {
                        if (!same(idf[n1].name, setpointManagedNodes[n2].compType)) continue;
                        if (!same(idf[n1].alphas[1], setpointManagedNodes[n2].name_)) continue;
                        // Just duplicate this item
                        become(idf[n1].name);
                        nFields = idf[n1].alphas.size() + idf[n1].numbers.size();
                        out.clear();
                        int na = 0;
                        int nn = 0;
                        for (int arg = 1; arg <= nFields; ++arg) {
                            if (newObject.alpha(arg)) {
                                ++na;
                                out[arg] = idf[n1].alphas[na];
                            } else {
                                ++nn;
                                out[arg] = idf[n1].numbers[nn];
                            }
                        }
                        if (vfEquipment[n4].spNameInsert.empty()) {
                            out[1] = in[1] + " Setpoint Manager";
                        } else {
                            out[1] = in[1] + " " + vfEquipment[n4].spNameInsert + " Setpoint Manager";
                        }
                        out[setpointManagedNodes[n2].nodeNumField] = vfEquipment[n4].outletNodeName;
                    }
                    write();
                    // chiller heater...
                    if (same(idf[num].name, "CHILLERHEATER:ABSORPTION:DIRECTFIRED")) {
                        ++n4; // next VF Eq is heater
                        n3 = position(vfEquipment[n4].outletNodeName, setpointManagedNodes, &SetpointTemperatureManagedNodes::nodeName);
                        if (n3 == 0) { // nope, have to create one
                            n2 = position(vfEquipment[n4].plantLoopName, setpointManagedNodes, &SetpointTemperatureManagedNodes::plantLoopName);
                            if (n2 > 0 && !vfEquipment[n4].plantLoopName.empty()) {
                                for (int n1 = 1; n1 <= idf.size(); ++n1) {
                                    if (!same(idf[n1].name, setpointManagedNodes[n2].compType)) continue;
                                    if (!same(idf[n1].alphas[1], setpointManagedNodes[n2].name_)) continue;
                                    // Just duplicate this item
                                    become(idf[n1].name);
                                    nFields = idf[n1].alphas.size() + idf[n1].numbers.size();
                                    out.clear();
                                    int na = 0;
                                    int nn = 0;
                                    for (int arg = 1; arg <= nFields; ++arg) {
                                        if (newObject.alpha(arg)) {
                                            ++na;
                                            out[arg] = idf[n1].alphas[na];
                                        } else {
                                            ++nn;
                                            out[arg] = idf[n1].numbers[nn];
                                        }
                                    }
                                    if (vfEquipment[n4].spNameInsert.empty()) {
                                        out[1] = in[1] + " Setpoint Manager";
                                    } else {
                                        out[1] = in[1] + " " + vfEquipment[n4].spNameInsert + " Setpoint Manager";
                                    }
                                    out[setpointManagedNodes[n2].nodeNumField] = vfEquipment[n4].outletNodeName;
                                }
                                write();
                            }
                        }
                    }
                } else {
                    message("Warning", "Could not create setpoint manager for VariableFlow " + objectName + "=\"" + out[1] + "\"");
                }
            }
        }
        written();
    }

    // Coil:Cooling:WaterToAirHeatPump:ParameterEstimation
    void coilCoolingWaterToAirHeatPumpParameterEstimation()
    {
        out(1, 2) = in(1, 2);
        if (!same(in[3], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(3) +
                                   " is not Water.  Check the loop fluid type for Coil:Cooling:WaterToAirHeatPump:ParameterEstimation -  Name=\"" +
                                   out[1] + "\": Fluid=\"" + in[3] + "\"");
        }
        out(3, nFields - 1) = in(4, nFields);
        --nFields;
    }

    // Coil:Heating:WaterToAirHeatPump:ParameterEstimation
    void coilHeatingWaterToAirHeatPumpParameterEstimation()
    {
        out(1, 2) = in(1, 2);
        if (!same(in[3], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(3) +
                                   " is not Water.  Check the loop fluid type for Coil:Heating:WaterToAirHeatPump:ParameterEstimation -  Name=\"" +
                                   out[1] + "\": Fluid=\"" + in[3] + "\"");
        }
        out(3, nFields - 1) = in(4, nFields);
        --nFields;
    }

    // CondenserLoop
    void condenserLoop()
    {
        out[1] = in[1];
        int n1 = 0;
        bool hasfluidcoolers = false;
        for (n1 = 1; n1 <= numPlantCondLoops; ++n1) {
            if (!same(in[1], plantCondLoops[n1].loopName)) continue;
            if (plantCondLoops[n1].isPlant) continue;
            if (!same(plantCondLoops[n1].loopFluid, "Water") && !same(plantCondLoops[n1].loopFluid, "Steam")) {
                out[3] = plantCondLoops[n1].loopFluid;
                out[2] = "UserDefinedFluidType";
            } else {
                out[2] = plantCondLoops[n1].loopFluid;
                out[3] = "";
            }
            hasfluidcoolers = plantCondLoops[n1].hasFluidCoolers;
            break;
        }
        out[4] = in[3];
        if (same(in[4], "AIR") || same(in[4], "GROUND")) {
            out[5] = in[11];
        } else {
            out[5] = in[4];
        }
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
        if (nFields < newObject.minFields) {
            out(nFields + 1, newObject.minFields) = "";
            nFields = newObject.minFields;
        }
        write();
        if (same(in[4], "GROUND")) {
            become("SetpointManager:FollowGroundTemperature");
            out[1] = pad(in[1], 500) + " Ground Control Temperature";
            out[2] = "Temperature";
            out[3] = "Site:GroundTemperature:Deep";
            out[4] = "0";
            out[5] = in[5];
            out[6] = in[6];
            out[7] = in[11];
            nFields = 7;
            write();
        }
        if (same(in[4], "AIR")) {
            if (hasfluidcoolers) {
                become("SetpointManager:FollowOutdoorAirTemperature");
                out[1] = pad(in[1], 500) + " Outdoor Air Drybulb Temperature";
                out[2] = "Temperature";
                out[3] = "OutdoorAirDryBulb";
                out[4] = "0";
                out[5] = in[5];
                out[6] = in[6];
                out[7] = in[11];
                nFields = 7;
                write();
            } else {
                become("SetpointManager:FollowOutdoorAirTemperature");
                out[1] = pad(in[1], 500) + " Outdoor Air Wetbulb Temperature";
                out[2] = "Temperature";
                out[3] = "OutdoorAirWetBulb";
                out[4] = "0";
                out[5] = in[5];
                out[6] = in[6];
                out[7] = in[11];
                nFields = 7;
                write();
            }
        }
        written();
    }

    // Controller:MechanicalVentilation
    void controllerMechanicalVentilation()
    {
        out(1, 2) = in(1, 2);
        out[3] = "No";
        out[4] = in[4];
        if (same(out[4], "VRP")) out[4] = "VentilationRateProcedure";
        if (same(out[4], "IAQP")) out[4] = "IndoorAirQualityProcedure";
        if (same(out[4], "VentilationRateProcedure")) out[3] = "Yes";
        int nargs = nFields;
        int nOut = 5;
        for (int arg = 6; arg <= nargs; arg += 6) {
            out[nOut] = in[arg - 1];
            ++nOut;
            out[nOut] = "CM DSOA " + in[arg - 1];
            ++nOut;
            out[nOut] = in[arg + 2];
            ++nOut;
            out[nOut] = in[arg + 3];
            ++nOut;
            out[nOut] = in[arg + 4];
            ++nOut;
        }
        --nOut;
        if (nOut < newObject.minFields) {
            out(nOut + 1, newObject.minFields) = "";
            nOut = newObject.minFields;
        }
        write(objectName, nOut, out, newObject);
        // create new object DesignSpecification:OutdoorAir
        become("DesignSpecification:OutdoorAir");
        for (int arg = 6; arg <= nargs; arg += 6) {
            out[1] = "CM DSOA " + in[arg - 1];
            out[2] = in[3];
            out[3] = in[arg + 1];
            out[4] = in[arg];
            nOut = 4;
            write(objectName, nOut, out, newObject);
        }
        written();
    }

    // FluidCooler:SingleSpeed
    void fluidCoolerSingleSpeed()
    {
        out(1, 12) = in(1, 12);
        if (nFields >= 13) {
            if (!same(in[13], "Water")) {
                writeLine("! The Plant Fluid Type may have changed.");
                message("Warning", oldObject.name(13) + " is not Water.  Check the loop fluid type for FluidCooler:SingleSpeed -  Name=\"" + out[1] +
                                       "\": Fluid=\"" + in[13] + "\"");
            }
        }
        if (nFields >= 15) out[13] = in[nFields];
        nFields -= 2;
    }

    // FluidCooler:TwoSpeed
    void fluidCoolerTwoSpeed()
    {
        out(1, 16) = in(1, 16);
        if (nFields >= 17) {
            if (!same(in[17], "Water")) {
                writeLine("! The Plant Fluid Type may have changed.");
                message("Warning", oldObject.name(17) + " is not Water.  Check the loop fluid type for FluidCooler:TwoSpeed -  Name=\"" + out[1] +
                                       "\": Fluid=\"" + in[17] + "\"");
            }
        }
        if (nFields >= 19) out[17] = in[nFields];
        nFields -= 2;
    }

    // FluidProperties:GlycolConcentrations
    void fluidPropertiesGlycolConcentrations()
    {
        become("FluidProperties:GlycolConcentration");
        for (int arg = 1; arg <= nFields; arg += 3) {
            out[1] = in[arg];
            if (same(in[arg + 1], "EthyleneGlycol") || same(in[arg + 1], "PropyleneGlycol")) {
                out[2] = in[arg + 1];
                out[3] = "";
            } else {
                out[2] = "UserDefinedGlycolType";
                out[3] = in[arg + 1];
            }
            out[4] = in[arg + 2];
            write(objectName, 4, out, newObject);
        }
        written();
    }

    // FluidProperties:Names
    void fluidPropertiesNames()
    {
        become("FluidProperties:Name");
        for (int arg = 1; arg <= nFields; arg += 2) {
            out[1] = in[arg];
            out[2] = in[arg + 1];
            write(objectName, 2, out, newObject);
        }
        written();
    }

    // GroundHeatExchanger:Pond
    void groundHeatExchangerPond()
    {
        out(1, 3) = in(1, 3);
        if (!same(in[4], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(4) + " is not Water.  Check the loop fluid type for GroundHeatExchanger:Pond -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[4] + "\"");
        }
        out(4, nFields - 2) = in(6, nFields);
        nFields -= 2;
    }

    // GroundHeatExchanger:Surface
    void groundHeatExchangerSurface()
    {
        out(1, 4) = in(1, 4);
        if (!same(in[5], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(5) + " is not Water.  Check the loop fluid type for GroundHeatExchanger:Surface -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[5] + "\"");
        }
        out(5, nFields - 1) = in(6, nFields);
        --nFields;
    }

    // GroundHeatExchanger:Vertical
    void groundHeatExchangerVertical()
    {
        out(1, 9) = in(1, 9);
        out(10, 13) = in(11, 14);
        out(14, nFields - 4) = in(18, nFields);
        nFields -= 4;
        // CASE('BOILER:HOTWATER')
    }

    // HeatExchanger:Hydronic
    void heatExchangerHydronic()
    {
        out(1, 8) = in(1, 8);
        if (!same(in[9], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(9) + " is not Water.  Check the condenser loop fluid type for HeatExchanger:Hydronic -  Name=\"" +
                                   out[1] + "\": Fluid=\"" + in[9] + "\"");
        }
        if (!same(in[10], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(10) + " is not Water.  Check the plant loop fluid type for HeatExchanger:Hydronic -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[10] + "\"");
        }
        out(9, nFields - 2) = in(11, nFields);
        nFields -= 2;
    }

    // HeatExchanger:Plate
    void heatExchangerPlate()
    {
        out(1, 7) = in(1, 7);
        if (!same(in[8], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(8) + " is not Water.  Check the condenser loop fluid type for HeatExchanger:Plate -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[8] + "\"");
        }
        if (!same(in[9], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(9) + " is not Water.  Check the plant loop fluid type for HeatExchanger:Plate -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[9] + "\"");
        }
        out(8, nFields - 2) = in(10, nFields);
        nFields -= 2;
    }

    // HeatExchanger:WatersideEconomizer
    void heatExchangerWatersideEconomizer()
    {
        out(1, 7) = in(1, 7);
        if (!same(in[8], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(8) + " is not Water.  Check the plant loop fluid type for HeatExchanger:Plate -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[8] + "\"");
        }
        if (!same(in[9], "Water")) {
            writeLine("! The Plant Fluid Type may have changed.");
            message("Warning", oldObject.name(9) + " is not Water.  Check the plant loop fluid type for HeatExchanger:Plate -  Name=\"" + out[1] +
                                   "\": Fluid=\"" + in[9] + "\"");
        }
        out(8, nFields - 2) = in(10, nFields);
        nFields -= 2;
    }

    // HVACTemplate:System:Unitary
    void hvacTemplateSystemUnitary()
    {
        out(1, 11) = in(1, 11);
        out[12] = "";
        out(13, 17) = in(12, 16);
        out[18] = "";
        out(19, 29) = in(17, 27);
        out[30] = "";
        out(31, 47) = in(28, 44);
        nFields = 47;
    }

    // HVACTemplate:System:UnitaryHeatPump:AirToAir
    void hvacTemplateSystemUnitaryHeatPumpAirToAir()
    {
        out(1, 14) = in(1, 14);
        out[15] = "";
        out(16, 20) = in(15, 19);
        out[21] = "";
        out(22, 56) = in(20, 54);
        nFields = 56;
    }

    // HVACTemplate:System:VAV
    void hvacTemplateSystemVav()
    {
        out(1, 33) = in(1, 33);
        out[34] = "";
        out(35, 54) = in(34, 53);
        nFields = 54;
    }

    // Pipe:Indoor
    void pipeIndoor()
    {
        out(1, 4) = in(1, 4);
        if (nFields > 5) out(5, nFields - 1) = in(6, nFields);
        --nFields;
    }

    // Pipe:Outdoor
    void pipeOutdoor()
    {
        out(1, 4) = in(1, 4);
        if (nFields > 5) out(5, nFields - 1) = in(6, nFields);
        --nFields;
    }

    // Pipe:Underground
    void pipeUnderground()
    {
        out(1, 4) = in(1, 4);
        if (nFields > 5) out(5, nFields - 1) = in(6, nFields);
        --nFields;
    }

    // PlantLoop
    void plantLoop()
    {
        out[1] = in[1];
        for (int n1 = 1; n1 <= numPlantCondLoops; ++n1) {
            if (!same(in[1], plantCondLoops[n1].loopName)) continue;
            if (!plantCondLoops[n1].isPlant) continue;
            if (!same(plantCondLoops[n1].loopFluid, "Water") && !same(plantCondLoops[n1].loopFluid, "Steam")) {
                out[3] = plantCondLoops[n1].loopFluid;
                out[2] = "UserDefinedFluidType";
            } else {
                out[2] = plantCondLoops[n1].loopFluid;
                out[3] = "";
            }
            break;
        }
        out(4, nFields + 1) = in(3, nFields);
        ++nFields;
    }

    // Sizing:Zone
    void sizingZone()
    {
        out(1, 5) = in(1, 5);
        out[6] = "SZ DSOA " + in[1];
        out(7, nFields - 3) = in(10, nFields);
        nFields -= 3;
        if (nFields < newObject.minFields) {
            out(nFields + 1, newObject.minFields) = "";
            nFields = newObject.minFields;
        }
        write();
        // create new object DesignSpecifications:OutdoorAir
        become("DesignSpecification:OutdoorAir");
        out[1] = out[6];
        out[2] = in[6];
        out(3, 5) = in(7, 9);
        nFields = 5;
        write();
        written();
    }

    // Zone
    void zone()
    {
        if (nFields > 9) {
            out(1, 9) = in(1, 9);
            out[10] = "autocalculate";
            out(11, nFields + 1) = in(10, nFields);
            ++nFields;
        } else {
            copyFields();
        }
    }

    // ZoneHVAC:FourPipeFanCoil
    void zoneHVACFourPipeFanCoil()
    {
        out(1, 10) = in(1, 10);
        out[11] = "OutdoorAir:Mixer";
        out[12] = in[13];
        if (fanCount > 0) {
            int xCount = position(in[14], fansInIDF, &FanData::name_);
            if (xCount > 0) {
                out[13] = fansInIDF[xCount].fType;
            } else {
                out[13] = "invalid fan type";
            }
        } else {
            out[13] = "invalid fan type";
        }
        out[14] = in[14];
        out[15] = in[23];
        out(16, 19) = in(15, 18);
        out[20] = "Coil:Heating:Water";
        out(21, 24) = in(19, 22);
        nFields = 24;
    }

    // ZoneHVAC:IdealLoadsAirSystem
    void zoneHVACIdealLoadsAirSystem()
    {
        // min-fields = 12
        out[1] = in[1];
        out[2] = "";
        out[3] = in[2];
        out[4] = "";
        out(5, 8) = in(3, 6);
        if (same(in[7], "Limit")) {
            out[9] = "LimitFlowRate";
        } else {
            out[9] = in[7];
        }
        out[10] = in[8];
        out[11] = "";
        if (same(in[9], "Limit")) {
            out[12] = "LimitFlowRate";
        } else {
            out[12] = in[9];
        }
        out[13] = in[10];
        out[14] = "";
        if (nFields >= 13) {
            out[15] = in[13];
        } else {
            out[15] = "";
        }
        if (nFields >= 14) {
            out[16] = in[14];
        } else {
            out[16] = "";
        }
        out[17] = "ConstantSupplyHumidityRatio";
        out[18] = "";
        out[19] = "ConstantSupplyHumidityRatio";
        out(20, 26) = "";
        if (same(in[11], "OutdoorAir")) {
            out[20] = out[1] + " DSOA";
            out[21] = out[1] + " Outdoor Air Inlet Node";
            nFields = 26;
            write();
            // Get DSOA object def
            become("DesignSpecification:OutdoorAir");
            out[1] = out[20];
            out[2] = "Flow/Zone";
            out(3, 4) = "";
            out[5] = in[12];
            out(6, 7) = "";
            nFields = 7;
            write();
            // Make Outdoor Air node def
            become("OutdoorAir:Node");
            out[1] = out[21];
            out[2] = "-1";
            nFields = 2;
            write();
        } else {
            nFields = 26;
            write();
        }
        written();
    }

    // ZoneHVAC:PackagedTerminalAirConditioner
    void zoneHVACPackagedTerminalAirConditioner()
    {
        out(1, 4) = in(1, 4);
        out[5] = "OutdoorAir:Mixer";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // ZoneHVAC:PackagedTerminalHeatPump
    void zoneHVACPackagedTerminalHeatPump()
    {
        out(1, 4) = in(1, 4);
        out[5] = "OutdoorAir:Mixer";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // ZoneHVAC:UnitHeater
    void zoneHVACUnitHeater()
    {
        out(1, 4) = in(1, 4);
        if (fanCount > 0) {
            int xCount = position(in[5], fansInIDF, &FanData::name_);
            if (xCount > 0) {
                out[5] = fansInIDF[xCount].fType;
            } else {
                out[5] = "invalid fan type";
            }
        } else {
            out[5] = "invalid fan type";
        }
        out(6, 8) = in(5, 7);
        if (nFields >= 13) {
            out(9, 12) = in(9, 12);
        } else {
            out(9, nFields) = in(9, nFields);
        }
        if (nFields >= 15) {
            out(13, 14) = in(14, 15);
        } else {
            out(13, nFields - 1) = in(14, nFields);
        }
        nFields = std::min(nFields, 14);
    }

    // ZoneHVAC:UnitVentilator
    void zoneHVACUnitVentilator()
    {
        out(1, 10) = in(1, 10);
        out(11, 13) = in(12, 14);
        if (fanCount > 0) {
            int xCount = position(in[15], fansInIDF, &FanData::name_);
            if (xCount > 0) {
                out[14] = fansInIDF[xCount].fType;
            } else {
                out[14] = "invalid fan type";
            }
        } else {
            out[14] = "invalid fan type";
        }
        if (nFields >= 19) {
            out(15, 18) = in(15, 18);
        } else {
            out(15, nFields) = in(15, nFields);
        }
        if (nFields >= 23) {
            out(19, 21) = in(20, 22);
        } else {
            out(19, nFields) = in(20, nFields);
        }
        if (nFields >= 25) out(22, 23) = in(24, 25);
        nFields = std::min(nFields, 23);
    }

    // ZoneHVAC:WaterToAirHeatPump
    void zoneHVACWaterToAirHeatPump()
    {
        out(1, 4) = in(1, 4);
        out[5] = "OutdoorAir:Mixer";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // ZoneHVAC:WindowAirConditioner
    void zoneHVACWindowAirConditioner()
    {
        out(1, 6) = in(1, 6);
        out[7] = "OutdoorAir:Mixer";
        out[8] = in[9];
        if (fanCount > 0) {
            int xCount = position(in[10], fansInIDF, &FanData::name_);
            if (xCount > 0) {
                out[9] = fansInIDF[xCount].fType;
            } else {
                out[9] = "invalid fan type";
            }
        } else {
            out[9] = "invalid fan type";
        }
        out[10] = in[10];
        out[11] = in[15];
        out(12, 15) = in(11, 14);
        if (nFields > 15) out[16] = in[16];
    }
};

} // namespace

std::unique_ptr<Transition> makeV6_0_0_to_V7_0_0() { return std::make_unique<V6_0_0_to_V7_0_0>(); }
