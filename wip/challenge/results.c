/* The screens shown at the end of a challenge or tournament. */
#include "challenge.h"

typedef struct ModelSlot {
    int model;
    int field_4;
} ModelSlot; /* 0x8 */

extern u8 g_51A27C;                  /* tween id */
extern u8 g_51A27D;                  /* state of the challenge-completed screen */
extern u16 g_51A27E;
extern char g_51A280[];
extern ModelSlot g_51A1D0[2];        /* the spinning trophies */
extern TextBox g_51A234;
extern TextBox g_51A258;

void sub_461930(char *movie, int arg);
int sub_461770(char *movie, int arg);

void sub_417FE0(int screen, s16 x, s16 y)
{
    int done = 0;

    sub_458060(g_51A27C);
    switch (g_51A27D) {
    case 0:
        if (!sub_458010(g_51B5E5) && !sub_458010(g_51B5E6)) {
            sub_415A60(4);
            g_51A27D = 1;
            g_51A27E = 125;
        }
        break;
    case 1:
        if (g_51A27E > 0) {
            g_51A27E--;
        } else if (!sub_45CCC0()) {
            g_51B5DC = g_5940F0;
            sub_458210(&g_51A27C, TWEEN_LINEAR, 12, 0, 128, 64, 1);
            sub_458210(&g_51B5E6, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_415460();
            g_51A27D = 2;
        }
        break;
    case 2:
        if (!sub_458010(g_51A27C)) {
            sub_461930(g_51A280, g_51B5DC);
            g_51A27D = 3;
            sub_45CE60(0x6F);
        }
        break;
    }
    sub_40CCA0(&g_51A234, 0, -y);
    sub_40CCA0(&g_51A258, 0, y);
    sub_43C1B0(&g_5934E4[23 + g_5940FC->field_54], 0xF1, x - 0x43, -0x23);
    sub_43C1B0(g_51A1C8, 0xF4, x - 0x40, -0x20);
    switch (g_51A27D) {
    default:
        done = sub_461770(g_51A280, 0);
        break;
    case 0:
    case 1:
    case 2:
        switch (g_473580->field_6C) {
        case 0:
            strcpy(g_519BD2, "\nCHALLENGE\nCOMPLETED");
            break;
        case 1:
            strcpy(g_519BD2, "\nHEAD-TO-HEAD\nCOMPLETED");
            break;
        case 2:
            strcpy(g_519BD2, "TIME-TRIAL CHALLENGE\nCOMPLETED");
            break;
        }
        sub_40CDA0(g_519BD2, &g_51A234, 0xF4);
        if (sub_414CA0()) {
            sprintf(g_519BD2, "CONGRATULATIONS %s!!!\n", sub_4097E0(0));
            sub_40CDA0(g_519BD2, &g_51A258, 0xF4);
        }
        break;
    }
    if (g_51A27D == 3 && done && !g_50D2A0) {
        g_50D2A0 = 1;
        g_51B5D8 = 0;
        sub_417350(12, 1, 1);
        sub_4557C0(2, 3);
    }
}

void sub_418270(int screen, s16 x, s16 y)
{
    SVector position = {0, 0, 0, 0};

    sub_458060(g_51B5E4);
    if (g_51B60B) {
        g_519CD4.y += 45;
        position.x = 200;
        position.y = sub_458060(g_51A667) + 75;
        position.z = 1000;
        sub_41C850(g_519CF0, &position, &g_519CD4);
        sub_41C710(&g_4CDCB0[g_519CF0], &g_519B78);
    } else if (!sub_458010(g_51B5E5) && !sub_458010(g_51B5E6)) {
        sub_418580();
        sub_458210(&g_51B5E4, TWEEN_SLOW_IN, 12, 75, 320, 0, 1);
    }
    sub_418680(screen, x);
    sub_40CCA0(&g_51A234, 0, x);
    sub_40CCA0(&g_51A258, 0, y);
    switch (g_473580->field_6C) {
    case 0:
    case 1:
    case 2:
        sprintf(g_519BD2, "%s\nCOMPLETED", sub_45C990(g_473580->field_2974));
        break;
    case 4:
    case 6:
        if (g_473580->field_6D == 2)
            sprintf(g_519BD2, "%s\n%s", sub_45C990(g_473580->field_2974), "WINNERS");
        else
            sprintf(g_519BD2, "%s\n%s", sub_45C990(g_473580->field_2974), "WINNER");
        break;
    case 8:
        strcpy(g_519BD2, "KNOCKOUT\nCHAMPION");
        break;
    }
    sub_40CDA0(g_519BD2, &g_51A234, 0xF4);
    if (sub_414CA0())
        sub_40CDA0("CONGRATULATIONS!!!", &g_51A258, 0xF4);
    if (g_51B60D == 9 && (sub_450EB0() & 0x140) && !sub_458010(g_51B5E4)) {
        switch (g_473580->field_6C) {
        default:
            g_51B5D8 = 0;
            sub_4557C0(5, 3);
            sub_417350(11, 1, 1);
            break;
        case 0:
        case 1:
        case 2:
            if (g_473580->field_2974 == 5) {
                sub_417350(10, 1, 1);
            } else {
                g_51B5D8 = 0;
                sub_4557C0(5, 3);
                sub_417350(6, 1, 1);
            }
            break;
        }
        sub_458210(&g_51A667, TWEEN_SLOW_OUT, 12, 0, 0, 1000, 1);
    }
}

/* Load the trophy and its lights. */
void sub_418580(void)
{
    SVector position;
    int i;

    sub_458210(&g_51A667, TWEEN_BOUNCE, 12, 0, -1000, 0, 1);
    sub_41B780();
    g_51B610 = 0xFF;
    g_51B60B = 1;
    for (i = 0; i < 3; i++) {
        sub_448CD0(&g_519C70[i]);
        sub_448D10(&g_519C70[i], g_46DAD0[i].x, g_46DAD0[i].y);
        sub_448DA0(&g_519C70[i], g_46DAD0[i].r, g_46DAD0[i].g, g_46DAD0[i].b);
        sub_448CF0(&g_519C70[i]);
    }
    sub_427CC0(50, 50, 50);
    sub_448E50(0);
    g_519CDC.x = position.x = 0;
    g_519CDC.y = position.y = 0;
    g_519CDC.z = position.z = 0;
    g_519CD4.y = 0;
    g_519CD4.z = 0;
    g_519CD4.x = 0xE3;
    g_519CF0 = sub_41C380(g_592E1C + 10, &position, &g_519CD4, 0, 0, 0);
    g_51B5D8 = 1;
}

/* The trophy and the winner's name. */
/* NONMATCHING: the team score in the WINNERS test is loaded before the call, the original loads it
 * after. */
void sub_418680(int screen, s16 x)
{
    SVector rotation[2] = {
        {-682, 0, (g_51A1E0 << 12) / -360},
        {-682, 0, (g_51A1E0 << 12) / 360},
    };
    SVector position[2] = {
        {x - 75, 75, 512},
        {x - 175, 75, 512},
    };
    int i;

    sub_40CCA0(&g_519E40, x, 0);
    if (g_50D2F8 && screen != 9) {
        for (i = 0; i < 2; i++) {
            sub_41C850(g_51A1D0[i].model, &position[i], &rotation[i]);
            sub_41C710(&g_4CDCB0[g_51A1D0[i].model], &g_519B78);
        }
        g_51A1E0 += 6;
        sub_40CDA0(sub_4097E0(0), &g_519E40, 0xF4);
        if (screen == 3
            || (screen == 5 && g_473580->field_6C == 6
                && sub_45CCB0(g_473580->field_2974) <= (u16)g_473580->field_297E[g_473580->slots[0].field_A / 2])) {
            if (sub_414CA0())
                sub_40CDA0("WINNERS", &g_519DD4, 0xF4);
        }
    } else {
        sub_43C1B0(&g_51A1C4[0], 0xF1, x - 0x73, -0x33);
        sub_43C1B0(g_51A1C8, 0xF4, x - 0x70, -0x30);
        sub_40CDA0(sub_4097E0(0), &g_519E40, 0xF2);
        sub_43C3B0(g_46DB38, 0xF3, x - 0x70, 0x42);
        if (screen == 8) {
            sub_40CDA0("LOSE A LIFE", &g_519DD4, 0xF4);
        } else if (screen == 3
                   || (screen == 5 && g_473580->field_6D == 1
                       && (u16)g_473580->players[g_473580->slots[0].field_A].field_36E
                              >= sub_45CCB0(g_473580->field_2974))) {
            if (!g_50D2AC
                || (g_473580->field_6D == 1
                    && (u16)g_473580->players[g_473580->slots[0].field_A].field_36E
                           >= sub_45CCB0(g_473580->field_2974))) {
                if (sub_414CA0())
                    sub_40CDA0("WINNER", &g_519DD4, 0xF4);
            }
        }
    }
}
