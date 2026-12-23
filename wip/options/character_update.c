/* The screen that writes changed characters back to the memory card. */
#include <stdio.h>
#include "options.h"

extern u8 g_51763C[];
extern u8 g_517650[];
extern TextBox g_517774;
extern TextBox g_517798;
extern TextBox g_5177BC;
extern Panel g_5177E0;
extern Panel g_517820;
extern Panel g_517860;
extern Panel g_5178A0;
extern Sprite g_5176EC;
extern u8 g_5178E0;   /* state to draw while moving */
extern u8 g_5178E1;   /* state */
extern u8 g_5178E2;   /* state after moving */
extern u16 g_5178E4;  /* player being saved */
extern u16 g_5178E6;  /* delay */
extern u8 g_5178E8;
extern int g_5178EC;  /* yes or retry is selected */
extern int g_5178F0;

int sub_42F9E0(int player);
void sub_409340(Player *player);
void sub_44FD70(TextBox *box, int depth);

void sub_44AD70(void);
void sub_44ADC0(void);

void sub_44A800(void)
{
    sub_43C700(160, 120);
    sub_40CD30(&g_517774, g_517650, 1, 1, -160, -32, 320, 48);
    sub_40CD30(&g_517798, g_517650, 1, 1, -16, 0, 160, 48);
    sub_40CD30(&g_5177BC, g_517650, 1, 1, -16, -56, 160, 16);
    sub_4323F0(&g_5177E0, g_51763C, -36, 32, 56, 24);
    sub_4323F0(&g_517820, g_51763C, 36, 32, 56, 24);
    sub_4323F0(&g_517860, g_51763C, 32, 96, 56, 24);
    sub_4323F0(&g_5178A0, g_51763C, 96, 96, 56, 24);
    g_5178E1 = 0;
    g_5178E6 = 25;
    g_5178EC = 1;
    sub_455190("UPDATING\nCHARACTERS", 38, 0);
    sub_4557C0(5, 3);
    sub_458210(&g_5178E8, 2, 12, 0, 320, 0, 1);
    sub_41D3B0(9, 0);
}

int sub_44A930(void)
{
    u16 pressed = sub_409BB0(sub_450EB0(), -1);
    int done = sub_4551E0();

    switch (g_5178E1) {
    case 0:
        if (!sub_458010(g_5178E8) && done)
            g_5178E1 = 1;
        break;
    case 1:
        if ((pressed & 1) && !g_5178EC) {
            sub_41D3B0(0, 0);
            g_5178EC = 1;
        }
        if ((pressed & 2) && g_5178EC) {
            sub_41D3B0(0, 0);
            g_5178EC = 0;
        }
        if (pressed & 0x140) {
            sub_41D3B0(6, 0);
            g_5178E0 = g_5178E1;
            g_5178E1 = 6;
            if (g_5178EC) {
                g_5178E2 = 2;
                g_5178E4 = 0;
            } else {
                g_5178E2 = 3;
            }
            sub_458210(&g_5178E8, 3, 12, 0, 0, -320, 1);
            sub_41D3B0(10, 0);
        }
        break;
    case 2:
        g_5178F0 = 0;
        for (; g_5178E4 < g_473580->field_9C; g_5178E4++) {
            if (g_473580->players[g_5178E4].field_B && !sub_42F9E0(g_5178E4)) {
                g_5178F0 = 1;
                break;
            }
        }
        if (g_5178F0) {
            g_5178E0 = g_5178E1;
            g_5178E1 = 6;
            g_5178E2 = 4;
            sub_458210(&g_5178E8, 3, 12, 0, 0, -320, 1);
            sub_41D3B0(10, 0);
        } else {
            g_5178E0 = g_5178E1;
            g_5178E1 = 6;
            g_5178E2 = 5;
            sub_458210(&g_5178E8, 3, 12, 0, 0, -320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
        }
        break;
    case 3:
        if (g_5178E6 > 0) {
            g_5178E6--;
        } else {
            sub_44AD70();
            sub_458210(&g_5178E8, 3, 12, 0, 0, -320, 1);
            sub_4557C0(6, 3);
            sub_41D3B0(10, 0);
            g_5178E2 = 5;
            g_5178E0 = g_5178E1;
            g_5178E1 = 6;
        }
        break;
    case 4:
        if ((pressed & 1) && !g_5178EC) {
            sub_41D3B0(0, 0);
            g_5178EC = 1;
        }
        if ((pressed & 2) && g_5178EC) {
            sub_41D3B0(0, 0);
            g_5178EC = 0;
        }
        if (pressed & 0x140) {
            sub_41D3B0(6, 0);
            g_5178E0 = g_5178E1;
            g_5178E1 = 6;
            g_5178E2 = 2;
            if (!g_5178EC)
                g_5178E2 = 3;
            sub_458210(&g_5178E8, 3, 12, 0, 0, -320, 1);
            sub_41D3B0(10, 0);
        }
        break;
    case 5:
        if (!sub_458010(g_5178E8)) {
            sub_43C700(0, 0);
            return done;
        }
        break;
    case 6:
        if (!sub_458010(g_5178E8)) {
            if (g_5178E2 == 5) {
                sub_43C700(0, 0);
                return done;
            }
            sub_458210(&g_5178E8, 2, 12, 0, 320, 0, 1);
            sub_41D3B0(9, 0);
            g_5178E1 = 7;
        }
        break;
    case 7:
        if (!sub_458010(g_5178E8))
            g_5178E1 = g_5178E2;
        break;
    }
    sub_44ADC0();
    return 0;
}

void sub_44AD70(void)
{
    int i;

    for (i = 0; i < g_473580->field_9C; i++)
        sub_409340(&g_473580->players[i]);
    g_473580->field_9C = 0;
}

/* NONMATCHING: the state byte is reloaded for each comparison and x is kept in another register */
void sub_44ADC0(void)
{
    char buffer[80];
    s16 x = sub_458060(g_5178E8);
    int state;

    if (g_5178E1 == 6)
        state = g_5178E0;
    else if (g_5178E1 == 7)
        state = g_5178E2;
    else
        state = g_5178E1;
    switch (state) {
    default:
        sub_40CCA0(&g_517774, x, 0);
        sub_40CDA0("UPDATING CHARACTERS,\nPLEASE WAIT...", &g_517774, 0xFB);
        break;
    case 0:
    case 1:
        sub_40CCA0(&g_517774, x, 0);
        sub_40CDA0("UPDATE SAVED CHARACTERS?", &g_517774, 0xFB);
        sub_4323C0(&g_5177E0, x, 0);
        sub_4323C0(&g_517820, x, 0);
        sub_4328F0(&g_5177E0, g_5178EC, 0x1800);
        sub_4328F0(&g_517820, !g_5178EC, 0x1800);
        sub_432560("YES", &g_5177E0, 0xFD);
        sub_432560("NO", &g_517820, 0xFD);
        break;
    case 3:
        sub_40CCA0(&g_517774, x, 0);
        sub_40CDA0("REMOVING ALL CHARACTERS,\nPLEASE WAIT...", &g_517774, 0xFB);
        break;
    case 4:
        {
            Player *player = &g_473580->players[g_5178E4];

            sub_4323C0(&g_517860, x, 0);
            sub_4323C0(&g_5178A0, x, 0);
            sub_40CCA0(&g_517774, x, 0);
            sub_40CCA0(&g_517798, x, 0);
            sub_40CCA0(&g_5177BC, x, 0);
            sub_4328F0(&g_517860, g_5178EC, 0x1800);
            sub_4328F0(&g_5178A0, !g_5178EC, 0x1800);
            sub_43C1B0(&g_5176EC, 0xFC, (s16)(x - (g_5176EC.width >> 1) - 80),
                       (s16)(24 - (g_5176EC.height >> 1)));
            sub_44FD70(&g_5177BC, 1);
            sub_40CDA0(player->name, &g_5177BC, 0xFB);
            sprintf(buffer, "PLEASE REPLACE\nYOUR MEMORY CARD\nIN MEMORY CARD\nSLOT %d.", 0);
            sub_40CDA0(buffer, &g_517798, 0xFB);
            sub_432560("RETRY", &g_517860, 0xFD);
            sub_432560("CANCEL", &g_5178A0, 0xFD);
        }
        break;
    }
}
