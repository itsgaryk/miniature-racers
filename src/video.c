/* Smacker video playback, character portraits and race results. */
#include <stdio.h>
#include "video.h"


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
        anim->frame++;
        if (anim->cycle[0].frames <= anim->frame) {
            u16 min = anim->cycle[0].minPause;
            u16 max = anim->cycle[0].maxPause;

            if (min == max) {
                anim->frame = 0;
                anim->timer = anim->cycle[0].delay;
            } else {
                anim->state = 3;
                anim->frame = 0;
                anim->timer = min + sub_409b00() % (max - min);
            }
        } else {
            anim->timer = anim->cycle[0].delay;
        }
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
        anim->frame++;
        if (anim->cycle[1].frames <= anim->frame) {
            u16 min = anim->cycle[1].minPause;
            u16 max = anim->cycle[1].maxPause;

            if (min == max) {
                anim->frame = 0;
                anim->timer = anim->cycle[1].delay;
            } else {
                anim->state = 6;
                anim->frame = 0;
                anim->timer = min + sub_409b00() % (max - min);
            }
        } else {
            anim->timer = anim->cycle[1].delay;
        }
        sub_45bf30(anim, anim->cycle[0].frames + anim->frame);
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

/* FUNCTION: 0x0045c840 */
int sub_45c840(int group)
{
    switch (g_473580->gameMode) {
    case 4:
    case 6:
        return g_473fd0[group];
    default:
        return g_473f88[group];
    }
}

/* FUNCTION: 0x0045c870 */
int sub_45c870(int group, int track)
{
    u8 sum = 0;
    u8 i;

    for (i = 0; i < group; i++)
        sum += sub_45c840(i);
    return sum + track;
}

/* FUNCTION: 0x0045c8b0 */
int sub_45c8b0(void)
{
    u8 group;
    u8 race;

    group = g_473580->group;
    if (group == 6)
        return sub_404d20(g_473580->unk2978[g_473580->track]);
    race = sub_45c870(group, g_473580->track);
    if (g_473580->unk6D == 4 && g_473580->unk6E == 1) {
        if (g_473fd8[race] == 13)
            return sub_404d20(54);
        return sub_404d20(g_473fd8[race]);
    }
    switch (g_473580->gameMode) {
    case 0:
        return sub_404d20(g_473f90[race]);
    case 4:
        return sub_404d20(g_473fd8[race]);
    case 6:
        return sub_404d20(g_473fd8[race]);
    default:
        return 1;
    }
}

/* FUNCTION: 0x0045c990 */
s32 sub_45c990(int group)
{
    switch (g_473580->gameMode) {
    case 4:
    case 6:
        return g_473fb0[group];
    default:
        return g_473f70[group];
    }
}

/* FUNCTION: 0x0045c9c0 */
int sub_45c9c0(Player *player, int group, int track)
{
    u8 race = sub_45c870(group, track);

    switch (g_473580->gameMode) {
    case 0:
        return player->results[race] & 3;
    case 1:
        return (player->results[race] & 0x30) >> 4;
    case 2:
        return (player->results[race] & 0xc) >> 2;
    default:
        return 3;
    }
}

/* FUNCTION: 0x0045ca40 */
void sub_45ca40(Player *player, int group, int track, u8 result)
{
    u8 race = sub_45c870(group, track);

    switch (g_473580->gameMode) {
    case 0:
        player->results[race] &= ~3;
        player->results[race] |= result;
        break;
    case 1:
        player->results[race] &= ~0x30;
        player->results[race] |= result << 4;
        break;
    case 2:
        player->results[race] &= ~0xc;
        player->results[race] |= result << 2;
        break;
    }
}

/* FUNCTION: 0x0045cad0 */
void sub_45cad0(Player *player)
{
    u8 first;
    u8 last;
    u8 next;
    u8 group;
    u8 track;

    if (g_473580->group < 3) {
        next = 4;
        last = 2;
        first = 0;
    } else {
        first = last = g_473580->group;
        next = last + 2;
    }
    for (group = first; group <= last; group++) {
        for (track = 0; track < sub_45c840(group); track++) {
            if (sub_45c9c0(player, group, track) == 3)
                return;
        }
    }
    if (next > 6)
        next = 6;
    switch (g_473580->gameMode) {
    case 0:
        if (player->progress0 < next)
            player->progress0 = next;
        break;
    case 1:
        if (player->progress1 < next)
            player->progress1 = next;
        break;
    case 2:
        if (player->progress2 < next)
            player->progress2 = next;
        break;
    }
}

/* FUNCTION: 0x0045cbe0 */
int sub_45cbe0(Player *player)
{
    switch (g_473580->gameMode) {
    case 0:
        return player->progress0;
    case 1:
        return player->progress1;
    case 2:
        return player->progress2;
    default:
        return 6;
    }
}

/* FUNCTION: 0x0045cc20 */
s32 sub_45cc20(int group, int track)
{
    u8 race = sub_45c870(group, track);
    u8 name = sub_404d20(g_473f90[race]);

    return g_46c5f0[name].unk0;
}

/* FUNCTION: 0x0045cc50 */
void sub_45cc50(void)
{
    Player *player = &g_473580->players[g_473580->playerIndex].player;
    int count = sub_45c840(g_473580->group);
    int i;

    for (i = 0; i < count; i++)
        sub_45ca40(player, g_473580->group, i, 3);
}

/* FUNCTION: 0x0045ccb0 */
int sub_45ccb0(int i)
{
    return g_473ff8[i];
}

/* FUNCTION: 0x0045ccc0 */
s32 sub_45ccc0(void)
{
    return g_47546c;
}

/* FUNCTION: 0x0045ccd0 */
u32 sub_45ccd0(void)
{
    return g_475468->FrameNum;
}

/* FUNCTION: 0x0045cce0 */
void sub_45cce0(void)
{
    if (g_47546c) {
        SmackClose(g_475468);
        g_47546c = 0;
    }
    g_475474 = -1;
}

/* FUNCTION: 0x0045cd10 */
int sub_45cd10(void)
{
    int paletteChanged = 0;
    char message[0x34];

    SmackSoundCheck();
    if (g_4cd878)
        return 0;
    if (SmackWait(g_475468))
        return 0;
    if (g_475470 && g_475468->NewPalette) {
        u8 *rgb = g_475468->Palette;
        u8 *entry = (u8 *)g_5940e8;
        int i;

        g_47563c++;
        for (i = 0; i < 0xff; i++) {
            entry[0] = rgb[2];
            entry[1] = rgb[1];
            entry[2] = rgb[0];
            rgb += 3;
            entry += 4;
        }
        paletteChanged = 1;
    }
    SmackDoFrame(g_475468);
    if (g_4734c8 && g_475474 != -1)
        sub_443170(g_475474);
    if (g_475468->Frames - g_475468->FrameNum == 1) {
        g_475474 = -1;
        g_47546c = 0;
        sprintf(message, "finished stream changed palettes %d\n", g_47563c);
        SmackClose(g_475468);
        return paletteChanged;
    }
    if (!g_4cd878) {
        SmackNextFrame(g_475468);
        if (g_475468->FrameNum == g_4cd87c)
            g_4cd878 = 1;
    }
    return paletteChanged;
}

/* FUNCTION: 0x0045d000 */
void sub_45d000(s32 *phrase)
{
    if (g_4cd874) {
        if (phrase[0])
            SmackGoto(g_475468, phrase[0] - 10);
        else
            SmackGoto(g_475468, phrase[0]);
        g_4cd87c = phrase[1] - 10;
        g_4cd878 = 0;
    }
}

/* FUNCTION: 0x0045d050 */
s32 sub_45d050(void)
{
    return g_4cd878;
}

/* FUNCTION: 0x0045d060 */
int sub_45d060(void *directSound)
{
    if (directSound) {
        g_4cd874 = 1;
        return SmackSoundUseDirectSound(directSound);
    }
    g_4cd874 = 0;
    return 1;
}
