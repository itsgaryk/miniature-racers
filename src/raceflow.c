/* raceflow.c -- times, scores and ammunition shown during a race */

#include "raceflow.h"
#include "racesetup.h"

// GLOBAL: 0x0046e4f8
s16 g_46e4f8[TIME_DIGITS] = { 65, 55, 37, 21, 0, -16, -32, 13 };
// GLOBAL: 0x0046e508
s16 g_46e508[TIME_DIGITS] = { 7, 7 };
// GLOBAL: 0x0046e518
s16 g_46e518[TIME_DIGITS] = { 26, 26, 36, 36, 36, 36, 36, 56 };
// GLOBAL: 0x0046e528
s16 g_46e528[TIME_DIGITS] = { 65, 55, 37, 21, 0, -16, -32, 13 };
// GLOBAL: 0x0046e538
s16 g_46e538[TIME_DIGITS] = { 7, 7 };
// GLOBAL: 0x0046e548
s16 g_46e548[TIME_DIGITS] = { 26, 26, 36, 36, 36, 36, 36, 56 };
// GLOBAL: 0x0046e558
s32 g_46e558[TIME_DIGITS] = { 36, 36, 36, 36, 36, 36, 26, 26 };
// GLOBAL: 0x0046e578
s32 g_46e578[8] = { 8, 11, 4, 9, 10, 6, 5, 7 };
// GLOBAL: 0x0046e598
s16 g_46e598[8] = { 27, 20, 56, 97, 57, 79, 48, 71 };
// GLOBAL: 0x0046e5a8
image_t g_46e5a8 = { { 60 }, 0, 0, { 2, 3 } };
// GLOBAL: 0x0046e5b0
s32 g_46e5b0[TIME_DIGITS] = { 36, 36, 36, 36, 36, 36, 26, 26 };
// GLOBAL: 0x0046e5d0
s32 g_46e5d0[TIME_DIGITS] = { 36, 36, 36, 36, 36, 36, 26, 26 };

/* Sets up everything that is shown over the race. */
/* NOT MATCHING: the original loads the first g_4734cc into ecx, not eax. */
// STUB: 0x0041f1e0
void sub_41f1e0(void)
{
    screenPoint_t origin;
    SVECTOR pos;
    s32 frame;
    s32 icon;
    s32 i;

    origin.x = 210;
    origin.y = 20;
    if (g_4734cc)
    {
        origin.x = 530;
    }
    if (g_race.unk_134)
    {
        g_race.unk_444 = g_race.unk_158 >> 1;
    }
    else
    {
        g_race.unk_444 = g_race.unk_158;
    }
    sub_41f1c0();
    if (g_race.unk_e4 != 1 && g_game->mode != 4)
    {
        for (i = 0; i < TIME_DIGITS; i++)
        {
            pos.vx = g_46e4f8[i] + origin.x;
            pos.vy = g_46e508[i] + origin.y;
            g_race.unk_4b4[i] = sub_420cd0(g_46e518[i] + g_levelData.marks->unk_c,
                                           (screenPoint_t *)&pos, ICON_VISIBLE);
        }
        for (i = 0; i < TIME_DIGITS; i++)
        {
            pos.vx = g_46e4f8[i] + origin.x;
            pos.vy = g_46e508[i] + origin.y + 61;
            g_race.unk_4d4[i] = sub_420cd0(g_46e518[i] + g_levelData.marks->unk_c, (screenPoint_t *)&pos, 0);
        }
        pos.vx = 492;
        if (!g_4734cc)
        {
            pos.vx = 172;
        }
        pos.vy = 81;
        g_race.unk_4d4[TIME_DIGITS] = sub_420cd0(g_levelData.marks->unk_c + 58, (screenPoint_t *)&pos, 0);
    }
    else
    {
        if (g_4734cc)
        {
            origin.x = 528;
            origin.y = -5;
        }
        else
        {
            origin.x = 208;
            origin.y = -5;
        }
    }
    if (!g_race.unk_108 && (g_race.unk_e4 != 1 || g_race.unk_444 <= 2))
    {
        pos.vx = origin.x + 50;
        pos.vy = origin.y + 25;
        g_race.unk_454 = sub_420cd0(g_levelData.marks->unk_c + g_race.unk_100 + 46,
                                    (screenPoint_t *)&pos, ICON_VISIBLE);
        pos.vx = origin.x + 15;
        pos.vy = origin.y + 28;
        sub_420cd0(g_levelData.marks->unk_c + 57, (screenPoint_t *)&pos, ICON_VISIBLE);
    }
    if (g_race.unk_e8)
    {
        sub_41f5e0();
    }
    if (g_race.unk_e4 == 1)
    {
        sub_420190();
        if (g_race.unk_444 == 2)
        {
            origin.x = 20;
            origin.y = 23;
            for (i = 0; i < 8; i++)
            {
                origin.y += 11;
                frame = g_levelData.marks->unk_54 + 8;
                if (i < 4)
                {
                    g_race.unk_4f8[i] = sub_420cd0(g_game->players[0].controller + frame, &origin,
                                                   ICON_VISIBLE);
                }
                else if (g_race.unk_134)
                {
                    g_race.unk_4f8[i] = sub_420cd0(g_game->players[2].controller + frame, &origin,
                                                   ICON_VISIBLE);
                }
                else
                {
                    g_race.unk_4f8[i] = sub_420cd0(g_game->players[1].controller + frame, &origin,
                                                   ICON_VISIBLE);
                }
            }
            sub_420600();
        }
        else
        {
            sub_420430();
        }
    }
    if (g_race.unk_e4 != 1)
    {
        sub_420230();
        if (!g_race.unk_e8 && !g_race.unk_108)
        {
            /* BUG: frame has no value here. sub_420190 sets the marker's image later. */
            g_race.unk_5f8 = sub_420cd0(frame, &origin, ICON_VISIBLE);
            origin.x = 20;
            origin.y = 20;
            for (i = 0; i < g_race.carCount; i++)
            {
                origin.y += 14;
                icon = g_levelData.marks->unk_20 + 19;
                g_race.unk_4f8[i] = sub_420cd0(icon, &origin, ICON_VISIBLE);
            }
            sub_420710();
        }
    }
    if (g_race.unk_130)
    {
        if (g_4734cc)
        {
            sub_420ad0("DEMO MODE", 16, 426, -1);
            sub_420ad0("PRESS ANY KEY", 16, 446, -1);
        }
        else
        {
            sub_420ad0("DEMO MODE", 16, 186, -1);
            sub_420ad0("PRESS ANY KEY", 16, 206, -1);
        }
    }
    if (!g_game->gameType && sub_45c840(g_game->unk_2974) - g_game->unk_2975 == 1)
    {
        sub_427710();
    }
    g_race.unk_460 = 1;
}

/* Shows the best time of the track. */
/* NOT MATCHING: the original clears unk_470 with a zero that it keeps in ebx from before the call
   of sub_43cc70. */
// STUB: 0x0041f5e0
void sub_41f5e0(void)
{
    char text[16];
    SVECTOR pos;
    s16 top;
    s32 i;
    s32 time;
    u8 digit;

    top = g_4734dc - 30;
    time = sub_43cc70();
    g_race.unk_46c = time;
    if (time == NO_TIME)
    {
        return;
    }
    for (i = 0; i < TIME_DIGITS; i++)
    {
        g_race.unk_470[i] = 0;
    }
    memset(&g_race.unk_470[3], '0', 5);
    sub_43cbf0(time, text);
    if (text[0] != '0')
    {
        g_race.unk_470[2] = text[0];
    }
    g_race.unk_470[3] = text[1];
    g_race.unk_470[4] = text[3];
    g_race.unk_470[5] = text[4];
    g_race.unk_470[6] = text[6];
    g_race.unk_470[7] = text[7];
    for (i = 0; i < TIME_DIGITS; i++)
    {
        pos.vx = g_46e528[i] + 16;
        pos.vy = g_46e538[i] + top;
        g_race.unk_490[i] = sub_420cd0(g_46e548[i] + g_levelData.marks->unk_c,
                                       (screenPoint_t *)&pos, ICON_VISIBLE);
    }
    pos.vx = 20;
    pos.vy = g_4734dc - 46;
    g_race.unk_490[TIME_DIGITS] = sub_420cd0(g_levelData.marks->unk_c + 59,
                                             (screenPoint_t *)&pos, ICON_VISIBLE);
    for (i = TIME_DIGITS - 1; i >= 1; i--)
    {
        digit = g_race.unk_470[i];
        if (digit)
        {
            g_race.unk_490[7 - i]->u.gfx =
                &g_levelData.images[digit + g_levelData.marks->unk_c + g_46e558[i] - '0'];
            g_race.unk_490[7 - i]->flags = ICON_VISIBLE;
        }
        else
        {
            g_race.unk_490[7 - i]->flags = 0;
        }
    }
}


// FUNCTION: 0x0041f770
void sub_41f770(void)
{
    s32 x;
    s32 y;
    s32 i;
    s32 side;
    s32 controller;

    y = g_4734dc - 32;
    for (side = 0; side < g_race.unk_444; side++)
    {
        for (i = 0; i < g_race.unk_60c; i++)
        {
            if (g_race.unk_92c[side])
            {
                x = (-1 - i) * g_race.unk_614 + g_4734d8 - 25;
            }
            else
            {
                x = g_race.unk_614 * i + 25;
            }
            if (g_race.unk_62c[side][i])
            {
                if (g_race.unk_614 == 4)
                {
                    sub_40c4e0(&g_levelData.images[g_levelData.marks->unk_c + 18], x, y, 1);
                }
                else
                {
                    sub_40c4e0(&g_levelData.images[g_levelData.marks->unk_20 + 1], x, y, 1);
                }
            }
            else
            {
                if (g_race.unk_134)
                {
                    controller = g_game->players[side * 2].controller;
                }
                else
                {
                    controller = g_game->players[side].controller;
                }
                if (g_race.unk_614 == 4)
                {
                    sub_40c4e0(&g_levelData.images[g_levelData.marks->unk_c + controller + 10], x, y, 1);
                }
                else
                {
                    sub_40c4e0(&g_levelData.images[g_46e578[controller] + g_levelData.marks->unk_20], x, y, 1);
                }
            }
        }
        if (g_race.unk_92c[side])
        {
            x = g_4734d8 - g_race.unk_60c * g_race.unk_614 - 33;
            sub_40c4e0(&g_levelData.images[g_levelData.marks->unk_20 + 3], x, y, 1);
        }
        else
        {
            x = g_race.unk_60c * g_race.unk_614 + 25;
            sub_40c4e0(&g_levelData.images[g_levelData.marks->unk_20 + 2], x, y, 1);
        }
        if (!g_race.unk_134)
        {
            g_46e5a8.size.h = 3;
            g_46e5a8.size.w = 60;
            g_46e5a8.flags.all = 0;
            if (g_race.unk_92c[side])
            {
                sub_40c4e0(&g_46e5a8, g_4734d8 - 85, y + 8, 2);
            }
            else
            {
                sub_40c4e0(&g_46e5a8, 25, y + 8, 2);
            }
            g_46e5a8.size.w = 4;
            if (g_race.unk_96c[side])
            {
                g_46e5a8.size.w = 3;
            }
            g_46e5a8.flags.all = g_46e598[g_game->players[side].controller];
            g_46e5a8.size.h = 2;
            if (g_race.unk_92c[side])
            {
                x = g_4734d8 - 29;
                for (i = 0; i < g_race.unk_94c[side]; i++)
                {
                    sub_40c4e0(&g_46e5a8, x, y + 8, 1);
                    x -= 4;
                }
            }
            else
            {
                x = 25;
                for (i = 0; i < g_race.unk_94c[side]; i++)
                {
                    sub_40c4e0(&g_46e5a8, x, y + 8, 1);
                    x += 4;
                }
            }
        }
        if (g_race.unk_444 < 4 || (side & 1))
        {
            y -= 13;
        }
    }
}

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
        if (!g_race.unk_96c[1])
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
        for (i = 0; i < g_race.unk_94c[1]; i++)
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
        if (g_race.unk_96c[slot])
        {
            g_46e5a8.size.h = 3;
        }
        g_46e5a8.flags.all = g_46e598[g_game->players[slot].controller];
        for (i = 0; i < g_race.unk_94c[slot]; i++)
        {
            sub_40c4e0(&g_46e5a8, 15, x, 1);
            x += 4;
        }
    }
}

// FUNCTION: 0x0041fbf0
void sub_41fbf0(void)
{
    if (!g_race.unk_460)
    {
        return;
    }
    if (g_race.unk_e4 != 1)
    {
        if (g_game->mode != 4)
        {
            sub_41fc60();
        }
        sub_420250();
    }
    if (g_race.unk_e4 == 1)
    {
        if (g_race.unk_444 == 2)
        {
            sub_41fa70(2);
        }
        else
        {
            sub_41f770();
        }
    }
    else if (!g_race.unk_e8 && !g_race.unk_108)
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
        digit = g_race.unk_478[i];
        if (digit)
        {
            g_race.unk_4b4[7 - i]->u.gfx = &g_levelData.images[digit + g_levelData.marks->unk_c + g_46e5b0[i] - '0'];
            g_race.unk_4b4[7 - i]->flags = ICON_VISIBLE;
        }
        else
        {
            g_race.unk_4b4[7 - i]->flags = 0;
        }
    }
}

// FUNCTION: 0x0041fcd0
void sub_41fcd0(s32 used)
{
    s32 left;

    if (g_race.unk_e4 == 1 && g_race.unk_444 > 2)
    {
        return;
    }
    left = g_race.unk_100 - used;
    if (left < 0)
    {
        left = 0;
    }
    if (left > 9)
    {
        left = 9;
    }
    g_race.unk_454->u.gfx = &g_levelData.images[g_levelData.marks->unk_c + left + 46];
}

// FUNCTION: 0x0041fd20
void sub_41fd20(void)
{
    screenPoint_t pos;
    s32 first;
    s32 i;

    first = -1;
    sub_41ff50();
    for (i = TIME_DIGITS - 1; i >= 1; i--)
    {
        if (g_race.unk_480[i])
        {
            g_race.unk_4d4[7 - i]->u.gfx =
                &g_levelData.images[g_race.unk_480[i] + g_levelData.marks->unk_c + g_46e5d0[i] - '0'];
            g_race.unk_4d4[7 - i]->flags = ICON_VISIBLE;
        }
        else
        {
            if (first == -1)
            {
                first = i;
            }
            g_race.unk_4d4[7 - i]->flags = 0;
        }
    }
    g_race.unk_4d4[7]->flags = ICON_VISIBLE;
    if (g_4734cc)
    {
        pos.x = first * 16 + 456;
    }
    else
    {
        pos.x = first * 16 + 136;
    }
    pos.y = 81;
    sub_420e30(g_race.unk_4d4[8], &pos);
    g_race.unk_4d4[8]->flags = ICON_VISIBLE;
}

// FUNCTION: 0x0041fdf0
void sub_41fdf0(void)
{
    icon_t **quad;
    s32 i;

    quad = g_race.unk_4d4;
    for (i = 0; i < TIME_DIGITS - 1; i++)
    {
        (*quad)->flags = 0;
        quad++;
    }
    g_race.unk_4d4[7]->flags = 0;
    g_race.unk_4d4[8]->flags = 0;
}
