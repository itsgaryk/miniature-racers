/* Declarations for the vehicle selection, title bar and camera code. */
#ifndef VEHICLE_H
#define VEHICLE_H

#include <stdlib.h>
/* frontend.h lacks the font argument of sub_4323F0. */
#define sub_4323F0 frontend_sub_4323F0
#include "frontend.h"
#undef sub_4323F0
void sub_4323F0(Panel *panel, void *font, int x, int y, int width, int height);

/* Declared in several of the files that include this. */
void sub_44FFB0(void);
extern int g_50D2A8;
extern int g_50D3FC;
extern int g_50D400;

int sub_429550(int angle);
int sub_4295B0(int angle);

#endif
