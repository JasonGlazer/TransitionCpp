// EnergyPlus 1.2.3 to 1.3.0
#include "../core/Transition.h"

namespace {

class V1_2_3_to_V1_3_0 final : public Transition
{
    using This = V1_2_3_to_V1_3_0;

public:
    V1_2_3_to_V1_3_0() : Transition("1.2.3", "1.3.0")
    {
        custom("adsElementData", &This::adsElementData);
        custom("adsLinkageData", &This::adsLinkageData);
        custom("adsNodeData", &This::adsNodeData);
        custom("adsSimulation", &This::adsSimulation);
        custom("building", &This::building);
        custom("comisStandardConditionsForCrackData", &This::comisStandardConditionsForCrackData);
        custom("comisSurfaceData", &This::comisSurfaceData);
        custom("electricEquipment", &This::electricEquipment);
        custom("lights", &This::lights);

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
};

} // namespace

std::unique_ptr<Transition> makeV1_2_3_to_V1_3_0() { return std::make_unique<V1_2_3_to_V1_3_0>(); }
