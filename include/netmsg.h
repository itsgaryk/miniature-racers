/* netmsg.h -- messages between the machines of a network race */

#ifndef NETMSG_H
#define NETMSG_H

#include "race.h"
#include "types.h"

/* The host's messages; what follows the header depends on the menu or race state in it */
typedef struct
{
    s16 type;                       /* 0x00 5 */
    s16 unk_2;                      /* 0x02 mask of dropped players */
    s16 frame;                      /* 0x04 */
    s16 seq;                        /* 0x06 */
} msgHeader_t;

/* The race setup */
typedef struct
{
    msgHeader_t header;             /* 0x00 */
    s16 unk_8[8];                   /* 0x08 wins or rank of each player */
    s8 unk_18;                      /* 0x18 gameState_t.unk_72 */
    u8 unk_19;                      /* 0x19 g_51b610 */
    u8 unk_1a;                      /* 0x1a gameState_t.unk_71 */
    u8 unk_1b;                      /* 0x1b */
} msgSetup_t;                       /* 0x1c */

/* The results */
typedef struct
{
    msgHeader_t header;             /* 0x00 */
    s8 finished[8];                 /* 0x08 drivers in finishing order */
    s8 places[8];                   /* 0x10 */
    s8 order[8];                    /* 0x18 drivers in order of wins */
    s8 wins[8];                     /* 0x20 */
} msgResults_t;                     /* 0x28 */

/* The view of the host, for a machine that only watches */
typedef struct
{
    msgHeader_t header;             /* 0x00 */
    viewPoint_t view;               /* 0x08 */
    s16 offsetX;                    /* 0x1c */
    s16 offsetY;                    /* 0x1e */
    s16 eventCount;                 /* 0x20 events that follow the cars' states */
    s32 unk_24[2];                  /* 0x24 from sub_45bee0 */
} msgView_t;                        /* 0x2c */

typedef union
{
    msgHeader_t header;
    msgSetup_t setup;
    msgResults_t results;
    msgView_t view;
} hostMsg_t;

extern hostMsg_t g_592630;          /* the message being built, or the last one received */
s32 sub_407920(void);
void sub_407930(void);
void sub_408020(s32 arg);

#endif
