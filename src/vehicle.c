/* vehicle.c -- choosing a car */

#include <stdio.h>
#include <stdlib.h>

#include "vehicle.h"
#include "directx.h"
#include "draw2d.h"
#include "game.h"
#include "geometry.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "racesetup.h"
#include "raster.h"
#include "sound.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"

// GLOBAL: 0x005443e0
s32 g_5443e0;

// FUNCTION: 0x00451430
void sub_451430(void)
{
    sub_43c710(25, 320, 240);
    g_menuPage.vehicle.unk_92c = &g_levelData.images[g_levelData.groups->first[17]];
    g_menuPage.vehicle.unk_930 = &g_levelData.images[g_levelData.groups->first[17]] + 1;
    sub_40cd30(&g_menuPage.vehicle.unk_698, &g_51763c, 1, 1, -32, -88, 128, 12);
    sub_40cd30(&g_menuPage.vehicle.unk_6bc, &g_517650, 1, 0, 32, -56, 112, 80);
    sub_40cd30(&g_menuPage.vehicle.unk_6e0, &g_51763c, 0, 2, 28, -56, 112, 80);
    sub_40cd30(&g_menuPage.vehicle.unk_704, &g_51763c, 2, 2, 32, -56, 124, 80);
    sub_40cd30(&g_menuPage.vehicle.unk_728, &g_517650, 1, 1, -160, -120, 320, 240);
    sub_4323f0(&g_menuPage.vehicle.unk_74c, &g_51763c, 60, 88, 24, 24);
    sub_4323f0(&g_menuPage.vehicle.unk_78c, &g_51763c, 96, 88, 40, 24);
    sub_4323f0(&g_menuPage.vehicle.unk_7cc, &g_51763c, 132, 88, 24, 24);
    sub_4323f0(&g_menuPage.vehicle.unk_80c, &g_51763c, 0, 88, 56, 24);
    if (g_52008c)
        sub_455190("VEHICLE\nCOLLECTION", 0x22, 0);
    else if (g_game->gameType == 7)
        sub_455190("SELECT\nVEHICLE", 0x13, 0);
    else
        sub_455190("SELECT\nVEHICLE", 0x1e, 0);
    sub_4515b0();
    SetGeomOffset(220, 270);
}

// FUNCTION: 0x004515b0
void sub_4515b0(void)
{
    u16 *available = g_menuPage.vehicle.unk_8ec;
    s32 i;

    sub_448df0(50, 50, 50);
    sub_448cd0(&g_menuPage.vehicle.unk_644);
    sub_448d10(&g_menuPage.vehicle.unk_644, 318, 225);
    sub_448da0(&g_menuPage.vehicle.unk_644, 50, 50, 50);
    sub_448cf0(&g_menuPage.vehicle.unk_644);
    sub_448cd0(&g_menuPage.vehicle.unk_660);
    sub_448d10(&g_menuPage.vehicle.unk_660, 195, 161);
    sub_448da0(&g_menuPage.vehicle.unk_660, 50, 50, 50);
    sub_448cf0(&g_menuPage.vehicle.unk_660);
    sub_448cd0(&g_menuPage.vehicle.unk_67c);
    sub_448d10(&g_menuPage.vehicle.unk_67c, 278, 171);
    sub_448da0(&g_menuPage.vehicle.unk_67c, 40, 40, 40);
    sub_448cf0(&g_menuPage.vehicle.unk_67c);
    sub_448e50(0);
    sub_4557c0(5, 3);
    g_menuPage.vehicle.unk_935 = 0;
    g_menuPage.vehicle.unk_937 = 0;
    g_menuPage.vehicle.unk_934 = 11;
    for (i = 0; i < CAR_COUNT; i++)
    {
        if (g_game->characters[g_game->players[g_5191a0].character].carStats[i].unk_1)
            available[g_menuPage.vehicle.unk_937++] = i;
    }
    g_menuPage.vehicle.unk_0.count = g_menuPage.vehicle.unk_937;
    for (i = 0; i < MAX_VEHICLES; i++)
    {
        g_menuPage.vehicle.unk_0.models[i].model = 0;
        g_menuPage.vehicle.unk_0.models[i].colours = 0;
        g_menuPage.vehicle.unk_0.models[i].angle.vx = -0x300;
        g_menuPage.vehicle.unk_0.models[i].angle.vy = 0;
        g_menuPage.vehicle.unk_0.models[i].angle.vz = 0;
        g_menuPage.vehicle.unk_0.models[i].scale.vx = 0x2000;
        g_menuPage.vehicle.unk_0.models[i].scale.vy = 0x2000;
        g_menuPage.vehicle.unk_0.models[i].scale.vz = 0x2000;
        g_menuPage.vehicle.unk_0.models[i].pos.vx = i * 0x340;
        g_menuPage.vehicle.unk_0.models[i].pos.vy = 400;
        g_menuPage.vehicle.unk_0.models[i].pos.vz = -3500;
    }
    sub_427c60(1200, 1200, 1200);
    sub_427c80(400, 400, 400);
    sub_427ca0(340, 340, 340);
    g_race.unk_3d4 = 1500;
    g_race.unk_3d0 = 0x400;
    g_race.unk_3dc = 0x300;
    g_race.unk_3d8 = 0x1000;
    g_race.unk_3e4 = 171;
    g_race.unk_3e0 = 278;
    g_race.unk_3fa.vx = 150;
    g_race.unk_3fa.vy = 150;
    g_race.unk_3fa.vz = 150;
    sub_41c470();
    sub_4142a0();
    for (i = 0; i < 4; i++)
    {
        if (i < g_menuPage.vehicle.unk_937)
        {
            sub_414420(available[i], i, sub_409870(g_5191a0));
            g_menuPage.vehicle.unk_0.models[i].model = 0x80 + i * 2;
        }
    }
    if (g_4734c8)
        sub_443530();
    g_5443e0 = 0;
    sub_458210(&g_menuPage.vehicle.unk_938, 2, 12, 0, 320, 0, 1);
    sub_458210(&g_menuPage.vehicle.unk_939, 2, 12, 0, 200, 0, 1);
    sub_458210(&g_menuPage.vehicle.unk_93a, 2, 12, 0, 320, 0, 1);
    sub_458210(&g_menuPage.vehicle.unk_93b, 2, 6, 0, 0x500, 0, 1);
    sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 3500, 1000, 0);
    sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 400, 50, 0);
    sub_41d3b0(10, 0);
}

// FUNCTION: 0x00451900
s32 sub_451900(void)
{
    s32 done = sub_452370();
    u16 buttons = sub_409bb0(sub_451180(g_52008c || g_game->gameType == 11 ? 0 : g_5191a0), 5);
    s32 i;

    if ((buttons & 0x80) &&
        (g_menuPage.vehicle.unk_934 == 0 || g_menuPage.vehicle.unk_934 == 2 ||
         g_menuPage.vehicle.unk_934 == 1))
    {
        sub_44ffb0();
        sub_458210(&g_menuPage.vehicle.unk_93b, 3, 6, 0, 0, 0x500, 1);
        sub_458210(&g_menuPage.vehicle.unk_93a, 3, 8, 0, 0, 320, 0);
        g_menuPage.vehicle.unk_934 = 8;
        sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 1000, 3500, 0);
        sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 50, 400, 0);
    }
    switch (g_menuPage.vehicle.unk_934)
    {
    case 0:
        if ((buttons & 0x140) && g_menuPage.vehicle.unk_935 != 0)
        {
            sub_41d3b0(6, 0);
            g_menuPage.vehicle.unk_934 = 3;
            sub_458210(&g_menuPage.vehicle.unk_938, 0, 8, 0, 0, 0x1a0, 0);
            sub_458210(&g_menuPage.vehicle.unk_93a, 3, 8, 0, 0, 320, 0);
            sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 1000, 3500, 0);
            sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 50, 400, 0);
        }
        else if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_menuPage.vehicle.unk_934 = 1;
        }
        break;
    case 1:
        if (buttons & 0x140)
        {
            sub_41d3b0(6, 0);
            if (!g_52008c)
            {
                if (g_game->gameType == 11 && !g_52008c)
                    g_game->unk_76[0] = g_menuPage.vehicle.unk_8ec[g_menuPage.vehicle.unk_935];
                else if (g_game->gameType == 7 && !g_52008c)
                    g_game->unk_76[g_5191a0] =
                        g_menuPage.vehicle.unk_8ec[g_menuPage.vehicle.unk_935];
                else if (!g_menuPage.vehicle.unk_937)
                    sub_44ffb0();
            }
            sub_458210(&g_menuPage.vehicle.unk_93b, 3, 6, 0, 0, 0x500, 1);
            sub_458210(&g_menuPage.vehicle.unk_93a, 3, 8, 0, 0, 320, 0);
            sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 1000, 3500, 0);
            sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 50, 400, 0);
            g_menuPage.vehicle.unk_934 = 8;
        }
        else if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_menuPage.vehicle.unk_934 = 0;
        }
        else if (buttons & 2)
        {
            sub_41d3b0(0, 0);
            g_menuPage.vehicle.unk_934 = 2;
        }
        break;
    case 2:
        if ((buttons & 0x140) && g_menuPage.vehicle.unk_935 < g_menuPage.vehicle.unk_0.count - 1U &&
            g_menuPage.vehicle.unk_0.count != 0)
        {
            sub_41d3b0(6, 0);
            g_menuPage.vehicle.unk_934 = 5;
            sub_458210(&g_menuPage.vehicle.unk_938, 0, 8, 0, 0, -0x1a0, 0);
            sub_458210(&g_menuPage.vehicle.unk_93a, 3, 8, 0, 0, 320, 0);
            sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 1000, 3500, 0);
            sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 50, 400, 0);
        }
        else if (buttons & 1)
        {
            sub_41d3b0(0, 0);
            g_menuPage.vehicle.unk_934 = 1;
        }
        break;
    case 3:
        if (!sub_458010(g_menuPage.vehicle.unk_938))
        {
            sub_458210(&g_menuPage.vehicle.unk_938, 0, 8, 0, -0x1a0, 0, 1);
            sub_458210(&g_menuPage.vehicle.unk_93a, 2, 8, 0, 320, 0, 1);
            sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 3500, 1000, 0);
            sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 400, 50, 0);
            g_menuPage.vehicle.unk_935--;
            g_menuPage.vehicle.unk_934 = 4;
            g_5443e0--;
            g_5443e0 &= 7;
        }
        break;
    case 4:
        if (!sub_458010(g_menuPage.vehicle.unk_938))
        {
            s32 cursor = g_menuPage.vehicle.unk_935;

            g_menuPage.vehicle.unk_934 = 0;
            if (cursor + 4 < g_menuPage.vehicle.unk_0.count)
            {
                g_menuPage.vehicle.unk_0.models[cursor + 4].model = 0;
                if (g_menuPage.vehicle.unk_0.models[cursor + 4].colours)
                {
                    free(g_menuPage.vehicle.unk_0.models[cursor + 4].colours);
                    g_menuPage.vehicle.unk_0.models[cursor + 4].colours = 0;
                }
            }
            if (cursor - 2 >= 0)
            {
                sub_414420(g_menuPage.vehicle.unk_8ec[cursor - 2], (g_5443e0 - 2) & 7,
                           sub_409870(g_5191a0));
                g_menuPage.vehicle.unk_0.models[cursor - 2].model = ((g_5443e0 - 2) & 7) * 2 + 0x80;
            }
            if (g_4734c8)
            {
                sub_443170(0x80);
                sub_443170(0x81);
                sub_443170(0x82);
            }
        }
        break;
    case 5:
        if (!sub_458010(g_menuPage.vehicle.unk_938))
        {
            sub_458210(&g_menuPage.vehicle.unk_938, 0, 8, 0, 0x1a0, 0, 1);
            sub_458210(&g_menuPage.vehicle.unk_93a, 2, 8, 0, 320, 0, 1);
            sub_458210(&g_menuPage.vehicle.unk_93c, 0, 8, 0, 3500, 1000, 0);
            sub_458210(&g_menuPage.vehicle.unk_93d, 0, 8, 0, 400, 50, 0);
            g_menuPage.vehicle.unk_935++;
            g_menuPage.vehicle.unk_934 = 6;
            g_5443e0++;
            g_5443e0 &= 7;
        }
        break;
    case 6:
        if (!sub_458010(g_menuPage.vehicle.unk_938))
        {
            s32 cursor;

            g_menuPage.vehicle.unk_934 = 2;
            cursor = g_menuPage.vehicle.unk_935;
            if (cursor - 3 >= 0)
            {
                g_menuPage.vehicle.unk_0.models[cursor - 3].model = 0;
                if (g_menuPage.vehicle.unk_0.models[cursor - 3].colours)
                {
                    free(g_menuPage.vehicle.unk_0.models[cursor - 3].colours);
                    g_menuPage.vehicle.unk_0.models[cursor - 3].colours = 0;
                }
            }
            if (cursor + 3 < g_menuPage.vehicle.unk_0.count)
            {
                sub_414420(g_menuPage.vehicle.unk_8ec[cursor + 3], (g_5443e0 + 3) & 7,
                           sub_409870(g_5191a0));
                g_menuPage.vehicle.unk_0.models[cursor + 3].model = ((g_5443e0 + 3) & 7) * 2 + 0x80;
            }
            if (g_4734c8)
            {
                sub_443170(0x80);
                sub_443170(0x81);
                sub_443170(0x82);
            }
        }
        break;
    case 7:
        if (!sub_458010(g_menuPage.vehicle.unk_93b) || !g_menuPage.vehicle.unk_937)
            g_menuPage.vehicle.unk_934 = 1;
        break;
    case 8:
        if (!sub_458010(g_menuPage.vehicle.unk_93b) || !g_menuPage.vehicle.unk_937)
        {
            g_menuPage.vehicle.unk_934 = 12;
            sub_4557c0(6, 3);
            sub_458210(&g_menuPage.vehicle.unk_938, 3, 12, 0, 0, 320, 1);
            sub_458210(&g_menuPage.vehicle.unk_939, 3, 12, 0, 0, 200, 1);
            sub_458210(&g_menuPage.vehicle.unk_93a, 3, 12, 0, 0, 320, 1);
            sub_41d3b0(10, 0);
        }
        break;
    case 9:
        if (!sub_458010(g_menuPage.vehicle.unk_93a) && done && (buttons & 0x140))
        {
            sub_458210(&g_menuPage.vehicle.unk_93a, 3, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            g_menuPage.vehicle.unk_934 = 10;
        }
        break;
    case 10:
        if (!sub_458010(g_menuPage.vehicle.unk_93a) && done)
        {
            g_5191a0 = 0;
            sub_4515b0();
        }
        break;
    case 11:
        if (done && !sub_458010(g_menuPage.vehicle.unk_938))
        {
            sub_458210(&g_menuPage.vehicle.unk_93b, 2, 6, 0, 0x500, 0, 1);
            sub_458210(&g_menuPage.vehicle.unk_93a, 2, 8, 0, 320, 0, 1);
            g_menuPage.vehicle.unk_934 = 7;
        }
        break;
    case 12:
        if (done && !sub_458010(g_menuPage.vehicle.unk_938))
        {
            sub_414980();
            for (i = 0; i < MAX_VEHICLES; i++)
            {
                if (g_menuPage.vehicle.unk_0.models[i].colours)
                {
                    free(g_menuPage.vehicle.unk_0.models[i].colours);
                    g_menuPage.vehicle.unk_0.models[i].colours = 0;
                }
                if (g_levelData.normals[g_menuPage.vehicle.unk_0.models[i].model])
                {
                    free(g_levelData.normals[g_menuPage.vehicle.unk_0.models[i].model]);
                    g_levelData.normals[g_menuPage.vehicle.unk_0.models[i].model] = 0;
                }
            }
            if (g_5191cc)
                return 1;
            if (g_52008c)
            {
                g_517690 = 6;
                sub_44fde0(6);
            }
            else if (g_game->gameType == 7)
            {
                if (g_5191a0 < g_game->playerCount - 1)
                {
                    g_5191a0++;
                    sub_4515b0();
                }
                else if (sub_4522f0())
                {
                    return 1;
                }
                else
                {
                    g_menuPage.vehicle.unk_934 = 9;
                    sub_458210(&g_menuPage.vehicle.unk_93a, 2, 12, 0, 320, 0, 1);
                    sub_4557c0(5, 3);
                }
            }
            else if (g_game->gameType == 11)
            {
                g_517690 = 12;
                sub_44fde0(12);
            }
            else
            {
                return 1;
            }
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x004522f0
s32 sub_4522f0(void)
{
    s32 first = 0;
    s32 second = 0;
    s32 i;

    for (i = 0; i < g_game->playerCount; i++)
    {
        switch (g_game->unk_76[i])
        {
        case 5:
            break;
        case 6:
            first++;
            break;
        case 10:
            first++;
            break;
        case 17:
            break;
        default:
            second++;
        }
    }
    if (first && second)
        return 0;
    return 1;
}

// FUNCTION: 0x00452370
s32 sub_452370(void)
{
    menuModel_t *models = g_menuPage.vehicle.unk_0.models;
    s32 a = sub_458060(g_menuPage.vehicle.unk_938);
    s32 slide = sub_458060(g_menuPage.vehicle.unk_93a);
    s32 c = sub_458060(g_menuPage.vehicle.unk_93b);
    s32 d = sub_458060(g_menuPage.vehicle.unk_939);
    s32 e = sub_458060(g_menuPage.vehicle.unk_93c);
    s32 f = sub_458060(g_menuPage.vehicle.unk_93d);
    s32 i;

    if (g_menuPage.vehicle.unk_934 == 9 || g_menuPage.vehicle.unk_934 == 10)
    {
        sub_40cca0(&g_menuPage.vehicle.unk_728, slide, 0);
        sub_4323c0(&g_menuPage.vehicle.unk_80c, 0, slide);
        sub_40cda0("YOU CANNOT RACE\nCARS AGAINST BOATS.\n\nPLEASE CHOOSE AGAIN!",
                   &g_menuPage.vehicle.unk_728, 0xfb);
        sub_4328f0(&g_menuPage.vehicle.unk_80c, 1, 0x1800);
        sub_432560("OK", &g_menuPage.vehicle.unk_80c, 0xfd);
    }
    else
    {
        if (g_menuPage.vehicle.unk_934 == 11 || g_menuPage.vehicle.unk_934 == 12)
        {
            sub_4323c0(&g_menuPage.vehicle.unk_74c, 0, slide);
            sub_4323c0(&g_menuPage.vehicle.unk_78c, 0, slide);
            sub_4323c0(&g_menuPage.vehicle.unk_7cc, 0, slide);
            sub_40cca0(&g_menuPage.vehicle.unk_698, -slide, 0);
        }
        else
        {
            sub_40cca0(&g_menuPage.vehicle.unk_6bc, slide, 0);
            sub_40cca0(&g_menuPage.vehicle.unk_6e0, slide, 0);
            sub_40cca0(&g_menuPage.vehicle.unk_704, slide, 0);
        }
        if (g_menuPage.vehicle.unk_934 != 11 && g_menuPage.vehicle.unk_934 != 12)
        {
            sub_442a20();
            for (i = 0; i < g_menuPage.vehicle.unk_0.count; i++)
            {
                if (models[i].model)
                {
                    models[i].pos.vx = (i - g_menuPage.vehicle.unk_935) * 0x340 + c + a;
                    if (g_menuPage.vehicle.unk_934 == 7 || g_menuPage.vehicle.unk_934 == 8 ||
                        g_menuPage.vehicle.unk_934 == 6 ||
                        g_menuPage.vehicle.unk_934 == 4 || g_menuPage.vehicle.unk_934 == 5 ||
                        g_menuPage.vehicle.unk_934 == 3)
                    {
                        models[i].pos.vz = g_menuPage.vehicle.unk_935 == i ? e : 3500;
                        models[i].pos.vy = g_menuPage.vehicle.unk_935 == i ? f : 400;
                    }
                    else
                    {
                        models[i].pos.vz = g_menuPage.vehicle.unk_935 == i ? 1000 : 3500;
                        models[i].pos.vy = g_menuPage.vehicle.unk_935 == i ? 50 : 400;
                    }
                    models[i].angle.vz += 0x22;
                    models[i].pos.vz -= 300;
                    sub_4512f0(&models[i]);
                }
            }
        }
        sub_40cda0(g_game->characters[g_game->players[g_5191a0].character].name,
                   &g_menuPage.vehicle.unk_698,
                   0xfb);
        if (g_menuPage.vehicle.unk_934 != 11 && g_menuPage.vehicle.unk_934 != 12)
            sub_4526f0(g_menuPage.vehicle.unk_8ec[g_menuPage.vehicle.unk_935]);
        if (g_menuPage.vehicle.unk_934 != 12 || sub_458010(g_menuPage.vehicle.unk_939))
        {
            sub_43c1b0(g_menuPage.vehicle.unk_92c, 0, -168, d - 60);
            sub_43c1b0(g_menuPage.vehicle.unk_930, 0, -44, d - 38);
        }
        sub_4328f0(&g_menuPage.vehicle.unk_74c, g_menuPage.vehicle.unk_934 == 0, 0x1000);
        sub_4328f0(&g_menuPage.vehicle.unk_78c, g_menuPage.vehicle.unk_934 == 1, 0x1000);
        sub_4328f0(&g_menuPage.vehicle.unk_7cc, g_menuPage.vehicle.unk_934 == 2, 0x1000);
        sub_432560("<", &g_menuPage.vehicle.unk_74c, 0xfd);
        sub_432560("OK", &g_menuPage.vehicle.unk_78c, 0xfd);
        sub_432560(">", &g_menuPage.vehicle.unk_7cc, 0xfd);
    }
    return sub_4551e0();
}

// FUNCTION: 0x004526f0
void sub_4526f0(s32 vehicle)
{
    carStats_t *stats = &g_game->characters[g_game->players[g_5191a0].character].carStats[vehicle];

    if (g_menuPage.vehicle.unk_937)
    {
        sub_40cda0(sub_409af0(vehicle), &g_menuPage.vehicle.unk_6bc, 0xfb);
        sprintf(g_menuPage.vehicle.unk_84c, "%s\n%s\n%s\n%s\n%s", "LEVEL", "TOP SPEED",
                "ACCELERATION",
                "GRIP", "HANDLING");
        sub_40cda0(g_menuPage.vehicle.unk_84c, &g_menuPage.vehicle.unk_6e0, 0xfb);
        sprintf(g_menuPage.vehicle.unk_84c, "%d\n%d\n%d\n%d\n%d", stats->unk_0, stats->unk_2,
                stats->unk_1,
                stats->unk_3, stats->unk_5);
        sub_40cda0(g_menuPage.vehicle.unk_84c, &g_menuPage.vehicle.unk_704, 0xfb);
    }
    else
    {
        sub_40cda0("NO VEHICLES", &g_menuPage.vehicle.unk_6bc, 0xfb);
    }
}

// FUNCTION: 0x004527e0
void sub_4527e0(u8 value, u8 *high, u8 *low)
{
    *low = value & 0xf;
    *high = value >> 4;
}
