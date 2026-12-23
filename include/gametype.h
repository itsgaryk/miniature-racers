/* gametype.h -- the players and game type screens */

#ifndef GAMETYPE_H
#define GAMETYPE_H

#include "draw2d.h"
#include "geometry.h"
#include "menu.h"
#include "text.h"

/* A model that a menu turns and draws */
typedef struct menuModel_t
{
    s32 model; /* index into g_5934e8 */
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    SVECTOR angle;
    s32 x;
    s32 y;
    s32 z;
    u32 *colours;
} menuModel_t; /* 0x28 */

extern u8 g_470480; /* blink timer */
extern spriteDef_t g_470488;
extern panel_t g_gametype_5176b8;
extern textBox_t g_gametype_5176dc[7];
extern menuModel_t g_gametype_5176f8;
extern void *g_gametype_51771c;
extern light_t g_gametype_517720; /* three 3D models */
extern light_t g_gametype_51773c;
extern light_t g_gametype_517758;
extern s8 g_gametype_517774[18];
extern u8 g_gametype_517786;
extern u8 g_gametype_517787;
extern u8 g_gametype_517788; /* tween ids */
extern u8 g_gametype_517789;
extern u8 g_gametype_51778a;
extern panel_t g_gametype_5177ec[7];
extern panel_t g_gametype_5179ac;
extern u8 g_gametype_5179ec; /* state */
extern u8 g_gametype_5179ed; /* tween ids */
extern u8 g_gametype_5179ee;
extern u8 g_gametype_5179f0; /* number of entries */

s32 sub_432950(void);
void sub_432cf0(void);
s32 sub_432e90(void);
void sub_433080(void);
void sub_433390(void);
s32 sub_4333f0(void);
s32 sub_4336e0(void);

#endif
