// EnergyPlus 1.0.0 to 1.0.1
#include "../core/Transition.h"

namespace {

class V1_0_0_to_V1_0_1 final : public Transition
{
    using This = V1_0_0_to_V1_0_1;

public:
    V1_0_0_to_V1_0_1() : Transition("1.0.0", "1.0.1")
    {
        custom("comisSimulation", &This::comisSimulation);
        custom("condenserLoop", &This::condenserLoop);
        custom("furnaceBlowthruHeatcool", &This::furnaceBlowthruHeatcool);
        custom("loadRangeBasedOperation", &This::loadRangeBasedOperation);
        custom("otherSideCoefficients", &This::otherSideCoefficients);
        custom("singleDuctConstVolumeReheat", &This::singleDuctConstVolumeReheat);
        custom("singleDuctVavReheat", &This::singleDuctVavReheat);
        custom("unitarysystemBlowthruHeatcool", &This::unitarysystemBlowthruHeatcool);
    }

private:
    // COMIS SIMULATION
    void comisSimulation()
    {
        nFields = 15;
        in[nFields] = "CpSet1";
        copyFields();
    }

    // CONDENSER LOOP
    void condenserLoop()
    {
        out(1, 6) = in(1, 6);
        out[7] = in[8];
        out[8] = in[9];
        out[9] = "autosize";
        out(10, nFields) = in(10, nFields);
        bool error = false;
        float saveNumber = number(out[6], error);
        if (error) {
            severe("Invalid Number, Condenser Loop field 6, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 6 {" + newObject.name(6) + "} value=" + out[6]);
        } else {
            if (saveNumber < 5.0f) out[6] = "10.0";
        }
        out[18] = "Sequential";
        nFields = 18;
    }

    // FURNACE:BLOWTHRU:HEATCOOL
    void furnaceBlowthruHeatcool()
    {
        out(1, 15) = in(1, 15);
        int nHtCoils = idf.count(out[14]);
        out[16] = "";
        for (int arg = 1; arg <= nHtCoils; ++arg) {
            IdfObject &item = idf.item(out[14], arg);
            if (!same(item.alphas[1], out[15])) continue;
            out[16] = item.alphas[3];
            break;
        }
        if (out[16].empty()) {
            severe("User must enter field for Furnace:Blowthru:HeatCool field 16, Name=" + out[1]);
            writeLine(" ! Need field 16 {" + newObject.name(16) + "} below");
            out[16] = "Need Entry Here";
        }
        if (same(in[16], "COIL:DX:BF-EMPIRICAL")) in[16] = "Coil:DX:CoolingBypassFactorEmpirical";
        out(17, 19) = in(16, 18);
        addDefaults(20, 24);
        nFields = 24;
    }

    // LOAD RANGE BASED OPERATION
    void loadRangeBasedOperation()
    {
        copyFields();
        bool fField = true;
        bool mxField = false;
        bool minus = false;
        for (int arg = 2; arg <= nFields; arg += 3) {
            int pos = 0;
            if (fField) {
                fField = false;
            } else {
                pos = find(out[arg], "-");
                if (pos > 0) {
                    minus = true;
                } else if (minus) {
                    mxField = true;
                }
            }
            pos = find(out[arg + 1], "-");
            if (pos > 0) {
                minus = true;
            } else if (minus) {
                mxField = true;
            }
        }
        if (mxField) { // Mixed is an error, this will be caught with V1.0.1
            writeLine(" ! Next object is obsolete, needs hand transition to new");
        } else if (!minus) {
            objectName = "Heating Load Range Based Operation";
        } else {
            objectName = "Cooling Load Range Based Operation";
            for (int arg = 2; arg <= nFields; arg += 3) {
                int pos = find(out[arg], "-");
                if (pos > 0) out[arg] = sub(out[arg], 1, pos - 1) + " " + sub(out[arg], pos + 1);
                pos = find(out[arg + 1], "-");
                if (pos > 0) out[arg + 1] = sub(out[arg + 1], 1, pos - 1) + " " + sub(out[arg + 1], pos + 1);
            }
        }
    }

    // OtherSideCoefficients
    void otherSideCoefficients()
    {
        // The coefficients now have to add up to 1.
        out = in;
        bool good = true;
        auto coefficient = [&](int field) {
            bool error;
            float value = number(out[field], error);
            if (error) {
                severe("Invalid Number, OtherSideCoefficients field " + std::to_string(field) + ", Name=" + out[1]);
                writeLine("  ! Invalid Number, field " + std::to_string(field) + " {" + newObject.name(field) + "} value=" + out[field]);
                good = false;
            }
            return value;
        };
        float windSpeedModifier = coefficient(7);
        if (good && windSpeedModifier == 0) {
            float c2 = coefficient(8), c3 = coefficient(5), c4 = coefficient(4), c6 = coefficient(6);
            float sum = c2 + c3 + c4 + c6;
            if (good && sum != 0) {
                out[8] = trimZeros(c2 / sum);
                out[5] = trimZeros(c3 / sum);
                out[4] = trimZeros(c4 / sum);
                out[6] = trimZeros(c6 / sum);
            } else if (good) {
                severe("Cannot convert OtherSideCoefficients, SUM(C2+C3+C4+C6)=0.0, Name=" + out[1]);
                good = false;
            }
        } else if (good) {
            severe("Cannot convert OtherSideCoefficients, WindSpeed Modifier <> 0.0, Name=" + out[1]);
            good = false;
        }

        const std::string start = good ? "  " : " ! ";
        writeLine(start + objectName + ",");
        for (int i = 1; i <= nFields; ++i) {
            std::string line = start + "  " + out[i] + (i < nFields ? "," : ";") + "  !- " + newObject.name(i);
            if (units() && !newObject.units(i).empty()) line += " {" + newObject.units(i) + "}";
            writeLine(line);
        }
        written();
    }

    // SINGLE DUCT:CONST VOLUME:REHEAT
    void singleDuctConstVolumeReheat()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[9], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:CONST VOLUME:REHEAT field 9, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 9 {" + newObject.name(9) + "} value=" + out[9]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[9] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[10], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:CONST VOLUME:REHEAT field 10, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 10 {" + newObject.name(10) + "} value=" + out[10]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[10] = trimZeros(saveNumber);
        }
        saveNumber = number(out[11], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:CONST VOLUME:REHEAT field 11, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 11 {" + newObject.name(11) + "} value=" + out[11]);
        } else {
            if (saveNumber <= 0.0f) saveNumber = 0.001f;
            out[11] = trimZeros(saveNumber);
        }
    }

    // SINGLE DUCT:VAV:REHEAT
    void singleDuctVavReheat()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[10], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:VAV:REHEAT field 10, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 10 {" + newObject.name(10) + "} value=" + out[10]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[10] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[11], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:VAV:REHEAT field 11, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 11 {" + newObject.name(11) + "} value=" + out[11]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[11] = trimZeros(saveNumber);
        }
        saveNumber = number(out[13], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:VAV:REHEAT field 13, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 13 {" + newObject.name(13) + "} value=" + out[13]);
        } else {
            if (saveNumber <= 0.0f) saveNumber = 0.001f;
            out[13] = trimZeros(saveNumber);
        }
        out[14] = newObject.defaultValue(14);
        nFields = 14;
    }

    // UNITARYSYSTEM:BLOWTHRU:HEATCOOL
    void unitarysystemBlowthruHeatcool()
    {
        out(1, 15) = in(1, 15);
        int nHtCoils = idf.count(out[14]);
        out[16] = "";
        for (int arg = 1; arg <= nHtCoils; ++arg) {
            IdfObject &item = idf.item(out[14], arg);
            if (!same(item.alphas[1], out[15])) continue;
            out[16] = item.alphas[3];
            break;
        }
        if (out[16].empty()) {
            severe("User must enter field for UnitarySystem:Blowthru:HeatCool field 16, Name=" + out[1]);
            writeLine(" ! Need field 16 {" + newObject.name(16) + "} below");
            out[16] = "Need Entry Here";
        }
        if (same(in[16], "COIL:DX:BF-EMPIRICAL")) in[16] = "Coil:DX:CoolingBypassFactorEmpirical";
        out(17, 19) = in(16, 18);
        addDefaults(20, 24);
        nFields = 24;
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_0_0_to_V1_0_1() { return std::make_unique<V1_0_0_to_V1_0_1>(); }
