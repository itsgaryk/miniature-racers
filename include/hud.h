/* Types and globals of the unit at 0x40cff0-0x40e85e: track pickups, the chase
 * camera and per-car handling values.  The file name follows the progress
 * table; the unit draws no HUD of its own.
 *
 * car_t, game_t, MATRIX and friends are provisional: replace them with the shared
 * headers when those exist.
 */
#ifndef HUD_H
#define HUD_H

#include <stdio.h>
#include <stdlib.h>

#include "geometry.h"

/* three whole or 24.8 coordinates, without libgte's padding word */
typedef struct vec3_t
{
    s32 vx, vy, vz;
} vec3_t;

typedef struct screenXY_t
{
    s16 x, y;
} screenXY_t;

typedef struct objAnim_t
{
    u8 pad_00[0x14];
    s32 unk_14;                 /* sound/effect handle, -1 when none */
    u8 pad_18[0x64 - 0x18];
    s32 unk_64;
    s16 unk_68;
    u8 pad_6a[0x6c - 0x6a];
    s32 unk_6c;
} objAnim_t;

/* scene object of a pickup */
typedef struct pickupObj_t
{
    s32 x, y, z;                /* 24.8 fixed point */
    s32 unk_0c, unk_10, unk_14; /* whole units of x, y, z */
    u8 pad_18[0x24 - 0x18];
    s16 unk_24;
    s16 unk_26;
    s16 unk_28;
    u8 pad_2a[0x38 - 0x2a];
    s32 unk_38;
    u8 pad_3c[0x40 - 0x3c];
    s16 unk_40;
    u8 pad_42[0x58 - 0x42];
    objAnim_t *unk_58;
    u8 pad_5c[0x5e - 0x5c];
    s16 unk_5e;               /* countdown */
    u8 pad_60[0x6a - 0x60];
    u8 unk_6a;
} pickupObj_t;

typedef struct pickup_t
{
    u16 type;
    u8 pad_02[8 - 2];
    pickupObj_t *obj;                   /* 0x08 */
    s16 car;                  /* 0x0c: holder, -1 when free */
    s16 lastCar;              /* 0x0e */
    struct pickup_t *next;        /* 0x10 */
} pickup_t;

/* 16-byte pickup placement record */
typedef struct pickupSpawn_t
{
    u16 type;
    s16 unk_02;
    s16 x, y, z;
    s16 unk_0a;
    s32 unk_0c;
} pickupSpawn_t;

typedef struct carView_t
{
    u8 pad_00[0x6e];
    s16 unk_6e;
    u8 pad_70[0x96 - 0x70];
    s16 unk_96;
} carView_t;

typedef struct carUnk168_t
{
    u8 pad_00[0xc0];
    s16 unk_c0;
    s16 unk_c2;
} carUnk168_t;

typedef struct carUnk12c_t
{
    u8 pad_00[6];
    u8 unk_06;
} carUnk12c_t;

typedef struct car_t
{
    vec3_t at;                  /* 24.8 fixed point */
    u8 pad_0c[0x1c - 0xc];
    s32 unk_1c;
    u8 pad_20[0x28 - 0x20];
    s32 unk_28;
    s32 unk_2c;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3c;
    u8 pad_40[0x54 - 0x40];
    s32 unk_54;
    MATRIX unk_58;
    u8 pad_78[0x84 - 0x78];
    s32 unk_84;
    u8 pad_88[0x8e - 0x88];
    s16 unk_8e;
    s16 unk_90;
    s16 unk_92;
    s32 unk_94;
    s32 unk_98;
    u8 pad_9c[0xa0 - 0x9c];
    s32 unk_a0;
    s32 unk_a4;
    u8 pad_a8[0xac - 0xa8];
    s32 unk_ac;
    u8 pad_b0[0xe8 - 0xb0];
    s32 unk_e8;
    u8 pad_ec[0xf0 - 0xec];
    vec3_t pos;                 /* 0xf0 */
    SVECTOR unk_fc;
    carView_t *unk_104;
    void *unk_108;
    u8 pad_10c[0x12c - 0x10c];
    carUnk12c_t *unk_12c;
    u8 pad_130[0x138 - 0x130];
    s16 unk_138;              /* handling table index */
    s16 unk_13a;
    s16 unk_13c;
    s16 unk_13e;
    s16 unk_140;              /* 4.12 catch-up factor */
    u8 pad_142[0x150 - 0x142];
    s32 unk_150;
    s32 unk_154;
    s32 unk_158;
    u8 pad_15c[0x162 - 0x15c];
    s16 unk_162;
    u8 pad_164[0x168 - 0x164];
    carUnk168_t *unk_168;
    u8 pad_16c[0x16e - 0x16c];
    s16 unk_16e;
    u8 pad_170[0x172 - 0x170];
    s16 unk_172;
    u8 pad_174[0x190 - 0x174];
    s16 unk_190;
    u8 pad_192[0x1f8 - 0x192];
    s32 unk_1f8;
    s16 unk_1fc;
    s16 unk_1fe;
    s16 unk_200;
    u8 pad_202[0x204 - 0x202];
    s32 unk_204;
    s32 unk_208;
    s16 unk_20c;
    u8 pad_20e[0x210 - 0x20e];
    s32 unk_210;
    s32 unk_214;
    s32 unk_218;
    u8 pad_21c[0x22c - 0x21c];
    s32 unk_22c;
    s32 unk_230;
    s32 unk_234;
    s32 unk_238;
    u8 pad_23c[0x23e - 0x23c];
    s16 index;                /* 0x23e */
    u8 pad_240[0x280 - 0x240];
    s16 unk_280;
    u8 pad_282[0x284 - 0x282];
    s32 unk_284;
    u8 pad_288[0x28c - 0x288];
    s32 unk_28c;
    u8 pad_290[0x298 - 0x290];
    s32 unk_298;
    u8 pad_29c[0x2a8 - 0x29c];
} car_t;

/* handling values of one car class in the game-data table */
typedef struct carTuning_t
{
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09[3];
} carTuning_t;

typedef struct game_t
{
    u8 pad_00[0x6c];
    u8 unk_6c;
    u8 unk_6d;
    u8 pad_6e[0x75 - 0x6e];
    u8 unk_75;
    u8 pad_76[0x466 - 0x76];
    carTuning_t unk_466[7][108];  /* [car unk_162][car unk_138]; outer bound unproven */
    u8 pad_27d6[0x2974 - 0x27d6];
    u8 unk_2974;
    u8 unk_2975;
} game_t;

/* handling values, 4.12 scaled by the game speed */
typedef struct carStats_t
{
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0a;
    s16 unk_0c;
    s16 unk_0e;
    s16 unk_10;
    s16 unk_12;
} carStats_t;

typedef struct upgrade_t
{
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
} upgrade_t;

typedef struct message_t
{
    u8 pad_00[4];
    u16 unk_04;
} message_t;

/* 0x74-byte record updated from a car */
typedef struct trail_t
{
    u8 pad_00[0x54];
    s32 unk_54;
    u8 pad_58[0x64 - 0x58];
    carUnk168_t *unk_64;
    u8 pad_68[0x74 - 0x68];
} trail_t;

extern s32 g_46ce08[10];
extern s32 g_46ce30[10];
extern s32 g_46ce68;            /* frames the camera failed to settle */
extern s16 g_46ce70[];
extern s16 g_46ce80[4][6][5];
extern s16 g_46cf70[6][5];
extern s32 g_46cfac;
extern s32 g_46e658;
extern s32 g_4734c8;
extern MATRIX g_4734f8;
extern s32 g_4734d8;
extern s32 g_4734e0;
extern s32 g_4734e4;
extern s32 g_4734e8;
extern game_t *g_473580;
extern carStats_t g_4741a8[];
extern carStats_t g_474270[];
extern u8 g_474580[];
extern upgrade_t g_4745d8[];
extern vec3_t g_47b69c;
extern s32 g_47b78c;
extern s32 g_47b790;
extern s32 g_47b794;
extern pickupSpawn_t g_4cd990[];
extern trail_t g_4cdcb0[];
extern char g_4d3700[];
extern s32 g_50d2a4;
extern s32 g_50d2a8;
extern s32 g_50d2ac;
extern s32 g_50d2b0;
extern s32 g_50d2b8;
extern s32 g_50d2cc;
extern s32 g_50d2f4;
extern s32 g_50d2f8;
extern s32 g_50d31c;
extern s32 g_50d328;
extern s32 g_50d370;
extern s16 g_50d3a8;          /* camera offset, x */
extern s16 g_50d3aa;          /* camera offset, y */
extern s32 g_50d3dc;
extern s16 g_50d410;
extern s32 g_50d414;
extern s32 g_50d51c;
extern s32 g_50d52c;            /* speed scale, 4.12 */
extern s32 g_50d53c;            /* number of active cars */
extern s32 g_50d540;
extern s32 g_50d544;
extern s32 g_50d548;
extern s32 g_50d54c;
extern s32 g_50d550;
extern s32 g_50d578;
extern s32 g_50d57c;
extern s32 g_50db44;
extern pickup_t *g_50db50;        /* free pickups */
extern pickup_t *g_50db54;        /* live pickups */
extern s32 g_50db58;            /* number of placement records */
extern car_t g_522b60[];
extern pickup_t g_543180[50];
extern message_t *g_58fcd4;

extern s32 g_50d2b4;            /* number of cars */

/* other units */
void sub_409500(void);
char sub_409870(s32 car);
s32 sub_409b00(void);
void sub_41b800(s32 handle);
void sub_41c670(s32 slot, s32 on);
void sub_41c850(s32 slot, void *depth, void *pos);
void sub_41d070(s32 sound, s32 car, s16 a, s32 volume, vec3_t *pos);
void sub_420e30(void *sprite, screenXY_t *at);
void sub_425690(void);
void sub_4270c0(void);
void __cdecl sub_462a20(s32 status);      /* CRT _exit */
void sub_42cbf0(car_t *car);
void sub_42d020(car_t *car);
void sub_42d0e0(car_t *car);
void sub_42d4e0(car_t *car);
void sub_42d590(void);
void sub_42dcd0(car_t *car);
void sub_42ddf0(void);
void sub_42e1e0(car_t *car);
void sub_42e370(car_t *car);
void sub_42e5b0(car_t *car);
void sub_42e630(void);
void sub_42ea00(car_t *car);
void sub_42ef00(car_t *car);
void sub_42f060(car_t *car);
void sub_42f380(car_t *car);
void sub_42f6b0(void);
void sub_43a3f0(s32 message);
void sub_4456c0(car_t *car, s32 *at, s32 a, s32 b);
s32 sub_448f40(s32 value);
void sub_448f80(s32 a);
void sub_448f90(s32 a);
s32 sub_449250(SVECTOR *in, MATRIX *m, screenXY_t *out, s32 *z);
void sub_449cd0(trail_t *a, MATRIX *b, trail_t *out);
pickupObj_t *sub_44da00(vec3_t *pos, s32 type, s32 a, s32 index);
void sub_44dce0(pickupObj_t *obj);

/* this unit */
void sub_40cff0(void);
pickup_t *sub_40d110(void);
void sub_40d140(u16 type, vec3_t *pos, s32 a, s32 index);
void sub_40d190(car_t *car);
void sub_40d260(void);
void sub_40d280(car_t *car, pickup_t *pickup);
void sub_40d430(car_t *car);
void sub_40d5b0(car_t *car);
void sub_40d5e0(car_t *car);
void sub_40d610(MATRIX *camera);
void sub_40d670(s32 index, MATRIX *camera);
void sub_40d800(car_t *car, s32 depth, SVECTOR *pos);
void sub_40d9e0(car_t *car);
void sub_40da10(car_t *car);
void sub_40da20(car_t *car);
void sub_40da40(MATRIX *camera);
s32 sub_40ded0(car_t *car);
s32 sub_40dfe0(s32 x, s32 y, s32 z);
s32 sub_40e000(car_t *car);
void sub_40e0d0(car_t *car);
void sub_40e270(void);
void sub_40e430(void);
void sub_40e470(car_t *car);
void sub_40e610(car_t *car, s32 scale);
s32 sub_40e760(car_t *car, s32 scale);

#endif
