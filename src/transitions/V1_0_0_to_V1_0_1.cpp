// EnergyPlus 1.0.0 to 1.0.1
#include "../core/Transition.h"

namespace {

class V1_0_0_to_V1_0_1 final : public Transition
{
    using This = V1_0_0_to_V1_0_1;

public:
    V1_0_0_to_V1_0_1() : Transition("1.0.0", "1.0.1")
    {
        on("BASEBOARD HEATER:Water:Convective", &This::baseboardHeaterWaterConvective);
        on("BOILER:SIMPLE", &This::boilerSimple);
        on("BRANCH", &This::branch);
        on("CHILLER:ABSORPTION", &This::chillerAbsorption);
        on("CHILLER:BLAST", &This::chillerBlast);
        on("CHILLER:CONST COP", &This::chillerConstCop);
        on("CHILLER:ELECTRIC", &This::chillerElectric);
        on("CHILLER:ENGINEDRIVEN", &This::chillerEnginedriven);
        on("CHILLER:GAS ABSORPTION", &This::chillerGasAbsorption);
        on("CHILLER:GAS TURBINE", &This::chillerGasTurbine);
        on("COIL:DX:BF-Empirical", &This::coilDxBfEmpirical);
        on("COIL:Water:DetailedFlatCooling", &This::coilWaterDetailedFlatCooling);
        on("COIL:Water:SimpleCooling", &This::coilWaterSimpleCooling);
        on("COIL:Water:SimpleHeating", &This::coilWaterSimpleHeating);
        on("COMIS CP ARRAY", &This::comisCpArray);
        on("COMIS CP VALUES", &This::comisCpValues);
        on("COMIS SIMULATION", &This::comisSimulation);
        on("CONDENSER LOOP", &This::condenserLoop);
        on("CONTROLLER:SIMPLE", &This::controllerSimple);
        on("CURVE:BIQUADRATIC", &This::curveBiquadratic);
        on("CURVE:CUBIC", &This::curveCubic);
        on("CURVE:QUADRATIC", &This::curveQuadratic);
        on("DAYLIGHTING", &This::daylighting);
        on("DXSystem:AirLoop", &This::dxSystemAirLoop);
        on("FAN COIL UNIT:4 PIPE", &This::fanCoilUnit4Pipe);
        on("FAN:SIMPLE:ONOFF", &This::fanSimpleOnoff);
        on("FURNACE:BLOWTHRU:HEATCOOL", &This::furnaceBlowthruHeatcool);
        on("GENERATOR:DIESEL", &This::generatorDiesel);
        on("GENERATOR:GAS TURBINE", &This::generatorGasTurbine);
        on("HUMIDIFIER:STEAM:ELECTRICAL", &This::humidifierSteamElectrical);
        on("LOAD RANGE BASED OPERATION", &This::loadRangeBasedOperation);
        on("LOAD RANGE EQUIPMENT LIST", &This::loadRangeEquipmentList);
        on("LOW TEMP RADIANT SYSTEM:HYDRONIC", &This::lowTempRadiantSystemHydronic);
        on("MATERIAL:WINDOWGAS", &This::materialWindowgas);
        on("OtherSideCoefficients", &This::otherSideCoefficients);
        on("PLANT LOOP", &This::plantLoop);
        on("PUMP:VARIABLE SPEED", &This::pumpVariableSpeed);
        on("RunPeriod", &This::runPeriod);
        on("SINGLE DUCT:CONST VOLUME:REHEAT", &This::singleDuctConstVolumeReheat);
        on("SINGLE DUCT:PARALLEL PIU:REHEAT", &This::singleDuctParallelPiuReheat);
        on("SINGLE DUCT:SERIES PIU:REHEAT", &This::singleDuctSeriesPiuReheat);
        on("SINGLE DUCT:VAV:REHEAT", &This::singleDuctVavReheat);
        on("SYSTEM SIZING", &This::systemSizing);
        on("UNIT HEATER", &This::unitHeater);
        on("UNIT VENTILATOR", &This::unitVentilator);
        on("UNITARYSYSTEM:BLOWTHRU:HEATCOOL", &This::unitarysystemBlowthruHeatcool);
        on("WATERHEATER:SIMPLE", &This::waterheaterSimple);
        on("WINDOWSHADINGCONTROL", &This::windowshadingcontrol);
        on("ZONE SIZING", &This::zoneSizing);
    }

private:
    // BASEBOARD HEATER:Water:Convective
    void baseboardHeaterWaterConvective()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[6], error);
        if (error) {
            severe("Invalid Number, BASEBOARD HEATER:WATER:CONVECTIVE field 6, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 6 {" + newObject.name(6) + "} value=" + out[6]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[6] = trimZeros(saveNumber);
        }
    }

    // BOILER:SIMPLE
    void boilerSimple()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[6], error);
        if (error) {
            severe("Invalid Number, BOILER:SIMPLE field 6, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 6 {" + newObject.name(6) + "} value=" + out[6]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[6] = trimZeros(saveNumber);
        }
    }

    // BRANCH
    void branch()
    {
        // Comp type must be checked for "chiller:blast"
        copyUnchanged();
        for (int arg = 3; arg <= nFields; arg += 5) {
            if (!same(out[arg], "CHILLER:BLAST")) continue;
            out[arg] = "CHILLER:ELECTRIC";
            changed = true;
        }
        changed = true;
    }

    // CHILLER:ABSORPTION
    void chillerAbsorption()
    {
        out(1, 11) = in(1, 11);
        out[12] = in[13];
        out[13] = in[13];
        out(14, nFields) = in(14, nFields);
        out[23] = newObject.defaultValue(23);
        if (nFields < 23) nFields = 23;
    }

    // CHILLER:BLAST
    void chillerBlast()
    {
        newObject = definition("CHILLER:ELECTRIC");
        objectName = "CHILLER:ELECTRIC";
        out[1] = in[1];
        out[2] = "Water Cooled";
        out(3, nFields + 1) = in(2, nFields);
        out[27] = newObject.defaultValue(27);
        nFields = 27;
    }

    // CHILLER:CONST COP
    void chillerConstCop()
    {
        out(1, 3) = in(1, 3);
        out[4] = in[4];
        out[5] = in[4];
        out(6, 9) = in(5, 8);
        out[10] = "Water Cooled";
        out[11] = newObject.defaultValue(11);
        if (nFields < 11) nFields = 11;
    }

    // CHILLER:ELECTRIC
    void chillerElectric()
    {
        out(1, 14) = in(1, 14);
        out[15] = in[15];
        out[16] = in[15];
        out(17, nFields + 1) = in(16, nFields);
        out[27] = newObject.defaultValue(27);
        if (nFields < 27) nFields = 27;
    }

    // CHILLER:ENGINEDRIVEN
    void chillerEnginedriven()
    {
        out(1, 14) = in(1, 14);
        out[15] = in[15];
        out[16] = in[15];
        out(17, nFields + 1) = in(16, nFields);
        if (out[40].empty()) {
            out[40] = newObject.defaultValue(40);
            if (nFields < 40) nFields = 40;
        }
    }

    // CHILLER:GAS ABSORPTION
    void chillerGasAbsorption()
    {
        out(1, 18) = in(1, 18);
        warning("New field 19 {" + newObject.name(19) + "} (currently unused) for CHILLER:GAS ABSORPTION, Name=" + out[1]);
        writeLine(" ! New field 19 {" + newObject.name(19) + "} below, leaving blank as is currently unused");
        warning("New field 21 {" + newObject.name(21) + "} (currently unused) for CHILLER:GAS ABSORPTION, Name=" + out[1]);
        writeLine(" ! New field 21 {" + newObject.name(21) + "} below, leaving blank as is currently unused");
        out[19] = "";
        out[20] = in[19];
        out[21] = "";
        out(22, nFields + 2) = in(20, nFields);
        out[33] = newObject.defaultValue(33);
        if (nFields < 33) nFields = 33;
    }

    // CHILLER:GAS TURBINE
    void chillerGasTurbine()
    {
        out(1, 14) = in(1, 14);
        out[15] = in[15];
        out[16] = in[15];
        out(17, 47) = in(16, 46);
        bool error = false;
        float saveNumber = number(in[47], error);
        if (error) {
            severe("Invalid Number, CHILLER:GAS TURBINE field 48, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 48 {" + newObject.name(48) + "} below=" + in[47]);
            out[48] = in[47];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[48] = trimZeros(saveNumber);
        }
        out[49] = in[48];
        error = false;
        saveNumber = number(in[49], error);
        if (error) {
            severe("Invalid Number, CHILLER:GAS TURBINE field 50, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 50 {" + newObject.name(50) + "} below=" + in[49]);
            out[50] = in[49];
        } else {
            saveNumber = saveNumber * 3600.0f;
            out[50] = trimZeros(saveNumber);
            warning("Re-check conversion for CHILLER:GAS TURBINE field 50, Name=" + out[1]);
            writeLine(" Re-check conversion for field 50 {" + newObject.name(50) + "} below=" + out[50]);
        }
        out[51] = newObject.defaultValue(51);
        out(52, nFields + 2) = in(50, nFields);
    }

    // COIL:DX:BF-Empirical
    void coilDxBfEmpirical()
    {
        newObject = definition("COIL:DX:COOLINGBYPASSFACTOREMPIRICAL");
        objectName = "COIL:DX:CoolingBypassFactorEmpirical";
        copyFields();
    }

    // COIL:Water:DetailedFlatCooling
    void coilWaterDetailedFlatCooling()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[3], error);
        if (error) {
            severe("Invalid Number, COIL:WATER:DETAILEDFLATCOOLING field 3, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 3 {" + newObject.name(3) + "} below=" + out[3]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[3] = trimZeros(saveNumber);
        }
    }

    // COIL:Water:SimpleCooling
    void coilWaterSimpleCooling()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[4], error);
        if (error) {
            severe("Invalid Number, COIL:WATER:SIMPLECOOLING field 4, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 4 {" + newObject.name(4) + "} below=" + out[4]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[4] = trimZeros(saveNumber);
        }
    }

    // COIL:Water:SimpleHeating
    void coilWaterSimpleHeating()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[4], error);
        if (error) {
            severe("Invalid Number, COIL:WATER:SIMPLEHEATING field 4, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 4 {" + newObject.name(4) + "} below=" + out[4]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[4] = trimZeros(saveNumber);
        }
    }

    // COMIS CP ARRAY
    void comisCpArray()
    {
        out[1] = "CpSet1";
        out[2] = in[1];
        out(3, nFields) = in(3, nFields);
    }

    // COMIS CP VALUES
    void comisCpValues()
    {
        out[1] = "CpSet1";
        out[2] = in[1];
        out(3, nFields) = in(3, nFields);
    }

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

    // CONTROLLER:SIMPLE
    void controllerSimple()
    {
        out(1, 7) = in(1, 7);
        bool error = false;
        float saveNumber = number(in[9], error);
        if (error) {
            severe("Invalid Number, CONTROLLER:SIMPLE field 8, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 8 {" + newObject.name(8) + "} below=" + in[9]);
            out[8] = in[9];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[8] = trimZeros(saveNumber);
        }
        saveNumber = number(in[10], error);
        if (error) {
            severe("Invalid Number, CONTROLLER:SIMPLE field 9, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 9 {" + newObject.name(9) + "} below=" + in[10]);
            out[9] = in[10];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[9] = trimZeros(saveNumber);
        }
        --nFields;
    }

    // CURVE:BIQUADRATIC
    void curveBiquadratic()
    {
        copyFields();
        nFields = 11;
        if (out[8].empty()) out[8] = "-99999";
        if (out[9].empty()) out[9] = "99999";
        if (out[10].empty()) out[10] = "-99999";
        if (out[11].empty()) out[11] = "99999";
    }

    // CURVE:CUBIC
    void curveCubic()
    {
        copyFields();
        nFields = 7;
        if (out[6].empty()) out[6] = "-99999";
        if (out[7].empty()) out[7] = "99999";
    }

    // CURVE:QUADRATIC
    void curveQuadratic()
    {
        copyFields();
        nFields = 6;
        if (out[5].empty()) out[5] = "-99999";
        if (out[6].empty()) out[6] = "99999";
    }

    // DAYLIGHTING
    void daylighting()
    {
        if (nFields > 5) { // Detailed Daylighting
            newObject = definition("DAYLIGHTING:DETAILED");
            objectName = "Daylighting:Detailed";
            out[1] = in[1];
            out(2, nFields - 3) = in(5, nFields);
            nFields -= 3;
        } else {
            newObject = definition("DAYLIGHTING:SIMPLE");
            objectName = "Daylighting:Simple";
            out(1, 4) = in(1, 4);
            nFields = 4;
        }
    }

    // DXSystem:AirLoop
    void dxSystemAirLoop()
    {
        copyFields();
        if (same(in[6], "COIL:DX:BF-Empirical")) out[6] = "COIL:DX:CoolingBypassFactorEmpirical";
    }

    // FAN COIL UNIT:4 PIPE
    void fanCoilUnit4Pipe()
    {
        copyFields();
        // Multiply fields 14, 15, 18, 19 by .001
        bool error = false;
        float saveNumber = number(out[14], error);
        if (error) {
            severe("Invalid Number, Fan Coil Unit:4 Pipe field 14, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 14 {" + newObject.name(14) + "} value=" + out[14]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[14] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[15], error);
        if (error) {
            severe("Invalid Number, Fan Coil Unit:4 Pipe field 15, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 15 {" + newObject.name(15) + "} value=" + out[15]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[15] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[18], error);
        if (error) {
            severe("Invalid Number, Fan Coil Unit:4 Pipe field 18, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 18 {" + newObject.name(18) + "} value=" + out[18]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[18] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[19], error);
        if (error) {
            severe("Invalid Number, Fan Coil Unit:4 Pipe field 19, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 19 {" + newObject.name(19) + "} value=" + out[19]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[19] = trimZeros(saveNumber);
        }
    }

    // FAN:SIMPLE:ONOFF
    void fanSimpleOnoff()
    {
        out(1, 9) = in(1, 9);
        nFields = 9;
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

    // GENERATOR:DIESEL
    void generatorDiesel()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[14], error);
        if (error) {
            severe("Invalid Number, GENERATOR:DIESEL field 14, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 14 {" + newObject.name(14) + "} below=" + out[14]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[14] = trimZeros(saveNumber);
        }
        saveNumber = number(out[17], error);
        if (error) {
            severe("Invalid Number, GENERATOR:DIESEL field 17, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 17 {" + newObject.name(17) + "} below=" + out[17]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[17] = trimZeros(saveNumber);
        }
    }

    // GENERATOR:GAS TURBINE
    void generatorGasTurbine()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[15], error);
        if (error) {
            severe("Invalid Number, GENERATOR:DIESEL field 15, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 15 {" + newObject.name(15) + "} below=" + out[15]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[15] = trimZeros(saveNumber);
        }
        saveNumber = number(out[19], error);
        if (error) {
            severe("Invalid Number, GENERATOR:DIESEL field 19, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 19 {" + newObject.name(19) + "} below=" + out[19]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[19] = trimZeros(saveNumber);
        }
        // Obsolete objects.  Need new names
    }

    // HUMIDIFIER:STEAM:ELECTRICAL
    void humidifierSteamElectrical()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[3], error);
        if (error) {
            severe("Invalid Number, HUMIDIFIER:STEAM:ELECTRICAL field 3, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 3 {" + newObject.name(3) + "} below=" + out[3]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[3] = trimZeros(saveNumber);
        }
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

    // LOAD RANGE EQUIPMENT LIST
    void loadRangeEquipmentList()
    {
        // Plant eq type must be checked for "chiller:blast"
        copyUnchanged();
        for (int arg = 2; arg <= nFields; arg += 2) {
            if (!same(out[arg], "CHILLER:BLAST")) continue;
            out[arg] = "CHILLER:ELECTRIC";
            changed = true;
        }
        changed = true;
    }

    // LOW TEMP RADIANT SYSTEM:HYDRONIC
    void lowTempRadiantSystemHydronic()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[8], error);
        if (error) {
            severe("Invalid Number, LOW TEMP RADIANT SYSTEM:HYDRONIC field 8, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 8 {" + newObject.name(8) + "} value=" + out[8]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[8] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[13], error);
        if (error) {
            severe("Invalid Number, LOW TEMP RADIANT SYSTEM:HYDRONIC field 13, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 13 {" + newObject.name(13) + "} value=" + out[13]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[13] = trimZeros(saveNumber);
        }
    }

    // MATERIAL:WINDOWGAS
    void materialWindowgas()
    {
        if (same(in[2], "CUSTOM")) {
            severe("WindowGas object=Custom, arguments beyond thickness must be re-derived, Name=" + in[1]);
            writeLine(" !!! Cannot convert WindowGas, Name=" + in[1]);
            return skip();
        } else {
            nFields = 3;
        }
        copyFields();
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

    // PLANT LOOP
    void plantLoop()
    {
        out(1, 6) = in(1, 6);
        out[7] = in[8];
        out[8] = in[9];
        out[9] = "autosize";
        out(10, nFields) = in(10, nFields);
        if (same(out[18], "OVERLOADING")) {
            warning("Plant Loop - Overloading no longer allowed, changed to Sequential");
            writeLine("  ! Overloading no longer allowed, changed to Sequential");
            out[18] = "Sequential";
        }
        nFields = 18;
    }

    // PUMP:VARIABLE SPEED
    void pumpVariableSpeed()
    {
        copyFields();
        out[13] = newObject.defaultValue(13);
        out[14] = newObject.defaultValue(14);
        nFields = 14;
    }

    // RunPeriod
    void runPeriod()
    {
        copyFields();
        if (same(out[5], "<BLANK>")) out[5] = "UseWeatherFile";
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

    // SINGLE DUCT:PARALLEL PIU:REHEAT
    void singleDuctParallelPiuReheat()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[15], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:PARALLEL PIU:REHEAT field 15, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 15 {" + newObject.name(15) + "} value=" + out[15]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[15] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[16], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:PARALLEL PIU:REHEAT field 16, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 16 {" + newObject.name(16) + "} value=" + out[16]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[16] = trimZeros(saveNumber);
        }
    }

    // SINGLE DUCT:SERIES PIU:REHEAT
    void singleDuctSeriesPiuReheat()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[14], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:SERIES PIU:REHEAT field 14, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 14 {" + newObject.name(14) + "} value=" + out[14]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[14] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[15], error);
        if (error) {
            severe("Invalid Number, SINGLE DUCT:SERIES PIU:REHEAT field 15, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 15 {" + newObject.name(15) + "} value=" + out[15]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[15] = trimZeros(saveNumber);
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

    // SYSTEM SIZING
    void systemSizing()
    {
        out[1] = in[1];
        out(2, 7) = in(4, 9);
        addDefaults(8, 12);
        nFields = 12;
    }

    // UNIT HEATER
    void unitHeater()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[11], error);
        if (error) {
            severe("Invalid Number, Unit Heater field 11, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 11 {" + newObject.name(11) + "} value=" + out[11]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[11] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[12], error);
        if (error) {
            severe("Invalid Number, Unit Heater field 12, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 12 {" + newObject.name(12) + "} value=" + out[12]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[12] = trimZeros(saveNumber);
        }
    }

    // UNIT VENTILATOR
    void unitVentilator()
    {
        out(1, 14) = in(1, 14);
        out[15] = in[7];
        out(16, 17) = in(15, 16);
        bool error = false;
        float saveNumber = number(in[17], error);
        if (error) {
            severe("Invalid Number, Unit Ventilator field 18, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 18 {" + newObject.name(18) + "} value=" + in[17]);
            out[18] = in[17];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[18] = trimZeros(saveNumber);
        }
        saveNumber = number(in[18], error);
        if (error) {
            severe("Invalid Number, Unit Ventilator field 19, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 19 {" + newObject.name(19) + "} value=" + in[18]);
            out[19] = in[18];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[19] = trimZeros(saveNumber);
        }
        out(20, 23) = in(19, 22);
        saveNumber = number(in[23], error);
        if (error) {
            severe("Invalid Number, Unit Ventilator field 24, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 24 {" + newObject.name(24) + "} value=" + in[23]);
            out[24] = in[23];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[24] = trimZeros(saveNumber);
        }
        saveNumber = number(in[24], error);
        if (error) {
            severe("Invalid Number, Unit Ventilator field 25, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 25 {" + newObject.name(25) + "} value=" + in[24]);
            out[25] = in[24];
        } else {
            saveNumber = saveNumber * 0.001f;
            out[25] = trimZeros(saveNumber);
        }
        out(26, 27) = in(25, 26);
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

    // WATERHEATER:SIMPLE
    void waterheaterSimple()
    {
        copyFields();
        bool error = false;
        float saveNumber = number(out[4], error);
        if (error) {
            severe("Invalid Number, WATERHEATER:SIMPLE field 4, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 4 {" + newObject.name(4) + "} value=" + out[4]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[4] = trimZeros(saveNumber);
        }
        error = false;
        saveNumber = number(out[8], error);
        if (error) {
            severe("Invalid Number, WATERHEATER:SIMPLE field 8, Name=" + out[1]);
            writeLine("  ! Invalid Number, field 8 {" + newObject.name(8) + "} below=" + out[8]);
        } else {
            saveNumber = saveNumber * 0.001f;
            out[8] = trimZeros(saveNumber);
        }
    }

    // WINDOWSHADINGCONTROL
    void windowshadingcontrol()
    {
        copyFields();
        if (same("InteriorNonInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorNonInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("InteriorInsulatingShade", in[2])) out[2] = "InteriorShade";
        if (same("ExteriorInsulatingShade", in[2])) out[2] = "ExteriorShade";
        if (same("Schedule", in[4])) out[4] = "OnIfScheduleAllows";
        if (same("SolarOnWindow", in[4])) out[4] = "OnIfHighSolarOnWindow";
        if (same("HorizontalSolar", in[4])) out[4] = "OnIfHighHorizontalSolar";
        if (same("OutsideAirTemp", in[4])) out[4] = "OnIfHighOutsideAirTemp";
        if (same("ZoneAirTemp", in[4])) out[4] = "OnIfHighZoneAirTemp";
        if (same("ZoneCooling", in[4])) out[4] = "OnIfHighZoneCooling";
        if (same("Glare", in[4])) out[4] = "OnIfHighGlare";
        if (same("DaylightIlluminance", in[4])) out[4] = "MeetDaylightIlluminanceSetpoint";
    }

    // ZONE SIZING
    void zoneSizing()
    {
        out[1] = in[1];
        out(2, 5) = in(4, 7);
        addDefaults(6, 9);
        nFields = 9;
    }
};

} // namespace

std::unique_ptr<Transition> makeV1_0_0_to_V1_0_1() { return std::make_unique<V1_0_0_to_V1_0_1>(); }
