/* video.c -- character portraits, race tables, Smacker playback and the network screen */

#include <stdio.h>
#include <string.h>

#include "video.h"
#include "directx.h"
#include "carupdate.h"
#include "comm.h"
#include "gamemode.h"
#include "menustate.h"
#include "netgame.h"
#include "netmsg.h"
#include "overlay.h"
#include "racecamera.h"
#include "racehud.h"

// GLOBAL: 0x004739e0
s32 g_4739e0[14] = { 0, 1, 2, 3, 3, 2, 1, 0, -1, -2, -3, -3, -2, -1 };
// GLOBAL: 0x00473f70
char *g_473f70[6] = { "BEGINNERS", "TRICKY", "DIFFICULT", "ADVANCED", "MASTERS", "ROCK HARD" };
// GLOBAL: 0x00473f88
u8 g_473f88[8] = { 4, 5, 5, 5, 5, 5, 0, 0 };
// GLOBAL: 0x00473f90
u8 g_473f90[32] =
{
    21, 36,  1, 61, 16, 34, 63, 53,  4, 62, 12, 23, 33, 54, 14, 75,
    64, 56,  2, 74, 22, 17,  5, 32, 24, 35, 11, 51, 73
};
// GLOBAL: 0x00473fb0
char *g_473fb0[8] =
{
    "LIFE ON THE EDGE", "SPEEDY CIRCUITS", "ROOKIES", "WET 'N WILD",
    "BUMPS 'N JUMPS", "HEAVY METAL", "RANDOM SELECTION", 0
};
// GLOBAL: 0x00473fd0
u8 g_473fd0[8] = { 5, 5, 5, 5, 5, 5, 5, 0 };
// GLOBAL: 0x00473fd8
u8 g_473fd8[32] =
{
     7, 74, 23, 71, 34, 31, 14, 76,  6, 56,  3, 36, 63, 21, 61, 16,
    37, 13, 64, 17, 53, 25, 65, 52, 12, 23, 55, 72, 61,  4,  0,  0
};
// GLOBAL: 0x00473ff8
u8 g_473ff8[8] = { 3, 5, 7, 3, 5, 7, 3, 0 };
// GLOBAL: 0x00474d28
u16 g_474d28[15] = { 0, 5, 8, 3, 9, 1, 6, 7, 3, 2, 4, 10, 12, 12, 12 };
// GLOBAL: 0x00474d48
u16 g_474d48 = 0;
// GLOBAL: 0x00474d4c
u16 g_474d4c = 0;
// GLOBAL: 0x00474d50
u16 g_474d50 = 0;
// GLOBAL: 0x00474d54
u16 g_474d54 = 0;
// GLOBAL: 0x00475468
Smack *g_475468 = 0;
// GLOBAL: 0x0047546c
s32 g_47546c = 0;
// GLOBAL: 0x00475470
s32 g_475470 = 0;
// GLOBAL: 0x00475474
s32 g_475474 = -1;
// GLOBAL: 0x00475478
char *g_475478[0x71] =
{
    "streams\\spi\\1.smk", "streams\\jet\\1.smk",
    "streams\\wal\\1.smk", "streams\\chery\\1.smk",
    "streams\\dwane\\1.smk", "streams\\jade\\1.smk",
    "streams\\chen\\1.smk", "streams\\bon\\1.smk",
    "", "",
    "streams\\spi\\2.smk", "streams\\jet\\2.smk",
    "streams\\wal\\2.smk", "streams\\chery\\2.smk",
    "streams\\dwane\\2.smk", "streams\\jade\\2.smk",
    "streams\\chen\\2.smk", "streams\\bon\\2.smk",
    "", "",
    "streams\\spi\\3a1.smk", "streams\\jet\\3a1.smk",
    "streams\\wal\\3a1.smk", "streams\\chery\\3a1.smk",
    "streams\\dwane\\3a1.smk", "streams\\jade\\3a1.smk",
    "streams\\chen\\3a1.smk", "streams\\bon\\3a1.smk",
    "", "",
    "streams\\spi\\3a2.smk", "streams\\jet\\3a2.smk",
    "streams\\wal\\3a2.smk", "streams\\chery\\3a2.smk",
    "streams\\dwane\\3a2.smk", "streams\\jade\\3a2.smk",
    "streams\\chen\\3a2.smk", "streams\\bon\\3a2.smk",
    "", "",
    "streams\\spi\\3a3.smk", "streams\\jet\\3a3.smk",
    "streams\\wal\\3a3.smk", "streams\\chery\\3a3.smk",
    "streams\\dwane\\3a3.smk", "streams\\jade\\3a3.smk",
    "streams\\chen\\3a3.smk", "streams\\bon\\3a3.smk",
    "", "",
    "streams\\spi\\3b1.smk", "streams\\jet\\3b1.smk",
    "streams\\wal\\3b1.smk", "streams\\chery\\3b1.smk",
    "streams\\dwane\\3b1.smk", "streams\\jade\\3b1.smk",
    "streams\\chen\\3b1.smk", "streams\\bon\\3b1.smk",
    "", "",
    "streams\\spi\\3b2.smk", "streams\\jet\\3b2.smk",
    "streams\\wal\\3b2.smk", "streams\\chery\\3b2.smk",
    "streams\\dwane\\3b2.smk", "streams\\jade\\3b2.smk",
    "streams\\chen\\3b2.smk", "streams\\bon\\3b2.smk",
    "", "",
    "streams\\spi\\3b3.smk", "streams\\jet\\3b3.smk",
    "streams\\wal\\3b3.smk", "streams\\chery\\3b3.smk",
    "streams\\dwane\\3b3.smk", "streams\\jade\\3b3.smk",
    "streams\\chen\\3b3.smk", "streams\\bon\\3b3.smk",
    "", "",
    "streams\\spi\\4.smk", "streams\\jet\\4.smk",
    "streams\\wal\\4.smk", "streams\\chery\\4.smk",
    "streams\\dwane\\4.smk", "streams\\jade\\4.smk",
    "streams\\chen\\4.smk", "streams\\bon\\4.smk",
    "", "",
    "streams\\spi\\6.smk", "streams\\jet\\6.smk",
    "streams\\wal\\6.smk", "streams\\chery\\6.smk",
    "streams\\dwane\\6.smk", "streams\\jade\\6.smk",
    "streams\\chen\\6.smk", "streams\\bon\\6.smk",
    "", "",
    "streams\\chery\\5.smk", "streams\\mma1_c.smk",
    "streams\\mma2_c.smk", "streams\\mma3_c.smk",
    "", "",
    "", "",
    "", "",
    "cdscache.smk", "streams\\credits.smk",
    "win.smk"
};
// GLOBAL: 0x0047563c
s32 g_47563c = 0;

// GLOBAL: 0x004cd870
s32 g_4cd870;
// GLOBAL: 0x004cd874
s32 g_4cd874;
// GLOBAL: 0x004cd878
s32 g_4cd878;
// GLOBAL: 0x004cd87c
s32 g_4cd87c;
// GLOBAL: 0x004d5340
portrait_t g_4d5340[28];
// GLOBAL: 0x005171a0
image_t *g_5171a0;

// GLOBAL: 0x004cd880
u8 g_4cd880[256];

// GLOBAL: 0x00519234
u16 g_519234;
// GLOBAL: 0x00519238
faceAnim_t **g_519238;
// GLOBAL: 0x0051923c
faceAnim_t **g_51923c;
// GLOBAL: 0x00519b08
u16 g_519b08;

/* Follow the state that the host sent: its phase, engine sounds, places, energy bars and icons */
// FUNCTION: 0x0045bba0
void sub_45bba0(void)
{
    s32 *packed = g_592630.race.unk_24;
    s32 phase = g_592630.header.frame;
    VECTOR pos;
    s32 i;
    s32 car;
    s16 place;

    for (car = 0; car < g_race.carCount; car++)
    {
        if (g_543ae0[car].engineVoice >= 0)
        {
            pos.vx = g_543ae0[car].state.position.x;
            pos.vy = g_543ae0[car].state.position.y;
            pos.vz = g_543ae0[car].state.position.z;
            sub_41d230(g_543ae0[car].engineVoice, g_cars[car].index,
                       g_543ae0[car].state.enginePitch);
            sub_41d250(g_543ae0[car].engineVoice, g_cars[car].index, &pos,
                       g_543ae0[car].state.engineVolume);
        }
    }
    if (phase == g_4cd980)
    {
        switch (phase)
        {
        case 0:
            sub_423000(0);
            break;
        case 2:
        case 3:
        case 4:
            for (i = 0; i < g_race.carCount; i++)
            {
                if (g_game->unk_6e == 1)
                {
                    if (g_race.unk_61c[i] != g_543ae0[i].state.rank)
                    {
                        place = g_543ae0[i].state.rank;
                        g_race.unk_61c[i] = place;
                        if (g_592df8 == place)
                        {
                            g_race.unk_5f8->u.gfx =
                                &g_levelData.images[g_levelData.marks->unk_20 + 25];
                            sub_420e40(g_race.unk_5f8, 18, i * 14 + 32);
                        }
                        g_race.unk_4f8[i]->u.gfx = &g_levelData.images[
                            g_game->players[place].controller + g_levelData.marks->unk_54];
                        sub_420e40(g_race.unk_4f8[i], 20, i * 14 + 34);
                    }
                }
                else if (g_race.unk_5fc[i] != g_543ae0[i].state.rank)
                {
                    sub_420010(i, g_543ae0[i].state.rank - g_race.unk_5fc[i]);
                }
                g_race.unk_96c[i] = g_543ae0[i].state.energy >> 7;
                g_race.unk_94c[i] = g_543ae0[i].state.energy & 0x7f;
                if (g_543ae0[i].state.unk_41 > 14 || g_543ae0[i].state.unk_41 < 0)
                {
                    g_543ae0[i].state.unk_41 = 0;
                }
                if (g_543ae0[i].icon)
                {
                    g_543ae0[i].icon->u.gfx = &g_levelData.images[
                        g_474d28[g_543ae0[i].state.unk_41] + g_levelData.marks->unk_24];
                }
            }
            break;
        }
    }
    else
    {
        switch (phase)
        {
        case 1:
        case 2:
            sub_423000(phase);
            break;
        case 3:
            sub_425c70(packed[0] & 0xff);
            break;
        case 4:
            if (g_game->unk_6e == 1)
            {
                sub_426080(g_543ae0[g_race.carCount - 1].state.rank & 0xff);
                sub_426350(0);
                sub_4578d0(&g_race.camera, 400, 400, 512, 120);
            }
            else
            {
                sub_426080(packed[0] & 0xff);
            }
            break;
        case 5:
            sub_426810();
            break;
        case 6:
            sub_4265a0();
            break;
        case 7:
            sub_423000(phase);
            g_race.unk_10c = 1;
            break;
        }
        g_4cd980 = phase;
    }
    if (g_516840 != -1)
    {
        /* BUG: the height is in the upper half, which the cast has already cut off */
        g_4cdcb0[g_516840].pos.vy = (s16)packed[1] >> 16;
        g_sheetPool[8].position.vy = packed[1];
    }
}

// FUNCTION: 0x0045bee0
void sub_45bee0(u32 *out)
{
    u32 value = 0;
    int phase = g_592e00;

    if (phase >= 3 && phase <= 4)
    {
        value = g_race.unk_e0 & 0xff;
    }
    out[0] = value;
    if (g_516840 != -1)
    {
        out[1] = (g_4cdcb0[g_516840].pos.vy << 16) | (u16)g_sheetPool[8].position.vy;
    }
}

static __inline int RandomPause(u16 min, u16 max) { return min + sub_409b00() % (max - min); }

/* Advance one frame of a portrait cycle; at its end, wait a random pause. */
static __inline void StepCycle(faceAnim_t *anim, int which, s16 pauseState)
{
    faceCycle_t *cycle = &anim->cycle[which];

    anim->frame++;
    if (anim->frame >= cycle->frames)
    {
        if (cycle->minPause == cycle->maxPause)
        {
            anim->timer = cycle->delay;
            anim->frame = 0;
        }
        else
        {
            anim->timer = RandomPause(cycle->minPause, cycle->maxPause);
            anim->state = pauseState;
            anim->frame = 0;
        }
    }
    else
    {
        anim->timer = cycle->delay;
    }
}

/* Index of a frame of the second cycle: its frames follow the first cycle's. */
static __inline int FrameIndex(int first, int frame) { return first + frame; }

// FUNCTION: 0x0045bf30
void sub_45bf30(faceAnim_t *anim, int frame)
{
    u32 *offsets;
    u32 offset;
    image_t *image;
    int row;
    u8 *src;
    u8 *dst;

    offsets = anim->offsets;
    offset = offsets[frame];
    image = &g_levelData.images[anim->sprite];
    g_4cd880[image->flags.all & 0xff] = 1;
    src = (u8 *)&offsets[(offset >> 2) + 2];
    dst = g_levelData.pages[image->flags.all & 0xff] + (image->v << 8) + image->u;
    for (row = 0; row < image->size.h; row++)
    {
        memcpy(dst, src, image->size.w);
        dst += 0x100;
        src += image->size.w;
    }
}

// FUNCTION: 0x0045bfd0
void sub_45bfd0(faceAnim_t *anim)
{
    if (anim->timer > 1)
    {
        anim->timer--;
        return;
    }
    switch (anim->state)
    {
    case 1:
        anim->timer = anim->cycle[0].delay;
        anim->frame = 0;
        anim->state = 2;
        sub_45bf30(anim, 0);
        break;
    case 2:
        StepCycle(anim, 0, 3);
        sub_45bf30(anim, anim->frame);
        break;
    case 3:
        anim->timer = anim->cycle[0].delay;
        anim->state = 2;
        anim->frame = 0;
        sub_45bf30(anim, 0);
        break;
    case 4:
        anim->frame = 0;
        anim->state = 5;
        anim->timer = anim->cycle[1].delay;
        sub_45bf30(anim, anim->cycle[0].frames);
        break;
    case 5:
        StepCycle(anim, 1, 6);
        sub_45bf30(anim, FrameIndex(anim->cycle[0].frames, anim->frame));
        break;
    case 6:
        anim->state = 5;
        anim->frame = 0;
        anim->timer = anim->cycle[1].delay;
        sub_45bf30(anim, anim->cycle[0].frames);
        break;
    case 7:
        anim->frame = 0;
        anim->state = 0;
        sub_45bf30(anim, anim->cycle[0].frames);
        break;
    }
}

// FUNCTION: 0x0045c1b0
void sub_45c1b0(u8 character)
{
    u16 face;
    faceAnim_t *anim;

    face = sub_445cc0(character);
    anim = g_519238[face - 1];
    g_4d5340[face].mood = 2;
    if (face >= 1 && face <= 0x15)
    {
        anim->state = 1;
        anim->timer = 0;
    }
}

// FUNCTION: 0x0045c200
void sub_45c200(u8 character)
{
    u16 face;
    faceAnim_t *anim;

    face = sub_445cc0(character);
    anim = g_519238[face - 1];
    g_4d5340[face].mood = 3;
    if (face >= 1 && face <= 0x15)
    {
        anim->state = 4;
        anim->timer = 0;
    }
}

// FUNCTION: 0x0045c250
void sub_45c250(u16 current)
{
    portrait_t *face;

    sub_45c200(g_519248[g_519234].track);
    face = &g_4d5340[sub_445cc0(g_519248[g_519234].track)];
    face->activeStep = 0;
    sub_45c1b0(g_519248[current].track);
    face = &g_4d5340[sub_445cc0(g_519248[current].track)];
    face->activeStep = 0;
    g_519234 = current;
}

// FUNCTION: 0x0045c300
void sub_45c300(void)
{
    u16 i;
    portrait_t *face;

    if (g_474d48 > 0)
    {
        g_474d48--;
        return;
    }
    g_474d48 = 1;
    for (i = 0; i < 0x1c; i++)
    {
        face = &g_4d5340[i];
        switch (face->mood)
        {
        case 2:
            if (face->expression < 5)
            {
                face->expression++;
            }
            else
            {
                face->mood = 1;
            }
            break;
        case 3:
            if (face->expression != 0)
            {
                face->expression--;
            }
            else
            {
                face->mood = 0;
            }
            break;
        }
        face->image = &g_5171a0[face->baseImage + face->expression];
    }
}

// FUNCTION: 0x0045c3b0
void sub_45c3b0(void)
{
    u16 i;
    u16 current;
    portrait_t *face;
    portrait_t *bob;

    if (g_474d4c > 1)
    {
        g_474d4c--;
    }
    else
    {
        g_474d4c = 2;
        for (i = 1; i <= 0x1b; i++)
        {
            bob = &g_4d5340[i];
            if (bob->slide != 0)
            {
                if (++bob->bobStep == 14)
                {
                    bob->bobStep = 0;
                }
            }
        }
        current = sub_445cc0(g_519248[g_519234].track);
        if (current >= 1 && current <= 0x1b)
        {
            face = &g_4d5340[current];
            if (++face->activeStep >= 8)
            {
                face->activeStep = 0;
            }
        }
    }
    for (i = 1; i <= 0x1b; i++)
    {
        face = &g_4d5340[i];
        switch (face->slide)
        {
        case 1:
            face->slideOffset -= 20;
            if (face->slideOffset <= 0)
            {
                face->slide = 2;
                face->slideOffset = 0;
            }
            break;
        case 3:
            face->slideOffset += 20;
            if (face->slideOffset >= 400)
            {
                face->slide = 0;
                face->slideOffset = 400;
                face->visible = 0;
                face->unk_c = 0;
            }
            break;
        }
        if (face->slide != 0)
        {
            face->x = g_4739e0[face->bobStep] + face->slideOffset + 129;
            face->y = g_4739e0[face->bobStep] + face->slideOffset + 100;
        }
    }
}

// FUNCTION: 0x0045c520
void sub_45c520(void)
{
    u16 i;
    u16 face;

    for (i = 0; i < g_519b08; i++)
    {
        face = sub_445cc0(g_519248[i].track);
        if (face >= 1 && face <= 0x15)
        {
            sub_45bfd0(g_519238[face - 1]);
        }
    }
}

// FUNCTION: 0x0045c580
void sub_45c580(void)
{
    if (g_474d50 > 1)
    {
        g_474d50--;
        return;
    }
    if (++g_474d54 >= 4)
    {
        g_474d54 = 0;
    }
    g_474d50 = 6;
}

// FUNCTION: 0x0045c5c0
void sub_45c5c0(void)
{
    u16 i;

    if (sub_444710())
    {
        for (i = 0; i < 0x15; i++)
        {
            sub_45bfd0(g_51923c[i]);
        }
    }
}

// FUNCTION: 0x0045c5f0
void sub_45c5f0(void)
{
    if (g_4734c8)
    {
        memset(g_4cd880, 0, sizeof(g_4cd880));
    }
}

// FUNCTION: 0x0045c610
void sub_45c610(void)
{
    sub_45c3b0();
    sub_45c520();
    sub_45c300();
    sub_45c580();
    sub_45c5c0();
}

// FUNCTION: 0x0045c630
void sub_45c630(void)
{
    int i;

    if (g_4734c8)
    {
        for (i = 0; i < 0x100; i++)
        {
            if (g_4cd880[i])
            {
                sub_443170(i);
            }
        }
    }
}

// FUNCTION: 0x0045c660
void sub_45c660(u16 face, u16 slot, int active)
{
    portrait_t *f;

    if (face >= 1 && face <= 0x1b)
    {
        f = &g_4d5340[face];
        if (f->slide == 0)
        {
            f->slide = 1;
            f->slideOffset = (slot * 4 + 16) * 25;
        }
        f->bobStep = slot;
        f->activeStep = 0;
        f->visible = 1;
        f->unk_c = 1;
        f->mood = active ? 2 : 3;
        if (face >= 1 && face <= 0x15)
        {
            faceAnim_t *anim = g_519238[face - 1];

            anim->state = active ? 1 : 4;
            anim->timer = 0;
        }
    }
}

// FUNCTION: 0x0045c720
void sub_45c720(u16 current)
{
    u16 i;
    mapRace_t *entrants;

    g_519234 = current;
    entrants = g_519248;
    for (i = 0; i < g_519b08; i++)
    {
        sub_45c660(sub_445cc0(entrants[i].track), i, i == current);
    }
}

// FUNCTION: 0x0045c780
void sub_45c780(u16 face)
{
    if (face >= 1 && face <= 0x1b)
    {
        g_4d5340[face].slide = 3;
        if (face >= 1 && face <= 0x15)
        {
            faceAnim_t *anim = g_519238[face - 1];

            anim->state = 7;
            anim->timer = 0;
        }
    }
}

// FUNCTION: 0x0045c7d0
void sub_45c7d0(u16 car) { sub_45c780(sub_445cc0(g_519248[car].track)); }

// FUNCTION: 0x0045c800
void sub_45c800(void)
{
    u16 i;

    g_519238 = g_levelData.anims;
    g_51923c = &g_levelData.anims[21];
    for (i = 0; i < 0x15; i++)
    {
        g_51923c[i]->state = 1;
    }
}

// FUNCTION: 0x0045c840
int sub_45c840(int group)
{
    switch (g_game->gameType)
    {
    case 4:
    case 6:
        return g_473fd0[group];
    default:
        return g_473f88[group];
    }
}

// FUNCTION: 0x0045c870
int sub_45c870(int group, int track)
{
    u8 sum = 0;
    u8 i;

    for (i = 0; i < group; i++)
    {
        sum += sub_45c840(i);
    }
    return sum + track;
}

// FUNCTION: 0x0045c8b0
int sub_45c8b0(void)
{
    u8 group;
    u8 race;

    group = g_game->unk_2974;
    if (group == 6)
    {
        return sub_404d20(g_game->unk_2978[g_game->unk_2975]);
    }
    race = sub_45c870(group, g_game->unk_2975);
    if (g_game->mode == 4 && g_game->unk_6e == 1)
    {
        if (g_473fd8[race] == 13)
        {
            return sub_404d20(54);
        }
        return sub_404d20(g_473fd8[race]);
    }
    switch (g_game->gameType)
    {
    case 0:
    case 1:
    case 2:
        return sub_404d20(g_473f90[race]);
    case 4:
    case 6:
        return sub_404d20(g_473fd8[race]);
    default:
        return 1;
    }
}

// FUNCTION: 0x0045c990
char *sub_45c990(int group)
{
    switch (g_game->gameType)
    {
    case 4:
    case 6:
        return g_473fb0[group];
    default:
        return g_473f70[group];
    }
}

// FUNCTION: 0x0045c9c0
int sub_45c9c0(character_t *player, int group, int track)
{
    u8 race = sub_45c870(group, track);

    switch (g_game->gameType)
    {
    case 0:
        return player->unk_375[race] & 3;
    case 1:
        return (player->unk_375[race] & 0x30) >> 4;
    case 2:
        return (player->unk_375[race] & 0xc) >> 2;
    default:
        return 3;
    }
}

// FUNCTION: 0x0045ca40
void sub_45ca40(character_t *player, int group, int track, int result)
{
    u8 race = sub_45c870(group, track);

    switch (g_game->gameType)
    {
    case 0:
        player->unk_375[race] &= ~3;
        player->unk_375[race] |= result;
        break;
    case 1:
        player->unk_375[race] &= ~0x30;
        player->unk_375[race] |= result << 4;
        break;
    case 2:
        player->unk_375[race] &= ~0xc;
        player->unk_375[race] |= result << 2;
        break;
    }
}

// FUNCTION: 0x0045cad0
void sub_45cad0(character_t *player)
{
    u8 first;
    u8 last;
    u8 next;
    u8 group;
    u8 track;

    if (g_game->unk_2974 < 3)
    {
        next = 4;
        last = 2;
        first = 0;
    }
    else
    {
        first = last = g_game->unk_2974;
        next = last + 2;
    }
    for (group = first; group <= last; group++)
    {
        for (track = 0; track < sub_45c840(group); track++)
        {
            if (sub_45c9c0(player, group, track) == 3)
            {
                return;
            }
        }
    }
    if (next > 6)
    {
        next = 6;
    }
    switch (g_game->gameType)
    {
    case 0:
        if (player->unk_372[0] < next)
        {
            player->unk_372[0] = next;
        }
        break;
    case 1:
        if (player->unk_372[2] < next)
        {
            player->unk_372[2] = next;
        }
        break;
    case 2:
        if (player->unk_372[1] < next)
        {
            player->unk_372[1] = next;
        }
        break;
    }
}

// FUNCTION: 0x0045cbe0
int sub_45cbe0(character_t *player)
{
    switch (g_game->gameType)
    {
    case 0:
        return player->unk_372[0];
    case 1:
        return player->unk_372[2];
    case 2:
        return player->unk_372[1];
    default:
        return 6;
    }
}

// FUNCTION: 0x0045cc20
s32 sub_45cc20(int group, int track)
{
    u8 race = sub_45c870(group, track);
    u8 name = sub_404d20(g_473f90[race]);

    return g_46c5e0[name].unk_8[2];
}

// FUNCTION: 0x0045cc50
void sub_45cc50(void)
{
    character_t *player = &g_game->characters[g_game->unk_2977];
    int count = sub_45c840(g_game->unk_2974);
    int i;

    for (i = 0; i < count; i++)
    {
        sub_45ca40(player, g_game->unk_2974, i, 3);
    }
}

// FUNCTION: 0x0045ccb0
int sub_45ccb0(int i) { return g_473ff8[i]; }

// FUNCTION: 0x0045ccc0
s32 sub_45ccc0(void) { return g_47546c; }

// FUNCTION: 0x0045ccd0
u32 sub_45ccd0(void) { return g_475468->FrameNum; }

// FUNCTION: 0x0045cce0
void sub_45cce0(void)
{
    if (g_47546c)
    {
        SmackClose(g_475468);
        g_47546c = 0;
    }
    g_475474 = -1;
}

// FUNCTION: 0x0045cd10
int sub_45cd10(void)
{
    int paletteChanged = 0;
    char message[0x34];

    SmackSoundCheck();
    if (g_4cd878)
    {
        return 0;
    }
    if (SmackWait(g_475468))
    {
        return 0;
    }
    if (g_475470 && g_475468->NewPalette)
    {
        PALETTEENTRY *entry;
        u8 *rgb;
        int i;

        g_47563c++;
        rgb = g_475468->Palette;
        entry = (PALETTEENTRY *)g_levelData.palette;
        for (i = 0; i < 0xff; i++)
        {
            entry[i].peRed = rgb[2];
            entry[i].peGreen = rgb[1];
            entry[i].peBlue = rgb[0];
            rgb += 3;
        }
        paletteChanged = 1;
    }
    SmackDoFrame(g_475468);
    if (g_4734c8 && g_475474 != -1)
    {
        sub_443170(g_475474);
    }
    if (g_475468->Frames - g_475468->FrameNum == 1)
    {
        g_475474 = -1;
        g_47546c = 0;
        sprintf(message, "finished stream changed palettes %d\n", g_47563c);
        SmackClose(g_475468);
        return paletteChanged;
    }
    if (!g_4cd878)
    {
        SmackNextFrame(g_475468);
        if (g_475468->FrameNum == g_4cd87c)
        {
            g_4cd878 = 1;
        }
    }
    return paletteChanged;
}

// FUNCTION: 0x0045ce60
void sub_45ce60(int stream)
{
    char path[0x800];
    image_t *rect;

    if (stream >= 0 && stream < sizeof(g_475478) / sizeof(g_475478[0]) && g_475478[stream])
    {
        if (stream == 0x70 || stream == 0x6e)
        {
            sub_4133f0(path, 0);
        }
        else
        {
            sub_4133f0(0, path);
        }
        strcat(path, g_475478[stream]);
        g_475468 = SmackOpen(path, 0xfe000, 0);
        if (g_475468 == 0)
        {
            g_47546c = 0;
        }
        else
        {
            if (stream >= 0x6e)
            {
                g_475474 = -1;
                if (g_4cd874)
                {
                    if (stream == 0x6e)
                    {
                        g_4cd878 = 1;
                    }
                }
                else
                {
                    g_47546c = 0;
                    return;
                }
            }
            else
            {
                if (stream == 100)
                {
                    rect = &g_levelData.images[g_levelData.groups->first[11] + 1];
                }
                else
                {
                    rect = &g_levelData.images[g_levelData.groups->first[23]];
                }
                g_4cd878 = 0;
                rect->size.w = g_475468->Width;
                rect->size.h = g_475468->Height;
                SmackToBuffer(g_475468, rect->u, rect->v, 0x100, 0x100,
                              g_levelData.pages[rect->flags.all & 0xff], 0);
                g_475474 = rect->flags.all & 0xff;
            }
            g_47546c = 1;
            g_4cd87c = 0;
        }
        g_47563c = 0;
    }
}

// FUNCTION: 0x0045d000
void sub_45d000(phrase_t *phrase)
{
    if (g_4cd874)
    {
        if (phrase->firstFrame)
        {
            SmackGoto(g_475468, phrase->firstFrame - 10);
        }
        else
        {
            SmackGoto(g_475468, phrase->firstFrame);
        }
        g_4cd87c = phrase->lastFrame - 10;
        g_4cd878 = 0;
    }
}

// FUNCTION: 0x0045d050
s32 sub_45d050(void) { return g_4cd878; }

// FUNCTION: 0x0045d060
int sub_45d060(void *directSound)
{
    if (directSound)
    {
        g_4cd874 = 1;
        return SmackSoundUseDirectSound(directSound);
    }
    g_4cd874 = 0;
    return 1;
}

// FUNCTION: 0x0045d090
void sub_45d090(void)
{
    int i;

    sub_43c700(0xa0, 0x78);
    g_4cd870 = 0;
    sub_4557c0(5, 3);
    sub_4323f0(&g_menuPage.netname.unk_48, &g_51763c, -32, 48, 56, 24);
    sub_4323f0(&g_menuPage.netname.unk_88, &g_51763c, 32, 48, 56, 24);
    sub_4323f0(&g_menuPage.netname.unk_c8, &g_51763c, 0, -8, 100, 16);
    sub_4323f0(&g_menuPage.netname.unk_108, &g_51763c, 0, 12, 100, 16);
    sub_432320(&g_menuPage.netname.unk_c8, (g_591e3c & 1) ? 0x80 : 0x40);
    sub_432320(&g_menuPage.netname.unk_108, (g_591e3c & 2) ? 0x80 : 0x40);
    sub_40cd30(&g_menuPage.common.unk_0, &g_517650, 1, 1, -160, -44, 320, 32);
    sub_40cd30(&g_menuPage.netname.unk_24, &g_517650, 1, 1, -160, -20, 320, 40);
    g_menuPage.netname.unk_148 = 0;
    sub_458210(&g_menuPage.netname.unk_14c, 2, 12, 0, 320, 0, 1);
    sub_41d3b0(9, 0);
    sub_455190("NETWORK", 21, 0);
    sub_431c70();
    g_menuPage.netname.unk_14a = 0;
    for (i = 1; i >= 0; i--)
    {
        if (g_591e3c & (1 << i))
        {
            g_menuPage.netname.unk_14a = i;
        }
    }
}
