/* game.h -- the state of the game: options, characters and results */

#ifndef GAME_H
#define GAME_H

#include "types.h"

#define TRACK_COUNT     43      /* length of the per-track arrays in character_t */
#define CAR_COUNT       31
#define NO_TIME         0x7fffffff

/* How one car handles. sub_40e0d0 scales these into car_t. */
typedef struct
{
    u8          unk_0;              /* 0x0 */
    u8          unk_1;              /* 0x1 car_t.unk_214 */
    u8          unk_2;              /* 0x2 car_t.unk_204 = 100 times this */
    u8          unk_3;              /* 0x3 car_t.unk_1fc = 10 times */
    u8          unk_4;              /* 0x4 car_t.unk_1fe = 4 times */
    u8          unk_5;              /* 0x5 car_t.unk_20c */
    u8          unk_6;              /* 0x6 car_t.unk_200 = 4 times */
    u8          unk_7;              /* 0x7 car_t.unk_210 */
    u8          unk_8;              /* 0x8 car_t.unk_218 = 30 times */
    u8          unk_9[3];           /* 0x9 */
} carStats_t;                       /* 0xc */

/* A player's character and career. Not all members are aligned. sub_409340 resets one. */
typedef struct
{
    char        name[10];           /* 0x000 the length is a guess */
    u8          unk_a;              /* 0x00a the car it drives, or its character number */
    u8          unk_b;              /* 0x00b */
    s32         times[4][TRACK_COUNT];  /* 0x00c NO_TIME if none */
    u8          unk_2bc[TRACK_COUNT];   /* 0x2bc */
    u8          unk_2e7[TRACK_COUNT];   /* 0x2e7 */
    u8          unk_312[TRACK_COUNT];   /* 0x312 */
    u8          unk_33d[TRACK_COUNT];   /* 0x33d */
    s16         unk_368;            /* 0x368 */
    s16         unk_36a;            /* 0x36a */
    s16         unk_36c;            /* 0x36c */
    s16         wins;               /* 0x36e shown as "WINS %d" */
    s16         points;             /* 0x370 shown as "PTS %d" */
    u8          unk_372[3];         /* 0x372 */
    u8          unk_375[29];        /* 0x375 */
    u8          unk_392[8];         /* 0x392 */
    carStats_t  carStats[CAR_COUNT];    /* 0x39a by car_t.model */
    u8          unk_50e[2];         /* 0x50e */
} character_t;                      /* 0x510 */

/* One starter in the race */
typedef struct
{
    s32         unk_0;              /* 0x0 a time */
    s32         unk_4;              /* 0x4 a time */
    u8          unk_8;              /* 0x8 */
    u8          unk_9;              /* 0x9 */
    u8          character;          /* 0xa index into gameState_t.characters, or the computer's */
    u8          controller;         /* 0xb copied to car_t.unk_164 */
    u8          team;               /* 0xc */
    u8          unk_d[3];           /* 0xd */
} player_t;                         /* 0x10 */

typedef struct
{
    s32         unk_0;              /* 0x0 */
    u8          unk_4[12];          /* 0x4 */
} record_t;                         /* 0x10 */

typedef struct
{
    s32         unk_0;              /* 0x000 */
    s32         unk_4;              /* 0x004 */
    s32         unk_8;              /* 0x008 */
    s16         unk_c;              /* 0x00c */
    u8          unk_e;              /* 0x00e */
    u8          unk_f[0x34];        /* 0x00f */
    u8          unk_43;             /* 0x043 */
    u8          unk_44[0x20];       /* 0x044 */
    u8          unk_64[6];          /* 0x064 */
    s8          playerCount;        /* 0x06a */
    u8          unk_6b;             /* 0x06b */
    s8          gameType;           /* 0x06c 2 to 11; see sub_409b40 */
    u8          mode;               /* 0x06d 4 for a network game */
    u8          unk_6e;             /* 0x06e */
    u8          unk_6f;             /* 0x06f */
    u8          unk_70;             /* 0x070 */
    u8          unk_71;             /* 0x071 */
    s8          unk_72;             /* 0x072 */
    u8          unk_73;             /* 0x073 */
    u8          unk_74;             /* 0x074 */
    u8          unk_75;             /* 0x075 */
    u8          unk_76;             /* 0x076 */
    u8          unk_77[0x3];        /* 0x077 */
    char        unk_7a[13];         /* 0x07a */
    u8          unk_87[0x2];        /* 0x087 */
    u8          unk_89;             /* 0x089 */
    u8          unk_8a;             /* 0x08a */
    u8          unk_8b[0x3];        /* 0x08b */
    s16         unk_8e;             /* 0x08e */
    s16         unk_90;             /* 0x090 */
    s16         unk_92;             /* 0x092 */
    s16         unk_94;             /* 0x094 */
    s16         unk_96;             /* 0x096 */
    s16         unk_98;             /* 0x098 */
    s16         unk_9a;             /* 0x09a */
    u8          unk_9c;             /* 0x09c */
    u8          unk_9d;             /* 0x09d */
    u8          unk_9e;             /* 0x09e */
    u8          unk_9f[0x8];        /* 0x09f */
    u8          unk_a7;             /* 0x0a7 */
    u8          unk_a8[0xf];        /* 0x0a8 */
    u8          unk_b7;             /* 0x0b7 */
    u8          unk_b8;             /* 0x0b8 */
    u8          unk_b9;             /* 0x0b9 */
    u8          unk_ba[0x6];        /* 0x0ba */
    u8          unk_c0;             /* 0x0c0 */
    u8          unk_c1;             /* 0x0c1 */
    u8          unk_c2[0xa];        /* 0x0c2 */
    character_t characters[8];      /* 0x0cc */
    u8          unk_294c[0x28];     /* 0x294c */
    u8          unk_2974;           /* 0x2974 */
    u8          unk_2975;           /* 0x2975 */
    u8          unk_2976;           /* 0x2976 */
    u8          unk_2977;           /* 0x2977 */
    u8          unk_2978;           /* 0x2978 */
    u8          unk_2979[0x3];      /* 0x2979 */
    s16         unk_297c;           /* 0x297c */
    s16         unk_297e;           /* 0x297e */
    u8          unk_2980[0x6];      /* 0x2980 */
    u8          unk_2986;           /* 0x2986 */
    u8          unk_2987;           /* 0x2987 */
    u8          unk_2988[8];        /* 0x2988 player character by slot */
    u8          unk_2990[8];        /* 0x2990 start grid: character by place, 0x80 for empty */
    u8          unk_2998[4];        /* 0x2998 */
    u8          unk_299c[2];        /* 0x299c */
    u8          unk_299e;           /* 0x299e */
    u8          unk_299f;           /* 0x299f */
    u8          unk_29a0;           /* 0x29a0 */
    u8          unk_29a1;           /* 0x29a1 */
    u8          unk_29a2;           /* 0x29a2 */
    u8          unk_29a3;           /* 0x29a3 */
    u8          unk_29a4[4];        /* 0x29a4 */
    player_t    players[8];         /* 0x29a8 */
    record_t    records[4];         /* 0x2a28 four are used; the end of the struct is not proven */
} gameState_t;                      /* 0x2a68 */

extern gameState_t *g_game;                     // 0x00473580 always &g_gameState, as far as seen
extern s32 g_track;                             // 0x0050d2b8 theme * 10 + number
extern s32 g_netActive;                         // 0x0046e658
extern s32 g_4734c8;
extern s16 g_50d230;
extern s32 g_50d2a4;
extern s32 g_50d378;
extern s32 g_516840;
extern u8 g_517650[];
extern s32 g_58f864;                /* time of the last network update */
extern s16 g_592e00;
extern gameState_t g_gameState;                 // 0x005367a0

#endif
