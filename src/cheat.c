/* cheat.c -- cheat codes */

#include <stdio.h>
#include <string.h>

#include "caranim.h"
#include "cheat.h"
#include "game.h"
#include "option.h"

// GLOBAL: 0x0046e610
u16 g_46e610 = 0;
// GLOBAL: 0x0046e614
u16 g_46e614 = 0;
// GLOBAL: 0x0046e618
u16 g_46e618 = 0;
// GLOBAL: 0x0046e61c
u16 g_46e61c = 0;

// GLOBAL: 0x004d1500
particle_t g_4d1500[MAX_PARTICLES];

// FUNCTION: 0x00422590
void sub_422590(void)
{
    s32 i;

    if (g_46e61c > 0)
    {
        g_46e61c--;
        return;
    }
    if (g_46e614 == 0)
    {
        for (i = 0; i < g_game->playerCount; i++)
        {
            if (g_4d12a0[i].state == 0 && g_4d12a0[i].heading == 0x1000)
            {
                g_4d1500[g_46e618].x = g_4d12a0[i].x;
                g_4d1500[g_46e618].y = g_4d12a0[i].y;
                g_4d1500[g_46e618].unk_8 = -26;
                g_4d1500[g_46e618].unk_c = -14;
                g_4d1500[g_46e618].unk_10 = 0;
                g_4d1500[g_46e618].sprite = 0;
                g_46e618 = (g_46e618 + 1) % MAX_PARTICLES;
            }
        }
    }
    g_46e61c = 3;
    g_46e610 = (g_46e610 + 1) % 2;
    g_46e614 = (g_46e614 + 1) % 4;
    for (i = 0; i < MAX_PARTICLES; i++)
    {
        if (g_4d1500[i].sprite != 0xff)
        {
            g_4d1500[i].y += (sub_409b00() & 1) * 0x100 + 0x200;
            g_4d1500[i].unk_c += ((sub_409b00() & 3) + g_4d1500[i].unk_10) / 8;
            g_4d1500[i].unk_10++;
            if (g_46e610 == 0)
                g_4d1500[i].sprite++;
            if (g_4d1500[i].unk_10 >= 16)
                g_4d1500[i].sprite = 0xff;
        }
    }
}

// FUNCTION: 0x00422700
void sub_422700(void)
{
}

// FUNCTION: 0x00422710
void sub_422710(s32 car, s16 value)
{
    mapCar_t *c = &g_4d12a0[car];

    c->character = value;
    g_game->players[car].controller = value;
}

// FUNCTION: 0x00422730
void sub_422730(u8 which, char *src, u16 count, char *dst)
{
    char key[12];

    sub_422820(key, which);
    sub_4227b0(0, key, src, count, dst);
}

// FUNCTION: 0x00422770
void sub_422770(u8 which, char *src, u16 count, char *dst)
{
    char key[12];

    sub_422820(key, which);
    sub_4227b0(1, key, src, count, dst);
}

// FUNCTION: 0x004227b0
void sub_4227b0(u8 subtract, char *key, char *src, u16 count, char *dst)
{
    s32 i;
    s32 j;
    s32 n = count;
    s32 len = strlen(key);

    j = 0;
    for (i = 0; i < n; i++)
    {
        if (!subtract)
            dst[i] = src[i] + key[j];
        else
            dst[i] = src[i] - key[j];
        if (len - 1 < ++j)
            j = 0;
    }
}

// FUNCTION: 0x00422820
void sub_422820(char *out, u8 which)
{
    char number[8];

    switch (which)
    {
    case 0:
        strcpy(out, "IAIN");
        break;
    case 1:
        strcpy(out, "PATRICK");
        break;
    case 2:
        strcpy(out, "SATRIANI");
        break;
    case 3:
        strcpy(out, "WHATEVER");
        break;
    case 4:
        strcpy(out, "SILLY");
        break;
    default:
        sprintf(number, "%d", which);
        sub_4227b0(0, number, "MICRO3", 6, out);
        break;
    }
}
