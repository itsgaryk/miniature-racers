/* trackmap.c -- the cars that drive over the map between the races of a tournament */

#include <string.h>

#include "carupdate.h"
#include "cheat.h"
#include "ctrlsel.h"
#include "game.h"
#include "sound.h"
#include "trackmap.h"
#include "caranim.h"
#include "trackobj.h"
#include "video.h"

// GLOBAL: 0x00473620
s32 g_473620[8] = { 10, 10, 10, 10, 10, 10, 10, 10 };
// GLOBAL: 0x00473640
s32 g_473640[22] = { 0, 0, 0, 0, 0, 2, 2, 2, 2, 4, 4, 4, 4, 6, 6, 6, 6, 8, 8, 8, 8, 0 };
// GLOBAL: 0x00473698
s32 g_473698[22] = { 0, 0, 0, 0, 0, 2, 2, 2, 2, 4, 4, 4, 4, 6, 6, 6, 6, 8, 8, 8, 8, 0 };
// GLOBAL: 0x004736f0
s32 g_4736f0[22] = { 0, 0, 0, 0, 0, 2, 2, 2, 2, 4, 4, 4, 4, 6, 6, 6, 6, 8, 8, 8, 8, 0 };
// GLOBAL: 0x00473748
s32 g_473748[8] = { 10, 10, 10, 10, 10, 10, 10, 10 };
// GLOBAL: 0x00473768
u16 g_473768[12] = { 0, 0, 0, 0, 1, 1, 1, 2, 2 };
// GLOBAL: 0x00473780
u16 g_473780[24] = { 2, 2, 1, 1, 1, 1, 2, 2 };
// GLOBAL: 0x004737b0
u16 g_4737b0[24] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 2, 0, 0 };
// GLOBAL: 0x004737e0
u16 g_4737e0[24] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 0, 0 };
// GLOBAL: 0x00473810
u16 g_473810[12] = { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0 };
// GLOBAL: 0x00473828
u16 g_473828[5] = { 1, 1, 1, 0, 0 };
// GLOBAL: 0x00473840
u16 g_473840[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0 };
// GLOBAL: 0x00473860
u16 g_473860[12] = { 1, 1, 1, 1, 1, 1, 1 };
// GLOBAL: 0x00473878
s16 g_473878[12] = { 0, 0, 1, 1, 2, 3, 4, 5, 6 };
// GLOBAL: 0x00473890
s16 g_473890[12] = { 0, 0, 1, 1, 2, 3, 4, 5, 6 };
// GLOBAL: 0x004738a8
s16 g_4738a8[24] = { 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 0, 0 };
// GLOBAL: 0x004738d8
s16 g_4738d8[24] = { 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 0, 0 };
// GLOBAL: 0x00473908
s16 g_473908[24] = { 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 0, 0 };
// GLOBAL: 0x00473938
s16 g_473938[24] = { 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6, 6, 0, 0 };
// GLOBAL: 0x00473968
s16 g_473968[8] = { -6, -4, -2, -1, 0, 1, 2, 4 };
// GLOBAL: 0x00473978
s16 g_473978[8] = { -6, -4, -2, -1, 0, 1, 2, 4 };
// GLOBAL: 0x00473988
s16 g_473988[8] = { 0, 0, 0, 0, 4, 8, 12, 14 };
// GLOBAL: 0x00473998
s16 g_473998[16] = { 14, 14, 14, 14, 12, 8, 0, -2, 19, 44, 76, 0, 25, 1, 20, 19 };

// GLOBAL: 0x0047b898
mapRace_t *g_47b898;
// GLOBAL: 0x0047b89c
s16 g_47b89c;
// GLOBAL: 0x0047b89e
u16 g_47b89e;
// GLOBAL: 0x0047b8a0
u16 g_47b8a0;
// GLOBAL: 0x0047b8a2
u16 g_47b8a2;
// GLOBAL: 0x0047b8a4
s32 g_47b8a4;
// GLOBAL: 0x0047b8a8
s32 g_47b8a8;
// GLOBAL: 0x005169b8
u16 g_5169b8[1000];
// GLOBAL: 0x0051719c
s32 g_51719c;

// GLOBAL: 0x00517188
u16 g_517188;

#define COLUMN_TO_X(column) (((column) * 5 - 75) << 12)
#define ROW_TO_Y(row)       (((row) * 5 - 125) << 12)

/* Does a flag in the path tell the car to drive on after its last square? This is a guess. ahead
   and back say which square has the flag for each direction, counted in steps from the car. */
#define THROUGH(car, ahead, back) \
    ((car->forward && car->unk_34 == 4 && (car->path[(ahead) * car->step] & 4)) \
     || (!car->forward && !(car->path[(back) * car->step] & 1)))

// FUNCTION: 0x00420f50
s32 sub_420f50(mapCar_t *car, s16 number)
{
    u16 behind = car->path[-car->step] & MAP_HEADING;
    u16 here = car->path[0] & MAP_HEADING;
    u16 ahead = car->path[car->step] & MAP_HEADING;
    u16 ahead2 = car->path[car->step * 2] & MAP_HEADING;
    s32 done = 0;
    s32 state;
    s32 through;

    switch (car->state)
    {
    case 0:
        car->speed = 0;
        break;
    case 1:
        if (car->frame >= car->delay)
        {
            done = 1;
            state = 2;
            car->targetX = COLUMN_TO_X(car->column);
            car->targetY = ROW_TO_Y(car->row);
        }
        else
        {
            car->speed = 0;
            car->targetX = car->x + 1;
            car->targetY = car->y + 1;
        }
        break;
    case 2:
        if (car->frame == 0)
        {
            sub_41d3b0(1, number);
        }
        else if (car->frame == 10)
        {
            car->targetX = COLUMN_TO_X(car->column);
            car->targetY = ROW_TO_Y(car->row);
            done = 1;
            if (here != ahead)
            {
                state = 5;
            }
            else
            {
                state = here == behind ? 3 : 4;
            }
        }
        break;
    case 3:
        car->speed = g_473640[car->frame] << 8;
        if (car->frame == 20)
        {
            state = 9;
            done = 1;
        }
        break;
    case 4:
        car->speed = g_4736f0[car->frame] << 8;
        if (car->frame == 0)
        {
            sub_41d3b0(1, number);
        }
        else if (car->frame == 20)
        {
            done = 1;
            state = 9;
        }
        break;
    case 5:
        car->speed = g_473698[car->frame] << 8;
        if (car->frame == 0)
        {
            sub_41d3b0(1, number);
        }
        else if (car->frame == 20)
        {
            if (car->squares == 1 && !THROUGH(car, number + 2, 1 - number))
            {
                state = 15;
                done = 1;
            }
            else
            {
                state = ahead2 == ahead ? 11 : 6;
                done = 1;
            }
        }
        break;
    case 6:
        car->speed = g_473748[7 - car->frame] << 8;
        if (car->frame == 7)
        {
            if (car->squares == 1 && !THROUGH(car, number + 2, 1 - number))
            {
                state = 15;
                done = 1;
            }
            else
            {
                state = ahead2 == ahead ? 11 : 6;
                done = 1;
            }
        }
        break;
    case 7:
        if (car->frame == 7)
        {
            through = THROUGH(car, number + 2, -number);
            if (car->squares == 1 && !through)
            {
                state = 13;
                done = 1;
            }
            else
            {
                state = 8;
                done = 1;
            }
        }
        break;
    case 8:
        if (car->frame == 7)
        {
            state = 9;
            done = 1;
        }
        break;
    case 9:
        car->speed = 10 << 8;
        break;
    case 10:
        car->speed = g_473620[car->frame] << 8;
        if (car->frame == 7)
        {
            if (car->squares == 1 && !THROUGH(car, number + 2, 1 - number))
            {
                state = 15;
                done = 1;
            }
            else
            {
                state = ahead2 == ahead ? 11 : 6;
                done = 1;
            }
        }
        break;
    case 11:
        car->speed = g_473620[7 - car->frame] << 8;
        if (car->frame == 7)
        {
            state = 9;
            done = 1;
        }
        break;
    case 12:
        car->speed = g_4736f0[20 - car->frame] << 8;
        if (car->frame == 0)
        {
            sub_41d3b0(2, number);
        }
        else if (car->frame == 20)
        {
            state = 0;
            done = 1;
        }
        break;
    case 13:
        car->speed = g_473640[20 - car->frame] << 8;
        if (car->frame == 0)
        {
            sub_41d3b0(2, number);
        }
        else if (car->frame == 20)
        {
            state = 14;
            done = 1;
        }
        break;
    case 14:
        if (car->frame == 8)
        {
            state = 0;
            done = 1;
        }
        break;
    case 15:
        car->speed = g_473698[20 - car->frame] << 8;
        if (car->frame == 0)
        {
            sub_41d3b0(2, number);
        }
        else if (car->frame == 20)
        {
            state = 14;
            done = 1;
        }
        break;
    }
    sub_4214f0(car);
    if (done)
    {
        car->frame = 0;
        car->state = state;
    }
    else
    {
        car->frame++;
    }
    return car->targetX == car->x && car->targetY == car->y;
}

// FUNCTION: 0x004214f0
void sub_4214f0(mapCar_t *car)
{
    s32 distance = car->speed * car->step;
    u16 here = car->path[0] & MAP_HEADING;
    u16 behind = car->path[-car->step] & MAP_HEADING;
    s16 image = car->sprite - &g_5171a0[car->character * 20 + g_levelData.groups->first[14]];

    car->unk_18 = 0;
    switch (car->state)
    {
    case 0:
    case 1:
        if (here != MAP_UP || behind != MAP_UP)
        {
            return;
        }
        image = 0;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 15:
        switch (here)
        {
        case MAP_UP:
            image = 0;
            car->y -= distance;
            break;
        case MAP_DOWN:
            image = 8;
            car->y += distance;
            break;
        case MAP_RIGHT:
            image = 4;
            car->x += distance;
            break;
        case MAP_LEFT:
            image = 12;
            car->x -= distance;
            break;
        }
        break;
    case 7:
    case 8:
        switch (here)
        {
        case MAP_UP:
            car->y -= distance;
            break;
        case MAP_DOWN:
            car->y += distance;
            break;
        case MAP_RIGHT:
            car->x += distance;
            break;
        case MAP_LEFT:
            car->x -= distance;
            break;
        }
        break;
    }
    switch (car->state)
    {
    case 2:
        if (here == MAP_UP && behind == MAP_UP)
        {
            image = g_473810[car->frame] + 16;
        }
        break;
    case 3:
        if (here == MAP_UP && behind == MAP_UP && car->frame < 5)
        {
            image = g_473828[car->frame] + 16;
        }
        break;
    case 4:
        image = sub_421aa0(car, g_473908, g_473938, 21 - car->frame, image, g_4737e0);
        break;
    case 5:
        if (here == MAP_UP && car->frame < 5)
        {
            image = g_473828[car->frame] + 16;
        }
        else
        {
            image = sub_421930(car, g_4738a8, g_4738d8, car->frame, image, g_4737b0);
        }
        break;
    case 6:
        image = sub_421aa0(car, g_473968, g_473978, 7 - car->frame, image, g_473780);
        break;
    case 7:
    case 8:
        switch (here)
        {
        case MAP_UP:
            image = 0;
            break;
        case MAP_DOWN:
            image = 8;
            break;
        case MAP_RIGHT:
            image = 4;
            break;
        case MAP_LEFT:
            image = 12;
            break;
        }
        if (car->state == 7)
        {
            car->unk_18 = g_473988[car->frame];
        }
        else
        {
            car->unk_18 = g_473998[car->frame];
        }
        break;
    case 10:
        image = sub_421930(car, g_473878, g_473890, car->frame, image, g_473768);
        break;
    case 11:
        image = sub_421aa0(car, g_473878, g_473890, 8 - car->frame, image, g_473768);
        break;
    case 12:
        image = sub_421930(car, g_473908, g_473938, car->frame, image, g_4737e0);
        break;
    case 13:
        if (here == MAP_UP && behind == MAP_UP && car->frame >= 6)
        {
            image = g_473840[car->frame - 6] + 18;
        }
        break;
    case 14:
        if (here == MAP_UP && behind == MAP_UP)
        {
            image = g_473860[car->frame] + 18;
        }
        break;
    case 15:
        image = sub_421aa0(car, g_4738a8, g_4738d8, 21 - car->frame, image, g_4737b0);
        break;
    }
    car->sprite = &g_5171a0[car->character * 20 + g_levelData.groups->first[14] + image];
}

// FUNCTION: 0x00421930
s32 sub_421930(mapCar_t *car, s16 *across, s16 *down, s32 frame, s32 image, u16 *turn)
{
    u16 here = car->path[0] & MAP_HEADING;
    s32 angle = turn[frame];

    switch (car->path[car->step] & MAP_HEADING)
    {
    case MAP_UP:
        if (here == MAP_RIGHT)
        {
            image -= angle;
            car->unk_1a = across[frame];
        }
        else
        {
            image += angle;
            car->unk_1a = -across[frame];
        }
        car->unk_1c = down[frame];
        break;
    case MAP_DOWN:
        if (here == MAP_RIGHT)
        {
            image += angle;
            car->unk_1a = across[frame];
        }
        else
        {
            image -= angle;
            car->unk_1a = -across[frame];
        }
        car->unk_1c = -down[frame];
        break;
    case MAP_RIGHT:
        if (here == MAP_UP)
        {
            image += angle;
            car->unk_1c = -down[frame];
        }
        else
        {
            image -= angle;
            car->unk_1c = down[frame];
        }
        car->unk_1a = -across[frame];
        break;
    case MAP_LEFT:
        if (here == MAP_UP)
        {
            image -= angle;
            car->unk_1c = -down[frame];
        }
        else
        {
            image += angle;
            car->unk_1c = down[frame];
        }
        car->unk_1a = across[frame];
        break;
    }
    if (image < 0)
    {
        image += 16;
    }
    else if (image >= 16)
    {
        image -= 16;
    }
    if (!g_47b8a4)
    {
        car->unk_1a = -car->unk_1a;
        car->unk_1c = -car->unk_1c;
    }
    return image;
}

// FUNCTION: 0x00421aa0
s32 sub_421aa0(mapCar_t *car, s16 *across, s16 *down, s32 frame, s32 image, u16 *turn)
{
    u16 here = car->path[0] & MAP_HEADING;
    s32 angle = turn[frame];

    switch (car->path[-car->step] & MAP_HEADING)
    {
    case MAP_UP:
        if (here == MAP_RIGHT)
        {
            image -= angle;
            car->unk_1a = -across[frame];
        }
        else
        {
            image += angle;
            car->unk_1a = across[frame];
        }
        car->unk_1c = -down[frame];
        break;
    case MAP_DOWN:
        if (here == MAP_RIGHT)
        {
            image += angle;
            car->unk_1a = -across[frame];
        }
        else
        {
            image -= angle;
            car->unk_1a = across[frame];
        }
        car->unk_1c = down[frame];
        break;
    case MAP_RIGHT:
        if (here == MAP_UP)
        {
            image += angle;
            car->unk_1c = down[frame];
        }
        else
        {
            image -= angle;
            car->unk_1c = -down[frame];
        }
        car->unk_1a = across[frame];
        break;
    case MAP_LEFT:
        if (here == MAP_UP)
        {
            image -= angle;
            car->unk_1c = down[frame];
        }
        else
        {
            image += angle;
            car->unk_1c = -down[frame];
        }
        car->unk_1a = -across[frame];
        break;
    }
    if (image < 0)
    {
        image += 16;
    }
    else if (image >= 16)
    {
        image -= 16;
    }
    if (!g_47b8a4)
    {
        car->unk_1a = -car->unk_1a;
        car->unk_1c = -car->unk_1c;
    }
    return image;
}

// FUNCTION: 0x00421c10
s32 sub_421c10(void)
{
    s32 arrived = g_51719c;
    mapCar_t *car;
    u16 i;

    for (i = 0; i < g_game->playerCount; i++)
    {
        car = &g_4d12a0[i];
        if (car->forward)
        {
            if (g_51719c)
            {
                arrived = sub_421cf0(car, i) && arrived;
            }
            else if (i == 0)
            {
                arrived = sub_421cf0(car, i);
            }
            else
            {
                sub_421cf0(car, i);
            }
        }
        else
        {
            if (g_51719c)
            {
                arrived = sub_422060(car, i) && arrived;
            }
            else if (g_game->playerCount - i == 1)
            {
                arrived = sub_422060(car, i);
            }
            else
            {
                sub_422060(car, i);
            }
        }
    }
    return arrived;
}

// FUNCTION: 0x00421cf0
s32 sub_421cf0(mapCar_t *car, u16 number)
{
    u8 track;
    u16 kind;

    if (sub_420f50(car, number))
    {
        track = g_472438[car->row * MAP_COLUMNS + car->column];
        kind = sub_445cc0(track);
        if (g_game->playerCount - number == 1 && kind >= 22 && kind <= 27)
        {
            sub_45c200(track);
        }
        if (car->squares == 0)
        {
            car->arrived = 1;
            if (car->state >= 6 && car->state <= 11)
            {
                sub_421f10(car, number);
            }
            return 1;
        }
        sub_421d90(car, number);
    }
    return 0;
}

// FUNCTION: 0x00421d90
void sub_421d90(mapCar_t *car, u16 number)
{
    u16 behind;
    u16 here;
    u16 ahead;
    u16 square;
    u16 nextSquare;
    s32 through;

    car->path += car->step;
    car->heading = car->path[0] & MAP_HEADING;
    car->squares--;
    sub_445d20(&car->column, &car->row, car->heading, car->forward);
    car->targetX = COLUMN_TO_X(car->column);
    car->targetY = ROW_TO_Y(car->row);
    if (number == 0)
    {
        sub_433ac0(car->column, car->row);
    }
    behind = car->path[-car->step] & MAP_HEADING;
    square = car->path[0];
    here = square & MAP_HEADING;
    nextSquare = car->path[car->step];
    ahead = nextSquare & MAP_HEADING;
    if (car->state == 9)
    {
        if (car->squares == 0)
        {
            through = THROUGH(car, number + 1, -number);
            if (number && ahead != here)
            {
                car->state = through ? 10 : 12;
            }
            else
            {
                car->state = through ? 9 : 13;
            }
        }
        else if (here != behind)
        {
            car->state = 11;
        }
        else if (ahead != here)
        {
            car->state = 10;
        }
        else if ((g_47b8a4 && (nextSquare & ~MAP_HEADING) == 16)
                 || (!g_47b8a4 && (square & ~MAP_HEADING) == 16))
        {
            sub_41d3b0(8, number);
            car->state = 7;
        }
        car->speed = 10 << 8;
        car->frame = 0;
    }
}

// FUNCTION: 0x00421f10
void sub_421f10(mapCar_t *car, u16 number)
{
    u16 here;
    u16 ahead;

    if (g_47b8a8)
    {
        if (g_47b8a4)
        {
            car->step = 1;
            if (car->squares == 0)
            {
                car->path += g_47b89e ? car->step : 0;
            }
            car->squares += g_47b8a2 * number + g_47b898->squares - 1;
        }
        else
        {
            car->squares += g_47b8a2 * number + g_47b898->squares - 1;
            car->step = -1;
        }
        here = car->path[0] & MAP_HEADING;
        ahead = car->path[car->step] & MAP_HEADING;
        if (car->speed == 0 || car->state == 14)
        {
            car->state = 1;
            car->delay += 10;
        }
        else if (here != ahead)
        {
            car->state = 10;
        }
        car->frame = 0;
        car->heading = car->path[0] & MAP_HEADING;
        car->unk_34 = g_47b89c;
        car->forward = g_47b8a4;
        car->arrived = 0;
        sub_445d20(&car->column, &car->row, car->heading, g_47b8a4);
        car->targetX = COLUMN_TO_X(car->column);
        car->targetY = ROW_TO_Y(car->row);
        g_47b8a0++;
        if (g_47b8a0 >= g_game->playerCount)
        {
            g_47b8a8 = 0;
        }
    }
}

// FUNCTION: 0x00422060
s32 sub_422060(mapCar_t *car, u16 number)
{
    if (sub_420f50(car, number))
    {
        if (car->squares == 0)
        {
            if (!car->arrived)
            {
                car->path += car->step;
            }
            car->arrived = 1;
            if (car->state >= 6 && car->state <= 11)
            {
                sub_421f10(car, number);
            }
            return 1;
        }
        sub_421d90(car, number);
    }
    return 0;
}

// FUNCTION: 0x004220c0
void sub_4220c0(mapRace_t *race, u16 squares, s32 forward)
{
    s16 kind;
    s16 spacing;
    s32 isRace;
    mapCar_t *car;
    u16 i;

    if (forward)
    {
        memcpy(&g_5169b8[g_517188], race->path, race->squares * 2 + 2);
        g_517188 += race->squares;
        kind = sub_445cc0(race->track);
        isRace = kind >= 0 && kind <= 21;
        g_51719c = isRace || (kind >= 28 && kind <= 35);
        spacing = isRace ? 1 : 0;
        for (i = 0; i < g_game->playerCount; i++)
        {
            g_4d12a0[i].delay = i * 4;
        }
        if (squares)
        {
            kind = sub_445cc0((race - 1)->track);
            if (kind >= 0 && kind <= 21)
            {
                for (i = 0; i < g_game->playerCount; i++)
                {
                    g_4d12a0[i].delay += i * 8;
                }
                spacing = isRace ? 0 : -1;
            }
        }
    }
    else
    {
        g_517188 -= race->squares;
        kind = sub_445cc0((race - 1)->track);
        isRace = kind >= 0 && kind <= 21;
        g_51719c = kind >= 28 && kind <= 35;
        spacing = 0;
        for (i = 0; i < g_game->playerCount; i++)
        {
            g_4d12a0[i].delay = (g_game->playerCount - i - 1) * 4;
        }
        if (squares && g_5191cc)
        {
            kind = sub_445cc0(race->track);
            if (kind >= 0 && kind <= 21)
            {
                for (i = 0; i < g_game->playerCount; i++)
                {
                    g_4d12a0[i].delay += (g_game->playerCount - i - 1) * 8;
                }
                spacing = isRace ? 0 : 1;
            }
            sub_44ffd0();
        }
    }
    g_47b898 = race;
    g_47b8a8 = 1;
    g_47b89c = sub_446620(race);
    g_47b8a4 = forward;
    g_47b89e = squares;
    g_47b8a0 = 0;
    g_47b8a2 = spacing;
    if (g_47b89c == 8)
    {
        g_46e170[2].volume = 0;
    }
    for (i = 0; i < g_game->playerCount; i++)
    {
        car = &g_4d12a0[i];
        if (car->arrived)
        {
            sub_421f10(car, i);
        }
    }
}

// FUNCTION: 0x004223f0
void sub_4223f0(s32 column, s32 row)
{
    mapCar_t *car;
    u16 i;

    g_517188 = 8;
    for (i = 0; i < MAP_CARS; i++)
    {
        car = &g_4d12a0[i];
        car->unk_18 = 0;
        car->column = column;
        car->row = row + i;
        car->targetX = car->x = COLUMN_TO_X(car->column);
        car->targetY = car->y = ROW_TO_Y(car->row);
        car->path = &g_5169b8[g_517188 - i];
        car->speed = 0;
        car->heading = MAP_UP;
        car->forward = 1;
        car->arrived = 1;
        car->step = 1;
        car->squares = 0;
        car->state = 0;
        car->frame = 0;
        car->delay = 0;
        car->sprite = &g_5171a0[car->character * 20 + g_levelData.groups->first[14]];
        sub_422710(i, g_game->unk_c1[i]);
        g_5169b8[i] = car->heading;
    }
    g_5169b8[8] = MAP_UP;
    for (i = 0; i < 64; i++)
    {
        g_4d1500[i].x = 0;
        g_4d1500[i].y = 0;
        g_4d1500[i].unk_8 = 0;
        g_4d1500[i].unk_c = 0;
        g_4d1500[i].unk_10 = 0;
        g_4d1500[i].sprite = 255;
    }
}

// FUNCTION: 0x00422550
void sub_422550(u16 count)
{
    u16 i;

    for (i = 1; i < count; i++)
    {
        g_4d12a0[i] = g_4d12a0[0];
    }
}
