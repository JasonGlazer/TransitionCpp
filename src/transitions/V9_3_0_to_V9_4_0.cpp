// EnergyPlus 9.3.0 to 9.4.0
#include "../core/Transition.h"
#include <unordered_set>

namespace {

class V9_3_0_to_V9_4_0 final : public Transition
{
    using This = V9_3_0_to_V9_4_0;

public:
    V9_3_0_to_V9_4_0() : Transition("9.3.0", "9.4.0")
    {
        custom("electricLoadCenterTransformer", &This::electricLoadCenterTransformer);
        custom("outputDebuggingData", &This::outputDebuggingData);
        custom("outputDiagnostics", &This::outputDiagnostics);
        custom("pythonPluginInstance", &This::pythonPluginInstance);
    }

private:
    bool throwPythonWarning = true;
    List<Text> diagnostics;                     // all keys of Output:Diagnostics objects
    std::unordered_set<std::string> meterNames; // of custom meters
    bool diagnosticsWritten = false;

    void preprocess() override
    {
        // Output:Diagnostics is unique now: collect all keys
        for (int i = 1; i <= idf.count("OUTPUT:DIAGNOSTICS"); ++i) {
            FieldList const &keys = idf.item("OUTPUT:DIAGNOSTICS", i).alphas;
            for (int k = 1; k <= keys.size(); ++k) {
                if (!position(keys[k], diagnostics)) diagnostics.add(upper(keys[k]));
            }
        }
        for (const char *name : {"METER:CUSTOM", "METER:CUSTOMDECREMENT"}) {
            for (int i = 1; i <= idf.count(name); ++i) meterNames.insert(upper(idf.item(name, i).alphas[1]));
        }
    }

    // Meters have the names of the fuels in them; custom meters may have any name.
    void renameMeter(int inField, int outField) override
    {
        if (meterNames.count(upper(in[inField]))) return;
        static const char *const fuels[][2] = {
            {"Electric", "Electricity"}, {"Gas", "NaturalGas"}, {"FuelOil#1", "FuelOilNo1"}, {"FuelOil#2", "FuelOilNo2"}};
        Text &meter = out[outField];
        for (auto const &fuel : fuels) { // fuel first, "Gas:Facility"
            std::string old = std::string(fuel[0]) + ":";
            if (find(meter, old) != 1) continue;
            meter = std::string(fuel[1]) + ":" + sub(meter, static_cast<int>(old.size()) + 1);
            changed = true;
            return;
        }
        for (auto const &fuel : fuels) { // fuel last, "Heating:Gas"
            int start = find(meter, std::string(":") + fuel[0]);
            if (start == 0 || find(meter, std::string(":") + fuel[1]) > 0) continue;
            meter = sub(meter, 1, start - 1) + ":" + fuel[1];
            changed = true;
            return;
        }
    }

    // ElectricLoadCenter:Transformer
    void electricLoadCenterTransformer()
    {
        copyUnchanged();
        for (int field = 19; field <= 28; ++field) {
            updateOutputName(field, Output::Meter);
            if (nFields >= field) renameMeter(field, field);
        }
    }

    // Output:DebuggingData
    void outputDebuggingData()
    {
        // This object previously used a numeric field, where 1 would mean TRUE and any other would mean FALSE
        // and it is being replaced by a Yes/No choice field now
        for (int curField = 1; curField <= nFields; ++curField) {
            // Default to No
            out[curField] = "No";
            bool processNumberErrFlag = false;
            int convertedNumber = static_cast<int>(number(in[curField], processNumberErrFlag));
            if (processNumberErrFlag) {
                warning("For " + objectName + ", field \"" + oldObject.name(curField) + "\"=\"" + in[curField] +
                        "\" is not a number, defaulting to No");
            } else if (static_cast<int>(convertedNumber) == 1) {
                out[curField] = "Yes";
            }
        }
    }

    // Output:Diagnostics
    void outputDiagnostics()
    {
        if (diagnosticsWritten) { // the first one has everything
            audit("Object=\"" + objectName + "\" is now a unique object in the \"new\" IDD.");
            audit("... will be listed as comments on the new output file but keys consolidated in the first found.");
            writeAsComments(in, oldObject);
            return written();
        }
        diagnosticsWritten = true;
        copyUnchanged();
        if (idf.count("OUTPUT:DIAGNOSTICS") < 2) return;
        nFields = 0;
        for (Text const &key : diagnostics) out[++nFields] = key;
        changed = true;
    }

    // PythonPlugin:Instance
    void pythonPluginInstance()
    {
        if (throwPythonWarning) {
            warning("PythonPlugin:Instance found -- note the API changed from v9.3 and v9.4 -- check docs and update with new state argument.");
            message("Warning",
                    "PythonPlugin:Instance found -- note the API changed from v9.3 and v9.4 -- check docs and update with new state argument.");
            throwPythonWarning = false;
        }
        copyUnchanged();
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_3_0_to_V9_4_0() { return std::make_unique<V9_3_0_to_V9_4_0>(); }
