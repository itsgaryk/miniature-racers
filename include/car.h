/* car.h -- the cars in a race */

#ifndef CAR_H
#define CAR_H

#include "geometry.h"
#include "sheet.h"
#include "sprite.h"

#define MAX_CARS        8
#define EFFECT_PARTS    20

struct effect_s;

/* The sinking effect's use of carEffect_t */
typedef struct
{
    sprite_t    *sprite;            /* 0x0 */
    u8          unk_4[2];           /* 0x4 */
    s16         timer;              /* 0x6 car_t 0x19e */
    s16         size;               /* 0x8 */
} sinkEffect_t;                     /* 0xc */

/* State 6: the car shrinks away inside an animated sprite */
typedef struct
{
    sprite_t    *sprite;            /* 0x0 */
    s16         spin;               /* 0x4 */
    s16         spriteSize;         /* 0x6 */
    u8          unk_8[2];           /* 0x8 */
    s16         timer;              /* 0xa */
    s16         scale;              /* 0xc */
    s16         sound;              /* 0xe */
    s16         frameDelay;         /* 0x10 */
    s16         frame;              /* 0x12 */
} spinEffect_t;                     /* 0x14 */

/* States 7 and 8: fly to a point */
typedef struct
{
    s16         phase;              /* 0x0 */
    s16         angle;              /* 0x2 */
    s16         speed;              /* 0x4 */
    s16         timer;              /* 0x6 */
    s32         targetZ;            /* 0x8 */
    s16         velocity[3];        /* 0xc */
} flyEffect_t;                      /* 0x14 */

/* State 3: the car bounces and sinks */
typedef struct
{
    u8          unk_0[2];           /* 0x0 */
    s16         time;               /* 0x2 */
    s16         step;               /* 0x4 */
    s16         count;              /* 0x6 */
    s16         accel;              /* 0x8 */
    s16         velocity;           /* 0xa */
    s16         height;             /* 0xc */
    u8          unk_e[2];           /* 0xe */
    s32         z;                  /* 0x10 */
    s32         sinkSpeed;          /* 0x14 */
} bounceEffect_t;                   /* 0x18 */

/* State 9: the car falls and bounces until it comes to rest */
typedef struct
{
    s16         time;               /* 0x0 */
    s16         impact;             /* 0x2 */
    s16         speed;              /* 0x4 */
    u8          unk_6[2];           /* 0x6 */
    s32         height;             /* 0x8 */
    s32         z;                  /* 0xc */
    s32         unk_10;             /* 0x10 */
} dropEffect_t;                     /* 0x14 */

typedef union
{
    sinkEffect_t sink;
    spinEffect_t spin;
    flyEffect_t fly;
    bounceEffect_t bounce;
    dropEffect_t drop;
    struct effect_s *parts[EFFECT_PARTS];
} carEffect_t;                      /* 0x50 */

/* WEAPON_1: a mallet that swings round */
typedef struct
{
    s16         swings;             /* 0x00 left */
    s16         length;             /* 0x02 */
    sprite_t    *head;              /* 0x04 */
    sprite_t    *handle;            /* 0x08 */
    s16         speed;              /* 0x0c */
    s16         victim;             /* 0x0e index into g_cars, -1 for none */
    s16         headX;              /* 0x10 */
    s16         headY;              /* 0x12 */
    s16         headZ;              /* 0x14 */
} mallet_t;                         /* 0x18 */

/* WEAPON_PULSE */
typedef struct
{
    s16         unk_0;              /* 0x00 */
    s16         power;              /* 0x02 size at rest */
    sprite_t    *sprite;            /* 0x04 */
    s16         size;               /* 0x08 */
    s16         radius;             /* 0x0a largest size */
    s16         delay;              /* 0x0c growth, or frames until it can go off */
    s16         unk_e;              /* 0x0e */
    s32         isNew;              /* 0x10 until it has grown to its power */
    s16         frame;              /* 0x14 */
    s16         shade;              /* 0x16 */
} pulse_t;                          /* 0x18 */

/* What a weapon keeps in the car. The names are guesses from the use. */
typedef union
{
    s16         ammo;               /* 0x00 all weapons: shots or time left */
    mallet_t    mallet;             /* WEAPON_1 */
    pulse_t     pulse;              /* WEAPON_PULSE */
    struct                          /* WEAPON_SHIELD */
    {
        s16     timer;              /* 0x00 */
        s16     frame;              /* 0x02 */
        sprite_t *sprite;           /* 0x04 */
        s32     unk_8;              /* 0x08 sub_40d280 sets it */
    } shield;
    struct                          /* WEAPON_CLOAK */
    {
        s16     timer;              /* 0x00 */
        s16     flicker;            /* 0x02 frames of flickering left */
    } cloak;
    struct                          /* WEAPON_HAMMER */
    {
        s16     ammo;               /* 0x00 */
        s16     model;              /* 0x02 index into g_4cdcb0 */
        s16     angle;              /* 0x04 */
        s16     speed;              /* 0x06 */
        SVECTOR head;               /* 0x08 position */
    } hammer;
    struct                          /* WEAPON_8, WEAPON_10, WEAPON_11 */
    {
        s16     ammo;               /* 0x00 */
        s16     reload;             /* 0x02 */
        s16     aiDelay;            /* 0x04 */
    } gun;
    struct                          /* WEAPON_TRAIL, WEAPON_12 */
    {
        s16     timer;              /* 0x00 */
        s16     distance;           /* 0x02 driven since the last piece */
    } trail;
} weaponState_t;                    /* 0x18 */

struct icon_s;

typedef struct car_s
{
    s32         x;                  /* 0x000 position, 256 = one world unit */
    s32         y;                  /* 0x004 */
    s32         z;                  /* 0x008 the z axis points down */
    s32         lastX;              /* 0x00c position in the previous frame */
    s32         lastY;              /* 0x010 */
    s32         lastZ;              /* 0x014 */
    s32         fallZ;              /* 0x018 z when it last touched the ground */
    s32         groundGap;          /* 0x01c ground z minus z */
    s32         surfaceMap;         /* 0x020 from the road tile */
    s32         groundKind;         /* 0x024 roadTile_t.ground of the tile below */
    s32         unk_28;             /* 0x028 */
    s32         unk_2c;             /* 0x02c */
    s32         unk_30;             /* 0x030 */
    s32         unk_34;             /* 0x034 */
    s32         unk_38;             /* 0x038 */
    SVECTOR     velocity;           /* 0x03c */
    SVECTOR     newVelocity;        /* 0x044 collisions change these copies, */
    s32         newX;               /* 0x04c which are then copied back */
    s32         newY;               /* 0x050 */
    s32         newZ;               /* 0x054 */
    MATRIX      matrix;             /* 0x058 */
    SVECTOR     lean;               /* 0x078 matrix is made from this */
    s32         speed;              /* 0x080 */
    s32         groundSpeed;        /* 0x084 length of velocity */
    s32         idleSpeed;          /* 0x088 speed settles here without the pedals */
    s16         velocityAngle;      /* 0x08c */
    s16         unk_8e;             /* 0x08e */
    s16         unk_90;             /* 0x090 */
    s16         unk_92;             /* 0x092 */
    s32         unk_94;             /* 0x094 */
    s32         onGround;           /* 0x098 */
    s32         unk_9c;             /* 0x09c */
    s32         unk_a0;             /* 0x0a0 */
    s32         falling;            /* 0x0a4 */
    s32         unk_a8;             /* 0x0a8 */
    s32         unk_ac;             /* 0x0ac */
    s32         unk_b0;             /* 0x0b0 */
    s32         unk_b4;             /* 0x0b4 */
    s32         unk_b8;             /* 0x0b8 */
    s32         collided;           /* 0x0bc with another car, this frame */
    s32         unk_c0;             /* 0x0c0 */
    s16         unk_c4;             /* 0x0c4 */
    s16         unk_c6;             /* 0x0c6 */
    s16         unk_c8;             /* 0x0c8 */
    s16         unk_ca;             /* 0x0ca */
    s32         maxFall;            /* 0x0cc falling further than this wrecks the car */
    s16         unk_d0;             /* 0x0d0 */
    s16         unk_d2;             /* 0x0d2 */
    s16         sheetAngle;         /* 0x0d4 sheet->rotation.vz */
    s16         unk_d6;             /* 0x0d6 */
    s16         unk_d8;             /* 0x0d8 */
    s16         turn;               /* 0x0da */
    s16         unk_dc;             /* 0x0dc */
    s16         unk_de;             /* 0x0de */
    SVECTOR     unk_e0;             /* 0x0e0 */
    SVECTOR     rotation;           /* 0x0e8 vz is the heading, 4096 = full turn */
    VECTOR      world;              /* 0x0f0 in whole world units */
    s16         screenX;            /* 0x0fc */
    s16         screenY;            /* 0x0fe */
    s32         unk_100;            /* 0x100 */
    sprite_t    *sprite;            /* 0x104 */
    struct icon_s *unk_108;         /* 0x108 from sub_420cd0 */
    struct effect_s *unk_10c;       /* 0x10c */
    groundHit_t ground;             /* 0x110 what is under the car */
    s16         model;              /* 0x138 index into character_t.carStats */
    s16         team;               /* 0x13a 0 or 1 in team races */
    s16         isComputer;         /* 0x13c */
    s16         unk_13e;            /* 0x13e */
    s16         unk_140;            /* 0x140 */
    s16         unk_142;            /* 0x142 */
    s16         unk_144;            /* 0x144 */
    s16         unk_146;            /* 0x146 */
    s32         unk_148;            /* 0x148 */
    s32         unk_14c;            /* 0x14c */
    s32         unk_150;            /* 0x150 */
    s32         unk_154;            /* 0x154 */
    s32         finished;           /* 0x158 */
    s32         unk_15c;            /* 0x15c */
    s16         unk_160;            /* 0x160 */
    s16         character;          /* 0x162 */
    s16         unk_164;            /* 0x164 */
    s16         unk_166;            /* 0x166 */
    sheet_t     *sheet;             /* 0x168 */
    s16         checkpoint;         /* 0x16c next in g_5207e0, or -1 */
    s16         lap;                /* 0x16e */
    s16         respawnLap;         /* 0x170 */
    s16         progress;           /* 0x172 round the lap, from the road tile */
    s16         unk_174;            /* 0x174 */
    s16         unk_176;            /* 0x176 */
    tileRef_t   lastTile;           /* 0x178 */
    s32         lastGroundX;        /* 0x184 where it last touched the ground, on lastGroundSheet */
    s32         lastGroundY;        /* 0x188 */
    sheet_t     *lastGroundSheet;   /* 0x18c */
    u16         state;              /* 0x190 the effect running on it, 0 for none; see sub_40f040 */
    u16         unk_192;            /* 0x192 */
    u16         unk_194;            /* 0x194 */
    s16         unk_196;            /* 0x196 respawn direction, 0 to 15 */
    carEffect_t effect;             /* 0x198 live member depends on state */
    s16         unk_1e8;            /* 0x1e8 */
    s16         unk_1ea;            /* 0x1ea */
    s16         unk_1ec;            /* 0x1ec */
    u8          unk_1ee[0x2];       /* 0x1ee */
    s16         unk_1f0;            /* 0x1f0 */
    s16         unk_1f2;            /* 0x1f2 */
    s16         unk_1f4;            /* 0x1f4 */
    s16         unk_1f6;            /* 0x1f6 */
    s32         surface;            /* 0x1f8 */
    s16         unk_1fc;            /* 0x1fc 0x1fc to 0x218 come from carStats_t */
    s16         unk_1fe;            /* 0x1fe */
    s16         braking;            /* 0x200 */
    s16         unk_202;            /* 0x202 */
    s32         topSpeed;           /* 0x204 */
    s32         minSpeed;           /* 0x208 */
    s16         turnRate;           /* 0x20c */
    s16         unk_20e;            /* 0x20e */
    s32         slipSlowdown;       /* 0x210 */
    s32         acceleration;       /* 0x214 */
    s32         unk_218;            /* 0x218 */
    s32         scale;              /* 0x21c 4096 = 1.0 */
    s32         oldScale;           /* 0x220 */
    s16         unk_224;            /* 0x224 */
    s16         unk_226;            /* 0x226 */
    s32         gripSquared;        /* 0x228 */
    s32         unk_22c;            /* 0x22c */
    s32         unk_230;            /* 0x230 */
    s32         unk_234;            /* 0x234 */
    s32         unk_238;            /* 0x238 */
    s16         unk_23c;            /* 0x23c */
    s16         index;              /* 0x23e position in g_cars */
    s32         buttons;            /* 0x240 */
    s16         engineSound;        /* 0x244 */
    s16         engineVoice;        /* 0x246 */
    s16         unk_248;            /* 0x248 */
    s16         engineVolume;       /* 0x24a */
    s32         engineWobble;       /* 0x24c */
    s16         engineWobbleSign;   /* 0x250 */
    s16         unk_252;            /* 0x252 */
    s32         unk_254;            /* 0x254 */
    s32         skidPlaying;        /* 0x258 */
    s16         skidVoice;          /* 0x25c */
    s16         surfaceSound;       /* 0x25e */
    s16         surfaceVoice;       /* 0x260 */
    s16         unk_262;            /* 0x262 */
    s16         unk_264;            /* 0x264 */
    s16         enginePitch;        /* 0x266 */
    s16         unk_268;            /* 0x268 */
    s16         spinVoice;          /* 0x26a */
    s32         lapStart;           /* 0x26c */
    s32         bestLap;            /* 0x270 */
    s32         finishTime;         /* 0x274 */
    s16         place;              /* 0x278 */
    s16         unk_27a;            /* 0x27a */
    struct icon_s *unk_27c;         /* 0x27c the player's HUD icon */
    u16         weapon;             /* 0x280 WEAPON_NONE or another of weapon.h */
    s16         unk_282;            /* 0x282 */
    s32         unk_284;            /* 0x284 */
    s32         unk_288;            /* 0x288 */
    s32         unk_28c;            /* 0x28c */
    weaponState_t weaponState;      /* 0x290 live member depends on weapon */
} car_t;                            /* 0x2a8 */

extern car_t g_cars[MAX_CARS];                  // 0x00522b60

#endif
