/* inputrec.c -- recording and replaying input */

#include "car.h"
#include "game.h"
#include "hud.h"
#include "inputrec.h"
#include "race.h"

// GLOBAL: 0x005169a8
inputRepeat_t g_5169a8;
// GLOBAL: 0x0053a650
inputRecord_t g_53a650;
// GLOBAL: 0x0053ae2c
inputRecord_t g_53ae2c;

// FUNCTION: 0x0041db30
void sub_41db30(void)
{
    inputRecord_t *src = &g_53a650;
    inputRecord_t *dst = &g_53ae2c;

    src->time = -1;
    src->pos = 0;
    g_5169a8.playCount = 0;
    src->track = -1;
    g_5169a8.recCount = 0;
    dst->time = -1;
    dst->pos = 0;
    dst->track = -1;
}

// FUNCTION: 0x0041db70
void sub_41db70(void)
{
    s32 i;
    inputRecord_t *src = &g_53a650;
    inputRecord_t *dst = &g_53ae2c;

    if (src->track == g_race.track && (g_game->unk_29a2 != 0 || g_game->mode != 1))
    {
        if (src->time != -1 && (dst->time == -1 || src->time < dst->time))
        {
            for (i = 0; i < src->pos; i++)
                dst->data[i] = src->data[i];
            if (src->pos <= RECORD_SIZE - 3)
            {
                dst->data[src->pos] = 0;
                dst->data[src->pos + 1] = 0xff;
            }
            g_53ae2c.time = g_53a650.time;
            g_53ae2c.track = g_53a650.track;
            g_5169a8.playing = 1;
        }
    }
    else
    {
        dst->time = -1;
        sub_40da20(&g_cars[1]);
        g_5169a8.playing = 0;
    }
    src->track = g_race.track;
    g_5169a8.playCount = 0;
    src->pos = 0;
    g_5169a8.recCount = 0;
    src->time = 0;
    dst->pos = 0;
    g_5169a8.recValue = 0;
    g_5169a8.playValue = 0;
}

// FUNCTION: 0x0041dc80
void sub_41dc80(s32 value)
{
    if (g_5169a8.recValue != value)
        sub_41dcd0(value, g_5169a8.recCount);
    else if (g_5169a8.recCount == 0xfe)
        sub_41dcd0(value, g_5169a8.recCount);
    else
        g_5169a8.recCount++;
    if (g_cars[0].finished)
        g_53a650.time = g_cars[0].finishTime;
}

// FUNCTION: 0x0041dcd0
void sub_41dcd0(s32 value, u16 repeat)
{
    if (g_53a650.pos >= RECORD_SIZE - 3)
    {
        g_53a650.data[g_53a650.pos] = 0;
        g_53a650.data[g_53a650.pos + 1] = 0xff;
    }
    else
    {
        g_53a650.data[g_53a650.pos] = value;
        g_53a650.data[g_53a650.pos + 1] = repeat;
        g_53a650.pos += 2;
    }
    g_5169a8.recCount = 0;
    g_5169a8.recValue = value;
}

// FUNCTION: 0x0041dd30
s32 sub_41dd30(void)
{
    u8 repeat;

    if (g_53ae2c.time == -1)
        return 0;
    repeat = g_53ae2c.data[g_53ae2c.pos + 1];
    if (repeat == 0xff)
        return 0;
    if (repeat == g_5169a8.playCount)
    {
        g_5169a8.playCount = 0;
        g_5169a8.playValue = g_53ae2c.data[g_53ae2c.pos];
        g_53ae2c.pos += 2;
    }
    else
    {
        g_5169a8.playCount++;
    }
    return g_5169a8.playValue;
}

// FUNCTION: 0x0041dda0
void sub_41dda0(void)
{
    g_53a650.time = -1;
    g_53a650.pos = 0;
    g_53a650.track = g_53ae2c.track;
}
