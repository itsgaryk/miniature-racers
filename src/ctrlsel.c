/* ctrlsel.c -- choosing controllers */

#include <stdio.h>
#include <string.h>

#include "chalresult.h"
#include "ctrlsel.h"
#include "game.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "raceover.h"
#include "scene.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"

// GLOBAL: 0x00470548
u8 g_470548[8] = { 0, 96 };
// GLOBAL: 0x00470550
u8 g_470550[8] = { 127, 127, 31, 127, 0, 63, 31, 63 };
// GLOBAL: 0x00470558
u8 g_470558[8] = { 103, 83, 23, 75, 0, 23, 30, 19 };
// GLOBAL: 0x00470560
u8 g_470560[8] = { 128, 132, 224, 128, 255, 192, 240, 224 };
// GLOBAL: 0x00470568
u8 g_470568[8] = { 128, 148, 224, 128, 255, 192, 240, 224 };
// GLOBAL: 0x00470570
u8 g_470570[8] = { 103, 71, 23, 75, 0, 23, 30, 51 };
// GLOBAL: 0x00470578
u8 g_470578[8] = { 128, 144, 224, 128, 255, 192, 224, 192 };
// GLOBAL: 0x00470580
u8 g_470580[8] = { 103, 67, 23, 75, 0, 23, 30, 51 };
// GLOBAL: 0x00470588
u8 g_470588[8] = { 128, 148, 224, 128, 255, 192, 224, 192 };
// GLOBAL: 0x00470590
u8 g_470590[8] = { 128, 148, 224, 146, 255, 192, 224, 192 };
// GLOBAL: 0x00470598
u8 g_470598[10] = { 2, 16, 22, 35, 56, 64, 72 };

// GLOBAL: 0x005191d4
glide_t g_5191d4;
// GLOBAL: 0x00519204
s32 g_519204;
// GLOBAL: 0x00519208
s32 g_519208;
// GLOBAL: 0x0051920c
s32 g_51920c;
// GLOBAL: 0x00519210
s32 g_519210;
// GLOBAL: 0x00519214
gridPoint_t *g_519214;
// GLOBAL: 0x00519b1e
courseCursor_t g_519b1e;
// GLOBAL: 0x00519b2a
u8 g_519b2a[8];
// GLOBAL: 0x00519b32
u8 g_519b32[46];

// FUNCTION: 0x00433860
s32 sub_433860(void)
{
    s16 slide;
    s32 spin;
    u8 team, number;
    char buf[40];

    slide = sub_458060(g_menuPage.ctrlsel.unk_f4);
    spin = sub_458060(g_menuPage.ctrlsel.unk_f6);
    team = g_menuPage.ctrlsel.unk_f3 >> 1;
    number = g_menuPage.ctrlsel.unk_f3 + 1;
    sub_40cca0(&g_menuPage.common.unk_0, slide, 0);
    sub_4323c0(&g_menuPage.ctrlsel.unk_24, 0, slide);
    g_menuPage.ctrlsel.unk_64.scale.vx = g_menuPage.ctrlsel.unk_64.scale.vy =
        g_menuPage.ctrlsel.unk_64.scale.vz = spin;
    g_menuPage.ctrlsel.unk_64.pos.vx = 0;
    if (spin == 0x3000)
        g_menuPage.ctrlsel.unk_64.angle.vy += 45;
    sub_4512f0(&g_menuPage.ctrlsel.unk_64);
    if (g_game->mode == 2)
    {
        sprintf(buf, "%s PLAYER %d PRESS FIRE", g_473588[team],
                (g_menuPage.ctrlsel.unk_f3 & 1) + 1);
    }
    else
    {
        switch (g_game->gameType)
        {
        case 3:
        case 4:
        case 10:
            strcpy(buf, "PRESS FIRE");
            break;
        case 9:
            sprintf(buf, "%s PRESS FIRE", g_473588[team]);
            break;
        default:
            sprintf(buf, "PLAYER %d PRESS FIRE", number);
            break;
        }
    }
    sub_4328f0(&g_menuPage.ctrlsel.unk_24, g_menuPage.ctrlsel.unk_f2 == 2, 0x1800);
    sub_432560(buf, &g_menuPage.ctrlsel.unk_24, 1);
    sub_40cda0("SELECT CONTROLLER", &g_menuPage.common.unk_0, 1);
    return sub_4551e0();
}

// FUNCTION: 0x00433a10
void sub_433a10(s32 *x, s32 *y)
{
    *x = g_5191d4.x >> 8;
    *y = g_5191d4.y >> 8;
}

// FUNCTION: 0x00433a30
void sub_433a30(s32 x, s32 y)
{
    g_5191d4.x = x << 8;
    g_5191d4.targetX = x << 8;
    g_5191d4.y = y << 8;
    g_5191d4.targetY = y << 8;
    g_5191d4.speedY = 0;
    g_5191d4.speedX = 0;
    g_5191d4.accelY = 0;
    g_5191d4.accelX = 0;
    g_5191d4.steps = 0;
    g_5191d4.pending = 0;
}

// FUNCTION: 0x00433a70
void sub_433a70(s32 column, s32 row)
{
    sub_433a30((column - 15) * 0x5000, (row - 25) * 0x5000);
}

// FUNCTION: 0x00433a90
void sub_433a90(s32 minY, s32 maxY, s32 minX, s32 maxX)
{
    g_519204 = minY << 8;
    g_519208 = minX << 8;
    g_519210 = maxY << 8;
    g_51920c = maxX << 8;
}

// FUNCTION: 0x00433ac0
void sub_433ac0(s32 column, s32 row)
{
    g_5191d4.targetX = g_519214[row * 30 + column].x << 8;
    g_5191d4.targetY = g_519214[row * 30 + column].y << 8;
    if (g_5191d4.x != g_5191d4.targetX || g_5191d4.y != g_5191d4.targetY)
    {
        g_5191d4.steps = 8;
        g_5191d4.pending = 1;
        g_5191d4.topX = (g_5191d4.targetX - g_5191d4.x) * 2 / 24 - g_5191d4.speedX / 3;
        g_5191d4.topY = (g_5191d4.targetY - g_5191d4.y) * 2 / 24 - g_5191d4.speedY / 3;
        g_5191d4.accelX = (g_5191d4.topX - g_5191d4.speedX) / 8;
        g_5191d4.accelY = (g_5191d4.topY - g_5191d4.speedY) / 8;
    }
}

// FUNCTION: 0x00433bb0
void sub_433bb0(void)
{
    if (g_5191d4.steps == 0)
    {
        if (g_5191d4.pending)
        {
            g_5191d4.pending = 0;
            g_5191d4.steps = 16;
            g_5191d4.accelX = -(g_5191d4.topX / 16);
            g_5191d4.accelY = -(g_5191d4.topY / 16);
        }
        else
        {
            g_5191d4.speedY = 0;
            g_5191d4.speedX = 0;
            g_5191d4.accelY = 0;
            g_5191d4.accelX = 0;
        }
    }
    if (g_5191d4.steps > 0)
    {
        g_5191d4.speedX += g_5191d4.accelX;
        g_5191d4.speedY += g_5191d4.accelY;
        g_5191d4.x += g_5191d4.speedX;
        g_5191d4.y += g_5191d4.speedY;
        g_5191d4.steps--;
    }
    if (g_519210 < g_5191d4.y)
        g_5191d4.y = g_519210;
    if (g_519204 > g_5191d4.y)
        g_5191d4.y = g_519204;
}

// FUNCTION: 0x00433ca0
s32 sub_433ca0(s32 refresh)
{
    s32 forced;

    if (g_race.unk_130 == 0 && (((g_game->gameType == 3 || g_game->gameType == 4) &&
                           g_game->unk_29a3 == 0 && g_game->unk_29a2 == 0) ||
                          g_game->gameType == 11 || g_game->gameType == 5 ||
                          g_game->gameType == 9 || g_game->gameType == 7 ||
                          (g_game->gameType == 8 && g_game->playerCount <= 4 &&
                           g_game->unk_29a1 == 1 && g_game->unk_29a2 == 0) ||
                          (g_game->gameType == 8 && g_game->playerCount > 4 &&
                           g_game->unk_29a1 == 0 && g_game->unk_29a2 == 0)))
        forced = 1;
    else
        forced = 0;

    if (g_game->mode != 4 || g_netActive != 0)
    {
        if (refresh)
            sub_433e50();
        if (g_race.unk_130)
            g_game->unk_72 = sub_404d20(g_470598[sub_409b00() % 10]);
        else if (g_game->gameType == 0 || g_game->gameType == 2 || g_game->gameType == 1 ||
                 g_game->gameType == 6 || g_game->gameType == 4)
            g_game->unk_72 = sub_45c8b0();
        else
            g_game->unk_72 = sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group]);
        if (g_game->gameType != 10)
            g_race.track = g_46c5b0[g_game->unk_72];
    }
    if (!forced && g_51b610 == g_race.track && g_game->gameType != 10)
        return 0;
    return 1;
}

// FUNCTION: 0x00433e20
s32 sub_433e20(s32 group, s32 index)
{
    s32 i, sum;

    sum = 0;
    for (i = 0; i < group; i++)
        sum += g_519b2a[i];
    sum += index;
    return sub_404d20(g_519b32[sum]);
}

/* Not matched yet: the on-mask pointer is not kept in a register and the byte locals get
   different stack slots. */
// STUB: 0x00433e50
void sub_433e50(void)
{
    u8 *on, *off;
    u8 mask[8];
    s32 i, j, bit, matching;
    s32 count = 0;
    s32 base;

    if (g_game->mode == 4)
    {
        if (g_game->unk_6e == 1)
        {
            off = g_470590;
            on = g_470580;
        }
        else
        {
            off = g_470578;
            on = g_470570;
        }
    }
    else
    {
        switch (g_game->gameType)
        {
        case 3:
        case 4:
            off = g_470560;
            on = g_470558;
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            off = g_470578;
            on = g_470570;
            break;
        case 7:
            off = g_470588;
            on = g_470580;
            break;
        case 11:
            off = g_470568;
            on = g_470558;
            break;
        default:
            return;
        }
    }
    if (g_game->unk_65[2])
        on = g_470550;

    base = 0;
    for (i = 0; i < 8; i++)
    {
        mask[i] = on[i];
        g_519b2a[i] = 0;
        for (j = 0; j < g_game->unk_9c; j++)
            mask[i] |= g_game->characters[j].unk_372[0x20 + i];
        switch (sub_4340f0())
        {
        case 0:
            mask[i] &= g_470548[i];
            break;
        case 1:
            mask[i] &= ~g_470548[i];
            break;
        }
        if (i == 1)
        {
            s8 mode = g_game->gameType;

            if (mode == 7)
            {
                matching = 0;
                for (j = 0; j < g_game->playerCount; j++)
                    if (g_game->unk_76[j] == 5 || g_game->unk_76[j] == 17)
                        matching++;
                if (g_game->playerCount > matching)
                    mask[1] &= 0xfb;
            }
            if (g_game->unk_65[1] && g_race.unk_e8 == 0 && g_game->mode != 0 && mode != 7)
                mask[1] &= 0x8f;
        }
        mask[i] &= ~off[i];
        for (bit = 0; bit < 8; bit++)
        {
            if (mask[i] & (1 << bit))
            {
                g_519b32[count++] = bit + base + 1;
                g_519b2a[i]++;
            }
        }
        if (g_519b1e.course[i] >= g_519b2a[i])
            g_519b1e.course[i] = g_519b2a[i] - 1;
        base += 10;
    }
    g_519b1e.group = sub_434160(g_519b1e.group);
    g_game->unk_72 = sub_433e20(g_519b1e.group, g_519b1e.course[g_519b1e.group]);
    if ((g_game->gameType == 6 || g_game->gameType == 4) && g_game->unk_2974 == 6 && g_51b618)
    {
        sub_434190(count);
        g_51b618 = 0;
    }
}

// FUNCTION: 0x004340f0
s32 sub_4340f0(void)
{
    s32 result = 2;
    s32 i;

    switch (g_game->gameType)
    {
    case 7:
    case 11:
        for (i = 0; i < g_game->playerCount; i++)
        {
            if (g_game->unk_76[i] != 5 && g_game->unk_76[i] != 17)
            {
                if (g_game->unk_76[i] == 6 || g_game->unk_76[i] == 10)
                    result = 0;
                else
                    result = 1;
                break;
            }
        }
        break;
    }
    return result;
}

// FUNCTION: 0x00434160
s32 sub_434160(s32 group)
{
    while (g_519b2a[group] == 0)
        group = (group + 1) % 8;
    return group;
}

// FUNCTION: 0x00434190
void sub_434190(s32 count)
{
    u8 i;
    s32 used;
    u8 track, j;

    for (i = 0; i < 5; i++)
    {
        do
        {
            used = 0;
            g_game->unk_2978[i] = g_519b32[sub_409b00() % count];
            track = g_game->unk_2978[i];
            if (track == 15)
                used = 1;
            if (g_game->mode == 4 && g_game->unk_6e == 1 && track == 13)
                used = 1;
            for (j = 0; j < i; j++)
                if (g_game->unk_2978[j] == track)
                    used = 1;
        } while (used);
    }
}
