# The original game

What is known about the disc and the program that this project rebuilds, and how it was found out.
The data files have their own page, [ASSET_FORMATS.md](ASSET_FORMATS.md).

## The disc

The source is the English CD of the Windows version. It has one data track and eight audio tracks
(disc tracks 2 to 9). More than 3,000 of the files on the data track are Microsoft's DirectX
installer.

- The program is `MICRO.ENG`: 557,568 bytes, linked on 12 May 1998, SHA-1
  `b39761fbc5233431f106de219f843233657dbe82`. This is the **reference build**: addresses and sizes
  everywhere in this repository refer to it.
- `FRA`, `GER`, `ITA` and `SPA` builds of the program are on the disc too. They are separate links of
  nearly the same code and have not been worked on.
- The program is not packed or encrypted. It has a check that the disc is present: see
  [where the game looks for files](ASSET_FORMATS.md#where-the-game-looks-for-files).

## The compiler

The program was built with **Visual C++ 4.1** (`cl` 10.10.6038, `link` 3.10.6038):

- The linker version stamped in the program is 3.10. There is no Rich header, which came later.
- The C runtime inside the program is the one of 4.1. That version's `LIBC.LIB` accounts for 32,073
  bytes of the game, against 17,230 for version 4.2 and 12,044 for 4.0.

A trial came before the choice for byte-matching: 13 game functions were rewritten and compiled with
`/O2 /G5 /Gr`. Ten were identical apart from relocated addresses, and the others were off by 2, 6 and
19 bytes. Versions 4.0, 4.1 and 4.2 gave the same results on those functions, so the version rests on
the two points above. The compiler runs under Wine. It is not in this repository;
[`tools/setup.sh`](../tools/setup.sh) says what you need.

## The program

- It has 1,608 functions: 1,417 of the game and 191 from libraries. The library functions are
  the C runtime (186) and stubs for calls into Windows (5). [`progress/functions.csv`](../progress/functions.csv)
  lists them all.
- About 120 functions are reached only through pointers, so a disassembler misses them. They were
  found through the relocation table and the padding between functions.
- It draws with DirectDraw and Direct3D, or with its own software rasteriser. It uses DirectSound,
  DirectInput and the Windows joystick functions, DirectPlay for network play, Smacker for video, and
  MCI for the disc's audio tracks and MIDI.
- Two paths of the original source are left in it: `D:\prog\micro_sdk\directx.cpp` and
  `D:\prog\micro_sdk\comm.c`. Code for PlayStation memory cards (`BESLES-00016`) suggests that it was
  ported from the PlayStation version.

## How the areas were assigned

The areas in `progress/functions.csv` come from strings, imports and link order: data and code move
through the file together, which shows where source files probably begin and end. `car-physics`,
`car-control`, `animation`, `track-map` and `effects` were the least certain. Only the C runtime had
known names; every other name was given here.

The work was split into lanes, so that several people or agents could match functions without
touching the same files. [`config/units.csv`](../config/units.csv) gives the lane of each source file:

| Lane | Covers |
|---|---|
| A | Windows and DirectX, file loading, saved games, network link |
| B | Menus and the other screens, network menus, controllers, cheats |
| C | Cars, track, camera, maths |
| D | Drawing, what is shown over the race, animation, effects |
| E | Race flow, game set-up and options, weapons, sound, music, commentary, video |
