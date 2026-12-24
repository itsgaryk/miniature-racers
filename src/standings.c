#include <stdlib.h>
#include <string.h>
#include "standings.h"
#include "comment.h"
#include "challenge.h"
#include "draw2d.h"
#include "game.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "menumodel.h"
#include "menustate.h"
#include "music.h"
#include "text.h"
#include "panel.h"
#include "sound.h"
#include "postrace.h"
#include "quad.h"
#include "racesetup.h"
#include "savefile.h"
#include "sprite.h"
#include "table.h"
#include "titlebar.h"
#include "tween.h"
#include "video.h"
#include "particles.h"

// GLOBAL: 0x00474210
u8 g_474210[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9 };

// GLOBAL: 0x00520088
s32 g_520088;
// GLOBAL: 0x0052008c
s32 g_52008c;
// GLOBAL: 0x00592e24
u8 g_592e24;

// GLOBAL: 0x0058fd20
image_t *g_58fd20;
// GLOBAL: 0x00592e25
u8 g_592e25;

// GLOBAL: 0x0051763c
font_t g_51763c;
// GLOBAL: 0x00517650
font_t g_517650;
// GLOBAL: 0x00517664
font_t g_517664;
// GLOBAL: 0x00517678
font_t g_517678;
// GLOBAL: 0x0051768c
image_t *g_51768c;
// GLOBAL: 0x00517690
s32 g_517690;
// GLOBAL: 0x0051919c
s32 g_51919c;
// GLOBAL: 0x005191a0
s32 g_5191a0;
// GLOBAL: 0x005191cc
s32 g_5191cc;
// GLOBAL: 0x00519b6c
menuMusic_t g_519b6c;
// GLOBAL: 0x0051b614
s32 g_51b614;
// GLOBAL: 0x0051b61c
s32 g_51b61c;

/* steps a 16-frame animation counter */
// FUNCTION: 0x00414c80
void sub_414c80(void)
{
    g_menuState.standings.frame++;
    if (g_menuState.standings.frame >= 16)
        g_menuState.standings.frame = 0;
}

// FUNCTION: 0x00414ca0
s32 sub_414ca0(void)
{ return g_menuState.standings.frame < 12; }

/* saves the sound settings (guess) and sets the race's own */
/* NON-MATCHING: the copy addresses both arrays from one pointer, with no relocation on the distance:
   the original has g_race and this memory in one variable. Exact when both are in one struct. */
// STUB: 0x00414cc0
void sub_414cc0(void)
{
    s32 i;

    for (i = 0; i < 9; i++)
        g_menuState.standings.settings.unk_18[0][i] = g_race.unk_3e8[0][i];
    g_menuState.standings.settings.unk_0[0] = g_race.unk_3d0;
    g_menuState.standings.settings.unk_0[1] = g_race.unk_3d8;
    g_menuState.standings.settings.unk_0[2] = g_race.unk_3e0;
    g_menuState.standings.settings.unk_c[0] = g_race.unk_3d4;
    g_menuState.standings.settings.unk_c[1] = g_race.unk_3dc;
    g_menuState.standings.settings.unk_c[2] = g_race.unk_3e4;
    g_menuState.standings.settings.unk_2a = g_race.unk_3fa;
    sub_427c60(2500, 2500, 2500);
    sub_427c80(2500, 2500, 2500);
    sub_427ca0(2500, 2500, 2500);
    sub_427cc0(100, 100, 100);
    g_race.unk_3d0 = -1;
    g_race.unk_3d4 = -1;
}

// FUNCTION: 0x00414d90
s32 sub_414d90(s32 mesh)
{
    SVECTOR position = { 0, 0, 0 };
    SVECTOR angle = { -512, 0, 0 };

    return sub_41c380(mesh, &position, &angle, 0, 0, 1);
}

/* puts the saved settings back */
/* NON-MATCHING: the copy addresses both arrays from one pointer, with no relocation on the distance:
   the original has g_race and this memory in one variable. Exact when both are in one struct. */
// STUB: 0x00414de0
void sub_414de0(void)
{
    s32 i;

    for (i = 0; i < 9; i++)
        g_race.unk_3e8[0][i] = g_menuState.standings.settings.unk_18[0][i];
    g_race.unk_3d0 = g_menuState.standings.settings.unk_0[0];
    g_race.unk_3d8 = g_menuState.standings.settings.unk_0[1];
    g_race.unk_3e0 = g_menuState.standings.settings.unk_0[2];
    g_race.unk_3d4 = g_menuState.standings.settings.unk_c[0];
    g_race.unk_3dc = g_menuState.standings.settings.unk_c[1];
    g_race.unk_3e4 = g_menuState.standings.settings.unk_c[2];
    g_race.unk_3fa = g_menuState.standings.settings.unk_2a;
}

/* says whether the result was good, and which place it was */
// FUNCTION: 0x00414e60
s32 sub_414e60(s32 *place)
{
    s32 i;
    s32 time;

    for (i = 0; g_race.carCount > i; i++)
    {
        if (!g_game->players[i].unk_9)
        {
            *place = g_game->players[i].unk_8 - 1;
            break;
        }
    }
    switch (g_game->gameType)
    {
    case 1: return *place == 0;
    case 2:
        time = sub_43cc70();
        *place = 0;
        if (g_game->unk_6b == 1)
            return g_game->players[0].unk_0 < time;
        return g_game->players[0].unk_4 < time;
    default:
        if (sub_45c840(g_game->unk_2974) - g_game->unk_2975 == 1)
            return *place == 0;
        return *place < 2;
    }
}

// FUNCTION: 0x00414f50
void sub_414f50(void)
{
    if (g_51b614)
        g_51b614 = 0;
}

/* sets up the screen graphics once */
// FUNCTION: 0x00414f70
void sub_414f70(void)
{
    if (!g_51b614)
    {
        if (!g_race.unk_130)
            sub_414fa0();
        sub_415040();
        g_51b614 = 1;
    }
}

/* picks g_46da48 from the game mode */
// FUNCTION: 0x00414fa0
void sub_414fa0(void)
{
    if (g_game->mode == 4)
    {
        g_46da48 = 1;
        return;
    }
    switch (g_game->gameType)
    {
    case 0:
    case 5:
    case 6:
    case 9:
    case 10: g_46da48 = 1; break;
    case 1:
    case 8: g_46da48 = 4; break;
    case 2:
    case 3:
    case 4: g_46da48 = 13; break;
    case 7: g_46da48 = 7; break;
    case 11: g_46da48 = 10; break;
    }
}

/* builds the textures of the screen shown between races and loads its palette */
// FUNCTION: 0x00415040
void sub_415040(void)
{
    u8 *dst;
    u8 *src;
    s32 mode;
    s32 i;

    if (g_game->unk_74)
        g_game->unk_74 = 0;
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[0]], &g_517664, g_474000, 4);
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[1]], &g_517650, g_474100, 1);
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[2]], &g_51763c, g_474188, 4);
    sub_4323e0(&g_levelData.images[g_levelData.groups->first[3]]);
    g_51768c = &g_levelData.images[g_levelData.groups->first[4]];
    sub_40cb80(&g_levelData.images[g_levelData.groups->first[5]], &g_517678, g_474210, 4);
    if (g_game->mode != 4)
    {
        mode = g_race.unk_130 ? 0 : g_game->gameType + 1;
        g_menuState.standings.background = &g_levelData.images[g_levelData.groups->first[7] + mode];
        src = g_levelData.bpal[mode];
        dst = (u8 *)&g_levelData.palette[245];
        for (i = 0; i < 40; i++)
            *dst++ = *src++ >> 1;
    }
    else
    {
        g_menuState.standings.background = &g_levelData.images[g_levelData.groups->first[22] + 328];
        src = g_levelData.bpal[13];
        dst = (u8 *)&g_levelData.palette[245];
        for (i = 0; i < 40; i++)
            *dst++ = *src++ >> 1;
    }
}

/* resets the scene's camera */
// FUNCTION: 0x004151b0
void sub_4151b0(s32 unused)
{
    SVECTOR rotation = { 0, 0, 0 };
    VECTOR translation = { 0, 0, 0 };

    sub_43c700(160, 120);
    SetGeomOffset(g_4734d8 / 2, g_4734dc / 2);
    RotMatrix(&rotation, &g_menuState.standings.matrix);
    TransMatrix(&g_menuState.standings.matrix, &translation);
}

/* tiles the background over the 320x240 screen */
// FUNCTION: 0x00415230
void sub_415230(image_t *image, s16 unused)
{
    s16 y;
    s16 x;

    for (y = -120; y < 120; y += image->size.h)
    {
        for (x = -160; x < 160; x += image->size.w)
            sub_43c1b0(image, 255, x, y);
    }
}

/* shows the title of the current game mode */
// FUNCTION: 0x00415280
void sub_415280(char *title, s32 buttons)
{
    s32 text;

    if (g_race.unk_130)
    {
        text = 39;
    }
    else switch (g_game->gameType)
    {
    case 0: text = 17; break;
    case 1: text = 18; break;
    case 2: text = 23; break;
    case 3: text = 24; break;
    case 4: text = 25; break;
    case 5: text = 21; break;
    case 6: text = 22; break;
    case 7: text = 19; break;
    case 8: text = 20; break;
    case 9:
        switch (g_game->playerCount)
        {
        case 4: text = 26; break;
        case 6: text = 27; break;
        case 8: text = 28; break;
        }
        break;
    case 10: text = 29; break;
    case 11: text = 30; break;
    default: text = 22; break;
    }
    sub_455190(title, text, buttons);
}

// FUNCTION: 0x00415400
void sub_415400(void)
{ sub_41d070(50, 0, 0, 100, 0); }

// FUNCTION: 0x00415420
void sub_415420(void)
{ sub_41d070(51, 0, 0, 100, 0); }

// FUNCTION: 0x00415440
void sub_415440(void)
{ sub_41d070(52, 0, 0, 100, 0); }

// FUNCTION: 0x00415460
void sub_415460(void)
{ sub_41d070(53, 0, 0, 100, 0); }

/* moves the winner of a knockout match on and picks the next match */
// FUNCTION: 0x00415480
void sub_415480(void)
{
    switch (g_game->unk_29a1)
    {
    case 0:
        g_game->unk_2998[g_game->unk_29a2] = g_game->players[0].character;
        g_game->unk_29a2++;
        if (g_game->unk_29a2 < 4)
        {
            while (g_game->unk_2990[g_game->unk_29a2 * 2] == 0x80)
            {
                g_game->unk_2998[g_game->unk_29a2] = g_game->unk_2990[g_game->unk_29a2 * 2 + 1];
                g_game->unk_29a2++;
            }
        }
        if (g_game->unk_29a2 == 4)
        {
            g_game->unk_29a2 = 0;
            g_game->unk_29a1 = 1;
        }
        break;
    case 1:
        g_game->unk_299c[g_game->unk_29a2] = g_game->players[0].character;
        g_game->unk_29a2++;
        if (g_game->unk_29a2 < 2)
        {
            while (g_game->unk_2998[g_game->unk_29a2 * 2] == 0x80)
            {
                g_game->unk_299c[g_game->unk_29a2] = g_game->unk_2998[g_game->unk_29a2 * 2 + 1];
                g_game->unk_29a2++;
            }
        }
        if (g_game->unk_29a2 == 2)
        {
            g_game->unk_29a2 = 0;
            g_game->unk_29a1 = 2;
        }
        break;
    case 2:
        g_game->unk_299e = g_game->players[0].character;
        g_game->unk_29a2 = 0;
        g_game->unk_29a1 = 3;
        break;
    }
}

// FUNCTION: 0x00415630
void sub_415630(s32 sound)
{ g_519b6c.wanted = sound; }

/* starts the queued music if it changed */
// FUNCTION: 0x00415640
void sub_415640(void)
{
    if (g_519b6c.playing != g_519b6c.wanted)
    {
        g_519b6c.playing = g_519b6c.wanted;
        if (g_519b6c.playing)
            sub_45eed0(g_519b6c.playing, 1);
    }
}

/* plays something now and restarts the music after a delay (guess) */
// FUNCTION: 0x00415670
void sub_415670(s32 sound, s32 delay)
{
    g_519b6c.delay = delay;
    if (sound)
        sub_45eed0(sound, 0);
}

// FUNCTION: 0x00415690
void sub_415690(void)
{
    if (g_519b6c.delay > 0 && --g_519b6c.delay == 0)
    {
        if (g_519b6c.playing)
            sub_45eed0(g_519b6c.playing, 1);
    }
}

/* decides what follows a finished race */
// FUNCTION: 0x004156c0
s32 sub_4156c0(void)
{
    s32 i;

    if (g_race.unk_130)
    {
        if (g_race.unk_dc)
        {
            g_game->unk_64 = -1;
            return 1;
        }
        g_51b610 = -1;
        g_game->unk_64++;
        if (g_game->unk_64 >= 5)
            g_race.unk_dc = 1;
        return 1;
    }
    if (g_game->gameType != 10 && (!g_race.unk_dc || g_game->gameType != 7))
    {
        if (g_race.unk_dc && g_race.unk_e8 && g_game->mode == 1 && g_game->unk_29a2 > 0)
        {
            g_game->players[0].unk_4 = NO_TIME;
            g_game->players[0].unk_0 = g_game->players[0].unk_4;
            g_race.unk_dc = 0;
        }
        sub_458410();
        sub_414f70();
        sub_4151b0(0);
        switch (g_game->gameType)
        {
        default:
            sub_458210(&g_menuState.standings.tweenTitle, 0, 12, 0, 0, 48, 1);
            sub_4557c0(5, 3);
            return sub_415980();
        case 3:
        case 4:
        case 11:
            g_game->unk_29a3 = g_game->mode != 0;
            if (!g_game->mode)
            {
                sub_458210(&g_menuState.standings.tweenTitle, 0, 12, 0, 0, 48, 1);
                sub_4557c0(5, 3);
                return sub_415980();
            }
            if (g_game->playerCount - g_game->unk_29a2 == 1)
            {
                *(standingsScreen_t *)g_spritePool = g_menuState.standings;
                return 2;
            }
            if (g_race.unk_dc)
            {
                sub_458210(&g_menuState.standings.tweenTitle, 0, 12, 0, 0, 48, 1);
                sub_4557c0(5, 3);
                g_game->unk_29a3 = 0;
                for (i = 0; i < g_game->playerCount; i++)
                {
                    g_game->players[i].unk_4 = NO_TIME;
                    g_game->players[i].unk_0 = g_game->players[i].unk_4;
                    g_game->players[i].character = g_game->unk_2988[i];
                }
                return sub_415980();
            }
            *(standingsScreen_t *)g_spritePool = g_menuState.standings;
            return 1;
        case 8:
            *(standingsScreen_t *)g_spritePool = g_menuState.standings;
            sub_43caa0();
            sub_415480();
            sub_43cb00();
            return g_game->unk_29a1 == 3 ? 3 : 1;
        }
    }
    return 1;
}

/* sets up the results screen */
// FUNCTION: 0x00415980
s32 sub_415980(void)
{
    sub_414cc0();
    if (g_race.unk_134)
    {
        sub_41b780();
        sub_4085f0();
    }
    if (!g_race.unk_dc)
        sub_415af0(1);
    g_menuState.standings.unk_1a90 = 0;
    g_menuState.standings.step = 0;
    g_menuState.standings.nextStep = g_race.unk_dc ? 11 : 3;
    g_menuState.standings.unk_1a60 = 0;
    g_menuState.standings.unk_1a92 = 1;
    g_menuState.standings.frame = 0;
    g_menuState.standings.unk_aec = 0;
    g_menuState.standings.unk_aeb = 0;
    g_menuState.standings.unk_ae8 = -1;
    sub_415a60(1);
    sub_458210(&g_menuState.standings.tweenLeft, 2, 12, 0, -320, 0, 1);
    sub_458210(&g_menuState.standings.tweenRight, 2, 12, 0, 320, 0, 1);
    sub_41b780();
    sub_416100();
    sub_415ef0();
    sub_45b890(&g_menuState.standings.unk_1418);
    return 0;
}

// FUNCTION: 0x00415a60
void sub_415a60(s32 state)
{
    g_menuState.standings.delay = 50;
    g_menuState.standings.unk_698 = state;
    sub_415aa0(state);
    if (g_menuState.standings.step == 3 && g_menuState.standings.unk_ae8 >= 0)
        g_menuState.standings.delay = -1;
}

/* picks the announcer's face (guess) */
// FUNCTION: 0x00415aa0
void sub_415aa0(s32 state)
{
    switch (state)
    {
    case 0: g_menuState.standings.delay = -1; break;
    case 1: g_menuState.standings.face = 7; break;
    case 3: g_menuState.standings.face = 15; break;
    case 4: g_menuState.standings.face = 24; break;
    }
}

/* updates the drivers' records and awards points */
// FUNCTION: 0x00415af0
void sub_415af0(s32 advance)
{
    s32 place;
    character_t *racer;
    s32 i;

    if (g_race.unk_134)
    {
        sub_43cba0();
        g_game->unk_2986 = g_game->players[0].character >> 1;
    }
    else
    {
        switch (g_game->gameType)
        {
        case 0:
        case 1:
            racer = &g_game->characters[g_game->unk_2977];
            sub_43caa0();
            if (sub_414e60(&place))
                sub_45ca40(racer, g_game->unk_2974, g_game->unk_2975, place);
            break;
        case 2:
        case 3:
        case 4:
        case 11:
            g_race.carCount = g_game->playerCount;
            sub_43c9e0();
            if (advance)
            {
                for (i = 0; i < g_race.carCount; i++)
                    g_game->players[i].unk_8 = i + 1;
            }
            if (g_game->gameType == 2)
            {
                racer = &g_game->characters[g_game->unk_2977];
                if (sub_414e60(&place))
                    sub_45ca40(racer, g_game->unk_2974, g_game->unk_2975, place);
            }
            break;
        case 5:
        case 6:
        case 7:
        case 9: sub_43caa0(); break;
        }
    }
    if (!advance)
        return;
    if (!g_race.unk_134)
    {
        if (!g_game->mode && g_race.unk_e8)
        {
            if (sub_43cc70() > (g_game->unk_6b == 1 ? g_game->players[0].unk_0
                                                    : g_game->players[0].unk_4))
                g_game->characters[g_game->players[0].character].unk_36a++;
        }
        else if (g_game->playerCount > g_game->players[0].unk_9)
        {
            g_game->characters[g_game->players[0].character].unk_36a++;
        }
        for (i = 0; i < g_race.carCount; i++)
        {
            if (g_game->playerCount > g_game->players[i].unk_9)
                g_game->characters[g_game->players[i].character].unk_368++;
        }
    }
    memset(g_menuState.standings.points, 0, sizeof(g_menuState.standings.points));
    if (g_race.unk_134)
    {
        if (g_game->gameType == 6)
        {
            g_menuState.standings.points[0] = 1;
            return;
        }
        for (i = 0; i < g_race.carCount / 2; i++)
            g_menuState.standings.points[i] = sub_415e80(i);
    }
    else
    {
        switch (g_game->gameType)
        {
        case 3:
        case 5:
            for (i = 0; i < g_game->playerCount; i++)
                g_menuState.standings.points[i] = sub_415e10(i);
            break;
        default: g_menuState.standings.points[0] = 1; break;
        }
    }
}

/* unk_299eship points of a standings line */
// FUNCTION: 0x00415e10
s32 sub_415e10(s32 entry)
{
    s32 rank = g_game->players[entry].unk_8;
    s32 points = 0;

    switch (g_game->playerCount)
    {
    default:
        switch (rank)
        {
        case 1: points = 30; break;
        case 2: points = 20; break;
        case 3: points = 10; break;
        }
        break;
    case 2:
        if (rank == 1)
            points = 30;
        break;
        break;
    case 3:
        switch (rank)
        {
        case 1: points = 30; break;
        case 2: points = 15; break;
        }
        break;
    }
    return points;
}

/* unk_299eship points of a team */
// FUNCTION: 0x00415e80
s32 sub_415e80(s32 team)
{
    s32 rank = g_game->players[team * 2].unk_8;
    s32 points = 0;

    switch (g_game->playerCount)
    {
    default:
        switch (rank)
        {
        case 1: points = 30; break;
        case 2: points = 20; break;
        case 3: points = 10; break;
        }
        break;
    case 4:
        if (rank == 1)
            points = 30;
        break;
        break;
    case 6:
        switch (rank)
        {
        case 1: points = 30; break;
        case 2: points = 15; break;
        }
        break;
    }
    return points;
}

/* works out the announcer's reaction without changing the standings */
// FUNCTION: 0x00415ef0
void sub_415ef0(void)
{
    player_t *saved;
    s32 best;
    s32 time;
    s32 face;

    /* BUG: copies 64 starters; there are 8, so the first records go with them */
    saved = (player_t *)malloc(STANDINGS_ENTRIES * sizeof(player_t));
    memcpy(saved, g_game->players, STANDINGS_ENTRIES * sizeof(player_t));
    if (g_race.unk_134)
    {
        g_menuState.standings.face = 3;
    }
    else
    {
        switch (g_menuState.standings.nextStep)
        {
        case 3:
            sub_415af0(0);
            if (!g_game->mode && g_race.unk_e8 && !sub_416030(&best, &time))
                sub_415aa0(3);
            else
                sub_415aa0(1);
            break;
        case 5:
            sub_4160b0();
            sub_415aa0(1);
            break;
        case 7:
            sub_43cad0();
            sub_415aa0(3);
            break;
        case 8:
            sub_43cb00();
            sub_415aa0(3);
            break;
        case 9:
            switch (g_game->gameType)
            {
            case 0:
            case 1:
            case 2: sub_43cb00(); break;
            }
            sub_415aa0(1);
            break;
        }
    }
    face = sub_409870(0);
    memcpy(g_game->players, saved, STANDINGS_ENTRIES * sizeof(player_t));
    free(saved);
    g_menuState.standings.faceImage =
        &g_menuState.standings.faces[g_menuState.standings.face + face];
    g_menuState.standings.unk_656 = 1;
}

/* says whether the race just run beat the best time */
// FUNCTION: 0x00416030
s32 sub_416030(s32 *best, s32 *time)
{
    *time = sub_43cc70();
    switch (g_game->gameType)
    {
    case 2:
        *best = g_game->unk_6b == 1 ? g_game->players[0].unk_0 : g_game->players[0].unk_4;
        break;
    case 11:
        *best = g_game->unk_6b == 1 ? g_game->players[0].unk_0 : g_game->players[0].unk_4;
        break;
    default:
        *best = g_game->unk_6b == 1 ? g_game->players[0].unk_0 : g_game->players[0].unk_4;
        break;
    }
    return *time > *best;
}

// FUNCTION: 0x004160b0
void sub_4160b0(void)
{
    if (g_race.unk_134)
    {
        sub_43cb30();
        return;
    }
    switch (g_game->gameType)
    {
    case 3:
    case 5:
    case 9: sub_43ca70(); break;
    case 4:
    case 6: sub_43ca40(); break;
    }
}

/* lays out the results screen's text */
// FUNCTION: 0x00416100
void sub_416100(void)
{
    g_menuState.standings.faces = &g_levelData.images[g_levelData.groups->first[21]];
    switch (g_game->gameType)
    {
    case 1: sub_416350(); break;
    case 2:
    case 3:
    case 4:
    case 11:
        if (!g_game->mode)
            sub_4163b0();
        else
            sub_4162e0();
        break;
    case 7: sub_4162e0(); break;
    case 8: break;
    default: sub_4162e0(); break;
    }
    sub_4323f0(&g_menuState.standings.unk_194, &g_51763c, 64, 88, 48, 24);
    sub_4323f0(&g_menuState.standings.unk_1d4, &g_51763c, 120, 88, 48, 24);
    sub_40cd30(&g_menuState.standings.unk_25c, &g_517650, 1, 1, -128, 84, 128, 16);
    sub_40cd30(&g_menuState.standings.unk_280, &g_51763c, 2, 0, -160, -70, 304, 12);
    sub_40cd30(&g_menuState.standings.unk_2c8, &g_51763c, 1, 1, -128, 66, 128, 12);
    sub_40cd30(&g_menuState.standings.unk_2a4, &g_517650, 1, 1, 16, -64, 128, 128);
    if (g_game->gameType != 7)
        sub_416240();
}

/* places the 64 markers of a ring */
// FUNCTION: 0x00416240
void sub_416240(void)
{
    SVECTOR rotation = { 0, 0, 0 };
    SVECTOR point = { 0, 0, 0 };
    MATRIX matrix;
    s32 i;

    for (i = 0; i < 64; i++)
    {
        rotation.vz = i * 4096 / 64;
        point.vy = (i & 1 ? 8 : -8) * 4 + 540;
        RotMatrix(&rotation, &matrix);
        ApplyMatrixSV(&point, &matrix, &g_menuState.standings.u.ring[i]);
    }
}

/* the standings columns */
// FUNCTION: 0x004162e0
void sub_4162e0(void)
{
    s32 i;
    s16 y;

    for (i = 0; i < 8; i++)
    {
        y = i * 14 - 48;
        sub_40cd30(&g_menuState.standings.boxes[i], &g_51763c, 0, 1, 8, y, 32, 12);
        sub_40cd30(&g_menuState.standings.boxes[i + 8], &g_51763c, 0, 1, 40, y, 64, 12);
        sub_40cd30(&g_menuState.standings.boxes[i + 16], &g_51763c, 0, 1, 104, y, 64, 12);
    }
}

// FUNCTION: 0x00416350
void sub_416350(void)
{
    sub_40cd30(&g_menuState.standings.boxes[8], &g_517650, 1, 1, 0, -32, 128, 12);
    sub_40cd30(&g_menuState.standings.boxes[9], &g_51763c, 1, 1, 0, 16, 128, 12);
    sub_40cd30(&g_menuState.standings.boxes[17], &g_517650, 1, 1, 0, 32, 128, 16);
}

// FUNCTION: 0x004163b0
void sub_4163b0(void)
{
    sub_40cd30(&g_menuState.standings.boxes[8], &g_51763c, 1, 1, 0, -48, 128, 12);
    sub_40cd30(&g_menuState.standings.boxes[16], &g_517650, 1, 1, 0, -32, 128, 16);
    sub_40cd30(&g_menuState.standings.boxes[9], &g_51763c, 1, 1, 0, 16, 128, 12);
    sub_40cd30(&g_menuState.standings.boxes[17], &g_517650, 1, 1, 0, 32, 128, 16);
}

/* restarts the current match with no best time */
// FUNCTION: 0x00416430
s32 sub_416430(void)
{
    sub_458210(&g_menuState.standings.tweenTitle, 0, 1, 0, 48, 48, 0);
    g_game->unk_29a3 = 0;
    g_game->unk_29a4 = NO_TIME;
    g_game->unk_29a2 = 0;
    return sub_415980();
}

// FUNCTION: 0x00416480
s32 sub_416480(void)
{
    sub_458210(&g_menuState.standings.tweenTitle, 0, 1, 0, 48, 48, 0);
    sub_43caa0();
    return sub_415980();
}

/* one frame of the results screen; returns 1 when it is finished */
// FUNCTION: 0x004164a0
s32 sub_4164a0(void)
{
    sub_414c80();
    sub_415230(g_menuState.standings.background, sub_458060(g_menuState.standings.tweenTitle));
    g_592e25 = sub_417590();
    switch (g_menuState.standings.step)
    {
    case 0:
        if (g_592e25)
        {
            if (g_race.unk_dc)
            {
                sub_417350(11, 1, 1);
                sub_416780();
            }
            else if (g_game->gameType == 8)
            {
                sub_417560();
                sub_416780();
            }
            else
            {
                sub_417350(3, 1, 1);
                sub_416780();
            }
        }
        break;
    case 1:
        if (!sub_458010(g_menuState.standings.tweenLeft) &&
            !sub_458010(g_menuState.standings.tweenRight) && g_592e25)
            g_menuState.standings.step = g_menuState.standings.nextStep;
        break;
    case 2:
        if (!sub_458010(g_menuState.standings.tweenLeft) &&
            !sub_458010(g_menuState.standings.tweenRight) && g_592e25)
            sub_416780();
        break;
    }
    sub_415690();
    g_592e24 = sub_45b6c0(g_menuState.standings.unk_1a60);
    if (g_menuState.standings.u.other.unk_49 != 3)
        sub_4165e0();
    return g_menuState.standings.step == 12 && g_592e25 && !g_592e24;
}

/* runs the announcer: waits, speaks, and changes face */
// FUNCTION: 0x004165e0
void sub_4165e0(void)
{
    s16 line;
    u16 sample;

    if (sub_45ccc0())
    {
        if (sub_45ccd0())
            g_menuState.standings.unk_650 = &g_levelData.images[g_levelData.groups->first[23]];
    }
    else if (g_menuState.standings.delay > 0)
    {
        g_menuState.standings.delay--;
    }
    else if (g_menuState.standings.delay == 0 && g_menuState.standings.step != 1 &&
             g_menuState.standings.step != 2)
    {
        sample = sub_4166d0(&line);
        sub_45ce60(sample * 10 + sub_409870(0));
        g_51b61c = 1;
        g_menuState.standings.delay = -1;
    }
    if (g_51b61c && !sub_45ccc0())
    {
        g_51b61c = 0;
        switch (g_menuState.standings.unk_698)
        {
        case 1:
        case 2:
            g_menuState.standings.delay = sub_409b00() % 75 + 75;
            g_menuState.standings.unk_698 = 2;
            break;
        default: g_menuState.standings.delay = -1; break;
        }
    }
}
