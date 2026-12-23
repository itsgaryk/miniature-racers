/* The cars' models, shadows and sounds. */
#ifndef RACE_CARS_H
#define RACE_CARS_H

#include "vehicle.h"
#include "car_colours.h"

/* Cars in a race ---------------------------------------------------------- */

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector;

typedef struct SVector {
    s16 x;
    s16 y;
    s16 z;
} SVector;

typedef struct Matrix {
    s16 m[3][3];
    s16 pad;
    Vector t;
} Matrix; /* 0x20 */

typedef struct SceneObject {
    u8 field_0[0x58];
    s16 x;
    s16 y;
    s16 z;
    s16 field_5E;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 field_66[8];
    s16 field_6E;
    u8 field_70[0x26];
    s16 field_96;
} SceneObject;

typedef struct Effect {
    u8 field_0[0x4C];
    s16 field_4C;
} Effect;

typedef struct Car {
    int flags;
    s16 x;
    s16 y;
    s16 z;
    s16 field_A;
    SVector rot;
    u8 field_12[8];
    s16 field_1A;
    s16 field_1C;
    s16 field_1E;
    s16 field_20;
    s16 heading;
    u8 field_24[0x18];
    s16 speed;
    u8 field_3E[0x1A];
    int field_58;
    u8 field_5C[0x10];
    SceneObject *model;          /* 0x6C */
    void *field_70;
    int field_74;
    Effect *field_78;
    int field_7C;
    s16 field_80;
    s16 field_82;
    s16 effectTimer;
    s16 effectAngle;
    s16 field_88;
    s16 index;                   /* 0x8A */
    u8 field_8C[0x66];
    s16 field_F2;
    SceneObject *field_F4;
    SceneObject *field_F8;
    u8 field_FC[8];
    s16 frame;                   /* 0x104 */
    s16 field_106;
    s16 field_108;
    u8 field_10A[6];
    s16 skidSound;               /* 0x110 */
    s16 engineSound;
    s16 engineId;
    s16 extraSound;
    s16 extraSoundKind;          /* 0x118 */
    s16 vehicle;
    s16 field_11C;
    s16 hornSound;
} Car; /* 0x120 */

typedef struct Shadow {
    int field_0;
    s16 field_4;
    u8 field_6[0x6E];
} Shadow; /* 0x74 */

#define MAX_CARS 8

extern struct LevelInfo { int field_0; int field_4; } *g_5940F8;

s16 sub_41C380(int id, char *name, char *file, int a, int b, int c);
extern int g_46DE58[];
void sub_41D250(s16 channel, int car, Vector *position, s16 volume);
extern int g_50D530;
extern Car g_543AE0[MAX_CARS];
void sub_452F90(Car *car);
void sub_44D320(int car);
void sub_44CB50(int car);
void sub_41D350(s16 channel, int car);
void sub_408E80(SceneObject *object, s16 width, s16 height);
extern u8 g_5445A0[];
void sub_4529A0(void);
void sub_449940(Matrix *a, void *b);
s16 sub_41D140(int bank, s16 sound, int car, int variation, int volume, Vector *position);
void sub_452DC0(Car *car);
void sub_44C870(Vector *position, int priority, int angle, int amount);
void *sub_420CD0(s16 sprite, char *name, int arg);
void sub_4495B0(SVector *rotation, Matrix *matrix);
extern int g_592DF8;
SceneObject *sub_4088B0(int slot, s16 width, s16 height);
void sub_448FA0(Matrix *matrix);
extern int g_50D528;
extern u16 g_539D80[];
void sub_408CD0(SceneObject *object, s16 sprite);
void sub_41C910(int shadow, int arg);
void sub_4491C0(SVector *in, void *view, Vector *out);
extern int g_50D514;
extern int g_50D518;
void sub_452D10(Car *car);
extern int g_50D2A4;
void sub_448FE0(Matrix *matrix);
void sub_41C850(int shadow, SVector *position, SVector *rotation);
void sub_41C8F0(int shadow, void *matrix);
extern int g_50D52C;
extern int g_50D2B4;               /* number of cars */
extern int g_50D524;
void sub_41D230(s16 channel, int car, s16 pitch);
extern Shadow g_4CDD04[];
int sub_429610(int angle);
void sub_452BB0(Car *car);
Effect *sub_44CF10(int car);

#endif
