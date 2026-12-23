#include <string.h>
#include "netgame2.h"

/* Each time a phrase is said its values move on towards their limit. */
#define STEP(k) \
    step = (g_46E1D8[phrase].to[k] - g_46E1D8[phrase].from[k]) * n / (n + 8); \
    step += (g_46E1D8[phrase].from[k] - g_46E1D8[phrase].to[k]) * (n - 1) / (n + 7); \
    lines[phrase].value[k] += step

/* NONMATCHING: the original keeps the speaker pointer and the phrase offset apart, so
   more locals live on the stack (frame 0x14, ours 8) */
void sub_41DDC0(Speaker *speaker, int phrase)
{
    Phrase *lines = speaker->field_39A;
    int n;
    u8 step;

    if (lines[phrase].value[0] == 0) {
        lines[phrase].value[0] = g_46E1D8[phrase].from[0];
        lines[phrase].value[1] = g_46E1D8[phrase].from[1];
        lines[phrase].value[2] = g_46E1D8[phrase].from[2];
        lines[phrase].value[3] = g_46E1D8[phrase].from[3];
        lines[phrase].value[4] = g_46E1D8[phrase].from[4];
        lines[phrase].value[5] = g_46E1D8[phrase].from[5];
        lines[phrase].value[6] = g_46E1D8[phrase].from[6];
        lines[phrase].value[7] = g_46E1D8[phrase].from[7];
        memset(&lines[phrase].value[8], 0, 3);
        lines[phrase].age = 1;
    } else {
        if (lines[phrase].age < 0xFF)
            lines[phrase].age++;
        n = lines[phrase].age;
        STEP(0);
        STEP(1);
        STEP(2);
        STEP(3);
        STEP(4);
        STEP(5);
        STEP(6);
        STEP(7);
    }
}

/* Picks one of the phrases of a kind at random and says it. */
int sub_41E130(Speaker *speaker, int kind)
{
    u8 phrases[11][4] = {
        { 13, 24, 3, 19 },
        { 20, 25, 17, 5 },
        { 15, 21, 6, 16 },
        { 9, 18, 26, 1 },
        { 22, 14, 4, 12 },
        { 23, 0, 27, 10 },
        { 8, 7, 2, 0xFF },
        { 30, 0xFF, 0xFF, 0xFF },
        { 29, 0xFF, 0xFF, 0xFF },
        { 11, 0xFF, 0xFF, 0xFF },
        { 28, 0xFF, 0xFF, 0xFF }
    };
    u8 count[11] = { 4, 4, 4, 4, 4, 4, 3, 1, 1, 1, 1 };
    int phrase = phrases[kind][sub_409B00() / (0x8000 / count[kind])];

    sub_41DDC0(speaker, phrase);
    return phrase;
}
