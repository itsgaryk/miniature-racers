/* netgame.h -- network game unit */

#ifndef NETGAME_H
#define NETGAME_H

#include "types.h"

/* A message for the other players. What each member means depends on the message. */
typedef struct
{
    u8 unk_0[4];
    s16 car;
    s16 kind;
    s16 unk_8;
    s16 sound;
} netMsg_t;

/* The same buffer for message 9, a car's sound effect */
typedef struct
{
    u8 unk_0[4];
    u8 car;
    u8 sound;
    u8 volume;
} netSoundMsg_t;

extern netMsg_t *g_58fcd4;      /* the message being built */

void sub_425420(s16 *a, s16 *b, s32 c);
void sub_426ae0(s32 ticks, void (*callback)(s32 car), s32 arg);
void sub_424660(s32, s32, s32);
void sub_424690(s32, s32, s32);
void sub_424700(void);
void sub_4247e0(void);
void sub_424d80(void);

#endif
