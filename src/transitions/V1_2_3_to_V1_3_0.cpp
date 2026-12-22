// EnergyPlus 1.2.3 to 1.3.0
#include "../core/Transition.h"

namespace {

class V1_2_3_to_V1_3_0 final : public Transition
{
    using This = V1_2_3_to_V1_3_0;

public:
    V1_2_3_to_V1_3_0() : Transition("1.2.3", "1.3.0")
    {
        on("ADS Element Data", &This::adsElementData);
        on("ADS Linkage Data", &This::adsLinkageData);
        on("ADS Node Data", &This::adsNodeData);
        on("ADS SIMULATION", &This::adsSimulation);
        on("BRANCH", &This::branch);
        on("BUILDING", &This::building);
        on("COIL:Water:SimpleCooling", &This::coilWaterSimpleCooling);
        on("COIL:WaterToAirHP:Cooling", &This::coilWaterToAirHPCooling);
        on("COIL:WaterToAirHP:Heating", &This::coilWaterToAirHPHeating);
        on("COMIS AIR FLOW:Crack", &This::comisAirFlowCrack);
        on("COMIS AIR FLOW:Opening", &This::comisAirFlowOpening);
        on("COMIS EXTERNAL NODE", &This::comisExternalNode);
        on("COMIS SIMULATION", &This::comisSimulation);
        on("COMIS SITE WIND CONDITIONS", &This::comisSiteWindConditions);
        on("COMIS STANDARD CONDITIONS FOR CRACK DATA", &This::comisStandardConditionsForCrackData);
        on("COMIS Surface Data", &This::comisSurfaceData);
        on("COMIS Zone Data", &This::comisZoneData);
        on("ELECTRIC EQUIPMENT", &This::electricEquipment);
        on("LIGHTS", &This::lights);
        on("UNITARYSYSTEM:HEATPUMP:WATERTOAIR", &This::unitarysystemHeatpumpWatertoair);
        on("WATER HEATER:SIMPLE", &This::waterHeaterSimple);
        on("WindowShadingControl", &This::windowShadingControl);

        rename("COMIS CP ARRAY", "AIRFLOWNETWORK:MULTIZONE:WIND PRESSURE COEFFICIENT ARRAY");
        rename("COMIS CP VALUES", "AIRFLOWNETWORK:MULTIZONE:WIND PRESSURE COEFFICIENT VALUES");

        drop("Airflow Model");
        drop("GENERATOR:FC:BATTERY DATA");
    }

private:
    void preprocess() override
    {
        if (idf.count("COMIS SIMULATION") == 0 || idf.count("ADS SIMULATION") == 0) return;
        for (const char *line : {"File contains both COMIS and ADS Simulation objects=",
                                 "Please contact EnergyPlus Support (energyplus-support@gard.com) for help in transitioning this file."}) {
            std::string text = line;
            if (text.back() == '=') text += fileName() + ".idf";
            display(text);
            audit(" .." + text);
        }
        throw ConversionStopped{"COMIS and ADS"};
    }

    // ADS Element Data
    void adsElementData()
    {
        changed = false;
        if (same(in[2], "DWC") && (same(in[4], "OTHER") || same(in[4], "SUPPLY CONNECTION") || same(in[4], "RETURN CONNECTION"))) {
            become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT DUCT");
            if (idf[num].numbers.size() <= 9) {
                out[1] = in[1];
                out(2, 8) = in(5, 11);
                nFields = 8;
                changed = true;
            } else {
                out[1] = in[1];
                out(2, 6) = in(5, 9);
                out(7, 8) = in(13, 14);
                nFields = 8;
                changed = true;
            }
        } else if (same(in[2], "DWC") && same(in[4], "SINGLE DUCT:CONST VOLUME:REHEAT")) {
            become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT TERMINAL UNIT");
            out(1, 2) = in(3, 4);
            out(3, 4) = in(5, 6);
            nFields = 4;
            changed = true;
        } else if (same(in[2], "CVF")) {
            become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT CONSTANT VOLUME FAN");
            out[1] = in[3];
            nFields = 1;
            changed = true;
        } else if (same(in[2], "DWC") && same(in[4], "COIL:DX:COOLINGBYPASSFACTOREMPIRICAL")) {
            become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT COIL");
            out(1, 4) = in(3, 6);
            nFields = 4;
            changed = true;
        } else if (same(in[2], "DWC") && same(in[4], "COIL:GAS:HEATING")) {
            objectName = "AIRFLOWNETWORK:DISTRIBUTION:COMPONENT COIL";
            out(1, 4) = in(3, 6);
            nFields = 4;
            changed = true;
        } else if (same(in[2], "DWC") && same(in[4], "COIL:ELECTRIC:HEATING")) {
            become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT COIL");
            out(1, 4) = in(3, 6);
            nFields = 4;
            changed = true;
        } else if (same(in[2], "PLR")) {
            // Find Linkage Data with Element=this one
            bool tzExt1 = false;
            bool tzExt2 = false;
            int node1 = 0;
            int node2 = 0;
            for (int xNum = 1; xNum <= idf.size(); ++xNum) {
                if (same(idf[xNum].name, "ADS LINKAGE DATA")) {
                    if (same(idf[xNum].alphas[4], in[1])) {
                        for (int yNum = 1; yNum <= idf.size(); ++yNum) {
                            if (!same(idf[yNum].name, "ADS NODE DATA")) continue;
                            if (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL")) {
                                if (same(idf[yNum].alphas[1], idf[xNum].alphas[2])) {
                                    // Found first node
                                    if (same(idf[yNum].alphas[2], "THERMAL ZONE")) tzExt1 = true;
                                    node1 = yNum;
                                }
                            }
                            if (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL")) {
                                if (same(idf[yNum].alphas[1], idf[xNum].alphas[3])) {
                                    // Found second node
                                    if (same(idf[yNum].alphas[2], "THERMAL ZONE")) tzExt2 = true;
                                    node2 = yNum;
                                }
                            }
                        }
                    }
                }
            }
            if (node1 == 0 || node2 == 0) {
                become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT LEAK");
                if (idf[num].numbers.size() <= 2) {
                    out[1] = in[1];
                    if (number(in[5]) == 0.0f) in[5] = "0.0001";
                    out[2] = in[5];
                    out[3] = in[6];
                    nFields = 3;
                    changed = true;
                } else {
                    out[1] = in[1];
                    if (number(in[5]) == 0.0f) in[5] = "0.0001";
                    out[2] = in[5];
                    out[3] = in[8];
                    nFields = 3;
                    changed = true;
                }
            } else if (tzExt1 && tzExt2) {
                // Link between two zones.
                become("AIRFLOWNETWORK:MULTIZONE:SURFACE CRACK DATA");
                if (idf[num].numbers.size() <= 2) {
                    out[1] = in[1];
                    if (number(in[5]) == 0.0f) in[5] = "0.0001";
                    out(2, 3) = in(5, 6);
                    out[4] = "ReferenceCrackConditions";
                    nFields = 4;
                } else {
                    out[1] = in[1];
                    if (number(in[5]) == 0.0f) in[5] = "0.0001";
                    out[2] = in[5];
                    out[3] = in[8];
                    out[4] = "ReferenceCrackConditions";
                    nFields = 4;
                }
                // Need to write this out plus one more object....
                write();
                become("AIRFLOWNETWORK:MULTIZONE:SURFACE");
                out[1] = "Surface in Zone=" + idf[node1].alphas[4] + " - InterZonal Surface";
                out[2] = in[1];
                out[3] = "";
                out[4] = "1.0";
                nFields = 4;
                changed = true;
            } else {
                // Link between zone and external/outside
                become("AIRFLOWNETWORK:MULTIZONE:SURFACE CRACK DATA");
                if (idf[num].numbers.size() <= 2) {
                    out[1] = in[1];
                    if (number(in[5]) == 0.0f) in[5] = "0.0001";
                    out(2, 3) = in(5, 6);
                    out[4] = "ReferenceCrackConditions";
                    nFields = 4;
                } else {
                    out[1] = in[1];
                    if (number(in[5]) == 0.0f) in[5] = "0.0001";
                    out[2] = in[5];
                    out[3] = in[8];
                    out[4] = "ReferenceCrackConditions";
                    nFields = 4;
                }
                // Need to write this out plus one more object....
                write();
                become("AIRFLOWNETWORK:MULTIZONE:SURFACE");
                if (tzExt1) {
                    out[1] = "Surface in Zone=" + idf[node1].alphas[4];
                } else {
                    out[1] = "Surface in Zone=" + idf[node2].alphas[4];
                }
                if (!tzExt1) {
                    out[1] = out[1] + " - facing=" + idf[node1].numbers[1];
                } else {
                    out[1] = out[1] + " - facing=" + idf[node2].numbers[1];
                }
                out[2] = in[1];
                out[3] = "";
                out[4] = "1.0";
                nFields = 4;
                changed = true;
            }
        } else if (same(in[2], "FAN")) {
            return skip();
        } else if (same(in[2], "ELA")) {
            become("AIRFLOWNETWORK:MULTIZONE:SURFACE EFFECTIVE LEAKAGE AREA");
            out[1] = in[1];
            out(2, 5) = in(5, 8);
            nFields = 5;
            // Find Linkage Data with Element=this one
            int node1 = 0;
            int node2 = 0;
            for (int xNum = 1; xNum <= idf.size(); ++xNum) {
                if (same(idf[xNum].name, "ADS LINKAGE DATA")) {
                    if (same(idf[xNum].alphas[4], in[1])) {
                        for (int yNum = 1; yNum <= idf.size(); ++yNum) {
                            if (!same(idf[yNum].name, "ADS NODE DATA")) continue;
                            if (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL")) {
                                if (same(idf[yNum].alphas[1], idf[xNum].alphas[2])) {
                                    // Found first node
                                    node1 = yNum;
                                }
                            }
                            if (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL")) {
                                if (same(idf[yNum].alphas[1], idf[xNum].alphas[3])) {
                                    // Found second node
                                    node2 = yNum;
                                }
                            }
                        }
                    }
                }
            }
            if (node1 == 0 || node2 == 0) {
                writeLine(" ! Cannot match ADS Element=" + in[1] + " to proper ADS Linkage/Nodes");
                writeLine(" ! Will have to complete manually");
            }
            // Need to write this out plus one more object....
            write();
            if (node1 == 0 || node2 == 0) return skip();
            become("AIRFLOWNETWORK:MULTIZONE:SURFACE");
            if (same(idf[node1].alphas[2], "THERMAL ZONE")) {
                out[1] = "Surface in Zone=" + idf[node1].alphas[4];
            } else if (same(idf[node2].alphas[2], "THERMAL ZONE")) {
                out[1] = "Surface in Zone=" + idf[node2].alphas[4];
            }
            if (same(idf[node1].alphas[2], "EXTERNAL")) {
                out[1] = out[1] + " - facing=" + idf[node1].numbers[1];
            } else if (same(idf[node2].alphas[2], "EXTERNAL")) {
                out[1] = out[1] + " - facing=" + idf[node2].numbers[1];
            }
            if (same(idf[node1].alphas[2], "THERMAL ZONE") && same(idf[node2].alphas[2], "THERMAL ZONE")) out[1] = out[1] + " - InterZonal Surface";
            out[2] = in[1];
            out[3] = "";
            out[4] = "1.0";
            nFields = 4;
            changed = true;
        } else if (same(in[2], "DOR")) {
            become("AIRFLOWNETWORK:MULTIZONE:COMPONENT SIMPLE OPENING");
            out[1] = in[1];
            if (number(in[5]) == 0.0f) in[5] = "0.0001";
            out[2] = in[5];
            out(3, 4) = in(8, 9);
            out[5] = in[12];
            changed = true;
            nFields = 5;
            // Find Linkage Data with Element=this one
            int node1 = 0;
            int node2 = 0;
            for (int xNum = 1; xNum <= idf.size(); ++xNum) {
                if (same(idf[xNum].name, "ADS LINKAGE DATA")) {
                    if (same(idf[xNum].alphas[4], in[1])) {
                        for (int yNum = 1; yNum <= idf.size(); ++yNum) {
                            if (!same(idf[yNum].name, "ADS NODE DATA")) continue;
                            if (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL")) {
                                if (same(idf[yNum].alphas[1], idf[xNum].alphas[2])) {
                                    // Found first node
                                    node1 = yNum;
                                }
                            }
                            if (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL")) {
                                if (same(idf[yNum].alphas[1], idf[xNum].alphas[3])) {
                                    // Found second node
                                    node2 = yNum;
                                }
                            }
                        }
                    }
                }
            }
            if (node1 == 0 || node2 == 0) {
                writeLine(" ! Cannot match ADS Element=" + in[1] + " to proper ADS Linkage/Nodes");
                writeLine(" ! Will have to complete manually");
            }
            // Need to write this out plus one more object....
            write();
            if (node1 == 0 || node2 == 0) return skip();
            become("AIRFLOWNETWORK:MULTIZONE:SURFACE");
            if (same(idf[node1].alphas[2], "THERMAL ZONE")) {
                out[1] = "SubSurface in Zone=" + idf[node1].alphas[4];
            } else if (same(idf[node2].alphas[2], "THERMAL ZONE")) {
                out[1] = "SubSurface in Zone=" + idf[node2].alphas[4];
            }
            if (same(idf[node1].alphas[2], "EXTERNAL")) {
                out[1] = out[1] + " - facing=" + idf[node1].numbers[1];
            } else if (same(idf[node2].alphas[2], "EXTERNAL")) {
                out[1] = out[1] + " - facing=" + idf[node2].numbers[1];
            }
            if (same(idf[node1].alphas[2], "THERMAL ZONE") && same(idf[node2].alphas[2], "THERMAL ZONE")) out[1] = out[1] + " - InterZonal Surface";
            out[2] = in[1];
            out[3] = "";
            out[4] = "1.0";
            nFields = 4;
            changed = true;
        } else if (same(in[2], "MRR")) {
            return skip();
        } else if (same(in[2], "DMP")) {
            return skip();
        } else if (same(in[2], "ELR")) {
            become("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT LEAKAGE RATIO");
            out[1] = in[1];
            out(2, 5) = in(5, 8);
            changed = true;
            nFields = 5;
        } else if (same(in[2], "CPD")) {
            become("AIRFLOWNETWORK:DISTRIBUTION:CONSTANT PRESSURE DROP");
            out[1] = in[1];
            out[2] = in[6];
            changed = true;
            nFields = 2;
        } else {
            audit(" Cannot convert ADS Element Data Object=" + in[1]);
            return skip();
        }
    }

    // ADS Linkage Data
    void adsLinkageData()
    {
        become("AIRFLOWNETWORK:DISTRIBUTION:LINKAGE");
        out(1, 2) = in(1, 2);
        out[3] = in[4];
        out[4] = in[6];
        out[5] = in[7];
        bool elaElement = false;
        bool delElement = false;
        bool tzExt1 = false;
        bool tzExt2 = false;
        for (int xNum = 1; xNum <= idf.size(); ++xNum) {
            if (same(idf[xNum].name, "ADS ELEMENT DATA")) {
                if (same(idf[xNum].alphas[1], in[6]) && same(idf[xNum].alphas[2], "ELA")) { // Match this element name
                    elaElement = true;
                    break;
                }
                if ((same(idf[xNum].alphas[1], in[6]) && same(idf[xNum].alphas[2], "DMP")) ||
                    same(idf[xNum].alphas[2], "MRR")) { // Match this element name
                    delElement = true;
                    break;
                }
                if (same(idf[xNum].alphas[1], in[6]) && same(idf[xNum].alphas[2], "PLR")) { // Match this element name
                    for (int yNum = 1; yNum <= idf.size(); ++yNum) {
                        if (same(idf[yNum].name, "ADS NODE DATA")) {
                            if (same(idf[yNum].alphas[1], in[2]) &&
                                (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL"))) {
                                tzExt1 = true;
                            }
                            if (same(idf[yNum].alphas[1], in[4]) &&
                                (same(idf[yNum].alphas[2], "THERMAL ZONE") || same(idf[yNum].alphas[2], "EXTERNAL"))) {
                                tzExt2 = true;
                            }
                        }
                    }
                }
            }
        }
        if (elaElement) return skip();
        if (delElement) return skip();
        if (tzExt1 && tzExt2) return skip();
        for (int xNum = 1; xNum <= idf.size(); ++xNum) {
            if (same(idf[xNum].name, "ADS NODE DATA")) {
                if (same(idf[xNum].alphas[1], in[2]) && same(idf[xNum].alphas[2], "THERMAL ZONE")) out[2] = idf[xNum].alphas[4];
            }
        }
        for (int xNum = 1; xNum <= idf.size(); ++xNum) {
            if (same(idf[xNum].name, "ADS NODE DATA")) {
                if (same(idf[xNum].alphas[1], in[4]) && same(idf[xNum].alphas[2], "THERMAL ZONE")) out[3] = idf[xNum].alphas[4];
            }
        }
        for (int xNum = 1; xNum <= idf.size(); ++xNum) {
            if (same(idf[xNum].name, "ADS ELEMENT DATA")) {
                if (same(idf[xNum].alphas[1], in[6]) && same(idf[xNum].alphas[2], "DWC") &&
                    (same(idf[xNum].alphas[4], "COIL:DX:COOLINGBYPASSFACTOREMPIRICAL") ||
                     same(idf[xNum].alphas[4], "SINGLE DUCT:CONST VOLUME:REHEAT") || same(idf[xNum].alphas[4], "COIL:GAS:HEATING") ||
                     same(idf[xNum].alphas[4], "COIL:ELECTRIC:HEATING"))) { // Match this element name
                    out[4] = idf[xNum].alphas[3];
                }
            }
            if (same(idf[xNum].name, "ADS ELEMENT DATA")) {
                if (same(idf[xNum].alphas[1], in[6]) && same(idf[xNum].alphas[2], "CVF") &&
                    same(idf[xNum].alphas[4], "FAN:SIMPLE:CONSTVOLUME")) { // Match this element name
                    out[4] = idf[xNum].alphas[3];
                }
            }
        }
        nFields = 6;
    }

    // ADS Node Data
    void adsNodeData()
    {
        changed = false;
        if (same(in[2], "THERMAL ZONE")) {
            become("AIRFLOWNETWORK:MULTIZONE:ZONE");
            out[1] = in[6];
            out[2] = "NoVent";
            out[3] = "";
            out[4] = "1.0";
            out[5] = "0.0";
            out[6] = "100.0";
            out[7] = "0.0";
            out[8] = "300000.0";
            changed = true;
            nFields = 8;
        } else if (same(in[2], "EXTERNAL") && same(in[3], "OTHER")) {
            return skip();
        } else if (same(in[2], "OTHER") && (same(in[3], "MIXER") || same(in[3], "SPLITTER") || same(in[3], "OUTSIDE AIR SYSTEM"))) {
            become("AIRFLOWNETWORK:DISTRIBUTION:NODE");
            out[1] = in[1];
            out[2] = "";
            out[3] = in[3];
            out[4] = in[5];
            changed = true;
            nFields = 4;
        } else {
            become("AIRFLOWNETWORK:DISTRIBUTION:NODE");
            out[1] = in[1];
            out[3] = in[2];
            if (same(out[3], "EXTERNAL")) out[3] = "OA Mixer Outside Air Stream Node";
            out[2] = in[3];
            out[4] = in[5];
            changed = true;
            nFields = 4;
        }
    }

    // ADS SIMULATION
    void adsSimulation()
    {
        become("AIRFLOWNETWORK SIMULATION");
        out[1] = in[1];
        if (same(in[2], "ADS")) {
            out[2] = "MultiZone with Distribution only during Fan Operation";
        } else {
            out[2] = "No MultiZone or Distribution";
        }
        out[3] = "Surface-Average Calculation";
        out[4] = "";
        out[5] = "LowRise";
        out(6, 9) = in(3, 6);
        out[10] = in[8];
        out[11] = "10";
        out[12] = "0.14";
        out[13] = "0.0";
        out[14] = "1.0";
        nFields = 14;
        // Need to write this out plus one more object....
        write();
        become("AIRFLOWNETWORK:MULTIZONE:REFERENCE CRACK CONDITIONS");
        out[1] = "ReferenceCrackConditions";
        out[2] = "20.0";
        out[3] = "101325";
        out[4] = "0.0";
        nFields = 4;
        // Need to write this out plus one more object....
        write();
        become("AIRFLOWNETWORK:MULTIZONE:SITE WIND CONDITIONS");
        out[1] = "0.0";
        out[2] = "0.18";
        nFields = 2;
    }

    // BRANCH
    void branch()
    {
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (same(out[arg], "COIL:WATERTOAIRHP:HEATING")) {
                out[arg] = "Coil:WaterToAirHP:ParameterEstimation:Heating";
                changed = true;
            } else if (same(out[arg], "COIL:WATERTOAIRHP:COOLING")) {
                out[arg] = "Coil:WaterToAirHP:ParameterEstimation:Cooling";
                changed = true;
            } else if (same(out[arg], "COIL:WATER:SIMPLECOOLING")) {
                out[arg] = "COIL:Water:Cooling";
                changed = true;
            }
        }
        // Changes for COMIS objects
    }

    // BUILDING
    void building()
    {
        copyUnchanged();
        if (nFields == 8) {
            changed = true;
            if (same(out[8], "YES")) {
                out[6] = out[6] + "WithReflections";
                out[8] = "";
                nFields = 7;
            } else if (same(out[8], "NO")) {
                out[8] = "";
                nFields = 7;
            }
        }
    }

    // COIL:Water:SimpleCooling
    void coilWaterSimpleCooling()
    {
        newObject = definition("COIL:WATER:COOLING");
        objectName = "COIL:Water:Cooling";
        out(1, 2) = in(1, 2);
        out(3, 9) = "autosize";
        out(10, 13) = in(6, 9);
        out[14] = "SimpleAnalysis";
        out[15] = "CrossFlow";
        nFields = 15;
    }

    // COIL:WaterToAirHP:Cooling
    void coilWaterToAirHPCooling()
    {
        newObject = definition("COIL:WATERTOAIRHP:PARAMETERESTIMATION:COOLING");
        copyFields();
    }

    // COIL:WaterToAirHP:Heating
    void coilWaterToAirHPHeating()
    {
        newObject = definition("COIL:WATERTOAIRHP:PARAMETERESTIMATION:HEATING");
        copyFields();
    }

    // COMIS AIR FLOW:Crack
    void comisAirFlowCrack()
    {
        become("AIRFLOWNETWORK:MULTIZONE:SURFACE CRACK DATA");
        out(1, 3) = in(1, 3);
        out[4] = "ReferenceCrackConditions";
        nFields = 4;
    }

    // COMIS AIR FLOW:Opening
    void comisAirFlowOpening()
    {
        become("AIRFLOWNETWORK:MULTIZONE:COMPONENT DETAILED OPENING");
        copyFields();
        nFields = std::min(26, nFields);
    }

    // COMIS EXTERNAL NODE
    void comisExternalNode()
    {
        become("AIRFLOWNETWORK:MULTIZONE:EXTERNAL NODE");
        out[1] = in[1];
        nFields = 1;
    }

    // COMIS SIMULATION
    void comisSimulation()
    {
        become("AIRFLOWNETWORK SIMULATION");
        out[1] = "AirflowNetwork 1";
        if (same(in[1], "VENT")) {
            out[2] = "MultiZone Without Distribution";
        } else {
            out[2] = "No MultiZone or Distribution";
        }
        out[3] = in[16];
        if (out[3].empty()) out[3] = "Input";
        out[4] = in[15];
        out[5] = in[17];
        out[6] = in[12];
        out[7] = in[11];
        out[8] = in[6];
        out[9] = in[5];
        out[10] = in[4];
        if (number(in[4]) == 1.0f) out[10] = "-0.5";
        out(11, 12) = in(13, 14);
        out(13, 14) = in(18, 19);
        if (out[13].empty()) out[13] = "0.0";
        if (out[14].empty()) out[14] = "1.0";
        nFields = 14;
    }

    // COMIS SITE WIND CONDITIONS
    void comisSiteWindConditions()
    {
        become("AIRFLOWNETWORK:MULTIZONE:SITE WIND CONDITIONS");
        out[1] = in[1];
        out[2] = in[3];
        nFields = 2;
    }

    // COMIS STANDARD CONDITIONS FOR CRACK DATA
    void comisStandardConditionsForCrackData()
    {
        become("AIRFLOWNETWORK:MULTIZONE:REFERENCE CRACK CONDITIONS");
        out[1] = "ReferenceCrackConditions";
        out[2] = in[1];
        out[3] = roundDigits(number(in[2]) * 1000.0f, 0);
        out[4] = roundDigits(number(in[3]) / 1000.0f, 3);
        nFields = 4;
    }

    // COMIS Surface Data
    void comisSurfaceData()
    {
        become("AIRFLOWNETWORK:MULTIZONE:SURFACE");
        out(1, 4) = in(1, 4);
        if (nFields > 4) {
            out[5] = in[6];
            out[6] = in[5];
            out[7] = in[7];
            if (out[7].empty()) out[7] = "1.0";
            for (int arg = 8; arg <= nFields; ++arg) { out[arg] = in[arg]; }
        }
    }

    // COMIS Zone Data
    void comisZoneData()
    {
        become("AIRFLOWNETWORK:MULTIZONE:ZONE");
        out[1] = in[1];
        out[3] = in[2];
        out[2] = in[3];
        out(4, 9) = in(4, 9);
        nFields = 9;
        if (out[9].empty()) nFields = 8;
    }

    // ELECTRIC EQUIPMENT
    void electricEquipment()
    {
        copyFields();
        if (nFields >= 8) {
            if (!out[8].empty()) {
                int xNum = static_cast<int>(number(out[8]));
                if (xNum == 0) {
                    out[8] = "General";
                } else {
                    out[8] = "Category " + integer(xNum, 2, 2);
                }
            }
        }
    }

    // LIGHTS
    void lights()
    {
        copyFields();
        if (same(out[9], "GENERALLIGHTS") || out[9].empty()) {
            for (int xNum = 1; xNum <= idf.size(); ++xNum) {
                if (same(idf[xNum].name, "DAYLIGHTING:DETAILED")) {
                    if (same(idf[xNum].alphas[1], out[2])) out[8] = "1.0";
                }
                if (same(idf[xNum].name, "DAYLIGHTING:DELIGHT")) {
                    if (same(idf[xNum].alphas[2], out[2])) out[8] = "1.0";
                }
            }
        }
    }

    // UNITARYSYSTEM:HEATPUMP:WATERTOAIR
    void unitarysystemHeatpumpWatertoair()
    {
        out(1, 11) = in(1, 11);
        out[10] = "Coil:WaterToAirHP:ParameterEstimation:Heating";
        out[12] = "0.001";
        out(13, 14) = in(11, 12);
        out[13] = "Coil:WaterToAirHP:ParameterEstimation:Cooling";
        out[15] = "0.001";
        out(16, 21) = in(14, 19);
        // delete field 20 -- supplemental heating capacity
        out(22, 25) = in(21, 24);
        nFields = 25;
    }

    // WATER HEATER:SIMPLE
    void waterHeaterSimple()
    {
        writeLine("");
        skip();
    }

    // WindowShadingControl
    void windowShadingControl()
    {
        copyFields();
        if (same("InteriorNonInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorNonInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("InteriorInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("Schedule", in[4])) out[4] = "OnIfScheduleAllows";
        if (same("SolarOnWindow", in[4])) out[4] = "OnIfHighSolarOnWindow";
        if (same("HorizontalSolar", in[4])) out[4] = "OnIfHighHorizontalSolar";
        if (same("OutsideAirTemp", in[4])) out[4] = "OnIfHighOutsideAirTemp";
        if (same("ZoneAirTemp", in[4])) out[4] = "OnIfHighZoneAirTemp";
        if (same("ZoneCooling", in[4])) out[4] = "OnIfHighZoneCooling";
        if (same("Glare", in[4])) out[4] = "OnIfHighGlare";
        if (same("DaylightIlluminance", in[4])) out[4] = "MeetDaylightIlluminanceSetpoint";
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_2_3_to_V1_3_0() { return std::make_unique<V1_2_3_to_V1_3_0>(); }
