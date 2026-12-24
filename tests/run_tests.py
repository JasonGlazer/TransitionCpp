"""Converts every file in tests/cases and compares the result with the expected one.

    python tests/run_tests.py path/to/Transition [--update]

tests/cases/<from>_to_<to> [description].idf is the input, and the same name with .expected.idf the output.
An .rvi or .mvi file with the same name is converted with it.  The expected
files were checked against the original (Fortran) Transition programs, so look carefully at any change
before using --update to accept it.
"""
import difflib
import json
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

CASES = Path(__file__).parent / "cases"


def convert(program, case):
    old, new = case.stem.split(" ")[0].split("_to_")  # there may be a description after the versions
    with tempfile.TemporaryDirectory() as folder:
        (Path(folder) / "x.idf").write_bytes(case.read_bytes())
        lists = [e for e in (".rvi", ".mvi") if case.with_suffix(e).exists()]
        for e in lists:
            (Path(folder) / ("x" + e)).write_bytes(case.with_suffix(e).read_bytes())
        result = subprocess.run([program, "x.idf", "--quiet", "--from", old, "--to", new], cwd=folder, capture_output=True, timeout=60)
        output = Path(folder) / "x.idfnew"
        if result.returncode or not output.exists():
            return case, None, f"exit code {result.returncode} {result.stderr.decode(errors='replace')}"
        text = output.read_text(encoding="latin1")
        for e in lists:  # a converted .rvi or .mvi file is compared too, after the .idf
            converted = Path(folder) / f"x{e}new"
            text += f"==== {e}\n" + (converted.read_text(encoding="latin1") if converted.exists() else "missing\n")
        return case, text, ""


def check_rules():
    """The number of mistakes in data/rules, according to the schema."""
    try:
        import jsonschema
    except ImportError:
        print("data/rules was not checked, because the Python package jsonschema is not installed")
        return 0
    root = CASES.parent.parent
    schema = json.loads((root / "docs" / "transition-rules.schema.json").read_text(encoding="utf-8"))
    validator = jsonschema.Draft202012Validator(schema)
    mistakes = 0
    for file in sorted((root / "data" / "rules").glob("*.json")):
        rules = json.loads(file.read_text(encoding="utf-8"))
        for e in validator.iter_errors(rules):
            mistakes += 1
            where = rules["rules"][e.path[1]].get("object") if len(e.path) > 1 and e.path[0] == "rules" else ""
            print(f"MISTAKE in {file.name} {where}: {e.message[:200]}")
        if file.stem != f"{rules.get('from')} to {rules.get('to')}":
            mistakes += 1
            print(f"MISTAKE in {file.name}: \"from\" and \"to\" do not match the name of the file")
    return mistakes


def check_long_object(program):
    """1 if a schedule with 100,000 fields is not converted completely, else 0. A user's file had 89,313."""
    values = [str(i) for i in range(100_000)]
    with tempfile.TemporaryDirectory() as folder:
        file = Path(folder) / "x.idf"
        file.write_text("Version,9.1;\nSchedule:Compact,Long,Any,\n" + ",\n".join(values) + ";\n")
        result = subprocess.run([program, "x.idf", "--quiet", "--from", "9.1", "--to", "9.2"], cwd=folder, capture_output=True, timeout=60)
        lines = (line.split("!")[0].strip() for line in file.read_text(encoding="latin1").splitlines())
        fields = "".join(lines).split("Schedule:Compact,")[-1].rstrip(";").split(",")
    if result.returncode == 0 and [f.strip() for f in fields] == ["Long", "Any"] + values:
        return 0
    print(f"FAILED an object with 100,000 fields, exit code {result.returncode}")
    return 1


def main():
    update = "--update" in sys.argv
    programs = [a for a in sys.argv[1:] if a != "--update"]
    if len(programs) != 1:
        sys.exit(__doc__)
    program = os.path.abspath(programs[0])
    cases = sorted(c for c in CASES.glob("*.idf") if not c.name.endswith(".expected.idf"))
    if not cases:
        sys.exit("There are no test cases")
    mistakes = check_rules()
    failed = 0
    with ThreadPoolExecutor(8) as pool:
        for case, text, problem in pool.map(lambda c: convert(program, c), cases):
            expected = case.with_name(case.stem + ".expected.idf")
            if text is not None and update:
                expected.write_text(text, encoding="latin1", newline="\n")
                continue
            if text is not None and text == expected.read_text(encoding="latin1"):
                continue
            failed += 1
            print(f"FAILED {case.name} {problem}")
            if text is not None:
                diff = difflib.unified_diff(expected.read_text(encoding="latin1").splitlines(), text.splitlines(), "expected", "now", n=1, lineterm="")
                print("\n".join(list(diff)[:20]))
    failed += check_long_object(program)
    print(f"{len(cases) + 1 - failed} of {len(cases) + 1} passed")
    sys.exit(1 if failed or mistakes else 0)


if __name__ == "__main__":
    main()
