/* overlay.h -- cars drawn from recorded or received state rather than simulated (0x453460 on)
 *
 * The unit's name comes from config/units.csv. What it does is read from the code: each frame it
 * copies 0x44 bytes of state per car and draws the car and its weapon effects from them.
 */

#ifndef OVERLAY_H
#define OVERLAY_H

#include "geometry.h"
#include "hud.h"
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

/* one car's state as it is handed to sub_454090 */
typedef struct
{
    s32         flags;              /* 0x00 */
    shortVec_t  position;           /* 0x04 */
    s16         unk_a;              /* 0x0a */
    shortVec_t  rotation;           /* 0x0c */
    s16         unk_12;             /* 0x12 a heading, or a count of frames */
    s16         height;             /* 0x14 subtracted from z, 256 = one unit */
    s16         depth;              /* 0x16 drawing depth override, 0 for none */
    s16         unk_18;             /* 0x18 */
    s16         enginePitch;        /* 0x1a */
    s16         engineVolume;       /* 0x1c */
    s16         weapon;             /* 0x1e */
    s16         unk_20;             /* 0x20 */
    s16         unk_22;             /* 0x22 */
    s16         matrix[3][3];       /* 0x24 rotation part of a MATRIX */
    s16         unk_36;             /* 0x36 */
    s16         size;               /* 0x38 */
    s16         unk_3a;             /* 0x3a speed */
    s16         unk_3c;             /* 0x3c speed */
    s8          sheet;              /* 0x3e index into g_sheetPool, -1 for none */
    s8          rank;               /* 0x3f for g_race.unk_61c or unk_5fc */
    s8          energy;             /* 0x40 value, 0x80 for the other style */
    s8          unk_41;             /* 0x41 car_t.unk_280, picks the image of the icon */
    u8          unk_42[2];          /* 0x42 */
} overlayState_t;                   /* 0x44 */

typedef struct overlay_s
{
    overlayState_t state;           /* 0x000 */
    groundHit_t ground;             /* 0x044 */
    sprite_t    *sprite;            /* 0x06c */
    u8          unk_70[4];          /* 0x070 */
    struct icon_s *icon;            /* 0x074 the car's ranking icon */
    s32         unk_78;             /* 0x078 set to 0 by sub_44cde0 */
    s32         lastSize;           /* 0x07c */
    s16         slot;               /* 0x080 draw slot */
    s16         frontSlot;          /* 0x082 draw slot used when in front */
    s16         unk_84;             /* 0x084 countdown */
    s16         unk_86;             /* 0x086 */
    s16         unk_88;             /* 0x088 drawing depth, given to the effects of its weapons */
    s16         car;                /* 0x08a car number */
    s16         lastWeapon;         /* 0x08c */
    u8          unk_8e[0x84];       /* 0x08e */
    s16         engineSample;       /* 0x112 -1 for none */
    u8          unk_114[6];         /* 0x114 */
    s16         unk_11a;            /* 0x11a */
    s16         unk_11c;            /* 0x11c */
    u8          unk_11e[2];         /* 0x11e */
} overlay_t;                        /* 0x120 */

extern SVECTOR g_4cd300;
extern VECTOR g_4cd308;
extern VECTOR g_4cd318;
extern SVECTOR g_4cd328;
extern SVECTOR g_4cd338;
extern overlay_t g_543ae0[MAX_CARS];

/* other units */
void sub_411d40(groundHit_t *ground, s32 column, s32 row);
s32 sub_456320(sheet_t *sheet, s32 angle);

/* this unit */
void sub_453ef0(MATRIX *camera);
void sub_454090(overlayState_t *states);
void sub_454360(camera_t *view);
void sub_454400(overlay_t *overlay, MATRIX *camera);
s32 sub_454540(overlay_t *overlay);
void sub_4545e0(overlay_t *overlay);
void sub_453460(void);

void sub_4547b0(s32 a, s32 b);

#endif
