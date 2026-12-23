#include <string.h>
#include "panels.h"

/* The knockout ladder shown before a race */
extern TextBox g_ladder_519EA0[8];
extern TextBox g_519FC0[4];
extern TextBox g_51A050[2];
extern TextBox g_51A098;
extern TextBox *g_51A0BC[];        /* the two names about to race */
extern Panel g_51A0C4;
void sub_415480(void);

/* NONMATCHING: two locals are in each other's registers. */
void sub_434240(void)
{
    int j, track, i;

    switch (g_473580->field_6C) {
    case 0:
        i = 0;
        g_473580->slots[0].field_A = g_473580->field_2977;
        for (j = 1; j < g_50D2B4; j++) {
            do
                track = g_470670[g_473580->field_2974][i++];
            while (sub_409870(0) == track);
            g_473580->slots[j].field_A = track;
        }
        break;
    case 1:
        if (g_51B610 != g_50D2B8) {
            g_473580->slots[0].field_A = g_473580->field_2977;
            do {
                g_470690 = (g_470690 + 1) % 3;
                track = g_470658[g_473580->field_2974][g_470690];
            } while (sub_409870(0) == track);
            g_473580->slots[1].field_A = track;
        }
        break;
    case 10:
        g_519E7C.ids.state = 6;
        sub_458210(&g_51A84A, TWEEN_LINEAR, 12, 50, 48, 0, 1);
        sub_458210(&g_519E7C.ids.slide, TWEEN_LINEAR, 50, 0, 0, 0, 0);
        sub_45EED0(g_46DA48 + 2, 0);
        break;
    }
}

/* NONMATCHING: the loop counter and the two induction pointers are in different registers. */
void sub_4343A0(void)
{
    int i, n, start, car;
    Preview *preview;

    sub_43CB00();
    sub_4098F0();
    sub_41B780();
    sub_4085F0();
    g_50D598 = 0;
    g_50D594 = 0x800;
    g_50D5A8 = g_50D59C = 500;
    g_50D5A0 = 1800;
    g_50D5A4 = 800;
    sub_41C470();

    for (i = 0; i < g_50D2B4; i++) {
        preview = &g_519F24[i];
        sub_434840(i);
        preview->positionX = 0;
        preview->positionY = 0;
        preview->tileX = 0;
        preview->tileY = 0;
        preview->car = i;
        preview->field_54 = -1;
        preview->field_18 = 0;
        preview->ref = &g_51A700[i];
        g_51A700[i].x = 0;
        preview->ref->y = 0;
        preview->ref->z = 500;
        preview->ref->angle.x = -0x200;
        preview->ref->angle.y = 0;
        preview->ref->angle.z = 0;
        preview->ref->scaleX = 0xc00;
        preview->ref->scaleY = 0xc00;
        preview->ref->scaleZ = 0xc00;
        if (g_473580->field_6C == 11 || g_473580->field_6C == 3 || g_473580->field_6C == 4) {
            sub_434810();
            preview->sprite = &g_519D28[sub_409870(0)];
            preview->name = sub_4097E0(0);
            if (g_473580->field_29A3) {
                preview->state = 3;
                preview->flags = 0x1000;
            } else {
                preview->state = 0;
                preview->flags = 0x400;
            }
        } else {
            preview->flags = 0x400;
            preview->name = sub_4097E0(i);
            preview->state = 0;
            if (g_473580->field_6D == 2)
                preview->sprite = &g_519D28[i / 2 + 1];
            else
                preview->sprite = &g_519D28[sub_409870(i)];
        }
        preview->field_86 = 0;
        preview->field_87 = sub_409B00() % 4 + 4;
        sub_40CD30(&preview->label, g_51763C, 1, 0, 0, -1, 64, 88);
        sub_40CBE0(&preview->label, 0x80, 0x80, 0x80, 0, 0x1000);
    }

    switch (g_473580->field_6C) {
    case 2:
    case 3:
    case 4:
    case 11:
        sub_40CD30(&g_519EA8, g_517678, 1, 1, 28, 35, 64, 16);
        sub_40CD30(&g_519E84, g_51763C, 1, 1, 28, 56, 64, 12);
        sub_40CD30(&g_519EF0, g_51763C, 1, 1, -128, 68, 128, 12);
        sub_40CD30(&g_519ECC, g_517650, 1, 1, -128, 88, 128, 16);
        break;
    case 9:
        sub_40CD30(&g_519EA0, g_51763C, 1, 1, -32, -56, 64, 64);
        g_519F22 = 0;
        break;
    }

    n = 0;
    if (g_50D2F4) {
        start = sub_409B00();
        for (i = 0; i < 4; i++) {
            car = (n + start) % 8;
            n++;
            g_473580->slots[i].field_A = car;
            g_473580->slots[i].field_B = car;
            g_473580->slots[i].field_C = 0;
        }
    }

    if (g_473580->field_6C == 9) {
        g_50D2B4 = g_473580->field_6A;
        sub_4043A0();
        sub_414C20();
        g_50D2B4 = 2;
    } else {
        sub_4043A0();
        sub_414C20();
    }

    for (i = 0; i < g_50D2B4; i++)
        sub_434770(&g_519F24[i], g_473580->slots[i].field_C, g_473580->slots[i].field_B);
}

void sub_434770(Preview *preview, int unused1, int unused2)
{
    SVector position = {-1000, 0, 500};
    int model;

    preview->speed = 0;
    preview->height = 0;
    preview->rise = 0;
    preview->bounce = 0;
    preview->heading = 180;
    model = sub_41C380(preview->car * 2 + 0x80, &position, &preview->ref->angle, 0, 0, 1);
    preview->model = model;
    preview->ref->model = &g_4CDCB0[model];
    g_4CDCB0[preview->model].field_54 = 300;
}

/* NONMATCHING: the case 6 block is not merged with cases 0-2 (12 bytes longer). */
void sub_434AC0(void)
{
    sub_41C930();
    sub_40CF90();
    sub_43F780();
    sub_4558D0();
    sub_427D00(g_50D2B8);
    sub_429770();
    g_58FCDC = g_50D598;
    g_58FCD8 = g_50D594;
    if (g_50D2F4 == 0 && g_473580->field_6C == 10 && g_50D2A0 != 0)
        return;

    memcpy(g_519B78, g_4F7310, sizeof(g_519B78));
    if (g_473580->field_6C == 9)
        g_51A84D = g_473580->field_6A;
    sub_41B780();
    sub_4085F0();
    sub_458410();
    sub_458210(&g_51A84A, TWEEN_LINEAR, 1, 0, 48, 48, 0);
    if (g_50D2F4 == 0) {
        sub_415630(g_46DA48);
        sub_415640();
    }
    sub_414CC0();
    if (g_473580->field_6C == 8 || g_51B610 != g_50D2B8) {
        sub_4151B0(0);
        sub_435090();
        sub_40CD30(&g_519C50, g_51763C, 2, 0, -160, -70, 304, 12);
        sub_40CD30(&g_519C74, g_517650, 1, 1, -136, 98, 272, 16);
        sub_40CD30(&g_519C98, g_51763C, 0, 2, -144, -28, 96, 128);
        sub_40CD30(&g_519CBC, g_51763C, 0, 2, -144, -29, 96, 128);
        sub_40CD30(&g_519CE0, g_51763C, 2, 2, 48, -28, 96, 128);
        sub_40CD30(&g_519D04, g_51763C, 2, 2, 48, -29, 96, 128);
    } else {
        switch (g_473580->field_6C) {
        case 0:
        case 1:
        case 2:
            sub_435090();
            break;
        case 3:
        case 4:
            if (g_473580->field_6D != 0 && g_473580->field_29A3 != 0) {
                sub_435090();
                sub_415630(0);
                sub_415640();
                sub_415630(g_46DA48);
                sub_415640();
            }
            break;
        case 6:
            sub_435090();
            break;
        }
    }
    g_519B9C = 0;
    g_51A850 = 0;
    g_51A856 = 0;
    g_51A851 = 1;

    if (g_50D2F4) {
        g_51A854 = 0;
        sub_458210(&g_51A848, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_458210(&g_51A849, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_4343A0();
        sub_458210(&g_51A84A, TWEEN_LINEAR, 6, 6, 48, 0, 1);
        sub_4557C0(6, 3);
        g_50D2B0 = 0;
        g_50D2A8 = 0;
        g_50D2AC = 0;
        g_50D2B4 = 4;
        g_473580->field_6B = 1;
    } else {
        sub_435870();
        if (g_473580->field_6C == 8) {
            sub_4352E0();
        } else if (g_50D2AC != 0 && g_473580->field_29A3 != 0) {
            sub_458210(&g_51A848, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
            sub_458210(&g_51A84A, TWEEN_LINEAR, 12, 0, 0, 48, 1);
            sub_4557C0(5, 3);
            sub_4343A0();
            sub_4357E0();
            sub_435030();
        } else {
            switch (g_473580->field_6D) {
            case 0:
                sub_434240();
                break;
            case 3:
                if (g_473580->field_6C == 9)
                    g_50D2B0 = g_50D2B4 = 2;
                break;
            }
            if (g_473580->field_6C == 10) {
                sub_458210(&g_51A849, TWEEN_SLOW_OUT, 12, 50, 0, 320, 1);
                sub_458210(&g_51A848, TWEEN_SLOW_OUT, 12, 50, 0, 320, 1);
            } else {
                if (g_51B610 == g_50D2B8) {
                    if (g_473580->field_6C != 0) {
                        sub_458210(&g_51A848, TWEEN_LINEAR, 1, 0, 320, 320, 1);
                        sub_458210(&g_51A849, TWEEN_LINEAR, 1, 0, 320, 320, 1);
                        if (g_473580->field_6C == 1 || g_473580->field_6C == 2 ||
                            (g_473580->field_6C == 6 && g_50D2B4 <= 4))
                            sub_4557C0(5, 3);
                        else if (sub_434FF0())
                            sub_4557C0(5, 1);
                    }
                } else {
                    sub_458210(&g_51A848, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
                    sub_458210(&g_51A849, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
                }
                sub_4343A0();
                sub_415460();
            }
            g_51A854 = 0;
        }
    }

    if (g_50D2F4 == 0 && (!sub_434FF0() || g_473580->field_6C == 10) && sub_433CA0(0) &&
        g_51B610 != g_50D2B8)
        sub_4557C0(6, 3);
}

void sub_434810(void)
{
    g_473580->slots[0].field_A = g_473580->field_2988[g_473580->field_29A2];
    g_473580->slots[0].field_B = sub_409870(0);
}

void sub_434840(int i)
{
    Preview *preview = &g_519F24[i];
    s16 x, y;

    switch (g_473580->field_6D) {
    case 0:
    case 1:
    case 3:
    case 4:
        switch (g_473580->field_6C) {
        case 2:
        case 3:
        case 4:
        case 11:
            x = -96;
            y = -24;
            break;
        case 9:
            if (i == 0) {
                x = -96;
                y = -48;
            } else {
                x = 32;
                y = -48;
            }
            break;
        default:
            if (g_50D2B4 <= 4) {
                x = sub_434A90(i, g_50D2B4, 64, 10);
                y = sub_434A90(0, 1, 88, 16) + 16;
            } else if (i < g_50D2B4 / 2) {
                x = sub_434A90(i, g_50D2B4 / 2, 64, 10);
                y = sub_434A90(0, 2, 88, 16);
            } else {
                x = sub_434A90(i - g_50D2B4 / 2, g_50D2B4 - g_50D2B4 / 2, 64, 10);
                y = sub_434A90(1, 2, 88, 16);
            }
            break;
        }
        break;
    case 2:
        switch (g_50D2B4) {
        case 4:
            x = g_470650[i / 2] + (i & 1) * 65;
            y = -24;
            break;
        case 6:
            if (i < 2)
                x = (g_470650[1] + g_470650[0]) / 2 + (i & 1) * 65;
            else
                x = g_470650[(i + 2) / 2 & 1] + (i & 1) * 65;
            y = g_470654[(i + 2) / 4];
            break;
        case 8:
            x = g_470650[i / 2 & 1] + (i & 1) * 65;
            y = g_470654[i / 4];
            break;
        }
        break;
    }
    preview->x = x + 160;
    preview->y = y + 120;
    if (g_473580->field_6C == 9) {
        preview->width = 64;
        preview->boxHeight = 56;
    } else {
        preview->width = 64;
        preview->boxHeight = 88;
    }
}

int sub_434A90(int index, int count, s16 size, s16 gap)
{
    return (size + gap) * index + ((1 - count) * gap - count * size) / 2;
}

int sub_434FF0(void)
{
    if (g_473580->field_6C != 0 &&
        (g_473580->field_6C == 9 || g_473580->field_6C == 8 || g_473580->field_6C == 3 ||
         g_473580->field_6C == 4 || g_473580->field_6C == 2 || g_473580->field_6C == 11 ||
         g_50D2B4 <= 4))
        return 1;
    return 0;
}

void sub_435030(void)
{
    sub_458210(&g_519E81, TWEEN_LINEAR, 12, 0, 0x1800, 0, 1);
    sub_458210(&g_519E80.ids.slide, TWEEN_SLOW_IN, 12, 0, 150, 0, 1);
    sub_458210(&g_519F24[0].slide, TWEEN_SLOW_IN, 12, 0, -320, 0, 1);
    g_51A854 = 1;
    sub_415440();
}

/* NONMATCHING: one load and address calculation scheduled differently (12 bytes). */
void sub_435090(void)
{
    if (g_473580->field_6C == 9) {
        g_519D28 = &g_5934E4[g_5940FC[9]];
    } else if (g_50D2F4 == 0 && g_473580->field_6C == 10) {
        if (g_519B64) {
            g_519E7C.ids.state = 0;
            g_519B64 = 0;
            g_519B1C = 0;
            g_519E80.sprite = &g_5934E4[g_5940FC[11] + 1];
            g_519B1D = 0;
        } else {
            g_519D28 = &g_5934E4[g_5940FC[12]];
            g_519E7C.ids.state = 3;
            if (g_51B794) {
                g_519B1C |= 1 << g_519B1D;
                g_519B1D++;
            }
        }
    } else if (g_473580->field_6D == 2) {
        g_519D28 = &g_5934E4[g_5940FC[10]];
    } else {
        g_519D28 = &g_5934E4[g_5940FC[8]];
    }
    if ((g_50D2F4 != 0 || g_473580->field_6C != 10) &&
        (g_473580->field_6D != 1 || (g_473580->field_6C != 4 && g_473580->field_6C != 3) ||
         !g_473580->field_29A3)) {
        sub_4351D0();
        sub_435210();
        sub_435290();
        sub_4352D0();
    }
}

void sub_4351D0(void)
{
    int track = g_46C5B0[g_473580->field_72];

    if (track != 16 && track != 17)
        g_519B27 = track / 10;
    else
        g_519B27 = 4;
}

/* NONMATCHING: the source pointer of the copy loop is loaded into a different register. */
void sub_435210(void)
{
    u8 *src, *dst;
    int i;

    g_519B28 = g_4705B8[g_519B27][0];
    g_519B29 = g_4705B8[g_519B27][1];
    g_519D2C = &g_5934E4[g_5940FC[13] + g_519B27];
    src = g_594544[g_519B27];
    dst = g_5940E8;
    for (i = 0; i < 980; i++)
        *dst++ = *src++;
    if (g_4734C8)
        g_4CD880[(u8)g_519D2C->flags] = 1;
}

void sub_435290(void)
{
    int i;

    g_50D2B8 = g_46C5B0[g_473580->field_72];
    i = sub_404300(0);
    g_519D30 = &g_5934E4[g_5940FC[14] + i * 2];
    g_51A84F = 0;
}

void sub_4352D0(void)
{
    g_51A84F = 1;
}

/* NONMATCHING: one 16-bit local is kept on the stack that the original has in a
   register, so the frame is 4 bytes smaller and the loop registers differ */
void sub_4352E0(void)
{
    int i;
    int count = 0;
    s16 x0, x1, y, x2;
    s16 y1, y2, y3;

    if (g_473580->field_6A > 4) {
        if (g_473580->field_29A1 == 0 && g_473580->field_29A2 == 0) {
            if (g_473580->field_2990[0] == 0x80) {
                g_473580->slots[0].field_A = g_473580->field_2990[1];
                sub_415480();
            } else if (g_473580->field_2990[1] == 0x80) {
                g_473580->slots[0].field_A = g_473580->field_2990[0];
                sub_415480();
            }
        }
        y = -32;
        for (i = 0; i < 8; i++) {
            sub_40CD30(&g_ladder_519EA0[i], g_51763C, 1, 1, -144, y, 64, 12);
            if (g_473580->field_29A1 == 0 && g_473580->field_29A2 == i / 2)
                g_51A0BC[count++] = &g_ladder_519EA0[i];
            else if (g_473580->field_29A1 <= 0 && g_473580->field_29A2 <= i / 2)
                sub_40CBE0(&g_ladder_519EA0[i], 0, 0x80, 0x80, 0, 0x1000);
            else if (g_473580->field_2998[i / 2] == g_473580->field_2990[i])
                sub_40CBE0(&g_ladder_519EA0[i], 0x80, 0x80, 0, 0, 0x1000);
            else
                sub_40CBE0(&g_ladder_519EA0[i], 0x80, 0, 0x80, 0, 0x1000);
            y += 16;
        }
        x0 = -72;
        x1 = 8;
        x2 = 72;
        y1 = -24;
        y2 = -8;
    } else {
        x0 = -108;
        x1 = -28;
        x2 = 36;
        y1 = -24;
        y2 = -8;
    }

    y3 = 24;
    for (i = 0; i < 4; i++) {
        sub_40CD30(&g_519FC0[i], g_51763C, 1, 1, x0, y1, 64, 12);
        if (g_473580->field_29A1 == 1 && g_473580->field_29A2 == i / 2)
            g_51A0BC[count++] = &g_519FC0[i];
        else if (g_473580->field_29A1 <= 1 &&
                 (g_473580->field_29A1 != 1 || g_473580->field_29A2 <= i / 2))
            sub_40CBE0(&g_519FC0[i], 0, 0x80, 0x80, 0, 0x1000);
        else if ((&g_473580->field_299C)[i / 2] == g_473580->field_2998[i])
            sub_40CBE0(&g_519FC0[i], 0x80, 0x80, 0, 0, 0x1000);
        else
            sub_40CBE0(&g_519FC0[i], 0x80, 0, 0x80, 0, 0x1000);
        y1 += 32;
    }
    for (i = 0; i < 2; i++) {
        sub_40CD30(&g_51A050[i], g_51763C, 1, 1, x1, y2, 64, 12);
        if (g_473580->field_29A1 == 2 && g_473580->field_29A2 == i / 2)
            g_51A0BC[count++] = &g_51A050[i];
        else if (g_473580->field_29A1 <= 2 &&
                 (g_473580->field_29A1 != 2 || g_473580->field_29A2 <= i / 2))
            sub_40CBE0(&g_51A050[i], 0, 0x80, 0x80, 0, 0x1000);
        else if ((&g_473580->field_299C)[i] == g_473580->field_299E)
            sub_40CBE0(&g_51A050[i], 0x80, 0x80, 0, 0, 0x1000);
        else
            sub_40CBE0(&g_51A050[i], 0x80, 0, 0x80, 0, 0x1000);
        y2 += 64;
    }
    sub_4323F0(&g_51A0C4, g_51763C, 120, 88, 48, 24);
    sub_40CD30(&g_51A098, g_517650, 1, 1, x2, y3, 64, 12);
    if (g_473580->field_29A1 < 3)
        sub_40CBE0(&g_51A098, 0, 0x80, 0x80, 0, 0x1000);
    else
        g_51A0BC[0] = g_51A0BC[1] = &g_51A098;
    g_50D2B0 = g_50D2B4 = 2;

    if ((g_473580->field_6A <= 4 && g_473580->field_29A1 == 1 && g_473580->field_29A2 == 0) ||
        (g_473580->field_6A > 4 && g_473580->field_29A1 == 0 && g_473580->field_29A2 == 0)) {
        g_51A854 = 0;
        sub_458210(&g_51A848, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_458210(&g_51A849, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_415460();
    } else {
        g_51A854 = 4;
        sub_458210(&g_51A848, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
        sub_458210(&g_51A84A, TWEEN_LINEAR, 12, 0, 0, 48, 1);
        sub_4557C0(5, 3);
        sub_415630(0);
        sub_415640();
        sub_415630(g_46DA48);
        sub_415640();
    }
}

void sub_4357E0(void)
{
    switch (g_473580->field_6C) {
    case 2:
    case 3:
    case 4:
    case 11:
        g_519E7C.value = sub_414D90(0);
        g_4CDCB0[g_519E7C.value].field_48 = 1000;
        g_4CDCB0[g_519E7C.value].field_54 = 1000;
        break;
    case 9:
        g_519F0C = sub_414D90(1);
        g_519F10 = sub_414D90(2);
        break;
    }
}

void sub_435870(void)
{
    if (g_50D2AC) {
        g_50D2B0 = g_50D2B4 = 1;
        return;
    }
    switch (g_473580->field_6D) {
    case 0:
        g_50D2B0 = 1;
        switch (g_473580->field_6C) {
        case 0:
            g_50D2B4 = 5;
            break;
        case 1:
            g_50D2B4 = 2;
            break;
        default:
            g_50D2B4 = 1;
            break;
        }
        break;
    case 1:
    case 2:
        g_50D2B4 = g_50D2B0 = g_473580->field_6A;
        break;
    case 3:
        if (g_473580->field_6C == 8)
            g_50D2B0 = g_50D2B4 = 2;
        else
            g_50D2B0 = g_50D2B4 = g_473580->field_6A;
        break;
    case 4:
        g_50D2B4 = g_50D2B0 = g_592B3E;
        break;
    }
}

void sub_435EF0(Preview *preview, int buttons)
{
    Matrix matrix;
    Vector move;

    if (preview->bounce != 1) {
        if (buttons & 0x10) {
            preview->speed += 0x40;
            if (preview->speed > 0x600)
                preview->speed = 0x600;
        }
        if ((buttons & 0x80) && preview->bounce == 0) {
            preview->rise = 8;
            preview->bounce = 1;
        }
        if (buttons & 0x20) {
            preview->speed -= preview->speed < 0 ? 0x20 : 0x80;
            if (preview->speed < -0x300)
                preview->speed = -0x300;
        }
    }
    if (buttons & 1)
        preview->heading -= 5;
    if (buttons & 2)
        preview->heading += 5;
    if ((buttons & 0x40) && preview->state == 0 && g_51A854 == 8) {
        sub_415420();
        if (g_473580->field_6C == 9)
            sub_436100();
        else
            preview->state = 1;
    }
    if (preview->height == 0) {
        if (preview->speed > 0x10)
            preview->speed -= 0x10;
        else if (preview->speed < -0x10)
            preview->speed += 0x10;
        else
            preview->speed = 0;
    }
    if (preview->bounce > 0) {
        preview->height += preview->rise;
        preview->rise--;
        if (preview->height <= 0) {
            switch (preview->bounce) {
            case 1:
                preview->rise = 2;
                preview->bounce++;
                break;
            case 2:
                preview->rise = 1;
                preview->bounce++;
                break;
            case 3:
                preview->rise = 0;
                preview->bounce = 0;
                break;
            }
            preview->height = 0;
        }
    }
    g_4705AC = (preview->heading << 12) / 360;
    g_4705B2 = preview->speed;
    sub_4495B0(g_4705A8, &matrix);
    sub_4490A0(g_4705B0, &matrix, &move);
    preview->positionX += move.x;
    preview->positionY += move.y;
    preview->tileX = ((preview->positionX >> 8) + 32) % 32;
    preview->tileY = ((preview->positionY >> 8) + 32) % 32;
    sub_410BA0(preview->speed * 3000 / 0x600, g_522B60[preview - g_519F24]);
}

/* NONMATCHING: a few bytes of operand order and register choice; the count moves
   between 2 and 13 as declarations earlier in the file change */
void sub_436100(void)
{
    int i;

    switch (g_473580->field_6C) {
    case 2:
    case 3:
    case 4:
    case 11:
        sub_458210(&g_519E81, TWEEN_LINEAR, 12, 0, 0, 0x1800, 1);
        sub_458210(&g_519E80.ids.slide, TWEEN_SLOW_OUT, 12, 0, 0, 150, 1);
        break;
    case 9:
        sub_458210(&g_519F14, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_519F15, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_519F16, TWEEN_SLOW_OUT, 12, 0, -0x400, -0x400, 1);
        sub_458210(&g_519F17, TWEEN_SLOW_OUT, 12, 0, -48, -48, 1);
        sub_458210(&g_519F18, TWEEN_SLOW_OUT, 12, 0, 0, 200, 1);
        sub_458210(&g_519F1A, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_519F1B, TWEEN_SLOW_OUT, 12, 0, 0, 0, 1);
        sub_458210(&g_519F1C, TWEEN_SLOW_OUT, 12, 0, 0x400, 0x400, 1);
        sub_458210(&g_519F1D, TWEEN_SLOW_OUT, 12, 0, 48, 48, 1);
        sub_458210(&g_519F1E, TWEEN_SLOW_OUT, 12, 0, 0, 200, 1);
        sub_458210(&g_519F20, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        sub_458210(&g_519F21, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
        break;
    }
    g_51A854 = 10;
    sub_458210(&g_51A848, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_415460();
    for (i = 0; g_50D2B4 > i; i++) {
        if (g_473580->field_6D == 2)
            sub_458210(&g_519F24[i].slide, TWEEN_SLOW_OUT, 12, (i & 0xfe) * 3, 0, -320, 1);
        else
            sub_458210(&g_519F24[i].slide, TWEEN_SLOW_OUT, 12, i * 3, 0, -320, 1);
    }
    if (g_473580->field_6C != 9 || (g_51A84D >> 1) - g_519F22 == 1) {
        sub_458210(&g_51A84A, TWEEN_LINEAR, 6, 6, 48, 0, 1);
        if (sub_434FF0())
            sub_4557C0(6, 3);
    }
}
