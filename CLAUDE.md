# CLAUDE.md

C++17 replacement for the 50 Fortran EnergyPlus `Transition-V…-to-V…` programs: one program converts `.idf`, `.imf`, `.rvi`
and `.mvi` files between any two versions from 1.0.0 to 27.1.0. Read `README.md` for the layout and `docs/rules.md` for the rules.

## Commands

    cmake -S . -B build/gcc -G "MinGW Makefiles"
    cmake --build build/gcc --target Transition -- -j 12       # a full build takes a few minutes
    python tests/run_tests.py build/gcc/Transition.exe         # all test files, and the rules against the schema
    python tests/issue_files/check.py build/gcc/Transition.exe # 62 files from users; they are not in git, see the README there
    build/gcc/Transition.exe x.idf --from 9.5 --to 9.6         # replaces x.idf, so use a copy
    build/gcc/Transition.exe x.idf --rules data/rules          # tries changed rules without building

For Visual Studio: `cmake -S . -B build/msvc`, then `cmake --build build/msvc --config Release`. Both compilers must build it
without warnings. There is no way to run one test; `tests/run_tests.py` runs them all.

## Where a change goes

- What changed in an object from one version to the next: `data/rules/<old> to <new>.json`. This is the complete list for the step.
- Changes that are awkward as data: `"custom": "functionName"` there, and that function in `src/transitions/V<old>_to_V<new>.cpp`,
  registered in the constructor with `custom("functionName", &This::functionName)`. The program stops if the two do not match.
  Use a function when the change needs other objects or arithmetic, regroups fields, nests conditions more than two deep, or
  would take more than about 60 lines of JSON.
- Renamed output variables and meters: `data/variables/*.csv`. Objects that contain such names are handled in `src/core`.
- Fields of the objects in each version: `data/schema.txt`. Do not edit it by hand to add a version; use `schema_tool import`.
- Adding a version: follow the steps in `README.md`.

Steps without functions have no `.cpp` file and are `nullptr` in `src/transitions/All.cpp`.

## Things to know

- **The output must stay the same as the Fortran programs'**, including their mistakes, unless a difference is intended. The
  intended differences and the mistakes that were kept are listed at the end of `README.md`; update that list when one changes.
- Do not use `--update` to make a failing test pass. Find out why the output changed first; the expected files were checked
  against the Fortran programs or against a version that was.
- After changing `src/core`, compare more than the tests do: build the `snapshot` target, run it on a list of files before and
  after, and compare the two outputs.
- Field numbers in a rule are positions at the moment the step runs, and steps run in order. `{old 3}` is a field of the old
  object, `{field 3}` of the new one.
- Keep the rule language small. A new kind of step needs `src/core/DataRules.cpp`, `docs/transition-rules.schema.json` and
  `docs/rules.md`; for one or two objects, write a function instead.
- Some arithmetic uses `float` on purpose, to get the same digits as the original. Do not change it to `double`.
- `Text` values are views into an arena that is cleared after each step (`arenaReset()`); do not keep them longer than that.
