/* raceflow.c -- times, scores and ammunition shown during a race */

#include "raceflow.h"

// FUNCTION: 0x0041fa70
void sub_41fa70(s32 player)
{
    s32 x;
    s32 i;
    s32 slot;

    switch (player)
    {
    case 2:
        g_46e5a8.size.w = 4;
        g_46e5a8.flags.all = 1;
        g_46e5a8.size.h = 63;
        sub_40c4e0(&g_46e5a8, 34, 62, 1);
        g_46e5a8.size.w = 2;
        if (!g_50db30[1])
        {
            x = 121;
            g_46e5a8.size.h = 4;
        }
        else
        {
            g_46e5a8.size.h = 3;
            x = 122;
        }
        g_46e5a8.flags.all = g_46e598[g_game->players[1].controller];
        for (i = 0; i < g_50db10[1]; i++)
        {
            sub_40c4e0(&g_46e5a8, 35, x, 1);
            x -= 4;
        }
        /* fall through */
    case 1:
        g_46e5a8.flags.all = 1;
        g_46e5a8.size.w = 4;
        g_46e5a8.size.h = 63;
        sub_40c4e0(&g_46e5a8, 14, 32, 1);
        x = 32;
        g_46e5a8.size.w = 2;
        if (g_game->mode == 4 && g_game->unk_6e == 1)
        {
            slot = g_592df8;
        }
        else
        {
            slot = 0;
        }
        g_46e5a8.size.h = 4;
        if (g_50db30[slot])
        {
            g_46e5a8.size.h = 3;
        }
        g_46e5a8.flags.all = g_46e598[g_game->players[slot].controller];
        for (i = 0; i < g_50db10[slot]; i++)
        {
            sub_40c4e0(&g_46e5a8, 15, x, 1);
            x += 4;
        }
    }
}

// FUNCTION: 0x0041fbf0
void sub_41fbf0(void)
{
    if (!g_50d624)
    {
        return;
    }
    if (g_50d2a8 != 1)
    {
        if (g_game->mode != 4)
        {
            sub_41fc60();
        }
        sub_420250();
    }
    if (g_50d2a8 == 1)
    {
        if (g_50d608 == 2)
        {
            sub_41fa70(2);
        }
        else
        {
            sub_41f770();
        }
    }
    else if (!g_50d2ac && !g_50d2cc)
    {
        sub_41fa70(1);
    }
}

// FUNCTION: 0x0041fc60
void sub_41fc60(void)
{
    s32 i;
    u8 digit;

    for (i = TIME_DIGITS - 1; i >= 1; i--)
    {
        digit = g_50d63c[i];
        if (digit)
        {
            g_50d678[7 - i]->u.gfx = &g_5934e4[digit + g_5940f8->unk_c + g_46e5b0[i] - '0'];
            g_50d678[7 - i]->flags = ICON_VISIBLE;
        }
        else
        {
            g_50d678[7 - i]->flags = 0;
        }
    }
}

// FUNCTION: 0x0041fcd0
void sub_41fcd0(s32 used)
{
    s32 left;

    if (g_50d2a8 == 1 && g_50d608 > 2)
    {
        return;
    }
    left = g_50d2c4 - used;
    if (left < 0)
    {
        left = 0;
    }
    if (left > 9)
    {
        left = 9;
    }
    g_50d618->u.gfx = &g_5934e4[g_5940f8->unk_c + left + 46];
}

// FUNCTION: 0x0041fd20
void sub_41fd20(void)
{
    iconPos_t pos;
    s32 first;
    s32 i;

    first = -1;
    sub_41ff50();
    for (i = TIME_DIGITS - 1; i >= 1; i--)
    {
        if (g_50d644[i])
        {
            g_50d698[7 - i]->u.gfx =
                &g_5934e4[g_50d644[i] + g_5940f8->unk_c + g_46e5d0[i] - '0'];
            g_50d698[7 - i]->flags = ICON_VISIBLE;
        }
        else
        {
            if (first == -1)
            {
                first = i;
            }
            g_50d698[7 - i]->flags = 0;
        }
    }
    g_50d698[7]->flags = ICON_VISIBLE;
    if (g_4734cc)
    {
        pos.x = first * 16 + 456;
    }
    else
    {
        pos.x = first * 16 + 136;
    }
    pos.y = 81;
    sub_420e30(g_50d698[8], &pos);
    g_50d698[8]->flags = ICON_VISIBLE;
}

// FUNCTION: 0x0041fdf0
void sub_41fdf0(void)
{
    icon_t **quad;
    s32 i;

    quad = g_50d698;
    for (i = 0; i < TIME_DIGITS - 1; i++)
    {
        (*quad)->flags = 0;
        quad++;
    }
    g_50d698[7]->flags = 0;
    g_50d698[8]->flags = 0;
}
