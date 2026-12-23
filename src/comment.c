/* comment.c -- the race commentator: rules that pick the next phrase of the commentary video */

#include <stdio.h>

#include "comment.h"
#include "carphys.h"
#include "digits.h"
#include "gamemath.h"
#include "netgame.h"
#include "option.h"
#include "race.h"
#include "sound.h"
#include "video.h"
#include "frontend.h"

// GLOBAL: 0x004732b4
s16 g_4732b4 = 0;
// GLOBAL: 0x004732b8
s16 g_4732b8 = 0;
// GLOBAL: 0x004732bc
s16 g_4732bc = 0;
// GLOBAL: 0x004732c0
s16 g_4732c0 = 0;
// GLOBAL: 0x004732c4
u8 g_4732c4 = 0;
// GLOBAL: 0x004732c8
u8 g_4732c8 = 0;
// GLOBAL: 0x004732cc
u8 g_4732cc = 0;
// GLOBAL: 0x004732d0
u8 g_4732d0 = 0;
// GLOBAL: 0x004732d4
u8 g_4732d4 = 1;
// GLOBAL: 0x004732d8
u8 g_4732d8 = 0;
// GLOBAL: 0x004732dc
u8 g_4732dc = 0;
// GLOBAL: 0x004732e0
s32 g_4732e0 = 0;

// GLOBAL: 0x00543a10
s16 g_543a10[32];
// GLOBAL: 0x00543a50
s16 g_543a50[32];
// GLOBAL: 0x00543a90
s16 g_543a90[30];
// GLOBAL: 0x00543acc
s16 g_543acc;
// GLOBAL: 0x00543ace
u8 g_543ace;
// GLOBAL: 0x00543acf
u8 g_543acf;
// GLOBAL: 0x00543ad0
s32 g_543ad0;
// GLOBAL: 0x00543ad4
phrase_t *g_543ad4;

// FUNCTION: 0x00458430
void sub_458430(s32 phrase)
{
    char text[100];
    s32 frames;

    sub_45d000(&g_543ad4[phrase]);
    frames = g_543ad4[phrase].lastFrame - g_543ad4[phrase].firstFrame;
    sprintf(text, "playing phrase - %d\n", phrase);
    g_543ad0 = frames * 5;
}

// FUNCTION: 0x00458480
void sub_458480(s32 track)
{
    s16 fired[2] = { 0 };           /* never used, like those of the functions that run the rules */

    g_543ace = track - 40;
    g_543a90[0] = 1;
    g_543a90[1] = 0;
    g_4732b4 = 1;
    g_4732b8 = 0;
    g_4732bc = 0;
    g_4732c0 = 0;
    g_4732c4 = 0;
    g_4732cc = 0;
    g_4732c8 = 0;
    g_4732d4 = 1;
    g_4732d0 = 0;
    g_4732d8 = 0;
    g_51b794 = 0;
    switch (g_543ace)
    {
    case 1:
        sub_45ce60(110);
        g_4732e0 = 0;
        g_543ad4 = g_473a50;
        sub_458430(-1);
        break;
    case 2:
        sub_45ce60(110);
        g_543ad4 = g_473b58;
        sub_458430(-1);
        break;
    case 3:
        sub_45ce60(110);
        g_543ad4 = g_473c60;
        sub_458430(-1);
        break;
    case 4:
        sub_45ce60(110);
        g_543ad4 = g_473d68;
        sub_458430(-1);
        break;
    case 5:
        sub_45ce60(110);
        g_543ad4 = g_473e70;
        sub_458430(-1);
        break;
    }
    g_543acf = 1;
}

// FUNCTION: 0x004585e0
void sub_4585e0(carReport_t *report)
{
    switch (g_543ace)
    {
    case 1:
        sub_459020(report);
        break;
    case 2:
        sub_459ad0(report);
        break;
    case 3:
        sub_45a430(report);
        break;
    case 4:
        sub_45ac10(report);
        break;
    case 5:
        sub_45b640(report);
        break;
    }
    g_4732c0++;
}

// FUNCTION: 0x00458650
void sub_458650(s16 rule)
{
    u8 i;

    for (i = 0; i < g_4732b8; i++)
    {
        if (g_543a50[i] == rule)
        {
            break;
        }
    }
    if (i == g_4732b8)
    {
        g_543a50[g_4732b8++] = rule;
    }
}

// FUNCTION: 0x004586a0
void sub_4586a0(u16 rule)
{
    u8 i;

    for (i = 0; i < g_4732bc; i++)
    {
        if (g_543a10[i] == rule)
        {
            break;
        }
    }
    if (i == g_4732bc)
    {
        g_543a10[g_4732bc++] = rule;
    }
}

// FUNCTION: 0x00458700
void sub_458700(void)
{
    u8 i;
    u8 j;

    for (i = 0; i < g_4732b8; i++)
    {
        for (j = 0; j < g_4732b4; j++)
        {
            if (g_543a90[j] == g_543a50[i])
            {
                break;
            }
        }
        if (j == g_4732b4)
        {
            g_543a90[g_4732b4++] = g_543a50[i];
        }
    }
    for (i = 0; i < g_4732bc; i++)
    {
        for (j = 0; j < g_4732b4; j++)
        {
            if (g_543a90[j] == g_543a10[i])
            {
                break;
            }
        }
        if (g_4732b4 > j)
        {
            g_4732b4--;
        }
        for (; j < g_4732b4; j++)
        {
            g_543a90[j] = g_543a90[j + 1];
        }
    }
    g_4732b8 = 0;
    g_4732bc = 0;
}

// FUNCTION: 0x00458820
u8 sub_458820(s16 rule, carReport_t *report)
{
    u8 fired = 0;
    u8 phrase;

    if (rule == 1)
    {
        report->unk_30 = 332;
        sub_458650(32);
        fired = 1;
        g_race.unk_45c = 1;
    }
    if (rule == 32 && (sub_45d050() || ((report->unk_2c & 0x10) && g_4732c0 > 50)))
    {
        g_543acf = 0;
        sub_458430(0);
        fired = 1;
        sub_458650(2);
        g_4732c0 = 0;
    }
    if (rule == 2 && g_4732c0 > g_543ad0 + 40)
    {
        sub_458430(1);
        fired = 1;
        sub_458650(33);
        g_4732c0 = 0;
    }
    if (rule == 3 && ((report->unk_2c & 0x1) || (report->unk_2c & 0x2)))
    {
        sub_4586a0(4);
        fired = 1;
        sub_4586a0(25);
        sub_458650(5);
        g_4732e0 = 0;
    }
    if (rule == 4 && g_4732c0 > g_543ad0 + 135)
    {
        sub_458430(2);
        fired = 1;
        sub_458650(25);
        g_4732c0 = 0;
    }
    if (rule == 5 && g_4732c0 > g_543ad0 + 85)
    {
        sub_458430(3);
        fired = 1;
        sub_458650(34);
        g_4732c0 = 0;
    }
    if (rule == 6 && g_4732c0 > g_543ad0 + 35 && (report->unk_2c & 0x10))
    {
        sub_458430(7);
        sub_458650(20);
        sub_458650(9);
        sub_4586a0(30);
        fired = 1;
        g_4732c0 = 0;
        g_4732e0 = 0;
    }
    if (rule == 7 && g_4732c0 > g_543ad0 + 135)
    {
        phrase = sub_409b00() % 3 + 4;
        sub_458430(phrase);
        fired = 1;
        sub_458650(30);
        g_4732c0 = 0;
    }
    if (rule == 8 && g_4732c0 > g_543ad0 + 95 && !(report->unk_2c & 0x10))
    {
        sub_458430(8);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 9 && g_4732c0 > g_543ad0 + 85 && (report->unk_2c & 0x10))
    {
        sub_458430(9);
        fired = 1;
        sub_458650(10);
        g_4732c0 = 0;
    }
    if (rule == 10 && g_4732c0 > g_543ad0 + 65 && (report->unk_2c & 0x10))
    {
        sub_458430(10);
        fired = 1;
        sub_458650(35);
        g_4732c0 = 0;
    }
    if (rule == 11)
    {
        sub_458430(13);
        fired = 1;
        sub_458650(13);
        sub_458650(14);
        g_4732c0 = 0;
        g_4732e0 = 0;
    }
    if (rule == 12 && g_4732c0 > g_543ad0 + 95 && report->speed > -1)
    {
        phrase = sub_409b00() % 2 + 11;
        sub_458430(phrase);
        sub_458650(31);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 13 && g_4732c0 > g_543ad0 + 35 && report->speed < 0)
    {
        sub_458430(14);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 14 && g_4732c0 > g_543ad0 + 95)
    {
        sub_458430(15);
        fired = 1;
        sub_458650(36);
        g_4732c0 = 0;
    }
    if (rule == 15 && g_4732c0 > g_543ad0 && (report->unk_2c & 0x80))
    {
        sub_458430(18);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 16 && g_4732c0 > g_543ad0 + 95)
    {
        phrase = sub_409b00() % 2 + 16;
        sub_458430(phrase);
        sub_458650(25);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 17 && g_4732c0 > g_543ad0 + 135)
    {
        sub_458430(19);
        fired = 1;
        sub_458650(18);
        g_4732e0 = 3;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 18 && g_4732c0 > g_543ad0 + 1500)
    {
        sub_458430(20);
        fired = 1;
        sub_458650(19);
        g_4732c0 = 0;
    }
    if (rule == 19 && g_4732c0 > g_543ad0 + 55)
    {
        g_4732e0 = 0;
        fired = 1;
        sub_4112e0();
    }
    if (rule == 20 && ((report->unk_2c & 0x1) || (report->unk_2c & 0x2)))
    {
        sub_4586a0(9);
        fired = 1;
        sub_458650(10);
    }
    if (rule == 21 && (report->unk_2c & 0x10))
    {
        sub_4586a0(7);
        sub_4586a0(25);
        sub_458650(6);
        sub_458650(8);
        fired = 1;
        g_4732e0 = 0;
    }
    if (rule == 22 && (report->unk_2c & 0x80))
    {
        sub_4586a0(16);
        sub_4586a0(25);
        sub_458650(27);
        sub_458650(17);
        fired = 1;
        g_4732e0 = 0;
    }
    if (rule == 23 && (report->unk_2c & 0x40))
    {
        sub_458650(19);
        fired = 1;
        sub_4586a0(25);
        sub_4586a0(16);
        g_4732e0 = 0;
    }
    if (rule == 24 && (report->unk_2c & 0x20))
    {
        sub_458650(11);
        sub_4586a0(25);
        sub_4586a0(31);
        sub_4586a0(12);
        sub_4586a0(8);
        fired = 1;
        g_4732e0 = 0;
    }
    if (rule == 25 && g_4732c0 > g_543ad0 + 200)
    {
        phrase = sub_409b00() % 3 + 25;
        sub_458430(phrase);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 27 && g_4732c0 > 10)
    {
        sub_458430(24);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 30 && g_4732c0 > g_543ad0 + 135)
    {
        phrase = sub_409b00() % 3 + 5;
        sub_458430(phrase);
        sub_458650(25);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 31 && g_4732c0 > g_543ad0 + 135)
    {
        phrase = sub_409b00() % 2 + 11;
        sub_458430(phrase);
        sub_458650(25);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 33 && g_4732c0 > g_543ad0 + 35)
    {
        report->unk_30 = 335;
        g_4732e0 = 7;
        sub_458650(3);
        fired = 1;
        sub_458650(4);
    }
    if (rule == 34 && g_4732c0 > g_543ad0 + 35)
    {
        report->unk_30 = 351;
        g_4732e0 = 6;
        sub_458650(21);
        fired = 1;
        sub_458650(7);
    }
    if (rule == 35 && g_4732c0 > g_543ad0 + 35)
    {
        g_4732e0 = 4;
        report->unk_30 = 383;
        sub_458650(24);
        sub_458650(12);
        sub_4586a0(8);
        fired = 1;
    }
    if (rule == 36 && g_4732c0 > g_543ad0 + 35)
    {
        report->unk_30 = 0xffff;
        g_4732e0 = 5;
        sub_458650(22);
        fired = 1;
        sub_458650(16);
    }
    return fired;
}

// FUNCTION: 0x00459020
void sub_459020(carReport_t *report)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++)
    {
        if (sub_458820(g_543a90[i], report))
        {
            sub_4586a0(g_543a90[i]);
        }
    }
    if (i == 0)
    {
        printf("\n no rules in firing set \n");
    }
    sub_458700();
}

// FUNCTION: 0x004590a0
u8 sub_4590a0(s16 rule, carReport_t *report)
{
    u8 fired = 0;

    if (rule == 1 && (sub_45d050() || ((report->unk_2c & 0x10) && g_4732c0 > 10)))
    {
        g_543acf = 0;
        sub_458650(3);
        sub_458650(4);
        sub_458650(5);
        sub_458650(6);
        sub_458650(11);
        sub_458650(16);
        sub_458650(18);
        sub_458650(24);
        sub_458650(26);
        sub_458650(27);
        sub_458650(28);
        fired = 1;
        g_race.unk_458 = 1;
        g_race.unk_45c = 1;
        report->unk_30 = 0xffff;
    }
    if (rule == 2 && report->unk_28)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = 0;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(6);
        sub_458650(10);
        sub_4586a0(5);
        sub_4586a0(11);
        fired = 1;
    }
    if (rule == 3 && report->unk_0 == 0x33 && report->velocity.vy < 0)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = 6;
            sub_458430(g_4732c4);
            fired = 1;
            sub_458650(13);
            g_4732c0 = 0;
        }
        else
        {
            fired = 0;
        }
        if (!g_4732cc)
        {
            g_4732cc = 1;
        }
        sub_458650(7);
        sub_4586a0(5);
        sub_4586a0(11);
        sub_4586a0(24);
        sub_4586a0(10);
    }
    if (rule == 4)
    {
        s32 angle = (0x800 - report->rotation.vz) % 0x1000;

        if (g_4732c0 > g_543ad0 + 35 && report->unk_0 != 0x32 &&
            Cos(angle) * report->speed / 0x1000 > 850)
        {
            g_4732c4 = 13;
            sub_458430(g_4732c4);
            fired = 1;
            g_4732c0 = 0;
        }
    }
    if (rule == 5 && g_4732c0 > g_543ad0 + 35 && report->unk_0 == 0x32 && g_4732c8 &&
        g_race.unk_464 > 1200)
    {
        if (g_4732d0)
        {
            g_4732c4 = sub_409b00() % 2 + 15;
        }
        else
        {
            g_4732c4 = 14;
        }
        sub_458430(g_4732c4);
        g_4732d0 = 1;
        report->car->finished = 1;
        fired = 1;
        report->unk_30 = 332;
        sub_458650(8);
        sub_4586a0(24);
        g_4732c0 = 0;
        g_4732c8 = 0;
    }
    if (rule == 6 && report->unk_28)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = sub_409b00() % 5 + 1;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(10);
        sub_4586a0(5);
        sub_4586a0(11);
        fired = 0;
    }
    if (rule == 7 && g_4732c0 > g_543ad0 + 35 && report->unk_0 == 0x32 && g_4732cc)
    {
        g_4732c4 = sub_409b00() % 3 + 18;
        report->car->finished = 1;
        fired = 1;
        report->unk_30 = 332;
        sub_458430(g_4732c4);
        sub_458650(8);
        sub_4586a0(24);
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 8 && g_4732c0 > g_543ad0 + 35)
    {
        sub_4112c0();
        report->car->finished = 0;
        report->unk_30 = 0xffff;
        sub_41f170();
        g_race.unk_45c = 1;
        g_race.unk_458 = 1;
        if (g_4732d0)
        {
            g_543acc = sub_41d140(0, 54, 0, 0, 128, 0);
            sub_458650(29);
        }
        sub_458650(3);
        sub_458650(4);
        sub_458650(5);
        sub_458650(18);
        sub_458650(11);
        sub_458650(24);
        sub_458650(27);
        sub_458650(28);
        sub_4586a0(7);
        sub_4586a0(10);
        sub_4586a0(19);
        sub_4586a0(20);
        sub_4586a0(21);
        sub_4586a0(22);
        sub_4586a0(23);
        fired = 1;
        g_4732c8 = 0;
        g_4732cc = 0;
    }
    if (rule == 9 && g_4732c0 > g_543ad0 + 35 && report->unk_0 == 0x33 && report->velocity.vy < 0)
    {
        g_4732c4 = 7;
        sub_458430(g_4732c4);
        fired = 1;
        report->car->finished = 1;
        report->unk_30 = 332;
        sub_458650(8);
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 10 && g_4732c0 > g_543ad0 + 35 && report->unk_0 == 0x32 && g_4732c8)
    {
        g_4732c4 = sub_409b00() % 3 + 21;
        sub_458430(g_4732c4);
        report->car->finished = 1;
        fired = 1;
        report->unk_30 = 332;
        sub_458650(8);
        sub_4586a0(24);
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 11 && g_4732c0 > g_543ad0 + 35 && report->unk_0 == 0x32 && g_4732c8 &&
        g_race.unk_464 < 1201)
    {
        g_4732c4 = 17;
        sub_458430(g_4732c4);
        fired = 1;
        report->car->finished = 1;
        report->unk_30 = 332;
        sub_458650(12);
        sub_4586a0(24);
        g_4732c8 = 0;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 12 && g_4732c0 > g_543ad0 + 45)
    {
        sub_458650(8);
        fired = 1;
        sub_4112e0();
    }
    if (rule == 13 && report->unk_0 != 0x33)
    {
        sub_458650(9);
        fired = 1;
    }
    if (rule == 16 && report->unk_0 == 0x35)
    {
        sub_458650(25);
        fired = 1;
        sub_458650(17);
    }
    if (rule == 17 && report->unk_0 != 0x35)
    {
        sub_458650(16);
        fired = 1;
        sub_4586a0(25);
    }
    if (rule == 18 && report->unk_0 + g_4732cc == 0x36 && report->speed > 0)
    {
        sub_458650(19);
        fired = 1;
    }
    if (rule == 19 && report->unk_0 + g_4732cc == 0x37 && report->speed > 0)
    {
        sub_458650(20);
        fired = 1;
        g_4732cc += 2;
    }
    if (rule == 20 && report->unk_0 + g_4732cc == 0x38 && report->speed > 0)
    {
        sub_458650(21);
        fired = 1;
    }
    if (rule == 21 && report->unk_0 + g_4732cc == 0x39 && report->speed > 0)
    {
        sub_458650(22);
        fired = 1;
        g_4732cc += 2;
    }
    if (rule == 22 && report->unk_0 + g_4732cc == 0x3a && report->speed > 0)
    {
        sub_458650(23);
        fired = 1;
    }
    if (rule == 23 && report->unk_0 + g_4732cc == 0x3b && report->speed > 0)
    {
        fired = 1;
        g_4732c8 = 1;
    }
    if (rule == 24 && g_4732c0 > 20 && report->unk_0 == 0x32 && !g_4732c8)
    {
        g_4732c4 = sub_409b00() % 4 + 9;
        sub_458430(g_4732c4);
        sub_458650(8);
        report->car->finished = 1;
        fired = 1;
        report->unk_30 = 332;
        g_4732c0 = 0;
    }
    if (rule == 25 && g_4732c0 > g_543ad0 + 200)
    {
        g_4732c4 = sub_409b00() % 4 + 24;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 26 && g_4732c0 > g_543ad0 + 100 && report->unk_0 == 0x37 &&
        report->velocity.vy < -10 && report->speed > 10)
    {
        g_4732c4 = sub_409b00() % 4 + 28;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 27 && report->unk_0 == 0x32)
    {
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
        report->car->finished = 1;
        fired = 1;
        report->unk_30 = 332;
        sub_41d350(g_543acc, 0);
        sub_4586a0(29);
    }
    if (rule == 28 && report->unk_0 == 0x43)
    {
        if (g_4732c0 > g_543ad0)
        {
            g_4732c4 = sub_409b00() % 3 + 10;
            sub_458430(g_4732c4);
            sub_458650(8);
            fired = 1;
        }
        else
        {
            fired = 0;
        }
        sub_41d350(g_543acc, 0);
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
        report->car->finished = 1;
        report->unk_30 = 332;
    }
    if (rule == 29 && g_race.unk_464 > 1200)
    {
        sub_41d070(50, 0, 0, 128, 0);
        fired = 1;
        sub_41d350(g_543acc, 0);
    }
    if (rule == 30 && g_4732c0 > g_543ad0 + 15)
    {
        fired = 1;
        g_4732cc = 1;
        sub_458650(7);
    }
    return fired;
}

// FUNCTION: 0x00459ad0
void sub_459ad0(carReport_t *report)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++)
    {
        if (sub_4590a0(g_543a90[i], report))
        {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

// FUNCTION: 0x00459b40
u8 sub_459b40(s16 rule, carReport_t *report)
{
    u8 fired = 0;

    if (rule == 1 && (sub_45d050() || ((report->unk_2c & 0x10) && g_4732c0 > 10)))
    {
        g_543acf = 0;
        sub_458650(2);
        sub_458650(6);
        sub_458650(3);
        sub_458650(5);
        sub_458650(11);
        sub_458650(16);
        sub_458650(18);
        sub_458650(24);
        sub_458650(26);
        sub_458650(28);
        fired = 1;
        g_race.unk_458 = 1;
        g_race.unk_45c = 1;
        report->unk_30 = 0xffff;
        g_543ad0 = 50;
        g_4732c0 = 0;
    }
    if (rule == 2 && report->unk_0 == 0x32)
    {
        report->car->finished = 1;
        fired = 1;
        report->unk_30 = 332;
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
        sub_41d350(g_543acc, 0);
        sub_4586a0(29);
    }
    if (rule == 3 && report->unk_0 == 0x33 && report->velocity.vy > 0)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = 5;
            sub_458430(g_4732c4);
            fired = 1;
            sub_458650(14);
            g_4732c0 = 0;
        }
        else
        {
            fired = 0;
        }
        sub_458650(7);
        sub_4586a0(5);
        sub_4586a0(11);
        sub_4586a0(10);
        sub_4586a0(24);
    }
    if (rule == 4 && g_4732c0 > g_543ad0 + 35)
    {
        g_543ad0 = 10;
        if (g_4732d4 && g_4732dc > 3)
        {
            g_4732c4 = 7;
            sub_458430(g_4732c4);
        }
        else if (!g_4732d4)
        {
            g_4732c4 = sub_409b00() % 3 + 8;
            sub_458430(g_4732c4);
        }
        g_4732c0 = 0;
        fired = 1;
        g_4732d4 = 0;
    }
    if (rule == 5 && g_4732c0 > g_543ad0 && report->unk_0 == 0x32 && g_4732c8 &&
        g_race.unk_464 > 1200)
    {
        if (g_4732d0)
        {
            g_4732c4 = sub_409b00() % 3 + 12;
        }
        else
        {
            g_4732c4 = 11;
        }
        sub_458430(g_4732c4);
        g_4732d0 = 1;
        fired = 1;
        sub_458650(15);
        sub_458650(8);
        sub_4586a0(24);
        g_4732c0 = 0;
        g_4732c8 = 0;
    }
    if (rule == 6 && report->unk_28)
    {
        if (g_4732c0 > g_543ad0)
        {
            g_4732c4 = sub_409b00() % 5;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(10);
        sub_4586a0(5);
        sub_4586a0(11);
        fired = 0;
    }
    if (rule == 7 && g_4732c0 > g_543ad0 && report->unk_0 == 0x32)
    {
        g_4732c4 = sub_409b00() % 3 + 17;
        sub_458430(g_4732c4);
        sub_458650(8);
        sub_4586a0(24);
        fired = 1;
        g_4732c0 = 0;
        g_4732c8 = 0;
    }
    if (rule == 8 && g_4732c0 > 200)
    {
        sub_4112c0();
        sub_458650(3);
        sub_458650(5);
        sub_458650(13);
        sub_458650(18);
        sub_458650(11);
        sub_458650(24);
        sub_458650(28);
        sub_4586a0(7);
        sub_4586a0(10);
        sub_4586a0(19);
        sub_4586a0(20);
        sub_4586a0(21);
        sub_4586a0(22);
        sub_4586a0(23);
        fired = 1;
        g_4732c8 = 0;
        g_4732cc = 0;
    }
    if (rule == 9 && g_4732c0 > g_543ad0 && report->unk_0 == 0x33 && report->velocity.vy > 0)
    {
        g_4732c4 = 6;
        sub_458430(g_4732c4);
        sub_458650(4);
        sub_458650(8);
        fired = 1;
        report->car->finished = 1;
        report->unk_30 = 332;
        g_4732c0 = 0;
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
    }
    if (rule == 10 && g_4732c0 > g_543ad0 && report->unk_0 == 0x32 && g_4732c8)
    {
        g_4732c4 = sub_409b00() % 3 + 20;
        sub_458430(g_4732c4);
        sub_458650(8);
        sub_458650(4);
        sub_4586a0(24);
        fired = 1;
        g_4732c8 = 0;
        g_4732c0 = 0;
    }
    if (rule == 11 && g_4732c0 > g_543ad0 && report->unk_0 == 0x32 && g_4732c8 &&
        g_race.unk_464 < 1201)
    {
        g_4732c4 = 16;
        sub_458430(g_4732c4);
        sub_458650(12);
        sub_4586a0(24);
        fired = 1;
        g_4732c8 = 0;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 12 && g_4732c0 > g_543ad0 + 75)
    {
        fired = 1;
        sub_4112e0();
    }
    if (rule == 13 && g_4732c0 > g_543ad0 + 35)
    {
        sub_458650(2);
        report->car->finished = 0;
        report->unk_30 = 0xffff;
        sub_41f170();
        g_race.unk_458 = 1;
        g_race.unk_45c = 1;
        if (g_4732d0)
        {
            sub_458650(29);
        }
        fired = 1;
    }
    if (rule == 14 && report->unk_0 != 0x33)
    {
        sub_458650(9);
        fired = 1;
    }
    if (rule == 15 && g_4732c0 > g_543ad0 + 35)
    {
        fired = 1;
    }
    if (rule == 16 && report->unk_0 == 0x35)
    {
        sub_458650(25);
        fired = 1;
        sub_458650(17);
        g_4732c0 = 0;
    }
    if (rule == 17 && report->unk_0 != 0x35)
    {
        sub_458650(16);
        fired = 1;
        sub_4586a0(25);
        g_4732c0 = 0;
    }
    if (rule == 18 && report->unk_0 == 0x36 && report->speed > 0)
    {
        sub_458650(19);
        fired = 1;
    }
    if (rule == 19 && report->unk_0 == 0x37 && report->speed > 0)
    {
        sub_458650(20);
        fired = 1;
        g_4732cc += 2;
    }
    if (rule == 20 && report->unk_0 == 0x38 && report->speed > 0)
    {
        sub_458650(21);
        fired = 1;
    }
    if (rule == 21 && report->unk_0 == 0x39 && report->speed > 0)
    {
        sub_458650(22);
        fired = 1;
        g_4732cc += 2;
    }
    if (rule == 22 && report->unk_0 == 0x3a && report->speed > 0)
    {
        sub_458650(23);
        fired = 1;
    }
    if (rule == 23 && report->unk_0 == 0x3b && report->speed > 0)
    {
        fired = 1;
        g_4732c8 = 1;
    }
    if (rule == 24 && g_4732c0 > 20 && report->unk_0 == 0x32 && !g_4732c8)
    {
        g_4732c4 = sub_409b00() % 2 + 23;
        sub_458430(g_4732c4);
        sub_458650(8);
        g_4732c0 = 0;
        fired = 1;
    }
    if (rule == 25 && g_4732c0 > g_543ad0 + 200)
    {
        g_4732c4 = sub_409b00() % 4 + 25;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 26 && g_4732c0 > g_543ad0 + 100 && report->unk_0 == 0x37 && report->speed > 10)
    {
        g_4732c4 = sub_409b00() % 3 + 29;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 28 && report->unk_0 == 0x43)
    {
        if (g_4732c0 > g_543ad0)
        {
            g_4732c4 = sub_409b00() % 2 + 23;
            sub_458430(g_4732c4);
            sub_458650(8);
            fired = 1;
        }
        else
        {
            fired = 0;
        }
        sub_41d350(g_543acc, 0);
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
        report->car->finished = 1;
        report->unk_30 = 332;
    }
    if (rule == 29 && g_race.unk_464 > 1200)
    {
        sub_41d070(50, 0, 0, 128, 0);
        fired = 1;
        sub_41d350(g_543acc, 0);
    }
    return fired;
}

// FUNCTION: 0x0045a430
void sub_45a430(carReport_t *report)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++)
    {
        if (sub_459b40(g_543a90[i], report))
        {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

// FUNCTION: 0x0045a4a0
u8 sub_45a4a0(s16 rule, carReport_t *report)
{
    u8 fired = 0;

    if (rule == 1 && (g_4732c0 > g_543ad0 + 35 || ((report->unk_2c & 0x10) && g_4732c0 > 50)))
    {
        g_543acf = 0;
        sub_458650(2);
        sub_458650(3);
        sub_458650(4);
        sub_458650(5);
        sub_458650(10);
        sub_458650(13);
        sub_458650(20);
        sub_458650(21);
        sub_458650(26);
        fired = 1;
        g_race.unk_458 = 1;
        g_race.unk_45c = 1;
        report->unk_30 = 0xffff;
        g_543ad0 = 50;
        g_4732c0 = 0;
    }
    if (rule == 2 && report->unk_28)
    {
        if (g_4732c0 > g_543ad0)
        {
            g_4732c4 = sub_409b00() % 5;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        fired = 0;
        if (g_4732dc == 2)
        {
            sub_458650(19);
            sub_4586a0(13);
            sub_4586a0(17);
            sub_4586a0(20);
        }
        g_4732dc++;
    }
    if (rule == 3 && report->unk_0 == 0x33)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = sub_409b00() % 3 + 5;
            sub_458430(g_4732c4);
            sub_458650(16);
            g_4732c0 = 0;
        }
        sub_458650(18);
        sub_458650(16);
        if (g_4732dc == 2)
        {
            sub_4586a0(13);
            sub_4586a0(17);
            sub_4586a0(20);
        }
        fired = 1;
    }
    if (rule == 4 && report->unk_0 != 0x32)
    {
        fired = 1;
        sub_458650(17);
    }
    if (rule == 5 && g_4732cc - report->unk_0 == -54)
    {
        sub_458650(6);
        fired = 1;
    }
    if (rule == 6 && g_4732cc - report->unk_0 == -55)
    {
        sub_458650(7);
        fired = 1;
    }
    if (rule == 7 && g_4732cc - report->unk_0 == -56)
    {
        sub_458650(8);
        fired = 1;
    }
    if (rule == 8 && g_4732cc - report->unk_0 == -57)
    {
        sub_458650(9);
        fired = 1;
    }
    if (rule == 9 && g_4732cc - report->unk_0 == -58)
    {
        if (!g_4732cc)
        {
            sub_458650(5);
        }
        g_4732cc += 5;
        fired = 1;
    }
    if (rule == 10 && report->unk_0 == 0x41 && report->speed > 0)
    {
        sub_458650(11);
        fired = 1;
    }
    if (rule == 11 && report->unk_0 == 0x42 && report->speed > 0)
    {
        sub_458650(10);
        fired = 1;
        sub_458650(12);
        g_4732c8 = 1;
    }
    if (rule == 12 && report->unk_0 == 0x32)
    {
        g_4732d8++;
        sub_4268e0();
        sub_4586a0(18);
        sub_4586a0(19);
        sub_458650(5);
        sub_458650(4);
        sub_458650(20);
        sub_458650(13);
        g_4732c0 = 0;
        fired = 1;
        g_4732dc = 0;
        g_4732c8 = 0;
        g_4732cc = 0;
        if (!report->car->finished)
        {
            g_543ad0 = 200;
        }
        g_4732d4 = 0;
        sub_41f170();
    }
    if (rule == 13 && g_4732c0 > g_543ad0 && report->unk_0 == 0x32 && g_4732c8 &&
        g_4732d8 > 4 && g_race.unk_464 < 2100)
    {
        g_4732c4 = 17;
        sub_458430(g_4732c4);
        sub_458650(14);
        report->unk_30 = 332;
        report->car->finished = 1;
        fired = 1;
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
        g_4732c8 = 0;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 14 && g_4732c0 > g_543ad0 + 115)
    {
        fired = 1;
        sub_4112e0();
    }
    if (rule == 15 && g_4732c0 > g_543ad0 + 35)
    {
        fired = 1;
    }
    if (rule == 16 && report->unk_0 != 0x33)
    {
        g_4732dc++;
        sub_458650(3);
        fired = 1;
    }
    if (rule == 17 && report->unk_0 == 0x32 && !g_4732c8)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = sub_409b00() % 3 + 18;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        fired = 1;
    }
    if (rule == 18 && report->unk_0 == 0x32 && g_4732c8)
    {
        if (g_4732c0 > g_543ad0)
        {
            if (g_4732dc > 4)
            {
                if (g_4732dc > 6)
                {
                    g_4732c4 = 12;
                }
                else
                {
                    g_4732c4 = sub_409b00() % 3 + 8;
                }
            }
            else
            {
                g_4732c4 = sub_409b00() % 2 + 21;
            }
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        fired = 1;
    }
    if (rule == 19 && report->unk_0 == 0x32 && g_4732c8)
    {
        if (g_4732c0 > g_543ad0)
        {
            if (g_4732dc > 4)
            {
                if (g_4732dc > 6 && !g_4732d4)
                {
                    g_4732c4 = 12;
                    g_4732d4 = 1;
                }
                else
                {
                    g_4732c4 = sub_409b00() % 3 + 8;
                }
            }
            else
            {
                g_4732c4 = sub_409b00() % 2 + 23;
            }
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        fired = 1;
    }
    if (rule == 20 && report->unk_0 == 0x32 && g_4732c8 && g_4732cc == 10)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = sub_409b00() % 4 + 13;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_41d070(53, 0, 0, 128, 0);
        fired = 1;
    }
    if (rule == 21 && report->unk_0 == 0x35)
    {
        sub_458650(25);
        fired = 1;
        sub_458650(22);
        g_4732c0 = 0;
    }
    if (rule == 22 && report->unk_0 != 0x35)
    {
        sub_458650(21);
        fired = 1;
        sub_4586a0(25);
        g_4732c0 = 0;
    }
    if (rule == 25 && g_4732c0 > g_543ad0 + 200)
    {
        g_4732c4 = sub_409b00() % 3 + 25;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 26 && g_4732c0 > g_543ad0 + 100 && report->unk_0 == 0x41 && report->speed > 10)
    {
        g_4732c4 = sub_409b00() % 4 + 28;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    return fired;
}

// FUNCTION: 0x0045ac10
void sub_45ac10(carReport_t *report)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; i < g_4732b4; i++)
    {
        if (sub_45a4a0(g_543a90[i], report))
        {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}

// FUNCTION: 0x0045ac80
u8 sub_45ac80(s16 rule, carReport_t *report)
{
    u8 fired = 0;

    if (rule == 1 && (g_4732c0 > g_543ad0 + 35 || ((report->unk_2c & 0x10) && g_4732c0 > 50)))
    {
        g_543acf = 0;
        sub_458650(2);
        sub_458650(4);
        sub_458650(10);
        sub_458650(11);
        sub_458650(12);
        sub_458650(13);
        sub_458650(14);
        sub_458650(15);
        sub_458650(16);
        sub_458650(17);
        sub_458650(18);
        sub_458650(19);
        sub_458650(20);
        sub_458650(27);
        sub_458650(31);
        sub_458650(33);
        sub_458650(36);
        fired = 1;
        g_race.unk_458 = 1;
        g_race.unk_45c = 1;
        report->unk_30 = 0xffff;
        report->car->finished = 0;
        g_4732d8 = 0;
    }
    if (rule == 2 && report->unk_28 && g_4732c0 > g_543ad0)
    {
        if (report->unk_24 == 2 && g_4732d4)
        {
            g_4732c4 = 11;
        }
        else
        {
            g_4732c4 = sub_409b00() % 7 + 7;
            if (g_4732c4 == 11)
            {
                g_4732c4 = 7;
            }
        }
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 3 && report->unk_0 != 0x32)
    {
        fired = 1;
        sub_458650(12);
    }
    if (rule == 4 && !(report->unk_2c & 0x10) && g_4732c0 > g_543ad0 + 50 && !g_4732c8 &&
        report->speed > 0)
    {
        g_4732c4 = sub_409b00() % 4;
        sub_458430(g_4732c4);
        g_4732c0 = 0;
        fired = 1;
    }
    if (rule == 5 && report->unk_0 == 0x37)
    {
        g_4732c8 = 0;
        sub_458650(6);
        fired = 1;
    }
    if (rule == 6 && report->unk_0 == 0x38)
    {
        sub_458650(38);
        fired = 1;
    }
    if (rule == 7 && report->unk_0 == 0x3b)
    {
        sub_458650(8);
        fired = 1;
    }
    if (rule == 8 && report->unk_0 == 0x3c)
    {
        sub_458650(9);
        fired = 1;
        sub_4586a0(31);
        sub_4586a0(4);
    }
    if (rule == 9 && report->unk_0 == 0x3e)
    {
        g_4732c8 = 1;
        fired = 1;
    }
    if (rule == 10 && report->unk_0 == 0x36 && report->velocity.vy > 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 11 && report->unk_0 == 0x37 && report->velocity.vy > 0 &&
        report->velocity.vx < 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 12 && report->unk_0 == 0x38 && report->velocity.vy > 0 &&
        report->velocity.vx < 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 13 && report->unk_0 == 0x39 && report->velocity.vx < 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 14 && report->unk_0 == 0x3a && report->velocity.vy < 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 15 && report->unk_0 == 0x3b && report->velocity.vy < 0 &&
        report->velocity.vx > 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 16 && report->unk_0 == 0x3c && report->velocity.vy < 0 &&
        report->velocity.vx > 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 17 && report->unk_0 == 0x3d && report->velocity.vx > 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 18 && report->unk_0 == 0x3e && report->velocity.vx < 0 && g_4732c0 > g_543ad0)
    {
        sub_458650(23);
        fired = 0;
    }
    if (rule == 19 && report->unk_0 != 0x32)
    {
        sub_458650(4);
        sub_458650(5);
        sub_458650(25);
        sub_458650(26);
        sub_458650(32);
        sub_458650(37);
        fired = 1;
        g_4732c0 = 0;
        g_4732cc = 0;
        if (!report->car->finished)
        {
            g_543ad0 = 200;
        }
    }
    if (rule == 20 && g_4732c0 > g_543ad0 && report->unk_0 == 0x32 && g_4732c8 && g_4732d8 > 4)
    {
        g_4732c4 = 26;
        sub_458430(g_4732c4);
        sub_458650(21);
        report->unk_30 = 332;
        report->car->finished = 1;
        fired = 1;
        g_race.unk_458 = 0;
        g_race.unk_45c = 0;
        g_4732c0 = 0;
        g_51b794 = 1;
    }
    if (rule == 21 && g_4732c0 > g_543ad0 + 95)
    {
        fired = 1;
        sub_4112e0();
    }
    if (rule == 22 && g_4732c0 > g_543ad0 + 35)
    {
        report->unk_30 = 0xffff;
        report->car->finished = 0;
        fired = 1;
    }
    if (rule == 23 && g_4732c0 > g_543ad0 + 35)
    {
        g_4732c4 = sub_409b00() % 3 + 14;
        sub_458430(g_4732c4);
        sub_458650(24);
        fired = 1;
        g_4732c0 = 0;
    }
    if (rule == 24 && report->unk_0 == 0)
    {
        sub_458650(10);
        sub_458650(11);
        sub_458650(12);
        sub_458650(13);
        sub_458650(14);
        sub_458650(15);
        sub_458650(16);
        sub_458650(17);
        sub_458650(18);
        fired = 1;
    }
    if (rule == 25 && report->unk_0 == 0x32 && !g_4732c8)
    {
        if (g_4732c0 > g_543ad0 + 35)
        {
            g_4732c4 = sub_409b00() % 2 + 27;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(19);
        fired = 1;
    }
    if (rule == 26 && report->unk_0 == 0x32 && g_4732c8)
    {
        if (g_4732c0 > 20)
        {
            g_4732c4 = 0;
            if (g_race.unk_464 < 2000)
            {
                g_4732c4 = sub_409b00() % 3 + 17;
            }
            if (g_race.unk_464 < 1500)
            {
                g_4732c4 = sub_409b00() % 3 + 20;
            }
            if (g_race.unk_464 < 1200)
            {
                g_4732c4 = sub_409b00() % 3 + 23;
            }
            if (g_4732c4)
            {
                sub_458430(g_4732c4);
                g_4732c0 = 0;
            }
        }
        sub_41d070(53, 0, 0, 128, 0);
        fired = 1;
        sub_458650(19);
    }
    if (rule == 27 && report->unk_0 == 0x35)
    {
        sub_458650(28);
        fired = 1;
        sub_458650(29);
        g_4732c0 = 0;
    }
    if (rule == 28 && report->unk_0 != 0x35)
    {
        sub_458650(27);
        fired = 1;
        sub_4586a0(29);
        g_4732c0 = 0;
    }
    if (rule == 29 && g_4732c0 > g_543ad0 + 200)
    {
        g_4732c4 = sub_409b00() % 3 + 29;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 30 && g_4732c0 > g_543ad0 + 100 && report->unk_0 == 0x41 && report->speed > 10)
    {
        g_4732c4 = sub_409b00() % 4 + 24;
        sub_458430(g_4732c4);
        fired = 0;
        g_4732c0 = 0;
    }
    if (rule == 31 && report->car->skidPlaying && report->unk_0 == 0 && g_4732c0 > g_543ad0)
    {
        if (sub_409b00() % 3 == 0)
        {
            g_4732c4 = sub_409b00() % 5 + 3;
            sub_458430(g_4732c4);
            g_4732c0 = 0;
        }
        sub_458650(32);
        fired = 1;
    }
    if (rule == 32 && !report->car->skidPlaying)
    {
        sub_458650(31);
        fired = 1;
    }
    if (rule == 33 && report->speed == 0)
    {
        sub_458650(29);
        fired = 1;
        sub_458650(34);
    }
    if (rule == 34 && report->speed > 0)
    {
        sub_458650(33);
        fired = 1;
        sub_4586a0(29);
    }
    if (rule == 35 && report->unk_0 == 0x32 && g_4732c8)
    {
        sub_458650(36);
        sub_4268e0();
        sub_41f170();
        g_4732d8++;
        fired = 1;
    }
    if (rule == 36 && report->unk_0 != 0x32)
    {
        sub_458650(35);
        fired = 1;
    }
    if (rule == 37 && report->unk_0 != 0x32)
    {
        fired = 1;
        g_4732c8 = 0;
    }
    if (rule == 38 && report->unk_0 == 0x39)
    {
        sub_458650(39);
        fired = 1;
    }
    if (rule == 39 && report->unk_0 == 0x3a)
    {
        sub_458650(7);
        fired = 1;
    }
    return fired;
}

// FUNCTION: 0x0045b640
void sub_45b640(carReport_t *report)
{
    s16 i;
    s16 fired[10] = { 0 };

    for (i = 0; g_543a90[i] != 0 && i < g_4732b4; i++)
    {
        if (sub_45ac80(g_543a90[i], report))
        {
            sub_4586a0(g_543a90[i]);
        }
    }
    sub_458700();
}
