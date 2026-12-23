/* netplayer.h -- the events that take a car out of the race for a while, and its return */

#ifndef NETPLAYER_H
#define NETPLAYER_H

#include "car.h"
#include "types.h"

/* What is happening to one player's car */
typedef struct
{
    s32 time;                /* 0x00 when it is due, or the frames left */
    s32 busy;                /* 0x04 */
    s32 done;                /* 0x08 */
    s16 event;               /* 0x0c */
    s16 velocity[3];         /* 0x0e given back to the car */
    u8 unk_14[4];            /* 0x14 */
    struct effect_s *effect; /* 0x18 from sub_44e540 */
    s32 unk_1c;              /* 0x1c g_race.unk_438 */
} playerEvent_t;             /* 0x20 */

extern playerEvent_t g_4f7210[MAX_CARS];

void sub_45d970(void);
void sub_45d9f0(void);
void sub_45dca0(car_t *car, s32 event);
void sub_45dfa0(car_t *car);
void sub_45dfe0(car_t *car, s32 event);
void sub_45e370(s32 player);

#endif
