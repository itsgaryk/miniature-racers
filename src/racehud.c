/* racehud.c - in-race overlay (the unit starts before 0x41fe20; only the
   functions from there on are here). */
#include <stdlib.h>

#include <stdlib.h>
#include "loader.h"
#include "racehud.h"
#include "netgame.h"

// GLOBAL: 0x0046e4d0
char g_46e4d0[40] =
{
    11, 12, 12, 11, 11,  9, 12, 11,  8,  9, 11,  9, 14, 14, 12, 10,
    12, 11,  9, 12, 12, 12, 14, 13, 12, 10, 11,  7,  9,  9, 11,  9,
    11, 10, 11, 11,  8,  8, 10,  0
};
// GLOBAL: 0x00473560
int g_473560[8] = { 10, 10, 10, 10, 6, 10, 10, 10 };

// GLOBAL: 0x004d0a00
icon_t g_4d0a00[ICON_COUNT];

/* Add ticks to the race clock and the countdown, with beeps near the end. */
// FUNCTION: 0x0041fe20
void sub_41fe20(s32 ticks)
{
    s32 i;
    s32 n;
    s32 left;

    if (g_race.unk_458)
    {
        i = 7;
        g_race.unk_478[i] += ticks;
        while (g_race.unk_478[i] > g_473560[i] + 0x2f)
        {
            n = g_race.unk_478[i] - '0';
            g_race.unk_478[i] = n % g_473560[i] + '0';
            i--;
            if (!g_race.unk_478[i])
            {
                g_race.unk_478[i] = '0';
            }
            g_race.unk_478[i] += n / g_473560[i + 1];
        }
    }
    if (g_race.unk_45c)
    {
        g_race.unk_464 += ticks;
        if (g_race.unk_458 && g_race.unk_e8 && g_race.unk_46c != 0x7fffffff)
        {
            left = g_race.unk_46c - g_race.unk_464;
            if (left >= 0 && left <= 1000)
            {
                left &= ~1;
                if (left % 100u == 0)
                {
                    n = 9 - left / 100u;
                    n = n > 5 ? n - 5 : 0;
                    if (left == 0)
                    {
                        sub_41d070(1, 0, 15, 0x80, 0);
                    }
                    else
                    {
                        sub_41d070(0, 0, n + 12, 0x80, 0);
                    }
                }
            }
        }
    }
}

/* Split time: clock minus the previous split, digit by digit. */
// FUNCTION: 0x0041ff50
void sub_41ff50(void)
{
    s16 i;
    s16 borrow;
    s16 digit;

    borrow = 0;
    i = 7;
    while (g_race.unk_478[i])
    {
        if (!g_race.unk_488[i])
        {
            g_race.unk_488[i] = '0';
        }
        digit = g_race.unk_478[i] - g_race.unk_488[i] - borrow + '0';
        if (digit < '0')
        {
            borrow = 1;
            digit += g_473560[i];
        }
        else
        {
            borrow = 0;
        }
        g_race.unk_480[i] = digit;
        g_race.unk_488[i] = g_race.unk_478[i];
        i--;
    }
    for (i = 0; i < 3; i++)
    {
        if (g_race.unk_480[i] && g_race.unk_480[i] != '0')
        {
            break;
        }
        g_race.unk_480[i] = 0;
    }
}

// FUNCTION: 0x00420000
void sub_420000(void)
{
    sub_41fe20(2);
}

/* Award points to a side and animate its pips; returns its score. */
// FUNCTION: 0x00420010
s32 sub_420010(s32 side, s32 points)
{
    s32 a;
    s32 b;
    s32 i;
    s32 max;

    if (g_race.unk_134)
    {
        side >>= 1;
    }
    if (g_race.unk_444 == 2)
    {
        if (g_game->mode == 4 && !g_netActive)
        {
            if (points < 0)
            {
                return 0;
            }
            g_race.unk_5fc[side] += points;
            g_race.unk_5fc[side ^ 1] -= points;
        }
        else
        {
            g_race.unk_5fc[side]++;
            g_race.unk_5fc[side ^ 1]--;
        }
        a = g_game->players[0].controller;
        if (g_race.unk_134)
        {
            b = g_game->players[2].controller;
        }
        else
        {
            b = g_game->players[1].controller;
        }
        if (side == 0)
        {
            sub_4269c0(a, b, g_race.unk_4f8[g_race.unk_5fc[0] - 1], 0);
        }
        else
        {
            sub_4269c0(b, a, g_race.unk_4f8[8 - g_race.unk_5fc[1]], 0);
        }
    }
    else
    {
        if (g_race.unk_444 / 2 != points)
        {
            max = g_race.unk_60c - 1;
        }
        else
        {
            max = g_race.unk_60c;
        }
        for (i = 0; i < abs(points); i++)
        {
            if (points > 0)
            {
                if (g_race.unk_5fc[side] < max)
                {
                    sub_420410(g_race.unk_5fc[side], side, 0);
                    sub_426a60(g_race.unk_5fc[side], side, 0);
                    g_race.unk_5fc[side]++;
                }
            }
            else
            {
                if (g_race.unk_5fc[side] > 0)
                {
                    g_race.unk_5fc[side]--;
                    sub_420410(g_race.unk_5fc[side], side, 1);
                    sub_426a60(g_race.unk_5fc[side], side, 1);
                }
            }
        }
    }
    return g_race.unk_5fc[side];
}

/* Set up the pip scores: everyone starts half way to winning. */
// FUNCTION: 0x00420190
void sub_420190(void)
{
    s32 i;

    if (g_race.unk_444 > 1)
    {
        g_race.unk_60c = ((g_race.unk_444 - 2) & 0x7f) * 2 + 8;
    }
    else
    {
        g_race.unk_60c = 8;
    }
    if (g_race.unk_60c > 24)
    {
        exit(1);
    }
    for (i = 0; i < g_race.unk_444; i++)
        g_race.unk_5fc[i] = g_race.unk_60c / 2;
    if (g_race.unk_134)
    {
        g_race.unk_610 = -(g_race.unk_158 / 4);
    }
    else
    {
        g_race.unk_610 = -(g_race.unk_158 / 2);
    }
}

// FUNCTION: 0x00420230
void sub_420230(void)
{
    s32 i;

    for (i = 0; g_race.carCount > i; i++)
        g_race.unk_61c[i] = i;
}

/* Sort the cars into ranking order and update the ranking icons. */
/* NOT MATCHING: registers of the ranking loop (car number, icon position and icon pointer),
   and which side of the first unk_16e compare is loaded. */
// STUB: 0x00420250
void sub_420250(void)
{
    s32 swapped;
    s32 i;
    s32 j;
    s16 a;
    s16 b;
    s32 me;

    do
    {
        swapped = 0;
        for (i = 0; i < g_race.carCount - 1; i++)
        {
            a = g_race.unk_61c[i];
            b = g_race.unk_61c[i + 1];
            if (!g_cars[a].finished && !g_cars[b].finished &&
                (g_cars[a].lap > g_cars[b].lap ||
                 (g_cars[a].lap == g_cars[b].lap &&
                  g_cars[a].progress > g_cars[b].progress)))
            {
                swapped = 1;
                g_race.unk_61c[i] = b;
                g_race.unk_61c[i + 1] = a;
            }
        }
    } while (swapped);
    if (!g_race.unk_e8 && !g_race.unk_108)
    {
        if (g_game->mode == 4)
        {
            me = g_592df8;
        }
        else
        {
            me = 0;
        }
        for (i = 0; i < g_race.carCount; i++)
        {
            j = g_race.carCount - i - 1;
            if (g_race.unk_61c[j] == me)
            {
                g_race.unk_5f8->u.gfx = &g_levelData.images[g_levelData.marks->unk_20 + 25];
                sub_420e40(g_race.unk_5f8, 18, i * 14 + 32);
            }
            g_race.unk_4f8[i]->u.gfx = &g_levelData.images[g_game->players[g_race.unk_61c[j]].controller
                + g_levelData.marks->unk_54];
            sub_420e40(g_race.unk_4f8[i], 20, i * 14 + 34);
        }
    }
}

// FUNCTION: 0x00420410
void sub_420410(s32 pip, s32 side, s32 state)
{
    g_race.unk_62c[side][pip] = state;
}

/* Lay out the pip-score HUD: pips, energy bars and player icons. */
/* NOT MATCHING: the original keeps 0 and 1 in registers in the second loop, does not merge the
   two stores of 8, and gives the last loop other registers. */
// STUB: 0x00420430
void sub_420430(void)
{
    s32 i;
    s32 j;
    s32 frame;
    SVECTOR pos;

    i = 0;
    if (g_race.unk_444 < 4)
    {
        for (; i < g_race.unk_444; i++)
            g_race.unk_92c[i] = 0;
    }
    else
    {
        for (i = 0; i < g_race.unk_444; i++)
        {
            g_race.unk_92c[i] = 0;
            if (i & 1)
            {
                g_race.unk_92c[i] = 1;
            }
        }
    }
    if (g_4734cc)
    {
        g_race.unk_614 = 8;
    }
    else
    {
        g_race.unk_614 = 8;
        if (g_race.unk_60c > 14)
        {
            g_race.unk_614 = 4;
        }
    }
    for (j = 0; j < g_race.unk_444; j++)
        for (i = 0; i < g_race.unk_60c; i++)
        {
            if (i < g_race.unk_60c / 2)
            {
                sub_420410(i, j, 0);
            }
            else
            {
                sub_420410(i, j, 1);
            }
        }
    for (i = 0; i < g_race.unk_444; i++)
        sub_420a40(i, 0, 0, 0);
    pos.vy = g_4734dc - 32;
    for (i = 0; i < g_race.unk_444; i++)
    {
        if (g_race.unk_92c[i])
        {
            pos.vx = g_4734d8 - 25;
        }
        else
        {
            pos.vx = 10;
        }
        if (g_race.unk_134)
        {
            frame = g_levelData.marks->unk_24 + 11;
        }
        else
        {
            frame = g_levelData.marks->unk_24;
        }
        if (g_game->mode == 4 && !g_netActive)
        {
            g_543ae0[i].icon = sub_420cd0(frame, (screenPoint_t *)&pos, ICON_VISIBLE);
        }
        else
        {
            g_cars[i].unk_27c = sub_420cd0(frame, (screenPoint_t *)&pos, ICON_VISIBLE);
        }
        if (g_race.unk_444 < 4 || (i & 1))
        {
            pos.vy -= 13;
        }
    }
}

/* The two-sided version of the HUD. */
// FUNCTION: 0x00420600
void sub_420600(void)
{
    s32 i;
    s32 frame;
    screenPoint_t pos;

    pos.x = 14;
    pos.y = 20;
    frame = g_levelData.marks->unk_20 + 23;
    sub_420cd0(frame, &pos, ICON_VISIBLE);
    pos.x = 14;
    pos.y = 121;
    frame = g_levelData.marks->unk_20 + 24;
    sub_420cd0(frame, &pos, ICON_VISIBLE);
    for (i = 0; i < 2; i++)
    {
        sub_420a40(i, 0, 0, 0);
        if (i == 0)
        {
            pos.x = 18;
            pos.y = 20;
        }
        else
        {
            pos.x = 20;
            pos.y = 125;
        }
        if (g_race.unk_134)
        {
            frame = g_levelData.marks->unk_24 + 11;
        }
        else
        {
            frame = g_levelData.marks->unk_24;
        }
        if (g_game->mode == 4 && !g_netActive)
        {
            g_543ae0[i].icon = sub_420cd0(frame, &pos, ICON_VISIBLE);
        }
        else
        {
            g_cars[i].unk_27c = sub_420cd0(frame, &pos, ICON_VISIBLE);
        }
    }
}

/* The single-player panel. */
/* NOT MATCHING: the original keeps k in ebx where this uses edi, and first loads
   g_levelData.marks into edx, not eax (71 bytes, because the code moves by one). */
// STUB: 0x00420710
void sub_420710(void)
{
    s32 k;
    s32 i;
    s32 frame;
    SVECTOR pos;

    k = 0;
    pos.vx = 14;
    pos.vy = 20;
    frame = g_levelData.marks->unk_20 + 23;
    sub_420cd0(frame, (screenPoint_t *)&pos, ICON_VISIBLE);
    if (g_game->mode == 4)
    {
        i = g_592df8;
        for (; k < 8; k++)
            sub_420a40(k, 0, 0, 0);
    }
    else
    {
        i = 0;
        sub_420a40(i, 0, 0, 0);
    }
    pos.vy = 20;
    pos.vx = 18;
    frame = g_levelData.marks->unk_24;
    if (g_game->mode == 4 && !g_netActive)
    {
        g_543ae0[i].icon = sub_420cd0(frame, (screenPoint_t *)&pos, ICON_VISIBLE);
    }
    else
    {
        g_cars[i].unk_27c = sub_420cd0(frame, (screenPoint_t *)&pos, ICON_VISIBLE);
    }
}

/* Refresh a car's HUD icon and energy bar after its state changes. */
// FUNCTION: 0x004207f0
void sub_4207f0(car_t *car)
{
    u16 frames[15] = { 0, 5, 8, 3, 9, 1, 6, 7, 3, 2, 4, 10, 12, 12, 12 };

    if (car->index < g_race.unk_158 && !g_race.unk_134)
    {
        if (car->unk_27c)
        {
            car->unk_27c->u.gfx = &g_levelData.images[frames[(u16)car->weapon] + g_levelData.marks->unk_24];
        }
        switch ((u16)car->weapon)
        {
        case 0:
            sub_420a40(car->index, 0, 0, 0);
            break;
        case 1:
            sub_420a40(car->index, 5, 5, 1);
            break;
        case 2:
            sub_420a40(car->index, 11, 3, 1);
            break;
        case 5:
            sub_420a40(car->index, 16, 16, 0);
            break;
        case 6:
            sub_420a40(car->index, 16, 16, 0);
            break;
        case 7:
            sub_420a40(car->index, 5, 5, 1);
            break;
        case 8:
            sub_420a40(car->index, 6, 6, 1);
            break;
        case 9:
            sub_420a40(car->index, 16, 16, 0);
            break;
        case 10:
            sub_420a40(car->index, 3, 3, 1);
            break;
        case 11:
            sub_420a40(car->index, 3, 3, 1);
            break;
        case 12:
            sub_420a40(car->index, 16, 16, 0);
            break;
        }
    }
}

/* Set up a player's energy bar. */
// FUNCTION: 0x00420a40
void sub_420a40(s32 player, s32 length, s32 value, s32 style)
{
    if (length > 15)
    {
        length = 15;
    }
    g_race.unk_95c[player] = length;
    if (value > length)
    {
        value = length;
    }
    g_race.unk_94c[player] = value;
    g_race.unk_96c[player] = style;
}

/* Change the value shown on a car's energy bar. */
// FUNCTION: 0x00420a80
void sub_420a80(car_t *car, s32 value)
{
    s16 player;
    s16 shown;

    player = car->index;
    if (value > 14)
    {
        value = 14;
    }
    if (value < 0)
    {
        value = 0;
    }
    shown = g_race.unk_94c[player];
    if (value > g_race.unk_95c[player])
    {
        value = g_race.unk_95c[player];
    }
    if (value < 0)
    {
        value = 0;
    }
    if (shown != value)
    {
        g_race.unk_94c[player] = value;
    }
}

/* Put a string on screen as one icon per glyph. */
/* NOT MATCHING: 6 bytes, all from the frame, which is 8 bytes with pos in the upper half.
   The 8-byte SVECTOR of the functions above puts pos in the lower half, and an inline helper
   gets a 4-byte frame. */
// STUB: 0x00420ad0
void sub_420ad0(char *text, s32 x, s32 y, s32 unk)
{
    s32 c;
    s32 space;
    screenPoint_t pos;

    while ((c = *text++) != 0)
    {
        if (g_race.unk_97c >= 60)
        {
            break;
        }
        space = 0;
        if (c == '.')
        {
            c = g_levelData.marks->unk_40 + 36;
        }
        else if (c == '!')
        {
            c = g_levelData.marks->unk_40 + 37;
        }
        else if (c == '?')
        {
            c = g_levelData.marks->unk_40 + 38;
        }
        else if (c == ' ')
        {
            space = 1;
            c = g_levelData.marks->unk_40;
        }
        else
        {
            if (c < ':')
            {
                c += g_levelData.marks->unk_40 - 22;
            }
            else if (c > '@')
            {
                c += g_levelData.marks->unk_40 - 'A';
            }
        }
        if (!space)
        {
            pos.x = x;
            pos.y = y;
            g_543970[g_race.unk_97c++] = sub_420cd0(c, &pos, ICON_VISIBLE);
        }
        x += g_46e4d0[c - g_levelData.marks->unk_40];
    }
}

/* Measure a string and draw it centred. The glyph numbers here differ from
   those in sub_420ad0, as shipped. */
// FUNCTION: 0x00420bd0
void sub_420bd0(char *text, s32 y, s32 unk)
{
    s32 c;
    s32 width;
    char *p;

    width = 0;
    p = text;
    while ((c = *p++) != 0)
    {
        if (c == '.')
        {
            c = g_levelData.marks->unk_40 + 26;
        }
        else if (c == '!')
        {
            c = g_levelData.marks->unk_40 + 27;
        }
        else if (c == '?')
        {
            c = g_levelData.marks->unk_40 + 28;
        }
        else
        {
            if (c < ':')
            {
                c += g_levelData.marks->unk_40 - 20;
            }
            else if (c > '@')
            {
                c += g_levelData.marks->unk_40 - 'A';
            }
        }
        width += g_46e4d0[c - g_levelData.marks->unk_40];
    }
    sub_420ad0(text, (g_4734d8 - width) / 2, y, unk);
}

/* Remove all the glyph icons. */
// FUNCTION: 0x00420c50
void sub_420c50(void)
{
    s32 i;

    for (i = 0; i < g_race.unk_97c; i++)
        sub_420eb0(g_543970[i]);
    g_race.unk_97c = 0;
}

/* Put every icon on the free list. */
// FUNCTION: 0x00420c90
void sub_420c90(void)
{
    s32 i;

    for (i = 0; i < ICON_COUNT - 1; i++)
        g_4d0a00[i].next = &g_4d0a00[i + 1];
    g_race.unk_448 = g_4d0a00;
    g_race.unk_450 = ICON_COUNT;
    g_4d0a00[ICON_COUNT - 1].next = 0;
    g_race.unk_44c = 0;
}

/* Allocate an icon showing graphic number frame. */
// FUNCTION: 0x00420cd0
icon_t *sub_420cd0(s16 frame, screenPoint_t *pos, s16 flags)
{
    icon_t *icon;

    icon = g_race.unk_448;
    if (icon)
    {
        g_race.unk_448 = icon->next;
        icon->next = g_race.unk_44c;
        g_race.unk_44c = icon;
        g_race.unk_450--;
        icon->x = pos->x;
        icon->y = pos->y;
        icon->flags = flags;
        icon->u.gfx = &g_levelData.images[(u16)frame];
    }
    return icon;
}

/* Allocate a box icon. */
// FUNCTION: 0x00420d40
icon_t *sub_420d40(u16 attr, screenPoint_t *pos, s16 flags,
                 u8 w, u8 h)
{
    icon_t *icon;

    icon = g_race.unk_448;
    if (icon)
    {
        g_race.unk_448 = icon->next;
        icon->next = g_race.unk_44c;
        g_race.unk_44c = icon;
        g_race.unk_450--;
        icon->x = pos->x;
        icon->y = pos->y;
        icon->flags = flags | ICON_BOX;
        icon->u.box.attr = attr;
        icon->u.box.size.w = w;
        icon->u.box.size.h = h;
    }
    return icon;
}

/* Draw all visible icons. */
// FUNCTION: 0x00420db0
void sub_420db0(void)
{
    image_t box = { { 0 }, 0, 0, { 0, 0 } };
    icon_t *icon;

    for (icon = g_race.unk_44c; icon; icon = icon->next)
    {
        if (icon->flags & ICON_VISIBLE)
        {
            if (icon->flags & ICON_BOX)
            {
                box.size = icon->u.box.size;
                box.flags.colour = icon->u.box.attr;
                sub_40c4e0(&box, icon->x, icon->y, 1);
            }
            else
            {
                sub_40c4e0(icon->u.gfx, icon->x, icon->y, 1);
            }
        }
    }
}

// FUNCTION: 0x00420e30
void sub_420e30(icon_t *icon, screenPoint_t *pos)
{
    icon->x = pos->x;
    icon->y = pos->y;
}

// FUNCTION: 0x00420e40
void sub_420e40(icon_t *icon, s32 x, s32 y)
{
    icon->x = x;
    icon->y = y;
}

/* Move the icons to match a change between the 320x240 and 640x480 modes. */
// FUNCTION: 0x00420e50
void sub_420e50(void)
{
    icon_t *icon;

    for (icon = g_race.unk_44c; icon; icon = icon->next)
    {
        if (g_4734cc)
        {
            if (icon->x >= 160)
            {
                icon->x += 320;
            }
            if (icon->y >= 140)
            {
                icon->y += 240;
            }
        }
        else
        {
            if (icon->x >= 320)
            {
                icon->x -= 320;
            }
            if (icon->y >= 280)
            {
                icon->y -= 240;
            }
        }
    }
}

/* Move an icon from the used list back to the free list. */
// FUNCTION: 0x00420eb0
void sub_420eb0(icon_t *icon)
{
    icon_t *p;

    p = g_race.unk_44c;
    if (icon == p)
    {
        g_race.unk_44c = p->next;
    }
    else
    {
        while (p->next != icon && p)
            p = p->next;
        if (p)
        {
            p->next = icon->next;
        }
    }
    icon->next = g_race.unk_448;
    g_race.unk_448 = icon;
    g_race.unk_450++;
}
