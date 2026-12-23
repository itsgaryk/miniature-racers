/* overlay.h -- cars drawn from recorded or received state rather than simulated (0x453460 on)
 *
 * The unit's name comes from config/units.csv. What it does is read from the code: each frame it
 * copies 0x44 bytes of state per car and draws the car and its weapon effects from them.
 */

#ifndef OVERLAY_H
#define OVERLAY_H

#include "geometry.h"
#include "hud.h"
#include "sheet.h"
#include "sprite.h"

/* overlayState_t.flags */
#define OVERLAY_DRAW        0x20
#define OVERLAY_FRONT       0x40
#define OVERLAY_NO_FALL     0x1000
#define OVERLAY_RAISED      0x2000
#define OVERLAY_KEEP_11C    0x4000

/* a position without SVECTOR's padding word */
typedef struct
{
    s16 x, y, z;
} shortVec_t;                       /* 0x6 */

/* one car's state as it is handed to sub_454090 */
typedef struct
{
    s32         flags;              /* 0x00 */
    shortVec_t  position;           /* 0x04 */
    s16         unk_a;              /* 0x0a */
    SVECTOR     rotation;           /* 0x0c */
    s16         height;             /* 0x14 subtracted from z, 256 = one unit */
    s16         depth;              /* 0x16 drawing depth override, 0 for none */
    u8          unk_18[6];          /* 0x18 */
    s16         weapon;             /* 0x1e */
    s16         unk_20;             /* 0x20 */
    s16         unk_22;             /* 0x22 */
    s16         matrix[3][3];       /* 0x24 rotation part of a MATRIX */
    s16         unk_36;             /* 0x36 */
    s16         size;               /* 0x38 */
    u8          unk_3a[4];          /* 0x3a */
    s8          sheet;              /* 0x3e index into g_sheetPool, -1 for none */
    u8          unk_3f[5];          /* 0x3f */
} overlayState_t;                   /* 0x44 */

typedef struct
{
    overlayState_t state;           /* 0x000 */
    groundHit_t ground;             /* 0x044 */
    sprite_t    *sprite;            /* 0x06c */
    u8          unk_70[0xc];        /* 0x070 */
    s32         lastSize;           /* 0x07c */
    s16         slot;               /* 0x080 draw slot */
    s16         frontSlot;          /* 0x082 draw slot used when in front */
    s16         unk_84;             /* 0x084 countdown */
    s16         unk_86;             /* 0x086 */
    u8          unk_88[4];          /* 0x088 */
    s16         lastWeapon;         /* 0x08c */
    u8          unk_8e[0x8c];       /* 0x08e */
    s16         unk_11a;            /* 0x11a */
    s16         unk_11c;            /* 0x11c */
    u8          unk_11e[2];         /* 0x11e */
} overlay_t;                        /* 0x120 */

/* what sub_454360 uses of a camera */
typedef struct
{
    u8          unk_0[0x1c];        /* 0x00 */
    s32         z;                  /* 0x1c */
    u8          unk_20[0x34];       /* 0x20 */
    s32         unk_54;             /* 0x54 */
    s32         started;            /* 0x58 */
} overlayView_t;

extern SVECTOR g_4cd300;
extern VECTOR g_4cd308;
extern VECTOR g_4cd318;
extern SVECTOR g_4cd328;
extern SVECTOR g_4cd338;
extern s32 g_50d514;                /* screen offset */
extern s32 g_50d518;
extern overlay_t g_543ae0[MAX_CARS];

/* other units */
void sub_408e80(sprite_t *sprite, s32 width, s32 height);
void sub_411d40(groundHit_t *ground, s32 column, s32 row);
void sub_456320(sheet_t *sheet, s32 z);
void sub_4577a0(overlayView_t *view, u16 value);
void sub_457be0(overlayView_t *view, s32 x, s32 y, s32 z);
void sub_457f40(overlayView_t *view);

/* this unit */
void sub_453ef0(MATRIX *camera);
void sub_454090(overlayState_t *states);
void sub_454360(overlayView_t *view);
void sub_454400(overlay_t *overlay, MATRIX *camera);
s32 sub_454540(overlay_t *overlay);
void sub_4545e0(overlay_t *overlay);

#endif
