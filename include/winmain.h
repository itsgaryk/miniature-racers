/* winmain.h -- the application window, message loop and frame timing */

#ifndef WINMAIN_H
#define WINMAIN_H

#include <windows.h>
#include "loader.h"
#include "types.h"

/* menu command identifiers (names are guesses) */
#define IDM_TOGGLE_SHADOWS  0x9c46
#define IDM_HIGH_RES        0x9c47

extern level_t *g_level;                                // 0x0047bdcc
extern s32 g_58f864;                                    // current time in ms

s32 sub_43e650(HINSTANCE instance, HINSTANCE previous, int show, LPSTR commandLine);
void sub_43e8d0(s32 open);
s32 sub_43e910(void);
void sub_43e940(void);
void sub_43ebf0(void);
void sub_43ec00(s32 width, s32 height);
void sub_43ec80(void);
LRESULT CALLBACK sub_43ec90(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

#endif
