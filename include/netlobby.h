/* netlobby.h -- the network game screens: connecting, the waiting room and the game setup */

#ifndef NETLOBBY_H
#define NETLOBBY_H

#include "comm_local.h"
#include "menu.h"
#include "text.h"

#define CHAT_LINES 8

extern panel_t g_netlobby_519e7c;    /* JOIN, or OK */
extern panel_t g_netlobby_519ebc;    /* < */
extern panel_t g_netlobby_519efc;    /* > */
extern panel_t g_netlobby_519f3c;    /* EXIT */
extern panel_t g_netlobby_519f7c;    /* START */
extern panel_t g_netlobby_519fbc;    /* GAME TYPE */
extern panel_t g_netlobby_519ffc;    /* CHAT */
extern panel_t g_netlobby_51a03c;    /* the first of two choices */
extern panel_t g_netlobby_51a07c;    /* and the second */
extern panel_t g_netlobby_51a0bc[7]; /* the tournaments */
extern textBox_t g_netlobby_51a284;
extern textBox_t g_netlobby_51a2a8;
extern textBox_t g_netlobby_51a2cc;
extern textBox_t g_netlobby_51a2f0;
extern textBox_t g_netlobby_51a314;
extern textBox_t g_netlobby_51a338[16]; /* eight names, then eight ranks */
extern textBox_t g_netlobby_51a578[CHAT_LINES];
extern textBox_t g_netlobby_51a698;
extern textBox_t g_netlobby_51a6bc;
extern image_t *g_netlobby_519c4c; /* the background */
extern s32 g_46c960;               /* counts frames, 0 to 11 */
extern MessageHandler g_46c940[];  /* handlers of the menu messages */
extern const GUID g_46e668;        /* no session */
extern GUID g_8c08e0;              /* the session shown */
extern char g_8c08b0[];
extern char g_8c08f0[];       /* name of the session shown */
extern s32 g_8c0ac0;          /* frames until the next search */
extern s32 g_8c0ac4;          /* more than one session was found */
extern s32 g_8c0ad4;          /* the session shown can be joined */
extern s32 (*g_46c954)(void); /* takes in a session message */
extern s32 (*g_51a6e0)(void); /* runs the current screen */
extern s32 (*g_51a6e4)(void); /* the screen to switch to */
extern s32 g_51a6e8;          /* state of the screen */
extern s32 g_51a6ec;          /* state to switch to */
extern s32 g_51a6f0;          /* setup page being left */
extern s32 g_51a6f8;          /* character shown */
extern u8 g_netlobby_51a27c;  /* tweens that slide the items */
extern u8 g_netlobby_51a27d;
extern u8 g_netlobby_51a27e;
extern u8 g_netlobby_51a27f;
extern u8 g_netlobby_51a281;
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
