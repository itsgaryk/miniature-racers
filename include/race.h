/* race.h -- the state of the race and the lists of things in it
 *
 * One struct, not separate variables: after a store to one of its arrays the original reads the
 * other members again (sub_41ff50, sub_420190, sub_420230), which the compiler only does within
 * one object. That proves the part from carCount to unk_61c. The rest is included because it is
 * adjoining and nothing contradicts it, so both ends, and the name, are guesses.
 */

#ifndef RACE_H
#define RACE_H

#include "sheet.h"
#include "geometry.h"

struct car_s;
struct sheet_s;
struct object_s;
struct sprite_s;
struct window_s;
struct icon_s;
struct pickup_t;
struct savedWeapon_s;

/* A place to look from */
typedef struct viewPoint_t
{
    SVECTOR     angle;                  /* 0x00 */
    VECTOR      pos;                    /* 0x08 */
} viewPoint_t;                          /* 0x14 */

/* A value that accelerates to a new setting over a number of frames */
typedef struct
{
    s32         value;                  /* 0x00 256 = one unit, like speed and accel */
    s32         speed;                  /* 0x04 */
    s32         accel;                  /* 0x08 */
    s16         turnFrame;              /* 0x0c frame at which accel is reversed */
    s16         endFrame;               /* 0x0e */
    s32         active;                 /* 0x10 */
} ease_t;                               /* 0x14 */

/* The race camera. It looks at a target from a distance, a height and an angle. */
typedef struct camera_t
{
    SVECTOR     angle;                  /* 0x00 */
    s32         x;                      /* 0x08 from the target */
    s32         y;                      /* 0x0c */
    s32         z;                      /* 0x10 height */
    s32         targetX;                /* 0x14 the point looked at */
    s32         targetY;                /* 0x18 */
    s32         targetZ;                /* 0x1c */
    s32         moveX;                  /* 0x20 the target while it moves, 256 = one unit */
    s32         moveY;                  /* 0x24 */
    s32         moveZ;                  /* 0x28 */
    s32         followX;                /* 0x2c the point the target goes to */
    s32         followY;                /* 0x30 */
    s32         followZ;                /* 0x34 */
    s32         speedX;                 /* 0x38 */
    s32         speedY;                 /* 0x3c */
    s32         speedZ;                 /* 0x40 */
    s16         accelX;                 /* 0x44 */
    s16         accelY;                 /* 0x46 */
    s16         accelZ;                 /* 0x48 */
    s16         unk_4a;                 /* 0x4a */
    s16         moveMode;               /* 0x4c 0 steady, 1 speeds up and slows down */
    s16         moveFrames;             /* 0x4e frames left */
    s16         moveTurn;               /* 0x50 frame at which the acceleration is reversed */
    s16         unk_52;                 /* 0x52 */
    s32         moving;                 /* 0x54 */
    s32         started;                /* 0x58 */
    s32         unk_5c;                 /* 0x5c */
    s32         unk_60;                 /* 0x60 */
    s32         heading;                /* 0x64 */
    s32         distance;               /* 0x68 */
    u16         preset;                 /* 0x6c index into g_4d1040, 1000 for none */
    u8          unk_6e[0xa];            /* 0x6e */
    ease_t      distanceEase;           /* 0x78 */
    ease_t      heightEase;             /* 0x8c */
    ease_t      headingEase;            /* 0xa0 */
    s16         easeFrame;              /* 0xb4 */
    s16         unk_b6;                 /* 0xb6 */
    VECTOR      view;                   /* 0xb8 the camera from the target */
} camera_t;                             /* 0xc4 */

/* What sub_411140 copies from the first car and hands to sub_4585e0, in the commentary code */
typedef struct
{
    u16         unk_0;                  /* 0x00 car_t.unk_192 */
    s16         unk_2;                  /* 0x02 car_t.unk_196 */
    s32         x;                      /* 0x04 car_t.world */
    s32         y;                      /* 0x08 */
    s32         z;                      /* 0x0c */
    SVECTOR     rotation;               /* 0x10 */
    s32         speed;                  /* 0x18 */
    SVECTOR     velocity;               /* 0x1c */
    s16         unk_24;                 /* 0x24 car_t.unk_c4 */
    s32         unk_28;                 /* 0x28 car_t.unk_b8 */
    s32         unk_2c;                 /* 0x2c from sub_451180 */
    s32         unk_30;                 /* 0x30 */
    struct car_s *car;                  /* 0x34 */
} carReport_t;                          /* 0x38 */

/* The jolt that shakes the view. sub_41ccc0 bounces it once a frame until it has died down. */
typedef struct
{
    SVECTOR     offset;             /* 0x00 */
    VECTOR      pos;                /* 0x08 vz only */
    s32         speed;              /* 0x14 */
    s32         time;               /* 0x18 frames */
    s32         dirX;               /* 0x1c */
    s32         dirY;               /* 0x20 */
    s32         active;             /* 0x24 */
} shake_t;

/* How much of the shared collision tables is in use */
typedef struct
{
    s32         lines;              /* 0x0 */
    s32         cells;              /* 0x4 */
    s32         maps;               /* 0x8 */
} collisionTotals_t;

typedef struct
{
    camera_t    camera;                 /* 0x000 */
    viewPoint_t unk_c4;                 /* 0x0c4 */
    u8          unk_d8[4];              /* 0x0d8 */
    s32         unk_dc;                 /* 0x0dc */
    s32         unk_e0;                 /* 0x0e0 a car index, -1 for none */
    s32         unk_e4;                 /* 0x0e4 */
    s32         unk_e8;                 /* 0x0e8 */
    s32         humanCount;             /* 0x0ec */
    s32         carCount;               /* 0x0f0 */
    s32         track;                  /* 0x0f4 theme * 10 + number */
    s32         unk_f8;                 /* 0x0f8 */
    s32         unk_fc;                 /* 0x0fc */
    s32         unk_100;                /* 0x100 */
    s32         unk_104;                /* 0x104 */
    s32         unk_108;                /* 0x108 */
    s32         unk_10c;                /* 0x10c */
    s32         unk_110;                /* 0x110 */
    s32         unk_114;                /* 0x114 */
    s32         unk_118;                /* 0x118 */
    s32         unk_11c;                /* 0x11c */
    u8          unk_120[0x4];           /* 0x120 */
    s32         unk_124;                /* 0x124 */
    s32         unk_128;                /* 0x128 */
    s32         unk_12c;                /* 0x12c */
    s32         unk_130;                /* 0x130 */
    s32         unk_134;                /* 0x134 non-zero for team play */
    s32         unk_138;                /* 0x138 */
    s32         unk_13c;                /* 0x13c */
    s32         unk_140;                /* 0x140 */
    struct icon_s *unk_144;             /* 0x144 */
    struct icon_s *unk_148;             /* 0x148 */
    s16         unk_14c;                /* 0x14c */
    s16         unk_14e;                /* 0x14e */
    s32         unk_150;                /* 0x150 */
    s32         unk_154;                /* 0x154 */
    s32         unk_158;                /* 0x158 number of players */
    s32         unk_15c;                /* 0x15c */
    u8          unk_160[0x4];           /* 0x160 */
    s32         unk_164;                /* 0x164 */
    s32         unk_168;                /* 0x168 */
    u8          unk_16c[0x4];           /* 0x16c */
    s32         unk_170;                /* 0x170 */
    s32         unk_174;                /* 0x174 */
    s32         unk_178;                /* 0x178 */
    s32         unk_17c;                /* 0x17c */
    s32         unk_180;                /* 0x180 */
    s32         unk_184;                /* 0x184 */
    u8          unk_188[0x4];           /* 0x188 */
    s32         unk_18c;                /* 0x18c */
    s32         unk_190;                /* 0x190 */
    s32         unk_194;                /* 0x194 */
    tileRef_t   start;                  /* 0x198 start line */
    s32         roadTilesUsed;          /* 0x1a4 */
    s32         unk_1a8;                /* 0x1a8 */
    s32         unk_1ac;                /* 0x1ac */
    s32         unk_1b0;                /* 0x1b0 */
    s32         unk_1b4;                /* 0x1b4 */
    s32         unk_1b8;                /* 0x1b8 */
    s32         unk_1bc;                /* 0x1bc */
    s32         unk_1c0;                /* 0x1c0 */
    s32         unk_1c4;                /* 0x1c4 */
    s32         unk_1c8;                /* 0x1c8 */
    s32         unk_1cc;                /* 0x1cc */
    s32         unk_1d0;                /* 0x1d0 */
    s32         unk_1d4;                /* 0x1d4 */
    s32         unk_1d8;                /* 0x1d8 */
    s16         unk_1dc;                /* 0x1dc screen width */
    s16         unk_1de;                /* 0x1de screen height */
    s16         unk_1e0;                /* 0x1e0 */
    s16         unk_1e2;                /* 0x1e2 */
    s16         unk_1e4;                /* 0x1e4 camera offset, x */
    s16         unk_1e6;                /* 0x1e6 camera offset, y */
    u8          unk_1e8[0x24];          /* 0x1e8 */
    s32         unk_20c;                /* 0x20c */
    s16         unk_210;                /* 0x210 */
    s32         unk_214;                /* 0x214 */
    s32         unk_218;                /* 0x218 farthest depth drawn */
    s32         sheetTilesUsed;         /* 0x21c */
    struct sheet_s *freeSheets;         /* 0x220 */
    struct sheet_s *sheets;             /* 0x224 */
    u8          unk_228[0x4];           /* 0x228 */
    s32         unk_22c;                /* 0x22c */
    u8          unk_230[0x4];           /* 0x230 */
    s32         unk_234;                /* 0x234 */
    s32         minX;                   /* 0x238 */
    s32         maxX;                   /* 0x23c */
    s32         minY;                   /* 0x240 */
    s32         maxY;                   /* 0x244 */
    u8          unk_248[0x4];           /* 0x248 */
    s16         unk_24c;                /* 0x24c */
    s32         unk_250;                /* 0x250 */
    struct window_s *freeWindows;       /* 0x254 unused windows */
    struct window_s *newWindows;        /* 0x258 windows left for the next sheet */
    struct window_s *windows;           /* 0x25c windows for this sheet */
    s32         unk_260;                /* 0x260 */
    s32         unk_264;                /* 0x264 */
    s32         unk_268;                /* 0x268 */
    shake_t     shake;                  /* 0x26c */
    s32         unk_294;                /* 0x294 */
    s32         unk_298;                /* 0x298 */
    s32         unk_29c;                /* 0x29c */
    s32         unk_2a0;                /* 0x2a0 */
    struct object_s *freeObjects;       /* 0x2a4 */
    struct object_s *objects;           /* 0x2a8 */
    s32         unk_2ac;                /* 0x2ac */
    s32         unk_2b0;                /* 0x2b0 */
    s32         unk_2b4;                /* 0x2b4 */
    MATRIX      unk_2b8;                /* 0x2b8 */
    MATRIX      unk_2d8;                /* 0x2d8 */
    MATRIX      unk_2f8;                /* 0x2f8 */
    carReport_t unk_318;                /* 0x318 */
    s32         unk_350;                /* 0x350 screen offset */
    s32         unk_354;                /* 0x354 */
    s32         unk_358;                /* 0x358 */
    s32         unk_35c;                /* 0x35c */
    s32         unk_360;                /* 0x360 */
    s32         unk_364;                /* 0x364 counts calls of sub_43cf70 */
    s32         unk_368;                /* 0x368 speed scale, 4.12 */
    s32         unk_36c;                /* 0x36c */
    s32         unk_370;                /* 0x370 */
    s32         unk_374;                /* 0x374 */
    s32         unk_378;                /* 0x378 number of active cars */
    s32         unk_37c;                /* 0x37c */
    s32         unk_380;                /* 0x380 */
    s32         unk_384;                /* 0x384 */
    s32         unk_388;                /* 0x388 */
    s32         unk_38c;                /* 0x38c */
    u8          unk_390[0x24];          /* 0x390 */
    s32         unk_3b4;                /* 0x3b4 */
    s32         unk_3b8;                /* 0x3b8 */
    s32         unk_3bc;                /* 0x3bc */
    s32         unk_3c0;                /* 0x3c0 */
    s16         unk_3c4;                /* 0x3c4 */
    s16         unk_3c6;                /* 0x3c6 */
    u8          unk_3c8[0x8];           /* 0x3c8 */
    s32         unk_3d0;                /* 0x3d0 */
    s32         unk_3d4;                /* 0x3d4 */
    s32         unk_3d8;                /* 0x3d8 */
    s32         unk_3dc;                /* 0x3dc */
    s32         unk_3e0;                /* 0x3e0 */
    s32         unk_3e4;                /* 0x3e4 */
    s16         unk_3e8[3][3];          /* 0x3e8 */
    SVECTOR     unk_3fa;                /* 0x3fa red, green, blue */
    s16         unk_402;                /* 0x402 */
    s32         unk_404;                /* 0x404 */
    u8          unk_408[0x8];           /* 0x408 */
    s32         unk_410;                /* 0x410 */
    s32         unk_414;                /* 0x414 */
    s32         unk_418;                /* 0x418 */
    s32         unk_41c;                /* 0x41c */
    s32         unk_420;                /* 0x420 */
    s32         unk_424;                /* 0x424 */
    s32         unk_428;                /* 0x428 */
    s32         unk_42c;                /* 0x42c */
    s32         unk_430;                /* 0x430 */
    s32         unk_434;                /* 0x434 */
    struct object_s *unk_438;           /* 0x438 */
    s32         unk_43c;                /* 0x43c */
    s32         unk_440;                /* 0x440 */
    s32         unk_444;                /* 0x444 number of sides shown on the HUD */
    struct icon_s *unk_448;             /* 0x448 free icons */
    struct icon_s *unk_44c;             /* 0x44c icons in use */
    s32         unk_450;                /* 0x450 number of free icons */
    struct icon_s *unk_454;             /* 0x454 shows a number from 0 to 9 */
    s32         unk_458;                /* 0x458 clock is running */
    s32         unk_45c;                /* 0x45c countdown is running */
    s32         unk_460;                /* 0x460 */
    s32         unk_464;                /* 0x464 countdown elapsed time */
    s32         unk_468;                /* 0x468 */
    s32         unk_46c;                /* 0x46c countdown limit, 0x7fffffff if none */
    u8          unk_470[8];             /* 0x470 digits of the best time; 0 hides one */
    u8          unk_478[8];             /* 0x478 clock digits, as ASCII */
    u8          unk_480[8];             /* 0x480 split time digits */
    u8          unk_488[8];             /* 0x488 clock digits at the previous split */
    struct icon_s *unk_490[9];          /* 0x490 */
    struct icon_s *unk_4b4[8];          /* 0x4b4 */
    struct icon_s *unk_4d4[9];          /* 0x4d4 */
    struct icon_s *unk_4f8[8];          /* 0x4f8 score pips / ranking icons */
    u8          unk_518[0xe0];          /* 0x518 */
    struct icon_s *unk_5f8;             /* 0x5f8 "this is you" ranking marker */
    s16         unk_5fc[8];             /* 0x5fc score of each side */
    s32         unk_60c;                /* 0x60c pips needed to win */
    s32         unk_610;                /* 0x610 */
    s32         unk_614;                /* 0x614 */
    u8          unk_618[0x2];           /* 0x618 */
    s16         unk_61a;                /* 0x61a */
    s16         unk_61c[8];             /* 0x61c car numbers in ranking order */
    s32         unk_62c[8][24];         /* 0x62c state of each side's pips */
    s32         unk_92c[8];             /* 0x92c side's panel is on the right */
    s16         unk_94c[8];             /* 0x94c energy bar: shown value */
    s16         unk_95c[8];             /* 0x95c energy bar: length */
    s16         unk_96c[8];             /* 0x96c energy bar: style */
    s32         unk_97c;                /* 0x97c number of glyph icons */
    s32         unk_980;                /* 0x980 */
    struct savedWeapon_s *freeSavedWeapons;     /* 0x984 */
    struct savedWeapon_s *savedWeapons;         /* 0x988 */
    struct pickup_t *unk_98c;           /* 0x98c free pickups */
    struct pickup_t *unk_990;           /* 0x990 live pickups */
    s32         unk_994;                /* 0x994 number of placement records */
    collisionTotals_t collision;        /* 0x998 */
    s32         unk_9a4;                /* 0x9a4 */
    struct sprite_s *freeSprites;       /* 0x9a8 */
    struct sprite_s *sprites;           /* 0x9ac */
    s32         freeSpriteCount;        /* 0x9b0 */
} race_t;                               /* 0x9b4 */

extern race_t g_race;                   // 0x0050d1c4

#endif
