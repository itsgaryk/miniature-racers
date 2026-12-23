/* Network game menu screens and their messages. */
#ifndef NETMENUS_H
#define NETMENUS_H

#include <string.h>

/* frontend.h declares sub_4323F0 without its font argument, and sub_40CD30 with int sizes. */
#define sub_4323F0 sub_4323F0_without_font
#define sub_40CD30 sub_40CD30_with_int_sizes
#include "frontend.h"
#undef sub_4323F0
#undef sub_40CD30

void sub_40CD30(TextBox *box, void *font, int alignX, int alignY, int x, s16 y, s16 width, s16 height);
void sub_4323F0(Panel *panel, char *font, s16 x, s16 y, s16 width, s16 height);

typedef struct Guid {
    u32 data1;
    u16 data2;
    u16 data3;
    u8 data4[8];
} Guid;

typedef struct NetPlayer {
    int id;
    s16 field_4;
    s16 field_6;
    s8 field_8;
    s8 field_9;
    char name[10];
} NetPlayer; /* 0x14 */

typedef struct NetSession {
    int field_0;
    s16 type;                 /* 0x04 */
    s16 field_6;
    Guid guid;                /* 0x08 */
    int field_18;
    char name[0x30];          /* 0x1C; size not confirmed */
    s16 field_4C;
    s16 numPlayers;           /* 0x4E */
    s16 maxPlayers;           /* 0x50 */
    s16 field_52;
    int field_54;             /* non-zero while the session can be joined */
    u32 settings;             /* 0x58 */
    NetPlayer players[8];     /* 0x5C */
} NetSession; /* 0xFC */

/* Message 250: the race setup. */
typedef struct NetSetup {
    s16 field_0;
    s16 field_2;
    s16 type;
    s16 field_6;
    s16 field_8[8];
    u8 field_18;
    u8 field_19;
    u8 field_1A;
    u8 field_1B;
} NetSetup; /* 0x1C */

typedef struct NetCarStart {
    s16 field_0;
    s16 field_2;
    s16 field_4;
    s16 field_6;
    s16 field_8;
    s16 field_A;
    int field_C;
    int field_10;
} NetCarStart; /* 0x14 */

/* Message 500: where the cars start. */
typedef struct NetStart {
    s16 field_0;
    s16 field_2;
    s16 type;
    s16 field_6;
    s16 field_8[8];
    int field_18;
    NetCarStart cars[8];      /* 0x1C */
} NetStart; /* 0xBC */

typedef struct NetResults {
    s16 field_0;
    s16 field_2;
    s16 type;
    s16 field_6;
    u8 field_8[8];
    u8 field_10[8];
    u8 field_18[8];
    u8 field_20[8];
} NetResults; /* 0x28 */

typedef struct Triple {
    s16 x;
    s16 y;
    s16 z;
} Triple;

typedef struct Matrix {
    s16 m[3][3];
} Matrix;

typedef struct NetCar {
    int flags;                /* 0x00 */
    s16 posX;
    s16 posY;
    s16 posZ;
    s16 field_A;
    Triple field_C;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    s16 speed;                /* 0x1C */
    s16 state;                /* 0x1E */
    s16 field_20;
    s16 stateArg;             /* 0x22 */
    Matrix matrix;            /* 0x24 */
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    s16 field_3C;
    u8 target;                /* 0x3E */
    u8 field_3F;
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
} NetCar; /* 0x44 */

/* In-race state of every car. */
typedef struct NetRace {
    s16 field_0;
    s16 field_2;
    s16 type;
    s16 field_6;
    int field_8[5];
    s16 field_1C;
    s16 field_1E;
    s16 field_20;
    s16 field_22;
    Triple field_24;
    u8 field_2A[2];
    NetCar cars[8];           /* 0x2C */
} NetRace;

typedef struct NetHead {
    s16 field_0;
    s16 field_2;
    s16 field_4;              /* menu state the client has reached */
    s16 field_6;
} NetHead;

typedef struct NetClient {
    NetHead head;
    int field_8;
    int field_C;
    s16 field_10;
    s16 field_12;
} NetClient; /* 0x14 */

typedef union NetBuffer {
    struct {
        int field_0;
        union {
            s16 type;
            int value;
            NetHead head;
            char text[0x50];
        } u;
    } msg;
    struct {
        u8 field_0[0xC];
        int sender;           /* 0x0C */
        u8 field_10[0x38];
        u32 settings;         /* 0x48 */
    } join;
    NetSession session;
    NetSetup setup;
    NetStart start;
    NetRace race;
    NetResults results;
} NetBuffer;

extern NetBuffer g_590E30;    /* received message */
extern NetBuffer g_592630;    /* message being built */
extern NetSession g_592AF0;
extern NetClient g_592A40[8];
extern s16 g_46E65C;
extern int g_50D2A0;
extern int g_473050;
extern u8 g_51B610;
extern int g_8C08C0[8];          /* player id holding each character */
extern int g_8C0AD0;             /* reply to a character request */
extern int g_46E658;          /* hosting */
extern s16 g_8C0AC8;          /* last message seen */

extern int g_51A6E8;           /* current network menu screen */
extern u8 g_51A27C;            /* tweens that slide the menu items */
extern u8 g_51A27D;
extern u8 g_51A27E;
extern u8 g_51A27F;
extern u8 g_51A280;
extern u8 g_51A281;
extern s8 g_8C0928[8];         /* chat colours */
extern char g_8C0930[8][50];   /* chat lines */
extern int g_8C0ACC;           /* next chat line */
extern int g_592DF0;           /* local player id */
extern int g_592DF8;           /* local player index */

void sub_4080E0(void);
int sub_4060A0(void);
int sub_406760(void);
int sub_406F80(void);
int sub_407430(void);
int sub_407940(void);
void sub_450CC0(void);

__inline static void AddChatLine(char *text, int id)
{
    int i;

    strcpy(g_8C0930[g_8C0ACC], text);
    g_8C0928[g_8C0ACC] = -1;
    for (i = 0; i < g_592AF0.numPlayers; i++) {
        if (g_592AF0.players[i].id == id) {
            g_8C0928[g_8C0ACC] = g_592AF0.players[i].field_9;
            break;
        }
    }
    g_8C0ACC = (g_8C0ACC + 1) & 7;
}

#endif
