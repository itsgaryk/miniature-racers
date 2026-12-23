/* The pool of things that are dropped or fired during a race. */
#include <stdlib.h>
#include "options.h"

#define SHOT_COUNT 250

typedef struct ShotSprite {
    u8 field_0[0x14];
    int field_14;
    u8 field_18[0x4C];
    s16 field_64;
    u8 field_66[0x30];
    s16 field_96;
} ShotSprite;

typedef struct Shot {
    Vec3i pos;            /* 24.8 fixed point */
    Vec3i world;
    Vec3i prev;
    Vec3s vel;
    ShotSprite *shadow;
    u16 field_30;
    u16 field_32;
    int field_34;
    int active;
    int field_3C;
    u16 type;
    s16 id;
    struct Shot *next;
    void *field_48;
    union {
        ShotSprite *sprite;
        struct {
            u16 field_4C;
            u16 field_4E;
        } s;
    } u;
    union {
        int armed;
        s16 field_50;      /* type 5 */
    } a;
    u8 field_54[4];
    void *field_58;
    u8 field_5C[8];
    int field_64;
    u8 field_68[0x1C];
} Shot; /* 0x84 */

typedef struct Level {
    u8 field_0[0x78];
    int width;
    int height;
    int cellWidth;
    int cellHeight;
    u8 field_88[0x14];
    struct Cell *cells;
} Level;

typedef struct Cell {
    u16 field_0;
    u16 tile;
    u8 field_4[6];
} Cell; /* 0xA */

typedef struct Surface {
    u8 field_0[0xC];
    u16 field_C;
} Surface;

typedef struct Ground {
    u8 field_0[4];
    s16 x;
    s16 y;
    u8 field_8[4];
    s16 subX;
    s16 subY;
    u8 field_10[4];
    Level *level;          /* also the surface under the object; see sub_44B5D0 */
    u8 field_18[4];
    Cell *cell;
    u8 field_20[6];
    s16 field_26;
} Ground; /* 0x28 */

typedef struct Car {
    Vec3i pos;
    u8 field_C[0xCC];
    s16 field_D8;
    u8 field_DA[0x76];
    int field_150;
    int field_154;
    u8 field_158[0x38];
    s16 field_190;
    u8 field_192[0xD8];
    s16 field_26A;
    u8 field_26C[0x3C];
} Car; /* 0x2A8 */

extern Shot g_50DB78[SHOT_COUNT];
extern Shot *g_515C60; /* free */
extern Shot *g_515C64; /* in use */
extern Car g_522B60[];
extern s8 g_532B00[][8][8];
extern int g_46E658;
extern int g_50D2B4;
extern int g_50DB44;
extern int g_50DB74;
extern s16 g_4720A8[];
extern s16 g_4720AC;
extern u8 g_4720B0[];
extern u8 g_4720B4[];
extern s16 g_4720B8[];
extern u8 g_4720C0[];
extern s16 g_4720C8[];
extern u8 g_4720D0[];
extern u8 g_4720D4[];
extern s16 g_58F8C2;
extern s16 *g_58FCD4;

void sub_401730(Shot *shot);
void sub_408CA0(void *sprite, Vec3i *pos);
void sub_408CD0(void *sprite, s16 image);
ShotSprite *sub_408630(s16 image, Vec3i *pos, s16 *angle, s16 width, s16 height, u8 *colour,
                       s16 a, s16 b, s16 c);
void sub_408F00(void *sprite);
int sub_40EE30(Vec3s *vel, Vec3s *normal, u16 *field_30, Ground *ground, Vec3i *pos);
int sub_4118E0(Vec3i *pos, Ground *ground);
void sub_4131B0(Vec3i *pos);
void sub_41C850(int channel, Vec3s *pos, void *sound);
void sub_41CC40(void *sound, Vec3s *pos, void **result);
void sub_41D070(s16 bank, s16 a, s16 b, s16 volume, Vec3i *pos);
s16 sub_41D140(s16 a, s16 sound, s16 car, s16 b, s16 volume, Vec3i *pos);
int sub_429550(int angle);
int sub_4295B0(int angle);
s16 sub_429670(int x, int y);
void sub_429A90(Shot *shot);
void sub_429B10(Shot *shot);
void sub_429B90(Shot *shot);
void sub_43A3F0(int event);
void sub_43D250(Car *car, s16 a, s16 b);
void sub_44C190(Shot *shot);
void sub_44C250(Vec3i *pos);
void sub_44C3A0(Shot *shot);
void sub_44C6A0(Shot *shot);
void sub_44C7F0(Shot *shot);
void sub_44C950(Shot *shot);
void sub_44CAB0(Shot *shot);
void sub_44CDE0(Shot *shot);
void sub_44D110(Shot *shot);
void sub_44D580(Shot *shot);
void sub_44D770(Shot *shot);
void sub_44D9C0(Shot *shot);
void sub_44DBC0(Shot *shot);
void sub_44DE50(Shot *shot);
void sub_44DFD0(Shot *shot);
void sub_44E220(Shot *shot);
void sub_44E460(Shot *shot);
void sub_44E630(Shot *shot);
void sub_44E710(Vec3i *pos);
void sub_44E7C0(Shot *shot);
void sub_44EA00(Shot *shot);
void sub_44EDD0(Shot *shot);
void sub_44F0A0(Shot *shot);
void sub_44F280(Shot *shot);
void sub_44F790(Shot *shot);
void sub_44FA30(Shot *shot);
void sub_44FC10(Shot *shot, Ground *ground);

void sub_44B080(Shot *shot);
void sub_44B5A0(Shot *shot);
void sub_44B5D0(Shot *shot, Ground *ground);
int sub_44B700(Ground *ground, int dx, int dy);
Shot *sub_44B880(void);
void sub_44B8D0(Shot *shot);
void sub_44BB10(Shot *shot);
void sub_44BDC0(Shot *shot);

static __inline void SetVec3i(Vec3i *v, int x, int y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void sub_44B060(void)
{
    Shot *shot;

    for (shot = g_515C64; shot; shot = shot->next)
        sub_44B080(shot);
}

void sub_44B080(Shot *shot)
{
    Vec3s pos;

    switch (shot->type) {
    case 1:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 2:
    case 4:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 3:
        sub_408CA0(shot->u.sprite, &shot->world);
        break;
    case 6:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 8:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 9:
        pos.x = shot->world.x;
        pos.y = shot->world.y;
        pos.z = (shot->field_64 >> 8) + shot->world.z;
        sub_41CC40(shot->field_58, &pos, &shot->field_48);
        break;
    case 10:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 13:
        pos.x = shot->world.x;
        pos.y = shot->world.y;
        pos.z = shot->world.z;
        sub_41C850(((ShotSprite *)shot->field_48)->field_14, &pos, shot->field_48);
        break;
    case 14:
        sub_429B10(shot);
        break;
    case 15:
        sub_429A90(shot);
        break;
    case 16:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 17:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 18:
        sub_429B90(shot);
        break;
    case 19:
        sub_429B90(shot);
        break;
    case 20:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 21:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 22:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 24:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 26:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 27:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    case 28:
        sub_408CA0(shot->field_48, &shot->world);
        break;
    }
}

/* NONMATCHING: last next = 0 and the free-list store come out in another order */
void sub_44B290(void)
{
    int i;

    for (i = 0; i < SHOT_COUNT - 1; i++)
        g_50DB78[i].next = &g_50DB78[i + 1];
    g_50DB78[SHOT_COUNT - 1].next = 0;
    g_515C60 = g_50DB78;
    g_515C64 = 0;
}

Shot *sub_44B2D0(s16 id)
{
    Shot *shot;

    for (shot = g_515C64; shot; shot = shot->next) {
        if (shot->id == id)
            return shot;
    }
    return 0;
}

void sub_44B2F0(void)
{
    Shot *shot;
    Shot *next;

    for (shot = g_515C64; shot; shot = next) {
        next = shot->next;
        switch (shot->type) {
        case 1:
            sub_44BB10(shot);
            break;
        case 2:
        case 3:
            sub_44C190(shot);
            break;
        case 4:
            sub_44C3A0(shot);
            break;
        case 5:
            if (!shot->a.field_50)
                sub_44C950(shot);
            else
                sub_44C7F0(shot);
            break;
        case 6:
            sub_44CDE0(shot);
            break;
        case 7:
            sub_44D770(shot);
            break;
        case 8:
            sub_44D9C0(shot);
            break;
        case 9:
            sub_44DBC0(shot);
            break;
        case 10:
            sub_44DE50(shot);
            break;
        case 11:
            sub_44CAB0(shot);
            break;
        case 12:
            sub_44DFD0(shot);
            break;
        case 14:
            sub_44EDD0(shot);
            break;
        case 15:
            sub_44EA00(shot);
            break;
        case 16:
            sub_44E220(shot);
            break;
        case 17:
            sub_44C6A0(shot);
            break;
        case 18:
            sub_44F0A0(shot);
            break;
        case 19:
            sub_44F280(shot);
            break;
        case 20:
            sub_44E630(shot);
            break;
        case 21:
            sub_44FA30(shot);
            break;
        case 22:
            sub_44BDC0(shot);
            break;
        case 24:
            sub_44E7C0(shot);
            break;
        case 25:
            sub_44F790(shot);
            break;
        case 26:
            sub_44D580(shot);
            break;
        case 27:
            sub_44D110(shot);
            break;
        case 28:
            sub_44E460(shot);
            break;
        }
    }
}

/* NONMATCHING: esi and ebx are swapped */
int sub_44B470(Shot *shot, Ground *ground, int bounce, int stop)
{
    Vec3s normal;
    int height;
    int z;
    int hit = 0;

    if (!shot->active)
        return 0;
    if (shot->field_3C == 1)
        SetVec3i(&shot->prev, shot->pos.x, shot->pos.y, shot->pos.z);
    if (bounce && (shot->vel.x || shot->vel.y)) {
        sub_401730(shot);
    } else {
        shot->pos.x += shot->vel.x;
        shot->pos.y += shot->vel.y;
    }
    shot->world.x = shot->pos.x >> 8;
    shot->world.y = shot->pos.y >> 8;
    if (shot->field_3C == 1)
        sub_44B5A0(shot);
    height = sub_4118E0(&shot->world, ground) << 8;
    if (!ground->level)
        return 0;
    shot->field_34 = (int)ground->level;
    z = shot->pos.z + shot->vel.z;
    if (height < z) {
        shot->pos.z = height;
        hit = sub_40EE30(&shot->vel, &normal, &shot->field_30, ground, &shot->world);
        if (!hit) {
            if (stop)
                shot->active = 0;
            if (!shot->vel.x && !shot->vel.y)
                shot->active = 0;
        }
    } else {
        shot->pos.z = z;
        shot->field_30 = 0;
        shot->vel.z += 0xDC;
    }
    shot->world.z = shot->pos.z >> 8;
    return hit;
}

void sub_44B5A0(Shot *shot)
{
    Ground ground;

    sub_4118E0(&shot->world, &ground);
    if (ground.field_26 == 1)
        sub_44B5D0(shot, &ground);
}

/* NONMATCHING: ebp and ebx are swapped */
void sub_44B5D0(Shot *shot, Ground *ground)
{
    int hitX;
    int hitY;
    s16 angle = (((Surface *)ground->level)->field_C + 0x200) & 0xC00;

    if (!ground->level) {
        hitY = 1;
        hitX = 1;
    } else {
        if (shot->vel.x > 0)
            hitX = sub_44B700(ground, sub_4295B0(angle + 0x800) >> 12, -sub_429550(angle) >> 12);
        else
            hitX = sub_44B700(ground, sub_4295B0(angle) >> 12, sub_429550(angle) >> 12);
        if (shot->vel.y > 0)
            hitY = sub_44B700(ground, sub_429550(angle) >> 12, sub_4295B0(angle + 0x800) >> 12);
        else
            hitY = sub_44B700(ground, -sub_429550(angle) >> 12, sub_4295B0(angle) >> 12);
    }
    if (hitX && !hitY) {
        shot->vel.y = -shot->vel.y;
        shot->pos.y = shot->prev.y;
    } else if (hitY && !hitX) {
        shot->vel.x = -shot->vel.x;
        shot->pos.x = shot->prev.x;
    } else {
        shot->pos.x = shot->prev.x;
        shot->vel.x = -shot->vel.x;
        shot->pos.y = shot->prev.y;
        shot->vel.y = -shot->vel.y;
    }
    shot->pos.z = shot->prev.z;
    shot->world.x = shot->pos.x >> 8;
    shot->world.y = shot->pos.y >> 8;
}

/* NONMATCHING: ebx and edi are swapped between dx and tile, and two index expressions differ */
int sub_44B700(Ground *ground, int dx, int dy)
{
    Level *level = ground->level;
    int x = ground->x / level->cellWidth;
    int y = ground->y / level->cellHeight;
    int tile = ground->cell->tile;
    s16 solid;

    dx += (ground->subX << 3) / level->cellWidth;
    if (dx < 0) {
        if (x == 0)
            return 0;
        x--;
        tile = level->cells[level->height * x + y].tile;
        dx = 7;
    } else if (dx >= 8) {
        if (level->width - x == 1)
            return 0;
        x++;
        tile = level->cells[level->height * x + y].tile;
        dx = 0;
    }
    dy += (ground->subY << 3) / level->cellHeight;
    if (dy < 0) {
        if (y == 0)
            return 0;
        tile = level->cells[y - 1 + level->height * x].tile;
        dy = 7;
    } else if (dy >= 8) {
        if (level->height - y == 1)
            return 0;
        tile = level->cells[y + 1 + level->height * x].tile;
        dy = 0;
    }
    solid = g_532B00[tile][dx][dy];
    if (solid != 1 && solid != 32)
        return 0;
    return 1;
}

Shot *sub_44B880(void)
{
    Shot *shot;

    for (shot = g_515C60; shot; shot = shot->next)
        ;
    shot = g_515C60;
    if (shot) {
        g_515C60 = shot->next;
        shot->next = g_515C64;
        g_515C64 = shot;
        shot->type = 0;
        shot->field_3C = 0;
        shot->id = 0;
    }
    return shot;
}

/* NONMATCHING: identical cases are merged here and not in the original */
void sub_44B8D0(Shot *shot)
{
    Shot *prev;

    if (!shot)
        return;
    switch (shot->type) {
    case 1:
        sub_408F00(shot->field_48);
        sub_408F00(shot->shadow);
        break;
    case 2:
        sub_408F00(shot->field_48);
        sub_408F00(shot->shadow);
        break;
    case 3:
        sub_408F00(shot->u.sprite);
        break;
    case 8:
        sub_408F00(shot->field_48);
        sub_408F00(shot->shadow);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 16:
    case 17:
    case 20:
    case 22:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
        sub_408F00(shot->field_48);
        break;
    }
    if (shot == g_515C64) {
        g_515C64 = shot->next;
    } else {
        for (prev = g_515C64; prev->next != shot && prev; prev = prev->next)
            ;
        if (prev)
            prev->next = shot->next;
    }
    shot->next = g_515C60;
    g_515C60 = shot;
}

/* NONMATCHING: the video pointer is loaded into ebp instead of edx */
Shot *sub_44B9E0(Vec3i *pos, Vec3s *vel, int owner, int field_96)
{
    Shot *shot;

    if (g_50DB74 > 0) {
        shot = sub_44B880();
        if (shot) {
            shot->id = g_58F8C2;
            g_4720AC = sub_429670(vel->x, vel->y) + 0x400;
            shot->field_48 = sub_408630(g_5940F8->field_3C + 3, pos, g_4720A8, 75, 75, g_4720B0, 0, 1, 0);
            if (shot->field_48)
                ((ShotSprite *)shot->field_48)->field_96 = field_96;
            shot->pos.x = pos->x << 8;
            shot->pos.y = pos->y << 8;
            shot->pos.z = pos->z << 8;
            shot->world.z = shot->pos.z >> 8;
            shot->world.y = shot->pos.y >> 8;
            shot->world.x = shot->pos.x >> 8;
            shot->vel.x = vel->x;
            shot->vel.y = vel->y;
            shot->vel.z = vel->z;
            shot->field_30 = 0;
            shot->field_3C = 1;
            shot->shadow = sub_408630(g_5940F8->field_4, pos, g_4720A8, 20, 20, g_4720B4, 0, 0, 1);
            shot->u.s.field_4C = 100;
            shot->active = 1;
            shot->a.armed = 0;
            shot->u.s.field_4E = owner;
            shot->type = 1;
            return shot;
        }
    }
    return 0;
}

/* NONMATCHING: the argument of sub_408CD0 is computed differently */
void sub_44BB10(Shot *shot)
{
    Ground ground;
    int victim;
    int i;
    int hit;

    sub_44B470(shot, &ground, 1, 0);
    ((ShotSprite *)shot->field_48)->field_64 = sub_429670(shot->vel.x, shot->vel.y) + 0x400;
    sub_44FC10(shot, &ground);
    shot->u.s.field_4C--;
    sub_408CD0(shot->field_48, ((shot->u.s.field_4C & 2) >> 1) + g_5940F8->field_3C + 3);
    if (g_473580->field_6D != 4 || g_46E658) {
        hit = 0;
        for (i = 0; i < g_50D2B4; i++) {
            Car *car = &g_522B60[i];

            if (hit)
                break;
            if (!car->field_150 && !car->field_154) {
                hit = 0;
                if (abs(car->pos.x - shot->pos.x) < 0x3200
                    && abs(car->pos.y - shot->pos.y) < 0x3200
                    && abs(car->pos.z - shot->pos.z) < 0x1400) {
                    hit = 1;
                    victim = i;
                }
                if (shot->u.s.field_4E == i) {
                    if (!hit)
                        shot->a.armed = 1;
                    else if (!shot->a.armed)
                        hit = 0;
                }
            }
        }
        if (hit) {
            sub_44C250(&shot->world);
            if (!g_522B60[victim].field_D8)
                g_522B60[victim].field_26A = sub_41D140(0, 0x2E, victim, 0, 0x7F, &shot->world);
            g_522B60[victim].field_D8 = 0x40;
            if (g_473580->field_6D == 4 && g_46E658) {
                g_58FCD4[2] = shot->id;
                sub_43A3F0(2);
            }
            sub_44B8D0(shot);
            return;
        }
    }
    if (--shot->u.s.field_4C == 0) {
        sub_44C250(&shot->world);
        sub_44B8D0(shot);
    }
}

/* NONMATCHING: the video pointer is loaded into ebp instead of edx */
Shot *sub_44BCE0(Vec3i *pos, int owner, int field_96)
{
    Shot *shot;

    if (g_50DB74 > 0) {
        shot = sub_44B880();
        if (shot) {
            shot->id = g_58F8C2;
            shot->field_48 = sub_408630(g_5940F8->field_3C, pos, g_4720B8, 50, 50, g_4720C0, 0, 1, 0);
            if (shot->field_48)
                ((ShotSprite *)shot->field_48)->field_96 = field_96;
            shot->pos.x = pos->x << 8;
            shot->pos.y = pos->y << 8;
            shot->pos.z = pos->z << 8;
            shot->world.x = shot->pos.x >> 8;
            shot->world.y = shot->pos.y >> 8;
            shot->world.z = shot->pos.z >> 8;
            shot->vel.x = 0;
            shot->vel.y = 0;
            shot->vel.z = 0;
            shot->field_30 = 0;
            shot->a.armed = 0;
            shot->u.s.field_4C = owner;
            shot->u.s.field_4E = 0;
            shot->active = 1;
            shot->type = 22;
            return shot;
        }
    }
    return 0;
}

/* NONMATCHING: register allocation of the loop differs */
void sub_44BDC0(Shot *shot)
{
    Ground ground;
    int hit;
    int victim;
    int i;

    sub_44B470(shot, &ground, 1, 1);
    shot->u.s.field_4E++;
    sub_408CD0(shot->field_48, g_5940F8->field_3C + ((shot->u.s.field_4E & 2) >> 1));
    if (g_473580->field_6D != 4 || g_46E658) {
        hit = 0;
        for (i = 0; i < g_50D2B4; i++) {
            Car *car = &g_522B60[i];

            if (hit)
                break;
            if (!car->field_150 && !car->field_154) {
                hit = 0;
                if (!car->field_190
                    && abs(car->pos.x - shot->pos.x) < 0x3200
                    && abs(car->pos.y - shot->pos.y) < 0x3200
                    && abs(car->pos.z - shot->pos.z) < 0x1400) {
                    hit = 1;
                    victim = i;
                }
                if (shot->u.s.field_4C == i) {
                    if (!hit)
                        shot->a.armed = 1;
                    else if (!shot->a.armed)
                        hit = 0;
                }
            }
            if (hit) {
                sub_41D070(0x13, 0, 0, 0x80, &shot->world);
                sub_44E710(&shot->world);
                sub_44C250(&shot->world);
                sub_43D250(&g_522B60[victim], 1, 0x13);
                sub_4131B0(&shot->world);
                if (g_473580->field_6D == 4 && g_46E658) {
                    g_58FCD4[2] = shot->id;
                    sub_43A3F0(4);
                }
                sub_44B8D0(shot);
                g_50DB44--;
            }
        }
    }
}

/* NONMATCHING: argument setup for sub_408630 is scheduled differently */
Shot *sub_44BF90(Vec3i *pos, Vec3s *vel)
{
    Shot *shot;

    if (g_50DB74 > 0) {
        shot = sub_44B880();
        if (shot) {
            shot->id = g_58F8C2;
            shot->field_48 = sub_408630(g_5940F8->field_4 + 0x21, pos, g_4720C8, 50, 50, g_4720D0, 1, 1, 0);
            shot->pos.x = pos->x << 8;
            shot->pos.y = pos->y << 8;
            shot->pos.z = pos->z << 8;
            shot->world.x = shot->pos.x >> 8;
            shot->world.y = shot->pos.y >> 8;
            shot->world.z = shot->pos.z >> 8;
            shot->vel.x = vel->x;
            shot->vel.y = vel->y;
            shot->vel.z = vel->z;
            shot->field_30 = 0;
            shot->field_3C = 1;
            shot->shadow = sub_408630(g_5940F8->field_C + 0x17, pos, g_4720C8, 20, 20, g_4720D4, 0, 0, 1);
            shot->u.s.field_4C = 1;
            shot->active = 1;
            shot->type = 2;
            return shot;
        }
    }
    return 0;
}
