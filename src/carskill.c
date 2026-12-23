/* carskill.c -- how a character's skill with a car changes */

#include <string.h>

#include "carskill.h"
#include "game.h"
#include "option.h"

/* Each time a phrase is said its values move on towards their limit. */
#define STEP(k, member)                                                              \
    step = (g_46e1d8[phrase].to[k] - g_46e1d8[phrase].from[k]) * n / (n + 8);        \
    step += (g_46e1d8[phrase].from[k] - g_46e1d8[phrase].to[k]) * (n - 1) / (n + 7); \
    lines[phrase].member += step
/* Not matched yet: the original keeps the speaker pointer and the phrase offset apart, so
   more locals live on the stack (frame 0x14, ours 8) */
// STUB: 0x0041ddc0
void sub_41ddc0(character_t *speaker, s32 phrase)
{
    carStats_t *lines = speaker->carStats;
    s32 n;
    u8 step;

    if (lines[phrase].unk_1 == 0)
    {
        lines[phrase].unk_1 = g_46e1d8[phrase].from[0];
        lines[phrase].unk_2 = g_46e1d8[phrase].from[1];
        lines[phrase].unk_3 = g_46e1d8[phrase].from[2];
        lines[phrase].unk_4 = g_46e1d8[phrase].from[3];
        lines[phrase].unk_5 = g_46e1d8[phrase].from[4];
        lines[phrase].unk_6 = g_46e1d8[phrase].from[5];
        lines[phrase].unk_7 = g_46e1d8[phrase].from[6];
        lines[phrase].unk_8 = g_46e1d8[phrase].from[7];
        memset(lines[phrase].unk_9, 0, 3);
        lines[phrase].unk_0 = 1;
    }
    else
    {
        if (lines[phrase].unk_0 < 0xff)
            lines[phrase].unk_0++;
        n = lines[phrase].unk_0;
        STEP(0, unk_1);
        STEP(1, unk_2);
        STEP(2, unk_3);
        STEP(3, unk_4);
        STEP(4, unk_5);
        STEP(5, unk_6);
        STEP(6, unk_7);
        STEP(7, unk_8);
    }
}

/* Picks one of the phrases of a kind at random and says it. */
// FUNCTION: 0x0041e130
s32 sub_41e130(character_t *speaker, s32 kind)
{
    u8 phrases[11][4] = {{13, 24, 3, 19},        {20, 25, 17, 5},        {15, 21, 6, 16},
                         {9, 18, 26, 1},         {22, 14, 4, 12},        {23, 0, 27, 10},
                         {8, 7, 2, 0xff},        {30, 0xff, 0xff, 0xff}, {29, 0xff, 0xff, 0xff},
                         {11, 0xff, 0xff, 0xff}, {28, 0xff, 0xff, 0xff}};
    u8 count[11] = {4, 4, 4, 4, 4, 4, 3, 1, 1, 1, 1};
    s32 phrase = phrases[kind][sub_409b00() / (0x8000 / count[kind])];

    sub_41ddc0(speaker, phrase);
    return phrase;
}
