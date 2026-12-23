/* Cars won in a challenge: the unlock checks and the collection screen. */
#include "challenge.h"

typedef struct Unlock {
    u8 level;
    u8 field_1[11];
} Unlock;
#define UNLOCKS(p) ((Unlock *)&(p)->field_372[0x28])

typedef struct CourseTimes {
    int field_0;
    int field_4;
    int field_8[3];
} CourseTimes; /* 0x14 */

extern int g_50D2B4;
extern int g_50D338;
extern int g_50D33C;
extern int g_50D340;
extern int g_50D344;
extern int g_50D348;
extern u8 g_51A660;                  /* the car just unlocked */
extern u8 g_51A662;
extern CourseTimes g_46C5E8[];
extern s8 g_46DAE8[6];
extern int g_46DAF0[6];              /* percentages of the course time */
extern s8 g_46DB08[8];               /* level unlocked on each course, by kind of award */
extern s8 g_46DB10[8];
extern s8 g_46DB18[8];
extern s8 g_46DB20[8];
extern s8 g_46DB28[8];
extern s8 g_46DB30[8];
extern Matrix g_4734F8;
extern s16 g_539D80[];               /* car of each slot */
extern int g_58F868;
extern u8 g_4CD881;
extern u8 g_4CD886;
extern u8 *g_594568;
extern u8 *g_59456C;
extern u8 *g_5940E8;
extern u8 g_51A258;                  /* tween ids */
extern u8 g_51A2B4;
extern u8 g_51A2B5;
extern u8 g_51A2B6;
extern u8 g_51A2B7;
extern u8 g_51A2B8;
extern u8 g_51A2B9;
extern u8 g_51A2BA;
extern u8 g_51A2BB;
extern u8 g_51A2BC;
extern u8 g_51A2BD;
extern u8 g_51A2BE;
extern u8 g_51A2BF;
extern s16 g_51A2C0;                 /* delay */
extern s8 g_51A2C2;                  /* state of the screen */
extern s8 g_51A2C3;                  /* player being shown */
extern TextBox g_51A234;
extern SVector g_51A25A[];           /* positions of the spinning cars */
extern SVector g_51A27A[];           /* and their rotations */
extern int g_51A29C[];               /* their models */
extern int g_51A2AC;
extern int g_51A2B0;

int sub_404500(int car);
void sub_415670(int sound, int arg);
void sub_417220(void);
void sub_41D070(int sound, int arg1, int arg2, int volume, int arg4);
void sub_41DDC0(Player *player, int car);
int sub_41E130(Player *player, int level);
void sub_43CAD0(void);
void sub_448F90(int depth);
void sub_449020(void);
void sub_449060(void);
void sub_4491C0(SVector *in, Matrix *matrix, int *out);
void sub_449CD0(Matrix *a, Matrix *b, Matrix *out);
void sub_4557B0(int x, int y);

typedef struct Mesh {
    int count;
    int field_4[3];
    SVector *vertices;
} Mesh;

extern Mesh *g_5936E8;               /* the mesh of the car just loaded */

/* NONMATCHING: the two 0x3D4-byte palette copies are rep movsb in the original (rep movsd here),
 * and base and index are swapped in five byte loads. */
void sub_418950(int screen, s16 x, s16 y)
{
    Player *owner = &g_473580->players[g_473580->slots[0].field_A];
    Player *player = &g_473580->players[g_473580->slots[g_50D2B4 - 1].field_A];
    int car = g_539D80[g_473580->slots[g_50D2B4 - 1].field_9];
    int i;

    switch (g_51A2C2) {
    case 0:
        if (!sub_458010(g_51B5E5)) {
            sub_458210(&g_51A2B4, TWEEN_SLOW_IN, 12, 12, 700, 0, 1);
            g_51A2C2 = 1;
            memcpy(g_5940E8, g_59456C, 0x3D4);
            g_58F868 = 1;
            g_4CD881 = 1;
            g_4CD886 = 1;
        }
        break;
    case 1:
        if (!sub_458010(g_51A2B4))
            g_51A2C2 = 2;
        break;
    case 2:
        g_51A2C2 = 3;
        sub_458210(&g_51A2BB, TWEEN_BOUNCE, 12, 0, -300, 100, 1);
        sub_458210(&g_51A258, TWEEN_SLOW_IN, 12, 0, 160, 0, 1);
        break;
    case 3:
        if (!sub_458010(g_51A2BB)) {
            if (g_51A2C3 - g_50D2B4 == -1 && UNLOCKS(owner)[car].level >= UNLOCKS(player)[car].level) {
                g_51A2C2 = 6;
                sub_458210(&g_51A2B6, TWEEN_SLOW_IN, 12, 0, -800, 250, 1);
                sub_458210(&g_51A2B7, TWEEN_SLOW_OUT, 6, 6, 341, -682, 1);
                sub_458210(&g_51A2B8, TWEEN_SLOW_OUT, 6, 6, 455, 0, 1);
                sub_458210(&g_51A2B9, TWEEN_SLOW_OUT, 6, 6, 0, 455, 1);
            } else {
                if (g_51A2C3 - g_50D2B4 == -1) {
                    for (i = UNLOCKS(owner)[car].level; i < UNLOCKS(player)[car].level; i++)
                        sub_41DDC0(owner, car);
                }
                g_51A2C2 = 4;
                sub_458210(&g_51A2B4, TWEEN_BOUNCE, 18, 0, 0, 0, 1);
                sub_458210(&g_51A2BD, TWEEN_LINEAR, 6, 12, -682, -341, 1);
                sub_458210(&g_51A2BE, TWEEN_LINEAR, 6, 12, 0, 0, 1);
                sub_458210(&g_51A2BF, TWEEN_LINEAR, 6, 12, 455, 227, 1);
                sub_458210(&g_51A2BA, TWEEN_SLOW_IN, 12, 6, -125, 200, 1);
                sub_458210(&g_51A2BB, TWEEN_SLOW_IN, 6, 6, 100, -175, 1);
                sub_458210(&g_51A2BC, TWEEN_SLOW_IN, 12, 6, 512, 750, 1);
                sub_415460();
            }
            if (g_51A2C3 - g_50D2B4 == -1)
                memset(&UNLOCKS(player)[car], 0, sizeof(Unlock));
        }
        break;
    case 4:
        if (!sub_458010(g_51A2BB)) {
            g_51A2C2 = 5;
            sub_458210(&g_51A2BB, TWEEN_SLOW_OUT, 5, 1, -175, 100, 1);
            sub_458210(&g_51A258, TWEEN_SLOW_OUT, 12, 0, 0, 160, 1);
        }
        break;
    case 5:
        if (!sub_458010(g_51A2B4))
            sub_419A60();
        break;
    case 6:
        if (!sub_458010(g_51A2B6) && !sub_458010(g_51A2B7) && !sub_458010(g_51A2B8) && !sub_458010(g_51A2B9)) {
            sub_41D070(0x23, 0, 0, 0x7F, 0);
            g_51A2C2 = 7;
            g_51A2C0 = 16;
        }
        break;
    case 7:
        if (g_51A2C0 > 0) {
            g_51A2C0--;
        } else {
            sub_458210(&g_51A2B6, TWEEN_SLOW_OUT, 12, 0, -475, -1275, 1);
            sub_458210(&g_51A2BA, TWEEN_SLOW_OUT, 12, 0, -125, -925, 1);
            sub_458210(&g_51A2BB, TWEEN_SLOW_OUT, 12, 0, 100, 100, 1);
            sub_458210(&g_51A2BC, TWEEN_SLOW_OUT, 12, 0, 512, 512, 1);
            sub_458210(&g_51A258, TWEEN_SLOW_OUT, 12, 0, 0, 160, 1);
            g_51A2C2 = 8;
        }
        break;
    case 8:
        if (!sub_458010(g_51A2B6))
            sub_419A60();
        break;
    case 9:
        if (!sub_458010(g_51A2B4)) {
            g_51A2C2 = 10;
            sub_43CAD0();
            sub_417220();
            sub_415A60(3);
            sub_458210(&g_51B5E4, TWEEN_SLOW_IN, 12, 75, 320, 0, 1);
            sub_458210(&g_51B5E5, TWEEN_SLOW_IN, 12, 0, -220, 64, 1);
            memcpy(g_5940E8, g_594568, 0x3D4);
            g_58F868 = 1;
        }
        break;
    }
    switch (g_51A2C2) {
    case 0:
    case 9:
    case 10:
        sub_418680(screen, x);
        break;
    }
    sprintf(g_519BD2, "%s'S COLLECTION", sub_4097E0(0));
    sub_40CCA0(&g_519DF8, y, 0);
    sub_40CDA0(g_519BD2, &g_519DF8, 0xF4);
    switch (g_51A2C2) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        switch (g_51A2C2) {
        case 3:
            g_51A25A[g_51A2C3].y = sub_458060(g_51A2BB);
            break;
        case 4:
        case 5:
            g_51A27A[g_51A2C3].x = sub_458060(g_51A2BD);
            g_51A27A[g_51A2C3].y = sub_458060(g_51A2BE);
            g_51A27A[g_51A2C3].z = sub_458060(g_51A2BF);
        case 8:
            g_51A25A[g_51A2C3].x = sub_458060(g_51A2BA);
            g_51A25A[g_51A2C3].y = sub_458060(g_51A2BB);
            g_51A25A[g_51A2C3].z = sub_458060(g_51A2BC);
            break;
        }
        sub_40CCA0(&g_51A234, 0, sub_458060(g_51A258));
        sub_40CDA0(sub_4097E0(g_51A2C3), &g_51A234, 0xF4);
        sub_41C850(g_51A29C[g_51A2C3], &g_51A25A[g_51A2C3], &g_51A27A[g_51A2C3]);
        sub_41C710(&g_4CDCB0[g_51A29C[g_51A2C3]], &g_519B78);
        break;
    }
    switch (g_51A2C2) {
    case 6:
    case 7:
    case 8: {
        SVector position;
        SVector rotation;

        rotation.x = sub_458060(g_51A2B7);
        rotation.y = sub_458060(g_51A2B8);
        rotation.z = sub_458060(g_51A2B9);
        position.z = 512;
        if (g_51A2C2 == 8) {
            position.x = sub_458060(g_51A2B6);
            position.y = 250;
        } else {
            position.x = -475;
            position.y = sub_458060(g_51A2B6);
        }
        sub_41C850(g_51A2AC, &position, &rotation);
        sub_41C710(&g_4CDCB0[g_51A2AC], &g_519B78);
        break;
    }
    }
    if (g_51A2C2 != 10 && g_51A2C2 != 0) {
        SVector position = {140, 30, 512};
        SVector rotation = {182, -238, 0};

        switch (g_51A2C2) {
        default:
            position.x += sub_458060(g_51A2B4);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            position.y += sub_458060(g_51A2B4);
            break;
        }
        sub_41C850(g_51A2B0, &position, &rotation);
        sub_419AD0(&g_4CDCB0[g_51A2B0], &g_519B78);
    }
    if (sub_4192E0(0)) {
        g_50D2A0 = 1;
        sub_417350(12, 1, 0);
        sub_458210(&g_51B5E5, TWEEN_SLOW_OUT, 12, 0, 64, -220, 1);
        sub_458210(&g_51A2B4, TWEEN_SLOW_OUT, 12, 0, 0, 700, 1);
        sub_458210(&g_51A2B5, TWEEN_SLOW_OUT, 12, 0, 0, 4096, 1);
    }
}

/* The OK button (and EXIT), returns nonzero when the screen is finished with. */
/* NONMATCHING: the original reloads g_51A663 twice inside the last test, and swaps esi and edi. */
int sub_4192E0(int withExit)
{
    s16 x = sub_458060(g_51B5E4);
    u16 buttons;

    sub_4323C0(&g_519D4C, 0, x);
    sub_4328F0(&g_519D4C, g_51B60A == 0, 0x1800);
    sub_432560("OK", &g_519D4C, 0xF4);
    if (withExit) {
        sub_4323C0(&g_519D0C, 0, x);
        sub_4328F0(&g_519D0C, g_51B60A, 0x1800);
        sub_432560("EXIT", &g_519D0C, 0xF4);
    }
    if (!sub_458010(g_51B5E4)) {
        if (withExit) {
            if (g_51B60D != 0 && g_51B60D != 1 && g_51B60D != 2)
                return sub_417960();
        } else if (g_51B60D != 0 && g_51B60D != 1 && g_51B60D != 2) {
            buttons = sub_450EB0();
            if ((g_51A663 == 0 && (buttons & 0x140)) || (g_51A663 != 0 && g_51A663 != 6)) {
                if (g_51A663 == 0 && (buttons & 0x140))
                    sub_415420();
                return !sub_419410();
            }
            if (buttons & 0x140) {
                sub_415420();
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

/* Returns nonzero while the unlock notice is wanted or showing. */
int sub_419410(void)
{
    int result;
    int ready = sub_414E60(&result);
    int busy = g_50D340 || g_50D344 || g_50D33C || g_50D338 || g_50D348;
    int unlocked;

    if (!busy && g_473580->field_6D == 0 && g_51B60D == 3 && ready) {
        switch (g_51A663) {
        case 0:
            unlocked = 0;
            if (sub_45CCC0())
                sub_45CCE0();
            switch (g_473580->field_6C) {
            case 0:
                if (sub_4199A0() || sub_4198E0() || sub_419790() || sub_419740())
                    unlocked = 1;
                break;
            case 1:
                if (sub_419870())
                    unlocked = 1;
                break;
            case 2:
                if (sub_419800() || sub_419580())
                    unlocked = 1;
                break;
            case 3:
                if (sub_419580())
                    unlocked = 1;
                break;
            }
            if (unlocked)
                sub_415670(0x13, 150);
            return unlocked;
        case 1:
        case 2:
        case 3:
        case 4:
            return 1;
        case 5:
            g_51A663 = 6;
            return 0;
        }
    }
    return 0;
}

/* A fast enough time unlocks a car. */
int sub_419580(void)
{
    Player *player = &g_473580->players[g_473580->field_6C == 3 ? (s8)g_473580->field_2988[0] : g_473580->field_2977];
    int best = g_473580->field_6B == 3 ? g_473580->slots[g_473580->field_72 * 4 + 9].field_0
                                       : g_473580->slots[g_473580->field_72 * 4 + 8].field_0;
    int time;
    int target;
    int i;

    if (g_473580->field_6B == 1) {
        time = g_473580->slots[0].field_0;
        target = g_46C5E8[g_473580->field_72].field_0;
    } else {
        time = g_473580->slots[0].field_4;
        target = g_46C5E8[g_473580->field_72].field_4;
    }
    if (time < best && time < 0x7FFFFFFF) {
        for (i = 0; i < 6; i++) {
            if (g_46DAF0[i] * target / 100 > time) {
                sub_419690(player, g_46DAE8[i]);
                return 1;
            }
        }
    }
    return 0;
}

void sub_419690(Player *player, int level)
{
    Mesh *mesh;
    int i;

    g_51A660 = sub_41E130(player, level);
    g_51A661 = player->field_372[0x28 + (s8)g_51A660 * 12];
    g_51A663 = 1;
    g_51A662 = player->field_A;
    sub_458210(&g_51A666, TWEEN_LINEAR, 12, 0, 0x3555, 0x444, 1);
    sub_415A60(0);
    sub_4557B0(10, 11);
    sub_404500((s8)g_51A660);
    mesh = g_5936E8;
    for (i = 0; i < mesh->count; i++) {
        mesh->vertices[i].x <<= 2;
        mesh->vertices[i].y <<= 2;
        mesh->vertices[i].z <<= 2;
    }
}

int sub_419740(void)
{
    Player *player = &g_473580->players[g_473580->field_2977];

    if (!g_473580->slots[0].field_9) {
        sub_419690(player, g_46DB08[g_473580->field_2974]);
        return 1;
    }
    return 0;
}

int sub_419790(void)
{
    Player *player = &g_473580->players[g_473580->field_2977];

    if (sub_45C840(g_473580->field_2974) - g_473580->field_2975 == 1) {
        sub_419690(player, g_46DB10[g_473580->field_2974]);
        return 1;
    }
    return 0;
}

int sub_419800(void)
{
    Player *player = &g_473580->players[g_473580->field_2977];

    if (sub_45C840(g_473580->field_2974) - g_473580->field_2975 == 1) {
        sub_419690(player, g_46DB18[g_473580->field_2974]);
        return 1;
    }
    return 0;
}

int sub_419870(void)
{
    Player *player = &g_473580->players[g_473580->field_2977];

    if (sub_45C840(g_473580->field_2974) - g_473580->field_2975 == 1) {
        sub_419690(player, g_46DB20[g_473580->field_2974]);
        return 1;
    }
    return 0;
}

int sub_4198E0(void)
{
    Player *player = &g_473580->players[g_473580->field_2977];
    int i;

    if (sub_45C840(g_473580->field_2974) - 1 > g_473580->field_2975)
        return 0;
    for (i = 0; i < sub_45C840(g_473580->field_2974); i++) {
        if (sub_45C9C0(player, g_473580->field_2974, i) >= 2)
            return 0;
    }
    sub_419690(player, g_46DB28[g_473580->field_2974]);
    return 1;
}

int sub_4199A0(void)
{
    Player *player = &g_473580->players[g_473580->field_2977];
    int i;

    if (sub_45C840(g_473580->field_2974) - 1 > g_473580->field_2975)
        return 0;
    for (i = 0; i < sub_45C840(g_473580->field_2974); i++) {
        if (sub_45C9C0(player, g_473580->field_2974, i) != 0)
            return 0;
    }
    sub_419690(player, g_46DB30[g_473580->field_2974]);
    return 1;
}

/* Move on to the next player's collection, or leave. */
void sub_419A60(void)
{
    g_51A2C3 += g_50D2B4 - 1;
    if (g_51A2C3 < g_473580->field_6A) {
        g_51A2C2 = 2;
        return;
    }
    g_51A2C2 = 9;
    sub_415EF0();
    sub_458210(&g_51B5E6, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
    sub_458210(&g_51A2B4, TWEEN_SLOW_OUT, 12, 0, 0, 700, 1);
}

/* The trophy car in the corner of the collection. */
/* NONMATCHING: stack slots of the two local vectors are swapped (13 bytes). */
void sub_419AD0(Model *model, Matrix *camera)
{
    int flag;
    Point screen;
    SVector v;

    sub_448F90(0x100);
    sub_449CD0(camera, &model->local, &model->world);
    sub_448FE0(camera);
    sub_448FA0(&g_4734F8);
    sub_4491C0(&model->offset, &g_5445A0, model->world.t);
    sub_448FE0(&g_4734F8);
    sub_448FA0(camera);
    v.x = model->world.t[0];
    v.y = model->world.t[1];
    v.z = model->world.t[2];
    sub_4491C0(&v, &g_5445A0, model->world.t);
    sub_449060();
    sub_448FA0(&model->world);
    sub_448FE0(&model->world);
    v.x = 0;
    v.y = 0;
    v.z = 0;
    sub_449250(&v, &g_5445A0, &screen.x, &flag);
    sub_449020();
    sub_43C1B0(&g_5934E4[1086], 1, screen.x - 390, screen.y - 279);
    sub_43C1B0(&g_5934E4[1085], 0xFA, screen.x - 390, screen.y - 310);
    sub_448F90(0x200);
}
