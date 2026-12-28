/* debug.c - the commands of the debug menu that act on the game.

   The menu itself is in the display layer, windows/display/debug.cpp. It calls these between two
   frames. Where it can, a command starts what the game does by itself in that case: the point that
   is won here is won because the other cars are suddenly far behind. */
#include <stdio.h>
#include <string.h>
#include "car.h"
#include "carctrl.h"
#include "carfx.h"
#include "carphys.h"
#include "carskill.h"
#include "carupdate.h"
#include "comm.h"
#include "comm_local.h"
#include "course.h"
#include "ctrlsel.h"
#include "directx.h"
#include "effect.h"
#include "frontend.h"
#include "chalresult.h"
#include "game.h"
#include "gamemode.h"
#include "gametype.h"
#include "geometry.h"
#include "ground.h"
#include "hud.h"
#include "loader.h"
#include "menumodel.h"
#include "music.h"
#include "netgame.h"
#include "objectpool.h"
#include "option.h"
#include "overlay.h"
#include "powerup.h"
#include "quad.h"
#include "race.h"
#include "racecamera.h"
#include "raceflow.h"
#include "racehud.h"
#include "racesetup.h"
#include "scene.h"
#include "sndevent.h"
#include "sound.h"
#include "sprite.h"
#include "squarefx.h"
#include "standings.h"
#include "stats.h"
#include "table.h"
#include "titlebar.h"
#include "trackcol.h"
#include "trackobj.h"
#include "video.h"
#include "weapon.h"
#include "debug_local.h"

#define COUNT(table)    (sizeof(table) / sizeof((table)[0]))

#define TYPE_CHALLENGE  0               /* gameState_t.gameType */
#define TYPE_SCHOOL     10
#define MODE_NETWORK    4               /* gameState_t.mode */
#define FAR_AHEAD 5000                  /* sub_425420 knows laps up to 10000 */
#define QUICK_LAPS      3

static struct
{
    int         drive;                  /* the computer drives */
    int         drove;
    int         unlock;
    int         quickTrack;             /* the race on this track is being set up, or 0 */
    int         quickRace;              /* it runs */
    int         mode;                   /* of the frame before */
} g_debug;

/* -- when a command can be used -- */

static int InRace(void)
{
    return g_4734ec == MODE_RACE && g_4734f0 == MODE_RACE && !g_race.unk_10c;
}

static const char *WhyNoRace(void)
{
    if (!InRace())
        return "only in a race";
    if (g_race.unk_130)
        return "not in the demo";
    if (g_game->mode == MODE_NETWORK)
        return "not in a network game";
    return NULL;
}

/* Why no point can be won now */
static const char *WhyNoPoint(void)
{
    if (!g_race.unk_358)
        return "wait until the cars race";
    if (g_cars[0].unk_150 || g_cars[0].unk_154)
        return "your car is out";
    return NULL;
}

static const char *__cdecl WhyNot(int command)
{
    const char *why = WhyNoRace();

    switch (command)
    {
    case DEBUG_WIN_POINT:
        if (why)
            return why;
        if (g_race.unk_108 || g_race.unk_e4 != 1)
            return "only in a race for points";
        return WhyNoPoint();

    case DEBUG_WIN_GAME:
    case DEBUG_FINISH:
        if (why)
            return why;
        if (g_race.unk_108)
            return NULL;
        if (g_race.unk_e4 == 1)
            return WhyNoPoint();
        if (g_cars[0].finished)
            return "you have finished";
        return g_race.unk_358 ? NULL : "wait until the cars race";

    case DEBUG_LAST_LAP:
        if (why)
            return why;
        if (g_race.unk_108 || g_race.unk_e4 == 1)
            return "only in a race with laps";
        if (g_cars[0].finished)
            return "you have finished";
        return g_cars[0].lap >= g_race.unk_100 - 1 ? "this is the last lap" : NULL;

    case DEBUG_TRACK:
        if (g_592af0.hostId || g_game->mode == MODE_NETWORK)
            return "not in a network game";
        if (g_debug.quickTrack || g_4734f0 != g_4734ec || g_race.unk_10c == 1 && g_4734ec == MODE_RACE)
            return "wait until this has loaded";
        return NULL;

    case DEBUG_WEAPON:
        if (why)
            return why;
        if (g_race.unk_108 || g_race.unk_e8)
            return "not in this kind of race";
        if (!g_race.unk_358 || g_cars[0].finished || g_cars[0].state || g_cars[0].unk_150)
            return "wait until your car drives";
        return NULL;
    }
    return NULL;
}

/* -- points, laps and the finish -- */

/* The others are so far behind that they lose the point. */
static void WinPoint(void)
{
    s16 laps[MAX_CARS];
    int tries;
    int i;

    for (i = 0; i < MAX_CARS; i++)
        laps[i] = g_cars[i].lap;
    for (i = 0; i < (g_race.unk_134 ? 2 : 1); i++)
        g_cars[i].lap += FAR_AHEAD;
    for (tries = 0; tries < MAX_CARS && g_race.unk_358; tries++)
        sub_425690();
    for (i = 0; i < MAX_CARS; i++)
        g_cars[i].lap = laps[i];
}

static void WinPoints(void)
{
    s16 *score = &g_race.unk_5fc[0];

    if (g_race.unk_444 == 2)
    {
        while (*score < g_race.unk_60c - 1)
            sub_420010(0, 1);
    }
    else
    {
        for (; *score < g_race.unk_60c - 1; ++*score)
            sub_420410(*score, 0, 0);
    }
    g_race.unk_35c = 1;                 /* the next point decides */
    WinPoint();
}

/* Puts the player's car in front of those that have finished already. */
static void FinishFirst(car_t *car)
{
    int order[MAX_CARS];
    int count = 0;
    int i;

    for (i = g_race.carCount - 1; i >= 0; i--)
    {
        if (g_race.unk_61c[i] != car->index && g_cars[g_race.unk_61c[i]].finished)
            order[count++] = g_race.unk_61c[i];
    }
    g_race.unk_360 = 0;
    car->place = sub_412d80(car);
    for (i = 0; i < count; i++)
        g_cars[order[i]].place = sub_412d80(&g_cars[order[i]]);
}

/* What sub_412940 does when a player crosses the line for the last time */
static void Finish(int first)
{
    car_t *car = &g_cars[0];
    s32 target;

    car->lap = (s16)g_race.unk_100;
    sub_41fcd0(car->lap);
    sub_4268e0();
    g_race.unk_458 = 0;
    car->finished = 1;
    sub_42ced0(car);
    if (first)
        FinishFirst(car);
    else
        car->place = sub_412d80(car);
    if (car->place == 1 && !g_race.unk_e8)
        sub_426080(car->index);
    sub_426350(0);
    sub_426ae0(350, sub_412930, 999);
    sub_4578d0(&g_race.camera, 400, 400, 512, 120);
    sub_4133c0(car);
    if (g_race.unk_e8)
    {
        target = sub_43cc70();
        if (first && target != NO_TIME && car->finishTime >= target)
            car->finishTime = target - 1;
        else if (!first && target != NO_TIME && car->finishTime < target)
            car->finishTime = target + 1;
    }
    g_race.unk_178 = 1;                 /* the time is no record */
}

static void PassLesson(void)
{
    g_51b794 = 1;
    g_race.unk_10c = 1;
}

/* -- a race on any track -- */

/* Ends the race as sub_447c50 does, without results. */
static void LeaveRace(void)
{
    sub_442340(0, 0, 0);
    g_590e24 = 0;
    sub_444110();
    sub_45f020();
    sub_45cce0();
    sub_45f170();
    sub_429a80();
    sub_420c50();
    sub_41c800();
    sub_41d010();
    sub_40d260();
    sub_420c90();
    g_race.unk_460 = 0;
    sub_442a20();
    PauseForget();
    SmoothForget();
}

/* The same players race on another track. This is what the menus do between two races. */
static void ChangeTrack(int track)
{
    int i;

    LeaveRace();
    sub_41c930();
    sub_40cf90();
    sub_43f780();
    sub_4558d0();
    sub_427d00(track);
    sub_429770();
    sub_41b780();
    sub_4085f0();
    for (i = 0; i < g_race.carCount; i++)
    {
        g_game->players[i].unk_0 = NO_TIME;
        g_game->players[i].unk_4 = NO_TIME;
        g_game->players[i].unk_8 = i + 1;
    }
    sub_4135d0(track);
    g_race.track = track;
    g_game->unk_72 = (s8)sub_404d20(track);
    g_51b610 = track;
    g_4734ec = MODE_MENU;
    g_4734f0 = MODE_RACE;
}

/* The game can set up a race by itself, for its demo. That is used here up to the start, where
   the player takes the first car. */
static void StartQuickRace(int track)
{
    int i;

    if (g_4734ec == MODE_RACE)
        LeaveRace();
    for (i = 0; i < COUNT(g_470598); i++)
        g_470598[i] = (u8)track;
    g_game->gameType = TYPE_CHALLENGE;
    g_game->mode = 0;
    g_game->playerCount = 1;
    g_game->unk_64 = 1;
    g_race.unk_dc = 0;
    g_race.unk_10c = 0;
    g_51b610 = 0xff;
    sub_43ada0();
    g_4734ec = MODE_FRONTEND;
    g_debug.quickTrack = track;
    g_debug.quickRace = 0;
}

static void RunTrack(int choice)
{
    int track = g_46c5b0[choice];

    if (!WhyNoRace() && !g_race.unk_108)
        ChangeTrack(track);
    else
        StartQuickRace(track);
}

static void FollowQuickRace(void)
{
    static const u8 demoTracks[7] = { 2, 16, 22, 35, 56, 64, 72 };

    if (g_debug.quickTrack && g_4734f0 == MODE_RACE && g_4734ec == MODE_MENU)
    {
        memset(g_470598, 0, sizeof(g_470598));
        memcpy(g_470598, demoTracks, sizeof(demoTracks));
        g_race.unk_130 = 0;
        g_race.humanCount = 1;
        g_race.unk_100 = QUICK_LAPS;
        g_game->unk_6b = QUICK_LAPS;
        g_game->unk_64 = 0;
        g_debug.quickTrack = 0;
        g_debug.quickRace = 1;
    }
    else if (g_debug.quickRace && g_4734f0 == MODE_MENU && g_4734ec == MODE_RACE)
    {
        /* back to the front end, as after the demo */
        g_race.unk_130 = 1;
        g_race.unk_dc = 1;
        g_debug.quickRace = 0;
    }
}

/* -- weapons -- */

static const struct
{
    const char  *name;
    void        (*give)(car_t *car);
    void        (*giveAll)(void);
} g_weapons[] =
{
    { "Mallet", sub_42d4e0 },
    { "Shock wave", sub_42dcd0 },
    { "Shield", sub_42e1e0 },
    { "Invisible", sub_42e370 },
    { "Hammer", sub_42e5b0 },
    { "Bombs", sub_42ea00 },
    { "Trail", sub_42ef00 },
    { "Missiles", sub_42f060 },
    { "Mines", sub_42f380 },
    { "Mallets for all", NULL, sub_42d590 },
    { "Shock waves for all", NULL, sub_42ddf0 },
    { "Hammers for all", NULL, sub_42e630 },
    { "Trails for all", NULL, sub_42f6b0 }
};

static void GiveWeapon(int choice)
{
    if (g_weapons[choice].give)
        g_weapons[choice].give(&g_cars[0]);
    else
    {
        g_weapons[choice].giveAll();
        sub_4270c0();
    }
    if (g_weapons[choice].give == sub_42e1e0)
        g_cars[0].weaponState.shield.unk_8 = 1;
}

/* -- everything unlocked -- */

/* Every frame, because characters come and go. */
static void Unlock(void)
{
    int i;
    int j;

    g_game->unk_65[2] = 1;              /* the cheat for all tracks */
    g_519b64 = 0;
    g_519b1c = 0x1f;                    /* lessons passed */
    for (i = 0; i < 8; i++)
    {
        character_t *character = &g_game->characters[i];

        for (j = 0; j < 3; j++)
        {
            if (character->unk_372[j] < 6)
                character->unk_372[j] = 6;
        }
        for (j = 0; j < CAR_COUNT; j++)
        {
            if (!character->carStats[j].unk_1)
                sub_41ddc0(character, j);
        }
    }
    sub_42f940();
}

/* -- the computer drives -- */

void DebugDrive(void)
{
    car_t *car = &g_cars[0];

    if (g_race.unk_130 || g_race.unk_108)
        return;
    if (!g_debug.drive)
    {
        if (g_debug.drove)
            car->isComputer = 0;
        g_debug.drove = 0;
        return;
    }
    car->isComputer = 1;
    g_debug.drove = 1;
    if (!car->unk_13e)
        car->unk_13e = 0x1000;          /* its speed when it drives: 1.0 */
    /* The game has no drivers for a time trial. */
    if (g_race.unk_e8 && !car->unk_14c && !car->state && !car->unk_148)
        sub_4447d0(car);
}

/* -- the menu's questions -- */

static void __cdecl Run(int command, int choice)
{
    if (WhyNot(command))
        return;
    switch (command)
    {
    case DEBUG_WIN_POINT:
        WinPoint();
        break;
    case DEBUG_WIN_GAME:
        if (g_race.unk_108)
            PassLesson();
        else if (g_race.unk_e4 == 1)
            WinPoints();
        else
            Finish(1);
        break;
    case DEBUG_LAST_LAP:
        g_cars[0].lap = g_cars[0].respawnLap = (s16)(g_race.unk_100 - 1);
        sub_41fcd0(g_cars[0].lap);
        g_race.unk_178 = 1;
        break;
    case DEBUG_FINISH:
        if (g_race.unk_108)
            g_race.unk_10c = 1;
        else if (g_race.unk_e4 == 1)
        {
            g_race.unk_35c = 1;         /* whoever leads wins */
            while (g_race.unk_358 && g_race.unk_150 > 1)
            {
                int cars = g_race.unk_150;

                sub_425690();
                if (g_race.unk_150 == cars)
                    break;
            }
        }
        else
            Finish(0);
        break;
    case DEBUG_TRACK:
        RunTrack(choice);
        break;
    case DEBUG_DRIVE:
        g_debug.drive = !g_debug.drive;
        break;
    case DEBUG_WEAPON:
        GiveWeapon(choice);
        break;
    case DEBUG_UNLOCK:
        g_debug.unlock = 1;
        Unlock();
        break;
    }
}

static int __cdecl IsOn(int command)
{
    return command == DEBUG_DRIVE ? g_debug.drive : command == DEBUG_UNLOCK ? g_debug.unlock : 0;
}

static int __cdecl ChoiceCount(int command)
{
    return command == DEBUG_TRACK ? TRACK_COUNT : command == DEBUG_WEAPON ? COUNT(g_weapons) : 0;
}

static void TrackName(int index, char *name)
{
    char *end;

    sprintf(name, "%s", g_46c5e0[index].name);
    while ((end = strchr(name, '\n')) != NULL)
        *end = ' ';
}

static void __cdecl ChoiceName(int command, int choice, char *name)
{
    if (command == DEBUG_TRACK)
        TrackName(choice, name);
    else if (command == DEBUG_WEAPON)
        strcpy(name, g_weapons[choice].name);
    else
        name[0] = 0;
}

static int __cdecl ChoiceNow(int command)
{
    return command == DEBUG_TRACK && InRace() ? sub_404d20(g_race.track) : -1;
}

static int __cdecl Describe(char *text)
{
    car_t *car = &g_cars[0];
    char name[DEBUG_TEXT];
    char standing[64];
    int place = 0;
    int i;

    if (!InRace())
        return 0;
    TrackName(sub_404d20(g_race.track), name);
    if (g_race.unk_e4 == 1)
        sprintf(standing, "Points %d of %d", g_race.unk_5fc[0], g_race.unk_60c);
    else
    {
        for (i = 0; i < g_race.carCount; i++)
        {
            if (g_race.unk_61c[i] == 0)
                place = g_race.carCount - i;
        }
        if (car->finished)
            sprintf(standing, "Finished, place %d of %d", car->place, g_race.carCount);
        else
            sprintf(standing, "Lap %d of %d, place %d of %d", car->lap + 1, g_race.unk_100, place,
                    g_race.carCount);
    }
    sprintf(text, "%s (%d)\n%s\nSpeed %d of %d\nPosition %d, %d, %d\nOn the track %d of %d\nClock %d.%02d",
            name, g_race.track, standing, car->groundSpeed, car->topSpeed,
            car->world.vx, car->world.vy, car->world.vz, car->progress, g_race.unk_1ac,
            g_race.unk_464 / 100, g_race.unk_464 % 100);
    return 1;
}

static void __cdecl BeforeFrame(void)
{
    if (!g_game)
        return;
    FollowQuickRace();
    if (g_debug.unlock)
        Unlock();
    if (g_4734ec == MODE_RACE && g_debug.mode != MODE_RACE)
        g_race.unk_178 = 0;             /* a new race, whose times count */
    g_debug.mode = g_4734ec;
}

__declspec(dllexport) const debugGame_t *__cdecl DebugGame(void)
{
    static const debugGame_t game =
    {
        WhyNot, Run, IsOn, ChoiceCount, ChoiceName, ChoiceNow, Describe, BeforeFrame, StateSetSound,
        StateWhyNot, StateSave, StateLoad
    };

    return &game;
}
