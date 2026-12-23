/* music.h -- music unit (0x0045e3b0) */

#ifndef MUSIC_H
#define MUSIC_H

#include "types.h"

void sub_45eed0(s32 music, s32 loop);
void sub_45ee90(void);
void sub_45f020(void);
void sub_45f170(void);
void sub_45f320(void);
void sub_45f340(s32 track);
void sub_45f420(void);
#include <windows.h>

void sub_45f190(HWND window);
void sub_45f290(WPARAM wParam, LPARAM lParam);
void sub_45f2c0(void);

#endif
