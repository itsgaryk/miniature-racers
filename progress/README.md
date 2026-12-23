# Progress data

The progress section of the main README is generated from the files in this folder.
Edit these files, then run:

```sh
python3 tools/progress.py          # rewrite the README section
python3 tools/progress.py --check  # fail if the README is out of date (CI runs this)
```

Never edit the README between the `progress:begin` and `progress:end` markers by hand.
If two branches conflict there, merge the data files and run the script again.

## status.json

`summary` and `approach` are shown as written. Each entry in `milestones` has a `name`, a
`goal` and a `status`: `not-started`, `in-progress`, `blocked` or `done`.

## functions.csv

One row per function in the reference executable, `MICRO.ENG` (557,568 bytes, SHA-1
`b39761fbc5233431f106de219f843233657dbe82`). `size` runs to the next function, without padding,
and includes jump tables. The areas and function boundaries are a first pass; correct them as
the code is understood. Names such as `sub_401000` are placeholders.
Names must be our own descriptions or names found in the binary. Do not put code here.

| Column | Meaning |
|---|---|
| `address` | Start address in hex, such as `0x00401000`. Unique; keep the file sorted by it. |
| `size` | Size in bytes, as a decimal number |
| `name` | Function name |
| `area` | Part of the game it belongs to, such as `Audio`. Empty if not known yet. |
| `status` | See below |
| `notes` | Required for `excluded`: why it was left out |

| Status | Meaning |
|---|---|
| `todo` | Not started |
| `in-progress` | Being worked on |
| `done` | Rebuilt, and compiles to the same bytes as the original, apart from relocated addresses |
| `library` | Compiler runtime or third-party code, not rebuilt by hand |
| `excluded` | Left out on purpose |

Progress is `done` out of the functions that have to be rebuilt, meaning all of them except
`library` and `excluded`. Both are counted separately so that leaving work out never looks
like finishing it.
