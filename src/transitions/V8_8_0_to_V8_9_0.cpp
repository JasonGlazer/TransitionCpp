// EnergyPlus 8.8.0 to 8.9.0
#include "../core/Transition.h"

namespace {

class V8_8_0_to_V8_9_0 final : public Transition
{
    using This = V8_8_0_to_V8_9_0;

public:
    V8_8_0_to_V8_9_0() : Transition("8.8.0", "8.9.0")
    {
        custom("groundHeatExchangerVertical", &This::groundHeatExchangerVertical);
        custom("outputConstructions", &This::outputConstructions);
        custom("outputTableSummaryReports", &This::outputTableSummaryReports);
        custom("scheduleCompact", &This::scheduleCompact);
    }

private:
    // GroundHeatExchanger:Vertical
    void groundHeatExchangerVertical()
    {
        objectName = "GroundHeatExchanger:System";
        // store the date for later
        temp = in;
        int tempArgsNum = nFields;
        // write the GLHE:System object
        become(objectName);
        out(1, 4) = temp(1, 4); // no change
        out[5] = "Site:GroundTemperature:Undisturbed:KusudaAchenbach";
        out[6] = temp[1] + " Ground Temps";
        out(7, 8) = temp(8, 9);
        out[9] = temp[1] + " Response Factors";
        nFields = 9;
        write();
        // write the GLHE:Props object
        become("GroundHeatExchanger:Vertical:Properties");
        out[1] = temp[1] + " Properties";
        out[2] = "1";
        out[3] = temp[6];
        float glheTempVal = number(temp[7]);
        out[4] = toWideText(glheTempVal * 2);
        out[5] = temp[11];
        out[6] = "3.90E+06";
        out[7] = temp[12];
        out[8] = "1.77E+06";
        out[9] = temp[13];
        out[10] = temp[15];
        out[11] = temp[14];
        nFields = 11;
        write();
        // write the ground temps object
        become("Site:GroundTemperature:Undisturbed:KusudaAchenbach");
        out[1] = temp[1] + " Ground Temps";
        out[2] = temp[8];
        out[3] = "920";
        glheTempVal = 0.0f;
        glheTempVal = number(temp[9]);
        out[4] = toWideText(glheTempVal / 920);
        out[5] = temp[10];
        out[6] = "3.2";
        out[7] = "8";
        nFields = 7;
        write();
        become("GroundHeatExchanger:ResponseFactors");
        out[1] = temp[1] + " Response Factors";
        out[2] = temp[1] + " Properties";
        out[3] = temp[5];
        out[4] = temp[17];
        nFields = 4;
        int i = 0;
        while (true) {
            ++i;
            int curField = 2 * (i - 1) + 19;
            if (curField > tempArgsNum) break;
            out[nFields + 1] = temp[curField];
            out[nFields + 2] = temp[curField + 1];
            nFields += 2;
        }
        write();
        // already written
        written();
    }

    // Output:Constructions
    void outputConstructions()
    {
        copyFields();
        if (nFields >= 1) {
            if (same(sub(in[1], 1, 3), "Con")) {
                out[1] = "Constructions";
            } else if (same(sub(in[1], 1, 3), "Mat")) {
                out[1] = "Materials";
            }
        }
        if (nFields >= 2) {
            if (same(sub(in[2], 1, 3), "Con")) {
                out[2] = "Constructions";
            } else if (same(sub(in[2], 1, 3), "Mat")) {
                out[2] = "Materials";
            }
        }
    }

    // Output:Table:SummaryReports
    void outputTableSummaryReports()
    {
        changed = false;
        int curField = 0;
        for (int tempArgsNum = 1; tempArgsNum <= nFields; ++tempArgsNum) {
            // Skip blank fields
            if (!in[tempArgsNum].empty()) {
                ++curField;
                out[curField] = in[tempArgsNum];
            }
        }
        if (curField < nFields) {
            changed = true;
            nFields = curField;
        }
    }

    // Schedule:Compact
    void scheduleCompact()
    {
        objectName = "Schedule:Compact";
        copyFields();
        for (int arg = 3; arg <= nFields; ++arg) {
            Text upperInArg = upper(in[arg]);
            if (find(upperInArg, "INTERPOLATE") > 0 && find(upperInArg, "YES") > 0) out[arg] = "Interpolate:Average";
        }
    }

    void fixFuelType(Text &fuel)
    {
        static const char *const names[][2] = {
            {"Electric", "Electricity"},   {"Elec", "Electricity"},         {"Gas", "NaturalGas"},          {"Natural Gas", "NaturalGas"},
            {"Propane", "PropaneGas"},     {"LPG", "PropaneGas"},           {"Propane Gas", "PropaneGas"},  {"Fuel Oil #1", "FuelOil#1"},
            {"Fuel Oil", "FuelOil#1"},     {"Distillate Oil", "FuelOil#1"}, {"DistillateOil", "FuelOil#1"}, {"Fuel Oil #2", "FuelOil#2"},
            {"Residual Oil", "FuelOil#2"}, {"ResidualOil", "FuelOil#2"},
        };
        for (auto const &n : names) {
            if (!same(fuel, n[0])) continue;
            fuel = std::string(n[1]);
            changed = true;
            return;
        }
    }
};

} // namespace

std::unique_ptr<Transition> makeV8_8_0_to_V8_9_0() { return std::make_unique<V8_8_0_to_V8_9_0>(); }
