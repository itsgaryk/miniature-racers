/* gamemath.c -- trigonometry, moving track parts, visible windows */

#include <stdlib.h>
#include <string.h>

#include "carupdate.h"
#include "game.h"
#include "gamemath.h"
#include "racesetup.h"
#include "sound.h"
#include "trackobj.h"
#include "view.h"

/* An angle is 4096 to the turn, and a result is 4096 = 1.0. */
// FUNCTION: 0x00429550
s32 Sin(s32 angle)
{
    angle &= 4095;
    if (angle < 1024)
    {
        return g_46ebc0[angle];
    }
    if (angle < 2048)
    {
        return g_46ebc0[2048 - angle];
    }
    if (angle < 3072)
    {
        return -g_46ebc0[angle - 2048];
    }
    return -g_46ebc0[4096 - angle];
}

// FUNCTION: 0x004295b0
s32 Cos(s32 angle)
{
    angle &= 4095;
    if (angle < 1024)
    {
        return g_46ebc0[1024 - angle];
    }
    if (angle < 2048)
    {
        return -g_46ebc0[angle - 1024];
    }
    if (angle < 3072)
    {
        return -g_46ebc0[3072 - angle];
    }
    return g_46ebc0[angle - 3072];
}

// FUNCTION: 0x00429610
s32 Tan(s32 angle)
{
    angle &= 4095;
    if (angle < 1024)
    {
        return g_46f3c8[angle];
    }
    if (angle < 2048)
    {
        return -g_46f3c8[2048 - angle];
    }
    if (angle < 3072)
    {
        return g_46f3c8[angle - 2048];
    }
    return -g_46f3c8[4096 - angle];
}

/* The angle of the vector (x, y), found with a binary search in the tangents. */
// FUNCTION: 0x00429670
s32 ArcTan(s32 x, s32 y)
{
    s32 step = 256;
    s32 tangent;
    u16 *entry;
    u16 angle;

    if (x == 0)
    {
        if (y >= 0)
        {
            return 1024;
        }
        return 3072;
    }
    tangent = abs((y << 12) / x);
    entry = &g_46f3c8[511];
    while (step >= 1)
    {
        if (*entry > tangent)
        {
            entry -= step;
        }
        else
        {
            entry += step;
        }
        step >>= 1;
    }
    angle = entry - g_46f3c8;
    if (y < 0)
    {
        if (x < 0)
        {
            return angle - 2048;
        }
        return -angle;
    }
    if (x < 0)
    {
        return 2048 - angle;
    }
    return angle;
}

// FUNCTION: 0x00429710
s32 SquareRoot(s32 value)
{
    s32 shift = 0;
    s32 root;

    while (value >= 512)
    {
        value >>= 2;
        shift++;
    }
    root = g_46fbd0[value];
    if (shift > 4)
    {
        return root << (shift - 4);
    }
    return root >> (4 - shift);
}

// FUNCTION: 0x00429750
s32 sub_429750(s32 value)
{
    return value * value >> 8;
}

// FUNCTION: 0x00429760
s32 SumOfSquares(s32 a, s32 b)
{
    return a * a + b * b;
}

// FUNCTION: 0x00429770
void sub_429770(void)
{
    s32 i;

    g_516054[0] = 0;
    g_516054[1] = 0;
    g_51605c.frame[0] = 0;
    g_51605c.frame[1] = 0;
    g_51605c.length[0] = 0;
    g_51605c.length[1] = 0;
    g_51604c = 0;
    g_516050 = 0;
    for (i = 0; i < 40; i++)
    {
        g_590dd0[i] = 0;
    }
}

// FUNCTION: 0x004297b0
s16 sub_4297b0(s32 value, s32 divisor, s32 *remainder)
{
    s32 total = *remainder + (value << 16) / divisor;

    *remainder = total & 0xffff;
    return total >> 16;
}

// FUNCTION: 0x004297e0
void sub_4297e0(void)
{
    s32 i;
    s32 k;
    s32 offset;

    for (i = 0; i < 2; i++)
    {
        if (g_51605c.length[i] > g_51605c.frame[i])
        {
            switch (g_51605c.kind[i])
            {
            case 0:
                offset = ((g_51605c.frame[i] << 16) / g_51605c.length[i] * 400) >> 16;
                for (k = 0; k < 20; k++)
                {
                    g_590dd0[k]->vz = g_590d30[k].vz + offset;
                }
                break;
            case 1:
                offset = g_51605c.frame[i];
                for (k = 0; k < 20; k++)
                {
                    g_590dd0[k]->vx = g_590d30[k].vx - offset;
                }
                break;
            case 2:
                offset = g_51605c.length[i] - g_51605c.frame[i];
                for (k = 0; k < 20; k++)
                {
                    g_590dd0[k]->vx = g_590d30[k].vx - offset;
                }
                break;
            case 3:
                offset = 400 - (((g_51605c.frame[i] << 16) / g_51605c.length[i] * 400) >> 16);
                for (k = 0; k < 20; k++)
                {
                    g_590dd0[k]->vz = g_590d30[k].vz + offset;
                }
                break;
            case 4:
                if (g_544858)
                {
                    for (k = 0; k < 10; k++)
                    {
                        g_590dd0[k]->vz = -200 - g_590dd0[k]->vz;
                    }
                }
                g_51605c.frame[i] = -1;
                break;
            case 5:
                if (g_544858)
                {
                    for (k = 10; k < 20; k++)
                    {
                        g_590dd0[k]->vz = -46 - g_590dd0[k]->vz;
                    }
                }
                g_51605c.frame[i] = -1;
                break;
            case 6:
                if (g_544858)
                {
                    for (k = 0; k < 10; k++)
                    {
                        g_590dd0[k]->vz = -46 - g_590dd0[k]->vz;
                    }
                }
                g_51605c.frame[i] = -1;
                break;
            }
            g_51605c.frame[i]++;
        }
    }
}

// FUNCTION: 0x00429990
void sub_429990(s32 kind)
{
    switch (kind)
    {
    case 0:
        g_51605c.frame[0] = 0;
        g_51605c.length[0] = 106;
        g_51605c.kind[0] = kind;
        break;
    case 1:
        g_51605c.frame[0] = 0;
        g_51605c.length[0] = 35;
        g_51605c.kind[0] = kind;
        break;
    case 2:
        g_51605c.frame[0] = 0;
        g_51605c.length[0] = 35;
        g_51605c.kind[0] = kind;
        break;
    case 3:
        g_51605c.frame[0] = 0;
        g_51605c.length[0] = 70;
        g_51605c.kind[0] = kind;
        break;
    case 4:
        g_51605c.frame[0] = 0;
        g_51605c.length[0] = 1;
        g_51605c.kind[0] = kind;
        break;
    case 5:
        g_51605c.frame[1] = 0;
        g_51605c.length[1] = 1;
        g_51605c.kind[1] = kind;
        break;
    case 6:
        g_51605c.frame[0] = 0;
        g_51605c.length[0] = 1;
        g_51605c.kind[0] = kind;
        break;
    }
}

// FUNCTION: 0x00429a80
void sub_429a80(void)
{
}

// FUNCTION: 0x00429a90
void sub_429a90(effect_t *effect)
{
    SVECTOR rotation;
    SVECTOR position;
    object_t *object = effect->u.flyer.model;
    s32 handle = object->unk_14;

    rotation.vx = object->rotation.vx;
    rotation.vy = object->rotation.vy;
    rotation.vz = object->rotation.vz;
    position.vx = effect->world.vx;
    position.vy = effect->world.vy;
    position.vz = effect->world.vz;
    sub_41c850(handle, &position, &rotation);
    rotation.vx = effect->u.flyer.rotation.vx;
    rotation.vy = effect->u.flyer.rotation.vy;
    rotation.vz = 0;
    sub_41c8b0(handle, &rotation);
}

// FUNCTION: 0x00429b10
void sub_429b10(effect_t *effect)
{
    SVECTOR rotation;
    SVECTOR position;
    object_t *object = effect->u.flyer.model;
    s32 handle = object->unk_14;

    rotation.vx = object->rotation.vx;
    rotation.vy = object->rotation.vy;
    rotation.vz = object->rotation.vz;
    position.vx = effect->world.vx;
    position.vy = effect->world.vy;
    position.vz = effect->world.vz;
    sub_41c850(handle, &position, &rotation);
    rotation.vx = effect->u.flyer.rotation.vx;
    rotation.vy = effect->u.flyer.rotation.vy;
    rotation.vz = 0;
    sub_41c8b0(handle, &rotation);
}

// FUNCTION: 0x00429b90
void sub_429b90(effect_t *effect)
{
    SVECTOR rotation;
    SVECTOR position;
    object_t *object = effect->u.flyer.model;
    s32 handle = object->unk_14;

    rotation.vx = object->rotation.vx;
    rotation.vy = object->rotation.vy;
    rotation.vz = object->rotation.vz;
    position.vx = effect->world.vx;
    position.vy = effect->world.vy;
    position.vz = effect->world.vz;
    sub_41c850(handle, &position, &rotation);
    rotation.vx = effect->u.swimmer.unk_74;
    rotation.vy = effect->u.swimmer.unk_76;
    rotation.vz = 0;
    sub_41c8b0(handle, &rotation);
}

// FUNCTION: 0x00429c10
void sub_429c10(void)
{
    g_515c68[0].vx = 3836;
    g_515c68[0].vy = 899;
    g_515c68[0].vz = 0;
    g_515c68[1].vx = 4813;
    g_515c68[1].vy = 166;
    g_515c68[1].vz = 0;
    g_515c68[2].vx = 6553;
    g_515c68[2].vy = 166;
    g_515c68[2].vz = 0;
    g_515c68[3].vx = 7430;
    g_515c68[3].vy = 984;
    g_515c68[3].vz = 0;
    g_515c68[4].vx = 6946;
    g_515c68[4].vy = 1779;
    g_515c68[4].vz = 0;
    g_515c68[5].vx = 6235;
    g_515c68[5].vy = 1779;
    g_515c68[5].vz = 0;
    g_515c68[6].vx = 5143;
    g_515c68[6].vy = 1173;
    g_515c68[6].vz = 0;
    g_515c68[7].vx = 3765;
    g_515c68[7].vy = 1010;
    g_515c68[7].vz = 0;
    g_515c68[8].vx = 2654;
    g_515c68[8].vy = 633;
    g_515c68[8].vz = 0;
    g_515c68[9].vx = 7870;
    g_515c68[9].vy = 882;
    g_515c68[9].vz = -116;
    g_515c68[10].vx = 6791;
    g_515c68[10].vy = 592;
    g_515c68[10].vz = -130;
    g_515c68[11].vx = 7931;
    g_515c68[11].vy = 2084;
    g_515c68[11].vz = -120;
    g_515c68[12].vx = 7494;
    g_515c68[12].vy = 2783;
    g_515c68[12].vz = -100;
    g_515c68[13].vx = 8000;
    g_515c68[13].vy = 4329;
    g_515c68[13].vz = -110;
    g_515c68[14].vx = 7459;
    g_515c68[14].vy = 2615;
    g_515c68[14].vz = -120;
    g_515c68[15].vx = 6625;
    g_515c68[15].vy = 791;
    g_515c68[15].vz = -100;
    g_515c68[16].vx = 4742;
    g_515c68[16].vy = 180;
    g_515c68[16].vz = -120;
    g_515c68[17].vx = 6261;
    g_515c68[17].vy = 852;
    g_515c68[17].vz = -130;
    g_515c68[18].vx = 3836;
    g_515c68[18].vy = 899;
    g_515c68[18].vz = -256;
    g_515c68[19].vx = 2511;
    g_515c68[19].vy = 161;
    g_515c68[19].vz = -120;
    g_515c68[20].vx = 907;
    g_515c68[20].vy = 631;
    g_515c68[20].vz = -100;
    g_515c68[21].vx = 392;
    g_515c68[21].vy = 1629;
    g_515c68[21].vz = -160;
    g_515c68[22].vx = 1399;
    g_515c68[22].vy = 2346;
    g_515c68[22].vz = -80;
    g_515c68[23].vx = 1155;
    g_515c68[23].vy = 2833;
    g_515c68[23].vz = -100;
    g_515c68[24].vx = 1567;
    g_515c68[24].vy = 2713;
    g_515c68[24].vz = -80;
    g_515c68[25].vx = 1845;
    g_515c68[25].vy = 2881;
    g_515c68[25].vz = -120;
    g_515c68[26].vx = 2122;
    g_515c68[26].vy = 3907;
    g_515c68[26].vz = -120;
    g_515c68[27].vx = 3785;
    g_515c68[27].vy = 5022;
    g_515c68[27].vz = -100;
    g_515c68[28].vx = 2712;
    g_515c68[28].vy = 5660;
    g_515c68[28].vz = -234;
    g_515c68[29].vx = 2233;
    g_515c68[29].vy = 3797;
    g_515c68[29].vz = -180;
    g_515c68[30].vx = 1566;
    g_515c68[30].vy = 2362;
    g_515c68[30].vz = -120;
    g_515c68[31].vx = 1576;
    g_515c68[31].vy = 2738;
    g_515c68[31].vz = -80;
    g_515c68[32].vx = 446;
    g_515c68[32].vy = 2258;
    g_515c68[32].vz = -120;
    g_515c68[33].vx = 480;
    g_515c68[33].vy = 467;
    g_515c68[33].vz = -130;
    g_515c68[34].vx = 3302;
    g_515c68[34].vy = 470;
    g_515c68[34].vz = -140;
}

// FUNCTION: 0x00429fa0
void sub_429fa0(void)
{
    g_515c68[0].vx = 4813;
    g_515c68[0].vy = 7821;
    g_515c68[0].vz = 0;
    g_515c68[1].vx = 5499;
    g_515c68[1].vy = 8362;
    g_515c68[1].vz = 0;
    g_515c68[2].vx = 6391;
    g_515c68[2].vy = 8537;
    g_515c68[2].vz = 0;
    g_515c68[3].vx = 6753;
    g_515c68[3].vy = 8847;
    g_515c68[3].vz = 0;
    g_515c68[4].vx = 7381;
    g_515c68[4].vy = 9104;
    g_515c68[4].vz = 0;
    g_515c68[5].vx = 7681;
    g_515c68[5].vy = 8570;
    g_515c68[5].vz = 0;
    g_515c68[6].vx = 7274;
    g_515c68[6].vy = 7976;
    g_515c68[6].vz = 0;
    g_515c68[7].vx = 7740;
    g_515c68[7].vy = 7378;
    g_515c68[7].vz = 0;
    g_515c68[8].vx = 7734;
    g_515c68[8].vy = 6482;
    g_515c68[8].vz = 0;
    g_515c68[9].vx = 7179;
    g_515c68[9].vy = 6090;
    g_515c68[9].vz = 0;
    g_515c68[10].vx = 6967;
    g_515c68[10].vy = 5450;
    g_515c68[10].vz = 0;
    g_515c68[11].vx = 6435;
    g_515c68[11].vy = 5081;
    g_515c68[11].vz = 0;
    g_515c68[12].vx = 5978;
    g_515c68[12].vy = 4356;
    g_515c68[12].vz = 0;
    g_515c68[13].vx = 5117;
    g_515c68[13].vy = 4339;
    g_515c68[13].vz = 0;
    g_515c68[14].vx = 4666;
    g_515c68[14].vy = 4578;
    g_515c68[14].vz = 0;
    g_515c68[15].vx = 4993;
    g_515c68[15].vy = 5304;
    g_515c68[15].vz = 0;
    g_515c68[16].vx = 4937;
    g_515c68[16].vy = 6087;
    g_515c68[16].vz = 0;
    g_515c68[17].vx = 4347;
    g_515c68[17].vy = 7197;
    g_515c68[17].vz = 0;
    g_515c68[18].vx = 7941;
    g_515c68[18].vy = 1321;
    g_515c68[18].vz = 0;
    g_515c68[19].vx = 6964;
    g_515c68[19].vy = 2354;
    g_515c68[19].vz = 126;
    g_515c68[20].vx = 7960;
    g_515c68[20].vy = 3312;
    g_515c68[20].vz = 146;
    g_515c68[21].vx = 7398;
    g_515c68[21].vy = 4578;
    g_515c68[21].vz = 50;
    g_515c68[22].vx = 7455;
    g_515c68[22].vy = 2527;
    g_515c68[22].vz = 110;
    g_515c68[23].vx = 7764;
    g_515c68[23].vy = 5487;
    g_515c68[23].vz = -100;
    g_515c68[24].vx = 7541;
    g_515c68[24].vy = 2327;
    g_515c68[24].vz = 100;
}

// FUNCTION: 0x0042a210
void sub_42a210(void)
{
    g_515c68[0].vx = 540;
    g_515c68[0].vy = 3815;
    g_515c68[0].vz = -225;
    g_515c68[1].vx = 232;
    g_515c68[1].vy = 2252;
    g_515c68[1].vz = -250;
    g_515c68[2].vx = 723;
    g_515c68[2].vy = 1303;
    g_515c68[2].vz = -240;
    g_515c68[3].vx = 193;
    g_515c68[3].vy = 19;
    g_515c68[3].vz = -470;
    g_515c68[4].vx = 905;
    g_515c68[4].vy = 1675;
    g_515c68[4].vz = -250;
    g_515c68[5].vx = 1526;
    g_515c68[5].vy = 3077;
    g_515c68[5].vz = -200;
    g_515c68[6].vx = 1644;
    g_515c68[6].vy = 5376;
    g_515c68[6].vz = -250;
}

// FUNCTION: 0x0042a2d0
void sub_42a2d0(void)
{
    g_515c68[0].vx = 6604;
    g_515c68[0].vy = 6306;
    g_515c68[0].vz = 264;
    g_515c68[1].vx = 5878;
    g_515c68[1].vy = 6426;
    g_515c68[1].vz = 264;
    g_515c68[2].vx = 5084;
    g_515c68[2].vy = 7076;
    g_515c68[2].vz = 264;
    g_515c68[3].vx = 4317;
    g_515c68[3].vy = 5502;
    g_515c68[3].vz = 264;
    g_515c68[4].vx = 2918;
    g_515c68[4].vy = 4328;
    g_515c68[4].vz = 264;
    g_515c68[5].vx = 2135;
    g_515c68[5].vy = 4047;
    g_515c68[5].vz = 264;
    g_515c68[6].vx = 1561;
    g_515c68[6].vy = 3422;
    g_515c68[6].vz = 264;
    g_515c68[7].vx = 1500;
    g_515c68[7].vy = 2318;
    g_515c68[7].vz = 264;
    g_515c68[8].vx = 2143;
    g_515c68[8].vy = 1591;
    g_515c68[8].vz = 264;
    g_515c68[9].vx = 2851;
    g_515c68[9].vy = 1688;
    g_515c68[9].vz = 264;
    g_515c68[10].vx = 3763;
    g_515c68[10].vy = 1720;
    g_515c68[10].vz = 264;
    g_515c68[11].vx = 4666;
    g_515c68[11].vy = 1973;
    g_515c68[11].vz = 264;
    g_515c68[12].vx = 5312;
    g_515c68[12].vy = 2950;
    g_515c68[12].vz = 264;
    g_515c68[13].vx = 6519;
    g_515c68[13].vy = 3264;
    g_515c68[13].vz = 264;
    g_515c68[14].vx = 6602;
    g_515c68[14].vy = 4283;
    g_515c68[14].vz = 264;
    g_515c68[15].vx = 6180;
    g_515c68[15].vy = 5493;
    g_515c68[15].vz = 264;
    g_515c68[16].vx = 1671;
    g_515c68[16].vy = 4374;
    g_515c68[16].vz = 220;
    g_515c68[17].vx = 2197;
    g_515c68[17].vy = 5003;
    g_515c68[17].vz = 160;
    g_515c68[18].vx = 1643;
    g_515c68[18].vy = 3132;
    g_515c68[18].vz = 200;
    g_515c68[19].vx = 2816;
    g_515c68[19].vy = 3852;
    g_515c68[19].vz = 220;
    g_515c68[20].vx = 2425;
    g_515c68[20].vy = 5689;
    g_515c68[20].vz = 150;
    g_515c68[21].vx = 2485;
    g_515c68[21].vy = 5929;
    g_515c68[21].vz = 100;
    g_515c68[22].vx = 1447;
    g_515c68[22].vy = 6246;
    g_515c68[22].vz = 220;
    g_515c68[23].vx = 1658;
    g_515c68[23].vy = 7437;
    g_515c68[23].vz = 220;
    g_515c68[24].vx = 2316;
    g_515c68[24].vy = 7221;
    g_515c68[24].vz = 80;
    g_515c68[25].vx = 3877;
    g_515c68[25].vy = 7765;
    g_515c68[25].vz = 170;
    g_515c68[26].vx = 2587;
    g_515c68[26].vy = 7618;
    g_515c68[26].vz = 180;
    g_515c68[27].vx = 2544;
    g_515c68[27].vy = 6076;
    g_515c68[27].vz = 220;
    g_515c68[28].vx = 1684;
    g_515c68[28].vy = 5612;
    g_515c68[28].vz = 200;
    g_515c68[29].vx = 4798;
    g_515c68[29].vy = 7509;
    g_515c68[29].vz = 160;
    g_515c68[30].vx = 6428;
    g_515c68[30].vy = 7336;
    g_515c68[30].vz = 200;
    g_515c68[31].vx = 5126;
    g_515c68[31].vy = 7395;
    g_515c68[31].vz = 140;
    g_515c68[32].vx = 6082;
    g_515c68[32].vy = 7527;
    g_515c68[32].vz = 180;
    g_515c68[33].vx = 7044;
    g_515c68[33].vy = 6249;
    g_515c68[33].vz = 240;
    g_515c68[34].vx = 6583;
    g_515c68[34].vy = 4926;
    g_515c68[34].vz = 120;
    g_515c68[35].vx = 7095;
    g_515c68[35].vy = 5061;
    g_515c68[35].vz = 20;
    g_515c68[36].vx = 6159;
    g_515c68[36].vy = 3393;
    g_515c68[36].vz = 50;
    g_515c68[37].vx = 6518;
    g_515c68[37].vy = 1911;
    g_515c68[37].vz = 90;
    g_515c68[38].vx = 6955;
    g_515c68[38].vy = 2362;
    g_515c68[38].vz = 10;
    g_515c68[39].vx = 6644;
    g_515c68[39].vy = 1696;
    g_515c68[39].vz = 140;
    g_515c68[40].vx = 6746;
    g_515c68[40].vy = 4381;
    g_515c68[40].vz = 100;
    g_515c68[41].vx = 7138;
    g_515c68[41].vy = 6701;
    g_515c68[41].vz = 120;
    g_515c68[42].vx = 5088;
    g_515c68[42].vy = 1370;
    g_515c68[42].vz = 127;
    g_515c68[43].vx = 6611;
    g_515c68[43].vy = 1625;
    g_515c68[43].vz = 200;
    g_515c68[44].vx = 7010;
    g_515c68[44].vy = 2153;
    g_515c68[44].vz = 220;
    g_515c68[45].vx = 6210;
    g_515c68[45].vy = 1606;
    g_515c68[45].vz = 190;
    g_515c68[46].vx = 6069;
    g_515c68[46].vy = 2666;
    g_515c68[46].vz = 220;
    g_515c68[47].vx = 5785;
    g_515c68[47].vy = 1792;
    g_515c68[47].vz = 190;
    g_515c68[48].vx = 2541;
    g_515c68[48].vy = 6020;
    g_515c68[48].vz = 127;
    g_515c68[49].vx = 2194;
    g_515c68[49].vy = 4705;
    g_515c68[49].vz = 200;
    g_515c68[50].vx = 1764;
    g_515c68[50].vy = 5932;
    g_515c68[50].vz = 220;
    g_515c68[51].vx = 1760;
    g_515c68[51].vy = 7158;
    g_515c68[51].vz = 190;
    g_515c68[52].vx = 2464;
    g_515c68[52].vy = 7294;
    g_515c68[52].vz = 220;
    g_515c68[53].vx = 1774;
    g_515c68[53].vy = 6337;
    g_515c68[53].vz = 190;
}

// FUNCTION: 0x0042a850
void sub_42a850(void)
{
    g_515c68[0].vx = 2606;
    g_515c68[0].vy = 4859;
    g_515c68[0].vz = -29;
    g_515c68[1].vx = 1667;
    g_515c68[1].vy = 5051;
    g_515c68[1].vz = 30;
    g_515c68[2].vx = 2939;
    g_515c68[2].vy = 5496;
    g_515c68[2].vz = 0;
    g_515c68[3].vx = 4437;
    g_515c68[3].vy = 6031;
    g_515c68[3].vz = -30;
    g_515c68[4].vx = 5628;
    g_515c68[4].vy = 5701;
    g_515c68[4].vz = -40;
    g_515c68[5].vx = 4540;
    g_515c68[5].vy = 4573;
    g_515c68[5].vz = 0;
    g_515c68[6].vx = 6368;
    g_515c68[6].vy = 3516;
    g_515c68[6].vz = 50;
    g_515c68[7].vx = 5564;
    g_515c68[7].vy = 2339;
    g_515c68[7].vz = 30;
    g_515c68[8].vx = 4327;
    g_515c68[8].vy = 3606;
    g_515c68[8].vz = 30;
    g_515c68[9].vx = 5080;
    g_515c68[9].vy = 4122;
    g_515c68[9].vz = 0;
    g_515c68[10].vx = 4160;
    g_515c68[10].vy = 4919;
    g_515c68[10].vz = 20;
    g_515c68[11].vx = 2689;
    g_515c68[11].vy = 5177;
    g_515c68[11].vz = -20;
    g_515c68[12].vx = 4051;
    g_515c68[12].vy = 5516;
    g_515c68[12].vz = 20;
    g_515c68[13].vx = 5871;
    g_515c68[13].vy = 5013;
    g_515c68[13].vz = 0;
}

// FUNCTION: 0x0042a9c0
void sub_42a9c0(void)
{
    g_515c68[0].vx = 20395;
    g_515c68[0].vy = 3828;
    g_515c68[0].vz = -90;
    g_515c68[1].vx = 20481;
    g_515c68[1].vy = 3337;
    g_515c68[1].vz = -90;
    g_515c68[2].vx = 20620;
    g_515c68[2].vy = 3020;
    g_515c68[2].vz = -90;
    g_515c68[3].vx = 19997;
    g_515c68[3].vy = 2742;
    g_515c68[3].vz = -90;
    g_515c68[4].vx = 19063;
    g_515c68[4].vy = 2871;
    g_515c68[4].vz = -90;
    g_515c68[5].vx = 18718;
    g_515c68[5].vy = 2435;
    g_515c68[5].vz = -90;
    g_515c68[6].vx = 19238;
    g_515c68[6].vy = 2139;
    g_515c68[6].vz = -90;
    g_515c68[7].vx = 19032;
    g_515c68[7].vy = 1505;
    g_515c68[7].vz = -90;
    g_515c68[8].vx = 19721;
    g_515c68[8].vy = 1869;
    g_515c68[8].vz = -90;
    g_515c68[9].vx = 19394;
    g_515c68[9].vy = 1487;
    g_515c68[9].vz = -90;
    g_515c68[10].vx = 20445;
    g_515c68[10].vy = 1989;
    g_515c68[10].vz = -90;
    g_515c68[11].vx = 20129;
    g_515c68[11].vy = 2604;
    g_515c68[11].vz = -90;
}

// FUNCTION: 0x0042aaf0
void sub_42aaf0(void)
{
    object_t *object;
    SVECTOR *vertices;
    s32 i;
    s32 count = 0;

    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 52)
        {
            if (g_51604c)
            {
                g_516050 = object;
            }
            else
            {
                g_51604c = object;
            }
            object->unk_6c = 0;
        }
    }
    vertices = g_516054[0]->vertices;
    for (i = 0; i < g_516054[0]->vertexCount; i++)
    {
        if (vertices[i].vx > 240)
        {
            g_590dd0[count] = &vertices[i];
            memcpy(&g_590d30[count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
}

// FUNCTION: 0x0042ab70
void sub_42ab70(void)
{
    object_t *object;
    SVECTOR *vertices;
    s32 i;
    s32 count = 0;

    sub_429c10();
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 43)
        {
            object->rotation.vx = 0;
            object->rotation.vy = 0;
            object->rotation.vz = 0;
            sub_44ed50(object, 18, 34);
        }
        if (object->model == 45)
        {
            object->rotation.vx = 0;
            object->rotation.vy = 0;
            object->rotation.vz = 0;
            sub_44e990(object, 9, 17, 30);
        }
    }
    g_516054[0] = g_levelData.models[43];
    g_516054[1] = g_levelData.models[45];
    vertices = g_516054[0]->vertices;
    for (i = 0; i < g_516054[0]->vertexCount; i++)
    {
        if (vertices[i].vz < -115)
        {
            g_590dd0[count] = &vertices[i];
            memcpy(&g_590d30[count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
    vertices = g_516054[1]->vertices;
    for (i = 0; i < g_516054[1]->vertexCount; i++)
    {
        if (vertices[i].vz < -30)
        {
            g_590dd0[count] = &vertices[i];
            memcpy(&g_590d30[count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
    sub_429990(4);
    sub_429990(5);
    sub_427ac0();
}

// FUNCTION: 0x0042aca0
void sub_42aca0(void)
{
    object_t *object;
    SVECTOR *vertices;
    s32 i;
    s32 count = 0;

    sub_429fa0();
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 45)
        {
            sub_44e990(object, 18, 24, 50);
            object->rotation.vx = 0;
            object->rotation.vy = 0;
            object->rotation.vz = 0;
        }
    }
    g_516054[1] = g_levelData.models[45];
    vertices = g_516054[1]->vertices;
    for (i = 0; i < g_516054[1]->vertexCount; i++)
    {
        if (vertices[i].vz < -30)
        {
            g_590dd0[10 + count] = &vertices[i];
            memcpy(&g_590d30[10 + count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
    sub_429990(5);
    sub_427ac0();
}

// FUNCTION: 0x0042ad50
void sub_42ad50(void)
{
    object_t *object;
    SVECTOR *vertices;
    s32 i;
    s32 count = 0;

    sub_42a210();
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 44)
        {
            object->rotation.vx = -1;
            object->rotation.vy = 0;
            object->rotation.vz = 1895;
            sub_44e990(object, 0, 6, 50);
        }
    }
    g_516054[0] = g_levelData.models[44];
    vertices = g_516054[0]->vertices;
    for (i = 0; i < g_516054[0]->vertexCount; i++)
    {
        if (vertices[i].vz < -30)
        {
            g_590dd0[count] = &vertices[i];
            memcpy(&g_590d30[count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
    sub_429990(6);
    sub_427ac0();
}

// FUNCTION: 0x0042ae00
void sub_42ae00(void)
{
    object_t *object;
    SVECTOR *vertex;
    s32 i;
    s32 found44 = 0;
    s32 found45 = 0;
    s32 count = 0;

    sub_42a2d0();
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 44)
        {
            if (found44)
            {
                sub_44e990(object, 42, 47, 24);
                object->rotation.vx = 0;
                object->rotation.vy = 0;
                object->rotation.vz = 208;
            }
            else
            {
                found44 = 1;
                object->rotation.vx = 0;
                object->rotation.vy = 0;
                object->rotation.vz = -696;
                sub_44e990(object, 16, 28, 16);
            }
        }
        if (object->model == 45)
        {
            if (found45)
            {
                object->rotation.vx = 0;
                object->rotation.vy = 0;
                object->rotation.vz = -175;
                sub_44e990(object, 29, 41, 20);
            }
            else
            {
                found45 = 1;
                object->rotation.vx = 0;
                object->rotation.vy = 0;
                object->rotation.vz = -696;
                sub_44e990(object, 48, 53, 12);
            }
        }
    }
    g_516054[0] = g_levelData.models[44];
    g_516054[1] = g_levelData.models[45];
    vertex = g_516054[0]->vertices;
    for (i = 0; i < g_516054[0]->vertexCount; i++)
    {
        if (vertex->vz < -30)
        {
            g_590dd0[count] = vertex;
            memcpy(&g_590d30[count], vertex, sizeof(SVECTOR));
            count++;
        }
        vertex++;
    }
    vertex = g_516054[1]->vertices;
    for (i = 0; i < g_516054[1]->vertexCount; i++)
    {
        if (vertex->vz < -30)
        {
            g_590dd0[count] = vertex;
            memcpy(&g_590d30[count], vertex, sizeof(SVECTOR));
            count++;
        }
        vertex++;
    }
    sub_429990(5);
    sub_429990(6);
    sub_427ac0();
}

// FUNCTION: 0x0042af90
void sub_42af90(void)
{
    object_t *object;
    SVECTOR *vertices;
    s32 i;
    s32 count = 0;

    sub_42a850();
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 44)
        {
            object->rotation.vx = 0;
            object->rotation.vy = 1;
            object->rotation.vz = -591;
            sub_44e990(object, 0, 5, 16);
        }
        if (object->model == 45)
        {
            object->rotation.vx = 1;
            object->rotation.vy = 0;
            object->rotation.vz = -591;
            sub_44e990(object, 6, 13, 20);
        }
    }
    g_516054[0] = g_levelData.models[44];
    g_516054[1] = g_levelData.models[45];
    vertices = g_516054[0]->vertices;
    for (i = 0; i < g_516054[0]->vertexCount; i++)
    {
        if (vertices[i].vz < -30)
        {
            g_590dd0[count] = &vertices[i];
            memcpy(&g_590d30[count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
    vertices = g_516054[1]->vertices;
    for (i = 0; i < g_516054[1]->vertexCount; i++)
    {
        if (vertices[i].vz < -30)
        {
            g_590dd0[count] = &vertices[i];
            memcpy(&g_590d30[count], &vertices[i], sizeof(SVECTOR));
            count++;
        }
    }
    sub_429990(5);
    sub_429990(6);
    sub_427ac0();
}

// FUNCTION: 0x0042b0c0
void sub_42b0c0(void)
{
    object_t *object;
    object_t *first = 0;
    object_t *second;         /* BUG: not set if there is only one object of the kind */

    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 33)
        {
            if (first)
            {
                second = object;
            }
            else
            {
                first = object;
            }
        }
    }
    if (first && second)
    {
        g_516048 = sub_44f160(second, first, 300, 0);
    }
    g_516054[0] = g_levelData.models[33];
    sub_42aaf0();
    sub_427ac0();
}

// FUNCTION: 0x0042b130
void sub_42b130(void)
{
    object_t *object;

    sub_42a9c0();
    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 3)
        {
            sub_44eff0(object, 30, -100);
        }
    }
    sub_44f940(0, 11, -40);
    sub_44f940(5, 11, 0);
    sub_44f940(3, 9, -20);
}

// FUNCTION: 0x0042b1a0
void sub_42b1a0(void)
{
    object_t *object;

    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 3)
        {
            sub_44eff0(object, 30, -100);
        }
    }
}

// FUNCTION: 0x0042b1d0
void sub_42b1d0(void)
{
    object_t *object;
    object_t *first = 0;
    object_t *second;         /* BUG: not set if there is only one object of the kind */

    for (object = g_race.objects; object; object = object->next)
    {
        if (object->model == 3)
        {
            sub_44eff0(object, 30, -100);
            object->depthBias = -30;
        }
        if (object->model == 33)
        {
            if (first)
            {
                second = object;
            }
            else
            {
                first = object;
            }
        }
    }
    if (first && second)
    {
        g_516048 = sub_44f160(first, second, 300, 0);
    }
    g_516054[0] = g_levelData.models[33];
    sub_42aaf0();
    sub_427ac0();
}

// FUNCTION: 0x0042b260
void sub_42b260(u16 track)
{
    switch (track)
    {
    case 11:
        sub_42ab70();
        break;
    case 13:
        sub_42aca0();
        break;
    case 14:
        sub_42ad50();
        break;
    case 16:
        sub_42ae00();
        break;
    case 17:
        sub_42af90();
        break;
    case 32:
        sub_42b0c0();
        break;
    case 33:
        sub_42b130();
        break;
    case 34:
        sub_42b1a0();
        break;
    case 35:
        sub_42b1d0();
        break;
    }
}

// FUNCTION: 0x0042b2f0
void sub_42b2f0(void)
{
    g_516048->u.prop.unk_72 = 301;
}

// FUNCTION: 0x0042b300
void sub_42b300(void)
{
    s32 i;

    for (i = 1; i < 9; i++)
    {
        g_536200[i].next = &g_536200[i + 1];
    }
    g_race.freeWindows = &g_536200[1];
    g_race.windows = &g_536200[0];
    g_536200[9].next = 0;
    g_race.windows->next = 0;
    g_race.windows->x0 = 0;
    g_race.windows->y0 = 0;
    if (g_race.track == 54)
    {
        g_race.unk_1e0 = g_race.unk_1dc * 11 / 10;
        g_race.unk_1e2 = g_race.unk_1de * 11 / 10;
    }
    else
    {
        g_race.unk_1e0 = g_race.unk_1dc;
        g_race.unk_1e2 = g_race.unk_1de;
    }
    g_race.windows->x1 = g_race.unk_1e0;
    g_race.windows->y1 = g_race.unk_1e2;
    g_race.windows->width = g_race.unk_1e0;
    g_race.windows->height = g_race.unk_1e2;
    for (i = 0; i < 4; i++)
    {
        g_race.windows->sides[i].unk_4 = 1;
        g_race.windows->sides[i].unk_0 = 0;
        g_race.windows->sides[i].count = 0;
    }
    g_race.newWindows = 0;
    g_race.unk_260 = 0;
    g_race.unk_264 = 0;
    g_race.unk_268 = 1;
}

// FUNCTION: 0x0042b440
void sub_42b440(EVECTOR **corners, s16 count, window_t *window)
{
    windowSide_t *sides = window->sides;
    window_t *windows;
    window_t *added;
    window_t *last;
    s16 i;
    s32 k;

    sub_42b5a0(corners, count, window);
    windows = 0;
    for (i = 0; i < 4; i++)
    {
        if (sides[i].unk_4 && !sides[i].unk_0)
        {
            added = g_race.freeWindows;
            if (!added)
            {
                exit(1);
            }
            g_race.freeWindows = g_race.freeWindows->next;
            added->x0 = 10000;
            added->y0 = 10000;
            added->x1 = -10000;
            added->y1 = -10000;
            sub_42b850(window, added, i);
            sub_42b990(window, added, i);
            for (k = 0; k < 4; k++)
            {
                added->sides[k].unk_4 = 1;
                added->sides[k].unk_0 = 0;
                added->sides[k].count = 0;
            }
            added->width = added->x1 - added->x0;
            added->height = added->y1 - added->y0;
            added->next = windows;
            windows = added;
        }
    }
    if (windows)
    {
        last = windows;
        while (last->next)
        {
            last = last->next;
        }
        last->next = g_race.newWindows;
        g_race.newWindows = windows;
    }
}

// FUNCTION: 0x0042b560
void sub_42b560(window_t *windows)
{
    window_t *last;

    if (windows)
    {
        last = windows;
        while (last->next)
        {
            last = last->next;
        }
        last->next = g_race.freeWindows;
        g_race.freeWindows = windows;
    }
}

// FUNCTION: 0x0042b5a0
void sub_42b5a0(EVECTOR **corners, s16 count, window_t *window)
{
    windowSide_t *sides;
    EVECTOR *corner;
    s16 halfWidth;
    s16 halfHeight;
    u16 i;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;
    s16 centreX;
    s16 centreY;

    sides = window->sides;
    centreX = g_race.unk_1e0 / 2;
    halfWidth = window->width / 2;
    x0 = centreX - halfWidth + 3;
    centreY = g_race.unk_1e2 / 2;
    halfHeight = window->height / 2;
    y0 = centreY - halfHeight + 3;
    x1 = centreX + halfWidth - 3;
    y1 = centreY + halfHeight - 3;
    for (i = 0; i < count; i++)
    {
        corner = corners[i];
        if (x0 > corner->sxy.vx)
        {
            if (corner->sxy.vy < y0)
            {
                sides[0].unk_4 = 0;
            }
            else if (corner->sxy.vy > y1)
            {
                sides[3].unk_4 = 0;
            }
            else
            {
                sub_42b6e0(&corner->sxy, &sides[3]);
            }
        }
        else if (x1 < corner->sxy.vx)
        {
            if (corner->sxy.vy < y0)
            {
                sides[1].unk_4 = 0;
            }
            else if (corner->sxy.vy > y1)
            {
                sides[2].unk_4 = 0;
            }
            else
            {
                sub_42b6e0(&corner->sxy, &sides[1]);
            }
        }
        else if (corner->sxy.vy < y0)
        {
            sub_42b6e0(&corner->sxy, &sides[0]);
        }
        else if (corner->sxy.vy > y1)
        {
            sub_42b6e0(&corner->sxy, &sides[2]);
        }
    }
}

// FUNCTION: 0x0042b6e0
void sub_42b6e0(DVECTOR *point, windowSide_t *side)
{
    DVECTOR *added = &side->points[side->count++];

    added->vx = point->vx;
    added->vy = point->vy;
}

/* The smallest x of the points on a side */
// FUNCTION: 0x0042b710
s16 sub_42b710(window_t *window, s16 side)
{
    s16 result = window->x1;
    windowSide_t *sides = window->sides;
    s16 i;

    for (i = 0; i < sides[side].count; i++)
    {
        if (sides[side].points[i].vx < result)
        {
            result = sides[side].points[i].vx;
        }
    }
    return result;
}

/* The smallest y of the points on a side */
// FUNCTION: 0x0042b760
s16 sub_42b760(window_t *window, s16 side)
{
    s16 result = window->y1;
    windowSide_t *sides = window->sides;
    s16 i;

    for (i = 0; i < sides[side].count; i++)
    {
        if (sides[side].points[i].vy < result)
        {
            result = sides[side].points[i].vy;
        }
    }
    return result;
}

/* The largest x of the points on a side */
// FUNCTION: 0x0042b7b0
s16 sub_42b7b0(window_t *window, s16 side)
{
    s16 result = window->x0;
    windowSide_t *sides = window->sides;
    s16 i;

    for (i = 0; i < sides[side].count; i++)
    {
        if (sides[side].points[i].vx > result)
        {
            result = sides[side].points[i].vx;
        }
    }
    return result;
}

/* The largest y of the points on a side */
// FUNCTION: 0x0042b800
s16 sub_42b800(window_t *window, s16 side)
{
    s16 result = window->y0;
    windowSide_t *sides = window->sides;
    s16 i;

    for (i = 0; i < sides[side].count; i++)
    {
        if (sides[side].points[i].vy > result)
        {
            result = sides[side].points[i].vy;
        }
    }
    return result;
}

// FUNCTION: 0x0042b850
void sub_42b850(window_t *window, window_t *out, s16 side)
{
    windowSide_t *sides = window->sides;
    s16 edge;

    sides[side].unk_0 = 1;
    while (sides[side].count == 0 && sides[(side + 1) & 3].unk_4)
    {
        if (!(side & 1))
        {
            out->x0 = window->x0;
            out->x1 = window->x1;
        }
        else
        {
            out->y0 = window->y0;
            out->y1 = window->y1;
        }
        if (sides[(side + 1) & 3].unk_0)
        {
            return;
        }
        side = (side + 1) & 3;
        sides[side].unk_0 = 1;
    }
    switch (side)
    {
    case 0:
        out->x0 = window->x0;
        out->y0 = window->y0;
        edge = sub_42b710(window, side);
        if (out->x1 < edge)
        {
            out->x1 = edge;
        }
        break;
    case 1:
        out->x1 = window->x1;
        out->y0 = window->y0;
        edge = sub_42b760(window, side);
        if (out->y1 < edge)
        {
            out->y1 = edge;
        }
        break;
    case 2:
        out->x1 = window->x1;
        out->y1 = window->y1;
        edge = sub_42b7b0(window, side);
        if (out->x0 > edge)
        {
            out->x0 = edge;
        }
        break;
    case 3:
        out->x0 = window->x0;
        out->y1 = window->y1;
        edge = sub_42b800(window, side);
        if (out->y0 > edge)
        {
            out->y0 = edge;
        }
        break;
    }
}

// STUB: 0x0042b990
void sub_42b990(window_t *window, window_t *out, s16 side)
{
    windowSide_t *sides = window->sides;
    s16 previous = (side - 1) & 3;
    s16 edge;

    sides[side].unk_0 = 1;
    while (sides[previous].count == 0 && sides[previous].unk_4)
    {
        if (!(previous & 1))
        {
            out->x0 = window->x0;
            out->x1 = window->x1;
        }
        else
        {
            out->y0 = window->y0;
            out->y1 = window->y1;
        }
        if (sides[previous].unk_0)
        {
            return;
        }
        side = previous;
        sides[side].unk_0 = 1;
        previous = (previous - 1) & 3;
    }
    switch (side)
    {
    case 0:
        out->x0 = window->x0;
        out->y0 = window->y0;
        edge = sub_42b760(window, previous);
        if (out->y1 < edge)
        {
            out->y1 = edge;
        }
        break;
    case 1:
        out->x1 = window->x1;
        out->y0 = window->y0;
        edge = sub_42b7b0(window, previous);
        if (out->x0 > edge)
        {
            out->x0 = edge;
        }
        break;
    case 2:
        out->x1 = window->x1;
        out->y1 = window->y1;
        edge = sub_42b800(window, previous);
        if (out->y0 > edge)
        {
            out->y0 = edge;
        }
        break;
    case 3:
        out->x0 = window->x0;
        out->y1 = window->y1;
        edge = sub_42b710(window, previous);
        if (out->x1 < edge)
        {
            out->x1 = edge;
        }
        break;
    }
}

/* Is the sheet out of sight? */
// FUNCTION: 0x0042bad0
s32 sub_42bad0(MATRIX *camera, sheet_t *sheet)
{
    SVECTOR position;
    window_t *window;
    s32 count;
    s32 i;

    if (g_race.track == 54)
    {
        g_race.unk_1e0 = g_race.unk_1dc * 11 / 10;
        g_race.unk_1e2 = g_race.unk_1de * 11 / 10;
    }
    else
    {
        g_race.unk_1e0 = g_race.unk_1dc;
        g_race.unk_1e2 = g_race.unk_1de;
    }
    MulMatrix0(camera, &sheet->matrix, &g_47bc90);
    position.vx = camera->t[0] + sheet->position.vx;
    position.vy = camera->t[1] + sheet->position.vy;
    position.vz = camera->t[2] + sheet->position.vz;
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(camera);
    sub_4491c0(&position, &g_5445a0, (VECTOR *)g_47bc90.t);
    if (g_4734cc)
    {
        SetGeomScreen(256);
    }
    if (sub_42bef0(&g_47bc90, sheet))
    {
        return 0;
    }
    g_race.unk_264 = 0;
    for (window = g_race.windows; window; window = window->next)
    {
        if (window->width > 19 && window->height > 19)
        {
            g_race.unk_260++;
            sub_42bde0(&g_47bc90, &g_47bc70, window);
            InitClip(g_47b8b0, window->width, window->height, 256, 256, g_race.unk_218);
            SetRotMatrix(&g_47bc70);
            SetTransMatrix(&g_47bc70);
            count = Clip4F(&sheet->corners[0], &sheet->corners[1], &sheet->corners[2],
                           &sheet->corners[3], g_47bcb0);
            if (count >= 2)
            {
                for (i = 0; i < count; i++)
                {
                    g_47bd28[i].x = g_47bcb0[i]->v.vx;
                    g_47bd28[i].y = g_47bcb0[i]->v.vy;
                    g_47bd28[i].z = g_47bcb0[i]->v.vz;
                }
                SetRotMatrix(&g_47bc90);
                SetTransMatrix(&g_47bc90);
                if (g_4734cc)
                {
                    SetGeomScreen(512);
                }
                DrawSheet(g_47bd28, count, sheet);
                if (g_4734cc)
                {
                    SetGeomScreen(256);
                }
            }
            if (g_race.unk_268 && g_race.unk_118)
            {
                sub_42b440(g_47bcb0, count, window);
            }
            g_race.unk_264++;
        }
    }
    if (g_race.unk_268 && g_race.unk_118)
    {
        if (g_race.windows && g_race.newWindows && g_race.newWindows->width == g_race.windows->width
            && g_race.newWindows->height == g_race.windows->height)
        {
            g_race.unk_268 = 1;
        }
        else if (sheet->unk_b8)
        {
            g_race.unk_268 = 0;
        }
        if (g_race.unk_268)
        {
            sub_42b560(g_race.newWindows);
            g_race.newWindows = 0;
            sub_42bec0(g_race.windows);
        }
        else
        {
            sub_42b560(g_race.windows);
            g_race.windows = g_race.newWindows;
            g_race.newWindows = 0;
        }
    }
    return g_race.windows == 0;
}

/* Turn a matrix to face the middle of a window. */
// FUNCTION: 0x0042bde0
void sub_42bde0(MATRIX *matrix, MATRIX *out, window_t *window)
{
    SVECTOR rotation;
    SVECTOR position;
    MATRIX m;
    s32 x = (window->x0 + window->x1 - g_race.unk_1e0) / 2;
    s32 y = (window->y0 + window->y1 - g_race.unk_1e2) / 2;
    s16 angleY = -ArcTan(g_4734e8, x);
    s16 angleX = ArcTan(g_4734e8, y);

    rotation.vx = angleX;
    rotation.vy = angleY;
    rotation.vz = 0;
    RotMatrix(&rotation, &m);
    MulMatrix0(&m, matrix, out);
    position.vx = matrix->t[0];
    position.vy = matrix->t[1];
    position.vz = matrix->t[2];
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(&m);
    sub_4491c0(&position, &g_5445a0, (VECTOR *)out->t);
}

// FUNCTION: 0x0042bec0
void sub_42bec0(window_t *windows)
{
    s32 i;

    for (; windows; windows = windows->next)
    {
        for (i = 0; i < 4; i++)
        {
            windows->sides[i].unk_4 = 1;
            windows->sides[i].unk_0 = 0;
            windows->sides[i].count = 0;
        }
    }
}

/* Is the sheet off the screen? */
// FUNCTION: 0x0042bef0
s32 sub_42bef0(MATRIX *matrix, sheet_t *sheet)
{
    SVECTOR least = {32767, 32767, 32767}, most = {-32768, -32768, -32768}, corners[4];
    s32 p;
    s32 i;

    SetTransMatrix(matrix);
    SetRotMatrix(matrix);
    corners[0].vz = sub_449330(&sheet->corners[0], &g_5445a0, (s32 *)&corners[0], &p);
    corners[1].vz = sub_449330(&sheet->corners[1], &g_5445a0, (s32 *)&corners[1], &p);
    corners[2].vz = sub_449330(&sheet->corners[2], &g_5445a0, (s32 *)&corners[2], &p);
    corners[3].vz = sub_449330(&sheet->corners[3], &g_5445a0, (s32 *)&corners[3], &p);
    for (i = 0; i < 4; i++)
    {
        if (corners[i].vx < least.vx)
        {
            least.vx = corners[i].vx;
        }
        if (corners[i].vy < least.vy)
        {
            least.vy = corners[i].vy;
        }
        if (corners[i].vz < least.vz)
        {
            least.vz = corners[i].vz;
        }
        if (corners[i].vx > most.vx)
        {
            most.vx = corners[i].vx;
        }
        if (corners[i].vy > most.vy)
        {
            most.vy = corners[i].vy;
        }
        if (corners[i].vz > most.vz)
        {
            most.vz = corners[i].vz;
        }
    }
    if (least.vx > 160 || most.vx < -160 || least.vy > 120 || most.vy < -120
        || least.vz > g_race.unk_218 / 4 || most.vz < g_4734e8 / 4)
    {
        return 1;
    }
    return 0;
}
