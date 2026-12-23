/* quad.c -- the list of free and used sprites */

#include <stdlib.h>

#include "quad.h"
#include "draw2d.h"
#include "loader.h"
#include "option.h"
#include "race.h"
#include "sprite.h"

// FUNCTION: 0x004085f0
void sub_4085f0(void)
{
    s32 i;

    for (i = 0; i < MAX_SPRITES - 1; i++)
        g_spritePool[i].next = &g_spritePool[i + 1];
    g_spritePool[MAX_SPRITES - 1].next = 0;
    g_race.freeSprites = g_spritePool;
    g_race.sprites = 0;
    g_race.freeSpriteCount = MAX_SPRITES;
}

/* Take a free sprite and give it an image, upside down if id is negative. */
// FUNCTION: 0x00408630
sprite_t *sub_408630(s16 id, VECTOR *pos, SVECTOR *rotation, s16 width, s16 height, color_t *color,
                     s16 unk_6c, s16 visible, s32 unused)
{
    image_t *image = &g_levelData.images[abs(id)];
    sprite_t *sprite = g_race.freeSprites;

    if (sprite)
    {
        g_race.freeSprites = sprite->next;
        sprite->next = g_race.sprites;
        g_race.sprites = sprite;
        g_race.freeSpriteCount--;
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
        sprite->cornerCount = 4;
        sprite->corners[0].texture = image->flags.all;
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
        sprite->position.vx = pos->vx;
        sprite->position.vy = pos->vy;
        sprite->position.vz = pos->vz;
        sprite->rotation.vx = rotation->vx;
        sprite->rotation.vy = rotation->vy;
        sprite->rotation.vz = rotation->vz;
        sprite->unk_6c = unk_6c;
        sprite->visible = visible;
        sprite->unk_94 = 0;
        sprite->unk_96 = 0;
        sub_408e40(sprite, color);
    }
    return sprite;
}
