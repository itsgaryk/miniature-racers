/* netlobby.h -- the network game screens: connecting, the waiting room and the game setup */

#ifndef NETLOBBY_H
#define NETLOBBY_H

#include "comm_local.h"
#include "menu.h"
#include "text.h"

#define CHAT_LINES 8

extern s32 g_46c960;               /* counts frames, 0 to 11 */
extern MessageHandler g_46c940[8]; /* handlers of the menu messages; [5] takes in a session message */
extern const GUID g_46e668;        /* no session */
extern GUID g_8c08e0;              /* the session shown */
extern char g_8c08b0[];
extern char g_8c08f0[];       /* name of the session shown */
extern s32 g_8c0ac0;          /* frames until the next search */
extern s32 g_8c0ac4;          /* more than one session was found */
extern s32 g_8c0ad4;          /* the session shown can be joined */
extern DPID g_8c08c0[MAX_NET_PLAYERS]; /* the player who has each character */
extern s8 g_8c0928[CHAT_LINES];        /* character of each line, or -1 */
extern char g_8c0930[CHAT_LINES][50];  /* chat */
extern s16 g_8c0ac8;                   /* the last message */
extern s32 g_8c0acc;                   /* next chat line */
extern s32 g_8c0ad0;                   /* the host's answer on a character, -1 for none yet */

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
