/* netlobby.c -- the network game screens: connecting, the waiting room and the game setup */

#include <stdio.h>
#include <string.h>

#include "netlobby.h"
#include "challenge.h"
#include "chalresult.h"
#include "course.h"
#include "draw2d.h"
#include "game.h"
#include "loader.h"
#include "menu.h"
#include "menustate.h"
#include "netmsg.h"
#include "netname.h"
#include "option.h"
#include "panel.h"
#include "race.h"
#include "standings.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"

// GLOBAL: 0x0046c940
MessageHandler g_46c940[8] =
{ sub_408190, 0, 0, sub_408220, sub_408280, sub_4082d0, sub_408500, sub_408530 };
// GLOBAL: 0x0046c960
s32 g_46c960 = 0;
// GLOBAL: 0x0046e668
const GUID g_46e668 = { 0, 0, 0, { 0 } };

// GLOBAL: 0x008c08b0
char g_8c08b0[16];
// GLOBAL: 0x008c08c0
DPID g_8c08c0[MAX_NET_PLAYERS];
// GLOBAL: 0x008c08e0
GUID g_8c08e0;
// GLOBAL: 0x008c0ac0
s32 g_8c0ac0;
// GLOBAL: 0x008c0ac4
s32 g_8c0ac4;
// GLOBAL: 0x008c0ac8
s16 g_8c0ac8;
// GLOBAL: 0x008c0ad0
s32 g_8c0ad0;

// GLOBAL: 0x008c08f0
char g_8c08f0[56];
// GLOBAL: 0x008c0928
s8 g_8c0928[CHAT_LINES];
// GLOBAL: 0x008c0930
char g_8c0930[CHAT_LINES][50];
// GLOBAL: 0x008c0acc
s32 g_8c0acc;
// GLOBAL: 0x008c0ad4
s32 g_8c0ad4;

// FUNCTION: 0x00404e50
void sub_404e50(s32 join)
{
    s32 i;
    s16 y;

    g_race.unk_dc = 0;
    sub_458410();
    sub_414f70();
    sub_4151b0(0);
    sub_4557c0(5, 3);
    sub_415280("WAITING\nROOM", 0);
    sub_43c700(0xa0, 0x78);
    for (i = 0; i < 8; i++)
        g_levelData.images[g_levelData.groups->first[3] + 0xc0 + i].flags.all |= 0x100;
    if (!g_game->unk_9c)
    {
        g_game->unk_9c = 1;
        g_game->characters[0].unk_a = 8;
        strcpy(g_game->characters[0].name, g_475668);
    }
    if (join)
    {
        memset(g_8c08c0, 0, sizeof(g_8c08c0));
        g_591e30 = g_46c940;
        sub_422ae0(g_game->unk_6f);
    }
    g_8c0ac8 = 0;
    g_8c0acc = 0;
    sub_423000(0);
    sub_408020(0);
    memset(g_8c0930, 0, sizeof(g_8c0930));
    memset(g_8c0928, -1, sizeof(g_8c0928));
    memset(g_592a40, 0, sizeof(g_592a40));
    for (i = 0; i < 8; i++)
    {
        y = i * 12 - 13;
        sub_40cd30(&g_menuState.netlobby.unk_7c0[i], &g_51763c, 0, 0, -0x90, y, 0x60, 0xc);
        sub_40cd30(&g_menuState.netlobby.unk_7c0[i + 8], &g_51763c, 2, 0, -0x54, y, 0x14, 0xc);
    }
    sub_40cd30(&g_menuState.netlobby.unk_79c, &g_51763c, 0, 0, -0x9c, -0x25, 0x60, 0x80);
    sub_40cd30(&g_menuState.netlobby.unk_70c, &g_51763c, 2, 0, -0xa0, -0x47, 0x130, 0xc);
    sub_40cd30(&g_menuState.netlobby.unk_754, &g_51763c, 0, 0, -0x46, 8, 100, 0x1e);
    sub_40cd30(&g_menuState.netlobby.unk_778, &g_51763c, 0, 0, 0x32, 8, 100, 0x1e);
    sub_40cd30(&g_menuState.netlobby.unk_b20, &g_51763c, 0, 0, -0x32, 0x43, 200, 0xc);
    sub_40cd30(&g_menuState.netlobby.unk_730, &g_517650, 1, 1, -0xa0, -0x20, 0x140, 0x30);
    sub_40cd30(&g_menuState.netlobby.unk_b44, &g_517650, 1, 1, -0xa0, -0x40, 0x140, 0x80);
    for (i = 0; i < 8; i++)
    {
        y = 0x35 - i * 12;
        sub_40cd30(&g_menuState.netlobby.unk_a00[i], &g_51763c, 0, 0, -0x27, y, 200, 0xc);
    }
    sub_4323f0(&g_menuState.netlobby.unk_3c4, &g_51763c, -0x80, 0x65, 0x38, 0x18);
    sub_4323f0(&g_menuState.netlobby.unk_404, &g_51763c, -0x17, 0x65, 0x40, 0x18);
    sub_4323f0(&g_menuState.netlobby.unk_444, &g_51763c, 0x2d, 0x65, 0x40, 0x18);
    sub_4323f0(&g_menuState.netlobby.unk_484, &g_51763c, 0x71, 0x65, 0x40, 0x18);
    sub_4323f0(&g_menuState.netlobby.unk_344, &g_51763c, 0x14, 0x65, 0x18, 0x18);
    sub_4323f0(&g_menuState.netlobby.unk_384, &g_51763c, 0x84, 0x65, 0x18, 0x18);
    sub_4323f0(&g_menuState.netlobby.unk_304, &g_51763c, 0x4c, 0x65, 0x50, 0x18);
    sub_432320(&g_menuState.netlobby.unk_404, 0x40);
    sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
    if (g_netActive)
    {
        if (join)
        {
            g_menuState.netlobby.unk_b70 = 0x19;
            g_menuState.netlobby.unk_b68 = sub_407430;
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_709, 2, 12, 0, 0x140, 0, 1);
        }
        else
        {
            g_menuState.netlobby.unk_b70 = 0;
            g_menuState.netlobby.unk_b68 = sub_4060a0;
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
        }
        for (i = 0; i < 7; i++)
        {
            y = i * 18 - 58;
            sub_4323f0(&g_menuState.netlobby.unk_544[i], &g_51763c, 0, y, 0xa0, 0x10);
        }
        sub_4323f0(&g_menuState.netlobby.unk_4c4, &g_51763c, -0x36, 0x58, 0x58, 0x18);
        sub_4323f0(&g_menuState.netlobby.unk_504, &g_51763c, 0x36, 0x58, 0x58, 0x18);
        g_menuState.netlobby.unk_b80 = 0;
    }
    else
    {
        if (join)
        {
            sub_423f30();
            g_8c08e0 = g_46e668;
            sub_423e80();
            g_menuState.netlobby.unk_b70 = 4;
            g_menuState.netlobby.unk_b68 = sub_406760;
            g_8c0ac0 = 10;
            strcpy(g_8c08f0, "NO GAMES FOUND");
            g_8c0930[0][0] = 0;
            sub_458210(&g_menuState.netlobby.unk_705, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_706, 2, 12, 0, -0x140, 0, 1);
        }
        else
        {
            g_menuState.netlobby.unk_b70 = 0;
            g_menuState.netlobby.unk_b68 = sub_4060a0;
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
        }
        sub_432320(&g_menuState.netlobby.unk_444, 0x40);
        sub_432320(&g_menuState.netlobby.unk_344, 0x40);
        sub_432320(&g_menuState.netlobby.unk_384, 0x40);
        sub_432320(&g_menuState.netlobby.unk_304, 0x40);
        g_8c0ad4 = 0;
        g_8c0ac4 = 0;
    }
    sub_415630(1);
    sub_415640();
    sub_415440();
}

// FUNCTION: 0x00405460
void sub_405460(void)
{
    Session *session = &g_592af0;
    char *rank = g_8c08b0;
    s8 *portraits = g_8c0928;
    textBox_t *boxes = g_menuState.netlobby.unk_7c0;
    char *text = g_menuState.common.text;
    char *typed = g_5444f0;
    textBox_t *chat = g_menuState.netlobby.unk_a00;
    s16 x = sub_458060(g_menuState.netlobby.unk_707);
    s16 slide = sub_458060(g_menuState.netlobby.unk_704);
    s32 i;
    s32 y;
    s32 line;
    s32 group;

    sub_415230(g_menuState.netlobby.unk_d4, 0);
    g_46c960 = (g_46c960 + 1) % 12;
    if (g_46c960 < 8 && g_menuState.netlobby.unk_b70 == 8)
        sub_43c1b0(&g_levelData.images[g_levelData.groups->first[2] + 0x3f], 1,
                   (sub_40cb40(&g_51763c, g_5444f0) >> 1) + x - 0x32, 0x43);
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        sub_40cca0(&boxes[i], -x, 0);
        sub_40cca0(&boxes[i + 8], -x, 0);
        sub_40cda0(session->players[i].name, &boxes[i], 0xfb);
        sprintf(rank, "%d", session->players[i].rank);
        sub_40cda0(rank, &boxes[i + 8], 0xfb);
    }
    sub_40cca0(&g_menuState.netlobby.unk_79c, -x, 0);
    sub_40cca0(&g_menuState.netlobby.unk_70c, x, 0);
    sub_40cca0(&g_menuState.netlobby.unk_b20, x, 0);
    sub_40cda0("PLAYERS      RANK", &g_menuState.netlobby.unk_79c, 0xfb);
    if (g_game->gameType == 6)
    {
        group = g_game->unk_2974;
        sprintf(g_menuState.common.text, "%s\n%s TOURNAMENT\n%s: 1ST TO %d WINS", g_592af0.name,
                g_game->unk_6e ? "SPRINT" : "BATTLE", sub_45c990(group), sub_45ccb0(group));
    }
    else
    {
        sprintf(g_menuState.common.text, "%s\n%s SINGLE RACE\n", g_592af0.name,
                g_game->unk_6e ? "SPRINT" : "BATTLE");
    }
    sub_40cda0(text, &g_menuState.netlobby.unk_70c, 0xfb);
    sub_40cda0(typed, &g_menuState.netlobby.unk_b20, 0xfb);
    line = (g_8c0acc - 1) & 7;
    y = 0x6a;
    for (i = 0; i < 8; i++, line--)
    {
        sub_40cca0(&chat[i], x, 0);
        sub_40cda0(g_8c0930[line & 7], &chat[i], 0xfb);
        if (portraits[line & 7] != -1)
            sub_43c1b0(
                &g_levelData.images[g_levelData.groups->first[3] + 0xc0 + portraits[line & 7]], 1,
                x * 2 - 100, y);
        y -= 0x18;
    }
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[22] + 0x144], 1, x - 0x37, -0x22);
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[22] + 0x145], 1, x + 0x8d, -0x22);
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[22] + 0x146], 1, x - 0x33, -0x22);
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[22] + 0x147], 1, x - 0x33, 0x4f);
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[22] + 0x147], 1, x - 0x33, 0x42);
    for (i = 0; i < 8; i++)
    {
        if (g_592af0.players[i].character != -1)
            sub_43c1b0(&g_levelData.images[g_levelData.groups->first[3] + 0xc0 +
                                           g_592af0.players[i].character],
                       1, (-0x9c - x) * 2, i * 0x18 - 0x18);
    }
    sub_4323c0(&g_menuState.netlobby.unk_3c4, 0, slide);
    sub_4323c0(&g_menuState.netlobby.unk_404, 0, slide);
    sub_4323c0(&g_menuState.netlobby.unk_444, 0, slide);
    sub_4323c0(&g_menuState.netlobby.unk_484, 0, slide);
    sub_4328f0(&g_menuState.netlobby.unk_3c4, g_menuState.netlobby.unk_b70 == 4, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_404, g_menuState.netlobby.unk_b70 == 5, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_444, g_menuState.netlobby.unk_b70 == 6, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_484, g_menuState.netlobby.unk_b70 == 7, 0x1800);
    sub_432560("EXIT", &g_menuState.netlobby.unk_3c4, 0xfd);
    sub_432560("START", &g_menuState.netlobby.unk_404, 0xfd);
    sub_432560("GAME TYPE", &g_menuState.netlobby.unk_444, 0xfd);
    sub_432560("CHAT", &g_menuState.netlobby.unk_484, 0xfd);
}

// FUNCTION: 0x00405910
void sub_405910(void)
{
    s16 x = sub_458060(g_menuState.netlobby.unk_704);
    s16 titleX = sub_458060(g_menuState.netlobby.unk_705);
    s16 textX = sub_458060(g_menuState.netlobby.unk_706);

    sub_415230(g_menuState.netlobby.unk_d4, 0);
    sub_4323c0(&g_menuState.netlobby.unk_344, 0, x);
    sub_4323c0(&g_menuState.netlobby.unk_384, 0, x);
    sub_4323c0(&g_menuState.netlobby.unk_304, 0, x);
    sub_4323c0(&g_menuState.netlobby.unk_3c4, 0, x);
    sub_4328f0(&g_menuState.netlobby.unk_344, g_menuState.netlobby.unk_b70 == 1, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_384, g_menuState.netlobby.unk_b70 == 2, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_304, g_menuState.netlobby.unk_b70 == 3, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_3c4, g_menuState.netlobby.unk_b70 == 4, 0x1800);
    sub_432560("<", &g_menuState.netlobby.unk_344, 0xfd);
    sub_432560(">", &g_menuState.netlobby.unk_384, 0xfd);
    sub_432560("JOIN", &g_menuState.netlobby.unk_304, 0xfd);
    sub_432560("EXIT", &g_menuState.netlobby.unk_3c4, 0xfd);
    sub_40cca0(&g_menuState.netlobby.unk_70c, titleX, 0);
    sub_40cca0(&g_menuState.netlobby.unk_754, textX, 0);
    sub_40cca0(&g_menuState.netlobby.unk_778, textX, 0);
    sub_40cca0(&g_menuState.netlobby.unk_730, textX, 0);
    sub_40cda0("SEARCHING NETWORK", &g_menuState.netlobby.unk_70c, 0xfb);
    if (g_8c0930[0][0])
    {
        sub_40cda0("MAXIMUM PLAYERS\nCURRENT PLAYERS\nSTATUS", &g_menuState.netlobby.unk_754, 0xfb);
        sub_40cda0(g_8c0930[0], &g_menuState.netlobby.unk_778, 0xfb);
    }
    sub_40cda0(g_8c08f0, &g_menuState.netlobby.unk_730, 0xfb);
}

// FUNCTION: 0x00405ae0
void sub_405ae0(void)
{
    s16 x = sub_458060(g_menuState.netlobby.unk_709);
    s32 screen;
    s32 i;

    if (g_menuState.netlobby.unk_b70 == 0x13)
        screen = g_menuState.netlobby.unk_b74;
    else if (g_menuState.netlobby.unk_b70 == 0x12)
        screen = g_menuState.netlobby.unk_b78;
    else
        screen = g_menuState.netlobby.unk_b70;
    sub_415230(g_menuState.netlobby.unk_d4, 0);
    switch (screen)
    {
    case 0x14:
        sub_4323c0(&g_menuState.netlobby.unk_4c4, 0, x);
        sub_4323c0(&g_menuState.netlobby.unk_504, 0, x);
        sub_4328f0(&g_menuState.netlobby.unk_4c4, g_game->unk_6e == 1, 0x1800);
        sub_4328f0(&g_menuState.netlobby.unk_504, g_game->unk_6e == 0, 0x1800);
        sub_432560("SPRINT", &g_menuState.netlobby.unk_4c4, 0xfd);
        sub_432560("BATTLE", &g_menuState.netlobby.unk_504, 0xfd);
        sub_40cca0(&g_menuState.netlobby.unk_b44, x, 0);
        sub_40cda0("SELECT GAME MODE", &g_menuState.netlobby.unk_b44, 0xfb);
        break;
    case 0x15:
        sub_4323c0(&g_menuState.netlobby.unk_4c4, 0, x);
        sub_4323c0(&g_menuState.netlobby.unk_504, 0, x);
        sub_4328f0(&g_menuState.netlobby.unk_4c4, g_game->gameType == 5, 0x1800);
        sub_4328f0(&g_menuState.netlobby.unk_504, g_game->gameType == 6, 0x1800);
        sub_432560("SINGLE RACE", &g_menuState.netlobby.unk_4c4, 0xfd);
        sub_432560("TOURNAMENT", &g_menuState.netlobby.unk_504, 0xfd);
        sub_40cca0(&g_menuState.netlobby.unk_b44, x, 0);
        sub_40cda0("SELECT GAME TYPE", &g_menuState.netlobby.unk_b44, 0xfb);
        break;
    case 0x16:
        for (i = 0; i < 7; i++)
        {
            sub_4323c0(&g_menuState.netlobby.unk_544[i], x, 0);
            sub_4328f0(&g_menuState.netlobby.unk_544[i], g_game->unk_2974 == i, 0x1800);
            sub_432560(sub_45c990(i), &g_menuState.netlobby.unk_544[i], 0xfb);
        }
        sub_40cca0(&g_menuState.netlobby.unk_b44, 0, x + 0x5a);
        sub_40cda0("SELECT TOURNAMENT GROUP", &g_menuState.netlobby.unk_b44, 0xfb);
        break;
    case 0x17:
    case 0x18:
        sub_4323c0(&g_menuState.netlobby.unk_4c4, 0, x);
        sub_4323c0(&g_menuState.netlobby.unk_504, 0, x);
        sub_4328f0(&g_menuState.netlobby.unk_4c4, g_game->unk_75 == 1, 0x1800);
        sub_4328f0(&g_menuState.netlobby.unk_504, g_game->unk_75 == 0, 0x1800);
        sub_432560("YES", &g_menuState.netlobby.unk_4c4, 0xfd);
        sub_432560("NO", &g_menuState.netlobby.unk_504, 0xfd);
        sub_40cca0(&g_menuState.netlobby.unk_b44, x, 0);
        sub_40cda0("USE POWER-UPS?", &g_menuState.netlobby.unk_b44, 0xfb);
        break;
    }
}

// FUNCTION: 0x00405dc0
void sub_405dc0(void)
{
    s16 x = sub_458060(g_menuState.netlobby.unk_709);
    s16 spriteX = sub_458060(g_menuState.netlobby.unk_707);

    sub_415230(g_menuState.netlobby.unk_d4, 0);
    sub_40cca0(&g_menuState.netlobby.unk_b44, x, -0x23);
    sub_40cda0("CHOOSE CHARACTER", &g_menuState.netlobby.unk_b44, 0xfb);
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[6]], 1, spriteX - 0x24, -0x14);
    sub_43c1b0(&g_levelData.images[g_levelData.groups->first[8] + g_menuState.netlobby.unk_b80], 1,
               spriteX - 0x22,
               -0x14);
    sub_4323c0(&g_menuState.netlobby.unk_384, 0, x);
    sub_4323c0(&g_menuState.netlobby.unk_344, 0, x);
    sub_4323c0(&g_menuState.netlobby.unk_304, 0, x);
    sub_4328f0(&g_menuState.netlobby.unk_384, g_menuState.netlobby.unk_b70 == 0x21, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_344, g_menuState.netlobby.unk_b70 == 0x20, 0x1800);
    sub_4328f0(&g_menuState.netlobby.unk_304, g_menuState.netlobby.unk_b70 == 0x22, 0x1800);
    sub_432560("<", &g_menuState.netlobby.unk_344, 0xfd);
    sub_432560(">", &g_menuState.netlobby.unk_384, 0xfd);
    sub_432560("OK", &g_menuState.netlobby.unk_304, 0xfd);
}

// FUNCTION: 0x00405f20
void sub_405f20(void)
{
    SessionPlayer old[8];
    s32 i;
    s32 j;
    s32 count = g_592af0.playerCount;

    memcpy(old, g_592af0.players, sizeof(old));
    sub_423fd0();
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        g_592a40[i].state = 0;
        g_592a40[i].time = g_58f864;
    }
    memset(&g_592a40[g_592af0.playerCount], 0, (8 - g_592af0.playerCount) * sizeof(playerSync_t));
    if (g_592af0.playerCount > 1)
        g_592af0.players[0].races = 1;
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        g_592af0.players[i].races = 1;
        g_592af0.players[i].points = 4;
        for (j = 0; count > j; j++)
        {
            if (old[j].id == g_592af0.players[i].id)
            {
                g_592af0.players[i].races = old[j].races;
                g_592af0.players[i].points = old[j].points;
                g_592af0.players[i].rank =
                    g_592af0.players[i].points * 100 / (g_592af0.players[i].races * 8);
                break;
            }
        }
        if (count <= j)
            g_51b610 = 0xff;
    }
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < g_592af0.playerCount; j++)
        {
            if (g_592af0.players[j].id == g_8c08c0[i])
            {
                g_592af0.players[j].character = i;
                break;
            }
        }
        if (j >= g_592af0.playerCount)
            g_8c08c0[i] = 0;
    }
}

// STUB: 0x004060a0
s32 sub_4060a0(void)
{
    s32 ready;
    s32 i;
    s16 state;
    s16 serial;
    u16 buttons = sub_409bb0(sub_450eb0(), 5);

    g_519b60 = sub_4551e0();
    sub_405460();
    if (!g_519b60)
        return 0;
    if (g_netActive && g_menuState.netlobby.unk_b70 != 0x11)
    {
        if (g_menuState.netlobby.unk_b70 != 0 && g_592af0.playerCount > 1)
        {
            state = g_592e00;
            serial = g_592620;
            ready = 1;
            g_592a40[g_592df8].input.frame = state;
            g_592a40[g_592df8].input.seq = serial;
            for (i = 0; i < g_592af0.playerCount; i++)
            {
                if (g_592a40[i].input.frame != state || g_592a40[i].input.seq != serial)
                    ready = 0;
            }
            if (ready)
                sub_432320(&g_menuState.netlobby.unk_404, 0x80);
            else
                sub_432320(&g_menuState.netlobby.unk_404, 0x40);
        }
        else
        {
            if (g_menuState.netlobby.unk_b70 == 5)
                g_menuState.netlobby.unk_b70 = 4;
            ready = 0;
            sub_432320(&g_menuState.netlobby.unk_404, 0x40);
        }
        sub_405f20();
        for (i = 0; i < g_592af0.playerCount; i++)
        {
            if (g_592af0.players[i].id == g_592df0)
            {
                g_592df8 = i;
                break;
            }
        }
    }
    if (g_menuState.netlobby.unk_b70 != 0 && g_menuState.netlobby.unk_b70 != 0x11)
        sub_423000(7);
    switch (g_menuState.netlobby.unk_b70)
    {
    case 0:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            if (g_netActive)
                sub_422f80(1);
            g_menuState.netlobby.unk_b70 = 7;
        }
        break;
    case 4:
        if (buttons & 2)
        {
            if (g_netActive)
            {
                if (ready)
                    g_menuState.netlobby.unk_b70 = 5;
                else
                    g_menuState.netlobby.unk_b70 = 6;
            }
            else
                g_menuState.netlobby.unk_b70 = 7;
            sub_415400();
        }
        if (buttons & 0x140)
        {
            sub_4080e0();
            g_menuState.netlobby.unk_b6c = 0;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 5:
        if (g_592af0.playerCount > 1 && ready && (buttons & 0x140))
        {
            if (g_netActive)
                sub_422f80(0);
            sub_423000(5);
            sub_4080e0();
            g_menuState.netlobby.unk_b6c = 0;
            sub_415420();
            sub_415460();
        }
        if (buttons & 2)
        {
            g_menuState.netlobby.unk_b70 = 6;
            sub_415400();
        }
        if (buttons & 1)
        {
            g_menuState.netlobby.unk_b70 = 4;
            sub_415400();
            return 0;
        }
        break;
    case 6:
        if (buttons & 0x140)
        {
            g_menuState.netlobby.unk_b70 = 0x11;
            g_menuState.netlobby.unk_b6c = sub_406f80;
            sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
            sub_458210(&g_menuState.netlobby.unk_704, 3, 12, 0, 0, 0x140, 1);
            sub_415420();
            sub_415460();
        }
        if (buttons & 1)
        {
            g_menuState.netlobby.unk_b70 = 5;
            if (!ready)
                g_menuState.netlobby.unk_b70 = 4;
            sub_415400();
        }
        if (buttons & 2)
        {
            g_menuState.netlobby.unk_b70 = 7;
            sub_415400();
            return 0;
        }
        break;
    case 7:
        if (buttons & 0x140)
        {
            g_menuState.netlobby.unk_b70 = 8;
            g_473050 = 1;
            if (!(buttons & 0x100))
                g_473054 = 1;
            sub_415420();
        }
        if (buttons & 1)
        {
            if (g_netActive)
            {
                g_menuState.netlobby.unk_b70 = 6;
                sub_415400();
                return 0;
            }
            g_menuState.netlobby.unk_b70 = 4;
            sub_415400();
            return 0;
        }
        break;
    case 8:
        if (buttons & 0x2000)
        {
            sub_423a00(g_5444f0);
            AddChatLine(g_5444f0, g_592df0);
            sub_450cc0();
        }
        if (buttons & 0x4000)
        {
            g_menuState.netlobby.unk_b70 = 7;
            return 0;
        }
        break;
    case 0x11:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            sub_415440();
            if (g_menuState.netlobby.unk_b6c == sub_406f80)
            {
                g_menuState.netlobby.unk_b68 = sub_406f80;
                g_menuState.netlobby.unk_b70 = 0x13;
                g_menuState.netlobby.unk_b74 = 0x14;
                sub_458210(&g_menuState.netlobby.unk_709, 2, 12, 0, 0x140, 0, 1);
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x00406590
s32 sub_406590(void)
{
    s32 i;
    s32 found = 0;

    if (sub_423e50(&g_46e668, &g_8c08e0))
    {
        strcpy(g_8c08f0, "NO GAMES FOUND");
        g_8c0930[0][0] = 0;
        g_8c0ad4 = 0;
        sub_432320(&g_menuState.netlobby.unk_304, 0x40);
    }
    else
    {
        for (i = 0; i < g_592624; i++)
        {
            if (sub_423e50(&g_591e40[i].guidInstance, &g_8c08e0))
            {
                strcpy(g_8c08f0, g_591e40[i].name);
                sprintf(g_8c0930[0], "%d\n%d", g_591e40[i].maxPlayers, g_591e40[i].playerCount);
                if (g_591e40[i].playerCount == g_591e40[i].maxPlayers)
                {
                    sprintf(g_8c0930[0], "%d\n%d\n%s", g_591e40[i].maxPlayers,
                            g_591e40[i].playerCount, "FULL");
                    g_8c0ad4 = 0;
                    sub_432320(&g_menuState.netlobby.unk_304, 0x40);
                }
                else if (g_591e40[i].joinable)
                {
                    sprintf(g_8c0930[0], "%d\n%d\n%s", g_591e40[i].maxPlayers,
                            g_591e40[i].playerCount, "WAITING");
                    g_8c0ad4 = 1;
                    sub_432320(&g_menuState.netlobby.unk_304, 0x80);
                }
                else
                {
                    sprintf(g_8c0930[0], "%d\n%d\n%s", g_591e40[i].maxPlayers,
                            g_591e40[i].playerCount, "RACING");
                    g_8c0ad4 = 0;
                    sub_432320(&g_menuState.netlobby.unk_304, 0x40);
                }
                found = 1;
                break;
            }
        }
        if (!found)
            return -1;
    }
    return i;
}

// FUNCTION: 0x00406760
s32 sub_406760(void)
{
    s32 i;
    s32 found;
    u16 buttons = sub_409bb0(sub_450eb0(), 5);

    g_519b60 = sub_4551e0();
    sub_405910();
    if (!g_519b60)
        return 0;
    if (g_menuState.netlobby.unk_b70 == 3 || g_menuState.netlobby.unk_b70 == 4 ||
        g_menuState.netlobby.unk_b70 == 1 || g_menuState.netlobby.unk_b70 == 2)
    {
        if (--g_8c0ac0 < 0)
        {
            sub_423e80();
            g_8c0ac0 = 10;
            if (sub_423e50(&g_8c08e0, &g_46e668))
            {
                if (g_592624)
                {
                    g_menuState.netlobby.unk_b74 = 3;
                    g_menuState.netlobby.unk_b70 = 9;
                    sub_458210(&g_menuState.netlobby.unk_706, 3, 12, 0, 0, -0x140, 1);
                    sub_415460();
                    g_8c08e0 = g_591e40[0].guidInstance;
                }
            }
            else if (sub_406590() == -1)
            {
                g_8c08e0 = g_592624 ? g_591e40[0].guidInstance : g_46e668;
                g_menuState.netlobby.unk_b70 = 9;
                if (g_592624)
                    g_menuState.netlobby.unk_b74 = 3;
                else
                    g_menuState.netlobby.unk_b74 = 4;
                sub_458210(&g_menuState.netlobby.unk_706, 3, 12, 0, 0, -0x140, 1);
                sub_415460();
            }
            if (g_592624 > 1)
            {
                sub_432320(&g_menuState.netlobby.unk_384, 0x80);
                sub_432320(&g_menuState.netlobby.unk_344, 0x80);
                g_8c0ac4 = 1;
            }
            else
            {
                sub_432320(&g_menuState.netlobby.unk_384, 0x40);
                sub_432320(&g_menuState.netlobby.unk_344, 0x40);
                g_8c0ac4 = 0;
            }
        }
        switch (g_menuState.netlobby.unk_b70)
        {
        case 1:
            if ((buttons & 0x140) && g_8c0ac4)
            {
                g_menuState.netlobby.unk_b74 = 1;
                g_menuState.netlobby.unk_b70 = 0xb;
                sub_458210(&g_menuState.netlobby.unk_706, 3, 12, 0, 0, 0x140, 1);
                sub_415420();
                sub_415460();
                found = 0;
                for (i = 0; i < g_592624; i++)
                {
                    if (sub_423e50(&g_591e40[i].guidInstance, &g_8c08e0))
                    {
                        found = 1;
                        break;
                    }
                }
                g_8c08e0 =
                    found && i ? g_591e40[i - 1].guidInstance : g_591e40[g_592624 - 1].guidInstance;
            }
            if (buttons & 1)
            {
                g_menuState.netlobby.unk_b70 = 4;
                sub_415400();
                return 0;
            }
            if (buttons & 2)
            {
                g_menuState.netlobby.unk_b70 = 3;
                sub_415400();
                return 0;
            }
            break;
        case 2:
            if ((buttons & 0x140) && g_8c0ac4)
            {
                g_menuState.netlobby.unk_b74 = 2;
                g_menuState.netlobby.unk_b70 = 9;
                sub_458210(&g_menuState.netlobby.unk_706, 3, 12, 0, 0, -0x140, 1);
                sub_415460();
                sub_415420();
                found = 0;
                for (i = 0; i < g_592624; i++)
                {
                    if (sub_423e50(&g_591e40[i].guidInstance, &g_8c08e0))
                    {
                        found = 1;
                        break;
                    }
                }
                g_8c08e0 = found && i - g_592624 != -1 ? g_591e40[i + 1].guidInstance
                                                       : g_591e40[0].guidInstance;
            }
            if (buttons & 1)
            {
                g_menuState.netlobby.unk_b70 = 3;
                sub_415400();
                return 0;
            }
            break;
        case 3:
            if ((buttons & 0x140) && g_8c0ad4 && !sub_423e50(&g_8c08e0, &g_46e668) &&
                !sub_422d20(&g_8c08e0))
            {
                sub_423f30();
                if (!sub_423140(g_game->characters[g_game->unk_9c - 1].name))
                {
                    g_menuState.netlobby.unk_b70 = 0xf;
                    g_menuState.netlobby.unk_b74 = 0x19;
                    g_menuState.netlobby.unk_b6c = sub_407430;
                    sub_458210(&g_menuState.netlobby.unk_706, 3, 12, 0, 0, -0x140, 1);
                    sub_458210(&g_menuState.netlobby.unk_705, 3, 12, 0, 0, 0x140, 1);
                    sub_458210(&g_menuState.netlobby.unk_704, 3, 12, 0, 0, 0x140, 1);
                    sub_432320(&g_menuState.netlobby.unk_384, 0x80);
                    sub_432320(&g_menuState.netlobby.unk_344, 0x80);
                    sub_415460();
                    sub_415420();
                }
            }
            if (buttons & 1)
            {
                if (g_8c0ac4)
                {
                    g_menuState.netlobby.unk_b70 = 1;
                    sub_415400();
                    return 0;
                }
                g_menuState.netlobby.unk_b70 = 4;
                sub_415400();
                return 0;
            }
            if ((buttons & 2) && g_8c0ac4)
            {
                g_menuState.netlobby.unk_b70 = 2;
                sub_415400();
                return 0;
            }
            break;
        case 4:
            if (buttons & 0x140)
            {
                g_menuState.netlobby.unk_b70 = 0x10;
                sub_458210(&g_menuState.netlobby.unk_706, 3, 12, 0, 0, -0x140, 1);
                sub_458210(&g_menuState.netlobby.unk_705, 3, 12, 0, 0, 0x140, 1);
                sub_458210(&g_menuState.netlobby.unk_704, 3, 12, 0, 0, 0x140, 1);
                sub_4557c0(6, 3);
                sub_415420();
                sub_415460();
            }
            if ((buttons & 2) && g_592624)
            {
                if (g_8c0ac4)
                    g_menuState.netlobby.unk_b70 = 1;
                else if (g_592624)
                    g_menuState.netlobby.unk_b70 = 3;
                sub_415400();
            }
            break;
        }
    }
    else
    {
        switch (g_menuState.netlobby.unk_b70)
        {
        case 9:
            if (!sub_458010(g_menuState.netlobby.unk_706))
            {
                g_menuState.netlobby.unk_b70 = 0xa;
                sub_458210(&g_menuState.netlobby.unk_706, 2, 12, 0, 0x140, 0, 1);
                sub_415440();
                sub_406590();
                return 0;
            }
            break;
        case 10:
        case 12:
            if (!sub_458010(g_menuState.netlobby.unk_706))
            {
                g_menuState.netlobby.unk_b70 = g_menuState.netlobby.unk_b74;
                return 0;
            }
            break;
        case 11:
            if (!sub_458010(g_menuState.netlobby.unk_706))
            {
                g_menuState.netlobby.unk_b70 = 0xc;
                sub_458210(&g_menuState.netlobby.unk_706, 2, 12, 0, -0x140, 0, 1);
                sub_415440();
                sub_406590();
                return 0;
            }
            break;
        case 15:
            if (!sub_458010(g_menuState.netlobby.unk_706))
            {
                g_menuState.netlobby.unk_b70 = g_menuState.netlobby.unk_b74;
                g_menuState.netlobby.unk_b68 = g_menuState.netlobby.unk_b6c;
                g_8c0930[0][0] = 0;
                if (g_menuState.netlobby.unk_b6c == sub_407430)
                    g_menuState.netlobby.unk_b80 = sub_407310(0, 1);
                sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
                sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
                sub_458210(&g_menuState.netlobby.unk_709, 2, 12, 0, 0x140, 0, 1);
                sub_415440();
                return 0;
            }
            break;
        case 16:
            if (!sub_458010(g_menuState.netlobby.unk_706))
            {
                g_race.unk_dc = 1;
                sub_423f30();
                return 1;
            }
            break;
        }
    }
    return 0;
}

// FUNCTION: 0x00406f80
s32 sub_406f80(void)
{
    u16 buttons = sub_409bb0(sub_450eb0(), 5);

    g_519b60 = sub_4551e0();
    sub_405ae0();
    sub_405f20();
    switch (g_menuState.netlobby.unk_b70)
    {
    case 0x12:
        if (!sub_458010(g_menuState.netlobby.unk_709))
        {
            sub_458210(&g_menuState.netlobby.unk_709, 2, 12, 0, 0x140, 0, 1);
            g_menuState.netlobby.unk_b70 = 0x13;
            sub_415440();
            return 0;
        }
        break;
    case 0x13:
        if (!sub_458010(g_menuState.netlobby.unk_709))
        {
            g_menuState.netlobby.unk_b70 = g_menuState.netlobby.unk_b74;
            return 0;
        }
        break;
    case 0x14:
        if ((buttons & 2) && g_game->unk_6e == 1)
        {
            g_game->unk_6e = 0;
            sub_415400();
        }
        if ((buttons & 1) && g_game->unk_6e == 0)
        {
            g_game->unk_6e = 1;
            sub_415400();
        }
        if (buttons & 0x140)
        {
            sub_458210(&g_menuState.netlobby.unk_709, 3, 12, 0, 0, 0x140, 1);
            g_menuState.netlobby.unk_b74 = 0x15;
            g_menuState.netlobby.unk_b78 = 0x14;
            g_menuState.netlobby.unk_b70 = 0x12;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x15:
        if ((buttons & 2) && g_game->gameType == 5)
        {
            g_game->gameType = 6;
            sub_415400();
        }
        if ((buttons & 1) && g_game->gameType == 6)
        {
            g_game->gameType = 5;
            sub_415400();
        }
        if (buttons & 0x140)
        {
            sub_458210(&g_menuState.netlobby.unk_709, 3, 12, 0, 0, 0x140, 1);
            if (g_game->gameType == 6)
                g_menuState.netlobby.unk_b74 = 0x16;
            else
                g_menuState.netlobby.unk_b74 = 0x17;
            g_menuState.netlobby.unk_b78 = 0x15;
            g_menuState.netlobby.unk_b70 = 0x12;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x16:
        if ((buttons & 4) && g_game->unk_2974 != 0)
        {
            sub_415400();
            g_game->unk_2974--;
        }
        if ((buttons & 8) && g_game->unk_2974 < 6)
        {
            sub_415400();
            g_game->unk_2974++;
        }
        if (buttons & 0x140)
        {
            sub_458210(&g_menuState.netlobby.unk_709, 3, 12, 0, 0, 0x140, 1);
            g_menuState.netlobby.unk_b74 = 0x17;
            g_menuState.netlobby.unk_b78 = 0x16;
            g_menuState.netlobby.unk_b70 = 0x12;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x17:
        if ((buttons & 2) && g_game->unk_75 == 1)
        {
            sub_415400();
            g_game->unk_75 = 0;
        }
        if ((buttons & 1) && g_game->unk_75 == 0)
        {
            sub_415400();
            g_game->unk_75 = 1;
        }
        if (buttons & 0x140)
        {
            sub_458210(&g_menuState.netlobby.unk_709, 3, 12, 0, 0, 0x140, 1);
            g_menuState.netlobby.unk_b70 = 0x18;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x18:
        if (!sub_458010(g_menuState.netlobby.unk_709))
        {
            g_menuState.netlobby.unk_b70 = 0;
            g_menuState.netlobby.unk_b68 = sub_4060a0;
            sub_415440();
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
            sub_422ef0(sub_407940());
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x00407310
s32 sub_407310(s32 character, s32 forward)
{
    s32 taken[8];
    s32 i;
    s32 slot;

    if (g_netActive)
        return character & 7;
    memset(taken, 0, sizeof(taken));
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        if (g_592af0.players[i].character != -1)
            taken[g_592af0.players[i].character] = 1;
    }
    if (forward)
    {
        for (i = 0; i < 8; i++)
        {
            slot = (i + character) & 7;
            if (!taken[slot])
                return slot;
        }
    }
    else
    {
        for (i = 0; i < 8; i++)
        {
            slot = (character - i) & 7;
            if (!taken[slot])
                return slot;
        }
    }
    return -1;
}

// FUNCTION: 0x004073b0
void sub_4073b0(void)
{
    s32 taken[8];
    s32 i;

    memset(taken, 0, sizeof(taken));
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        if (g_592af0.players[i].character != -1)
            taken[g_592af0.players[i].character] = 1;
    }
    if (taken[g_menuState.netlobby.unk_b80])
    {
        g_menuState.netlobby.unk_b70 = 0x1e;
        sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
    }
}

/* Is this player id in the session? */
static __inline s32 IsPlayer(DPID id)
{
    s32 i;

    for (i = 0; i < g_592af0.playerCount; i++)
    {
        if (g_592af0.players[i].id == id)
            return 1;
    }
    return 0;
}

// FUNCTION: 0x00407430
s32 sub_407430(void)
{
    s32 i;
    u16 buttons = sub_409bb0(sub_450eb0(), 5);

    g_519b60 = sub_4551e0();
    sub_405dc0();
    if (!g_netActive &&
        (g_menuState.netlobby.unk_b70 == 0x20 || g_menuState.netlobby.unk_b70 == 0x21 ||
         g_menuState.netlobby.unk_b70 == 0x22))
        sub_4073b0();
    switch (g_menuState.netlobby.unk_b70)
    {
    case 0x19:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            g_menuState.netlobby.unk_b70 = 0x22;
            return 0;
        }
        break;
    case 0x1a:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            sub_415440();
            g_menuState.netlobby.unk_b70 = 0x1b;
            g_menuState.netlobby.unk_b80 = sub_407310(g_menuState.netlobby.unk_b80 + 1, 1);
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            return 0;
        }
        break;
    case 0x1b:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            g_menuState.netlobby.unk_b70 = 0x21;
            return 0;
        }
        break;
    case 0x1c:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            sub_415440();
            g_menuState.netlobby.unk_b70 = 0x1d;
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, -0x140, 0, 1);
            g_menuState.netlobby.unk_b80 = sub_407310(g_menuState.netlobby.unk_b80 - 1, 0);
            return 0;
        }
        break;
    case 0x1d:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            g_menuState.netlobby.unk_b70 = 0x20;
            return 0;
        }
        break;
    case 0x1e:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            g_menuState.netlobby.unk_b70 = 0x1f;
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            g_menuState.netlobby.unk_b80 = sub_407310(g_menuState.netlobby.unk_b80 + 1, 0);
            return 0;
        }
        break;
    case 0x1f:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            g_menuState.netlobby.unk_b70 = 0x22;
            return 0;
        }
        break;
    case 0x20:
        if (buttons & 2)
        {
            g_menuState.netlobby.unk_b70 = 0x22;
            sub_415400();
        }
        if (buttons & 0x140)
        {
            sub_415460();
            sub_415420();
            g_menuState.netlobby.unk_b70 = 0x1c;
            sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
            return 0;
        }
        break;
    case 0x21:
        if (buttons & 1)
        {
            g_menuState.netlobby.unk_b70 = 0x22;
            sub_415400();
        }
        if (buttons & 0x140)
        {
            g_menuState.netlobby.unk_b70 = 0x1a;
            sub_415420();
            sub_415460();
            sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, -0x140, 1);
            return 0;
        }
        break;
    case 0x22:
        if (buttons & 1)
        {
            g_menuState.netlobby.unk_b70 = 0x20;
            sub_415400();
        }
        if (buttons & 2)
        {
            g_menuState.netlobby.unk_b70 = 0x21;
            sub_415400();
        }
        if (buttons & 0x140)
        {
            if (!g_netActive)
            {
                if (IsPlayer(g_592df0))
                {
                    g_8c0ad0 = -1;
                    sub_423100(g_menuState.netlobby.unk_b80);
                    g_menuState.netlobby.unk_b70 = 0x23;
                }
            }
            else
            {
                sub_422be0(g_game->unk_7a, g_game->unk_70);
                sub_423140(g_game->characters[g_game->unk_9c - 1].name);
                g_8c08c0[g_menuState.netlobby.unk_b80] = g_592df0;
                sub_422ef0(sub_407940());
                g_menuState.netlobby.unk_b70 = 0x24;
                sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
                sub_458210(&g_menuState.netlobby.unk_709, 3, 12, 0, 0, 0x140, 1);
            }
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x23:
        if (g_8c0ad0 != -1)
        {
            if (g_8c0ad0)
            {
                g_menuState.netlobby.unk_b70 = 0x24;
                sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
                sub_458210(&g_menuState.netlobby.unk_709, 3, 12, 0, 0, 0x140, 1);
                return 0;
            }
            g_menuState.netlobby.unk_b70 = 0x1e;
            sub_458210(&g_menuState.netlobby.unk_707, 3, 12, 0, 0, 0x140, 1);
            return 0;
        }
        break;
    case 0x24:
        if (!sub_458010(g_menuState.netlobby.unk_707))
        {
            sub_458210(&g_menuState.netlobby.unk_707, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_menuState.netlobby.unk_704, 2, 12, 0, 0x140, 0, 1);
            g_menuState.netlobby.unk_b70 = 0;
            g_menuState.netlobby.unk_b68 = sub_4060a0;
            sub_415440();
        }
        break;
    }
    return 0;
}
