/* Cars and their power-ups. */
#ifndef POWERUPS_H
#define POWERUPS_H

typedef struct SVec {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec; /* 0x8 */

typedef struct Vec {
    int x;
    int y;
    int z;
} Vec; /* 0xC */

typedef struct Matrix {
    s16 m[3][3];
    int t[3];
} Matrix; /* 0x20 */

typedef struct Model {
    u8 field_0[0x58];
    s16 x;               /* 0x58 */
    s16 y;
    s16 z;
    s16 field_5E;
    SVec angle;          /* 0x60 */
    u8 field_68[6];
    s16 visible;         /* 0x6E */
    u8 field_70[0x26];
    s16 field_96;
} Model;

typedef struct Hammer {
    s16 swings;          /* 0x290 */
    s16 length;          /* 0x292 */
    Model *head;         /* 0x294 */
    Model *handle;       /* 0x298 */
    s16 speed;           /* 0x29C */
    s16 victim;          /* 0x29E */
    s16 headX;           /* 0x2A0 */
    s16 headY;
    s16 headZ;
} Hammer;

/* Power-up 2. */
typedef struct Balloon {
    s16 field_0;         /* 0x290 */
    s16 limit;           /* 0x292 */
    Model *model;        /* 0x294 */
    s16 size;            /* 0x298 */
    s16 maxSize;         /* 0x29A */
    s16 grow;            /* 0x29C */
    s16 field_E;
    int held;            /* 0x2A0 */
    s16 frame;           /* 0x2A4 */
    s16 shade;           /* 0x2A6 */
} Balloon;

typedef struct Car {
    Vec fine;            /* position in 1/256ths */
    u8 field_C[0x30];
    s16 velX;            /* 0x3C */
    s16 velY;
    s16 velZ;
    u8 field_42[0x52];
    int field_94;
    u8 field_98[0x10];
    int field_A8;
    u8 field_AC[0x3C];
    SVec angle;          /* 0xE8 */
    Vec pos;             /* 0xF0 */
    u8 field_FC[8];
    Model *model;        /* 0x104 */
    u8 field_108[0x30];
    s16 field_138;
    s16 field_13A;
    u8 field_13C[0x14];
    int field_150;
    u8 field_154[4];
    int field_158;
    u8 field_15C[8];
    s16 character;       /* 0x164 */
    u8 field_166[0xD8];
    s16 index;           /* 0x23E */
    u8 field_240[0x22];
    s16 field_262;
    u8 field_264[4];
    s16 sound;           /* 0x268 */
    u8 field_26A[0x16];
    u16 powerUp;         /* 0x280 */
    u8 field_282[6];
    int field_288;
    int field_28C;
    union {
        Hammer hammer;
        Balloon balloon;
        u8 size[0x18];
    } u;                 /* 0x290 */
} Car; /* 0x2A8 */

typedef struct NetMessage {
    u8 field_0[4];
    u8 car;
    u8 field_5;
    u8 field_6;
} NetMessage;

typedef struct Clock {
    int field_0;
    int frames;
} Clock;

extern Car g_522B60[];
extern int g_50D2B4;          /* number of cars */
extern int g_50D2AC;
extern int g_50D2CC;
extern int g_50D2D0;
extern int g_50D0C0[][8];     /* distance between each pair of cars */
extern int g_46E658;
extern NetMessage *g_58FCD4;
extern Clock *g_5940F8;
extern int g_5445A0;
extern u8 g_470010[4];        /* colours */
extern u8 g_470018[4];
extern u8 g_47001C[4];

void sub_408CC0(Model *model, int arg);
void sub_408CD0(Model *model, s16 sprite);
void sub_408E40(Model *model, u8 *colour);
void sub_408E80(Model *model, s16 width, s16 height);
void sub_408F00(Model *model);
Model *sub_408630(s16 sprite, Vec *pos, u8 *colour, int width, int height, u8 *colour2, int a, int b, int c);
void sub_40D430(Car *car);
void sub_41C670(int car, s16 value);
void sub_41D070(int sound, int car, int a, int volume, Vec *pos);
s16 sub_41D140(int a, s16 sound, int car, int b, int volume, Vec *pos);
void sub_41D250(s16 handle, int car, Vec *pos, int pitch);
void sub_41D350(s16 handle, int car);
void sub_4207F0(Car *car);
void sub_420A80(Car *car, int frame);
int sub_429550(int angle);    /* sine, 12-bit fraction */
int sub_4295B0(int angle);    /* cosine */
int sub_429670(int x, int y); /* angle */
int sub_429760(int x, int y); /* distance */
void sub_43A3F0(int type);
void sub_448FA0(Matrix *m);
void sub_448FE0(Matrix *m);
void sub_4491C0(SVec *in, int *flag, Vec *out);
void sub_4495B0(SVec *angle, Matrix *m);

void sub_42CF10(Car *car);
void sub_42D000(Car *car);
void sub_42D2F0(Car *car);
void sub_42D4B0(Car *car);
void sub_42D4E0(Car *car);
void sub_42D630(Car *car);
void sub_42D730(Car *car);
void sub_42D7F0(Car *car);
void sub_42D890(Car *car);
void sub_42D930(Car *car);
void sub_42DA20(Car *car);
void sub_42DB00(Car *car);
void sub_42DC10(Car *car);
void sub_42DE60(Car *car);
void sub_42DE80(Car *car);
void sub_42DFB0(Car *car);
void sub_42E090(Car *car);
void sub_42E130(Car *car);
void sub_42E2A0(Car *car);
void sub_42E2D0(Car *car);
void sub_42E2E0(Car *car);
void sub_42E3E0(Car *car);
void sub_42E420(Car *car);
void sub_42E590(Car *car);
void sub_42E6A0(Car *car);
void sub_42E820(Car *car);
void sub_42E920(Car *car);
void sub_42EA40(Car *car);
void sub_42EA50(Car *car);
void sub_42EA70(Car *car);
void sub_42EC20(Car *car);
void sub_42EDD0(Car *car, int arg);
void sub_42EF70(Car *car);
void sub_42EF80(Car *car);
void sub_42F0A0(Car *car);
void sub_42F0B0(Car *car);
void sub_42F260(Car *car);
void sub_42F360(Car *car);
void sub_42F3C0(Car *car);
void sub_42F3D0(Car *car);
void sub_42F4C0(Car *car);
void sub_42F5D0(Car *car);
void sub_42F660(Car *car);
void sub_42F720(Car *car);
void sub_42F750(Car *car);
void sub_42F820(Car *car);

#endif
