/* netlobby.h -- the network game screens: connecting, the waiting room and the game setup */

#ifndef NETLOBBY_H
#define NETLOBBY_H

#include "comm_local.h"
#include "menu.h"
#include "text.h"

#define CHAT_LINES  8

extern s32 (*g_46c954)(void);               /* takes in a session message */
extern s32 (*g_51a6e0)(void);               /* runs the current screen */
extern s32 (*g_51a6e4)(void);               /* the screen to switch to */
extern s32 g_51a6e8;                        /* state of the screen */
extern s32 g_51a6ec;                        /* state to switch to */
extern s32 g_51a6f0;                        /* setup page being left */
extern s32 g_51a6f8;                        /* character shown */
extern u8 g_netlobby_51a27c;                /* tweens that slide the items */
extern u8 g_netlobby_51a27d;
extern u8 g_netlobby_51a27e;
extern u8 g_netlobby_51a27f;
extern u8 g_netlobby_51a281;
extern DPID g_8c08c0[MAX_NET_PLAYERS];      /* the player who has each character */
extern s8 g_8c0928[CHAT_LINES];             /* character of each line, or -1 */
extern char g_8c0930[CHAT_LINES][50];       /* chat */
extern s16 g_8c0ac8;                        /* the last message */
extern s32 g_8c0acc;                        /* next chat line */
extern s32 g_8c0ad0;                        /* the host's answer on a character, -1 for none yet */

void sub_404e50(s32 join);
void sub_405460(void);
void sub_405910(void);
void sub_405ae0(void);
void sub_405dc0(void);
void sub_405f20(void);
s32 sub_4060a0(void);
s32 sub_406590(void);
s32 sub_406760(void);
s32 sub_406f80(void);
s32 sub_407310(s32 character, s32 forward);
void sub_4073b0(void);
s32 sub_407430(void);

/* adds a line to the chat (name is a guess) */
static __inline void AddChatLine(char *text, DPID from)
{
    s32 i;

    strcpy(g_8c0930[g_8c0acc], text);
    g_8c0928[g_8c0acc] = -1;
    for (i = 0; i < g_592af0.playerCount; i++)
    {
        if (g_592af0.players[i].id == from)
        {
            g_8c0928[g_8c0acc] = g_592af0.players[i].character;
            break;
        }
    }
    g_8c0acc = (g_8c0acc + 1) & (CHAT_LINES - 1);
}

#endif
