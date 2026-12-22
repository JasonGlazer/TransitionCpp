# Describing transitions as data

`data/rules/<old> to <new>.json` describes what changes in each object, one file per version step.
`transition-rules.schema.json` is the formal schema. This is an experiment: the program uses the functions in
`src/transitions` unless it is started with `--rules data/rules`.

## A rule

    {"object": "InternalMass", "changes": [{"insert": 4, "name": "Space or SpaceList Name", "value": ""}]}

- `object`: one object, or a list of objects that all change in the same way.
- `changes`: steps, done in order. The first member says what to do. A field number is the position at the moment
  the step runs, so when working from left to right it is the position in the new version.
- `name`: the name of the field, for the reader. The program ignores it.
- `rename`, `delete`: a new name for the object, or leave it out.
- `create`: other objects to write as well. `cases`: different rules for different conditions.
- `custom`: the change is made by this C++ function.

| Step | Example |
|---|---|
| insert, remove | `{"insert": 4, "value": ""}`, `{"remove": 10}` |
| replace values | `{"replace": 2, "values": {"": "20.0"}}` (`""` is a blank field) |
| set | `{"set": 1, "value": "{old 1}_DaylCtrl"}` |
| condition | `{"when": {"field": 2, "is": "Water"}, "then": [...], "else": [...]}` |
| repeated groups | `{"forEach": {"from": 5, "every": 3}, "do": [{"replace": "+0", "values": {...}}]}` |

`{old 3}` is a field of the old object, `{field 3}` of the new one, `{default 3}` its default value.
The schema describes all steps and conditions.

## What stays code

Objects that need information from other objects, regroup their fields, or calculate something, and the
`preprocess()` functions that look through the whole file first.

## Checking

`compare_rules <rules folder> <list of files>` converts files with the functions and with the rules and reports
every difference. One difference is known, in 2.1 to 2.2: a PACKAGEDTERMINAL:HEATPUMP:AIRTOAIR with an invalid fan operating mode
gets a schedule of 0 or 1 that depends on the object before it, because the original program never sets that value.
Nine rules are not reached by any test file: FURNACE:BLOWTHRU:HEATCOOL and UNITARYSYSTEM:BLOWTHRU:HEATCOOL (1.1.0),
PEOPLE (1.2.3), COMIS SIMULATION (1.3.0), SYSTEM SIZING (2.1.0), CONNECTION COMPONENT:PLANTLOOP and
...:CONTROLLED (3.0.0), FluidCooler:SingleSpeed and FluidCooler:TwoSpeed (7.0.0).
