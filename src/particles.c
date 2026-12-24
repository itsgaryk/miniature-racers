/* particles.c -- falling confetti, drawn over the screen */

#include "particles.h"
#include "game.h"
#include "netgame.h"
#include "option.h"
#include "race.h"
#include "titlebar.h"
#include "tween.h"
#include "chalresult.h"
#include "course.h"
#include "frontend.h"
#include "raceover.h"
#include "trackmap.h"
#include "trackobj.h"
#include "gamemode.h"
#include "memcard.h"
#include "standings.h"

// GLOBAL: 0x00473318
spriteDef_t g_473318 = { 3, 3, { 255, 255, 255 }, 0, 97 };

// GLOBAL: 0x0051b78f
u8 g_51b78f;

// GLOBAL: 0x00516074
s16 g_516074;
// GLOBAL: 0x00516124
s32 g_516124;

// GLOBAL: 0x005191a4
vramRect_t g_5191a4;
// GLOBAL: 0x005191ac
vramRect_t g_5191ac;
// GLOBAL: 0x005191b4
vramRect_t g_5191b4;
// GLOBAL: 0x005191bc
vramRect_t g_5191bc;
// GLOBAL: 0x005191c4
vramRect_t g_5191c4;
// GLOBAL: 0x00519b0c
vramRect_t g_519b0c;
// GLOBAL: 0x00519b14
vramRect_t g_519b14;
// GLOBAL: 0x00519b68
pool_t *g_519b68;

#define MAX_PARTICLES   100

// FUNCTION: 0x0045b6c0
s32 sub_45b6c0(s32 spawn)
{
    s32 i;
    confetti_t *particle;

    if (spawn)
    {
        for (i = 2; i > 0; i--)
        {
            particle = sub_408540(g_519b68);
            if (particle)
            {
                particle->x = sub_409b00() % 0x5000;
                particle->y = -0x400;
                particle->vx = sub_409b00() % 64 - 32;
                particle->vy = sub_409b00() % 128 + 128;
                particle->colour = sub_409b00() % 5;
                particle->frame = sub_409b00() % 16;
                particle->shape = sub_409b00() % 4;
            }
        }
    }
    sub_4085a0(g_519b68, sub_45b790);
    return g_519b68->used != NULL;
}

// FUNCTION: 0x0045b790
void sub_45b790(confetti_t *particle)
{
    image_t *image;

    particle->x += particle->vx * 2;
    particle->y += particle->vy * 2;
    particle->frame = (particle->frame + 1) % 16;
    if (particle->y > 0x3c00)
    {
        sub_408560(g_519b68, particle);
    }
    else if (particle->x >= 0 && particle->x < 0x5000 && particle->y >= -0x400 &&
             particle->y < 0x3c00)
    {
        if (g_game->unk_65[3])
        {
            sub_43c3b0(&g_473318, 0, (particle->x >> 6) - 160, (particle->y >> 6) - 120);
        }
        else
        {
            image = &g_levelData.images[g_levelData.groups->first[22] +
                              (particle->shape * 5 + particle->colour) * 16 + particle->frame];
            sub_43c1b0(image, 0, (particle->x >> 6) - 160, (particle->y >> 6) - 120);
        }
    }
}

// FUNCTION: 0x0045b890
void sub_45b890(pool_t *pool)
{
    g_519b68 = pool;
    sub_4085c0(pool, pool + 1, MAX_PARTICLES, sizeof(confetti_t));
}

/* The defaults of a race and of the screen. It belongs to another unit, probably. */
// FUNCTION: 0x0045b8b0
void sub_45b8b0(void)
{
    tween_t *tween;

    g_race.unk_e4 = 0;
    g_race.unk_e8 = 1;
    g_race.humanCount = 1;
    g_race.carCount = 1;
    g_race.track = 1;
    g_race.unk_f8 = 9;
    g_race.unk_fc = 6;
    g_race.unk_100 = 3;
    g_race.unk_104 = 1;
    g_race.unk_164 = 0;
    g_race.unk_dc = 0;
    g_race.unk_138 = 64;
    g_race.unk_13c = 0;
    g_race.unk_140 = 0;
    g_race.unk_144 = 0;
    g_race.unk_14c = 0;
    g_race.unk_148 = 0;
    g_race.unk_20c = 10;
    g_race.unk_22c = 0x1000;
    g_race.unk_368 = 0x1000;
    g_race.unk_370 = 30000;
    g_race.unk_374 = 50;
    g_race.unk_37c = 20;
    g_race.unk_380 = 20;
    g_race.unk_384 = 3000;
    g_race.unk_388 = 5000;
    g_race.unk_38c = 8;
    g_race.unk_3b4 = 30;
    g_race.unk_3bc = 200;
    g_race.unk_3d0 = 2500;
    g_race.unk_3d4 = 500;
    g_race.unk_3d8 = 1800;
    g_race.unk_3dc = 500;
    g_race.unk_3e0 = 500;
    g_race.unk_3e4 = 800;
    g_race.unk_404 = 0x8001;
    g_race.unk_9a4 = 1;
    g_516074 = -1;
    g_516124 = 1;
    g_517188 = 7;
    g_5171a4 = 100000;
    g_5171b0 = 2;
    g_5171b4 = 2;
    for (tween = g_5171bc; tween < &g_5171bc[MAX_TWEENS]; tween++)
    {
        tween->curve = TWEEN_FREE;
    }
    g_51919c = 2;
    g_5191a4.x = 0;
    g_5191a4.y = 0;
    g_5191a4.w = 320;
    g_5191a4.h = 240;
    g_5191ac.x = 640;
    g_5191ac.y = 640;
    g_5191ac.w = 0;
    g_5191ac.h = 240;
    g_5191b4.x = 0;
    g_5191b4.y = 0;
    g_5191b4.w = 640;
    g_5191b4.h = 480;
    g_5191bc.x = 640;
    g_5191bc.y = 240;
    g_5191bc.w = 320;
    g_5191bc.h = 240;
    g_5191c4.x = 960;
    g_5191c4.y = 0;
    g_5191c4.w = 32;
    g_5191c4.h = 128;
    g_5191cc = 0;
    g_5191d0 = 0;
    g_519b0a = 0x80;
    g_519b0c.x = 704;
    g_519b0c.y = 320;
    g_519b0c.w = 64;
    g_519b0c.h = 96;
    g_519b14.x = 704;
    g_519b14.y = 416;
    g_519b14.w = 64;
    g_519b14.h = 96;
    g_519b60 = 1;
    g_519b64 = 1;
    g_51b610 = 0xff;
    g_51b614 = 0;
    g_51b618 = 1;
    g_51b61c = 0;
    g_51b78f = 1;
    g_51b7a8.unk_c0 = 0;
    g_51b7a8.depth = 10;
    g_51b86c = 0;
    g_51b870 = 0;
    g_5200c4 = 1;
}

// FUNCTION: 0x0045bb80
void sub_45bb80(void)
{
    sub_423000(-1);
    g_4cd980 = 0;
}
