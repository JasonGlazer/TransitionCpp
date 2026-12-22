// EnergyPlus 24.1.0 to 24.2.0
#include "../core/Transition.h"

namespace {

class V24_1_0_to_V24_2_0 final : public Transition
{
    using This = V24_1_0_to_V24_2_0;

public:
    V24_1_0_to_V24_2_0() : Transition("24.1.0", "24.2.0")
    {
        on("HeatPump:PlantLoop:EIR:Cooling", &This::heatPumpPlantLoopEirCooling);
        on("HeatPump:PlantLoop:EIR:Heating", &This::heatPumpPlantLoopEirHeating);
        on("OutputControl:Files", &This::outputControlFiles);
        on("ZoneHVAC:TerminalUnit:VariableRefrigerantFlow", &This::zoneHVACTerminalUnitVariableRefrigerantFlow);
        for (const char *type : {"SETPOINTMANAGER:SCHEDULED",
                                 "SETPOINTMANAGER:SCHEDULED:DUALSETPOINT",
                                 "SETPOINTMANAGER:OUTDOORAIRRESET",
                                 "SETPOINTMANAGER:SINGLEZONE:REHEAT",
                                 "SETPOINTMANAGER:SINGLEZONE:HEATING",
                                 "SETPOINTMANAGER:SINGLEZONE:COOLING",
                                 "SETPOINTMANAGER:SINGLEZONE:HUMIDITY:MINIMUM",
                                 "SETPOINTMANAGER:SINGLEZONE:HUMIDITY:MAXIMUM",
                                 "SETPOINTMANAGER:MIXEDAIR",
                                 "SETPOINTMANAGER:OUTDOORAIRPRETREAT",
                                 "SETPOINTMANAGER:WARMEST",
                                 "SETPOINTMANAGER:COLDEST",
                                 "SETPOINTMANAGER:RETURNAIRBYPASSFLOW",
                                 "SETPOINTMANAGER:WARMESTTEMPERATUREFLOW",
                                 "SETPOINTMANAGER:MULTIZONE:HEATING:AVERAGE",
                                 "SETPOINTMANAGER:MULTIZONE:COOLING:AVERAGE",
                                 "SETPOINTMANAGER:MULTIZONE:MINIMUMHUMIDITY:AVERAGE",
                                 "SETPOINTMANAGER:MULTIZONE:MAXIMUMHUMIDITY:AVERAGE",
                                 "SETPOINTMANAGER:MULTIZONE:HUMIDITY:MINIMUM",
                                 "SETPOINTMANAGER:MULTIZONE:HUMIDITY:MAXIMUM",
                                 "SETPOINTMANAGER:FOLLOWOUTDOORAIRTEMPERATURE",
                                 "SETPOINTMANAGER:FOLLOWSYSTEMNODETEMPERATURE",
                                 "SETPOINTMANAGER:FOLLOWGROUNDTEMPERATURE",
                                 "SETPOINTMANAGER:CONDENSERENTERINGRESET",
                                 "SETPOINTMANAGER:CONDENSERENTERINGRESET:IDEAL",
                                 "SETPOINTMANAGER:SINGLEZONE:ONESTAGECOOLING",
                                 "SETPOINTMANAGER:SINGLEZONE:ONESTAGEHEATING",
                                 "SETPOINTMANAGER:RETURNTEMPERATURE:CHILLEDWATER",
                                 "SETPOINTMANAGER:RETURNTEMPERATURE:HOTWATER"})
            spmTypes.add(std::string(type));
    }

private:
    struct FanVOTransitionInfo
    {
        Text oldFanName;
        Text availSchedule;
        Text fanTotalEff_str;
        Text pressureRise_str;
        Text maxAirFlow_str;
        Text minFlowInputMethod;
        Text minAirFlowFrac_str;
        Text fanPowerMinAirFlow_str;
        Text motorEfficiency;
        Text motorInAirStreamFrac;
        Text coeff1;
        Text coeff2;
        Text coeff3;
        Text coeff4;
        Text coeff5;
        Text inletAirNodeName;
        Text outletAirNodeName;
        Text endUseSubCat;
    };
    int numFanVariableVolume = 0;
    List<FanVOTransitionInfo> oldFanVO;
    List<Text> spmTypes;
    int totSPMs = 0;
    int vrftu_i = 1;
    int spmIndex = 0;

    void preprocess() override
    {
        for (int i = 1; i <= spmTypes.size(); ++i) { totSPMs += idf.count(spmTypes[i]); }
        List<Text> spmNames;
        for (int i = 1; i <= spmTypes.size(); ++i) {
            for (int spmNum = 1; spmNum <= idf.count(spmTypes[i]); ++spmNum) {
                IdfObject &item = idf.item(spmTypes[i], spmNum);
                // VerifyName(TRIM(Alphas(1)), SPMNames, spmIndex, SPMErrorFound, IsBlank, "SetpointManager Unicity");
                if (position(item.alphas[1], spmNames) != 0) {
                    fatal("SetpointManager Unicity of Names: SPM of type " + spmTypes[i] + " has a name already found=" + item.alphas[1]);
                }
                spmNames.add(item.alphas[1]);
            }
        }
        // collect old VAV fans to be deleted
        int numVRFTU = idf.count("ZONEHVAC:TERMINALUNIT:VARIABLEREFRIGERANTFLOW");
        List<Text> vavFanNameToDelete(numVRFTU);
        for (int n = 1; n <= idf.size(); ++n) {
            if (same(idf[n].name, "ZONEHVAC:TERMINALUNIT:VARIABLEREFRIGERANTFLOW")) {
                if (same(idf[n].alphas[7], "FAN:VARIABLEVOLUME")) {
                    vavFanNameToDelete[vrftu_i] = idf[n].alphas[8];
                } else {
                    vavFanNameToDelete[vrftu_i] = "";
                }
                ++vrftu_i;
            }
        }
        // accumulate info on VAV fans
        numFanVariableVolume = idf.count("FAN:VARIABLEVOLUME");
        oldFanVO = List<FanVOTransitionInfo>(numFanVariableVolume);
        int numOldFanVO = 1;
        for (int n = 1; n <= idf.size(); ++n) {
            if (same(idf[n].name, "FAN:VARIABLEVOLUME")) {
                oldFanVO[numOldFanVO].oldFanName = idf[n].alphas[1];
                oldFanVO[numOldFanVO].availSchedule = idf[n].alphas[2];
                oldFanVO[numOldFanVO].fanTotalEff_str = idf[n].numbers[1];
                oldFanVO[numOldFanVO].pressureRise_str = idf[n].numbers[2];
                oldFanVO[numOldFanVO].maxAirFlow_str = idf[n].numbers[3];
                oldFanVO[numOldFanVO].minFlowInputMethod = idf[n].alphas[3];
                oldFanVO[numOldFanVO].minAirFlowFrac_str = idf[n].numbers[4];
                oldFanVO[numOldFanVO].fanPowerMinAirFlow_str = idf[n].numbers[5];
                oldFanVO[numOldFanVO].motorEfficiency = idf[n].numbers[6];
                oldFanVO[numOldFanVO].motorInAirStreamFrac = idf[n].numbers[7];
                oldFanVO[numOldFanVO].coeff1 = idf[n].numbers[8];  // Coefficient1 Constant
                oldFanVO[numOldFanVO].coeff2 = idf[n].numbers[9];  // Coefficient2 x
                oldFanVO[numOldFanVO].coeff3 = idf[n].numbers[10]; // Coefficient3 x**2
                oldFanVO[numOldFanVO].coeff4 = idf[n].numbers[11]; // Coefficient4 x**3
                oldFanVO[numOldFanVO].coeff5 = idf[n].numbers[12]; // Coefficient5 x**4
                oldFanVO[numOldFanVO].inletAirNodeName = idf[n].alphas[4];
                oldFanVO[numOldFanVO].outletAirNodeName = idf[n].alphas[5];
                if (idf[n].alphas.size() == 6) {
                    oldFanVO[numOldFanVO].endUseSubCat = idf[n].alphas[6];
                } else {
                    oldFanVO[numOldFanVO].endUseSubCat = "";
                }
                if (position(idf[n].alphas[1], vavFanNameToDelete) != 0) idf[n].deleted = true;
                ++numOldFanVO;
            }
        }
    }

    // HeatPump:PlantLoop:EIR:Cooling
    void heatPumpPlantLoopEirCooling()
    {
        out(1, 6) = in(1, 6);
        out[7] = ""; // Heat Recovery Inlet Node Name
        out[8] = ""; // Heat Recovery Outlet Node Name
        out(9, 11) = in(7, 9);
        out[12] = ""; // Heat Recovery Reference Flow Rate
        out(13, nFields + 3) = in(10, nFields);
        nFields += 3;
    }

    // HeatPump:PlantLoop:EIR:Heating
    void heatPumpPlantLoopEirHeating()
    {
        out(1, 6) = in(1, 6);
        out[7] = ""; // Heat Recovery Inlet Node Name
        out[8] = ""; // Heat Recovery Outlet Node Name
        out(9, 11) = in(7, 9);
        out[12] = ""; // Heat Recovery Reference Flow Rate
        out(13, nFields + 3) = in(10, nFields);
        nFields += 3;
    }

    // OutputControl:Files
    void outputControlFiles()
    {
        out(1, 8) = in(1, 8);
        out[9] = in[9]; // Set new Output Space Sizing the same as old Output Zone Sizing
        out(10, nFields + 1) = in(9, nFields);
        ++nFields;
    }

    // ZoneHVAC:TerminalUnit:VariableRefrigerantFlow
    void zoneHVACTerminalUnitVariableRefrigerantFlow()
    {
        changed = false;
        bool isVariableVolume = false;
        out(1, 13) = in(1, 13);
        Text sysFanName;
        if (same(in[14], "FAN:VARIABLEVOLUME")) {
            changed = true;
            isVariableVolume = true;
            out[14] = "Fan:SystemModel";
            out[15] = in[15];
            sysFanName = in[15];
        } else {
            out(14, 15) = in(14, 15);
        }
        out(16, nFields) = in(16, nFields);
        if (isVariableVolume) {
            write("ZoneHVAC:TerminalUnit:VariableRefrigerantFlow", nFields, out, newObject);
            // create fan system model object
            objectName = "Fan:SystemModel";
            for (int n3 = 1; n3 <= numFanVariableVolume; ++n3) {
                if (same(oldFanVO[n3].oldFanName, sysFanName)) {
                    become(objectName);
                    out[1] = sysFanName;
                    out[2] = oldFanVO[n3].availSchedule;
                    out[3] = oldFanVO[n3].inletAirNodeName;
                    out[4] = oldFanVO[n3].outletAirNodeName;
                    out[5] = oldFanVO[n3].maxAirFlow_str;
                    out[6] = "Continuous"; // Speed Control Method
                    if (same(oldFanVO[n3].minFlowInputMethod, "FixedFlowRate")) {
                        if (!same(oldFanVO[n3].maxAirFlow_str, "AUTOSIZE")) {
                            bool error = false;
                            float fanPowerMinAirFlow = number(oldFanVO[n3].fanPowerMinAirFlow_str, error);
                            if (error) severe("Invalid Number, FAN:VARIABLEVOLUME field 8, Fan Power Minimum Air Flow Rate, Name=" + out[1]);
                            float maxAirFlow = number(oldFanVO[n3].maxAirFlow_str, error);
                            if (error) severe("Invalid Number, FAN:VARIABLEVOLUME field 5, Maximum Flow Rate, Name=" + out[1]);
                            out[7] = fixed(fanPowerMinAirFlow / maxAirFlow, 15, 5);
                        } else {
                            bool error = false;
                            float fanPowerMinAirFlow = number(oldFanVO[n3].fanPowerMinAirFlow_str, error);
                            if (error) severe("Invalid Number, FAN:VARIABLEVOLUME field 8, Fan Power Minimum Air Flow Rate, Name=" + out[1]);
                            if (fanPowerMinAirFlow != 0) { // don't know how to do division with autosize
                                message("Warning",
                                        "Cannot calculate Electric Power Minimum Flow Rate Fraction for Fan:SystemModel=" + pad(sysFanName, 500) +
                                            " when old Fan:VariableVolume Maximum Flow Rate is autosize and Fan Power Minimum Air Flow Rate is "
                                            "non-zero. Electric Power Minimum Flow Rate Fraction is set to zero. Manually size the Maximum Flow Rate "
                                            "if Electric Power Minimum Flow Rate Fraction should not be zero.");
                                warning("Cannot calculate Electric Power Minimum Flow Rate Fraction for Fan:SystemModel=" + pad(sysFanName, 500) +
                                        " when old Fan:VariableVolume Maximum Flow Rate is autosize and Fan Power Minimum Air Flow Rate is non-zero. "
                                        "Electric Power Minimum Flow Rate Fraction is set to zero. Manually size the Maximum Flow Rate if Electric "
                                        "Power Minimum Flow Rate Fraction should not be zero.");
                            }
                            out[7] = "0.0";
                        }
                    } else {
                        out[7] = oldFanVO[n3].minAirFlowFrac_str;
                    }
                    out[8] = oldFanVO[n3].pressureRise_str;      // Design Pressure Rise {Pa}
                    out[9] = oldFanVO[n3].motorEfficiency;       // Motor Efficiency
                    out[10] = oldFanVO[n3].motorInAirStreamFrac; // Motor In Air Stream Fraction
                    out[11] = "autosize";
                    out[12] = "TotalEfficiencyAndPressure"; // chose this becuase power per flow or per pressure are unknown
                    out[13] = "";                           // Electric Power Per Unit Flow Rate {W/(m3/s)}
                    out[14] = "";                           // Electric Power Per Unit Flow Rate Per Unit Pressure {W/((m3/s)-Pa)}
                    out[15] = oldFanVO[n3].fanTotalEff_str; // Fan Total Efficiency
                    out[16] = sysFanName + "_curve";        // Electric Power Function of Flow Fraction Curve Name
                    out[17] = "";
                    out[18] = "";
                    out[19] = "";
                    out[20] = "";
                    out[21] = oldFanVO[n3].endUseSubCat; // End-Use Subcategory
                    nFields = 21;                        // Design Electric Power Consumption {W}
                    write();
                    // create curve object
                    become("Curve:Quartic");
                    out[1] = sysFanName + "_curve";
                    out[2] = oldFanVO[n3].coeff1; // Coefficient1 Constant
                    out[3] = oldFanVO[n3].coeff2; // Coefficient2 x
                    out[4] = oldFanVO[n3].coeff3; // Coefficient3 x**2
                    out[5] = oldFanVO[n3].coeff4; // Coefficient4 x**3
                    out[6] = oldFanVO[n3].coeff5; // Coefficient5 x**4
                    out[7] = "0.0";               // Minimum Value of x
                    out[8] = "1.0";               // Maximum Value of x
                    out[9] = "0.0";               // Minimum Curve Output
                    out[10] = "5.0";              // Maximum Curve Output
                    out[11] = "Dimensionless";    // Input Unit Type for X
                    out[12] = "Dimensionless";    // Output Unit Type
                    nFields = 12;
                }
            }
        }
        // TODO: not sure if need to keep all of this...
    }
};

} // namespace

std::unique_ptr<Transition> makeV24_1_0_to_V24_2_0() { return std::make_unique<V24_1_0_to_V24_2_0>(); }
