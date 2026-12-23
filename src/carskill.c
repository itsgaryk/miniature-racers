/* carskill.c -- how a character's skill with a car changes */

#include <string.h>

#include "carskill.h"
#include "game.h"
#include "option.h"

// GLOBAL: 0x0046e1d8
phraseBlend_t g_46e1d8[31] =
{
    { { 66, 73, 36, 35, 51, 34, 50, 40 }, { 86, 86, 70, 43, 58, 42, 40, 30 } },
    { { 70, 55, 27, 24, 52, 32, 50, 45 }, { 90, 76, 65, 40, 69, 37, 36, 30 } },
    { { 90, 100, 80, 53, 59, 42, 32, 10 }, { 104, 110, 95, 58, 66, 47, 23, 10 } },
    { { 36, 40, 20, 17, 38, 20, 60, 70 }, { 66, 60, 35, 30, 42, 28, 54, 60 } },
    { { 78, 79, 50, 30, 58, 33, 50, 10 }, { 96, 92, 68, 48, 68, 39, 37, 10 } },
    { { 32, 40, 10, 9, 32, 17, 25, 0 }, { 70, 65, 15, 18, 56, 19, 12, 0 } },
    { { 36, 43, 25, 18, 42, 18, 43, 0 }, { 66, 68, 43, 28, 54, 20, 35, 0 } },
    { { 86, 97, 72, 46, 55, 39, 33, 10 }, { 100, 107, 90, 52, 64, 44, 26, 10 } },
    { { 60, 91, 65, 41, 51, 36, 40, 20 }, { 96, 104, 85, 53, 58, 41, 33, 20 } },
    { { 40, 57, 30, 27, 38, 21, 60, 40 }, { 62, 72, 65, 35, 40, 30, 47, 40 } },
    { { 60, 65, 45, 45, 52, 26, 54, 0 }, { 80, 82, 65, 54, 60, 31, 43, 0 } },
    { { 102, 109, 91, 52, 62, 49, 27, 0 }, { 108, 114, 97, 59, 62, 51, 22, 0 } },
    { { 78, 81, 60, 41, 54, 30, 43, 15 }, { 91, 93, 80, 44, 64, 44, 32, 15 } },
    { { 32, 36, 17, 16, 32, 19, 60, 80 }, { 64, 60, 35, 30, 48, 29, 43, 80 } },
    { { 44, 45, 55, 28, 35, 28, 56, 10 }, { 64, 78, 60, 35, 46, 34, 44, 10 } },
    { { 30, 35, 50, 23, 27, 23, 72, 0 }, { 60, 78, 45, 40, 38, 32, 58, 20 } },
    { { 48, 45, 30, 28, 44, 26, 60, 20 }, { 80, 81, 62, 36, 66, 34, 44, 20 } },
    { { 30, 40, 38, 23, 24, 22, 72, 10 }, { 58, 67, 34, 32, 34, 30, 49, 20 } },
    { { 58, 50, 30, 24, 40, 32, 56, 20 }, { 82, 79, 60, 50, 59, 51, 30, 20 } },
    { { 34, 39, 23, 20, 26, 21, 60, 20 }, { 72, 71, 45, 40, 56, 38, 50, 20 } },
    { { 30, 30, 25, 22, 20, 19, 73, 0 }, { 54, 60, 40, 29, 40, 28, 56, 30 } },
    { { 40, 49, 34, 25, 34, 28, 60, 20 }, { 70, 73, 50, 40, 46, 35, 46, 20 } },
    { { 70, 67, 35, 38, 46, 30, 33, 30 }, { 90, 92, 60, 45, 62, 42, 33, 25 } },
    { { 86, 86, 45, 33, 70, 30, 46, 15 }, { 106, 104, 67, 43, 79, 39, 30, 15 } },
    { { 40, 32, 17, 15, 24, 20, 56, 40 }, { 58, 62, 32, 34, 54, 28, 33, 20 } },
    { { 46, 45, 20, 19, 36, 22, 66, 40 }, { 66, 70, 42, 34, 60, 31, 53, 30 } },
    { { 70, 70, 55, 40, 46, 33, 48, 10 }, { 90, 92, 70, 50, 62, 41, 33, 10 } },
    { { 80, 86, 50, 44, 50, 36, 48, 15 }, { 96, 101, 75, 50, 64, 42, 36, 10 } },
    { { 100, 110, 95, 57, 58, 50, 23, 0 }, { 110, 115, 99, 60, 62, 52, 20, 0 } },
    { { 100, 103, 75, 53, 66, 48, 26, 10 }, { 108, 111, 85, 55, 70, 50, 22, 10 } },
    { { 90, 100, 75, 51, 60, 46, 33, 0 }, { 102, 109, 86, 56, 66, 49, 26, 0 } }
};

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
