/* overlay.c -- cars drawn from recorded or received state */

#include <stddef.h>

#include "racecars.h"
#include "gamemath.h"
#include "menumodel.h"
#include "netgame.h"
#include "overlay.h"
#include "racehud.h"
#include "shot.h"
#include "music.h"
#include "sound.h"
#include "video.h"
#include "draw2d.h"
#include "racesetup.h"
#include "spritesize.h"

// GLOBAL: 0x00473190
SVECTOR g_473190 = { 0, 0, 0, 0 };

// GLOBAL: 0x004cd300
SVECTOR g_4cd300;
// GLOBAL: 0x004cd308
VECTOR g_4cd308;
// GLOBAL: 0x004cd318
VECTOR g_4cd318;
// GLOBAL: 0x004cd338
SVECTOR g_4cd338;
// GLOBAL: 0x00543ae0
overlay_t g_543ae0[MAX_CARS];

// GLOBAL: 0x004cd328
SVECTOR g_4cd328;

static __inline int ClampDigit(int value)
{
    if (value < 0)
    {
        value = 0;
    }
    else if (value > 9)
    {
        value = 9;
    }
    return value;
}

/* start, run and stop the effects of the weapon that each car's state says it has */
// FUNCTION: 0x00453460
void sub_453460(void)
{
    VECTOR pos;
    color_t colour = {0x40, 0x40, 0x40};
    overlay_t *overlay;
    int i;
    int j;
    s16 id;
    int height;
    int life;
    s16 frame;

    if (g_race.unk_454 != NULL)
    {
        g_race.unk_454->u.gfx = &g_levelData.images[g_levelData.marks->unk_c
                + ClampDigit(g_543ae0[g_592df8].state.lapsLeft) + 46];
    }
    for (i = 0; i < g_race.carCount; i++)
    {
        if (g_543ae0[i].unk_84 != 0)
        {
            g_543ae0[i].unk_84--;
        }
        overlay = &g_543ae0[i];
        sub_452f90(overlay);
        if (g_543ae0[i].lastWeapon != g_543ae0[i].state.weapon)
        {
            /* put away what the last weapon used */
            if (g_543ae0[i].lastWeapon != 0)
            {
                switch (g_543ae0[i].lastWeapon)
                {
                case 1:
                case 2:
                    sub_408f00(g_543ae0[i].effect.single.sprite);
                    break;
                case 3:
                    for (j = 0; j < g_543ae0[i].partCount; j++)
                    {
                        if (g_543ae0[i].effect.parts[j] != NULL)
                        {
                            sub_44b8d0(g_543ae0[i].effect.parts[j]);
                            g_543ae0[i].effect.parts[j] = NULL;
                        }
                    }
                    g_543ae0[i].partCount = 0;
                    break;
                case 4:
                    sub_41b800(g_543ae0[i].unk_f2);
                    break;
                case 5:
                    sub_408f00(g_543ae0[i].u.sprite);
                    if (g_543ae0[i].sound != -1)
                    {
                        sub_41d350(g_543ae0[i].sound, i);
                        g_543ae0[i].sound = -1;
                    }
                    break;
                case 6:
                    sub_408f00(g_543ae0[i].u.sprite);
                    if (g_543ae0[i].sound != -1)
                    {
                        sub_41d350(g_543ae0[i].sound, i);
                        g_543ae0[i].sound = -1;
                    }
                    break;
                case 7:
                    if (g_543ae0[i].sound != -1)
                    {
                        sub_41d350(g_543ae0[i].sound, i);
                        g_543ae0[i].sound = -1;
                    }
                    break;
                case 8:
                    sub_408f00(g_543ae0[i].u.sprite);
                    sub_408f00(g_543ae0[i].unk_f8);
                    break;
                case 9:
                    if (g_543ae0[i].sound != -1)
                    {
                        sub_41d350(g_543ae0[i].sound, i);
                        g_543ae0[i].sound = -1;
                    }
                    break;
                case 10:
                    sub_41d350(g_543ae0[i].effect.single.sound, i);
                    sub_408f00(g_543ae0[i].effect.single.sprite);
                    break;
                }
            }
            /* set the new one up */
            switch (g_543ae0[i].state.weapon)
            {
            case 1:
            case 2:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].effect.single.sprite = NULL;
                g_543ae0[i].effect.single.size = 40;
                id = g_levelData.marks->unk_4 + 2;
                g_543ae0[i].effect.single.sprite = sub_408630(id, &pos, &g_473190, 40, 40,
                        &colour, 1, 1, 4);
                if (g_543ae0[i].state.weapon == 1)
                {
                    g_543ae0[i].effect.single.timer = 60;
                    g_543ae0[i].effect.single.unk_a = 1;
                }
                else
                {
                    g_543ae0[i].effect.single.sprite->unk_96 = g_543ae0[i].sprite->unk_96;
                    g_543ae0[i].effect.single.timer = 30;
                    g_543ae0[i].effect.single.unk_a = 2;
                }
                break;
            case 3:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].partCount = 0;
                g_543ae0[i].partTimer = 0;
                g_543ae0[i].partDelay = 0;
                g_543ae0[i].partHeight = 200;
                for (j = 0; j < EFFECT_PARTS; j++)
                {
                    g_543ae0[i].effect.parts[j] = NULL;
                }
                sub_41d070(41, i, 0, 0x80, &pos);
                break;
            case 4:
                g_543ae0[i].u.timer = 600;
                g_543ae0[i].unk_f2 = sub_41c380(0, (SVECTOR *)&g_543ae0[i].state.position,
                        &g_543ae0[i].state.rotation, 0, 0, 1);
                break;
            case 5:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].sound = sub_41d140(0, 38, i, 0, 0x80, &pos);
                g_543ae0[i].volume = 0x1e00;
                id = g_levelData.marks->unk_4 + 20;
                g_543ae0[i].u.sprite = sub_408630(id, &pos, &g_473190, 20, 20, &colour,
                        0, 1, 1);
                g_543ae0[i].unk_104 = 0;
                break;
            case 6:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].sound = sub_41d140(0, 32, i, 0, 0x80, &pos);
                g_543ae0[i].volume = 0x3f80;
                id = g_levelData.marks->unk_4 + 12;
                g_543ae0[i].u.sprite = sub_408630(id, &pos, &g_473190, 100, 100, &colour,
                        1, 1, 0);
                g_543ae0[i].unk_f2 = 0;
                g_543ae0[i].unk_86 = 0;
                g_543ae0[i].unk_84 = 0;
                break;
            case 7:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].sound = sub_41d140(0, 33, i, 0, 0x80, &pos);
                g_543ae0[i].volume = 0x3f80;
                g_543ae0[i].unk_f0 = 180;
                g_543ae0[i].unk_f2 = 0;
                break;
            case 8:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                id = g_levelData.marks->unk_4 + 28;
                g_543ae0[i].u.sprite = sub_408630(id, &pos, &g_473190, 20, 20, &colour,
                        0, 1, 0);
                id = g_levelData.marks->unk_4 + 29;
                g_543ae0[i].unk_f8 = sub_408630(id, &pos, &g_473190, 60, 60, &colour,
                        0, 1, 0);
                break;
            case 9:
                /* BUG: pos is not set; it holds what the last car left in it */
                g_543ae0[i].sound = sub_41d140(0, 42, i, 0, 30, &pos);
                g_543ae0[i].volume = 0x2300;
                break;
            case 10:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].effect.single.unk_c = g_race.unk_368;
                g_543ae0[i].effect.single.sound = sub_41d140(0, 60, i, 0, 100, &pos);
                id = g_levelData.marks->unk_44;
                g_543ae0[i].effect.single.timer = 100;
                g_543ae0[i].effect.single.sprite = sub_408630(id, &pos, &g_473190, 100, 100,
                        &colour, 1, 1, 4);
                g_543ae0[i].effect.single.sprite->unk_96 = -100;
                g_543ae0[i].effect.single.angle = 0;
                g_543ae0[i].effect.single.unk_a = 60;
                g_543ae0[i].effect.single.tick = 0;
                g_543ae0[i].effect.single.frame = 0;
                break;
            case 11:
                sub_427930();
                sub_45f300(0);
                sub_45f020();
                sub_45ce60(0x70);
                break;
            }
            g_543ae0[i].lastWeapon = g_543ae0[i].state.weapon;
        }
        else
        {
            switch (g_543ae0[i].state.weapon)
            {
            case 1:
            case 2:
                if (--g_543ae0[i].effect.single.timer > 2)
                {
                    g_543ae0[i].effect.single.size += (150 - g_543ae0[i].effect.single.size) / 10;
                    g_543ae0[i].effect.single.sprite->position.vz
                            -= g_543ae0[i].effect.single.unk_a * 4;
                    sub_408e80(g_543ae0[i].effect.single.sprite, g_543ae0[i].effect.single.size,
                            g_543ae0[i].effect.single.size);
                }
                break;
            case 3:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                if (g_543ae0[i].partCount < EFFECT_PARTS && !(overlay->state.flags & OVERLAY_DRAW)
                        && ++g_543ae0[i].partDelay == 1)
                {
                    height = g_543ae0[i].ground.sheet->depthBias;
                    if (g_543ae0[i].ground.sheet->unk_c0 != 0
                            || (overlay->state.flags & OVERLAY_NO_FALL))
                    {
                        height -= 30;
                    }
                    g_543ae0[i].effect.parts[g_543ae0[i].partCount]
                            = sub_44dd10(&pos, g_543ae0[i].partHeight, height);
                    g_543ae0[i].partCount++;
                    g_543ae0[i].partDelay = 0;
                }
                if (++g_543ae0[i].partTimer == 48)
                {
                    sub_44c9f0(&pos, &colour);
                    for (j = 0; j < g_543ae0[i].partCount; j++)
                    {
                        if (g_543ae0[i].effect.parts[j] != NULL)
                        {
                            sub_44b8d0(g_543ae0[i].effect.parts[j]);
                            g_543ae0[i].effect.parts[j] = NULL;
                        }
                    }
                    g_543ae0[i].partCount = 0;
                }
                else if (g_543ae0[i].partTimer > 10)
                {
                    g_543ae0[i].partHeight -= 6;
                    life = g_543ae0[i].partHeight;
                    if (life < 30)
                    {
                        life = 30;
                    }
                    for (j = 0; j < g_543ae0[i].partCount; j++)
                    {
                        if (g_543ae0[i].effect.parts[j] != NULL)
                        {
                            g_543ae0[i].effect.parts[j]->u.debris.unk_54 = life;
                        }
                    }
                }
                break;
            case 4:
                sub_452bb0(overlay);
                break;
            case 5:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                sub_452d10(overlay);
                /* BUG: passes the address of the volume, not the volume */
                sub_41d250(g_543ae0[i].sound, i, &pos, (s32)&g_543ae0[i].volume);
                break;
            case 6:
                pos.vx = g_543ae0[i].u.sprite->position.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].u.sprite->position.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].u.sprite->position.vz = g_543ae0[i].state.position.z;
                g_543ae0[i].u.sprite->rotation.vz += 100;
                g_543ae0[i].u.sprite->unk_96 = sub_454540(overlay);
                if (++g_543ae0[i].unk_f2 == 16)
                {
                    g_543ae0[i].unk_f2 = 0;
                }
                sub_408cd0(g_543ae0[i].u.sprite, g_543ae0[i].unk_f2 / 2 + g_levelData.marks->unk_4 + 12);
                g_543ae0[i].u.sprite->visible = overlay->state.flags & 0x80;
                if (g_543ae0[i].unk_84 == 0)
                {
                    sub_44c6f0(&pos, g_543ae0[i].sprite->unk_96, g_543ae0[i].unk_86, 120);
                    g_543ae0[i].unk_86 += 700;
                    g_543ae0[i].unk_84 = 4;
                }
                /* BUG: passes the address of the volume, not the volume */
                sub_41d250(g_543ae0[i].sound, i, &pos, (s32)&g_543ae0[i].volume);
                break;
            case 7:
                g_543ae0[i].unk_f0--;
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                if (g_543ae0[i].unk_f0 > 30)
                {
                    g_543ae0[i].unk_f2 += g_543ae0[i].state.unk_3c;
                    if (g_543ae0[i].unk_f2 > 8000)
                    {
                        g_543ae0[i].unk_f2 = 0;
                        sub_44dee0(&pos, i, g_543ae0[i].sprite->unk_96, g_543ae0[i].state.unk_22,
                                g_543ae0[i].unk_f0 > 100 ? 20 : g_543ae0[i].unk_f0 / 5);
                    }
                }
                /* BUG: passes the address of the volume, not the volume */
                sub_41d250(g_543ae0[i].sound, i, &pos, (s32)&g_543ae0[i].volume);
                break;
            case 8:
                sub_452dc0(overlay);
                break;
            case 9:
                pos.vx = g_543ae0[i].state.position.x;
                pos.vy = g_543ae0[i].state.position.y;
                pos.vz = g_543ae0[i].state.position.z;
                /* BUG: passes the address of the volume, not the volume */
                sub_41d250(g_543ae0[i].sound, i, &pos, (s32)&g_543ae0[i].volume);
                break;
            case 10:
                if (--g_543ae0[i].effect.single.unk_a > 0)
                {
                    frame = g_543ae0[i].effect.single.frame;
                    if (++g_543ae0[i].effect.single.tick == 2)
                    {
                        g_543ae0[i].effect.single.tick = 0;
                        if (++frame == 8)
                        {
                            frame = 0;
                        }
                    }
                    g_543ae0[i].effect.single.frame = frame;
                    sub_408cd0(g_543ae0[i].effect.single.sprite, g_levelData.marks->unk_44 + frame);
                    g_543ae0[i].effect.single.timer
                            = Sin(g_543ae0[i].effect.single.unk_a * 34) / -40 + 170;
                    sub_408e80(g_543ae0[i].effect.single.sprite, g_543ae0[i].effect.single.timer,
                            g_543ae0[i].effect.single.timer);
                    g_543ae0[i].effect.single.sprite->rotation.vz = g_543ae0[i].effect.single.angle;
                    g_543ae0[i].effect.single.angle += 200;
                }
                break;
            }
        }
    }
}

/* draw every car that has state this frame */
// FUNCTION: 0x00453ef0
void sub_453ef0(MATRIX *camera)
{
    overlay_t *overlay;
    SVECTOR position;
    int i;
    int depth;
    int slot;

    for (i = 0; i < g_race.carCount; i++)
    {
        overlay = &g_543ae0[i];
        if (g_game->unk_6e == 1)
        {
            sub_454400(overlay, camera);
        }
        if (overlay->state.flags & OVERLAY_DRAW)
        {
            depth = sub_454540(overlay);
            if (g_4734c8 == 0 && (overlay->state.flags & OVERLAY_FRONT))
            {
                sub_41c670(overlay->frontSlot, 1);
                sub_41c670(overlay->slot, 0);
                slot = overlay->frontSlot;
            }
            else
            {
                sub_41c670(overlay->frontSlot, 0);
                sub_41c670(overlay->slot, 1);
                slot = overlay->slot;
            }
            /* the state has no room for the padding word, so only the first three are copied */
            *(shortVec_t *)&position = overlay->state.position;
            position.vz -= overlay->state.height / 256;
            if (overlay->state.sheet != -1)
            {
                g_4cdcb0[slot].owner = &g_sheetPool[overlay->state.sheet];
            }
            else
            {
                g_4cdcb0[slot].owner = 0;
            }
            sub_41c850(slot, &position, (SVECTOR *)&overlay->state.rotation);
            MulMatrix0(&g_4cdcb0[slot].local, (MATRIX *)overlay->state.matrix,
                       &g_4cdcb0[slot].local);
            g_4cdcb0[slot].unk_54 = depth;
            sub_4545e0(overlay);
        }
        else
        {
            sub_41c670(overlay->frontSlot, 0);
            sub_41c670(overlay->slot, 0);
            overlay->sprite->visible = 0;
        }
    }
}

/* take this frame's state for every car and find the ground under it */
// FUNCTION: 0x00454090
void sub_454090(overlayState_t *states)
{
    overlayState_t *state;
    overlay_t *overlay;
    groundHit_t *ground;
    sheet_t *sheet;
    tile_t *tile;
    roadTile_t *road;
    int i;
    int z;
    int column;
    int row;
    s16 surface;

    for (i = 0; i < g_race.carCount; i++)
    {
        state = &states[i];
        overlay = &g_543ae0[i];
        overlay->state = *state;
        if (!(overlay->state.flags & OVERLAY_KEEP_11C))
        {
            overlay->unk_11c = 0;
        }
        ground = &overlay->ground;
        ground->surface = 1;
        ground->sheet = &g_sheetPool[state->sheet];
        sheet = ground->sheet;
        if (sheet->rotation.vx == 0 && sheet->rotation.vy == 0)
        {
            g_4cd300.vx = overlay->state.position.x - ground->sheet->position.vx;
            g_4cd300.vy = overlay->state.position.y - ground->sheet->position.vy;
            g_4cd300.vz = overlay->state.position.z - ground->sheet->position.vz;
            z = ground->sheet->position.vz;
        }
        else
        {
            sub_456320(sheet, overlay->state.position.z + 0x400);
            g_4cd300.vx = overlay->state.position.x - ground->sheet->position.vx;
            g_4cd300.vy = overlay->state.position.y - ground->sheet->position.vy;
            sheet = ground->sheet;
            z = sheet->unk_8c * g_4cd300.vy / 4096 - sheet->unk_88 * g_4cd300.vx / 4096
                + sheet->position.vz;
            g_4cd300.vz = z - sheet->position.vz;
        }
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(&ground->sheet->unk_38);
        sub_4491c0(&g_4cd300, &g_5445a0, &g_4cd318);
        sheet = ground->sheet;
        column = g_4cd318.vx / sheet->tileWidth;
        row = g_4cd318.vy / sheet->tileHeight;
        tile = &sheet->tiles[sheet->rows * column + row];
        if (sheet->road != 0)
        {
            road = &sheet->road[sheet->rows * column + row];
            g_4cd338.vx = g_4cd318.vx - (s16)column * (s16)sheet->tileWidth;
            g_4cd338.vy = g_4cd318.vy - (s16)ground->sheet->tileHeight * (s16)row;
            surface = g_surfaceMaps[road->surfaceMap]
                [(g_4cd338.vx << 3) / ground->sheet->tileWidth]
                [(g_4cd338.vy << 3) / ground->sheet->tileHeight];
            if (surface != 8)
            {
                ground->x = g_4cd318.vx;
                ground->y = g_4cd318.vy;
                ground->tileX = g_4cd338.vx;
                ground->tileY = g_4cd338.vy;
                ground->z = z;
                ground->tile = tile;
                ground->road = road;
                ground->surface = surface;
                if (ground->sheet->uneven)
                {
                    sub_411d40(ground, column, row);
                }
                else
                {
                    ground->unk_8 = 0;
                }
            }
        }
    }
}

/* point a camera at the car it follows */
// FUNCTION: 0x00454360
void sub_454360(camera_t *view)
{
    int x;
    int y;
    int z;

    if (view->moving != 0)
    {
        sub_457f40(view);
        return;
    }
    if (g_race.unk_e0 != -1)
    {
        x = g_543ae0[g_race.unk_e0].state.position.x;
        y = g_543ae0[g_race.unk_e0].state.position.y;
        if (view->started != 0)
        {
            z = (g_543ae0[g_race.unk_e0].state.position.z - view->targetZ) / 10 + view->targetZ;
        }
        else
        {
            z = g_543ae0[g_race.unk_e0].state.position.z;
            view->started = 1;
        }
        sub_457be0(view, x, y, z);
        if (g_543ae0[g_race.unk_e0].ground.road != 0)
        {
            sub_4577a0(view, g_543ae0[g_race.unk_e0].ground.road->unk_7);
        }
    }
}

/* hide a car that is off this camera's screen; bring a near one to the front */
// FUNCTION: 0x00454400
void sub_454400(overlay_t *overlay, MATRIX *camera)
{
    union
    {
        SVECTOR eye;            /* camera position */
        screenPoint_t screen;      /* then the car's screen position */
    } u;
    SVECTOR position;
    MATRIX m;
    int z;
    int depth;
    int margin;

    if (overlay->state.flags & OVERLAY_DRAW)
    {
        u.eye.vx = camera->t[0];
        u.eye.vy = camera->t[1];
        u.eye.vz = camera->t[2];
        SetTransMatrix(&g_4734f8);
        SetRotMatrix(camera);
        sub_4491c0(&u.eye, &g_5445a0, (VECTOR *)m.t);
        SetTransMatrix(&m);
        position.vx = overlay->state.position.x;
        position.vy = overlay->state.position.y;
        position.vz = overlay->state.position.z - overlay->state.height / 256;
        depth = RotTransPers(&position, &g_5445a0, &u.screen, &z);
        if (depth == 0)
        {
            depth = 1;
        }
        margin = g_4734e8 / 4 * 50 / depth;
        if (depth >= 0 && depth <= g_race.unk_218 / 4
                && u.screen.x >= -margin && u.screen.x <= margin + g_4734d8
                && u.screen.y >= -margin && u.screen.y <= margin + g_4734d8)
        {
            if (g_race.unk_368 * 130 / 4096 < depth)
            {
                overlay->state.flags |= OVERLAY_FRONT;
            }
        }
        else
        {
            overlay->state.flags &= ~OVERLAY_DRAW;
        }
    }
}

/* drawing depth of a car, as sub_40d800 works it out for a simulated one */
// FUNCTION: 0x00454540
int sub_454540(overlay_t *overlay)
{
    int depth;
    int ground;

    depth = overlay->ground.sheet->depthBias;
    if (overlay->ground.z > 100000)
    {
        if (overlay->state.flags & OVERLAY_RAISED)
        {
            depth += 100;
            ground = overlay->ground.road->ground;
            if (ground >= 15 && ground <= 16)
            {
                overlay->state.depth = 0;
            }
        }
        else
        {
            switch (overlay->ground.road->ground)
            {
            case 15:
            case 16:
                overlay->state.depth = 0;
                depth = 200;
                break;
            default:
                depth = 0;
                break;
            }
        }
    }
    else if (overlay->ground.sheet->unk_c0 != 0 || (overlay->state.flags & OVERLAY_NO_FALL))
    {
        depth -= g_race.unk_3b4;
    }
    overlay->sprite->unk_96 = depth + 15;
    if (overlay->state.depth != 0)
    {
        depth = overlay->state.depth;
    }
    return depth;
}

/* place a car's sprite on the sheet under it */
// FUNCTION: 0x004545e0
void sub_4545e0(overlay_t *overlay)
{
    sheet_t *sheet;
    int above;
    s16 size;

    sheet = overlay->ground.sheet;
    above = overlay->state.position.z - (s16)(overlay->state.height / 256) - overlay->ground.z;
    g_4cd328.vx = overlay->ground.x + sheet->unk_90 * above / 4096;
    g_4cd328.vy = overlay->ground.y + sheet->unk_94 * above / 4096;
    g_4cd328.vz = overlay->ground.unk_8;
    if (g_4cd328.vx > 0 && g_4cd328.vy > 0 && g_4cd328.vx < sheet->corners[1].vx
            && g_4cd328.vy < sheet->corners[2].vy)
    {
        SetTransMatrix(&sheet->matrix);
        SetRotMatrix(&sheet->matrix);
        sub_4491c0(&g_4cd328, &g_5445a0, &g_4cd308);
        g_4cd308.vx += g_race.unk_350;
        g_4cd308.vy += g_race.unk_354;
        overlay->sprite->position.vx = g_4cd308.vx;
        overlay->sprite->position.vy = g_4cd308.vy;
        overlay->sprite->position.vz = g_4cd308.vz;
        overlay->sprite->rotation.vz = overlay->state.unk_36;
        if (sheet->uneven)
        {
            overlay->sprite->rotation.vy = overlay->ground.slopeY;
            overlay->sprite->rotation.vx = overlay->ground.slopeX;
        }
        else
        {
            overlay->sprite->rotation.vy = -sheet->rotation.vy;
            overlay->sprite->rotation.vx = -sheet->rotation.vx;
        }
        if (overlay->lastSize != overlay->state.size)
        {
            if (overlay->model == 26 || overlay->model == 12)
            {
                size = overlay->state.size * 110 / 4096;
            }
            else
            {
                size = overlay->state.size * 75 / 4096;
            }
            sub_408e80(overlay->sprite, size, size);
            overlay->lastSize = overlay->state.size;
        }
        overlay->sprite->visible = 1;
    }
    else
    {
        overlay->sprite->visible = 0;
    }
}
