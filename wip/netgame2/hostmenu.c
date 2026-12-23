#include "netgame2.h"

extern Panel g_5176B8;
extern Panel g_5176F8;

void sub_41D690(void)
{
    sub_43C700(160, 120);
    sub_4557C0(5, 3);
    sub_40CD30(&g_517694, g_517650, 1, 1, -160, -44, 320, 32);
    sub_4323F0(&g_5176B8, g_51763C, -36, 48, 64, 24);
    sub_4323F0(&g_5176F8, g_51763C, 36, 48, 64, 24);
    g_517738 = 0;
    sub_458210(&g_517739, TWEEN_SLOW_IN, 12, 0, -240, 0, 1);
    sub_41D3B0(9, 0);
    sub_455190("HOST GAME", 21, 0);
    sub_431C70();
}

int sub_41D750(void)
{
    u16 buttons;
    int done;

    buttons = sub_409BB0(sub_450EB0(), 5);
    done = sub_41DA20();
    switch (g_517738) {
    case 0:
        sub_431D80(0);
        if (!sub_458010(g_517739) && done)
            g_517738 = 1;
        break;
    case 1:
        sub_431D80(buttons);
        if (g_51919A == 2) {
            g_517738 = 2;
            sub_458210(&g_517739, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_41D3B0(10, 0);
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            sub_4322D0();
            g_517738 = 5;
            sub_458210(&g_517739, TWEEN_SLOW_OUT, 12, 0, 0, -240, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        break;
    case 2:
        sub_431D80(0);
        if (!sub_458010(g_517739) && done) {
            g_517738 = 3;
            sub_458210(&g_517739, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_41D3B0(9, 0);
        }
        break;
    case 3:
        if (!sub_458010(g_517739) && done)
            g_517738 = 4;
        break;
    case 4:
        if ((buttons & 1) && g_473580->field_6E == 0) {
            sub_41D3B0(0, 0);
            g_473580->field_6E = 1;
        }
        if ((buttons & 2) && g_473580->field_6E == 1) {
            sub_41D3B0(0, 0);
            g_473580->field_6E = 0;
        }
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            g_517738 = 7;
            sub_458210(&g_517739, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_41D3B0(10, 0);
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            g_517738 = 6;
            sub_458210(&g_517739, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        break;
    case 5:
        sub_431D80(0);
    case 6:
        if (!sub_458010(g_517739) && done)
            return 1;
        break;
    case 7:
        if (!sub_458010(g_517739) && done) {
            sub_4547B0(0, 0);
            g_517690 = 2;
        }
        break;
    }
    return 0;
}

int sub_41DA20(void)
{
    s16 offset = sub_458060(g_517739);

    sub_40CCA0(&g_517694, offset, 0);
    switch (g_517738) {
    case 0:
    case 1:
    case 2:
    case 5:
        sub_40CDA0("ENTER SESSION NAME", &g_517694, 251);
        break;
    case 3:
    case 4:
    case 6:
    case 7:
        sub_4323C0(&g_5176B8, 0, offset);
        sub_4323C0(&g_5176F8, 0, offset);
        sub_4328F0(&g_5176B8, g_473580->field_6E == 1, 0x1800);
        sub_4328F0(&g_5176F8, g_473580->field_6E == 0, 0x1800);
        sub_432560("SPRINT", &g_5176B8, 1);
        sub_432560("BATTLE", &g_5176F8, 1);
        sub_40CDA0("SELECT GAME MODE", &g_517694, 1);
        break;
    }
    return sub_4551E0();
}
