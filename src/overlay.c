/* overlay.c -- cars drawn from recorded or received state */

#include "overlay.h"

/* draw every car that has state this frame */
/* NOT MATCHING: the stack slots of position and of the saved camera are swapped (6 bytes) */
// STUB: 0x00453ef0
void sub_453ef0(MATRIX *camera)
{
    overlay_t *overlay;
    shortVec_t position;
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
            position = overlay->state.position;
            position.z -= overlay->state.height / 256;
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
/* NOT MATCHING: the order of the loop increments and the last compare (10 bytes) */
// STUB: 0x00454090
void sub_454090(overlayState_t *states)
{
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

    for (i = 0; g_race.carCount > i; i++)
    {
        overlay = &g_543ae0[i];
        overlay->state = states[i];
        if (!(overlay->state.flags & OVERLAY_KEEP_11C))
        {
            overlay->unk_11c = 0;
        }
        ground = &overlay->ground;
        ground->surface = 1;
        ground->sheet = &g_sheetPool[states[i].sheet];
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
            surface = (s8)g_surfaceMaps[road->surfaceMap]
                [(g_4cd338.vx << 3) / ground->sheet->tileWidth * 8
                 + (g_4cd338.vy << 3) / ground->sheet->tileHeight];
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
            if (overlay->unk_11a == 26 || overlay->unk_11a == 12)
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
