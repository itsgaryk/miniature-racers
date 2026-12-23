/* Race results and standings screens. */
#include <stdio.h>
#include <string.h>
#include "results.h"

extern int g_50D338;
extern int g_50D33C;
extern int g_50D340;
extern int g_50D348;
extern int g_50D594;
extern int g_50D598;
extern s16 g_539D80;
extern int g_592E18;
extern int g_592E20;
extern u8 g_51B5E5;
extern u8 g_51B5E6;
extern int g_51B5E8[8];    /* value shown on each row */
extern u8 g_51B60D;
extern Sprite g_46DB60;

void sub_414DE0(void);
int sub_414E60(int *result);
void sub_415AF0(int a);
void sub_4160B0(void);
void sub_417560(void);
void sub_418680(int screen, s16 x);
int sub_4192E0(int a);
void sub_41A570(void);
void sub_41A5E0(void);
void sub_41C470(void);
void sub_43C3B0(Sprite *sprite, int depth, int x, int y);
void sub_43CB00(void);
void sub_43CBF0(int time, char *text);

/* NONMATCHING: the team-wins test loads the wins before the call to sub_45CCB0;
   the original loads them after it (9 bytes longer). */
void sub_41A830(int screen, s16 x, s16 y)
{
    int result;

    if (screen == 3) {
        sub_40CDA0("RACE RESULTS", &g_519DF8.title[0], 0xf4);
    } else if (g_473580->field_6C != 6 && g_473580->field_6C != 4) {
        sub_40CDA0("CURRENT STANDINGS", &g_519DF8.title[0], 0xf4);
    } else {
        sprintf(g_519BD2, "1ST TO %d WINS", sub_45CCB0(g_473580->field_2974));
        sub_40CDA0(g_519BD2, &g_519DF8.title[0], 0xf4);
    }
    sub_418680(screen, x);
    sub_41AA40(g_519DF8.drivers, screen, y);
    if (!sub_4192E0(0))
        return;
    if (screen == 3) {
        switch (g_473580->field_6C) {
        case 0:
            if (sub_414E60(&result))
                sub_41A570();
            else
                sub_41A5E0();
            break;
        case 7:
            sub_417350(7, 0, 1);
            break;
        default:
            sub_417350(4, 1, 0);
            break;
        }
    } else if (g_473580->field_6C != 6 && g_473580->field_6C != 4) {
        sub_417350(0xb, 1, 1);
    } else if ((g_50D2F8 && sub_45CCB0(g_473580->field_2974) <= (u16)g_473580->field_297E[g_473580->slots[0].field_A >> 1])
               || (!g_50D2F8 && (u16)g_473580->players[g_473580->slots[0].field_A].field_36E >= sub_45CCB0(g_473580->field_2974))) {
        sub_417560();
    } else {
        g_473580->field_2975++;
        if (g_473580->field_2975 >= sub_45C840(g_473580->field_2974))
            g_473580->field_2975 = 0;
        sub_417350(0xc, 1, 1);
    }
}

void sub_41AA40(TextBox (*boxes)[8], int screen, s16 x)
{
    int count;
    int i;

    if (g_50D2F8)
        count = (s8)(g_473580->field_6A / 2);
    else if (!g_473580->field_6C)
        count = g_50D2B4;
    else
        count = g_473580->field_6A;
    for (i = 0; i < count; i++)
        sub_41AAB0(boxes, i, screen, x);
}

/* NONMATCHING: base and index registers swapped in the slots[] accesses, and the
   last case of the final switch reloads g_473580 (6 bytes longer). */
void sub_41AAB0(TextBox (*boxes)[8], int i, int screen, s16 x)
{
    int show;
    int highlight;
    int winner;
    int team;
    int slot;
    int value;

    if (g_51B60D == 4 || screen == 5 || i > 0 || sub_414CA0())
        show = 1;
    else
        show = 0;
    slot = i;
    highlight = 0;
    g_519BD2[0] = 0;
    if (g_50D2F8) {
        slot = i * 2;
        team = g_473580->slots[slot].field_A >> 1;
        if (screen == 3) {
            if (show) {
                if (g_473580->field_6C != 6)
                    sprintf(g_519BD2, "PTS %d", g_519DF8.points[i]);
                highlight = g_519DF8.points[i] == 0;
            }
            value = g_473580->slots[slot].field_8;
        } else {
            if (show) {
                if (g_473580->field_6C == 6)
                    sprintf(g_519BD2, "WINS %d ", (u16)g_473580->field_297E[team]);
                else
                    sprintf(g_519BD2, "PTS %d", (u16)g_473580->field_297E[team]);
            }
            value = (u16)g_473580->field_297E[team];
        }
    } else if (screen == 3) {
        winner = 0;
        switch (g_473580->field_6C) {
        default:
            if (g_473580->field_6B == 1)
                sub_43CBF0(g_473580->slots[i].field_0, g_519BD2);
            else
                sub_43CBF0(g_473580->slots[i].field_4, g_519BD2);
            break;
        case 5:
            sprintf(g_519BD2, "PTS %d", g_519DF8.points[i]);
            break;
        case 1:
        case 6:
        case 7:
            break;
        }
        value = g_473580->slots[i].field_8;
        switch (g_473580->field_6C) {
        default:
            highlight = g_519DF8.points[i] == 0;
            break;
        case 0:
        case 1:
        case 2:
            if (sub_45C840(g_473580->field_2974) - g_473580->field_2975 == 1)
                highlight = i >= 1;
            else
                highlight = i >= 2;
            winner = g_473580->slots[i].field_9 == 0;
            break;
        }
        if (winner)
            sub_43C3B0(&g_46DB60, 0xf5, x + 4, i * 14 - 47);
    } else {
        switch (g_473580->field_6C) {
        default:
            value = i;
            break;
        case 3:
        case 5:
        case 11:
            value = (u16)g_473580->players[g_473580->slots[i].field_A].field_370;
            sprintf(g_519BD2, "PTS %d", value);
            break;
        case 4:
        case 6:
            value = (u16)g_473580->players[g_473580->slots[i].field_A].field_36E;
            sprintf(g_519BD2, "WINS %d ", value);
            break;
        }
    }
    if (highlight) {
        sub_40CBE0(&boxes[0][i], 0, 0x80, 0x80, 0, 0x1000);
        sub_40CBE0(&boxes[1][i], 0, 0x80, 0x80, 0, 0x1000);
        sub_40CBE0(&boxes[2][i], 0, 0x80, 0x80, 0, 0x1000);
    } else {
        sub_40CBE0(&boxes[0][i], 0x80, 0x80, 0x80, 0, 0x1000);
        sub_40CBE0(&boxes[1][i], 0x80, 0x80, 0x80, 0, 0x1000);
        sub_40CBE0(&boxes[2][i], 0x80, 0x80, 0x80, 0, 0x1000);
    }
    if (screen != 3 || g_51B60D != 4)
        g_51B5E8[i] = value;
    if (show) {
        if ((screen != 3 || g_51B60D != 4) && i > 0 && g_51B5E8[i - 1] == g_51B5E8[i])
            sub_40CDA0(" = ", &boxes[0][i], 0xf4);
        else
            sub_40CDA0(g_473A28[i], &boxes[0][i], 0xf4);
        sub_40CDA0(sub_4097E0(slot), &boxes[1][i], 0xf4);
        sub_40CDA0(g_519BD2, &boxes[2][i], 0xf4);
    }
}

void sub_41AF70(int screen, s16 x, s16 y)
{
    int offset;
    int i;
    int v;
    int mode;
    s16 top;

    offset = sub_458060(g_519DF8.offsetTween);
    switch (g_519DF8.state) {
    case 0:
        if (!sub_458010(g_51B5E5) && !sub_458010(g_51B5E6)) {
            g_519DF8.state = 1;
            sub_458210(&g_519DF8.offsetTween, 3, 0xc, 0, 0, 0x140, 1);
        }
        break;
    case 1:
        if (!sub_458010(g_519DF8.offsetTween)) {
            g_519DF8.state = 2;
            g_519DF8.wait = 0;
        }
        break;
    case 2:
        if (g_519DF8.wait > 0) {
            g_519DF8.wait--;
        } else if (g_519DF8.points[g_519DF8.row]) {
            sub_41B230(g_519DF8.row, 1);
            g_519DF8.wait = 1;
            g_519DF8.points[g_519DF8.row]--;
        } else {
            sub_458210(&g_519DF8.pointTween, 3, 0xc, 0, 0, 0x140, 1);
            g_519DF8.state = 3;
        }
        break;
    case 3:
        if (!sub_458010(g_519DF8.pointTween)) {
            g_519DF8.row--;
            if (g_519DF8.row < 0) {
                sub_417350(5, 0, 0);
                sub_416780();
                sub_458210(&g_51B5E6, 0, 1, 0, 0, 0, 1);
                sub_41AA40(g_519DF8.drivers, 5, y);
                return;
            }
            sub_458210(&g_519DF8.pointTween, 0, 1, 0, 0, 0, 1);
            g_519DF8.state = 1;
        }
        break;
    }
    if (screen == 3 && ((mode = g_473580->field_6C) == 1 || (mode >= 6 && mode <= 7)))
        top = y + 0x10;
    else
        top = y;
    for (i = 0; i < g_50D2B4; i++) {
        if (i > g_519DF8.row)
            v = offset;
        else if (i == g_519DF8.row)
            v = sub_458060(g_519DF8.pointTween);
        else
            v = 0;
        sub_40CCA0(&g_519DF8.totals[0][i], x, v);
        sub_40CCA0(&g_519DF8.totals[1][i], x, v);
        sub_40CCA0(&g_519DF8.totals[2][i], x, v);
        sub_40CCA0(&g_519DF8.drivers[0][i], top, 0);
        sub_40CCA0(&g_519DF8.drivers[1][i], top, 0);
        sub_40CCA0(&g_519DF8.drivers[2][i], top, 0);
    }
    sub_41AA40(g_519DF8.totals, 3, x);
    sub_4160B0();
    sub_41AA40(g_519DF8.drivers, 5, top);
    sub_415AF0(0);
}

void sub_41B230(int i, s16 points)
{
    if (g_50D2F8) {
        g_473580->field_297E[g_473580->slots[i * 2].field_A >> 1] += points;
    } else {
        switch (g_473580->field_6C) {
        case 3:
        case 5:
        case 9:
            g_473580->players[g_473580->slots[i].field_A].field_370 += points;
            break;
        case 4:
        case 6:
            g_473580->players[g_473580->slots[i].field_A].field_36E += points;
            break;
        }
    }
    switch (g_473580->field_6C) {
    case 4:
    case 6:
        sub_41D070(0x3c, 0, 0, 0x7f, 0);
        break;
    default:
        sub_41D070(0x3d, 0, 0, 0x7f, 0);
        break;
    }
}

/* Set while the race that just ended cannot enter the record tables. */
static __inline u8 noRecords(void)
{
    u8 off;

    if (g_50D33C || g_50D338 || g_50D348)
        off = 1;
    else
        off = 0;
    return off;
}

/* Records the times of the race that just ended. */
void sub_41B320(void)
{
    int i;

    if (!noRecords()) {
        switch (g_473580->field_6C) {
        case 2:
        case 3:
        case 4:
            for (i = 0; i < g_473580->field_6A; i++) {
                switch (g_473580->field_6B) {
                case 1:
                    if (g_473580->players[g_473580->slots[i].field_A].field_C[g_473580->field_72] > g_473580->slots[i].field_0) {
                        g_473580->players[g_473580->slots[i].field_A].field_C[g_473580->field_72] = g_473580->slots[i].field_0;
                        g_473580->players[g_473580->slots[i].field_A].field_2BC[g_473580->field_72] = sub_41B760();
                        if (TRACK_BESTS[g_473580->field_72].best[0].time > g_473580->slots[i].field_0) {
                            TRACK_BESTS[g_473580->field_72].best[0].time = g_473580->slots[i].field_0;
                            strcpy(TRACK_BESTS[g_473580->field_72].best[0].name, sub_4097E0(i));
                        }
                    }
                    break;
                case 3:
                    if (g_473580->players[g_473580->slots[i].field_A].field_B8[g_473580->field_72] > g_473580->slots[i].field_4) {
                        g_473580->players[g_473580->slots[i].field_A].field_B8[g_473580->field_72] = g_473580->slots[i].field_4;
                        g_473580->players[g_473580->slots[i].field_A].field_2E7[g_473580->field_72] = sub_41B760();
                        if (TRACK_BESTS[g_473580->field_72].best[1].time > g_473580->slots[i].field_4) {
                            TRACK_BESTS[g_473580->field_72].best[1].time = g_473580->slots[i].field_4;
                            strcpy(TRACK_BESTS[g_473580->field_72].best[1].name, sub_4097E0(i));
                        }
                    }
                    break;
                }
            }
            break;
        case 11:
            switch (g_473580->field_6B) {
            case 1:
                if (g_473580->players[g_473580->slots[0].field_A].field_164[g_473580->field_72] > g_473580->slots[0].field_0) {
                    g_473580->players[g_473580->slots[0].field_A].field_164[g_473580->field_72] = g_473580->slots[0].field_0;
                    g_473580->players[g_473580->slots[0].field_A].field_312[g_473580->field_72] = sub_41B760();
                    if (TRACK_BESTS[g_473580->field_72].best[2].time > g_473580->slots[0].field_0) {
                        TRACK_BESTS[g_473580->field_72].best[2].time = g_473580->slots[0].field_0;
                        strcpy(TRACK_BESTS[g_473580->field_72].best[2].name, sub_4097E0(0));
                    }
                }
                break;
            case 3:
                if (g_473580->players[g_473580->slots[0].field_A].field_210[g_473580->field_72] > g_473580->slots[0].field_4) {
                    g_473580->players[g_473580->slots[0].field_A].field_210[g_473580->field_72] = g_473580->slots[0].field_4;
                    g_473580->players[g_473580->slots[0].field_A].field_33D[g_473580->field_72] = sub_41B760();
                    if (TRACK_BESTS[g_473580->field_72].best[3].time > g_473580->slots[0].field_4) {
                        TRACK_BESTS[g_473580->field_72].best[3].time = g_473580->slots[0].field_4;
                        strcpy(TRACK_BESTS[g_473580->field_72].best[3].name, sub_4097E0(0));
                    }
                }
                break;
            }
            break;
        }
    }
    g_50D598 = g_592E20;
    g_50D594 = g_592E18;
    sub_41C470();
    sub_41C800();
    sub_414DE0();
    sub_43CB00();
}

u8 sub_41B760(void)
{
    return (g_50D340 != 0) | (g_539D80 << 3);
}
