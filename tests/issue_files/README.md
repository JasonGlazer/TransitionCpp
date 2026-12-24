# Files from users

62 files that users attached to issues of the [EnergyPlus repository](https://github.com/NatLabRockies/EnergyPlus/issues), from
version 8.5 to 26.1 and up to 18 MB and 616 zones. There is one model per issue. Files based on the PNNL prototypes, the DOE
reference buildings and the EnergyPlus example files were left out, as far as their names and contents show.

**The files themselves are not in git**, because they were attached to report a problem, not to be published again. `index.csv`
has the link to each issue and attachment. To get a file, download the attachment, and save it here under the name in the column
`file`; `original_name` says which file to take from a zip.

    python tests/issue_files/check.py path/to/Transition

converts the files that are here to 26.2 and compares the results with those recorded in `index.csv`.
