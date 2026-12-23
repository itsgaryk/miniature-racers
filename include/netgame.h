/* netgame.h -- network game unit */

#ifndef NETGAME_H
#define NETGAME_H

#include "types.h"

/* A message for the other players. What each member means depends on the message. */
typedef struct
{
    s16 kind;
    s16 number;
    union
    {
        struct
        {
            u8 car, sound, volume;
        } sound;                /* kind 9 */
        struct
        {
            s16 car;
            s16 kind;
            s16 unk_4;
            s16 sound;
        } effect;               /* an effect starts on a car */
        s16 car;                /* kind 10 and pickups */
        s16 magnet;             /* kind 11 */
    } data;                     /* depends on kind */
} netMsg_t;

typedef struct
{
    u16 buttons;
    u8 unk_02[6];
    s32 unk_08;
    u8 unk_0c[8];
} netCar_t;

extern netMsg_t *g_58fcd4;      /* the message being built */

void sub_425420(s16 *a, s16 *b, s32 c);
void sub_426ae0(s32 ticks, void (*callback)(s32 car), s32 arg);

void sub_424660(void *unk_1, s32 unk_2, u8 unk_3);
void sub_425a80(s32 car);
void sub_426080(s32 car);
void sub_426350(s16 a);
void sub_4265a0(void);
void sub_4268e0(void);
extern netCar_t g_592a40[];

#endif
