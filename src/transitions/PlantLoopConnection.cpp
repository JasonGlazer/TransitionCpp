#include "PlantLoopConnection.h"

namespace {
// Text fields of a plant loop
enum PlantLoopField {
    Name = 1,
    OperationScheme = 3,
    SetpointNode = 4,
    SupplyInlet = 5,
    SupplyOutlet = 6,
    SupplyBranches = 7,
    SupplyConnectors = 8,
    DemandInlet = 9,
    DemandOutlet = 10,
    DemandBranches = 11,
    DemandConnectors = 12,
    CommonPipe = 16
};

std::string typeAndName(IdfObject const &object) { return object.name + ":" + object.alphas[1]; }
} // namespace

PlantLoopConnectionTransition::Names const PlantLoopConnectionTransition::namesBefore30 = {
    "CONNECTION COMPONENT:PLANTLOOP",
    "CONNECTION COMPONENT:PLANTLOOP:CONTROLLED",
    "PLANT LOOP",
    "PLANT OPERATION SCHEMES",
    "PLANT EQUIPMENT LIST",
    "BRANCH LIST",
    "CONNECTOR LIST",
    "NODE LIST",
    "Common Pipe",
    "Two Way Common Pipe",
    {{"SET POINT MANAGER:SCHEDULED", 4},
     {"SET POINT MANAGER:SCHEDULED:DUALSETPOINT", 5},
     {"SET POINT MANAGER:OUTSIDE AIR", 3},
     {"SET POINT MANAGER:SINGLE ZONE REHEAT", 6},
     {"SET POINT MANAGER:SINGLE ZONE HEATING", 6},
     {"SET POINT MANAGER:SINGLE ZONE COOLING", 6},
     {"SET POINT MANAGER:SINGLE ZONE MIN HUM", 5},
     {"SET POINT MANAGER:SINGLE ZONE MAX HUM", 4},
     {"SET POINT MANAGER:MIXED AIR", 6},
     {"SET POINT MANAGER:WARMEST", 5},
     {"SET POINT MANAGER:COLDEST", 5},
     {"SET POINT MANAGER:OUTSIDE AIR PRETREAT", 7},
     {"SET POINT MANAGER:WARMEST TEMP FLOW", 5}},
    "SYSTEM AVAILABILITY MANAGER:DIFFERENTIAL THERMOSTAT",
    {"SYSTEM AVAILABILITY MANAGER:HIGH TEMPERATURE TURN OFF", "SYSTEM AVAILABILITY MANAGER:HIGH TEMPERATURE TURN ON",
     "SYSTEM AVAILABILITY MANAGER:LOW TEMPERATURE TURN OFF", "SYSTEM AVAILABILITY MANAGER:LOW TEMPERATURE TURN ON"},
    "Preprocessor Message"};

PlantLoopConnectionTransition::Names const PlantLoopConnectionTransition::namesFrom30 = {
    "PLANTLOOPCONNECTION",
    "PLANTLOOPCONNECTION:CONTROLLED",
    "PLANTLOOP",
    "PLANTEQUIPMENTOPERATIONSCHEMES",
    "PLANTEQUIPMENTLIST",
    "BRANCHLIST",
    "CONNECTORLIST",
    "NODELIST",
    "CommonPipe",
    "TwoWayCommonPipe",
    {{"SETPOINTMANAGER:SCHEDULED", 4},
     {"SETPOINTMANAGER:SCHEDULED:DUALSETPOINT", 5},
     {"SETPOINTMANAGER:OUTDOORAIRRESET", 3},
     {"SETPOINTMANAGER:SINGLEZONE:REHEAT", 6},
     {"SETPOINTMANAGER:SINGLEZONE:HEATING", 6},
     {"SETPOINTMANAGER:SINGLEZONE:COOLING", 6},
     {"SETPOINTMANAGER:SINGLEZONE:HUMIDITY:MINIMUM", 5},
     {"SETPOINTMANAGER:SINGLEZONE:HUMIDITY:MAXIMUM", 4},
     {"SETPOINTMANAGER:MIXEDAIR", 6},
     {"SETPOINTMANAGER:WARMEST", 5},
     {"SETPOINTMANAGER:COLDEST", 5},
     {"SETPOINTMANAGER:OUTDOORAIRPRETREAT", 7},
     {"SETPOINTMANAGER:WARMESTTEMPERATUREFLOW", 5}},
    "AVAILABILITYMANAGER:DIFFERENTIALTHERMOSTAT",
    {"AVAILABILITYMANAGER:HIGHTEMPERATURETURNOFF", "AVAILABILITYMANAGER:HIGHTEMPERATURETURNON", "AVAILABILITYMANAGER:LOWTEMPERATURETURNOFF",
     "AVAILABILITYMANAGER:LOWTEMPERATURETURNON"},
    "Output:PreprocessorMessage"};

struct PlantLoopConnectionTransition::Loops
{
    // The branches with the two sides of the connection, and the lists these branches are in
    Text primaryBranch, secondaryBranch;
    Text primaryBranchList, secondaryBranchList;

    int primaryLoop = 0; // number of the object

    // Nodes that disappear, except that the setpoint may move to the primary loop
    Text setpointNode, setpointNodeList;
    Text secondarySupplyInlet, secondarySupplyOutlet;
    Text primaryDemandInlet, primaryDemandOutlet;

    bool disappears(Text const &node) const
    {
        return same(node, secondarySupplyInlet) || same(node, secondarySupplyOutlet) || same(node, primaryDemandInlet) ||
               same(node, primaryDemandOutlet);
    }
};

// The result: the primary loop gets the demand side of the secondary loop and a common pipe.  The secondary loop,
// its supply side and the old demand side of the primary loop are deleted.
void PlantLoopConnectionTransition::replacePlantLoopConnections(Names const &names)
{
    Loops loops;
    for (int c = 1; c <= idf.size(); ++c) {
        IdfObject &connection = idf[c];
        if (!connection.is(names.connection) && !connection.is(names.controlledConnection)) continue;
        const std::string primarySide = upper(connection.alphas[2]), secondarySide = upper(connection.alphas[4]); // inlet nodes
        writeLine("! connection component, name=" + connection.alphas[1] + ", primary side=" + primarySide + ", secondary side=" + secondarySide);
        connection.deleted = true;

        // Find the branches with the connection ...
        for (int i = 1; i <= idf.size(); ++i) {
            IdfObject &branch = idf[i];
            if (!branch.is("BRANCH")) continue;
            if (same(branch.alphas[4], primarySide)) {
                loops.primaryBranch = upper(branch.alphas[1]);
                branch.deleted = true;
                writeLine("! primary side branch=" + loops.primaryBranch);
            }
            if (same(branch.alphas[4], secondarySide)) {
                loops.secondaryBranch = upper(branch.alphas[1]);
                branch.deleted = true;
                writeLine("! secondary side branch=" + loops.secondaryBranch);
            }
        }

        // ... and take them out of their lists.  The last name in the list then appears twice, as it always did.
        auto takeOut = [this](FieldList &list, int field) {
            const int last = list.size();
            for (int k = field; k < last; ++k) list.set(k, list[k + 1]);
        };
        for (int i = 1; i <= idf.size(); ++i) {
            if (!idf[i].is(names.branchList)) continue;
            FieldList &list = idf[i].alphas;
            for (int k = 2; k <= list.size(); ++k) {
                if (same(list[k], loops.primaryBranch)) {
                    loops.primaryBranchList = upper(list[1]);
                    takeOut(list, k);
                    writeLine("! primary side branch list=" + loops.primaryBranchList);
                }
                if (same(list[k], loops.secondaryBranch)) {
                    loops.secondaryBranchList = upper(list[1]);
                    takeOut(list, k);
                    writeLine("! secondary side branch list=" + loops.secondaryBranchList);
                }
            }
        }

        // The secondary loop has the connection on its supply side.
        int secondary = 0;
        for (int i = 1; i <= idf.size() && secondary == 0; ++i) {
            if (!idf[i].is(names.plantLoop)) continue;
            FieldList const &loop = idf[i].alphas;
            const bool supply = same(loop[SupplyBranches], loops.secondaryBranchList);
            if (!supply && !same(loop[DemandBranches], loops.secondaryBranchList)) continue;
            if (supply) {
                secondary = i;
                idf[i].deleted = true;
                writeLine("! secondary plant loop (from supply side=" + loop[Name]);
            } else writeLine("! secondary plant loop (from demand side)=" + loop[Name]);
            loops.setpointNode = loops.setpointNodeList = loop[SetpointNode];
            writeLine("! secondary set point manager=" + loops.setpointNode);
            loops.secondarySupplyInlet = loop[SupplyInlet];
            loops.secondarySupplyOutlet = loop[SupplyOutlet];
        }

        // The primary loop has the connection on its demand side.
        int pump = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (!idf[i].is(names.plantLoop)) continue;
            FieldList &loop = idf[i].alphas;
            if (same(loop[SupplyBranches], loops.primaryBranchList)) writeLine("! primary plant loop (from supply side=" + loop[Name]);
            if (!same(loop[DemandBranches], loops.primaryBranchList)) continue;
            writeLine("! primary plant loop (from demand side=" + loop[Name]);
            if (secondary == 0) {
                severe("No plant loop has the secondary side of " + connection.name + "=" + connection.alphas[1] +
                       " on its supply side.  Check the new file.");
                continue;
            }
            const Text oldBranches = loop[DemandBranches], oldConnectors = loop[DemandConnectors];
            loops.primaryDemandInlet = loop[DemandInlet];
            loops.primaryDemandOutlet = loop[DemandOutlet];
            const FieldList old = idf[secondary].alphas;
            for (int field : {DemandInlet, DemandOutlet, DemandBranches, DemandConnectors}) loop.set(field, old[field]);
            loop.set(CommonPipe, std::string(connection.is(names.connection) ? names.commonPipe : names.twoWayCommonPipe));
            loops.primaryLoop = i;

            for (int k = 1; k <= idf.size(); ++k) {
                IdfObject &object = idf[k];
                auto isList = [&object](const char *type, Text const &name) { return object.is(type) && same(object.alphas[1], name); };
                if (isList(names.operationSchemes, old[OperationScheme])) removeOperationScheme(object, names);
                if (isList(names.branchList, old[SupplyBranches])) removeBranchList(object, "secondary", "supply", pump);
                if (isList(names.connectorList, old[SupplyConnectors])) removeConnectorList(object, "secondary", "supply");
                if (isList(names.branchList, oldBranches)) removeBranchList(object, "primary", "demand", pump);
                if (isList(names.connectorList, oldConnectors)) removeConnectorList(object, "primary", "demand");
                if (pump != 0) movePump(idf[i], names, pump);
            }
        }

        updateSetpointManagers(connection, loops, names);
    }
}

// Deletes the operation scheme of the secondary loop, with its load ranges and their equipment lists.
void PlantLoopConnectionTransition::removeOperationScheme(IdfObject &scheme, Names const &names)
{
    scheme.deleted = true;
    writeLine("! secondary plant loop, op scheme=" + scheme.alphas[1]);
    for (int k = 2; k <= scheme.alphas.size(); k += 3) {
        for (int i = 1; i <= idf.size(); ++i) {
            IdfObject &operation = idf[i];
            if (!operation.is(scheme.alphas[k]) || !same(operation.alphas[1], scheme.alphas[k + 1])) continue;
            operation.deleted = true;
            for (int m = 2; m <= operation.alphas.size(); ++m) {
                for (int j = 1; j <= idf.size(); ++j) {
                    if (idf[j].is(names.equipmentList) && same(idf[j].alphas[1], operation.alphas[m])) idf[j].deleted = true;
                }
            }
        }
    }
}

// Deletes a list of branches, the branches, and everything on them but a pump.
void PlantLoopConnectionTransition::removeBranchList(IdfObject &list, const char *loop, const char *side, int &pump)
{
    const std::string note = std::string("! ") + loop + " plant loop, ";
    list.deleted = true;
    writeLine(note + side + " branch list=" + list.alphas[1]);
    for (int k = 2; k <= list.alphas.size(); ++k) {
        for (int i = 1; i <= idf.size(); ++i) {
            IdfObject &branch = idf[i];
            if (!branch.is("BRANCH") || !same(branch.alphas[1], list.alphas[k])) continue;
            branch.deleted = true;
            writeLine(note + "branch=" + branch.alphas[1]);
            for (int field = 2; field <= branch.alphas.size(); field += 5) {
                Text const &type = branch.alphas[field], &name = branch.alphas[field + 1];
                const bool isPump = sameStart(type, "PUMP");
                for (int j = 1; j <= idf.size(); ++j) {
                    if (!idf[j].is(type) || !same(idf[j].alphas[1], name)) continue;
                    if (isPump) {
                        pump = j;
                        writeLine(note + side + " side pump=" + typeAndName(idf[j]));
                        break;
                    }
                    idf[j].deleted = true;
                    writeLine(note + "branch component=" + typeAndName(idf[j]));
                }
            }
        }
    }
}

// Deletes a list of connectors and the splitters and mixers in it.
void PlantLoopConnectionTransition::removeConnectorList(IdfObject &list, const char *loop, const char *side)
{
    const std::string note = std::string("! ") + loop + " plant loop, " + side + " connector list";
    list.deleted = true;
    writeLine(note + "=" + list.alphas[1]);
    for (int k = 2; k <= list.alphas.size(); k += 2) {
        for (int i = 1; i <= idf.size(); ++i) {
            if (!idf[i].is(list.alphas[k]) || !same(idf[i].alphas[1], list.alphas[k + 1])) continue;
            writeLine(note + " item=" + typeAndName(idf[i]));
            idf[i].deleted = true;
        }
    }
}

// The pump of a deleted branch replaces the first component of the inlet branch on the new demand side.
void PlantLoopConnectionTransition::movePump(IdfObject const &primaryLoop, Names const &names, int &pump)
{
    for (int i = 1; i <= idf.size(); ++i) {
        if (!idf[i].is(names.branchList) || !same(idf[i].alphas[1], primaryLoop.alphas[DemandBranches])) continue;
        for (int j = 1; j <= idf.size() && pump != 0; ++j) {
            IdfObject &branch = idf[j];
            if (!branch.is("BRANCH") || !same(branch.alphas[1], idf[i].alphas[2])) continue;
            for (int k = 1; k <= idf.size(); ++k) {
                if (!idf[k].is(branch.alphas[2]) || !same(idf[k].alphas[1], branch.alphas[3])) continue;
                idf[k].deleted = true;
                break;
            }
            branch.alphas.set(2, idf[pump].name);
            branch.alphas.set(3, idf[pump].alphas[1]);
            idf[pump].alphas.set(2, branch.alphas[4]); // inlet and outlet node
            idf[pump].alphas.set(3, branch.alphas[5]);
            branch.alphas.set(6, "Active");
            writeLine("! pump onto branch=" + typeAndName(branch));
            pump = 0;
        }
    }
}

// Setpoint managers for the secondary loop are deleted, or (for a controlled connection) get a node in the primary loop.
void PlantLoopConnectionTransition::updateSetpointManagers(IdfObject const &connection, Loops &loops, Names const &names)
{
    const bool controlled = connection.is(names.controlledConnection);
    if (controlled && loops.primaryLoop == 0) return;

    // The loop refers to a list of nodes, or to a node that may be in a list
    bool isList = false;
    for (int i = 1; i <= idf.size(); ++i) isList = isList || (idf[i].is(names.nodeList) && same(idf[i].alphas[1], loops.setpointNodeList));
    for (int i = 1; i <= idf.size() && !isList; ++i) {
        if (!idf[i].is(names.nodeList)) continue;
        for (int k = 2; k <= idf[i].alphas.size(); ++k) {
            if (same(idf[i].alphas[k], loops.setpointNode)) loops.setpointNodeList = idf[i].alphas[1];
        }
    }

    for (int i = 1; i <= idf.size(); ++i) {
        IdfObject &object = idf[i];
        for (Names::SetpointManager const &manager : names.setpointManagers) {
            if (!object.is(manager.type)) continue;
            Text const &node = object.alphas[manager.nodeField];
            if (!same(node, loops.setpointNodeList) && !same(node, loops.setpointNode)) break;
            if (controlled) {
                writeLine("! replacing setpoint node on primary loop with reference " + object.name + ":" + upper(object.alphas[1]));
                object.alphas.set(manager.nodeField, idf[loops.primaryLoop].alphas[DemandInlet]);
            } else object.deleted = true;
            break;
        }
        if (controlled) checkAvailabilityManager(object, connection, loops, names);
    }
}

void PlantLoopConnectionTransition::checkAvailabilityManager(IdfObject const &manager, IdfObject const &connection, Loops const &loops,
                                                             Names const &names)
{
    const bool twoNodes = manager.is(names.differentialThermostat);
    bool oneNode = false;
    for (const char *type : names.temperatureTurnOnOff) oneNode = oneNode || manager.is(type);
    if (!oneNode && !twoNodes) return;
    if (!loops.disappears(manager.alphas[2]) && !(twoNodes && loops.disappears(manager.alphas[3]))) return;

    writeLine("! found node to be deleted on System Availability Manager, " + manager.name + ":" + upper(manager.alphas[1]));
    writeLine(std::string(names.messageObject) + "," + title() + ", Severe,");
    writeLine(manager.name + ",");
    writeLine(upper(manager.alphas[1]) + ",");
    writeLine("contains a reference to a primary/secondary plant loop node that will be removed,");
    writeLine("due to transition of Connection Component:Plant Loop:Controlled,");
    writeLine(upper(connection.alphas[1]) + ".,");
    writeLine("This will not transition automatically.  Please contact EnergyPlus Support.;");
}
