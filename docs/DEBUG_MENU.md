# Debug menu

F12 opens the debug menu in the Windows build, in the menus and in a race. The game stands still while
it is open. Up and Down choose, Left and Right change a value, Enter does it, F12 or Esc closes it.

| Item | What it does |
|---|---|
| Load state, Save state | Keeps the whole game in one of 5 places, in the folder `states` |
| Show FPS | Pictures a second, in the corner |
| Show car and track info | Track, lap or points, place, speed, position and clock of player 1 |
| Pause, Step one frame, Speed | F11 also goes on by one frame while the game is paused |
| Win a point | In races for points: the others are suddenly far behind |
| Win the game | Finishes first, wins the last points, or passes the driving lesson |
| Skip to the last lap, Finish now | Finish now gives the next free place, which is the first if no car has finished |
| Give weapon | To player 1, or to every car |
| Computer drives my car | Until it is switched off |
| Go to track | Any track, also locked ones. From the menus it starts a race of 3 laps and ends the Challenge that was going on |
| Unlock everything | Cars, tracks and driving lessons. Characters saved later keep them |

A race that the menu finished or moved to its last lap sets no records. None of the items that change
a race work in a network game.

## How it works

- `windows/display/debug.cpp` is the menu and the panels. They are drawn over the picture by
  `ddraw.dll`, so the game doesn't know about them. The game's clock (`timing.cpp`) stops or slows
  down for the pause and the speed.
- `platform/debug.c` has the commands. `micro.exe` exports them as `DebugGame` (`platform/debug.h`), and
  they run between two frames. Where it can, a command starts what the game does by itself in that
  case.
- `platform/state.c` saves and loads. `tools/link.py` puts the variables of the game's own source next
  to each other, and sends `malloc` and `free` to memory at a fixed address. A state is a copy of
  both, so every pointer in it stays right, also after the game was started again. Textures and sounds
  belong to Windows, so they are made again after loading. The window, the 3D card and the music
  are left out of a state: the music simply goes on.
- Variables move with every build, so a state loads only in the build that saved it. The game says so
  and changes nothing if it is another one.
