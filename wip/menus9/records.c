/* "Player records" screen: pick which table of records to view. */
#include <stdio.h>
#include "menus9.h"

extern char *g_474230[];         /* game mode names */
extern Panel g_5176DC[6];
extern Panel g_51785C;
extern u8 g_517964;              /* state */
extern int g_517968;             /* cursor */
extern u8 g_51796C;              /* panel tween */
extern u8 g_51796D;              /* slide tween */
extern char g_51789C[];

void sub_460E20(void);
int sub_460F30(void);
int sub_461200(void);

void sub_460E20(void)
{
    int i;

    sub_44FFD0();
    sub_4557C0(5, 3);
    sub_40CD30(&g_517694, g_51763C, 2, 0, -0xA0, -0x46, 0x130, 0xC);
    sub_40CD30(&g_5176B8, g_517650, 1, 1, 0, -0x20, 0x80, 0x30);
    for (i = 0; i < 6; i++)
        sub_4323F0(&g_5176DC[i], g_51763C, 0, i * 20 - 34, 0xD0, 0x10);
    sub_4323F0(&g_51785C, g_51763C, 0, 0x5C, 0x38, 0x18);
    g_517964 = 0;
    g_517968 = 0;
    sub_458210(&g_51796C, 2, 0xC, 0, -0x140, 0, 1);
    sub_458210(&g_51796D, 2, 0xC, 0, 0x140, 0, 1);
    sub_41D3B0(9, 0);
    sub_455190("PLAYER\nRECORDS", 0x22, 0);
}

int sub_460F30(void)
{
    int shown = sub_461200();
    u16 buttons;

    switch (g_517964) {
    case 0:
        if (!sub_458010(g_51796C) && !sub_458010(g_51796D) && shown)
            g_517964 = 1;
        break;
    case 1:
        buttons = sub_409BB0(sub_451180(g_5191A0), 5);
        if ((buttons & 4) && g_517968 > 0) {
            sub_41D3B0(0, 0);
            g_517968--;
        }
        if ((buttons & 8) && g_517968 < 6) {
            sub_41D3B0(0, 0);
            g_517968++;
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            g_517964 = 3;
            sub_458210(&g_51796D, 3, 0xC, 0, 0, 0x140, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(0xA, 0);
        } else if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            g_517964 = 3;
            sub_458210(&g_51796D, 3, 0xC, 0, 0, 0x140, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(0xA, 0);
        }
        break;
    case 3:
        if (!sub_458010(g_51796C) && !sub_458010(g_51796D) && shown) {
            if (g_5191CC)
                return 1;
            switch (g_517968) {
            case 0:
                g_5191A0 = 0;
                g_520088 = 0;
                g_473580->field_6C = 1;
                g_517690 = 7;
                sub_44FDE0(g_517690);
                break;
            case 1:
                g_5191A0 = 0;
                g_520088 = 0;
                g_473580->field_6C = 0;
                g_517690 = 7;
                sub_44FDE0(g_517690);
                break;
            case 2:
                g_5191A0 = 0;
                g_520088 = 0;
                g_473580->field_6C = 2;
                g_517690 = 7;
                sub_44FDE0(g_517690);
                break;
            case 3:
                g_5191A0 = 0;
                g_520084 = 2;
                g_517690 = 5;
                sub_44FDE0(g_517690);
                break;
            case 4:
                g_5191A0 = 0;
                g_520084 = 3;
                g_517690 = 5;
                sub_44FDE0(g_517690);
                break;
            case 5:
                g_5191A0 = 0;
                g_52008C = 1;
                g_517690 = 4;
                sub_44FDE0(g_517690);
                break;
            case 6:
                return 1;
            }
            return 0;
        }
        break;
    }
    return 0;
}

/* NONMATCHING: 6 bytes, the loop counter and the name pointer swap registers (ebp/ebx). */
int sub_461200(void)
{
    s16 x;
    int shown;
    s16 y;
    int i;

    y = sub_458060(g_51796C);
    x = sub_458060(g_51796D);
    shown = sub_4551E0();
    switch (g_517964) {
    case 0:
    case 1:
    case 3:
        sprintf(g_51789C, "%s\n%s", "SELECT RECORDS TO VIEW",
                g_473580->players[g_473580->slots[g_5191A0].field_A].name);
        sub_40CCA0(&g_517694, x, 0);
        sub_40CDA0(g_51789C, &g_517694, 0xFB);
        for (i = 0; i < 6; i++) {
            Panel *panel = &g_5176DC[i];

            sub_4323C0(panel, x, 0);
            sub_4328F0(panel, i == g_517968, 0x1800);
            sub_432560(g_474230[i], panel, 0xFD);
        }
        sub_4323C0(&g_51785C, x, 0);
        sub_4328F0(&g_51785C, g_517968 == 6, 0x1800);
        sub_432560("OK", &g_51785C, 0xFD);
        break;
    }
    return shown;
}
