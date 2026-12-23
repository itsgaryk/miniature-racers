/* sound.h -- objects placed in the scene, playing samples, collision maps */

#ifndef SOUND_H
#define SOUND_H

#include "geometry.h"
#include "object.h"
#include "sheet.h"

/* INTERIM SHARED TYPES: another lane needs vec3_t too, so it belongs in geometry.h. */

/* A position without the pad of VECTOR. Local variables prove the 12 byte size. */
typedef struct
{
    s32         vx;                 /* 0x0 */
    s32         vy;                 /* 0x4 */
    s32         vz;                 /* 0x8 */
} vec3_t;

/* end INTERIM SHARED TYPES */

/* An object that moves, linked by index into the list of used or free ones */
typedef struct
{
    MATRIX      local;              /* 0x00 */
    MATRIX      world;              /* 0x20 */
    SVECTOR     rot;                /* 0x40 */
    SVECTOR     pos;                /* 0x48 */
    s32         model;              /* 0x50 */
    s32         unk_54;             /* 0x54 */
    s16         unk_58;             /* 0x58 drawn only if not zero */
    s16         unk_5a;             /* 0x5a */
    s32         unk_5c;             /* 0x5c */
    s32         unk_60;             /* 0x60 */
    sheet_t     *owner;             /* 0x64 */
    s32         next;               /* 0x68 */
    s32         unk_6c;             /* 0x6c */
    u32         *colours;           /* 0x70 */
} worldObject_t;                    /* 0x74 */

/* One face of a model, followed by its vertices */
typedef struct
{
    u16         size;               /* 0x0 bytes from this face to the next */
    u16         vertices;           /* 0x2 */
    u16         unk_4;              /* 0x4 */
    u16         flags;              /* 0x6 */
} face_t;

#define FACE_DOUBLE     0x8000      /* needs two sets of colours; the name is a guess */

typedef struct
{
    s32         unk_0;              /* 0x00 */
    s32         faceCount;          /* 0x04 */
    u8          unk_8[0xc];         /* 0x08 */
    face_t      *faces;             /* 0x14 */
} model_t;

typedef struct
{
    u8          x0;                 /* 0x0 */
    u8          y0;                 /* 0x1 */
    u8          x1;                 /* 0x2 */
    u8          y1;                 /* 0x3 */
} bounds_t;

/* One line that stops cars, in one square of a model's collision map */
typedef struct
{
    bounds_t    bounds;             /* 0x0 */
    u8          unk_4;              /* 0x4 */
    u8          unk_5;              /* 0x5 */
    s16         unk_6;              /* 0x6 */
    s16         unk_8;              /* 0x8 */
} collisionLine_t;                  /* 0xa */

typedef struct
{
    s16         width;              /* 0x00 squares */
    s16         height;             /* 0x02 */
    s16         unk_4;              /* 0x04 */
    s16         unk_6;              /* 0x06 */
    collisionLine_t **cells;        /* 0x08 the first line of each square */
    s32         unk_c;              /* 0x0c a scale, 4096 = 1.0 */
    s32         scale;              /* 0x10 the scale as drawn */
    u8          *counts;            /* 0x14 the number of lines in each square; NULL if no map */
} collisionMap_t;                   /* 0x18 */

/* How much of the shared collision tables is in use */
typedef struct
{
    s32         lines;              /* 0x0 */
    s32         cells;              /* 0x4 */
    s32         maps;               /* 0x8 */
} collisionTotals_t;

/* The jolt that shakes the view. sub_41ccc0 bounces it once a frame until it has died down. */
typedef struct
{
    SVECTOR     offset;             /* 0x00 */
    vec3_t      pos;                /* 0x08 vz only */
    s32         speed;              /* 0x14 */
    s32         time;               /* 0x18 frames */
    s32         dirX;               /* 0x1c */
    s32         dirY;               /* 0x20 */
    s32         active;             /* 0x24 */
} shake_t;

/* Only the first member is known. The code shows that it is part of a larger struct. */
typedef struct
{
    s32         unk_0;              /* 0x0 */
} raceSetup_t;

typedef struct
{
    s16         id;                 /* 0x0 */
    s16         pitch;              /* 0x2 */
    s16         volume;             /* 0x4 */
} sampleInfo_t;

typedef struct
{
    s16         id;                 /* 0x0 */
    s16         pitch;              /* 0x2 */
    u16         volume;             /* 0x4 */
} uiSampleInfo_t;

#define MAX_COLLISION_MAPS  70
#define MAX_COLLISION_CELLS 1600
#define MAX_COLLISION_LINES 3000

extern s16 g_46de40[];
extern sampleInfo_t g_46ded8[];
extern uiSampleInfo_t g_46e170[];
extern s32 g_4734c8;
extern MATRIX g_4734f8;
extern MATRIX g_47b810;
extern MATRIX g_47b830;
extern MATRIX g_47b850;
extern SVECTOR g_47b890;
extern worldObject_t g_4cdcb0[];
extern collisionLine_t *g_4d1e00[];
extern collisionMap_t g_50ca30[MAX_COLLISION_MAPS];
extern vec3_t g_50d27c;
extern s32 g_50d2dc;
extern s32 g_50d320;
extern s32 g_50d3dc;
extern shake_t g_50d430;
extern s32 g_50d460;
extern object_t *g_50d470;
extern MATRIX g_50d47c;
extern MATRIX g_50d49c;
extern MATRIX g_50d4bc;
extern s32 g_50d594;
extern s32 g_50d598;
extern s32 g_50d59c;
extern s32 g_50d5a0;
extern s32 g_50d5a4;
extern s32 g_50d5a8;
extern s16 g_50d5ac[];
extern collisionTotals_t g_50db5c;
extern collisionLine_t g_53b610[];
extern u8 g_542b40[];
extern raceSetup_t g_5930e0;
extern model_t *g_5934e8[];
extern u8 *g_593ce8[];

void sub_40adb0(model_t *model, s32 arg2, u32 *colours);
void sub_41b8b0(void);
void sub_41bce0(s32 model, u32 *colours, MATRIX *m, s32 arg4);
s32 sub_429550(s32 angle);
s32 sub_4295b0(s32 angle);
s32 sub_429610(s32 angle);
void sub_444320(s32 sample, s32 handle, s32 pitch, s32 volume, s32 flags);
void sub_444450(s32 sample, s32 handle);
void sub_444490(s32 sample, s32 handle, s32 volume);
void sub_4444f0(s32 sample, s32 handle, s32 pitch);
s32 sub_449410(SVECTOR *v, MATRIX *m, s32 radius);
MATRIX *sub_4495b0(SVECTOR *rot, MATRIX *m);
MATRIX *sub_449760(s32 angle, MATRIX *m);
MATRIX *sub_449870(MATRIX *m, vec3_t *scale);
MATRIX *sub_449940(MATRIX *m0, MATRIX *m1);
MATRIX *sub_449cd0(MATRIX *m0, MATRIX *m1, MATRIX *out);
void sub_45f300(s32 volume);

void sub_41c470(void);
void sub_41c630(MATRIX *m, s16 *src);
void sub_41c670(s32 object, s16 value);
void sub_41c690(MATRIX *view);
void sub_41c710(worldObject_t *object, MATRIX *view);
void sub_41c800(void);
void sub_41c850(s32 index, SVECTOR *pos, SVECTOR *rot);
void sub_41c8b0(s32 index, SVECTOR *rot);
void sub_41c8f0(s32 object, MATRIX *m);
void sub_41c910(s32 object, sheet_t *owner);
void sub_41c930(void);
object_t *sub_41c980(void);
void sub_41c9b0(object_t *object);
void sub_41ca10(void);
void sub_41ca60(object_t *object);
object_t *sub_41cb00(s32 model, SVECTOR *rot, SVECTOR *pos, sheet_t *sheet);
void sub_41cc40(object_t *object, SVECTOR *pos, SVECTOR *rot);
void sub_41ccc0(void);
void sub_41cdc0(s32 strength);
void sub_41ce00(void);
void sub_41ce70(MATRIX *view);
void sub_41cf20(object_t *object, MATRIX *view);
void sub_41d010(void);
void sub_41d040(void);
s32 sub_41d050(s32 dx, s32 dy, s32 dz);
void sub_41d070(s16 sample, s32 handle, s16 pitch, s16 volume, vec3_t *pos);
s16 sub_41d140(s16 looped, s16 sample, s32 handle, s16 pitch, s16 volume, vec3_t *pos);
void sub_41d230(s16 sample, s32 handle, s16 pitch);
void sub_41d250(s16 sample, s32 handle, vec3_t *pos, s16 volume);
void sub_41d2d0(vec3_t *pos, s16 volume, s16 minimum);
void sub_41d350(s16 sample, s32 handle);
void sub_41d360(void);
void sub_41d370(s32 arg1);
void sub_41d380(s32 arg1);
void sub_41d390(void);
void sub_41d3a0(void);
void sub_41d3b0(s16 sample, s32 handle);
void sub_41d3f0(void);
s32 sub_41d480(u8 *data, u16 size);
void sub_41d4b0(u8 *data, collisionMap_t *map);

#endif
