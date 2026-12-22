// EnergyPlus 9.4.0 to 9.5.0
#include "../core/Transition.h"

namespace {

class V9_4_0_to_V9_5_0 final : public Transition
{
    using This = V9_4_0_to_V9_5_0;

public:
    V9_4_0_to_V9_5_0() : Transition("9.4.0", "9.5.0")
    {
        on("Coil:Cooling:WaterToAirHeatPump:EquationFit", &This::coilCoolingWaterToAirHeatPumpEquationFit);
        on("Coil:Heating:WaterToAirHeatPump:EquationFit", &This::coilHeatingWaterToAirHeatPumpEquationFit);
        on("Construction:AirBoundary", &This::constructionAirBoundary);
        on("Construction:InternalSource", &This::constructionInternalSource);
        on("HeatPump:WaterToWater:EquationFit:Cooling", &This::heatPumpWaterToWaterEquationFitCooling);
        on("HeatPump:WaterToWater:EquationFit:Heating", &This::heatPumpWaterToWaterEquationFitHeating);
        on("ZoneAirMassFlowConservation", &This::zoneAirMassFlowConservation);
        on("ZoneHVAC:Baseboard:RadiantConvective:Steam", &This::zoneHVACBaseboardRadiantConvectiveSteam);
        on("ZoneHVAC:Baseboard:RadiantConvective:Water", &This::zoneHVACBaseboardRadiantConvectiveWater);
        on("ZoneHVAC:LowTemperatureRadiant:ConstantFlow", &This::zoneHVACLowTemperatureRadiantConstantFlow);
        on("ZoneHVAC:LowTemperatureRadiant:VariableFlow", &This::zoneHVACLowTemperatureRadiantVariableFlow);
    }

private:
    int curVarIterator = 0;
    int &wahpEqFtCoolIndex = counter("wahpEqFtCoolIndex");
    int &wahpEqFtHeatIndex = counter("wahpEqFtHeatIndex");
    int &wwhpEqFtCoolIndex = counter("wwhpEqFtCoolIndex");
    int &wwhpEqFtHeatIndex = counter("wwhpEqFtHeatIndex");

    // Coil:Cooling:WaterToAirHeatPump:EquationFit
    void coilCoolingWaterToAirHeatPumpEquationFit()
    {
        out(1, 10) = in(1, 10);
        out(14, nFields - 13) = in(27, nFields);
        ++wahpEqFtCoolIndex;
        out[11] = "WAHPCoolCapCurveTot" + integer(wahpEqFtCoolIndex, 2);
        out[12] = "WAHPCoolCapCurveSens" + integer(wahpEqFtCoolIndex, 2);
        out[13] = "WAHPCoolPowCurve" + integer(wahpEqFtCoolIndex, 2);
        nFields -= 13;
        // Write the now truncated equationfit coil object
        write();
        // Build new quadlinear curve for total capacity
        become("Curve:QuadLinear");
        out[1] = "WAHPCoolCapCurveTot" + integer(wahpEqFtCoolIndex, 2);
        // Now copy things over from the coil object
        out(2, 6) = in(11, 15);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 14, out, newObject);
        // Build new quintlinear curve for sensible capacity
        become("Curve:QuintLinear");
        out[1] = "WAHPCoolCapCurveSens" + integer(wahpEqFtCoolIndex, 2);
        // Now copy things over from the coil object
        out(2, 7) = in(16, 21);
        for (int i = 8; i <= 17; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 17, out, newObject);
        // Build new quadlinear curve for power consumption
        become("Curve:QuadLinear");
        out[1] = "WAHPCoolPowCurve" + integer(wahpEqFtCoolIndex, 2);
        // Now copy things over from the coil object
        out(2, 6) = in(22, 26);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 14, out, newObject);
        written();
    }

    // Coil:Heating:WaterToAirHeatPump:EquationFit
    void coilHeatingWaterToAirHeatPumpEquationFit()
    {
        out(1, 9) = in(1, 9);
        ++wahpEqFtHeatIndex;
        out[10] = "WAHPHeatCapCurve" + integer(wahpEqFtHeatIndex, 2);
        out[11] = "WAHPHeatPowCurve" + integer(wahpEqFtHeatIndex, 2);
        nFields -= 8;
        // Write the now truncated equationfit coil object
        write();
        // Build new quadlinear curve for capacity
        become("Curve:QuadLinear");
        out[1] = "WAHPHeatCapCurve" + integer(wahpEqFtHeatIndex, 2);
        // Now copy things over from the coil object
        out(2, 6) = in(10, 14);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 14, out, newObject);
        // Build new quadlinear curve for power consumption
        become("Curve:QuadLinear");
        out[1] = "WAHPHeatPowCurve" + integer(wahpEqFtHeatIndex, 2);
        // Now copy things over from the coil object
        out(2, 6) = in(15, 19);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 14, out, newObject);
        written();
    }

    // Construction:AirBoundary
    void constructionAirBoundary()
    {
        out[1] = in[1];
        out(2, nFields - 2) = in(4, nFields);
        nFields -= 2;
        if (in[2] == "InteriorWindow") {
            warning("Construction:AirBoundary=" + in[1] + " Solar and Daylighting Method option InteriorWindow is no longer valid.");
            detail("The air boundary will be modeled using the GroupedZones method.");
            message("Warning", "Construction:AirBoundary=" + in[1] +
                                   " Solar and Daylighting Method option InteriorWindow is no longer valid. The air boundary will be modeled using "
                                   "the GroupedZones method.");
        }
        if (in[3] == "IRTSurface") {
            warning("Construction:AirBoundary=" + in[1] + " Radiant Exchange Method option IRTSurface is no longer valid.");
            detail("The air boundary will be modeled using the GroupedZones method.");
            message(
                "Warning",
                "Construction:AirBoundary=" + in[1] +
                    " Radiant Exchange Method option IRTSurface is no longer valid. The air boundary will be modeled using the GroupedZones method.");
        }
    }

    // Construction:InternalSource
    void constructionInternalSource()
    {
        changed = false;
        written();
        newObject = definition("ConstructionProperty:InternalHeatSource");
        out[1] = in[1] + " Heat Source";
        out[2] = in[1];
        out(3, 7) = in(2, 6);
        if (out[7].empty()) out[7] = "0.0";
        write("ConstructionProperty:InternalHeatSource", newObject.nFields, out, newObject);
        newObject = definition("Construction");
        // Construction object has five fewer fields than the incoming Construction:InternalSource object
        newObject.nFields = nFields - 5;
        out[1] = in[1];
        out(2, newObject.nFields) = in(7, nFields);
        write("Construction", newObject.nFields, out, newObject);
    }

    // HeatPump:WaterToWater:EquationFit:Cooling
    void heatPumpWaterToWaterEquationFitCooling()
    {
        out(1, 9) = in(1, 9);
        out(12, nFields - 8) = in(20, nFields);
        ++wwhpEqFtCoolIndex;
        out[10] = "WWHPCoolCapCurve" + integer(wwhpEqFtCoolIndex, 2);
        out[11] = "WWHPCoolPowCurve" + integer(wwhpEqFtCoolIndex, 2);
        nFields -= 8;
        // Write the now truncated equationfit heat pump object
        write();
        // Build new quadlinear curve for capacity
        become("Curve:QuadLinear");
        out[1] = "WWHPCoolCapCurve" + integer(wwhpEqFtCoolIndex, 2);
        // Now copy things over from the heatpump object
        out(2, 6) = in(10, 14);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 14, out, newObject);
        // Build new quadlinear curve for power consumption
        become("Curve:QuadLinear");
        out[1] = "WWHPCoolPowCurve" + integer(wwhpEqFtCoolIndex, 2);
        // Now copy things over from the heatpump object
        out(2, 6) = in(15, 19);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        // Write the new curve object
        write(objectName, 14, out, newObject);
        written();
    }

    // HeatPump:WaterToWater:EquationFit:Heating
    void heatPumpWaterToWaterEquationFitHeating()
    {
        out(1, 9) = in(1, 9);
        out(12, nFields - 8) = in(20, nFields);
        ++wwhpEqFtHeatIndex;
        out[10] = "WWHPHeatCapCurve" + integer(wwhpEqFtHeatIndex, 2);
        out[11] = "WWHPHeatPowCurve" + integer(wwhpEqFtHeatIndex, 2);
        nFields -= 8;
        // Write the now truncated equationfit heat pump object
        write();
        // Build new quadlinear curve for capacity
        become("Curve:QuadLinear");
        out[1] = "WWHPHeatCapCurve" + integer(wwhpEqFtHeatIndex, 2);
        // Now copy things over from the heatpump object
        out(2, 6) = in(10, 14);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        nFields = 14;
        // Write the new curve object
        write();
        // Build new quadlinear curve for power consumption
        become("Curve:QuadLinear");
        out[1] = "WWHPHeatPowCurve" + integer(wwhpEqFtHeatIndex, 2);
        // Now copy things over from the heatpump object
        out(2, 6) = in(15, 19);
        for (int i = 7; i <= 14; i += 2) {
            out[i] = "-100";
            out[i + 1] = "100";
        }
        nFields = 14;
        // Write the new curve object
        write();
        written();
    }

    // ZoneAirMassFlowConservation
    void zoneAirMassFlowConservation()
    {
        copyFields();
        if (out[1] == "YES" || out[1] == "Yes" || out[1] == "yes") out[1] = "AdjustMixingOnly";
        if (out[1] == "NO" || out[1] == "No" || out[1] == "no") out[1] = "None";
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Steam
    void zoneHVACBaseboardRadiantConvectiveSteam()
    {
        out[1] = in[1];
        out[2] = in[1] + " Design Object";
        out(3, 5) = in(2, 4);
        out[6] = in[6];
        out(7, 8) = in(9, 10);
        if (nFields > 13) {
            out(9, nFields - 5) = in(14, nFields);
            nFields -= 5;
        } else {
            nFields = 8;
        }
        extra[1] = out[2];
        extra[2] = in[5];
        extra(3, 4) = in(7, 8);
        extra(5, 7) = in(11, 13);
        write("ZoneHVAC:Baseboard:RadiantConvective:Steam:Design", 7, extra);
    }

    // ZoneHVAC:Baseboard:RadiantConvective:Water
    void zoneHVACBaseboardRadiantConvectiveWater()
    {
        out[1] = in[1];
        out[2] = in[1] + " Design Object";
        out(3, 7) = in(2, 6);
        out[8] = in[8];
        out[9] = in[11];
        if (nFields > 14) {
            out(10, nFields - 5) = in(15, nFields);
            nFields -= 5;
        } else {
            nFields = 9;
        }
        extra[1] = out[2];
        extra[2] = in[7];
        extra(3, 4) = in(9, 10);
        extra(5, 7) = in(12, 14);
        write("ZoneHVAC:Baseboard:RadiantConvective:Water:Design", 7, extra);
    }

    // ZoneHVAC:LowTemperatureRadiant:ConstantFlow
    void zoneHVACLowTemperatureRadiantConstantFlow()
    {
        out[1] = in[1];
        out[2] = in[1] + " Design Object";
        out(3, 5) = in(2, 4);
        out[6] = in[8];
        out(7, 10) = in(12, 15);
        out(11, 22) = in(18, 29);
        out(23, 24) = in(32, 33);
        nFields = 24;
        extra[1] = out[2];
        extra(2, 4) = in(5, 7);
        extra(5, 7) = in(9, 11);
        extra(8, 9) = in(16, 17);
        extra(10, 11) = in(30, 31);
        if (!in[34].empty()) {
            curVarIterator = 12;
            extra[curVarIterator] = in[34];
        }
        if (in[34].empty()) curVarIterator = 11;
        write("ZoneHVAC:LowTemperatureRadiant:ConstantFlow:Design", curVarIterator, extra);
    }

    // ZoneHVAC:LowTemperatureRadiant:VariableFlow
    void zoneHVACLowTemperatureRadiantVariableFlow()
    {
        out[1] = in[1];
        out[2] = in[1] + " Design Object";
        out(3, 5) = in(2, 4);
        out[6] = in[8];
        out[7] = in[13];
        out(8, 10) = in(16, 18);
        out[11] = in[22];
        out(12, 14) = in(25, 27);
        out(15, 16) = in(32, 33);
        nFields = 16;
        extra[1] = out[2];
        extra(2, 4) = in(5, 7);
        extra(5, 8) = in(9, 12);
        extra(9, 10) = in(14, 15);
        extra(11, 13) = in(19, 21);
        extra(14, 15) = in(23, 24);
        extra(16, 19) = in(28, 31);
        if (!in[34].empty()) {
            curVarIterator = 20;
            extra[curVarIterator] = in[34];
        }
        if (in[34].empty()) curVarIterator = 19;
        write("ZoneHVAC:LowTemperatureRadiant:VariableFlow:Design", curVarIterator, extra);
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_4_0_to_V9_5_0() { return std::make_unique<V9_4_0_to_V9_5_0>(); }
