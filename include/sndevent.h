/* sndevent.h -- network events for weapons, and the sounds they make */

#ifndef SNDEVENT_H
#define SNDEVENT_H

#include "game.h"
#include "sprite.h"
#include "sound.h"
#include "video.h"

/* The object of a weapon that lies on the track */
typedef struct
{
    VECTOR      finePos;            /* 0x00 256 = one world unit */
    VECTOR      pos;                /* 0x0c whole world units */
    u8          unk_18[0xc];        /* 0x18 */
    s16         speedX;             /* 0x24 */
    s16         speedY;             /* 0x26 */
    s16         speedZ;             /* 0x28 */
    u8          unk_2a[0xe];        /* 0x2a */
    s32         unk_38;             /* 0x38 */
    u8          unk_3c[4];          /* 0x3c */
    s16         unk_40;             /* 0x40 */
    u8          unk_42[0x16];       /* 0x42 */
    object_t    *model;             /* 0x58 */
    u8          unk_5c[2];          /* 0x5c */
    s16         timer;              /* 0x5e */
    u8          unk_60[0xa];        /* 0x60 */
    s16         id;                 /* 0x6a */
} loose_t;

/* A car as the other machines of a network game report it (a guess) */
typedef struct
{
    u8          unk_0[4];           /* 0x000 */
    SVECTOR     pos;                /* 0x004 */
    u8          unk_c[6];           /* 0x00c */
    s16         frame;              /* 0x012 */
    u8          unk_14[0x44];       /* 0x014 */
    sheet_t     *sheet;             /* 0x058 */
    u8          unk_5c[0x10];       /* 0x05c */
    sprite_t    *sprite;            /* 0x06c */
    u8          unk_70[0x1a];       /* 0x070 */
    s16         number;             /* 0x08a */
    u8          unk_8c[0x90];       /* 0x08c */
    s16         lastFrame;          /* 0x11c */
    u8          unk_11e[2];         /* 0x11e */
} netCar_t;                         /* 0x120 */


/* A weapon that lies on the track or is carried by a car */
typedef struct pickup_s
{
    u16         kind;               /* 0x00 */
    u8          unk_2[6];           /* 0x02 */
    loose_t     *object;            /* 0x08 */
    s16         carrier;            /* 0x0c car number, or -1 */
    s16         lastCarrier;        /* 0x0e */
    struct pickup_s *next;          /* 0x10 */
} pickup_t;

/* The start of every network event. The length of the whole depends on the type. */
typedef struct
{
    s16         type;               /* 0x0 */
    u16         sequence;           /* 0x2 */
} netEvent_t;

/* One line of a menu script */
typedef struct
{
    u8          unk_0[0x10];        /* 0x00 */
    s8          command;            /* 0x10 a letter */
    u8          unk_11[0xcf];       /* 0x11 */
} menuLine_t;                       /* 0xe0 */

#define NET_EVENT_TYPES     17
#define MODE_NETWORK        4       /* gameState_t.mode */

extern s32 g_46cdf0;
extern s32 g_470928[NET_EVENT_TYPES];
extern s32 g_470970[];
extern s32 g_470998[];
extern s32 g_4734f0;
extern pickup_t *g_50db54;
extern s32 g_5171b0;
extern u16 g_5171b4;
extern s32 g_5191cc;
extern s16 g_5200c8;
extern menuLine_t g_539d90[];
extern netCar_t g_543ae0[];
extern s16 g_58f888;
extern char g_58f890[];
extern u16 g_58f8c2;
extern s16 g_58f8c4;
extern netEvent_t g_58f8d0[];
extern netEvent_t *g_58fcd4;

void sub_408f90(void);
void sub_409400(s32 arg1);
void sub_41b800(s32 object);
void sub_42f940(void);
void sub_450020(void);
void sub_450ce0(void);
s32 sub_450ed0(s32 arg1);

void sub_43a3f0(s32 type);
s32 sub_43a450(netEvent_t *event);
void sub_43a4c0(s16 arg1);
void sub_43a580(netCar_t *car);
void sub_43ada0(void);
void sub_43bcc0(s32 command);
s32 sub_43bd80(void);
void sub_43be20(void);

#endif
