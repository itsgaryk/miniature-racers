/* Types and globals of the unit at 0x40cff0-0x40e85e: track pickups, the chase
 * camera and per-car handling values.  The file name follows the progress
 * table; the unit draws no HUD of its own.
 *
 * Car, Game, Matrix and friends are provisional: replace them with the shared
 * headers when those exist.
 */
#ifndef HUD_H
#define HUD_H

#include <stdio.h>
#include <stdlib.h>

typedef struct SVector {
    short vx, vy, vz;
    short pad;
} SVector;

typedef struct Vector {
    int vx, vy, vz;
} Vector;

typedef struct Matrix {
    short m[3][3];
    int t[3];
} Matrix;

typedef struct ScreenXY {
    short x, y;
} ScreenXY;

typedef struct ObjAnim {
    unsigned char pad_00[0x14];
    int unk_14;                 /* sound/effect handle, -1 when none */
    unsigned char pad_18[0x64 - 0x18];
    int unk_64;
    short unk_68;
    unsigned char pad_6a[0x6c - 0x6a];
    int unk_6c;
} ObjAnim;

/* scene object of a pickup */
typedef struct Obj {
    int x, y, z;                /* 24.8 fixed point */
    int unk_0c, unk_10, unk_14; /* whole units of x, y, z */
    unsigned char pad_18[0x24 - 0x18];
    short unk_24;
    short unk_26;
    short unk_28;
    unsigned char pad_2a[0x38 - 0x2a];
    int unk_38;
    unsigned char pad_3c[0x40 - 0x3c];
    short unk_40;
    unsigned char pad_42[0x58 - 0x42];
    ObjAnim *unk_58;
    unsigned char pad_5c[0x5e - 0x5c];
    short unk_5e;               /* countdown */
    unsigned char pad_60[0x6a - 0x60];
    unsigned char unk_6a;
} Obj;

typedef struct Pickup {
    unsigned short type;
    unsigned char pad_02[8 - 2];
    Obj *obj;                   /* 0x08 */
    short car;                  /* 0x0c: holder, -1 when free */
    short lastCar;              /* 0x0e */
    struct Pickup *next;        /* 0x10 */
} Pickup;

/* 16-byte pickup placement record */
typedef struct PickupSpawn {
    unsigned short type;
    short unk_02;
    short x, y, z;
    short unk_0a;
    int unk_0c;
} PickupSpawn;

typedef struct CarView {
    unsigned char pad_00[0x6e];
    short unk_6e;
    unsigned char pad_70[0x96 - 0x70];
    short unk_96;
} CarView;

typedef struct CarUnk168 {
    unsigned char pad_00[0xc0];
    short unk_c0;
    short unk_c2;
} CarUnk168;

typedef struct CarUnk12c {
    unsigned char pad_00[6];
    unsigned char unk_06;
} CarUnk12c;

typedef struct Car {
    Vector at;                  /* 24.8 fixed point */
    unsigned char pad_0c[0x1c - 0xc];
    int unk_1c;
    unsigned char pad_20[0x28 - 0x20];
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    unsigned char pad_40[0x54 - 0x40];
    int unk_54;
    Matrix unk_58;
    unsigned char pad_78[0x84 - 0x78];
    int unk_84;
    unsigned char pad_88[0x8e - 0x88];
    short unk_8e;
    short unk_90;
    short unk_92;
    int unk_94;
    int unk_98;
    unsigned char pad_9c[0xa0 - 0x9c];
    int unk_a0;
    int unk_a4;
    unsigned char pad_a8[0xac - 0xa8];
    int unk_ac;
    unsigned char pad_b0[0xe8 - 0xb0];
    int unk_e8;
    unsigned char pad_ec[0xf0 - 0xec];
    Vector pos;                 /* 0xf0 */
    SVector unk_fc;
    CarView *unk_104;
    void *unk_108;
    unsigned char pad_10c[0x12c - 0x10c];
    CarUnk12c *unk_12c;
    unsigned char pad_130[0x138 - 0x130];
    short unk_138;              /* handling table index */
    short unk_13a;
    short unk_13c;
    short unk_13e;
    short unk_140;              /* 4.12 catch-up factor */
    unsigned char pad_142[0x150 - 0x142];
    int unk_150;
    int unk_154;
    int unk_158;
    unsigned char pad_15c[0x162 - 0x15c];
    short unk_162;
    unsigned char pad_164[0x168 - 0x164];
    CarUnk168 *unk_168;
    unsigned char pad_16c[0x16e - 0x16c];
    short unk_16e;
    unsigned char pad_170[0x172 - 0x170];
    short unk_172;
    unsigned char pad_174[0x190 - 0x174];
    short unk_190;
    unsigned char pad_192[0x1f8 - 0x192];
    int unk_1f8;
    short unk_1fc;
    short unk_1fe;
    short unk_200;
    unsigned char pad_202[0x204 - 0x202];
    int unk_204;
    int unk_208;
    short unk_20c;
    unsigned char pad_20e[0x210 - 0x20e];
    int unk_210;
    int unk_214;
    int unk_218;
    unsigned char pad_21c[0x22c - 0x21c];
    int unk_22c;
    int unk_230;
    int unk_234;
    int unk_238;
    unsigned char pad_23c[0x23e - 0x23c];
    short index;                /* 0x23e */
    unsigned char pad_240[0x280 - 0x240];
    short unk_280;
    unsigned char pad_282[0x284 - 0x282];
    int unk_284;
    unsigned char pad_288[0x28c - 0x288];
    int unk_28c;
    unsigned char pad_290[0x298 - 0x290];
    int unk_298;
    unsigned char pad_29c[0x2a8 - 0x29c];
} Car;

/* handling values of one car class in the game-data table */
typedef struct CarTuning {
    unsigned char unk_00;
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char unk_03;
    unsigned char unk_04;
    unsigned char unk_05;
    unsigned char unk_06;
    unsigned char unk_07;
    unsigned char unk_08;
    unsigned char unk_09[3];
} CarTuning;

typedef struct Game {
    unsigned char pad_00[0x6c];
    unsigned char unk_6c;
    unsigned char unk_6d;
    unsigned char pad_6e[0x75 - 0x6e];
    unsigned char unk_75;
    unsigned char pad_76[0x466 - 0x76];
    CarTuning unk_466[7][108];  /* [car unk_162][car unk_138]; outer bound unproven */
    unsigned char pad_27d6[0x2974 - 0x27d6];
    unsigned char unk_2974;
    unsigned char unk_2975;
} Game;

/* handling values, 4.12 scaled by the game speed */
typedef struct CarStats {
    short unk_00;
    short unk_02;
    short unk_04;
    short unk_06;
    short unk_08;
    short unk_0a;
    short unk_0c;
    short unk_0e;
    short unk_10;
    short unk_12;
} CarStats;

typedef struct Upgrade {
    unsigned char unk_00;
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char unk_03;
    unsigned char unk_04;
    unsigned char unk_05;
} Upgrade;

typedef struct Message {
    unsigned char pad_00[4];
    unsigned short unk_04;
} Message;

/* 0x74-byte record updated from a car */
typedef struct Trail {
    unsigned char pad_00[0x54];
    int unk_54;
    unsigned char pad_58[0x64 - 0x58];
    CarUnk168 *unk_64;
    unsigned char pad_68[0x74 - 0x68];
} Trail;

extern int g_46ce08[10];
extern int g_46ce30[10];
extern int g_46ce68;            /* frames the camera failed to settle */
extern short g_46ce70[];
extern short g_46ce80[4][6][5];
extern short g_46cf70[6][5];
extern int g_46cfac;
extern int g_46e658;
extern int g_4734c8;
extern Matrix g_4734f8;
extern int g_4734d8;
extern int g_4734e0;
extern int g_4734e4;
extern int g_4734e8;
extern Game *g_473580;
extern CarStats g_4741a8[];
extern CarStats g_474270[];
extern unsigned char g_474580[];
extern Upgrade g_4745d8[];
extern Vector g_47b69c;
extern int g_47b78c;
extern int g_47b790;
extern int g_47b794;
extern PickupSpawn g_4cd990[];
extern Trail g_4cdcb0[];
extern char g_4d3700[];
extern int g_50d2a4;
extern int g_50d2a8;
extern int g_50d2ac;
extern int g_50d2b0;
extern int g_50d2b8;
extern int g_50d2cc;
extern int g_50d2f4;
extern int g_50d2f8;
extern int g_50d31c;
extern int g_50d328;
extern int g_50d370;
extern short g_50d3a8;          /* camera offset, x */
extern short g_50d3aa;          /* camera offset, y */
extern int g_50d3dc;
extern short g_50d410;
extern int g_50d414;
extern int g_50d51c;
extern int g_50d52c;            /* speed scale, 4.12 */
extern int g_50d53c;            /* number of active cars */
extern int g_50d540;
extern int g_50d544;
extern int g_50d548;
extern int g_50d54c;
extern int g_50d550;
extern int g_50d578;
extern int g_50d57c;
extern int g_50db44;
extern Pickup *g_50db50;        /* free pickups */
extern Pickup *g_50db54;        /* live pickups */
extern int g_50db58;            /* number of placement records */
extern Car g_522b60[];
extern Pickup g_543180[50];
extern Matrix g_5445a0;         /* current geometry transform */
extern Message *g_58fcd4;

extern int g_50d2b4;            /* number of cars */

/* other units */
void sub_409500(void);
char sub_409870(int car);
int sub_409b00(void);
void sub_41b800(int handle);
void sub_41c670(int slot, int on);
void sub_41c850(int slot, void *depth, void *pos);
void sub_41d070(int sound, int car, short a, int volume, Vector *pos);
void sub_420e30(void *sprite, ScreenXY *at);
void sub_425690(void);
void sub_4270c0(void);
void __cdecl sub_462a20(int status);      /* CRT _exit */
void sub_42cbf0(Car *car);
void sub_42d020(Car *car);
void sub_42d0e0(Car *car);
void sub_42d4e0(Car *car);
void sub_42d590(void);
void sub_42dcd0(Car *car);
void sub_42ddf0(void);
void sub_42e1e0(Car *car);
void sub_42e370(Car *car);
void sub_42e5b0(Car *car);
void sub_42e630(void);
void sub_42ea00(Car *car);
void sub_42ef00(Car *car);
void sub_42f060(Car *car);
void sub_42f380(Car *car);
void sub_42f6b0(void);
void sub_43a3f0(int message);
void sub_4456c0(Car *car, int *at, int a, int b);
int sub_448f40(int value);
void sub_448f80(int a);
void sub_448f90(int a);
void sub_448fa0(Matrix *m);                     /* set rotation */
void sub_448fe0(Matrix *m);                     /* set translation */
void sub_4491c0(SVector *in, Matrix *m, int *out);
int sub_449250(SVector *in, Matrix *m, ScreenXY *out, int *z);
void sub_449cd0(Trail *a, Matrix *b, Trail *out);
Obj *sub_44da00(Vector *pos, int type, int a, int index);
void sub_44dce0(Obj *obj);

/* this unit */
void sub_40cff0(void);
Pickup *sub_40d110(void);
void sub_40d140(unsigned short type, Vector *pos, int a, int index);
void sub_40d190(Car *car);
void sub_40d260(void);
void sub_40d280(Car *car, Pickup *pickup);
void sub_40d430(Car *car);
void sub_40d5b0(Car *car);
void sub_40d5e0(Car *car);
void sub_40d610(Matrix *camera);
void sub_40d670(int index, Matrix *camera);
void sub_40d800(Car *car, int depth, SVector *pos);
void sub_40d9e0(Car *car);
void sub_40da10(Car *car);
void sub_40da20(Car *car);
void sub_40da40(Matrix *camera);
int sub_40ded0(Car *car);
int sub_40dfe0(int x, int y, int z);
int sub_40e000(Car *car);
void sub_40e0d0(Car *car);
void sub_40e270(void);
void sub_40e430(void);
void sub_40e470(Car *car);
void sub_40e610(Car *car, int scale);
int sub_40e760(Car *car, int scale);

#endif
