// EnergyPlus 8.9.0 to 9.0.0
#include "../core/Transition.h"

namespace {

class V8_9_0_to_V9_0_0 final : public Transition
{
    using This = V8_9_0_to_V9_0_0;

public:
    V8_9_0_to_V9_0_0() : Transition("8.9.0", "9.0.0")
    {
        on("AirflowNetwork:Distribution:Component:OutdoorAirFlow", &This::airflowNetworkDistributionComponentOutdoorAirFlow);
        on("AirflowNetwork:Distribution:Component:ReliefAirFlow", &This::airflowNetworkDistributionComponentReliefAirFlow);
        on("Boiler:HotWater", &This::boilerHotWater);
        on("FenestrationSurface:Detailed", &This::fenestrationSurfaceDetailed);
        on("GlazedDoor", &This::glazedDoor);
        on("RunPeriod", &This::runPeriod);
        on("RunPeriod:CustomRange", &This::runPeriodCustomRange);
        on("Table:OneIndependentVariable", &This::tableOneIndependentVariable);
        on("Window", &This::window);
        on("WindowMaterial:ComplexShade", &This::windowMaterialComplexShade);
        on("WindowProperty:ShadingControl", &This::windowPropertyShadingControl);
    }

private:
    struct FenestrationSurf
    {
        Text fenSurfName;
        Text fenBaseSurfName;
        Text fenZoneName;
        Text fenShadeControlName;
    };
    struct ShadeControl
    {
        Text oldShadeControlName;
        int numZones = 0;
        List<Text> shadeControlZoneName;
        List<int> sequenceNum;
    };
    struct FieldFlagAndValue
    {
        bool wasSet = false;
        Text originalValue;
    };
    List<FenestrationSurf> fenSurf;
    List<ShadeControl> shadeControls;
    int totObjsWithShadeCtrl = 0;
    int totOldShadeControls = 0;

    void preprocess() override
    {
        // WindowProperty:ShadingControl objects were referred to by windows.  A WindowShadingControl is for one
        // zone and has a list of windows, so collect the windows with a shading control and find their zones.
        display("Processing IDF -- WindowShadingControl preprocessing . . .");
        struct
        {
            const char *type;
            int baseSurfaceField, shadingField;
        } const windowTypes[] = {{"FENESTRATIONSURFACE:DETAILED", 4, 6}, {"WINDOW", 3, 4}};
        // Known problem: glazed doors lose their shading control.  The original program looked for "GLAZEDOOR" by mistake, and
        // this one gives the same result.  To fix it, add {"GLAZEDDOOR", 3, 4} to the list above.
        for (auto const &w : windowTypes) {
            for (int i = 1; i <= idf.count(w.type); ++i) {
                FieldList const &fields = idf.item(w.type, i).alphas;
                if (!fields[w.shadingField].empty()) fenSurf.add({fields[1], fields[w.baseSurfaceField], "", fields[w.shadingField]});
            }
        }
        totObjsWithShadeCtrl = fenSurf.size();
        for (const char *type : {"BUILDINGSURFACE:DETAILED", "WALL:DETAILED", "ROOFCEILING:DETAILED", "FLOOR:DETAILED", "WALL:EXTERIOR",
                                 "WALL:ADIABATIC", "WALL:UNDERGROUND", "WALL:INTERZONE", "ROOF", "CEILING:ADIABATIC", "CEILING:INTERZONE",
                                 "FLOOR:GROUNDCONTACT", "FLOOR:ADIABATIC", "FLOOR:INTERZONE"}) {
            const int zoneField = same(type, "BUILDINGSURFACE:DETAILED") ? 4 : 3;
            for (int i = 1; i <= idf.count(type) && totObjsWithShadeCtrl > 0; ++i) {
                FieldList const &fields = idf.item(type, i).alphas;
                for (FenestrationSurf &window : fenSurf) {
                    if (same(window.fenBaseSurfName, fields[1])) window.fenZoneName = fields[zoneField];
                }
            }
        }

        // The zones of each shading control
        totOldShadeControls = idf.count("WINDOWPROPERTY:SHADINGCONTROL");
        for (int i = 1; i <= totOldShadeControls; ++i) {
            ShadeControl &control = shadeControls[i];
            control.oldShadeControlName = idf.item("WINDOWPROPERTY:SHADINGCONTROL", i).alphas[1];
            for (FenestrationSurf const &window : fenSurf) {
                if (!same(window.fenShadeControlName, control.oldShadeControlName)) continue;
                if (position(window.fenZoneName, control.shadeControlZoneName) == 0)
                    control.shadeControlZoneName[++control.numZones] = window.fenZoneName;
            }
        }
        // and their order in the zone.  (It should depend on the surfaces, not on the order of the shading controls.)
        for (int zone = 1; zone <= idf.count("ZONE"); ++zone) {
            int sequence = 0;
            for (ShadeControl &control : shadeControls) {
                int i = position(idf.item("ZONE", zone).alphas[1], control.shadeControlZoneName);
                if (i > 0) control.sequenceNum[i] = ++sequence;
            }
        }
        display("Processing IDF -- WindowShadingControl preprocessing complete.");
    }

    // AirflowNetwork:Distribution:Component:OutdoorAirFlow
    void airflowNetworkDistributionComponentOutdoorAirFlow()
    {
        out[1] = in[1];
        // Trusting that a previously working file only has one outdoor air mixer
        IdfObject &item = idf.item("OUTDOORAIR:MIXER", 1);
        out[2] = item.alphas[1]; // Outdoor Air Mixer Name
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // AirflowNetwork:Distribution:Component:ReliefAirFlow
    void airflowNetworkDistributionComponentReliefAirFlow()
    {
        out[1] = in[1];
        // Trusting that a previously working file only has one outdoor air mixer
        IdfObject &item = idf.item("OUTDOORAIR:MIXER", 1);
        out[2] = item.alphas[1]; // Outdoor Air Mixer Name
        out(3, nFields + 1) = in(2, nFields);
        ++nFields;
    }

    // Boiler:HotWater
    void boilerHotWater()
    {
        out(1, 6) = in(1, 6);
        out(7, nFields - 1) = in(8, nFields);
        --nFields;
    }

    // FenestrationSurface:Detailed
    void fenestrationSurfaceDetailed()
    {
        // Delete field 7 (A6) Shading Control Name
        out(1, 6) = in(1, 6);
        out(7, nFields - 1) = in(8, nFields);
        --nFields;
    }

    // GlazedDoor
    void glazedDoor()
    {
        // Delete field 4 (A4) Shading Control Name
        out(1, 3) = in(1, 3);
        out(4, nFields - 1) = in(5, nFields);
        --nFields;
    }

    // RunPeriod
    void runPeriod()
    {
        // spend some time mining out the state of the run period object
        FieldFlagAndValue runPeriodStartYear;
        runPeriodStartYear.wasSet = false;
        int beginYearNumber = 0;
        if (nFields >= 14) {
            if (!in[14].empty()) {
                runPeriodStartYear.wasSet = true;
                runPeriodStartYear.originalValue = in[14];
                bool error = false;
                beginYearNumber = static_cast<int>(number(in[14], error));
                if (error) severe("Invalid Number, RunPeriod=" + in[1] + ", field " + oldObject.name(14) + "=" + in[14]);
            }
        }
        FieldFlagAndValue runPeriodRepeated;
        runPeriodRepeated.wasSet = false;
        int repeatedCount = 0;
        if (nFields >= 12) {
            if (!in[12].empty()) {
                runPeriodRepeated.originalValue = in[12];
                bool error = false;
                repeatedCount = static_cast<int>(number(in[12], error));
                if (error) severe("Invalid Number, RunPeriod=" + in[1] + ", field " + oldObject.name(12) + "=" + in[12]);
                if (repeatedCount > 1) runPeriodRepeated.wasSet = true;
            }
        }
        // Now start writing some object data out
        // Name, BeginMonth and BeginDay are the same
        out(1, 3) = in(1, 3);
        // Start year is weird
        if (runPeriodStartYear.wasSet) {
            out[4] = roundDigits(beginYearNumber, 0);
        } else if (runPeriodRepeated.wasSet) {
            bool error = false;
            int beginMonthNumber = static_cast<int>(number(in[2], error));
            if (error) severe("Invalid Number, RunPeriod=" + in[1] + ", field " + oldObject.name(2) + "=" + in[2]);
            int beginDayNumber = static_cast<int>(number(in[3], error));
            if (error) severe("Invalid Number, RunPeriod=" + in[1] + ", field " + oldObject.name(3) + "=" + in[3]);
            if (!in[6].empty()) {
                beginYearNumber = findYearForWeekDay(beginMonthNumber, beginDayNumber, in[6]);
            } else {
                beginYearNumber = findYearForWeekDay(beginMonthNumber, beginDayNumber, "SUNDAY");
            }
            out[4] = roundDigits(beginYearNumber, 0);
        } else {
            out[4] = "";
        }
        // End month and End day or month are the same, just need to shift one field
        out(5, 6) = in(4, 5);
        // End year is weird
        if (runPeriodRepeated.wasSet) {
            // What if start year turns out to be blank above?
            if (out[4].empty()) {
                out[7] = "";
            } else {
                // RepeatedCount was set earlier
                int endYearNumber = beginYearNumber + repeatedCount;
                out[7] = roundDigits(endYearNumber, 0);
                bool error = false;
                int endMonthNumber = static_cast<int>(number(in[4], error));
                if (error) severe("Invalid Number, RunPeriod=" + in[1] + ", field " + oldObject.name(4) + "=" + in[4]);
                int endDayNumber = static_cast<int>(number(in[5], error));
                if (error) severe("Invalid Number, RunPeriod=" + in[1] + ", field " + oldObject.name(5) + "=" + in[5]);
                if (endMonthNumber == 2 && endDayNumber == 29) {
                    // We should have a leap year end year
                    if (!isYearNumberALeapYear(endYearNumber)) {
                        // Warning about bad end year/end date combination
                        out[6] = "28";
                    }
                }
            }
        } else {
            out[7] = "";
        }
        // Start day of week is also weird
        if (runPeriodStartYear.wasSet) {
            // Throw warning saying the start of the week has been specified by the year
            out[8] = ""; // But why is this field even staying?
        } else {
            if (same(in[6], "USEWEATHERFILE")) {
                warning("Run period start day of week USEWEATHERFILE option has been removed, start week day is set by the input start date.");
                out[8] = "";
            } else {
                // Copy it over unchanged?
                out[8] = in[6];
            }
        }
        // Remaining fields are mostly straightforward
        out[9] = in[7];   // Use Weather File Holidays
        out[10] = in[8];  // Use Weather File DST
        out[11] = in[9];  // Apply Weekend Holiday Rule
        out[12] = in[10]; // Use Weather File Rain
        out[13] = in[11]; // Use Weather File Snow
        // in[12]: Eliminate number of times to repeat runperiod
        if (in[13] == "YES") {
            // Issue warning about incrementing day of week on repeat...
        }
        // in[14]: Start year moved to above
        out[14] = ""; // new Treat weather as actual field?
        nFields = 14;
    }

    // RunPeriod:CustomRange
    void runPeriodCustomRange()
    {
        // Just change the type to RunPeriod and copy all of the arguments
        become("RunPeriod");
        copyFields();
        if (same(out[8], "USEWEATHERFILE")) {
            warning("Run period start day of week USEWEATHERFILE option has been removed, start week day is set by the input start date.");
            out[8] = "";
        }
        write();
        written();
    }

    // Table:OneIndependentVariable
    void tableOneIndependentVariable()
    {
        copyUnchanged();
        if (same(in[2], "EXPONENT")) {
            out[2] = "";
            changed = true;
        }
    }

    // Window
    void window()
    {
        // Delete field 4 (A4) Shading Control Name
        out(1, 3) = in(1, 3);
        out(4, nFields - 1) = in(5, nFields);
        --nFields;
    }

    // WindowMaterial:ComplexShade
    void windowMaterialComplexShade()
    {
        copyUnchanged();
        if (same(in[2], "VENETIAN")) {
            out[2] = "VenetianHorizontal";
            changed = true;
        }
    }

    // WindowProperty:ShadingControl
    void windowPropertyShadingControl()
    {
        changed = false;
        // lots of stuff . . . for transition, make a separate new WindowShadingControl object for each zone it is used in
        become("WindowShadingControl");
        out(4, nFields + 2) = in(2, nFields);
        if (nFields < 12) out(nFields + 3, 14) = "";
        nFields = 14;
        for (int shadeCtrlNum = 1; shadeCtrlNum <= totOldShadeControls; ++shadeCtrlNum) {
            if (!same(shadeControls[shadeCtrlNum].oldShadeControlName, in[1])) continue;
            if (shadeControls[shadeCtrlNum].numZones > 0) {
                for (int newZoneNum = 1; newZoneNum <= shadeControls[shadeCtrlNum].numZones; ++newZoneNum) {
                    out[1] = in[1] + "-" + shadeControls[shadeCtrlNum].shadeControlZoneName[newZoneNum];
                    out[2] = shadeControls[shadeCtrlNum].shadeControlZoneName[newZoneNum];        // Zone Name
                    out[3] = roundDigits(shadeControls[shadeCtrlNum].sequenceNum[newZoneNum], 0); // Shading Control Sequence Number
                    out[15] = "";                                                                 // Daylighting Control Name
                    if (same("SwitchableGlazing", in[2]) && same("MeetDaylightIlluminanceSetpoint", in[4])) {
                        out[16] = "Group"; // Multiple Surface Control Type
                    } else {
                        out[16] = "Sequential"; // Multiple Surface Control Type
                    }
                    nFields = 16;
                    // Find matching Daylighting control object, if any
                    for (int daylightNum = 1; daylightNum <= idf.count("DAYLIGHTING:CONTROLS"); ++daylightNum) {
                        IdfObject &item = idf.item("DAYLIGHTING:CONTROLS", daylightNum);
                        if (!same(shadeControls[shadeCtrlNum].shadeControlZoneName[newZoneNum], item.alphas[2])) continue;
                        out[15] = item.alphas[1]; // Daylighting Control Name
                        break;
                    }
                    // Add surface fields
                    for (int surfNum = 1; surfNum <= totObjsWithShadeCtrl; ++surfNum) {
                        if (!same(fenSurf[surfNum].fenShadeControlName, in[1])) continue;
                        if (!same(fenSurf[surfNum].fenZoneName, shadeControls[shadeCtrlNum].shadeControlZoneName[newZoneNum])) continue;
                        ++nFields;
                        out[nFields] = fenSurf[surfNum].fenSurfName;
                    }
                    changed = true;
                    // Write new shading control object for this combination of old shading control plus zone
                    write();
                    written();
                }
            } else {
                // This control was unused, so don't write it, because a zone name is required, throw a warning
                warning("WindowProperty:ShadingControl=\"\"" + in[1] + "\" was not used by any surfaces, so it has not been written to the new idf.");
                changed = true;
                written();
            }
            break;
        }
    }

    static int weekday(std::string_view day) // Sunday is 1; 0 if it is something else
    {
        static const char *const starts[] = {"SU", "M", "TU", "W", "TH", "F", "SA"};
        for (int i = 0; i < 7; ++i)
            if (sameStart(day, starts[i])) return i + 1;
        return 0;
    }

    // Years that start on Sunday, Monday, ... and the default for other names.
    static int getYearFromStartDayString(std::string_view day)
    {
        static const int years[] = {2018, 2017, 2007, 2013, 2014, 2015, 2010, 2011};
        return years[weekday(day)];
    }
    static int getLeapYearFromStartDayString(std::string_view day)
    {
        static const int years[] = {2016, 2012, 1996, 2008, 1992, 2004, 2016, 2000};
        return years[weekday(day)];
    }

    // A year in which a date is on a certain day of the week.
    int findYearForWeekDay(int month, int day, std::string_view dayOfWeek)
    {
        static const int years[] = {2013, 2014, 2015, 2010, 2011, 2017, 2007, 2013, 2014, 2015, 2010, 2011, 2017};
        static const int leapYears[] = {2008, 1992, 2004, 2016, 2000, 2012, 1996, 2008, 1992, 2004, 2016, 2000, 2012};
        static const int daysBefore[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
        if (month < 1 || month > 12) return years[5];
        bool leapYear = month == 2 && day == 29;
        int ordinal = daysBefore[month - 1] + day + (leapYear && month > 2 ? 1 : 0);
        return (leapYear ? leapYears : years)[weekday(dayOfWeek) - ordinal % 7 + 5];
    }

    static bool isYearNumberALeapYear(int year) { return year % 4 == 0 && year % 1000 == 0; } // as in the original program
};

} // namespace

std::unique_ptr<Transition> makeV8_9_0_to_V9_0_0() { return std::make_unique<V8_9_0_to_V9_0_0>(); }
