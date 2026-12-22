// EnergyPlus 9.1.0 to 9.2.0
#include "../core/Transition.h"

namespace {

class V9_1_0_to_V9_2_0 final : public Transition
{
    using This = V9_1_0_to_V9_2_0;

public:
    V9_1_0_to_V9_2_0() : Transition("9.1.0", "9.2.0")
    {
        on("Foundation:Kiva", &This::foundationKiva);
        on("RunPeriod", &This::runPeriod);
        on("Schedule:File", &This::scheduleFile);
        on("Table:MultiVariableLookup", &This::tableMultiVariableLookup);
        on("Table:OneIndependentVariable", &This::tableOneIndependentVariable);
        on("Table:TwoIndependentVariables", &This::tableTwoIndependentVariables);
        on("ThermalStorage:Ice:Detailed", &This::thermalStorageIceDetailed);
        on("ZoneHVAC:EquipmentList", &This::zoneHVACEquipmentList);
    }

private:
    List<Text> currentRunPeriodNames;
    int totRunPeriods = 0;
    int iterateRunPeriod = 0;
    bool writeScheduleTypeObj = true;

    void preprocess() override
    {
        // Begin Pre-process RunPeriod to avoid having duplicated names. If the user has one named 'RUNPERIOD 1',
        // we do not want to default the first blank to 'RUNPERIOD 1', but rather 'RUNPERIOD 2'
        display("Processing IDF -- RunPeriod preprocessing . . .");
        // Clean up from any previous passes, then re-allocate
        iterateRunPeriod = 0;
        totRunPeriods = idf.count("RUNPERIOD");
        currentRunPeriodNames = List<Text>(totRunPeriods);
        // First pass to get all current run period names, ensure we get unique ones in the end
        for (int runPeriodNum = 1; runPeriodNum <= totRunPeriods; ++runPeriodNum) {
            IdfObject &item = idf.item("RUNPERIOD", runPeriodNum);
            currentRunPeriodNames[runPeriodNum] = item.alphas[1];
        }
        display("Processing IDF -- RunPeriod preprocessing complete.");
    }

    // Foundation:Kiva
    void foundationKiva()
    {
        out[1] = in[1];
        out[2] = "";
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // RunPeriod
    void runPeriod()
    {
        changed = false;
        // Copy all Args here
        copyFields();
        // If the now-required RunPeriod Name is blank, then create it
        if (same(in[1], "")) {
            // If at least one, then need diff
            changed = true;
            ++iterateRunPeriod;
            Text potentialRunPeriodName = cut("RUNPERIOD " + trimDigits(iterateRunPeriod), 20);
            // While we can find another RunPeriod named like this, increment the number
            while (position(potentialRunPeriodName, currentRunPeriodNames) != 0) {
                ++iterateRunPeriod;
                potentialRunPeriodName = cut("RUNPERIOD " + trimDigits(iterateRunPeriod), 20);
            }
            out[1] = potentialRunPeriodName;
        }
    }

    // Schedule:File
    void scheduleFile()
    {
        copyUnchanged();
        if (same(in[7], "FIXED")) {
            changed = true;
            out[7] = "SPACE";
        }
    }

    // Table:MultiVariableLookup
    void tableMultiVariableLookup()
    {
        replaceTable();
        const int nVariables = number(in[31]);
        List<int> size(nVariables); // number of values of each variable
        for (int v = 1; v <= nVariables; ++v) size[v] = number(in[31 + v]);

        int from = 31 + nVariables; // field before the next value
        for (int v = 1; v <= nVariables; ++v) {
            List<Text> x;
            for (int i = 1; i <= size[v]; ++i) x.add(in[from + i]);
            from += size[v];
            independentVariable(v, in[2], 10 + 2 * (v - 1), in[23 + v], x);
        }
        independentVariableList(nVariables);
        externalTableFile("Table:MultivariableLookup", in[6]);

        // The old order: the first variable changes fastest, and for each pair of values of the third and later
        // variables, those values come before the numbers.  The new order: the last variable changes fastest.
        List<int> index(nVariables), direction(nVariables), step(nVariables);
        int nValues = 1;
        for (int v = nVariables; v >= 1; --v) {
            step[v] = nValues;
            nValues *= size[v];
            bool descending = v <= 2 && !same(in[6 + v], "ASCENDING");
            index[v] = descending ? size[v] : 1;
            direction[v] = descending ? -1 : 1;
        }
        const int blockSize = size[1] * (nVariables > 1 ? size[2] : 1);
        List<Text> value(nValues);
        for (int block = 1; block <= nValues / std::max(blockSize, 1); ++block) {
            from += std::max(0, nVariables - 2);
            for (int i = 1; i <= blockSize; ++i) {
                int to = 1;
                for (int v = 1; v <= nVariables; ++v) to += (index[v] - 1) * step[v];
                value[to] = in[++from];
                index[1] += direction[1];
                for (int v = 1; v < nVariables; ++v) {
                    if (index[v] >= 1 && index[v] <= size[v]) continue;
                    index[v + 1] += direction[v + 1];
                    index[v] = index[v] < 1 ? size[v] : 1;
                }
            }
        }
        lookup(in[9], 22, in[30], value);
    }

    // Table:OneIndependentVariable
    void tableOneIndependentVariable()
    {
        replaceTable();
        List<Text> x, value;
        for (int i = 11; i + 1 <= nFields; i += 2) {
            x.add(in[i]);
            value.add(in[i + 1]);
        }
        independentVariable(1, in[3], 4, in[8], x);
        independentVariableList(1);
        lookup(in[10], 6, in[9], value);
    }

    // Table:TwoIndependentVariables
    void tableTwoIndependentVariables()
    {
        replaceTable();
        externalTableFile("Table:TwoIndependentVariables", in[14]);
        List<Text> x, y, oldValue;
        for (int i = 15; i + 2 <= nFields; i += 3) {
            x.add(in[i]);
            y.add(in[i + 1]);
            oldValue.add(in[i + 2]);
        }
        std::vector<int> xOrder = sortUnique(x), yOrder = sortUnique(y);
        independentVariable(1, in[3], 4, in[10], x);
        independentVariable(2, in[3], 6, in[11], y);
        if (oldValue.size() != x.size() * y.size()) display("Dimensional Mismatch");
        independentVariableList(2);

        List<Text> value(oldValue.size());
        for (int i = 0; i < oldValue.size(); ++i) value[xOrder[i] * y.size() + yOrder[i] + 1] = oldValue[i + 1];
        lookup(in[13], 8, in[12], value);
    }

    // ThermalStorage:Ice:Detailed
    void thermalStorageIceDetailed()
    {
        out(1, 5) = in(1, 5);
        if (same(in[6], "QUADRATICLINEAR")) {
            out[6] = "FractionDischargedLMTD";
        } else if (same(in[6], "CUBICLINEAR")) {
            out[6] = "LMTDMassFlow";
        } else {
            out[6] = in[6];
        }
        out[7] = in[7];
        if (same(in[8], "QUADRATICLINEAR")) {
            out[8] = "FractionChargedLMTD";
        } else if (same(in[8], "CUBICLINEAR")) {
            out[8] = "LMTDMassFlow";
        } else {
            out[8] = in[8];
        }
        out(9, nFields) = in(9, nFields);
    }

    // ZoneHVAC:EquipmentList
    void zoneHVACEquipmentList()
    {
        for (int curField = 1; curField <= nFields; ++curField) {
            Text zeqHeatingOrCooling;
            if (curField < 3) {
                zeqHeatingOrCooling = "Neither";
            } else if (((curField - 2) - 5) % 6 == 0) {
                zeqHeatingOrCooling = "Cooling";
            } else if (((curField - 2) - 6) % 6 == 0) {
                zeqHeatingOrCooling = "Heating";
            } else {
                zeqHeatingOrCooling = "Neither";
            }
            if (!in[curField].empty() && (zeqHeatingOrCooling == "Cooling" || zeqHeatingOrCooling == "Heating")) {
                int zeqNum = (curField - 3) / 6 + 1;
                Text zeqNumStr = cut(roundDigits(zeqNum, 0), 20);
                // Write ScheduleTypeLimits objects once
                if (writeScheduleTypeObj) {
                    extraObject = definition("ScheduleTypeLimits");
                    extra[1] = "ZoneEqList ScheduleTypeLimts";
                    extra[2] = "0.0";
                    extra[3] = "1.0";
                    extra[4] = "Continuous";
                    write("ScheduleTypeLimits", 4, extra, extraObject);
                    writeScheduleTypeObj = false;
                }
                out[curField] = in[1] + " " + pad(zeqHeatingOrCooling, 7) + "Frac" + ltrim(zeqNumStr);
                // Write Schedule:Constant objects as needed
                extraObject = definition("Schedule:Constant");
                extra[1] = out[curField];
                extra[2] = "ZoneEqList ScheduleTypeLimts";
                extra[3] = in[curField];
                write("Schedule:Constant", extraObject.nFields, extra, extraObject);
            } else {
                out[curField] = in[curField];
            }
        }
    }

    // ---- Tables: Table:IndependentVariable objects, a list of them, and a Table:Lookup ----

    void replaceTable()
    {
        audit("Object=\"" + objectName + "\" is not in the \"new\" IDD.");
        audit("... will be listed as comments on the new output file.");
        writeAsComments(in, oldObject);
        written();
    }

    void externalTableFile(const char *type, Text const &file)
    {
        if (file.empty()) return;
        std::string text = std::string(type) + "=\"" + in[1] + "\" references an external file=\"" + file +
                           "\". External files must be converted to the new format using";
        message("Warning", text + "table_convert.py.");
        writeLine("");
        warning(text + "table_convert.py or by appending the contents of the external file to the original IDF object.");
    }

    // The limits are in fields firstLimit and firstLimit + 1.
    void independentVariable(int number, Text const &method, int firstLimit, Text const &unitType, List<Text> const &values)
    {
        extra[1] = in[1] + "_IndependentVariable" + std::to_string(number);
        if (same(method, "LinearInterpolationOfTable")) {
            extra[2] = "Linear";
            extra[3] = "Constant";
        } else if (same(method, "LagrangeInterpolationLinearExtrapolation")) {
            extra[2] = "Cubic";
            extra[3] = "Linear";
        } else {
            extra[2] = "Cubic";
            extra[3] = "Constant";
        }
        extra(4, 5) = in(firstLimit, firstLimit + 1);
        extra[6] = "";
        extra[7] = unitType;
        extra(8, 10) = "";
        int n = 10;
        for (Text const &value : values) extra[++n] = value;
        write("Table:IndependentVariable", n, extra);
    }

    void independentVariableList(int nVariables)
    {
        extra[1] = in[1] + "_IndependentVariableList";
        for (int i = 1; i <= nVariables; ++i) extra[1 + i] = in[1] + "_IndependentVariable" + std::to_string(i);
        write("Table:IndependentVariableList", 1 + nVariables, extra);
    }

    void lookup(Text const &normalization, int firstLimit, Text const &units, List<Text> const &values)
    {
        extra[1] = in[1];
        extra[2] = in[1] + "_IndependentVariableList";
        if (normalization.empty()) extra[3] = "";
        else extra[3] = "DivisorOnly";
        extra[4] = normalization;
        extra(5, 6) = in(firstLimit, firstLimit + 1);
        extra[7] = units;
        extra(8, 10) = "";
        int n = 10;
        for (Text const &value : values) extra[++n] = value;
        write("Table:Lookup", n, extra);
    }

    // Replaces the values by the different values in ascending order, and returns which of those each value was.
    static std::vector<int> sortUnique(List<Text> &values)
    {
        std::vector<float> all, unique;
        for (Text const &v : values) all.push_back(number(v));
        unique = all;
        std::sort(unique.begin(), unique.end());
        unique.erase(std::unique(unique.begin(), unique.end()), unique.end());
        values.clear();
        for (float v : unique) values.add(fixed(v, 5));
        std::vector<int> order;
        for (float v : all) order.push_back(static_cast<int>(std::lower_bound(unique.begin(), unique.end(), v) - unique.begin()));
        return order;
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_1_0_to_V9_2_0() { return std::make_unique<V9_1_0_to_V9_2_0>(); }
