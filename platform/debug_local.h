/* debug_local.h - what the parts of the debug menu in this folder share */
#ifndef DEBUG_LOCAL_H
#define DEBUG_LOCAL_H

#include "debug.h"

/* -- debug.c -- */

/* Before the cars move */
void DebugDrive(void);

/* -- state.c: saves all that the game knows, and goes back to it -- */

const char *__cdecl StateWhyNot(void);
const char *__cdecl StateSave(HANDLE file, DWORD clock);
const char *__cdecl StateLoad(HANDLE file, DWORD *clock);
/* Silences what plays while there is a reason to. With goOn, what repeats plays again after the
   last reason ends; without it, its race is over. */
#define HOLD_DEBUG      1
#define HOLD_PAUSE      2
void StateHoldSound(int reason, int hold, int goOn);
/* The same for the debug menu */
void __cdecl StateSetSound(int on);

/* -- pause.c -- */

/* The race has ended while it may have been paused. */
void PauseForget(void);
/* A state was loaded, maybe one of a paused race. */
void PauseLoaded(void);

/* -- smooth.c -- */

/* The next race drawn has nothing to do with the last one. */
void SmoothForget(void);

/* -- inside/winmain.cpp -- */

/* Lets the main loop start the next frame at once, also when the clock has been set back. */
void StartFrame(void);

#endif
