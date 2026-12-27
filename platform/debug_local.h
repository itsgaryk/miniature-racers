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
void __cdecl StateSetSound(int on);

/* -- smooth.c -- */

/* The next race drawn has nothing to do with the last one. */
void SmoothForget(void);

/* -- inside/winmain.cpp -- */

/* Lets the main loop start the next frame at once, also when the clock has been set back. */
void StartFrame(void);

#endif
