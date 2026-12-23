/* The network game screens: connecting, the waiting room and the game setup. */
#include <stdio.h>
#include <string.h>
#include "netmenus.h"

typedef struct MenuSprites {
    int field_0;
    int field_4;
    int field_8;
    int field_C;
    int field_10;
    int field_14;
    int field_18;
    int field_1C;
    int field_20;
    int field_24[13];
    int field_58;
} MenuSprites;

extern Panel g_519E7C;
extern Panel g_519EBC;
extern Panel g_519EFC;
extern Panel g_519F3C;
extern Panel g_519F7C;
extern Panel g_519FBC;
extern Panel g_519FFC;
extern Panel g_51A03C;
extern Panel g_51A07C;
extern Panel g_51A0BC[7];
extern TextBox g_51A284;
extern TextBox g_51A2A8;
extern TextBox g_51A2CC;
extern TextBox g_51A2F0;
extern TextBox g_51A314;
extern TextBox g_51A338[16];    /* 8 names, then 8 ranks */
extern TextBox g_51A578[8];
extern TextBox g_51A698;
extern TextBox g_51A6BC;
extern char g_475668[];           /* default player name */
extern char g_51763C[];           /* fonts */
extern char g_517650[];
extern Sprite *g_5934E4;
extern MenuSprites *g_5940FC;
extern void *g_519C4C;
extern int g_51A6EC;
extern int g_51A6F0;
extern int g_51A6F8;
extern int g_46C960;
extern char g_519BD2[];
extern char g_5444F0[];
extern char g_8C08B0[];
extern char g_8C08F0[];
extern NetSession g_591E40[];     /* sessions found; entry 0 starts 8 bytes in */
extern Guid g_46E668;             /* no session */
extern Guid g_8C08E0;             /* selected session */
extern int (*g_51A6E0)(void);     /* current screen's handler */
extern int (*g_51A6E4)(void);     /* handler to switch to */
extern int g_8C0AC0;
extern int g_8C0AC4;
extern int g_8C0AD4;
extern int g_592624;              /* number of sessions found */
extern s16 g_592620;
extern s16 g_592E00;
extern int g_58F864;
extern int g_519B60;
extern int g_473054;
extern void *g_591E30;
extern char g_46C940[];

void sub_408020(int message);
void sub_414F70(void);
void sub_4151B0(int arg);
void sub_415280(char *title, int arg);
void sub_415400(void);
void sub_415420(void);
void sub_415440(void);
void sub_415460(void);
void sub_415630(int arg);
void sub_415640(void);
void sub_422AE0(int arg);
void sub_422BE0(u8 *name, int settings);
int sub_422D20(Guid *session);
void sub_422EF0(int settings);
void sub_422F80(int arg);
void sub_423000(s16 state);
void sub_423100(int character);
int sub_423140(char *name);
void sub_423A00(char *text);
void sub_423E80(void);
int sub_423E50(Guid *a, Guid *b);
void sub_423F30(void);
void sub_423FD0(void);
int sub_407310(int character, int forward);
void sub_405910(void);
void sub_405AE0(void);
void sub_405DC0(void);

void sub_415230(void *arg, int arg2);
s16 sub_40CB40(char *font, char *text);
char *sub_45C990(int group);
int sub_45CCB0(int group);

/* NONMATCHING: strcpy load form and a missing movsx in the y loops; 637 bytes differ */
void sub_404E50(int join)
{
    int i;
    s16 y;

    g_50D2A0 = 0;
    sub_458410();
    sub_414F70();
    sub_4151B0(0);
    sub_4557C0(5, 3);
    sub_415280("WAITING\nROOM", 0);
    sub_43C700(0xA0, 0x78);
    for (i = 0; i < 8; i++)
        g_5934E4[g_5940FC->field_C + 0xC0 + i].flags |= 0x100;
    if (!g_473580->field_9C) {
        g_473580->field_9C = 1;
        g_473580->players[0].field_A = 8;
        strcpy(g_473580->players[0].name, g_475668);
    }
    if (join) {
        memset(g_8C08C0, 0, sizeof(g_8C08C0));
        g_591E30 = g_46C940;
        sub_422AE0(g_473580->field_6F);
    }
    g_8C0AC8 = 0;
    g_8C0ACC = 0;
    sub_423000(0);
    sub_408020(0);
    memset(g_8C0930, 0, sizeof(g_8C0930));
    memset(g_8C0928, -1, sizeof(g_8C0928));
    memset(g_592A40, 0, sizeof(g_592A40));
    y = -13;
    for (i = 0; i < 8; i++) {
        sub_40CD30(&g_51A338[i], g_51763C, 0, 0, -0x90, y, 0x60, 0xC);
        sub_40CD30(&g_51A338[i + 8], g_51763C, 2, 0, -0x54, y, 0x14, 0xC);
        y += 12;
    }
    sub_40CD30(&g_51A314, g_51763C, 0, 0, -0x9C, -0x25, 0x60, 0x80);
    sub_40CD30(&g_51A284, g_51763C, 2, 0, -0xA0, -0x47, 0x130, 0xC);
    sub_40CD30(&g_51A2CC, g_51763C, 0, 0, -0x46, 8, 100, 0x1E);
    sub_40CD30(&g_51A2F0, g_51763C, 0, 0, 0x32, 8, 100, 0x1E);
    sub_40CD30(&g_51A698, g_51763C, 0, 0, -0x32, 0x43, 200, 0xC);
    sub_40CD30(&g_51A2A8, g_517650, 1, 1, -0xA0, -0x20, 0x140, 0x30);
    sub_40CD30(&g_51A6BC, g_517650, 1, 1, -0xA0, -0x40, 0x140, 0x80);
    y = 0x35;
    for (i = 0; i < 8; i++) {
        sub_40CD30(&g_51A578[i], g_51763C, 0, 0, -0x27, y, 200, 0xC);
        y -= 12;
    }
    sub_4323F0(&g_519F3C, g_51763C, -0x80, 0x65, 0x38, 0x18);
    sub_4323F0(&g_519F7C, g_51763C, -0x17, 0x65, 0x40, 0x18);
    sub_4323F0(&g_519FBC, g_51763C, 0x2D, 0x65, 0x40, 0x18);
    sub_4323F0(&g_519FFC, g_51763C, 0x71, 0x65, 0x40, 0x18);
    sub_4323F0(&g_519EBC, g_51763C, 0x14, 0x65, 0x18, 0x18);
    sub_4323F0(&g_519EFC, g_51763C, 0x84, 0x65, 0x18, 0x18);
    sub_4323F0(&g_519E7C, g_51763C, 0x4C, 0x65, 0x50, 0x18);
    sub_432320(&g_519F7C, 0x40);
    sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
    if (g_46E658) {
        if (join) {
            g_51A6E8 = 0x19;
            g_51A6E0 = sub_407430;
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A281, 2, 12, 0, 0x140, 0, 1);
        } else {
            g_51A6E8 = 0;
            g_51A6E0 = sub_4060A0;
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
        }
        y = -0x3A;
        for (i = 0; i < 7; i++) {
            sub_4323F0(&g_51A0BC[i], g_51763C, 0, y, 0xA0, 0x10);
            y += 0x12;
        }
        sub_4323F0(&g_51A03C, g_51763C, -0x36, 0x58, 0x58, 0x18);
        sub_4323F0(&g_51A07C, g_51763C, 0x36, 0x58, 0x58, 0x18);
        g_51A6F8 = 0;
    } else {
        if (join) {
            sub_423F30();
            g_8C08E0 = g_46E668;
            sub_423E80();
            strcpy(g_8C08F0, "NO GAMES FOUND");
            g_51A6E8 = 4;
            g_51A6E0 = sub_406760;
            g_8C0AC0 = 10;
            g_8C0930[0][0] = 0;
            sub_458210(&g_51A27D, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A27E, 2, 12, 0, -0x140, 0, 1);
        } else {
            g_51A6E8 = 0;
            g_51A6E0 = sub_4060A0;
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
        }
        sub_432320(&g_519FBC, 0x40);
        sub_432320(&g_519EBC, 0x40);
        sub_432320(&g_519EFC, 0x40);
        sub_432320(&g_519E7C, 0x40);
        g_8C0AD4 = 0;
        g_8C0AC4 = 0;
    }
    sub_415630(1);
    sub_415640();
    sub_415440();
}

/* NONMATCHING: register assignment in the name loops; about 440 bytes differ */
void sub_405460(void)
{
    s16 x = sub_458060(g_51A27F);
    s16 slide = sub_458060(g_51A27C);
    int i;
    int line;
    s16 y;
    int group;

    sub_415230(g_519C4C, 0);
    g_46C960 = (g_46C960 + 1) % 12;
    if (g_46C960 < 8 && g_51A6E8 == 8)
        sub_43C1B0(&g_5934E4[g_5940FC->field_8 + 0x3F], 1, (sub_40CB40(g_51763C, g_5444F0) >> 1) + x - 0x32, 0x43);
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        sub_40CCA0(&g_51A338[i], -x, 0);
        sub_40CCA0(&g_51A338[i + 8], -x, 0);
        sub_40CDA0(g_592AF0.players[i].name, &g_51A338[i], 0xFB);
        sprintf(g_8C08B0, "%d", g_592AF0.players[i].field_8);
        sub_40CDA0(g_8C08B0, &g_51A338[i + 8], 0xFB);
    }
    sub_40CCA0(&g_51A314, -x, 0);
    sub_40CCA0(&g_51A284, x, 0);
    sub_40CCA0(&g_51A698, x, 0);
    sub_40CDA0("PLAYERS      RANK", &g_51A314, 0xFB);
    if (g_473580->field_6C == 6) {
        group = g_473580->field_2974;
        sprintf(g_519BD2, "%s\n%s TOURNAMENT\n%s: 1ST TO %d WINS", g_592AF0.name,
                g_473580->field_6E ? "SPRINT" : "BATTLE", sub_45C990(group), sub_45CCB0(group));
    } else {
        sprintf(g_519BD2, "%s\n%s SINGLE RACE\n", g_592AF0.name, g_473580->field_6E ? "SPRINT" : "BATTLE");
    }
    sub_40CDA0(g_519BD2, &g_51A284, 0xFB);
    sub_40CDA0(g_5444F0, &g_51A698, 0xFB);
    y = 0x6A;
    line = (g_8C0ACC - 1) & 7;
    for (i = 0; i < 8; i++) {
        sub_40CCA0(&g_51A578[i], x, 0);
        sub_40CDA0(g_8C0930[line & 7], &g_51A578[i], 0xFB);
        if (g_8C0928[line & 7] != -1)
            sub_43C1B0(&g_5934E4[g_5940FC->field_C + 0xC0 + g_8C0928[line & 7]], 1, x * 2 - 100, y);
        y -= 0x18;
        line--;
    }
    sub_43C1B0(&g_5934E4[g_5940FC->field_58 + 0x144], 1, x - 0x37, -0x22);
    sub_43C1B0(&g_5934E4[g_5940FC->field_58 + 0x145], 1, x + 0x8D, -0x22);
    sub_43C1B0(&g_5934E4[g_5940FC->field_58 + 0x146], 1, x - 0x33, -0x22);
    sub_43C1B0(&g_5934E4[g_5940FC->field_58 + 0x147], 1, x - 0x33, 0x4F);
    sub_43C1B0(&g_5934E4[g_5940FC->field_58 + 0x147], 1, x - 0x33, 0x42);
    y = -0x18;
    for (i = 0; i < 8; i++) {
        if (g_592AF0.players[i].field_9 != -1)
            sub_43C1B0(&g_5934E4[g_5940FC->field_C + 0xC0 + g_592AF0.players[i].field_9], 1, (-0x9C - x) * 2, y);
        y += 0x18;
    }
    sub_4323C0(&g_519F3C, 0, slide);
    sub_4323C0(&g_519F7C, 0, slide);
    sub_4323C0(&g_519FBC, 0, slide);
    sub_4323C0(&g_519FFC, 0, slide);
    sub_4328F0(&g_519F3C, g_51A6E8 == 4, 0x1800);
    sub_4328F0(&g_519F7C, g_51A6E8 == 5, 0x1800);
    sub_4328F0(&g_519FBC, g_51A6E8 == 6, 0x1800);
    sub_4328F0(&g_519FFC, g_51A6E8 == 7, 0x1800);
    sub_432560("EXIT", &g_519F3C, 0xFD);
    sub_432560("START", &g_519F7C, 0xFD);
    sub_432560("GAME TYPE", &g_519FBC, 0xFD);
    sub_432560("CHAT", &g_519FFC, 0xFD);
}

/* NONMATCHING: the three tween values land in other registers and the last compares load ecx, not eax */
void sub_405910(void)
{
    s16 x = sub_458060(g_51A27C);
    s16 titleX = sub_458060(g_51A27D);
    s16 textX = sub_458060(g_51A27E);

    sub_415230(g_519C4C, 0);
    sub_4323C0(&g_519EBC, 0, x);
    sub_4323C0(&g_519EFC, 0, x);
    sub_4323C0(&g_519E7C, 0, x);
    sub_4323C0(&g_519F3C, 0, x);
    sub_4328F0(&g_519EBC, g_51A6E8 == 1, 0x1800);
    sub_4328F0(&g_519EFC, g_51A6E8 == 2, 0x1800);
    sub_4328F0(&g_519E7C, g_51A6E8 == 3, 0x1800);
    sub_4328F0(&g_519F3C, g_51A6E8 == 4, 0x1800);
    sub_432560("<", &g_519EBC, 0xFD);
    sub_432560(">", &g_519EFC, 0xFD);
    sub_432560("JOIN", &g_519E7C, 0xFD);
    sub_432560("EXIT", &g_519F3C, 0xFD);
    sub_40CCA0(&g_51A284, titleX, 0);
    sub_40CCA0(&g_51A2CC, textX, 0);
    sub_40CCA0(&g_51A2F0, textX, 0);
    sub_40CCA0(&g_51A2A8, textX, 0);
    sub_40CDA0("SEARCHING NETWORK", &g_51A284, 0xFB);
    if (g_8C0930[0][0]) {
        sub_40CDA0("MAXIMUM PLAYERS\nCURRENT PLAYERS\nSTATUS", &g_51A2CC, 0xFB);
        sub_40CDA0(g_8C0930[0], &g_51A2F0, 0xFB);
    }
    sub_40CDA0(g_8C08F0, &g_51A2A8, 0xFB);
}

/* NONMATCHING: i and the panel pointer swap ebx/edi in one case (10 bytes) */
void sub_405AE0(void)
{
    s16 x = sub_458060(g_51A281);
    int screen;
    int i;

    if (g_51A6E8 == 0x13)
        screen = g_51A6EC;
    else if (g_51A6E8 == 0x12)
        screen = g_51A6F0;
    else
        screen = g_51A6E8;
    sub_415230(g_519C4C, 0);
    switch (screen) {
    case 0x14:
        sub_4323C0(&g_51A03C, 0, x);
        sub_4323C0(&g_51A07C, 0, x);
        sub_4328F0(&g_51A03C, g_473580->field_6E == 1, 0x1800);
        sub_4328F0(&g_51A07C, g_473580->field_6E == 0, 0x1800);
        sub_432560("SPRINT", &g_51A03C, 0xFD);
        sub_432560("BATTLE", &g_51A07C, 0xFD);
        sub_40CCA0(&g_51A6BC, x, 0);
        sub_40CDA0("SELECT GAME MODE", &g_51A6BC, 0xFB);
        break;
    case 0x15:
        sub_4323C0(&g_51A03C, 0, x);
        sub_4323C0(&g_51A07C, 0, x);
        sub_4328F0(&g_51A03C, g_473580->field_6C == 5, 0x1800);
        sub_4328F0(&g_51A07C, g_473580->field_6C == 6, 0x1800);
        sub_432560("SINGLE RACE", &g_51A03C, 0xFD);
        sub_432560("TOURNAMENT", &g_51A07C, 0xFD);
        sub_40CCA0(&g_51A6BC, x, 0);
        sub_40CDA0("SELECT GAME TYPE", &g_51A6BC, 0xFB);
        break;
    case 0x16:
        for (i = 0; i < 7; i++) {
            sub_4323C0(&g_51A0BC[i], x, 0);
            sub_4328F0(&g_51A0BC[i], g_473580->field_2974 == i, 0x1800);
            sub_432560(sub_45C990(i), &g_51A0BC[i], 0xFB);
        }
        sub_40CCA0(&g_51A6BC, 0, x + 0x5A);
        sub_40CDA0("SELECT TOURNAMENT GROUP", &g_51A6BC, 0xFB);
        break;
    case 0x17:
    case 0x18:
        sub_4323C0(&g_51A03C, 0, x);
        sub_4323C0(&g_51A07C, 0, x);
        sub_4328F0(&g_51A03C, g_473580->field_75 == 1, 0x1800);
        sub_4328F0(&g_51A07C, g_473580->field_75 == 0, 0x1800);
        sub_432560("YES", &g_51A03C, 0xFD);
        sub_432560("NO", &g_51A07C, 0xFD);
        sub_40CCA0(&g_51A6BC, x, 0);
        sub_40CDA0("USE POWER-UPS?", &g_51A6BC, 0xFB);
        break;
    }
}

void sub_405DC0(void)
{
    s16 x = sub_458060(g_51A281);
    s16 spriteX = sub_458060(g_51A27F);

    sub_415230(g_519C4C, 0);
    sub_40CCA0(&g_51A6BC, x, -0x23);
    sub_40CDA0("CHOOSE CHARACTER", &g_51A6BC, 0xFB);
    sub_43C1B0(&g_5934E4[g_5940FC->field_18], 1, spriteX - 0x24, -0x14);
    sub_43C1B0(&g_5934E4[g_5940FC->field_20 + g_51A6F8], 1, spriteX - 0x22, -0x14);
    sub_4323C0(&g_519EFC, 0, x);
    sub_4323C0(&g_519EBC, 0, x);
    sub_4323C0(&g_519E7C, 0, x);
    sub_4328F0(&g_519EFC, g_51A6E8 == 0x21, 0x1800);
    sub_4328F0(&g_519EBC, g_51A6E8 == 0x20, 0x1800);
    sub_4328F0(&g_519E7C, g_51A6E8 == 0x22, 0x1800);
    sub_432560("<", &g_519EBC, 0xFD);
    sub_432560(">", &g_519EFC, 0xFD);
    sub_432560("OK", &g_519E7C, 0xFD);
}

/* NONMATCHING: ecx/edx swapped in the client clearing loop (5 bytes); matched with an earlier set of declarations */
void sub_405F20(void)
{
    NetPlayer old[8];
    int i;
    int j;
    int count = g_592AF0.numPlayers;

    memcpy(old, g_592AF0.players, sizeof(old));
    sub_423FD0();
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        g_592A40[i].field_8 = 0;
        g_592A40[i].field_C = g_58F864;
    }
    memset(&g_592A40[g_592AF0.numPlayers], 0, (8 - g_592AF0.numPlayers) * sizeof(NetClient));
    if (g_592AF0.numPlayers > 1)
        g_592AF0.players[0].field_4 = 1;
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        g_592AF0.players[i].field_4 = 1;
        g_592AF0.players[i].field_6 = 4;
        for (j = 0; count > j; j++) {
            if (old[j].id == g_592AF0.players[i].id) {
                g_592AF0.players[i].field_4 = old[j].field_4;
                g_592AF0.players[i].field_6 = old[j].field_6;
                g_592AF0.players[i].field_8 =
                    g_592AF0.players[i].field_6 * 100 / (g_592AF0.players[i].field_4 * 8);
                break;
            }
        }
        if (count <= j)
            g_51B610 = 0xFF;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < g_592AF0.numPlayers; j++) {
            if (g_592AF0.players[j].id == g_8C08C0[i]) {
                g_592AF0.players[j].field_9 = i;
                break;
            }
        }
        if (j >= g_592AF0.numPlayers)
            g_8C08C0[i] = 0;
    }
}

/* NONMATCHING: g_46E658 not kept in edx, di/dx swaps; size differs */
int sub_4060A0(void)
{
    int ready;
    int i;
    s16 state;
    s16 serial;
    u16 buttons = sub_409BB0(sub_450EB0(), 5);

    g_519B60 = sub_4551E0();
    sub_405460();
    if (!g_519B60)
        return 0;
    if (g_46E658 && g_51A6E8 != 0x11) {
        if (g_51A6E8 != 0 && g_592AF0.numPlayers > 1) {
            state = g_592E00;
            serial = g_592620;
            ready = 1;
            g_592A40[g_592DF8].head.field_4 = state;
            g_592A40[g_592DF8].head.field_6 = serial;
            for (i = 0; i < g_592AF0.numPlayers; i++) {
                if (g_592A40[i].head.field_4 != state || g_592A40[i].head.field_6 != serial)
                    ready = 0;
            }
            if (ready)
                sub_432320(&g_519F7C, 0x80);
            else
                sub_432320(&g_519F7C, 0x40);
        } else {
            if (g_51A6E8 == 5)
                g_51A6E8 = 4;
            ready = 0;
            sub_432320(&g_519F7C, 0x40);
        }
        sub_405F20();
        for (i = 0; i < g_592AF0.numPlayers; i++) {
            if (g_592AF0.players[i].id == g_592DF0) {
                g_592DF8 = i;
                break;
            }
        }
    }
    if (g_51A6E8 != 0 && g_51A6E8 != 0x11)
        sub_423000(7);
    switch (g_51A6E8) {
    case 0:
        if (!sub_458010(g_51A27F)) {
            if (g_46E658)
                sub_422F80(1);
            g_51A6E8 = 7;
        }
        break;
    case 4:
        if (buttons & 2) {
            if (g_46E658) {
                if (ready)
                    g_51A6E8 = 5;
                else
                    g_51A6E8 = 6;
            } else
                g_51A6E8 = 7;
            sub_415400();
        }
        if (buttons & 0x140) {
            sub_4080E0();
            g_51A6E4 = 0;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 5:
        if (g_592AF0.numPlayers > 1 && ready && (buttons & 0x140)) {
            if (g_46E658)
                sub_422F80(0);
            sub_423000(5);
            sub_4080E0();
            g_51A6E4 = 0;
            sub_415420();
            sub_415460();
        }
        if (buttons & 2) {
            g_51A6E8 = 6;
            sub_415400();
        }
        if (buttons & 1) {
            g_51A6E8 = 4;
            sub_415400();
            return 0;
        }
        break;
    case 6:
        if (buttons & 0x140) {
            g_51A6E8 = 0x11;
            g_51A6E4 = sub_406F80;
            sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
            sub_458210(&g_51A27C, 3, 12, 0, 0, 0x140, 1);
            sub_415420();
            sub_415460();
        }
        if (buttons & 1) {
            g_51A6E8 = 5;
            if (!ready)
                g_51A6E8 = 4;
            sub_415400();
        }
        if (buttons & 2) {
            g_51A6E8 = 7;
            sub_415400();
            return 0;
        }
        break;
    case 7:
        if (buttons & 0x140) {
            g_51A6E8 = 8;
            g_473050 = 1;
            if (!(buttons & 0x100))
                g_473054 = 1;
            sub_415420();
        }
        if (buttons & 1) {
            if (g_46E658) {
                g_51A6E8 = 6;
                sub_415400();
                return 0;
            }
            g_51A6E8 = 4;
            sub_415400();
            return 0;
        }
        break;
    case 8:
        if (buttons & 0x2000) {
            sub_423A00(g_5444F0);
            AddChatLine(g_5444F0, g_592DF0);
            sub_450CC0();
        }
        if (buttons & 0x4000) {
            g_51A6E8 = 7;
            return 0;
        }
        break;
    case 0x11:
        if (!sub_458010(g_51A27F)) {
            sub_415440();
            if (g_51A6E4 == sub_406F80) {
                g_51A6E0 = sub_406F80;
                g_51A6E8 = 0x13;
                g_51A6EC = 0x14;
                sub_458210(&g_51A281, 2, 12, 0, 0x140, 0, 1);
                return 0;
            }
            return 1;
        }
        break;
    }
    return 0;
}

int sub_406590(void)
{
    int i;
    int found = 0;

    if (sub_423E50(&g_46E668, &g_8C08E0)) {
        strcpy(g_8C08F0, "NO GAMES FOUND");
        g_8C0930[0][0] = 0;
        g_8C0AD4 = 0;
        sub_432320(&g_519E7C, 0x40);
    } else {
        for (i = 0; i < g_592624; i++) {
            if (sub_423E50(&g_591E40[i].guid, &g_8C08E0)) {
                strcpy(g_8C08F0, g_591E40[i].name);
                sprintf(g_8C0930[0], "%d\n%d", g_591E40[i].maxPlayers, g_591E40[i].numPlayers);
                if (g_591E40[i].numPlayers == g_591E40[i].maxPlayers) {
                    sprintf(g_8C0930[0], "%d\n%d\n%s", g_591E40[i].maxPlayers, g_591E40[i].numPlayers, "FULL");
                    g_8C0AD4 = 0;
                    sub_432320(&g_519E7C, 0x40);
                } else if (g_591E40[i].field_54) {
                    sprintf(g_8C0930[0], "%d\n%d\n%s", g_591E40[i].maxPlayers, g_591E40[i].numPlayers, "WAITING");
                    g_8C0AD4 = 1;
                    sub_432320(&g_519E7C, 0x80);
                } else {
                    sprintf(g_8C0930[0], "%d\n%d\n%s", g_591E40[i].maxPlayers, g_591E40[i].numPlayers, "RACING");
                    g_8C0AD4 = 0;
                    sub_432320(&g_519E7C, 0x40);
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

/* NONMATCHING: the found flag is in edi, original ebp (12 bytes); matched with an earlier set of declarations */
int sub_406760(void)
{
    int i;
    int found;
    u16 buttons = sub_409BB0(sub_450EB0(), 5);

    g_519B60 = sub_4551E0();
    sub_405910();
    if (!g_519B60)
        return 0;
    if (g_51A6E8 == 3 || g_51A6E8 == 4 || g_51A6E8 == 1 || g_51A6E8 == 2) {
        if (--g_8C0AC0 < 0) {
            sub_423E80();
            g_8C0AC0 = 10;
            if (sub_423E50(&g_8C08E0, &g_46E668)) {
                if (g_592624) {
                    g_51A6EC = 3;
                    g_51A6E8 = 9;
                    sub_458210(&g_51A27E, 3, 12, 0, 0, -0x140, 1);
                    sub_415460();
                    g_8C08E0 = g_591E40[0].guid;
                }
            } else if (sub_406590() == -1) {
                g_8C08E0 = g_592624 ? g_591E40[0].guid : g_46E668;
                g_51A6E8 = 9;
                if (g_592624)
                    g_51A6EC = 3;
                else
                    g_51A6EC = 4;
                sub_458210(&g_51A27E, 3, 12, 0, 0, -0x140, 1);
                sub_415460();
            }
            if (g_592624 > 1) {
                sub_432320(&g_519EFC, 0x80);
                sub_432320(&g_519EBC, 0x80);
                g_8C0AC4 = 1;
            } else {
                sub_432320(&g_519EFC, 0x40);
                sub_432320(&g_519EBC, 0x40);
                g_8C0AC4 = 0;
            }
        }
        switch (g_51A6E8) {
        case 1:
            if ((buttons & 0x140) && g_8C0AC4) {
                g_51A6EC = 1;
                g_51A6E8 = 0xB;
                sub_458210(&g_51A27E, 3, 12, 0, 0, 0x140, 1);
                sub_415420();
                sub_415460();
                found = 0;
                for (i = 0; i < g_592624; i++) {
                    if (sub_423E50(&g_591E40[i].guid, &g_8C08E0)) {
                        found = 1;
                        break;
                    }
                }
                g_8C08E0 = found && i ? g_591E40[i - 1].guid : g_591E40[g_592624 - 1].guid;
            }
            if (buttons & 1) {
                g_51A6E8 = 4;
                sub_415400();
                return 0;
            }
            if (buttons & 2) {
                g_51A6E8 = 3;
                sub_415400();
                return 0;
            }
            break;
        case 2:
            if ((buttons & 0x140) && g_8C0AC4) {
                g_51A6EC = 2;
                g_51A6E8 = 9;
                sub_458210(&g_51A27E, 3, 12, 0, 0, -0x140, 1);
                sub_415460();
                sub_415420();
                found = 0;
                for (i = 0; i < g_592624; i++) {
                    if (sub_423E50(&g_591E40[i].guid, &g_8C08E0)) {
                        found = 1;
                        break;
                    }
                }
                g_8C08E0 = found && i - g_592624 != -1 ? g_591E40[i + 1].guid : g_591E40[0].guid;
            }
            if (buttons & 1) {
                g_51A6E8 = 3;
                sub_415400();
                return 0;
            }
            break;
        case 3:
            if ((buttons & 0x140) && g_8C0AD4 && !sub_423E50(&g_8C08E0, &g_46E668) && !sub_422D20(&g_8C08E0)) {
                sub_423F30();
                if (!sub_423140(g_473580->players[g_473580->field_9C - 1].name)) {
                    g_51A6E8 = 0xF;
                    g_51A6EC = 0x19;
                    g_51A6E4 = sub_407430;
                    sub_458210(&g_51A27E, 3, 12, 0, 0, -0x140, 1);
                    sub_458210(&g_51A27D, 3, 12, 0, 0, 0x140, 1);
                    sub_458210(&g_51A27C, 3, 12, 0, 0, 0x140, 1);
                    sub_432320(&g_519EFC, 0x80);
                    sub_432320(&g_519EBC, 0x80);
                    sub_415460();
                    sub_415420();
                }
            }
            if (buttons & 1) {
                if (g_8C0AC4) {
                    g_51A6E8 = 1;
                    sub_415400();
                    return 0;
                }
                g_51A6E8 = 4;
                sub_415400();
                return 0;
            }
            if ((buttons & 2) && g_8C0AC4) {
                g_51A6E8 = 2;
                sub_415400();
                return 0;
            }
            break;
        case 4:
            if (buttons & 0x140) {
                g_51A6E8 = 0x10;
                sub_458210(&g_51A27E, 3, 12, 0, 0, -0x140, 1);
                sub_458210(&g_51A27D, 3, 12, 0, 0, 0x140, 1);
                sub_458210(&g_51A27C, 3, 12, 0, 0, 0x140, 1);
                sub_4557C0(6, 3);
                sub_415420();
                sub_415460();
            }
            if ((buttons & 2) && g_592624) {
                if (g_8C0AC4)
                    g_51A6E8 = 1;
                else if (g_592624)
                    g_51A6E8 = 3;
                sub_415400();
            }
            break;
        }
    } else {
        switch (g_51A6E8) {
        case 9:
            if (!sub_458010(g_51A27E)) {
                g_51A6E8 = 0xA;
                sub_458210(&g_51A27E, 2, 12, 0, 0x140, 0, 1);
                sub_415440();
                sub_406590();
                return 0;
            }
            break;
        case 10:
        case 12:
            if (!sub_458010(g_51A27E)) {
                g_51A6E8 = g_51A6EC;
                return 0;
            }
            break;
        case 11:
            if (!sub_458010(g_51A27E)) {
                g_51A6E8 = 0xC;
                sub_458210(&g_51A27E, 2, 12, 0, -0x140, 0, 1);
                sub_415440();
                sub_406590();
                return 0;
            }
            break;
        case 15:
            if (!sub_458010(g_51A27E)) {
                g_51A6E8 = g_51A6EC;
                g_51A6E0 = g_51A6E4;
                g_8C0930[0][0] = 0;
                if (g_51A6E4 == sub_407430)
                    g_51A6F8 = sub_407310(0, 1);
                sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
                sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
                sub_458210(&g_51A281, 2, 12, 0, 0x140, 0, 1);
                sub_415440();
                return 0;
            }
            break;
        case 16:
            if (!sub_458010(g_51A27E)) {
                g_50D2A0 = 1;
                sub_423F30();
                return 1;
            }
            break;
        }
    }
    return 0;
}

int sub_406F80(void)
{
    u16 buttons = sub_409BB0(sub_450EB0(), 5);

    g_519B60 = sub_4551E0();
    sub_405AE0();
    sub_405F20();
    switch (g_51A6E8) {
    case 0x12:
        if (!sub_458010(g_51A281)) {
            sub_458210(&g_51A281, 2, 12, 0, 0x140, 0, 1);
            g_51A6E8 = 0x13;
            sub_415440();
            return 0;
        }
        break;
    case 0x13:
        if (!sub_458010(g_51A281)) {
            g_51A6E8 = g_51A6EC;
            return 0;
        }
        break;
    case 0x14:
        if ((buttons & 2) && g_473580->field_6E == 1) {
            g_473580->field_6E = 0;
            sub_415400();
        }
        if ((buttons & 1) && g_473580->field_6E == 0) {
            g_473580->field_6E = 1;
            sub_415400();
        }
        if (buttons & 0x140) {
            sub_458210(&g_51A281, 3, 12, 0, 0, 0x140, 1);
            g_51A6EC = 0x15;
            g_51A6F0 = 0x14;
            g_51A6E8 = 0x12;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x15:
        if ((buttons & 2) && g_473580->field_6C == 5) {
            g_473580->field_6C = 6;
            sub_415400();
        }
        if ((buttons & 1) && g_473580->field_6C == 6) {
            g_473580->field_6C = 5;
            sub_415400();
        }
        if (buttons & 0x140) {
            sub_458210(&g_51A281, 3, 12, 0, 0, 0x140, 1);
            if (g_473580->field_6C == 6)
                g_51A6EC = 0x16;
            else
                g_51A6EC = 0x17;
            g_51A6F0 = 0x15;
            g_51A6E8 = 0x12;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x16:
        if ((buttons & 4) && g_473580->field_2974 != 0) {
            sub_415400();
            g_473580->field_2974--;
        }
        if ((buttons & 8) && g_473580->field_2974 < 6) {
            sub_415400();
            g_473580->field_2974++;
        }
        if (buttons & 0x140) {
            sub_458210(&g_51A281, 3, 12, 0, 0, 0x140, 1);
            g_51A6EC = 0x17;
            g_51A6F0 = 0x16;
            g_51A6E8 = 0x12;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x17:
        if ((buttons & 2) && g_473580->field_75 == 1) {
            sub_415400();
            g_473580->field_75 = 0;
        }
        if ((buttons & 1) && g_473580->field_75 == 0) {
            sub_415400();
            g_473580->field_75 = 1;
        }
        if (buttons & 0x140) {
            sub_458210(&g_51A281, 3, 12, 0, 0, 0x140, 1);
            g_51A6E8 = 0x18;
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x18:
        if (!sub_458010(g_51A281)) {
            g_51A6E8 = 0;
            g_51A6E0 = sub_4060A0;
            sub_415440();
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
            sub_422EF0(sub_407940());
        }
        break;
    }
    return 0;
}

int sub_407310(int character, int forward)
{
    int taken[8];
    int i;
    int slot;

    if (g_46E658)
        return character & 7;
    memset(taken, 0, sizeof(taken));
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        if (g_592AF0.players[i].field_9 != -1)
            taken[g_592AF0.players[i].field_9] = 1;
    }
    if (forward) {
        for (i = 0; i < 8; i++) {
            slot = (i + character) & 7;
            if (!taken[slot])
                return slot;
        }
    } else {
        for (i = 0; i < 8; i++) {
            slot = (character - i) & 7;
            if (!taken[slot])
                return slot;
        }
    }
    return -1;
}

void sub_4073B0(void)
{
    int taken[8];
    int i;

    memset(taken, 0, sizeof(taken));
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        if (g_592AF0.players[i].field_9 != -1)
            taken[g_592AF0.players[i].field_9] = 1;
    }
    if (taken[g_51A6F8]) {
        g_51A6E8 = 0x1E;
        sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
    }
}

/* Is this player id in the session? */
__inline static int IsPlayer(int id)
{
    int i;

    for (i = 0; i < g_592AF0.numPlayers; i++) {
        if (g_592AF0.players[i].id == id)
            return 1;
    }
    return 0;
}
int sub_407430(void)
{
    int i;
    u16 buttons = sub_409BB0(sub_450EB0(), 5);

    g_519B60 = sub_4551E0();
    sub_405DC0();
    if (!g_46E658 && (g_51A6E8 == 0x20 || g_51A6E8 == 0x21 || g_51A6E8 == 0x22))
        sub_4073B0();
    switch (g_51A6E8) {
    case 0x19:
        if (!sub_458010(g_51A27F)) {
            g_51A6E8 = 0x22;
            return 0;
        }
        break;
    case 0x1A:
        if (!sub_458010(g_51A27F)) {
            sub_415440();
            g_51A6E8 = 0x1B;
            g_51A6F8 = sub_407310(g_51A6F8 + 1, 1);
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            return 0;
        }
        break;
    case 0x1B:
        if (!sub_458010(g_51A27F)) {
            g_51A6E8 = 0x21;
            return 0;
        }
        break;
    case 0x1C:
        if (!sub_458010(g_51A27F)) {
            sub_415440();
            g_51A6E8 = 0x1D;
            sub_458210(&g_51A27F, 2, 12, 0, -0x140, 0, 1);
            g_51A6F8 = sub_407310(g_51A6F8 - 1, 0);
            return 0;
        }
        break;
    case 0x1D:
        if (!sub_458010(g_51A27F)) {
            g_51A6E8 = 0x20;
            return 0;
        }
        break;
    case 0x1E:
        if (!sub_458010(g_51A27F)) {
            g_51A6E8 = 0x1F;
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            g_51A6F8 = sub_407310(g_51A6F8 + 1, 0);
            return 0;
        }
        break;
    case 0x1F:
        if (!sub_458010(g_51A27F)) {
            g_51A6E8 = 0x22;
            return 0;
        }
        break;
    case 0x20:
        if (buttons & 2) {
            g_51A6E8 = 0x22;
            sub_415400();
        }
        if (buttons & 0x140) {
            sub_415460();
            sub_415420();
            g_51A6E8 = 0x1C;
            sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
            return 0;
        }
        break;
    case 0x21:
        if (buttons & 1) {
            g_51A6E8 = 0x22;
            sub_415400();
        }
        if (buttons & 0x140) {
            g_51A6E8 = 0x1A;
            sub_415420();
            sub_415460();
            sub_458210(&g_51A27F, 3, 12, 0, 0, -0x140, 1);
            return 0;
        }
        break;
    case 0x22:
        if (buttons & 1) {
            g_51A6E8 = 0x20;
            sub_415400();
        }
        if (buttons & 2) {
            g_51A6E8 = 0x21;
            sub_415400();
        }
        if (buttons & 0x140) {
            if (!g_46E658) {
                if (IsPlayer(g_592DF0)) {
                    g_8C0AD0 = -1;
                    sub_423100(g_51A6F8);
                    g_51A6E8 = 0x23;
                }
            } else {
                sub_422BE0(g_473580->field_7A, g_473580->field_70);
                sub_423140(g_473580->players[g_473580->field_9C - 1].name);
                g_8C08C0[g_51A6F8] = g_592DF0;
                sub_422EF0(sub_407940());
                g_51A6E8 = 0x24;
                sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
                sub_458210(&g_51A281, 3, 12, 0, 0, 0x140, 1);
            }
            sub_415420();
            sub_415460();
            return 0;
        }
        break;
    case 0x23:
        if (g_8C0AD0 != -1) {
            if (g_8C0AD0) {
                g_51A6E8 = 0x24;
                sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
                sub_458210(&g_51A281, 3, 12, 0, 0, 0x140, 1);
                return 0;
            }
            g_51A6E8 = 0x1E;
            sub_458210(&g_51A27F, 3, 12, 0, 0, 0x140, 1);
            return 0;
        }
        break;
    case 0x24:
        if (!sub_458010(g_51A27F)) {
            sub_458210(&g_51A27F, 2, 12, 0, 0x140, 0, 1);
            sub_458210(&g_51A27C, 2, 12, 0, 0x140, 0, 1);
            g_51A6E8 = 0;
            g_51A6E0 = sub_4060A0;
            sub_415440();
        }
        break;
    }
    return 0;
}
