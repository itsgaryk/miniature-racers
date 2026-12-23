/* sndevent.h -- network events for weapons, and the sounds they make */

#ifndef SNDEVENT_H
#define SNDEVENT_H

#include "game.h"
#include "directx.h"
#include "menu.h"
#include "option.h"
#include "raster.h"
#include "scene.h"
#include "sprite.h"
#include "weapon.h"
#include "sound.h"
#include "video.h"

struct overlay_s;

/* A network event. The members that are used and the length depend on the type. */
typedef struct
{
    s16         type;               /* 0x0 */
    u16         sequence;           /* 0x2 */
    s16         car;                /* 0x4 */
    s16         kind;               /* 0x6 */
    s16         unk_8;              /* 0x8 */
    s16         sound;              /* 0xa */
} netMsg_t;

/* One line of a menu script */
typedef struct
{
    u8          unk_0[0x10];        /* 0x00 */
    s8          command;            /* 0x10 a letter */
    u8          unk_11[0xcf];       /* 0x11 */
} menuLine_t;                       /* 0xe0 */

#define NET_EVENT_TYPES     17
#define MODE_NETWORK        4       /* gameState_t.mode */

extern s32 g_470928[NET_EVENT_TYPES];
extern s32 g_470970[];
extern s32 g_470998[];
extern s32 g_5171b0;
extern u16 g_5171b4;
extern s16 g_5200c8;
extern menuLine_t g_539d90[];
extern s16 g_58f888;
extern char g_58f890[];
extern s16 g_58f8c4;
extern netMsg_t g_58f8d0[];
extern netMsg_t *g_58fcd4;

void sub_409400(s32 arg1);
void sub_450020(void);
void sub_450ce0(void);
s32 sub_450ed0(s32 arg1);

void sub_43a3f0(s32 type);
s32 sub_43a450(netMsg_t *event);
void sub_43a4c0(s16 arg1);
void sub_43a580(struct overlay_s *overlay);
void sub_43a6d0(void *events);
void sub_43ada0(void);
void sub_43bcc0(s32 command);
s32 sub_43bd80(void);
void sub_43be20(void);
s32 sub_43ae00(void);

#endif
