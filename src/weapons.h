#ifndef WEAPONS_H
#define WEAPONS_H
#include <windows.h>

/* INTERIM SHARED TYPES: to be replaced by the shared headers in include/ */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec3;

/* 4.12 fixed point rotation followed by a translation */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} Matrix;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad3;
} Colour;

typedef struct {
    u8 pad00[0x58];
    s16 x;
    s16 y;
    s16 z;
    u8 pad5E[6];
    s16 unk64;
    u8 pad66[8];
    s16 unk6E;
    u8 pad70[0x26];
    s16 depth;
} Sprite;

typedef struct {
    u8 pad00[0x2C];
    Sprite *sprite2C;
    u8 pad30[0x18];
    Sprite *sprite48;
} Effect;

/* Per-weapon state, one member per value of Car.weaponType */
typedef union {
    s16 ammo;
    struct {
        s16 unk0;
        s16 power;
        Sprite *sprite;
        s16 unk8;
        s16 radius;
        s16 delay;
        s16 unkE;
        s32 unk10;
        s16 unk14;
        s16 unk16;
    } pulse;            /* WEAPON_PULSE */
    struct {
        s16 timer;
        s16 frame;
        Sprite *sprite;
    } shield;           /* WEAPON_5 */
    struct {
        s16 timer;
        s16 flicker;
    } cloak;            /* WEAPON_CLOAK */
    struct {
        s16 ammo;
        s16 model;
        s16 angle;
        s16 speed;
        SVec3 head;
    } hammer;           /* WEAPON_HAMMER */
    struct {
        s16 ammo;
        s16 reload;
        s16 aiDelay;
    } gun;              /* WEAPON_8, WEAPON_10, WEAPON_11 */
    struct {
        s16 timer;
        s16 distance;
    } trail;            /* WEAPON_9 */
} Weapon;

typedef struct {
    u8 pad00[0x3C];
    SVec3 velocity;
    u8 pad42[0x16];
    Matrix unk58;
    u8 pad78[8];
    s32 unk80;
    s32 speed;
    u8 pad88[4];
    s16 unk8C;
    u8 pad8E[0xE];
    s32 unk9C;
    u8 padA0[0x30];
    s16 unkD0;
    s16 unkD2;
    u8 padD4[0x14];
    SVec3 rotation;
    u8 padEE[2];
    Vec3 position;
    u8 padFC[8];
    Sprite *sprite;
    u8 pad108[0x30];
    s16 unk138;
    s16 unk13A;
    s16 unk13C;
    u8 pad13E[0xA];
    s32 unk148;
    u8 pad14C[4];
    s32 unk150;
    u8 pad154[4];
    s32 unk158;
    u8 pad15C[0xC];
    s32 unk168;
    u8 pad16C[0x24];
    s16 unk190;
    u8 pad192[0x72];
    s32 unk204;
    u8 pad208[0x36];
    s16 id;
    s32 unk240;
    u8 pad244[0x1E];
    s16 unk262;
    s16 unk264;
    u8 pad266[2];
    s16 weaponSound;
    u8 pad26A[0x16];
    s16 weaponType;
    u8 pad282[2];
    s32 unk284;
    s32 weaponVolume;
    s32 unk28C;
    Weapon weapon;
} Car;

typedef struct {
    u8 pad00[7];
    u8 unk7;
    u8 pad08[4];
} PlayerEntry;

typedef struct {
    u8 pad00[8];
    s16 unk8;
    u8 pad0A[0x26];
    PlayerEntry entries[0x1F];
    u8 pad1A4[0x36C];
} Player;

typedef struct {
    u8 pad00[0x6D];
    u8 unk6D;
    u8 pad6E[0x2E];
    u8 playerCount;
    u8 pad9D[0x393];
    Player players[8];
} GameState;

typedef struct {
    u8 pad00[4];
    s32 unk4;
} SpriteBank;

#define SET_VECTOR(v, vx, vy, vz) ((v).x = (vx), (v).y = (vy), (v).z = (vz))
#define COPY_VECTOR(d, s) ((d).x = (s).x, (d).y = (s).y, (d).z = (s).z)
#define SET_TRANSLATION(mat, v) ((mat).t[0] = (v).x, (mat).t[1] = (v).y, (mat).t[2] = (v).z)

extern GameState *g_473580;
extern Car g_522b60[8];             /* all cars */
extern s32 g_50d2b4;                /* number of cars */
extern s32 g_50d0c0[8][8];          /* distance between two cars, [lower id][higher id] */
extern SpriteBank *g_5940f8;
extern s32 g_46e658;

/* END OF INTERIM SHARED TYPES */

enum {
    WEAPON_NONE = 0,
    WEAPON_1 = 1,
    WEAPON_PULSE = 2,
    WEAPON_5 = 5,
    WEAPON_CLOAK = 6,
    WEAPON_HAMMER = 7,
    WEAPON_8 = 8,
    WEAPON_9 = 9,
    WEAPON_10 = 10,
    WEAPON_11 = 11,
    WEAPON_12 = 12
};

/* A weapon a car dropped and gets back later */
typedef struct SavedWeapon {
    u16 type;
    s16 ammo;
    u16 carId;
    struct SavedWeapon *next;
} SavedWeapon;

/* Outgoing messages */
typedef struct {
    s32 unk0;
    s16 carId;
} CarMessage;

typedef struct {
    s32 unk0;
    Vec3 position;
    s16 carId;
} DropMessage;

typedef struct {
    s32 unk0;
    Vec3 position;
    SVec3 velocity;
    s16 carId;
} ShotMessage;

typedef union {
    CarMessage car;
    DropMessage drop;
    ShotMessage shot;
} Message;

typedef struct {
    u8 pad00[0x64];
    s32 depth;
    u8 pad68[0xC];
} Model;

extern SVec3 g_470020;
extern Colour g_470028;
extern SVec3 g_470030;
extern Colour g_470038;
extern SVec3 g_470040;
extern Model g_4cdca0[];
extern s32 g_50d2b8;
extern s32 g_50d378;
extern s32 g_50db44;
extern SavedWeapon *g_50db48;       /* free list */
extern SavedWeapon *g_50db4c;       /* saved weapons */
extern SavedWeapon g_539c90[20];
extern s16 g_539d80[];
extern Matrix g_5445a0;
extern Message *g_58fcd4;

void sub_408cd0(Sprite *sprite, s16 frame);
void sub_408f00(Sprite *sprite);
Sprite *sub_408630(s16 frame, Vec3 *position, SVec3 *rotation, s16 width, s16 height, Colour *colour, s32 a7, s32 a8, s32 a9);
void sub_40d5b0(Car *car);
void sub_40d5e0(Car *car);
void sub_40e0d0(Car *car);
void sub_40e470(Car *car);
void sub_41b800(s32 model);
s32 sub_41c380(s32 a1, SVec3 *position, SVec3 *rotation, s16 a4, s16 a5, s32 a6);
void sub_41c850(s32 model, SVec3 *position, SVec3 *rotation);
void sub_41c8f0(s32 model, Matrix *matrix);
void sub_41c910(s32 model, s32 a2);
void sub_41cdc0(s32 a1);
void sub_41d070(s16 sound, s32 carId, s16 a3, s16 volume, Vec3 *position);
s16 sub_41d140(s32 a1, s16 sound, s32 carId, s16 a4, s16 volume, Vec3 *position);
void sub_41d230(s16 sound, s32 carId, s16 pitch);
void sub_41d250(s16 sound, s32 carId, Vec3 *position, s16 volume);
void sub_41d350(s16 sound, s32 carId);
void sub_4207f0(Car *car);
void sub_420a80(Car *car, s32 level);
s32 sub_429550(s32 angle);
s32 sub_4295b0(s32 angle);
s32 sub_429670(s32 x, s32 y);
s32 sub_429760(s32 x, s32 y);
void sub_42cf10(Car *car);
void sub_42d000(Car *car);
void sub_42d1a0(Car *car);
void sub_42d2c0(Car *car);
void sub_42d4e0(Car *car);
void sub_43a3f0(s32 type);
void sub_43d250(Car *car, s16 a2, s16 a3);
void sub_4456c0(Car *car, SVec3 *velocity, s32 a3, s32 a4);
void sub_448fa0(Matrix *matrix);
void sub_448fe0(Matrix *matrix);
void sub_4491c0(SVec3 *in, Matrix *matrix, Vec3 *out);
Matrix *sub_4495b0(SVec3 *rotation, Matrix *matrix);
void sub_449940(Matrix *a, Matrix *b);
Effect *sub_44b9e0(Vec3 *position, SVec3 *velocity, s32 carId, s32 depth);
Effect *sub_44bce0(Vec3 *position, s32 carId, s32 depth);
Effect *sub_44bf90(Vec3 *position, SVec3 *velocity);
Effect *sub_44c090(Vec3 *position, SVec3 *velocity);
void sub_44c6f0(Vec3 *position, s32 depth, s32 a3, s32 a4);
void sub_44c870(Vec3 *position, s32 depth, s32 a3, s32 a4);
void sub_44dee0(Vec3 *position, s32 carId, s32 depth, s16 a4, s16 a5);

void sub_42dcd0(Car *car);
void sub_42ddf0(void);
void sub_42de60(Car *car);
void sub_42de80(Car *car);
void sub_42dfb0(Car *car);
void sub_42e090(Car *car);
void sub_42e130(Car *car);
void sub_42e1e0(Car *car);
void sub_42e2a0(Car *car);
void sub_42e2e0(Car *car);
void sub_42e370(Car *car);
void sub_42e3e0(Car *car);
void sub_42e400(Car *car);
void sub_42e420(Car *car);
void sub_42e590(Car *car);
void sub_42e5b0(Car *car);
void sub_42e630(void);
void sub_42e6a0(Car *car);
void sub_42e760(Car *car);
void sub_42e820(Car *car);
void sub_42e860(Car *car);
void sub_42e920(Car *car);
void sub_42ea00(Car *car);
void sub_42ea40(Car *car);
void sub_42ea50(Car *car);
void sub_42ea70(Car *car);
void sub_42ec20(Car *car);
void sub_42edd0(Car *car, s32 range);
void sub_42ef00(Car *car);
void sub_42ef70(Car *car);
void sub_42ef80(Car *car);
void sub_42f060(Car *car);
void sub_42f0a0(Car *car);
void sub_42f0b0(Car *car);
void sub_42f260(Car *car);
void sub_42f360(Car *car);
void sub_42f380(Car *car);
void sub_42f3c0(Car *car);
void sub_42f3d0(Car *car);
void sub_42f4c0(Car *car);
void sub_42f5d0(Car *car);
void sub_42f600(Car *car);
void sub_42f660(Car *car);
void sub_42f6b0(void);
void sub_42f720(Car *car);
void sub_42f750(Car *car);
void sub_42f7a0(void);
void sub_42f7d0(Car *car);
void sub_42f820(Car *car);
void sub_42f940(void);

#endif
