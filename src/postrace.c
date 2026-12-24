/* postrace.c -- setting up the screens after a race */

#include "postrace.h"
#include "menustate.h"
#include "racescreen.h"

// GLOBAL: 0x0046da50
s16 g_46da50[8] = { 94, 166, 121, 129, 99, 165, 89, 129 };
// GLOBAL: 0x0046da60
s16 g_46da60[8] = { 155, 133, 89, 166, 104, 165, 171, 104 };
// GLOBAL: 0x0046da70
s16 g_46da70[8][3] =
{
    { 121, 96, 105 },
    { 108, 112, 166 },
    { 96, 130, 113 },
    { 166, 166, 130 },
    { 105, 91, 88 },
    { 150, 196, 171 },
    { 58, 96, 88 },
    { 129, 129, 112 }
};
// GLOBAL: 0x0046daa0
s16 g_46daa0[8][3] =
{
    { 83, 83, 83 },
    { 16, 89, 91 },
    { 130, 130, 75 },
    { 16, 110, 160 },
    { 21, 80, 120 },
    { 16, 190, 195 },
    { 16, 100, 80 },
    { 16, 96, 96 }
};

// FUNCTION: 0x004166d0
s16 sub_4166d0(s16 *out)
{
    u16 character;
    s32 variant;

    character = sub_409870(0);
    variant = sub_409b00() % 3;
    switch (g_menuState.standings.unk_698)
    {
    case 1:
        *out = g_46da70[character][variant];
        return variant + 2;
    case 2:
        *out = g_46daa0[character][variant];
        return variant + 5;
    case 3:
        *out = g_46da60[character];
        return 9;
    case 4:
        *out = g_46da50[character];
        return 8;
    }
    return 0;
}

// FUNCTION: 0x00416780
void sub_416780(void)
{
    s32 i;
    s32 j;
    s32 time;

    if (g_menuState.challenge.unk_656)
    {
        sub_417220();
    }
    sub_458210(&g_menuState.common.unk_1a6d, TWEEN_SLOW_IN, 12, 0, -320, 0, 1);
    sub_458210(&g_menuState.common.unk_1a6e, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    if (g_menuState.common.nextScreen != SCREEN_LEAVE)
    {
        sub_415440();
    }
    g_menuState.common.screen = 1;
    g_menuState.racescreen.unk_1a90 = 0;
    g_menuState.common.unk_1a92 = 0;
    g_menuState.common.unk_20 = 0;
    switch (g_menuState.common.nextScreen)
    {
    case 3:
        if (!g_game->mode && g_race.unk_e8)
        {
            if (g_game->unk_6b == 1)
            {
                time = g_game->players[0].unk_0;
            }
            else
            {
                time = g_game->players[0].unk_4;
            }
            if (sub_43cc70() > time)
            {
                sub_415a60(1);
                sub_415630(17);
            }
            else
            {
                sub_415a60(3);
                sub_415630(20);
            }
            sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        }
        else
        {
            if (g_race.unk_134)
            {
                sub_415a60(0);
                sub_417100(g_game->unk_2986);
            }
            else
            {
                sub_415a60(1);
            }
            sub_415630(g_46da48 + 1);
            if (!g_game->mode)
            {
                sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            }
            else
            {
                sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 75, 320, 0, 1);
            }
        }
        sub_415280(g_46c5e0[g_game->unk_72].name, g_46c5e0[g_game->unk_72].buttons);
        break;
    case 4:
        for (i = 0; i < 8; i++)
        {
            sub_40cd30(&g_menuState.postrace.unk_6bc.table.columns[0][i], &g_51763c, ALIGN_START,
                       ALIGN_CENTRE,
                       8, i * 14 - 48, 32, 12);
            sub_40cd30(&g_menuState.postrace.unk_6bc.table.columns[1][i], &g_51763c, ALIGN_START,
                       ALIGN_CENTRE,
                       40, i * 14 - 48, 64, 12);
            sub_40cd30(&g_menuState.postrace.unk_6bc.table.columns[2][i], &g_51763c, ALIGN_START,
                       ALIGN_CENTRE,
                       104, i * 14 - 48, 64, 12);
        }
        g_menuState.postrace.unk_6bc.table.unk_364 = 0;
        g_menuState.postrace.unk_6bc.table.lastRow = g_race.carCount - 1;
        for (i = 0; i < g_race.carCount; i++)
        {
            if (!g_menuState.postrace.unk_69c[i])
            {
                g_menuState.postrace.unk_6bc.table.lastRow = i - 1;
                break;
            }
        }
        for (i = 0; i < g_race.carCount; i++)
        {
            g_game->players[i].unk_8 = i;
        }
        sub_458210(&g_menuState.common.unk_1a6d, TWEEN_LINEAR, 12, 0, 0, -144, 1);
        sub_458210(&g_menuState.common.unk_1a6e, TWEEN_LINEAR, 12, 0, 160, 0, 1);
        sub_458210(&g_menuState.postrace.unk_6bc.table.unk_360, TWEEN_LINEAR, 1, 0, 0, 0, 1);
        sub_458210(&g_menuState.postrace.unk_6bc.table.unk_361, TWEEN_LINEAR, 1, 0, 0, 0, 1);
        sub_415a60(0);
        break;
    case 5:
        sub_4160b0();
        sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        if (g_race.unk_134)
        {
            g_race.carCount = g_game->playerCount / 2;
            sub_415a60(0);
            sub_40cd30(&g_menuState.challenge.unk_2c8, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -128,
                       66, 128, 12);
            sub_417100(g_game->players[0].character >> 1);
        }
        else
        {
            g_race.carCount = g_game->playerCount;
            sub_415a60(1);
        }
        break;
    case 6:
        sub_4323f0(&g_menuState.challenge.unk_194, &g_51763c, 64, 88, 48, 24);
        sub_4323f0(&g_menuState.challenge.unk_1d4, &g_51763c, 120, 88, 48, 24);
        for (j = 0; j < 6; j++)
        {
            sub_40cd30(&g_menuState.postrace.unk_40c[j], &g_51763c, ALIGN_END, ALIGN_CENTRE,
                       -160, j * 20 - 58, 136, 16);
        }
        for (j = 0; j <= 6; j++)
        {
            sub_4323f0(&g_menuState.postrace.unk_6bc.rows.rows[j], &g_51763c, 0, j * 18 - 58, 160,
                       16);
        }
        if (g_menuState.postrace.unk_6bc.rows.unk_1c7)
        {
            sub_40cd30(&g_menuState.challenge.unk_25c, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -128,
                       76, 160, 24);
        }
        else
        {
            sub_40cd30(&g_menuState.challenge.unk_25c, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -128,
                       76, 196, 24);
        }
        sub_415a60(0);
        switch (g_game->gameType)
        {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
            if (g_menuState.postrace.unk_6bc.rows.unk_1c7)
            {
                if (g_menuState.common.previousScreen == 9 &&
                    sub_45cbe0(&g_game->characters[g_game->unk_2977]) - 1
                    > g_game->unk_2974)
                {
                    g_game->unk_2974++;
                }
                g_51b610 = 0xff;
                sub_408f90();
            }
            break;
        }
        switch (g_game->gameType)
        {
        case 0:
            g_menuState.postrace.unk_6bc.rows.unk_1c0 =
                &g_levelData.images[g_levelData.groups->first[16] + 10];
            g_menuState.postrace.unk_6bc.rows.unk_1c6 =
                sub_45cbe0(&g_game->characters[g_game->unk_2977]);
            break;
        case 1:
        case 2:
            g_menuState.postrace.unk_6bc.rows.unk_1c0 =
                &g_levelData.images[g_levelData.groups->first[16] + 5];
            g_menuState.postrace.unk_6bc.rows.unk_1c6 =
                sub_45cbe0(&g_game->characters[g_game->unk_2977]);
            break;
        case 4:
        case 6:
            g_menuState.postrace.unk_6bc.rows.unk_1c6 = 7;
            break;
        }
        g_menuState.postrace.unk_6bc.rows.unk_1c5 = 0;
        g_menuState.postrace.unk_6bc.rows.unk_1c8 = g_menuState.postrace.unk_6bc.rows.unk_1c7;
        if (g_menuState.postrace.unk_6bc.rows.unk_1c7)
        {
            g_menuState.postrace.unk_6bc.rows.unk_1c4 = 2;
            sub_458210(&g_menuState.postrace.unk_6bc.rows.unk_1c9, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        }
        else
        {
            g_menuState.postrace.unk_6bc.rows.unk_1c4 = 0;
        }
        sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        break;
    case 7:
        for (i = 0; i < g_game->playerCount; i++)
        {
            g_menuState.postrace.unk_6bc.collection.position[i].vx = -125;
            g_menuState.postrace.unk_6bc.collection.position[i].vy = -300;
            g_menuState.postrace.unk_6bc.collection.position[i].vz = 512;
            g_menuState.postrace.unk_6bc.collection.rotation[i].vx = -682;
            g_menuState.postrace.unk_6bc.collection.rotation[i].vy = 0;
            g_menuState.postrace.unk_6bc.collection.rotation[i].vz = 455;
        }
        g_menuState.postrace.unk_6bc.collection.unk_8e = 0;
        g_menuState.postrace.unk_6bc.collection.unk_8f = 0;
        sub_458210(&g_menuState.common.unk_1a6c, TWEEN_LINEAR, 1, -1, 320, 320, 0);
        sub_458210(&g_menuState.common.unk_1a6d, TWEEN_SLOW_OUT, 12, 0, 0, -320, 1);
        sub_458210(&g_menuState.common.unk_1a6e, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        sub_4557b0(10, 11);
        sub_415a60(0);
        sub_417240();
        break;
    case SCREEN_8:
        sub_40cd30(&g_menuState.postrace.unk_214, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -8, -16,
                   160, 16);
        sub_40cd30(&g_menuState.postrace.unk_238, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -8, 16,
                   160, 16);
        sub_43cb00();
        sub_415a60(3);
        sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 50, 320, 0, 1);
        sub_458210(&g_menuState.postrace.unk_6bc.unk_0, TWEEN_LINEAR, 1, 0, 0, 0, 0);
        break;
    case 9:
        switch (g_game->gameType)
        {
        case 0:
        case 1:
        case 2:
            sub_43cb00();
            sub_45cad0(&g_game->characters[g_game->unk_2977]);
            break;
        }
        sub_40cd30(&g_menuState.postrace.unk_6bc.credit.unk_0, &g_517650, ALIGN_CENTRE,
                   ALIGN_CENTRE,
                   -160, -120, 320, 64);
        sub_40cd30(&g_menuState.postrace.unk_6bc.credit.unk_24, &g_517650, ALIGN_CENTRE,
                   ALIGN_CENTRE,
                   -160, 88, 320, 32);
        sub_417190();
        sub_40cd30(&g_menuState.challenge.unk_2c8, &g_51763c, ALIGN_CENTRE, ALIGN_CENTRE, -128, 66,
                   128, 12);
        if (!g_game->mode)
        {
            sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        }
        else
        {
            sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 75, 320, 0, 1);
        }
        break;
    case 10:
        sub_458210(&g_menuState.postrace.unk_6bc.credit.unk_48, TWEEN_LINEAR, 1, 0, 128, 128, 1);
        g_menuState.challenge.unk_650 =
            &g_levelData.images[sub_409870(0) + g_levelData.groups->first[21] + 24];
        sub_461930(&g_menuState.postrace.unk_6bc.credit.credits, g_menuState.common.unk_1a64.text);
        g_menuState.postrace.unk_6bc.credit.unk_49 = 0;
        break;
    case 11:
        sub_40cd30(&g_menuState.challenge.unk_2a4, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -160,
                   -64, 320, 128);
        sub_4323f0(&g_menuState.challenge.unk_194, &g_51763c, -28, 88, 48, 24);
        sub_4323f0(&g_menuState.challenge.unk_1d4, &g_51763c, 28, 88, 48, 24);
        sub_415a60(0);
        sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        g_menuState.common.unk_1a92 = 1;
        break;
    case SCREEN_LEAVE:
        g_menuState.common.screen = 12;
        sub_415a60(0);
        if (g_menuState.common.previousScreen == 6 && g_menuState.postrace.unk_6bc.rows.unk_1c7 &&
            !g_race.unk_dc)
        {
            sub_45cc50();
        }
        return;
    }
    sub_415640();
    if (g_menuState.common.nextScreen == SCREEN_8)
    {
        sub_415670(18, 125);
    }
}

// FUNCTION: 0x00417100
void sub_417100(s32 set)
{
    SVECTOR rotation = { 0, 0, 0 };
    SVECTOR position = { 0, 0, 0 };
    s32 i;

    sub_41b780();
    sub_4085f0();
    sub_414c20();
    for (i = 0; i < 2; i++)
    {
        g_menuState.standings.objects[i].object = sub_41c380(set * 4 + 128 + i * 2,
                                                      &position, &rotation, 0, 0, 1);
    }
    g_menuState.standings.unk_668 = 0;
}

// FUNCTION: 0x00417190
void sub_417190(void)
{
    switch (g_game->gameType)
    {
    case 0:
        g_592e1c = 0;
        break;
    case 1:
        g_592e1c = 4;
        break;
    case 2:
        g_592e1c = 1;
        break;
    case 4:
        g_592e1c = 3;
        break;
    case 6:
        g_592e1c = 2;
        break;
    case 8:
        g_592e1c = 5;
        break;
    default:
        g_592e1c = 5;
    }
    g_menuState.standings.unk_1a93 = 0;
    sub_415a60(0);
}

// FUNCTION: 0x00417220
image_t *sub_417220(void)
{
    g_menuState.standings.unk_656 = 0;
    return g_menuState.standings.unk_650 = g_menuState.standings.faceImage;
}

// FUNCTION: 0x00417240
void sub_417240(void)
{
    SVECTOR rotation = { 0, 0, 0 };
    SVECTOR position = { 0, 0, 0 };
    s32 i;

    sub_41b780();
    sub_4085f0();
    sub_414c20();
    g_menuState.standings.u.other.unk_7c = sub_41c380(21, &position, &rotation, 0, 0, 1);
    g_menuState.standings.u.other.unk_78 = sub_41c380(20, &position, &rotation, 0, 0, 1);
    sub_43caa0();
    for (i = 0; i < g_game->playerCount; i++)
    {
        g_menuState.standings.u.other.players[i] = sub_41c380(g_game->players[i].team * 2 + 128,
                                                            &position, &rotation, 0, 0, 1);
        g_4cdcb0[g_menuState.standings.u.other.players[i]].unk_54 = 100;
    }
    sub_40cd30(&g_menuState.standings.u.other.box, &g_517650, 1, 1, -160, 96, 160, 16);
}
