# Asset formats

The data files of the Windows version of Micro Machines V3, worked out from the loaders in the
English executable (`MICRO.ENG`) and checked against every file on the disc. The readers in
[`importer/`](../importer) follow this document.

All 9,062 chunks in the `LEVELS` folder, in all five languages, are read to their last byte.
Fields whose purpose is not known are marked **unknown**. Everything else comes from how the
game's code uses the field, except where the text says "probably".

Numbers are little-endian unless stated. `u8`, `s16` and so on give sign and bits. Angles are
4096 to a full turn. The z axis points down, so higher places have lower z.

## Files

| File | Contents |
|---|---|
| `LEVELS/<theme>/<theme><n>.BIN` | One track |
| `LEVELS/<theme>/<theme>.TBS` | The theme's sound bank |
| `LEVELS/CARS.BIN` | All 32 cars |
| `LEVELS/FRONT/FRONTEND.*` | Menus, one file per language (`ENG`, `FRA`, `GER`, `ITA`, `SPA`) |
| `LEVELS/FRONT/FRONTEND.TBS` | Menu sounds |
| `LEVELS/FRONT/PRERACE.BIN` | The screens before a race, and the credits text |

| `STREAMS/**/*.SMK` | Videos, the credits sound and the spoken driving lessons |
| `TUNES/*.MID` | Menu and results music, as standard MIDI files |
| Audio tracks 2 to 9 of the disc | Race music |

[Where the game looks for files](#where-the-game-looks-for-files) lists what is read from where.

## Container

Every file except `CARS.BIN` is a run of chunks with no padding between them:

```
char tag[4]; u32 size; u8 data[size];
```

`DUPL` is the exception: it has no size, only a `u32` value.

The loader is `0x413840`. It numbers chunks with the same tag from zero, and other chunks refer
to them by that number. A chunk of size 0 still uses up a number.

| Tag | Contents | Found in |
|---|---|---|
| `IPOS` | Sprite and tile table | tracks, front end |
| `PALE` | Palette | tracks, front end |
| `PAGE` | Texture page | tracks, front end, cars |
| `OBJT` | 3D object | tracks, front end, cars |
| `SHAD`, `PSHD` | Shadow of a placed object, shadow of a moving pickup | tracks |
| `COLL` | Collision outline of the `OBJT` with the same number | tracks |
| `SHET` | Track layout | tracks |
| `MARK`, `FMAK` | Sprite numbers used by the code, in a race and in the menus | tracks, front end |
| `ANIM` | Character portrait animation | `FRONTEND` |
| `EPAL`, `BPAL` | Palette replacements | `PRERACE` |
| `BOBJ` | Objects on the menu map | `FRONTEND` |
| `CAMP` | Points across the menu map | `FRONTEND` |
| `SELS` | **Unknown**. The game stores its address and never reads it | `FRONTEND` |
| `CRED` | Credits, plain text with CRLF line ends | `PRERACE` |
| `SAMP`, `DUPL` | Sound sample, number of copies | `.TBS`, cars |

### CARS.BIN

```
char tag[4] = "CARS"; u32 table_size = 256;
struct { u32 offset; u32 size; } cars[32];   // offset from the start of the file
```

Each car is a run of chunks: two `OBJT` (full detail, then low detail), three `PAGE` and five
`SAMP`. Page numbers carry on from one car to the next, so the models of car *n* use pages
3*n* to 3*n* + 2. Cars have no palette. They use the track's: colours 0 to 97 and 255 are the
same on every track.

## Pictures

**`PALE`** and **`EPAL`**: 256 colours of `u8 red, green, blue, 0`. The game copies only the
first 245 colours of an `EPAL`.

**`BPAL`**: 10 colours in the same form, for palette entries 245 to 254. The game halves each
value as it copies them.

**`PAGE`**: 256 × 256 palette indices, top row first.

**`IPOS`**: 8 bytes for each sprite or track tile.

```
u16 texture; u16 zero; u8 x, y, width, height;
```

`texture` is a *texture word*, also used by 3D objects:

| Bits | Meaning |
|---|---|
| `0x8000` | Textured. Clear means a plain colour |
| `0x4000` | Colour 0 is transparent |
| `0x00FF` | Page number, or palette index for a plain colour |

In memory the game also uses `0x2000` (darken what is behind), `0x1000`, `0x0400` (tint) and
`0x0100` (draw at full screen resolution) for sprites. No `IPOS` on the disc has them set.

**`MARK`** (23 × `s32`) and **`FMAK`** (25 × `s32`): indices into `IPOS` at fixed places. For
example `MARK[20]` is the empty tile, and `MARK[4]` and `MARK[5]` are used to animate tiles.
Unused entries hold 0, -1 or `0xCDCDCDCD`.

**`ANIM`**: two sequences of frames, copied over one sprite's rectangle on its page.

```
struct { u16 frame_count, ticks_per_frame, random_wait_min, random_wait_max; } sequences[2];
u16 leftover[4];             // PlayStation video memory position; overwritten by the game
u32 sprite;                  // index into IPOS
u32 frame_offsets[];         // from the start of this array; the low two bits are ignored
struct { u32 zero; u32 size; u8 pixels[size]; } frames[];
```

`size` is width × height of the sprite, rounded up to a multiple of 4.

## 3D objects: `OBJT`, `SHAD`, `PSHD`

```
u32 vertex_count, primitive_count, 0, 0;
u32 vertex_offset = 32, primitive_offset, 0, 0;   // from the start of the data
struct { s16 x, y, z; u16 pad; } vertices[vertex_count];
primitives[primitive_count]:
    u16 size;                // of this primitive, 12 * corner_count + 16
    u16 corner_count;        // 3 or 4
    struct { u16 vertex; u16 texture; s32 u, v; } corners[corner_count + 1];
```

* The last corner repeats the first vertex, to close the outline.
* `u` and `v` are texels in 16.16 fixed point.
* Only the first corner's `texture` means anything: a texture word as above. The rest is junk.
  Some objects also have `0x1000` or, in shadows, `0x0200` set: **unknown**.
* `0x404580` turns the offsets into pointers when the file is loaded.

There is one `SHAD` for each placed object that casts a shadow and whose model is not empty, in
the order the objects appear in `SHET`. This count holds for all tracks except the five `POOL`
tracks, which have fewer: why is **unknown**.

## Collision: `COLL`

The only big-endian chunk. Read by `0x41D4B0`.

```
u8 width, height;            // in cells of 64 × 64 units
u16 centre_x, centre_y;
u16 scale;                   // multiplied by 4 on load, giving 4.12 fixed point
u16 cell_offsets[width * height];   // from offset 8, row by row
cells[width * height]:
    u8 count;
    struct { u8 x0, y0, x1, y1; u8 kind; s16 slope; s16 angle; } boxes[count];
```

Up to three padding bytes follow. A box covers part of its cell, and an edge runs across it from
corner to corner. `slope` is 256 × dy / dx, or 32767 for a vertical edge.

| Bits of `kind` | Meaning |
|---|---|
| `0x1F` | Material: picks the impact sound from the theme's list |
| `0x20` | The edge has a negative slope |
| `0x40`, `0x80` | Which side of the edge is outside: high y, low y |
| neither | The whole box is solid |

## Track layout: `SHET`

Read by `0x403790`. A track is a set of flat *sheets* of tiles placed in space: the table, its
sides, the floor, books and so on.

```
cstring object_file, texture_file;   // "objs.def", "tims.def": not on the disc
s16 view[2];                         // probably camera settings
u8  flag;                            // unknown, 0 or 1
u16 sheet_count;      sheets[]
u16 checkpoint_count; struct { u8 first, last; } checkpoints[];
u16 map_count;        u8 direction_maps[][64];
u16 preset_count;     s16 camera_presets[][3];
u16 map_count;        u8 surface_maps[][64];
zeros to the end of the chunk
```

`checkpoints` are ranges of the `progress` values below. The third number of a camera preset is
probably its distance; the first two are **unknown**. The 8 × 8 maps are stored column by column
(`x * 8 + y`) and split one road tile into 64 squares.

### Sheet

```
u16 id; cstring name;
s16 position[4], rotation[4];        // x, y, z, unused
u16 columns, rows, tile_width, tile_height;
struct { u16 sprite; s16 height; } tiles[columns * rows];     // column by column
s16 has_road;
s16 has_corner_heights;
s16 uneven;                          // sloped ground
s16 unknown_ac; u8 unknown_c0;       // both only 0 or 1
s16 depth_bias;                      // changes the drawing order
if (has_road == 1) road[columns * rows]
u16 object_count; objects[]
u16 spawn_count;  spawn_points[]
```

### Road tile (8 bytes)

| Field | Meaning |
|---|---|
| `u16 direction_map` | Which way to drive in each square. 45 of 99,429 road tiles name a map that does not exist |
| `u8 ground` | Ground kind, used when choosing how fast a car can go |
| `u8` | **Unknown** |
| `u8 rotation` | Quarter turns of the maps, probably |
| `u8 progress` | Position round the lap |
| `u8 surface_map` | Which surface map the tile uses. 2 road tiles name one that does not exist |
| `u8 respawn` | Square to put a car back on: x in the high four bits, y in the low |

Known surface codes: 1 is road, 7 is water, 8 is a hole.

### Placed object (22 bytes)

```
s16 rotation[4], position[4];        // x, y, z, unused
u16 model;                           // OBJT number
u8  casts_shadow, collides;
s16 depth_bias;
```

Objects with model `0x24` may become moving pickups. For those the game reads the last four bytes
as two `u16`.

### Spawn point (12 bytes)

`u16 kind; u16 unknown (always 1); s16 position[4]`. Pickups appear at these points. Kinds 1 to 15,
except 3 and 4, are used.

## Menu map

**`BOBJ`**: `u16 count`, then 16 bytes for each object. The top bit of `model` is a flag that the
menu code tests, with the same result either way.

```
s32 x, y; u16 model; u16 zero; s32 height;
```

**`CAMP`**: rows of 30 points, each `s32 x, y`.

## Sounds

**`SAMP`**: `u32 rate, bits, block_size, stereo`, then the PCM data. Every sample on the disc is
22,050 Hz, 16-bit mono. The game leaves out the last four bytes when it plays one.

**`DUPL`**: a `u32` giving the number of copies of each following sample, so that it can overlap
itself.

Each theme's bank has 102 slots and the menu bank has 62. A sample keeps its number in every
theme's bank, and unused slots have size 0.

## Videos

The `.SMK` files are Smacker 2 videos, which the game plays through `smackw32.dll`. The format
belongs to RAD Game Tools, and the readers here only check the header and that the frame sizes add
up to the length of the file.

| Videos | Picture | Frames per second |
|---|---|---|
| Characters, `STREAMS/<character>/*.SMK` | 96 × 128, 64 × 92, 128 × 96 or 160 × 112 | 15 |
| `CREDITS.SMK`, `WIN.SMK` and the driving lessons, `DRIV/<language>/*.SMK` | 4 × 4, only there to carry the sound | 10 |

Their sound is 22,050 Hz and 16-bit, in stereo for `CREDITS.SMK` and mono for the rest.

`STREAMS/INTRO.AVI` and the pictures in `LOGOS` are used by the separate `INTRO.EXE`, not by the
game.

## Music

Races play the disc's own audio tracks through Windows (`0x45F340` picks the track, `0x45F060`
starts it):

| Disc track | Played on |
|---|---|
| 2 | `BREAKY4`, `BREAKY5` |
| 3 | `GARDEN1` to `GARDEN5` |
| 4 | `GARDEN6`, `GARDEN7` |
| 5 | `BEACH1` to `BEACH6` |
| 6 | `REST1`, `REST2` |
| 7 | `REST3` to `REST5` |
| 8 | `SCHOOL1` to `SCHOOL6` |

No other track file is given music there. Disc track 9 lasts six seconds and is not in that list.

## Where the game looks for files

The game reads two text values from the registry key
`HKEY_LOCAL_MACHINE\Software\Toolbox Design\Micro Machines V3` (`0x4133F0`). On 64-bit Windows, a
32-bit program finds that key under `SOFTWARE\WOW6432Node`.

* `Path` is the folder that the game was installed to.
* `Drive` is the disc.

File names are joined straight onto these values, so both must end in a backslash. They may name the
same folder.

| Files | Read from |
|---|---|
| Menus, cars and sound banks | `Path`, then `Drive` |
| Tracks | `Drive`, copied to `levels\cached.bin` in `Path` before a race |
| Driving lessons | `Drive`, copied to `cdscache.smk` in `Path` |
| Other videos | `Drive`, except `win.smk` in `Path` |
| MIDI music | `Path` |
| `micro.eng` | `Drive`. The game only checks that it exists, and shows "NO CD PRESENT" if not |
| Saved games, `savetest.bin` | `Path` |

The original installer renames `FRONTEND.ENG` to `frontend.bin`, and puts `WIN.SMK` straight in
`Path`. The game also names three videos that are not on the disc: `mma1_c.smk`, `mma2_c.smk` and
`mma3_c.smk`.

## Loaded form

Sizes and offsets of the structures the loaders build, for the rebuilt code:

| Structure | Size | Layout |
|---|---|---|
| Sheet | `0xF8` | `has_road` at `0xA4`, `has_corner_heights` `0xA6`, `uneven` `0xA8`, `unknown_ac` `0xAC`, `unknown_c0` `0xC0`, `depth_bias` `0xC2` |
| Placed object | | `depth_bias` at `0x68`, `casts_shadow` `0x76`, `collides` `0x77`, next object `0xEC` |
| Road tile | 10 | `u16 direction_map, surface_map, progress; u8 ground, unknown_7, rotation, respawn` |
| Collision box | 10 | `u8 x0, y0, x1, y1, kind, pad; s16 slope, angle` |
| Collision map | `0x18` | `s16 width, height, centre_x, centre_y; ptr cells; s32 scale, inverse_scale; ptr counts` |

Fixed limits: 3,000 collision boxes, 1,600 collision cells, 200 direction maps, 220 surface maps and
100 camera presets.
