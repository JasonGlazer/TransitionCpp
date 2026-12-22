// EnergyPlus 2.2.0 to 3.0.0
#include "../core/Transition.h"
#include "../core/EmbeddedFiles.h"
#include "PlantLoopConnection.h"

namespace {

class V2_2_0_to_V3_0_0 final : public PlantLoopConnectionTransition
{
    using This = V2_2_0_to_V3_0_0;

public:
    V2_2_0_to_V3_0_0() : PlantLoopConnectionTransition("2.2.0", "3.0.0")
    {
        on("AIR CONDITIONER:WINDOW:CYCLING", &This::airConditionerWindowCycling);
        on("AIR DISTRIBUTION UNIT", &This::airDistributionUnit);
        on("AIR LOOP EQUIPMENT LIST", &This::airLoopEquipmentList);
        on("AIRFLOWNETWORK SIMULATION", &This::airflownetworkSimulation);
        on("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT COIL", &This::airflownetworkDistributionComponentCoil);
        on("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT CONSTANT VOLUME FAN", &This::airflownetworkDistributionComponentConstantVolumeFan);
        on("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT TERMINAL UNIT", &This::airflownetworkDistributionComponentTerminalUnit);
        on("AIRFLOWNETWORK:DISTRIBUTION:NODE", &This::airflownetworkDistributionNode);
        on("AIRFLOWNETWORK:MULTIZONE:COMPONENT DETAILED OPENING", &This::airflownetworkMultizoneComponentDetailedOpening);
        on("AIRFLOWNETWORK:MULTIZONE:SURFACE", &This::airflownetworkMultizoneSurface);
        on("AIRFLOWNETWORK:MULTIZONE:ZONE", &This::airflownetworkMultizoneZone);
        on("BOILER:SIMPLE", &This::boilerSimple);
        on("BRANCH", &This::branch);
        on("CASE:REFRIGERATED", &This::caseRefrigerated);
        on("CHILLER:ABSORPTION", &This::chillerAbsorption);
        on("CHILLER:COMBUSTION TURBINE", &This::chillerCombustionTurbine);
        on("CHILLER:CONST COP", &This::chillerConstCop);
        on("CHILLER:DIRECT FIRED ABSORPTION", &This::chillerDirectFiredAbsorption);
        on("CHILLER:ELECTRIC", &This::chillerElectric);
        on("CHILLER:ELECTRIC:EIR", &This::chillerElectricEir);
        on("CHILLER:ENGINEDRIVEN", &This::chillerEnginedriven);
        on("CHILLER:SPARK:ECHILLER", &This::chillerSparkEchiller);
        on("COIL:Desuperheater:Heating", &This::coilDesuperheaterHeating);
        on("COIL:DX:CoolingBypassFactorEmpirical", &This::coilDxCoolingBypassFactorEmpirical);
        on("COIL:DX:CoolingHeatExchangerAssisted", &This::coilDxCoolingHeatExchangerAssisted);
        on("COIL:DX:HeatingEmpirical", &This::coilDxHeatingEmpirical);
        on("COIL:DX:HEATPUMPWATERHEATER", &This::coilDxHeatpumpwaterheater);
        on("COIL:DX:MultiMode:CoolingEmpirical", &This::coilDxMultiModeCoolingEmpirical);
        on("Coil:DX:MultiSpeed:Cooling", &This::coilDxMultiSpeedCooling);
        on("COIL:DX:MultiSpeed:CoolingEmpirical", &This::coilDxMultiSpeedCoolingEmpirical);
        on("COIL:DX:MULTISPEED:HEATING", &This::coilDxMultispeedHeating);
        on("COIL:Steam:AirHeating", &This::coilSteamAirHeating);
        on("COIL:Water:Cooling", &This::coilWaterCooling);
        on("COIL:Water:CoolingHeatExchangerAssisted", &This::coilWaterCoolingHeatExchangerAssisted);
        on("COIL:Water:DesuperheaterHeating", &This::coilWaterDesuperheaterHeating);
        on("COIL:Water:SimpleHeating", &This::coilWaterSimpleHeating);
        on("CoilPerformance:DX:CoolingBypassFactorEmpirical", &This::coilPerformanceDxCoolingBypassFactorEmpirical);
        on("COMPACT HVAC:PLANT:BOILER", &This::compactHvacPlantBoiler);
        on("COMPACT HVAC:PLANT:CHILLED WATER LOOP", &This::compactHvacPlantChilledWaterLoop);
        on("COMPACT HVAC:PLANT:CHILLER", &This::compactHvacPlantChiller);
        on("COMPACT HVAC:PLANT:HOT WATER LOOP", &This::compactHvacPlantHotWaterLoop);
        on("COMPACT HVAC:PLANT:TOWER", &This::compactHvacPlantTower);
        on("COMPACT HVAC:SYSTEM:UNITARY", &This::compactHvacSystemUnitary);
        on("COMPACT HVAC:SYSTEM:VAV", &This::compactHvacSystemVav);
        on("COMPACT HVAC:ZONE:FAN COIL", &This::compactHvacZoneFanCoil);
        on("COMPACT HVAC:ZONE:PTAC", &This::compactHvacZonePtac);
        on("COMPACT HVAC:ZONE:PTHP", &This::compactHvacZonePthp);
        on("COMPACT HVAC:ZONE:UNITARY", &This::compactHvacZoneUnitary);
        on("COMPACT HVAC:ZONE:VAV", &This::compactHvacZoneVav);
        on("COMPACT HVAC:ZONE:VAV:FAN POWERED", &This::compactHvacZoneVavFanPowered);
        on("COMPONENT SETPOINT BASED OPERATION", &This::componentSetpointBasedOperation);
        on("COMPRESSOR RACK:REFRIGERATED CASE", &This::compressorRackRefrigeratedCase);
        on("CONDENSER EQUIPMENT LIST", &This::condenserEquipmentList);
        on("CONDENSER LOOP", &This::condenserLoop);
        on("CONDENSER OPERATION SCHEMES", &This::condenserOperationSchemes);
        on("CONNECTOR LIST", &This::connectorList);
        on("CONTROLLER LIST", &This::controllerList);
        on("CONTROLLER:OUTSIDE AIR", &This::controllerOutsideAir);
        on("CONTROLLER:SIMPLE", &This::controllerSimple);
        on("CONTROLLER:STAND ALONE ERV", &This::controllerStandAloneErv);
        on("ConvectionCoefficients", &This::convectionCoefficients);
        on("ConvectionCoefficients:MultipleSurface", &This::convectionCoefficientsMultipleSurface);
        on("COOLING TOWER:SINGLE SPEED", &This::coolingTowerSingleSpeed);
        on("COOLING TOWER:TWO SPEED", &This::coolingTowerTwoSpeed);
        on("COOLING TOWER:VARIABLE SPEED", &This::coolingTowerVariableSpeed);
        on("CROSS MIXING", &This::crossMixing);
        on("Daylighting:Illuminance Map:Style", &This::daylightingIlluminanceMapStyle);
        on("DEMAND MANAGER LIST", &This::demandManagerList);
        on("DEMAND MANAGER:ELECTRIC EQUIPMENT", &This::demandManagerElectricEquipment);
        on("DEMAND MANAGER:EXTERIOR LIGHTS", &This::demandManagerExteriorLights);
        on("DEMAND MANAGER:LIGHTS", &This::demandManagerLights);
        on("DEMAND MANAGER:THERMOSTATS", &This::demandManagerThermostats);
        on("DESICCANT DEHUMIDIFIER", &This::desiccantDehumidifier);
        on("DESICCANT DEHUMIDIFIER:SOLID", &This::desiccantDehumidifierSolid);
        on("DesignDay", &This::designDay);
        on("DXSystem:AirLoop", &This::dxSystemAirLoop);
        on("EARTHTUBE", &This::earthtube);
        on("Economics:Component Cost:Line Item", &This::economicsComponentCostLineItem);
        on("Economics:Tariff", &This::economicsTariff);
        on("ELECTRIC EQUIPMENT", &This::electricEquipment);
        on("ELECTRIC LOAD CENTER:DISTRIBUTION", &This::electricLoadCenterDistribution);
        on("ELECTRIC LOAD CENTER:GENERATORS", &This::electricLoadCenterGenerators);
        on("ExteriorFuelEquipment", &This::exteriorFuelEquipment);
        on("ExteriorLights", &This::exteriorLights);
        on("FAN COIL UNIT:4 PIPE", &This::fanCoilUnit4Pipe);
        on("FluidNames", &This::fluidNames);
        on("FluidPropertyConcentration", &This::fluidPropertyConcentration);
        on("FluidPropertySaturated", &This::fluidPropertySaturated);
        on("FluidPropertySuperheated", &This::fluidPropertySuperheated);
        on("FURNACE:HEATCOOL", &This::furnaceHeatcool);
        on("FURNACE:HEATONLY", &This::furnaceHeatonly);
        on("GAS EQUIPMENT", &This::gasEquipment);
        on("GENERATOR:FUEL CELL:AIR SUPPLY", &This::generatorFuelCellAirSupply);
        on("GENERATOR:FUEL CELL:AUXILIARY HEATER", &This::generatorFuelCellAuxiliaryHeater);
        on("GENERATOR:FUEL CELL:ELECTRICAL STORAGE", &This::generatorFuelCellElectricalStorage);
        on("GENERATOR:FUEL CELL:EXHAUST GAS TO WATER HEAT EXCHANGER", &This::generatorFuelCellExhaustGasToWaterHeatExchanger);
        on("GENERATOR:FUEL CELL:POWER MODULE", &This::generatorFuelCellPowerModule);
        on("GENERATOR:FUEL CELL:WATER SUPPLY", &This::generatorFuelCellWaterSupply);
        on("GENERATOR:FUEL SUPPLY", &This::generatorFuelSupply);
        on("GENERATOR:MICRO CHP:NON NORMALIZED PARAMETERS", &This::generatorMicroChpNonNormalizedParameters);
        on("GENERATOR:MICROTURBINE", &This::generatorMicroturbine);
        on("GENERATOR:PV:EQUIVALENT ONE-DIODE", &This::generatorPvEquivalentOneDiode);
        on("GENERATOR:PV:SANDIA", &This::generatorPvSandia);
        on("GENERATOR:PV:SIMPLE", &This::generatorPvSimple);
        on("GROUND HEAT EXCHANGER:SURFACE", &This::groundHeatExchangerSurface);
        on("GROUNDWATER WELL", &This::groundwaterWell);
        on("HEADERED PUMPS:SIMPLE:CONSTANT SPEED", &This::headeredPumpsSimpleConstantSpeed);
        on("HEADERED PUMPS:SIMPLE:VARIABLE SPEED", &This::headeredPumpsSimpleVariableSpeed);
        on("HEAT EXCHANGER:AIR TO AIR:FLAT PLATE", &This::heatExchangerAirToAirFlatPlate);
        on("HEAT EXCHANGER:AIR TO AIR:GENERIC", &This::heatExchangerAirToAirGeneric);
        on("HEAT EXCHANGER:DESICCANT:BALANCEDFLOW", &This::heatExchangerDesiccantBalancedflow);
        on("HEAT EXCHANGER:HYDRONIC:FREE COOLING", &This::heatExchangerHydronicFreeCooling);
        on("HEAT EXCHANGER:PLATE:FREE COOLING", &This::heatExchangerPlateFreeCooling);
        on("HEAT EXCHANGER:WATERSIDE ECONOMIZER", &This::heatExchangerWatersideEconomizer);
        on("HEAT PUMP:WATER HEATER", &This::heatPumpWaterHeater);
        on("HIGH TEMP RADIANT SYSTEM", &This::highTempRadiantSystem);
        on("HOT WATER EQUIPMENT", &This::hotWaterEquipment);
        on("INFILTRATION", &This::infiltration);
        on("LIGHTS", &This::lights);
        on("LOW TEMP RADIANT SYSTEM:CONSTANT FLOW", &This::lowTempRadiantSystemConstantFlow);
        on("LOW TEMP RADIANT SYSTEM:ELECTRIC", &This::lowTempRadiantSystemElectric);
        on("LOW TEMP RADIANT SYSTEM:HYDRONIC", &This::lowTempRadiantSystemHydronic);
        on("MATERIAL:WINDOWBLIND", &This::materialWindowblind);
        on("MATERIAL:WINDOWSCREEN", &This::materialWindowscreen);
        on("MIXING", &This::mixing);
        on("MovableInsulation", &This::movableInsulation);
        on("OTHER EQUIPMENT", &This::otherEquipment);
        on("OtherSideConditionsModel", &This::otherSideConditionsModel);
        on("OUTDOOR DEWPOINT TEMPERATURE DIFFERENCE BASED OPERATION", &This::outdoorDewpointTemperatureDifferenceBasedOperation);
        on("OUTDOOR DRYBULB TEMPERATURE DIFFERENCE BASED OPERATION", &This::outdoorDrybulbTemperatureDifferenceBasedOperation);
        on("OUTDOOR WETBULB TEMPERATURE DIFFERENCE BASED OPERATION", &This::outdoorWetbulbTemperatureDifferenceBasedOperation);
        on("PACKAGEDTERMINAL:AIRCONDITIONER", &This::packagedterminalAirconditioner);
        on("PACKAGEDTERMINAL:HEATPUMP:AIRTOAIR", &This::packagedterminalHeatpumpAirtoair);
        on("PEOPLE", &This::people);
        on("PIPE:INTERIOR", &This::pipeInterior);
        on("PLANT EQUIPMENT LIST", &This::plantEquipmentList);
        on("PLANT LOOP", &This::plantLoop);
        on("PLANT OPERATION SCHEMES", &This::plantOperationSchemes);
        on("PLANT SIZING", &This::plantSizing);
        on("Preprocessor Message", &This::preprocessorMessage);
        on("PUMP:CONSTANT SPEED", &This::pumpConstantSpeed);
        on("PUMP:VARIABLE SPEED", &This::pumpVariableSpeed);
        on("PURCHASED AIR", &This::purchasedAir);
        on("PV MODULE:SANDIA PARAMETERS", &This::pvModuleSandiaParameters);
        on("RAINWATER COLLECTOR", &This::rainwaterCollector);
        on("Report", &This::report);
        on("Report Cumulative Meter", &This::reportMeter);
        on("Report Cumulative MeterFileOnly", &This::reportMeter);
        on("Report Environmental Impact Factors", &This::reportEnvironmentalImpactFactors);
        on("Report Meter", &This::reportMeter);
        on("Report MeterFileOnly", &This::reportMeter);
        on("Report Variable", &This::reportVariable);
        on("Report:SurfaceColorScheme", &This::reportSurfaceColorScheme);
        on("Report:Table:Monthly", &This::reportTableMonthly);
        on("Report:Table:Predefined", &This::reportTablePredefined);
        on("Report:Table:Style", &This::reportTableStyle);
        on("Report:Table:TimeBins", &This::reportTableTimeBins);
        on("ROOF IRRIGATION", &This::roofIrrigation);
        on("ROOMAIR MODEL", &This::roomairModel);
        on("ROOMAIR NODE", &This::roomairNode);
        on("ROOMAIR TEMPERATURE PATTERN:TWO GRADIENT INTERPOLATION", &This::roomairTemperaturePatternTwoGradientInterpolation);
        on("RunPeriod:DesignSelectionFromWeatherFile", &This::runPeriodDesignSelectionFromWeatherFile);
        on("ScheduleType", &This::scheduleType);
        on("SET POINT MANAGER:COLDEST", &This::setPointManagerColdest);
        on("SET POINT MANAGER:MIXED AIR", &This::setPointManagerMixedAir);
        on("SET POINT MANAGER:OUTSIDE AIR", &This::setPointManagerOutsideAir);
        on("SET POINT MANAGER:OUTSIDE AIR PRETREAT", &This::setPointManagerOutsideAirPretreat);
        on("SET POINT MANAGER:RETURN AIR BYPASS FLOW", &This::setPointManagerReturnAirBypassFlow);
        on("SET POINT MANAGER:SCHEDULED", &This::setPointManagerScheduled);
        on("SET POINT MANAGER:SCHEDULED:DUALSETPOINT", &This::setPointManagerScheduledDualsetpoint);
        on("SET POINT MANAGER:SINGLE ZONE COOLING", &This::setPointManagerSingleZoneCooling);
        on("SET POINT MANAGER:SINGLE ZONE HEATING", &This::setPointManagerSingleZoneHeating);
        on("SET POINT MANAGER:SINGLE ZONE REHEAT", &This::setPointManagerSingleZoneReheat);
        on("SET POINT MANAGER:WARMEST", &This::setPointManagerWarmest);
        on("SET POINT MANAGER:WARMEST TEMP FLOW", &This::setPointManagerWarmestTempFlow);
        on("SINGLE DUCT:CONST VOLUME:4 PIPE INDUC", &This::singleDuctConstVolume4PipeInduc);
        on("SINGLE DUCT:CONST VOLUME:REHEAT", &This::singleDuctConstVolumeReheat);
        on("SINGLE DUCT:PARALLEL PIU:REHEAT", &This::singleDuctParallelPiuReheat);
        on("SINGLE DUCT:SERIES PIU:REHEAT", &This::singleDuctSeriesPiuReheat);
        on("SINGLE DUCT:VAV:REHEAT", &This::singleDuctVavReheat);
        on("SINGLE DUCT:VAV:REHEAT:VS FAN", &This::singleDuctVavReheatVsFan);
        on("SINGLE DUCT:VAVHEATANDCOOL:REHEAT", &This::singleDuctVavheatandcoolReheat);
        on("SITE PRECIPITATION", &This::sitePrecipitation);
        on("Sizing:Output:Style", &This::sizingOutputStyle);
        on("SOLAR COLLECTOR PARAMETERS:FLAT PLATE", &This::solarCollectorParametersFlatPlate);
        on("SOLAR COLLECTOR:UNGLAZED TRANSPIRED", &This::solarCollectorUnglazedTranspired);
        on("SOLUTION ALGORITHM", &This::solutionAlgorithm);
        on("STEAM EQUIPMENT", &This::steamEquipment);
        on("Surface:HeatTransfer", &This::surfaceHeatTransfer);
        on("Surface:HeatTransfer:Sub", &This::surfaceHeatTransferSub);
        on("SurfaceGeometry", &This::surfaceGeometry);
        on("SYSTEM AVAILABILITY MANAGER LIST", &This::systemAvailabilityManagerList);
        on("SYSTEM AVAILABILITY MANAGER:NIGHT CYCLE", &This::systemAvailabilityManagerNightCycle);
        on("SYSTEM SIZING", &This::systemSizing);
        on("THERMAL STORAGE:ICE:DETAILED", &This::thermalStorageIceDetailed);
        on("THERMAL STORAGE:ICE:SIMPLE", &This::thermalStorageIceSimple);
        on("UCSD CROSS VENTILATION MODEL CONTROLS", &This::ucsdCrossVentilationModelControls);
        on("UCSD UFAD EXTERIOR MODEL CONTROLS", &This::ucsdUfadExteriorModelControls);
        on("UCSD UFAD INTERIOR MODEL CONTROLS", &This::ucsdUfadInteriorModelControls);
        on("UNIT HEATER", &This::unitHeater);
        on("UNIT VENTILATOR", &This::unitVentilator);
        on("UNITARYSYSTEM:HEATCOOL", &This::unitarysystemHeatcool);
        on("UNITARYSYSTEM:HEATONLY", &This::unitarysystemHeatonly);
        on("UNITARYSYSTEM:HEATPUMP:AIRTOAIR", &This::unitarysystemHeatpumpAirtoair);
        on("UnitarySystem:HeatPump:WaterToAir", &This::unitarySystemHeatPumpWaterToAir);
        on("UNITARYSYSTEM:MULTISPEEDHEATPUMP:AIRTOAIR", &This::unitarysystemMultispeedheatpumpAirtoair);
        on("UNITARYSYSTEM:VAV:CHANGEOVERBYPASS", &This::unitarysystemVavChangeoverbypass);
        on("VENTILATION", &This::ventilation);
        on("WATER HEATER:MIXED", &This::waterHeaterMixed);
        on("WATER HEATER:SIZING", &This::waterHeaterSizing);
        on("WATER HEATER:STRATIFIED", &This::waterHeaterStratified);
        on("WATER MAINS TEMPERATURES", &This::waterMainsTemperatures);
        on("WATER STORAGE TANK", &This::waterStorageTank);
        on("WATER USE CONNECTIONS", &This::waterUseConnections);
        on("WindowGapAirflowControl", &This::windowGapAirflowControl);
        on("WindowShadingControl", &This::windowShadingControl);
        on("ZONE CONTROL:THERMAL COMFORT", &This::zoneControlThermalComfort);
        on("ZONE CONTROL:THERMOSTATIC", &This::zoneControlThermostatic);
        on("ZONE CONTROL:THERMOSTATIC:OPERATIVE TEMPERATURE", &This::zoneControlThermostaticOperativeTemperature);
        on("ZONE EQUIPMENT LIST", &This::zoneEquipmentList);
        on("ZONE RETURN AIR PATH", &This::zoneReturnAirPath);
        on("ZONE SIZING", &This::zoneSizing);
        on("ZONE SUPPLY AIR PATH", &This::zoneSupplyAirPath);

        rename("AIR PRIMARY LOOP", "AirLoopHVAC");
        rename("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT CONSTANT PRESSURE DROP", "AirflowNetwork:Distribution:Component:ConstantPressureDrop");
        rename("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT DUCT", "AirflowNetwork:Distribution:Component:Duct");
        rename("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT LEAK", "AirflowNetwork:Distribution:Component:Leak");
        rename("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT LEAKAGE RATIO", "AirflowNetwork:Distribution:Component:LeakageRatio");
        rename("AIRFLOWNETWORK:DISTRIBUTION:LINKAGE", "AirflowNetwork:Distribution:Linkage");
        rename("AIRFLOWNETWORK:MULTIZONE:COMPONENT SIMPLE OPENING", "AirflowNetwork:MultiZone:Component:SimpleOpening");
        rename("AIRFLOWNETWORK:MULTIZONE:COMPONENT ZONE EXHAUST FAN", "AirflowNetwork:MultiZone:Component:ZoneExhaustFan");
        rename("AIRFLOWNETWORK:MULTIZONE:EXTERNAL NODE", "AirflowNetwork:MultiZone:ExternalNode");
        rename("AIRFLOWNETWORK:MULTIZONE:REFERENCE CRACK CONDITIONS", "AirflowNetwork:MultiZone:ReferenceCrackConditions");
        rename("AIRFLOWNETWORK:MULTIZONE:SITE WIND CONDITIONS", "AirflowNetwork:MultiZone:SiteWindConditions");
        rename("AIRFLOWNETWORK:MULTIZONE:SURFACE CRACK DATA", "AirflowNetwork:MultiZone:Surface:Crack");
        rename("AIRFLOWNETWORK:MULTIZONE:SURFACE EFFECTIVE LEAKAGE AREA", "AirflowNetwork:MultiZone:Surface:EffectiveLeakageArea");
        rename("AIRFLOWNETWORK:MULTIZONE:WIND PRESSURE COEFFICIENT ARRAY", "AirflowNetwork:MultiZone:WindPressureCoefficientArray");
        rename("AIRFLOWNETWORK:MULTIZONE:WIND PRESSURE COEFFICIENT VALUES", "AirflowNetwork:MultiZone:WindPressureCoefficientValues");
        rename("AngleFactorList", "ComfortViewFactorAngles");
        rename("BASEBOARD HEAT", "ZoneBaseboard:OutdoorTemperatureControlled");
        rename("BASEBOARD HEATER:ELECTRIC:Convective", "ZoneHVAC:Baseboard:Convective:Electric");
        rename("BASEBOARD HEATER:Water:Convective", "ZoneHVAC:Baseboard:Convective:Water");
        rename("BOILER:SPARK:SBOILER", "Boiler:HotWater:SPARK");
        rename("BOILER:STEAM", "Boiler:Steam");
        rename("BRANCH LIST", "BranchList");
        rename("BUILDING", "Building");
        rename("CHILLER:ELECTRIC:REFORMULATEDEIR", "Chiller:Electric:ReformulatedEIR");
        rename("COIL:Electric:Heating", "Coil:Heating:Electric");
        rename("COIL:Gas:Heating", "Coil:Heating:Gas");
        rename("COIL:Water:DetailedFlatCooling", "Coil:Cooling:Water:DetailedGeometry");
        rename("COIL:WaterToAirHP:EquationFit:Cooling", "Coil:Cooling:WaterToAirHeatPump:EquationFit");
        rename("COIL:WaterToAirHP:EquationFit:Heating", "Coil:Heating:WaterToAirHeatPump:EquationFit");
        rename("COIL:WaterToAirHP:ParameterEstimation:Cooling", "Coil:Cooling:WaterToAirHeatPump:ParameterEstimation");
        rename("COIL:WaterToAirHP:ParameterEstimation:Heating", "Coil:Heating:WaterToAirHeatPump:ParameterEstimation");
        rename("COMPACT HVAC:THERMOSTAT", "HVACTemplate:Thermostat");
        rename("COMPACT HVAC:ZONE:PURCHASED AIR", "HVACTemplate:Zone:IdealLoadsAirSystem");
        rename("CONNECTION COMPONENT:PLANTLOOP", "PlantLoopConnection");
        rename("CONNECTION COMPONENT:PLANTLOOP:CONTROLLED", "PlantLoopConnection:Controlled");
        rename("CONSTRUCTION", "Construction");
        rename("CONSTRUCTION FROM WINDOW5 DATA FILE", "Construction:WindowDataFile");
        rename("CONSTRUCTION WITH INTERNAL SOURCE", "Construction:InternalSource");
        rename("CONTROLLED ZONE EQUIP CONFIGURATION", "ZoneHVAC:EquipmentConnections");
        rename("COOLING LOAD RANGE BASED OPERATION", "PlantEquipmentOperation:CoolingLoad");
        rename("COOLING TOWER:VARIABLE SPEED:COOLTOOLS MODEL COEFFICIENTS", "CoolingTowerPerformance:CoolTools");
        rename("COOLING TOWER:VARIABLE SPEED:YORKCALC MODEL COEFFICIENTS", "CoolingTowerPerformance:YorkCalc");
        rename("CURVE:BICUBIC", "Curve:Bicubic");
        rename("CURVE:BIQUADRATIC", "Curve:Biquadratic");
        rename("CURVE:CUBIC", "Curve:Cubic");
        rename("CURVE:QUADRATIC", "Curve:Quadratic");
        rename("CURVE:QUADRATICLINEAR", "Curve:QuadraticLinear");
        rename("CURVE:TRIQUADRATIC", "Curve:Triquadratic");
        rename("CUSTOM METER", "Meter:Custom");
        rename("CUSTOM METER:DECREMENT", "Meter:CustomDecrement");
        rename("Daylighting Device:Shelf", "DaylightingDevice:Shelf");
        rename("Daylighting Device:Tubular", "DaylightingDevice:Tubular");
        rename("DAYLIGHTING:DElight", "Daylighting:DELight:Controls");
        rename("DAYLIGHTING:DElight:Complex Fenestration", "Daylighting:DELight:ComplexFenestration");
        rename("DAYLIGHTING:DElight:Reference Point", "Daylighting:DELight:ReferencePoint");
        rename("DAYLIGHTING:DETAILED", "Daylighting:Controls");
        rename("Daylighting:Illuminance Map", "Output:IlluminanceMap");
        rename("DaylightSavingPeriod", "RunPeriodControl:DaylightSavingTime");
        rename("DAYSCHEDULE", "Schedule:Day:Hourly");
        rename("DAYSCHEDULE:INTERVAL", "Schedule:Day:Interval");
        rename("DAYSCHEDULE:LIST", "Schedule:Day:List");
        rename("DEBUG OUTPUT", "Output:DebuggingData");
        rename("DIAGNOSTICS", "Output:Diagnostics");
        rename("DIRECT AIR", "AirTerminal:SingleDuct:Uncontrolled");
        rename("DUAL DUCT:CONST VOLUME", "AirTerminal:DualDuct:ConstantVolume");
        rename("DUAL DUCT:VAV", "AirTerminal:DualDuct:VAV");
        rename("DUAL SETPOINT WITH DEADBAND", "ThermostatSetpoint:DualSetpoint");
        rename("DUAL THERMAL COMFORT SETPOINT WITH DEADBAND:FANGER", "ThermostatSetpoint:ThermalComfort:Fanger:DualSetpoint");
        rename("DUCT", "Duct");
        rename("Economics:Charge:Block", "UtilityCost:Charge:Block");
        rename("Economics:Charge:Simple", "UtilityCost:Charge:Simple");
        rename("Economics:Component Cost:Adjustments", "ComponentCost:Adjustments");
        rename("Economics:Component Cost:Reference", "ComponentCost:Reference");
        rename("Economics:Computation", "UtilityCost:Computation");
        rename("Economics:Qualify", "UtilityCost:Qualify");
        rename("Economics:Ratchet", "UtilityCost:Ratchet");
        rename("Economics:Variable", "UtilityCost:Variable");
        rename("ENERGY RECOVERY VENTILATOR:STAND ALONE", "ZoneHVAC:EnergyRecoveryVentilator");
        rename("Environmental Impact Factors", "EnvironmentalImpactFactors");
        rename("EvapCooler:Direct:CelDekPad", "EvaporativeCooler:Direct:CelDekPad");
        rename("EvapCooler:InDirect:CelDekPad", "EvaporativeCooler:Indirect:CelDekPad");
        rename("EvapCooler:InDirect:RDDSpecial", "EvaporativeCooler:Indirect:ResearchSpecial");
        rename("EvapCooler:InDirect:WetCoil", "EvaporativeCooler:Indirect:WetCoil");
        rename("ExteriorWaterEquipment", "Exterior:WaterEquipment");
        rename("FAN:NIGHT VENT PERFORMANCE", "FanPerformance:NightVentilation");
        rename("FAN:SIMPLE:ConstVolume", "Fan:ConstantVolume");
        rename("FAN:SIMPLE:ONOFF", "Fan:OnOff");
        rename("FAN:SIMPLE:VariableVolume", "Fan:VariableVolume");
        rename("FluidPropertyTemperatures", "FluidProperties:Temperatures");
        rename("Fuel Factors", "FuelFactors");
        rename("GENERATOR:COMBUSTION TURBINE", "Generator:CombustionTurbine");
        rename("GENERATOR:FUEL CELL", "Generator:FuelCell");
        rename("GENERATOR:FUEL CELL:INVERTER", "Generator:FuelCell:Inverter");
        rename("GENERATOR:FUEL CELL:STACK COOLER", "Generator:FuelCell:StackCooler");
        rename("GENERATOR:IC ENGINE", "Generator:InternalCombustionEngine");
        rename("GENERATOR:MICRO CHP", "Generator:MicroCHP");
        rename("GeometryTransform", "GeometryTransform");
        rename("GlycolConcentrations", "FluidProperties:GlycolConcentrations");
        rename("GROUND HEAT EXCHANGER:POND", "GroundHeatExchanger:Pond");
        rename("GROUND HEAT EXCHANGER:VERTICAL", "GroundHeatExchanger:Vertical");
        rename("GroundReflectances", "Site:GroundReflectance");
        rename("GroundTemperatures", "Site:GroundTemperature:BuildingSurface");
        rename("GroundTemperatures:Deep", "Site:GroundTemperature:Deep");
        rename("GroundTemperatures:Surface", "Site:GroundTemperature:Shallow");
        rename("HEAT EXCHANGER:DESICCANT:BALANCEDFLOW:PERFORMANCE DATA TYPE 1", "HeatExchanger:Desiccant:BalancedFlow:PerformanceDataType1");
        rename("HEATING LOAD RANGE BASED OPERATION", "PlantEquipmentOperation:HeatingLoad");
        rename("HeatPump:WaterToWater:EquationFit:Cooling", "HeatPump:WaterToWater:EquationFit:Cooling");
        rename("HeatPump:WaterToWater:EquationFit:Heating", "HeatPump:WaterToWater:EquationFit:Heating");
        rename("HeatPump:WaterToWater:ParameterEstimation:Cooling", "HeatPump:WaterToWater:ParameterEstimation:Cooling");
        rename("HeatPump:WaterToWater:ParameterEstimation:Heating", "HeatPump:WaterToWater:ParameterEstimation:Heating");
        rename("HUMIDIFIER:STEAM:ELECTRICAL", "Humidifier:Steam:Electric");
        rename("INSIDE CONVECTION ALGORITHM", "SurfaceConvectionAlgorithm:Inside");
        rename("Light Well", "DaylightingDevice:LightWell");
        rename("Location", "Site:Location");
        rename("MATERIAL:AIR", "Material:AirGap");
        rename("MATERIAL:ECOROOF", "Material:RoofVegetation");
        rename("MATERIAL:REGULAR", "Material");
        rename("MATERIAL:REGULAR-R", "Material:NoMass");
        rename("MATERIAL:WINDOWGAS", "WindowMaterial:Gas");
        rename("MATERIAL:WINDOWGASMIXTURE", "WindowMaterial:GasMixture");
        rename("MATERIAL:WINDOWGLASS", "WindowMaterial:Glazing");
        rename("MATERIAL:WINDOWGLASS:AltInput", "WindowMaterial:Glazing:RefractionExtinctionMethod");
        rename("MATERIAL:WINDOWSHADE", "WindowMaterial:Shade");
        rename("MATERIALPROPERTY:MOISTURE:EMPD", "MaterialProperty:MoisturePenetrationDepth:Settings");
        rename("MATERIALPROPERTY:TEMPERATUREDEP:CondFD", "MaterialProperty:PhaseChange");
        rename("MIXER", "Connector:Mixer");
        rename("MUNDT MODEL CONTROLS", "RoomAirSettings:OneNodeDisplacementVentilation");
        rename("NODE LIST", "NodeList");
        rename("OtherSideCoefficients", "SurfaceProperty:OtherSideCoefficients");
        rename("OUTDOOR DEWPOINT RANGE BASED OPERATION", "PlantEquipmentOperation:OutdoorDewpoint");
        rename("OUTDOOR DRYBULB RANGE BASED OPERATION", "PlantEquipmentOperation:OutdoorDryBulb");
        rename("OUTDOOR RHPERCENT RANGE BASED OPERATION", "PlantEquipmentOperation:OutdoorRelativeHumidity");
        rename("OUTDOOR WETBULB RANGE BASED OPERATION", "PlantEquipmentOperation:OutdoorWetBulb");
        rename("OUTSIDE AIR INLET NODE LIST", "OutdoorAir:NodeList");
        rename("OUTSIDE AIR MIXER", "OutdoorAir:Mixer");
        rename("OUTSIDE AIR NODE", "OutdoorAir:Node");
        rename("OUTSIDE AIR SYSTEM", "AirLoopHVAC:OutdoorAirSystem");
        rename("OUTSIDE CONVECTION ALGORITHM", "SurfaceConvectionAlgorithm:Outside");
        rename("PIPE", "Pipe:Adiabatic");
        rename("PIPE:EXTERIOR", "Pipe:Outdoor");
        rename("PIPE:STEAM", "Pipe:Adiabatic:Steam");
        rename("PLANT LOAD PROFILE", "LoadProfile:Plant");
        rename("PUMP:CONDENSATE", "Pump:VariableSpeed:Condensate");
        rename("PURCHASED:CHILLED WATER", "DistrictCooling");
        rename("PURCHASED:HOT WATER", "DistrictHeating");
        rename("RADIANT SYSTEM SURFACE GROUP", "ZoneHVAC:LowTemperatureRadiant:SurfaceGroup");
        rename("ROOMAIR TEMPERATURE PATTERN:CONSTANT GRADIENT", "RoomAir:TemperaturePattern:ConstantGradient");
        rename("ROOMAIR TEMPERATURE PATTERN:NON-DIMENSIONAL HEIGHT", "RoomAir:TemperaturePattern:NondimensionalHeight");
        rename("ROOMAIR TEMPERATURE PATTERN:SURFACE MAPPING", "RoomAir:TemperaturePattern:SurfaceMapping");
        rename("RUN CONTROL", "SimulationControl");
        rename("RunPeriod", "RunPeriod");
        rename("RunPeriod:Design", "SizingPeriod:WeatherFileDays");
        rename("SCHEDULE", "Schedule:Year");
        rename("SCHEDULE:COMPACT", "Schedule:Compact");
        rename("SCHEDULE:FILE:COMMA", "Schedule:File");
        rename("SET POINT MANAGER:SINGLE ZONE MAX HUM", "SetpointManager:SingleZone:Humidity:Maximum");
        rename("SET POINT MANAGER:SINGLE ZONE MIN HUM", "SetpointManager:SingleZone:Humidity:Minimum");
        rename("Shading Surface Reflectance", "ShadingProperty:Reflectance");
        rename("SHADOWING CALCULATIONS", "ShadowCalculation");
        rename("SINGLE COOLING SETPOINT", "ThermostatSetpoint:SingleCooling");
        rename("SINGLE DUCT:VAV:NOREHEAT", "AirTerminal:SingleDuct:VAV:NoReheat");
        rename("SINGLE DUCT:VAVHEATANDCOOL:NOREHEAT", "AirTerminal:SingleDuct:VAV:HeatAndCool:NoReheat");
        rename("SINGLE HEATING COOLING SETPOINT", "ThermostatSetpoint:SingleHeatingOrCooling");
        rename("SINGLE HEATING SETPOINT", "ThermostatSetpoint:SingleHeating");
        rename("SINGLE THERMAL COMFORT COOLING SETPOINT:FANGER", "ThermostatSetpoint:ThermalComfort:Fanger:SingleCooling");
        rename("SINGLE THERMAL COMFORT HEATING COOLING SETPOINT:FANGER", "ThermostatSetpoint:ThermalComfort:Fanger:SingleHeatingOrCooling");
        rename("SINGLE THERMAL COMFORT HEATING SETPOINT:FANGER", "ThermostatSetpoint:ThermalComfort:Fanger:SingleHeating");
        rename("SITE ATMOSPHERIC VARIATION", "Site:HeightVariation");
        rename("SIZING PARAMETERS", "Sizing:Parameters");
        rename("Snow Ground Reflectance Modifiers", "Site:GroundReflectance:SnowModifier");
        rename("SOLAR COLLECTOR:FLAT PLATE", "SolarCollector:FlatPlate:Water");
        rename("SOLAR COLLECTOR:UNGLAZED TRANSPIRED:MULTISYSTEM", "SolarCollector:UnglazedTranspired:Multisystem");
        rename("SpecialDayPeriod", "RunPeriodControl:SpecialDays");
        rename("SPLITTER", "Connector:Splitter");
        rename("StormWindow", "WindowProperty:StormWindow");
        rename("Surface:HeatTransfer:ExteriorNaturalVentedCavity", "SurfaceProperty:ExteriorNaturalVentedCavity");
        rename("Surface:HeatTransfer:InternalMass", "InternalMass");
        rename("Surface:Shading:Attached", "Shading:Zone:Detailed");
        rename("Surface:Shading:Detached:Building", "Shading:Building:Detailed");
        rename("Surface:Shading:Detached:Fixed", "Shading:Site:Detailed");
        rename("SYSTEM AVAILABILITY MANAGER:DIFFERENTIAL THERMOSTAT", "AvailabilityManager:DifferentialThermostat");
        rename("SYSTEM AVAILABILITY MANAGER:HIGH TEMPERATURE TURN OFF", "AvailabilityManager:HighTemperatureTurnOff");
        rename("SYSTEM AVAILABILITY MANAGER:HIGH TEMPERATURE TURN ON", "AvailabilityManager:HighTemperatureTurnOn");
        rename("SYSTEM AVAILABILITY MANAGER:HYBRID VENTILATION CONTROL", "AvailabilityManager:HybridVentilation");
        rename("SYSTEM AVAILABILITY MANAGER:LOW TEMPERATURE TURN OFF", "AvailabilityManager:LowTemperatureTurnOff");
        rename("SYSTEM AVAILABILITY MANAGER:LOW TEMPERATURE TURN ON", "AvailabilityManager:LowTemperatureTurnOn");
        rename("SYSTEM AVAILABILITY MANAGER:NIGHT VENTILATION", "AvailabilityManager:NightVentilation");
        rename("SYSTEM AVAILABILITY MANAGER:SCHEDULED", "AvailabilityManager:Scheduled");
        rename("System Convergence Limits", "ConvergenceLimits");
        rename("TIMESTEP IN HOUR", "Timestep");
        rename("UCSD DISPLACEMENT VENTILATION MODEL CONTROLS", "RoomAirSettings:ThreeNodeDisplacementVentilation");
        rename("UNCONTROLLED LOOP OPERATION", "PlantEquipmentOperation:Uncontrolled");
        rename("USER DEFINED ROOMAIR TEMPERATURES", "RoomAir:TemperaturePattern:UserDefined");
        rename("UserViewFactors", "ZoneProperty:UserViewFactors");
        rename("VALVE:TEMPERING", "TemperingValve");
        rename("VENTILATION:MECHANICAL", "Controller:MechanicalVentilation");
        rename("WATER USE EQUIPMENT", "WaterUse:Equipment");
        rename("WEATHER STATION", "Site:WeatherStation");
        rename("WEEKSCHEDULE", "Schedule:Week:Daily");
        rename("WEEKSCHEDULE:COMPACT", "Schedule:Week:Compact");
        rename("WindowFrameAndDivider", "WindowProperty:FrameAndDivider");
        rename("WindowGlassSpectralData", "MaterialProperty:GlazingSpectralData");
        rename("ZONE", "Zone");
        rename("ZONE CONTROL:HUMIDISTAT", "ZoneControl:Humidistat");
        rename("ZONE EXHAUST FAN", "Fan:ZoneExhaust");
        rename("ZONE GROUP", "ZoneGroup");
        rename("ZONE LIST", "ZoneList");
        rename("ZONE MIXER", "AirLoopHVAC:ZoneMixer");
        rename("ZONE RETURN PLENUM", "AirLoopHVAC:ReturnPlenum");
        rename("ZONE SPLITTER", "AirLoopHVAC:ZoneSplitter");
        rename("ZONE SUPPLY PLENUM", "AirLoopHVAC:SupplyPlenum");
        rename("ZONE VOLUME CAPACITANCE MULTIPLIER", "ZoneCapacitanceMultiplier");
    }

private:
    std::unordered_map<std::string, std::string> names; // see renamedObject

    void preprocess() override
    {
        Names names = namesBefore30;
        names.messageObject = namesFrom30.messageObject;
        replacePlantLoopConnections(names);
    }

    // AIR CONDITIONER:WINDOW:CYCLING
    void airConditionerWindowCycling()
    {
        become("ZoneHVAC:WindowAirConditioner");
        copyFields();
        if (same("blow through", in[13])) out[13] = "BlowThrough";
        if (same("draw through", in[13])) out[13] = "DrawThrough";
        // field 15 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[15])) out[15] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[15])) out[15] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
    }

    // AIR DISTRIBUTION UNIT
    void airDistributionUnit()
    {
        become("ZoneHVAC:AirDistributionUnit");
        copyFields();
        // field 3 is object type/choice
        if (same("DUAL DUCT:CONST VOLUME", in[3])) out[3] = "AirTerminal:DualDuct:ConstantVolume";
        if (same("DUAL DUCT:VAV", in[3])) out[3] = "AirTerminal:DualDuct:VAV";
        if (same("SINGLE DUCT:CONST VOLUME:REHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:ConstantVolume:Reheat";
        if (same("SINGLE DUCT:VAV:REHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:VAV:Reheat";
        if (same("SINGLE DUCT:VAV:NOREHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:VAV:NoReheat";
        if (same("SINGLE DUCT:SERIES PIU:REHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:SeriesPIU:Reheat";
        if (same("SINGLE DUCT:PARALLEL PIU:REHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:ParallelPIU:Reheat";
        if (same("SINGLE DUCT:CONST VOLUME:4 PIPE INDUC", in[3])) out[3] = "AirTerminal:SingleDuct:ConstantVolume:FourPipeInduction";
        if (same("SINGLE DUCT:VAV:REHEAT:VS FAN", in[3])) out[3] = "AirTerminal:SingleDuct:VAV:Reheat:VariableSpeedFan";
        if (same("SINGLE DUCT:VAVHEATANDCOOL:REHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:VAV:HeatAndCool:Reheat";
        if (same("SINGLE DUCT:VAVHEATANDCOOL:NOREHEAT", in[3])) out[3] = "AirTerminal:SingleDuct:VAV:HeatAndCool:NoReheat";
    }

    // AIR LOOP EQUIPMENT LIST
    void airLoopEquipmentList()
    {
        become("AirLoopHVAC:OutdoorAirSystem:EquipmentList");
        copyFields();
        // field 2 and every 2 thereafter is object type
        for (int arg = 2; arg <= nFields; arg += 2) { out[arg] = renamedObject(in[arg]); }
    }

    // AIRFLOWNETWORK SIMULATION
    void airflownetworkSimulation()
    {
        become("AirflowNetwork:SimulationControl");
        copyFields();
        if (same("MULTIZONE WITH DISTRIBUTION", in[2])) out[2] = "MultizoneWithDistribution";
        if (same("MULTIZONE WITHOUT DISTRIBUTION", in[2])) out[2] = "MultizoneWithoutDistribution";
        if (same("MULTIZONE WITH DISTRIBUTION ONLY DURING FAN OPERATION", in[2])) out[2] = "MultizoneWithDistributionOnlyDuringFanOperation";
        if (same("NO MULTIZONE OR DISTRIBUTION", in[2])) out[2] = "NoMultizoneOrDistribution";
        if (same("INPUT", in[3])) out[3] = "Input";
        if (same("SURFACE-AVERAGE CALCULATION", in[3])) out[3] = "SurfaceAverageCalculation";
        if (same("LOWRISE", in[5])) out[5] = "LowRise";
        if (same("HIGHRISE", in[5])) out[5] = "HighRise";
        if (same("Linear Initialization Method", in[7])) out[7] = "LinearInitializationMethod";
        if (same("Zero Node Pressures", in[7])) out[7] = "ZeroNodePressures";
    }

    // AIRFLOWNETWORK:DISTRIBUTION:COMPONENT COIL
    void airflownetworkDistributionComponentCoil()
    {
        become("AirflowNetwork:Distribution:Component:Coil");
        copyFields();
        // field 2 is object type/choice
        if (same("COIL:DX:COOLINGBYPASSFACTOREMPIRICAL", in[2])) out[2] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:GAS:HEATING", in[2])) out[2] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[2])) out[2] = "Coil:Heating:Electric";
        if (same("COIL:DX:HEATINGEMPIRICAL", in[2])) out[2] = "Coil:Heating:DX:SingleSpeed";
        if (same("COIL:Water:Cooling", in[2])) out[2] = "Coil:Cooling:Water";
        if (same("COIL:Water:SimpleHeating", in[2])) out[2] = "Coil:Heating:Water";
        if (same("COIL:Water:DetailedFlatCooling", in[2])) out[2] = "Coil:Cooling:Water:DetailedGeometry";
        if (same("COIL:DX:MultiMode:CoolingEmpirical", in[2])) out[2] = "Coil:Cooling:DX:TwoStageWithHumidityControlMode";
        if (same("COIL:DX:MultiSpeed:Cooling", in[2])) out[2] = "Coil:Cooling:DX:MultiSpeed";
        if (same("COIL:DX:MultiSpeed:Heating", in[2])) out[2] = "Coil:Heating:DX:MultiSpeed";
    }

    // AIRFLOWNETWORK:DISTRIBUTION:COMPONENT CONSTANT VOLUME FAN
    void airflownetworkDistributionComponentConstantVolumeFan()
    {
        become("AirflowNetwork:Distribution:Component:ConstantVolumeFan");
        copyFields();
        // field 2 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[2])) out[2] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[2])) out[2] = "Fan:ConstantVolume";
    }

    // AIRFLOWNETWORK:DISTRIBUTION:COMPONENT TERMINAL UNIT
    void airflownetworkDistributionComponentTerminalUnit()
    {
        become("AirflowNetwork:Distribution:Component:TerminalUnit");
        copyFields();
        // field 2 is object type/choice
        if (same("SINGLE DUCT:CONST VOLUME:REHEAT", in[2])) out[2] = "AirTerminal:SingleDuct:ConstantVolume:Reheat";
    }

    // AIRFLOWNETWORK:DISTRIBUTION:NODE
    void airflownetworkDistributionNode()
    {
        objectName = "AirflowNetwork:Distribution:Node";
        copyFields();
        if (same("MIXER", in[3])) out[3] = "AirLoopHVAC:ZoneMixer";
        if (same("SPLITTER", in[3])) out[3] = "AirLoopHVAC:ZoneSplitter";
        if (same("OUTSIDE AIR SYSTEM", in[3])) out[3] = "AirLoopHVAC:OutdoorAirSystem";
        if (same("OA MIXER OUTSIDE AIR STREAM NODE", in[3])) out[3] = "OAMixerOutdoorAirStreamNode";
        if (same("OTHER", in[3])) out[3] = "Other";
    }

    // AIRFLOWNETWORK:MULTIZONE:COMPONENT DETAILED OPENING
    void airflownetworkMultizoneComponentDetailedOpening()
    {
        become("AirflowNetwork:MultiZone:Component:DetailedOpening");
        copyFields();
        if (same("Non-pivoted", in[4])) out[4] = "NonPivoted";
        if (same("Horizontally pivoted", in[4])) out[4] = "HorizontallyPivoted";
    }

    // AIRFLOWNETWORK:MULTIZONE:SURFACE
    void airflownetworkMultizoneSurface()
    {
        objectName = "AirflowNetwork:MultiZone:Surface";
        copyFields();
        if (same("TEMPERATURE", in[5])) out[5] = "Temperature";
        if (same("ENTHALPIC", in[5])) out[5] = "Enthalpy";
        if (same("CONSTANT,", in[5])) out[5] = "Constant";
        if (same("NOVENT", in[5])) out[5] = "NoVent";
        if (same("ZONELEVEL", in[5])) out[5] = "ZoneLevel";
        if (same("ADJACENT TEMPERATURE", in[5])) out[5] = "AdjacentTemperature";
        if (same("ADJACENT ENTHALPIC", in[5])) out[5] = "AdjacentEnthalpy";
    }

    // AIRFLOWNETWORK:MULTIZONE:ZONE
    void airflownetworkMultizoneZone()
    {
        objectName = "AirflowNetwork:MultiZone:Zone";
        copyFields();
        if (same("TEMPERATURE", in[2])) out[2] = "Temperature";
        if (same("ENTHALPIC", in[2])) out[2] = "Enthalpy";
        if (same("CONSTANT", in[2])) out[2] = "Constant";
        if (same("NOVENT", in[2])) out[2] = "NoVent";
    }

    // BOILER:SIMPLE
    void boilerSimple()
    {
        become("Boiler:HotWater");
        out(1, 4) = in(1, 4);
        out[5] = in[1] + " Efficiency Curve";
        out(6, 10) = in(5, 9);
        out(11, 15) = in(13, 17);
        nFields = 15;
        for (int arg = 15; arg >= 1; --arg) {
            if (!out[arg].empty()) break;
            --nFields;
        }
        write();
        newObject = definition("Curve:Quadratic");
        out[1] = out[5];
        out(2, 4) = in(10, 12);
        out[5] = "0";
        out[6] = "1";
        nFields = 6;
        write("Curve:Quadratic", nFields, out, newObject);
        written();
    }

    // BRANCH
    void branch()
    {
        objectName = "Branch";
        copyFields();
        // field 3 and every 5 thereafter is object type
        for (int arg = 3; arg <= nFields; arg += 5) {
            out[arg] = renamedObject(in[arg]);
            if (same("ACTIVE", in[arg + 4])) out[arg + 4] = "Active";
            if (same("PASSIVE", in[arg + 4])) out[arg + 4] = "Passive";
            if (same("SERIESACTIVE", in[arg + 4])) out[arg + 4] = "SeriesActive";
            if (same("BYPASS", in[arg + 4])) out[arg + 4] = "Bypass";
        }
    }

    // CASE:REFRIGERATED
    void caseRefrigerated()
    {
        become("Refrigeration:Case");
        copyFields();
        if (same("Case Temperature Method", in[11])) out[11] = "CaseTemperatureMethod";
        if (same("Relative Humidity Method", in[11])) out[11] = "RelativeHumidityMethod";
        if (same("Dewpoint Method", in[11])) out[11] = "DewpointMethod";
        if (same("Dewpoint Method", in[20])) out[20] = "DewpointMethod";
        if (same("Heat Balance Method", in[20])) out[20] = "HeatBalanceMethod";
        if (same("Off-Cycle", in[25])) out[25] = "OffCycle";
        if (same("Hot-Gas", in[25])) out[25] = "HotGas";
        if (same("Hot-Gas with Temperature Termination", in[25])) out[25] = "HotGasWithTemperatureTermination";
        if (same("Electric with Temperature Termination", in[25])) out[25] = "ElectricWithTemperatureTermination";
        if (same("Case Temperature Method", in[28])) out[28] = "CaseTemperatureMethod";
        if (same("Relative Humidity Method", in[28])) out[28] = "RelativeHumidityMethod";
        if (same("Dewpoint Method", in[28])) out[28] = "DewpointMethod";
    }

    // CHILLER:ABSORPTION
    void chillerAbsorption()
    {
        objectName = "Chiller:Absorption";
        copyFields();
        if (same("Hot Water", in[24])) out[24] = "HotWater";
    }

    // CHILLER:COMBUSTION TURBINE
    void chillerCombustionTurbine()
    {
        become("Chiller:CombustionTurbine");
        copyFields();
        if (same("AIR COOLED", in[2])) out[2] = "AirCooled";
        if (same("WATER COOLED", in[2])) out[2] = "WaterCooled";
        if (same("EVAP COOLED", in[2])) out[2] = "EvaporativelyCooled";
    }

    // CHILLER:CONST COP
    void chillerConstCop()
    {
        become("Chiller:ConstantCOP");
        copyFields();
        if (same("AIR COOLED", in[10])) out[10] = "AirCooled";
        if (same("WATER COOLED", in[10])) out[10] = "WaterCooled";
        if (same("EVAP COOLED", in[10])) out[10] = "EvaporativelyCooled";
    }

    // CHILLER:DIRECT FIRED ABSORPTION
    void chillerDirectFiredAbsorption()
    {
        become("ChillerHeater:Absorption:DirectFired");
        copyFields();
        if (same("LEAVING-CONDENSER", in[29])) out[29] = "LeavingCondenser";
        if (same("ENTERING-CONDENSER", in[29])) out[29] = "EnteringCondenser";
        if (same("AIR-COOLED", in[30])) out[30] = "AirCooled";
        if (same("WATER-COOLED", in[30])) out[30] = "WaterCooled";
    }

    // CHILLER:ELECTRIC
    void chillerElectric()
    {
        objectName = "Chiller:Electric";
        copyFields();
        if (same("AIR COOLED", in[2])) out[2] = "AirCooled";
        if (same("WATER COOLED", in[2])) out[2] = "WaterCooled";
        if (same("EVAP COOLED", in[2])) out[2] = "EvaporativelyCooled";
    }

    // CHILLER:ELECTRIC:EIR
    void chillerElectricEir()
    {
        objectName = "Chiller:Electric:EIR";
        copyFields();
        if (same("AIR COOLED", in[19])) out[19] = "AirCooled";
        if (same("WATER COOLED", in[19])) out[19] = "WaterCooled";
        if (same("EVAP COOLED", in[19])) out[19] = "EvaporativelyCooled";
    }

    // CHILLER:ENGINEDRIVEN
    void chillerEnginedriven()
    {
        objectName = "Chiller:EngineDriven";
        copyFields();
        if (same("AIR COOLED", in[2])) out[2] = "AirCooled";
        if (same("WATER COOLED", in[2])) out[2] = "WaterCooled";
        if (same("Evap COOLED", in[2])) out[2] = "EvaporativelyCooled";
    }

    // CHILLER:SPARK:ECHILLER
    void chillerSparkEchiller()
    {
        become("Chiller:Electric:SPARK");
        copyFields();
        if (same("AIR COOLED", in[2])) out[2] = "AirCooled";
        if (same("WATER COOLED", in[2])) out[2] = "WaterCooled";
        if (same("EVAP COOLED", in[2])) out[2] = "EvaporativelyCooled";
        if (same("REFRIGERANT 12", in[7])) out[7] = "Refrigerant12";
        if (same("REFRIGERANT 134a", in[7])) out[7] = "Refrigerant134a";
        if (same("REFRIGERANT 114", in[7])) out[7] = "Refrigerant114";
        if (same("REFRIGERANT 22", in[7])) out[7] = "Refrigerant22";
        if (same("REFRIGERANT 502", in[7])) out[7] = "Refrigerant502";
        if (same("REFRIGERANT 717", in[7])) out[7] = "Refrigerant717";
    }

    // COIL:Desuperheater:Heating
    void coilDesuperheaterHeating()
    {
        become("Coil:Heating:Desuperheater");
        copyFields();
        // field 6 is object type/choice
        if (same("COIL:DX:COOLINGBYPASSFACTOREMPIRICAL", in[6])) out[6] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:MULTISPEED:COOLINGEMPIRICAL", in[6])) out[6] = "Coil:Cooling:DX:TwoSpeed";
        if (same("COIL:DX:MULTIMODE:COOLINGEMPIRICAL", in[6])) out[6] = "Coil:Cooling:DX:TwoStageWithHumidityControlMode";
        if (same("COMPRESSOR RACK:REFRIGERATED CASE", in[6])) out[6] = "Refrigeration:CompressorRack";
        if (same("Refrigeration:CONDENSER", in[6])) out[6] = "Refrigeration:Condenser";
    }

    // COIL:DX:CoolingBypassFactorEmpirical
    void coilDxCoolingBypassFactorEmpirical()
    {
        become("Coil:Cooling:DX:SingleSpeed");
        copyFields();
        if (same("CycFanCycComp", in[14])) out[14] = "CyclingFanAndCompressor";
        if (same("ContFanCycComp", in[14])) out[14] = "ContinuousFanWithCyclingCompressor";
        if (same("AIR COOLED", in[20])) out[20] = "AirCooled";
        if (same("EVAP COOLED", in[20])) out[20] = "EvaporativelyCooled";
    }

    // COIL:DX:CoolingHeatExchangerAssisted
    void coilDxCoolingHeatExchangerAssisted()
    {
        become("CoilSystem:Cooling:DX:HeatExchangerAssisted");
        copyFields();
        // field 2 is object type/choice
        if (same("Heat Exchanger:Air to Air:Flat Plate", in[2])) out[2] = "HeatExchanger:AirToAir:FlatPlate";
        if (same("Heat Exchanger:Air to Air:Generic", in[2])) out[2] = "HeatExchanger:AirToAir:SensibleAndLatent";
        if (same("Heat Exchanger:Desiccant:BalancedFlow", in[2])) out[2] = "HeatExchanger:Desiccant:BalancedFlow";
        // field 4 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[4])) out[4] = "Coil:Cooling:DX:SingleSpeed";
    }

    // COIL:DX:HeatingEmpirical
    void coilDxHeatingEmpirical()
    {
        become("Coil:Heating:DX:SingleSpeed");
        copyFields();
        if (same("CycFanCycComp", in[14])) out[14] = "CyclingFanAndCompressor";
        if (same("ContFanCycComp", in[14])) out[14] = "ContinuousFanWithCyclingCompressor";
        if (same("reverse-cycle", in[19])) out[19] = "ReverseCycle";
        if (same("resistive", in[19])) out[19] = "Resistive";
        if (same("timed", in[20])) out[20] = "Timed";
        if (same("on-demand", in[20])) out[20] = "OnDemand";
    }

    // COIL:DX:HEATPUMPWATERHEATER
    void coilDxHeatpumpwaterheater()
    {
        become("Coil:WaterHeating:AirToWaterHeatPump");
        copyFields();
        if (same("Dry-bulb temperature", in[21])) out[21] = "DryBulbTemperature";
        if (same("Wet-bulb temperature", in[21])) out[21] = "WetBulbTemperature";
    }

    // COIL:DX:MultiMode:CoolingEmpirical
    void coilDxMultiModeCoolingEmpirical()
    {
        become("Coil:Cooling:DX:TwoStageWithHumidityControlMode");
        copyFields();
        for (int arg = 9; arg <= nFields; arg += 2) {
            // field 9 and every 2 thereafter is object type/choice
            if (same("CoilPerformance:DX:CoolingBypassFactorEmpirical", in[arg])) out[arg] = "CoilPerformance:DX:Cooling";
        }
    }

    // Coil:DX:MultiSpeed:Cooling
    void coilDxMultiSpeedCooling()
    {
        become("Coil:Cooling:DX:MultiSpeed");
        copyFields();
        if (same("CycFanCycComp", in[5])) out[5] = "CyclingFanAndCompressor";
        if (same("ContFanCycComp", in[5])) out[5] = "ContinuousFanWithCyclingCompressor";
        if (same("AIR COOLED", in[7])) out[7] = "AirCooled";
        if (same("EVAP COOLED", in[7])) out[7] = "EvaporativelyCooled";
    }

    // COIL:DX:MultiSpeed:CoolingEmpirical
    void coilDxMultiSpeedCoolingEmpirical()
    {
        become("Coil:Cooling:DX:TwoSpeed");
        copyFields();
        if (same("CycFanCycComp", in[14])) out[14] = "CyclingFanAndCompressor";
        if (same("ContFanCycComp", in[14])) out[14] = "ContinuousFanWithCyclingCompressor";
        if (same("VarFanVarComp", in[14])) out[14] = "VariableSpeedFanAndCompressor";
        if (same("VarFanUnloadComp", in[14])) out[14] = "VariableSpeedFanWithCompressorUnloading";
        if (same("AIR COOLED", in[22])) out[22] = "AirCooled";
        if (same("EVAP COOLED", in[22])) out[22] = "EvaporativelyCooled";
    }

    // COIL:DX:MULTISPEED:HEATING
    void coilDxMultispeedHeating()
    {
        become("Coil:Heating:DX:MultiSpeed");
        copyFields();
        if (same("CycFanCycComp", in[5])) out[5] = "CyclingFanAndCompressor";
        if (same("ContFanCycComp", in[5])) out[5] = "ContinuousFanWithCyclingCompressor";
        if (same("reverse-cycle", in[11])) out[11] = "ReverseCycle";
        if (same("resistive", in[11])) out[11] = "Resistive";
        if (same("timed", in[12])) out[12] = "Timed";
        if (same("on-demand", in[12])) out[12] = "OnDemand";
    }

    // COIL:Steam:AirHeating
    void coilSteamAirHeating()
    {
        become("Coil:Heating:Steam");
        copyFields();
        if (same("TEMPERATURESETPOINTCONTROL", in[10])) out[10] = "TemperatureSetpointControl";
        if (same("ZONELOADCONTROL", in[10])) out[10] = "ZoneLoadControl";
    }

    // COIL:Water:Cooling
    void coilWaterCooling()
    {
        become("Coil:Cooling:Water");
        copyFields();
        if (same("SIMPLEANALYSIS", in[14])) out[14] = "SimpleAnalysis";
        if (same("DETAILEDANALYSIS", in[14])) out[14] = "DetailedAnalysis";
        if (same("CROSSFLOW", in[15])) out[15] = "CrossFlow";
        if (same("COUNTERFLOW", in[15])) out[15] = "CounterFlow";
    }

    // COIL:Water:CoolingHeatExchangerAssisted
    void coilWaterCoolingHeatExchangerAssisted()
    {
        become("CoilSystem:Cooling:Water:HeatExchangerAssisted");
        copyFields();
        // field 2 is object type/choice
        if (same("Heat Exchanger:Air to Air:Flat Plate", in[2])) out[2] = "HeatExchanger:AirToAir:FlatPlate";
        if (same("Heat Exchanger:Air to Air:Generic", in[2])) out[2] = "HeatExchanger:AirToAir:SensibleAndLatent";
        // field 4 is object type/choice
        if (same("COIL:Water:Cooling", in[4])) out[4] = "Coil:Cooling:Water";
        if (same("COIL:Water:DetailedFlatCooling", in[4])) out[4] = "Coil:Cooling:Water:DetailedGeometry";
    }

    // COIL:Water:DesuperheaterHeating
    void coilWaterDesuperheaterHeating()
    {
        become("Coil:WaterHeating:Desuperheater");
        copyFields();
        // field 12 is object type/choice
        if (same("WATER HEATER:MIXED", in[12])) out[12] = "WaterHeater:Mixed";
        // field 14 is object type/choice
        if (same("COIL:DX:COOLINGBYPASSFACTOREMPIRICAL", in[14])) out[14] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:MULTISPEED:COOLINGEMPIRICAL", in[14])) out[14] = "Coil:Cooling:DX:TwoSpeed";
        if (same("COIL:DX:MULTIMODE:COOLINGEMPIRICAL", in[14])) out[14] = "Coil:Cooling:DX:TwoStageWithHumidityControlMode";
        if (same("COMPRESSOR RACK:REFRIGERATED CASE", in[14])) out[14] = "Refrigeration:CompressorRack";
    }

    // COIL:Water:SimpleHeating
    void coilWaterSimpleHeating()
    {
        become("Coil:Heating:Water");
        copyFields();
        if (same("UA and Design Water Flow Rate", in[9])) out[9] = "UFactorTimesAreaAndDesignWaterFlowRate";
        if (same("Nominal Capacity", in[9])) out[9] = "NominalCapacity";
    }

    // CoilPerformance:DX:CoolingBypassFactorEmpirical
    void coilPerformanceDxCoolingBypassFactorEmpirical()
    {
        become("CoilPerformance:DX:Cooling");
        copyFields();
        if (same("CycFanCycComp", in[12])) out[12] = "CyclingFanAndCompressor";
        if (same("ContFanCycComp", in[12])) out[12] = "ContinuousFanWithCyclingCompressor";
        if (same("AIR COOLED", in[18])) out[18] = "AirCooled";
        if (same("EVAP COOLED", in[18])) out[18] = "EvaporativelyCooled";
    }

    // COMPACT HVAC:PLANT:BOILER
    void compactHvacPlantBoiler()
    {
        become("HVACTemplate:Plant:Boiler");
        copyFields();
        if (same("Purchased Hot Water", in[2])) out[2] = "DistrictHotWater";
        if (same("Hot Water Boiler", in[2])) out[2] = "HotWaterBoiler";
    }

    // COMPACT HVAC:PLANT:CHILLED WATER LOOP
    void compactHvacPlantChilledWaterLoop()
    {
        become("HVACTemplate:Plant:ChilledWaterLoop");
        copyFields();
        if (same("INTERMITTENT", in[3])) out[3] = "Intermittent";
        if (same("CONTINUOUS", in[3])) out[3] = "Continuous";
        if (same("User Defined", in[4])) out[4] = "UserDefined";
        if (same("Constant Flow No Secondary", in[8])) out[8] = "ConstantPrimaryNoSecondary";
        if (same("Constant Flow", in[8])) out[8] = "ConstantPrimaryNoSecondary";
        if (same("Variable Flow No Secondary", in[8])) out[8] = "VariablePrimaryNoSecondary";
        if (same("Variable Flow", in[8])) out[8] = "VariablePrimaryNoSecondary";
        if (same("Constant Primary Variable Secondary", in[8])) out[8] = "ConstantPrimaryVariableSecondary";
        if (same("Variable Primary Constant Secondary", in[8])) out[8] = "VariablePrimaryConstantSecondary";
        if (same("User Defined", in[11])) out[11] = "UserDefined";
        if (same("Outdoor Wet Bulb", in[13])) out[13] = "OutdoorWetBulbTemperature";
        if (same("Specified Setpoint", in[13])) out[13] = "SpecifiedSetpoint";
        if (same("Outdoor Air Temperature Reset", in[17])) out[17] = "OutdoorAirTemperatureReset";
    }

    // COMPACT HVAC:PLANT:CHILLER
    void compactHvacPlantChiller()
    {
        become("HVACTemplate:Plant:Chiller");
        copyFields();
        if (same("Purchased Chilled Water", in[2])) out[2] = "DistrictChilledWater";
        if (same("Electric Centrifugal Chiller", in[2])) out[2] = "ElectricCentrifugalChiller";
        if (same("Electric Reciprocating Chiller", in[2])) out[2] = "ElectricReciprocatingChiller";
        if (same("AIR COOLED", in[5])) out[5] = "AirCooled";
        if (same("WATER COOLED", in[5])) out[5] = "WaterCooled";
        if (same("EVAP COOLED", in[5])) out[5] = "EvaporativelyCooled";
    }

    // COMPACT HVAC:PLANT:HOT WATER LOOP
    void compactHvacPlantHotWaterLoop()
    {
        become("HVACTemplate:Plant:HotWaterLoop");
        copyFields();
        if (same("INTERMITTENT", in[3])) out[3] = "Intermittent";
        if (same("CONTINUOUS", in[3])) out[3] = "Continuous";
        if (same("User Defined", in[4])) out[4] = "UserDefined";
        if (same("Variable Flow", in[8])) out[8] = "VariableFlow";
        if (same("Constant Flow", in[8])) out[8] = "ConstantFlow";
        if (same("Outdoor Air Temperature Reset", in[10])) out[10] = "OutdoorAirTemperatureReset";
    }

    // COMPACT HVAC:PLANT:TOWER
    void compactHvacPlantTower()
    {
        become("HVACTemplate:Plant:Tower");
        copyFields();
        if (same("Single Speed", in[2])) out[2] = "SingleSpeed";
        if (same("Two Speed", in[2])) out[2] = "TwoSpeed";
    }

    // COMPACT HVAC:SYSTEM:UNITARY
    void compactHvacSystemUnitary()
    {
        become("HVACTemplate:System:Unitary");
        copyFields();
        if (same("Single-speed DX", in[10])) out[10] = "SingleSpeedDX";
        if (same(in[23], "Return air temperature")) {
            out[23] = "DifferentialDryBulb";
        } else if (same(in[23], "Return air enthalpy")) {
            out[23] = "DifferentialEnthalpy";
        } else if (same(in[23], "Return air temperature and enthalpy")) {
            out[23] = "DifferentialDryBulbAndEnthalpy";
        } else if (same(in[23], "None")) {
            out[23] = "NoEconomizer";
        } else {
            out[23] = "NoEconomizer";
        }
        if (same("NO LOCKOUT", in[24])) out[24] = "NoLockout";
        if (same("LOCKOUT WITH HEATING", in[24])) out[24] = "LockoutWithHeating";
        if (same("LOCKOUT WITH COMPRESSOR", in[24])) out[24] = "LockoutWithCompressor";
        if (same("Blow Through", in[30])) out[30] = "BlowThrough";
        if (same("Draw Through", in[30])) out[30] = "DrawThrough";
        if (same("Stay Off", in[31])) out[31] = "StayOff";
        if (same("Cycle On Any", in[31])) out[31] = "CycleOnAny";
        if (same("Cycle On Control Zone", in[31])) out[31] = "CycleOnControlZone";
        if (same("Cool-Reheat Heating Coil", in[36])) out[36] = "CoolReheatHeatingCoil";
        if (same("Cool-Reheat Desuperheater", in[36])) out[36] = "CoolReheatDesuperheater";
        if (same("Electric Steam", in[39])) out[39] = "ElectricSteam";
    }

    // COMPACT HVAC:SYSTEM:VAV
    void compactHvacSystemVav()
    {
        become("HVACTemplate:System:VAV");
        copyFields();
        if (same("Chilled Water", in[9])) out[9] = "ChilledWater";
        if (same("Chilled Water Detailed Flat Model", in[9])) out[9] = "ChilledWaterDetailedFlatModel";
        if (same("Hot Water", in[13])) out[13] = "HotWater";
        if (same("FIXED MINIMUM", in[27])) out[27] = "FixedMinimum";
        if (same("PROPORTIONAL MINIMUM", in[27])) out[27] = "ProportionalMinimum";
        if (same(in[29], "Return air temperature")) {
            out[29] = "DifferentialDryBulb";
        } else if (same(in[29], "Return air enthalpy")) {
            out[29] = "DifferentialEnthalpy";
        } else if (same(in[29], "Return air temperature and enthalpy")) {
            out[29] = "DifferentialDryBulbAndEnthalpy";
        } else if (same(in[29], "None")) {
            out[29] = "NoEconomizer";
        } else {
            out[29] = "NoEconomizer";
        }
        if (same("NO LOCKOUT", in[30])) out[30] = "NoLockout";
        if (same("Draw Through", in[36])) out[36] = "DrawThrough";
        if (same("Blow Through", in[36])) out[36] = "BlowThrough";
        if (same("Inlet Vane Dampers", in[37])) out[37] = "InletVaneDampers";
        if (same("Outlet Dampers", in[37])) out[37] = "OutletDampers";
        if (same("Variable Speed Motor", in[37])) out[37] = "VariableSpeedMotor";
        if (same("ASHRAE 90.1-2004 Appendix G", in[37])) out[37] = "ASHRAE90.1-2004AppendixG";
        if (same("Stay Off", in[38])) out[38] = "StayOff";
        if (same("Cycle On Any", in[38])) out[38] = "CycleOnAny";
        if (same("Cycle On Control Zone", in[38])) out[38] = "CycleOnControlZone";
        if (same("Cycle On Any - Zone Fans Only", in[38])) out[38] = "CycleOnAnyZoneFansOnly";
        if (same("Outdoor Air Temperature Reset", in[43])) out[43] = "OutdoorAirTemperatureReset";
        if (same("Outdoor Air Temperature Reset", in[44])) out[44] = "OutdoorAirTemperatureReset";
        if (same("Cool-Reheat", in[45])) out[45] = "CoolReheat";
        if (same("Electric Steam", in[48])) out[48] = "ElectricSteam";
    }

    // COMPACT HVAC:ZONE:FAN COIL
    void compactHvacZoneFanCoil()
    {
        become("HVACTemplate:Zone:FanCoil");
        copyFields();
        if (same("flow/person", in[5])) out[5] = "Flow/Person";
        if (same("flow/zone", in[5])) out[5] = "Flow/Zone";
        if (same("flow/area", in[5])) out[5] = "Flow/Area";
        if (same("sum", in[5])) out[5] = "Sum";
        if (same("maximum", in[5])) out[5] = "Maximum";
        if (same("Chilled Water", in[14])) out[14] = "ChilledWater";
        if (same("Chilled Water Detailed Flat Model", in[14])) out[14] = "ChilledWaterDetailedFlatModel";
        if (same("Hot Water", in[17])) out[17] = "HotWater";
    }

    // COMPACT HVAC:ZONE:PTAC
    void compactHvacZonePtac()
    {
        become("HVACTemplate:Zone:PTAC");
        copyFields();
        if (same("flow/person", in[7])) out[7] = "Flow/Person";
        if (same("flow/zone", in[7])) out[7] = "Flow/Zone";
        if (same("flow/area", in[7])) out[7] = "Flow/Area";
        if (same("sum", in[7])) out[7] = "Sum";
        if (same("maximum", in[7])) out[7] = "Maximum";
        if (same("Blow Through", in[13])) out[13] = "BlowThrough";
        if (same("Draw Through", in[13])) out[13] = "DrawThrough";
        if (same("Single-speed DX", in[17])) out[17] = "SingleSpeedDX";
        if (same("Hot Water", in[22])) out[22] = "HotWater";
    }

    // COMPACT HVAC:ZONE:PTHP
    void compactHvacZonePthp()
    {
        become("HVACTemplate:Zone:PTHP");
        copyFields();
        if (same("flow/person", in[7])) out[7] = "Flow/Person";
        if (same("flow/zone", in[7])) out[7] = "Flow/Zone";
        if (same("flow/area", in[7])) out[7] = "Flow/Area";
        if (same("sum", in[7])) out[7] = "Sum";
        if (same("maximum", in[7])) out[7] = "Maximum";
        if (same("Blow Through", in[13])) out[13] = "BlowThrough";
        if (same("Draw Through", in[13])) out[13] = "DrawThrough";
        if (same("Single-speed DX", in[17])) out[17] = "SingleSpeedDX";
        if (same("Single-speed DX Heat Pump", in[22])) out[22] = "SingleSpeedDXHeatPump";
        if (same("Reverse-cycle", in[28])) out[28] = "ReverseCycle";
        if (same("On-demand", in[29])) out[29] = "OnDemand";
    }

    // COMPACT HVAC:ZONE:UNITARY
    void compactHvacZoneUnitary()
    {
        become("HVACTemplate:Zone:Unitary");
        copyFields();
        if (same("flow/person", in[6])) out[6] = "Flow/Person";
        if (same("flow/zone", in[6])) out[6] = "Flow/Zone";
        if (same("flow/area", in[6])) out[6] = "Flow/Area";
        if (same("sum", in[6])) out[6] = "Sum";
        if (same("maximum", in[6])) out[6] = "Maximum";
        if (same("Hot Water", in[12])) out[12] = "HotWater";
    }

    // COMPACT HVAC:ZONE:VAV
    void compactHvacZoneVav()
    {
        become("HVACTemplate:Zone:VAV");
        copyFields();
        if (same("flow/person", in[7])) out[7] = "Flow/Person";
        if (same("flow/zone", in[7])) out[7] = "Flow/Zone";
        if (same("flow/area", in[7])) out[7] = "Flow/Area";
        if (same("sum", in[7])) out[7] = "Sum";
        if (same("maximum", in[7])) out[7] = "Maximum";
        if (same("Hot Water", in[11])) out[11] = "HotWater";
        if (same("Reverse Action", in[13])) out[13] = "Reverse";
        if (same("Hot Water", in[16])) out[16] = "HotWater";
    }

    // COMPACT HVAC:ZONE:VAV:FAN POWERED
    void compactHvacZoneVavFanPowered()
    {
        become("HVACTemplate:Zone:VAV:FanPowered");
        copyFields();
        if (same("flow/person", in[10])) out[10] = "Flow/Person";
        if (same("flow/zone", in[10])) out[10] = "Flow/Zone";
        if (same("flow/area", in[10])) out[10] = "Flow/Area";
        if (same("sum", in[10])) out[10] = "Sum";
        if (same("maximum", in[10])) out[10] = "Maximum";
        if (same("Hot Water", in[14])) out[14] = "HotWater";
        if (same("Hot Water", in[21])) out[21] = "HotWater";
    }

    // COMPONENT SETPOINT BASED OPERATION
    void componentSetpointBasedOperation()
    {
        become("PlantEquipmentOperation:ComponentSetpoint");
        copyFields();
        // field 2 and every 6 thereafter is object type
        for (int arg = 2; arg <= nFields; arg += 6) {
            out[arg] = renamedObject(in[arg]);
            if (same("HEATING", in[arg + 5])) out[arg + 5] = "Heating";
            if (same("COOLING", in[arg + 5])) out[arg + 5] = "Cooling";
            if (same("DUAL", in[arg + 5])) out[arg + 5] = "Dual";
        }
    }

    // COMPRESSOR RACK:REFRIGERATED CASE
    void compressorRackRefrigeratedCase()
    {
        become("Refrigeration:CompressorRack");
        copyFields();
        if (same("Air Cooled", in[7])) out[7] = "AirCooled";
        if (same("Evap Cooled", in[7])) out[7] = "EvaporativelyCooled";
        if (same("Water Cooled", in[7])) out[7] = "WaterCooled";
        if (same("Variable Flow", in[10])) out[10] = "VariableFlow";
        if (same("Constant Flow", in[10])) out[10] = "ConstantFlow";
    }

    // CONDENSER EQUIPMENT LIST
    void condenserEquipmentList()
    {
        become("CondenserEquipmentList");
        copyFields();
        // field 2 and every 2nd thereafter is object type
        for (int arg = 2; arg <= nFields; arg += 2) { out[arg] = renamedObject(in[arg]); }
    }

    // CONDENSER LOOP
    void condenserLoop()
    {
        become("CondenserLoop");
        copyFields();
        if (same("WATER", in[2])) out[2] = "Water";
    }

    // CONDENSER OPERATION SCHEMES
    void condenserOperationSchemes()
    {
        become("CondenserEquipmentOperationSchemes");
        copyFields();
        // field 2 and every 3 thereafter is object type/choice
        for (int arg = 2; arg <= nFields; arg += 3) {
            if (same("Uncontrolled Loop Operation", in[arg])) out[arg] = "PlantEquipmentOperation:Uncontrolled";
            if (same("Cooling Load Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:CoolingLoad";
            if (same("Heating Load Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:HeatingLoad";
            if (same("Outdoor Drybulb Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:OutdoorDryBulb";
            if (same("Outdoor Wetbulb Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:OutdoorWetBulb";
            if (same("Outdoor Rhpercent Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:OutdoorRelativeHumidity";
            if (same("Outdoor Dewpoint Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:OutdoorDewpoint";
            if (same("Outdoor Drybulb Temperature Difference Based Operation", in[arg])) {
                out[arg] = "PlantEquipmentOperation:OutdoorDryBulbDifference";
            }
            if (same("Outdoor Wetbulb Temperature Difference Based Operation", in[arg])) {
                out[arg] = "PlantEquipmentOperation:OutdoorWetBulbDifference";
            }
            if (same("Outdoor Dewpoint Temperature Difference Based Operation", in[arg])) {
                out[arg] = "PlantEquipmentOperation:OutdoorDewpointDifference";
            }
        }
    }

    // CONNECTOR LIST
    void connectorList()
    {
        become("ConnectorList");
        copyFields();
        // field 2 is object type
        out[2] = renamedObject(in[2]);
        // field 4 is object type
        out[4] = renamedObject(in[4]);
    }

    // CONTROLLER LIST
    void controllerList()
    {
        become("AirLoopHVAC:ControllerList");
        copyFields();
        // field 2 and every 2 thereafter is object type/choice
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same("CONTROLLER:SIMPLE", in[arg])) out[arg] = "Controller:WaterCoil";
            if (same("CONTROLLER:OUTSIDE AIR", in[arg])) out[arg] = "Controller:OutdoorAir";
        }
    }

    // CONTROLLER:OUTSIDE AIR
    void controllerOutsideAir()
    {
        become("Controller:OutdoorAir");
        out[1] = in[1];
        out[2] = in[16];
        out[3] = in[17];
        out[4] = in[7];
        out[5] = in[8];
        out[6] = in[9];
        out[7] = in[10];
        if (!same(in[2], "No Economizer")) {
            if (in[15].empty()) {
                if (same(in[3], "Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulb";
                } else if (same(in[4], "Return Air Enthalpy Limit") && same(in[3], "No Return Air Temp Limit")) {
                    out[8] = "DifferentialEnthalpy";
                } else if (same(in[3], "Return Air Temp Limit") && same(in[4], "Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulbAndEnthalpy";
                } else if (same(in[3], "No Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    if (!in[11].empty() && !in[13].empty() && in[14].empty()) {
                        out[8] = "FixedDryBulb";
                    } else if (in[11].empty() && !in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedEnthalpy";
                    } else if (!in[11].empty() && !in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedDewPointAndDryBulb";
                    } else if (!in[11].empty() && in[13].empty() && in[14].empty()) {
                        out[8] = "FixedDryBulb";
                    } else if (in[11].empty() && !in[13].empty() && in[14].empty()) {
                        out[8] = "FixedEnthalpy";
                    } else if (!in[11].empty() && in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedDewPointAndDryBulb";
                    } else if (in[11].empty() && in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedDewPointAndDryBulb";
                    } else if (in[11].empty() && in[13].empty() && in[14].empty()) {
                        out[8] = "NoEconomizer";
                    }
                }
            } else if (!in[15].empty()) {
                if (same(in[3], "Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulb";
                } else if (same(in[4], "Return Air Enthalpy Limit") && same(in[3], "No Return Air Temp Limit")) {
                    out[8] = "DifferentialEnthalpy";
                } else if (same(in[3], "Return Air Temp Limit") && same(in[4], "Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulbAndEnthalpy";
                } else if (same(in[3], "No Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    out[8] = "ElectronicEnthalpy";
                }
            } else {
                out[8] = "NoEconomizer";
            }
        } else {
            out[8] = "NoEconomizer";
        }
        if (same(in[2], "Bypass")) {
            out[9] = "MinimumFlowWithBypass";
        } else {
            out[9] = "ModulateFlow";
        }
        out[10] = in[11];
        out(11, 13) = in(13, 15);
        out[14] = in[12];
        out(15, 16) = in(5, 6);
        if (same("NO LOCKOUT", out[15])) out[15] = "NoLockout";
        if (same("LOCKOUT WITH HEATING", out[15])) out[15] = "LockoutWithHeating";
        if (same("LOCKOUT WITH COMPRESSOR", out[15])) out[15] = "LockoutWithCompressor";
        if (same("FIXED MINIMUM", out[16])) out[16] = "FixedMinimum";
        if (same("PROPORTIONAL MINIMUM", out[16])) out[16] = "ProportionalMinimum";
        out[17] = in[18];
        out(18, 19) = "";
        out(20, 25) = in(19, 24);
        if (same("YES", out[22])) out[22] = "Yes";
        if (same("NO", out[22])) out[22] = "No";
        for (nFields = 25; nFields >= 1; --nFields) {
            if (!out[nFields].empty()) break;
        }
    }

    // CONTROLLER:SIMPLE
    void controllerSimple()
    {
        become("Controller:WaterCoil");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
        if (same("HUMRAT", in[2])) out[2] = "HumidityRatio";
        if (same("TEMPandHUMRAT", in[2])) out[2] = "TemperatureAndHumidityRatio";
    }

    // CONTROLLER:STAND ALONE ERV
    void controllerStandAloneErv()
    {
        become("ZoneHVAC:EnergyRecoveryVentilator:Controller");
        copyFields();
        if (same("EXHAUST AIR TEMP LIMIT", in[7])) out[7] = "ExhaustAirTemperatureLimit";
        if (same("NO EXHAUST AIR TEMP LIMIT", in[7])) out[7] = "NoExhaustAirTemperatureLimit";
        if (same("EXHAUST AIR ENTHALPY LIMIT", in[8])) out[8] = "ExhaustAirEnthalpyLimit";
        if (same("NO EXHAUST AIR ENTHALPY LIMIT", in[8])) out[8] = "NoExhaustAirEnthalpyLimit";
        if (same("YES", in[10])) out[10] = "Yes";
        if (same("NO", in[10])) out[10] = "No";
    }

    // ConvectionCoefficients
    void convectionCoefficients()
    {
        become("SurfaceProperty:ConvectionCoefficients");
        copyFields();
        if (same("Exterior", in[2])) out[2] = "Outside";
        if (same("Interior", in[2])) out[2] = "Inside";
        if (same("value", in[3])) out[3] = "Value";
        if (same("schedule", in[3])) out[3] = "Schedule";
        if (same("Exterior", in[6])) out[6] = "Outside";
        if (same("Interior", in[6])) out[6] = "Inside";
        if (same("value", in[7])) out[7] = "Value";
        if (same("schedule", in[7])) out[7] = "Schedule";
    }

    // ConvectionCoefficients:MultipleSurface
    void convectionCoefficientsMultipleSurface()
    {
        become("SurfaceProperty:ConvectionCoefficients:MultipleSurface");
        copyFields();
        if (same("Exterior", in[2])) out[2] = "Outside";
        if (same("Interior", in[2])) out[2] = "Inside";
        if (same("value", in[3])) out[3] = "Value";
        if (same("schedule", in[3])) out[3] = "Schedule";
        if (same("Exterior", in[6])) out[6] = "Outside";
        if (same("Interior", in[6])) out[6] = "Inside";
        if (same("value", in[7])) out[7] = "Value";
        if (same("schedule", in[7])) out[7] = "Schedule";
    }

    // COOLING TOWER:SINGLE SPEED
    void coolingTowerSingleSpeed()
    {
        become("CoolingTower:SingleSpeed");
        copyFields();
        if (same("UA and Design Water Flow Rate", in[10])) out[10] = "UFactorTimesAreaAndDesignWaterFlowRate";
        if (same("Nominal Capacity", in[10])) out[10] = "NominalCapacity";
        if (same("USER LOSS FACTOR", in[13])) out[13] = "LossFactor";
        if (same("SATURATED EXIT", in[13])) out[13] = "SaturatedExit";
        if (same("CONCENTRATION RATIO", in[16])) out[16] = "ConcentrationRatio";
        if (same("SCHEDULED RATE", in[16])) out[16] = "ScheduledRate";
    }

    // COOLING TOWER:TWO SPEED
    void coolingTowerTwoSpeed()
    {
        become("CoolingTower:TwoSpeed");
        copyFields();
        if (same("UA and Design Water Flow Rate", in[13])) out[13] = "UFactorTimesAreaAndDesignWaterFlowRate";
        if (same("Nominal Capacity", in[13])) out[13] = "NominalCapacity";
        if (same("USER LOSS FACTOR", in[17])) out[17] = "LossFactor";
        if (same("SATURATED EXIT", in[17])) out[17] = "SaturatedExit";
        if (same("CONCENTRATION RATIO", in[20])) out[20] = "ConcentrationRatio";
        if (same("SCHEDULED RATE", in[20])) out[20] = "ScheduledRate";
    }

    // COOLING TOWER:VARIABLE SPEED
    void coolingTowerVariableSpeed()
    {
        become("CoolingTower:VariableSpeed");
        copyFields();
        if (same("CoolTools CrossFlow", in[4])) out[4] = "CoolToolsCrossFlow";
        if (same("CoolTools User Defined", in[4])) out[4] = "CoolToolsUserDefined";
        if (same("YorkCalc User Defined", in[4])) out[4] = "YorkCalcUserDefined";
        if (same("USER LOSS FACTOR", in[18])) out[18] = "LossFactor";
        if (same("SATURATED EXIT", in[18])) out[18] = "SaturatedExit";
        if (same("CONCENTRATION RATIO", in[21])) out[21] = "ConcentrationRatio";
        if (same("SCHEDULED RATE", in[21])) out[21] = "ScheduledRate";
    }

    // CROSS MIXING
    void crossMixing()
    {
        become("ZoneCrossMixing");
        copyFields();
        if (same("flow/zone", in[4])) out[4] = "Flow/Zone";
        if (same("flow/person", in[4])) out[4] = "Flow/Person";
        if (same("flow/area", in[4])) out[4] = "Flow/Area";
        if (same("ACH", in[4])) out[4] = "AirChanges/Hour";
    }

    // Daylighting:Illuminance Map:Style
    void daylightingIlluminanceMapStyle()
    {
        become("OutputControl:IlluminanceMap:Style");
        copyFields();
        if (same("comma", in[1])) out[1] = "Comma";
        if (same("tab", in[1])) out[1] = "Tab";
        if (same("fixed", in[1])) out[1] = "Fixed";
    }

    // DEMAND MANAGER LIST
    void demandManagerList()
    {
        become("DemandManagerAssignmentList");
        copyFields();
        if (same("SEQUENTIAL", in[8])) out[8] = "Sequential";
        if (same("ALL", in[8])) out[8] = "All";
        for (int arg = 1; arg <= nFields; arg += 2) {
            // field 9 and every 2 thereafter is object type/choice
            if (same("DEMAND MANAGER:EXTERIOR LIGHTS", in[arg])) out[arg] = "DemandManager:ExteriorLights";
            if (same("DEMAND MANAGER:LIGHTS", in[arg])) out[arg] = "DemandManager:Lights";
            if (same("DEMAND MANAGER:ELECTRIC EQUIPMENT", in[arg])) out[arg] = "DemandManager:ElectricEquipment";
            if (same("DEMAND MANAGER:THERMOSTATS", in[arg])) out[arg] = "DemandManager:Thermostats";
        }
    }

    // DEMAND MANAGER:ELECTRIC EQUIPMENT
    void demandManagerElectricEquipment()
    {
        become("DemandManager:ElectricEquipment");
        copyFields();
        if (same("OFF", in[3])) out[3] = "Off";
        if (same("FIXED", in[3])) out[3] = "Fixed";
        if (same("ALL", in[7])) out[7] = "All";
        if (same("ROTATE MANY", in[7])) out[7] = "RotateMany";
        if (same("ROTATE ONE", in[7])) out[7] = "RotateOne";
    }

    // DEMAND MANAGER:EXTERIOR LIGHTS
    void demandManagerExteriorLights()
    {
        become("DemandManager:ExteriorLights");
        copyFields();
        if (same("OFF", in[3])) out[3] = "Off";
        if (same("FIXED", in[3])) out[3] = "Fixed";
        if (same("ALL", in[7])) out[7] = "All";
        if (same("ROTATE MANY", in[7])) out[7] = "RotateMany";
        if (same("ROTATE ONE", in[7])) out[7] = "RotateOne";
    }

    // DEMAND MANAGER:LIGHTS
    void demandManagerLights()
    {
        become("DemandManager:Lights");
        copyFields();
        if (same("OFF", in[3])) out[3] = "Off";
        if (same("FIXED", in[3])) out[3] = "Fixed";
        if (same("ALL", in[7])) out[7] = "All";
        if (same("ROTATE MANY", in[7])) out[7] = "RotateMany";
        if (same("ROTATE ONE", in[7])) out[7] = "RotateOne";
    }

    // DEMAND MANAGER:THERMOSTATS
    void demandManagerThermostats()
    {
        become("DemandManager:Thermostats");
        copyFields();
        if (same("OFF", in[3])) out[3] = "Off";
        if (same("FIXED", in[3])) out[3] = "Fixed";
        if (same("ALL", in[8])) out[8] = "All";
        if (same("ROTATE MANY", in[8])) out[8] = "RotateMany";
        if (same("ROTATE ONE", in[8])) out[8] = "RotateOne";
    }

    // DESICCANT DEHUMIDIFIER
    void desiccantDehumidifier()
    {
        become("Dehumidifier:Desiccant:System");
        copyFields();
        // field 3 is object type/choice
        if (same("Heat Exchanger:Desiccant:BalancedFlow", in[3])) out[3] = "HeatExchanger:Desiccant:BalancedFlow";
        // field 6 is object type/choice
        if (same("Fan:Simple:OnOff", in[6])) out[6] = "Fan:OnOff";
        if (same("Fan:Simple:ConstVolume", in[6])) out[6] = "Fan:ConstantVolume";
        if (same("Blow through", in[8])) out[8] = "BlowThrough";
        if (same("Draw through", in[8])) out[8] = "DrawThrough";
        // field 9 is object type/choice
        if (same("Coil:Electric:Heating", in[9])) out[9] = "Coil:Heating:Electric";
        if (same("Coil:Gas:Heating", in[9])) out[9] = "Coil:Heating:Gas";
        // field 12 is object type/choice
        if (same("Coil:DX:CoolingBypassFactorEmpirical", in[12])) out[12] = "Coil:Cooling:DX:SingleSpeed";
        if (same("Coil:DX:Multimode:CoolingEmpirical", in[12])) out[12] = "Coil:Cooling:DX:TwoStageWithHumidityControlMode";
    }

    // DESICCANT DEHUMIDIFIER:SOLID
    void desiccantDehumidifierSolid()
    {
        become("Dehumidifier:Desiccant:NoFans");
        copyFields();
        if (same("FIXED LEAVING HUMRAT SETPOINT:BYPASS", in[7])) out[7] = "LeavingMaximumHumidityRatioSetpoint";
        if (same("NODE LEAVING HUMRAT SETPOINT:BYPASS", in[7])) out[7] = "SystemNodeMaximumHumidityRatioSetpoint";
        // field 12 is object type/choice
        if (same("COIL:Electric:Heating", in[12])) out[12] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[12])) out[12] = "Coil:Heating:Gas";
        // field 14 is object type/choice
        if (same("FAN:SIMPLE:VariableVolume", in[14])) out[14] = "Fan:VariableVolume";
        if (same("FAN:SIMPLE:ConstVolume", in[14])) out[14] = "Fan:ConstantVolume";
        if (same("DEFAULT", in[16])) out[16] = "Default";
        if (same("USER CURVES", in[16])) out[16] = "UserCurves";
    }

    // DesignDay
    void designDay()
    {
        become("SizingPeriod:DesignDay");
        copyFields();
        if (same("Wet-Bulb", in[15])) out[15] = "WetBulb";
        if (same("Dew-Point", in[15])) out[15] = "DewPoint";
        if (same("Humidity-Ratio", in[15])) out[15] = "HumidityRatio";
        if (same("Delta", in[17])) out[17] = "DifferenceSchedule";
        if (same("Multiplier", in[17])) out[17] = "MultiplierSchedule";
        if (same("Default Multipliers", in[17])) out[17] = "DefaultMultipliers";
        if (same("ASHRAE ClearSky", in[19])) out[19] = "ASHRAEClearSky";
        if (same("Zhang Huang", in[19])) out[19] = "ZhangHuang";
    }

    // DXSystem:AirLoop
    void dxSystemAirLoop()
    {
        become("AirLoopHVAC:UnitaryCoolOnly");
        copyFields();
        // field 6 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[6])) out[6] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[6])) out[6] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        if (same("COIL:DX:MultiSpeed:CoolingEmpirical", in[6])) out[6] = "Coil:Cooling:DX:TwoSpeed";
        if (same("COIL:DX:MultiMode:CoolingEmpirical", in[6])) out[6] = "Coil:Cooling:DX:TwoStageWithHumidityControlMode";
    }

    // EARTHTUBE
    void earthtube()
    {
        become("ZoneEarthtube");
        copyFields();
        if (same("Heavy and saturated", in[15])) out[15] = "HeavyAndSaturated";
        if (same("Heavy and damp", in[15])) out[15] = "HeavyAndDamp";
        if (same("Heavy and dry", in[15])) out[15] = "HeavyAndDry";
        if (same("Light and dry", in[15])) out[15] = "LightAndDry";
    }

    // Economics:Component Cost:Line Item
    void economicsComponentCostLineItem()
    {
        become("ComponentCost:LineItem");
        copyFields();
        if (same("GENERAL", in[3])) out[3] = "General";
        if (same("CONSTRUCTION", in[3])) out[3] = "Construction";
        if (same("COIL:DX", in[3])) out[3] = "Coil:DX";
        if (same("COIL:DX:COOLINGBYPASSFACTOREMPIRICAL", in[3])) out[3] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:GAS:HEATING", in[3])) out[3] = "Coil:Heating:Gas";
        if (same("CHILLER:ELECTRIC", in[3])) out[3] = "Chiller:Electric";
        if (same("DAYLIGHTING:DETAILED", in[3])) out[3] = "Daylighting:Controls";
        if (same("SURFACE:SHADING:ATTACHED", in[3])) out[3] = "Shading:Zone:Detailed";
        if (same("LIGHTS", in[3])) out[3] = "Lights";
        if (same("GENERATOR:PV:SIMPLE", in[3])) out[3] = "Generator:Photovoltaic";
    }

    // Economics:Tariff
    void economicsTariff()
    {
        become("UtilityCost:Tariff");
        copyFields();
        if (same("quarterHour", in[9])) out[9] = "QuarterHour";
        if (same("halfHour", in[9])) out[9] = "HalfHour";
        if (same("fullHour", in[9])) out[9] = "FullHour";
        if (same("day", in[9])) out[9] = "Day";
        if (same("week", in[9])) out[9] = "Week";
        if (same("buyFromUtility", in[15])) out[15] = "BuyFromUtility";
        if (same("sellToUtility", in[15])) out[15] = "SellToUtility";
        if (same("netMetering", in[15])) out[15] = "NetMetering";
    }

    // ELECTRIC EQUIPMENT
    void electricEquipment()
    {
        become("ElectricEquipment");
        copyFields();
        if (same("Equipment Level", in[4])) out[4] = "EquipmentLevel";
        if (same("Watts/area", in[4])) out[4] = "Watts/Area";
        if (same("Watts/person", in[4])) out[4] = "Watts/Person";
    }

    // ELECTRIC LOAD CENTER:DISTRIBUTION
    void electricLoadCenterDistribution()
    {
        become("ElectricLoadCenter:Distribution");
        out(1, 2) = in(1, 2);
        if (same(in[3], "BASELOAD")) {
            out[3] = "Baseload";
        } else if (same(in[3], "DEMAND LIMIT")) {
            out[3] = "DemandLimit";
        } else if (same(in[3], "TRACK ELECTRICAL")) {
            out[3] = "TrackElectrical";
        } else if (same(in[3], "TRACK SCHEDULE")) {
            out[3] = "TrackSchedule";
        } else if (same(in[3], "TRACK METER")) {
            out[3] = "TrackMeter";
        } else if (same(in[3], "FOLLOW THERMAL")) {
            out[3] = "FollowThermal";
        } else if (same(in[3], "FOLLOW THERMAL LIMIT ELECTRICAL")) {
            out[3] = "FollowThermalLimitElectrical";
        } else {
            out[3] = in[3];
            writeLine("Output:PreprocessorMessage," + title() + ",Warning,");
            writeLine("ELECTRIC LOAD CENTER:DISTRIBUTION/ElectricLoadCenter:Distribution - ,");
            writeLine("Illegal Generator Operation Scheme Type specified=,");
            writeLine(in[3] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out(4, 6) = in(4, 6);
        int totGenCount = 0;
        int totPVCount = 0;
        for (int inNum = 1; inNum <= idf.size(); ++inNum) {
            if (same(idf[inNum].name, "ELECTRIC LOAD CENTER:GENERATORS")) {
                if (same(idf[inNum].alphas[1], in[2])) {
                    for (int inNum2 = 3; inNum2 <= idf[inNum].alphas.size(); inNum2 += 3) {
                        ++totGenCount;
                        if (find(upper(idf[inNum].alphas[inNum2]), "PV") > 0) ++totPVCount;
                    }
                    break;
                }
            }
        }
        if (totGenCount == totPVCount) {
            out[7] = "DirectCurrentWithInverter";
        } else if (totPVCount == 0) {
            out[7] = "AlternatingCurrent";
        } else {
            out[7] = "MixedPVandOtherInGenerators";
            writeLine("Output:PreprocessorMessage," + title() +
                      ",Severe,ELECTRIC LOAD CENTER:DISTRIBUTION - Mixed PV and other Generators specified=" + in[2] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        if (out[7] == "DirectCurrentWithInverter") {
            // add inverter object
            nFields = 8;
            out[8] = sub(in[1], 1, std::min(in[1].size(), 90)) + " Inverter"; // From original electric center object
            write("ElectricLoadCenter:Distribution", nFields, out, newObject);
            newObject = definition("ElectricLoadCenter:Inverter:Simple");
            out[1] = sub(in[1], 1, std::min(in[1].size(), 90)) + " Inverter"; // From original electric center object
            out[2] = out[1] + " always on";
            out(3, 4) = " ";
            float avePV = 0.0f;
            totPVCount = 0;
            for (int inNum = 1; inNum <= idf.size(); ++inNum) {
                if (same(idf[inNum].name, "ELECTRIC LOAD CENTER:GENERATORS")) {
                    if (same(idf[inNum].alphas[1], in[2])) {
                        for (int inNum2 = 3; inNum2 <= idf[inNum].alphas.size(); inNum2 += 3) {
                            if (find(upper(idf[inNum].alphas[inNum2]), "PV") > 0) {
                                if (same(idf[inNum].alphas[inNum2], "GENERATOR:PV:SIMPLE") ||
                                    same(idf[inNum].alphas[inNum2], "GENERATOR:PV:EQUIVALENT ONE-DIODE") ||
                                    same(idf[inNum].alphas[inNum2], "GENERATOR:PV:SANDIA")) {
                                    ++totPVCount;
                                    for (int inNum3 = 1; inNum3 <= idf.size(); ++inNum3) {
                                        if (same(idf[inNum3].name, "GENERATOR:PV:SIMPLE")) {
                                            if (!same(idf[inNum3].alphas[1], idf[inNum].alphas[inNum2 - 1])) continue;
                                            avePV += number(idf[inNum3].numbers[2]);
                                            break;
                                        }
                                        if (same(idf[inNum3].name, "GENERATOR:PV:EQUIVALENT ONE-DIODE")) {
                                            if (!same(idf[inNum3].alphas[1], idf[inNum].alphas[inNum2 - 1])) continue;
                                            avePV += number(idf[inNum3].numbers[21]);
                                            break;
                                        }
                                        if (same(idf[inNum3].name, "GENERATOR:PV:SANDIA")) {
                                            if (!same(idf[inNum3].alphas[1], idf[inNum].alphas[inNum2 - 1])) continue;
                                            avePV += number(idf[inNum3].numbers[3]);
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            }
            if (totPVCount > 0) {
                avePV = avePV / static_cast<float>(totPVCount);
            } else {
                avePV = 0.0f;
            }
            out[5] = fixed(avePV, 20, 3);
            out[5] = ltrim(out[5]);
            nFields = 5;
            write("ElectricLoadCenter:Inverter:Simple", nFields, out, newObject);
            // now availability schedule
            newObject = definition("Schedule:Compact");
            out[1] = out[2];
            out[2] = "Any Number";
            out[3] = "Through: 12/31";
            out[4] = "For: AllDays";
            out[5] = "Until: 24:00";
            out[6] = "1";
            nFields = 6;
            write("Schedule:Compact", nFields, out, newObject);
        } else {
            nFields = 7;
            write("ElectricLoadCenter:Distribution", nFields, out, newObject);
        }
        written();
    }

    // ELECTRIC LOAD CENTER:GENERATORS
    void electricLoadCenterGenerators()
    {
        become("ElectricLoadCenter:Generators");
        copyFields();
        for (int arg = 3; arg <= nFields; arg += 5) {
            // field 3 and every 5 thereafter is object type/choice
            if (same("GENERATOR:IC ENGINE", in[arg])) out[arg] = "Generator:InternalCombustionEngine";
            if (same("GENERATOR:COMBUSTION TURBINE", in[arg])) out[arg] = "Generator:CombustionTurbine";
            if (same("GENERATOR:FUEL CELL", in[arg])) out[arg] = "Generator:FuelCell";
            if (same("GENERATOR:MICRO CHP", in[arg])) out[arg] = "Generator:MicroCHP";
            if (same("GENERATOR:PV:EQUIVALENT ONE-DIODE", in[arg])) out[arg] = "Generator:Photovoltaic";
            if (same("GENERATOR:PV:SANDIA", in[arg])) out[arg] = "Generator:Photovoltaic";
            if (same("GENERATOR:PV:SIMPLE", in[arg])) out[arg] = "Generator:Photovoltaic";
        }
    }

    // ExteriorFuelEquipment
    void exteriorFuelEquipment()
    {
        become("Exterior:FuelEquipment");
        copyFields();
        if (same("PurchasedHeating", in[2])) out[2] = "DistrictHeating";
        if (same("PurchasedCooling", in[2])) out[2] = "DistrictCooling";
    }

    // ExteriorLights
    void exteriorLights()
    {
        become("Exterior:Lights");
        copyFields();
        if (same("Schedule Only", in[4])) out[4] = "ScheduleNameOnly";
        if (same("Astronomical Clock", in[4])) out[4] = "AstronomicalClock";
    }

    // FAN COIL UNIT:4 PIPE
    void fanCoilUnit4Pipe()
    {
        become("ZoneHVAC:FourPipeFanCoil");
        copyFields();
        // field 21 is object type/choice
        if (same("COIL:Water:Cooling", in[21])) out[21] = "Coil:Cooling:Water";
        if (same("COIL:Water:DetailedFlatCooling", in[21])) out[21] = "Coil:Cooling:Water:DetailedGeometry";
        if (same("COIL:Water:CoolingHeatExchangerAssisted", in[21])) out[21] = "CoilSystem:Cooling:Water:HeatExchangerAssisted";
    }

    // FluidNames
    void fluidNames()
    {
        become("FluidProperties:Names");
        copyFields();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same("REFRIGERANT", in[arg])) out[arg] = "Refrigerant";
            if (same("GLYCOL", in[arg])) out[arg] = "Glycol";
        }
    }

    // FluidPropertyConcentration
    void fluidPropertyConcentration()
    {
        become("FluidProperties:Concentration");
        copyFields();
        if (same("DENSITY", in[2])) out[2] = "Density";
        if (same("SPECIFICHEAT", in[2])) out[2] = "SpecificHeat";
        if (same("CONDUCTIVITY", in[2])) out[2] = "Conductivity";
        if (same("VISCOSITY", in[2])) out[2] = "Viscosity";
    }

    // FluidPropertySaturated
    void fluidPropertySaturated()
    {
        become("FluidProperties:Saturated");
        copyFields();
        if (same("ENTHALPY", in[2])) out[2] = "Enthalpy";
        if (same("DENSITY", in[2])) out[2] = "Density";
        if (same("SPECIFICHEAT", in[2])) out[2] = "SpecificHeat";
        if (same("PRESSURE", in[2])) out[2] = "Pressure ";
        if (same("FLUID", in[3])) out[3] = "Fluid";
        if (same("FLUIDGAS", in[3])) out[3] = "FluidGas";
    }

    // FluidPropertySuperheated
    void fluidPropertySuperheated()
    {
        become("FluidProperties:Superheated");
        copyFields();
        if (same("ENTHALPY", in[2])) out[2] = "Enthalpy";
        if (same("DENSITY", in[2])) out[2] = "Density";
        if (same("SPECIFICHEAT", in[2])) out[2] = "SpecificHeat";
    }

    // FURNACE:HEATCOOL
    void furnaceHeatcool()
    {
        become("AirLoopHVAC:Unitary:Furnace:HeatCool");
        copyFields();
        // field 12 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[12])) out[12] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[12])) out[12] = "Fan:ConstantVolume";
        if (same("blow through", in[14])) out[14] = "BlowThrough";
        if (same("draw through", in[14])) out[14] = "DrawThrough";
        // field 15 is object type/choice
        if (same("COIL:GAS:HEATING", in[15])) out[15] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[15])) out[15] = "Coil:Heating:Electric";
        // field 17 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[17])) out[17] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[17])) out[17] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        if (same("NONE", in[19])) out[19] = "None";
        if (same("MULTIMODE", in[19])) out[19] = "Multimode";
        if (same("COOLREHEAT", in[19])) out[19] = "CoolReheat";
        // field 20 is object type/choice
        if (same("COIL:GAS:HEATING", in[20])) out[20] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[20])) out[20] = "Coil:Heating:Electric";
        if (same("COIL:DESUPERHEATER:HEATING", in[20])) out[20] = "Coil:Heating:Desuperheater";
    }

    // FURNACE:HEATONLY
    void furnaceHeatonly()
    {
        become("AirLoopHVAC:Unitary:Furnace:HeatOnly");
        copyFields();
        // field 10 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[10])) out[10] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[10])) out[10] = "Fan:ConstantVolume";
        if (same("blow through", in[12])) out[12] = "BlowThrough";
        if (same("draw through", in[12])) out[12] = "DrawThrough";
        // field 13 is object type/choice
        if (same("COIL:GAS:HEATING", in[13])) out[13] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[13])) out[13] = "Coil:Heating:Electric";
    }

    // GAS EQUIPMENT
    void gasEquipment()
    {
        become("GasEquipment");
        copyFields();
        if (same("Equipment Level", in[4])) out[4] = "EquipmentLevel";
        if (same("Watts/area", in[4])) out[4] = "Watts/Area";
        if (same("Watts/person", in[4])) out[4] = "Watts/Person";
    }

    // GENERATOR:FUEL CELL:AIR SUPPLY
    void generatorFuelCellAirSupply()
    {
        become("Generator:FuelCell:AirSupply");
        copyFields();
        if (same("Air Ratio by Stoics", in[5])) out[5] = "AirRatiobyStoics";
        if (same("Quadratic Function of Electric Power", in[5])) out[5] = "QuadraticFunctionofElectricPower";
        if (same("Quadratic Function of Fuel Rate", in[5])) out[5] = "QuadraticFunctionofFuelRate";
        if (same("No Recovery", in[10])) out[10] = "NoRecovery";
        if (same("Recover Burner Inverter Storage", in[10])) out[10] = "RecoverBurnerInverterStorage";
        if (same("Recover Auxiliary Burner", in[10])) out[10] = "RecoverAuxiliaryBurner";
        if (same("Recover Inverter and Storage", in[10])) out[10] = "RecoverInverterandStorage";
        if (same("Recover Inverter", in[10])) out[10] = "RecoverInverter";
        if (same("Recover Electrical Storage", in[10])) out[10] = "RecoverElectricalStorage";
        // args(11)
        if (same("Ambient Air", in[11])) out[11] = "AmbientAir";
        if (same("User Defined Constituents", in[11])) out[11] = "UserDefinedConstituents";
        for (int arg = 13; arg <= nFields; arg += 2) {
            if (same("CARBON DIOXIDE", in[arg])) out[arg] = "CarbonDioxide";
            if (same("NITROGEN", in[arg])) out[arg] = "Nitrogen";
            if (same("OXYGEN", in[arg])) out[arg] = "Oxygen";
            if (same("WATER", in[arg])) out[arg] = "Water";
            if (same("ARGON", in[arg])) out[arg] = "Argon";
        }
    }

    // GENERATOR:FUEL CELL:AUXILIARY HEATER
    void generatorFuelCellAuxiliaryHeater()
    {
        become("Generator:FuelCell:AuxiliaryHeater");
        copyFields();
        if (same("Surrounding Zone", in[6])) out[6] = "SurroundingZone";
        if (same("Air Inlet for Fuel Cell", in[6])) out[6] = "AirInletForFuelCell";
    }

    // GENERATOR:FUEL CELL:ELECTRICAL STORAGE
    void generatorFuelCellElectricalStorage()
    {
        become("Generator:FuelCell:ElectricalStorage");
        copyFields();
        if (same("Simple Efficiency with Constraints", in[2])) out[2] = "SimpleEfficiencyWithConstraints";
    }

    // GENERATOR:FUEL CELL:EXHAUST GAS TO WATER HEAT EXCHANGER
    void generatorFuelCellExhaustGasToWaterHeatExchanger()
    {
        become("Generator:FuelCell:ExhaustGasToWaterHeatExchanger");
        copyFields();
        if (same("Fixed Effectiveness", in[6])) out[6] = "FixedEffectiveness";
        if (same("LMTD Empirical UAeff", in[6])) out[6] = "EmpiricalUAeff";
        if (same("LMTD Fundemental UAeff", in[6])) out[6] = "FundementalUAeff";
    }

    // GENERATOR:FUEL CELL:POWER MODULE
    void generatorFuelCellPowerModule()
    {
        become("Generator:FuelCell:PowerModule");
        copyFields();
        if (same("Constant Rate", in[22])) out[22] = "ConstantRate";
        if (same("UA for Process Gas Temperature", in[22])) out[22] = "UAForProcessGasTemperature";
        if (same("Quadratic Function of Fuel Rate", in[22])) out[22] = "QuadraticFunctionOfFuelRate";
    }

    // GENERATOR:FUEL CELL:WATER SUPPLY
    void generatorFuelCellWaterSupply()
    {
        become("Generator:FuelCell:WaterSupply");
        copyFields();
        if (same("Temperature from Air Node", in[5])) out[5] = "TemperatureFromAirNode";
        if (same("Temperature from Water Node", in[5])) out[5] = "TemperatureFromWaterNode";
        if (same("Temperature from Schedule", in[5])) out[5] = "TemperatureFromSchedule";
        if (same("Mains Water Temperature", in[5])) out[5] = "MainsWaterTemperature";
    }

    // GENERATOR:FUEL SUPPLY
    void generatorFuelSupply()
    {
        become("Generator:FuelSupply");
        copyFields();
        if (same("Temperature from Air Node", in[2])) out[2] = "TemperatureFromAirNode";
        if (same("Gaseous Constituents", in[7])) out[7] = "GaseousConstituents";
        if (same("Liquid Generic", in[7])) out[7] = "LiquidGeneric";
        for (int arg = 13; arg <= nFields; arg += 2) {
            if (same("CARBON DIOXIDE", in[arg])) out[arg] = "CarbonDioxide";
            if (same("NITROGEN", in[arg])) out[arg] = "Nitrogen";
            if (same("OXYGEN", in[arg])) out[arg] = "Oxygen";
            if (same("WATER", in[arg])) out[arg] = "Water";
            if (same("ARGON", in[arg])) out[arg] = "Argon";
            if (same("HYDROGEN", in[arg])) out[arg] = "Hydrogen";
            if (same("METHANE", in[arg])) out[arg] = "Methane";
            if (same("ETHANE", in[arg])) out[arg] = "Ethane";
            if (same("PROPANE", in[arg])) out[arg] = "Propane";
            if (same("BUTANE", in[arg])) out[arg] = "Butane";
            if (same("PENTANE", in[arg])) out[arg] = "Pentane";
            if (same("HEXANE", in[arg])) out[arg] = "Hexane";
            if (same("METHANOL", in[arg])) out[arg] = "Methanol";
            if (same("ETHANOL", in[arg])) out[arg] = "Ethanol";
        }
    }

    // GENERATOR:MICRO CHP:NON NORMALIZED PARAMETERS
    void generatorMicroChpNonNormalizedParameters()
    {
        become("Generator:MicroCHP:NonNormalizedParameters");
        copyFields();
        if (same("Plant Control", in[8])) out[8] = "PlantControl";
        if (same("Internal Control", in[8])) out[8] = "InternalControl";
        if (same("Nominal Engine Temperature", in[19])) out[19] = "NominalEngineTemperature";
        if (same("Time Delay", in[19])) out[19] = "TimeDelay";
        if (same("Mandatory Cool-Down", in[27])) out[27] = "MandatoryCoolDown";
        if (same("Optional Cool-Down", in[27])) out[27] = "OptionalCoolDown";
    }

    // GENERATOR:MICROTURBINE
    void generatorMicroturbine()
    {
        objectName = "Generator:MicroTurbine";
        copyFields();
        if (same("Plant Control", in[22])) out[22] = "PlantControl";
        if (same("Internal Control", in[22])) out[22] = "InternalControl";
    }

    // GENERATOR:PV:EQUIVALENT ONE-DIODE
    void generatorPvEquivalentOneDiode()
    {
        become("Generator:Photovoltaic");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = "PhotovoltaicPerformance:EquivalentOne-Diode";
        out[4] = in[1] + " Performance";
        if (same(in[4], "DECOUPLED NOCT CONDITIONS")) {
            out[5] = "Decoupled";
        } else if (same(in[4], "DECOUPLED ULLEBERG DYNAMIC")) {
            out[5] = "DecoupledUllebergDynamic";
        } else if (same(in[4], "INTEGRATED SURFACE OUTSIDE FACE")) {
            out[5] = "IntegratedSurfaceOutsideFace";
        } else if (same(in[4], "INTEGRATED TRANSPIRED COLLECTOR")) {
            out[5] = "IntegratedTranspiredCollector";
        } else if (same(in[4], "INTEGRATED EXTERIOR VENTED CAVITY")) {
            out[5] = "IntegratedExteriorVentedCavity";
        } else {
            out[5] = in[4];
            writeLine("Output:PreprocessorMessage," + title() + ",Severe,");
            writeLine("GENERATOR:PV:EQUIVALENT ONE-DIODE/Generator:Photovoltaic - ");
            writeLine("invalid Integration and Cell Temperature Mode=,");
            writeLine(in[4] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out[6] = in[6];
        out[7] = in[7];
        nFields = 7;
        write();
        newObject = definition("PhotovoltaicPerformance:EquivalentOne-Diode");
        out[1] = in[1] + " Performance";
        if (number(in[11]) > 100000.0f) {
            out[2] = "CrystallineSilicon";
        } else {
            out[2] = "AmorphousSilicon";
        }
        out[3] = in[5];
        out(4, 20) = in(8, 24);
        nFields = 20;
        write("PhotovoltaicPerformance:EquivalentOne-Diode", nFields, out, newObject);
        written();
    }

    // GENERATOR:PV:SANDIA
    void generatorPvSandia()
    {
        become("Generator:Photovoltaic");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = "PhotovoltaicPerformance:Sandia";
        out[4] = in[4];
        if (same(in[5], "SANDIA RACK")) {
            out[5] = "Decoupled";
        } else if (same(in[5], "EPLUS INTEGRATED")) {
            out[5] = "IntegratedSurfaceOutsideFace";
        } else if (same(in[5], "INTEGRATED TRANSPIRED COLLECTOR")) {
            out[5] = "IntegratedTranspiredCollector";
        } else if (same(in[5], "INTEGRATED EXTERIOR VENTED CAVITY")) {
            out[5] = "IntegratedExteriorVentedCavity";
        } else {
            out[5] = in[4];
            writeLine("Output:PreprocessorMessage," + title() + ",Severe,");
            writeLine("GENERATOR:PV:SANDIA/Generator:Photovoltaic - ");
            writeLine("invalid Simulation Temperature modeling Mode=,");
            writeLine(in[5] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out[6] = in[7];
        out[7] = in[6];
        nFields = 7;
    }

    // GENERATOR:PV:SIMPLE
    void generatorPvSimple()
    {
        become("Generator:Photovoltaic");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = "PhotovoltaicPerformance:Simple";
        out[4] = in[1] + " Performance";
        if (same(in[6], "DECOUPLED")) {
            out[5] = "Decoupled";
        } else if (same(in[6], "INTEGRATED")) {
            out[5] = "IntegratedSurfaceOutsideFace";
        } else if (same(in[6], "INTEGRATED TRANSPIRED COLLECTOR")) {
            out[5] = "IntegratedTranspiredCollector";
        } else if (same(in[6], "INTEGRATED EXTERIOR VENTED CAVITY")) {
            out[5] = "IntegratedExteriorVentedCavity";
        } else {
            out[5] = in[6];
            writeLine("Output:PreprocessorMessage," + title() + ",Severe,");
            writeLine("GENERATOR:PV:SIMPLE/Generator:Photovoltaic - ");
            writeLine("invalid HeatTransfer Surface Integration Mode=,");
            writeLine(in[6] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out(6, 7) = "1.0";
        nFields = 7;
        write();
        newObject = definition("PhotovoltaicPerformance:Simple");
        out[1] = in[1] + " Performance";
        out[2] = in[4];
        if (same(in[7], "FIXED")) {
            out[3] = "Fixed";
        } else if (same(in[7], "SCHEDULED")) {
            out[3] = "Scheduled";
        } else {
            out[3] = in[7];
        }
        out[4] = in[8];
        out[5] = in[9];
        nFields = 5;
        write("PhotovoltaicPerformance:Simple", nFields, out, newObject);
        written();
    }

    // GROUND HEAT EXCHANGER:SURFACE
    void groundHeatExchangerSurface()
    {
        become("GroundHeatExchanger:Surface");
        copyFields();
        if (same("GROUND", in[11])) out[11] = "Ground";
        if (same("EXPOSED", in[11])) out[11] = "Exposed";
    }

    // GROUNDWATER WELL
    void groundwaterWell()
    {
        become("WaterUse:Well");
        copyFields();
        if (same("CONSTANT", in[10])) out[10] = "Constant";
        if (same("SCHEDULED", in[10])) out[10] = "Scheduled";
    }

    // HEADERED PUMPS:SIMPLE:CONSTANT SPEED
    void headeredPumpsSimpleConstantSpeed()
    {
        become("HeaderedPumps:ConstantSpeed");
        copyFields();
        if (same("SEQUENTIAL", in[6])) out[6] = "Sequential";
        if (same("CONTINUOUS", in[11])) out[11] = "Continuous";
        if (same("INTERMITTENT", in[11])) out[11] = "Intermittent";
    }

    // HEADERED PUMPS:SIMPLE:VARIABLE SPEED
    void headeredPumpsSimpleVariableSpeed()
    {
        become("HeaderedPumps:VariableSpeed");
        copyFields();
        if (same("SEQUENTIAL", in[6])) out[6] = "Sequential";
        if (same("CONTINUOUS", in[16])) out[16] = "Continuous";
        if (same("INTERMITTENT", in[16])) out[16] = "Intermittent";
    }

    // HEAT EXCHANGER:AIR TO AIR:FLAT PLATE
    void heatExchangerAirToAirFlatPlate()
    {
        become("HeatExchanger:AirToAir:FlatPlate");
        copyFields();
        if (same("Counter Flow", in[3])) out[3] = "CounterFlow";
        if (same("Parallel Flow", in[3])) out[3] = "ParallelFlow";
        if (same("Cross Flow Both Unmixed", in[3])) out[3] = "CrossFlowBothUnmixed";
        if (same("yes", in[4])) out[4] = "Yes";
        if (same("no", in[4])) out[4] = "No";
    }

    // HEAT EXCHANGER:AIR TO AIR:GENERIC
    void heatExchangerAirToAirGeneric()
    {
        become("HeatExchanger:AirToAir:SensibleAndLatent");
        copyFields();
        if (same("Exhaust air recirculation", in[19])) out[19] = "ExhaustAirRecirculation";
        if (same("Exhaust only", in[19])) out[19] = "ExhaustOnly";
        if (same("Minimum exhaust temperature", in[19])) out[19] = "MinimumExhaustTemperature";
    }

    // HEAT EXCHANGER:DESICCANT:BALANCEDFLOW
    void heatExchangerDesiccantBalancedflow()
    {
        become("HeatExchanger:Desiccant:BalancedFlow");
        copyFields();
        // field 7 is object type/choice
        if (same("Heat Exchanger:Desiccant:BalancedFlow:Performance Data Type 1", in[7])) {
            out[7] = "HeatExchanger:Desiccant:BalancedFlow:PerformanceDataType1";
        }
    }

    // HEAT EXCHANGER:HYDRONIC:FREE COOLING
    void heatExchangerHydronicFreeCooling()
    {
        become("HeatExchanger:Hydronic");
        copyFields();
        // field 3 is object type
        out[3] = renamedObject(in[3]);
        if (same("WETBULB", in[11])) out[11] = "WetBulbTemperature";
        if (same("DRYBULB", in[11])) out[11] = "DryBulbTemperature";
        if (same("SCHEDULE", in[11])) out[11] = "Schedule";
        if (same("LOOP", in[11])) out[11] = "Loop";
        if (same("IDEAL", in[13])) out[13] = "Ideal";
        if (same("UA-EFFECTIVENESS", in[13])) out[13] = "UFactorTimesAreaEffectiveness";
    }

    // HEAT EXCHANGER:PLATE:FREE COOLING
    void heatExchangerPlateFreeCooling()
    {
        become("HeatExchanger:Plate");
        copyFields();
        // field 3 is object type
        out[3] = renamedObject(in[3]);
        if (same("IDEAL", in[10])) out[10] = "Ideal";
        if (same("UA-EFFECTIVENESS", in[10])) out[10] = "UFactorTimesAreaEffectiveness";
    }

    // HEAT EXCHANGER:WATERSIDE ECONOMIZER
    void heatExchangerWatersideEconomizer()
    {
        become("HeatExchanger:WatersideEconomizer");
        copyFields();
        if (same("PLATEFRAME", in[2])) out[2] = "PlateFrame";
        if (same("COUNTERFLOW", in[2])) out[2] = "CounterFlow";
        if (same("PARALLELFLOW", in[2])) out[2] = "ParallelFlow";
        if (same("IDEAL", in[2])) out[2] = "Ideal";
    }

    // HEAT PUMP:WATER HEATER
    void heatPumpWaterHeater()
    {
        become("WaterHeater:HeatPump");
        copyFields();
        if (same("SCHEDULE", in[9])) out[9] = "Schedule";
        if (same("ZONE AIR ONLY", in[9])) out[9] = "ZoneAirOnly";
        if (same("OUTDOOR AIR ONLY", in[9])) out[9] = "OutdoorAirOnly";
        if (same("ZONE AND OUTDOOR AIR", in[9])) out[9] = "ZoneAndOutdoorAir";
        // field 17 is object type/choice
        if (same("WATER HEATER:MIXED", in[17])) out[17] = "WaterHeater:Mixed";
        // field 21 is object type/choice
        if (same("COIL:DX:HEATPUMPWATERHEATER", in[21])) out[21] = "Coil:WaterHeating:AirToWaterHeatPump";
        if (same("SCHEDULE", in[24])) out[24] = "Schedule";
        if (same("ZONE", in[24])) out[24] = "Zone";
        if (same("EXTERIOR", in[24])) out[24] = "Outdoors";
        // field 26 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[26])) out[26] = "Fan:OnOff";
        if (same("blow through", in[28])) out[28] = "BlowThrough";
        if (same("draw through", in[28])) out[28] = "DrawThrough";
        if (same("ZONE", in[31])) out[31] = "Zone";
        if (same("EXTERIOR", in[31])) out[31] = "Outdoors";
    }

    // HIGH TEMP RADIANT SYSTEM
    void highTempRadiantSystem()
    {
        become("ZoneHVAC:HighTemperatureRadiant");
        copyFields();
        if (same("GAS", in[5])) out[5] = "Gas";
        if (same("ELECTRIC", in[5])) out[5] = "Electric";
        if (same("MAT", in[10])) out[10] = "MeanAirTemperature";
        if (same("MRT", in[10])) out[10] = "MeanRadiantTemperature";
        if (same("OPERATIVE", in[10])) out[10] = "OperativeTemperature";
        if (same("MATSP", in[10])) out[10] = "MeanAirTemperatureSetpoint";
        if (same("MRTSP", in[10])) out[10] = "MeanRadiantTemperatureSetpoint";
        if (same("OPERATIVESP", in[10])) out[10] = "OperativeTemperatureSetpoint";
    }

    // HOT WATER EQUIPMENT
    void hotWaterEquipment()
    {
        become("HotWaterEquipment");
        copyFields();
        if (same("Equipment Level", in[4])) out[4] = "EquipmentLevel";
        if (same("Watts/area", in[4])) out[4] = "Watts/Area";
        if (same("Watts/person", in[4])) out[4] = "Watts/Person";
    }

    // INFILTRATION
    void infiltration()
    {
        become("ZoneInfiltration");
        copyFields();
        if (same("flow/zone", in[4])) out[4] = "Flow/Zone";
        if (same("flow/area", in[4])) out[4] = "Flow/Area";
        if (same("flow/exteriorarea", in[4])) out[4] = "Flow/ExteriorArea";
        if (same("flow/exteriorwallarea", in[4])) out[4] = "Flow/ExteriorWallArea";
        if (same("ACH", in[4])) out[4] = "AirChanges/Hour";
    }

    // LIGHTS
    void lights()
    {
        objectName = "Lights";
        copyFields();
        if (same("Lighting Level", in[4])) out[4] = "LightingLevel";
        if (same("Watts/area", in[4])) out[4] = "Watts/Area";
        if (same("Watts/person", in[4])) out[4] = "Watts/Person";
    }

    // LOW TEMP RADIANT SYSTEM:CONSTANT FLOW
    void lowTempRadiantSystemConstantFlow()
    {
        become("ZoneHVAC:LowTemperatureRadiant:ConstantFlow");
        copyFields();
        if (same("MAT", in[7])) out[7] = "MeanAirTemperature";
        if (same("MRT", in[7])) out[7] = "MeanRadiantTemperature";
        if (same("OPERATIVE", in[7])) out[7] = "OperativeTemperature";
        if (same("ODB", in[7])) out[7] = "OutdoorDryBulbTemperature";
        if (same("OWB", in[7])) out[7] = "OutdoorWetBulbTemperature";
    }

    // LOW TEMP RADIANT SYSTEM:ELECTRIC
    void lowTempRadiantSystemElectric()
    {
        become("ZoneHVAC:LowTemperatureRadiant:Electric");
        copyFields();
        if (same("MAT", in[6])) out[6] = "MeanAirTemperature";
        if (same("MRT", in[6])) out[6] = "MeanRadiantTemperature";
        if (same("OPERATIVE", in[6])) out[6] = "OperativeTemperature";
        if (same("ODB", in[6])) out[6] = "OutdoorDryBulbTemperature";
        if (same("OWB", in[6])) out[6] = "OutdoorWetBulbTemperature";
    }

    // LOW TEMP RADIANT SYSTEM:HYDRONIC
    void lowTempRadiantSystemHydronic()
    {
        become("ZoneHVAC:LowTemperatureRadiant:VariableFlow");
        copyFields();
        if (same("MAT", in[7])) out[7] = "MeanAirTemperature";
        if (same("MRT", in[7])) out[7] = "MeanRadiantTemperature";
        if (same("OPERATIVE", in[7])) out[7] = "OperativeTemperature";
        if (same("ODB", in[7])) out[7] = "OutdoorDryBulbTemperature";
        if (same("OWB", in[7])) out[7] = "OutdoorWetBulbTemperature";
    }

    // MATERIAL:WINDOWBLIND
    void materialWindowblind()
    {
        become("WindowMaterial:Blind");
        copyFields();
        if (same("HORIZONTAL", in[2])) out[2] = "Horizontal";
        if (same("VERTICAL", in[2])) out[2] = "Vertical";
    }

    // MATERIAL:WINDOWSCREEN
    void materialWindowscreen()
    {
        become("WindowMaterial:Screen");
        copyFields();
        if (same("Do Not Model", in[2])) out[2] = "DoNotModel";
        if (same("Model As Direct Beam", in[2])) out[2] = "ModelAsDirectBeam";
        if (same("Model As Diffuse", in[2])) out[2] = "ModelAsDiffuse";
    }

    // MIXING
    void mixing()
    {
        become("ZoneMixing");
        copyFields();
        if (same("flow/zone", in[4])) out[4] = "Flow/Zone";
        if (same("flow/area", in[4])) out[4] = "Flow/Area";
        if (same("flow/person", in[4])) out[4] = "Flow/Person";
        if (same("ACH", in[4])) out[4] = "AirChanges/Hour";
    }

    // MovableInsulation
    void movableInsulation()
    {
        become("SurfaceControl:MovableInsulation");
        copyFields();
        if (same("Exterior", in[1])) out[1] = "Outside";
        if (same("Interior", in[1])) out[1] = "Inside";
    }

    // OTHER EQUIPMENT
    void otherEquipment()
    {
        become("OtherEquipment");
        copyFields();
        if (same("Equipment Level", in[4])) out[4] = "EquipmentLevel";
        if (same("Watts/area", in[4])) out[4] = "Watts/Area";
        if (same("Watts/person", in[4])) out[4] = "Watts/Person";
    }

    // OtherSideConditionsModel
    void otherSideConditionsModel()
    {
        become("SurfaceProperty:OtherSideConditionsModel");
        copyFields();
        if (same("Transpired Collector", in[2])) out[2] = "TranspiredCollector";
        if (same("Vented PV Cavity", in[2])) out[2] = "VentedPhotoVoltaicCavity";
        if (same("Hybrid PV Transpired Collector", in[2])) out[2] = "HybridPhotoVoltaicTranspiredCollector";
    }

    // OUTDOOR DEWPOINT TEMPERATURE DIFFERENCE BASED OPERATION
    void outdoorDewpointTemperatureDifferenceBasedOperation()
    {
        become("PlantEquipmentOperation:OutdoorDewpointDifference");
        copyFields();
        for (int arg = 5; arg <= nFields; arg += 4) {
            if (same("ON", in[arg])) out[arg] = "On";
            if (same("OFF", in[arg])) out[arg] = "Off";
        }
    }

    // OUTDOOR DRYBULB TEMPERATURE DIFFERENCE BASED OPERATION
    void outdoorDrybulbTemperatureDifferenceBasedOperation()
    {
        become("PlantEquipmentOperation:OutdoorDryBulbDifference");
        copyFields();
        for (int arg = 5; arg <= nFields; arg += 4) {
            if (same("ON", in[arg])) out[arg] = "On";
            if (same("OFF", in[arg])) out[arg] = "Off";
        }
    }

    // OUTDOOR WETBULB TEMPERATURE DIFFERENCE BASED OPERATION
    void outdoorWetbulbTemperatureDifferenceBasedOperation()
    {
        become("PlantEquipmentOperation:OutdoorWetBulbDifference");
        copyFields();
        for (int arg = 5; arg <= nFields; arg += 4) {
            if (same("ON", in[arg])) out[arg] = "On";
            if (same("OFF", in[arg])) out[arg] = "Off";
        }
    }

    // PACKAGEDTERMINAL:AIRCONDITIONER
    void packagedterminalAirconditioner()
    {
        become("ZoneHVAC:PackagedTerminalAirConditioner");
        copyFields();
        // field 12 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[12])) out[12] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[12])) out[12] = "Fan:ConstantVolume";
        // field 14 is object type/choice
        if (same("COIL:GAS:HEATING", in[14])) out[14] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[14])) out[14] = "Coil:Heating:Electric";
        if (same("COIL:WATER:SIMPLEHEATING", in[14])) out[14] = "Coil:Heating:Water";
        if (same("COIL:STEAM:AIRHEATING", in[14])) out[14] = "Coil:Heating:Steam";
        // field 16 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[16])) out[16] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[16])) out[16] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        if (same("blow through", in[18])) out[18] = "BlowThrough";
        if (same("draw through", in[18])) out[18] = "DrawThrough";
    }

    // PACKAGEDTERMINAL:HEATPUMP:AIRTOAIR
    void packagedterminalHeatpumpAirtoair()
    {
        become("ZoneHVAC:PackagedTerminalHeatPump");
        copyFields();
        // field 12 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[12])) out[12] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[12])) out[12] = "Fan:ConstantVolume";
        // field 14 is object type/choice
        if (same("COIL:DX:HeatingEmpirical", in[14])) out[14] = "Coil:Heating:DX:SingleSpeed";
        // field 18 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[18])) out[18] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[18])) out[18] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        // field 21 is object type/choice
        if (same("COIL:GAS:HEATING", in[21])) out[21] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[21])) out[21] = "Coil:Heating:Electric";
        if (same("blow through", in[25])) out[25] = "BlowThrough";
        if (same("draw through", in[25])) out[25] = "DrawThrough";
    }

    // PEOPLE
    void people()
    {
        objectName = "People";
        copyFields();
        if (same("people", in[4])) out[4] = "People";
        if (same("people/area", in[4])) out[4] = "People/Area";
        if (same("area/person", in[4])) out[4] = "Area/Person";
    }

    // PIPE:INTERIOR
    void pipeInterior()
    {
        become("Pipe:Indoor");
        copyFields();
        if (same("ZONE", in[6])) out[6] = "Zone";
        if (same("SCHEDULE", in[6])) out[6] = "Schedule";
    }

    // PLANT EQUIPMENT LIST
    void plantEquipmentList()
    {
        become("PlantEquipmentList");
        copyFields();
        // field 2 and every 2nd thereafter is object type
        for (int arg = 2; arg <= nFields; arg += 2) { out[arg] = renamedObject(in[arg]); }
    }

    // PLANT LOOP
    void plantLoop()
    {
        become("PlantLoop");
        copyFields();
        if (same("OPTIMAL", in[18])) out[18] = "Optimal";
        if (same("SEQUENTIAL", in[18])) out[18] = "Sequential";
        if (same("UNIFORM", in[18])) out[18] = "Uniform";
        if (same("SingleSetPoint", in[20])) out[20] = "SingleSetpoint";
        if (same("DualSetPointDeadband", in[20])) out[20] = "DualSetpointDeadband";
        if (same("COMMON PIPE", in[21])) out[21] = "CommonPipe";
        if (same("TWO WAY COMMON PIPE", in[21])) out[21] = "TwoWayCommonPipe";
        if (same("NONE", in[21])) out[21] = "None";
    }

    // PLANT OPERATION SCHEMES
    void plantOperationSchemes()
    {
        become("PlantEquipmentOperationSchemes");
        copyFields();
        // field 2 and every 3 thereafter is object type/choice
        for (int arg = 2; arg <= nFields; arg += 3) {
            if (same("Cooling Load Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:CoolingLoad";
            if (same("Heating Load Range Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:HeatingLoad";
            if (same("Uncontrolled Loop Operation", in[arg])) out[arg] = "PlantEquipmentOperation:Uncontrolled";
            if (same("Component SetPoint Based Operation", in[arg])) out[arg] = "PlantEquipmentOperation:ComponentSetpoint";
        }
    }

    // PLANT SIZING
    void plantSizing()
    {
        become("Sizing:Plant");
        copyFields();
        if (same("heating", in[2])) out[2] = "Heating";
        if (same("cooling", in[2])) out[2] = "Cooling";
        if (same("condenser", in[2])) out[2] = "Condenser";
        if (same(out[2], "Heating")) {
            for (int inNum = 1; inNum <= idf.size(); ++inNum) {
                if (same(idf[inNum].name, "PLANT LOOP")) {
                    if (same(idf[inNum].alphas[1], out[1])) {
                        if (same(idf[inNum].alphas[2], "Steam")) out[2] = "Steam";
                        break;
                    }
                }
            }
        }
    }

    // Preprocessor Message
    void preprocessorMessage()
    {
        become("Output:PreprocessorMessage");
        copyFields();
        if (same("information", in[2])) out[2] = "Information";
        if (same("warning", in[2])) out[2] = "Warning";
        if (same("severe", in[2])) out[2] = "Severe";
        if (same("fatal", in[2])) out[2] = "Fatal";
    }

    // PUMP:CONSTANT SPEED
    void pumpConstantSpeed()
    {
        become("Pump:ConstantSpeed");
        copyFields();
        if (same("CONTINUOUS", in[9])) out[9] = "Continuous";
        if (same("INTERMITTENT", in[9])) out[9] = "Intermittent";
    }

    // PUMP:VARIABLE SPEED
    void pumpVariableSpeed()
    {
        become("Pump:VariableSpeed");
        copyFields();
        if (same("CONTINUOUS", in[14])) out[14] = "Continuous";
        if (same("INTERMITTENT", in[14])) out[14] = "Intermittent";
    }

    // PURCHASED AIR
    void purchasedAir()
    {
        become("ZoneHVAC:IdealLoadsAirSystem");
        copyFields();
        if (same("LIMIT", in[7])) out[7] = "Limit";
        if (same("NO LIMIT", in[7])) out[7] = "NoLimit";
        if (same("NO LIMIT", in[9])) out[9] = "NoLimit";
        if (same("OUTSIDE AIR", in[11])) out[11] = "OutdoorAir";
        if (same("NO OUTSIDE AIR", in[11])) out[11] = "NoOutdoorAir";
    }

    // PV MODULE:SANDIA PARAMETERS
    void pvModuleSandiaParameters()
    {
        objectName = "PhotovoltaicPerformance:Sandia";
        newObject = definition("PhotovoltaicPerformance:Sandia");
        copyFields();
    }

    // RAINWATER COLLECTOR
    void rainwaterCollector()
    {
        become("WaterUse:RainCollector");
        copyFields();
        if (same("CONSTANT", in[3])) out[3] = "Constant";
        if (same("SCHEDULED", in[3])) out[3] = "Scheduled";
    }

    // Report
    void report()
    {
        become("Output:Reports");
        copyFields();
        if (same("Variable Dictionary", in[1])) out[1] = "VariableDictionary";
        if (same("LINES", in[2])) out[2] = "Lines";
        if (same("DETAILS", in[2])) out[2] = "Details";
        if (same("hourly", in[2])) out[2] = "Hourly";
        if (same("timestep", in[2])) out[2] = "Timestep";
        if (same("Triangulate 3DFace", in[3])) out[3] = "Triangulate3DFace";
        if (same("Thick Polyline", in[3])) out[3] = "ThickPolyline";
        if (same("Regular Polyline", in[3])) out[3] = "RegularPolyline";
    }

    // Report Environmental Impact Factors
    void reportEnvironmentalImpactFactors()
    {
        become("Output:EnvironmentalImpactFactors");
        copyFields();
        if (same("timestep", in[1])) out[1] = "Timestep";
        if (same("hourly", in[1])) out[1] = "Hourly";
        if (same("daily", in[1])) out[1] = "Daily";
        if (same("monthly", in[1])) out[1] = "Monthly";
        if (same("runperiod", in[1])) out[1] = "RunPeriod";
    }

    // Report Meter
    // Report MeterFileOnly
    // Report Cumulative Meter
    // Report Cumulative MeterFileOnly
    void reportMeter()
    {
        if (same(objectName, "REPORT METER")) become("Output:Meter");
        else if (same(objectName, "REPORT METERFILEONLY")) become("Output:Meter:MeterFileOnly");
        else if (same(objectName, "REPORT CUMULATIVE METER")) become("Output:Meter:Cumulative");
        else become("Output:Meter:Cumulative:MeterFileOnly");
        copyFields();
        for (const char *word : {"Timestep", "Hourly", "Daily", "Monthly", "RunPeriod", "Environment", "Annual"}) {
            if (same(in[2], word)) out[2] = std::string(word);
        }
        if (!updateOutputName(1, Output::Meter)) skip();
    }

    // Report Variable
    void reportVariable()
    {
        become("Output:Variable");
        copyFields();
        for (const char *word : {"Detailed", "Timestep", "Hourly", "Daily", "Monthly", "RunPeriod", "Environment", "Annual"}) {
            if (same(in[3], word)) out[3] = std::string(word);
        }
        if (out[1].empty()) out[1] = "*";
        if (!updateOutputName(2, Output::Variable)) skip();
    }

    // Report:SurfaceColorScheme
    void reportSurfaceColorScheme()
    {
        become("OutputControl:SurfaceColorScheme");
        copyFields();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same("Detached Building Shades", in[arg])) out[arg] = "DetachedBuildingShades";
            if (same("Detached Fixed Shades", in[arg])) out[arg] = "DetachedFixedShades";
            if (same("Attached Building Shades", in[arg])) out[arg] = "AttachedBuildingShades";
            if (same("Daylight Reference Point1", in[arg])) out[arg] = "DaylightReferencePoint1";
            if (same("Daylight Reference Point2", in[arg])) out[arg] = "DaylightReferencePoint2";
            if (same("TDD:Domes", in[arg])) out[arg] = "TubularDaylightDomes";
            if (same("TDD:Diffusers", in[arg])) out[arg] = "TubularDaylightDiffusers";
        }
    }

    // Report:Table:Monthly
    void reportTableMonthly()
    {
        become("Output:Table:Monthly");
        copyFields();
        updateOutputNames(Table::Monthly, 3);
        for (int i = 4; i <= nFields; i += 2) {
            if (same(in[i], "ValueWhenMaxMin")) out[i] = "ValueWhenMaximumOrMinimum";
        }
        changed = true;
    }

    // Report:Table:Predefined
    void reportTablePredefined()
    {
        become("Output:Table:SummaryReports");
        copyFields();
        for (int arg = 1; arg <= nFields; ++arg) {
            if (same("All Summary", in[arg])) out[arg] = "AllSummary";
            if (same("All Monthly", in[arg])) out[arg] = "AllMonthly";
            if (same("All Summary and Monthly", in[arg])) out[arg] = "AllSummaryAndMonthly";
            if (same("Annual Building Utility Performance Summary", in[arg])) out[arg] = "AnnualBuildingUtilityPerformanceSummary";
            if (same("Input Verification and Results Summary", in[arg])) out[arg] = "InputVerificationandResultsSummary";
            if (same("Climatic Data Summary", in[arg])) out[arg] = "ClimaticDataSummary";
            if (same("Climate Summary", in[arg])) out[arg] = "ClimaticDataSummary";
            if (same("Equipment Summary", in[arg])) out[arg] = "EquipmentSummary";
            if (same("Envelope Summary", in[arg])) out[arg] = "EnvelopeSummary";
            if (same("Surface Shadowing Summary", in[arg])) out[arg] = "SurfaceShadowingSummary";
            if (same("Shading Summary", in[arg])) out[arg] = "ShadingSummary";
            if (same("Lighting Summary", in[arg])) out[arg] = "LightingSummary";
            if (same("HVAC Sizing Summary", in[arg])) out[arg] = "HVACSizingSummary";
            if (same("System Summary", in[arg])) out[arg] = "SystemSummary";
            if (same("Component Sizing Summary", in[arg])) out[arg] = "ComponentSizingSummary";
            if (same("Outside Air Summary", in[arg])) out[arg] = "OutdoorAirSummary";
            if (same("Object Count Summary", in[arg])) out[arg] = "ObjectCountSummary";
            if (same("Component Cost Economics Summary", in[arg])) out[arg] = "ComponentCostEconomicsSummary";
            if (same("Zone Cooling Summary Monthly", in[arg])) out[arg] = "ZoneCoolingSummaryMonthly";
            if (same("Zone Heating Summary Monthly", in[arg])) out[arg] = "ZoneHeatingSummaryMonthly";
            if (same("Zone Electric Summary Monthly", in[arg])) out[arg] = "ZoneElectricSummaryMonthly";
            if (same("Space Gains Monthly", in[arg])) out[arg] = "SpaceGainsMonthly";
            if (same("Peak Space Gains Monthly", in[arg])) out[arg] = "PeakSpaceGainsMonthly";
            if (same("Space Gain Components at Cooling Peak Monthly", in[arg])) out[arg] = "SpaceGainComponentsAtCoolingPeakMonthly";
            if (same("Energy Consumption - Electricity & Natural Gas Monthly", in[arg])) out[arg] = "EnergyConsumptionElectricityNaturalGasMonthly";
            if (same("Energy Consumption - Electricity Generated & Propane Monthly", in[arg])) {
                out[arg] = "EnergyConsumptionElectricityGeneratedPropaneMonthly";
            }
            if (same("Energy Consumption - Diesel & Fuel Oil Monthly", in[arg])) out[arg] = "EnergyConsumptionDieselFuelOilMonthly";
            if (same("Energy Consumption  - Purchased Heating & Cooling Monthly", in[arg])) {
                out[arg] = "EnergyConsumptionDistrictHeatingCoolingMonthly";
            }
            if (same("Energy Consumption - Coal & Gasoline Monthly", in[arg])) out[arg] = "EnergyConsumptionCoalGasolineMonthly";
            if (same("End-Use Energy Consumption - Electricity Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionElectricityMonthly";
            if (same("End-Use Energy Consumption - Natural Gas Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionNaturalGasMonthly";
            if (same("End-Use Energy Consumption - Diesel Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionDieselMonthly";
            if (same("End-Use Energy Consumption - Fuel Oil Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionFuelOilMonthly";
            if (same("End-Use Energy Consumption - Coal Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionCoalMonthly";
            if (same("End-Use Energy Consumption - Propane Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionPropaneMonthly";
            if (same("End-Use Energy Consumption - Gasoline Monthly", in[arg])) out[arg] = "EndUseEnergyConsumptionGasolineMonthly";
            if (same("Peak Energy End-Use - Electricity Part 1 Monthly", in[arg])) out[arg] = "PeakEnergyEndUseElectricityPart1Monthly";
            if (same("Peak Energy End-Use - Electricity Part 2 Monthly", in[arg])) out[arg] = "PeakEnergyEndUseElectricityPart2Monthly";
            if (same("Electric Components of Peak Demand Monthly", in[arg])) out[arg] = "ElectricComponentsOfPeakDemandMonthly";
            if (same("Peak Energy End-Use - Natural Gas Monthly", in[arg])) out[arg] = "PeakEnergyEndUseNaturalGasMonthly";
            if (same("Peak Energy End-Use - Diesel Monthly", in[arg])) out[arg] = "PeakEnergyEndUseDieselMonthly";
            if (same("Peak Energy End-Use - Fuel Oil Monthly", in[arg])) out[arg] = "PeakEnergyEndUseFuelOilMonthly";
            if (same("Peak Energy End-Use - Coal Monthly", in[arg])) out[arg] = "PeakEnergyEndUseCoalMonthly";
            if (same("Peak Energy End-Use - Propane Monthly", in[arg])) out[arg] = "PeakEnergyEndUsePropaneMonthly";
            if (same("Peak Energy End-Use - Gasoline Monthly", in[arg])) out[arg] = "PeakEnergyEndUseGasolineMonthly";
            if (same("Setpoints Not Met With Temperatures Monthly", in[arg])) out[arg] = "SetpointsNotMetWithTemperaturesMonthly";
            if (same("Comfort Report - Simple 55 Monthly", in[arg])) out[arg] = "ComfortReportSimple55Monthly";
            if (same("Unglazed Transpired Solar Collector Summary Monthly", in[arg])) out[arg] = "UnglazedTranspiredSolarCollectorSummaryMonthly";
            if (same("Occupant Comfort Data Summary Monthly", in[arg])) out[arg] = "OccupantComfortDataSummaryMonthly";
            if (same("Chiller Report Monthly", in[arg])) out[arg] = "ChillerReportMonthly";
            if (same("Tower Report Monthly", in[arg])) out[arg] = "TowerReportMonthly";
            if (same("Boiler Report Monthly", in[arg])) out[arg] = "BoilerReportMonthly";
            if (same("DX Report Monthly", in[arg])) out[arg] = "DXReportMonthly";
            if (same("Window Report Monthly", in[arg])) out[arg] = "WindowReportMonthly";
            if (same("Window Energy Report Monthly", in[arg])) out[arg] = "WindowEnergyReportMonthly";
            if (same("Window Zone Summary Monthly", in[arg])) out[arg] = "WindowZoneSummaryMonthly";
            if (same("Window Energy Zone Summary Monthly", in[arg])) out[arg] = "WindowEnergyZoneSummaryMonthly";
            if (same("Average Outdoor Conditions Monthly", in[arg])) out[arg] = "AverageOutdoorConditionsMonthly";
            if (same("Outdoor Conditions Maximum Drybulb Monthly", in[arg])) out[arg] = "OutdoorConditionsMaximumDryBulbMonthly";
            if (same("Outdoor Conditions Minimum Drybulb Monthly", in[arg])) out[arg] = "OutdoorConditionsMinimumDryBulbMonthly";
            if (same("Outdoor Conditions Maximum Wetbulb Monthly", in[arg])) out[arg] = "OutdoorConditionsMaximumWetBulbMonthly";
            if (same("Outdoor Conditions Maximum Dew Point Monthly", in[arg])) out[arg] = "OutdoorConditionsMaximumDewPointMonthly";
            if (same("Outdoor Ground Conditions Monthly", in[arg])) out[arg] = "OutdoorGroundConditionsMonthly";
            if (same("Window AC Report Monthly", in[arg])) out[arg] = "WindowACReportMonthly";
            if (same("Water Heater Report Monthly", in[arg])) out[arg] = "WaterHeaterReportMonthly";
            if (same("Generator Report Monthly", in[arg])) out[arg] = "GeneratorReportMonthly";
            if (same("Daylighting Report Monthly", in[arg])) out[arg] = "DaylightingReportMonthly";
            if (same("Coil Report Monthly", in[arg])) out[arg] = "CoilReportMonthly";
            if (same("Plant Loop Demand Report Monthly", in[arg])) out[arg] = "PlantLoopDemandReportMonthly";
            if (same("Fan Report Monthly", in[arg])) out[arg] = "FanReportMonthly";
            if (same("Pump Report Monthly", in[arg])) out[arg] = "PumpReportMonthly";
            if (same("Cond Loop Demand Report Monthly", in[arg])) out[arg] = "CondLoopDemandReportMonthly";
            if (same("Zone Temperature Oscillation Report Monthly", in[arg])) out[arg] = "ZoneTemperatureOscillationReportMonthly";
            if (same("Air Loop System Energy and Water Use Monthly", in[arg])) out[arg] = "AirLoopSystemEnergyAndWaterUseMonthly";
            if (same("Air Loop System Component Loads Monthly", in[arg])) out[arg] = "AirLoopSystemComponentLoadsMonthly";
            if (same("Air Loop System Component Energy Use Monthly", in[arg])) out[arg] = "AirLoopSystemComponentEnergyUseMonthly";
            if (same("Mechanical Ventilation Loads Monthly", in[arg])) out[arg] = "MechanicalVentilationLoadsMonthly";
        }
        // CASE('REPORT:TABLE:TIMEBINS')
        // CASE('REPORT:TABLE:MONTHLY')
    }

    // Report:Table:Style
    void reportTableStyle()
    {
        become("OutputControl:Table:Style");
        copyFields();
        if (same("comma", in[1])) out[1] = "Comma";
        if (same("tab", in[1])) out[1] = "Tab";
        if (same("fixed", in[1])) out[1] = "Fixed";
        if (same("comma and HTML", in[1])) out[1] = "CommaAndHTML";
        if (same("tab and HTML", in[1])) out[1] = "TabAndHTML";
        if (same("all", in[1])) out[1] = "All";
    }

    // Report:Table:TimeBins
    void reportTableTimeBins()
    {
        become("Output:Table:TimeBins");
        copyFields();
        if (out[1].empty()) out[1] = "*";
        if (!updateOutputName(2, Output::TimeBin)) skip();
    }

    // ROOF IRRIGATION
    void roofIrrigation()
    {
        become("RoofIrrigation");
        copyFields();
        if (same("SCHEDULED DESIGN", in[1])) out[1] = "Schedule";
        if (same("SMART SCHEDULE", in[1])) out[1] = "SmartSchedule";
    }

    // ROOMAIR MODEL
    void roomairModel()
    {
        become("RoomAirModelType");
        copyFields();
        if (same("MIXING", in[3])) out[3] = "Mixing";
        if (same("USER DEFINED", in[3])) out[3] = "UserDefined";
        if (same("MUNDT", in[3])) out[3] = "OneNodeDisplacementVentilation";
        if (same("UCSD DISPLACEMENT VENTILATION", in[3])) out[3] = "ThreeNodeDisplacementVentilation";
        if (same("UCSD CROSS VENTILATION", in[3])) out[3] = "CrossVentilation";
        if (same("UCSD UFAD INTERIOR", in[3])) out[3] = "UnderFloorAirDistributionInterior";
        if (same("UCSD UFAD EXTERIOR", in[3])) out[3] = "UnderFloorAirDistributionExterior";
        if (same("DIRECT", in[4])) out[4] = "Direct";
        if (same("INDIRECT", in[4])) out[4] = "Indirect";
    }

    // ROOMAIR NODE
    void roomairNode()
    {
        become("RoomAir:Node");
        copyFields();
        if (same("INLET", in[2])) out[2] = "Inlet";
        if (same("FLOOR", in[2])) out[2] = "Floor";
        if (same("CONTROL", in[2])) out[2] = "Control";
        if (same("CEILING", in[2])) out[2] = "Ceiling";
        if (same("MUNDTROOM", in[2])) out[2] = "MundtRoom";
        if (same("RETURN", in[2])) out[2] = "Return";
    }

    // ROOMAIR TEMPERATURE PATTERN:TWO GRADIENT INTERPOLATION
    void roomairTemperaturePatternTwoGradientInterpolation()
    {
        become("RoomAir:TemperaturePattern:TwoGradient");
        copyFields();
        if (same("Outdoor Environment Drybulb Temperature", in[8])) out[8] = "OutdoorDryBulbTemperature";
        if (same("Zone Drybulb Temperature", in[8])) out[8] = "ZoneDryBulbTemperature";
        if (same("Delta Outdoor and Zone Temperature", in[8])) out[8] = "ZoneAndOutdoorTemperatureDifference";
        if (same("Sensible Cooling Load", in[8])) out[8] = "SensibleCoolingLoad";
        if (same("Sensible Heating Load", in[8])) out[8] = "SensibleHeatingLoad";
    }

    // RunPeriod:DesignSelectionFromWeatherFile
    void runPeriodDesignSelectionFromWeatherFile()
    {
        become("SizingPeriod:WeatherFileConditionType");
        copyFields();
        if (same("Summer Extreme", in[2])) out[2] = "SummerExtreme";
        if (same("Summer Typical", in[2])) out[2] = "SummerTypical";
        if (same("Winter Extreme", in[2])) out[2] = "WinterExtreme";
        if (same("Winter Typical", in[2])) out[2] = "WinterTypical";
        if (same("Autumn Typical", in[2])) out[2] = "AutumnTypical";
        if (same("Spring Typical", in[2])) out[2] = "SpringTypical";
        if (same("Wet Season", in[2])) out[2] = "WetSeason";
        if (same("Dry Season", in[2])) out[2] = "DrySeason";
        if (same("No Dry Season", in[2])) out[2] = "NoDrySeason";
        if (same("No Wet Season", in[2])) out[2] = "NoWetSeason";
        if (same("Tropical Hot", in[2])) out[2] = "TropicalHot";
        if (same("Tropical Cold", in[2])) out[2] = "TropicalCold";
    }

    // ScheduleType
    void scheduleType()
    {
        become("ScheduleTypeLimits");
        copyFields();
        if (same("CONTINUOUS", in[3])) out[3] = "Continuous";
        if (same("DISCRETE", in[3])) out[3] = "Discrete";
    }

    // SET POINT MANAGER:COLDEST
    void setPointManagerColdest()
    {
        become("SetpointManager:Coldest");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
        if (same("MinTemp", in[6])) out[6] = "MinimumTemperature";
    }

    // SET POINT MANAGER:MIXED AIR
    void setPointManagerMixedAir()
    {
        become("SetpointManager:MixedAir");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
    }

    // SET POINT MANAGER:OUTSIDE AIR
    void setPointManagerOutsideAir()
    {
        become("SetpointManager:OutdoorAirReset");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
    }

    // SET POINT MANAGER:OUTSIDE AIR PRETREAT
    void setPointManagerOutsideAirPretreat()
    {
        become("SetpointManager:OutdoorAirPretreat");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
        if (same("HUMRAT", in[2])) out[2] = "HumidityRatio";
        if (same("MAXHUMRAT", in[2]) || same("HUMRATMAX", in[2])) out[2] = "MaximumHumidityRatio";
        if (same("MINHUMRAT", in[2]) || same("HUMRATMIN", in[2])) out[2] = "MinimumHumidityRatio";
    }

    // SET POINT MANAGER:RETURN AIR BYPASS FLOW
    void setPointManagerReturnAirBypassFlow()
    {
        become("SetpointManager:ReturnAirBypassFlow");
        copyFields();
        if (same("FLOW", in[2])) out[2] = "Flow";
    }

    // SET POINT MANAGER:SCHEDULED
    void setPointManagerScheduled()
    {
        become("SetpointManager:Scheduled");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
        if (same("MAXTEMP", in[2])) out[2] = "MaximumTemperature";
        if (same("MINTEMP", in[2])) out[2] = "MinimumTemperature";
        if (same("HUMRAT", in[2])) out[2] = "HumidityRatio";
        if (same("MAXHUMRAT", in[2])) out[2] = "MaximumHumidityRatio";
        if (same("MINHUMRAT", in[2])) out[2] = "MinimumHumidityRatio";
        if (same("MASSFLOW", in[2])) out[2] = "MassFlowRate";
        if (same("MAXMASSFLOW", in[2])) out[2] = "MaximumMassFlowRate";
        if (same("MINMASSFLOW", in[2])) out[2] = "MinimumMassFlowRate";
    }

    // SET POINT MANAGER:SCHEDULED:DUALSETPOINT
    void setPointManagerScheduledDualsetpoint()
    {
        become("SetpointManager:Scheduled:DualSetpoint");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
    }

    // SET POINT MANAGER:SINGLE ZONE COOLING
    void setPointManagerSingleZoneCooling()
    {
        become("SetpointManager:SingleZone:Cooling");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
    }

    // SET POINT MANAGER:SINGLE ZONE HEATING
    void setPointManagerSingleZoneHeating()
    {
        become("SetpointManager:SingleZone:Heating");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
    }

    // SET POINT MANAGER:SINGLE ZONE REHEAT
    void setPointManagerSingleZoneReheat()
    {
        become("SetpointManager:SingleZone:Reheat");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
    }

    // SET POINT MANAGER:WARMEST
    void setPointManagerWarmest()
    {
        become("SetpointManager:Warmest");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
        if (same("MaxTemp", in[6])) out[6] = "MaximumTemperature";
    }

    // SET POINT MANAGER:WARMEST TEMP FLOW
    void setPointManagerWarmestTempFlow()
    {
        become("SetpointManager:WarmestTemperatureFlow");
        copyFields();
        if (same("TEMP", in[2])) out[2] = "Temperature";
        if (same("TempFirst", in[6])) out[6] = "TemperatureFirst";
    }

    // SINGLE DUCT:CONST VOLUME:4 PIPE INDUC
    void singleDuctConstVolume4PipeInduc()
    {
        become("AirTerminal:SingleDuct:ConstantVolume:FourPipeInduction");
        copyFields();
        // field 10 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[10])) out[10] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[10])) out[10] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[10])) out[10] = "Coil:Heating:Gas";
        // field 15 is object type/choice
        if (same("COIL:Water:Cooling", in[15])) out[15] = "Coil:Cooling:Water";
        if (same("COIL:Water:DetailedFlatCooling", in[15])) out[15] = "Coil:Cooling:Water:DetailedGeometry";
    }

    // SINGLE DUCT:CONST VOLUME:REHEAT
    void singleDuctConstVolumeReheat()
    {
        become("AirTerminal:SingleDuct:ConstantVolume:Reheat");
        copyFields();
        // field 7 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[7])) out[7] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[7])) out[7] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[7])) out[7] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[7])) out[7] = "Coil:Heating:Steam";
    }

    // SINGLE DUCT:PARALLEL PIU:REHEAT
    void singleDuctParallelPiuReheat()
    {
        become("AirTerminal:SingleDuct:ParallelPIU:Reheat");
        copyFields();
        // field 13 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[13])) out[13] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[13])) out[13] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[13])) out[13] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[13])) out[13] = "Coil:Heating:Steam";
    }

    // SINGLE DUCT:SERIES PIU:REHEAT
    void singleDuctSeriesPiuReheat()
    {
        become("AirTerminal:SingleDuct:SeriesPIU:Reheat");
        copyFields();
        // field 12 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[12])) out[12] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[12])) out[12] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[12])) out[12] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[12])) out[12] = "Coil:Heating:Steam";
    }

    // SINGLE DUCT:VAV:REHEAT
    void singleDuctVavReheat()
    {
        become("AirTerminal:SingleDuct:VAV:Reheat");
        copyFields();
        // field 8 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[8])) out[8] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[8])) out[8] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[8])) out[8] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[8])) out[8] = "Coil:Heating:Steam";
        if (same("NORMAL", in[14])) out[14] = "Normal";
        if (same("REVERSE ACTION", in[14])) out[14] = "Reverse";
    }

    // SINGLE DUCT:VAV:REHEAT:VS FAN
    void singleDuctVavReheatVsFan()
    {
        become("AirTerminal:SingleDuct:VAV:Reheat:VariableSpeedFan");
        copyFields();
        // field 10 is object type/choice
        if (same("FAN:SIMPLE:VariableVolume", in[10])) out[10] = "Fan:VariableVolume";
        // field 12 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[12])) out[12] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[12])) out[12] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[12])) out[12] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[12])) out[12] = "Coil:Heating:Steam";
    }

    // SINGLE DUCT:VAVHEATANDCOOL:REHEAT
    void singleDuctVavheatandcoolReheat()
    {
        become("AirTerminal:SingleDuct:VAV:HeatAndCool:Reheat");
        copyFields();
        // field 8 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[8])) out[8] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[8])) out[8] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[8])) out[8] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[8])) out[8] = "Coil:Heating:Steam";
    }

    // SITE PRECIPITATION
    void sitePrecipitation()
    {
        become("Site:Precipitation");
        copyFields();
        if (same("SCHEDULED DESIGN", in[1])) out[1] = "ScheduleAndDesignLevel";
    }

    // Sizing:Output:Style
    void sizingOutputStyle()
    {
        become("OutputControl:Sizing:Style");
        copyFields();
        if (same("comma", in[1])) out[1] = "Comma";
        if (same("tab", in[1])) out[1] = "Tab";
        if (same("fixed", in[1])) out[1] = "Fixed";
    }

    // SOLAR COLLECTOR PARAMETERS:FLAT PLATE
    void solarCollectorParametersFlatPlate()
    {
        become("SolarCollectorPerformance:FlatPlate");
        copyFields();
        if (same("WATER", in[3])) out[3] = "Water";
        if (same("INLET", in[5])) out[5] = "Inlet";
        if (same("AVERAGE", in[5])) out[5] = "Average";
        if (same("OUTLET", in[5])) out[5] = "Outlet";
    }

    // SOLAR COLLECTOR:UNGLAZED TRANSPIRED
    void solarCollectorUnglazedTranspired()
    {
        become("SolarCollector:UnglazedTranspired");
        copyFields();
        if (same("Kutscher 1994", in[17])) out[17] = "Kutscher1994";
        if (same("Van Decker Hollands Brunger 2001", in[17])) out[17] = "VanDeckerHollandsBrunger2001";
    }

    // SOLUTION ALGORITHM
    void solutionAlgorithm()
    {
        become("HeatBalanceAlgorithm");
        copyFields();
        if (same("CTF", in[1])) out[1] = "ConductionTransferFunction";
        if (same("EMPD", in[1])) out[1] = "MoisturePenetrationDepthConductionTransferFunction";
        if (same("CondFD", in[1])) out[1] = "ConductionFiniteDifference";
        if (same("HAMT", in[1])) out[1] = "CombinedHeatAndMoistureFiniteElement";
    }

    // STEAM EQUIPMENT
    void steamEquipment()
    {
        become("SteamEquipment");
        copyFields();
        if (same("Equipment Level", in[4])) out[4] = "EquipmentLevel";
        if (same("Watts/area", in[4])) out[4] = "Watts/Area";
        if (same("Watts/person", in[4])) out[4] = "Watts/Person";
    }

    // Surface:HeatTransfer
    void surfaceHeatTransfer()
    {
        become("BuildingSurface:Detailed");
        copyFields();
        if (same("FLOOR", in[2])) out[2] = "Floor";
        if (same("WALL", in[2])) out[2] = "Wall";
        if (same("CEILING", in[2])) out[2] = "Ceiling";
        if (same("ROOF", in[2])) out[2] = "Roof";
        if (same("OtherZoneSurface", in[5])) out[5] = "Surface";
        if (same("OtherZone", in[5])) out[5] = "Surface";
        if (same("UnenteredOtherZoneSurface", in[5])) out[5] = "Zone";
        if (same("ExteriorEnvironment", in[5])) out[5] = "Outdoors";
        if (same("OtherSideCoeff", in[5])) out[5] = "OtherSideCoefficients";
    }

    // Surface:HeatTransfer:Sub
    void surfaceHeatTransferSub()
    {
        become("FenestrationSurface:Detailed");
        copyFields();
        if (same("WINDOW", in[2])) out[2] = "Window";
        if (same("DOOR", in[2])) out[2] = "Door";
        if (same("GLASSDOOR", in[2])) out[2] = "GlassDoor";
        if (same("TDD:DOME", in[2])) out[2] = "TubularDaylightDome";
        if (same("TDD:DIFFUSER", in[2])) out[2] = "TubularDaylightDiffuser";
    }

    // SurfaceGeometry
    void surfaceGeometry()
    {
        become("GlobalGeometryRules");
        copyFields();
        if (same("CounterClockWise", in[2])) out[2] = "Counterclockwise";
        if (same("ClockWise", in[2])) out[2] = "Clockwise";
        if (same("relative", in[3])) out[3] = "Relative";
        if (same("world", in[3])) out[3] = "World";
        if (same("relative", in[4])) out[4] = "Relative";
        if (same("world", in[4])) out[4] = "World";
    }

    // SYSTEM AVAILABILITY MANAGER LIST
    void systemAvailabilityManagerList()
    {
        become("AvailabilityManagerAssignmentList");
        copyFields();
        // field 2 and every 2 thereafter is object type/choice
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (same("SYSTEM AVAILABILITY MANAGER:SCHEDULED", in[arg])) out[arg] = "AvailabilityManager:Scheduled";
            if (same("SYSTEM AVAILABILITY MANAGER:SCHEDULED ON", in[arg])) out[arg] = "AvailabilityManager:ScheduledOn";
            if (same("SYSTEM AVAILABILITY MANAGER:SCHEDULED OFF", in[arg])) out[arg] = "AvailabilityManager:ScheduledOff";
            if (same("SYSTEM AVAILABILITY MANAGER:NIGHT CYCLE", in[arg])) out[arg] = "AvailabilityManager:NightCycle";
            if (same("SYSTEM AVAILABILITY MANAGER:DIFFERENTIAL THERMOSTAT", in[arg])) out[arg] = "AvailabilityManager:DifferentialThermostat";
            if (same("SYSTEM AVAILABILITY MANAGER:HIGH TEMPERATURE TURN OFF", in[arg])) out[arg] = "AvailabilityManager:HighTemperatureTurnOff";
            if (same("SYSTEM AVAILABILITY MANAGER:HIGH TEMPERATURE TURN ON", in[arg])) out[arg] = "AvailabilityManager:HighTemperatureTurnOn";
            if (same("SYSTEM AVAILABILITY MANAGER:LOW TEMPERATURE TURN OFF", in[arg])) out[arg] = "AvailabilityManager:LowTemperatureTurnOff";
            if (same("SYSTEM AVAILABILITY MANAGER:LOW TEMPERATURE TURN ON", in[arg])) out[arg] = "AvailabilityManager:LowTemperatureTurnOn";
            if (same("SYSTEM AVAILABILITY MANAGER:NIGHT VENTILATION", in[arg])) out[arg] = "AvailabilityManager:NightVentilation";
        }
    }

    // SYSTEM AVAILABILITY MANAGER:NIGHT CYCLE
    void systemAvailabilityManagerNightCycle()
    {
        become("AvailabilityManager:NightCycle");
        copyFields();
        if (same("Stay Off", in[4])) out[4] = "StayOff";
        if (same("Cycle On Any", in[4])) out[4] = "CycleOnAny";
        if (same("Cycle On Control Zone", in[4])) out[4] = "CycleOnControlZone";
        if (same("Cycle On Any - Zone Fans Only", in[4])) out[4] = "CycleOnAnyZoneFansOnly";
    }

    // SYSTEM SIZING
    void systemSizing()
    {
        become("Sizing:System");
        copyFields();
        if (same("sensible", in[2])) out[2] = "Sensible";
        if (same("coincident", in[11])) out[11] = "Coincident";
        if (same("noncoincident", in[11])) out[11] = "NonCoincident";
        if (same("yes", in[12])) out[12] = "Yes";
        if (same("no", in[12])) out[12] = "No";
        if (same("yes", in[13])) out[13] = "Yes";
        if (same("no", in[13])) out[13] = "No";
        if (same("flow/system", in[16])) out[16] = "Flow/System";
        if (same("design day", in[16])) out[16] = "DesignDay";
        if (same("flow/system", in[18])) out[18] = "Flow/System";
        if (same("design day", in[18])) out[18] = "DesignDay";
    }

    // THERMAL STORAGE:ICE:DETAILED
    void thermalStorageIceDetailed()
    {
        become("ThermalStorage:Ice:Detailed");
        copyFields();
        // field 6 is object type
        out[6] = renamedObject(in[6]);
        // field 8 is object type
        out[8] = renamedObject(in[8]);
    }

    // THERMAL STORAGE:ICE:SIMPLE
    void thermalStorageIceSimple()
    {
        become("ThermalStorage:Ice:Simple");
        copyFields();
        if (same("IOC Internal", in[2])) out[2] = "IceOnCoilInternal";
        if (same("IOC External", in[2])) out[2] = "IceOnCoilExternal";
    }

    // UCSD CROSS VENTILATION MODEL CONTROLS
    void ucsdCrossVentilationModelControls()
    {
        become("RoomAirSettings:CrossVentilation");
        copyFields();
        if (same("JET", in[3])) out[3] = "Jet";
        if (same("RECIRCULATION", in[3])) out[3] = "Recirculation";
    }

    // UCSD UFAD EXTERIOR MODEL CONTROLS
    void ucsdUfadExteriorModelControls()
    {
        become("RoomAirSettings:UnderFloorAirDistributionExterior");
        copyFields();
        if (same("SWIRL", in[10])) out[10] = "Swirl";
        if (same("VARIABLE AREA", in[10])) out[10] = "VariableArea";
        if (same("DISPLACEMENT", in[10])) out[10] = "Displacement";
        if (same("LINEAR BAR GRILLE", in[10])) out[10] = "LinearBarGrille";
    }

    // UCSD UFAD INTERIOR MODEL CONTROLS
    void ucsdUfadInteriorModelControls()
    {
        become("RoomAirSettings:UnderFloorAirDistributionInterior");
        copyFields();
        if (same("SWIRL", in[11])) out[11] = "Swirl";
        if (same("VARIABLE AREA", in[11])) out[11] = "VariableArea";
        if (same("DISPLACEMENT", in[11])) out[11] = "Displacement";
    }

    // UNIT HEATER
    void unitHeater()
    {
        become("ZoneHVAC:UnitHeater");
        copyFields();
        if (same("ONOFF", in[7])) out[7] = "OnOff";
        if (same("CONTINUOUS", in[7])) out[7] = "Continuous";
        // field 9 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[9])) out[9] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[9])) out[9] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[9])) out[9] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[9])) out[9] = "Coil:Heating:Steam";
    }

    // UNIT VENTILATOR
    void unitVentilator()
    {
        become("ZoneHVAC:UnitVentilator");
        copyFields();
        if (same("FIXED AMOUNT", in[4])) out[4] = "FixedAmount";
        if (same("VARIABLE PERCENT", in[4])) out[4] = "VariablePercent";
        if (same("FIXED TEMPERATURE", in[4])) out[4] = "FixedTemperature";
        if (same("NONE", in[16])) out[16] = "None";
        if (same("HEATING", in[16])) out[16] = "Heating";
        if (same("COOLING", in[16])) out[16] = "Cooling";
        if (same("HEATING AND COOLING", in[16])) out[16] = "HeatingAndCooling";
        // field 17 is object type/choice
        if (same("COIL:Water:SimpleHeating", in[17])) out[17] = "Coil:Heating:Water";
        if (same("COIL:Electric:Heating", in[17])) out[17] = "Coil:Heating:Electric";
        if (same("COIL:Gas:Heating", in[17])) out[17] = "Coil:Heating:Gas";
        if (same("COIL:Steam:AirHeating", in[17])) out[17] = "Coil:Heating:Steam";
        // field 21 is object type/choice
        if (same("COIL:Water:Cooling", in[21])) out[21] = "Coil:Cooling:Water";
        if (same("COIL:Water:DetailedFlatCooling", in[21])) out[21] = "Coil:Cooling:Water:DetailedGeometry";
        if (same("COIL:Water:CoolingHeatExchangerAssisted", in[21])) out[21] = "CoilSystem:Cooling:Water:HeatExchangerAssisted";
    }

    // UNITARYSYSTEM:HEATCOOL
    void unitarysystemHeatcool()
    {
        become("AirLoopHVAC:UnitaryHeatCool");
        copyFields();
        // field 12 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[12])) out[12] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[12])) out[12] = "Fan:ConstantVolume";
        if (same("blow through", in[14])) out[14] = "BlowThrough";
        if (same("draw through", in[14])) out[14] = "DrawThrough";
        // field 15 is object type/choice
        if (same("COIL:GAS:HEATING", in[15])) out[15] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[15])) out[15] = "Coil:Heating:Electric";
        // field 17 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[17])) out[17] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[17])) out[17] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        if (same("NONE", in[19])) out[19] = "None";
        if (same("MULTIMODE", in[19])) out[19] = "Multimode";
        if (same("COOLREHEAT", in[19])) out[19] = "CoolReheat";
        // field 20 is object type/choice
        if (same("COIL:GAS:HEATING", in[20])) out[20] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[20])) out[20] = "Coil:Heating:Electric";
        if (same("COIL:DESUPERHEATER:HEATING", in[20])) out[20] = "Coil:Heating:Desuperheater";
    }

    // UNITARYSYSTEM:HEATONLY
    void unitarysystemHeatonly()
    {
        become("AirLoopHVAC:UnitaryHeatOnly");
        copyFields();
        // field 10 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[10])) out[10] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[10])) out[10] = "Fan:ConstantVolume";
        if (same("blow through", in[12])) out[12] = "BlowThrough";
        if (same("draw through", in[12])) out[12] = "DrawThrough";
        // field 13 is object type/choice
        if (same("COIL:GAS:HEATING", in[13])) out[13] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[13])) out[13] = "Coil:Heating:Electric";
    }

    // UNITARYSYSTEM:HEATPUMP:AIRTOAIR
    void unitarysystemHeatpumpAirtoair()
    {
        become("AirLoopHVAC:UnitaryHeatPump:AirToAir");
        copyFields();
        // field 10 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[10])) out[10] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[10])) out[10] = "Fan:ConstantVolume";
        // field 12 is object type/choice
        if (same("COIL:DX:HeatingEmpirical", in[12])) out[12] = "Coil:Heating:DX:SingleSpeed";
        // field 14 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[14])) out[14] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[14])) out[14] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        // field 16 is object type/choice
        if (same("COIL:GAS:HEATING", in[16])) out[16] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[16])) out[16] = "Coil:Heating:Electric";
        if (same("blow through", in[20])) out[20] = "BlowThrough";
        if (same("draw through", in[20])) out[20] = "DrawThrough";
    }

    // UnitarySystem:HeatPump:WaterToAir
    void unitarySystemHeatPumpWaterToAir()
    {
        become("AirLoopHVAC:UnitaryHeatPump:WaterToAir");
        copyFields();
        // field 8 is object type/choice
        if (same("FAN:Simple:OnOff", in[8])) out[8] = "Fan:OnOff";
        // field 10 is object type/choice
        if (same("COIL:WaterToAirHP:ParameterEstimation:Heating", in[10])) out[10] = "Coil:Heating:WaterToAirHeatPump:ParameterEstimation";
        if (same("COIL:WaterToAirHP:EquationFit:Heating", in[10])) out[10] = "Coil:Heating:WaterToAirHeatPump:EquationFit";
        // field 13 is object type/choice
        if (same("COIL:WaterToAirHP:ParameterEstimation:Cooling", in[13])) out[13] = "Coil:Cooling:WaterToAirHeatPump:ParameterEstimation";
        if (same("COIL:WaterToAirHP:EquationFit:Cooling", in[13])) out[13] = "Coil:Cooling:WaterToAirHeatPump:EquationFit";
        // field 20 is object type/choice
        if (same("COIL:Gas:Heating", in[20])) out[20] = "Coil:Heating:Gas";
        if (same("COIL:Electric:Heating", in[20])) out[20] = "Coil:Heating:Electric";
        if (same("blow through", in[25])) out[25] = "BlowThrough";
        if (same("draw through", in[25])) out[25] = "DrawThrough";
    }

    // UNITARYSYSTEM:MULTISPEEDHEATPUMP:AIRTOAIR
    void unitarysystemMultispeedheatpumpAirtoair()
    {
        become("AirLoopHVAC:UnitaryHeatPump:AirToAir:MultiSpeed");
        copyFields();
        // field 7 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[7])) out[7] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[7])) out[7] = "Fan:ConstantVolume";
        if (same("blow through", in[9])) out[9] = "BlowThrough";
        if (same("draw through", in[9])) out[9] = "DrawThrough";
        // field 11 is object type/choice
        if (same("COIL:DX:MultiSpeed:Heating", in[11])) out[11] = "Coil:Heating:DX:MultiSpeed";
        // field 14 is object type/choice
        if (same("COIL:DX:MultiSpeed:Cooling", in[14])) out[14] = "Coil:Cooling:DX:MultiSpeed";
        // field 16 is object type/choice
        if (same("COIL:GAS:HEATING", in[16])) out[16] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[16])) out[16] = "Coil:Heating:Electric";
    }

    // UNITARYSYSTEM:VAV:CHANGEOVERBYPASS
    void unitarysystemVavChangeoverbypass()
    {
        become("AirLoopHVAC:UnitaryHeatCool:VAVChangeoverBypass");
        copyFields();
        // field 15 is object type/choice
        if (same("FAN:SIMPLE:ONOFF", in[15])) out[15] = "Fan:OnOff";
        if (same("FAN:SIMPLE:CONSTVOLUME", in[15])) out[15] = "Fan:ConstantVolume";
        if (same("blow through", in[17])) out[17] = "BlowThrough";
        if (same("draw through", in[17])) out[17] = "DrawThrough";
        // field 19 is object type/choice
        if (same("COIL:DX:CoolingBypassFactorEmpirical", in[19])) out[19] = "Coil:Cooling:DX:SingleSpeed";
        if (same("COIL:DX:CoolingHeatExchangerAssisted", in[19])) out[19] = "CoilSystem:Cooling:DX:HeatExchangerAssisted";
        if (same("COIL:DX:MultiMode:CoolingEmpirical", in[19])) out[19] = "Coil:Cooling:DX:TwoStageWithHumidityControlMode";
        // field 21 is object type/choice
        if (same("COIL:DX:HEATINGEMPIRICAL", in[21])) out[21] = "Coil:Heating:DX:SingleSpeed";
        if (same("COIL:GAS:HEATING", in[21])) out[21] = "Coil:Heating:Gas";
        if (same("COIL:ELECTRIC:HEATING", in[21])) out[21] = "Coil:Heating:Electric";
        if (same("Cooling Priority", in[23])) out[23] = "CoolingPriority";
        if (same("Heating Priority", in[23])) out[23] = "HeatingPriority";
        if (same("Zone Priority", in[23])) out[23] = "ZonePriority";
    }

    // VENTILATION
    void ventilation()
    {
        become("ZoneVentilation");
        copyFields();
        if (same("flow/zone", in[4])) out[4] = "Flow/Zone";
        if (same("flow/area", in[4])) out[4] = "Flow/Area";
        if (same("flow/person", in[4])) out[4] = "Flow/Person";
        if (same("ACH", in[4])) out[4] = "AirChanges/Hour";
    }

    // WATER HEATER:MIXED
    void waterHeaterMixed()
    {
        become("WaterHeater:Mixed");
        copyFields();
        if (same("CYCLE", in[6])) out[6] = "Cycle";
        if (same("MODULATE", in[6])) out[6] = "Modulate";
        if (same("PurchasedHeating", in[11])) out[11] = "DistrictHeating";
        if (same("PurchasedHeating", in[15])) out[15] = "DistrictHeating";
        if (same("PurchasedHeating", in[18])) out[18] = "DistrictHeating";
        if (same("SCHEDULE", in[20])) out[20] = "Schedule";
        if (same("ZONE", in[20])) out[20] = "Zone";
        if (same("OUTSIDE AIR NODE", in[20])) out[20] = "Outdoors";
    }

    // WATER HEATER:SIZING
    void waterHeaterSizing()
    {
        become("WaterHeater:Sizing");
        copyFields();
        if (same("Peak Draw", in[2])) out[2] = "PeakDraw";
        if (same("Residential HUD-FHA Minimum", in[2])) out[2] = "ResidentialHUD-FHAMinimum";
        if (same("Per Person", in[2])) out[2] = "PerPerson";
        if (same("Per Floor Area", in[2])) out[2] = "PerFloorArea";
        if (same("Per Unit", in[2])) out[2] = "PerUnit";
        if (same("Per Solar Collector Area", in[2])) out[2] = "PerSolarCollectorArea";
    }

    // WATER HEATER:STRATIFIED
    void waterHeaterStratified()
    {
        become("WaterHeater:Stratified");
        copyFields();
        if (same("VERTICAL CYLINDER", in[5])) out[5] = "VerticalCylinder";
        if (same("HORIZONTAL CYLINDER", in[5])) out[5] = "HorizontalCylinder";
        if (same("OTHER", in[5])) out[5] = "Other";
        if (same("MASTER-SLAVE", in[8])) out[8] = "MasterSlave";
        if (same("PurchasedHeating", in[17])) out[17] = "DistrictHeating";
        if (same("PurchasedHeating", in[20])) out[20] = "DistrictHeating";
        if (same("PurchasedHeating", in[24])) out[24] = "DistrictHeating";
        if (same("SCHEDULE", in[27])) out[27] = "Schedule";
        if (same("ZONE", in[27])) out[27] = "Zone";
        if (same("OUTSIDE AIR NODE", in[27])) out[27] = "Outdoors";
        if (same("FIXED", in[48])) out[48] = "Fixed";
        if (same("SEEKING", in[48])) out[48] = "Seeking";
    }

    // WATER MAINS TEMPERATURES
    void waterMainsTemperatures()
    {
        become("Site:WaterMainsTemperature");
        copyFields();
        if (same("SCHEDULE", in[1])) out[1] = "Schedule";
        if (same("CORRELATION", in[1])) out[1] = "Correlation";
    }

    // WATER STORAGE TANK
    void waterStorageTank()
    {
        become("WaterUse:Storage");
        copyFields();
        if (same("NONE", in[8])) out[8] = "None";
        if (same("MAINS", in[8])) out[8] = "Mains";
        if (same("GROUNDWATER WELL", in[8])) out[8] = "GroundwaterWell";
        if (same("OTHER TANK", in[8])) out[8] = "OtherTank";
        if (same("SCHEDULED TEMPERATURE", in[13])) out[13] = "ScheduledTemperature";
        if (same("THERMAL MODEL", in[13])) out[13] = "ThermalModel";
        if (same("SCHEDULE", in[15])) out[15] = "Schedule";
        if (same("ZONE", in[15])) out[15] = "Zone";
        if (same("EXTERIOR", in[15])) out[15] = "Outdoors";
    }

    // WATER USE CONNECTIONS
    void waterUseConnections()
    {
        become("WaterUse:Connections");
        copyFields();
        if (same("NONE", in[8])) out[8] = "None";
        if (same("IDEAL", in[8])) out[8] = "Ideal";
        if (same("COUNTERFLOW", in[8])) out[8] = "CounterFlow";
        if (same("CROSSFLOW", in[8])) out[8] = "CrossFlow";
        if (same("PLANT", in[9])) out[9] = "Plant";
        if (same("EQUIPMENT", in[9])) out[9] = "Equipment";
        if (same("PLANT AND EQUIPMENT", in[9])) out[9] = "PlantAndEquipment";
    }

    // WindowGapAirflowControl
    void windowGapAirflowControl()
    {
        become("WindowProperty:AirflowControl");
        copyFields();
        if (same("InsideAir", in[2])) out[2] = "IndoorAir";
        if (same("OutsideAir", in[2])) out[2] = "OutdoorAir";
        if (same("InsideAir", in[3])) out[3] = "IndoorAir";
        if (same("OutsideAir", in[3])) out[3] = "OutdoorAir";
        if (same("AlwaysOnAtMaxFlow", in[5])) out[5] = "AlwaysOnAtMaximumFlow";
    }

    // WindowShadingControl
    void windowShadingControl()
    {
        become("WindowProperty:ShadingControl");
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
        if (same("OnIfHighOutsideAirTemp", in[4])) out[4] = "OnIfHighOutdoorAirTemperature";
        if (same("OnIfHighZoneAirTemp", in[4])) out[4] = "OnIfHighZoneAirTemperature";
        if (same("OnNightIfLowOutsideTemp/OffDay", in[4])) out[4] = "OnNightIfLowOutdoorTempAndOffDay";
        if (same("OnNightIfLowInsideTemp/OffDay", in[4])) out[4] = "OnNightIfLowInsideTempAndOffDay";
        if (same("OnNightIfHeating/OffDay", in[4])) out[4] = "OnNightIfHeatingAndOffDay";
        if (same("OnNightIfLowOutsideTemp/OnDayIfCooling", in[4])) out[4] = "OnNightIfLowOutdoorTempAndOnDayIfCooling";
        if (same("OnNightIfHeating/OnDayIfCooling", in[4])) out[4] = "OnNightIfHeatingAndOnDayIfCooling";
        if (same("OffNight/OnDayIfCoolingAndHighSolarOnWindow", in[4])) out[4] = "OffNightAndOnDayIfCoolingAndHighSolarOnWindow";
        if (same("OnNight/OnDayIfCoolingAndHighSolarOnWindow", in[4])) out[4] = "OnNightAndOnDayIfCoolingAndHighSolarOnWindow";
        if (same("OnIfHighOutsideAirTempAndHighSolarOnWindow", in[4])) out[4] = "OnIfHighOutdoorAirTempAndHighSolarOnWindow";
        if (same("OnIfHighOutsideAirTempAndHighHorizontalSolar", in[4])) out[4] = "OnIfHighOutdoorAirTempAndHighHorizontalSolar";
    }

    // ZONE CONTROL:THERMAL COMFORT
    void zoneControlThermalComfort()
    {
        become("ZoneControl:Thermostat:ThermalComfort");
        copyFields();
        if (same("Specific Object", in[3])) out[3] = "SpecificObject";
        if (same("Object Average", in[3])) out[3] = "ObjectAverage";
        if (same("People Average", in[3])) out[3] = "PeopleAverage";
        // field 8 and every 2 thereafter is object type/choice
        for (int arg = 8; arg <= nFields; arg += 2) {
            if (same("Single Thermal Comfort Heating Setpoint:Fanger", in[arg])) out[arg] = "ThermostatSetpoint:ThermalComfort:Fanger:SingleHeating";
            if (same("Single Thermal Comfort Cooling SetPoint:Fanger", in[arg])) out[arg] = "ThermostatSetpoint:ThermalComfort:Fanger:SingleCooling";
            if (same("Single Thermal Comfort Heating Cooling Setpoint:Fanger", in[arg])) {
                out[arg] = "ThermostatSetpoint:ThermalComfort:Fanger:SingleHeatingOrCooling";
            }
            if (same("Dual Thermal Comfort Setpoint with Deadband:Fanger", in[arg])) {
                out[arg] = "ThermostatSetpoint:ThermalComfort:Fanger:DualSetpoint";
            }
        }
    }

    // ZONE CONTROL:THERMOSTATIC
    void zoneControlThermostatic()
    {
        become("ZoneControl:Thermostat");
        copyFields();
        // field 4 and every 2 thereafter is object type
        for (int arg = 4; arg <= nFields; arg += 2) {
            if (same("Single Heating Setpoint", in[arg])) out[arg] = "ThermostatSetpoint:SingleHeating";
            if (same("Single Cooling SetPoint", in[arg])) out[arg] = "ThermostatSetpoint:SingleCooling";
            if (same("Single Heating Cooling Setpoint", in[arg])) out[arg] = "ThermostatSetpoint:SingleHeatingOrCooling";
            if (same("Dual Setpoint with Deadband", in[arg])) out[arg] = "ThermostatSetpoint:DualSetpoint";
        }
    }

    // ZONE CONTROL:THERMOSTATIC:OPERATIVE TEMPERATURE
    void zoneControlThermostaticOperativeTemperature()
    {
        become("ZoneControl:Thermostat:OperativeTemperature");
        copyFields();
        if (same("CONSTANT", in[2])) out[2] = "Constant";
        if (same("SCHEDULED", in[2])) out[2] = "Scheduled";
    }

    // ZONE EQUIPMENT LIST
    void zoneEquipmentList()
    {
        become("ZoneHVAC:EquipmentList");
        copyFields();
        // field 2  and every 4 thereafter is object type/choice
        for (int arg = 2; arg <= nFields; arg += 4) {
            if (same("AIR DISTRIBUTION UNIT", in[arg])) out[arg] = "ZoneHVAC:AirDistributionUnit";
            if (same("DIRECT AIR", in[arg])) out[arg] = "AirTerminal:SingleDuct:Uncontrolled";
            if (same("AIR CONDITIONER:WINDOW:CYCLING", in[arg])) out[arg] = "ZoneHVAC:WindowAirConditioner";
            if (same("PACKAGEDTERMINAL:HEATPUMP:AIRTOAIR", in[arg])) out[arg] = "ZoneHVAC:PackagedTerminalHeatPump";
            if (same("PACKAGEDTERMINAL:AIRCONDITIONER", in[arg])) out[arg] = "ZoneHVAC:PackagedTerminalAirConditioner";
            if (same("FAN COIL UNIT:4 PIPE", in[arg])) out[arg] = "ZoneHVAC:FourPipeFanCoil";
            if (same("UNIT VENTILATOR", in[arg])) out[arg] = "ZoneHVAC:UnitVentilator";
            if (same("UNIT HEATER", in[arg])) out[arg] = "ZoneHVAC:UnitHeater";
            if (same("PURCHASED AIR", in[arg])) out[arg] = "ZoneHVAC:IdealLoadsAirSystem";
            if (same("BASEBOARD HEATER:WATER", in[arg])) out[arg] = "ZoneHVAC:Baseboard:RadiantConvective:Water";
            if (same("BASEBOARD HEATER:WATER:CONVECTIVE", in[arg])) out[arg] = "ZoneHVAC:Baseboard:Convective:Water";
            if (same("BASEBOARD HEATER:ELECTRIC:CONVECTIVE", in[arg])) out[arg] = "ZoneHVAC:Baseboard:Convective:Electric";
            if (same("HIGH TEMP RADIANT SYSTEM", in[arg])) out[arg] = "ZoneHVAC:HighTemperatureRadiant";
            if (same("LOW TEMP RADIANT SYSTEM:HYDRONIC", in[arg])) out[arg] = "ZoneHVAC:LowTemperatureRadiant:VariableFlow";
            if (same("LOW TEMP RADIANT SYSTEM:CONSTANT FLOW", in[arg])) out[arg] = "ZoneHVAC:LowTemperatureRadiant:ConstantFlow";
            if (same("LOW TEMP RADIANT SYSTEM:ELECTRIC", in[arg])) out[arg] = "ZoneHVAC:LowTemperatureRadiant:Electric";
            if (same("VENTILATED SLAB", in[arg])) out[arg] = "ZoneHVAC:VentilatedSlab";
            if (same("ZONE EXHAUST FAN", in[arg])) out[arg] = "Fan:ZoneExhaust";
            if (same("ENERGY RECOVERY VENTILATOR:STAND ALONE", in[arg])) out[arg] = "ZoneHVAC:EnergyRecoveryVentilator";
            if (same("HEAT PUMP:WATER HEATER", in[arg])) out[arg] = "WaterHeater:HeatPump";
        }
    }

    // ZONE RETURN AIR PATH
    void zoneReturnAirPath()
    {
        become("AirLoopHVAC:ReturnPath");
        copyFields();
        // field 3 and every 2 thereafter is object type
        for (int arg = 3; arg <= nFields; arg += 2) { out[arg] = renamedObject(in[arg]); }
    }

    // ZONE SIZING
    void zoneSizing()
    {
        become("Sizing:Zone");
        copyFields();
        if (same("flow/person", in[6])) out[6] = "Flow/Person";
        if (same("flow/zone", in[6])) out[6] = "Flow/Zone";
        if (same("flow/area", in[6])) out[6] = "Flow/Area";
        if (same("sum", in[6])) out[6] = "Sum";
        if (same("maximum", in[6])) out[6] = "Maximum";
        if (same("flow/zone", in[11])) out[11] = "Flow/Zone";
        if (same("design day", in[11])) out[11] = "DesignDay";
        if (same("design day with limit", in[11])) out[11] = "DesignDayWithLimit";
        if (same("flow/zone", in[16])) out[16] = "Flow/Zone";
        if (same("design day", in[16])) out[16] = "DesignDay";
        if (same("design day with limit", in[16])) out[16] = "DesignDayWithLimit";
    }

    // ZONE SUPPLY AIR PATH
    void zoneSupplyAirPath()
    {
        become("AirLoopHVAC:SupplyPath");
        copyFields();
        // field 3 and every 2 thereafter is object type
        for (int arg = 3; arg <= nFields; arg += 2) { out[arg] = renamedObject(in[arg]); }
    }

    // The new name of an object type that is mentioned in a field.
    Text renamedObject(Text const &oldName)
    {
        if (names.empty()) {
            // first line: number of names; then old and new name with a tab between them
            std::string_view file = embeddedFile("3.0.0 object names.txt");
            for (size_t start = file.find('\n') + 1, end; start < file.size(); start = end + 1) {
                end = std::min(file.find('\n', start), file.size());
                std::string_view line = file.substr(start, end - start);
                if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
                size_t tab = line.find('\t');
                if (tab != std::string_view::npos) names.emplace(upper(rtrim(line.substr(0, tab))), rtrim(ltrim(line.substr(tab + 1))));
            }
        }
        auto it = names.find(upper(oldName));
        return it == names.end() ? oldName : Text(it->second);
    }
};

} // namespace

std::unique_ptr<Transition> makeV2_2_0_to_V3_0_0() { return std::make_unique<V2_2_0_to_V3_0_0>(); }
