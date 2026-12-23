/* The screens shown when a game has a winner. */
#include <stdio.h>
#include "results.h"
#include "models.h"
#include "winner.h"

extern int g_46E658;
extern Sprite g_46E3E0;
extern SceneEntry g_46E3C8[];
extern int g_46E3AC[][8];
extern int g_50D2A0;
extern Sprite *g_519C4C;
extern u8 g_517650[];
extern u8 g_519B78[];
extern SceneSprite g_51AEE0[3];
extern SVec g_51AF34;          /* trophy position */
extern SVec g_51AF3C;          /* trophy angle */
extern int g_51AF44;
extern TextBox g_51AF48;
extern TextBox g_51AF6C;
extern u8 g_51B610;
extern s8 g_592638[8];         /* drivers in finishing order */
extern s8 g_592640[8];
extern s8 g_592648[8];         /* drivers in order of wins */
extern s8 g_592650[8];
extern Standing g_592A50[];
extern struct {
    s16 count;                 /* entries in use */
    u8 field_2[0x10];
    Standing entry[8];         /* 592B50 */
} g_592B3E;

s8 sub_409870(int driver);
void sub_414C80(void);
void sub_415230(Sprite *sprites, int a);
void sub_415630(int a);
void sub_415640(void);
void sub_423000(int page);
void sub_423C20(void);
int sub_423CB0(int ms);
void sub_427CC0(int r, int g, int b);
void sub_448CD0(SceneSprite *sprite);
void sub_448CF0(SceneSprite *sprite);
void sub_448D10(SceneSprite *sprite, s16 x, s16 y);
void sub_448DA0(SceneSprite *sprite, u8 r, u8 g, u8 b);
void sub_448E50(int a);
void sub_41C710(Model *model, u8 *out);
void sub_41C850(int model, SVec *position, SVec *angle);
void sub_43C3B0(Sprite *sprite, int depth, int x, int y);
int sub_45B6C0(int a);

void sub_41E490(void)
{
    int i;

    sub_415630(0x15);
    sub_458210(&g_51A234.modelTween, 1, 0xc, 0, -1000, 0, 1);
    sub_41B780();
    g_51B610 = 0xff;
    for (i = 0; i < 3; i++) {
        sub_448CD0(&g_51AEE0[i]);
        sub_448D10(&g_51AEE0[i], g_46E3C8[i].x, g_46E3C8[i].y);
        sub_448DA0(&g_51AEE0[i], g_46E3C8[i].field_4, g_46E3C8[i].field_5, g_46E3C8[i].field_6);
        sub_448CF0(&g_51AEE0[i]);
    }
    sub_427CC0(0x32, 0x32, 0x32);
    sub_448E50(0);
    g_51AF34.x = 200;
    g_51AF34.z = 1000;
    g_51AF3C.x = 0xe3;
    g_51AF34.y = 0;
    g_51AF3C.y = 0;
    g_51AF3C.z = 0;
    g_51AF44 = sub_41C380(0xa, &g_51AF34, &g_51AF3C, 0, 0, 0);
    sub_40CD30(&g_51AF48, g_517650, 1, 1, -0xa0, -0x78, 0x140, 0x40);
    sub_40CD30(&g_51AF6C, g_517650, 1, 1, -0xa0, 0x58, 0x140, 0x20);
}

/* The finishing order of the last race. */
/* NONMATCHING: i, the box pointer and the name pointer get each other's
   registers (esi/ebx/edi), 123 bytes, 1 shorter. */
void sub_41E5C0(s16 x)
{
    s16 offset;
    s16 first;
    int i;

    offset = sub_458060(g_51A234.listTween);
    first = sub_458060(g_51A234.winsTween);
    for (i = 0; g_50D2B4 > i; i++) {
        if (i == 0) {
            sub_40CCA0(&g_51A234.order[0][i], x, first);
            sub_40CCA0(&g_51A234.order[1][i], x, first);
        } else {
            sub_40CCA0(&g_51A234.order[0][i], x, offset);
            sub_40CCA0(&g_51A234.order[1][i], x, offset);
        }
        if (i > 0 && g_592640[i - 1] == g_592640[i])
            sub_40CDA0(" = ", &g_51A234.order[0][i], 0xf4);
        else
            sub_40CDA0(g_473A28[i], &g_51A234.order[0][i], 0xf4);
        sub_40CDA0(sub_4097E0(g_592638[i]), &g_51A234.order[1][i], 0xf4);
    }
}

/* The drivers in order of races won. */
void sub_41E6C0(s16 x)
{
    int i;

    for (i = 0; i < g_50D2B4; i++) {
        sub_40CCA0(&g_51A234.wins[0][i], x, 0);
        sub_40CCA0(&g_51A234.wins[1][i], x, 0);
        sub_40CCA0(&g_51A234.wins[2][i], x, 0);
        if (i > 0 && g_592650[i - 1] == g_592650[i])
            sub_40CDA0(" = ", &g_51A234.wins[0][i], 0xf4);
        else
            sub_40CDA0(g_473A28[i], &g_51A234.wins[0][i], 0xf4);
        sub_40CDA0(sub_4097E0(g_592648[i]), &g_51A234.wins[1][i], 0xf4);
        sprintf(g_519BD2, "WINS %d ", g_592650[i]);
        sub_40CDA0(g_519BD2, &g_51A234.wins[2][i], 0xf4);
    }
}

/* The winner's name and picture. */
void sub_41E7B0(s16 x, int driver)
{
    sub_43C1B0(g_51A234.sprites, 0xf1, x - 0x73, -0x33);
    sub_43C1B0(&g_51A234.sprites[sub_409870(driver) + 7], 0xf4, x - 0x70, -0x30);
    sub_40CDA0(sub_4097E0(driver), &g_51A234.nameBox, 0xf2);
    sub_43C3B0(&g_46E3E0, 0xf3, x - 0x70, 0x42);
}

void sub_41E820(void)
{
    s16 head;
    s16 in;
    s16 out;
    int page;

    head = sub_458060(g_51A234.headTween);
    in = sub_458060(g_51A234.inTween);
    out = sub_458060(g_51A234.outTween);
    sub_40CCA0(&g_51A234.topBox, -head, 0);
    sub_40CCA0(&g_51A234.nameBox, head, 0);
    sub_40CCA0(&g_51A234.bottomBox, head, 0);
    sub_4323C0(&g_51A234.title, 0, out);
    if (g_51A234.page == 0xe)
        page = g_51A234.oldPage;
    else
        page = g_51A234.page;
    switch (page) {
    case 1:
    case 2:
    case 3:
        sub_41E7B0(head, g_592638[0]);
        sub_41E5C0(in);
        sub_40CDA0("RACE RESULTS", &g_51A234.topBox, 0xf4);
        if (sub_414CA0())
            sub_40CDA0("WINNER", &g_51A234.bottomBox, 0xf4);
        break;
    case 4:
    case 5:
    case 6:
        sub_41E5C0(head);
        sub_41E6C0(in);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        sprintf(g_519BD2, "1ST TO %d WINS", sub_45CCB0(g_473580->field_2974));
        sub_40CDA0(g_519BD2, &g_51A234.topBox, 0xf4);
        sub_41E6C0(in);
        sub_41E7B0(head, g_592648[0]);
        break;
    case 11:
    case 12:
    case 13:
        sub_41E7B0(head, g_592648[0]);
        g_51AF3C.y += 0x2d;
        g_51AF34.y = sub_458060(g_51A234.modelTween) + 0x4b;
        sub_41C850(g_51AF44, &g_51AF34, &g_51AF3C);
        sub_41C710(&g_4CDCB0[g_51AF44], g_519B78);
        sub_40CCA0(&g_51AF48, 0, head);
        sub_40CCA0(&g_51AF6C, 0, in);
        if (sub_414CA0())
            sub_40CDA0("CONGRATULATIONS!!!", &g_51AF6C, 0xf4);
        sprintf(g_519BD2, "%s\n%s", sub_45C990(g_473580->field_2974), "WINNER");
        sub_40CDA0(g_519BD2, &g_51AF48, 0xf4);
        break;
    }
    if (page) {
        sub_4328F0(&g_51A234.title, 1, 0x1800);
        sub_432560("OK", &g_51A234.title, 0xf4);
    }
}

void sub_41EAA0(int page)
{
    if (g_51A234.page == 3 || g_51A234.page == 9 || g_51A234.page == 0xd)
        return;
    g_51A234.page = page;
    switch (page) {
    case 1:
        sub_458210(&g_51A234.headTween, 2, 0xc, 0, -0x140, 0, 1);
        sub_458210(&g_51A234.inTween, 2, 0xc, 0, 0x140, 0, 1);
        sub_458210(&g_51A234.outTween, 2, 0xc, 0, 0x140, 0, 1);
        g_51A234.nextPage = 2;
        sub_415640();
        break;
    case 3:
        if (g_473580->field_6C != 6) {
            sub_4557C0(6, 3);
            sub_458210(&g_51A234.inTween, 3, 0xc, 0, 0, 0x140, 1);
        } else {
            g_51A234.nextPage = 4;
        }
        sub_458210(&g_51A234.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_51A234.outTween, 3, 0xc, 0, 0, 0x140, 1);
        break;
    case 4:
        sub_458210(&g_51A234.inTween, 0, 0xc, 0, 0xa0, 0, 1);
        sub_458210(&g_51A234.headTween, 0, 0xc, 0, 0, -0x90, 1);
        g_51A234.nextPage = 5;
        break;
    case 5:
        sub_458210(&g_51A234.listTween, 3, 0xc, 0, 0, 0x140, 1);
        g_51A234.nextPage = 6;
        break;
    case 6:
        sub_458210(&g_51A234.winsTween, 3, 0xc, 0, 0, 0x140, 1);
        g_51A234.nextPage = 7;
        if (g_46E658)
            g_592A50[g_592638[0]].wins++;
        break;
    case 7:
        sub_458210(&g_51A234.headTween, 2, 0xc, 0, -0x140, 0, 1);
        sub_458210(&g_51A234.outTween, 2, 0xc, 0, 0x140, 0, 1);
        g_51A234.nextPage = 8;
        break;
    case 9:
        sub_458210(&g_51A234.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_51A234.inTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_458210(&g_51A234.outTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_4557C0(6, 3);
        g_473580->field_2975++;
        if (g_473580->field_2975 >= sub_45C840(g_473580->field_2974))
            g_473580->field_2975 = 0;
        break;
    case 10:
        sub_415640();
        g_51A234.nextPage = 0xb;
        sub_458210(&g_51A234.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_51A234.inTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_458210(&g_51A234.outTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_4557C0(6, 3);
        break;
    case 11:
        sub_458210(&g_51A234.headTween, 2, 0xc, 0, -0x140, 0, 1);
        sub_458210(&g_51A234.inTween, 2, 0xc, 0, 0x140, 0, 1);
        sub_41E490();
        g_51A234.nextPage = 0xc;
        break;
    case 13:
        sub_458210(&g_51A234.headTween, 3, 0xc, 0, 0, -0x140, 1);
        sub_458210(&g_51A234.inTween, 3, 0xc, 0, 0, 0x140, 1);
        sub_458210(&g_51A234.modelTween, 3, 0xc, 0, 0, 1000, 1);
        break;
    }
}

int sub_41EE90(void)
{
    u16 buttons;
    int i;

    buttons = sub_409BB0(sub_450EB0(), 5);
    sub_414C80();
    sub_415230(g_519C4C, 0);
    sub_41E820();
    if (!sub_4551E0())
        return 0;
    switch (g_51A234.page) {
    case 0:
    case 1:
    case 4:
    case 7:
    case 10:
    case 11:
        if (!sub_458010(g_51A234.headTween) && !sub_458010(g_51A234.inTween)) {
            g_51A234.oldPage = g_51A234.page;
            g_51A234.page = 0xe;
        }
        break;
    case 2:
        if (g_46E658 && (buttons & 0x140)) {
            for (i = 0; i < g_592B3E.count; i++) {
                g_592B3E.entry[i].wins++;
                g_592B3E.entry[i].points += g_46E3AC[g_592B3E.count][g_592640[i]];
            }
            sub_41EAA0(3);
        }
        break;
    case 3:
        if (!sub_458010(g_51A234.headTween) && !sub_458010(g_51A234.inTween)) {
            if (g_473580->field_6C != 6) {
                g_50D2A0 = 1;
                return 1;
            }
            g_51A234.oldPage = 3;
            g_51A234.page = 0xe;
        }
        break;
    case 5:
    case 6:
        if (!sub_458010(g_51A234.listTween) && !sub_458010(g_51A234.winsTween)) {
            g_51A234.oldPage = g_51A234.page;
            g_51A234.page = 0xe;
        }
        break;
    case 8:
        if (g_46E658 && (buttons & 0x140)) {
            if (sub_45CCB0(g_473580->field_2974) <= g_592A50[g_592648[0]].wins)
                sub_41EAA0(10);
            else
                sub_41EAA0(9);
        }
        break;
    case 9:
        if (!sub_458010(g_51A234.headTween) && !sub_458010(g_51A234.inTween))
            return 1;
        break;
    case 12:
        sub_45B6C0(1);
        if (g_46E658 && (buttons & 0x140))
            sub_41EAA0(0xd);
        break;
    case 13:
        if (!sub_45B6C0(0)) {
            g_50D2A0 = 1;
            return 1;
        }
        break;
    case 14:
        if (g_46E658) {
            if (sub_423CB0(5000))
                sub_41EAA0(g_51A234.nextPage);
            sub_423C20();
        }
        break;
    }
    sub_423000(g_51A234.page);
    return 0;
}

void sub_41F160(void)
{
    sub_41C800();
}
