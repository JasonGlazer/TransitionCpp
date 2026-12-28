# Transition (C++)

Converts EnergyPlus input files (`.idf`, `.imf`, `.rvi`, `.mvi`) to a newer version. One program does every step from
1.0.0 to 27.1.0, in memory, and needs no `Energy+.idd` or other files next to it.

This is an experiment: a replacement for the 50 Fortran `Transition-V…-to-V…` programs in `EnergyPlus/src/Transition`.

    Transition building.idf                 convert to the latest version
    Transition building.idf --to 9.6        ... or to another one
    Transition files.lst                    convert every file in a list
    Transition --help                       all options

`building.idf` is replaced. The result is also saved as `building.idfnew` and the original as `building.idfold`;
`Transition.audit` and `building.VCpErr` have the messages.

## Build

    cmake -S . -B build
    cmake --build build --config Release
    python tests/run_tests.py path/to/Transition

It needs a C++17 compiler; it was built with g++ 8.3 and Visual Studio 2022.

GitHub builds and tests every push on Windows, Linux and Mac (Intel) (`.github/workflows/build.yml`); the programs are under "Artifacts"
of each run on the Actions page. Pushing a tag such as `v0.1.0` also puts them in a draft release, to be checked and published
by hand.

## Where things are

| | |
|---|---|
| `data/rules/8.9.0 to 9.0.0.json` | **start here**: every object that changed between 8.9 and 9.0, one file for each step |
| `docs/rules.md` | how to read and write these files; the formal schema is next to it |
| `src/transitions/V8_9_0_to_V9_0_0.cpp` | the changes in that step that are easier to program; steps without any have no such file |
| `src/transitions/All.cpp` | the list of all steps |
| `src/transitions/PlantLoopConnection.*` | a change that three old versions share |
| `src/core/Transition.h` | what a function can use; read this before writing one |
| `src/core/DataRules.cpp` | carries out the `.json` rules |
| `src/core/` | reading and writing files, output variable names, messages |
| `data/schema.txt` | the fields of every object in every version, with their defaults, units and limits |
| `data/variables/9.0.0 to 9.1.0.csv` | the output variables and meters that were renamed |

The files in `data` are built into the program.

### A transition

Most changes are data:

```json
{"object": "AirTerminal:SingleDuct:SeriesPIU:Reheat", "changes": [{"remove": 9, "name": "Reheat Coil Air Inlet Node Name"}]},
{"object": "AIR PRIMARY LOOP", "rename": "AirLoopHVAC"},
{"object": "GroundHeatExchanger:System", "custom": "groundHeatExchangerSystem"}
```

The last one is a function in `src/transitions`, for a change that is easier to program:

```cpp
V9_5_0_to_V9_6_0() : Transition("9.5.0", "9.6.0")
{
    custom("groundHeatExchangerSystem", &This::groundHeatExchangerSystem);
}

void groundHeatExchangerSystem()
{
    out(1, 9) = in(1, 9);                       // fields 1 to 9 stay
    if (nFields > 9) {
        out(11, nFields + 1) = in(10, nFields); // the others move up
        if (in[9].empty()) out[10] = "UHFCALC";
        ++nFields;
    }
}
```

The program stops with a message if the list names a function that does not exist, or if nothing uses a function.

Objects that are not listed are copied. Renamed output variables are handled for all objects that have them, from the
`.csv` file. A function that depends on other objects looks them up with `idf`, or collects what it needs in `preprocess()`.

### Adding a version

1. `schema_tool import data/schema.txt 27.2.0 path/to/Energy+.idd`
2. Add `data/variables/27.1.0 to 27.2.0.csv` (it may have only the heading lines).
3. Add `data/rules/27.1.0 to 27.2.0.json` with the objects that changed. `--rules data/rules` tries it without building.
4. Add the step to `src/transitions/All.cpp`, with `nullptr` if there are no functions. Otherwise copy a short file from
   `src/transitions` and list the functions in it.
5. Add a file to `tests/cases` and run the tests with `--update`.

`schema_tool` is built with the program.

## Why it works this way

* **No IDD files at run time.** Reading a recent IDD takes about 45 ms, or 0.8 s for the 17 steps from 9.0 to 26.2.
  Compiling `schema.txt` into the program makes that free, and shows in a readable diff what changed between versions.
* **Text between the steps.** Each step reads the text that the step before it wrote, without the comments that name the fields.
  Leaving out those comments saves about 30%. Passing objects instead of text could save at most 0.4 s for the largest
  file tried (4.5 MB), but every step would then have to reproduce what reading does: defaults, limits and missing fields.

* **Data for most changes, functions for the rest.** People can read, write and check the `.json` rules without programming.
  They are not shorter than the functions were, and a rule with conditions inside conditions is harder to read as data, so
  those stayed functions. Reading the rules takes about 1 ms for 17 steps.

## Speed

Converting from 9.0 to 26.2, 17 steps, in seconds, all on the same PC:

| File | Fortran, as shipped | Fortran, improved | this program |
|---|---|---|---|
| 1ZoneUncontrolled | 133 | 25 | 0.02 |
| RefBldgLargeOfficeNew2004_Chicago | 399 | 27 | 0.07 |
| HospitalLowEnergy | 2677 | 128 | 0.54 |

The Fortran times are the average of 2 runs (2677 is a single run), the others the median of 15. About 0.01 s of each time is Windows starting the program.

## How it was checked

Each step was compared with the Fortran program (gfortran 8.3) on generated files that have nearly all objects, on random files, and,
from 8.1 on, on EnergyPlus example files. Nine example files were also converted from 9.0 to 26.2. `tests/cases` has a small part of
this.

The steps before 9.0 were also compared with the official programs from the EnergyPlus helpdesk ("IDF Version Updater"), on the
generated and random files. The objects are the same apart from the differences below. For the 16 files of users
from 8.5 to 8.9 (see below), every converted file up to 9.0 and its messages were the same.

Older real files were converted with the official programs too:

| Files | Number | Converted |
|---|---|---|
| Input files of versions 1.0 to 6.0, from the history of the old EnergyPlus repository | 5777 | one version step |
| Example files installed with 7.0 to 8.1 | 2126 | one version step |
| Example files installed with 8.2 to 8.4 | 1494 | one version step |
| 42 varied files of 1.0 to 6.0 and 65 of 7.0 and 8.1, chosen from these | 107 | every step up to 9.0 |

The objects and the messages are the same apart from the differences below. One file could not be compared for 1.2.3 to 1.3, because the
official program crashes on it. These files are not in this repository.

62 files that users attached to EnergyPlus issues, from version 8.5 to 26.1 and up to 18 MB, were converted to 26.2 one version at
a time with the original Fortran programs, 780 steps in all. Every converted file and its messages were the same. `tests/issue_files`
lists them.

## Differences from the Fortran programs

The output is the same except for spaces at the ends of lines and before a blank first value in tables of numbers, and:

* Negative numbers that round up to another digit, such as -99.999, are rounded correctly.
* 8.6 to 8.7: a duct U-value without a decimal point is read correctly. The original read 5 as 0.000005.
* A file without a Version object gets a comment with the real new version.
* With `diff`, a Version object is always shown as changed.
* If a file is already at the new version, its `.rvi` and `.mvi` files are left alone too.
* All warnings are in `Transition.audit`, also the ones that were shown only on the screen. There is no `audit.out`.
* `.rvi` and `.mvi` files are also copied to `.rvinew` and `.mvinew` by early versions that renamed no variables.
* 1.2.3 to 1.3: a file with both COMIS and ADS simulation is not converted. The original gave the same message, but left a stub file.
* 1.0.3 to 1.1: the warning about Sky Radiance Distribution is not written into the `diff` file.
* 2.1 to 2.2: for an invalid fan operating mode the original wrote a schedule value of 0 or 1 at random, from a variable that was not set.
* Messages for each file in a `.lst` are counted separately.
* It does not stop on some input that crashes the original. When the present Fortran source is compiled with gfortran, that includes
  every file for 1.2.3 to 1.3 and 2.2 to 3.0; the official programs for those steps work.
* Up to 6.0, renamed variables do not get a "caution" that only repeats the new name. The official programs do not write it either; the
  present Fortran source does, because commas at the ends of lines were lost from its lists of variables. The official
  25.1 to 25.2 has the same fault, and there the warnings are kept.

Compared with the official programs for the steps before 9.0, there are also these differences, which are the same in the present Fortran source:

* Calculated numbers can differ in the last digits, such as 0.00100000005 instead of 0.001 (up to 8.1, mostly 1.0 to 1.0.1).
* A fractional number of vertices is made a whole number: 3 instead of 3.0. The official 8.1 to 8.4 programs stop on 3.0.
* `Output:DebuggingData` is written with one field per line.
* When a surface has more vertices than its number of vertices says, the extra ones are left out.
* Corrections made in the Fortran source after the release: 8.1 to 8.2, the load distribution of `HVACTemplate` loops; 8.2 to 8.3, the
  last fields of `EvaporativeCooler:Direct:ResearchSpecial` and `EvaporativeCooler:Indirect:ResearchSpecial`, and the flow rate of
  `GroundHeatExchanger:Vertical`; 8.0 to 8.1, the low speed fan power of `CoolingTower:TwoSpeed` becomes `autocalculate` instead
  of `autosize`.
* Texts longer than 100 characters are kept. The official programs up to 8.3 to 8.4 cut them off, with a warning; the source now allows 500.

These problems of the original are **kept**, so that the results can be compared:

* 8.9 to 9.0: glazed doors lose their shading control, because the original looks for `GLAZEDOOR`.
  The fix is one line in `V8_9_0_to_V9_0_0.cpp`.
* An object with fewer fields than its minimum is left out of the new file if one of the missing fields is required, and so is
  an object with too many fields. Only `.VCpErr` tells.
* 1.0.1 to 1.1.1: every "load range based operation" becomes the heating type, also for cooling.

## License

BSD 3-Clause, see `LICENSE`. This program is based on the Fortran Transition programs of EnergyPlus but contains none of their
Fortran code. Its object definitions and lists of variables come from EnergyPlus files. The EnergyPlus license, a BSD license
with additional terms, is in `LICENSE-EnergyPlus.txt`. Include both files when you distribute the program.

This is not an official EnergyPlus product.
