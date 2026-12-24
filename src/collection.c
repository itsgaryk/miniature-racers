/* collection.c -- cars won in a challenge: the checks and the collection screen */

#include <stdio.h>

#include "carskill.h"
#include "challenge.h"
#include "chalresult.h"
#include "collection.h"
#include "draw2d.h"
#include "game.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "postrace.h"
#include "race.h"
#include "raster.h"
#include "scene.h"
#include "sound.h"
#include "stats.h"
#include "table.h"
#include "text.h"
#include "titlebar.h"
#include "trackcol.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "standings.h"

// GLOBAL: 0x0046dae8
s8 g_46dae8[6] = { 6, 5, 4, 3, 2, 1 };
// GLOBAL: 0x0046daf0
s32 g_46daf0[6] = { 60, 70, 80, 90, 110, 150 };
// GLOBAL: 0x0046db08
s8 g_46db08[8] = { 0, 1, 2, 3, 4, 5, 0, 0 };
// GLOBAL: 0x0046db10
s8 g_46db10[8] = { 1, 2, 3, 4, 5, 6, 0, 0 };
// GLOBAL: 0x0046db18
s8 g_46db18[8] = { 1, 2, 3, 4, 5, 7, 0, 0 };
// GLOBAL: 0x0046db20
s8 g_46db20[8] = { 1, 2, 3, 4, 5, 8, 0, 0 };
// GLOBAL: 0x0046db28
s8 g_46db28[8] = { 2, 3, 4, 5, 6, 9, 0, 0 };
// GLOBAL: 0x0046db30
s8 g_46db30[8] = { 3, 4, 5, 6, 9, 10, 0, 0 };


// FUNCTION: 0x00418950
void sub_418950(s32 screen, s16 x, s16 y)
{
    character_t *owner = &g_game->characters[g_game->players[0].character];
    character_t *player = &g_game->characters[g_game->players[g_race.carCount - 1].character];
    s32 car = g_539d80[g_game->players[g_race.carCount - 1].unk_9];
    s32 i;

    switch (g_menuState.collection.unk_74a)
    {
    case 0:
        if (!sub_458010(g_menuState.common.unk_1a6d))
        {
            sub_458210(&g_menuState.collection.unk_73c, TWEEN_SLOW_IN, 12, 12, 700, 0, 1);
            g_menuState.collection.unk_74a = 1;
            memcpy(g_levelData.palette, g_levelData.epal[10], 0x3d4);
            g_58f868 = 1;
            g_4cd880[1] = 1;
            g_4cd880[6] = 1;
        }
        break;
    case 1:
        if (!sub_458010(g_menuState.collection.unk_73c))
            g_menuState.collection.unk_74a = 2;
        break;
    case 2:
        g_menuState.collection.unk_74a = 3;
        sub_458210(&g_menuState.collection.unk_743, TWEEN_BOUNCE, 12, 0, -300, 100, 1);
        sub_458210(&g_menuState.collection.unk_6e0, TWEEN_SLOW_IN, 12, 0, 160, 0, 1);
        break;
    case 3:
        if (!sub_458010(g_menuState.collection.unk_743))
        {
            if (g_menuState.collection.unk_74b - g_race.carCount == -1 &&
                owner->carStats[car].unk_0 >= player->carStats[car].unk_0)
            {
                g_menuState.collection.unk_74a = 6;
                sub_458210(&g_menuState.collection.unk_73e, TWEEN_SLOW_IN, 12, 0, -800, 250, 1);
                sub_458210(&g_menuState.collection.unk_73f, TWEEN_SLOW_OUT, 6, 6, 341, -682, 1);
                sub_458210(&g_menuState.collection.unk_740, TWEEN_SLOW_OUT, 6, 6, 455, 0, 1);
                sub_458210(&g_menuState.collection.unk_741, TWEEN_SLOW_OUT, 6, 6, 0, 455, 1);
            }
            else
            {
                if (g_menuState.collection.unk_74b - g_race.carCount == -1)
                {
                    for (i = owner->carStats[car].unk_0; i < player->carStats[car].unk_0; i++)
                        sub_41ddc0(owner, car);
                }
                g_menuState.collection.unk_74a = 4;
                sub_458210(&g_menuState.collection.unk_73c, TWEEN_BOUNCE, 18, 0, 0, 0, 1);
                sub_458210(&g_menuState.collection.unk_745, TWEEN_LINEAR, 6, 12, -682, -341, 1);
                sub_458210(&g_menuState.collection.unk_746, TWEEN_LINEAR, 6, 12, 0, 0, 1);
                sub_458210(&g_menuState.collection.unk_747, TWEEN_LINEAR, 6, 12, 455, 227, 1);
                sub_458210(&g_menuState.collection.unk_742, TWEEN_SLOW_IN, 12, 6, -125, 200, 1);
                sub_458210(&g_menuState.collection.unk_743, TWEEN_SLOW_IN, 6, 6, 100, -175, 1);
                sub_458210(&g_menuState.collection.unk_744, TWEEN_SLOW_IN, 12, 6, 512, 750, 1);
                sub_415460();
            }
            if (g_menuState.collection.unk_74b - g_race.carCount == -1)
                memset(&player->carStats[car], 0, sizeof(player->carStats[car]));
        }
        break;
    case 4:
        if (!sub_458010(g_menuState.collection.unk_743))
        {
            g_menuState.collection.unk_74a = 5;
            sub_458210(&g_menuState.collection.unk_743, TWEEN_SLOW_OUT, 5, 1, -175, 100, 1);
            sub_458210(&g_menuState.collection.unk_6e0, TWEEN_SLOW_OUT, 12, 0, 0, 160, 1);
        }
        break;
    case 5:
        if (!sub_458010(g_menuState.collection.unk_73c))
            sub_419a60();
        break;
    case 6:
        if (!sub_458010(g_menuState.collection.unk_73e) &&
            !sub_458010(g_menuState.collection.unk_73f) &&
            !sub_458010(g_menuState.collection.unk_740) &&
            !sub_458010(g_menuState.collection.unk_741))
        {
            sub_41d070(0x23, 0, 0, 0x7f, 0);
            g_menuState.collection.unk_74a = 7;
            g_menuState.collection.unk_748 = 16;
        }
        break;
    case 7:
        if (g_menuState.collection.unk_748 > 0)
        {
            g_menuState.collection.unk_748--;
        }
        else
        {
            sub_458210(&g_menuState.collection.unk_73e, TWEEN_SLOW_OUT, 12, 0, -475, -1275, 1);
            sub_458210(&g_menuState.collection.unk_742, TWEEN_SLOW_OUT, 12, 0, -125, -925, 1);
            sub_458210(&g_menuState.collection.unk_743, TWEEN_SLOW_OUT, 12, 0, 100, 100, 1);
            sub_458210(&g_menuState.collection.unk_744, TWEEN_SLOW_OUT, 12, 0, 512, 512, 1);
            sub_458210(&g_menuState.collection.unk_6e0, TWEEN_SLOW_OUT, 12, 0, 0, 160, 1);
            g_menuState.collection.unk_74a = 8;
        }
        break;
    case 8:
        if (!sub_458010(g_menuState.collection.unk_73e))
            sub_419a60();
        break;
    case 9:
        if (!sub_458010(g_menuState.collection.unk_73c))
        {
            g_menuState.collection.unk_74a = 10;
            sub_43cad0();
            sub_417220();
            sub_415a60(3);
            sub_458210(&g_menuState.common.unk_1a6c, TWEEN_SLOW_IN, 12, 75, 320, 0, 1);
            sub_458210(&g_menuState.common.unk_1a6d, TWEEN_SLOW_IN, 12, 0, -220, 64, 1);
            memcpy(g_levelData.palette, g_levelData.epal[9], 0x3d4);
            g_58f868 = 1;
        }
        break;
    }
    switch (g_menuState.collection.unk_74a)
    {
    case 0:
    case 9:
    case 10:
        sub_418680(screen, x);
        break;
    }
    sprintf(g_menuState.common.text, "%s'S COLLECTION", sub_4097e0(0));
    sub_40cca0(&g_menuState.challenge.unk_280, y, 0);
    sub_40cda0(g_menuState.common.text, &g_menuState.challenge.unk_280, 0xf4);
    switch (g_menuState.collection.unk_74a)
    {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        switch (g_menuState.collection.unk_74a)
        {
        case 3:
            g_menuState.collection.unk_6e2[g_menuState.collection.unk_74b].vy =
                sub_458060(g_menuState.collection.unk_743);
            break;
        case 4:
        case 5:
            g_menuState.collection.unk_702[g_menuState.collection.unk_74b].vx =
                sub_458060(g_menuState.collection.unk_745);
            g_menuState.collection.unk_702[g_menuState.collection.unk_74b].vy =
                sub_458060(g_menuState.collection.unk_746);
            g_menuState.collection.unk_702[g_menuState.collection.unk_74b].vz =
                sub_458060(g_menuState.collection.unk_747);
        case 8:
            g_menuState.collection.unk_6e2[g_menuState.collection.unk_74b].vx =
                sub_458060(g_menuState.collection.unk_742);
            g_menuState.collection.unk_6e2[g_menuState.collection.unk_74b].vy =
                sub_458060(g_menuState.collection.unk_743);
            g_menuState.collection.unk_6e2[g_menuState.collection.unk_74b].vz =
                sub_458060(g_menuState.collection.unk_744);
            break;
        }
        sub_40cca0(&g_menuState.collection.unk_6bc, 0, sub_458060(g_menuState.collection.unk_6e0));
        sub_40cda0(sub_4097e0(g_menuState.collection.unk_74b), &g_menuState.collection.unk_6bc,
                   0xf4);
        sub_41c850(g_menuState.collection.unk_724[g_menuState.collection.unk_74b],
                   &g_menuState.collection.unk_6e2[g_menuState.collection.unk_74b],
                   &g_menuState.collection.unk_702[g_menuState.collection.unk_74b]);
        sub_41c710(&g_4cdcb0[g_menuState.collection.unk_724[g_menuState.collection.unk_74b]],
                   &g_menuState.common.camera);
        break;
    }
    switch (g_menuState.collection.unk_74a)
    {
    case 6:
    case 7:
    case 8:
    {
        SVECTOR position;
        SVECTOR rotation;

        rotation.vx = sub_458060(g_menuState.collection.unk_73f);
        rotation.vy = sub_458060(g_menuState.collection.unk_740);
        rotation.vz = sub_458060(g_menuState.collection.unk_741);
        position.vz = 512;
        if (g_menuState.collection.unk_74a == 8)
        {
            position.vx = sub_458060(g_menuState.collection.unk_73e);
            position.vy = 250;
        }
        else
        {
            position.vx = -475;
            position.vy = sub_458060(g_menuState.collection.unk_73e);
        }
        sub_41c850(g_menuState.collection.unk_734, &position, &rotation);
        sub_41c710(&g_4cdcb0[g_menuState.collection.unk_734], &g_menuState.common.camera);
        break;
    }
    }
    if (g_menuState.collection.unk_74a != 10 && g_menuState.collection.unk_74a != 0)
    {
        SVECTOR position = {140, 30, 512};
        SVECTOR rotation = {182, -238, 0};

        switch (g_menuState.collection.unk_74a)
        {
        default:
            position.vx += sub_458060(g_menuState.collection.unk_73c);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            position.vy += sub_458060(g_menuState.collection.unk_73c);
            break;
        }
        sub_41c850(g_menuState.collection.unk_738, &position, &rotation);
        sub_419ad0(&g_4cdcb0[g_menuState.collection.unk_738], &g_menuState.common.camera);
    }
    if (sub_4192e0(0))
    {
        g_race.unk_dc = 1;
        sub_417350(12, 1, 0);
        sub_458210(&g_menuState.common.unk_1a6d, TWEEN_SLOW_OUT, 12, 0, 64, -220, 1);
        sub_458210(&g_menuState.collection.unk_73c, TWEEN_SLOW_OUT, 12, 0, 0, 700, 1);
        sub_458210(&g_menuState.collection.unk_73d, TWEEN_SLOW_OUT, 12, 0, 0, 4096, 1);
    }
}

/* The OK button (and EXIT), returns nonzero when the screen is finished with. */
/* Not matched yet: the original reloads g_menuState.challenge.unk_aeb twice inside the last test, and swaps esi and edi. */
// FUNCTION: 0x004192e0
s32 sub_4192e0(s32 withExit)
{
    s16 x = sub_458060(g_menuState.common.unk_1a6c);
    u16 buttons;
    u8 *state = &g_menuState.challenge.unk_aeb;

    sub_4323c0(&g_menuState.challenge.unk_1d4, 0, x);
    sub_4328f0(&g_menuState.challenge.unk_1d4, g_menuState.common.unk_1a92 == 0, 0x1800);
    sub_432560("OK", &g_menuState.challenge.unk_1d4, 0xf4);
    if (withExit)
    {
        sub_4323c0(&g_menuState.challenge.unk_194, 0, x);
        sub_4328f0(&g_menuState.challenge.unk_194, g_menuState.common.unk_1a92, 0x1800);
        sub_432560("EXIT", &g_menuState.challenge.unk_194, 0xf4);
    }
    if (!sub_458010(g_menuState.common.unk_1a6c))
    {
        if (withExit)
        {
            if (g_menuState.common.screen != 0 && g_menuState.common.screen != 1 &&
                g_menuState.common.screen != 2)
                return sub_417960();
        }
        else if (g_menuState.common.screen != 0 && g_menuState.common.screen != 1 &&
                 g_menuState.common.screen != 2)
        {
            buttons = sub_450eb0();
            if ((*state == 0 && (buttons & 0x140)) ||
                (*state != 0 && *state != 6))
            {
                if (*state == 0 && (buttons & 0x140))
                    sub_415420();
                return !sub_419410();
            }
            if (buttons & 0x140)
            {
                sub_415420();
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

/* Returns nonzero while the unlock notice is wanted or showing. */
// FUNCTION: 0x00419410
s32 sub_419410(void)
{
    s32 result;
    s32 ready = sub_414e60(&result);
    s32 busy = g_race.unk_17c || g_race.unk_180 || g_race.unk_178 || g_race.unk_174 || g_race.unk_184;
    s32 unlocked;

    if (!busy && g_game->mode == 0 && g_menuState.common.screen == 3 && ready)
    {
        switch (g_menuState.challenge.unk_aeb)
        {
        case 0:
            unlocked = 0;
            if (sub_45ccc0())
                sub_45cce0();
            switch (g_game->gameType)
            {
            case 0:
                if (sub_4199a0() || sub_4198e0() || sub_419790() || sub_419740())
                    unlocked = 1;
                break;
            case 1:
                if (sub_419870())
                    unlocked = 1;
                break;
            case 2:
                if (sub_419800() || sub_419580())
                    unlocked = 1;
                break;
            case 3:
                if (sub_419580())
                    unlocked = 1;
                break;
            }
            if (unlocked)
                sub_415670(0x13, 150);
            return unlocked;
        case 1:
        case 2:
        case 3:
        case 4:
            return 1;
        case 5:
            g_menuState.challenge.unk_aeb = 6;
            return 0;
        }
    }
    return 0;
}

/* A fast enough time unlocks a car. */
// FUNCTION: 0x00419580
s32 sub_419580(void)
{
    character_t *player =
        &g_game->characters[g_game->gameType == 3 ? (s8)g_game->unk_2988[0] : g_game->unk_2977];
    s32 best = g_game->unk_6b == 3 ? g_game->players[g_game->unk_72 * 4 + 9].unk_0
                                   : g_game->players[g_game->unk_72 * 4 + 8].unk_0;
    s32 time;
    s32 target;
    s32 i;

    if (g_game->unk_6b == 1)
    {
        time = g_game->players[0].unk_0;
        target = g_46c5e0[g_game->unk_72].unk_8[0];
    }
    else
    {
        time = g_game->players[0].unk_4;
        target = g_46c5e0[g_game->unk_72].unk_8[1];
    }
    if (time < best && time < 0x7fffffff)
    {
        for (i = 0; i < 6; i++)
        {
            if (g_46daf0[i] * target / 100 > time)
            {
                sub_419690(player, g_46dae8[i]);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00419690
void sub_419690(character_t *player, s32 level)
{
    model_t *mesh;
    s32 i;

    g_menuState.challenge.unk_ae8 = sub_41e130(player, level);
    g_menuState.challenge.unk_ae9 = player->carStats[(s8)g_menuState.challenge.unk_ae8].unk_0;
    g_menuState.challenge.unk_aeb = 1;
    g_menuState.challenge.unk_aea = player->unk_a;
    sub_458210(&g_menuState.challenge.unk_aee, TWEEN_LINEAR, 12, 0, 0x3555, 0x444, 1);
    sub_415a60(0);
    sub_4557b0(10, 11);
    sub_404500((s8)g_menuState.challenge.unk_ae8);
    mesh = g_levelData.models[128];
    for (i = 0; i < mesh->vertexCount; i++)
    {
        mesh->vertices[i].vx <<= 2;
        mesh->vertices[i].vy <<= 2;
        mesh->vertices[i].vz <<= 2;
    }
}

// FUNCTION: 0x00419740
s32 sub_419740(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];

    if (!g_game->players[0].unk_9)
    {
        sub_419690(player, g_46db08[g_game->unk_2974]);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00419790
s32 sub_419790(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];

    if (sub_45c840(g_game->unk_2974) - g_game->unk_2975 == 1)
    {
        sub_419690(player, g_46db10[g_game->unk_2974]);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00419800
s32 sub_419800(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];

    if (sub_45c840(g_game->unk_2974) - g_game->unk_2975 == 1)
    {
        sub_419690(player, g_46db18[g_game->unk_2974]);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00419870
s32 sub_419870(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];

    if (sub_45c840(g_game->unk_2974) - g_game->unk_2975 == 1)
    {
        sub_419690(player, g_46db20[g_game->unk_2974]);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x004198e0
s32 sub_4198e0(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];
    s32 i;

    if (sub_45c840(g_game->unk_2974) - 1 > g_game->unk_2975)
        return 0;
    for (i = 0; i < sub_45c840(g_game->unk_2974); i++)
    {
        if (sub_45c9c0(player, g_game->unk_2974, i) >= 2)
            return 0;
    }
    sub_419690(player, g_46db28[g_game->unk_2974]);
    return 1;
}

// FUNCTION: 0x004199a0
s32 sub_4199a0(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];
    s32 i;

    if (sub_45c840(g_game->unk_2974) - 1 > g_game->unk_2975)
        return 0;
    for (i = 0; i < sub_45c840(g_game->unk_2974); i++)
    {
        if (sub_45c9c0(player, g_game->unk_2974, i) != 0)
            return 0;
    }
    sub_419690(player, g_46db30[g_game->unk_2974]);
    return 1;
}

/* Move on to the next player's collection, or leave. */
// FUNCTION: 0x00419a60
void sub_419a60(void)
{
    g_menuState.collection.unk_74b += g_race.carCount - 1;
    if (g_menuState.collection.unk_74b < g_game->playerCount)
    {
        g_menuState.collection.unk_74a = 2;
        return;
    }
    g_menuState.collection.unk_74a = 9;
    sub_415ef0();
    sub_458210(&g_menuState.common.unk_1a6e, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_458210(&g_menuState.collection.unk_73c, TWEEN_SLOW_OUT, 12, 0, 0, 700, 1);
}

/* The trophy car in the corner of the collection. */
// FUNCTION: 0x00419ad0
void sub_419ad0(worldObject_t *model, MATRIX *camera)
{
    struct
    {
        screenPoint_t screen;
        s32 flag;
    } result;
    SVECTOR v;

    SetGeomScreen(0x100);
    MulMatrix0(camera, &model->local, &model->world);
    SetTransMatrix(camera);
    SetRotMatrix(&g_4734f8);
    sub_4491c0(&model->pos, &g_5445a0, model->world.t);
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(camera);
    v.vx = model->world.t[0];
    v.vy = model->world.t[1];
    v.vz = model->world.t[2];
    sub_4491c0(&v, &g_5445a0, model->world.t);
    PushMatrix();
    SetRotMatrix(&model->world);
    SetTransMatrix(&model->world);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0;
    RotTransPers(&v, &g_5445a0, &result.screen.x, &result.flag);
    PopMatrix();
    sub_43c1b0(&g_levelData.images[1086], 1, result.screen.x - 390, result.screen.y - 279);
    sub_43c1b0(&g_levelData.images[1085], 0xfa, result.screen.x - 390, result.screen.y - 310);
    SetGeomScreen(0x200);
}
