/* overlay.h -- cars drawn from recorded or received state rather than simulated (0x453460 on)
 *
 * The unit's name comes from config/units.csv. What it does is read from the code: each frame it
 * copies 0x44 bytes of state per car and draws the car and its weapon effects from them.
 */

#ifndef OVERLAY_H
#define OVERLAY_H

#include "effect.h"
#include "geometry.h"
#include "hud.h"
#include "netmsg.h"
#include "racecamera.h"
#include "sheet.h"
#include "sprite.h"
#include "option.h"

/* overlayState_t.flags */
#define OVERLAY_DRAW        0x20
#define OVERLAY_FRONT       0x40
#define OVERLAY_NO_FALL     0x1000
#define OVERLAY_RAISED      0x2000
#define OVERLAY_KEEP_11C    0x4000

/* the sprite of an effect that has only one */
typedef struct
{
    sprite_t    *sprite;            /* 0x0 */
    s16         angle;              /* 0x4 */
    s16         timer;              /* 0x6 also the size in the last effect */
    s16         size;               /* 0x8 */
    s16         unk_a;              /* 0xa rising speed, or frames left */
    s16         unk_c;              /* 0xc */
    s16         sound;              /* 0xe */
    s16         tick;               /* 0x10 */
    s16         frame;              /* 0x12 */
} overlaySprite_t;                  /* 0x14 */

typedef union
{
    overlaySprite_t single;
    struct effect_s *parts[EFFECT_PARTS];
} overlayEffect_t;                  /* 0x50 */

typedef struct overlay_s
{
    overlayState_t state;           /* 0x000 */
    groundHit_t ground;             /* 0x044 */
    sprite_t    *sprite;            /* 0x06c */
    struct icon_s *unk_70;          /* 0x070 */
    struct icon_s *icon;            /* 0x074 the car's ranking icon */
    effect_t    *skid;              /* 0x078 from sub_44cf10; set to 0 by sub_44cde0 */
    s32         lastSize;           /* 0x07c */
    s16         slot;               /* 0x080 draw slot */
    s16         frontSlot;          /* 0x082 draw slot used when in front */
    s16         unk_84;             /* 0x084 countdown to the next effect */
    s16         unk_86;             /* 0x086 angle of the next effect */
    s16         unk_88;             /* 0x088 drawing depth, given to the effects of its weapons */
    s16         car;                /* 0x08a car number */
    s16         lastWeapon;         /* 0x08c what the members up to 0x10c were set up for */
    u8          unk_8e[2];          /* 0x08e */
    overlayEffect_t effect;         /* 0x090 */
    s16         partDelay;          /* 0x0e0 */
    s16         partTimer;          /* 0x0e2 */
    s16         partCount;          /* 0x0e4 */
    u8          unk_e6[6];          /* 0x0e6 */
    s16         partHeight;         /* 0x0ec */
    u8          unk_ee[2];          /* 0x0ee */
    s16         unk_f0;             /* 0x0f0 frames left */
    s16         unk_f2;             /* 0x0f2 frame, distance or draw slot */
    union
    {
        sprite_t *sprite;
        s16     timer;
    } u;                            /* 0x0f4 */
    sprite_t    *unk_f8;            /* 0x0f8 */
    u8          unk_fc[8];          /* 0x0fc */
    s16         unk_104;            /* 0x104 */
    s16         unk_106;            /* 0x106 */
    s16         sound;              /* 0x108 -1 for none */
    u8          unk_10a[2];         /* 0x10a */
    s32         volume;             /* 0x10c */
    s16         spinVoice;          /* 0x110 the sounds of the car, -1 for none */
    s16         engineVoice;        /* 0x112 */
    s16         engineSound;        /* 0x114 */
    s16         surfaceVoice;       /* 0x116 */
    s16         surfaceSound;       /* 0x118 0 for none */
    s16         model;              /* 0x11a */
    s16         unk_11c;            /* 0x11c */
    s16         hornVoice;          /* 0x11e */
} overlay_t;                        /* 0x120 */

extern SVECTOR g_4cd300;
extern VECTOR g_4cd308;
extern VECTOR g_4cd318;
extern SVECTOR g_4cd328;
extern SVECTOR g_4cd338;
extern overlay_t g_543ae0[MAX_CARS];

extern SVECTOR g_473190;

/* other units */
void sub_411d40(groundHit_t *ground, s32 column, s32 row);
s32 sub_456320(sheet_t *sheet, s32 angle);


/* this unit */
void sub_453460(void);
void sub_453ef0(MATRIX *camera);
void sub_454090(overlayState_t *states);
void sub_454360(camera_t *view);
void sub_454400(overlay_t *overlay, MATRIX *camera);
s32 sub_454540(overlay_t *overlay);
void sub_4545e0(overlay_t *overlay);

#endif
