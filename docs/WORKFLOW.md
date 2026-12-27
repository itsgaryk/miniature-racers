# Workflow

For everyone who works in this repository, people and agents alike. It follows the
workflow of [Squabble](https://github.com/itsgaryk/squabble), the Quarrel decompilation.

1. Work is tracked in this repository. [WHATS_LEFT.md](WHATS_LEFT.md) lists the open work, and the
   pull request of a task holds its progress and decisions.
2. Work in your own git worktree on your own branch:
   ```sh
   git fetch origin main
   git worktree add ../wt-<topic> -b <topic> origin/main
   ```
   Never work in another agent's worktree or push to another agent's branch.
3. Open a draft pull request early. Its description says what the task is and when it is done.
4. When your work changes what is finished, update the files in `progress/` and run
   `python3 tools/progress.py` in the same pull request. See [progress/README.md](../progress/README.md).
   Update [WHATS_LEFT.md](WHATS_LEFT.md) too.
5. Before merging, rebase on the latest `main`, run the tests again, and push your own branch
   with `--force-with-lease`.
6. Squash merge once the checks are green. Anything that a later reader needs to know goes in
   `docs/`, not only in the pull request.

## Platforms

Windows is the only platform to build and test for now. Don't spend time on other platforms
until the project owner asks for them.

## Asset rule

This repository is public. It must never contain any of the following, not even in tests or in
a commit that is later reverted:

* original game files: disc images, executables, art, models, tracks, audio or text
* anything converted or extracted from them
* analysis databases, disassembly listings or raw decompiler output

Tests that need game data skip themselves when it is not present. `.gitignore` blocks the
common file types, but it is only a safety net: read `git diff --staged` before you commit.

## Progress figures

Only real, checked figures go in `progress/`. If something is not known yet, leave it out.
