/* smooth.c - draws the race between two steps of the game.

   The game moves on 25 times a second. The display layer (windows/display/frames.cpp) shows more
   pictures than that, and asks here for the race as it is between the last two steps. For that, the
   game's variables are kept as they were when the race was drawn. To draw it again they are put
   back, everything that moves is placed on the way from its last place to its new one, and after
   the drawing the variables get their present values again. So the game itself notices nothing, and
   a race goes exactly as it does without this.

   sub_4484d0 is the game's own function (src/gamemode.c), split where the drawing starts. Without the
   display layer it does what it always did. */
#include <string.h>
#include "car.h"
#include "carphys.h"
#include "carupdate.h"
#include "cheat.h"
#include "comm.h"
#include "comm_local.h"
#include "comment.h"
#include "course.h"
#include "ctrlsel.h"
#include "directx.h"
#include "draw2d.h"
#include "effect.h"
#include "frontend.h"
#include "game.h"
#include "gamemath.h"
#include "gamemode.h"
#include "geometry.h"
#include "ground.h"
#include "hud.h"
#include "inputrec.h"
#include "listscreen.h"
#include "loader.h"
#include "menu.h"
#include "menumodel.h"
#include "menustate.h"
#include "music.h"
#include "netgame.h"
#include "netlobby.h"
#include "netmsg.h"
#include "netplayer.h"
#include "objectpool.h"
#include "option.h"
#include "overlay.h"
#include "panel.h"
#include "quad.h"
#include "race.h"
#include "racecamera.h"
#include "racecars.h"
#include "raceflow.h"
#include "racehud.h"
#include "racerecord.h"
#include "racesetup.h"
#include "raster.h"
#include "results.h"
#include "savefile.h"
#include "scene.h"
#include "shot.h"
#include "sndevent.h"
#include "sound.h"
#include "sprite.h"
#include "squarefx.h"
#include "standings.h"
#include "text.h"
#include "titlebar.h"
#include "trackcol.h"
#include "trackobj.h"
#include "ttresult.h"
#include "video.h"
#include "view.h"
#include "winmain.h"
#include "winner.h"
#include "particles.h"
#include "debug_local.h"

#define KEPT_BLOCKS     16
#define FARTHEST        600     /* what moves further in one step has jumped to another place */

typedef void (__cdecl *drawWorld_t)(float part);
typedef int (__cdecl *smoothWorld_t)(drawWorld_t draw);
typedef void (__cdecl *smoothWorldEnd_t)(void);

/* One struct, because it must not be put back with the game's variables. */
static struct
{
    int             asked;                  /* whether the display layer is known */
    smoothWorld_t   begin;
    smoothWorldEnd_t end;
    char            *base;                  /* the program's variables */
    int             blockCount;             /* the parts of them that are kept */
    struct
    {
        int         start, size;
    } blocks[KEPT_BLOCKS];
    char            *now;                   /* while the race is drawn again */
    char            *last;                  /* when it was drawn */
    char            *before;                /* when it was drawn the time before */
    int             steps;                  /* how many of the two are of this race */
    s32             raceStart;
} g_smooth;

/* -- keeping the variables -- */

/* Leaves out a large table that the drawing with a 3D card does not use or change. */
static void LeaveOut(void *table, int size)
{
    int start = (char *)table - g_smooth.base;
    int i;

    for (i = 0; i < g_smooth.blockCount; i++)
    {
        int first = g_smooth.blocks[i].start;
        int end = first + g_smooth.blocks[i].size;

        if (start >= first && start + size <= end && g_smooth.blockCount < KEPT_BLOCKS)
        {
            g_smooth.blocks[i].size = start - first;
            g_smooth.blocks[g_smooth.blockCount].start = start + size;
            g_smooth.blocks[g_smooth.blockCount].size = end - start - size;
            g_smooth.blockCount++;
            return;
        }
    }
}

static void Start(void)
{
    HMODULE library = GetModuleHandle("ddraw.dll");
    char *program = (char *)GetModuleHandle(NULL);
    IMAGE_NT_HEADERS *headers;
    IMAGE_SECTION_HEADER *section;
    int size = 0;
    int i;

    g_smooth.asked = 1;
    if (!library)
        return;
    g_smooth.begin = (smoothWorld_t)GetProcAddress(library, "SmoothWorld");
    g_smooth.end = (smoothWorldEnd_t)GetProcAddress(library, "SmoothWorldEnd");
    if (!g_smooth.begin || !g_smooth.end)
    {
        g_smooth.begin = NULL;
        return;
    }

    headers = (IMAGE_NT_HEADERS *)(program + ((IMAGE_DOS_HEADER *)program)->e_lfanew);
    section = IMAGE_FIRST_SECTION(headers);
    for (i = 0; i < headers->FileHeader.NumberOfSections; i++, section++)
    {
        if (!strncmp((char *)section->Name, ".data", 8))
        {
            g_smooth.base = program + section->VirtualAddress;
            size = section->Misc.VirtualSize;
        }
    }
    g_smooth.now = VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);
    g_smooth.last = VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);
    g_smooth.before = VirtualAlloc(NULL, size, MEM_COMMIT, PAGE_READWRITE);
    if (!size || !g_smooth.now || !g_smooth.last || !g_smooth.before)
    {
        g_smooth.begin = NULL;
        return;
    }
    g_smooth.blocks[0].size = size;
    g_smooth.blockCount = 1;
    LeaveOut(&g_smooth, sizeof(g_smooth));
    LeaveOut(g_59e330, sizeof(g_59e330));
    LeaveOut(g_6fdc30, sizeof(g_6fdc30));
    LeaveOut(g_810b60, sizeof(g_810b60));
    LeaveOut(g_7af0d0, sizeof(g_7af0d0));
    LeaveOut(g_544860, sizeof(g_544860));
    LeaveOut(g_8b6c30, sizeof(g_8b6c30));
    LeaveOut(g_594d60, sizeof(g_594d60));
}

static void Keep(char *copy)
{
    int i;

    for (i = 0; i < g_smooth.blockCount; i++)
        memcpy(copy + g_smooth.blocks[i].start, g_smooth.base + g_smooth.blocks[i].start,
               g_smooth.blocks[i].size);
}

static void PutBack(char *copy)
{
    int i;

    for (i = 0; i < g_smooth.blockCount; i++)
        memcpy(g_smooth.base + g_smooth.blocks[i].start, copy + g_smooth.blocks[i].start,
               g_smooth.blocks[i].size);
}

/* The same variable one step earlier */
#define BEFORE(type, variable) \
    ((type *)(g_smooth.before + ((char *)(variable) - g_smooth.base)))

/* -- on the way between two places -- */

static s32 Between(s32 from, s32 to, float part)
{
    float value = from + (to - from) * part;

    return (s32)(value < 0 ? value - 0.5f : value + 0.5f);
}

static s16 AngleBetween(s16 from, s16 to, float part)
{
    s32 turn = ((to - from + 0x800) & 0xfff) - 0x800;

    return (s16)Between(to - turn, to, part);
}

static void TurnBetween(SVECTOR *angles, float part)
{
    SVECTOR *before = BEFORE(SVECTOR, angles);

    angles->vx = AngleBetween(before->vx, angles->vx, part);
    angles->vy = AngleBetween(before->vy, angles->vy, part);
    angles->vz = AngleBetween(before->vz, angles->vz, part);
}

static void MatrixBetween(MATRIX *matrix, float part)
{
    MATRIX *before = BEFORE(MATRIX, matrix);
    int i;
    int j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            matrix->m[i][j] = (s16)Between(before->m[i][j], matrix->m[i][j], part);
}

static int IsNear(s32 x, s32 y, s32 z)
{
    return abs(x) < FARTHEST && abs(y) < FARTHEST && abs(z) < FARTHEST;
}

/* Both return whether it did not jump. */
static int PlaceBetween(VECTOR *place, float part)
{
    VECTOR *before = BEFORE(VECTOR, place);

    if (!IsNear(place->vx - before->vx, place->vy - before->vy, place->vz - before->vz))
        return 0;
    place->vx = Between(before->vx, place->vx, part);
    place->vy = Between(before->vy, place->vy, part);
    place->vz = Between(before->vz, place->vz, part);
    return 1;
}

static int ShortPlaceBetween(SVECTOR *place, float part)
{
    SVECTOR *before = BEFORE(SVECTOR, place);

    if (!IsNear(place->vx - before->vx, place->vy - before->vy, place->vz - before->vz))
        return 0;
    place->vx = (s16)Between(before->vx, place->vx, part);
    place->vy = (s16)Between(before->vy, place->vy, part);
    place->vz = (s16)Between(before->vz, place->vz, part);
    return 1;
}

static void MoveEffect(effect_t *effect, float part)
{
    effect_t *before = BEFORE(effect_t, effect);

    /* The place in the pool may have belonged to another effect. */
    if (before->type != effect->type || before->u.s.sprite != effect->u.s.sprite)
        return;
    if (!PlaceBetween(&effect->world, part))
        return;
    switch (effect->type)
    {
    case 9:
        TurnBetween(&effect->u.pickup.rotation, part);
        effect->u.pickup.unk_64 = Between(before->u.pickup.unk_64, effect->u.pickup.unk_64, part);
        break;
    case 14:
    case 15:
        TurnBetween(&effect->u.flyer.rotation, part);
        break;
    case 18:
    case 19:
        effect->u.swimmer.unk_74 = AngleBetween(before->u.swimmer.unk_74, effect->u.swimmer.unk_74, part);
        effect->u.swimmer.unk_76 = AngleBetween(before->u.swimmer.unk_76, effect->u.swimmer.unk_76, part);
        break;
    }
}

static void MoveSprite(sprite_t *sprite, float part)
{
    sprite_t *before = BEFORE(sprite_t, sprite);
    int i;

    if (!before->visible || before->unk_94 || !ShortPlaceBetween(&sprite->position, part))
        return;
    TurnBetween(&sprite->rotation, part);
    for (i = 0; i < 4; i++)
        ShortPlaceBetween(&sprite->vertices[i], part);
}

/* Moves everything that the drawing uses back from its new place. */
static void MoveAll(float part)
{
    sheet_t *sheet;
    object_t *object;
    sprite_t *sprite;
    effect_t *effect;
    placedQuad_t *square;
    int i;

    if (PlaceBetween(&g_race.unk_c4.pos, part))
    {
        TurnBetween(&g_race.unk_c4.angle, part);
        g_race.unk_1e4 = (s16)Between(*BEFORE(s16, &g_race.unk_1e4), g_race.unk_1e4, part);
        g_race.unk_1e6 = (s16)Between(*BEFORE(s16, &g_race.unk_1e6), g_race.unk_1e6, part);
    }
    ShortPlaceBetween(&g_race.shake.offset, part);
    for (i = 0; i < g_race.carCount; i++)
    {
        car_t *car = &g_cars[i];

        if (PlaceBetween(&car->world, part))
        {
            car->unk_28 = Between(*BEFORE(s32, &car->unk_28), car->unk_28, part);
            TurnBetween(&car->rotation, part);
            MatrixBetween(&car->matrix, part);
        }
    }
    for (sheet = g_race.sheets; sheet; sheet = sheet->next)
        ShortPlaceBetween(&sheet->position, part);
    for (object = g_race.objects; object; object = object->next)
    {
        if (BEFORE(object_t, object)->model == object->model && ShortPlaceBetween(&object->position, part))
            TurnBetween(&object->rotation, part);
    }
    for (i = g_race.unk_29c; i >= 0; i = g_4cdcb0[i].next)
    {
        if (BEFORE(worldObject_t, &g_4cdcb0[i])->model == g_4cdcb0[i].model &&
            ShortPlaceBetween(&g_4cdcb0[i].pos, part))
        {
            MatrixBetween(&g_4cdcb0[i].local, part);
        }
    }
    for (effect = g_515c64; effect; effect = effect->next)
        MoveEffect(effect, part);
    for (sprite = g_race.sprites; sprite; sprite = sprite->next)
        MoveSprite(sprite, part);
    for (square = g_516870; square; square = square->next)
        ShortPlaceBetween(&square->position, part);
    for (i = 0; i < MAX_SHADOWS; i++)
    {
        if (g_levelData.shadows[i].model)
            ShortPlaceBetween(&g_levelData.shadows[i].position, part);
    }
}

/* -- drawing -- */

/* The second half of sub_4484d0 */
static void DrawWorld(void)
{
    MATRIX view;

    if (g_4734cc)
    {
        g_4734e8 = 0x200;
    }
    RotMatrix(&g_race.unk_c4.angle, &view);
    TransMatrix(&view, &g_race.unk_c4.pos);
    if (g_race.unk_1e4 || g_race.unk_1e6)
    {
        view.t[0] += g_race.unk_1e4;
        view.t[1] += g_race.unk_1e6;
    }
    if (g_game->mode == 4 && !g_netActive)
    {
        sub_453ef0(&view);
    }
    else
    {
        sub_40d610(&view);
    }
    sub_44b060();
    sub_442a20();
    if (g_4734cc)
    {
        SetGeomScreen(0x100);
        g_4734e8 = 0x100;
    }
    if (g_4734c8)
    {
        sub_442a50();
    }
    sub_456120(&view);
    if (g_4734cc)
    {
        SetGeomScreen(0x200);
        g_4734e8 = 0x200;
    }
    sub_41ce70(&view);
    sub_43fa70(&view);
    sub_41c690(&view);
    if (g_4734c8)
    {
        sub_442aa0();
    }
    sub_404bf0(&view);
    g_depthBias = 1000;
    sub_408a30(&view);
    sub_4429f0(500);
    g_depthBias = 0;
}

/* Draws the race again: 0 is the step before the last, 1 the last. */
static void __cdecl DrawBetween(float part)
{
    Keep(g_smooth.now);
    PutBack(g_smooth.last);
    if (g_smooth.steps >= 2 && part < 1)
        MoveAll(part);
    g_race.unk_2a0 = -1;        /* models that the drawing would free, which it has done already */
    DrawWorld();
    PutBack(g_smooth.now);
}

/* Returns whether the race will be drawn again, and keeps the variables for that. */
static int StartWorld(void)
{
    char *oldest;

    if (!g_smooth.asked)
        Start();
    if (!g_4734c8 || !g_smooth.begin || !g_smooth.begin(DrawBetween))
        return 0;
    if (g_smooth.raceStart != g_race.unk_464 && g_race.unk_464 < g_smooth.raceStart)
        g_smooth.steps = 0;
    g_smooth.raceStart = g_race.unk_464;
    oldest = g_smooth.before;
    g_smooth.before = g_smooth.last;
    g_smooth.last = oldest;
    Keep(g_smooth.last);
    if (g_smooth.steps < 2)
        g_smooth.steps++;
    return 1;
}

/* The next race drawn has nothing to do with the last one. */
void SmoothForget(void)
{
    g_smooth.steps = 0;
}

/* Runs the race for as many ticks as the clock asks for, then draws it. */
void sub_4484d0(void)
{
    int i;
    int ticks;
    camera_t *camera;
    int smooth;

    camera = &g_race.camera;
    if (!g_471dd8)
    {
        g_471dd8 = g_58f864;
        g_471df0 = g_58f860 = 2;
    }
    else
    {
        ticks = (g_58f864 - g_471dd8) / 20 - g_58f860;
        if (ticks > 0)
        {
            if (ticks == 1)
            {
                g_58f860 += 3;
                g_471df0 = 3;
            }
            else
            {
                g_58f860 += 4;
                g_471df0 = 4;
                if (ticks > 2)
                {
                    g_471dd8 = 0;
                }
            }
        }
        else
        {
            g_58f860 += 2;
            g_471df0 = 2;
        }
    }

    if (g_game->mode == 4 && !g_netActive)
    {
        sub_45bba0();
        if (!g_4cd980)
        {
            return;
        }
        g_471de0 = 1;
        g_544858 = 1;
        for (i = 0; i < g_471df0; i++)
        {
            sub_453460();
            sub_4247e0();
            sub_44b2f0();
            if (g_race.shake.active)
            {
                sub_41ccc0();
            }
            g_544858 = 0;
        }
        if (!g_game->unk_6e)
        {
            g_race.unk_c4 = g_592630.race.view;
            camera->view = g_race.unk_c4.pos;
            g_race.unk_1e4 = g_592630.race.offsetX;
            g_race.unk_1e6 = g_592630.race.offsetY;
        }
        else
        {
            if (g_543ae0[g_592df8].state.flags & 0x4000)
            {
                sub_45f420();
            }
            else
            {
                for (i = 0; i < g_471df0; i++)
                {
                    sub_454360(camera);
                    sub_457b00(camera);
                }
            }
            if (g_543ae0[g_592df8].state.weapon == 11)
            {
                /* i is a tick count here, not a car: a bug in the original */
                camera->targetZ = g_543ae0[i].state.unk_22;
            }
            sub_4575b0(camera);
            sub_4576c0(camera, &g_race.unk_c4);
        }
    }
    else
    {
        sub_43a390();
        sub_448ad0();
        if (!g_race.unk_11c)
        {
            if (g_4734d4 && !g_race.unk_130)
            {
                g_race.unk_11c = 1;
            }
            g_544858 = 1;
            for (i = 0; i < g_471df0; i++)
            {
                MoveSheets();
                sub_40f040();
                DebugDrive();
                sub_411140();
                sub_45d9f0();
                sub_4247e0();
                sub_44b2f0();
                if (g_race.shake.active)
                {
                    sub_41ccc0();
                }
                sub_4102e0(camera);
                sub_457b00(camera);
                sub_420000();
                g_544858 = 0;
            }
        }
        else
        {
            sub_448b30();
        }
        sub_4575b0(camera);
        sub_4576c0(camera, &g_race.unk_c4);
    }

    if (g_race.unk_10c == 1)
    {
        sub_40af40();
        return;
    }
    if (!g_471de0)
    {
        return;
    }
    sub_45f320();
    smooth = (g_game->mode != 4 || g_netActive) && StartWorld();
    DrawWorld();
    if (smooth)
        g_smooth.end();
}
