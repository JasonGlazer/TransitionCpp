// Versions 2.2, 3.0 and 3.1 no longer allow an object that connects two plant loops.  The transitions to
// these versions all replace it by a common pipe in the primary plant loop.
#pragma once
#include "../core/Transition.h"

class PlantLoopConnectionTransition : public Transition
{
protected:
    using Transition::Transition;

    // The names of the objects involved, which changed in version 3.0.
    struct Names
    {
        const char *connection, *controlledConnection;
        const char *plantLoop, *operationSchemes, *equipmentList, *branchList, *connectorList, *nodeList;
        const char *commonPipe, *twoWayCommonPipe; // values of a field of the plant loop
        struct SetpointManager
        {
            const char *type;
            int nodeField;
        }; // which text field has the node
        std::vector<SetpointManager> setpointManagers;
        const char *differentialThermostat;
        std::vector<const char *> temperatureTurnOnOff; // system availability managers
        const char *messageObject;
    };
    static Names const namesBefore30; // use with messageObject changed when the new version is 3.0
    static Names const namesFrom30;

    void replacePlantLoopConnections(Names const &names);

private:
    struct Loops; // what is known about the two loops
    void removeBranchList(IdfObject &list, const char *loop, const char *side, int &pump);
    void removeConnectorList(IdfObject &list, const char *loop, const char *side);
    void removeOperationScheme(IdfObject &scheme, Names const &names);
    void movePump(IdfObject const &primaryLoop, Names const &names, int &pump);
    void updateSetpointManagers(IdfObject const &connection, Loops &loops, Names const &names);
    void checkAvailabilityManager(IdfObject const &manager, IdfObject const &connection, Loops const &loops, Names const &names);
};
