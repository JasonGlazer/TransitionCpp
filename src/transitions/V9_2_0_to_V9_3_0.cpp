// EnergyPlus 9.2.0 to 9.3.0
#include "../core/Transition.h"

namespace {

class V9_2_0_to_V9_3_0 final : public Transition
{
    using This = V9_2_0_to_V9_3_0;

public:
    V9_2_0_to_V9_3_0() : Transition("9.2.0", "9.3.0")
    {
        custom("airflowNetworkDistributionLinkage", &This::airflowNetworkDistributionLinkage);
        custom("airflowNetworkDistributionNode", &This::airflowNetworkDistributionNode);
        custom("airLoopHVAC", &This::airLoopHVAC);
        custom("airLoopHVACSupplyPlenum", &This::airLoopHVACSupplyPlenum);
        custom("airLoopHVACZoneSplitter", &This::airLoopHVACZoneSplitter);
        custom("airTerminalSingleDuctUncontrolled", &This::airTerminalSingleDuctUncontrolled);
        custom("energyManagementSystemProgram", &This::energyManagementSystemProgram);
        custom("energyManagementSystemSubroutine", &This::energyManagementSystemSubroutine);
        custom("globalGeometryRules", &This::globalGeometryRules);
        custom("meterCustom", &This::meterCustom);
        custom("meterCustomDecrement", &This::meterCustomDecrement);
        custom("roomAirNodeAirflowNetworkHVACEquipment", &This::roomAirNodeAirflowNetworkHVACEquipment);
        custom("shadowCalculation", &This::shadowCalculation);
        custom("zoneHVACEquipmentList", &This::zoneHVACEquipmentList);
    }

private:
    List<Text> atsduNodeNames;
    List<Text> matchingATSDUAirFlowNodeNames;
    int totATSDUObjs = 0;

    void preprocess() override
    {
        // Begin Pre-process AirTerminal:SingleDuct:Uncontrolled
        // Clean up from any previous passes, then re-allocate
        totATSDUObjs = idf.count("AIRTERMINAL:SINGLEDUCT:UNCONTROLLED");
        if (totATSDUObjs > 0) atsduNodeNames = List<Text>(totATSDUObjs);
        int totAFNDistNodeObjs = idf.count("AIRFLOWNETWORK:DISTRIBUTION:NODE");
        if (totAFNDistNodeObjs > 0) matchingATSDUAirFlowNodeNames = List<Text>(totATSDUObjs);
        for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
            IdfObject &item = idf.item("AIRTERMINAL:SINGLEDUCT:UNCONTROLLED", atCount);
            // Store Zone Supply Air Node Name to search and replace later in AirLoopHVAC:ZoneSplitter and AirLoopHVAC:SupplyPlenum objects
            atsduNodeNames[atCount] = item.alphas[3];
            if (totATSDUObjs > 0) {
                // Find and Store name of corresponding AIRFLOWNETWORK:DISTRIBUTION:NODE object to search for later in AIRFLOWNETWORK:DISTRIBUTION:LINKAGE objects
                for (int nodeCount = 1; nodeCount <= totAFNDistNodeObjs; ++nodeCount) {
                    IdfObject &item2 = idf.item("AIRFLOWNETWORK:DISTRIBUTION:NODE", nodeCount);
                    if (same(item2.alphas[2], atsduNodeNames[atCount])) {
                        matchingATSDUAirFlowNodeNames[atCount] = item2.alphas[1];
                        break;
                    }
                }
            }
        }
    }

    // AirflowNetwork:Distribution:Linkage
    void airflowNetworkDistributionLinkage()
    {
        changed = false;
        if (totATSDUObjs > 0) {
            // Does this linkage contain an match an AIRFLOWNETWORK:DISTRIBUTION:NODE that matches an AirTerminal:SingleDuct:Uncontrolled node name
            bool nodeFound = false;
            for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                if (!in[3].empty() && same(in[3], matchingATSDUAirFlowNodeNames[atCount])) {
                    nodeFound = true;
                    break;
                }
            }
            if (nodeFound) {
                // Modify this object
                out(1, 2) = in(1, 2);
                out[3] = in[3] + " ATInlet";
                out[4] = in[4]; // this is required, so it should be present
                changed = true;
                if (nFields > 4) out[5] = in[5];
                // Create companion object for the new linkage from in[3] "...ATInlet" to original outlet in[3]
                extra[1] = in[1] + " ATInlet";
                extra[2] = in[3] + " ATInlet";
                extra[3] = in[3];
                // Assume that the existing referenced component is a duct - look for it
                int ductObjNum = idf.itemNumber("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT:DUCT", in[4]);
                if (ductObjNum > 0) {
                    extra[4] = in[1] + " ATInlet Duct"; // reference a new tiny duct object created next
                } else {
                    warning("Linkage component name for AirflowNetwork:Distribution:Linkage= " + in[1]);
                    detail("Is not an AirflowNetwork:Distribution:Component:Duct. Diffs may result from duplicate linkage component.");
                    extra[4] = in[4];
                }
                if (nFields > 4) extra[5] = in[5];
                write("AirflowNetwork:Distribution:Linkage", nFields, extra, newObject);
                if (ductObjNum > 0) {
                    // If duct was found above create a very short matching new duct object for the new linkage
                    IdfObject &item = idf.item("AIRFLOWNETWORK:DISTRIBUTION:COMPONENT:DUCT", ductObjNum);
                    extraObject = definition("AirflowNetwork:Distribution:Component:Duct");
                    extra.clear();
                    extra[1] = in[1] + " ATInlet Duct";
                    extra[2] = "0.0001";
                    extraObject.nFields = item.numbers.size() + 1;
                    // First, copy all the same values for remaining fields
                    extra(3, extraObject.nFields) = item.numbers(2, item.numbers.size());
                    // Now set loss coefficients as small as possible to minimize diffs
                    extra[6] = "0.0";
                    extra[7] = "0.0000001";
                    extra[8] = "0.0000001";
                    write("AirflowNetwork:Distribution:Component:Duct", extraObject.nFields, extra, extraObject);
                }
            } else {
                copyUnchanged();
            }
        } else {
            copyUnchanged();
        }
        // Whew - Done with the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    // AirflowNetwork:Distribution:Node
    void airflowNetworkDistributionNode()
    {
        changed = false;
        if (totATSDUObjs > 0) {
            // Does this node match an AirTerminal:SingleDuct:Uncontrolled node name
            bool nodeFound = false;
            for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                if (same(in[2], atsduNodeNames[atCount])) {
                    nodeFound = true;
                    break;
                }
            }
            if (nodeFound) {
                // Create companion object for the new node name
                extra[1] = in[1] + " ATInlet";
                extra[2] = in[2] + " ATInlet";
                if (nFields > 2) extra(3, nFields) = in(3, nFields);
                write("AirflowNetwork:Distribution:Node", nFields, extra, newObject);
            }
            // Either way, do nothing with this object, let it pass through unchanged
            copyUnchanged();
        } else {
            copyUnchanged();
        }
        // And still more for the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    // AirLoopHVAC
    void airLoopHVAC()
    {
        changed = false;
        if (totATSDUObjs > 0) {
            bool nodeFound = false;
            // Is the node referenced directly here?
            for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                if (same(in[9], atsduNodeNames[atCount])) {
                    nodeFound = true;
                    break;
                }
            }
            if (!nodeFound) {
                // Is the node referenced via a NodeList here?
                int totNodeListOjbs = idf.count("NODELIST");
                for (int nodeListCount = 1; nodeListCount <= totNodeListOjbs; ++nodeListCount) {
                    IdfObject &item = idf.item("NODELIST", nodeListCount);
                    // Does this NodeList name match the AirloopHVAC field?
                    int nodeCount = 0;
                    if (same(in[9], item.alphas[1])) {
                        for (nodeCount = 2; nodeCount <= nFields; ++nodeCount) {
                            for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                                if (same(item.alphas[nodeCount], atsduNodeNames[atCount])) {
                                    nodeFound = true;
                                    break;
                                }
                            }
                            if (nodeFound) break;
                        }
                    } else {
                        continue;
                    }
                    if (nodeFound) {
                        // Make a new nodelist object
                        extra[1] = item.alphas[1] + " ATInlet";
                        if (nodeCount > 2) extra(2, nodeCount - 1) = item.alphas(2, nodeCount - 1);
                        extra[nodeCount] = item.alphas[nodeCount] + " ATInlet";
                        if (item.alphas.size() > nodeCount) extra(nodeCount + 1, item.alphas.size()) = item.alphas(nodeCount + 1, item.alphas.size());
                        write("NodeList", item.alphas.size(), extra);
                        break;
                    }
                }
            }
            // Now, finally, modify the AirLoopHVAC object, or pass it through
            if (nodeFound) {
                // Found the node name directly referenced or via a NodeList
                changed = true;
                out(1, 8) = in(1, 8);
                out[9] = in[9] + " ATInlet";
                out(10, nFields) = in(10, nFields);
            } else {
                // Node name not found - past this object through untouched
                copyUnchanged();
            }
        } else {
            copyUnchanged();
        }
        // Wait - there's more for the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    // AirLoopHVAC:SupplyPlenum
    void airLoopHVACSupplyPlenum()
    {
        changed = false;
        if (totATSDUObjs > 0) {
            out(1, 4) = in(1, 4);
            // Loop through outlet node names looking for a match to an AirTerminal:SingleDuct:Uncontrolled node name
            for (int nodeCountA = 5; nodeCountA <= nFields; ++nodeCountA) {
                bool nodeFound = false;
                // Is the node referenced directly here?
                for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                    if (same(in[nodeCountA], atsduNodeNames[atCount])) {
                        nodeFound = true;
                        break;
                    }
                }
                if (!nodeFound) {
                    // Is the node referenced via a NodeList here?
                    int totNodeListOjbs = idf.count("NODELIST");
                    for (int nodeListCount = 1; nodeListCount <= totNodeListOjbs; ++nodeListCount) {
                        IdfObject &item = idf.item("NODELIST", nodeListCount);
                        // Does this NodeList name match the AirloopHVAC field?
                        int nodeCount = 0;
                        if (same(in[nodeCountA], item.alphas[1])) {
                            for (nodeCount = 2; nodeCount <= nFields; ++nodeCount) {
                                for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                                    if (same(item.alphas[nodeCount], atsduNodeNames[atCount])) {
                                        nodeFound = true;
                                        break;
                                    }
                                }
                                if (nodeFound) break;
                            }
                        } else {
                            continue;
                        }
                        if (nodeFound) {
                            // Make a new nodelist object
                            extra[1] = item.alphas[1] + " ATInlet";
                            if (nodeCount > 2) extra(2, nodeCount - 1) = item.alphas(2, nodeCount - 1);
                            extra[nodeCount] = item.alphas[nodeCount] + " ATInlet";
                            if (item.alphas.size() > nodeCount) {
                                extra(nodeCount + 1, item.alphas.size()) = item.alphas(nodeCount + 1, item.alphas.size());
                            }
                            write("NodeList", item.alphas.size(), extra);
                            break;
                        }
                    }
                }
                if (nodeFound) {
                    out[nodeCountA] = in[nodeCountA] + " ATInlet";
                } else {
                    out[nodeCountA] = in[nodeCountA];
                }
            }
            changed = true;
        } else {
            copyUnchanged();
        }
        // This is yet another part of the transition for AirTerminal:SingleDuct:Uncontrolled
        // The node name could be referenced in an AirLoopHVAC F9 "Demand Side Inlet Node Names" either directly or in a NodeList
    }

    // AirLoopHVAC:ZoneSplitter
    void airLoopHVACZoneSplitter()
    {
        changed = false;
        if (totATSDUObjs > 0) {
            out(1, 2) = in(1, 2);
            // Loop through outlet node names looking for a match to an AirTerminal:SingleDuct:Uncontrolled node name
            for (int nodeCountA = 3; nodeCountA <= nFields; ++nodeCountA) {
                bool nodeFound = false;
                // Is the node referenced directly here?
                for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                    if (same(in[nodeCountA], atsduNodeNames[atCount])) {
                        nodeFound = true;
                        break;
                    }
                }
                if (!nodeFound) {
                    // Is the node referenced via a NodeList here?
                    int totNodeListOjbs = idf.count("NODELIST");
                    for (int nodeListCount = 1; nodeListCount <= totNodeListOjbs; ++nodeListCount) {
                        IdfObject &item = idf.item("NODELIST", nodeListCount);
                        // Does this NodeList name match the AirloopHVAC field?
                        int nodeCount = 0;
                        if (same(in[nodeCountA], item.alphas[1])) {
                            for (nodeCount = 2; nodeCount <= nFields; ++nodeCount) {
                                for (int atCount = 1; atCount <= totATSDUObjs; ++atCount) {
                                    if (same(item.alphas[nodeCount], atsduNodeNames[atCount])) {
                                        nodeFound = true;
                                        break;
                                    }
                                }
                                if (nodeFound) break;
                            }
                        } else {
                            continue;
                        }
                        if (nodeFound) {
                            // Make a new nodelist object
                            extra[1] = item.alphas[1] + " ATInlet";
                            if (nodeCount > 2) extra(2, nodeCount - 1) = item.alphas(2, nodeCount - 1);
                            extra[nodeCount] = item.alphas[nodeCount] + " ATInlet";
                            if (item.alphas.size() > nodeCount) {
                                extra(nodeCount + 1, item.alphas.size()) = item.alphas(nodeCount + 1, item.alphas.size());
                            }
                            write("NodeList", item.alphas.size(), extra);
                            break;
                        }
                    }
                }
                if (nodeFound) {
                    out[nodeCountA] = in[nodeCountA] + " ATInlet";
                } else {
                    out[nodeCountA] = in[nodeCountA];
                }
            }
            changed = true;
        } else {
            copyUnchanged();
        }
        // This is still part of the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    // AirTerminal:SingleDuct:Uncontrolled
    void airTerminalSingleDuctUncontrolled()
    {
        // ZoneHVAC:EquipmentList already has a transition rule of its own, so add this object type change there
        newObject = definition("AirTerminal:SingleDuct:ConstantVolume:NoReheat");
        out(1, 2) = in(1, 2);
        out[3] = in[3] + " ATInlet";
        out[4] = in[3];
        out(5, 7) = in(4, 6);
        write("AirTerminal:SingleDuct:ConstantVolume:NoReheat", 7, out, newObject);
        written();
        extraObject = definition("ZoneHVAC:AirDistributionUnit");
        extra[1] = in[1] + " ADU";
        extra[2] = in[3];
        extra[3] = "AirTerminal:SingleDuct:ConstantVolume:NoReheat";
        extra[4] = in[1];
        extra[5] = "";
        extra[6] = "";
        extra[7] = in[7];
        write("ZoneHVAC:AirDistributionUnit", extraObject.nFields, extra, extraObject);
        // This is part of the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    // EnergyManagementSystem:Program
    void energyManagementSystemProgram()
    {
        changed = false;
        // UpdateEMSFunctionName will set changed = .false. if it makes a change
        copyFields();
        Text emsOldName = "@CpAirFnWTdb";
        Text emsNewName = "@CpAirFnW";
        if (nFields >= 2) {
            for (int i = 2; i <= nFields; ++i) { updateFunctionName(out[i], emsOldName, emsNewName); }
        }
    }

    // EnergyManagementSystem:Subroutine
    void energyManagementSystemSubroutine()
    {
        changed = false;
        // UpdateEMSFunctionName will set changed = .false. if it makes a change
        copyFields();
        Text emsOldName = "@CpAirFnWTdb";
        Text emsNewName = "@CpAirFnW";
        if (nFields >= 2) {
            for (int i = 2; i <= nFields; ++i) { updateFunctionName(out[i], emsOldName, emsNewName); }
        }
    }

    // GlobalGeometryRules
    void globalGeometryRules()
    {
        copyUnchanged();
        if (nFields >= 1) {
            if (same(in[1], "ULC")) {
                out[1] = "UpperLeftCorner";
            } else if (same(in[1], "LLC")) {
                out[1] = "LowerLeftCorner";
            } else if (same(in[1], "LRC")) {
                out[1] = "LowerRightCorner";
            } else if (same(in[1], "URC")) {
                out[1] = "UpperRightCorner";
            }
            if (!same(in[1], out[1])) changed = true;
        }
        if (nFields >= 2) {
            if (same(in[2], "CCW")) {
                out[2] = "Counterclockwise";
            } else if (same(in[2], "CW")) {
                out[2] = "Clockwise";
            }
            if (!same(in[2], out[2])) changed = true;
        }
        if (nFields >= 3) {
            if (same(in[3], "WCS")) {
                out[3] = "World";
            } else if (same(in[3], "WorldCoordinateSystem")) {
                out[3] = "World";
            } else if (same(in[3], "Absolute")) {
                out[3] = "World";
            } else if (same(in[3], "Local")) {
                out[3] = "Relative";
            } else if (same(sub(in[3], 1, 3), "Rel")) {
                out[3] = "Relative";
            }
            if (!same(in[3], out[3])) changed = true;
        }
        if (nFields >= 4) {
            if (same(in[4], "WCS")) {
                out[4] = "World";
            } else if (same(in[4], "WorldCoordinateSystem")) {
                out[4] = "World";
            } else if (same(in[4], "Absolute")) {
                out[4] = "World";
            } else if (same(in[4], "Local")) {
                out[4] = "Relative";
            } else if (same(sub(in[4], 1, 3), "Rel")) {
                out[4] = "Relative";
            }
            if (!same(in[4], out[4])) changed = true;
        }
        if (nFields >= 5) {
            if (same(in[5], "WCS")) {
                out[5] = "World";
            } else if (same(in[5], "WorldCoordinateSystem")) {
                out[5] = "World";
            } else if (same(in[5], "Absolute")) {
                out[5] = "World";
            } else if (same(in[5], "Local")) {
                out[5] = "Relative";
            } else if (same(sub(in[5], 1, 3), "Rel")) {
                out[5] = "Relative";
            }
            if (!same(in[5], out[5])) changed = true;
        }
    }

    // Meter:Custom
    void meterCustom()
    {
        customMeter();
        if (nFields >= 2) fixFuelType(out[2]);
    }

    // Meter:CustomDecrement
    void meterCustomDecrement()
    {
        customDecrementMeter();
        if (nFields >= 2) fixFuelType(out[2]);
    }

    // RoomAir:Node:AirflowNetwork:HVACEquipment
    void roomAirNodeAirflowNetworkHVACEquipment()
    {
        changed = false;
        if (totATSDUObjs > 0) {
            copyUnchanged();
            // Loop through "ZoneHVAC or Air Terminal Equipment Object Type" fields looking for
            // "AirTerminal:SingleDuct:Uncontrolled" and replace with "AirTerminal:SingleDuct:ConstantVolume:NoReheat"
            // Four extensible fields
            for (int curField = 2; curField <= nFields - 1; curField += 4) {
                if (same(in[curField], "AirTerminal:SingleDuct:Uncontrolled")) {
                    out[curField] = "AirTerminal:SingleDuct:ConstantVolume:NoReheat";
                    changed = true;
                }
            }
        } else {
            copyUnchanged();
        }
        // And even more for the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    // ShadowCalculation
    void shadowCalculation()
    {
        objectName = "ShadowCalculation";
        if (same(in[6], "ScheduledShading")) {
            out[1] = "Scheduled";
        } else if (same(in[6], "ImportedShading")) {
            out[1] = "Imported";
        } else {
            out[1] = "PolygonClipping";
        }
        if (same(in[1], "AverageOverDaysInFrequency")) {
            out[2] = "Periodic";
        } else if (same(in[1], "TimestepFrequency")) {
            out[2] = "Timestep";
        }
        out(3, 5) = in(2, 4);
        out[6] = "";
        out[7] = in[5];
        out(8, newObject.nFields) = in(7, oldObject.nFields);
        ++nFields;
    }

    // ZoneHVAC:EquipmentList
    void zoneHVACEquipmentList()
    {
        for (int curField = 1; curField <= nFields; ++curField) {
            // Add air terminal unit object type and name change here (see AirTerminal:SingleDuct:Uncontrolled above)
            if (curField > 2) {
                if (same(in[curField], "AirTerminal:SingleDuct:Uncontrolled")) {
                    out[curField] = "ZoneHVAC:AirDistributionUnit";
                } else if (same(in[curField - 1], "AirTerminal:SingleDuct:Uncontrolled")) {
                    out[curField] = in[curField] + " ADU";
                } else {
                    out[curField] = in[curField];
                }
            } else {
                out[curField] = in[curField];
            }
        }
        // This is part of the transition for AirTerminal:SingleDuct:Uncontrolled
    }

    void fixFuelType(Text &fuel)
    {
        static const char *const names[][2] = {
            {"Electric", "Electricity"},   {"Elec", "Electricity"},          {"Gas", "NaturalGas"},
            {"Natural Gas", "NaturalGas"}, {"PropaneGas", "Propane"},        {"LPG", "Propane"},
            {"Propane Gas", "Propane"},    {"FuelOil#1", "FuelOilNo1"},      {"Fuel Oil #1", "FuelOilNo1"},
            {"Fuel Oil", "FuelOilNo1"},    {"Distillate Oil", "FuelOilNo1"}, {"DistillateOil", "FuelOilNo1"},
            {"FuelOil#2", "FuelOilNo2"},   {"Fuel Oil #2", "FuelOilNo2"},    {"Residual Oil", "FuelOilNo2"},
            {"ResidualOil", "FuelOilNo2"},
        };
        for (auto const &n : names) {
            if (!same(fuel, n[0])) continue;
            fuel = std::string(n[1]);
            changed = true;
            return;
        }
    }

    // "Set X = @OldName argument1 argument2" becomes "Set X = @NewName argument1": the last argument is not used any more.
    void updateFunctionName(Text &line, Text const &oldName, Text const &newName)
    {
        std::vector<std::string> words;
        for (size_t p = 0; p < static_cast<size_t>(line.size());) {
            size_t start = line.sv().find_first_not_of(' ', p);
            if (start == std::string_view::npos) break;
            p = std::min(line.sv().find(' ', start), static_cast<size_t>(line.size()));
            words.push_back(cut(line.sv().substr(start, p - start), 20));
        }
        if (words.size() < 4 || !same(words[3], oldName)) return;
        words[3] = cut(newName, 20);
        std::string result;
        for (size_t i = 0; i + 1 < words.size() && i < 19; ++i) result += (i ? " " : "") + words[i];
        line = cut(result, 100);
        changed = true;
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_2_0_to_V9_3_0() { return std::make_unique<V9_2_0_to_V9_3_0>(); }
