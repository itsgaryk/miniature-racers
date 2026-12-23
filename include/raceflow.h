/* raceflow.h -- race loop and shared race state */

#ifndef RACEFLOW_H
#define RACEFLOW_H

#include "race.h"
#include "results.h"
#include "types.h"
#include "car.h"
#include "game.h"

typedef struct
{
    u8 unk_00[0x14];
    s32 unk_14;
    u8 unk_18[8];
} unkPlayer_t;

void sub_41fcd0(s32 lap);

extern unkPlayer_t g_4f7200[];

#endif
