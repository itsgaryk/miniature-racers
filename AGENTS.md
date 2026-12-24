# Rebuilding functions

The goal is C and C++ source that Visual C++ 4.1 compiles to the same bytes as the original
`MICRO.ENG`, and that a programmer on the original team could have written. General working rules
(branches, pull requests, what must never be committed) are in [docs/WORKFLOW.md](docs/WORKFLOW.md).

## Setup

```sh
tools/setup.sh <folder>        # once per machine; the script's header lists what the folder holds
python3 tools/decomp.py gate   # must print "GATE: green"
```

## Commands

| Command | What it does |
|---|---|
| `decomp.py match [unit ...]` | Compile and compare. The inner loop. |
| `decomp.py diff <function>` | Original and compiled code side by side |
| `decomp.py disasm <function>` | The original code, with known names |
| `decomp.py xref <name or address>` | Where the original uses a function or variable |
| `decomp.py rules [unit ...]` | Check the source rules (also runs in CI) |
| `decomp.py gate` | Everything. Must be green before a merge. |
| `decomp.py progress` | Run the gate, then update `progress/functions.csv` and the README |

`tools/link.py build` links the whole program, taking what is not finished from your own copy of
the game. Unfinished functions (`STUB`) come from the original unless you name them:
`link.py build --try hud` runs the source of that unit's stubs. A stub that misbehaves there has a
real mistake, not only a different register, so this is a quick way to find what is wrong with it.

A function is **matched** when every byte is identical, with every address filled in: each call must
reach the right function, each variable must be the right one, and strings and constants must have
the right contents. It must also pass `rules`.

## Files and markers

- `config/units.csv` divides the code into units and gives each a lane. Unit `hud` is `src/hud.c`
  (or `.cpp`). Unit boundaries are a guess from link order: move one if the evidence says so.
- Functions in a file are in address order. Each has a marker on the line directly above it:
  - `// FUNCTION: 0x00449020` for a finished function. The gate fails if it does not match.
  - `// STUB: 0x00449020` for one that does not match yet. It is compared and reported only.
- A global's definition in `src/` has `// GLOBAL: 0x0050d2b4` directly above it, after the last
  `#include`. An initialised one is compared with the original. The linked game takes a variable
  that has no definition from your copy of the original; `link.py missing` lists those.
- Check a table's size before you define it. The comparison only covers the declared size, so a
  table that is declared too short passes, but the linked game then reads the next variable. Values
  that nothing refers to, right after a table, usually belong to it.
- The compiler folds a constant index into the address, so `table[i - 1]` refers to a place before
  the table. Do not declare the table there.
- An unfinished function comes from the original and may reach a variable from its neighbour, or
  compare with the address of the next one. Define such a variable once the function is finished.
- `include/<unit>.h` holds the unit's prototypes, `extern` globals and types. There is one
  declaration of each, in the header of the unit that owns it, and no `extern` in `src/`. Add what
  you need to another lane's header, in address order, but tell that lane before changing what is
  already there.

## Shared types

These headers belong to no unit, because several lanes use what they declare:

| Header | Main type | What it is |
|---|---|---|
| `geometry.h` | `SVECTOR`, `VECTOR`, `MATRIX` | the PlayStation library's vectors and matrices |
| `sheet.h` | `sheet_t`, `tileRef_t`, `groundHit_t` | the flat sheets of tiles a track is made of |
| `object.h` | `object_t` | 3D objects on a track |
| `sprite.h` | `sprite_t` | flat rectangles in the 3D scene |
| `car.h` | `car_t` | one car in a race |
| `race.h` | `race_t`, `camera_t` | the state of the race: `g_race`, counts, lists, screen, HUD |
| `game.h` | `gameState_t`, `character_t` | options, characters, starters and results |
| `task.h` | `task_t` | small jobs run once a frame |

Prototypes still go in the unit headers. Offsets and sizes are checked, but the split of an `unk_`
range into members is only what the code has shown so far. Rename or retype an `unk_` member when a
function proves it, keep the offsets of the rest, and run the whole gate, since other lanes use it.

Everything from 0x0050d1c4 to 0x0050db77 is a member of `g_race`, never a variable of its own. A
struct changes the code: after a store to one member through an index, the compiler reads the other
members again, which it does not do for separate variables. If the original reads a global again
for no visible reason, look for a struct that holds both. `disasm` shows members as `g_race+0xf0`.

The menu screens share two blocks of memory, each with its own layout. Both are unions in `menustate.h`
with one struct per screen, and are never split into variables of their own:

- `g_menuPage`, 0x00517694 to 0x00517fd7: the screens before a race.
- `g_menuState`, 0x00519b78 to 0x0051b60f: the screens around a race. The original copies it as one piece.

A member is named after its offset in the block: `g_menuPage.charsel.unk_24` is at 0x005176b8. Add new
ones to the struct of the screen that uses them.

## Names

- Unknown things carry their address: `sub_41f1e0`, `g_50d2b4`, and `unk_1c` for a struct member at
  offset 0x1c. The tool reads the address from a name that ends in `_` and six hex digits.
- Anything else needs its address on the last line of its header declaration:
  `extern s32 g_carCount;   // 0x0050d2b4`. A function marked in `src/` needs nothing more.
- Rename when there is evidence: a string, an API call, or what the code plainly does. Say so in a
  comment if the name is a guess.

| Kind | Style |
|---|---|
| Function | `Verb` or `VerbNoun`: `PushMatrix`, `DrawHud` |
| Global | `g_lowerCamel` |
| Struct type | `lowerCamel_t`; PlayStation SDK types keep their names (`SVECTOR`) |
| Member, local, parameter | `lowerCamel` |
| Constant, enum value | `UPPER_SNAKE` |

Layout: four spaces, braces on their own line, C89 declarations at the top of a block, lines of at
most 100 columns, and `/* */` comments except for markers. No original source survives to copy a
style from, so this is our choice.

## Compiler facts

- `cl` 10.10.6038 with `/O2 /G5 /Gr`: functions are `__fastcall` unless declared otherwise. Extra
  flags for one unit go in the last column of `config/units.csv`.
- `/O2` includes `/Gy`, so the linker placed every function separately, and `/Gf`, so identical
  strings are shared.
- **Declarations above a function change its code.** The number of symbols the compiler has seen
  affects operand order and register choice. The same source of `ApplyMatrix` is exact or up to 51
  bytes off, depending only on how many prototypes or externs come first, and the pattern repeats
  about every 17. The tool therefore compiles each unit with 0 to 39 extra declarations in front
  and accepts a function that one of these contexts makes exact (`context 4` in the output). A
  `FUNCTION` that is still inexact is also tried with up to 144 declarations between the last
  `#include` and the code, shown as `context 1001` and up, then
  with up to 191 in front, and last with a mix of both (`context 7012` is 6 in front and 12 late). The
  contexts that worked are kept in `build/` and tried first the next time. So
  adding to a header does not break finished functions, and you should never add or reorder
  declarations to fix a mismatch.
- `D:\prog\micro_sdk\directx.cpp` and `comm.c` pass `__FILE__` and `__LINE__` to error handlers.
  Use `#line <n> "D:\\prog\\micro_sdk\\directx.cpp"` where the numbers matter.

## Rules

`decomp.py rules` checks these. A function that breaks one is not matched, whatever its bytes.

- One definition per type and one declaration per global, in a header.
- Typed members, never an offset added to a byte pointer.
- No tricks to steer the compiler: `volatile`, empty blocks, `do { } while (0)` outside macros,
  dummy variables, `+ 0`. A trick that works is a hint about the real source.
- No inline assembly, unless the evidence shows that the original was assembly. Say what the
  evidence is on the line of the `__asm`: `__asm   // asm: <evidence>`.
- Keep the original's bugs and label them: `/* BUG: ... */`.

Local variables have one meaning each and a name that says it. The checker cannot see that.
