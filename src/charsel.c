/* charsel.c -- choosing a character */

#include <stdio.h>
#include <string.h>

#include "loader.h"
#include "charsel.h"
#include "draw2d.h"
#include "game.h"
#include "memcard.h"
#include "menu.h"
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
    sub_4323f0(&g_charsel_51779c, &g_51763c, 0, 0x18, 0x50, 0x18);
    sub_4323f0(&g_charsel_51775c, &g_51763c, 0, 0x38, 0x50, 0x18);
    sub_40cd30(&g_charsel_5176b8, &g_517650, 1, 1, -0x9e, -0x14, 0x140, 0x18);
    sub_40cd30(&g_charsel_5176dc, &g_51763c, 1, 1, -0x9e, -0x28, 0x9c, 0x20);
    sub_40cd30(&g_517694, &g_517650, 1, 1, -0x9e, -0x18, 0x9c, 0x20);
    sub_40cd30(&g_charsel_517700, &g_517650, 1, 1, -0x9e, 8, 0x9c, 0x40);
    sub_40cd30(&g_charsel_517724, &g_51763c, 1, 1, -0x9e, 0x20, 0x9c, 0x40);
    sub_4557c0(5, 3);
    sub_458210(&g_charsel_51787c.scrollTween, 0, 1, 0, 0, 0, 0);
    sub_458210(&g_charsel_51787c.volumeTween, 0, 1, 0, 0x3fff, 0x3fff, 1);
    sub_458210(&g_charsel_51787c.fadeTween, 0, 1, 0, 0x80, 0x80, 1);
    sub_41d3b0(9, 0);
    g_charsel_5177dc[0] = 0;
    g_charsel_51787c.videoEntry = -1;
    g_charsel_51787c.unk_26 = 1;
    g_charsel_51787c.answer = 0;
    g_charsel_51787c.cursor = 0;
    if (g_game->mode == 3 && g_game->gameType == 8 || g_game->mode == 1 && g_game->gameType == 3 ||
        g_game->mode == 1 && g_game->gameType == 4)
        g_charsel_51787c.anyPad = 1;
    else
        g_charsel_51787c.anyPad = 0;
    g_charsel_51787c.padsDone = 0;
    sub_450f60(g_charsel_51787c.playerOfPad);
    g_charsel_517748 = g_levelData.images + g_levelData.groups->first[20];
    sub_455190("CHOOSE A\nCHARACTER", -1, 0);
    sub_43c700(0xa0, 0x78);
}

// FUNCTION: 0x0045f920
void sub_45f920(void)
{
    s32 i;

    g_game->unk_9d = 0;
    g_charsel_51787c.cursor = 0;
    g_charsel_51787c.state = 0;
    g_charsel_51787c.nextState = 2;
    sub_458210(&g_charsel_51787c.listTween, 1, 0xc, 0, -0x15e, 0, 1);
    sub_458210(&g_charsel_51787c.scrollTween, 0, 1, 0, 0, 0, 0);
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

    if (g_charsel_51787c.state != 7 && g_charsel_51787c.state != 6)
        ready = sub_4604a0();
    switch (g_charsel_51787c.state)
    {
    case 0:
    case 1:
        if (!sub_458010(g_charsel_51787c.listTween) && !sub_458010(g_charsel_51787c.scrollTween) && ready)
        {
            g_charsel_51787c.state = g_charsel_51787c.nextState;
            switch (g_charsel_51787c.nextState)
            {
            case 6:
                sub_42fbb0(1, 0);
                break;
            case 7:
                sub_42fbb0(0, g_4cd458[g_charsel_51787c.cursor]);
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
        g_charsel_51787c.state = 0xb;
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
                if (!g_charsel_51787c.anyPad)
                {
                    for (i = 0; i < 18; i++)
                        g_game->controllers[i] = g_charsel_51787c.playerOfPad[i];
                }
                if (sub_45ccc0())
                {
                    g_charsel_51787c.videoEntry = -1;
                    sub_45cce0();
                }
                sub_422550(g_game->playerCount);
                g_charsel_51787c.state = 3;
                done = !g_52008c;
            }
            if (g_5191cc)
            {
                if (sub_45ccc0())
                {
                    g_charsel_51787c.videoEntry = -1;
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
        if (sub_431d80(sub_409bb0(g_520090[g_charsel_51787c.chooser], 5)))
        {
            sub_40cd30(&g_charsel_5176b8, &g_51763c, 1, 1, -0x9e, 8, 0x9c, 0x20);
            sub_4323f0(&g_charsel_51779c, &g_51763c, -0x52, 0x38, 0x40, 0x18);
            sub_4323f0(&g_charsel_51775c, &g_51763c, -0x52, 0x58, 0x40, 0x18);
            g_charsel_51787c.answer = 0;
            g_charsel_51787c.state = 0;
            g_charsel_51787c.nextState = 5;
            sub_458210(&g_charsel_51787c.listTween, 2, 0xc, 0, -0xa0, 0, 1);
            sub_41d3b0(9, 0);
        }
        break;
    case 5:
        if (sub_460380())
        {
            if (g_charsel_51787c.answer)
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
            g_charsel_51787c.state = 3;
        break;
    case 8:
        sub_40cd30(&g_charsel_5176b8, &g_51763c, 1, 1, -0x9e, 8, 0x9c, 0x20);
        sub_4323f0(&g_charsel_51779c, &g_51763c, -0x52, 0x38, 0x40, 0x18);
        sub_4323f0(&g_charsel_51775c, &g_51763c, -0x52, 0x58, 0x40, 0x18);
        g_charsel_51787c.answer = 0;
        g_charsel_51787c.state = 0;
        g_charsel_51787c.nextState = 5;
        sub_458210(&g_charsel_51787c.listTween, 2, 0xc, 0, -0xa0, 0, 1);
        sub_41d3b0(9, 0);
        break;
    case 0xb:
        if (g_charsel_51787c.anyPad)
            buttons = sub_450eb0();
        else
            buttons = sub_450fa0(g_charsel_51787c.playerOfPad);
        if (buttons & 0x40)
        {
            sub_41d3b0(6, 0);
            sub_460ae0();
        }
        else if (buttons & 8)
        {
            sub_41d3b0(0, 0);
            g_charsel_5177dc[0] = 0;
            g_charsel_51787c.nextState = 9;
            g_charsel_51787c.state = 0;
            sub_458210(&g_charsel_51787c.scrollTween, 0, 6, 0, 0, -(g_charsel_517748[9].size.h / 2), 0);
            sub_458210(&g_charsel_51787c.listTween, 3, 6, 0, 0, -0xa0, 0);
            sub_458210(&g_charsel_51787c.volumeTween, 0, 8, 0, 0x3fff, 0, 1);
            sub_458210(&g_charsel_51787c.fadeTween, 0, 8, 0, 0x80, 0, 1);
        }
        else if (buttons & 4)
        {
            sub_41d3b0(0, 0);
            g_charsel_5177dc[0] = 0;
            g_charsel_51787c.nextState = 0xa;
            g_charsel_51787c.state = 0;
            sub_458210(&g_charsel_51787c.scrollTween, 0, 6, 0, 0, g_charsel_517748[9].size.h / 2, 0);
            sub_458210(&g_charsel_51787c.listTween, 3, 6, 0, 0, -0xa0, 0);
            sub_458210(&g_charsel_51787c.volumeTween, 0, 8, 0, 0x3fff, 0, 1);
            sub_458210(&g_charsel_51787c.fadeTween, 0, 8, 0, 0x80, 0, 1);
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
    switch (g_charsel_51787c.state)
    {
    case 9:
        if (g_charsel_51787c.cursor == count)
            g_charsel_51787c.cursor = 0;
        else
            g_charsel_51787c.cursor++;
        g_charsel_51787c.prevState = g_charsel_51787c.state;
        g_charsel_51787c.nextState = 0xb;
        g_charsel_51787c.state = 1;
        sub_458210(&g_charsel_51787c.scrollTween, 0, 6, 0, g_charsel_517748[9].size.h / 2, 0, 1);
        sub_458210(&g_charsel_51787c.listTween, 2, 6, 0, -0xa0, 0, 0);
        break;
    case 0xa:
        if (g_charsel_51787c.cursor == 0)
            g_charsel_51787c.cursor = count;
        else
            g_charsel_51787c.cursor--;
        g_charsel_51787c.prevState = g_charsel_51787c.state;
        g_charsel_51787c.nextState = 0xb;
        g_charsel_51787c.state = 1;
        sub_458210(&g_charsel_51787c.scrollTween, 0, 6, 0, -(g_charsel_517748[9].size.h / 2), 0, 1);
        sub_458210(&g_charsel_51787c.listTween, 2, 6, 0, -0xa0, 0, 0);
        break;
    }
    return done;
}

// FUNCTION: 0x00460380
s32 sub_460380(void)
{
    s32 held;
    u16 buttons;

    if (g_charsel_51787c.anyPad)
        held = sub_450eb0();
    else
        held = g_520090[g_charsel_51787c.chooser];
    buttons = sub_409bb0(held, -1);
    if ((buttons & 4) && g_charsel_51787c.answer)
    {
        sub_41d3b0(0, 0);
        g_charsel_51787c.answer = 0;
    }
    if ((buttons & 8) && !g_charsel_51787c.answer)
    {
        sub_41d3b0(0, 0);
        g_charsel_51787c.answer = 1;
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
    s32 character = sub_45fae0(g_charsel_51787c.cursor);

    if (!sub_45ccc0() && character != 9)
    {
        sub_458210(&g_charsel_51787c.volumeTween, 0, 1, 0, 0x3fff, 0x3fff, 1);
        sub_458210(&g_charsel_51787c.fadeTween, 0, 1, 0, 0x80, 0x80, 1);
        sub_45ce60(character);
        g_47a660 = 0xfa;
        g_charsel_51787c.videoEntry = g_charsel_51787c.cursor;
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
    entry = g_charsel_51787c.cursor;
    y = sub_458060(g_charsel_51787c.scrollTween) - g_charsel_517748[9].size.h / 2;
    while (y > -0x78)
    {
        if (entry == 0)
            entry = count;
        else
            entry--;
        y -= g_charsel_517748[9].size.h;
    }
    while (y < 0x78)
    {
        sprite = g_charsel_517748 + sub_45fae0(entry);
        if (sub_45ccc0() && g_charsel_51787c.videoEntry == entry && sub_45ccd0())
            sub_43c1b0(g_levelData.images + g_levelData.groups->first[23], 0xfc, 0x16, g_charsel_51787c.listX + y + 4);
        else
            sub_43c1b0(sprite, 0xfc, 0x16, g_charsel_51787c.listX + y + 4);
        sub_43c1b0(&g_charsel_517748[9], 0xfe, 6, g_charsel_51787c.listX + y);
        y += g_charsel_517748[9].size.h;
        if (entry == count)
            entry = 0;
        else
            entry++;
    }
    character = sub_45fae0(g_charsel_51787c.cursor);
    if (state != 5)
    {
        switch (sub_45fb50(g_charsel_51787c.cursor))
        {
        case 0:
            p = &g_game->characters[g_game->unk_a7[g_charsel_51787c.cursor]];
            sprintf(g_4cd418, "%s%d\n%s%d\n%s%d", "CARS ", (u16)p->unk_36c, "RACES ",
                    (u16)p->unk_368, "WINS ", (u16)p->unk_36a);
            sub_40cda0(p->name, &g_517694, 0xfb);
            sub_40cda0(g_4cd418, &g_charsel_517724, 0xfb);
            break;
        case 1:
            sub_40cda0(g_47a640[character], &g_517694, 0xfb);
            break;
        case 2:
            sub_40cda0("LOAD CHARACTER", &g_517694, 0xfb);
            break;
        }
    }
    else
    {
        sub_4328f0(&g_charsel_51779c, g_charsel_51787c.answer == 0, 0x1800);
        sub_4328f0(&g_charsel_51775c, g_charsel_51787c.answer, 0x1800);
        sub_40cda0("SAVE CHARACTER?", &g_charsel_5176b8, 0xfb);
        sub_432560("NO", &g_charsel_51779c, 0xfd);
        sub_432560("YES", &g_charsel_51775c, 0xfd);
        if (g_game->unk_a7[g_charsel_51787c.cursor] & 0x80)
            sub_40cda0(g_game->characters[g_game->unk_9c - 1].name, &g_517694, 0xfb);
        else
            sub_40cda0(g_game->characters[g_game->unk_a7[g_charsel_51787c.cursor]].name, &g_517694, 0xfb);
    }
    if (g_51919c == 2 || g_game->gameType == 7)
    {
        sprintf(g_4cd418, "PLAYER %d OF %d", g_game->unk_9e + 1, g_game->playerCount);
        sub_40cda0(g_4cd418, &g_charsel_5176dc, 0xfb);
        sub_40cda0(g_charsel_5177dc, &g_charsel_517700, 0xfb);
    }
    return sub_4551e0();
}

// FUNCTION: 0x00460820
s32 sub_460820(void)
{
    s32 state;
    s32 phase;
    s16 x;

    if (g_charsel_51787c.state != 1 && g_charsel_51787c.state != 0)
    {
        state = g_charsel_51787c.state;
    }
    else
    {
        state = g_charsel_51787c.nextState;
        if (state == 3 || state >= 6 && state <= 7)
        {
            state = g_charsel_51787c.prevState == 5 ? 5 : 3;
            phase = g_charsel_51787c.prevState == 5 ? 7 : 3;
        }
        else
        {
            if (g_charsel_51787c.state == 1)
                state = g_charsel_51787c.prevState;
            phase = state;
        }
        switch (phase)
        {
        case 2:
        case 3:
        case 7:
            g_charsel_51787c.listX = sub_458060(g_charsel_51787c.listTween);
            if (sub_45fb50(g_charsel_51787c.cursor) == 2)
                x = 0x30 - g_charsel_51787c.listX;
            else
                x = -g_charsel_51787c.listX;
            sub_40cca0(&g_517694, 0, x);
            sub_40cca0(&g_charsel_517724, 0, -g_charsel_51787c.listX);
            sub_40cca0(&g_charsel_5176dc, 0, -g_charsel_51787c.listX);
            sub_40cca0(&g_charsel_5176b8, 0, -g_charsel_51787c.listX);
            sub_4323c0(&g_charsel_51775c, 0, -g_charsel_51787c.listX);
            sub_4323c0(&g_charsel_51779c, 0, -g_charsel_51787c.listX);
            break;
        case 5:
            x = sub_458060(g_charsel_51787c.listTween);
            sub_40cca0(&g_charsel_5176b8, x, 0);
            sub_4323c0(&g_charsel_51775c, x, 0);
            sub_4323c0(&g_charsel_51779c, x, 0);
            sub_40cca0(&g_517694, x, 0);
            sub_40cca0(&g_charsel_517724, x, 0);
            if (g_charsel_51787c.nextState == 3)
            {
                g_charsel_51787c.listX = x;
                sub_40cca0(&g_charsel_5176dc, x, 0);
            }
            break;
        default:
            x = sub_458060(g_charsel_51787c.listTween);
            if (sub_45fb50(g_charsel_51787c.cursor) == 2)
            {
                sub_40cca0(&g_517694, x, 0x30);
            }
            else
            {
                sub_40cca0(&g_517694, x, 0);
                sub_40cca0(&g_charsel_517724, x, 0);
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
        g_charsel_51787c.videoEntry = -1;
        sub_45cce0();
    }
    g_charsel_51787c.prevState = g_charsel_51787c.state;
    g_charsel_51787c.nextState = next;
    g_charsel_51787c.state = 1;
    sub_458210(&g_charsel_51787c.listTween, 3, 0xc, 0, 0, -0x15e, 1);
    sub_458210(&g_charsel_51787c.scrollTween, 0, 1, 0, 0, 0, 0);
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
    s32 type = sub_45fb50(g_charsel_51787c.cursor);
    s32 character = sub_45fae0(g_charsel_51787c.cursor);

    if (type == 2)
    {
        sub_460a40(6);
        sub_4557c0(6, 3);
        sub_41d3b0(0xa, 0);
        return;
    }
    g_charsel_51787c.chooser = sub_450f80(0x40);
    if (!g_charsel_51787c.anyPad && (g_charsel_51787c.padsDone & (1 << g_charsel_51787c.chooser)))
        return;
    if (type == 1)
    {
        if (g_game->unk_9c == 8)
        {
            strcpy(g_charsel_5177dc, "NO ROOM!!!\n\nREMOVE A\nCHARACTER");
            return;
        }
        g_game->players[g_game->unk_9e].character = g_game->unk_9c;
        g_game->unk_2988[g_game->unk_9e] = g_game->unk_9c;
        if (g_charsel_51787c.anyPad)
        {
            if (g_game->gameType == 8)
            {
                player = g_game->unk_9e;
                g_game->unk_2988[player] = g_game->players[player].character;
            }
        }
        else
            g_charsel_51787c.playerOfPad[g_charsel_51787c.chooser] = g_game->unk_9e;
        sub_460d80(character);
        g_charsel_51787c.padsDone |= 1 << g_charsel_51787c.chooser;
        sub_431c70();
        g_charsel_51787c.state = 4;
    }
    else
    {
        g_game->players[g_game->unk_9e].character = g_4cd458[g_charsel_51787c.cursor];
        g_game->unk_2988[g_game->unk_9e] = g_4cd458[g_charsel_51787c.cursor];
        if (g_charsel_51787c.anyPad)
        {
            if (g_game->gameType == 8)
            {
                player = g_game->unk_9e;
                g_game->unk_2988[player] = g_game->players[player].character;
            }
        }
        else
            g_charsel_51787c.playerOfPad[g_charsel_51787c.chooser] = g_game->unk_9e;
        g_charsel_51787c.padsDone |= 1 << g_charsel_51787c.chooser;
        if (g_game->characters[g_4cd458[g_charsel_51787c.cursor]].unk_b == 0 && g_51919c == 2)
        {
            g_charsel_51787c.prevState = g_charsel_51787c.state;
            g_charsel_51787c.state = 1;
            g_charsel_51787c.nextState = 8;
            sub_458210(&g_charsel_51787c.listTween, 3, 0xc, 0, 0, -0xa0, 1);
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
