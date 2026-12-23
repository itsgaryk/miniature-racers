/* The camera mode screen shown before a race. */
#include "camera_menu.h"

void sub_457170(void)
{
    sub_43C700(160, 120);
    sub_4557C0(5, 3);
    sub_40CD30(&g_517694, g_517650, 1, 1, -160, -32, 320, 64);
    sub_4323F0(&g_5176B8, g_51763C, -40, 48, 64, 24);
    sub_4323F0(&g_5176F8, g_51763C, 40, 48, 64, 24);
    g_517738 = 0;
    sub_458210(&g_517739, 2, 12, 0, 320, 0, 1);
    sub_41D3B0(9, 0);
    switch (g_473580->field_6C) {
    case 2:
        sub_455190("TIME TRIAL\nCHALLENGE", 0x17, 0);
        break;
    case 3:
        sub_455190("TIME TRIAL\nSINGLE RACE", 0x18, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 0x19, 0);
        break;
    case 11:
        sub_455190("TEST\nDRIVE", 0x1E, 0);
        break;
    }
}

int sub_4572A0(void)
{
    u16 buttons;
    int titleShown;

    if (!g_473580->field_6D)
        buttons = sub_451180(0);
    else
        buttons = sub_450EB0();
    titleShown = sub_457420();
    switch (g_517738) {
    case 0:
        if (!sub_458010(g_517739) && titleShown)
            g_517738 = 1;
        break;
    case 1:
        if ((buttons & 2) && g_473580->field_6B == 1) {
            sub_41D3B0(0, 0);
            g_473580->field_6B = 3;
        }
        if ((buttons & 1) && g_473580->field_6B == 3) {
            sub_41D3B0(0, 0);
            g_473580->field_6B = 1;
        }
        if (buttons & 0x140) {
            sub_41D3B0(6, 0);
            g_517738 = 2;
            sub_458210(&g_517739, 3, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        if (buttons & 0x80) {
            sub_44FFB0();
            g_517738 = 2;
            sub_458210(&g_517739, 3, 12, 0, 0, 320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        break;
    case 2:
        if (!sub_458010(g_517739) && titleShown)
            return 1;
        break;
    }
    return 0;
}

int sub_457420(void)
{
    s16 slide = sub_458060(g_517739);
    int titleShown;

    sub_4323C0(&g_5176B8, 0, slide);
    sub_4323C0(&g_5176F8, 0, slide);
    sub_40CCA0(&g_517694, slide, 0);
    sub_4328F0(&g_5176B8, g_473580->field_6B == 1, 0x1800);
    sub_4328F0(&g_5176F8, g_473580->field_6B == 3, 0x1800);
    sub_432560("1 LAP", &g_5176B8, 1);
    sub_432560("3 LAPS", &g_5176F8, 1);
    sub_40CDA0("SELECT NUMBER\nOF LAPS TO RACE", &g_517694, 1);
    return sub_4551E0();
}
