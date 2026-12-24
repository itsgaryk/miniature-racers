/* gametype.h -- the players and game type screens */

#ifndef GAMETYPE_H
#define GAMETYPE_H

#include "panel.h"
#include "types.h"
#include "draw2d.h"
#include "geometry.h"
#include "menu.h"
#include "text.h"

/* A model that a menu turns and draws */
typedef struct menuModel_t
{
    s32 model; /* index into g_5934e8 */
    VECTOR scale;
    SVECTOR angle;
    VECTOR pos;
    u32 *colours;
} menuModel_t; /* 0x28 */

extern u8 g_470480; /* blink timer */
extern spriteDef_t g_470488;

s32 sub_432950(void);
void sub_432cf0(void);
s32 sub_432e90(void);
void sub_433080(void);
void sub_433390(void);
s32 sub_4333f0(void);
s32 sub_4336e0(void);

#endif
