/* option.c -- textured quads and the game options state */
#include "option.h"

/* the eight car colours, not yet taken */
#define ALL_COLOURS { 0, 1, 2, 3, 4, 5, 6, 7 }

// FUNCTION: 0x004088b0
quad_t *sub_4088b0(u16 index, s16 width, s16 height)
{
    quad_t *quad;
    s32 u;
    s32 v;

    quad = g_50db6c;
    if (quad)
    {
        g_50db6c = quad->next;
        quad->next = g_50db70;
        g_50db70 = quad;
        g_50db74--;

        u = ((index & 3) << 22) + 0x8000;
        v = ((index & 0xfffc) << 20) + 0x808000;
        quad->vertices[0].u = u;
        quad->vertices[0].v = v;
        quad->vertices[1].u = u + 0x3e0000;
        quad->vertices[1].v = v;
        quad->vertices[2].u = u + 0x3e0000;
        quad->vertices[2].v = v + 0x3e0000;
        quad->vertices[3].u = u;
        quad->vertices[3].v = v + 0x3e0000;
        quad->vertices[4].u = u;
        quad->vertices[4].v = v;
        quad->vertexCount = 4;
        quad->vertices[0].flags = 0xc282;
        quad->vertices[0].index = 0;
        quad->vertices[1].index = 1;
        quad->vertices[2].index = 2;
        quad->vertices[3].index = 3;
        quad->vertices[4].index = 0;

        quad->width = width;
        quad->height = height;
        width /= 2;
        height /= 2;
        quad->corners[0].vx = -width;
        quad->corners[0].vy = -height;
        quad->corners[0].vz = 0;
        quad->corners[1].vx = width;
        quad->corners[1].vy = -height;
        quad->corners[1].vz = 0;
        quad->corners[2].vx = width;
        quad->corners[2].vy = height;
        quad->corners[2].vz = 0;
        quad->corners[3].vx = -width;
        quad->corners[3].vy = height;
        quad->corners[3].vz = 0;

        quad->pos.vx = g_46cb18.vx;
        quad->pos.vy = g_46cb18.vy;
        quad->pos.vz = g_46cb18.vz;
        quad->rot.vx = g_46cb10.vx;
        quad->rot.vy = g_46cb10.vy;
        quad->rot.vz = g_46cb10.vz;
        quad->unk_6c = 0;
        quad->unk_6e = 0;
        quad->unk_94 = 0;
    }
    sub_408e40(quad, g_46cb24);
    return quad;
}

// FUNCTION: 0x00408a30
void sub_408a30(MATRIX *view)
{
    quad_t *quad;
    quad_t *next;
    sortEntry_t *entry;
    sortEntry_t *following;
    int i;
    int bucket;

    if (g_4734c8)
    {
        memset(g_8bf100, 0, sizeof(g_8bf100));
        memset(g_8c04a0, 0, sizeof(g_8c04a0));
        g_8c08a0 = 0;
    }
    quad = g_50db70;
    while (quad)
    {
        if (quad->unk_94)
        {
            next = quad->next;
            sub_408f10(quad);
            quad = next;
        }
        else
        {
            if (quad->unk_6e)
            {
                sub_408b20(quad, view);
            }
            quad = quad->next;
        }
    }
    if (g_4734c8)
    {
        for (i = 0; i < 255; i++)
        {
            for (entry = g_8bf100[i]; entry; entry = following)
            {
                bucket = (entry->matrix.t[2] & 0xff0000) >> 16;
                following = entry->next;
                entry->next = g_8c04a0[bucket];
                g_8c04a0[bucket] = entry;
            }
        }
        for (i = 0; i < 255; i++)
        {
            for (entry = g_8c04a0[i]; entry; entry = entry->next)
            {
                SetTransMatrix(&entry->matrix);
                SetRotMatrix(&entry->matrix);
                sub_40afa0(entry->quad);
            }
        }
    }
}

// FUNCTION: 0x00408b20
void sub_408b20(quad_t *quad, MATRIX *view)
{
    SVECTOR pos;
    MATRIX screen;
    MATRIX local;
    int bucket;

    if (quad->unk_6c == 0)
    {
        sub_4495b0(&quad->rot, &local);
        sub_449cd0(view, &local, &screen);
        pos.vx = view->t[0] + quad->pos.vx;
        pos.vy = quad->pos.vy + view->t[1];
        pos.vz = quad->pos.vz + view->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(view);
        sub_4491c0(&pos, &g_5445a0, (VECTOR *)screen.t);
        SetTransMatrix(&screen);
        SetRotMatrix(&screen);
    }
    else
    {
        sub_4495b0(&quad->rot, &local);
        sub_449cd0(view, &local, &screen);
        pos.vx = view->t[0] + quad->pos.vx;
        pos.vy = quad->pos.vy + view->t[1];
        pos.vz = quad->pos.vz + view->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(view);
        sub_4491c0(&pos, &g_5445a0, (VECTOR *)screen.t);
        SetTransMatrix(&screen);
        SetRotMatrix(&local);
    }
    if ((quad->vertices[0].flags & 0x400) && g_4734c8)
    {
        if (g_8c08a0 != 100)
        {
            bucket = screen.t[2] & 0xff;
            g_8bf500[g_8c08a0].matrix = screen;
            g_8bf500[g_8c08a0].quad = quad;
            g_8bf500[g_8c08a0].next = g_8bf100[bucket];
            g_8bf100[bucket] = &g_8bf500[g_8c08a0];
            g_8c08a0++;
        }
    }
    else
    {
        sub_40afa0(quad);
    }
}

// FUNCTION: 0x00408ca0
void sub_408ca0(quad_t *quad, VECTOR *pos)
{
    if (quad)
    {
        quad->pos.vx = pos->vx;
        quad->pos.vy = pos->vy;
        quad->pos.vz = pos->vz;
    }
}

// FUNCTION: 0x00408cc0
void sub_408cc0(void)
{
}

// FUNCTION: 0x00408cd0
void sub_408cd0(quad_t *quad, s16 tile)
{
    tileRect_t *rect;

    rect = &g_5934e4[abs(tile)];
    if (quad)
    {
        if (tile < 0)
        {
            quad->vertices[0].u = rect->u << 16;
            quad->vertices[0].v = (rect->h + rect->v - 1) << 16;
            quad->vertices[1].u = (rect->w + rect->u - 1) << 16;
            quad->vertices[1].v = (rect->h + rect->v - 1) << 16;
            quad->vertices[2].u = (rect->w + rect->u - 1) << 16;
            quad->vertices[2].v = rect->v << 16;
            quad->vertices[3].u = rect->u << 16;
            quad->vertices[3].v = rect->v << 16;
            quad->vertices[4].u = rect->u << 16;
            quad->vertices[4].v = (rect->h + rect->v - 1) << 16;
        }
        else
        {
            quad->vertices[0].u = rect->u << 16;
            quad->vertices[0].v = rect->v << 16;
            quad->vertices[1].u = (rect->w + rect->u - 1) << 16;
            quad->vertices[1].v = rect->v << 16;
            quad->vertices[2].u = (rect->w + rect->u - 1) << 16;
            quad->vertices[2].v = (rect->h + rect->v - 1) << 16;
            quad->vertices[3].u = rect->u << 16;
            quad->vertices[3].v = (rect->h + rect->v - 1) << 16;
            quad->vertices[4].u = rect->u << 16;
            quad->vertices[4].v = rect->v << 16;
        }
        quad->vertices[0].flags = rect->flags;
    }
}

// FUNCTION: 0x00408e40
void sub_408e40(quad_t *quad, u8 *colour)
{
    u32 value;

    if (quad)
    {
        memset(quad->colours, 0, sizeof(quad->colours));
        value = (colour[0] << 24) | 0xffffff;
        quad->colours[0][0] = value;
        quad->colours[1][0] = value;
        quad->colours[2][0] = value;
        quad->colours[3][0] = value;
    }
}

// FUNCTION: 0x00408e80
void sub_408e80(quad_t *quad, s16 width, s16 height)
{
    if (quad)
    {
        quad->width = width;
        quad->height = height;
        width /= 2;
        height /= 2;
        quad->corners[0].vx = -width;
        quad->corners[0].vy = -height;
        quad->corners[0].vz = 0;
        quad->corners[1].vx = width;
        quad->corners[1].vy = -height;
        quad->corners[1].vz = 0;
        quad->corners[2].vx = width;
        quad->corners[2].vy = height;
        quad->corners[2].vz = 0;
        quad->corners[3].vx = -width;
        quad->corners[3].vy = height;
        quad->corners[3].vz = 0;
    }
}

// FUNCTION: 0x00408f00
void sub_408f00(quad_t *quad)
{
    if (quad)
    {
        quad->unk_94 = 1;
    }
}

// FUNCTION: 0x00408f10
void sub_408f10(quad_t *quad)
{
    quad_t *prev;

    if (quad->unk_94 == 1)
    {
        quad->unk_94++;
        return;
    }
    prev = g_50db70;
    if (prev == quad)
    {
        g_50db70 = prev->next;
    }
    else
    {
        while (prev->next != quad && prev)
        {
            prev = prev->next;
        }
        if (prev)
        {
            prev->next = quad->next;
        }
    }
    quad->next = g_50db6c;
    g_50db6c = quad;
    g_50db74++;
}

// FUNCTION: 0x00408f90
void sub_408f90(void)
{
    switch (g_473580->unk_6c)
    {
    case 0:
    case 1:
        sub_4092e0();
        break;
    case 2:
        sub_4092e0();
        sub_409220();
        break;
    case 3:
    case 11:
        sub_409220();
        break;
    case 4:
        sub_409310();
        sub_409220();
        break;
    case 5:
        sub_409250();
        break;
    case 6:
        sub_409310();
        break;
    case 8:
        sub_409040();
        break;
    case 9:
        sub_409250();
        sub_409270();
        break;
    }
    if (g_473580->unk_6c == 9 || g_473580->unk_6d == 2)
    {
        sub_409280();
    }
}

// FUNCTION: 0x00409040
void sub_409040(void)
{
    int i;

    g_473580->unk_29a1 = g_473580->unk_6a <= 4;
    g_473580->unk_29a2 = 0;
    g_473580->unk_299e = 0xff;
    if (g_473580->unk_6a == 4)
    {
        for (i = 0; i < 8; i++)
        {
            g_473580->unk_2990[i] = g_473580->unk_2988[i / 2];
            g_473580->unk_2998[i / 2] = g_473580->unk_2988[i / 2];
            g_473580->unk_299c[i / 4] = 0xff;
        }
    }
    else
    {
        for (i = 0; i < 8; i++)
        {
            g_473580->unk_2998[i / 2] = 0xff;
            g_473580->unk_299c[i / 4] = 0xff;
        }
        sub_409120();
    }
}

// FUNCTION: 0x00409120
void sub_409120(void)
{
    int i;

    g_50d2b4 = g_473580->unk_6a;
    for (i = 0; i < g_50d2b4; i++)
    {
        g_473580->players[i].unk_9 = sub_409b00();
        g_473580->players[i].unk_a = g_473580->unk_2988[i];
    }
    sub_43cb00();
    for (i = 0; i < 8; i++)
    {
        g_473580->unk_2990[i] = 0x80;
    }
    for (i = 0; i < g_50d2b4; i++)
    {
        g_473580->unk_2990[((i ^ 6) >> 1) + (i & 1) * 4] = g_473580->players[i].unk_a;
        g_473580->players[i].unk_9 = i;
    }
    for (i = 0; i < 8; i += 2)
    {
        if (g_473580->unk_2990[i] == 0x80 && g_473580->unk_2990[i + 1] == 0x80)
        {
            g_473580->unk_2998[i / 2] = 0x80;
        }
    }
}

// FUNCTION: 0x00409220
void sub_409220(void)
{
    g_473580->unk_29a4 = 0x7fffffff;
    g_473580->unk_29a2 = 0;
    g_473580->unk_29a3 = 0;
}

// FUNCTION: 0x00409250
void sub_409250(void)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        g_473580->characters[i].unk_370 = 0;
    }
}

// FUNCTION: 0x00409270
void sub_409270(void)
{
}

// FUNCTION: 0x00409280
void sub_409280(void)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        g_473580->players[i].unk_c = i & 1;
        g_473580->players[i].unk_b = g_473584[i / 2];
    }
    for (i = 0; i < 4; i++)
    {
        g_473580->unk_297e[i] = 0;
    }
}

// FUNCTION: 0x004092e0
void sub_4092e0(void)
{
    g_473580->unk_2975 = 0;
    g_473580->unk_2976 = g_473580->unk_65[4] >= 1 ? 9 : 3;
}

// FUNCTION: 0x00409310
void sub_409310(void)
{
    int i;

    sub_4092e0();
    for (i = 0; i < 8; i++)
    {
        g_473580->characters[i].unk_36e = 0;
    }
}

// FUNCTION: 0x00409340
void sub_409340(character_t *character)
{
    int i;

    character->unk_36e = 0;
    character->unk_370 = 0;
    character->unk_b = 0;
    character->unk_36a = 0;
    character->unk_368 = 0;
    character->unk_36c = 0;
    for (i = 0; i < 43; i++)
    {
        character->unk_c[i] = 0x7fffffff;
        character->unk_b8[i] = 0x7fffffff;
        character->unk_2bc[i] = 0;
        character->unk_2e7[i] = 0;
        character->unk_164[i] = 0x7fffffff;
        character->unk_210[i] = 0x7fffffff;
        character->unk_312[i] = 0;
        character->unk_33d[i] = 0;
    }
    character->unk_372 = 3;
    character->unk_373 = 3;
    character->unk_374 = 3;
    memset(character->unk_375, 0x3f, sizeof(character->unk_375));
    memset(character->unk_392, 0, sizeof(character->unk_392));
    memset(character->unk_39a, 0, sizeof(character->unk_39a));
}

// FUNCTION: 0x00409400
int sub_409400(int force)
{
    int i;

    if (!force && memcmp(g_473580->signature, g_46ccec, sizeof(g_473580->signature)) == 0)
    {
        return 0;
    }
    memcpy(g_473580->signature, g_46ccec, sizeof(g_473580->signature));
    g_473580->unk_64 = 1;
    for (i = 0; i < 5; i++)
    {
        g_473580->unk_65[i] = 0;
    }
    g_473580->unk_6a = 1;
    g_473580->unk_6c = 3;
    g_473580->unk_6d = 0;
    g_473580->unk_6b = 1;
    g_473580->unk_72 = 0;
    g_473580->unk_75 = 1;
    g_473580->unk_74 = 1;
    memcpy(g_473580->unk_7a, g_46cce0, sizeof(g_473580->unk_7a));
    for (i = 0; i < 4; i++)
    {
        g_473580->unk_76[i] = i;
    }
    switch (g_473580->unk_6c)
    {
    case 4:
    case 6:
        for (i = 0; i < 5; i++)
        {
            g_473580->unk_2978[i] = i;
        }
        break;
    case 8:
        g_473580->unk_299f = 0;
        g_473580->unk_29a0 = 1;
        for (i = 0; i < 8; i++)
        {
            g_473580->unk_2988[i] = i;
        }
        break;
    case 9:
        for (i = 0; i < 4; i++)
        {
            g_473580->unk_2988[i] = i;
        }
        break;
    }
    switch (g_473580->unk_6c)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        for (i = 0; i < g_473580->unk_6a; i++)
        {
            g_473580->unk_2988[i] = i;
        }
        break;
    }
    g_473580->unk_2974 = 0;
    g_473580->unk_2977 = 0;
    sub_408f90();
    for (i = 0; i < 8; i++)
    {
        g_473580->unk_b9[i] = g_46cc50[i];
    }
    g_473580->unk_b7 = 1;
    g_473580->unk_b8 = 0;
    g_473580->unk_9c = 0;
    g_473580->unk_9e = 0;
    for (i = 0; i < 8; i++)
    {
        strcpy(g_473580->characters[i].name, g_473598[i]);
        g_473580->characters[i].unk_0 = 3;
        g_473580->characters[i].unk_a = i;
        sub_409340(&g_473580->characters[i]);
    }
    for (i = 0; i < 8; i++)
    {
        g_473580->players[i].unk_9 = i;
        g_473580->players[i].unk_8 = i;
        g_473580->players[i].unk_a = i;
        if (g_473580->unk_6d != 2 && g_473580->unk_6c != 9)
        {
            if (g_473580->unk_6c == 7)
            {
                g_473580->players[i].unk_c = i;
            }
            else
            {
                g_473580->players[i].unk_c = 0;
            }
            g_473580->players[i].unk_b = i;
            g_473580->unk_c1[i] = g_473580->players[i].unk_b;
        }
    }
    for (i = 0; i < 43; i++)
    {
        g_473580->tracks[i].unk_20.unk_0 = 0x7fffffff;
        g_473580->tracks[i].unk_0.unk_0 = g_473580->tracks[i].unk_20.unk_0;
        g_473580->tracks[i].unk_20.unk_4 = 0;
        g_473580->tracks[i].unk_0.unk_4 = g_473580->tracks[i].unk_20.unk_4;
        g_473580->tracks[i].unk_20.unk_10 = 0x7fffffff;
        g_473580->tracks[i].unk_0.unk_10 = g_473580->tracks[i].unk_20.unk_10;
        g_473580->tracks[i].unk_20.unk_14 = 0;
        g_473580->tracks[i].unk_0.unk_14 = g_473580->tracks[i].unk_20.unk_14;
    }
    for (i = 0; i < 18; i++)
    {
        g_473580->unk_8a[i] = i;
    }
    return 1;
}

// FUNCTION: 0x004097e0
char *sub_4097e0(int player)
{
    if (g_473580->unk_6d == 2 || g_473580->unk_6c == 9)
    {
        return g_473588[g_473580->players[player].unk_a >> 1];
    }
    if (g_473580->unk_6d == 4)
    {
        return g_592b55[player].name;
    }
    if (g_473580->players[player].unk_9 < g_473580->unk_6a)
    {
        return g_473580->characters[g_473580->players[player].unk_a].name;
    }
    return g_473598[g_473580->players[player].unk_a];
}

// FUNCTION: 0x00409870
s8 sub_409870(int player)
{
    if (g_473580->unk_6d == 2 || g_473580->unk_6c == 9)
    {
        return g_473580->players[player].unk_a >> 1;
    }
    if (g_473580->unk_6d == 4)
    {
        return g_592b55[player].unk_0;
    }
    if (g_473580->players[player].unk_9 < g_473580->unk_6a)
    {
        return g_473580->characters[g_473580->players[player].unk_a].unk_a;
    }
    return g_473580->players[player].unk_a;
}

// FUNCTION: 0x004098f0
void sub_4098f0(void)
{
    s8 free[8] = ALL_COLOURS;
    int i;
    int j;
    int k;
    int colour;

    if (g_473580->unk_6c == 9 || g_473580->unk_6d == 2)
    {
        for (i = 0; i < g_50d2b4; i++)
        {
            g_473580->players[i].unk_a = i;
            g_473580->players[i].unk_b = g_473584[i / 2];
            g_473580->players[i].unk_c = i & 1;
        }
    }
    else if (g_473580->unk_6d == 4)
    {
        for (i = 0; i < g_592b3e; i++)
        {
            if (g_592b55[i].unk_0 == -1)
            {
                g_473580->players[i].unk_b = 8;
            }
            else
            {
                g_473580->players[i].unk_b = g_592b55[i].unk_0;
            }
            g_473580->players[i].unk_a = i;
            g_473580->players[0].unk_c = 0;
        }
    }
    else
    {
        for (i = 0; i < g_50d2b4; i++)
        {
            colour = sub_409870(i);
            g_473580->players[i].unk_b = colour;
            if (g_473580->unk_6c == 7)
            {
                g_473580->players[i].unk_c = i;
            }
            else
            {
                g_473580->players[i].unk_c = 0;
            }
            free[colour] = -1;
        }
        for (i = 0; i < g_50d2b4; i++)
        {
            for (j = 0; j < i; j++)
            {
                if (g_473580->players[j].unk_b == g_473580->players[i].unk_b)
                {
                    for (k = 0; k < 8; k++)
                    {
                        if (free[k] >= 0)
                        {
                            free[k] = -1;
                            g_473580->players[i].unk_b = k;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
}

// FUNCTION: 0x00409af0
int sub_409af0(int index)
{
    return g_46cc58[index];
}

// FUNCTION: 0x00409b00
int sub_409b00(void)
{
    int value;
    u8 first;

    value = (rand() ^ g_58f864) % 0x8000;
    first = g_46ccd4;
    g_46ccd4++;
    if (first == 0)
    {
        srand(value);
    }
    return value;
}

// FUNCTION: 0x00409b40
u8 sub_409b40(void)
{
    if (g_473580->unk_6d == 4)
    {
        return 1;
    }
    switch (g_473580->unk_6c)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        return 1;
    case 8:
        return 2;
    case 9:
        return g_473580->unk_6a / 2;
    default:
        return g_473580->unk_6a;
    }
}

// FUNCTION: 0x00409bb0
s16 sub_409bb0(s16 buttons, int delay)
{
    if (g_46ccd8 == buttons && (delay <= 0 || g_58f864 - g_46ccdc < delay * 80))
    {
        return 0;
    }
    g_46ccd8 = buttons;
    g_46ccdc = g_58f864;
    return buttons;
}

// FUNCTION: 0x00409c00
void sub_409c00(void)
{
    int i;

    sub_4557c0(5, 3);
    sub_41d3b0(9, 0);
    sub_40cd30(g_517694, g_51763c, 2, 1, -0xa0, -0x46, 0x130, 0xc);
    sub_40cd30(g_5176b8, g_517650, 1, 1, -0xa0, -0x20, 0x140, 0x30);
    sub_4323f0(g_5176dc, g_51763c, -0x20, 0x20, 0x38, 0x18);
    sub_4323f0(g_51771c, g_51763c, 0x20, 0x20, 0x38, 0x18);
    for (i = 0; i < 6; i++)
    {
        sub_4323f0(g_51775c[i], g_51763c, 0x50, i * 0x14 - 0x20, 0x80, 0x10);
    }
    g_5178f4 = 0;
    g_5178f5 = 0;
    sub_458210(&g_5178f7, 2, 0xc, 0, 0x140, 0, 1);
    switch (g_473580->unk_6c)
    {
    case 0:
        sub_455190("CHALLENGE", 0x11, 0);
        break;
    case 1:
        sub_455190("HEAD TO\nHEAD", 0x12, 0);
        break;
    case 2:
        sub_455190("TIME TRIAL\nCHALLENGE", 0x17, 0);
        break;
    case 4:
        sub_455190("TIME TRIAL\nTOURNAMENT", 0x19, 0);
        break;
    case 6:
        sub_455190("TOURNAMENT", 0x16, 0);
        break;
    }
}

// FUNCTION: 0x00409d80
int sub_409d80(void)
{
    s16 buttons;
    int ready;

    buttons = sub_409bb0(sub_450eb0(), -1);
    ready = sub_409ef0();
    switch (g_5178f4)
    {
    case 0:
        if (sub_458010(g_5178f7) == 0 && ready)
        {
            g_5178f4 = 1;
        }
        break;
    case 1:
        if ((buttons & 4) && g_5178f5)
        {
            sub_41d3b0(0, 0);
            g_5178f5--;
        }
        if ((buttons & 8) && g_5178f5 < 5)
        {
            sub_41d3b0(0, 0);
            g_5178f5++;
        }
        if (buttons & 0x140)
        {
            g_473580->unk_2974 = g_5178f5;
            g_5178f4 = 2;
            sub_41d3b0(6, 0);
            sub_458210(&g_5178f7, 3, 0xc, 0, 0, 0x140, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x80)
        {
            g_5178f4 = 2;
            sub_44ffb0();
            sub_458210(&g_5178f7, 3, 0xc, 0, 0, 0x140, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
    case 2:
        if (sub_458010(g_5178f7) == 0 && ready)
        {
            return 1;
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x00409ef0
int sub_409ef0(void)
{
    s16 offset;
    int i;

    offset = sub_458060(g_5178f7);
    sub_40cca0(g_517694, offset, 0);
    sub_40cda0("SELECT TOURNAMENT", g_517694, 0xfb);
    for (i = 0; i < 6; i++)
    {
        sub_4323c0(g_51775c[i], offset, 0);
        sub_4328f0(g_51775c[i], g_5178f5 == i, 0x1800);
        sub_432560(sub_45c990(i), g_51775c[i], 0xfd);
    }
    return sub_4551e0();
}

// FUNCTION: 0x00409f80
void sub_409f80(s32 enabled)
{
    g_4734c8 = enabled;
}
