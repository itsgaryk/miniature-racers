/* Screens shown between the races of a challenge or tournament. */
#include "challenge.h"

extern SVector g_51A234[64];         /* shares its memory with the text boxes of other screens */

void sub_417350(int screen, int hideLeft, int hideRight)
{
    g_51B60E = screen;
    g_51B60C = g_51B60D;
    g_51B60D = 2;
    g_51A1CE = 0;
    if (hideLeft)
        sub_458210(&g_51B5E5, TWEEN_SLOW_OUT, 12, 0, 0, -320, 1);
    if (hideRight)
        sub_458210(&g_51B5E6, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_458210(&g_51B5E4, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_415460();
    if (sub_45CCC0())
        sub_45CCE0();
    switch (screen) {
    default:
        sub_415EF0();
        break;
    case 4:
        break;
    case 5:
        if (!g_50D2F8 && (g_473580->field_6C == 5 || g_473580->field_6C == 6 || g_473580->field_6C == 4))
            sub_415EF0();
        sub_415630(17);
        break;
    case 6:
        g_51A3FB = 0;
        switch (g_473580->field_6C) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
            if (g_51B60C == 9) {
                g_51A3FB = 1;
                sub_415280("SELECT\nGROUP", 0);
            }
            break;
        }
        break;
    case 7:
    case 11:
        sub_415630(g_46DA48 + 1);
        break;
    case 8:
        sub_415EF0();
        if (g_473580->field_2976 == 1)
            sub_415630(0);
        else
            sub_415630(20);
        break;
    case 9:
        sub_415EF0();
        sub_4557C0(6, 3);
        sub_415630(21);
        break;
    case 10:
        sub_415630(0);
        break;
    case 12:
        if (g_50D2A0)
            sub_458210(&g_51B5E7, TWEEN_LINEAR, 6, 6, 48, 0, 1);
        sub_4557C0(6, 3);
        sub_41D380(0);
        break;
    }
}

void sub_417560(void)
{
    sub_4557C0(6, 1);
    sub_417350(9, 1, 1);
}

void sub_417590(void)
{
    s16 x = sub_458060(g_51B5E5);
    s16 y = sub_458060(g_51B5E6);
    int screen;
    int i;

    sub_40CCA0(&g_519E1C, 0, y);
    sub_40CCA0(&g_519DF8, -x, 0);
    sub_40CCA0(&g_519DD4, x, 0);
    sub_40CCA0(&g_519E40, x, 0);
    for (i = 0; i < 8; i++) {
        sub_40CCA0(&g_519E64[i], y, 0);
        sub_40CCA0(&g_519E64[i + 8], y, 0);
        sub_40CCA0(&g_519E64[i + 16], y, 0);
    }
    screen = g_51B60D;
    switch (screen) {
    case 1:
        screen = g_51B60E;
        break;
    case 2:
        screen = g_51B60C;
        break;
    }
    switch (screen) {
    default:
        switch (g_473580->field_6C) {
        default:
            sub_41A830(screen, x, y);
            break;
        case 1:
            sub_41A480(screen, x, y);
            break;
        case 2:
        case 3:
        case 4:
        case 11:
            if (g_473580->field_6D == 0)
                sub_41A600(screen, x, y);
            else
                sub_41A830(screen, x, y);
            break;
        case 8:
            sub_41A760(screen, x, y);
            break;
        }
        break;
    case 0:
    case 12:
        break;
    case 4:
        sub_41AF70(screen, x, y);
        break;
    case 6:
        sub_419C00(screen, x, y);
        break;
    case 7:
        sub_418950(screen, x, y);
        break;
    case 8:
        sub_41A220(screen, x, y);
        break;
    case 9:
        sub_418270(screen, x, y);
        break;
    case 10:
        sub_417FE0(screen, x, y);
        break;
    case 11:
        if (sub_417830()) {
            g_51B5D8 = 0;
            g_50D2A0 = g_51B60A == 0;
            if (g_50D2A0) {
                sub_417350(12, 1, 1);
                break;
            }
            switch (g_473580->field_6C) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
                sub_408F90();
                sub_417350(6, 1, 1);
                g_51A3FB = 1;
                break;
            case 8:
                sub_408F90();
            default:
                sub_417350(12, 1, 1);
                break;
            }
        }
        break;
    }
    if (screen == 3 && g_51A663 != 0 && g_51A663 != 5 && g_51A663 != 6)
        sub_4179B0();
    sub_4551E0();
}

int sub_417830(void)
{
    s16 x = sub_458060(g_51B5E4);
    char *text = "";

    switch (g_473580->field_6C) {
    case 0:
        text = "RACE THE\nCHALLENGE\nAGAIN?";
        break;
    case 1:
        text = "RACE ANOTHER\nHEAD-TO-HEAD\nTOURNAMENT?";
        break;
    case 2:
        text = "RACE ANOTHER\nTIME-TRIAL CHALLENGE?";
        break;
    case 3:
    case 5:
    case 9:
    case 11:
        text = "RACE ANOTHER\nCOURSE?";
        break;
    case 4:
        text = "RACE ANOTHER\nTIME-TRIAL TOURNAMENT?";
        break;
    case 6:
        text = "RACE ANOTHER\nTOURNAMENT?";
        break;
    case 8:
        text = "RACE ANOTHER\nKNOCKOUT TOURNAMENT?";
        break;
    }
    sub_40CDA0(text, &g_519E1C, 0xF4);
    sub_4323C0(&g_519D0C, 0, x);
    sub_4323C0(&g_519D4C, 0, x);
    sub_4328F0(&g_519D0C, g_51B60A, 0x1800);
    sub_4328F0(&g_519D4C, g_51B60A == 0, 0x1800);
    sub_432560("YES", &g_519D0C, 0xF4);
    sub_432560("NO", &g_519D4C, 0xF4);
    if (g_51B60D == 11 && sub_417960())
        return 1;
    return 0;
}

int sub_417960(void)
{
    u16 buttons = sub_450EB0();

    if (buttons & 0x140) {
        sub_415420();
        return 1;
    }
    if (g_51B60A) {
        if (buttons & 2) {
            g_51B60A = 0;
            sub_415400();
        }
    } else if (buttons & 1) {
        g_51B60A = 1;
        sub_415400();
    }
    return 0;
}

/* Unlock notice: the new car spins in, with its level number. */
void sub_4179B0(void)
{
    SVector position;

    switch (g_51A663) {
    case 1:
        if (sub_458010(g_51A666)) {
            g_51A638 = sub_458060(g_51A666);
        } else {
            sub_417C30();
            sub_458210(&g_51A667, TWEEN_LINEAR, 12, 0, 0x3555, 0x444, 1);
            g_51A663 = 2;
        }
        break;
    case 2:
        if (sub_458010(g_51A667)) {
            g_519CDC.z = sub_458060(g_51A667);
        } else {
            sub_40CD30(&g_51A63C, g_517650, 1, 1, -160, 56, 320, 12);
            g_51A663 = 3;
        }
        break;
    case 3:
        if (sub_450EB0() & 0x140) {
            g_51A663 = 4;
            sub_458210(&g_51A666, TWEEN_LINEAR, 12, 0, 0x444, 0x3555, 1);
            sub_458210(&g_51A667, TWEEN_LINEAR, 12, 0, 0x444, 0x3555, 1);
        }
        sprintf(g_519BD2, "LEVEL %d", g_51A661);
        sub_40CDA0(g_519BD2, &g_51A63C, 0);
        if (sub_414CA0())
            sub_43C1B0(&g_51A1C4[1], 0, -(g_51A1C4[1].width >> 1), -80);
        break;
    case 4:
        if (!sub_458010(g_51A666) && !sub_458010(g_51A667)) {
            g_51A663 = 5;
        } else {
            g_519CDC.z = sub_458060(g_51A667);
            g_51A638 = sub_458060(g_51A666);
        }
        break;
    }
    if (g_51A663 == 1 || g_51A663 == 2 || g_51A663 == 3 || g_51A663 == 4) {
        sub_417CE0(g_51A634, g_51A638);
        g_519CD4.z += 45;
        g_51A634 -= 2;
    }
    sub_448F80(g_4734D8 / 2, g_4734DC / 2);
    if (g_51A663 == 2 || g_51A663 == 3 || g_51A663 == 4) {
        position.x = g_519CDC.x;
        position.y = g_519CDC.y;
        position.z = g_519CDC.z - 20;
        sub_41C850(g_519CF0, &position, &g_519CD4);
        sub_41C710(g_519CC4, &g_519B78);
    }
}

/* NONMATCHING: how the address of the new model is computed (13 bytes). */
void sub_417C30(void)
{
    SVector position;
    Model *model;

    sub_41B780();
    sub_4085F0();
    g_50D594 = 0x800;
    g_50D598 = 0;
    sub_41C470();
    g_519CDC.x = position.x = 0;
    g_519CDC.y = position.y = 60;
    g_519CDC.z = position.z = 0x3555;
    g_519CD4.x = -682;
    g_519CD4.y = 0;
    g_519CD4.z = 0;
    g_519CF0 = sub_41C380(0x80, &position, &g_519CD4, 0, 0, 1);
    model = g_4CDCB0 + g_519CF0;
    model->field_54 = 0;
    g_519CC4 = model;
}

/* The sunburst behind the unlocked car. */
/* NONMATCHING: registers used to build the two colours, induction variable of the projection loop and
 * two registers in the drawing loop. */
void sub_417CE0(s16 angle, int distance)
{
    Quad quad;
    Matrix matrix;
    int flag;
    Vector translation;
    int colours[4];
    SVector rotation;
    int i;

    rotation.x = 0;
    rotation.y = 0;
    rotation.z = (angle << 12) / 360;
    translation.x = 0;
    translation.y = 0;
    translation.z = distance;
    rotation.pad = 0;
    g_51A664 = (g_51A664 + 1) % 32;
    if (g_4734C8) {
        int g;
        int c;

        c = (sub_417FA0(g_46DB48[0] + 1) | 0xFF00) << 16;
        g = sub_417FA0(g_46DB48[1] + 1);
        c |= (g << 8) | sub_417FA0(g_46DB48[2] + 1);
        colours[3] = c;
        c = (sub_417FA0(g_46DB48[0]) | 0xFF00) << 16;
        g = sub_417FA0(g_46DB48[1]);
        c |= (g << 8) | sub_417FA0(g_46DB48[2]);
        colours[0] = colours[1] = colours[2] = c;
    }
    sub_448F80(0, 0);
    sub_4495B0(&rotation, &matrix);
    sub_4494F0(&matrix, &translation);
    sub_448FA0(&matrix);
    sub_448FE0(&matrix);
    for (i = 0; i < 64; i++) {
        SVector *out = &g_51A434[i];

        sub_449250(&g_51A234[i], &g_5445A0, &out->x, &flag);
        out->y = out->y * 3 / 4;
    }
    quad.field_6 = 0x40;
    quad.field_2 = 4;
    quad.vert[0].index = 2;
    quad.field_4 = 0;
    g_7AD8C0[0].z = g_7AD8C0[1].z = g_7AD8C0[2].z = g_7AD8C0[3].z = 0x898;
    quad.vert[1].index = 1;
    quad.vert[2].index = 3;
    quad.vert[3].index = 0;
    g_7AD8C0[3].x = g_4734D8 / 2;
    g_7AD8C0[3].y = g_4734DC / 2;
    for (i = 0; i < 64; i += 2) {
        g_7AD8C0[0].x = g_51A434[i].x + g_4734D8 / 2;
        g_7AD8C0[0].y = g_51A434[i].y + g_4734DC / 2;
        g_7AD8C0[1].x = g_51A434[(i + 2) % 64].x + g_4734D8 / 2;
        g_7AD8C0[1].y = g_51A434[(i + 2) % 64].y + g_4734DC / 2;
        g_7AD8C0[2].x = g_51A434[(i + 1) % 64].x + g_4734D8 / 2;
        g_7AD8C0[2].y = g_51A434[(i + 1) % 64].y + g_4734DC / 2;
        if (g_4734C8)
            sub_443590(&quad, g_7AD8C0, colours);
        else
            sub_40AD00(&quad);
    }
}

u8 sub_417FA0(u8 *ramp)
{
    int i = g_51A664 >> 3;

    return ramp[i] + (ramp[i + 1] - ramp[i]) * (g_51A664 & 7) / 8;
}
