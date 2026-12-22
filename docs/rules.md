# Describing transitions as data

`data/rules/<old> to <new>.json` lists every object that changes in one version step, and describes how.
`transition-rules.schema.json` is the formal schema; many editors can use it to check a file while you type.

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

## When to write a function instead

Use `"custom"` and a function in `src/transitions` when

- the change needs information from other objects, or calculates something,
- it regroups the fields,
- conditions would be nested more than two deep, or
- the rule would be much longer than the function (more than about 60 lines).

`preprocess()` functions, which look through the whole file first, are always code.

## Checking

- `python tests/run_tests.py <program>` converts the test files. It also checks the rules against the schema if the Python
  package `jsonschema` is installed.
- `--rules data/rules` makes the program read the files from that folder, so a change can be tried without building.
- `snapshot <list> <output>` writes a checksum for many conversions. Run it before and after a change to the program and
  compare the two files. (Build it with `cmake --build build --target snapshot`.)
