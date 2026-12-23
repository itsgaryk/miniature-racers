/* trackobj.h -- winner's cup, fireworks, name entry, keyboard and controllers, track objects */

#ifndef TRACKOBJ_H
#define TRACKOBJ_H

#include "video.h"
#include "sndevent.h"
#include "charsel.h"
#include "menu.h"
#include "scene.h"
#include "draw2d.h"
#include "powerups.h"
#include "car.h"
#include "loader.h"
#include "gamemath.h"
#include "carphys.h"
#include "raster.h"
#include "trackmap.h"
#include "types.h"
#include "geometry.h"
#include "game.h"
#include "object.h"
#include "sheet.h"
#include "sprite.h"
#include "effect.h"

/* A screen of the menu tables. */
#define MAX_JOYSTICKS   16
#define NUM_CONTROLS    16

/* What the joysticks report. An entry is a mask of buttons, or -1 without a joystick. */
typedef struct
{
    s32         count;
    u32         state[MAX_JOYSTICKS];
} joystickState_t;

/* The buttons of a pad for each control */
typedef s32 controls_t[NUM_CONTROLS];

typedef struct
{
    void (*enter)(void);
    s32 next;
} screenEntry_t;

typedef struct
{
    s32 (*unk_00)(void);
    s32 (*unk_04)(void);
    s32 (*run)(void);
} screen_t;

typedef struct
{
    s32 x, y;
    u16 sprite;                 /* 0x8000: flag */
    u16 unk_0a;
    s32 unk_0c;
} nameDecor_t;

typedef struct
{
    s32 model;                  /* 0x00 */
    VECTOR scale;                /* 0x04 */
    SVECTOR rot;                /* 0x10 */
    VECTOR pos;                  /* 0x18 */
    void *light;                /* 0x24 */
} trackObj_t;

void sub_44f0a0(effect_t *cup);
effect_t *sub_44f160(object_t *object, object_t *object2, s16 speed, s32 unk_4);
void sub_44f220(s16 visible);
void sub_44f280(effect_t *cup);
effect_t *sub_44f6b0(VECTOR *pos, SVECTOR *rot);
void sub_44f790(effect_t *puff);
void sub_44f830(effect_t *firework);
effect_t *sub_44f940(u16 first, u16 last, s16 timer);
void sub_44fa30(effect_t *firework);
void sub_44fc10(effect_t *caster, groundHit_t *ground);
void sub_44fd70(textBox_t *item, s32 selected);
void sub_44fde0(s32 screen);
void sub_44fe00(u8 key);
s32 sub_44fed0(void);
void sub_44fef0(u8 key);
void sub_44ffb0(void);
void sub_44ffd0(void);
void sub_44ffe0(void);
s32 sub_44fff0(void);
void sub_450000(void);
void sub_450230(void);
void sub_4505a0(s32 cameraX, s32 cameraY);
image_t *sub_450810(s32 col, s32 row);
void sub_450990(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, u16 z);
void sub_450a30(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, u16 z, u16 unk);
void sub_450af0(void);
u8 *sub_450bc0(void);
joystickState_t *sub_450bd0(void);           /* what the joysticks report */
controls_t *sub_450be0(void);               /* the control settings of each pad */
void sub_450bf0(char c);
void sub_450ca0(char c);
void sub_450cc0(void);
s32 sub_450d20(s32 player);
s32 sub_450e60(s32 pad);
u16 sub_450eb0(void);
void sub_450f60(u8 *map);
s32 sub_450f80(u16 mask);
u16 sub_450fa0(u8 *map);
void sub_450fd0(s32 split);
void sub_451060(s32 split, s32 slot, u16 keys, s32 connected);
u16 sub_451180(s32 index);
void sub_451190(void);
s32 sub_4512c0(void);
void sub_4512f0(trackObj_t *object);

/* This unit's data. */
extern s16 g_472288;            /* lid angle */
extern s16 g_47228c;
extern u8 g_472290;
extern s16 g_472294;
extern s16 g_472298;
extern s16 g_47229c;
extern u8 g_4722a0[4];          /* puff colour */
extern u8 g_4722a8;
extern u8 g_4722ac;
extern s16 g_4722b4;
extern screen_t g_4722b8[];
extern screenEntry_t g_472370[];
extern u16 g_472430;            /* pulse phase */
extern s32 g_472434;
extern s32 g_472a38[28];
extern s32 g_472aa8[28];
extern s32 g_472b18[28];
extern u8 g_472b88[];
extern s16 g_472bb8[3][14];     /* key codes */
extern controls_t g_472c10[8];          /* pad button masks */
extern s32 g_473050;            /* typing a name */
extern s32 g_473054;            /* Enter presses */
extern spriteDef_t g_473058;           /* message item */
extern s16 g_4739b8[];
extern u8 g_474168[];           /* allowed name characters */
extern s16 g_4cd220;            /* sound handles */
extern s16 g_4cd224;
extern s16 g_4cd228;
extern u16 g_4cd258;
extern u16 g_4cd25c;
extern char g_4cd260[];
extern textBox_t g_4cd288;           /* message item */
extern u16 g_4cd2ac;
extern u16 g_4cd2b0;
/* Data of other units, owner not yet known. */
extern s32 g_5171a4;            /* distance to the nearest exit */
extern s32 g_5171a8;            /* name entry camera */
extern s32 g_5171ac;
extern u16 *g_519214;
extern nameDecor_t *g_519240;
extern u16 g_519244;
extern u16 g_5200b4[];
extern s32 g_5200c4;
extern u8 g_5443f0[256];        /* DirectInput key states */
extern char g_5444f0[];         /* name being typed */
extern joystickState_t g_544530;
extern char *g_544574;
extern u8 g_544578;
extern u8 g_544580[8];

#endif
