/* option.c -- sprites in the 3D scene, resetting the options in g_game, and the tournament menu */

#include <stdlib.h>
#include <string.h>

#include "comm_local.h"
#include "menustate.h"
#include "option.h"
#include "winner.h"
#include "directx.h"
#include "netgame.h"
#include "panel.h"
#include "raster.h"
#include "sound.h"
#include "table.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "video.h"
#include "spritesize.h"

// GLOBAL: 0x0046cb10
SVECTOR g_46cb10 = { 0, 0, 0, 0 };
// GLOBAL: 0x0046cb18
VECTOR g_46cb18 = { 0, 0, -5 };
// GLOBAL: 0x0046cb24
color_t g_46cb24 = { 96, 96, 96, 0 };
// GLOBAL: 0x0046cc50
u8 g_46cc50[8] = { 1, 1, 1, 0, 0, 2, 1, 0 };
// GLOBAL: 0x0046cc58
char *g_46cc58[31] =
{
    "DUNE BUGGY", "LOCUST", "FLYING WEDGE", "SURF WAGON",
    "60S F1", "HOVERCRAFT", "SPEEDBOAT", "TESTER ROADSTER",
    "COR!", "RIG", "NIGHT BOAT", "F1",
    "EMERGENCY", "SUPER SNAIL", "TANK", "APC",
    "WILLYS", "DUCK", "MICRO", "PEACE WAGON",
    "DUMPER", "BARBARIAN", "JAM JAR", "HOT ROD",
    "CONEMASTERS", "GT RACER", "BEAMER", "RATTLER",
    "ULTRA", "ADV", "EXTREME"
};
// GLOBAL: 0x0046ccd4
u8 g_46ccd4 = 0;
// GLOBAL: 0x0046ccd8
u16 g_46ccd8 = 0;
// GLOBAL: 0x0046ccdc
s32 g_46ccdc = 0;
// GLOBAL: 0x00473580
gameState_t *g_game = &g_gameState;
// GLOBAL: 0x00473584
s8 g_473584[4] = { 3, 4, 1, 5 };
// GLOBAL: 0x00473588
char *g_473588[4] = { "REDS", "BLUES", "YELLOWS", "GREENS" };
// GLOBAL: 0x00473598
char *g_473598[8] = { "SPIDER", "JETHRO", "WALTER", "CHERRY", "DWAYNE", "JADE", "CHEN", "BONNIE" };

// GLOBAL: 0x00516840
s32 g_516840;
// GLOBAL: 0x005367a0
gameState_t g_gameState;
// GLOBAL: 0x008bf100
sortedSprite_t *g_8bf100[DEPTH_BUCKETS];
// GLOBAL: 0x008bf500
sortedSprite_t g_8bf500[MAX_SORTED_SPRITES];
// GLOBAL: 0x008c04a0
sortedSprite_t *g_8c04a0[DEPTH_BUCKETS];

// GLOBAL: 0x008c08a0
s32 g_8c08a0;

// FUNCTION: 0x004088b0
sprite_t *sub_4088b0(u16 index, s16 width, s16 height)
{
    sprite_t *sprite;
    s32 u;
    s32 v;

    sprite = g_race.freeSprites;
    if (sprite)
    {
        g_race.freeSprites = sprite->next;
        sprite->next = g_race.sprites;
        g_race.sprites = sprite;
        g_race.freeSpriteCount--;

        u = ((index & 3) << 22) + 0x8000;
        v = ((index & 0xfffc) << 20) + 0x808000;
        sprite->corners[0].u = u;
        sprite->corners[0].v = v;
        sprite->corners[1].u = u + 0x3e0000;
        sprite->corners[1].v = v;
        sprite->corners[2].u = u + 0x3e0000;
        sprite->corners[2].v = v + 0x3e0000;
        sprite->corners[3].u = u;
        sprite->corners[3].v = v + 0x3e0000;
        sprite->corners[4].u = u;
        sprite->corners[4].v = v;
        sprite->cornerCount = 4;
        sprite->corners[0].texture = 0xc282;
        sprite->corners[0].vertex = 0;
        sprite->corners[1].vertex = 1;
        sprite->corners[2].vertex = 2;
        sprite->corners[3].vertex = 3;
        sprite->corners[4].vertex = 0;

        sprite->width = width;
        sprite->height = height;
        width /= 2;
        height /= 2;
        sprite->vertices[0].vx = -width;
        sprite->vertices[0].vy = -height;
        sprite->vertices[0].vz = 0;
        sprite->vertices[1].vx = width;
        sprite->vertices[1].vy = -height;
        sprite->vertices[1].vz = 0;
        sprite->vertices[2].vx = width;
        sprite->vertices[2].vy = height;
        sprite->vertices[2].vz = 0;
        sprite->vertices[3].vx = -width;
        sprite->vertices[3].vy = height;
        sprite->vertices[3].vz = 0;

        sprite->position.vx = g_46cb18.vx;
        sprite->position.vy = g_46cb18.vy;
        sprite->position.vz = g_46cb18.vz;
        sprite->rotation.vx = g_46cb10.vx;
        sprite->rotation.vy = g_46cb10.vy;
        sprite->rotation.vz = g_46cb10.vz;
        sprite->unk_6c = 0;
        sprite->visible = 0;
        sprite->unk_94 = 0;
    }
    sub_408e40(sprite, &g_46cb24);
    return sprite;
}

// FUNCTION: 0x00408a30
void sub_408a30(MATRIX *view)
{
    sprite_t *sprite;
    sprite_t *next;
    sortedSprite_t *entry;
    sortedSprite_t *following;
    int i;
    int bucket;

    if (g_4734c8)
    {
        memset(g_8bf100, 0, sizeof(g_8bf100));
        memset(g_8c04a0, 0, sizeof(g_8c04a0));
        g_8c08a0 = 0;
    }
    sprite = g_race.sprites;
    while (sprite)
    {
        if (sprite->unk_94)
        {
            next = sprite->next;
            sub_408f10(sprite);
            sprite = next;
        }
        else
        {
            if (sprite->visible)
            {
                sub_408b20(sprite, view);
            }
            sprite = sprite->next;
        }
    }
    if (g_4734c8)
    {
        for (i = 0; i < DEPTH_BUCKETS - 1; i++)     /* BUG: skips the last list */
        {
            for (entry = g_8bf100[i]; entry; entry = following)
            {
                bucket = (entry->matrix.t[2] & 0xff0000) >> 16;
                following = entry->next;
                entry->next = g_8c04a0[bucket];
                g_8c04a0[bucket] = entry;
            }
        }
        for (i = 0; i < DEPTH_BUCKETS - 1; i++)     /* BUG: skips the last list */
        {
            for (entry = g_8c04a0[i]; entry; entry = entry->next)
            {
                SetTransMatrix(&entry->matrix);
                SetRotMatrix(&entry->matrix);
                sub_40afa0(entry->sprite);
            }
        }
    }
}

// FUNCTION: 0x00408b20
void sub_408b20(sprite_t *sprite, MATRIX *view)
{
    SVECTOR pos;
    MATRIX screen;
    MATRIX local;
    int bucket;

    if (sprite->unk_6c == 0)
    {
        RotMatrix(&sprite->rotation, &local);
        MulMatrix0(view, &local, &screen);
        pos.vx = view->t[0] + sprite->position.vx;
        pos.vy = sprite->position.vy + view->t[1];
        pos.vz = sprite->position.vz + view->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(view);
        sub_4491c0(&pos, &g_5445a0, (VECTOR *)screen.t);
        SetTransMatrix(&screen);
        SetRotMatrix(&screen);
    }
    else
    {
        RotMatrix(&sprite->rotation, &local);
        MulMatrix0(view, &local, &screen);
        pos.vx = view->t[0] + sprite->position.vx;
        pos.vy = sprite->position.vy + view->t[1];
        pos.vz = sprite->position.vz + view->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(view);
        sub_4491c0(&pos, &g_5445a0, (VECTOR *)screen.t);
        SetTransMatrix(&screen);
        SetRotMatrix(&local);
    }
    if ((sprite->corners[0].texture & POLY_SHADED) && g_4734c8)
    {
        if (g_8c08a0 != MAX_SORTED_SPRITES)
        {
            bucket = screen.t[2] & 0xff;
            g_8bf500[g_8c08a0].matrix = screen;
            g_8bf500[g_8c08a0].sprite = sprite;
            g_8bf500[g_8c08a0].next = g_8bf100[bucket];
            g_8bf100[bucket] = &g_8bf500[g_8c08a0];
            g_8c08a0++;
        }
    }
    else
    {
        sub_40afa0(sprite);
    }
}

// FUNCTION: 0x00408ca0
void sub_408ca0(sprite_t *sprite, VECTOR *pos)
{
    if (sprite)
    {
        sprite->position.vx = pos->vx;
        sprite->position.vy = pos->vy;
        sprite->position.vz = pos->vz;
    }
}

// FUNCTION: 0x00408cc0
void sub_408cc0(sprite_t *sprite, int mode)
{
}

// FUNCTION: 0x00408cd0
void sub_408cd0(sprite_t *sprite, s16 id)
{
    image_t *image;

    image = &g_levelData.images[abs(id)];
    if (sprite)
    {
        if (id < 0)
        {
            sprite->corners[0].u = image->u << 16;
            sprite->corners[0].v = (image->size.h + image->v - 1) << 16;
            sprite->corners[1].u = (image->size.w + image->u - 1) << 16;
            sprite->corners[1].v = (image->size.h + image->v - 1) << 16;
            sprite->corners[2].u = (image->size.w + image->u - 1) << 16;
            sprite->corners[2].v = image->v << 16;
            sprite->corners[3].u = image->u << 16;
            sprite->corners[3].v = image->v << 16;
            sprite->corners[4].u = image->u << 16;
            sprite->corners[4].v = (image->size.h + image->v - 1) << 16;
        }
        else
        {
            sprite->corners[0].u = image->u << 16;
            sprite->corners[0].v = image->v << 16;
            sprite->corners[1].u = (image->size.w + image->u - 1) << 16;
            sprite->corners[1].v = image->v << 16;
            sprite->corners[2].u = (image->size.w + image->u - 1) << 16;
            sprite->corners[2].v = (image->size.h + image->v - 1) << 16;
            sprite->corners[3].u = image->u << 16;
            sprite->corners[3].v = (image->size.h + image->v - 1) << 16;
            sprite->corners[4].u = image->u << 16;
            sprite->corners[4].v = image->v << 16;
        }
        sprite->corners[0].texture = image->flags.all;
    }
}

// FUNCTION: 0x00408e40
void sub_408e40(sprite_t *sprite, color_t *color)
{
    u32 value;

    if (sprite)
    {
        memset(sprite->unk_98, 0, sizeof(sprite->unk_98));
        value = (color->r << 24) | 0xffffff;
        sprite->unk_98[0] = value;
        sprite->unk_98[2] = value;
        sprite->unk_98[4] = value;
        sprite->unk_98[6] = value;
    }
}

// FUNCTION: 0x00408e80
void sub_408e80(sprite_t *sprite, s16 width, s16 height)
{
    if (sprite)
    {
        sprite->width = width;
        sprite->height = height;
        width /= 2;
        height /= 2;
        sprite->vertices[0].vx = -width;
        sprite->vertices[0].vy = -height;
        sprite->vertices[0].vz = 0;
        sprite->vertices[1].vx = width;
        sprite->vertices[1].vy = -height;
        sprite->vertices[1].vz = 0;
        sprite->vertices[2].vx = width;
        sprite->vertices[2].vy = height;
        sprite->vertices[2].vz = 0;
        sprite->vertices[3].vx = -width;
        sprite->vertices[3].vy = height;
        sprite->vertices[3].vz = 0;
    }
}

// FUNCTION: 0x00408f00
void sub_408f00(sprite_t *sprite)
{
    if (sprite)
    {
        sprite->unk_94 = 1;
    }
}

// FUNCTION: 0x00408f10
void sub_408f10(sprite_t *sprite)
{
    sprite_t *prev;

    if (sprite->unk_94 == 1)
    {
        sprite->unk_94++;
        return;
    }
    prev = g_race.sprites;
    if (prev == sprite)
    {
        g_race.sprites = prev->next;
    }
    else
    {
        while (prev->next != sprite && prev)
        {
            prev = prev->next;
        }
        if (prev)
        {
            prev->next = sprite->next;
        }
    }
    sprite->next = g_race.freeSprites;
    g_race.freeSprites = sprite;
    g_race.freeSpriteCount++;
}

// FUNCTION: 0x00408f90
void sub_408f90(void)
{
    switch (g_game->gameType)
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
    if (g_game->gameType == 9 || g_game->mode == 2)
    {
        sub_409280();
    }
}

// FUNCTION: 0x00409040
void sub_409040(void)
{
    int i;

    g_game->unk_29a1 = g_game->playerCount <= 4;
    g_game->unk_29a2 = 0;
    g_game->unk_299e = 0xff;
    if (g_game->playerCount == 4)
    {
        for (i = 0; i < 8; i++)
        {
            g_game->unk_2990[i] = g_game->unk_2988[i / 2];
            g_game->unk_2998[i / 2] = g_game->unk_2988[i / 2];
            g_game->unk_299c[i / 4] = 0xff;
        }
    }
    else
    {
        for (i = 0; i < 8; i++)
        {
            g_game->unk_2998[i / 2] = 0xff;
            g_game->unk_299c[i / 4] = 0xff;
        }
        sub_409120();
    }
}

// FUNCTION: 0x00409120
void sub_409120(void)
{
    int i;

    g_race.carCount = g_game->playerCount;
    for (i = 0; i < g_race.carCount; i++)
    {
        g_game->players[i].unk_9 = sub_409b00();
        g_game->players[i].character = g_game->unk_2988[i];
    }
    sub_43cb00();
    for (i = 0; i < 8; i++)
    {
        g_game->unk_2990[i] = 0x80;
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        g_game->unk_2990[((i ^ 6) >> 1) + (i & 1) * 4] = g_game->players[i].character;
        g_game->players[i].unk_9 = i;
    }
    for (i = 0; i < 8; i += 2)
    {
        if (g_game->unk_2990[i] == 0x80 && g_game->unk_2990[i + 1] == 0x80)
        {
            g_game->unk_2998[i / 2] = 0x80;
        }
    }
}

// FUNCTION: 0x00409220
void sub_409220(void)
{
    g_game->unk_29a4 = NO_TIME;
    g_game->unk_29a2 = 0;
    g_game->unk_29a3 = 0;
}

// FUNCTION: 0x00409250
void sub_409250(void)
{
    int i;

    for (i = 0; i < 8; i++)
    {
        g_game->characters[i].points = 0;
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
        g_game->players[i].team = i & 1;
        g_game->players[i].controller = g_473584[i / 2];
    }
    for (i = 0; i < 4; i++)
    {
        g_game->teamWins[i] = 0;
    }
}

// FUNCTION: 0x004092e0
void sub_4092e0(void)
{
    g_game->unk_2975 = 0;
    g_game->unk_2976 = g_game->unk_65[4] >= 1 ? 9 : 3;
}

// FUNCTION: 0x00409310
void sub_409310(void)
{
    int i;

    sub_4092e0();
    for (i = 0; i < 8; i++)
    {
        g_game->characters[i].wins = 0;
    }
}

// FUNCTION: 0x00409340
void sub_409340(character_t *character)
{
    int i;

    character->wins = 0;
    character->points = 0;
    character->unk_b = 0;
    character->unk_36a = 0;
    character->unk_368 = 0;
    character->unk_36c = 0;
    for (i = 0; i < TRACK_COUNT; i++)
    {
        character->times[0][i] = NO_TIME;
        character->times[1][i] = NO_TIME;
        character->unk_2bc[i] = 0;
        character->unk_2e7[i] = 0;
        character->times[2][i] = NO_TIME;
        character->times[3][i] = NO_TIME;
        character->unk_312[i] = 0;
        character->unk_33d[i] = 0;
    }
    character->unk_372[0] = 3;
    character->unk_372[1] = 3;
    character->unk_372[2] = 3;
    memset(character->unk_375, 0x3f, sizeof(character->unk_375));
    memset(character->unk_392, 0, sizeof(character->unk_392));
    memset(character->carStats, 0, sizeof(character->carStats));
}

// FUNCTION: 0x00409400
s32 sub_409400(s32 force)
{
    int i;

    if (!force && memcmp(g_game->signature, "Initialised!!!", sizeof(g_game->signature)) == 0)
    {
        return 0;
    }
    memcpy(g_game->signature, "Initialised!!!", sizeof(g_game->signature));
    g_game->unk_64 = 1;
    for (i = 0; i < 5; i++)
    {
        g_game->unk_65[i] = 0;
    }
    g_game->playerCount = 1;
    g_game->gameType = 3;
    g_game->mode = 0;
    g_game->unk_6b = 1;
    g_game->unk_72 = 0;
    g_game->unk_75 = 1;
    g_game->unk_74 = 1;
    strcpy(g_game->unk_7a, "MM3 NETWORK");
    for (i = 0; i < 4; i++)
    {
        g_game->unk_76[i] = i;
    }
    switch (g_game->gameType)
    {
    case 4:
    case 6:
        for (i = 0; i < 5; i++)
        {
            g_game->unk_2978[i] = i;
        }
        break;
    case 8:
        g_game->unk_299f = 0;
        g_game->unk_29a0 = 1;
        for (i = 0; i < 8; i++)
        {
            g_game->unk_2988[i] = i;
        }
        break;
    case 9:
        for (i = 0; i < 4; i++)
        {
            g_game->unk_2988[i] = i;
        }
        break;
    }
    switch (g_game->gameType)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        for (i = 0; i < g_game->playerCount; i++)
        {
            g_game->unk_2988[i] = i;
        }
        break;
    }
    g_game->unk_2974 = 0;
    g_game->unk_2977 = 0;
    sub_408f90();
    for (i = 0; i < 8; i++)
    {
        g_game->unk_b9[i] = g_46cc50[i];
    }
    g_game->unk_b7 = 1;
    g_game->unk_b8 = 0;
    g_game->unk_9c = 0;
    g_game->unk_9e = 0;
    for (i = 0; i < 8; i++)
    {
        strcpy(g_game->characters[i].name, g_473598[i]);
        g_game->characters[i].unk_0 = 3;
        g_game->characters[i].unk_a = i;
        sub_409340(&g_game->characters[i]);
    }
    for (i = 0; i < 8; i++)
    {
        g_game->players[i].unk_9 = i;
        g_game->players[i].unk_8 = i;
        g_game->players[i].character = i;
        if (g_game->mode != 2 && g_game->gameType != 9)
        {
            if (g_game->gameType == 7)
            {
                g_game->players[i].team = i;
            }
            else
            {
                g_game->players[i].team = 0;
            }
            g_game->players[i].controller = i;
            g_game->unk_c1[i] = g_game->players[i].controller;
        }
    }
    for (i = 0; i < TRACK_COUNT; i++)
    {
        g_game->records[i][2].time = NO_TIME;
        g_game->records[i][0].time = g_game->records[i][2].time;
        g_game->records[i][2].name[0] = 0;
        g_game->records[i][0].name[0] = g_game->records[i][2].name[0];
        g_game->records[i][3].time = NO_TIME;
        g_game->records[i][1].time = g_game->records[i][3].time;
        g_game->records[i][3].name[0] = 0;
        g_game->records[i][1].name[0] = g_game->records[i][3].name[0];
    }
    for (i = 0; i < 18; i++)
    {
        g_game->controllers[i] = i;
    }
    return 1;
}

// FUNCTION: 0x004097e0
char *sub_4097e0(s32 player)
{
    if (g_game->mode == 2 || g_game->gameType == 9)
    {
        return g_473588[g_game->players[player].character >> 1];
    }
    if (g_game->mode == 4)
    {
        return g_592af0.players[player].name;
    }
    if (g_game->players[player].unk_9 < g_game->playerCount)
    {
        return g_game->characters[g_game->players[player].character].name;
    }
    return g_473598[g_game->players[player].character];
}

// FUNCTION: 0x00409870
s8 sub_409870(s32 player)
{
    if (g_game->mode == 2 || g_game->gameType == 9)
    {
        return g_game->players[player].character >> 1;
    }
    if (g_game->mode == 4)
    {
        return g_592af0.players[player].character;
    }
    if (g_game->players[player].unk_9 < g_game->playerCount)
    {
        return g_game->characters[g_game->players[player].character].unk_a;
    }
    return g_game->players[player].character;
}

// FUNCTION: 0x004098f0
void sub_4098f0(void)
{
    s8 unusedColors[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };    /* -1 once taken */
    int i;
    int j;
    int k;
    int color;

    if (g_game->gameType == 9 || g_game->mode == 2)
    {
        for (i = 0; i < g_race.carCount; i++)
        {
            g_game->players[i].character = i;
            g_game->players[i].controller = g_473584[i / 2];
            g_game->players[i].team = i & 1;
        }
    }
    else if (g_game->mode == 4)
    {
        for (i = 0; i < g_592af0.playerCount; i++)
        {
            if (g_592af0.players[i].character == -1)
            {
                g_game->players[i].controller = 8;
            }
            else
            {
                g_game->players[i].controller = g_592af0.players[i].character;
            }
            g_game->players[i].character = i;
            g_game->players[0].team = 0;
        }
    }
    else
    {
        for (i = 0; i < g_race.carCount; i++)
        {
            color = sub_409870(i);
            g_game->players[i].controller = color;
            if (g_game->gameType == 7)
            {
                g_game->players[i].team = i;
            }
            else
            {
                g_game->players[i].team = 0;
            }
            unusedColors[color] = -1;
        }
        for (i = 0; i < g_race.carCount; i++)
        {
            for (j = 0; j < i; j++)
            {
                if (g_game->players[j].controller == g_game->players[i].controller)
                {
                    for (k = 0; k < 8; k++)
                    {
                        if (unusedColors[k] >= 0)
                        {
                            unusedColors[k] = -1;
                            g_game->players[i].controller = k;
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
s32 sub_409af0(s32 index)
{
    return (s32)g_46cc58[index];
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
    if (g_game->mode == 4)
    {
        return 1;
    }
    switch (g_game->gameType)
    {
    case 2:
    case 3:
    case 4:
    case 11:
        return 1;
    case 8:
        return 2;
    case 9:
        return g_game->playerCount / 2;
    default:
        return g_game->playerCount;
    }
}

// FUNCTION: 0x00409bb0
u16 sub_409bb0(u16 buttons, s32 delay)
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
    sub_40cd30(&g_menuPage.common.unk_0, &g_51763c, ALIGN_END, ALIGN_CENTRE, -160, -70, 304, 12);
    sub_40cd30(&g_menuPage.option.unk_24, &g_517650, ALIGN_CENTRE, ALIGN_CENTRE, -160, -32, 320,
               48);
    sub_4323f0(&g_menuPage.option.unk_48, &g_51763c, -32, 32, 56, 24);
    sub_4323f0(&g_menuPage.option.unk_88, &g_51763c, 32, 32, 56, 24);
    for (i = 0; i < 6; i++)
    {
        sub_4323f0(&g_menuPage.option.unk_c8[i], &g_51763c, 80, i * 20 - 32, 128, 16);
    }
    g_menuPage.option.unk_260 = 0;
    g_menuPage.option.unk_261 = 0;
    sub_458210(&g_menuPage.option.unk_263, TWEEN_SLOW_IN, 12, 0, 320, 0, 1);
    switch (g_game->gameType)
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
s32 sub_409d80(void)
{
    s16 buttons;
    int ready;

    buttons = sub_409bb0(sub_450eb0(), -1);
    ready = sub_409ef0();
    switch (g_menuPage.option.unk_260)
    {
    case 0:
        if (sub_458010(g_menuPage.option.unk_263) == 0 && ready)
        {
            g_menuPage.option.unk_260 = 1;
        }
        break;
    case 1:
        if ((buttons & 4) && g_menuPage.option.unk_261)
        {
            sub_41d3b0(0, 0);
            g_menuPage.option.unk_261--;
        }
        if ((buttons & 8) && g_menuPage.option.unk_261 < 5)
        {
            sub_41d3b0(0, 0);
            g_menuPage.option.unk_261++;
        }
        if (buttons & 0x140)
        {
            g_game->unk_2974 = g_menuPage.option.unk_261;
            g_menuPage.option.unk_260 = 2;
            sub_41d3b0(6, 0);
            sub_458210(&g_menuPage.option.unk_263, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
        if (buttons & 0x80)
        {
            g_menuPage.option.unk_260 = 2;
            sub_44ffb0();
            sub_458210(&g_menuPage.option.unk_263, TWEEN_SLOW_OUT, 12, 0, 0, 320, 1);
            sub_4557c0(6, 3);
            sub_41d3b0(10, 0);
        }
    case 2:
        if (sub_458010(g_menuPage.option.unk_263) == 0 && ready)
        {
            return 1;
        }
        break;
    }
    return 0;
}

// FUNCTION: 0x00409ef0
s32 sub_409ef0(void)
{
    s16 offset;
    int i;

    offset = sub_458060(g_menuPage.option.unk_263);
    sub_40cca0(&g_menuPage.common.unk_0, offset, 0);
    sub_40cda0("SELECT TOURNAMENT", &g_menuPage.common.unk_0, 0xfb);
    for (i = 0; i < 6; i++)
    {
        sub_4323c0(&g_menuPage.option.unk_c8[i], offset, 0);
        sub_4328f0(&g_menuPage.option.unk_c8[i], g_menuPage.option.unk_261 == i, 0x1800);
        sub_432560(sub_45c990(i), &g_menuPage.option.unk_c8[i], 0xfd);
    }
    return sub_4551e0();
}

// FUNCTION: 0x00409f80
void sub_409f80(s32 enabled)
{
    g_4734c8 = enabled;
}
