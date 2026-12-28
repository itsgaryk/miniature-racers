# What has been tested

How the rebuilt game was compared with the original, and what was played. What still needs a test is
in [WHATS_LEFT.md](WHATS_LEFT.md#not-tested-yet).

## Code and data

- **Matched functions and tables** are compared byte for byte by `python3 tools/decomp.py gate`.
- **Unmatched functions** were run beside the original's code from captured game states, and their
  results compared ([PR 45](https://github.com/itsgaryk/miniature-racers/pull/45), 24 December 2026).
  This found three faults, now fixed: `sub_432950`, `sub_419c00` and `sub_436c50`.
- **Importer**: installing from the disc image, from a zip of it and from an extracted folder gave the
  same 172 files each time.

## The regression race

A Challenge race in which the player does nothing always ends the same way, so it shows quickly
whether a change broke something. The original and the rebuilt game both give Bonnie 00.53.62 and
Dwayne 01.03.06. It was repeated after the variables, the menu memory and the last functions moved
into the source, each time with the same result.

About 35 menu screens were also compared side by side after the menu memory moved. The team screens
past the player count were not reached.

## Pictures between the steps

The game shows more pictures than the 25 a second that the game makes. The regression race
gives the same times with them and without them (`FrameRate=25` in `display.ini`). On an imitated 60 Hz
screen the race ran at a steady 60 pictures and 25 steps a second. Tested on 27 December 2026 under
Wine 9: the menus, Challenge races, a pause, the results, the prize car and the start of driving
school.

Release candidate 3 flickered. To see that, a copy of `ddraw.dll` was made that saves every picture
shown, five for each step, and scripts looked for:

- a first picture of a step that differs from the last picture of the step before,
- places that differ from the pictures before and after while those two agree,
- colours that come and go for a single picture, which also works while the camera moves,
- black holes in the menu map.

Checked this way for release candidate 4: the main menu, the screens that follow it up to the
character and difficulty choice, and about ten seconds of a Challenge race on each of tracks 1, 11, 21, 31,
41, 51 and 61, with smoke and the claw weapon. Other weapons, two players and the other
tracks were not checked picture by picture.

## Widescreen

A wide window or screen shows more on both sides (`platform/wide.c`). Tested on 28 December 2026 under
Wine 9:

- The regression race gives the same times in a 16:9 window as before. What counts as on the screen
  for the rules is still the 4:3 picture.
- In 16:9: the main menu and the menus below it, character choice and name entry, number of players,
  loading, statistics, driving school up to the teacher, a two-player race, the pause screen, the F12
  menu, the results, the medals and the line-up. A race on each of the seven settings, with nothing
  missing at the sides.
- In 16:10 and 21:9, and at 25 pictures a second: the main menu, a race and the results.
- Ten seconds of a race on tracks 5 and 61 picture by picture, as above: no flicker and no holes. The
  sudden changes were the game's own, when the camera goes back to the track.
- Six menu screens in a 4:3 window beside the build without this: no difference but what moves.

At exactly the original's size, 640 x 480, dark lines used to show between the pieces of the menu map.
They are gone.

Not tested: real Windows, party play races, tournaments, the winner's screen and the credits in a
wide picture.

## Keys

`platform/controls.c` gives the first player the arrow keys, Z and X. Tested on 28 December 2026 under
Wine 9, by holding each key and reading the cars' buttons and speeds:

- A Challenge race: accelerating, reversing, turning and jumping, alone and together, and X
  using the mallet. The old keys do nothing any more.
- The pause screen: Up and Down move one step, X and Enter choose.
- A two-player race: no key of one player moves the other's car.
- Player Share, where two people share the keyboard: X and the arrows for the first (who always
  accelerates, as in the original), the original's keys for the second.
- The menus with X and Z in place of A and Esc, from the front end to a race.
- With the F12 menu open, the game sees no keys.
- The regression race still gives the same times.

## Debug menu

Tested on 27 December 2026 under Wine 9, with the regression race giving the same times as before:

- A state saved and loaded in a race, in the menus and in a driving lesson, and a race loaded from the
  front end after the game was closed and started again. The clock and the cars came back exactly.
- A point and the game won in head to head, a two-player race and a team race with four cars; the game
  won in Challenge, a time trial and a driving lesson. Each went on to its results.
- Track select from the front end, in a race and in a time trial; four of the weapons; the computer
  driving; the last lap; the finish; everything unlocked; the pause, single frames and a quarter of
  the speed; all of it with pictures between the steps, and the main ones at 25 FPS.

Not tested: real Windows, party play, tournaments, and the menu while the original draws in software.

## Pause screen

`platform/pause.c` opens it with Escape, and with the original's P key. Tested on 28 December 2026 under
Wine 9 with real key presses:

- In a Challenge race, a two-player race and a driving lesson: Escape stops the clock and the
  picture, Continue and a second Escape go on, and Main menu goes to the main menu, from where another
  race starts.
- With the debug menu: Escape closes F12 without opening the pause screen, both pauses at once, a state
  saved and loaded on the pause screen, and another track chosen while paused.
- One of the original's cheats, which are entered on this screen. Its buttons don't choose anything.
- The regression race gives the same times as before.

Not tested: real Windows, a joystick, party play, and the original's software drawing. The pause does not stop
the teacher's voice in a driving lesson.

## Voices and mouths

In the original, a driver's voice is heard 0.2 s after the mouth moves, on the character screen and
before a race. `smackw32.dll` waits for the sound before it shows a picture, but counts sound as
played when it goes into a queue of a quarter of a second. `windows/display/smacker.cpp` now tells
it what has really been heard.

| Voice after picture | Before | Now |
|---|---|---|
| The library alone, with a simulated sound card | 214 to 220 ms | 0 to 5 ms |
| Character screen under Wine, recorded (Jethro, Walter, Cherry) | 330 to 370 ms; the original 390 to 400 ms | 140 to 150 ms |
| Bonnie before a race under Wine, recorded | 370 ms | 130 to 170 ms |

What remains under Wine comes after the game: Wine's own sound output and the recording. Not tested:
real Windows. Inside the clips themselves the mouths only follow the words roughly, and in some of
them they start a little early.

## 3D models for the characters

`windows/display/models.cpp` can show a 3D model in place of a character's video and of the picture on
the character choice's film, at the full size of the output. The models are files in a folder
`characters` beside the game. They are not part of this project: without them the videos play as before.
The comment at the top of `models.cpp` describes the file. The launcher copies models from
`files/characters` beside it, if somebody put any there, to the game's folder.

Tried under Wine on 2026-12-28 with models of 86,000 to 120,000 triangles for all eight characters:

- on the character choice the models take the place of the film's pictures and of the videos, also while
  the film slides, at 3840 x 2160; with one model also at 640 x 480 and 1280 x 960
- in the line-up before a race and on the results of a won Challenge race they take the place of the
  portraits and the videos, at 3840 x 2160
- a head that is thrown back behind the background stays visible
- lighting it takes the processor about 10 ms for each picture on the slow test computer
- a character without a model, a missing folder and a broken file show the original pictures

Not tried: real Windows, a card that is lost while a model is shown, and the results of other modes.

## Modes

Every mode except network play was played on 23 December 2026, under Wine 9 and with a computer or a
script driving. No fault was found in the source.

| Mode | Played |
|---|---|
| Challenge | A win with the prize car; a loss, losing a life and going on to the next line-up |
| Head to head, two-player race, team race, Player Share | To the results |
| Knockout | A whole one with four players |
| Keepsies | To the results; the prize cars were put in by hand |
| Time trials | A single race with ghost, the first Time Trial Challenge race, party time trials |
| Tournament | Three races, not to the end |
| Time trial tournament | One course |
| Driving school | Lesson 1 played through. Lessons 2 and 3 driven to the finish without a pass; 4 and 5 only started. A pass was forced for 2 and 5, which ticks the lesson and opens the next |
| Characters | Saving and loading; the original and the rebuilt game open each other's saves |

The original ran alongside for the Challenge races, the knockout, about half of the tracks and
driving school lessons 2 and 3. For the other modes it did not. Extra controllers were simulated.
Race sound is produced by both versions, but it was recorded and not listened to.

**Tracks.** 40 of the 43 tracks completed a lap. On tracks 13, 25 and 71 the computer-driven car gets
stuck, at the same place in the original.

**In the original too:** the knockout can name one winner on the ladder and show another on the
champion screen.
