// EnergyPlus 8.3.0 to 8.4.0
#include "../core/Transition.h"

namespace {

class V8_3_0_to_V8_4_0 final : public Transition
{
    using This = V8_3_0_to_V8_4_0;

public:
    V8_3_0_to_V8_4_0() : Transition("8.3.0", "8.4.0")
    {
        on("Branch", &This::branch);
        on("Coil:WaterHeating:AirToWaterHeatPump", &This::coilWaterHeatingAirToWaterHeatPump);
        on("Controller:MechanicalVentilation", &This::controllerMechanicalVentilation);
        on("EvaporativeCooler:Direct:ResearchSpecial", &This::evaporativeCoolerDirectResearchSpecial);
        on("GroundHeatExchanger:HorizontalTrench", &This::groundHeatExchangerHorizontalTrench);
        on("GroundHeatExchanger:Slinky", &This::groundHeatExchangerSlinky);
        on("HVACTemplate:Plant:ChilledWaterLoop", &This::hvacTemplatePlantChilledWaterLoop);
        on("HVACTemplate:Plant:HotWaterLoop", &This::hvacTemplatePlantHotWaterLoop);
        on("HVACTemplate:Plant:MixedWaterLoop", &This::hvacTemplatePlantMixedWaterLoop);
        on("Pipe:Underground", &This::pipeUnderground);
        on("PipingSystem:Underground:Domain", &This::pipingSystemUndergroundDomain);
        on("PlantEquipmentList", &This::plantEquipmentList);
        on("Site:GroundDomain:Basement", &This::siteGroundDomainBasement);
        on("Site:GroundDomain:Slab", &This::siteGroundDomainSlab);
        on("WaterHeater:HeatPump", &This::waterHeaterHeatPump);
        on("WaterHeater:Stratified", &This::waterHeaterStratified);
        on("ZoneAirMassFlowConservation", &This::zoneAirMassFlowConservation);
        on("ZoneHVAC:EquipmentList", &This::zoneHVACEquipmentList);
    }

private:
    int &kaIndex = counter("kaIndex");

    // Branch
    void branch()
    {
        copyUnchanged();
        // replace HPWH object type name
        // object types are on fields: 4, 9, 14, 19, ...
        int i = 0;
        while (true) {
            ++i;
            int curField = 5 * (i - 1) + 4;
            if (curField > nFields) break;
            if (same(in[curField], "WaterHeater:HeatPump")) out[curField] = "WaterHeater:HeatPump:PumpedCondenser";
        }
    }

    // Coil:WaterHeating:AirToWaterHeatPump
    void coilWaterHeatingAirToWaterHeatPump()
    {
        // object rename only
        become("Coil:WaterHeating:AirToWaterHeatPump:Pumped");
        copyUnchanged();
    }

    // Controller:MechanicalVentilation
    void controllerMechanicalVentilation()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // just override a single value
        if (same(in[4], "ProportionalControl")) out[4] = "ProportionalControlBasedonOccupancySchedule";
    }

    // EvaporativeCooler:Direct:ResearchSpecial
    void evaporativeCoolerDirectResearchSpecial()
    {
        // we'll be adding a new flow rate field F5 to autosize
        out(1, 4) = in(1, 4);
        out[5] = "Autosize";
        out(6, 17) = in(5, 16);
        ++nFields;
    }

    // GroundHeatExchanger:HorizontalTrench
    void groundHeatExchangerHorizontalTrench()
    {
        out(1, 10) = in(1, 10);   // No change at all
        out(11, 13) = in(11, 13); // No change -- store for later -- yes redundant here I know
        out(14, 18) = in(14, 18); // No change at all
        out[19] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        ++kaIndex;
        out[20] = "KATemp" + integer(kaIndex, 2);
        out[21] = in[22];
        --nFields;
        // Write the now truncated site:grounddomain object
        write();
        // Now build the new KA object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = "KATemp" + integer(kaIndex, 2);
        // Now copy things over from the slab object
        out(2, 4) = in(11, 13);
        out(5, 7) = in(19, 21);
        write(objectName, 7, out, newObject);
        written();
    }

    // GroundHeatExchanger:Slinky
    void groundHeatExchangerSlinky()
    {
        out(1, 4) = in(1, 4);   // No change at all
        out(5, 7) = in(5, 7);   // No change -- store for later -- yes redundant here I know
        out(8, 19) = in(8, 19); // No change at all
        out[20] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        ++kaIndex;
        out[21] = "KATemp" + integer(kaIndex, 2);
        out[22] = in[23];
        --nFields;
        // Write the now truncated site:grounddomain object
        write();
        // Now build the new KA object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = "KATemp" + integer(kaIndex, 2);
        // Now copy things over from the slab object
        out(2, 4) = in(5, 7);
        out(5, 7) = in(20, 22);
        write(objectName, 7, out, newObject);
        written();
        // This was actually missed in the 8.1 to 8.2 transition, so it is included here as a redundancy
    }

    // HVACTemplate:Plant:ChilledWaterLoop
    void hvacTemplatePlantChilledWaterLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 32, the chw loop load distribution type and make a decision:
        if (same(in[32], "SEQUENTIAL")) {
            out[32] = "SequentialLoad";
        } else if (same(in[32], "UNIFORM")) {
            out[32] = "UniformLoad";
        } else {
            out[32] = in[32]; // Redundant, but clear
        }
        // then check the value of 33, the cond loop load distribution type and make a decision:
        if (same(in[33], "SEQUENTIAL")) {
            out[33] = "SequentialLoad";
        } else if (same(in[33], "UNIFORM")) {
            out[33] = "UniformLoad";
        } else {
            out[33] = in[33]; // Redundant, but clear
        }
        // This was actually missed in the 8.1 to 8.2 transition, so it is included here as a redundancy
    }

    // HVACTemplate:Plant:HotWaterLoop
    void hvacTemplatePlantHotWaterLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 21, the load distribution type and make a decision:
        if (same(in[21], "SEQUENTIAL")) {
            out[21] = "SequentialLoad";
        } else if (same(in[21], "UNIFORM")) {
            out[21] = "UniformLoad";
        } else {
            out[21] = in[21]; // Redundant, but clear
        }
        // This was actually missed in the 8.1 to 8.2 transition, so it is included here as a redundancy
    }

    // HVACTemplate:Plant:MixedWaterLoop
    void hvacTemplatePlantMixedWaterLoop()
    {
        // assign the entire contents of IN to OUT to start
        copyFields();
        // then check the value of 17, the load distribution type and make a decision:
        if (same(in[17], "SEQUENTIAL")) {
            out[17] = "SequentialLoad";
        } else if (same(in[17], "UNIFORM")) {
            out[17] = "UniformLoad";
        } else {
            out[17] = in[17]; // Redundant, but clear
        }
    }

    // Pipe:Underground
    void pipeUnderground()
    {
        out(1, 7) = in(1, 7); // No change at all
        out[8] = in[8];       // No change -- store for later -- yes redundant here I know
        out[9] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        ++kaIndex;
        out[10] = "KATemp" + integer(kaIndex, 2);
        --nFields;
        // Write the now truncated site:grounddomain object
        write();
        // Now build the new KA object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = "KATemp" + integer(kaIndex, 2);
        // Now copy things over from the slab object
        for (int searchNum = 1; searchNum <= idf.size(); ++searchNum) {
            Text thisObjectType = idf[searchNum].name;
            Text thisObjectName;
            if (idf[searchNum].alphas.size() > 0) {
                thisObjectName = idf[searchNum].alphas[1];
            } else {
                thisObjectName = "<nothing>";
            }
            if (!same(thisObjectType, "MATERIAL")) continue;
            if (same(thisObjectName, in[8])) {
                // We have our match
                writeLine("! Found a material to match the soil material; name =" + idf[searchNum].alphas[1]);
                out[2] = idf[searchNum].numbers[2];
                out[3] = idf[searchNum].numbers[3];
                out[4] = idf[searchNum].numbers[4];
            }
        }
        out(5, 7) = in(9, 11);
        write(objectName, 7, out, newObject);
        written();
    }

    // PipingSystem:Underground:Domain
    void pipingSystemUndergroundDomain()
    {
        out(1, 13) = in(1, 13);   // No change at all
        out(14, 16) = in(14, 16); // No change -- store for later -- yes redundant here I know
        out(17, 18) = in(17, 18); // No change at all
        out[19] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        ++kaIndex;
        out[20] = "KATemp" + integer(kaIndex, 2);
        out(21, nFields - 1) = in(22, nFields);
        --nFields;
        // Write the now truncated site:grounddomain object
        write();
        // Now build the new KA object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = "KATemp" + integer(kaIndex, 2);
        // Now copy things over from the slab object
        out(2, 4) = in(14, 16);
        out(5, 7) = in(19, 21);
        write(objectName, 7, out, newObject);
        written();
    }

    // PlantEquipmentList
    void plantEquipmentList()
    {
        copyUnchanged();
        // replace HPWH object type name
        // object types are on fields: 2, 4, 6, 8, ...
        int i = 0;
        while (true) {
            ++i;
            int curField = 2 * (i - 1) + 2;
            if (curField > nFields) break;
            if (same(in[curField], "WaterHeater:HeatPump")) out[curField] = "WaterHeater:HeatPump:PumpedCondenser";
        }
    }

    // Site:GroundDomain:Basement
    void siteGroundDomainBasement()
    {
        out(1, 4) = in(1, 4); // No change at all
        out(5, 7) = in(5, 7); // No change -- store for later -- yes redundant here I know
        out(8, 9) = in(8, 9); // No change at all
        out[10] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        ++kaIndex;
        out[11] = "KATemp" + integer(kaIndex, 2);
        out(12, 24) = in(13, 25);
        --nFields;
        // Write the now truncated site:grounddomain object
        write();
        // Now build the new KA object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = "KATemp" + integer(kaIndex, 2);
        // Now copy things over from the slab object
        out(2, 4) = in(5, 7);
        out(5, 7) = in(10, 12);
        write(objectName, 7, out, newObject);
        written();
    }

    // Site:GroundDomain:Slab
    void siteGroundDomainSlab()
    {
        out(1, 4) = in(1, 4); // No change at all
        out(5, 7) = in(5, 7); // No change -- store for later -- yes redundant here I know
        out(8, 9) = in(8, 9); // No change at all
        out[10] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        ++kaIndex;
        out[11] = "KATemp" + integer(kaIndex, 2);
        out(12, 23) = in(13, 24);
        --nFields;
        // Write the now truncated site:grounddomain object
        write();
        // Now build the new KA object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = "KATemp" + integer(kaIndex, 2);
        // Now copy things over from the slab object
        out(2, 4) = in(5, 7);
        out(5, 7) = in(10, 12);
        write(objectName, 7, out, newObject);
        written();
    }

    // WaterHeater:HeatPump
    void waterHeaterHeatPump()
    {
        become("WaterHeater:HeatPump:PumpedCondenser");
        out(1, 20) = in(1, 20); // no change
        if (same(in[21], "COIL:WATERHEATING:AIRTOWATERHEATPUMP")) {
            out[21] = "COIL:WATERHEATING:AIRTOWATERHEATPUMP:PUMPED";
        } else {
            out[21] = in[21];
        }
        out(22, 23) = in(22, 23); // no change
        out[24] = "";             // Add new blank field F24
        out(25, 35) = in(24, 34); // move these up by 1 for added F24
        // DELETE in[35]
        out[36] = ""; // add new blank field F35
        // For out[36] "Control Sensor 1 Height In Stratified Tank", we need to mine it from the stratified tank child object
        // We will start by initializing it to a blank string in case we couldn't find it
        out[37] = ""; // Get appropriate height from waterheater:stratified object or leave blank in
        int heightFieldNum = 0;
        if (same(in[17], "WaterHeater:Stratified")) { // Make sure we are dealing with a stratified tank child object
            int heaterNum = 0;
            if (same(in[35], "HEATER1")) {
                heaterNum = 1;
            } else if (same(in[35], "HEATER2")) {
                heaterNum = 2;
            }
            Text lookingForTankName = in[18];
            if (heaterNum > 0) {
                // Then the child tank name is in[18]
                for (int tankSearchNum = 1; tankSearchNum <= idf.size(); ++tankSearchNum) {
                    Text thisObjectType = idf[tankSearchNum].name;
                    Text thisObjectName;
                    if (idf[tankSearchNum].alphas.size() > 0) {
                        thisObjectName = idf[tankSearchNum].alphas[1];
                    } else {
                        thisObjectName = "<nothing>";
                    }
                    if (!same(thisObjectType, "WATERHEATER:STRATIFIED")) continue;
                    if (same(thisObjectName, lookingForTankName)) {
                        // We have our match for the stratified tank child
                        writeLine("! Found a stratified tank child component; name =" + idf[tankSearchNum].alphas[1]);
                        // Now simply get the tank height
                        if (heaterNum == 1) {
                            heightFieldNum = 7;
                        } else if (heaterNum == 2) {
                            heightFieldNum = 10;
                        }
                        out[37] = idf[tankSearchNum].numbers[heightFieldNum];
                    }
                }
            }
        }
        out(38, 39) = ""; // Finish
        changed = false;
        nFields += 2; // the net gain is +1 field
    }

    // WaterHeater:Stratified
    void waterHeaterStratified()
    {
        out(1, 63) = in(1, 63);
        out(64, 65) = ""; // add two new blank fields
        out(66, 67) = in(64, 65);
        nFields += 2;
        changed = false;
    }

    // ZoneAirMassFlowConservation
    void zoneAirMassFlowConservation()
    {
        out[1] = in[1]; // no change to F1
        if (same(in[1], "YES")) {
            out[2] = in[2];
        } else {
            out[2] = "None";
        }
        out[3] = "MixingSourceZonesOnly";
        ++nFields;
    }

    // ZoneHVAC:EquipmentList
    void zoneHVACEquipmentList()
    {
        copyUnchanged();
        // replace HPWH object type name
        // object types are on fields: 2, 6, 10, ...
        int i = 0;
        while (true) {
            ++i;
            int curField = 4 * (i - 1) + 2;
            if (curField > nFields) break;
            if (same(in[curField], "WaterHeater:HeatPump")) out[curField] = "WaterHeater:HeatPump:PumpedCondenser";
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_3_0_to_V8_4_0() { return std::make_unique<V8_3_0_to_V8_4_0>(); }
