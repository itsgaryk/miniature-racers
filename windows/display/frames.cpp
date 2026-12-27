/*
 * Draws more pictures than the game makes.
 *
 * The game moves on 25 times a second and draws one picture each time. Its drawing is recorded here
 * instead, and the screen gets pictures between the last two, as often as it refreshes. When the
 * game has made a new picture, the screen still shows the one before it and moves to the new one
 * until the next is due. The original shows a picture just as late, when it starts on the next one,
 * so the game does not answer the controls later than it did.
 *
 *   - Menus and what lies over a race: each shape is found again in the picture before, and drawn
 *     on the way between the two places.
 *   - The race itself: platform/smooth.c in the game draws it again, with everything on the way
 *     between its last two places.
 */
#include <math.h>
#include <string.h>

#include <map>
#include <vector>

#include "display.h"

static const double STEP = 40;          /* milliseconds between two steps of the game */
static const double TOO_LATE = 100;     /* the game is not hurried to catch up with more than this */
static const float FARTHEST = 120;      /* a shape that moves more in one step has jumped */
static const float NEARBY = 40;         /* the same for a shape whose texture changed too */
static const int NEW_SCREEN = 4;        /* textures loaded in one step when all of them change */

enum commandKind_t { CLEAR, STATE, TEXTURE, FAN, ALL_STATES };

struct Command
{
    commandKind_t kind;
    DWORD a, b;                 /* CLEAR: colour, 1 for the picture and 2 for depth; STATE: number, value;
                                   FAN: first corner, corners; ALL_STATES: index in states */
    Texture *texture;           /* TEXTURE and FAN */
};

struct States
{
    DWORD values[256];
    bool set[256];
    Texture *texture;
};

struct Picture
{
    std::vector<Command> commands;
    std::vector<GameVertex> corners;
    std::vector<States> states;
    std::vector<GameVertex> before;     /* where the corners were in the previous picture */
    size_t worldAt;                     /* the command before which the race is drawn */
    bool hasWorld;
    bool whole;                         /* complete, and its textures still exist */

    void Clear()
    {
        commands.clear();
        corners.clear();
        states.clear();
        before.clear();
        hasWorld = whole = false;
    }
};

typedef void(__cdecl *drawWorld_t)(float part);

static Picture g_pictures[4];
static Picture *g_next = &g_pictures[0], *g_new = &g_pictures[1], *g_old = &g_pictures[2];
static Picture *const g_worldPicture = &g_pictures[3];
static Picture *g_recording = g_next;
static States g_now;                    /* the states as the game set them */
static drawWorld_t g_drawWorld;
static bool g_between = true;           /* pictures between those of the game are wanted */
static int g_rate;                      /* the most pictures a second, or 0 */
static double g_turnTime;               /* when the next one may come, if g_rate is below the screen's */
static bool g_jump;                     /* the new picture has nothing to do with the old one */
static int g_texturesLoaded;
static int g_flips;                     /* since the last turn of the main loop */
static bool g_loop;                     /* the main loop runs */
static bool g_ask;                      /* the next question for the time decides about a step */
static double g_stepTime = -1e9;        /* when the last step was due */
static double g_lastStart;              /* when the last picture was started */
static double g_lastShown;              /* when the screen had taken it */
static float g_shownPart = 1;

/* -- recording -- */

void FramesSetRate(int rate)
{
    g_between = rate <= 0 || rate > 1000 / STEP;
    g_rate = rate;
}

/* Whether the drawing is recorded. That also allows it to be shown again. */
static bool Recording()
{
    return RendererRunning();
}

static bool Smooth()
{
    return g_between && Recording();
}

void FrameClear(DWORD colour, bool target, bool depth)
{
    if (!Recording())
        RendererClear(colour, target, depth);
    else if (g_recording)
        g_recording->commands.push_back({CLEAR, colour, (DWORD)(target | depth << 1), NULL});
}

void FrameSetState(DWORD state, DWORD value)
{
    if (state >= 256)
        return;
    g_now.values[state] = value;
    g_now.set[state] = true;
    if (!Recording())
        RendererSetState(state, value);
    else if (g_recording)
        g_recording->commands.push_back({STATE, state, value, NULL});
}

void FrameSelectTexture(Texture *texture)
{
    g_now.texture = texture;
    if (!Recording())
        TextureSelect(texture);
    else if (g_recording)
        g_recording->commands.push_back({TEXTURE, 0, 0, texture});
}

void FrameDrawFan(const GameVertex *vertices, int count)
{
    if (!Recording())
        RendererDrawFan(vertices, count);
    else if (g_recording)
    {
        g_recording->commands.push_back({FAN, (DWORD)g_recording->corners.size(), (DWORD)count, g_now.texture});
        g_recording->corners.insert(g_recording->corners.end(), vertices, vertices + count);
    }
}

static void RecordAllStates(Picture *picture)
{
    picture->commands.push_back({ALL_STATES, (DWORD)picture->states.size(), 0, NULL});
    picture->states.push_back(g_now);
}

void FrameBeginScene()
{
    if (!Recording())
        RendererBeginScene();
}

void FrameTextureLoaded()
{
    g_texturesLoaded++;
}

void FrameTextureGone(Texture *texture)
{
    if (g_now.texture == texture)
        g_now.texture = NULL;
    for (Picture &picture : g_pictures)
    {
        for (const Command &command : picture.commands)
            if (command.texture == texture)
                picture.whole = false;
        for (States &states : picture.states)
            if (states.texture == texture)
                states.texture = NULL;
    }
}

/* -- finding the shapes of a picture in the one before -- */

struct Key
{
    Texture *texture;
    DWORD count;
    float places[16];           /* in the texture */
    bool operator<(const Key &other) const { return memcmp(this, &other, sizeof(*this)) < 0; }
};

static float Distance(const GameVertex *a, const GameVertex *b, DWORD count)
{
    float most = 0;
    for (DWORD i = 0; i < count; i++)
    {
        most = fmaxf(most, fabsf(a[i].x - b[i].x));
        most = fmaxf(most, fabsf(a[i].y - b[i].y));
    }
    return most;
}

static std::map<Key, std::vector<const Command *>> Group(const Picture *picture, size_t first, size_t end,
                                                         const std::vector<bool> *skip, bool withPlaces)
{
    std::map<Key, std::vector<const Command *>> groups;
    for (size_t i = first; i < end; i++)
    {
        const Command &command = picture->commands[i];
        if (command.kind != FAN || command.b > 8 || (skip && (*skip)[i]))
            continue;
        Key key;
        memset(&key, 0, sizeof(key));
        key.texture = command.texture;
        key.count = command.b;
        if (withPlaces && command.texture)
            for (DWORD c = 0; c < command.b; c++)
            {
                key.places[c * 2] = picture->corners[command.a + c].u;
                key.places[c * 2 + 1] = picture->corners[command.a + c].v;
            }
        groups[key].push_back(&command);
    }
    return groups;
}

/* Finds the shapes from one command to another. */
static void Match(Picture *to, size_t first, size_t end, const Picture *from, size_t fromFirst, size_t fromEnd)
{
    std::vector<bool> found(to->commands.size()), used(from->commands.size());
    auto take = [&](const Command *shape, const Command *old) {
        found[shape - to->commands.data()] = true;
        used[old - from->commands.data()] = true;
        memcpy(&to->before[shape->a], &from->corners[old->a], shape->b * sizeof(GameVertex));
    };
    for (bool withPlaces : {true, false})
    {
        const float farthest = withPlaces ? FARTHEST : NEARBY;
        auto shapes = Group(to, first, end, &found, withPlaces);
        auto olds = Group(from, fromFirst, fromEnd, &used, withPlaces);
        for (auto &[key, group] : shapes)
        {
            auto same = olds.find(key);
            if (same == olds.end())
                continue;
            std::vector<const Command *> &old = same->second;
            bool inOrder = old.size() == group.size();
            for (size_t i = 0; inOrder && i < group.size(); i++)
                inOrder = Distance(&to->corners[group[i]->a], &from->corners[old[i]->a], key.count) <= farthest;
            for (size_t i = 0; i < group.size(); i++)
            {
                size_t best = old.size();
                float distance = farthest;
                for (size_t j = inOrder ? i : 0; j < (inOrder ? i + 1 : old.size()); j++)
                {
                    if (used[old[j] - from->commands.data()])
                        continue;
                    const float d = Distance(&to->corners[group[i]->a], &from->corners[old[j]->a], key.count);
                    if (d <= distance)
                    {
                        distance = d;
                        best = j;
                    }
                }
                if (best < old.size())
                    take(group[i], old[best]);
            }
        }
    }

    /* A side of a turning model that was hidden before: its corners belong to other sides too. */
    std::map<std::pair<float, float>, const GameVertex *> moved;
    for (size_t i = first; i < end; i++)
        if (found[i])
            for (DWORD c = to->commands[i].a; c < to->commands[i].a + to->commands[i].b; c++)
                moved[{to->corners[c].x, to->corners[c].y}] = &to->before[c];
    for (size_t i = first; i < end; i++)
    {
        const Command &shape = to->commands[i];
        if (shape.kind != FAN || found[i])
            continue;
        float x = 0, y = 0;
        int known = 0;
        for (int pass = 0; pass < 2; pass++)
            for (DWORD c = shape.a; c < shape.a + shape.b; c++)
            {
                const GameVertex &corner = to->corners[c];
                auto other = moved.find({corner.x, corner.y});
                if (other != moved.end() && pass == 0)
                {
                    to->before[c].x = other->second->x;
                    to->before[c].y = other->second->y;
                    x += to->before[c].x - corner.x;
                    y += to->before[c].y - corner.y;
                    known++;
                }
                else if (other == moved.end() && pass == 1 && known >= 2)
                {
                    to->before[c].x = corner.x + x / known;
                    to->before[c].y = corner.y + y / known;
                }
            }
        if (known == 1)
            memcpy(&to->before[shape.a], &to->corners[shape.a], shape.b * sizeof(GameVertex));
    }
}

/* -- drawing -- */

static DWORD Between(DWORD a, DWORD b, float part)
{
    DWORD colour = 0;
    for (int shift = 0; shift < 32; shift += 8)
    {
        const int from = a >> shift & 0xff, to = b >> shift & 0xff;
        colour |= (DWORD)(from + lroundf((to - from) * part)) << shift;
    }
    return colour;
}

static void Draw(const Picture *picture, size_t first, size_t end, float part)
{
    for (size_t i = first; i < end; i++)
    {
        const Command &command = picture->commands[i];
        switch (command.kind)
        {
        case CLEAR:
            RendererClear(command.a, command.b & 1, command.b & 2);
            break;
        case STATE:
            RendererSetState(command.a, command.b);
            break;
        case TEXTURE:
            TextureSelect(command.texture);
            break;
        case ALL_STATES:
        {
            const States &states = picture->states[command.a];
            for (DWORD state = 0; state < 256; state++)
                if (states.set[state])
                    RendererSetState(state, states.values[state]);
            TextureSelect(states.texture);
            break;
        }
        case FAN:
        {
            const GameVertex *to = &picture->corners[command.a];
            GameVertex corners[8];
            if (part >= 1 || command.b > 8 || picture->before.empty())
            {
                RendererDrawFan(to, command.b);
                break;
            }
            const GameVertex *from = &picture->before[command.a];
            for (DWORD c = 0; c < command.b; c++)
            {
                corners[c] = to[c];
                corners[c].x = from[c].x + (to[c].x - from[c].x) * part;
                corners[c].y = from[c].y + (to[c].y - from[c].y) * part;
                corners[c].z = from[c].z + (to[c].z - from[c].z) * part;
                corners[c].rhw = from[c].rhw + (to[c].rhw - from[c].rhw) * part;
                corners[c].colour = Between(from[c].colour, to[c].colour, part);
                corners[c].specular = Between(from[c].specular, to[c].specular, part);
            }
            RendererDrawFan(corners, command.b);
            break;
        }
        }
    }
}

/* Shows the picture that lies this part of the way from the old one to the new one. */
static void Show(float part)
{
    if (!g_new->whole)
        return;
    const double start = g_lastStart = Now();
    RendererBeginScene();
    if (g_new->hasWorld && g_drawWorld)
    {
        Draw(g_new, 0, g_new->worldAt, part);
        const States now = g_now;
        g_worldPicture->Clear();
        g_recording = g_worldPicture;
        g_drawWorld(part);
        g_recording = g_next;
        g_now = now;
        Draw(g_worldPicture, 0, g_worldPicture->commands.size(), 1);
        Draw(g_new, g_new->worldAt, g_new->commands.size(), part);
    }
    else
        Draw(g_new, 0, g_new->commands.size(), part);
    DebugDrawOver();
    RendererEndScene();
    const double drawn = Now();
    RendererPresent();
    g_lastShown = Now();
    g_shownPart = part;
    CountPicture(drawn - start, g_lastShown - drawn);
}

void FrameEndScene()
{
    if (!Recording())
    {
        RendererEndScene();
        return;
    }
    Picture *oldest = g_old;
    g_old = g_new;
    g_new = g_next;
    g_next = g_recording = oldest;
    g_new->whole = true;
    g_new->before = g_new->corners;
    g_jump = !Smooth() || !g_old->whole || g_old->hasWorld != g_new->hasWorld || g_texturesLoaded >= NEW_SCREEN;
    g_texturesLoaded = 0;
    if (!g_jump)
    {
        const size_t split = g_new->hasWorld ? g_new->worldAt : 0, oldSplit = g_old->hasWorld ? g_old->worldAt : 0;
        Match(g_new, split, g_new->commands.size(), g_old, oldSplit, g_old->commands.size());
    }
    g_shownPart = Smooth() ? 0 : 1;
    g_next->Clear();
    RecordAllStates(g_next);
}

bool FrameFlip()
{
    if (!Recording())
    {
        CountStep();
        return false;
    }
    if (!Smooth())
    {
        CountStep();
        Show(1);
        return true;
    }
    /* The first of a turn shows the picture of the turn before, which FrameTurn has done. */
    if (!g_loop || g_flips++)
        Show(1);
    return true;
}

/* -- the race -- */

/* The game calls this before it draws the race, and says how to draw it again. Returns whether it
   will be asked to. What it draws until SmoothWorldEnd is not needed then. */
extern "C" int __cdecl SmoothWorld(drawWorld_t draw)
{
    if (!Smooth())
        return 0;
    g_drawWorld = draw;
    g_next->hasWorld = true;
    g_recording = NULL;
    return 1;
}

extern "C" void __cdecl SmoothWorldEnd()
{
    if (g_recording || !g_next->hasWorld)
        return;
    g_recording = g_next;
    g_next->worldAt = g_next->commands.size();
    RecordAllStates(g_next);
}

/* -- time -- */

void FrameTurn()
{
    g_loop = true;
    g_ask = true;
    g_flips = 0;
    if (!Smooth() || !g_new->whole || g_shownPart >= 1)
        return;
    const double now = Now(), game = GameNow();
    const double refresh = 1000.0 / RendererRefreshRate();
    if (game - g_stepTime >= STEP && g_shownPart > 0)
        return;                 /* the next step comes first */
    /* Showing a picture normally waits for the screen. This is for when it does not. */
    if (now - g_lastStart < refresh * 0.8 - 1)
        return;
    if (g_rate > 0 && g_rate < RendererRefreshRate())
    {
        if (now < g_turnTime)
            return;
        const double turn = 1000.0 / g_rate;
        g_turnTime = now - g_turnTime > turn ? now + turn : g_turnTime + turn;
    }
    /* The screen takes the pictures at even times, so they must show even times too. */
    const double early = now - g_lastShown < refresh ? (now - g_lastShown) * GameSpeed() : 0;
    const double part = (game - early - g_stepTime) / STEP;
    Show(g_jump || part >= 1 ? 1 : part < 0 ? 0 : (float)part);
}

void FrameFinish()
{
    if (Smooth() && g_loop && g_shownPart < 1)
        Show(1);
}

DWORD FrameTime()
{
    const double now = GameNow();
    if (!g_ask || !Smooth())
        return (DWORD)(LONGLONG)now;
    g_ask = false;
    if (now - g_stepTime < STEP)
        return (DWORD)(LONGLONG)now;
    /* Steps are due every 40 ms, also if the screen made this one wait. */
    g_stepTime = now - g_stepTime > STEP + TOO_LATE ? floor(now) : g_stepTime + STEP;
    CountStep();
    return (DWORD)(LONGLONG)g_stepTime;
}

void FrameShowAgain()
{
    if (Recording())
        Show(g_shownPart);
    else if (HDC dc = GetDC(GameWindow()))
    {
        if (g_repaint)
            g_repaint(dc);
        ReleaseDC(GameWindow(), dc);
    }
}

void FrameStartAt(double time)
{
    SetGameTime(time);
    g_stepTime = floor(time);
    g_shownPart = 1;
    for (Picture &picture : g_pictures)
        picture.whole = false;
}
