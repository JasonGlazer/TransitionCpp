// EnergyPlus 8.3.0 to 8.4.0
#include "../core/Transition.h"

namespace {

class V8_3_0_to_V8_4_0 final : public Transition
{
    using This = V8_3_0_to_V8_4_0;

public:
    V8_3_0_to_V8_4_0() : Transition("8.3.0", "8.4.0")
    {
        custom("pipeUnderground", &This::pipeUnderground);
        custom("waterHeaterHeatPump", &This::waterHeaterHeatPump);
    }

private:
    int &kaIndex = counter("kaIndex");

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
};

} // namespace

std::unique_ptr<Transition> makeV8_3_0_to_V8_4_0() { return std::make_unique<V8_3_0_to_V8_4_0>(); }
