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

struct mapRace_s;
struct overlay_s;

/* A network event. The members that are used and the length depend on the type. */
typedef struct
{
    s16         type;               /* 0x0 */
    s16         sequence;           /* 0x2 */
    s16         car;                /* 0x4 */
    s16         kind;               /* 0x6 */
    s16         unk_8;              /* 0x8 */
    s16         sound;              /* 0xa */
} netMsg_t;

/* g_5171b0: what the tournament map is doing. The names are guesses from the code. */
enum
{
    MAP_ENTER,                      /* start to fade the map and the first car in */
    MAP_FADE_IN,
    MAP_CHECK,                      /* decide whether the characters need another screen first */
    MAP_LEAVE,                      /* fade out, then answer 'V' */
    MAP_START,                      /* fade in, then drive to the first stop */
    MAP_TO_FORK,                    /* drive forwards to a choice */
    MAP_BACK_TO_FORK,
    MAP_CHOOSE,                     /* the player picks a way */
    MAP_TO_RACE,                    /* drive forwards to a stop that is not a choice */
    MAP_BACK_TO_RACE,
    MAP_FADE_OUT,
    MAP_DONE,                       /* answer with the letter of the stop */
    MAP_RETURN,                     /* fade in again after another screen */
    MAP_NEXT,                       /* go on to the next stop */
    MAP_QUIT = 15
};

#define NET_EVENT_TYPES     17
#define MODE_NETWORK        4       /* gameState_t.mode */

extern s32 g_470928[NET_EVENT_TYPES];
extern s32 g_470970[];
extern s32 g_470998[];
extern u16 g_4709ec;                /* the choice the map is at; 999 to start again */
extern s16 g_47bda8;                /* sounds left in this burst */
extern s16 g_47bdac;                /* frames until the next sound */
extern u8 g_47bdb0;                 /* tweens that bring the first car in */
extern s32 g_47bdb4;                /* which of two sounds the burst plays */
extern u8 g_47bdb8;
extern u16 g_47bdbc;                /* frames to wait before the map fades out */
extern s32 g_5171b0;
extern u16 g_5171b4;                /* index in g_539d90 of the stop the cars drive to */
extern s32 g_5171b8;                /* the map has faded out for good */
extern s16 g_5200c8;
extern struct mapRace_s g_539d90[];         /* the way through the tournament */
extern s16 g_58f888;
extern char g_58f890[];
extern s16 g_58f8c4;
extern netMsg_t g_58f8d0[];
extern netMsg_t *g_58fcd4;

void sub_450020(void);
void sub_450ce0(void);
s32 sub_450ed0(s32 arg1);

void sub_43a3f0(s32 type);
s32 sub_43a450(netMsg_t *event);
void sub_43a4c0(s16 arg1);
void sub_43a580(struct overlay_s *overlay);
void sub_43a6d0(netMsg_t *event);
void sub_43ada0(void);
void sub_43bcc0(s32 command);
s32 sub_43bd80(void);
void sub_43be20(void);
s32 sub_43ae00(void);

#endif
