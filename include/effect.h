/* effect.h -- short-lived effects (smoke, sparks, splashes, debris, pickups, small creatures) */

#ifndef EFFECT_H
#define EFFECT_H

#include <stddef.h>
#include <stdlib.h>

#include "car.h"
#include "geometry.h"
#include "race.h"
#include "object.h"
#include "option.h"
#include "sheet.h"
#include "sprite.h"

/* Where a pickup appears */
typedef struct
{
    u16         type;               /* 0x0 */
    s16         unk_2;              /* 0x2 */
    SVECTOR     position;           /* 0x4 */
    sheet_t     *unk_c;             /* 0xc */
} pickupSpawn_t;                    /* 0x10 */

/* The members from 0x48 depend on the type */
typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    s16         life;               /* 0x4c */
    u16         frame;              /* 0x4e */
    u16         unk_50;             /* 0x50 */
    u16         unk_52;             /* 0x52 */
} effectSprite_t;                   /* most types */

typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    s16         life;               /* 0x4c */
    u16         size;               /* 0x4e */
    s32         unk_50;             /* 0x50 */
} effectTrail_t;                    /* types 6 and 8 */

typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    s16         life;               /* 0x4c */
    u16         frame;              /* 0x4e */
    u16         unk_50;             /* 0x50 */
    s16         floor;              /* 0x52 stops moving below this */
    s16         ceiling;            /* 0x54 freed above this */
} effectDrop_t;                     /* type 0x14 */

typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    s16         life;               /* 0x4c */
    u16         frame;              /* 0x4e */
    u16         width;              /* 0x50 */
    s16         car;                /* 0x52 */
} effectSkid_t;                     /* type 0x1b */

typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    SVECTOR     rotation;           /* 0x4c */
    s16         unk_54;             /* 0x54 */
    s16         life;               /* 0x56 */
} effectDebris_t;                   /* type 10 */

typedef struct
{
    SVECTOR     rotation;           /* 0x48 */
    u8          unk_50[8];          /* 0x50 */
    object_t    *shadow;            /* 0x58 */
    s16         unk_5c;             /* 0x5c */
    s16         unk_5e;             /* 0x5e frames until it comes back */
    u16         unk_60;             /* 0x60 kind */
    s16         unk_62;             /* 0x62 */
    s32         unk_64;             /* 0x64 height */
    s16         unk_68;             /* 0x68 vertical speed */
    s16         unk_6a;             /* 0x6a index into g_4cd990 */
} effectPickup_t;                   /* type 9 */

typedef struct
{
    object_t    *model;             /* 0x48 */
    SVECTOR     rotation;           /* 0x4c */
    MATRIX      matrix;             /* 0x54 */
    s16         timer;              /* 0x74 */
    s16         unk_76;             /* 0x76 */
    u16         first;              /* 0x78 path points */
    u16         current;            /* 0x7a */
    u16         last;               /* 0x7c */
    s16         unk_7e;             /* 0x7e */
    s16         unk_80;             /* 0x80 */
} effectFlyer_t;                    /* type 0xf */

typedef struct
{
    object_t    *model;             /* 0x48 */
    SVECTOR     rotation;           /* 0x4c */
    MATRIX      matrix;             /* 0x54 */
    s16         unk_74;             /* 0x74 bobbing angle */
    s16         unk_76;             /* 0x76 sound handle */
    s16         timer;              /* 0x78 */
    s16         unk_7a;             /* 0x7a */
    u16         first;              /* 0x7c path points */
    u16         current;            /* 0x7e */
    u16         last;               /* 0x80 */
} effectSwimmer_t;                  /* type 0xe */

typedef struct
{
    object_t    *model;             /* 0x48 */
    u8          unk_4c[4];          /* 0x4c */
    MATRIX      matrix;             /* 0x50 */
    s16         unk_70;             /* 0x70 */
    s16         unk_72;             /* 0x72 */
} effectProp_t;                     /* type 0x12 */

typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    u16         life;               /* 0x4c */
    u16         unk_4e;             /* 0x4e */
    s16         unk_50;             /* 0x50 */
} effectPuff_t;                     /* type 0x19 */

/* The cup of the winner's sequence */
typedef struct
{
    object_t    *lid;               /* 0x48 */
    object_t    *cup;               /* 0x4c */
    MATRIX      matrix;             /* 0x50 */
    s16         speed;              /* 0x70 of the lid */
    s16         timer;              /* 0x72 */
    s16         unk_74;             /* 0x74 */
    s16         unk_76;             /* 0x76 */
    s16         unk_78;             /* 0x78 */
} effectCup_t;

/* A sprite that flies from point to point of g_515c68 */
typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    s16         timer;              /* 0x4c */
    u8          unk_4e[6];          /* 0x4e */
    MATRIX      matrix;             /* 0x54 */
    s16         angle;              /* 0x74 */
    s16         life;               /* 0x76 */
    u8          unk_78[2];          /* 0x78 */
    u16         firstPoint;         /* 0x7a */
    u16         point;              /* 0x7c */
    u16         lastPoint;          /* 0x7e */
} effectFirework_t;                 /* type 0x15 */

typedef struct
{
    u8          unk_48[4];          /* 0x48 */
    sprite_t    *sprite;            /* 0x4c */
} effectThree_t;                    /* type 3 */

/* Something fired by a car */
typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    u16         life;               /* 0x4c */
    u16         owner;              /* 0x4e index into g_cars */
    s32         isArmed;            /* 0x50 set when it has left its owner */
} effectShot_t;                     /* type 1 */

/* Something dropped by a car */
typedef struct
{
    sprite_t    *sprite;            /* 0x48 */
    u16         owner;              /* 0x4c index into g_cars */
    u16         frame;              /* 0x4e */
    s32         isArmed;            /* 0x50 set when its owner has left it */
} effectMine_t;                     /* type 0x16 */

typedef struct effect_s
{
    s32         x;                  /* 0x00 position, 256 = one world unit */
    s32         y;                  /* 0x04 */
    s32         z;                  /* 0x08 */
    VECTOR      world;              /* 0x0c position in whole world units */
    VECTOR      last;               /* 0x18 x, y and z before the last move */
    SVECTOR     velocity;           /* 0x24 */
    sprite_t    *shadow;            /* 0x2c */
    s16         unk_30;             /* 0x30 set by sub_44b470 on impact */
    s16         unk_32;             /* 0x32 */
    sheet_t     *sheet;             /* 0x34 below it */
    s32         unk_38;             /* 0x38 non-zero while it moves */
    s32         bounces;            /* 0x3c off walls; name is a guess */
    u16         type;               /* 0x40 */
    s16         unk_42;             /* 0x42 */
    struct effect_s *next;          /* 0x44 */
    union
    {
        effectSprite_t  s;
        effectTrail_t   trail;
        effectDrop_t    drop;
        effectSkid_t    skid;
        effectDebris_t  debris;
        effectPickup_t  pickup;
        effectFlyer_t   flyer;
        effectSwimmer_t swimmer;
        effectProp_t    prop;
        effectCup_t     cup;
        effectPuff_t    puff;
        effectFirework_t firework;
        effectThree_t   three;
        effectShot_t    shot;
        effectMine_t    mine;
    } u;                            /* 0x48 */
} effect_t;

effect_t *sub_44c090(VECTOR *pos, SVECTOR *velocity);   // 0x0044c090
void sub_44c190(effect_t *e);                           // 0x0044c190
void sub_44c250(VECTOR *pos);                           // 0x0044c250
void sub_44c3a0(effect_t *e);                           // 0x0044c3a0
void sub_44c430(VECTOR *pos);                                  // 0x0044c430
void sub_44c560(VECTOR *pos, int speed);                // 0x0044c560
void sub_44c6a0(effect_t *e);                           // 0x0044c6a0
void sub_44c6f0(VECTOR *pos, int height, int angle, int unk); // 0x0044c6f0
void sub_44c7f0(effect_t *e);                           // 0x0044c7f0
void sub_44c870(VECTOR *pos, int height, int angle, int unk); // 0x0044c870
void sub_44c950(effect_t *e);                           // 0x0044c950
void sub_44c9f0(VECTOR *pos, void *tex);                // 0x0044c9f0
void sub_44cab0(effect_t *e);                           // 0x0044cab0
void sub_44cb50(int i);                                 // 0x0044cb50
void sub_44cc30(VECTOR *pos, int angle, int speed, int side); // 0x0044cc30
void sub_44cde0(effect_t *e);                           // 0x0044cde0
effect_t *sub_44cf10(int i);                            // 0x0044cf10
void sub_44d110(effect_t *e);                           // 0x0044d110
void sub_44d320(int i);                                 // 0x0044d320
void sub_44d3e0(VECTOR *pos, int heading, int side, int speed); // 0x0044d3e0
void sub_44d580(effect_t *e);                           // 0x0044d580
void sub_44d680(VECTOR *pos, int speed);                // 0x0044d680
void sub_44d770(effect_t *e);                           // 0x0044d770
void sub_44d840(car_t *car);                            // 0x0044d840
void sub_44d890(VECTOR *pos, int angle, int speed);     // 0x0044d890
void sub_44d9c0(effect_t *e);                           // 0x0044d9c0
effect_t *sub_44da00(VECTOR *pos, int kind, sheet_t *sheet, int index); // 0x0044da00
void sub_44db10(effect_t *e);                           // 0x0044db10
void sub_44dbc0(effect_t *e);                           // 0x0044dbc0
void sub_44dce0(effect_t *e);                           // 0x0044dce0
effect_t *sub_44dd10(VECTOR *pos, int unk, int height); // 0x0044dd10
void sub_44de50(effect_t *e);                           // 0x0044de50
void sub_44dee0(VECTOR *pos, int owner, int height, s16 angle, int life); // 0x0044dee0
void sub_44dfd0(effect_t *e);                           // 0x0044dfd0
void sub_44e0f0(VECTOR *pos, car_t *car);               // 0x0044e0f0
void sub_44e220(effect_t *e);                           // 0x0044e220
void sub_44e320(VECTOR *pos, car_t *car);               // 0x0044e320
void sub_44e460(effect_t *e);                           // 0x0044e460
effect_t *sub_44e540(VECTOR *pos);                      // 0x0044e540
void sub_44e630(effect_t *e);                           // 0x0044e630
void sub_44e710(VECTOR *pos);                           // 0x0044e710
void sub_44e7c0(effect_t *e);                           // 0x0044e7c0
void sub_44e840(effect_t *e);                           // 0x0044e840
effect_t *sub_44e990(object_t *model, s16 first, s16 last, s16 unk); // 0x0044e990
void sub_44ea00(effect_t *e);                           // 0x0044ea00
void sub_44ebd0(effect_t *e);                           // 0x0044ebd0
effect_t *sub_44ed50(object_t *model, s16 first, s16 last); // 0x0044ed50
void sub_44edd0(effect_t *e);                           // 0x0044edd0
effect_t *sub_44eff0(object_t *model, s16 a, s16 b);    // 0x0044eff0

extern s16 g_58f8c2;
extern s32 g_544858;
extern pickupSpawn_t g_4cd990[];
extern SVECTOR g_515c68[];              /* path points */
extern MATRIX g_4cd200;
extern MATRIX g_4cd230;

/* Per-effect sprite data: colour table, rotation, texture rectangle, id. */
extern u8 g_4720d8[];
extern u8 g_4720e4[];
extern u8 g_4720f0[];
extern u8 g_4720f8[];
extern u8 g_472120[];
extern u8 g_472128[];
extern SVECTOR g_472130;
extern u8 g_472138[];
extern s16 g_472140;
extern SVECTOR g_472148;
extern u8 g_472150[];
extern s16 g_472158;
extern SVECTOR g_472160;
extern s16 g_47216c;
extern SVECTOR g_472170;
extern u8 g_472178[];
extern s16 g_472180;
extern SVECTOR g_472188;
extern u8 g_472190[];
extern s16 g_472198;
extern SVECTOR g_4721a0;
extern u8 g_4721a8[];
extern s16 g_4721ac;
extern SVECTOR g_4721b0;
extern u8 g_4721b8[];
extern s16 g_4721c0;
extern SVECTOR g_4721c8;
extern u8 g_4721d0[];
extern u8 g_4721d4[];
extern s16 g_4721d8;
extern SVECTOR g_4721e0;
extern u8 g_4721f0[];
extern u8 g_4721f8[];
extern SVECTOR g_472200;
extern u8 g_472208[];
extern SVECTOR g_472210;
extern u8 g_472218[];
extern s32 g_472220;
extern SVECTOR g_472228;
extern u8 g_472230[];
extern s16 g_472238;
extern SVECTOR g_472240;
extern u8 g_472248[];
extern s16 g_47224c;
extern SVECTOR g_472250;
extern u8 g_472258[];
extern s16 g_472260;
extern SVECTOR g_472268;
extern u8 g_472270[];
extern s16 g_472278;
extern s16 g_47227c;
extern color_t g_4cd22c;
extern color_t g_4cd250;

#endif
