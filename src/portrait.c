/* Character portraits: the animated driver faces shown on screen. */
#include <string.h>
#include "portrait.h"

/* FUNCTION: 0x0045bee0 */
void sub_45bee0(u32 *out)
{
    u32 value = 0;
    int phase = g_592e00;

    if (phase >= 3 && phase <= 4)
        value = g_50d2a4 & 0xff;
    out[0] = value;
    if (g_516840 != -1)
        out[1] = (g_4cdcb0[g_516840].y << 16) | g_521132;
}

/* FUNCTION: 0x0045bf30 */
void sub_45bf30(FaceAnim *anim, int frame)
{
    Sprite *sprite;
    u8 *src;
    u8 *dst;
    int row;

    sprite = &g_5934e4[anim->sprite];
    src = (u8 *)anim->offsets + (anim->offsets[frame] & ~3) + 8;
    dst = g_5930e4[sprite->page & 0xff] + (sprite->y << 8) + sprite->x;
    g_4cd880[sprite->page & 0xff] = 1;
    for (row = 0; row < sprite->h; row++) {
        memcpy(dst, src, sprite->w);
        dst += 0x100;
        src += sprite->w;
    }
}

static __inline int RandomPause(u16 min, u16 max)
{
    return min + sub_409b00() % (max - min);
}

/* Advance one frame of a portrait cycle; at its end, wait a random pause. */
static __inline void StepCycle(FaceAnim *anim, int which, s16 pauseState)
{
    FaceCycle *cycle = &anim->cycle[which];

    anim->frame++;
    if (anim->frame >= cycle->frames) {
        if (cycle->minPause == cycle->maxPause) {
            anim->timer = cycle->delay;
            anim->frame = 0;
        } else {
            anim->timer = RandomPause(cycle->minPause, cycle->maxPause);
            anim->state = pauseState;
            anim->frame = 0;
        }
    } else {
        anim->timer = cycle->delay;
    }
}

/* Index of a frame of the second cycle: its frames follow the first cycle's. */
static __inline int FrameIndex(int first, int frame)
{
    return first + frame;
}

/* FUNCTION: 0x0045bfd0 */
void sub_45bfd0(FaceAnim *anim)
{
    if (anim->timer > 1) {
        anim->timer--;
        return;
    }
    switch (anim->state) {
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

/* FUNCTION: 0x0045c1b0 */
void sub_45c1b0(u8 character)
{
    u16 face;
    FaceAnim *anim;

    face = sub_445cc0(character);
    anim = g_519238[face - 1];
    g_4d5340[face].mood = 2;
    if (face >= 1 && face <= 0x15) {
        anim->state = 1;
        anim->timer = 0;
    }
}

/* FUNCTION: 0x0045c200 */
void sub_45c200(u8 character)
{
    u16 face;
    FaceAnim *anim;

    face = sub_445cc0(character);
    anim = g_519238[face - 1];
    g_4d5340[face].mood = 3;
    if (face >= 1 && face <= 0x15) {
        anim->state = 4;
        anim->timer = 0;
    }
}

/* FUNCTION: 0x0045c250 */
void sub_45c250(u16 current)
{
    sub_45c200(g_519258[g_519234].character);
    g_4d5340[sub_445cc0(g_519258[g_519234].character)].activeStep = 0;
    sub_45c1b0(g_519258[current].character);
    g_4d5340[sub_445cc0(g_519258[current].character)].activeStep = 0;
    g_519234 = current;
}

/* FUNCTION: 0x0045c300 */
void sub_45c300(void)
{
    u16 i;
    Face *face;

    if (g_474d48 > 0) {
        g_474d48--;
        return;
    }
    g_474d48 = 1;
    for (i = 0; i < 0x1c; i++) {
        face = &g_4d5340[i];
        switch (face->mood) {
        case 2:
            if (face->expression < 5)
                face->expression++;
            else
                face->mood = 1;
            break;
        case 3:
            if (face->expression != 0)
                face->expression--;
            else
                face->mood = 0;
            break;
        }
        face->image = &g_5171a0[face->baseImage + face->expression];
    }
}

/* FUNCTION: 0x0045c3b0 */
void sub_45c3b0(void)
{
    u16 i;
    u16 current;
    Face *face;
    Face *bob;

    if (g_474d4c > 1) {
        g_474d4c--;
    } else {
        g_474d4c = 2;
        for (i = 1; i <= 0x1b; i++) {
            bob = &g_4d5340[i];
            if (bob->slide != 0) {
                if (++bob->bobStep == 14)
                    bob->bobStep = 0;
            }
        }
        current = sub_445cc0(g_519258[g_519234].character);
        if (current >= 1 && current <= 0x1b) {
            face = &g_4d5340[current];
            if (++face->activeStep >= 8)
                face->activeStep = 0;
        }
    }
    for (i = 1; i <= 0x1b; i++) {
        face = &g_4d5340[i];
        switch (face->slide) {
        case 1:
            face->slideOffset -= 20;
            if (face->slideOffset <= 0) {
                face->slide = 2;
                face->slideOffset = 0;
            }
            break;
        case 3:
            face->slideOffset += 20;
            if (face->slideOffset >= 400) {
                face->slide = 0;
                face->slideOffset = 400;
                face->visible = 0;
                face->unkC = 0;
            }
            break;
        }
        if (face->slide != 0) {
            face->x = g_4739e0[face->bobStep] + face->slideOffset + 129;
            face->y = g_4739e0[face->bobStep] + face->slideOffset + 100;
        }
    }
}

/* FUNCTION: 0x0045c520 */
void sub_45c520(void)
{
    u16 i;
    u16 face;

    for (i = 0; i < g_519b08; i++) {
        face = sub_445cc0(g_519258[i].character);
        if (face >= 1 && face <= 0x15)
            sub_45bfd0(g_519238[face - 1]);
    }
}

/* FUNCTION: 0x0045c580 */
void sub_45c580(void)
{
    if (g_474d50 > 1) {
        g_474d50--;
        return;
    }
    if (++g_474d54 >= 4)
        g_474d54 = 0;
    g_474d50 = 6;
}

/* FUNCTION: 0x0045c5c0 */
void sub_45c5c0(void)
{
    u16 i;

    if (sub_444710()) {
        for (i = 0; i < 0x15; i++)
            sub_45bfd0(g_51923c[i]);
    }
}

/* FUNCTION: 0x0045c5f0 */
void sub_45c5f0(void)
{
    if (g_4734c8)
        memset(g_4cd880, 0, sizeof(g_4cd880));
}

/* FUNCTION: 0x0045c610 */
void sub_45c610(void)
{
    sub_45c3b0();
    sub_45c520();
    sub_45c300();
    sub_45c580();
    sub_45c5c0();
}

/* FUNCTION: 0x0045c630 */
void sub_45c630(void)
{
    int i;

    if (g_4734c8) {
        for (i = 0; i < 0x100; i++) {
            if (g_4cd880[i])
                sub_443170(i);
        }
    }
}

/* FUNCTION: 0x0045c660 */
void sub_45c660(u16 face, u16 slot, int active)
{
    Face *f;

    if (face >= 1 && face <= 0x1b) {
        f = &g_4d5340[face];
        if (f->slide == 0) {
            f->slide = 1;
            f->slideOffset = (slot * 4 + 16) * 25;
        }
        f->bobStep = slot;
        f->activeStep = 0;
        f->visible = 1;
        f->unkC = 1;
        f->mood = active ? 2 : 3;
        if (face >= 1 && face <= 0x15) {
            FaceAnim *anim = g_519238[face - 1];

            anim->state = active ? 1 : 4;
            anim->timer = 0;
        }
    }
}

/* FUNCTION: 0x0045c720 */
void sub_45c720(u16 current)
{
    u16 i;

    g_519234 = current;
    for (i = 0; i < g_519b08; i++)
        sub_45c660(sub_445cc0(g_519258[i].character), i, i == current);
}

/* FUNCTION: 0x0045c780 */
void sub_45c780(u16 face)
{
    if (face >= 1 && face <= 0x1b) {
        g_4d5340[face].slide = 3;
        if (face >= 1 && face <= 0x15) {
            FaceAnim *anim = g_519238[face - 1];

            anim->state = 7;
            anim->timer = 0;
        }
    }
}

/* FUNCTION: 0x0045c7d0 */
void sub_45c7d0(u16 car)
{
    sub_45c780(sub_445cc0(g_519258[car].character));
}

/* FUNCTION: 0x0045c800 */
void sub_45c800(void)
{
    u16 i;

    g_519238 = g_594100;
    g_51923c = g_594154;
    for (i = 0; i < 0x15; i++)
        g_51923c[i]->state = 1;
}
