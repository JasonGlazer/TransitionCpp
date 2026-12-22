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
        on("Construction:InternalSource", &This::constructionInternalSource);
        on("ElectricLoadCenter:Transformer", &This::electricLoadCenterTransformer);
        on("EnergyManagementSystem:Actuator", &This::energyManagementSystemActuator);
        on("Meter:CustomDecrement", &This::meterCustomDecrement);
        on("Output:DebuggingData", &This::outputDebuggingData);
        on("Output:Diagnostics", &This::outputDiagnostics);
        on("Output:Table:Annual", &This::outputTableAnnual);
        on("PerformancePrecisionTradeoffs", &This::performancePrecisionTradeoffs);
        on("PythonPlugin:Instance", &This::pythonPluginInstance);
        on("ZoneHVAC:HybridUnitaryHVAC", &This::zoneHVACHybridUnitaryHVAC);
        on("ZoneHVAC:LowTemperatureRadiant:ConstantFlow", &This::zoneHVACLowTemperatureRadiantConstantFlow);
        on("ZoneHVAC:LowTemperatureRadiant:Electric", &This::zoneHVACLowTemperatureRadiantElectric);
        on("ZoneHVAC:LowTemperatureRadiant:VariableFlow", &This::zoneHVACLowTemperatureRadiantVariableFlow);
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

    // Construction:InternalSource
    void constructionInternalSource()
    {
        out(1, 5) = in(1, 5);
        out[6] = "0.0";
        out(7, nFields + 1) = in(6, nFields);
        ++nFields;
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

    // EnergyManagementSystem:Actuator
    void energyManagementSystemActuator()
    {
        changed = false;
        out(1, 4) = in(1, 4);
        if (same(in[4], "ELECTRIC POWER LEVEL")) out[4] = "Electricity Rate";
        if (same(in[4], "GAS POWER LEVEL")) out[4] = "NaturalGas Rate";
        // Decided not to transition these at the last minute
    }

    // Meter:CustomDecrement
    void meterCustomDecrement()
    {
        copyUnchanged();
        updateOutputNames(Table::DecrementMeter, 3);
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

    // Output:Table:Annual
    void outputTableAnnual()
    {
        copyUnchanged();
        updateOutputNames(Table::Monthly, 4, 3);
    }

    // PerformancePrecisionTradeoffs
    void performancePrecisionTradeoffs()
    {
        out(1, 4) = in(1, 4);
        if (same(out[3], "MODE05")) out[3] = "Mode06";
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

    // ZoneHVAC:HybridUnitaryHVAC
    void zoneHVACHybridUnitaryHVAC()
    {
        objectName = "ZoneHVAC:HybridUnitaryHVAC";
        // fields 1-14 same
        out(1, 14) = in(1, 14);
        // insert Fan Heat Included in Lookup Tables field
        out[15] = "Yes";
        // insert Fan Heat Gain Location
        out[16] = "";
        // insert Fan Heat Gain In Airstream Fraction field
        out[17] = "";
        // same Scaling Factor
        out[18] = in[15];
        // remove Number of Operating Modes
        out[19] = in[17];
        // all others equal
        out(20, nFields + 2) = in(18, nFields);
        nFields += 2;
    }

    // ZoneHVAC:LowTemperatureRadiant:ConstantFlow
    void zoneHVACLowTemperatureRadiantConstantFlow()
    {
        out(1, 4) = in(1, 4);
        out[5] = "ConvectionOnly";
        out[6] = in[5];
        out[7] = "0.016";
        out[8] = in[6];
        out[9] = "0.35";
        out[10] = in[7];
        out[11] = "0.8";
        out(12, nFields + 4) = in(8, nFields);
        nFields += 4;
    }

    // ZoneHVAC:LowTemperatureRadiant:Electric
    void zoneHVACLowTemperatureRadiantElectric()
    {
        out(1, 9) = in(1, 9);
        out[10] = "HalfFlowPower";
        out(11, nFields + 1) = in(10, nFields);
        ++nFields;
    }

    // ZoneHVAC:LowTemperatureRadiant:VariableFlow
    void zoneHVACLowTemperatureRadiantVariableFlow()
    {
        out(1, 4) = in(1, 4);
        out[5] = "ConvectionOnly";
        out[6] = in[5];
        out[7] = "0.016";
        out[8] = in[6];
        out[9] = "0.35";
        out[10] = in[7];
        out[11] = "HalfFlowPower";
        out(12, nFields + 4) = in(8, nFields);
        nFields += 4;
    }
};

} // namespace

std::unique_ptr<Transition> makeV9_3_0_to_V9_4_0() { return std::make_unique<V9_3_0_to_V9_4_0>(); }
