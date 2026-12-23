/* The screen shown before a race, with the players' standings and records. */
#include <stdio.h>
#include <string.h>
#include "options.h"

typedef struct TrackInfo {
    void *field_0;
    void *field_4;
    u8 field_8[0xC];
} TrackInfo; /* 0x14 */

extern TrackInfo g_46C5E0[];
extern u8 g_46C5B0[];
/* 64 bytes of records per course, which follow slots[8] in the game state */
typedef struct CourseRecord {
    int singleLap;
    u8 field_4[0xC];
    int race;
    u8 field_14[0xC];
    int field_20; /* the test drive records */
    u8 field_24[0xC];
    int field_30;
    u8 field_34[0xC];
} CourseRecord; /* 0x40 */

#define COURSE_RECORDS ((CourseRecord *)&g_473580->slots[8])

extern char g_519BD2[];
extern int g_58F868;
extern int g_46DA48;
extern int g_46E658;
extern int g_4706B8;
extern u8 g_51763C[];
extern u8 g_517650[];
extern int g_4F7310[0x6A6];
extern int g_519B78[0x6A6];
extern int g_519B98;
typedef struct CourseCursor {
    u8 group;
    u8 course[8]; /* the course picked in each group */
} CourseCursor;

extern CourseCursor g_519B1E;
extern u8 g_519B2A[8];
extern TextBox g_519C50;
extern TextBox g_519C74;
extern TextBox g_519C98;
extern TextBox g_519CBC;
extern TextBox g_519CE0;
extern TextBox g_519D04;
extern Panel g_519D38;
extern Panel g_519D78;
extern Panel g_519DB8;
extern Panel g_519DF8;
extern Panel g_519E38;
extern u8 g_519E78;
extern u8 g_519E79;
extern u8 g_51A848;
extern u8 g_51A849;
extern u8 g_51A84A;
extern u8 g_51A84B;
extern u8 g_51A84C;
extern u8 g_51A84F;
extern u8 g_51A850;
extern u8 g_51A851;
extern u16 g_51A854;
extern u16 g_51A856;
extern u8 g_51B610;
extern int g_51B794;
extern int g_50D2B0;
extern int g_50D2B4;
extern int g_50D2B8;
extern int g_50D2CC;
extern int g_50D2F4;
extern int g_50D2F8;
extern int g_50D594;
extern int g_50D598;
extern int g_58FCD8;
extern int g_58FCDC;
extern s16 g_592638[];
extern int g_519C4C;
extern char g_519C36[];


void sub_4098F0(void);
char *sub_409AF0(int car);
void sub_414DE0(void);
void sub_414F50(void);
void sub_414F70(void);
void sub_4151B0(int a);
void sub_415230(int a, s16 b);
void sub_415280(void *a, void *b);
void sub_415630(int a);
void sub_415640(void);
void sub_423000(u16 event);
void sub_435090(void);
void sub_435870(void);
int sub_433E20(int group, int index);
int sub_437F60(void);
void sub_43CB00(void);
void sub_43CBF0(int time, char *text);
int sub_45CCC0(void);
void sub_45CCE0(void);

void sub_415400(void);
void sub_415420(void);
void sub_415440(void);
void sub_415460(void);
void sub_423C20(void);
int sub_423CB0(int timeout);
int sub_434160(int group);
int sub_434FF0(void);
void sub_4351D0(void);
void sub_435210(void);
void sub_435290(void);
void sub_4352D0(void);
void sub_455180(s16 value);

void sub_4391B0(int event);
int sub_4397E0(int group);
void sub_43A110(void);

extern Sprite *g_519D2C;
extern Sprite *g_519D30;
extern int g_519B60;
extern s8 g_519B28;
extern s8 g_519B29;
extern char g_592B0C[];

void sub_4386F0(char *text, int first);
void sub_4387E0(char *text, int i);
int sub_438B40(s16 x, s16 y);
void sub_43CBD0(char *source, char *text);
int sub_43CC70(void);
int sub_439810(void);
char *sub_45C990(int tournament);
int sub_45CCB0(int tournament);

/* Slides in and draws the pre-race screen; returns nonzero once it has settled.
 * m.py reports only the "SPRINT" literal here, whose mangled name it reads as an address. */
int sub_437F60(void)
{
    s16 x = sub_458060(g_51A848);
    s16 y = sub_458060(g_51A849);
    int slide;
    int iconX;
    int iconY;

    if (!g_50D2F4 && g_473580->field_6C == 10)
        return sub_438B40(x, y);

    sub_40CCA0(&g_519C50, y, 0);
    sub_40CCA0(&g_519C74, 0, y);
    sub_40CCA0(&g_519C98, -y, 0);
    sub_40CCA0(&g_519CBC, -y, 0);
    sub_40CCA0(&g_519CE0, y, 0);
    sub_40CCA0(&g_519D04, y, 0);

    switch (g_51A856) {
    case 13:
    case 17:
    case 20:
    case 26:
        sub_43C1B0(g_519D2C, 0xFE, -100 - x, -60 - (s16)(x / 2));
        break;
    default:
        sub_43C1B0(g_519D2C, 0xFE, -100 - x, (s16)(x / 2) - 60);
        break;
    }

    if (g_51A84F) {
        slide = sub_458060(g_51A84C);
        sub_458060(g_51A84B);
        switch (g_51A856) {
        case 0:
        case 22:
        case 24:
        case 27:
            iconX = g_519B28 - x - 32;
            iconY = (s16)(x / 2) + g_519B29 - 16 + slide;
            break;
        case 20:
        case 26:
            iconX = g_519B28 - x - 32;
            iconY = g_519B29 - (s16)(x / 2) - 16 + slide;
            break;
        default:
            iconX = g_519B28 - 32;
            iconY = g_519B29 - 16 + slide;
            break;
        }
        sub_43C1B0(g_519D30, 10, iconX, iconY);
    }

    g_519B60 = sub_4551E0();
    if (g_51A850) {
        g_519C74.alignX = 0;
        sub_43CBD0(g_46C5E0[g_473580->field_72].field_0, g_519BD2);
        sub_40CDA0(g_519BD2, &g_519C74, 0xFB);
        g_519C74.alignX = 1;
        if (sub_439810())
            g_51A850 = 0;
    } else {
        sub_40CDA0("LOADING, PLEASE WAIT...", &g_519C74, 0xFB);
        if (g_50D2F4) {
            sub_40CDA0("DEMO MODE", &g_519C50, 0xFB);
        } else {
            if (g_473580->field_6C != 8) {
                sub_4386F0(g_519BD2, 0);
                sub_40CDA0(g_519BD2, &g_519C98, 0xFB);
                sub_4387E0(g_519BD2, 0);
                sub_40CDA0(g_519BD2, &g_519CBC, 0xFB);
                sub_4386F0(g_519BD2, 1);
                sub_40CDA0(g_519BD2, &g_519CE0, 0xFB);
                sub_4387E0(g_519BD2, 1);
                sub_40CDA0(g_519BD2, &g_519D04, 0xFB);
            }
            if (g_473580->field_6D == 4) {
                if (g_473580->field_6C == 6)
                    sprintf(g_519BD2, "%s\n%s TOURNAMENT\n%s: 1ST TO %d WINS", g_592B0C,
                            g_473580->field_6E ? "SPRINT" : "BATTLE", sub_45C990(g_473580->field_2974),
                            sub_45CCB0(g_473580->field_2974));
                else
                    sprintf(g_519BD2, "%s\n%s SINGLE RACE\n", g_592B0C,
                            g_473580->field_6E ? "SPRINT" : "BATTLE");
            } else {
                switch (g_473580->field_6C) {
                case 0:
                    sprintf(g_519BD2, "CHALLENGE\n%s", sub_45C990(g_473580->field_2974));
                    break;
                case 1:
                    sprintf(g_519BD2, "HEAD-TO-HEAD\n%s", sub_45C990(g_473580->field_2974));
                    break;
                case 2:
                    sub_43CBF0(sub_43CC70(), g_519C36);
                    sprintf(g_519BD2, "TT CHALLENGE\n%s\n%d LAP TARGET\nTIME:\n%s",
                            sub_45C990(g_473580->field_2974), g_473580->field_6B, g_519C36);
                    break;
                case 3:
                case 4:
                    if (g_473580->field_6B == 1)
                        sub_43CBF0(COURSE_RECORDS[g_473580->field_72].singleLap, g_519C36);
                    else
                        sub_43CBF0(COURSE_RECORDS[g_473580->field_72].race, g_519C36);
                    if (g_473580->field_6C == 3)
                        sprintf(g_519BD2, "%d PLAYER TT SINGLE RACE\n%d LAP RECORD:\n%s",
                                g_473580->field_6A, g_473580->field_6B, g_519C36);
                    else
                        sprintf(g_519BD2, "%d PLAYER TT TOURNAMENT\n1ST TO %d WINS\n%s\n%d LAP RECORD:\n%s",
                                g_473580->field_6A, sub_45CCB0(g_473580->field_2974),
                                sub_45C990(g_473580->field_2974), g_473580->field_6B, g_519C36);
                    break;
                case 5:
                    if (g_473580->field_6D == 2)
                        sprintf(g_519BD2, "%d PLAYER TEAMS SINGLE RACE", g_473580->field_6A);
                    else
                        sprintf(g_519BD2, "%d PLAYER SINGLE RACE", g_473580->field_6A);
                    break;
                case 6:
                    if (g_473580->field_6D == 2)
                        sprintf(g_519BD2, "%d PLAYER TEAMS TOURNAMENT\n1ST TO %d WINS\n%s", g_473580->field_6A,
                                sub_45CCB0(g_473580->field_2974), sub_45C990(g_473580->field_2974));
                    else
                        sprintf(g_519BD2, "%d PLAYER TOURNAMENT\n1ST TO %d WINS\n%s", g_473580->field_6A,
                                sub_45CCB0(g_473580->field_2974), sub_45C990(g_473580->field_2974));
                    break;
                case 7:
                    sprintf(g_519BD2, "%d PLAYER KEEPSIES", g_473580->field_6A);
                    break;
                case 8:
                    if (g_473580->field_6A == 4)
                        strcpy(g_519BD2, "KNOCKOUT SEMI-FINALS");
                    else
                        strcpy(g_519BD2, "KNOCKOUT QUARTER-FINALS");
                    break;
                case 9:
                    sprintf(g_519BD2, "%d PLAYER SHARE", g_473580->field_6A);
                    break;
                case 11:
                    if (g_473580->field_6B == 1)
                        sub_43CBF0(COURSE_RECORDS[g_473580->field_72].field_20, g_519C36);
                    else
                        sub_43CBF0(COURSE_RECORDS[g_473580->field_72].field_30, g_519C36);
                    sprintf(g_519BD2, "TEST DRIVE\n%d LAP RECORD:\n%s", g_473580->field_6B, g_519C36);
                    break;
                default:
                    g_519BD2[0] = 0;
                    break;
                }
            }
            sub_40CDA0(g_519BD2, &g_519C50, 0xFB);
        }
    }

    if (g_519B60 && !sub_458010(g_51A84A) && !sub_458010(g_51A848) && !sub_458010(g_51A84C) &&
        !sub_458010(g_51A84B) && !g_51A850)
        return 1;
    return 0;
}

/* NONMATCHING: the copy of the first index and the clearing of the text are scheduled differently; registers differ in the team branch */
void sub_4386F0(char *text, int first)
{
    int i = first;

    if (g_473580->field_6D == 4) {
        *text = 0;
        for (; i < g_50D2B4; i += 2)
            text += sprintf(text, "%s\n\n", sub_4097E0(i));
        text[-1] = 0;
    } else {
        *text = 0;
        if (g_50D2F8) {
            for (; i < g_473580->field_6A / 2; i += 2)
                text += sprintf(text, "%s\n\n", sub_4097E0(i * 2));
            text[-1] = 0;
        } else {
            for (; i < g_473580->field_6A; i += 2)
                text += sprintf(text, "%s\n\n", sub_4097E0(i));
            text[-1] = 0;
        }
    }
}

/* NONMATCHING: the three loop comparisons have their operands the other way round */
void sub_4387E0(char *text, int i)
{
    int count;

    if (g_473580->field_6D == 4) {
        *text = 0;
        for (; g_50D2B4 > i; i += 2) {
            if (g_473580->field_6C == 6)
                text += sprintf(text, "\n%s %d\n", "WINS", g_592638[i]);
            else
                text += sprintf(text, "\n%s %d\n", "RANK", g_592638[i]);
        }
    } else {
        if (g_50D2F8)
            count = g_473580->field_6A / 2;
        else
            count = g_473580->field_6A;
        *text = 0;
        for (; count > i; i += 2) {
            switch (g_473580->field_6C) {
            case 0:
            case 1:
            case 2:
                text += sprintf(text, "\n%s %d\n", "LIVES", g_473580->field_2976);
                break;
            case 3:
                if (g_473580->field_6B == 1)
                    sub_43CBF0(g_473580->players[g_473580->slots[i].field_A].field_164[g_473580->field_72],
                               g_519C36);
                else
                    sub_43CBF0(g_473580->players[g_473580->slots[i].field_A].field_210[g_473580->field_72],
                               g_519C36);
                text += sprintf(text, "\n%s\n", g_519C36);
                break;
            case 4:
            case 6:
                if (g_473580->field_6D == 2)
                    text += sprintf(text, "\n%s %d\n", "WINS", (u16)g_473580->field_297E[i]);
                else
                    text += sprintf(text, "\n%s %d\n", "WINS",
                                    (u16)g_473580->players[g_473580->slots[i].field_A].field_36E);
                break;
            case 5:
            case 9:
                if (g_50D2F8)
                    text += sprintf(text, "\n%s %d\n", "PTS", (u16)g_473580->field_297E[i]);
                else
                    text += sprintf(text, "\n%s %d\n", "PTS",
                                    (u16)g_473580->players[g_473580->slots[i].field_A].field_370);
                break;
            case 7:
                text += sprintf(text, "\n%s (%d)\n",
                                sub_409AF0((s8)g_473580->field_76[i]),
                                g_473580->players[g_473580->slots[i].field_A]
                                    .field_372[(s8)g_473580->field_76[i] * 12 + 0x28]);
                break;
            case 11:
                if (g_473580->field_6B == 1)
                    sub_43CBF0(g_473580->players[g_473580->slots[i].field_A].field_164[g_473580->field_72],
                               g_519C36);
                else
                    sub_43CBF0(g_473580->players[g_473580->slots[i].field_A].field_210[g_473580->field_72],
                               g_519C36);
                text += sprintf(text, "\n%s\n", g_519C36);
                break;
            }
        }
    }
    text[-1] = 0;
}

extern Sprite *g_519D28;
extern Sprite *g_519E80;
extern Sprite *g_5934E4;
extern struct Surface {
    u8 field_0[0x30];
    int field_30; /* first of the sprites to use */
} *g_5940FC;
extern u8 g_470618;
extern s16 g_4705C8[];
extern s16 g_4705D8[];
extern s16 g_4705E8[];
extern u8 g_519B1C;
extern u8 g_519B1D;
extern u8 g_519E7C;
extern u8 g_519E7D;
extern u8 g_519E7E;
extern int g_50D2A0;
void sub_45CE60(int a);
void sub_45EED0(int a, int b);

/* The menu that drops in over the screen: five entries with a tick against those done. */
int sub_438B40(s16 x, s16 y)
{
    int done;
    int result = 0;
    u8 bit = 1;
    int i;
    u16 buttons;

    switch (g_519E7D) {
    case 0:
    case 1:
    case 2:
        done = sub_4551E0();
        sub_43C1B0(g_519E80, 1, -(g_519E80->width >> 1), x - (g_519E80->height >> 1) + 0x10);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        sub_43C1B0(g_519D28, 2, -(g_519D28->width >> 1), x - (g_519D28->height >> 1));
        if (g_470618 >= 4)
            sub_43C1B0(g_519D28 + 1, 1, 0x1A - (g_519D28->width >> 1) - g_470618,
                       g_4705E8[g_519B1D] - (g_519D28->height >> 1) + x);
        else
            sub_43C1B0(g_519D28 + 1, 1, g_470618 - (g_519D28->width >> 1) + 0x12,
                       g_4705E8[g_519B1D] - (g_519D28->height >> 1) + x);
        for (i = 0; i < 5; i++, bit <<= 1) {
            if (bit & g_519B1C)
                sub_43C1B0(g_519D28 + 2, 1, g_4705D8[i] - (g_519D28->width >> 1),
                           g_4705C8[i] - (g_519D28->height >> 1) + x - 4);
        }
        if ((g_519E7D == 5 || g_519E7D == 6 || g_519E7D == 7) && !g_50D2A0)
            sub_43C1B0(g_519D28 + 3, 1, -(g_519D28[3].width >> 1), y + 0x3C);
        break;
    }

    switch (g_519E7D) {
    case 0:
        if (!sub_458010(g_51A848) && done) {
            sub_45CE60(100);
            g_519E7D = 1;
        }
        break;
    case 1:
        if (!sub_45CCC0()) {
            g_519D28 = &g_5934E4[g_5940FC->field_30];
            sub_458210(&g_51A848, 3, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            g_519E7D = 2;
            sub_415460();
        }
        break;
    case 2:
        if (!sub_458010(g_51A848) && done) {
            g_519E7D = 3;
            sub_458210(&g_51A848, 2, 12, 0, 320, 0, 1);
            sub_415440();
        }
        break;
    case 3:
        if (!sub_458010(g_51A848)) {
            g_519E7E = 0;
            for (i = 0; i < 5; i++) {
                if (g_519B1C & (1 << i))
                    g_519E7E++;
            }
            g_519E7D = 4;
        }
        break;
    case 4:
        buttons = sub_409BB0(sub_451180(0), 5);
        g_470618 = (g_470618 + 1) % 8;
        if (buttons & 0x140) {
            if (g_519B1D == 5) {
                g_519E7D = 6;
                g_50D2A0 = 1;
                sub_458210(&g_51A84A, 0, 12, 50, 48, 0, 1);
                sub_458210(&g_51A849, 3, 12, 50, 0, 320, 1);
                sub_458210(&g_51A848, 3, 12, 50, 0, 320, 1);
                sub_458210(&g_519E7C, 0, 50, 0, 0, 0, 0);
                sub_45EED0(g_46DA48 + 2, 0);
            } else {
                g_519E7D = 5;
                g_50D2B8 = g_519B1D + 41;
                sub_458210(&g_51A849, 0, 1, 0, 0, 0, 1);
            }
            sub_415420();
        }
        if ((buttons & 4) && g_519B1D != 0) {
            sub_415400();
            if (g_519B1D == 5 && g_519E7E < 5)
                g_519B1D = g_519E7E;
            else
                g_519B1D--;
        }
        if ((buttons & 8) && g_519B1D <= g_519E7E) {
            sub_415400();
            if (g_519B1D == g_519E7E)
                g_519B1D = 5;
            else
                g_519B1D++;
        }
        break;
    case 5:
        if (!sub_458010(g_51A849))
            result = 1;
        break;
    case 6:
        sub_458060(g_519E7C);
        if (!sub_458010(g_519E7C)) {
            sub_415460();
            g_519E7D = 7;
        }
        break;
    case 7:
        if (!sub_458010(g_51A849))
            result = 1;
        break;
    }
    return result;
}

void sub_4390B0(void)
{
    int i;

    if (sub_45CCC0())
        sub_45CCE0();
    if (g_51A851) {
        if (g_473580->field_6C == 9) {
            g_50D2B4 = g_473580->field_6A;
            g_50D2B0 = g_50D2B4;
            sub_4098F0();
        }
        for (i = 0; g_50D2B4 > i; i++) {
            g_473580->slots[i].field_0 = 0x7FFFFFFF;
            g_473580->slots[i].field_4 = 0x7FFFFFFF;
            g_473580->slots[i].field_9 = i;
            g_473580->slots[i].field_8 = i + 1;
            if (g_50D2F8)
                g_473580->slots[i].field_A = i;
        }
        sub_414F50();
    }
    sub_414DE0();
    g_50D598 = g_58FCDC;
    g_50D594 = g_58FCD8;
    g_51B610 = g_50D2B8;
    g_50D2CC = g_473580->field_6C == 10;
}

void sub_4391B0(int event)
{
    g_51A854 = event;
    switch (event) {
    case 19:
        sub_415420();
        sub_458210(&g_519E78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_51A849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_51A848, 3, 12, 0, 0, -320, 1);
        g_51A856 = 20;
        sub_415460();
        break;
    case 20:
        if (g_473580->field_6D != 4 || g_46E658) {
            g_519B1E.group = sub_4397E0((g_519B1E.group + 7) % 8);
            g_473580->field_72 = sub_433E20(g_519B1E.group, g_519B1E.course[g_519B1E.group]);
        }
        sub_4351D0();
        sub_435210();
        sub_435290();
        g_58F868 = 1;
        sub_458210(&g_519E78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_51A849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_51A848, 2, 12, 0, 320, 0, 1);
        sub_415440();
        g_51A856 = 13;
        sub_415280("SELECT\nCOURSE", g_46C5E0[g_473580->field_72].field_4);
        break;
    case 21:
        sub_415420();
        sub_458210(&g_519E78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_51A849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_51A848, 3, 12, 0, 0, -320, 1);
        g_51A856 = 22;
        sub_415460();
        break;
    case 22:
        if (g_473580->field_6D != 4 || g_46E658) {
            g_519B1E.course[g_519B1E.group] = (g_519B1E.course[g_519B1E.group] - 1 + g_519B2A[g_519B1E.group]) % g_519B2A[g_519B1E.group];
            g_473580->field_72 = sub_433E20(g_519B1E.group, g_519B1E.course[g_519B1E.group]);
        }
        sub_4351D0();
        sub_435210();
        sub_435290();
        g_58F868 = 1;
        sub_458210(&g_519E78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_51A849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_51A848, 2, 12, 0, 320, 0, 1);
        sub_415440();
        g_51A856 = 14;
        sub_415280("SELECT\nCOURSE", g_46C5E0[g_473580->field_72].field_4);
        break;
    case 23:
        sub_415420();
        sub_458210(&g_519E78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_51A849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_51A848, 3, 12, 0, 0, 320, 1);
        g_51A856 = 24;
        sub_415460();
        break;
    case 24:
        if (g_473580->field_6D != 4 || g_46E658) {
            g_519B1E.course[g_519B1E.group] = (g_519B1E.course[g_519B1E.group] + 1) % g_519B2A[g_519B1E.group];
            g_473580->field_72 = sub_433E20(g_519B1E.group, g_519B1E.course[g_519B1E.group]);
        }
        sub_4351D0();
        sub_435210();
        sub_435290();
        g_58F868 = 1;
        sub_458210(&g_519E78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_51A849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_51A848, 2, 12, 0, -320, 0, 1);
        sub_415440();
        g_51A856 = 16;
        sub_415280("SELECT\nCOURSE", g_46C5E0[g_473580->field_72].field_4);
        break;
    case 25:
        sub_415420();
        sub_458210(&g_519E78, 0, 12, 0, 128, 0, 1);
        sub_458210(&g_51A849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_51A848, 3, 12, 0, 0, 320, 1);
        g_51A856 = 26;
        sub_415460();
        break;
    case 26:
        if (g_473580->field_6D != 4 || g_46E658) {
            g_519B1E.group = sub_434160((g_519B1E.group + 1) % 8);
            g_473580->field_72 = sub_433E20(g_519B1E.group, g_519B1E.course[g_519B1E.group]);
        }
        sub_4351D0();
        sub_435210();
        sub_435290();
        g_58F868 = 1;
        sub_458210(&g_519E78, 0, 12, 0, 0, 128, 1);
        sub_458210(&g_51A849, 2, 12, 0, 320, 0, 1);
        sub_458210(&g_51A848, 2, 12, 0, -320, 0, 1);
        sub_415440();
        g_51A856 = 17;
        sub_415280("SELECT\nCOURSE", g_46C5E0[g_473580->field_72].field_4);
        break;
    case 27:
        sub_415420();
        sub_415460();
        sub_458210(&g_51A849, 3, 12, 0, 0, 320, 1);
        sub_458210(&g_519E79, 3, 12, 0, 0, 320, 1);
        if (sub_434FF0() || g_51B610 != g_50D2B8)
            sub_4557C0(6, 1);
        else
            sub_4557C0(6, 3);
        if (g_51B610 == g_50D2B8)
            sub_458210(&g_51A848, 3, 12, 0, 0, 320, 1);
        g_51A856 = 0;
        break;
    }
}

int sub_4397E0(int group)
{
    while (!g_519B2A[group])
        group = (group + 7) % 8;
    return group;
}

int sub_439810(void)
{
    u16 pressed = sub_409BB0(sub_450EB0(), 5);
    s16 y = sub_458060(g_519E79);

    if (!g_51A84F) {
        sub_4352D0();
        sub_458210(&g_51A84C, 4, 6, 0, -256, 0, 1);
        sub_458210(&g_51A84B, 2, 6, 0, 0, 0x1000, 1);
    }
    switch (g_51A854) {
    case 12:
        if (!sub_458010(g_51A848)) {
            g_51A854 = 18;
            g_51A856 = 15;
        }
        break;
    case 13:
        if (g_473580->field_6D != 4 || g_46E658) {
            if (pressed & 1) {
                sub_415400();
                g_51A854 = 14;
            }
            if (pressed & 8) {
                sub_415400();
                g_51A854 = 15;
            }
            if (pressed & 2) {
                sub_415400();
                g_51A854 = 16;
            }
            if (pressed & 0x140)
                sub_4391B0(19);
        }
        break;
    case 14:
        if (g_473580->field_6D != 4 || g_46E658) {
            if (pressed & 4) {
                sub_415400();
                g_51A854 = 13;
            }
            if (pressed & 2) {
                sub_415400();
                g_51A854 = 15;
            }
            if (pressed & 8) {
                sub_415400();
                g_51A854 = 17;
            }
            if (pressed & 0x140)
                sub_4391B0(21);
        }
        break;
    case 15:
        if (g_473580->field_6D != 4 || g_46E658) {
            if (pressed & 1) {
                sub_415400();
                g_51A854 = 14;
            }
            if (pressed & 2) {
                sub_415400();
                g_51A854 = 16;
            }
            if (pressed & 4) {
                sub_415400();
                g_51A854 = 13;
            }
            if (pressed & 8) {
                sub_415400();
                g_51A854 = 17;
            }
            if (pressed & 0x140)
                sub_4391B0(27);
        }
        break;
    case 16:
        if (g_473580->field_6D != 4 || g_46E658) {
            if (pressed & 4) {
                sub_415400();
                g_51A854 = 13;
            }
            if (pressed & 1) {
                sub_415400();
                g_51A854 = 15;
            }
            if (pressed & 8) {
                sub_415400();
                g_51A854 = 17;
            }
            if (pressed & 0x140)
                sub_4391B0(23);
        }
        break;
    case 17:
        if (g_473580->field_6D != 4 || g_46E658) {
            if (pressed & 1) {
                sub_415400();
                g_51A854 = 14;
            }
            if (pressed & 4) {
                sub_415400();
                g_51A854 = 15;
            }
            if (pressed & 2) {
                sub_415400();
                g_51A854 = 16;
            }
            if (pressed & 0x140)
                sub_4391B0(25);
        }
        break;
    case 18:
        if (g_473580->field_6D == 4) {
            if (g_46E658) {
                if (sub_423CB0(5000))
                    sub_4391B0(g_51A856);
                sub_423C20();
            }
        } else {
            sub_4391B0(g_51A856);
        }
        break;
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        if (!sub_458010(g_51A848))
            g_51A854 = 18;
        break;
    case 27:
        if (!sub_458010(g_519E79)) {
            if (g_51B610 != g_50D2B8) {
                sub_458210(&g_51A849, 2, 12, 0, 320, 0, 1);
                sub_4557C0(5, 1);
                sub_415440();
            }
            sub_415280(g_46C5E0[g_473580->field_72].field_0, g_46C5E0[g_473580->field_72].field_4);
            return 1;
        }
        break;
    }
    if (g_473580->field_6D == 4)
        sub_423000(g_51A854);
    sub_455180(sub_458060(g_519E78));
    sub_4323C0(&g_519D38, 0, y);
    sub_4323C0(&g_519D78, 0, y);
    sub_4323C0(&g_519DB8, 0, y);
    sub_4323C0(&g_519DF8, 0, y);
    sub_4323C0(&g_519E38, 0, y);
    sub_4328F0(&g_519D38, g_51A854 == 13, 0x1800);
    sub_4328F0(&g_519D78, g_51A854 == 14, 0x1800);
    sub_4328F0(&g_519DB8, g_51A854 == 15, 0x1800);
    sub_4328F0(&g_519DF8, g_51A854 == 16, 0x1800);
    sub_4328F0(&g_519E38, g_51A854 == 17, 0x1800);
    sub_432560("^", &g_519D38, 0xFD);
    sub_432560("<", &g_519D78, 0xFD);
    sub_432560("OK", &g_519DB8, 0xFD);
    sub_432560(">", &g_519DF8, 0xFD);
    sub_432560("v", &g_519E38, 0xFD);
    if (g_473580->field_6C == 3) {
        if (g_473580->field_6B == 1)
            sub_43CBF0(COURSE_RECORDS[sub_433E20(g_519B1E.group, g_519B1E.course[g_519B1E.group])].singleLap, g_519C36);
        else
            sub_43CBF0(COURSE_RECORDS[sub_433E20(g_519B1E.group, g_519B1E.course[g_519B1E.group])].race, g_519C36);
        sprintf(g_519BD2, "%d LAP RECORD:\n%s", g_473580->field_6B, g_519C36);
        sub_40CDA0(g_519BD2, &g_519C50, 0xFB);
    }
    return 0;
}

void sub_439E50(void)
{
    sub_458410();
    sub_414F70();
    sub_435870();
    g_519B98 = 0;
    g_51A84F = 0;
    if (!g_50D2F4
        && (g_473580->field_6C == 11 || g_473580->field_6C == 3 || g_473580->field_6C == 5
            || g_473580->field_6C == 9 || g_473580->field_6C == 7
            || (g_473580->field_6C == 8 && g_473580->field_6A <= 4 && g_473580->field_29A1 == 1
                && !g_473580->field_29A2)
            || (g_473580->field_6C == 8 && g_473580->field_6A > 4 && !g_473580->field_29A1
                && !g_473580->field_29A2)))
        g_51A850 = 1;
    else
        g_51A850 = 0;
    sub_458210(&g_51A848, 2, 12, 0, -320, 0, 1);
    sub_458210(&g_51A849, 2, 12, 0, 320, 0, 1);
    if (g_4706B8) {
        sub_458210(&g_51A84A, 0, 12, 0, 0, 48, 1);
        g_4706B8 = 0;
    } else {
        sub_458210(&g_51A84A, 0, 1, 0, 48, 48, 0);
    }
    sub_435090();
    sub_458210(&g_51A84C, 4, 6, 0, -256, 0, 1);
    sub_458210(&g_51A84B, 2, 6, 0, 0, 0x1000, 1);
    sub_4557C0(5, 3);
    sub_4151B0(0);
    sub_43CB00();
    sub_40CD30(&g_519C50, g_51763C, 2, 0, -160, -70, 304, 12);
    sub_40CD30(&g_519C74, g_517650, 1, 1, -136, 98, 272, 16);
    sub_40CD30(&g_519CE0, g_51763C, 2, 2, 48, -28, 96, 128);
    sub_40CD30(&g_519D04, g_51763C, 2, 2, 48, -29, 96, 128);
    sub_40CD30(&g_519C98, g_51763C, 0, 2, -144, -28, 96, 128);
    sub_40CD30(&g_519CBC, g_51763C, 0, 2, -144, -29, 96, 128);
    if (g_51A850) {
        sub_43A110();
    } else if (!g_50D2F4 && g_473580->field_6C == 10) {
        sub_415280("DRIVING\nSCHOOL", 0);
        sub_415630(0);
        sub_415640();
        g_51B610 = 0xFF;
        g_51B794 = 0;
    } else {
        sub_415280(g_46C5E0[g_473580->field_72].field_0, g_46C5E0[g_473580->field_72].field_4);
    }
    if (!g_50D2F4) {
        sub_415630(g_46DA48);
        sub_415640();
    }
}

void sub_43A110(void)
{
    int i;
    int j;

    sub_4323F0(&g_519D38, g_51763C, 108, 42, 24, 24);
    sub_4323F0(&g_519D78, g_51763C, 82, 68, 24, 24);
    sub_4323F0(&g_519DB8, g_51763C, 108, 68, 24, 24);
    sub_4323F0(&g_519DF8, g_51763C, 134, 68, 24, 24);
    sub_4323F0(&g_519E38, g_51763C, 108, 94, 24, 24);
    if (g_473580->field_6D == 4 && !g_46E658) {
        sub_432320(&g_519D38, 0x40);
        sub_432320(&g_519D78, 0x40);
        sub_432320(&g_519DB8, 0x40);
        sub_432320(&g_519DF8, 0x40);
        sub_432320(&g_519E38, 0x40);
    }
    g_51A854 = 18;
    g_51A856 = 12;
    if (g_473580->field_6D == 4)
        sub_423000(18);
    sub_458210(&g_519E78, 0, 1, 0, 128, 128, 0);
    sub_458210(&g_519E79, 2, 12, 0, 320, 0, 1);
    sub_415280("SELECT\nCOURSE", g_46C5E0[g_473580->field_72].field_4);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < g_519B2A[i]; j++) {
            if (sub_433E20(i, j) == g_473580->field_72) {
                g_519B1E.group = i;
                g_519B1E.course[i] = j;
                return;
            }
        }
    }
}

int sub_43A2D0(void)
{
    sub_415230(g_519C4C, sub_458060(g_51A84A));
    return sub_437F60();
}

int sub_43A2F0(void)
{
    if (sub_45CCC0())
        sub_45CCE0();
    memcpy(g_4F7310, g_519B78, sizeof(g_4F7310));
    if (g_51B610 == g_50D2B8)
        return 0;
    if (g_473580->field_6C != 10)
        g_50D2B8 = g_46C5B0[g_473580->field_72];
    return 1;
}
