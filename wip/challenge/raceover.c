/* The screen between the races of a challenge: lives, medals and the next race. */

/* frontend.h takes the colour of sub_40CBE0 as int; the callee and the callers here use bytes. */
#define sub_40CBE0 sub_40CBE0_int
#include "challenge.h"
#undef sub_40CBE0
void sub_40CBE0(TextBox *box, u8 r, u8 g, u8 b, int field_18, int scale);

typedef struct Course {
    char *name;
    int field_4[4];
} Course; /* 0x14 */

extern Course g_46C5E0[];
extern u8 g_473F90[];                /* lives and medals table: group * 10 + race + 1 */
extern Panel g_51A234[7];
extern Sprite *g_51A3F4;
extern u8 g_51A3F8;                  /* state of the screen */
extern u8 g_51A3F9;                  /* blink counter */
extern u8 g_51A3FA;                  /* number of groups */
extern u8 g_51A3FC;                  /* the race has been counted */
extern u8 g_51A3FD;                  /* tween id */
extern u16 g_51A3FE;                 /* delay */
extern int g_51B618;

/* NONMATCHING: esi and edi are swapped in the medal grid, the loop over the panels is set up in a
 * different order and the store of state 4 is scheduled two instructions early. */
void sub_419C00(int screen, s16 x, s16 y)
{
    u8 blink = abs((g_51A3F9 >> 1) - 4);
    Player *player = &g_473580->players[g_473580->field_2977];
    u16 buttons;
    int group;
    int race;
    int medal;
    u8 frame;

    switch (g_51A3F8) {
    case 0:
        if (!sub_458010(g_51B5E5) && !sub_458010(g_51B5E6)) {
            g_51A3F8 = 1;
            g_51A3FE = 0;
        }
        break;
    case 1:
        if (g_51A3FE < 75) {
            g_51A3FE++;
        } else if (!g_51A3FC) {
            g_51A3FC = 1;
            g_473580->field_2975++;
            g_51A3F8 = 4;
            if (sub_45C840(g_473580->field_2974) > g_473580->field_2975)
                g_51A3F8 = 3;
            sub_458210(&g_51A3FD, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        }
        break;
    }
    sub_40CCA0(&g_519DD4, 0, sub_458060(g_51A3FD));
    if (g_51A3F8 == 2) {
        buttons = sub_409BB0(sub_450EB0(), 5);
        if ((buttons & 4) && g_473580->field_2974 > 0) {
            sub_415400();
            g_473580->field_2974--;
        }
        if ((buttons & 8) && g_473580->field_2974 < g_51A3FA - 1) {
            sub_415400();
            g_473580->field_2974++;
        }
        sub_40CDA0("SELECT NEXT\nGROUP TO RACE", &g_519DD4, 0xF4);
    } else if (g_51A3F8 == 3) {
        sprintf(g_519BD2, "%s:\n", "NEXT RACE");
        sub_43CBD0(g_46C5E0[sub_45C8B0()].name, g_519BD2 + strlen(g_519BD2));
        sub_40CBE0(&g_519DD4, blink, blink, blink, 0, 0x1000);
        sub_40CDA0(g_519BD2, &g_519DD4, 0xF4);
    }
    switch (g_473580->field_6C) {
    default:
        sprintf(g_519BD2, "%s - %s %d", player->name, "LIVES", g_473580->field_2976);
        sub_40CDA0(g_519BD2, &g_519DF8, 0xF4);
        for (group = 0; group < g_51A3FA; group++) {
            if (g_473580->field_2974 == group)
                sub_40CBE0(&g_519E64[8 + group], 0x80, 0x80, 0x80, 0, 0x1000);
            else
                sub_40CBE0(&g_519E64[8 + group], 0, 0x60, 0x60, 0, 0x1000);
            sub_40CCA0(&g_519E64[8 + group], x, 0);
            sub_40CDA0(sub_45C990(group), &g_519E64[8 + group], 0xF4);
            for (race = 0; race < sub_45C840(group); race++) {
                medal = sub_45C9C0(player, group, race);
                if (g_473580->field_2974 == group) {
                    if (race == g_473580->field_2975) {
                        if (g_51A3F8 == 0 || g_51A3F8 == 1)
                            frame = 2;
                        else
                            frame = blink;
                        if (g_51A3F8 == 0 || (g_51A3F8 == 1 && !sub_414CA0()))
                            medal = 3;
                    } else {
                        if (g_51A3F8 == 2)
                            frame = blink;
                        else
                            frame = (race <= g_473580->field_2975) + 1;
                    }
                } else {
                    frame = 1;
                }
                if (medal != 3) {
                    if (g_473580->field_6C != 1 && g_473580->field_6C != 2)
                        sub_43C1B0(&g_51A3F4[medal * 5 + frame], 0xF4, y - 9 + race * 32 - 1, group * 20 - 56 - 1);
                    else
                        sub_43C1B0(&g_51A3F4[medal * 5 + frame], 0xF4, y - 9 + race * 32, group * 20 - 56);
                }
                sub_43C1B0(&g_5934E4[g_5940FC->field_40 + frame], 0xF4, y - 9 + race * 32, group * 20 - 56);
            }
        }
        break;
    case 4:
    case 6:
        for (group = 0; group <= 6; group++) {
            sub_4323C0(&g_51A234[group], 0, y);
            sub_4328F0(&g_51A234[group], g_473580->field_2974 == group, 0x1800);
            sub_432560(sub_45C990(group), &g_51A234[group], 0xF4);
        }
        break;
    }
    if (sub_4192E0(g_51A3F8 == 2)) {
        if (g_51B60A) {
            g_50D2A0 = 1;
            sub_417350(12, 1, 1);
        } else {
            if (!g_51A3FC) {
                g_51A3FC = 1;
                g_473580->field_2975++;
            }
            if (g_51A3F8 == 2) {
                g_51B618 = 1;
                sub_417350(12, 1, 1);
            } else if (sub_45C840(g_473580->field_2974) <= g_473580->field_2975) {
                if (g_473580->field_6C == 0) {
                    for (race = 0; race < sub_45C840(g_473580->field_2974); race++) {
                        int car = g_473F90[sub_45C870(g_473580->field_2974, race)];
                        u8 bit = 1;

                        bit <<= car % 10 - 1;
                        player->field_372[0x20 + car / 10] |= bit;
                    }
                }
                sub_417560();
            } else {
                sub_417350(12, 1, 1);
            }
        }
        sub_458210(&g_51A3FD, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    }
    if (g_51A3F9++ > 16)
        g_51A3F9 = 0;
}
