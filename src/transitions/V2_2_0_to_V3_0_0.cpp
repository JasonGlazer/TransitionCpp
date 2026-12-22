// EnergyPlus 2.2.0 to 3.0.0
#include "../core/Transition.h"
#include "../core/EmbeddedFiles.h"
#include "PlantLoopConnection.h"

namespace {

class V2_2_0_to_V3_0_0 final : public PlantLoopConnectionTransition
{
    using This = V2_2_0_to_V3_0_0;

public:
    V2_2_0_to_V3_0_0() : PlantLoopConnectionTransition("2.2.0", "3.0.0")
    {
        custom("compactHvacSystemUnitary", &This::compactHvacSystemUnitary);
        custom("compactHvacSystemVav", &This::compactHvacSystemVav);
        custom("controllerOutsideAir", &This::controllerOutsideAir);
        custom("electricLoadCenterDistribution", &This::electricLoadCenterDistribution);
        custom("generatorPvEquivalentOneDiode", &This::generatorPvEquivalentOneDiode);
        custom("generatorPvSandia", &This::generatorPvSandia);
        custom("generatorPvSimple", &This::generatorPvSimple);
        custom("plantSizing", &This::plantSizing);
        custom("reportMeter", &This::reportMeter);
        custom("reportVariable", &This::reportVariable);
        custom("reportTableMonthly", &This::reportTableMonthly);
        custom("reportTableTimeBins", &This::reportTableTimeBins);

    }

private:
    std::unordered_map<std::string, std::string> names; // see renamedObject

    void preprocess() override
    {
        Names names = namesBefore30;
        names.messageObject = namesFrom30.messageObject;
        replacePlantLoopConnections(names);
    }

    // COMPACT HVAC:SYSTEM:UNITARY
    void compactHvacSystemUnitary()
    {
        become("HVACTemplate:System:Unitary");
        copyFields();
        if (same("Single-speed DX", in[10])) out[10] = "SingleSpeedDX";
        if (same(in[23], "Return air temperature")) {
            out[23] = "DifferentialDryBulb";
        } else if (same(in[23], "Return air enthalpy")) {
            out[23] = "DifferentialEnthalpy";
        } else if (same(in[23], "Return air temperature and enthalpy")) {
            out[23] = "DifferentialDryBulbAndEnthalpy";
        } else if (same(in[23], "None")) {
            out[23] = "NoEconomizer";
        } else {
            out[23] = "NoEconomizer";
        }
        if (same("NO LOCKOUT", in[24])) out[24] = "NoLockout";
        if (same("LOCKOUT WITH HEATING", in[24])) out[24] = "LockoutWithHeating";
        if (same("LOCKOUT WITH COMPRESSOR", in[24])) out[24] = "LockoutWithCompressor";
        if (same("Blow Through", in[30])) out[30] = "BlowThrough";
        if (same("Draw Through", in[30])) out[30] = "DrawThrough";
        if (same("Stay Off", in[31])) out[31] = "StayOff";
        if (same("Cycle On Any", in[31])) out[31] = "CycleOnAny";
        if (same("Cycle On Control Zone", in[31])) out[31] = "CycleOnControlZone";
        if (same("Cool-Reheat Heating Coil", in[36])) out[36] = "CoolReheatHeatingCoil";
        if (same("Cool-Reheat Desuperheater", in[36])) out[36] = "CoolReheatDesuperheater";
        if (same("Electric Steam", in[39])) out[39] = "ElectricSteam";
    }

    // COMPACT HVAC:SYSTEM:VAV
    void compactHvacSystemVav()
    {
        become("HVACTemplate:System:VAV");
        copyFields();
        if (same("Chilled Water", in[9])) out[9] = "ChilledWater";
        if (same("Chilled Water Detailed Flat Model", in[9])) out[9] = "ChilledWaterDetailedFlatModel";
        if (same("Hot Water", in[13])) out[13] = "HotWater";
        if (same("FIXED MINIMUM", in[27])) out[27] = "FixedMinimum";
        if (same("PROPORTIONAL MINIMUM", in[27])) out[27] = "ProportionalMinimum";
        if (same(in[29], "Return air temperature")) {
            out[29] = "DifferentialDryBulb";
        } else if (same(in[29], "Return air enthalpy")) {
            out[29] = "DifferentialEnthalpy";
        } else if (same(in[29], "Return air temperature and enthalpy")) {
            out[29] = "DifferentialDryBulbAndEnthalpy";
        } else if (same(in[29], "None")) {
            out[29] = "NoEconomizer";
        } else {
            out[29] = "NoEconomizer";
        }
        if (same("NO LOCKOUT", in[30])) out[30] = "NoLockout";
        if (same("Draw Through", in[36])) out[36] = "DrawThrough";
        if (same("Blow Through", in[36])) out[36] = "BlowThrough";
        if (same("Inlet Vane Dampers", in[37])) out[37] = "InletVaneDampers";
        if (same("Outlet Dampers", in[37])) out[37] = "OutletDampers";
        if (same("Variable Speed Motor", in[37])) out[37] = "VariableSpeedMotor";
        if (same("ASHRAE 90.1-2004 Appendix G", in[37])) out[37] = "ASHRAE90.1-2004AppendixG";
        if (same("Stay Off", in[38])) out[38] = "StayOff";
        if (same("Cycle On Any", in[38])) out[38] = "CycleOnAny";
        if (same("Cycle On Control Zone", in[38])) out[38] = "CycleOnControlZone";
        if (same("Cycle On Any - Zone Fans Only", in[38])) out[38] = "CycleOnAnyZoneFansOnly";
        if (same("Outdoor Air Temperature Reset", in[43])) out[43] = "OutdoorAirTemperatureReset";
        if (same("Outdoor Air Temperature Reset", in[44])) out[44] = "OutdoorAirTemperatureReset";
        if (same("Cool-Reheat", in[45])) out[45] = "CoolReheat";
        if (same("Electric Steam", in[48])) out[48] = "ElectricSteam";
    }

    // CONTROLLER:OUTSIDE AIR
    void controllerOutsideAir()
    {
        become("Controller:OutdoorAir");
        out[1] = in[1];
        out[2] = in[16];
        out[3] = in[17];
        out[4] = in[7];
        out[5] = in[8];
        out[6] = in[9];
        out[7] = in[10];
        if (!same(in[2], "No Economizer")) {
            if (in[15].empty()) {
                if (same(in[3], "Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulb";
                } else if (same(in[4], "Return Air Enthalpy Limit") && same(in[3], "No Return Air Temp Limit")) {
                    out[8] = "DifferentialEnthalpy";
                } else if (same(in[3], "Return Air Temp Limit") && same(in[4], "Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulbAndEnthalpy";
                } else if (same(in[3], "No Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    if (!in[11].empty() && !in[13].empty() && in[14].empty()) {
                        out[8] = "FixedDryBulb";
                    } else if (in[11].empty() && !in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedEnthalpy";
                    } else if (!in[11].empty() && !in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedDewPointAndDryBulb";
                    } else if (!in[11].empty() && in[13].empty() && in[14].empty()) {
                        out[8] = "FixedDryBulb";
                    } else if (in[11].empty() && !in[13].empty() && in[14].empty()) {
                        out[8] = "FixedEnthalpy";
                    } else if (!in[11].empty() && in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedDewPointAndDryBulb";
                    } else if (in[11].empty() && in[13].empty() && !in[14].empty()) {
                        out[8] = "FixedDewPointAndDryBulb";
                    } else if (in[11].empty() && in[13].empty() && in[14].empty()) {
                        out[8] = "NoEconomizer";
                    }
                }
            } else if (!in[15].empty()) {
                if (same(in[3], "Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulb";
                } else if (same(in[4], "Return Air Enthalpy Limit") && same(in[3], "No Return Air Temp Limit")) {
                    out[8] = "DifferentialEnthalpy";
                } else if (same(in[3], "Return Air Temp Limit") && same(in[4], "Return Air Enthalpy Limit")) {
                    out[8] = "DifferentialDryBulbAndEnthalpy";
                } else if (same(in[3], "No Return Air Temp Limit") && same(in[4], "No Return Air Enthalpy Limit")) {
                    out[8] = "ElectronicEnthalpy";
                }
            } else {
                out[8] = "NoEconomizer";
            }
        } else {
            out[8] = "NoEconomizer";
        }
        if (same(in[2], "Bypass")) {
            out[9] = "MinimumFlowWithBypass";
        } else {
            out[9] = "ModulateFlow";
        }
        out[10] = in[11];
        out(11, 13) = in(13, 15);
        out[14] = in[12];
        out(15, 16) = in(5, 6);
        if (same("NO LOCKOUT", out[15])) out[15] = "NoLockout";
        if (same("LOCKOUT WITH HEATING", out[15])) out[15] = "LockoutWithHeating";
        if (same("LOCKOUT WITH COMPRESSOR", out[15])) out[15] = "LockoutWithCompressor";
        if (same("FIXED MINIMUM", out[16])) out[16] = "FixedMinimum";
        if (same("PROPORTIONAL MINIMUM", out[16])) out[16] = "ProportionalMinimum";
        out[17] = in[18];
        out(18, 19) = "";
        out(20, 25) = in(19, 24);
        if (same("YES", out[22])) out[22] = "Yes";
        if (same("NO", out[22])) out[22] = "No";
        for (nFields = 25; nFields >= 1; --nFields) {
            if (!out[nFields].empty()) break;
        }
    }

    // ELECTRIC LOAD CENTER:DISTRIBUTION
    void electricLoadCenterDistribution()
    {
        become("ElectricLoadCenter:Distribution");
        out(1, 2) = in(1, 2);
        if (same(in[3], "BASELOAD")) {
            out[3] = "Baseload";
        } else if (same(in[3], "DEMAND LIMIT")) {
            out[3] = "DemandLimit";
        } else if (same(in[3], "TRACK ELECTRICAL")) {
            out[3] = "TrackElectrical";
        } else if (same(in[3], "TRACK SCHEDULE")) {
            out[3] = "TrackSchedule";
        } else if (same(in[3], "TRACK METER")) {
            out[3] = "TrackMeter";
        } else if (same(in[3], "FOLLOW THERMAL")) {
            out[3] = "FollowThermal";
        } else if (same(in[3], "FOLLOW THERMAL LIMIT ELECTRICAL")) {
            out[3] = "FollowThermalLimitElectrical";
        } else {
            out[3] = in[3];
            writeLine("Output:PreprocessorMessage," + title() + ",Warning,");
            writeLine("ELECTRIC LOAD CENTER:DISTRIBUTION/ElectricLoadCenter:Distribution - ,");
            writeLine("Illegal Generator Operation Scheme Type specified=,");
            writeLine(in[3] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out(4, 6) = in(4, 6);
        int totGenCount = 0;
        int totPVCount = 0;
        for (int inNum = 1; inNum <= idf.size(); ++inNum) {
            if (same(idf[inNum].name, "ELECTRIC LOAD CENTER:GENERATORS")) {
                if (same(idf[inNum].alphas[1], in[2])) {
                    for (int inNum2 = 3; inNum2 <= idf[inNum].alphas.size(); inNum2 += 3) {
                        ++totGenCount;
                        if (find(upper(idf[inNum].alphas[inNum2]), "PV") > 0) ++totPVCount;
                    }
                    break;
                }
            }
        }
        if (totGenCount == totPVCount) {
            out[7] = "DirectCurrentWithInverter";
        } else if (totPVCount == 0) {
            out[7] = "AlternatingCurrent";
        } else {
            out[7] = "MixedPVandOtherInGenerators";
            writeLine("Output:PreprocessorMessage," + title() +
                      ",Severe,ELECTRIC LOAD CENTER:DISTRIBUTION - Mixed PV and other Generators specified=" + in[2] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        if (out[7] == "DirectCurrentWithInverter") {
            // add inverter object
            nFields = 8;
            out[8] = sub(in[1], 1, std::min(in[1].size(), 90)) + " Inverter"; // From original electric center object
            write("ElectricLoadCenter:Distribution", nFields, out, newObject);
            newObject = definition("ElectricLoadCenter:Inverter:Simple");
            out[1] = sub(in[1], 1, std::min(in[1].size(), 90)) + " Inverter"; // From original electric center object
            out[2] = out[1] + " always on";
            out(3, 4) = " ";
            float avePV = 0.0f;
            totPVCount = 0;
            for (int inNum = 1; inNum <= idf.size(); ++inNum) {
                if (same(idf[inNum].name, "ELECTRIC LOAD CENTER:GENERATORS")) {
                    if (same(idf[inNum].alphas[1], in[2])) {
                        for (int inNum2 = 3; inNum2 <= idf[inNum].alphas.size(); inNum2 += 3) {
                            if (find(upper(idf[inNum].alphas[inNum2]), "PV") > 0) {
                                if (same(idf[inNum].alphas[inNum2], "GENERATOR:PV:SIMPLE") ||
                                    same(idf[inNum].alphas[inNum2], "GENERATOR:PV:EQUIVALENT ONE-DIODE") ||
                                    same(idf[inNum].alphas[inNum2], "GENERATOR:PV:SANDIA")) {
                                    ++totPVCount;
                                    for (int inNum3 = 1; inNum3 <= idf.size(); ++inNum3) {
                                        if (same(idf[inNum3].name, "GENERATOR:PV:SIMPLE")) {
                                            if (!same(idf[inNum3].alphas[1], idf[inNum].alphas[inNum2 - 1])) continue;
                                            avePV += number(idf[inNum3].numbers[2]);
                                            break;
                                        }
                                        if (same(idf[inNum3].name, "GENERATOR:PV:EQUIVALENT ONE-DIODE")) {
                                            if (!same(idf[inNum3].alphas[1], idf[inNum].alphas[inNum2 - 1])) continue;
                                            avePV += number(idf[inNum3].numbers[21]);
                                            break;
                                        }
                                        if (same(idf[inNum3].name, "GENERATOR:PV:SANDIA")) {
                                            if (!same(idf[inNum3].alphas[1], idf[inNum].alphas[inNum2 - 1])) continue;
                                            avePV += number(idf[inNum3].numbers[3]);
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            }
            if (totPVCount > 0) {
                avePV = avePV / static_cast<float>(totPVCount);
            } else {
                avePV = 0.0f;
            }
            out[5] = fixed(avePV, 20, 3);
            out[5] = ltrim(out[5]);
            nFields = 5;
            write("ElectricLoadCenter:Inverter:Simple", nFields, out, newObject);
            // now availability schedule
            newObject = definition("Schedule:Compact");
            out[1] = out[2];
            out[2] = "Any Number";
            out[3] = "Through: 12/31";
            out[4] = "For: AllDays";
            out[5] = "Until: 24:00";
            out[6] = "1";
            nFields = 6;
            write("Schedule:Compact", nFields, out, newObject);
        } else {
            nFields = 7;
            write("ElectricLoadCenter:Distribution", nFields, out, newObject);
        }
        written();
    }

    // GENERATOR:PV:EQUIVALENT ONE-DIODE
    void generatorPvEquivalentOneDiode()
    {
        become("Generator:Photovoltaic");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = "PhotovoltaicPerformance:EquivalentOne-Diode";
        out[4] = in[1] + " Performance";
        if (same(in[4], "DECOUPLED NOCT CONDITIONS")) {
            out[5] = "Decoupled";
        } else if (same(in[4], "DECOUPLED ULLEBERG DYNAMIC")) {
            out[5] = "DecoupledUllebergDynamic";
        } else if (same(in[4], "INTEGRATED SURFACE OUTSIDE FACE")) {
            out[5] = "IntegratedSurfaceOutsideFace";
        } else if (same(in[4], "INTEGRATED TRANSPIRED COLLECTOR")) {
            out[5] = "IntegratedTranspiredCollector";
        } else if (same(in[4], "INTEGRATED EXTERIOR VENTED CAVITY")) {
            out[5] = "IntegratedExteriorVentedCavity";
        } else {
            out[5] = in[4];
            writeLine("Output:PreprocessorMessage," + title() + ",Severe,");
            writeLine("GENERATOR:PV:EQUIVALENT ONE-DIODE/Generator:Photovoltaic - ");
            writeLine("invalid Integration and Cell Temperature Mode=,");
            writeLine(in[4] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out[6] = in[6];
        out[7] = in[7];
        nFields = 7;
        write();
        newObject = definition("PhotovoltaicPerformance:EquivalentOne-Diode");
        out[1] = in[1] + " Performance";
        if (number(in[11]) > 100000.0f) {
            out[2] = "CrystallineSilicon";
        } else {
            out[2] = "AmorphousSilicon";
        }
        out[3] = in[5];
        out(4, 20) = in(8, 24);
        nFields = 20;
        write("PhotovoltaicPerformance:EquivalentOne-Diode", nFields, out, newObject);
        written();
    }

    // GENERATOR:PV:SANDIA
    void generatorPvSandia()
    {
        become("Generator:Photovoltaic");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = "PhotovoltaicPerformance:Sandia";
        out[4] = in[4];
        if (same(in[5], "SANDIA RACK")) {
            out[5] = "Decoupled";
        } else if (same(in[5], "EPLUS INTEGRATED")) {
            out[5] = "IntegratedSurfaceOutsideFace";
        } else if (same(in[5], "INTEGRATED TRANSPIRED COLLECTOR")) {
            out[5] = "IntegratedTranspiredCollector";
        } else if (same(in[5], "INTEGRATED EXTERIOR VENTED CAVITY")) {
            out[5] = "IntegratedExteriorVentedCavity";
        } else {
            out[5] = in[4];
            writeLine("Output:PreprocessorMessage," + title() + ",Severe,");
            writeLine("GENERATOR:PV:SANDIA/Generator:Photovoltaic - ");
            writeLine("invalid Simulation Temperature modeling Mode=,");
            writeLine(in[5] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out[6] = in[7];
        out[7] = in[6];
        nFields = 7;
    }

    // GENERATOR:PV:SIMPLE
    void generatorPvSimple()
    {
        become("Generator:Photovoltaic");
        out[1] = in[1];
        out[2] = in[3];
        out[3] = "PhotovoltaicPerformance:Simple";
        out[4] = in[1] + " Performance";
        if (same(in[6], "DECOUPLED")) {
            out[5] = "Decoupled";
        } else if (same(in[6], "INTEGRATED")) {
            out[5] = "IntegratedSurfaceOutsideFace";
        } else if (same(in[6], "INTEGRATED TRANSPIRED COLLECTOR")) {
            out[5] = "IntegratedTranspiredCollector";
        } else if (same(in[6], "INTEGRATED EXTERIOR VENTED CAVITY")) {
            out[5] = "IntegratedExteriorVentedCavity";
        } else {
            out[5] = in[6];
            writeLine("Output:PreprocessorMessage," + title() + ",Severe,");
            writeLine("GENERATOR:PV:SIMPLE/Generator:Photovoltaic - ");
            writeLine("invalid HeatTransfer Surface Integration Mode=,");
            writeLine(in[6] + ",");
            writeLine("Unit=" + in[1] + ";");
        }
        out(6, 7) = "1.0";
        nFields = 7;
        write();
        newObject = definition("PhotovoltaicPerformance:Simple");
        out[1] = in[1] + " Performance";
        out[2] = in[4];
        if (same(in[7], "FIXED")) {
            out[3] = "Fixed";
        } else if (same(in[7], "SCHEDULED")) {
            out[3] = "Scheduled";
        } else {
            out[3] = in[7];
        }
        out[4] = in[8];
        out[5] = in[9];
        nFields = 5;
        write("PhotovoltaicPerformance:Simple", nFields, out, newObject);
        written();
    }

    // PLANT SIZING
    void plantSizing()
    {
        become("Sizing:Plant");
        copyFields();
        if (same("heating", in[2])) out[2] = "Heating";
        if (same("cooling", in[2])) out[2] = "Cooling";
        if (same("condenser", in[2])) out[2] = "Condenser";
        if (same(out[2], "Heating")) {
            for (int inNum = 1; inNum <= idf.size(); ++inNum) {
                if (same(idf[inNum].name, "PLANT LOOP")) {
                    if (same(idf[inNum].alphas[1], out[1])) {
                        if (same(idf[inNum].alphas[2], "Steam")) out[2] = "Steam";
                        break;
                    }
                }
            }
        }
    }

    // Report Meter
    // Report MeterFileOnly
    // Report Cumulative Meter
    // Report Cumulative MeterFileOnly
    void reportMeter()
    {
        if (same(objectName, "REPORT METER")) become("Output:Meter");
        else if (same(objectName, "REPORT METERFILEONLY")) become("Output:Meter:MeterFileOnly");
        else if (same(objectName, "REPORT CUMULATIVE METER")) become("Output:Meter:Cumulative");
        else become("Output:Meter:Cumulative:MeterFileOnly");
        copyFields();
        for (const char *word : {"Timestep", "Hourly", "Daily", "Monthly", "RunPeriod", "Environment", "Annual"}) {
            if (same(in[2], word)) out[2] = std::string(word);
        }
        if (!updateOutputName(1, Output::Meter)) skip();
    }

    // Report Variable
    void reportVariable()
    {
        become("Output:Variable");
        copyFields();
        for (const char *word : {"Detailed", "Timestep", "Hourly", "Daily", "Monthly", "RunPeriod", "Environment", "Annual"}) {
            if (same(in[3], word)) out[3] = std::string(word);
        }
        if (out[1].empty()) out[1] = "*";
        if (!updateOutputName(2, Output::Variable)) skip();
    }

    // Report:Table:Monthly
    void reportTableMonthly()
    {
        become("Output:Table:Monthly");
        copyFields();
        updateOutputNames(Table::Monthly, 3);
        for (int i = 4; i <= nFields; i += 2) {
            if (same(in[i], "ValueWhenMaxMin")) out[i] = "ValueWhenMaximumOrMinimum";
        }
        changed = true;
    }

    // Report:Table:TimeBins
    void reportTableTimeBins()
    {
        become("Output:Table:TimeBins");
        copyFields();
        if (out[1].empty()) out[1] = "*";
        if (!updateOutputName(2, Output::TimeBin)) skip();
    }

    // The new name of an object type that is mentioned in a field.
    Text renamedObject(Text const &oldName)
    {
        if (names.empty()) {
            // first line: number of names; then old and new name with a tab between them
            std::string_view file = embeddedFile("3.0.0 object names.txt");
            for (size_t start = file.find('\n') + 1, end; start < file.size(); start = end + 1) {
                end = std::min(file.find('\n', start), file.size());
                std::string_view line = file.substr(start, end - start);
                if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
                size_t tab = line.find('\t');
                if (tab != std::string_view::npos) names.emplace(upper(rtrim(line.substr(0, tab))), rtrim(ltrim(line.substr(tab + 1))));
            }
        }
        auto it = names.find(upper(oldName));
        return it == names.end() ? oldName : Text(it->second);
    }
};

} // namespace

std::unique_ptr<Transition> makeV2_2_0_to_V3_0_0() { return std::make_unique<V2_2_0_to_V3_0_0>(); }
