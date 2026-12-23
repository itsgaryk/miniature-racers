/* netmsg.h -- messages between the machines of a network race */

#ifndef NETMSG_H
#define NETMSG_H

#include "race.h"
#include "types.h"

/* The host's messages; what follows the header depends on the menu or race state in it */
typedef struct
{
    s16 type;  /* 0x00 5 */
    s16 unk_2; /* 0x02 mask of dropped players */
    s16 frame; /* 0x04 */
    s16 seq;   /* 0x06 */
} msgHeader_t;

/* The race setup */
typedef struct
{
    msgHeader_t header; /* 0x00 */
    s16 unk_8[8];       /* 0x08 wins or rank of each player */
    s8 unk_18;          /* 0x18 gameState_t.unk_72 */
    u8 unk_19;          /* 0x19 g_51b610 */
    u8 unk_1a;          /* 0x1a gameState_t.unk_71 */
    u8 unk_1b;          /* 0x1b */
} msgSetup_t;           /* 0x1c */

/* The results */
typedef struct
{
    msgHeader_t header; /* 0x00 */
    s8 finished[8];     /* 0x08 drivers in finishing order */
    s8 places[8];       /* 0x10 */
    s8 order[8];        /* 0x18 drivers in order of wins */
    s8 wins[8];         /* 0x20 */
} msgResults_t;         /* 0x28 */

/* a position without SVECTOR's padding word */
typedef struct
{
    s16 x, y, z;
} shortVec_t; /* 0x6 */

/* one car's state as it is handed to sub_454090 */
typedef struct
{
    s32 flags;           /* 0x00 */
    shortVec_t position; /* 0x04 */
    s16 unk_a;           /* 0x0a */
    SVECTOR rotation;    /* 0x0c pad holds a heading */
    s16 height;          /* 0x14 subtracted from z, 256 = one unit */
    s16 depth;           /* 0x16 drawing depth override, 0 for none */
    s16 unk_18;          /* 0x18 */
    s16 enginePitch;     /* 0x1a */
    s16 engineVolume;    /* 0x1c */
    s16 weapon;          /* 0x1e */
    s16 unk_20;          /* 0x20 */
    s16 unk_22;          /* 0x22 */
    s16 matrix[3][3];    /* 0x24 rotation part of a MATRIX */
    s16 unk_36;          /* 0x36 */
    s16 size;            /* 0x38 */
    s16 unk_3a;          /* 0x3a speed */
    s16 unk_3c;          /* 0x3c speed */
    s8 sheet;            /* 0x3e index into g_sheetPool, -1 for none */
    u8 rank;             /* 0x3f g_race.unk_61c or unk_5fc */
    u8 energy;           /* 0x40 value, 0x80 for the other style */
    u8 unk_41;           /* 0x41 car_t.weapon */
    u8 lapsLeft;         /* 0x42 */
    u8 unk_43;           /* 0x43 */
} overlayState_t;        /* 0x44 */

/* Where one car starts */
typedef struct
{
    s16 tileX;   /* 0x00 */
    s16 tileY;   /* 0x02 */
    s16 heading; /* 0x04 */
    s16 height;  /* 0x06 */
    s16 state;   /* 0x08 */
    s16 unk_a;   /* 0x0a */
    s32 scale;   /* 0x0c */
    s32 unk_10;  /* 0x10 */
} carStart_t;    /* 0x14 */

/* The car previews before a race */
typedef struct
{
    msgHeader_t header; /* 0x00 */
    s16 unk_8[8];       /* 0x08 wins or rank of each player */
    s32 unk_18;         /* 0x18 */
    carStart_t cars[8]; /* 0x1c */
} msgStart_t;           /* 0xbc */

/* The race: the host's view and every car, for the machines that only watch. The events of the
   frame follow the last car in use. */
typedef struct
{
    msgHeader_t header;     /* 0x00 */
    viewPoint_t view;       /* 0x08 */
    s16 offsetX;            /* 0x1c */
    s16 offsetY;            /* 0x1e */
    s16 eventCount;         /* 0x20 g_58f8c4 */
    s16 unk_22;             /* 0x22 */
    u32 unk_24[2];          /* 0x24 from sub_45bee0 */
    overlayState_t cars[8]; /* 0x2c */
} msgRace_t;                /* 0x24c */

typedef union
{
    msgHeader_t header;
    msgSetup_t setup;
    msgResults_t results;
    msgStart_t start;
    msgRace_t race;
} hostMsg_t;

#define RACE_HEADER_SIZE 0x2c /* of msgRace_t, up to the cars */

extern hostMsg_t g_592630; /* the message being built, or the last one received */

s32 sub_407920(void);
void sub_407930(void);
s32 sub_407940(void);
void sub_407990(void);
void sub_407a20(void);
void sub_407ae0(void);
void sub_407f00(void);
void sub_408020(s32 message);
void sub_4080e0(void);
s32 sub_408190(s32 from);
s32 sub_408220(void);
s32 sub_408280(void);
s32 sub_4082d0(void);
s32 sub_4083c0(void);
s32 sub_408450(void);
s32 sub_408480(void);
s32 sub_4084c0(void);
s32 sub_408500(s32 from);
s32 sub_408530(void);

#endif
