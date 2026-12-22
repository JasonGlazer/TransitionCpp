// EnergyPlus 8.5.0 to 8.6.0
#include "../core/Transition.h"

namespace {

class V8_5_0_to_V8_6_0 final : public Transition
{
    using This = V8_5_0_to_V8_6_0;

public:
    V8_5_0_to_V8_6_0() : Transition("8.5.0", "8.6.0")
    {
        on("AirTerminal:SingleDuct:InletSideMixer", &This::airTerminalSingleDuctInletSideMixer);
        on("AirTerminal:SingleDuct:SupplySideMixer", &This::airTerminalSingleDuctSupplySideMixer);
        on("AirTerminal:SingleDuct:VAV:Reheat", &This::airTerminalSingleDuctVavReheat);
        on("Branch", &This::branch);
        on("ChillerHeater:Absorption:DirectFired", &This::chillerHeaterAbsorptionDirectFired);
        on("Coil:Heating:Gas", &This::coilHeatingGas);
        on("Daylighting:Controls", &This::daylightingControls);
        on("Daylighting:DELight:Controls", &This::daylightingDELightControls);
        on("Daylighting:DELight:ReferencePoint", &This::daylightingDELightReferencePoint);
        on("EnergyManagementSystem:Actuator", &This::energyManagementSystemActuator);
        on("Exterior:FuelEquipment", &This::exteriorFuelEquipment);
        on("HVACTemplate:System:Unitary", &This::hvacTemplateSystemUnitary);
        on("HVACTemplate:System:UnitarySystem", &This::hvacTemplateSystemUnitarySystem);
        on("MaterialProperty:MoisturePenetrationDepth:Settings", &This::materialPropertyMoisturePenetrationDepthSettings);
        on("OtherEquipment", &This::otherEquipment);
        on("Output:Variable", &This::daylightingOutputVariable);
        on("SetpointManager:SingleZone:Humidity:Maximum", &This::setpointManagerSingleZoneHumidityMaximum);
        on("SetpointManager:SingleZone:Humidity:Minimum", &This::setpointManagerSingleZoneHumidityMinimum);
        on("ZoneHVAC:AirDistributionUnit", &This::zoneHVACAirDistributionUnit);

        drop("ProgramControl");
    }

private:
    struct DElightRefPtType
    {
        Text refPtName;
        Text controlName;
        Text x;
        Text y;
        Text z;
        Text fracZone;
        Text illumSetPt;
        Text zoneName;
    };
    List<DElightRefPtType> dElightRefPt;
    int numDElightRefPt = 0;

    void preprocess() override
    {
        // PREPROCESSING FOR DAYLIGHTING:DELIGHT:REFERENCEPOINT
        // count number of Daylighting:DELight:ReferencePoint objects
        numDElightRefPt = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (same(idf[i].name, "DAYLIGHTING:DELIGHT:REFERENCEPOINT")) ++numDElightRefPt;
        }
        dElightRefPt = List<DElightRefPtType>(numDElightRefPt);
        // read the Daylighting:DELight:ReferencePoint into the array
        int iRefPt = 0;
        for (int i = 1; i <= idf.size(); ++i) {
            if (same(idf[i].name, "DAYLIGHTING:DELIGHT:REFERENCEPOINT")) {
                ++iRefPt;
                dElightRefPt[iRefPt].refPtName = idf[i].alphas[1];
                dElightRefPt[iRefPt].controlName = idf[i].alphas[2];
                dElightRefPt[iRefPt].x = idf[i].numbers[1];
                dElightRefPt[iRefPt].y = idf[i].numbers[2];
                dElightRefPt[iRefPt].z = idf[i].numbers[3];
                dElightRefPt[iRefPt].fracZone = idf[i].numbers[4];
                dElightRefPt[iRefPt].illumSetPt = idf[i].numbers[5];
            }
        }
        // now read through the Daylighting:DELight:Controls and associate the zone with each reference point
        for (int i = 1; i <= idf.size(); ++i) {
            if (same(idf[i].name, "DAYLIGHTING:DELIGHT:CONTROLS")) {
                for (iRefPt = 1; iRefPt <= numDElightRefPt; ++iRefPt) {
                    if (same(idf[i].alphas[1], dElightRefPt[iRefPt].controlName)) dElightRefPt[iRefPt].zoneName = idf[i].alphas[2];
                }
            }
        }
    }

    // AirTerminal:SingleDuct:InletSideMixer
    void airTerminalSingleDuctInletSideMixer()
    {
        // object rename
        become("AirTerminal:SingleDuct:Mixer");
        out(1, 6) = in(1, 6); // No change to fields F1 - F6
        ++nFields;            // Add new input field F7: -> "Mixer Connection Type"
        out[7] = "InletSide"; // Set field value to "InletSide"
    }

    // AirTerminal:SingleDuct:SupplySideMixer
    void airTerminalSingleDuctSupplySideMixer()
    {
        // object rename
        become("AirTerminal:SingleDuct:Mixer");
        out(1, 6) = in(1, 6);  // No change to fields F1 - F6
        ++nFields;             // Add new input field F7: -> "Mixer Connection Type"
        out[7] = "SupplySide"; // Set field value to "SupplySide"
    }

    // AirTerminal:SingleDuct:VAV:Reheat
    void airTerminalSingleDuctVavReheat()
    {
        copyFields();
        if (same(in[16], "REVERSE")) {
            if (!same(in[17], "") || !same(in[18], "")) out[16] = "ReverseWithLimits";
        }
    }

    // Branch
    void branch()
    {
        objectName = "Branch";
        out[1] = in[1]; // No change
        // eliminate Max Flow Rate Field
        out[2] = in[3];
        --nFields;
        // eliminate Control Type fields
        // Control Type fields are on: 8, 13, 18, 23, ...
        int curField = 4;
        int newField = 3;
        while (true) {
            out[newField] = in[curField];         // Type
            out[newField + 1] = in[curField + 1]; // Name
            out[newField + 2] = in[curField + 2]; // Inlet Node Name
            out[newField + 3] = in[curField + 3]; // Outlet Node Name
            // Remove Control Type
            curField += 5;
            newField += 4;
            if (newField > nFields) break;
            --nFields;
        }
    }

    // ChillerHeater:Absorption:DirectFired
    void chillerHeaterAbsorptionDirectFired()
    {
        objectName = "ChillerHeater:Absorption:DirectFired";
        out(1, 32) = in(1, 32); // No change
        // Remove Chiller Flow Mode
        out[33] = in[34];
        out[34] = in[35];
        --nFields;
    }

    // Coil:Heating:Gas
    void coilHeatingGas()
    {
        become("Coil:Heating:Fuel");
        out(1, 2) = in(1, 2);
        out[3] = "NaturalGas";
        out(4, 11) = in(3, 10);
        ++nFields;
    }

    // Daylighting:Controls
    void daylightingControls()
    {
        out[1] = in[1] + "_DaylCtrl";
        out[2] = in[1];
        out[3] = "SplitFlux";
        out[4] = in[20];
        if (in[13] == "1") {
            out[5] = "Continuous";
        } else if (in[13] == "2") {
            out[5] = "Stepped";
        } else if (in[13] == "3") {
            out[5] = "ContinuousOff";
        } else {
            out[5] = "Continuous";
        }
        out(6, 9) = in(16, 19);
        if (out[8] == "0") out[8] = "";
        out[10] = in[1] + "_DaylRefPt1";
        out(11, 12) = in(14, 15);
        out[13] = "";
        out[14] = in[1] + "_DaylRefPt1";
        out[15] = in[9];
        out[16] = in[11];
        if (in[2] == "2") {
            out[17] = in[1] + "_DaylRefPt2";
            out[18] = in[10];
            out[19] = in[12];
            nFields = 19;
        } else {
            nFields = 16;
        }
        write();
        // create new object Daylighting:ReferencePoint
        become("Daylighting:ReferencePoint");
        out[1] = in[1] + "_DaylRefPt1";
        out[2] = in[1];
        out(3, 5) = in(3, 5);
        nFields = 5;
        write();
        // create new object Daylighting:ReferencePoint
        if (in[2] == "2") {
            become("Daylighting:ReferencePoint");
            out[1] = in[1] + "_DaylRefPt2";
            out[2] = in[1];
            out(3, 5) = in(6, 8);
            nFields = 5;
            write();
        }
        written();
    }

    // Daylighting:DELight:Controls
    void daylightingDELightControls()
    {
        changed = false;
        become("Daylighting:Controls");
        out(1, 2) = in(1, 2);
        out[3] = "DElight";
        out[4] = "";
        if (in[5] == "1") {
            out[5] = "Continuous";
        } else if (in[5] == "2") {
            out[5] = "Stepped";
        } else if (in[5] == "3") {
            out[5] = "ContinuousOff";
        } else {
            out[5] = "Continuous";
        }
        out(6, 9) = in(4, 7);
        if (out[8] == "0") out[8] = "";
        out[10] = "";
        out[11] = "0";
        out[12] = "";
        out[13] = in[8];
        nFields = 13;
        for (int iRefPt = 1; iRefPt <= numDElightRefPt; ++iRefPt) {
            if (same(in[1], dElightRefPt[iRefPt].controlName)) {
                out[nFields + 1] = dElightRefPt[iRefPt].refPtName;
                out[nFields + 2] = dElightRefPt[iRefPt].fracZone;
                out[nFields + 3] = dElightRefPt[iRefPt].illumSetPt;
                nFields += 3;
            }
        }
    }

    // Daylighting:DELight:ReferencePoint
    void daylightingDELightReferencePoint()
    {
        changed = false;
        become("Daylighting:ReferencePoint");
        out[1] = in[1];
        for (int iRefPt = 1; iRefPt <= numDElightRefPt; ++iRefPt) {
            if (same(in[2], dElightRefPt[iRefPt].controlName)) out[2] = dElightRefPt[iRefPt].zoneName;
        }
        out(3, 5) = in(3, 5);
        nFields = 5;
    }

    // EnergyManagementSystem:Actuator
    void energyManagementSystemActuator()
    {
        copyUnchanged();
        if (same(in[4], "OUTDOOR AIR DRYBLUB TEMPERATURE")) {
            copyUnchanged();
            out[4] = "Outdoor Air Drybulb Temperature";
        } else if (same(in[4], "OUTDOOR AIR WETBLUB TEMPERATURE")) {
            copyUnchanged();
            out[4] = "Outdoor Air Wetbulb Temperature";
        }
    }

    // Exterior:FuelEquipment
    void exteriorFuelEquipment()
    {
        objectName = "Exterior:FuelEquipment";
        copyFields();
        if (same("Gas", in[2])) out[2] = "NaturalGas";
        if (same("LPG", in[2])) out[2] = "PropaneGas";
    }

    // HVACTemplate:System:Unitary
    void hvacTemplateSystemUnitary()
    {
        objectName = "HVACTemplate:System:Unitary";
        out(1, 39) = in(1, 39);                 // No change
        out(40, nFields - 1) = in(41, nFields); // Remove Dehumidification Control Zone Name
        --nFields;
    }

    // HVACTemplate:System:UnitarySystem
    void hvacTemplateSystemUnitarySystem()
    {
        objectName = "HVACTemplate:System:UnitarySystem";
        out(1, 56) = in(1, 56);                 // No change
        out(57, nFields - 1) = in(58, nFields); // Remove Dehumidification Control Zone Name
        --nFields;
    }

    // MaterialProperty:MoisturePenetrationDepth:Settings
    void materialPropertyMoisturePenetrationDepthSettings()
    {
        // Write out the new field values
        out[1] = in[1];                                        // Name
        out[2] = "Could not find Material Match for " + in[1]; // Initialize to something dumb in case we don't find a matching material
        out[3] = in[3];                                        // coefficient a
        out[4] = in[4];                                        // coefficient b
        out[5] = in[5];                                        // coefficient c
        out[6] = in[6];                                        // coefficient d
        out[7] = in[2];                                        // original d_empd value
        out[8] = "0";                                          // New field with default of 0
        out[9] = "0";                                          // New field with default of 0
        out[10] = "0";                                         // New field with default of 0
        // Tell the "output" processor that we have 10 fields now
        nFields = 10;
        // Get density of the material using in[1] as the name, converted to a REAL
        bool foundMaterial = false;
        float materialDensity = 0;
        int matlSearchNum = 0;
        for (matlSearchNum = 1; matlSearchNum <= idf.size(); ++matlSearchNum) {
            if (!same(idf[matlSearchNum].name, "MATERIAL")) continue;
            if (same(idf[matlSearchNum].alphas[1], in[1])) {
                foundMaterial = true;
                // We have our match for the stratified tank child
                writeLine("! Found a material component match; name =" + idf[matlSearchNum].alphas[1]);
                // Now simply get the material density
                materialDensity = number(idf[matlSearchNum].numbers[3]);
            }
        }
        if (!foundMaterial) {
            writeLine("! Didnt find a material component match for name =" + idf[matlSearchNum].alphas[1]);
            fatal("Material match issue");
        }
        // Get other values into REALs
        float empdCoeffA = number(in[3]);
        float empdCoeffB = number(in[4]);
        float empdCoeffC = number(in[5]);
        float empdCoeffD = number(in[6]);
        float empdCoeffDEMPD = number(in[2]);
        // Get new mu_empd value from a function that deals with REALs
        float muEMPD = calculateMuEMPD(empdCoeffA, empdCoeffB, empdCoeffC, empdCoeffD, empdCoeffDEMPD, materialDensity);
        // Read the real value back and assign to out[2]
        out[2] = toWideText(muEMPD);
        // It is debatable whether I should actually improve this to make it more like the report variables
        // I think it is much less likely that these will change between versions
        // So for now I'll just change them on a version by version basis.
    }

    // OtherEquipment
    void otherEquipment()
    {
        out[1] = in[1];
        out[2] = "None";
        out(3, 11) = in(2, 10);
        ++nFields;
    }

    // Output:Variable
    void daylightingOutputVariable()
    {
        outputVariableKey();
        if (!updateOutputName(2, Output::Variable)) skip();
    }

    // SetpointManager:SingleZone:Humidity:Maximum
    void setpointManagerSingleZoneHumidityMaximum()
    {
        objectName = "SetpointManager:SingleZone:Humidity:Maximum";
        out[1] = in[1]; // No change
        // Remove Control Variable and Schedule Name
        out[2] = in[4];
        out[3] = in[5];
        nFields -= 2;
    }

    // SetpointManager:SingleZone:Humidity:Minimum
    void setpointManagerSingleZoneHumidityMinimum()
    {
        objectName = "SetpointManager:SingleZone:Humidity:Minimum";
        out[1] = in[1]; // No change
        // Remove Control Variable and Schedule Name
        out[2] = in[4];
        out[3] = in[5];
        nFields -= 2;
    }

    // ZoneHVAC:AirDistributionUnit
    void zoneHVACAirDistributionUnit()
    {
        copyUnchanged();
        if (same("AirTerminal:SingleDuct:InletSideMixer", in[3]) || same("AirTerminal:SingleDuct:SupplySideMixer", in[3])) {
            out[3] = "AirTerminal:SingleDuct:Mixer";
        }
    }

    void beforeObject() override
    {
        for (int i = 1; i <= nFields; ++i) {
            if (same(in[i], "COIL:HEATING:GAS")) in[i] = "Coil:Heating:Fuel";
        }
    }

    // Variables for one Daylighting:Controls object now have the name of that object as key.
    void outputVariableKey()
    {
        copyUnchanged();
        if (out[1].empty()) {
            out[1] = "*";
            changed = true;
        }
        if (in[1] == "*") return;
        if (sameStart(in[2], "Daylighting Reference Point")) {
            bool isDElight = false;
            for (DElightRefPtType const &point : dElightRefPt) isDElight = isDElight || same(in[1], point.refPtName);
            if (!isDElight) out[1] = in[1] + "_DaylCtrl";
        } else if (same(in[2], "Daylighting Lighting Power Multiplier")) {
            out[1] = in[1] + "_DaylCtrl";
            for (DElightRefPtType const &point : dElightRefPt) {
                if (same(in[1], point.zoneName)) out[1] = point.controlName;
            }
        }
    }

    // Vapor diffusion resistance factor for the effective moisture penetration depth model.
    static float calculateMuEMPD(float a, float b, float c, float d, float depth, float density)
    {
        const float temperature = 24, humidity = 0.45f, pressure = 101325, period = 24 * 60 * 60;
        float slope = a * b * std::pow(humidity, b - 1) + c * d * std::pow(humidity, d - 1);
        float tk = temperature + 273.15f;
        float saturation = std::exp(-5800.2206f / tk + 1.3914993f + -0.048640239f * tk + 0.000041764768f * (tk * tk) +
                                    -0.000000014452093f * (tk * tk * tk) + 6.5459673f * std::log(tk)) /
                           1000 * 1000;
        float material = depth * depth * 3.1415926535f * slope * density / (period * saturation);
        float air = 2.0e-7f * std::pow(temperature + 273.15f, 0.81f) / pressure;
        return air / material;
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_5_0_to_V8_6_0() { return std::make_unique<V8_5_0_to_V8_6_0>(); }
