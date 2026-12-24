"""Converts the user files in this folder to 26.2 and checks that the results have not changed.

    python tests/issue_files/check.py path/to/Transition

index.csv lists the files and the issues of the EnergyPlus repository they were attached to.  The files are not
in git (see README.md); those that are missing here are skipped.  "result" in index.csv is a hash of the converted
file, ignoring blanks at the ends of lines, from a version of this program that gave the same output as the original
(Fortran) programs.
"""
import csv
import hashlib
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

FOLDER = Path(__file__).parent


def convert(program, row):
    """The hash of the converted file, or a message."""
    with tempfile.TemporaryDirectory() as folder:
        (Path(folder) / "x.idf").write_bytes((FOLDER / row["file"]).read_bytes())
        run = subprocess.run([program, "x.idf", "--quiet", "--from", row["version"], "--to", "26.2.0"], cwd=folder, capture_output=True, timeout=300)
        if run.returncode:
            return f"exit code {run.returncode} {run.stdout.decode(errors='replace')[-200:]}"
        lines = (Path(folder) / "x.idf").read_bytes().splitlines()
        return hashlib.sha256(b"\n".join(line.rstrip() for line in lines)).hexdigest()[:16]


def main():
    program = str(Path(sys.argv[1]).resolve())
    rows = list(csv.DictReader((FOLDER / "index.csv").open(encoding="utf-8")))
    here = [r for r in rows if (FOLDER / r["file"]).exists()]
    with ThreadPoolExecutor(4) as pool:
        results = list(pool.map(lambda r: convert(program, r), here))
    failed = 0
    for row, result in zip(here, results):
        if result != row["result"]:
            failed += 1
            print(f"FAILED {row['file']}: {result}")
    print(f"{len(here) - failed} of {len(here)} passed, {len(rows) - len(here)} not in this folder")
    sys.exit(1 if failed or not here else 0)


if __name__ == "__main__":
    main()
