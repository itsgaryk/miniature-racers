/*
 * The front end, the menus and the race: one frame of whichever mode the game is in.
 */

#include <string.h>

#include "car.h"
#include "carphys.h"
#include "carupdate.h"
#include "cheat.h"
#include "comm.h"
#include "comm_local.h"
#include "comment.h"
#include "course.h"
#include "ctrlsel.h"
#include "directx.h"
#include "draw2d.h"
#include "effect.h"
#include "frontend.h"
#include "game.h"
#include "gamemath.h"
#include "gamemode.h"
#include "geometry.h"
#include "ground.h"
#include "hud.h"
#include "inputrec.h"
#include "listscreen.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "menustate.h"
#include "music.h"
#include "netgame.h"
#include "netlobby.h"
#include "netmsg.h"
#include "netplayer.h"
#include "objectpool.h"
#include "option.h"
#include "overlay.h"
#include "panel.h"
#include "quad.h"
#include "race.h"
#include "racecamera.h"
#include "racecars.h"
#include "raceflow.h"
#include "racehud.h"
#include "racerecord.h"
#include "racesetup.h"
#include "raster.h"
#include "results.h"
#include "savefile.h"
#include "scene.h"
#include "shot.h"
#include "sndevent.h"
#include "sound.h"
#include "sprite.h"
#include "squarefx.h"
#include "standings.h"
#include "text.h"
#include "titlebar.h"
#include "trackcol.h"
#include "trackobj.h"
#include "ttresult.h"
#include "video.h"
#include "view.h"
#include "winmain.h"
#include "winner.h"
#include "particles.h"

// GLOBAL: 0x004734ec
s32 g_4734ec = 4;

// GLOBAL: 0x00471dd8
s32 g_471dd8 = -1;               /* time at which the race clock started, 0 before */
// GLOBAL: 0x00471ddc
s32 g_471ddc = 0;               /* which menu screen sub_4480a0 runs */
// GLOBAL: 0x00471de0
s32 g_471de0 = 1;
// GLOBAL: 0x00471de4
s32 g_471de4 = 2;               /* step within sub_447ef0 */
// GLOBAL: 0x00471de8
s32 g_471de8 = -1;
// GLOBAL: 0x00471dec
s32 g_471dec = 0;               /* the mode before the current one */
// GLOBAL: 0x00471df0
s32 g_471df0 = 2;               /* game ticks to run this frame */

// GLOBAL: 0x00544860
u8 g_544860[480][640];
// GLOBAL: 0x0058f860
s32 g_58f860;
// GLOBAL: 0x0058f884
s32 g_58f884;

// GLOBAL: 0x004cd980
s32 g_4cd980;

/* Sets the starting mode and the 640x480 screen. */
// FUNCTION: 0x004473c0
void sub_4473c0(void)
{
    g_4734ec = MODE_MENU;
    g_4734f0 = MODE_FRONTEND;
    g_4734d8 = 640;
    g_4734dc = 480;
    g_4734e0 = 320;
    g_4734e4 = 240;
}

/* Loads the front end and sets up its view. */
// FUNCTION: 0x00447400
void sub_447400(void)
{
    sub_45b8b0();
    g_levelData.number = 0x51;
    sub_413840();
    g_netActive = 0;
    SetGeomScreen(0x100);
    g_4734e8 = 0x100;
    SetGeomOffset(320, 240);
    if (g_4734c8)
    {
        sub_442340(0, 0, 0);
    }
    else
    {
        g_590e24 = 0;
    }
    sub_43bd80();
}

/* Starts the front end: its screen, its time limit and its animations. */
// FUNCTION: 0x00447470
void sub_447470(void)
{
    int i;
    image_t *frame;

    sub_43be20();
    sub_45eed0(0x10, 1);
    if (g_game->unk_74)
    {
        g_58f884 = g_58f864 + 30000;
        g_5171b0 = 0;
    }
    else if (g_game->unk_64)
    {
        sub_424660((s32)g_5171a0, 0xCB, 0x30);
        sub_424690(0x80, 0, 6);
        g_58f884 = g_58f864 + 10000;
        g_5171b0 = 4;
    }
    else
    {
        g_58f884 = g_58f864 + 30000;
        g_5171b0 = 2;
    }
    g_game->unk_64 = 0;
    sub_450af0();
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[0]], &g_517664, g_474000, (void *)4);
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[1]], &g_517650, g_474100, (void *)1);
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[2]], &g_51763c, g_474188, (void *)1);
    sub_4323e0(&g_levelData.images[g_levelData.groups->first[3]]);
    g_51768c = &g_levelData.images[g_levelData.groups->first[4]];
    if (g_game->unk_74)
    {
        for (i = 0; i < 8; i++)
        {
            sub_422710(i, 8);
        }
    }
    frame = &g_levelData.images[g_levelData.groups->first[15] + 8];
    for (i = 8; i; i--)
    {
        frame->size.h = 3;
        frame->v++;
        frame++;
    }
}

/* Loads the menus and takes the race settings from the game state. */
// FUNCTION: 0x00447600
void sub_447600(void)
{
    s8 *type;

    sub_45b8b0();
    g_levelData.number = 0x52;
    sub_413840();
    g_58f868 = 0;
    SetGeomOffset(320, 240);
    SetGeomScreen(0x200);
    if (g_4734c8)
    {
        sub_442340(0, 0, 0);
    }
    else
    {
        g_590e24 = 0;
    }
    sub_409400(0);
    sub_450ce0();
    sub_41d040();
    g_race.humanCount = g_game->playerCount;
    g_race.unk_100 = g_game->unk_6b;
    g_race.track = g_46c5b0[g_game->unk_72];
    g_race.unk_130 = g_game->unk_64 > 0;
    type = &g_game->gameType;
    switch (*type)
    {
    case 0:
    case 10:
        g_race.unk_e8 = 0;
        g_race.unk_e4 = 0;
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        g_race.unk_e8 = 0;
        g_race.unk_e4 = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 11:
        g_race.unk_e8 = 1;
        g_race.unk_e4 = 0;
        break;
    }
    if (g_game->mode == 2 || *type == 9)
    {
        g_race.unk_134 = 1;
    }
    else
    {
        g_race.unk_134 = 0;
    }
    sub_41db30();
}

// FUNCTION: 0x00447760
int sub_447760(void)
{ return g_race.unk_130; }

/* Sets the race view for the high or the low resolution. */
// FUNCTION: 0x00447770
void sub_447770(void)
{
    if (g_4734cc)
    {
        g_4734d8 = 640;
        g_4734dc = 480;
        g_4734e0 = 320;
        g_4734e4 = 240;
        g_4734e8 = 0x200;
        g_race.unk_1dc = 320;
        g_race.unk_1de = 240;
        SetGeomOffset(320, 240);
        SetGeomScreen(0x200);
    }
    else
    {
        g_4734d8 = 320;
        g_4734dc = 240;
        g_4734e0 = 160;
        g_4734e4 = 120;
        g_4734e8 = 0x100;
        g_race.unk_1dc = 320;
        g_race.unk_1de = 240;
        SetGeomScreen(0x100);
        SetGeomOffset(160, 120);
    }
    sub_420e50();
}

/* Loads the track and sets everything up for a race. */
// FUNCTION: 0x00447830
void sub_447830(void)
{
    sub_447770();
    g_levelData.number = g_race.track;
    sub_43c6d0();
    sub_413840();
    sub_43a350();
    sub_414c20();
    sub_4045c0();

    /* background colour by track group */
    if (g_4734c8)
    {
        if (g_race.track > 0 && g_race.track < 10)
        {
            sub_442340(168, 56, 0);
        }
        else if (g_race.track > 50 && g_race.track < 60)
        {
            sub_442340(217, 202, 170);
        }
        else if (g_race.track > 50 && g_race.track < 60)
        {
            /* never reached: the software branch below tests 70 to 80 here */
            sub_442340(180, 180, 180);
        }
        else
        {
            sub_442340(0, 0, 0);
        }
    }
    else
    {
        if (g_race.track > 0 && g_race.track < 10)
        {
            g_590e24 = sub_40c8d0(168, 56, 0);
        }
        else if (g_race.track > 50 && g_race.track < 60)
        {
            g_590e24 = sub_40c8d0(217, 202, 170);
        }
        else if (g_race.track > 70 && g_race.track < 80)
        {
            g_590e24 = sub_40c8d0(180, 180, 180);
        }
        else
        {
            g_590e24 = 0;
        }
    }

    sub_41d3f0();
    sub_413e70();
    sub_41c470();
    sub_403790(g_levelData.sheetData);
    sub_444bf0();
    sub_41b780();
    sub_4574d0(&g_race.camera);
    sub_4085f0();
    sub_420c90();
    sub_424700();
    sub_45d970();
    sub_455a10();
    SortSheets();
    sub_43f8a0();
    sub_404880();
    sub_41b780();
    sub_44b290();
    g_race.unk_10c = 0;
    g_race.unk_110 = 0;
    g_4734d4 = 0;
    g_471de0 = 0;
    g_race.unk_158 = g_race.unk_e4 == 1 ? g_race.carCount : g_race.humanCount;
    g_race.unk_150 = g_race.unk_158;
    g_race.unk_154 = g_race.humanCount;
    if (g_game->mode == 4)
    {
        sub_45bb80();
    }
    sub_401000();
    if (g_race.unk_e8)
    {
        g_race.carCount = 2;
    }
    if (g_game->mode == 4 && !g_netActive)
    {
        sub_4529a0();
    }
    else
    {
        sub_40e860();
    }
    sub_40cff0();
    sub_446ac0();
    sub_456450();
    if (g_race.unk_108)
    {
        sub_458480(g_race.track);
        sub_4043a0();
        sub_414c20();
    }
    sub_429010(g_race.track);
    sub_45f340(g_race.track);
    sub_424d80();
    if (g_race.unk_e8)
    {
        sub_41db70();
    }
    g_5200c4 = 1;
    g_race.unk_14e = 0;
    g_race.unk_11c = 0;
    g_race.unk_124 = 0;
    g_race.unk_128 = 0;
    g_race.unk_12c = 0;
    sub_429300(g_race.track);
    sub_42b260(g_race.track);
    sub_41f1e0();
    g_race.unk_10c = 0;
    g_471dd8 = 0;
}

/* Returns to the menus after a race and picks the screen that comes next. */
// FUNCTION: 0x00447b00
void sub_447b00(void)
{
    g_levelData.number = 0x52;
    sub_413840();
    g_4734d8 = 640;
    g_4734dc = 480;
    g_4734e0 = 320;
    g_4734e4 = 240;
    g_4734e8 = 0x200;
    SetGeomOffset(320, 240);
    SetGeomScreen(0x200);
    if (g_4734c8)
    {
        sub_442340(0, 0, 0);
    }
    else
    {
        g_590e24 = 0;
    }
    if (g_game->mode == 4)
    {
        g_4734f0 = MODE_MENU;
        sub_41e280();
        sub_408020(4);
        g_471ddc = 6;
        return;
    }
    switch (sub_4156c0())
    {
    case 1:
        if (g_race.unk_dc)
        {
            g_4734f0 = MODE_FRONTEND;
            sub_433ca0(1);
        }
        else if (sub_433ca0(1))
        {
            sub_439e50();
            g_471ddc = 0;
            g_4734f0 = MODE_MENU;
        }
        else
        {
            g_4734f0 = MODE_MENU;
            g_471ddc = 1;
            sub_434ac0();
        }
        break;
    case 2:
        g_4734f0 = MODE_MENU;
        g_471ddc = 3;
        sub_434ac0();
        break;
    case 3:
        g_4734f0 = MODE_MENU;
        g_471ddc = 4;
        sub_434ac0();
        break;
    }
}

/* Runs one frame of the game: changes mode if asked to, else runs the current mode. */
// FUNCTION: 0x00447c50
int sub_447c50(void)
{
    g_471dec = g_4734ec;
    if (g_4734f0 != g_4734ec)
    {
        g_4734ec = g_4734f0;
        switch (g_4734ec)
        {
        case MODE_FRONTEND:
            g_46cdf0 = 0;
            g_520080 = 0;
            sub_447400();
            sub_447470();
            g_471de4 = 0;
            return 122;
        case MODE_MENU:
            g_46cdf0 = 0;
            g_520080 = 1;
            if (g_471dec == MODE_FRONTEND)
            {
                sub_45ee90();
                sub_447600();
                if (g_game->mode == 4)
                {
                    g_471ddc = 5;
                    g_netActive = g_game->unk_89;
                    sub_404e50(1);
                    return 122;
                }
                g_471ddc = 0;
                sub_433ca0(1);
                sub_439e50();
                return 122;
            }
            sub_447b00();
            return 122;
        case MODE_RACE:
            g_46cdf0 = 1;
            sub_45ee90();
            sub_447830();
            if (g_game->mode == 4)
            {
                sub_408020(3);
            }
            g_520080 = 1;
            return g_4734cc ? 234 : 230;
        }
    }

    switch (g_4734f0)
    {
    case MODE_FRONTEND:
        sub_447ef0();
        if (g_4734f0 == MODE_FRONTEND_EXIT)
        {
            g_4734f0 = MODE_FRONTEND;
            return 2;
        }
        return 1;
    case MODE_MENU:
        sub_4480a0();
        if (g_58f868)
        {
            g_58f868 = 0;
            return 2;
        }
        return 1;
    case MODE_RACE:
        sub_4484d0();
        if (g_race.unk_10c)
        {
            if (g_game->mode == 4 && !g_netActive)
            {
                g_592df4 = 10000;
            }
            if (g_4734c8)
            {
                sub_442340(0, 0, 0);
            }
            else
            {
                g_590e24 = 0;
            }
            sub_444110();
            sub_45f020();
            sub_45cce0();
            sub_45f170();
            sub_429a80();
            sub_420c50();
            sub_41c800();
            sub_41d010();
            sub_40d260();
            if (g_race.unk_e8 && g_race.unk_110)
            {
                sub_41dda0();
            }
            g_4734f0 = MODE_MENU;
            sub_420c90();
            sub_448910();
            g_race.unk_460 = 0;
            sub_442a20();
            if (g_game->mode == 4 && g_race.unk_110)
            {
                g_4734ec = MODE_FRONTEND;
            }
            else
            {
                g_471ddc = 2;
                sub_408020(4);
                return g_4734cc ? 40 : 36;
            }
        }
        return 1;
    default: return 1;
    }
}

/* Runs one frame of the front end. */
// FUNCTION: 0x00447ef0
void sub_447ef0(void)
{
    int x;
    int y;
    unsigned char *image;
    unsigned char *screen;

    sub_43c6d0();
    g_471de0 = 1;
    switch (g_471de4)
    {
    case 0:
        sub_450fd0(0);
        g_520080 = 0;
        g_depthBias = 1000;
        sub_450230();
        g_471de8 = sub_43ae00();
        if (g_471de8 == -1)
        {
            g_471de8 = sub_43ae00();
        }
        sub_43c520(0);
        if (g_471de8 != -1)
        {
            g_471de4 = 1;
            sub_44fe00(g_471de8);
            if (!g_4734c8)
            {
                /* keep a copy of the screen, with its colours remapped */
                image = g_544860[0];
                screen = g_59d274;
                for (y = 0; y < 480; y++)
                {
                    memcpy(image, screen, 640);
                    for (x = 0; x < 640; x++)
                    {
                        image[x] = g_59e230[image[x]];
                    }
                    image += 640;
                    screen += g_8b6c24;
                }
            }
            else
            {
                sub_43c780((prim_t *)g_544860[0]);
            }
        }
        break;
    case 1:
        if (g_471de8 == 79 && g_517690 == 3)
        {
            sub_450fd0(g_game->gameType == 9);
        }
        else
        {
            sub_450fd0(0);
        }
        g_520080 = 1;
        if (!g_4734c8)
        {
            image = g_544860[0];
            screen = g_59d274;
            for (y = 0; y < 480; y++)
            {
                memcpy(screen, image, 640);
                image += 640;
                screen += g_8b6c24;
            }
        }
        else
        {
            sub_43c7e0((prim_t *)g_544860[0]);
        }
        if (sub_44fed0(g_471de4))
        {
            sub_44fef0(g_471de8);
            sub_43bcc0(g_471de8);
            g_471de4 = 0;
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    }
}

/* Runs one frame of the menus. */
// FUNCTION: 0x004480a0
void sub_4480a0(void)
{
    sub_43c6d0();
    g_471de0 = 1;
    sub_442a20();
    switch (g_471ddc)
    {
    case 0:
        if (g_game->mode == 4 && !g_netActive)
        {
            g_592df4 = 10000;
        }
        sub_450fd0(0);
        if (sub_43a2d0())
        {
            if (sub_43a2f0())
            {
                if (g_game->mode == 4)
                {
                    if (g_netActive)
                    {
                        sub_4233d0(g_race.track);
                    }
                    else
                    {
                        if (sub_4236d0() == -1)
                        {
                            sub_404d40(0);
                            g_471ddc = 5;
                            g_depthBias = 1000;
                            sub_43c520(0);
                            return;
                        }
                        g_592df4 = 5000;
                    }
                }
                else
                {
                    if (g_race.track > 40 && g_race.track < 50)
                    {
                        sub_413710(g_race.track - 41);
                    }
                    sub_4135d0(g_race.track);
                }
                g_471ddc = 10;
            }
            if (g_race.unk_dc)
            {
                g_4734f0 = MODE_FRONTEND;
            }
            else
            {
                g_471ddc = 1;
                sub_434ac0();
                sub_423000(500);
                sub_408020(2);
            }
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 1:
        sub_450fd0(g_game->gameType == 9);
        if (sub_437340())
        {
            sub_4390b0();
            g_471ddc = 0;
            g_4734f0 = MODE_RACE;
            g_46cdf0 = 1;
            return;
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 2:
        sub_450fd0(0);
        if (sub_4164a0())
        {
            sub_41b320();
            if (g_race.unk_dc)
            {
                g_4734f0 = MODE_FRONTEND;
            }
            else
            {
                g_471ddc = 0;
                if (sub_433ca0(1))
                {
                    sub_439e50();
                    g_58f868 = 1;
                }
                else
                {
                    memcpy(g_spritePool, &g_menuState.standings, sizeof(g_menuState.standings));
                    g_471ddc = 1;
                    sub_434ac0();
                }
            }
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 3:
        sub_450fd0(0);
        if (sub_437340())
        {
            sub_4390b0();
            sub_416430();
            g_471ddc = 2;
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 4:
        sub_450fd0(0);
        if (sub_437340())
        {
            sub_4390b0();
            sub_416480();
            g_471ddc = 2;
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 5:
        if (g_netActive || !g_592af0.hostId)
        {
            sub_450fd0(0);
        }
        if (sub_407920())
        {
            g_471dd8 = g_58f864;
            sub_407930();
            if (g_race.unk_dc)
            {
                if (g_592df0)
                {
                    sub_404d40(0);
                }
                else
                {
                    sub_404d40(1);
                }
            }
            else
            {
                sub_408020(1);
                if (!g_netActive)
                {
                    g_game->unk_72 = -1;
                    g_471ddc = 7;
                }
                else
                {
                    g_471ddc = 0;
                    sub_433ca0(1);
                    sub_439e50();
                    g_58f868 = 1;
                }
            }
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 6:
        sub_450fd0(0);
        if (sub_41ee90())
        {
            sub_41f160();
            if (g_race.unk_dc)
            {
                g_471ddc = 5;
                sub_404e50(0);
            }
            else
            {
                sub_408020(1);
                if (!g_netActive)
                {
                    g_game->unk_72 = -1;
                    g_471ddc = 7;
                }
                else
                {
                    g_471ddc = 0;
                    sub_433ca0(1);
                    sub_439e50();
                    g_58f868 = 1;
                }
            }
        }
        g_depthBias = 1000;
        sub_43c520(0);
        break;
    case 7:
        /* wait until the host has chosen a track */
        if (g_game->unk_72 != -1)
        {
            g_471ddc = 0;
            sub_433ca0(1);
            sub_439e50();
            g_58f868 = 1;
        }
        break;
    }
}

/* NON-MATCHING: one load (offsetX of the received view) is scheduled late */
/* Runs the race for as many ticks as the clock asks for, then draws it. */
// STUB: 0x004484d0
void sub_4484d0(void)
{
    int i;
    int ticks;
    MATRIX view;
    camera_t *camera;

    camera = &g_race.camera;
    if (!g_471dd8)
    {
        g_471dd8 = g_58f864;
        g_471df0 = g_58f860 = 2;
    }
    else
    {
        ticks = (g_58f864 - g_471dd8) / 20 - g_58f860;
        if (ticks > 0)
        {
            if (ticks == 1)
            {
                g_58f860 += 3;
                g_471df0 = 3;
            }
            else
            {
                g_58f860 += 4;
                g_471df0 = 4;
                if (ticks > 2)
                {
                    g_471dd8 = 0;
                }
            }
        }
        else
        {
            g_58f860 += 2;
            g_471df0 = 2;
        }
    }

    if (g_game->mode == 4 && !g_netActive)
    {
        sub_45bba0();
        if (!g_4cd980)
        {
            return;
        }
        g_471de0 = 1;
        g_544858 = 1;
        for (i = 0; i < g_471df0; i++)
        {
            sub_453460();
            sub_4247e0();
            sub_44b2f0();
            if (g_race.shake.active)
            {
                sub_41ccc0();
            }
            g_544858 = 0;
        }
        if (!g_game->unk_6e)
        {
            g_race.unk_c4 = g_592630.race.view;
            camera->view = g_race.unk_c4.pos;
            g_race.unk_1e4 = g_592630.race.offsetX;
            g_race.unk_1e6 = g_592630.race.offsetY;
        }
        else
        {
            if (g_543ae0[g_592df8].state.flags & 0x4000)
            {
                sub_45f420();
            }
            else
            {
                for (i = 0; i < g_471df0; i++)
                {
                    sub_454360(camera);
                    sub_457b00(camera);
                }
            }
            if (g_543ae0[g_592df8].state.weapon == 11)
            {
                /* i is a tick count here, not a car: a bug in the original */
                camera->targetZ = g_543ae0[i].state.unk_22;
            }
            sub_4575b0(camera);
            sub_4576c0(camera, &g_race.unk_c4);
        }
    }
    else
    {
        sub_43a390();
        sub_448ad0();
        if (!g_race.unk_11c)
        {
            if (g_4734d4 && !g_race.unk_130)
            {
                g_race.unk_11c = 1;
            }
            g_544858 = 1;
            for (i = 0; i < g_471df0; i++)
            {
                MoveSheets();
                sub_40f040();
                sub_411140();
                sub_45d9f0();
                sub_4247e0();
                sub_44b2f0();
                if (g_race.shake.active)
                {
                    sub_41ccc0();
                }
                sub_4102e0(camera);
                sub_457b00(camera);
                sub_420000();
                g_544858 = 0;
            }
        }
        else
        {
            sub_448b30();
        }
        sub_4575b0(camera);
        sub_4576c0(camera, &g_race.unk_c4);
    }

    if (g_race.unk_10c == 1)
    {
        sub_40af40();
        return;
    }
    if (!g_471de0)
    {
        return;
    }
    if (g_4734cc)
    {
        g_4734e8 = 0x200;
    }
    RotMatrix(&g_race.unk_c4.angle, &view);
    TransMatrix(&view, &g_race.unk_c4.pos);
    if (g_race.unk_1e4 || g_race.unk_1e6)
    {
        view.t[0] += g_race.unk_1e4;
        view.t[1] += g_race.unk_1e6;
    }
    sub_45f320();
    if (g_game->mode == 4 && !g_netActive)
    {
        sub_453ef0(&view);
    }
    else
    {
        sub_40d610(&view);
    }
    sub_44b060();
    sub_442a20();
    if (g_4734cc)
    {
        SetGeomScreen(0x100);
        g_4734e8 = 0x100;
    }
    if (g_4734c8)
    {
        sub_442a50();
    }
    sub_456120(&view);
    if (g_4734cc)
    {
        SetGeomScreen(0x200);
        g_4734e8 = 0x200;
    }
    sub_41ce70(&view);
    sub_43fa70(&view);
    sub_41c690(&view);
    if (g_4734c8)
    {
        sub_442aa0();
    }
    sub_404bf0(&view);
    g_depthBias = 1000;
    sub_408a30(&view);
    sub_4429f0(500);
    g_depthBias = 0;
}

/* Redraws the screen from outside the mode code. */
// FUNCTION: 0x004488f0
void sub_4488f0(void)
{
    if (g_4734f0 != MODE_RACE)
    {
        sub_43c520(1);
    }
    else
    {
        sub_41fbf0();
        sub_420db0();
    }
}

/* Copies each player's result from the race into the game state. */
// FUNCTION: 0x00448910
void sub_448910(void)
{
    car_t *player;
    int count;
    int i;

    count = g_race.unk_e8 ? 1 : g_race.carCount;
    for (i = 0; i < count; i++)
    {
        player = &g_cars[i];
        if (g_game->unk_6b == 1)
        {
            g_game->players[i].unk_0 = player->finishTime;
        }
        else
        {
            g_game->players[i].unk_4 = player->finishTime;
        }
        g_game->players[i].unk_8 = (u8)player->place;
    }
}
