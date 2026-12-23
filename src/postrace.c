/* postrace.c -- setting up the screens after a race */

#include "postrace.h"

// FUNCTION: 0x004166d0
s16 sub_4166d0(s16 *out)
{
    u16 character;
    s32 variant;

    character = sub_409870(0);
    variant = sub_409b00() % 3;
    switch (g_51a210)
    {
    case 1:
        *out = g_46da70[character][variant];
        return variant + 2;
    case 2:
        *out = g_46daa0[character][variant];
        return variant + 5;
    case 3:
        *out = g_46da60[character];
        return 9;
    case 4:
        *out = g_46da50[character];
        return 8;
    }
    return 0;
}

// FUNCTION: 0x00417100
void sub_417100(s32 set)
{
    SVECTOR rotation = { 0, 0, 0 };
    SVECTOR position = { 0, 0, 0 };
    s32 i;

    sub_41b780();
    sub_4085f0();
    sub_414c20();
    for (i = 0; i < 2; i++)
    {
        g_51a1d0[i].object = sub_41c380(set * 4 + 128 + i * 2, &position, &rotation, 0, 0, 1);
    }
    g_51a1e0 = 0;
}

// FUNCTION: 0x00417190
void sub_417190(void)
{
    switch (g_game->gameType)
    {
    case 0:
        g_592e1c = 0;
        break;
    case 1:
        g_592e1c = 4;
        break;
    case 2:
        g_592e1c = 1;
        break;
    case 4:
        g_592e1c = 3;
        break;
    case 6:
        g_592e1c = 2;
        break;
    case 8:
        g_592e1c = 5;
        break;
    default:
        g_592e1c = 5;
    }
    g_51b60b = 0;
    sub_415a60(0);
}

// FUNCTION: 0x00417220
texRect_t *sub_417220(void)
{
    g_51a1ce = 0;
    return g_51a1c8 = g_51b5dc;
}

// FUNCTION: 0x00417240
void sub_417240(void)
{
    SVECTOR rotation = { 0, 0, 0 };
    SVECTOR position = { 0, 0, 0 };
    s32 i;

    sub_41b780();
    sub_4085f0();
    sub_414c20();
    g_51a2b0 = sub_41c380(21, &position, &rotation, 0, 0, 1);
    g_51a2ac = sub_41c380(20, &position, &rotation, 0, 0, 1);
    sub_43caa0();
    for (i = 0; i < g_game->playerCount; i++)
    {
        g_51a29c[i] = sub_41c380(g_game->players[i].team * 2 + 128, &position, &rotation, 0, 0, 1);
        g_4cdcb0[g_51a29c[i]].unk_54 = 100;
    }
    sub_40cd30(g_51a234, g_517650, 1, 1, -160, 96, 160, 16);
}
