/* table.c -- result rows: sorting, time formatting and best times */

#include <stdio.h>
#include <string.h>

#include "table.h"
#include "video.h"
#include "race.h"

/* Distance between two rows. The original computes it at run time. */
#define ROW_SIZE ((s32)&g_game->players[1] - (s32)&g_game->players[0])

/* Bubble sort of fixed-size records: swaps while compare(a[i], a[j]) > 0.
 * The array is passed as an integer address; a char * base does not match. */
// FUNCTION: 0x0043c830
void sub_43c830(s32 base, s32 count, u32 size, compareFn_t compare)
{
    s32 i, j;
    u32 k;
    char tmp;

    for (i = 0; i < count; i++)
    {
        for (j = count - 1; j > i; j--)
        {
            if (compare((void *)(base + i * size), (void *)(base + j * size)) > 0)
            {
                for (k = 0; k < size; k++)
                {
                    tmp = *(char *)(base + j * size + k);
                    *(char *)(base + j * size + k) = *(char *)(base + i * size + k);
                    *(char *)(base + i * size + k) = tmp;
                }
            }
        }
    }
}

// FUNCTION: 0x0043c8f0
s32 sub_43c8f0(player_t *a, player_t *b)
{
    return a->unk_0 - b->unk_0;
}

// FUNCTION: 0x0043c900
s32 sub_43c900(player_t *a, player_t *b)
{
    return a->unk_4 - b->unk_4;
}

// FUNCTION: 0x0043c910
s32 sub_43c910(player_t *a, player_t *b)
{
    return g_game->characters[b->character].wins - g_game->characters[a->character].wins;
}

// FUNCTION: 0x0043c960
s32 sub_43c960(player_t *a, player_t *b)
{
    return g_game->characters[b->character].points - g_game->characters[a->character].points;
}

// FUNCTION: 0x0043c9b0
s32 sub_43c9b0(player_t *a, player_t *b)
{
    return a->unk_8 - b->unk_8;
}

// FUNCTION: 0x0043c9c0
s32 sub_43c9c0(player_t *a, player_t *b)
{
    return b->unk_8 - a->unk_8;
}

// FUNCTION: 0x0043c9d0
s32 sub_43c9d0(player_t *a, player_t *b)
{
    return a->unk_9 - b->unk_9;
}

/* Sort by unk_0 or unk_4 depending on unk_6b. */
// FUNCTION: 0x0043c9e0
void sub_43c9e0(void)
{
    if (g_game->unk_6b == 1)
    {
        sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
                   (compareFn_t)sub_43c8f0);
    }
    else
    {
        sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
                   (compareFn_t)sub_43c900);
    }
}

// FUNCTION: 0x0043ca40
void sub_43ca40(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
               (compareFn_t)sub_43c910);
}

// FUNCTION: 0x0043ca70
void sub_43ca70(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
               (compareFn_t)sub_43c960);
}

// FUNCTION: 0x0043caa0
void sub_43caa0(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
               (compareFn_t)sub_43c9b0);
}

// FUNCTION: 0x0043cad0
void sub_43cad0(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
               (compareFn_t)sub_43c9c0);
}

// FUNCTION: 0x0043cb00
void sub_43cb00(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount, ROW_SIZE,
               (compareFn_t)sub_43c9d0);
}

/* Sort rows two at a time. */
// FUNCTION: 0x0043cb30
void sub_43cb30(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount / 2,
               (ROW_SIZE) * 2,
               (compareFn_t)sub_43cb60);
}

// FUNCTION: 0x0043cb60
s32 sub_43cb60(player_t *a, player_t *b)
{
    return g_game->unk_297e[(u8)(b->character >> 1)] -
           g_game->unk_297e[(u8)(a->character >> 1)];
}

// FUNCTION: 0x0043cba0
void sub_43cba0(void)
{
    sub_43c830((s32)g_game->players, g_race.carCount / 2,
               (ROW_SIZE) * 2,
               (compareFn_t)sub_43c9b0);
}

/* Copy a string, turning spaces and control characters into spaces. */
// FUNCTION: 0x0043cbd0
void sub_43cbd0(char *src, char *dst)
{
    while (*src)
    {
        *dst = *src <= ' ' ? ' ' : *src;
        dst++;
        src++;
    }
    *dst = 0;
}

/* Format a time in hundredths of a second as mm.ss.cc. */
// FUNCTION: 0x0043cbf0
void sub_43cbf0(s32 time, char *buf)
{
    u8 hundredths, seconds, minutes;

    if (time == NO_TIME)
    {
        strcpy(buf, "--.--.--");
        return;
    }
    hundredths = time % 100;
    seconds = time / 100 % 60;
    minutes = time / 100 / 60;
    sprintf(buf, "%02lu.%02u.%02u", minutes, seconds, hundredths);
}

/* The time to beat for the current mode and course. */
// FUNCTION: 0x0043cc70
s32 sub_43cc70(void)
{
    if (!g_game->mode)
    {
        switch (g_game->gameType)
        {
        case 2:
            return sub_45cc20(g_game->unk_2974, g_game->unk_2975);
        case 11:
            if (g_game->unk_6b == 1)
            {
                return g_game->records[g_game->unk_72][2].unk_0;
            }
            return g_game->records[g_game->unk_72][3].unk_0;
        default:
            if (g_game->unk_6b == 1)
            {
                return g_game->records[g_game->unk_72][0].unk_0;
            }
            return g_game->records[g_game->unk_72][1].unk_0;
        }
    }
    return g_game->unk_29a4;
}
