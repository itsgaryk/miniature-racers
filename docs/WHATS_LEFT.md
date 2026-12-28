# What's left

As of 28 December 2026, release candidate 8. Totals and counts per area are in the
[README](../README.md#decomp-progress); this page says what is behind them. The game plays
with every function from the source here, so the unfinished functions do not hold it up.

| What | State |
|---|---|
| [Functions that are not byte-identical](#functions-that-are-not-byte-identical) | 37 of 1,417 |
| [Data still taken from the player's copy](#data-still-taken-from-the-players-copy) | 8 tables and the icon |
| [Missing from the Windows build](#missing-from-the-windows-build) | Race music, network play |
| [Not tested yet](#not-tested-yet) | Release candidate 8 on real Windows, and a few rare cases |
| [Smaller jobs](#smaller-jobs) | Names, headers |

## Functions that are not byte-identical

All 37 are written and are marked `// STUB:` in `src/`. Run side by side with the original on
captured game states, they gave the same results
([PR 45](https://github.com/itsgaryk/miniature-racers/pull/45)). Matching them would not change how
the game plays, and an automatic search over source variations has mostly stopped finding matches.
So this is optional, and no more work on it is planned while the game is fully playable. The lists
below are for anyone who wants to pick it up.

**Off by** is the number of instructions that differ in the best attempt so far, noted by hand on
23 December 2026. The version in `src/` can be further off, because some best attempts used code
that nobody would have written. "Not narrowed down" means that no single cause has been found.

### Close: 12 functions

| Address | Function | Source | Off by | What differs |
|---|---|---|---:|---|
| `0x00436c50` | `sub_436c50`, knockout table | `ttresult.c` | 2 | Order of two loop increments |
| `0x004484d0` | `sub_4484d0`, runs and draws the race | `gamemode.c` | 2 | One load, `offsetX` of the received view, comes late |
| `0x0044d680` | `sub_44d680`, effect | `effect.c` | 2 | One register, for `g_levelData.marks`. Several forms are exact, but nothing shows which was real |
| `0x0041f1e0` | `sub_41f1e0`, sets up what is shown over the race | `raceflow.c` | 3 | Register of the first `g_4734cc` load |
| `0x0043dec0` | `sub_43dec0`, car state 3 | `carstate.cpp` | 3 | Position of one store in a table's initialiser |
| `0x0041bae0` | `sub_41bae0`, colours of a textured corner | `menumodel.c` | 4 | One pair of products is swapped |
| `0x0041f5e0` | `sub_41f5e0`, best time of the track | `raceflow.c` | 6 | The original keeps a zero in `ebx` across a call |
| `0x0040b7c0` | `sub_40b7c0`, spans of masked faces | `raster.c` | 6 | Registers after the store of `u1` |
| `0x00420710` | `sub_420710`, single-player panel | `racehud.c` | 7 | Registers of `k` and `g_levelData.marks` |
| `0x004583b0` | `sub_4583b0`, checksum of a tween | `tween.c` | 7 | Not narrowed down |
| `0x0042b990` | `sub_42b990`, window sides | `gamemath.c` | 8 | How the address of `unk_4` is formed |
| `0x00419c00` | `sub_419c00`, race over screen | `raceover.c` | 8 | Two registers swapped in the medal grid, and the order of a loop's setup |

### Further off: 18 functions

| Address | Function | Source | Off by | What differs |
|---|---|---|---:|---|
| `0x00436670` | `sub_436670`, time trial results | `ttresult.c` | 4 | Register of the second object index. The version that is off by 4 is too contrived to keep |
| `0x00420250` | `sub_420250`, ranking order and icons | `racehud.c` | 12 | Registers of the ranking loop, and one compare |
| `0x0041aab0` | `sub_41aab0`, results | `results.c` | 13 | Registers in the `slots[]` accesses; the last switch case reloads `g_game` |
| `0x00403790` | `sub_403790`, reads the track's sheets | `trackcol.c` | 14 | Stack positions of `viewX` and `viewY`, and one compare that comes earlier |
| `0x00449760` | `RotMatrixZ` | `geometry.c` | 22 | Order of the products in row 1 |
| `0x004495b0` | `RotMatrix` | `geometry.c` | 25 | `sz * cx` is computed first in the original |
| `0x00420430` | `sub_420430`, pip scores and energy bars | `racehud.c` | 27 | 0 and 1 kept in registers, and two stores that are not merged |
| `0x00433e50` | `sub_433e50`, controller choice | `ctrlsel.c` | 35 | The mask pointer is not kept in a register; stack positions of byte variables |
| `0x004060a0` | `sub_4060a0`, network lobby | `netlobby.c` | 38 | Not narrowed down |
| `0x00449b00` | `MulMatrix2` | `geometry.c` | 42 | Order of the terms |
| `0x004352e0` | `sub_4352e0`, front end | `frontend.c` | 46 | One 16-bit variable is on the stack here and in a register in the original |
| `0x00449870` | `ScaleMatrix` | `geometry.c` | 47 | The original keeps `x` on the stack |
| `0x00432950` | `sub_432950`, game type screen | `gametype.c` | 63 | The row counter and `y` trade places between stack and register |
| `0x00432560` | `sub_432560`, draws a panel | `panel.c` | 74 | Not narrowed down |
| `0x00449940` | `MulMatrix` | `geometry.c` | 82 | Order of the terms |
| `0x0041ddc0` | `sub_41ddc0`, car skill lines | `carskill.c` | 145 | The original keeps the speaker pointer and phrase offset apart |
| `0x0044a070` | `sub_44a070`, polygon clipper | `geometry.c` | 219 | Registers only |
| `0x004566b0` | `DrawSheet` | `view.c` | 309 | Not narrowed down; only the order of declarations was tried |

### Set aside on purpose: 7 functions

| Address | Function | Source | Why |
|---|---|---|---|
| `0x0044c190` | `sub_44c190`, falling effect that bursts | `effect.c` | The bytes are the same, but only with an `if` whose two arms are identical. What the original had there is not known |
| `0x0041a600` | `sub_41a600`, time trial screen | `racescreen.c` | The original loads and tests `g_race.unk_178` and does nothing with it. No honest source for that was found |
| `0x00414cc0` | `sub_414cc0`, sets the race's sound settings | `standings.c` | Exact only if `g_race` and the menu memory are one struct, which would change the layout for the whole project |
| `0x00414de0` | `sub_414de0`, restores the sound settings | `standings.c` | As `sub_414cc0` |
| `0x00440ea0` | `sub_440ea0`, reads keyboard and joysticks | `directx.cpp` | The original file seems to have declared `g_592e00` with the wrong type; one shared declaration can't reproduce that |
| `0x0040bb70` | `sub_40bb70`, opaque textured span | `raster.c` | The loop is assembly in the original too. The code around it picks other registers |
| `0x0040bdb0` | `sub_40bdb0`, masked textured span | `raster.c` | As `sub_40bb70` |

## Data still taken from the player's copy

These eight tables (4,448 bytes) are the game's own creative content rather than plain program
values, so they are kept out of this public repository. `tools/link.py` and the launcher take them
from the player's copy, with the icon (1,300 bytes). `python3 tools/link.py missing` lists them.

| Table | Contents |
|---|---|
| `g_472438` | The career's road map: what is in each square of a 30 by 51 grid |
| `g_473a50`, `g_473b58`, `g_473c60`, `g_473d68`, `g_473e70` | The phrases of five commentators: the first and last video frame of each |
| `g_4746e8`, `g_474d00` | The steps of 17 scripted sequences, which move cars and the camera, play sounds and wait, and where each one starts |

They can stay like this: the player needs their own copy for the other data files anyway.

## Missing from the Windows build

- **Race music.** The original plays it from the disc's audio tracks, so races have none without the
  disc. `importer install` can already save the tracks as `music/trackNN.wav`, but the launcher
  doesn't, and nothing plays them yet. The player for them should be optional and kept apart from the
  byte-matched source. [ASSET_FORMATS.md](ASSET_FORMATS.md#music) says which track belongs where.
- **Network play.** DirectPlay is replaced by `platform/directplay.c`, which only reports that no
  connection is available. A modern replacement would start there and in `src/comm.c`.

## Not tested yet

- **The menu music on real Windows.** Windows' own MIDI player took 3.6 seconds to open a tune there,
  every time. So `windows/display/tunes.cpp` and `synth.cpp` now play the tunes, with the instruments
  that Windows has in `gm.dls`. Under Wine the tune starts with the menu. That was tried with
  instruments converted from another set, so how `gm.dls` itself sounds, and how loud, has not
  been heard yet.
- **Widescreen on real Windows.** Since release candidate 7 the game fills a wide window or screen.
  Tried under Wine only, at 16:9, 16:10 and 21:9 ([TESTING.md](TESTING.md#widescreen)). A car that is only visible beside
  the original's 4:3 picture makes no smoke, because that would change the race's random numbers.
- **Longer play on real Windows.** The game draws pictures between the 25 steps a second of the
  game, as many as the screen shows (`windows/display/frames.cpp`, `platform/smooth.c`). It has a
  finer clock, which should bring the game from about 21 to the original's 25 steps a second, and the
  menu music doesn't wait for the CD player. The flickering of release candidate 3 is
  mended, and F12 opens the debug menu ([DEBUG_MENU.md](DEBUG_MENU.md)). New are
  the keys, the pause screen and the game's folder beside the launcher. Release candidate 6 was tried
  on real Windows and worked as expected, but how fast it ran there has not been measured. Every 30 seconds `mm3.log` says how many pictures and steps a second the game reaches.
- **Voices and mouths on real Windows.** The drivers' voices came 0.2 s after their mouths, in the
  original too. That is mended and was measured under Wine ([TESTING.md](TESTING.md#voices-and-mouths)),
  but a real sound card adds a delay of its own that has not been measured.
- **Slow start on Windows.** An earlier build showed a black window for about 10 seconds at start and
  took 1 to 2 seconds to return to the menu. [PR 26](https://github.com/itsgaryk/miniature-racers/pull/26)
  should fix both, but that has not been confirmed on Windows. `mm3.log` now shows what takes long.
- **Screen settings on Windows.** A real change of screen resolution, and a whole race
  with the 3D drawing.
- **Longer games.** A whole Challenge career, complete tournaments, and driving school lessons 2 to 5
  passed by a real player. The other modes were played to their results screen under Wine, before
  the last functions and the menu memory moved into the source. [TESTING.md](TESTING.md) says what was
  played and how.
- **Rare paths in the functions above.** The side-by-side runs did not reach a few instructions of
  `sub_440ea0`, `sub_4484d0`, `sub_403790`, `sub_4060a0` and `sub_419c00`, or one loop in
  `sub_40bdb0` that never ran. The network lobby ran only on made-up states.

## Smaller jobs

- Many functions, variables and struct members still have placeholder names (`sub_`, `g_` and `unk_`
  with an address or offset). Rename them when there is evidence, see [AGENTS.md](../AGENTS.md#names).
- The shared headers don't yet declare the C functions for use from C++ files. The three C++ units
  (`directx`, `carstate`, `winmain`) and the C units call each other, so `tools/link.py` compiles each
  C++ unit inside an `extern "C"` block. Add the declarations to the headers, check that the gate stays
  green, and remove that workaround. It touches most headers.
- Some fields of the data files are not understood. They are marked **unknown** in
  [ASSET_FORMATS.md](ASSET_FORMATS.md).
- Only the English version of the game is supported.

Other platforms (M5) and new features, such as a screen for changing the controls, come later.

## Keeping this page current

Update it in the same pull request as `progress/functions.csv`. A test fails when the functions
listed here are not the ones that are unfinished there.
