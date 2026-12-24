/* charsel.c -- choosing a character */

#include <stdio.h>
#include <string.h>

#include "loader.h"
#include "charsel.h"
#include "draw2d.h"
#include "game.h"
#include "memcard.h"
#include "menu.h"
#include "menustate.h"
#include "option.h"
#include "panel.h"
#include "raster.h"
#include "sound.h"
#include "titlebar.h"
#include "trackmap.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "weapon.h"

// GLOBAL: 0x0047a640
char *g_47a640[8] = { "SPIDER", "JETHRO", "WALTER", "CHERRY", "DWAYNE", "JADE", "CHEN", "BONNIE" };
// GLOBAL: 0x0047a660
s32 g_47a660 = 0;

// GLOBAL: 0x004cd418
char g_4cd418[64];
// GLOBAL: 0x004cd458
u8 g_4cd458[516];
// GLOBAL: 0x00520090
u16 g_520090[18];

// FUNCTION: 0x0045f6b0
s32 sub_45f6b0(s32 character)
{
    s32 i;

    for (i = 0; i < g_game->unk_9e; i++)
        if (g_game->players[i].character == character)
            break;
    return i < g_game->unk_9e;
}

// FUNCTION: 0x0045f700
void sub_45f700(void)
{
    g_game->unk_9e = 0;
    sub_45f720();
}

// FUNCTION: 0x0045f720
void sub_45f720(void)
{
    sub_45f920();
    sub_4323f0(&g_menuPage.charsel.unk_108, &g_51763c, 0, 0x18, 0x50, 0x18);
    sub_4323f0(&g_menuPage.charsel.unk_c8, &g_51763c, 0, 0x38, 0x50, 0x18);
    sub_40cd30(&g_menuPage.charsel.unk_24, &g_517650, 1, 1, -0x9e, -0x14, 0x140, 0x18);
    sub_40cd30(&g_menuPage.charsel.unk_48, &g_51763c, 1, 1, -0x9e, -0x28, 0x9c, 0x20);
    sub_40cd30(&g_menuPage.common.unk_0, &g_517650, 1, 1, -0x9e, -0x18, 0x9c, 0x20);
    sub_40cd30(&g_menuPage.charsel.unk_6c, &g_517650, 1, 1, -0x9e, 8, 0x9c, 0x40);
    sub_40cd30(&g_menuPage.charsel.unk_90, &g_51763c, 1, 1, -0x9e, 0x20, 0x9c, 0x40);
    sub_4557c0(5, 3);
    sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 1, 0, 0, 0, 0);
    sub_458210(&g_menuPage.charsel.unk_1e8.volumeTween, 0, 1, 0, 0x3fff, 0x3fff, 1);
    sub_458210(&g_menuPage.charsel.unk_1e8.fadeTween, 0, 1, 0, 0x80, 0x80, 1);
    sub_41d3b0(9, 0);
    g_menuPage.charsel.unk_148[0] = 0;
    g_menuPage.charsel.unk_1e8.videoEntry = -1;
    g_menuPage.charsel.unk_1e8.unk_26 = 1;
    g_menuPage.charsel.unk_1e8.answer = 0;
    g_menuPage.charsel.unk_1e8.cursor = 0;
    if (g_game->mode == 3 && g_game->gameType == 8 || g_game->mode == 1 && g_game->gameType == 3 ||
        g_game->mode == 1 && g_game->gameType == 4)
        g_menuPage.charsel.unk_1e8.anyPad = 1;
    else
        g_menuPage.charsel.unk_1e8.anyPad = 0;
    g_menuPage.charsel.unk_1e8.padsDone = 0;
    sub_450f60(g_menuPage.charsel.unk_1e8.playerOfPad);
    g_menuPage.charsel.unk_b4 = g_levelData.images + g_levelData.groups->first[20];
    sub_455190("CHOOSE A\nCHARACTER", -1, 0);
    sub_43c700(0xa0, 0x78);
}

// FUNCTION: 0x0045f920
void sub_45f920(void)
{
    s32 i;

    g_game->unk_9d = 0;
    g_menuPage.charsel.unk_1e8.cursor = 0;
    g_menuPage.charsel.unk_1e8.state = 0;
    g_menuPage.charsel.unk_1e8.nextState = 2;
    sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 1, 0xc, 0, -0x15e, 0, 1);
    sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 1, 0, 0, 0, 0);
    sub_42f940();
    for (i = 0; i < g_game->unk_9c; i++)
    {
        if (!sub_45f6b0(i) && !sub_45fa40(i))
        {
            g_game->unk_a7[g_game->unk_9d] = i;
            g_4cd458[g_game->unk_9d++] = i;
        }
    }
    if (g_51919c == 2)
    {
        for (i = 0; i < 8; i++)
        {
            if (!sub_45fb80(i) && !sub_45fa90(i))
            {
                g_game->unk_a7[g_game->unk_9d] = i | 0x80;
                g_4cd458[g_game->unk_9d++] = i | 0x80;
            }
        }
    }
}

// FUNCTION: 0x0045fa40
s32 sub_45fa40(s32 player)
{
    character_t *p = &g_game->characters[player];

    if (g_51919c == 1 && (g_game->gameType == 0xb || g_game->gameType == 7))
    {
        if (g_game->gameType == 7 && p->unk_b == 0 || p->unk_36c == 0)
            return 1;
    }
    return 0;
}

// FUNCTION: 0x0045fa90
s32 sub_45fa90(s32 character)
{
    s32 i;

    for (i = 0; i < g_game->unk_9d; i++)
        if (sub_45fae0(i) == character)
            break;
    return i < g_game->unk_9d;
}

// FUNCTION: 0x0045fae0
s32 sub_45fae0(s32 entry)
{
    s32 type = sub_45fb50(entry);

    switch (type)
    {
    case 0:
        return (s8)g_game->characters[g_game->unk_a7[entry] & ~0x80].unk_a;
    case 1:
        return g_game->unk_a7[entry] & ~0x80;
    case 2:
        return 8;
    }
    return type;
}

/* 0: saved player, 1: new character, 2: end of the list */
// FUNCTION: 0x0045fb50
s32 sub_45fb50(s32 entry)
{
    if (g_game->unk_9d == entry)
        return 2;
    return (g_game->unk_a7[entry] & 0x80) != 0;
}

// FUNCTION: 0x0045fb80
s32 sub_45fb80(s32 character)
{
    s32 i;

    for (i = 0; i < g_game->unk_9c; i++)
        if ((s8)g_game->characters[i].unk_a == character)
            break;
    return i < g_game->unk_9c;
}

// FUNCTION: 0x0045fbc0
s32 sub_45fbc0(void)
{
    return sub_45fbd0();
}

// FUNCTION: 0x0045fbd0
s32 sub_45fbd0(void)
{
    u16 count = g_game->unk_9d;
    s32 done = 0;
    s32 ready = 1;
    u16 buttons;
    s16 i;

    if (g_menuPage.charsel.unk_1e8.state != 7 && g_menuPage.charsel.unk_1e8.state != 6)
        ready = sub_4604a0();
    switch (g_menuPage.charsel.unk_1e8.state)
    {
    case 0:
    case 1:
        if (!sub_458010(g_menuPage.charsel.unk_1e8.listTween) &&
            !sub_458010(g_menuPage.charsel.unk_1e8.scrollTween) && ready)
        {
            g_menuPage.charsel.unk_1e8.state = g_menuPage.charsel.unk_1e8.nextState;
            switch (g_menuPage.charsel.unk_1e8.nextState)
            {
            case 6:
                sub_42fbb0(1, 0);
                break;
            case 7:
                sub_42fbb0(0, g_4cd458[g_menuPage.charsel.unk_1e8.cursor]);
                break;
            case 0xb:
                sub_45cce0();
                g_47a660 = 2;
                break;
            }
        }
        break;
    case 2:
        sub_460420();
        g_menuPage.charsel.unk_1e8.state = 0xb;
        break;
    case 3:
        if (ready)
        {
            g_game->unk_9e++;
            sub_45f920();
            sub_455190("CHOOSE A\nCHARACTER", -1, 0);
            if (!g_5191cc && g_game->playerCount > g_game->unk_9e)
            {
                sub_4557c0(5, 3);
                sub_41d3b0(9, 0);
            }
            if (g_game->playerCount == g_game->unk_9e)
            {
                if (!g_menuPage.charsel.unk_1e8.anyPad)
                {
                    for (i = 0; i < 18; i++)
                        g_game->controllers[i] = g_menuPage.charsel.unk_1e8.playerOfPad[i];
                }
                if (sub_45ccc0())
                {
                    g_menuPage.charsel.unk_1e8.videoEntry = -1;
                    sub_45cce0();
                }
                sub_422550(g_game->playerCount);
                g_menuPage.charsel.unk_1e8.state = 3;
                done = !g_52008c;
            }
            if (g_5191cc)
            {
                if (sub_45ccc0())
                {
                    g_menuPage.charsel.unk_1e8.videoEntry = -1;
                    sub_45cce0();
                }
                done = 1;
            }
            else if (g_51919c == 0)
            {
                g_517690 = 6;
                sub_44fde0(g_517690);
            }
            else if (!g_52008c && g_game->playerCount == g_game->unk_9e)
            {
                if (g_51919c == 1)
                {
                    g_52008c = 0;
                    g_517690 = 4;
                }
                else if (g_game->gameType == 3)
                {
                    g_517690 = 0xc;
                }
                else if (g_game->gameType == 4)
                {
                    g_517690 = 8;
                }
                else
                {
                    return 1;
                }
                sub_44fde0(g_517690);
                return 0;
            }
        }
        break;
    case 4:
        if (sub_431d80(sub_409bb0(g_520090[g_menuPage.charsel.unk_1e8.chooser], 5)))
        {
            sub_40cd30(&g_menuPage.charsel.unk_24, &g_51763c, 1, 1, -0x9e, 8, 0x9c, 0x20);
            sub_4323f0(&g_menuPage.charsel.unk_108, &g_51763c, -0x52, 0x38, 0x40, 0x18);
            sub_4323f0(&g_menuPage.charsel.unk_c8, &g_51763c, -0x52, 0x58, 0x40, 0x18);
            g_menuPage.charsel.unk_1e8.answer = 0;
            g_menuPage.charsel.unk_1e8.state = 0;
            g_menuPage.charsel.unk_1e8.nextState = 5;
            sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 2, 0xc, 0, -0xa0, 0, 1);
            sub_41d3b0(9, 0);
        }
        break;
    case 5:
        if (sub_460380())
        {
            if (g_menuPage.charsel.unk_1e8.answer)
            {
                sub_4557c0(6, 3);
                sub_460a40(7);
            }
            else
            {
                if (g_game->playerCount - g_game->unk_9e == 1)
                    sub_4557c0(6, 3);
                sub_460a40(3);
            }
            sub_41d3b0(0xa, 0);
        }
        break;
    case 6:
        if (sub_42fe30())
        {
            sub_45f920();
            sub_455190("CHOOSE A\nCHARACTER", -1, 0);
            sub_4557c0(5, 3);
            sub_41d3b0(0xa, 0);
        }
        break;
    case 7:
        sub_42fe30();
        if (sub_42fe30())
            g_menuPage.charsel.unk_1e8.state = 3;
        break;
    case 8:
        sub_40cd30(&g_menuPage.charsel.unk_24, &g_51763c, 1, 1, -0x9e, 8, 0x9c, 0x20);
        sub_4323f0(&g_menuPage.charsel.unk_108, &g_51763c, -0x52, 0x38, 0x40, 0x18);
        sub_4323f0(&g_menuPage.charsel.unk_c8, &g_51763c, -0x52, 0x58, 0x40, 0x18);
        g_menuPage.charsel.unk_1e8.answer = 0;
        g_menuPage.charsel.unk_1e8.state = 0;
        g_menuPage.charsel.unk_1e8.nextState = 5;
        sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 2, 0xc, 0, -0xa0, 0, 1);
        sub_41d3b0(9, 0);
        break;
    case 0xb:
        if (g_menuPage.charsel.unk_1e8.anyPad)
            buttons = sub_450eb0();
        else
            buttons = sub_450fa0(g_menuPage.charsel.unk_1e8.playerOfPad);
        if (buttons & 0x40)
        {
            sub_41d3b0(6, 0);
            sub_460ae0();
        }
        else if (buttons & 8)
        {
            sub_41d3b0(0, 0);
            g_menuPage.charsel.unk_148[0] = 0;
            g_menuPage.charsel.unk_1e8.nextState = 9;
            g_menuPage.charsel.unk_1e8.state = 0;
            sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 6, 0, 0,
                       -(g_menuPage.charsel.unk_b4[9].size.h / 2), 0);
            sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 3, 6, 0, 0, -0xa0, 0);
            sub_458210(&g_menuPage.charsel.unk_1e8.volumeTween, 0, 8, 0, 0x3fff, 0, 1);
            sub_458210(&g_menuPage.charsel.unk_1e8.fadeTween, 0, 8, 0, 0x80, 0, 1);
        }
        else if (buttons & 4)
        {
            sub_41d3b0(0, 0);
            g_menuPage.charsel.unk_148[0] = 0;
            g_menuPage.charsel.unk_1e8.nextState = 0xa;
            g_menuPage.charsel.unk_1e8.state = 0;
            sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 6, 0, 0,
                       g_menuPage.charsel.unk_b4[9].size.h / 2, 0);
            sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 3, 6, 0, 0, -0xa0, 0);
            sub_458210(&g_menuPage.charsel.unk_1e8.volumeTween, 0, 8, 0, 0x3fff, 0, 1);
            sub_458210(&g_menuPage.charsel.unk_1e8.fadeTween, 0, 8, 0, 0x80, 0, 1);
        }
        else if (sub_450eb0() & 0x80)
        {
            sub_44ffb0();
            sub_460a40(3);
            sub_41d3b0(0xa, 0);
        }
        else if (!sub_45ccc0())
        {
            if (g_47a660 > 0)
                g_47a660--;
            else
                sub_460420();
        }
        break;
    }
    switch (g_menuPage.charsel.unk_1e8.state)
    {
    case 9:
        if (g_menuPage.charsel.unk_1e8.cursor == count)
            g_menuPage.charsel.unk_1e8.cursor = 0;
        else
            g_menuPage.charsel.unk_1e8.cursor++;
        g_menuPage.charsel.unk_1e8.prevState = g_menuPage.charsel.unk_1e8.state;
        g_menuPage.charsel.unk_1e8.nextState = 0xb;
        g_menuPage.charsel.unk_1e8.state = 1;
        sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 6, 0,
                   g_menuPage.charsel.unk_b4[9].size.h / 2, 0, 1);
        sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 2, 6, 0, -0xa0, 0, 0);
        break;
    case 0xa:
        if (g_menuPage.charsel.unk_1e8.cursor == 0)
            g_menuPage.charsel.unk_1e8.cursor = count;
        else
            g_menuPage.charsel.unk_1e8.cursor--;
        g_menuPage.charsel.unk_1e8.prevState = g_menuPage.charsel.unk_1e8.state;
        g_menuPage.charsel.unk_1e8.nextState = 0xb;
        g_menuPage.charsel.unk_1e8.state = 1;
        sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 6, 0,
                   -(g_menuPage.charsel.unk_b4[9].size.h / 2), 0, 1);
        sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 2, 6, 0, -0xa0, 0, 0);
        break;
    }
    return done;
}

// FUNCTION: 0x00460380
s32 sub_460380(void)
{
    s32 held;
    u16 buttons;

    if (g_menuPage.charsel.unk_1e8.anyPad)
        held = sub_450eb0();
    else
        held = g_520090[g_menuPage.charsel.unk_1e8.chooser];
    buttons = sub_409bb0(held, -1);
    if ((buttons & 4) && g_menuPage.charsel.unk_1e8.answer)
    {
        sub_41d3b0(0, 0);
        g_menuPage.charsel.unk_1e8.answer = 0;
    }
    if ((buttons & 8) && !g_menuPage.charsel.unk_1e8.answer)
    {
        sub_41d3b0(0, 0);
        g_menuPage.charsel.unk_1e8.answer = 1;
    }
    if (buttons & 0x140)
    {
        sub_41d3b0(6, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00460420
void sub_460420(void)
{
    s32 character = sub_45fae0(g_menuPage.charsel.unk_1e8.cursor);

    if (!sub_45ccc0() && character != 9)
    {
        sub_458210(&g_menuPage.charsel.unk_1e8.volumeTween, 0, 1, 0, 0x3fff, 0x3fff, 1);
        sub_458210(&g_menuPage.charsel.unk_1e8.fadeTween, 0, 1, 0, 0x80, 0x80, 1);
        sub_45ce60(character);
        g_47a660 = 0xfa;
        g_menuPage.charsel.unk_1e8.videoEntry = g_menuPage.charsel.unk_1e8.cursor;
    }
}

// FUNCTION: 0x004604a0
s32 sub_4604a0(void)
{
    u16 count = g_game->unk_9d;
    s32 entry;
    s32 y;
    s32 state;
    character_t *p;
    image_t *sprite;
    u8 character;

    state = sub_460820();
    entry = g_menuPage.charsel.unk_1e8.cursor;
    y = sub_458060(g_menuPage.charsel.unk_1e8.scrollTween) -
        g_menuPage.charsel.unk_b4[9].size.h / 2;
    while (y > -0x78)
    {
        if (entry == 0)
            entry = count;
        else
            entry--;
        y -= g_menuPage.charsel.unk_b4[9].size.h;
    }
    while (y < 0x78)
    {
        sprite = g_menuPage.charsel.unk_b4 + sub_45fae0(entry);
        if (sub_45ccc0() && g_menuPage.charsel.unk_1e8.videoEntry == entry && sub_45ccd0())
            sub_43c1b0(g_levelData.images + g_levelData.groups->first[23], 0xfc, 0x16,
                       g_menuPage.charsel.unk_1e8.listX + y + 4);
        else
            sub_43c1b0(sprite, 0xfc, 0x16, g_menuPage.charsel.unk_1e8.listX + y + 4);
        sub_43c1b0(&g_menuPage.charsel.unk_b4[9], 0xfe, 6, g_menuPage.charsel.unk_1e8.listX + y);
        y += g_menuPage.charsel.unk_b4[9].size.h;
        if (entry == count)
            entry = 0;
        else
            entry++;
    }
    character = sub_45fae0(g_menuPage.charsel.unk_1e8.cursor);
    if (state != 5)
    {
        switch (sub_45fb50(g_menuPage.charsel.unk_1e8.cursor))
        {
        case 0:
            p = &g_game->characters[g_game->unk_a7[g_menuPage.charsel.unk_1e8.cursor]];
            sprintf(g_4cd418, "%s%d\n%s%d\n%s%d", "CARS ", (u16)p->unk_36c, "RACES ",
                    (u16)p->unk_368, "WINS ", (u16)p->unk_36a);
            sub_40cda0(p->name, &g_menuPage.common.unk_0, 0xfb);
            sub_40cda0(g_4cd418, &g_menuPage.charsel.unk_90, 0xfb);
            break;
        case 1:
            sub_40cda0(g_47a640[character], &g_menuPage.common.unk_0, 0xfb);
            break;
        case 2:
            sub_40cda0("LOAD CHARACTER", &g_menuPage.common.unk_0, 0xfb);
            break;
        }
    }
    else
    {
        sub_4328f0(&g_menuPage.charsel.unk_108, g_menuPage.charsel.unk_1e8.answer == 0, 0x1800);
        sub_4328f0(&g_menuPage.charsel.unk_c8, g_menuPage.charsel.unk_1e8.answer, 0x1800);
        sub_40cda0("SAVE CHARACTER?", &g_menuPage.charsel.unk_24, 0xfb);
        sub_432560("NO", &g_menuPage.charsel.unk_108, 0xfd);
        sub_432560("YES", &g_menuPage.charsel.unk_c8, 0xfd);
        if (g_game->unk_a7[g_menuPage.charsel.unk_1e8.cursor] & 0x80)
            sub_40cda0(g_game->characters[g_game->unk_9c - 1].name, &g_menuPage.common.unk_0, 0xfb);
        else
            sub_40cda0(g_game->characters[g_game->unk_a7[g_menuPage.charsel.unk_1e8.cursor]].name,
                       &g_menuPage.common.unk_0, 0xfb);
    }
    if (g_51919c == 2 || g_game->gameType == 7)
    {
        sprintf(g_4cd418, "PLAYER %d OF %d", g_game->unk_9e + 1, g_game->playerCount);
        sub_40cda0(g_4cd418, &g_menuPage.charsel.unk_48, 0xfb);
        sub_40cda0(g_menuPage.charsel.unk_148, &g_menuPage.charsel.unk_6c, 0xfb);
    }
    return sub_4551e0();
}

// FUNCTION: 0x00460820
s32 sub_460820(void)
{
    s32 state;
    s32 phase;
    s16 x;

    if (g_menuPage.charsel.unk_1e8.state != 1 && g_menuPage.charsel.unk_1e8.state != 0)
    {
        state = g_menuPage.charsel.unk_1e8.state;
    }
    else
    {
        state = g_menuPage.charsel.unk_1e8.nextState;
        if (state == 3 || state >= 6 && state <= 7)
        {
            state = g_menuPage.charsel.unk_1e8.prevState == 5 ? 5 : 3;
            phase = g_menuPage.charsel.unk_1e8.prevState == 5 ? 7 : 3;
        }
        else
        {
            if (g_menuPage.charsel.unk_1e8.state == 1)
                state = g_menuPage.charsel.unk_1e8.prevState;
            phase = state;
        }
        switch (phase)
        {
        case 2:
        case 3:
        case 7:
            g_menuPage.charsel.unk_1e8.listX = sub_458060(g_menuPage.charsel.unk_1e8.listTween);
            if (sub_45fb50(g_menuPage.charsel.unk_1e8.cursor) == 2)
                x = 0x30 - g_menuPage.charsel.unk_1e8.listX;
            else
                x = -g_menuPage.charsel.unk_1e8.listX;
            sub_40cca0(&g_menuPage.common.unk_0, 0, x);
            sub_40cca0(&g_menuPage.charsel.unk_90, 0, -g_menuPage.charsel.unk_1e8.listX);
            sub_40cca0(&g_menuPage.charsel.unk_48, 0, -g_menuPage.charsel.unk_1e8.listX);
            sub_40cca0(&g_menuPage.charsel.unk_24, 0, -g_menuPage.charsel.unk_1e8.listX);
            sub_4323c0(&g_menuPage.charsel.unk_c8, 0, -g_menuPage.charsel.unk_1e8.listX);
            sub_4323c0(&g_menuPage.charsel.unk_108, 0, -g_menuPage.charsel.unk_1e8.listX);
            break;
        case 5:
            x = sub_458060(g_menuPage.charsel.unk_1e8.listTween);
            sub_40cca0(&g_menuPage.charsel.unk_24, x, 0);
            sub_4323c0(&g_menuPage.charsel.unk_c8, x, 0);
            sub_4323c0(&g_menuPage.charsel.unk_108, x, 0);
            sub_40cca0(&g_menuPage.common.unk_0, x, 0);
            sub_40cca0(&g_menuPage.charsel.unk_90, x, 0);
            if (g_menuPage.charsel.unk_1e8.nextState == 3)
            {
                g_menuPage.charsel.unk_1e8.listX = x;
                sub_40cca0(&g_menuPage.charsel.unk_48, x, 0);
            }
            break;
        default:
            x = sub_458060(g_menuPage.charsel.unk_1e8.listTween);
            if (sub_45fb50(g_menuPage.charsel.unk_1e8.cursor) == 2)
            {
                sub_40cca0(&g_menuPage.common.unk_0, x, 0x30);
            }
            else
            {
                sub_40cca0(&g_menuPage.common.unk_0, x, 0);
                sub_40cca0(&g_menuPage.charsel.unk_90, x, 0);
            }
            break;
        }
    }
    return state;
}

// FUNCTION: 0x00460a40
void sub_460a40(s32 next)
{
    if (sub_45ccc0())
    {
        g_menuPage.charsel.unk_1e8.videoEntry = -1;
        sub_45cce0();
    }
    g_menuPage.charsel.unk_1e8.prevState = g_menuPage.charsel.unk_1e8.state;
    g_menuPage.charsel.unk_1e8.nextState = next;
    g_menuPage.charsel.unk_1e8.state = 1;
    sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 3, 0xc, 0, 0, -0x15e, 1);
    sub_458210(&g_menuPage.charsel.unk_1e8.scrollTween, 0, 1, 0, 0, 0, 0);
    if (g_5191cc)
        sub_4557c0(6, 3);
    else if (next == 3)
    {
        sub_4557c0(6, 3);
        sub_41d3b0(0xa, 0);
    }
}

// FUNCTION: 0x00460ae0
void sub_460ae0(void)
{
    s32 player;
    s32 type = sub_45fb50(g_menuPage.charsel.unk_1e8.cursor);
    s32 character = sub_45fae0(g_menuPage.charsel.unk_1e8.cursor);

    if (type == 2)
    {
        sub_460a40(6);
        sub_4557c0(6, 3);
        sub_41d3b0(0xa, 0);
        return;
    }
    g_menuPage.charsel.unk_1e8.chooser = sub_450f80(0x40);
    if (!g_menuPage.charsel.unk_1e8.anyPad &&
        (g_menuPage.charsel.unk_1e8.padsDone & (1 << g_menuPage.charsel.unk_1e8.chooser)))
        return;
    if (type == 1)
    {
        if (g_game->unk_9c == 8)
        {
            strcpy(g_menuPage.charsel.unk_148, "NO ROOM!!!\n\nREMOVE A\nCHARACTER");
            return;
        }
        g_game->players[g_game->unk_9e].character = g_game->unk_9c;
        g_game->unk_2988[g_game->unk_9e] = g_game->unk_9c;
        if (g_menuPage.charsel.unk_1e8.anyPad)
        {
            if (g_game->gameType == 8)
            {
                player = g_game->unk_9e;
                g_game->unk_2988[player] = g_game->players[player].character;
            }
        }
        else
            g_menuPage.charsel.unk_1e8.playerOfPad[g_menuPage.charsel.unk_1e8.chooser] =
                g_game->unk_9e;
        sub_460d80(character);
        g_menuPage.charsel.unk_1e8.padsDone |= 1 << g_menuPage.charsel.unk_1e8.chooser;
        sub_431c70();
        g_menuPage.charsel.unk_1e8.state = 4;
    }
    else
    {
        g_game->players[g_game->unk_9e].character = g_4cd458[g_menuPage.charsel.unk_1e8.cursor];
        g_game->unk_2988[g_game->unk_9e] = g_4cd458[g_menuPage.charsel.unk_1e8.cursor];
        if (g_menuPage.charsel.unk_1e8.anyPad)
        {
            if (g_game->gameType == 8)
            {
                player = g_game->unk_9e;
                g_game->unk_2988[player] = g_game->players[player].character;
            }
        }
        else
            g_menuPage.charsel.unk_1e8.playerOfPad[g_menuPage.charsel.unk_1e8.chooser] =
                g_game->unk_9e;
        g_menuPage.charsel.unk_1e8.padsDone |= 1 << g_menuPage.charsel.unk_1e8.chooser;
        if (g_game->characters[g_4cd458[g_menuPage.charsel.unk_1e8.cursor]].unk_b == 0 &&
            g_51919c == 2)
        {
            g_menuPage.charsel.unk_1e8.prevState = g_menuPage.charsel.unk_1e8.state;
            g_menuPage.charsel.unk_1e8.state = 1;
            g_menuPage.charsel.unk_1e8.nextState = 8;
            sub_458210(&g_menuPage.charsel.unk_1e8.listTween, 3, 0xc, 0, 0, -0xa0, 1);
            sub_41d3b0(0xa, 0);
        }
        else
        {
            sub_460a40(3);
        }
    }
}

/* Adds a new player for the character and points the end of the list at it. */
// FUNCTION: 0x00460d80
void sub_460d80(s32 character)
{
    character_t *p = &g_game->characters[g_game->unk_9c];

    p->unk_a = character;
    p->unk_368 = 0;
    p->unk_36a = 0;
    p->unk_36c = 0;
    strcpy(p->name, g_47a640[character]);
    g_game->unk_9c++;
    g_4cd458[g_game->unk_9d] = g_game->unk_9c;
}
