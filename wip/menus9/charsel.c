/* "Choose a character" screen. */
#include <stdio.h>
#include <string.h>
#include "menus9.h"

extern u8 g_4CD458[];          /* list entry -> character */
extern char g_4CD418[];
extern int g_47A660;
extern char *g_47A640[];       /* character names */
/* One object: the compiler treats these bytes as members, not as separate globals. */
typedef struct CharSelect {
    u8 playerOfPad[18];
    s16 listX;
    u16 cursor;
    int padsDone;            /* pads that have chosen */
    u8 listTween;
    u8 scrollTween;
    u8 fadeTween;
    u8 volumeTween;
    u8 prevState;
    u8 state;
    u8 nextState;
    u8 pad;                  /* pad that is choosing */
    s8 videoEntry;           /* list entry whose video is playing */
    u8 anyPad;
    u8 field_26;
    u8 answer;               /* yes/no */
} CharSelect;

extern CharSelect g_51787C;
extern Sprite *g_517748;       /* character portraits */
extern Sprite *g_5934E4;       /* sprite table */
extern struct SpriteBases {
    u8 field_0[0x50];
    int field_50;
    u8 field_54[8];
    int field_5C;
} *g_5940FC;
extern u16 g_520090[];         /* pad buttons */
extern char g_5177DC[];
extern TextBox g_517700;
extern TextBox g_517724;
extern TextBox g_5176DC;
extern Panel g_51775C;
extern Panel g_51779C;

void sub_422550(s16 players);
void sub_42F940(void);
void sub_42FBB0(int a, int b);
int sub_42FE30(void);
void sub_431C70(void);
u16 sub_450F80(u16 buttons);
u16 sub_450FA0(void *map);
int sub_45CCC0(void);
int sub_45CCD0(void);
void sub_45CCE0(void);
void sub_45CE60(int character);

int sub_45F6B0(int character);
void sub_45F720(void);
void sub_45F920(void);
int sub_45FA40(int player);
int sub_45FA90(int character);
int sub_45FAE0(int entry);
int sub_45FB50(int entry);
int sub_45FB80(int character);
int sub_45FBD0(void);
int sub_460380(void);
void sub_460420(void);
int sub_4604A0(void);
int sub_460820(void);
void sub_460A40(int next);
void sub_460AE0(void);
void sub_460D80(int character);

int sub_45F6B0(int character)
{
    int i;

    for (i = 0; i < g_473580->field_9E; i++)
        if (g_473580->slots[i].field_A == character)
            break;
    return i < g_473580->field_9E;
}

void sub_45F700(void)
{
    g_473580->field_9E = 0;
    sub_45F720();
}

void sub_45F720(void)
{
    sub_45F920();
    sub_4323F0(&g_51779C, g_51763C, 0, 0x18, 0x50, 0x18);
    sub_4323F0(&g_51775C, g_51763C, 0, 0x38, 0x50, 0x18);
    sub_40CD30(&g_5176B8, g_517650, 1, 1, -0x9E, -0x14, 0x140, 0x18);
    sub_40CD30(&g_5176DC, g_51763C, 1, 1, -0x9E, -0x28, 0x9C, 0x20);
    sub_40CD30(&g_517694, g_517650, 1, 1, -0x9E, -0x18, 0x9C, 0x20);
    sub_40CD30(&g_517700, g_517650, 1, 1, -0x9E, 8, 0x9C, 0x40);
    sub_40CD30(&g_517724, g_51763C, 1, 1, -0x9E, 0x20, 0x9C, 0x40);
    sub_4557C0(5, 3);
    sub_458210(&g_51787C.scrollTween, 0, 1, 0, 0, 0, 0);
    sub_458210(&g_51787C.volumeTween, 0, 1, 0, 0x3FFF, 0x3FFF, 1);
    sub_458210(&g_51787C.fadeTween, 0, 1, 0, 0x80, 0x80, 1);
    sub_41D3B0(9, 0);
    g_5177DC[0] = 0;
    g_51787C.videoEntry = -1;
    g_51787C.field_26 = 1;
    g_51787C.answer = 0;
    g_51787C.cursor = 0;
    if (g_473580->field_6D == 3 && g_473580->field_6C == 8 ||
        g_473580->field_6D == 1 && g_473580->field_6C == 3 ||
        g_473580->field_6D == 1 && g_473580->field_6C == 4)
        g_51787C.anyPad = 1;
    else
        g_51787C.anyPad = 0;
    g_51787C.padsDone = 0;
    sub_450F60(g_51787C.playerOfPad);
    g_517748 = g_5934E4 + g_5940FC->field_50;
    sub_455190("CHOOSE A\nCHARACTER", -1, 0);
    sub_43C700(0xA0, 0x78);
}

void sub_45F920(void)
{
    int i;

    g_473580->field_9D = 0;
    g_51787C.cursor = 0;
    g_51787C.state = 0;
    g_51787C.nextState = 2;
    sub_458210(&g_51787C.listTween, 1, 0xC, 0, -0x15E, 0, 1);
    sub_458210(&g_51787C.scrollTween, 0, 1, 0, 0, 0, 0);
    sub_42F940();
    for (i = 0; i < g_473580->field_9C; i++) {
        if (!sub_45F6B0(i) && !sub_45FA40(i)) {
            g_473580->field_A7[g_473580->field_9D] = i;
            g_4CD458[g_473580->field_9D++] = i;
        }
    }
    if (g_51919C == 2) {
        for (i = 0; i < 8; i++) {
            if (!sub_45FB80(i) && !sub_45FA90(i)) {
                g_473580->field_A7[g_473580->field_9D] = i | 0x80;
                g_4CD458[g_473580->field_9D++] = i | 0x80;
            }
        }
    }
}

int sub_45FA40(int player)
{
    Player *p = &g_473580->players[player];

    if (g_51919C == 1 && (g_473580->field_6C == 0xB || g_473580->field_6C == 7)) {
        if (g_473580->field_6C == 7 && p->field_B == 0 || p->field_36C == 0)
            return 1;
    }
    return 0;
}

int sub_45FA90(int character)
{
    int i;

    for (i = 0; i < g_473580->field_9D; i++)
        if (sub_45FAE0(i) == character)
            break;
    return i < g_473580->field_9D;
}

int sub_45FAE0(int entry)
{
    int type = sub_45FB50(entry);

    switch (type) {
    case 0:
        return (s8)g_473580->players[g_473580->field_A7[entry] & ~0x80].field_A;
    case 1:
        return g_473580->field_A7[entry] & ~0x80;
    case 2:
        return 8;
    }
    return type;
}

/* 0: saved player, 1: new character, 2: end of the list */
int sub_45FB50(int entry)
{
    if (g_473580->field_9D == entry)
        return 2;
    return (g_473580->field_A7[entry] & 0x80) != 0;
}

int sub_45FB80(int character)
{
    int i;

    for (i = 0; i < g_473580->field_9C; i++)
        if ((s8)g_473580->players[i].field_A == character)
            break;
    return i < g_473580->field_9C;
}

int sub_45FBC0(void)
{
    return sub_45FBD0();
}

/* NONMATCHING: 1 byte, base and index are swapped in the store to field_8A. */
int sub_45FBD0(void)
{
    u16 count = g_473580->field_9D;
    int done = 0;
    int ready = 1;
    u16 buttons;
    s16 i;

    if (g_51787C.state != 7 && g_51787C.state != 6)
        ready = sub_4604A0();
    switch (g_51787C.state) {
    case 0:
    case 1:
        if (!sub_458010(g_51787C.listTween) && !sub_458010(g_51787C.scrollTween) && ready) {
            g_51787C.state = g_51787C.nextState;
            switch (g_51787C.nextState) {
            case 6:
                sub_42FBB0(1, 0);
                break;
            case 7:
                sub_42FBB0(0, g_4CD458[g_51787C.cursor]);
                break;
            case 0xB:
                sub_45CCE0();
                g_47A660 = 2;
                break;
            }
        }
        break;
    case 2:
        sub_460420();
        g_51787C.state = 0xB;
        break;
    case 3:
        if (ready) {
            g_473580->field_9E++;
            sub_45F920();
            sub_455190("CHOOSE A\nCHARACTER", -1, 0);
            if (!g_5191CC && g_473580->field_6A > g_473580->field_9E) {
                sub_4557C0(5, 3);
                sub_41D3B0(9, 0);
            }
            if (g_473580->field_6A == g_473580->field_9E) {
                if (!g_51787C.anyPad) {
                    for (i = 0; i < 18; i++)
                        g_473580->field_8A[i] = g_51787C.playerOfPad[i];
                }
                if (sub_45CCC0()) {
                    g_51787C.videoEntry = -1;
                    sub_45CCE0();
                }
                sub_422550(g_473580->field_6A);
                g_51787C.state = 3;
                done = !g_52008C;
            }
            if (g_5191CC) {
                if (sub_45CCC0()) {
                    g_51787C.videoEntry = -1;
                    sub_45CCE0();
                }
                done = 1;
            } else if (g_51919C == 0) {
                g_517690 = 6;
                sub_44FDE0(g_517690);
            } else if (!g_52008C && g_473580->field_6A == g_473580->field_9E) {
                if (g_51919C == 1) {
                    g_52008C = 0;
                    g_517690 = 4;
                } else if (g_473580->field_6C == 3) {
                    g_517690 = 0xC;
                } else if (g_473580->field_6C == 4) {
                    g_517690 = 8;
                } else {
                    return 1;
                }
                sub_44FDE0(g_517690);
                return 0;
            }
        }
        break;
    case 4:
        if (sub_431D80(sub_409BB0(g_520090[g_51787C.pad], 5))) {
            sub_40CD30(&g_5176B8, g_51763C, 1, 1, -0x9E, 8, 0x9C, 0x20);
            sub_4323F0(&g_51779C, g_51763C, -0x52, 0x38, 0x40, 0x18);
            sub_4323F0(&g_51775C, g_51763C, -0x52, 0x58, 0x40, 0x18);
            g_51787C.answer = 0;
            g_51787C.state = 0;
            g_51787C.nextState = 5;
            sub_458210(&g_51787C.listTween, 2, 0xC, 0, -0xA0, 0, 1);
            sub_41D3B0(9, 0);
        }
        break;
    case 5:
        if (sub_460380()) {
            if (g_51787C.answer) {
                sub_4557C0(6, 3);
                sub_460A40(7);
            } else {
                if (g_473580->field_6A - g_473580->field_9E == 1)
                    sub_4557C0(6, 3);
                sub_460A40(3);
            }
            sub_41D3B0(0xA, 0);
        }
        break;
    case 6:
        if (sub_42FE30()) {
            sub_45F920();
            sub_455190("CHOOSE A\nCHARACTER", -1, 0);
            sub_4557C0(5, 3);
            sub_41D3B0(0xA, 0);
        }
        break;
    case 7:
        sub_42FE30();
        if (sub_42FE30())
            g_51787C.state = 3;
        break;
    case 8:
        sub_40CD30(&g_5176B8, g_51763C, 1, 1, -0x9E, 8, 0x9C, 0x20);
        sub_4323F0(&g_51779C, g_51763C, -0x52, 0x38, 0x40, 0x18);
        sub_4323F0(&g_51775C, g_51763C, -0x52, 0x58, 0x40, 0x18);
        g_51787C.answer = 0;
        g_51787C.state = 0;
        g_51787C.nextState = 5;
        sub_458210(&g_51787C.listTween, 2, 0xC, 0, -0xA0, 0, 1);
        sub_41D3B0(9, 0);
        break;
    case 0xB:
        if (g_51787C.anyPad)
            buttons = sub_450EB0();
        else
            buttons = sub_450FA0(g_51787C.playerOfPad);
        if (buttons & 0x40) {
            sub_41D3B0(6, 0);
            sub_460AE0();
        } else if (buttons & 8) {
            sub_41D3B0(0, 0);
            g_5177DC[0] = 0;
            g_51787C.nextState = 9;
            g_51787C.state = 0;
            sub_458210(&g_51787C.scrollTween, 0, 6, 0, 0, -(g_517748[9].height / 2), 0);
            sub_458210(&g_51787C.listTween, 3, 6, 0, 0, -0xA0, 0);
            sub_458210(&g_51787C.volumeTween, 0, 8, 0, 0x3FFF, 0, 1);
            sub_458210(&g_51787C.fadeTween, 0, 8, 0, 0x80, 0, 1);
        } else if (buttons & 4) {
            sub_41D3B0(0, 0);
            g_5177DC[0] = 0;
            g_51787C.nextState = 0xA;
            g_51787C.state = 0;
            sub_458210(&g_51787C.scrollTween, 0, 6, 0, 0, g_517748[9].height / 2, 0);
            sub_458210(&g_51787C.listTween, 3, 6, 0, 0, -0xA0, 0);
            sub_458210(&g_51787C.volumeTween, 0, 8, 0, 0x3FFF, 0, 1);
            sub_458210(&g_51787C.fadeTween, 0, 8, 0, 0x80, 0, 1);
        } else if (sub_450EB0() & 0x80) {
            sub_44FFB0();
            sub_460A40(3);
            sub_41D3B0(0xA, 0);
        } else if (!sub_45CCC0()) {
            if (g_47A660 > 0)
                g_47A660--;
            else
                sub_460420();
        }
        break;
    }
    switch (g_51787C.state) {
    case 9:
        if (g_51787C.cursor == count)
            g_51787C.cursor = 0;
        else
            g_51787C.cursor++;
        g_51787C.prevState = g_51787C.state;
        g_51787C.nextState = 0xB;
        g_51787C.state = 1;
        sub_458210(&g_51787C.scrollTween, 0, 6, 0, g_517748[9].height / 2, 0, 1);
        sub_458210(&g_51787C.listTween, 2, 6, 0, -0xA0, 0, 0);
        break;
    case 0xA:
        if (g_51787C.cursor == 0)
            g_51787C.cursor = count;
        else
            g_51787C.cursor--;
        g_51787C.prevState = g_51787C.state;
        g_51787C.nextState = 0xB;
        g_51787C.state = 1;
        sub_458210(&g_51787C.scrollTween, 0, 6, 0, -(g_517748[9].height / 2), 0, 1);
        sub_458210(&g_51787C.listTween, 2, 6, 0, -0xA0, 0, 0);
        break;
    }
    return done;
}

int sub_460380(void)
{
    int held;
    u16 buttons;

    if (g_51787C.anyPad)
        held = sub_450EB0();
    else
        held = g_520090[g_51787C.pad];
    buttons = sub_409BB0(held, -1);
    if ((buttons & 4) && g_51787C.answer) {
        sub_41D3B0(0, 0);
        g_51787C.answer = 0;
    }
    if ((buttons & 8) && !g_51787C.answer) {
        sub_41D3B0(0, 0);
        g_51787C.answer = 1;
    }
    if (buttons & 0x140) {
        sub_41D3B0(6, 0);
        return 1;
    }
    return 0;
}

void sub_460420(void)
{
    int character = sub_45FAE0(g_51787C.cursor);

    if (!sub_45CCC0() && character != 9) {
        sub_458210(&g_51787C.volumeTween, 0, 1, 0, 0x3FFF, 0x3FFF, 1);
        sub_458210(&g_51787C.fadeTween, 0, 1, 0, 0x80, 0x80, 1);
        sub_45CE60(character);
        g_47A660 = 0xFA;
        g_51787C.videoEntry = g_51787C.cursor;
    }
}

int sub_4604A0(void)
{
    u16 count = g_473580->field_9D;
    int entry;
    int y;
    int state;
    Player *p;
    Sprite *sprite;
    u8 character;

    state = sub_460820();
    entry = g_51787C.cursor;
    y = sub_458060(g_51787C.scrollTween) - g_517748[9].height / 2;
    while (y > -0x78) {
        if (entry == 0)
            entry = count;
        else
            entry--;
        y -= g_517748[9].height;
    }
    while (y < 0x78) {
        sprite = g_517748 + sub_45FAE0(entry);
        if (sub_45CCC0() && g_51787C.videoEntry == entry && sub_45CCD0())
            sub_43C1B0(g_5934E4 + g_5940FC->field_5C, 0xFC, 0x16,
                       g_51787C.listX + y + 4);
        else
            sub_43C1B0(sprite, 0xFC, 0x16, g_51787C.listX + y + 4);
        sub_43C1B0(&g_517748[9], 0xFE, 6, g_51787C.listX + y);
        y += g_517748[9].height;
        if (entry == count)
            entry = 0;
        else
            entry++;
    }
    character = sub_45FAE0(g_51787C.cursor);
    if (state != 5) {
        switch (sub_45FB50(g_51787C.cursor)) {
        case 0:
            p = &g_473580->players[g_473580->field_A7[g_51787C.cursor]];
            sprintf(g_4CD418, "%s%d\n%s%d\n%s%d", "CARS ", (u16)p->field_36C,
                    "RACES ", (u16)p->field_368, "WINS ", (u16)p->field_36A);
            sub_40CDA0(p->name, &g_517694, 0xFB);
            sub_40CDA0(g_4CD418, &g_517724, 0xFB);
            break;
        case 1:
            sub_40CDA0(g_47A640[character], &g_517694, 0xFB);
            break;
        case 2:
            sub_40CDA0("LOAD CHARACTER", &g_517694, 0xFB);
            break;
        }
    } else {
        sub_4328F0(&g_51779C, g_51787C.answer == 0, 0x1800);
        sub_4328F0(&g_51775C, g_51787C.answer, 0x1800);
        sub_40CDA0("SAVE CHARACTER?", &g_5176B8, 0xFB);
        sub_432560("NO", &g_51779C, 0xFD);
        sub_432560("YES", &g_51775C, 0xFD);
        if (g_473580->field_A7[g_51787C.cursor] & 0x80)
            sub_40CDA0(g_473580->players[g_473580->field_9C - 1].name, &g_517694, 0xFB);
        else
            sub_40CDA0(g_473580->players[g_473580->field_A7[g_51787C.cursor]].name, &g_517694, 0xFB);
    }
    if (g_51919C == 2 || g_473580->field_6C == 7) {
        sprintf(g_4CD418, "PLAYER %d OF %d", g_473580->field_9E + 1, g_473580->field_6A);
        sub_40CDA0(g_4CD418, &g_5176DC, 0xFB);
        sub_40CDA0(g_5177DC, &g_517700, 0xFB);
    }
    return sub_4551E0();
}

int sub_460820(void)
{
    int state;
    int phase;
    s16 x;

    if (g_51787C.state != 1 && g_51787C.state != 0) {
        state = g_51787C.state;
    } else {
    state = g_51787C.nextState;
    if (state == 3 || state >= 6 && state <= 7) {
        state = g_51787C.prevState == 5 ? 5 : 3;
        phase = g_51787C.prevState == 5 ? 7 : 3;
    } else {
        if (g_51787C.state == 1)
            state = g_51787C.prevState;
        phase = state;
    }
    switch (phase) {
    case 2:
    case 3:
    case 7:
        g_51787C.listX = sub_458060(g_51787C.listTween);
        if (sub_45FB50(g_51787C.cursor) == 2)
            x = 0x30 - g_51787C.listX;
        else
            x = -g_51787C.listX;
        sub_40CCA0(&g_517694, 0, x);
        sub_40CCA0(&g_517724, 0, -g_51787C.listX);
        sub_40CCA0(&g_5176DC, 0, -g_51787C.listX);
        sub_40CCA0(&g_5176B8, 0, -g_51787C.listX);
        sub_4323C0(&g_51775C, 0, -g_51787C.listX);
        sub_4323C0(&g_51779C, 0, -g_51787C.listX);
        break;
    case 5:
        x = sub_458060(g_51787C.listTween);
        sub_40CCA0(&g_5176B8, x, 0);
        sub_4323C0(&g_51775C, x, 0);
        sub_4323C0(&g_51779C, x, 0);
        sub_40CCA0(&g_517694, x, 0);
        sub_40CCA0(&g_517724, x, 0);
        if (g_51787C.nextState == 3) {
            g_51787C.listX = x;
            sub_40CCA0(&g_5176DC, x, 0);
        }
        break;
    default:
        x = sub_458060(g_51787C.listTween);
        if (sub_45FB50(g_51787C.cursor) == 2) {
            sub_40CCA0(&g_517694, x, 0x30);
        } else {
            sub_40CCA0(&g_517694, x, 0);
            sub_40CCA0(&g_517724, x, 0);
        }
        break;
    }
    }
    return state;
}

void sub_460A40(int next)
{
    if (sub_45CCC0()) {
        g_51787C.videoEntry = -1;
        sub_45CCE0();
    }
    g_51787C.prevState = g_51787C.state;
    g_51787C.nextState = next;
    g_51787C.state = 1;
    sub_458210(&g_51787C.listTween, 3, 0xC, 0, 0, -0x15E, 1);
    sub_458210(&g_51787C.scrollTween, 0, 1, 0, 0, 0, 0);
    if (g_5191CC)
        sub_4557C0(6, 3);
    else if (next == 3) {
        sub_4557C0(6, 3);
        sub_41D3B0(0xA, 0);
    }
}

void sub_460AE0(void)
{
    int player;
    int type = sub_45FB50(g_51787C.cursor);
    int character = sub_45FAE0(g_51787C.cursor);

    if (type == 2) {
        sub_460A40(6);
        sub_4557C0(6, 3);
        sub_41D3B0(0xA, 0);
        return;
    }
    g_51787C.pad = sub_450F80(0x40);
    if (!g_51787C.anyPad && (g_51787C.padsDone & (1 << g_51787C.pad)))
        return;
    if (type == 1) {
        if (g_473580->field_9C == 8) {
            strcpy(g_5177DC, "NO ROOM!!!\n\nREMOVE A\nCHARACTER");
            return;
        }
        g_473580->slots[g_473580->field_9E].field_A = g_473580->field_9C;
        g_473580->field_2988[g_473580->field_9E] = g_473580->field_9C;
        if (g_51787C.anyPad) {
            if (g_473580->field_6C == 8) {
                player = g_473580->field_9E;
                g_473580->field_2988[player] = g_473580->slots[player].field_A;
            }
        } else
            g_51787C.playerOfPad[g_51787C.pad] = g_473580->field_9E;
        sub_460D80(character);
        g_51787C.padsDone |= 1 << g_51787C.pad;
        sub_431C70();
        g_51787C.state = 4;
    } else {
        g_473580->slots[g_473580->field_9E].field_A = g_4CD458[g_51787C.cursor];
        g_473580->field_2988[g_473580->field_9E] = g_4CD458[g_51787C.cursor];
        if (g_51787C.anyPad) {
            if (g_473580->field_6C == 8) {
                player = g_473580->field_9E;
                g_473580->field_2988[player] = g_473580->slots[player].field_A;
            }
        } else
            g_51787C.playerOfPad[g_51787C.pad] = g_473580->field_9E;
        g_51787C.padsDone |= 1 << g_51787C.pad;
        if (g_473580->players[g_4CD458[g_51787C.cursor]].field_B == 0 && g_51919C == 2) {
            g_51787C.prevState = g_51787C.state;
            g_51787C.state = 1;
            g_51787C.nextState = 8;
            sub_458210(&g_51787C.listTween, 3, 0xC, 0, 0, -0xA0, 1);
            sub_41D3B0(0xA, 0);
        } else {
            sub_460A40(3);
        }
    }
}

/* Adds a new player for the character and points the end of the list at it. */
void sub_460D80(int character)
{
    Player *p = &g_473580->players[g_473580->field_9C];

    p->field_A = character;
    p->field_368 = 0;
    p->field_36A = 0;
    p->field_36C = 0;
    strcpy(p->name, g_47A640[character]);
    g_473580->field_9C++;
    g_4CD458[g_473580->field_9D] = g_473580->field_9C;
}
