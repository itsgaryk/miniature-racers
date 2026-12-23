/* racehud.c - in-race overlay (the unit starts before 0x41fe20; only the
   functions from there on are here). */
#include <stdlib.h>
#include "racehud.h"

/* Add ticks to the race clock and the countdown, with beeps near the end. */
/* NOT MATCHING: the original reloads the digit base from g_473560 and keeps a pointer
   to it; this code caches it in a register. */
// STUB: 0x0041fe20
void sub_41fe20(int ticks)
{
    int i;
    int n;
    int left;

    if (g_50d2ac.unk_370)
    {
        g_50d2ac.unk_390[7] += ticks;
        i = 7;
        while (g_50d2ac.unk_390[i] > g_473560[i] + 0x2f)
        {
            n = g_50d2ac.unk_390[i] - '0';
            g_50d2ac.unk_390[i] = n % g_473560[i] + '0';
            if (!g_50d2ac.unk_390[i - 1])
            {
                g_50d2ac.unk_390[i - 1] = '0';
            }
            g_50d2ac.unk_390[i - 1] += n / g_473560[i];
            i--;
        }
    }
    if (g_50d2ac.unk_374)
    {
        g_50d2ac.unk_37c += ticks;
        if (g_50d2ac.unk_370 && g_50d2ac.unk_000 && g_50d2ac.unk_384 != 0x7fffffff)
        {
            left = g_50d2ac.unk_384 - g_50d2ac.unk_37c;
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
    short i;
    short borrow;
    short digit;

    borrow = 0;
    i = 7;
    while (g_50d2ac.unk_390[i])
    {
        if (!g_50d2ac.unk_3a0[i])
        {
            g_50d2ac.unk_3a0[i] = '0';
        }
        digit = g_50d2ac.unk_390[i] - g_50d2ac.unk_3a0[i] - borrow + '0';
        if (digit < '0')
        {
            borrow = 1;
            digit += g_473560[i];
        }
        else
        {
            borrow = 0;
        }
        g_50d2ac.unk_398[i] = digit;
        g_50d2ac.unk_3a0[i] = g_50d2ac.unk_390[i];
        i--;
    }
    for (i = 0; i < 3; i++)
    {
        if (g_50d2ac.unk_398[i] && g_50d2ac.unk_398[i] != '0')
        {
            break;
        }
        g_50d2ac.unk_398[i] = 0;
    }
}

// FUNCTION: 0x00420000
void sub_420000(void)
{
    sub_41fe20(2);
}

/* Award points to a side and animate its pips; returns its score. */
// FUNCTION: 0x00420010
int sub_420010(int side, int points)
{
    int a;
    int b;
    int i;
    int max;

    if (g_50d2ac.unk_04c)
    {
        side >>= 1;
    }
    if (g_50d2ac.unk_35c == 2)
    {
        if (g_game->mode == 4 && !g_netActive)
        {
            if (points < 0)
            {
                return 0;
            }
            g_50d2ac.unk_514[side] += points;
            g_50d2ac.unk_514[side ^ 1] -= points;
        }
        else
        {
            g_50d2ac.unk_514[side]++;
            g_50d2ac.unk_514[side ^ 1]--;
        }
        a = g_game->players[0].controller;
        if (g_50d2ac.unk_04c)
        {
            b = g_game->players[2].controller;
        }
        else
        {
            b = g_game->players[1].controller;
        }
        if (side == 0)
        {
            sub_4269c0(a, b, g_50d2ac.unk_410[g_50d2ac.unk_514[0] - 1], 0);
        }
        else
        {
            sub_4269c0(b, a, g_50d2ac.unk_410[8 - g_50d2ac.unk_514[1]], 0);
        }
    }
    else
    {
        if (g_50d2ac.unk_35c / 2 != points)
        {
            max = g_50d2ac.unk_524 - 1;
        }
        else
        {
            max = g_50d2ac.unk_524;
        }
        for (i = 0; i < abs(points); i++)
        {
            if (points > 0)
            {
                if (g_50d2ac.unk_514[side] < max)
                {
                    sub_420410(g_50d2ac.unk_514[side], side, 0);
                    sub_426a60(g_50d2ac.unk_514[side], side, 0);
                    g_50d2ac.unk_514[side]++;
                }
            }
            else
            {
                if (g_50d2ac.unk_514[side] > 0)
                {
                    g_50d2ac.unk_514[side]--;
                    sub_420410(g_50d2ac.unk_514[side], side, 1);
                    sub_426a60(g_50d2ac.unk_514[side], side, 1);
                }
            }
        }
    }
    return g_50d2ac.unk_514[side];
}

/* Set up the pip scores: everyone starts half way to winning. */
// FUNCTION: 0x00420190
void sub_420190(void)
{
    int i;

    if (g_50d2ac.unk_35c > 1)
    {
        g_50d2ac.unk_524 = ((g_50d2ac.unk_35c - 2) & 0x7f) * 2 + 8;
    }
    else
    {
        g_50d2ac.unk_524 = 8;
    }
    if (g_50d2ac.unk_524 > 24)
    {
        sub_462a20(1);
    }
    for (i = 0; i < g_50d2ac.unk_35c; i++)
        g_50d2ac.unk_514[i] = g_50d2ac.unk_524 / 2;
    if (g_50d2ac.unk_04c)
    {
        g_50d2ac.unk_528 = -(g_50d2ac.unk_070 / 4);
    }
    else
    {
        g_50d2ac.unk_528 = -(g_50d2ac.unk_070 / 2);
    }
}

// FUNCTION: 0x00420230
void sub_420230(void)
{
    int i;

    for (i = 0; g_50d2ac.unk_008 > i; i++)
        g_50d2ac.unk_534[i] = i;
}

/* Sort the cars into ranking order and update the ranking icons. */
/* NOT MATCHING: register assignment in the sort, and the ranking loop keeps the
   local car number and an icon pointer elsewhere. */
// STUB: 0x00420250
void sub_420250(void)
{
    int swapped;
    int i;
    int j;
    short a;
    short b;
    int me;
    int y;

    do
    {
        swapped = 0;
        for (i = 0; i < g_50d2ac.unk_008 - 1; i++)
        {
            a = g_50d2ac.unk_534[i];
            b = g_50d2ac.unk_534[i + 1];
            if (!g_cars[a].unk_158 && !g_cars[b].unk_158 &&
                (g_cars[a].unk_16e > g_cars[b].unk_16e ||
                 (g_cars[a].unk_16e == g_cars[b].unk_16e &&
                  g_cars[a].unk_172 > g_cars[b].unk_172)))
            {
                swapped = 1;
                g_50d2ac.unk_534[i] = b;
                g_50d2ac.unk_534[i + 1] = a;
            }
        }
    } while (swapped);
    if (!g_50d2ac.unk_000 && !g_50d2ac.unk_020)
    {
        if (g_game->mode == 4)
        {
            me = g_592df8;
        }
        else
        {
            me = 0;
        }
        y = 32;
        for (i = 0; i < g_50d2ac.unk_008; i++)
        {
            j = g_50d2ac.unk_008 - i - 1;
            if (g_50d2ac.unk_534[j] == me)
            {
                g_50d2ac.unk_510->u.gfx = &g_5934e4[g_5940f8->unk_20 + 25];
                sub_420e40(g_50d2ac.unk_510, 18, y);
            }
            g_50d2ac.unk_410[i]->u.gfx = &g_5934e4[g_game->players[g_50d2ac.unk_534[j]].controller + g_5940f8->unk_54];
            sub_420e40(g_50d2ac.unk_410[i], 20, y + 2);
            y += 14;
        }
    }
}

// FUNCTION: 0x00420410
void sub_420410(int pip, int side, int state)
{
    g_50d2ac.unk_544[side][pip] = state;
}

/* Lay out the pip-score HUD: pips, energy bars and player icons. */
/* NOT MATCHING: register assignment, and the original does not hoist the two stores
   of 8. */
// STUB: 0x00420430
void sub_420430(void)
{
    int i;
    int j;
    int frame;
    Pos pos;

    if (g_50d2ac.unk_35c < 4)
    {
        for (i = 0; i < g_50d2ac.unk_35c; i++)
            g_50d2ac.unk_844[i] = 0;
    }
    else
    {
        for (i = 0; i < g_50d2ac.unk_35c; i++)
        {
            g_50d2ac.unk_844[i] = 0;
            if (i & 1)
            {
                g_50d2ac.unk_844[i] = 1;
            }
        }
    }
    if (g_4734cc)
    {
        g_50d2ac.unk_52c = 8;
    }
    else
    {
        g_50d2ac.unk_52c = 8;
        if (g_50d2ac.unk_524 > 14)
        {
            g_50d2ac.unk_52c = 4;
        }
    }
    for (i = 0; i < g_50d2ac.unk_35c; i++)
        for (j = 0; j < g_50d2ac.unk_524; j++)
       
        {
            if (j < g_50d2ac.unk_524 / 2)
            {
                sub_420410(j, i, 0);
            }
            else
            {
                sub_420410(j, i, 1);
            }
        }
    for (i = 0; i < g_50d2ac.unk_35c; i++)
        sub_420a40(i, 0, 0, 0);
    pos.y = g_4734dc - 32;
    for (i = 0; i < g_50d2ac.unk_35c; i++)
    {
        if (g_50d2ac.unk_844[i])
        {
            pos.x = g_4734d8 - 25;
        }
        else
        {
            pos.x = 10;
        }
        frame = g_5940f8->unk_24;
        if (g_50d2ac.unk_04c)
        {
            frame += 11;
        }
        if (g_game->mode == 4 && !g_netActive)
        {
            g_543b54[i].unk_00 = sub_420cd0(frame, &pos, ICON_VISIBLE);
        }
        else
        {
            g_cars[i].unk_27c = sub_420cd0(frame, &pos, ICON_VISIBLE);
        }
        if (g_50d2ac.unk_35c < 4 || (i & 1))
        {
            pos.y -= 13;
        }
    }
}

/* The two-sided version of the HUD. */
/* NOT MATCHING: register assignment of the loop pointers and load order. */
// STUB: 0x00420600
void sub_420600(void)
{
    int i;
    int frame;
    Pos pos;

    pos.x = 14;
    pos.y = 20;
    sub_420cd0(g_5940f8->unk_20 + 23, &pos, ICON_VISIBLE);
    pos.x = 14;
    pos.y = 121;
    sub_420cd0(g_5940f8->unk_20 + 24, &pos, ICON_VISIBLE);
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
        frame = g_5940f8->unk_24;
        if (g_50d2ac.unk_04c)
        {
            frame += 11;
        }
        if (g_game->mode == 4 && !g_netActive)
        {
            g_543b54[i].unk_00 = sub_420cd0(frame, &pos, ICON_VISIBLE);
        }
        else
        {
            g_cars[i].unk_27c = sub_420cd0(frame, &pos, ICON_VISIBLE);
        }
    }
}

/* The single-player panel. */
/* NOT MATCHING: the original has an 8-byte frame and zeroes a counter before the
   first call. */
// STUB: 0x00420710
void sub_420710(void)
{
    int i;
    int k;
    int frame;
    Pos pos;

    pos.x = 14;
    pos.y = 20;
    sub_420cd0(g_5940f8->unk_20 + 23, &pos, ICON_VISIBLE);
    if (g_game->mode == 4)
    {
        i = g_592df8;
        for (k = 0; k < 8; k++)
            sub_420a40(k, 0, 0, 0);
    }
    else
    {
        i = 0;
        sub_420a40(i, 0, 0, 0);
    }
    pos.x = 18;
    pos.y = 20;
    frame = g_5940f8->unk_24;
    if (g_game->mode == 4 && !g_netActive)
    {
        g_543b54[i].unk_00 = sub_420cd0(frame, &pos, ICON_VISIBLE);
    }
    else
    {
        g_cars[i].unk_27c = sub_420cd0(frame, &pos, ICON_VISIBLE);
    }
}

/* Refresh a car's HUD icon and energy bar after its state changes. */
// FUNCTION: 0x004207f0
void sub_4207f0(car_t *car)
{
    unsigned short frames[15] = { 0, 5, 8, 3, 9, 1, 6, 7, 3, 2, 4, 10, 12, 12, 12 };

    if (car->index < g_50d2ac.unk_070 && !g_50d2ac.unk_04c)
    {
        if (car->unk_27c)
        {
            car->unk_27c->u.gfx = &g_5934e4[frames[(u16)car->weapon] + g_5940f8->unk_24];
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
void sub_420a40(int player, int length, int value, int style)
{
    if (length > 15)
    {
        length = 15;
    }
    g_50d2ac.unk_874[player] = length;
    if (value > length)
    {
        value = length;
    }
    g_50d2ac.unk_864[player] = value;
    g_50d2ac.unk_884[player] = style;
}

/* Change the value shown on a car's energy bar. */
// FUNCTION: 0x00420a80
void sub_420a80(car_t *car, int value)
{
    short player;
    short shown;

    player = car->index;
    if (value > 14)
    {
        value = 14;
    }
    if (value < 0)
    {
        value = 0;
    }
    shown = g_50d2ac.unk_864[player];
    if (value > g_50d2ac.unk_874[player])
    {
        value = g_50d2ac.unk_874[player];
    }
    if (value < 0)
    {
        value = 0;
    }
    if (shown != value)
    {
        g_50d2ac.unk_864[player] = value;
    }
}

/* Put a string on screen as one icon per glyph. */
/* NOT MATCHING: 6 bytes; the original frame is 8 bytes with pos in the upper half. */
// STUB: 0x00420ad0
void sub_420ad0(char *text, int x, int y, int unk)
{
    int c;
    int space;
    Pos pos;

    while ((c = *text++) != 0)
    {
        if (g_50d2ac.unk_894 >= 60)
        {
            break;
        }
        space = 0;
        if (c == '.')
        {
            c = g_5940f8->unk_40 + 36;
        }
        else if (c == '!')
        {
            c = g_5940f8->unk_40 + 37;
        }
        else if (c == '?')
        {
            c = g_5940f8->unk_40 + 38;
        }
        else if (c == ' ')
        {
            space = 1;
            c = g_5940f8->unk_40;
        }
        else
        {
            if (c < ':')
            {
                c += g_5940f8->unk_40 - 22;
            }
            else if (c > '@')
            {
                c += g_5940f8->unk_40 - 'A';
            }
        }
        if (!space)
        {
            pos.x = x;
            pos.y = y;
            g_543970[g_50d2ac.unk_894++] = sub_420cd0(c, &pos, ICON_VISIBLE);
        }
        x += g_46e4d0[c - g_5940f8->unk_40];
    }
}

/* Measure a string and draw it centred. The glyph numbers here differ from
   those in sub_420ad0, as shipped. */
// FUNCTION: 0x00420bd0
void sub_420bd0(char *text, int y, int unk)
{
    int c;
    int width;
    char *p;

    width = 0;
    p = text;
    while ((c = *p++) != 0)
    {
        if (c == '.')
        {
            c = g_5940f8->unk_40 + 26;
        }
        else if (c == '!')
        {
            c = g_5940f8->unk_40 + 27;
        }
        else if (c == '?')
        {
            c = g_5940f8->unk_40 + 28;
        }
        else
        {
            if (c < ':')
            {
                c += g_5940f8->unk_40 - 20;
            }
            else if (c > '@')
            {
                c += g_5940f8->unk_40 - 'A';
            }
        }
        width += g_46e4d0[c - g_5940f8->unk_40];
    }
    sub_420ad0(text, (g_4734d8 - width) / 2, y, unk);
}

/* Remove all the glyph icons. */
// FUNCTION: 0x00420c50
void sub_420c50(void)
{
    int i;

    for (i = 0; i < g_50d2ac.unk_894; i++)
        sub_420eb0(g_543970[i]);
    g_50d2ac.unk_894 = 0;
}

/* Put every icon on the free list. */
// FUNCTION: 0x00420c90
void sub_420c90(void)
{
    int i;

    for (i = 0; i < ICON_COUNT - 1; i++)
        g_4d0a00[i].next = &g_4d0a00[i + 1];
    g_50d2ac.unk_360 = g_4d0a00;
    g_50d2ac.unk_368 = ICON_COUNT;
    g_4d0a00[ICON_COUNT - 1].next = 0;
    g_50d2ac.unk_364 = 0;
}

/* Allocate an icon showing graphic number frame. */
// FUNCTION: 0x00420cd0
Icon *sub_420cd0(int frame, Pos *pos, short flags)
{
    Icon *icon;

    icon = g_50d2ac.unk_360;
    if (icon)
    {
        g_50d2ac.unk_360 = icon->next;
        icon->next = g_50d2ac.unk_364;
        g_50d2ac.unk_364 = icon;
        g_50d2ac.unk_368--;
        icon->x = pos->x;
        icon->y = pos->y;
        icon->flags = flags;
        icon->u.gfx = &g_5934e4[(unsigned short)frame];
    }
    return icon;
}

/* Allocate a box icon. */
// FUNCTION: 0x00420d40
Icon *sub_420d40(unsigned short attr, Pos *pos, short flags,
                 unsigned char w, unsigned char h)
{
    Icon *icon;

    icon = g_50d2ac.unk_360;
    if (icon)
    {
        g_50d2ac.unk_360 = icon->next;
        icon->next = g_50d2ac.unk_364;
        g_50d2ac.unk_364 = icon;
        g_50d2ac.unk_368--;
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
    Gfx box = { { 0 }, 0, 0, { 0, 0 } };
    Icon *icon;

    for (icon = g_50d2ac.unk_364; icon; icon = icon->next)
    {
        if (icon->flags & ICON_VISIBLE)
        {
            if (icon->flags & ICON_BOX)
            {
                box.size = icon->u.box.size;
                box.attr.colour = icon->u.box.attr;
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
void sub_420e30(Icon *icon, Pos *pos)
{
    icon->x = pos->x;
    icon->y = pos->y;
}

// FUNCTION: 0x00420e40
void sub_420e40(Icon *icon, int x, int y)
{
    icon->x = x;
    icon->y = y;
}

/* Move the icons to match a change between the 320x240 and 640x480 modes. */
// FUNCTION: 0x00420e50
void sub_420e50(void)
{
    Icon *icon;

    for (icon = g_50d2ac.unk_364; icon; icon = icon->next)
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
void sub_420eb0(Icon *icon)
{
    Icon *p;

    p = g_50d2ac.unk_364;
    if (icon == p)
    {
        g_50d2ac.unk_364 = p->next;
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
    icon->next = g_50d2ac.unk_360;
    g_50d2ac.unk_360 = icon;
    g_50d2ac.unk_368++;
}
