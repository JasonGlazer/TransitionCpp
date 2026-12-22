// EnergyPlus 9.5.0 to 9.6.0
#include "../core/Transition.h"

namespace {

class V9_5_0_to_V9_6_0 final : public Transition
{
    using This = V9_5_0_to_V9_6_0;

public:
    V9_5_0_to_V9_6_0() : Transition("9.5.0", "9.6.0")
    {
        on("AirflowNetwork:MultiZone:ReferenceCrackConditions", &This::airflowNetworkMultiZoneReferenceCrackConditions);
        on("AirLoopHVAC:OutdoorAirSystem", &This::airLoopHVACOutdoorAirSystem);
        on("BuildingSurface:Detailed", &This::buildingSurfaceDetailed);
        on("Ceiling:Adiabatic", &This::ceilingAdiabatic);
        on("Ceiling:Interzone", &This::ceilingInterzone);
        on("Controller:MechanicalVentilation", &This::controllerMechanicalVentilation);
        on("Floor:Adiabatic", &This::floorAdiabatic);
        on("Floor:Detailed", &This::floorDetailed);
        on("Floor:GroundContact", &This::floorGroundContact);
        on("Floor:Interzone", &This::floorInterzone);
        on("GroundHeatExchanger:System", &This::groundHeatExchangerSystem);
        on("InternalMass", &This::internalMass);
        on("PerformancePrecisionTradeoffs", &This::performancePrecisionTradeoffs);
        on("Roof", &This::roof);
        on("RoofCeiling:Detailed", &This::roofCeilingDetailed);
        on("Sizing:System", &This::sizingSystem);
        on("Wall:Adiabatic", &This::wallAdiabatic);
        on("Wall:Detailed", &This::wallDetailed);
        on("Wall:Exterior", &This::wallExterior);
        on("Wall:Interzone", &This::wallInterzone);
        on("Wall:Underground", &This::wallUnderground);
    }

private:
    // AirflowNetwork:MultiZone:ReferenceCrackConditions
    void airflowNetworkMultiZoneReferenceCrackConditions()
    {
        copyFields();
        if (in[2].empty()) out[2] = "20.0";
    }

    // AirLoopHVAC:OutdoorAirSystem
    void airLoopHVACOutdoorAirSystem()
    {
        out(1, 3) = in(1, 3);
        if (nFields == 4) nFields = 3;
    }

    // BuildingSurface:Detailed
    void buildingSurfaceDetailed()
    {
        out(1, 4) = in(1, 4);
        out[5] = "";
        out(6, nFields + 1) = in(5, nFields);
        ++nFields;
    }

    // Ceiling:Adiabatic
    void ceilingAdiabatic()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Ceiling:Interzone
    void ceilingInterzone()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Controller:MechanicalVentilation
    void controllerMechanicalVentilation()
    {
        copyFields();
        if (same(out[4], "VENTILATIONRATEPROCEDURE")) out[4] = "Standard62.1VentilationRateProcedure";
    }

    // Floor:Adiabatic
    void floorAdiabatic()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Floor:Detailed
    void floorDetailed()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Floor:GroundContact
    void floorGroundContact()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Floor:Interzone
    void floorInterzone()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // GroundHeatExchanger:System
    void groundHeatExchangerSystem()
    {
        out(1, 9) = in(1, 9);
        if (nFields > 9) {
            out(11, nFields + 1) = in(10, nFields);
            if (in[9].empty()) out[10] = "UHFCALC";
            ++nFields;
        }
    }

    // InternalMass
    void internalMass()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // PerformancePrecisionTradeoffs
    void performancePrecisionTradeoffs()
    {
        copyFields();
        if (same(in[3], "MODE06")) {
            out[3] = "Mode07";
        } else if (same(in[3], "MODE07")) {
            out[3] = "Mode08";
        }
    }

    // Roof
    void roof()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // RoofCeiling:Detailed
    void roofCeilingDetailed()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Sizing:System
    void sizingSystem()
    {
        copyFields();
        if (same(out[27], "VENTILATIONRATEPROCEDURE")) out[27] = "Standard62.1VentilationRateProcedure";
    }

    // Wall:Adiabatic
    void wallAdiabatic()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Wall:Detailed
    void wallDetailed()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Wall:Exterior
    void wallExterior()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Wall:Interzone
    void wallInterzone()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }

    // Wall:Underground
    void wallUnderground()
    {
        out(1, 3) = in(1, 3);
        out[4] = "";
        out(5, nFields + 1) = in(4, nFields);
        ++nFields;
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_5_0_to_V9_6_0() { return std::make_unique<V9_5_0_to_V9_6_0>(); }
