/* The screen that asks how many players there are. */
#include "player_count.h"

/* NONMATCHING: register choice and the order of the sprite index sum (208 bytes). */
int sub_454F80(void)
{
    s16 slide = sub_458060(g_5177CD);
    s16 drop = sub_458060(g_5177CE);
    int titleShown;
    int i;

    sub_40CCA0(&g_517694, slide, 0);
    sub_4323C0(&g_5176B8, 0, slide);
    sub_4323C0(&g_5176F8, 0, slide);
    sub_4323C0((Panel *)&g_517738, 0, slide);
    sub_4328F0(&g_5176B8, g_5177C8 == 4, 0x1800);
    sub_4328F0(&g_5176F8, g_5177C8 == 5, 0x1800);
    sub_4328F0((Panel *)&g_517738, g_5177C8 == 6, 0x1800);
    titleShown = sub_4551E0();
    sub_40CDA0("CHOOSE NUMBER OF PLAYERS", &g_517694, 0xFB);
    sub_432560("<", &g_5176B8, 0xFB);
    sub_432560("OK", &g_5176F8, 0xFB);
    sub_432560(">", (Panel *)&g_517738, 0xFB);
    sub_43C1B0(&g_5934E4[g_5940FC->field_4C + (g_5177DC != 4)], 0xF0, drop - 112, -52 - (s16)(drop / 2));
    for (i = 0; i < 8; i++) {
        s16 fall = sub_458060(g_5177CF[i]);
        if (g_5177DC == 4)
            sub_43C1B0(&g_5934E4[g_5940FC->field_4C + i + 2], 0xEF,
                       g_473228[i] - fall - 180, g_473230[i] + (s16)(fall / 2) - 86);
        else
            sub_43C1B0(&g_5934E4[g_5940FC->field_4C + i + 2], 0xEF,
                       g_473208[i] - fall - 180, g_473218[i] + (s16)(fall / 2) - 86);
    }
    return titleShown;
}
