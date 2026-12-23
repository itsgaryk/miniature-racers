#include <string.h>
#include "netgame2.h"

/* The host menu uses these addresses for two panels; here they hold a text box
   and four panels. */
extern TextBox g_5176B8;
extern Panel g_5176DC;
extern Panel g_51771C;
extern Panel g_51775C;
extern Panel g_51779C;

extern s16 g_5177DC;                  /* menu state */
extern s16 g_5177DE;                  /* connection chosen */
extern u8 g_5177E0;                   /* tween */
extern int g_4CD870;                  /* "remove all characters" answer */
extern int g_591E3C;                  /* one bit per available connection */
extern u8 g_473058[];
extern char g_475668[];               /* last name entered */

int sub_45D790(void);

int sub_45D210(void)
{
    u16 buttons;
    int done;
    int i;
    Player *player;

    buttons = sub_409BB0(sub_450EB0(), 5);
    done = sub_45D790();
    switch (g_5177DC) {
    case 0:
        if (!sub_458010(g_5177E0) && done)
            g_5177DC = 1;
        break;
    case 1:
        if (g_591E3C) {
            if ((buttons & 1) && !g_4CD870) {
                sub_41D3B0(0, 0);
                g_4CD870 = 1;
            }
            if ((buttons & 2) && g_4CD870) {
                sub_41D3B0(0, 0);
                g_4CD870 = 0;
            }
            if ((buttons & 0x80) || (buttons & 0x140)) {
                if (!(buttons & 0x80) && g_4CD870) {
                    sub_41D3B0(6, 0);
                } else {
                    sub_44FFB0();
                    sub_4557C0(6, 3);
                    g_4CD870 = 0;
                }
                g_5177DC = 2;
                sub_458210(&g_5177E0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
                sub_41D3B0(10, 0);
            }
        } else if (buttons & 0x7FFF) {
            sub_44FFB0();
            sub_4557C0(6, 3);
            g_5177DC = 2;
            sub_458210(&g_5177E0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_41D3B0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_5177E0) && done) {
            if (!g_4CD870)
                return 1;
            g_5177DC = 3;
            sub_458210(&g_5177E0, TWEEN_SLOW_IN, 12, 0, -240, 0, 1);
            sub_41D3B0(9, 0);
            for (i = 0; i < g_473580->field_9C; i++)
                sub_409340(&g_473580->players[i]);
            g_473580->field_9C = 1;
            player = g_473580->players;
            player->field_A = 8;
            strcpy(player->name, g_475668);
        }
        break;
    case 3:
        sub_431D80(0);
        if (!sub_458010(g_5177E0) && done)
            g_5177DC = 4;
        break;
    case 4:
        sub_431D80(buttons);
        if (g_51919A == 2) {
            g_5177DC = 5;
            g_473580->field_8A[sub_450F80(0x140)] = 0;
            sub_458210(&g_5177E0, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_41D3B0(10, 0);
            strcpy(g_475668, g_473580->players[0].name);
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            sub_4322D0();
            g_5177DC = 8;
            sub_458210(&g_5177E0, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        break;
    case 5:
        sub_431D80(0);
        if (!sub_458010(g_5177E0) && done) {
            g_5177DC = 6;
            sub_458210(&g_5177E0, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_41D3B0(9, 0);
        }
        break;
    case 6:
        if (!sub_458010(g_5177E0) && done)
            g_5177DC = 7;
        break;
    case 7:
        if ((buttons & 4) && g_5177DE > 0) {
            for (i = g_5177DE - 1; i >= 0; i--) {
                if (g_591E3C & (1 << i)) {
                    g_5177DE = i;
                    sub_41D3B0(0, 0);
                    break;
                }
            }
        }
        if ((buttons & 8) && g_5177DE < 2) {
            for (i = g_5177DE + 1; i < 2; i++) {
                if (g_591E3C & (1 << i)) {
                    g_5177DE = i;
                    sub_41D3B0(0, 0);
                    break;
                }
            }
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            g_5177DC = 9;
            sub_458210(&g_5177E0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        if (buttons & 0x140) {
            g_5177DC = 9;
            g_473580->field_6F = g_5177DE;
            sub_458210(&g_5177E0, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(6, 0);
            sub_41D3B0(10, 0);
        }
        break;
    case 8:
        sub_431D80(0);
    case 9:
        if (!sub_458010(g_5177E0) && done)
            return 1;
        break;
    }
    return 0;
}

int sub_45D790(void)
{
    s16 offset = sub_458060(g_5177E0);

    sub_40CCA0(&g_517694, offset, 0);
    switch (g_5177DC) {
    case 0:
    case 1:
    case 2:
        if (g_591E3C) {
            sub_40CDA0("REMOVE ALL CHARACTERS?", &g_517694, 251);
            sub_4323C0(&g_5176DC, 0, offset);
            sub_4323C0(&g_51771C, 0, offset);
            sub_4328F0(&g_5176DC, g_4CD870, 0x1800);
            sub_4328F0(&g_51771C, g_4CD870 == 0, 0x1800);
            sub_432560("YES", &g_5176DC, 1);
            sub_432560("NO", &g_51771C, 1);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 8:
        sub_40CDA0("ENTER NAME", &g_517694, 251);
        break;
    case 6:
    case 7:
    case 9:
        sub_4323C0(&g_51775C, 0, offset);
        sub_4323C0(&g_51779C, 0, offset);
        sub_4328F0(&g_51775C, g_5177DE == 0, 0x1800);
        sub_4328F0(&g_51779C, g_5177DE == 1, 0x1800);
        sub_432560("TCP/IP", &g_51775C, 1);
        sub_432560("IPX", &g_51779C, 1);
        sub_40CDA0("SELECT CONNECTION", &g_517694, 251);
        break;
    }
    if (!g_591E3C) {
        sub_40CDA0("NO CONNECTION'S AVAILABLE", &g_5176B8, 0);
        sub_43C3B0(g_473058, 0, -160, -20);
        sub_43C3B0(g_473058, 0, 0, -20);
    }
    return sub_4551E0();
}
