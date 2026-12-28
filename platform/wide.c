/* wide.c - a picture that is wider than the original's 4:3.

   Everything keeps its place in the original's 640 x 480 picture. The display layer (windows/display)
   shows what lies to the left and right of it too, as far as the window or screen reaches, and
   WideMargin says how far that is. The game leaves out what is not on its screen in a few places, so
   those functions are here again with a wider screen.

   What counts as on the screen in a race also has other uses: smoke, sounds and the random numbers
   that go with them. So a race is run just as with a 4:3 picture, and only when smooth.c draws it again,
   after which it puts all variables back, is the screen wider (g_wide.drawing). The camera follows
   the cars, and drops those that fall behind, by the 4:3 picture as well.

   Without a 3D card the margin is 0, and all of this does what the original does. */
#include <windows.h>
#include "draw2d.h"
#include "gamemath.h"
#include "gamemode.h"
#include "geometry.h"
#include "hud.h"
#include "loader.h"
#include "menu.h"
#include "particles.h"
#include "powerup.h"
#include "race.h"
#include "raceflow.h"
#include "racehud.h"
#include "raster.h"
#include "directx.h"
#include "savefile.h"
#include "sndevent.h"
#include "sound.h"
#include "standings.h"
#include "text.h"
#include "titlebar.h"
#include "trackobj.h"
#include "tween.h"
#include "wide.h"

#define SCREEN_WIDTH    640
#define SCREEN_HEIGHT   480
#define TILE            80              /* the menu map's */
#define TITLE_AWAY      200             /* how far a letter of the title goes when it leaves */

typedef int (__cdecl *wideMargin_t)(void);
typedef void (__cdecl *wideSides_t)(int on);

static struct
{
    int             asked;
    wideMargin_t    margin;
    wideSides_t     sides;
    int             drawing;            /* the race is being drawn again, for a wide picture */
} g_wide;

static void Ask(void)
{
    HMODULE library = GetModuleHandle("ddraw.dll");

    g_wide.asked = 1;
    if (!library)
        return;
    g_wide.margin = (wideMargin_t)GetProcAddress(library, "WideMargin");
    g_wide.sides = (wideSides_t)GetProcAddress(library, "WideSides");
}

/* How much there is to see on each side of the 640 x 480 picture, in its pixels */
int WideMargin(void)
{
    if (!g_wide.asked)
        Ask();
    return g_4734c8 && g_wide.margin ? g_wide.margin() : 0;
}

/* What is drawn from now on belongs to the sides of the picture: what lies in its left or right part
   moves out to the edge. */
static void ToSides(int on)
{
    if (WideMargin() && g_wide.sides)
        g_wide.sides(on);
}

/* -- the race -- */

/* After this, until the variables are put back, the race is drawn for the whole width. */
void WideDrawing(void)
{
    g_wide.drawing = 1;
    g_race.unk_1dc += (s16)WideMargin();        /* in halves of a pixel, so this is both sides */
}

/* Decide whether a polygon can be seen. Returns 0 if not, else CLIP_VISIBLE and the screen sides it
   crosses. */
s32 sub_40a340(poly_t *poly)
{
    screenVertex_t *corners[4];
    screenVertex_t *a;
    screenVertex_t *b;
    screenVertex_t *c;
    s32 left = -WideMargin();
    s32 right = g_46cdbc - left;
    s32 count = poly->cornerCount;
    s32 above = 0;
    s32 below = 0;
    s32 before = 0;
    s32 after = 0;
    s32 result = CLIP_VISIBLE;
    s32 i;

    g_7ad8b0 = MAX_MODEL_VERTICES;
    for (i = 0; i < count; i++)
    {
        a = corners[i] = &g_7ad8c0[(s16)poly->corners[i].vertex];
        if (a->z <= 0)
            return 0;
        above += a->pos.y < 0;
        below += a->pos.y > g_46cdc0;
        before += a->pos.x <= left;
        after += a->pos.x >= right;
        if (a->pos.x > right)
            result |= CLIP_RIGHT;
        if (a->pos.x < left)
            result |= CLIP_LEFT;
    }
    a = corners[0];
    b = corners[1];
    c = corners[2];
    if ((c->pos.y - a->pos.y) * (a->pos.x - b->pos.x) + (a->pos.y - b->pos.y) * (a->pos.x - c->pos.x) > 0)
        return 0;
    if (above == count || below == count || before == count || after == count)
        return 0;
    return result;
}

/* Is the sheet off the screen? The numbers are for a picture of 320 x 240. */
s32 sub_42bef0(MATRIX *matrix, sheet_t *sheet)
{
    SVECTOR least = {32767, 32767, 32767}, most = {-32768, -32768, -32768}, corners[4];
    s32 side = 160 + (WideMargin() + 1) / 2;
    s32 p;
    s32 i;

    SetTransMatrix(matrix);
    SetRotMatrix(matrix);
    for (i = 0; i < 4; i++)
    {
        corners[i].vz = (s16)sub_449330(&sheet->corners[i], &g_5445a0, (s32 *)&corners[i], &p);
        if (corners[i].vx < least.vx)
            least.vx = corners[i].vx;
        if (corners[i].vy < least.vy)
            least.vy = corners[i].vy;
        if (corners[i].vz < least.vz)
            least.vz = corners[i].vz;
        if (corners[i].vx > most.vx)
            most.vx = corners[i].vx;
        if (corners[i].vy > most.vy)
            most.vy = corners[i].vy;
        if (corners[i].vz > most.vz)
            most.vz = corners[i].vz;
    }
    return least.vx > side || most.vx < -side || least.vy > 120 || most.vy < -120
        || least.vz > g_race.unk_218 / 4 || most.vz < g_4734e8 / 4;
}

/* Place a car's model, and the mark over it, if the car can be seen. */
void sub_40d670(int index, MATRIX *camera)
{
    car_t *car = &g_cars[index];
    screenPoint_t mark;
    screenPoint_t screen;
    SVECTOR eye;
    SVECTOR rel;
    MATRIX m;
    int margin;
    int side = WideMargin();
    int depth;
    int seen;               /* in the original's picture */
    int beside;             /* to the left or right of that */
    s32 z;

    eye.vx = (s16)camera->t[0];
    eye.vy = (s16)camera->t[1];
    eye.vz = (s16)camera->t[2];
    SetTransMatrix(&g_4734f8);
    SetRotMatrix(camera);
    sub_4491c0(&eye, &g_5445a0, (VECTOR *)m.t);
    SetTransMatrix(&m);
    rel.vx = (s16)car->world.vx;
    rel.vy = (s16)car->world.vy;
    rel.vz = (s16)(car->world.vz - car->unk_28 / 256);
    depth = RotTransPers(&rel, &g_5445a0, &screen, &z);
    if (depth == 0)
        depth = 1;
    margin = g_4734e8 / 4 * 50 / depth;
    /* BUG in the original: the width is taken for the height too. */
    seen = depth >= 0 && depth <= g_race.unk_218 / 4 && car->unk_94 != 0
        && screen.y >= -margin && screen.y <= margin + g_4734d8;
    beside = seen && screen.x >= -margin - side && screen.x <= margin + g_4734d8 + side;
    seen = seen && screen.x >= -margin && screen.x <= margin + g_4734d8;
    if (seen || (beside && g_wide.drawing))
    {
        sub_40d800(car, depth, &rel);
        car->unk_a0 = 1;
    }
    else
    {
        sub_40d9e0(car);
        car->unk_a0 = 0;
    }
    mark.x = beside ? screen.x - 5 : 1000 + side;
    if (beside)
        mark.y = screen.y - 45;
    sub_420e30(car->unk_108, &mark);
}

/* Draw what lies over a race or a menu. */
void sub_4488f0(void)
{
    if (g_4734f0 != MODE_RACE)
    {
        sub_43c520(1);
        return;
    }
    ToSides(1);
    sub_41fbf0();
    sub_420db0();
    ToSides(0);
}

/* Is it the mark over a car, which has its place in the race? */
static int IsMark(icon_t *icon)
{
    int i;

    for (i = 0; i < g_race.carCount; i++)
    {
        if (g_cars[i].unk_108 == icon)
            return 1;
    }
    return 0;
}

/* Draw all visible icons. */
void sub_420db0(void)
{
    image_t box = { { 0 }, 0, 0, { 0, 0 } };
    image_t *image;
    icon_t *icon;

    for (icon = g_race.unk_44c; icon; icon = icon->next)
    {
        if (!(icon->flags & ICON_VISIBLE))
            continue;
        image = icon->u.gfx;
        if (icon->flags & ICON_BOX)
        {
            image = &box;
            box.size = icon->u.box.size;
            box.flags.colour = icon->u.box.attr;
        }
        ToSides(!IsMark(icon));
        sub_40c4e0(image, icon->x, icon->y, 1);
    }
}

/* Clear the screen to black. */
void sub_40af40(void)
{
    screenVertex_t corners[4];
    poly_t poly;
    int side = WideMargin();
    int i;

    if (!g_4734c8)
    {
        g_590e24 = 0;
        return;
    }
    poly.cornerCount = 4;
    poly.corners[0].texture = 0;
    for (i = 0; i < 4; i++)
    {
        corners[i] = g_46cdc8[i];
        corners[i].pos.x += (s16)(corners[i].pos.x ? side : -side);
        poly.corners[i].vertex = i;
    }
    poly.corners[4].vertex = 0;
    sub_443590(&poly, corners, 0);
}

/* -- the menus -- */

static void DrawColumn(s32 col, s32 row, s32 x, s32 y)
{
    image_t *tile;

    while (y > -TILE)
    {
        y -= TILE;
        col--;
        row--;
    }
    for (; y < SCREEN_HEIGHT; y += TILE, col++, row++)
    {
        if (y <= -TILE)
            continue;
        tile = sub_450810(col, row);
        tile->flags.all |= 0x8000;
        sub_43c1b0(tile, 100, x, y);
    }
}

/* Draw the map behind the menus, and set how loud its places are. */
void sub_4505a0(s32 cameraX, s32 cameraY)
{
    s32 side = WideMargin();
    s32 x = (cameraX >> 8) + 0x190000;
    s32 y = (cameraY >> 8) + 0x190000;
    s32 screenX = y % TILE - x % TILE + 280;
    s32 screenY = (-0x190000 - y % TILE - x % TILE) / 2 + 0xc80c8;
    s32 col = x / TILE - 0x5000;
    s32 row = y / TILE - 0x5000;
    s16 volume = 0;
    s32 i;

    g_5171a4 = 100000;
    for (i = 0; screenX - i * TILE > -TILE - side; i++)
        DrawColumn(col - i, row, screenX - i * TILE, screenY - i * (TILE / 2));
    for (i = 1; screenX + i * TILE < SCREEN_WIDTH + side; i++)
        DrawColumn(col + i, row, screenX + i * TILE, screenY + i * (TILE / 2));
    if (g_5171a4 <= 400)
        volume = (s16)(-(g_5171a4 * 80) / 400 + 80);
    sub_41d3a0(3, volume);
    sub_41d3a0(4, volume);
}

/* Find the place of a figure or sign on the map. Returns whether it is on the screen. */
static int PlaceOnMap(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, s32 *x, s32 *top)
{
    s32 side = WideMargin();
    s32 bottom;

    if (!sprite || u >= 640 + side || u < -640 - side || v >= 480 + side || v < -480 - side)
        return 0;
    bottom = 0xc80f0 - (0x190000 + v + u) / 2 - dy;
    *x = v - (sprite->size.w >> 1) - u + dx + SCREEN_WIDTH / 2;
    *top = bottom - sprite->size.h;
    return *top < SCREEN_HEIGHT && bottom >= 0;
}

void sub_450990(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, u16 z)
{
    s32 x;
    s32 top;

    if (PlaceOnMap(sprite, u, v, dx, dy, &x, &top))
    {
        sprite->flags.all |= 0x8000;
        sub_43c1b0(sprite, z, x, top);
    }
}

void sub_450a30(image_t *sprite, s32 u, s32 v, s32 dx, s32 dy, u16 z, u16 unk)
{
    s32 x;
    s32 top;

    if (PlaceOnMap(sprite, u, v, dx, dy, &x, &top))
    {
        sprite->flags.all |= 0x8000;
        sub_43c240(z, x, top, unk);
        sub_43c1b0(sprite, z, x, top);
    }
}

/* Tile the background of results and tables over the screen. Here and in the bar below the pixels are
   those of a picture of 320 x 240 with its middle at 0. */
void sub_415230(image_t *image, s16 unused)
{
    s32 side = 160 + (WideMargin() + 1) / 2;
    s32 first = -160;
    s32 x;
    s32 y;

    while (first > -side)
        first -= image->size.w;
    for (y = -120; y < 120; y += image->size.h)
    {
        for (x = first; x < side; x += image->size.w)
            sub_43c1b0(image, 255, x, y);
    }
}

/* Draw a line of the title. Each letter comes from the left and goes back there, and in a wide picture
   it is further to the edge. */
void sub_455440(char *text, s32 length, u16 width)
{
    s32 lineWidth = (u16)sub_455410(text, length);
    s32 advance = 0;
    s32 x;
    s32 y;

    if (g_51b7a8.firstLine)
        g_51b7a8.lineY += ((width - lineWidth) / 2 + lineWidth) / 2;
    else
        g_51b7a8.lineY += 20;
    g_51b7a8.firstLine = 0;
    x = (width - lineWidth) / 2 * 2 - 312;
    y = (g_51b7a8.lineY + (lineWidth - width) / 4) * 2;
    for (; *text >= ' '; text++)
    {
        s32 letter = *text - ' ';
        image_t *glyph = &g_517664.glyphs[letter];

        if (glyph->size.w)
        {
            s32 offset = g_51b7a8.rise[g_51b7a8.character];

            offset += offset * WideMargin() / TITLE_AWAY;
            glyph->flags.all |= 0x100;
            sub_43c1b0(glyph, g_51b7a8.depth, x - offset + advance,
                       y + g_474088[letter] - glyph->size.h - advance / 2 + offset / 2);
        }
        advance += g_517664.widths[letter] * 2 - 14;
        g_51b7a8.character++;
    }
}

/* Draw the bar behind the title, which starts at the edge of the screen. */
void sub_455690(s32 icon)
{
    image_t *line = &g_51768c[2];
    s32 side = 160 + (WideMargin() + 1) / 2;
    s32 x;

    if (icon == -1)
        return;
    if (g_51b7a8.state != 4 && (g_51b7a8.flags & 2))
        g_51b7a8.x = sub_458060(g_51b7a8.barTween);
    x = g_51b7a8.x + line->size.w * 2 - 160;
    sub_43c1b0(&g_51768c[icon], g_51b7a8.depth, x + 4, -66 - g_51768c[0].size.h);
    sub_43c1b0(&g_51768c[0], g_51b7a8.depth, x, -70 - g_51768c[0].size.h);
    do
    {
        x -= line->size.w;
        sub_43c1b0(line, g_51b7a8.depth, x, -70 - line->size.h);
    } while (x > g_51b7a8.x - side);
}

/* The confetti falls over the whole width. It is as much as in the original, so it lies less close. */
void sub_45b790(confetti_t *particle)
{
    s32 x;
    s32 y;

    particle->x += particle->vx * 2;
    particle->y += particle->vy * 2;
    particle->frame = (particle->frame + 1) % 16;
    if (particle->y > 0x3c00)
    {
        sub_408560(g_519b68, particle);
        return;
    }
    if (particle->x < 0 || particle->x >= 0x5000 || particle->y < -0x400)
        return;
    x = ((particle->x >> 6) - 160) * (SCREEN_WIDTH + 2 * WideMargin()) / SCREEN_WIDTH;
    y = (particle->y >> 6) - 120;
    if (g_game->unk_65[3])
        sub_43c3b0(&g_473318, 0, x, y);
    else
        sub_43c1b0(&g_levelData.images[g_levelData.groups->first[22]
                       + (particle->shape * 5 + particle->colour) * 16 + particle->frame], 0, x, y);
}

/* What slides in from outside the original's picture has to come from further away. */
static s32 Outside(s32 place)
{
    s32 distance = place < 0 ? -place : place;

    if (distance != 240 && distance != 320 && distance != 350)
        return place;
    return place * (SCREEN_WIDTH + 2 * WideMargin()) / SCREEN_WIDTH;
}

void sub_458210(u8 *id, s32 curve, s32 frames, s32 delay, s32 start, s32 end, u8 hold)
{
    tween_t *t;
    s16 sum = (s16)((frames + 1) * frames / 2);

    start = Outside(start);
    end = Outside(end);
    if (*id < MAX_TWEENS && g_5171bc[*id].checksum == sub_4583b0(*id) && g_5171bc[*id].owner == id)
        g_5171bc[*id].curve = TWEEN_FREE;
    *id = sub_4583d0();
    t = &g_5171bc[*id];
    switch (curve)
    {
    case TWEEN_LINEAR:
        t->step = ((end - start) << 12) / frames;
        t->origin = start;
        break;
    case TWEEN_BOUNCE:
        t->step = ((start - end) << 12) / frames;
        frames += BOUNCE_FRAMES;
        t->origin = end;
        break;
    case TWEEN_SLOW_IN:
        t->step = ((start - end) << 12) / sum;
        t->origin = end;
        break;
    case TWEEN_SLOW_OUT:
        t->step = ((end - start) << 12) / sum;
        t->origin = start;
        break;
    case TWEEN_SLOW_BOUNCE:
        t->step = ((start - end) << 12) / sum;
        t->origin = end;
        frames += BOUNCE_FRAMES;
        break;
    }
    t->curve = curve;
    t->frames = frames;
    t->sign = t->step >= 0 ? 1 : -1;
    t->hold = hold;
    t->start = start;
    t->end = end;
    t->delay = delay;
    t->owner = id;
    t->frame = 0;
    t->checksum = sub_4583b0(*id);
}
