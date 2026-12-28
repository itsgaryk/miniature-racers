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
static const float FARTHEST = 120;      /* a shape that moves more in one step has jumped; see Farthest */
static const float SIDE_WIDTH = 200;    /* the left and right parts of the picture, for WideSides */
static const float NEARBY = 20;         /* the same for a shape that looks different */
static const size_t MOST_PAIRS = 4000000; /* of shapes that are compared in one step */
static const float IN_PLACE = 1.5f;      /* a shape that moves less is still in the same place */
static const int TOGETHER = 3;          /* shapes that move the same way to count as a group */
static const size_t MOST_WAYS = 8;
static const int NEW_SCREEN = 4;        /* textures loaded in one step when all of them change */

enum commandKind_t { CLEAR, STATE, TEXTURE, FAN, LEAVING, ALL_STATES };

struct Command
{
    commandKind_t kind;
    DWORD a, b;                 /* CLEAR: colour, 1 for the picture and 2 for depth; STATE: number, value;
                                   FAN: first corner, corners; LEAVING: the same, for a shape that only the
                                   picture before has; ALL_STATES: index in states */
    Texture *texture;           /* TEXTURE, FAN and LEAVING */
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
static bool g_sides;                    /* see WideSides */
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

/* Moves a shape that lies in the left or right part of the game's picture out to the edge. */
static void MoveToSide(GameVertex *corners, int count)
{
    float least = corners[0].x, most = corners[0].x;
    for (int i = 1; i < count; i++)
    {
        least = fminf(least, corners[i].x);
        most = fmaxf(most, corners[i].x);
    }
    const float way = most <= SIDE_WIDTH ? -RendererMargin() : least >= GAME_WIDTH - SIDE_WIDTH ? RendererMargin() : 0;
    for (int i = 0; i < count; i++)
        corners[i].x += way;
}

void FrameDrawFan(const GameVertex *vertices, int count)
{
    if (!Recording())
        RendererDrawFan(vertices, count);
    else if (g_recording)
    {
        g_recording->commands.push_back({FAN, (DWORD)g_recording->corners.size(), (DWORD)count, g_now.texture});
        g_recording->corners.insert(g_recording->corners.end(), vertices, vertices + count);
        if (g_sides)
            MoveToSide(g_recording->corners.data() + g_recording->corners.size() - count, count);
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

struct Way
{
    float x, y;
};

/* How far shapes move together in this step. The first is what most of the picture does, such as the
   map behind the menus when it scrolls; others are lists and signs that slide in. */
typedef std::vector<Way> Ways;

/* What slides in has a longer way in a wide picture, in the same time. */
static float Farthest()
{
    return FARTHEST * (GAME_WIDTH + 2 * RendererMargin()) / GAME_WIDTH;
}

/* How far a shape has moved, apart from the scrolling */
static float Distance(const GameVertex *a, const GameVertex *b, DWORD count, float x, float y)
{
    float most = 0;
    for (DWORD i = 0; i < count; i++)
    {
        most = fmaxf(most, fabsf(a[i].x - b[i].x - x));
        most = fmaxf(most, fabsf(a[i].y - b[i].y - y));
    }
    return most;
}

/* What a pair of shapes counts for when two pictures are laid side by side; 0 if they can't be the
   same shape. The same part of a texture counts most, but less the further it is away. Another part
   in the same place, such as the next digit of a clock or the next picture of an animation, counts
   for more than what looks the same but is over at the next sign. What moves together with others is
   in the same place too. moves tells whether the shape can be drawn on the way from one to the other. */
static float Likeness(const Picture *to, const Command *shape, const Picture *from, const Command *old,
                      const Ways &ways, bool *moves)
{
    *moves = true;
    if (shape->b != old->b || shape->b > 8)
        return 0;
    const GameVertex *a = &to->corners[shape->a], *b = &from->corners[old->a];
    bool same = shape->texture == old->texture;
    for (DWORD i = 0; same && shape->texture && i < shape->b; i++)
        same = a[i].u == b[i].u && a[i].v == b[i].v;
    if (same)
    {
        float distance = Distance(a, b, shape->b, 0, 0);
        if (distance > Farthest())
            return 0;
        for (const Way &way : ways)
            distance = fminf(distance, Distance(a, b, shape->b, way.x, way.y));
        return 1 - distance / Farthest() * 0.9f;
    }
    float low[2][2] = {{a[0].x, a[0].y}, {b[0].x, b[0].y}}, high[2][2] = {{a[0].x, a[0].y}, {b[0].x, b[0].y}};
    for (DWORD i = 1; i < shape->b; i++)
    {
        const float corner[2][2] = {{a[i].x, a[i].y}, {b[i].x, b[i].y}};
        for (int s = 0; s < 2; s++)
            for (int k = 0; k < 2; k++)
            {
                low[s][k] = fminf(low[s][k], corner[s][k]);
                high[s][k] = fmaxf(high[s][k], corner[s][k]);
            }
        if (fabsf(a[i].x - b[i].x - (a[0].x - b[0].x)) > 1 || fabsf(a[i].y - b[i].y - (a[0].y - b[0].y)) > 1)
            *moves = false;
    }
    float middle[2];
    for (int k = 0; k < 2; k++)
    {
        const float size = high[0][k] - low[0][k], oldSize = high[1][k] - low[1][k];
        if (size > oldSize * 2 + 4 || oldSize > size * 2 + 4)
            return 0;
        middle[k] = (low[0][k] + high[0][k] - low[1][k] - high[1][k]) / 2;
    }
    float distance = fmaxf(fabsf(middle[0]), fabsf(middle[1]));
    for (const Way &way : ways)
        distance = fminf(distance, fmaxf(fabsf(middle[0] - way.x), fabsf(middle[1] - way.y)));
    return distance > NEARBY ? 0 : 0.6f - distance / NEARBY * 0.4f;
}

/* Lays the shapes of two pictures side by side, and gives for each new one the old one or -1. The
   game draws in much the same order each time, so the order tells which of several equal shapes is
   which: these are the pairs in the same order that count for most together. */
static std::vector<int> Pair(const Picture *to, const std::vector<const Command *> &shapes, const Picture *from,
                             const std::vector<const Command *> &olds, const Ways &ways)
{
    static std::vector<float> best;
    const size_t rows = shapes.size(), columns = olds.size();
    std::vector<int> pairs(rows, -1);
    if (rows * columns > MOST_PAIRS)
        return pairs;
    best.assign((rows + 1) * (columns + 1), 0);
    auto at = [&](size_t i, size_t j) -> float & { return best[i * (columns + 1) + j]; };
    for (size_t i = rows; i-- > 0;)
        for (size_t j = columns; j-- > 0;)
        {
            bool moves;
            const float like = Likeness(to, shapes[i], from, olds[j], ways, &moves);
            at(i, j) = fmaxf(like > 0 ? like + at(i + 1, j + 1) : 0, fmaxf(at(i + 1, j), at(i, j + 1)));
        }
    for (size_t i = 0, j = 0; i < rows && j < columns;)
    {
        if (at(i, j) == at(i + 1, j))
            i++;
        else if (at(i, j) == at(i, j + 1))
            j++;
        else
            pairs[i++] = (int)j++;
    }
    return pairs;
}

/* What a third of the shapes or more have in common is the scrolling. */
static Way FindScroll(const Picture *to, const std::vector<const Command *> &shapes, const Picture *from,
                      const std::vector<const Command *> &olds, const std::vector<int> &pairs)
{
    std::map<std::pair<long, long>, size_t> counts;
    Way scroll = {0, 0};
    size_t most = shapes.size() / 3;
    for (size_t i = 0; i < shapes.size(); i++)
    {
        if (pairs[i] < 0)
            continue;
        const GameVertex &a = to->corners[shapes[i]->a], &b = from->corners[olds[pairs[i]]->a];
        const size_t count = ++counts[{lroundf(a.x - b.x), lroundf(a.y - b.y)}];
        if (count > most)
        {
            most = count;
            scroll = {a.x - b.x, a.y - b.y};
        }
    }
    return scroll;
}

static Key KeyOf(const Picture *picture, const Command *shape)
{
    Key key;
    memset(&key, 0, sizeof(key));
    key.texture = shape->texture;
    key.count = shape->b;
    for (DWORD c = 0; c < shape->b; c++)
    {
        key.places[c * 2] = picture->corners[shape->a + c].u;
        key.places[c * 2 + 1] = picture->corners[shape->a + c].v;
    }
    return key;
}

static bool LeavesScreen(const Picture *from, const Command *shape, const Way &scroll)
{
    bool left = true, right = true, above = true, below = true;
    for (DWORD c = shape->a; c < shape->a + shape->b; c++)
    {
        const float x = from->corners[c].x + scroll.x, y = from->corners[c].y + scroll.y;
        left = left && x <= -RendererMargin();
        right = right && x >= GAME_WIDTH + RendererMargin();
        above = above && y <= 0;
        below = below && y >= GAME_HEIGHT;
    }
    return shape->b <= 8 && (left || right || above || below);
}

/* Finds the shapes from one command to another. */
static void Match(Picture *to, size_t first, size_t end, const Picture *from, size_t fromFirst, size_t fromEnd)
{
    std::vector<const Command *> shapes, olds;
    for (size_t i = first; i < end; i++)
        if (to->commands[i].kind == FAN)
            shapes.push_back(&to->commands[i]);
    for (size_t i = fromFirst; i < fromEnd; i++)
        if (from->commands[i].kind == FAN)
            olds.push_back(&from->commands[i]);

    std::vector<int> pairs = Pair(to, shapes, from, olds, {});
    const Way scroll = FindScroll(to, shapes, from, olds, pairs);
    const bool scrolls = scroll.x || scroll.y;
    std::map<Key, std::vector<size_t>> groups[2];
    for (size_t i = 0; i < shapes.size(); i++)
        if (shapes[i]->b <= 8 && shapes[i]->texture)
            groups[0][KeyOf(to, shapes[i])].push_back(i);
    for (size_t i = 0; i < olds.size(); i++)
        if (olds[i]->b <= 8 && olds[i]->texture)
            groups[1][KeyOf(from, olds[i])].push_back(i);

    /* Shapes that each picture has once show what moves together. */
    Ways ways = {scroll};
    std::map<std::pair<long, long>, int> counts;
    for (const auto &[key, group] : groups[0])
    {
        auto same = groups[1].find(key);
        if (group.size() != 1 || same == groups[1].end() || same->second.size() != 1)
            continue;
        const GameVertex *a = &to->corners[shapes[group[0]]->a], *b = &from->corners[olds[same->second[0]]->a];
        const Way way = {a->x - b->x, a->y - b->y};
        if (Distance(a, b, key.count, 0, 0) <= Farthest() && Distance(a, b, key.count, way.x, way.y) <= 1 &&
            ++counts[{lroundf(way.x), lroundf(way.y)}] == TOGETHER && ways.size() < MOST_WAYS)
            ways.push_back(way);
    }

    /* First what is still in its place, or moved just as the rest did, in any order. */
    std::vector<bool> used(olds.size());
    pairs.assign(shapes.size(), -1);
    for (const auto &[key, group] : groups[0])
    {
        auto same = groups[1].find(key);
        for (size_t i = 0; same != groups[1].end() && i < group.size(); i++)
            for (size_t old : same->second)
                if (!used[old] && Distance(&to->corners[shapes[group[i]]->a], &from->corners[olds[old]->a],
                                           key.count, scroll.x, scroll.y) <= IN_PLACE)
                {
                    pairs[group[i]] = (int)old;
                    used[old] = true;
                    break;
                }
    }

    /* Then the rest, in their order */
    std::vector<const Command *> restShapes, restOlds;
    std::vector<size_t> shapeAt, oldAt;
    for (size_t i = 0; i < shapes.size(); i++)
        if (pairs[i] < 0)
        {
            restShapes.push_back(shapes[i]);
            shapeAt.push_back(i);
        }
    for (size_t i = 0; i < olds.size(); i++)
        if (!used[i])
        {
            restOlds.push_back(olds[i]);
            oldAt.push_back(i);
        }
    const std::vector<int> rest = Pair(to, restShapes, from, restOlds, ways);
    for (size_t i = 0; i < rest.size(); i++)
        if (rest[i] >= 0)
        {
            pairs[shapeAt[i]] = (int)oldAt[rest[i]];
            used[oldAt[rest[i]]] = true;
        }

    /* The sides of a turning model change their order. Those are found by their part of the texture,
       if only one shape in each picture has it. */
    for (const auto &[key, group] : groups[0])
    {
        auto same = groups[1].find(key);
        if (group.size() != 1 || same == groups[1].end() || same->second.size() != 1)
            continue;
        const size_t shape = group[0], old = same->second[0];
        if (pairs[shape] < 0 && !used[old] &&
            Distance(&to->corners[shapes[shape]->a], &from->corners[olds[old]->a], key.count, 0, 0) <= Farthest())
        {
            pairs[shape] = (int)old;
            used[old] = true;
        }
    }

    /* Where the shapes were. What is new came with the scrolling. */
    std::map<std::pair<float, float>, const GameVertex *> moved;
    for (size_t i = 0; i < shapes.size(); i++)
    {
        const Command &shape = *shapes[i];
        bool moves = false;
        if (pairs[i] >= 0)
            Likeness(to, &shape, from, olds[pairs[i]], ways, &moves);
        if (moves)
            memcpy(&to->before[shape.a], &from->corners[olds[pairs[i]]->a], shape.b * sizeof(GameVertex));
        for (DWORD c = shape.a; c < shape.a + shape.b; c++)
        {
            if (moves)
                moved[{to->corners[c].x, to->corners[c].y}] = &to->before[c];
            else
            {
                to->before[c].x -= scroll.x;
                to->before[c].y -= scroll.y;
            }
        }
    }

    /* A side of a turning model that was hidden before: its corners belong to other sides too. */
    for (size_t i = 0; i < shapes.size() && !scrolls; i++)
    {
        const Command &shape = *shapes[i];
        float x = 0, y = 0;
        int known = 0;
        if (pairs[i] >= 0)
            continue;
        for (DWORD c = shape.a; c < shape.a + shape.b; c++)
        {
            auto other = moved.find({to->corners[c].x, to->corners[c].y});
            if (other == moved.end())
                continue;
            x += other->second->x - to->corners[c].x;
            y += other->second->y - to->corners[c].y;
            known++;
        }
        for (DWORD c = shape.a; known >= 2 && c < shape.a + shape.b; c++)
        {
            auto other = moved.find({to->corners[c].x, to->corners[c].y});
            to->before[c].x = other != moved.end() ? other->second->x : to->corners[c].x + x / known;
            to->before[c].y = other != moved.end() ? other->second->y : to->corners[c].y + y / known;
        }
    }

    /* What scrolls off the screen is not in the new picture, but still seen on the way there. */
    if (!scrolls)
        return;
    std::vector<Command> commands(to->commands.begin(), to->commands.begin() + first);
    std::map<size_t, size_t> partner;       /* command: the old shape that it was */
    for (size_t i = 0; i < shapes.size(); i++)
        if (pairs[i] >= 0)
            partner[shapes[i] - to->commands.data()] = pairs[i];
    size_t next = 0;
    for (size_t i = first; i < end; i++)
    {
        auto old = partner.find(i);
        for (; old != partner.end() && next <= old->second; next++)
        {
            if (used[next] || !LeavesScreen(from, olds[next], scroll))
                continue;
            commands.push_back({LEAVING, (DWORD)to->corners.size(), olds[next]->b, olds[next]->texture});
            for (DWORD c = 0; c < olds[next]->b; c++)
            {
                GameVertex corner = from->corners[olds[next]->a + c];
                to->before.push_back(corner);
                corner.x += scroll.x;
                corner.y += scroll.y;
                to->corners.push_back(corner);
            }
        }
        commands.push_back(to->commands[i]);
    }
    commands.insert(commands.end(), to->commands.begin() + end, to->commands.end());
    to->commands.swap(commands);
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

static void DrawBetween(const Picture *picture, const Command &command, float part)
{
    const GameVertex *to = &picture->corners[command.a];
    GameVertex corners[8];
    if (part >= 1 || command.b > 8 || picture->before.empty())
    {
        RendererDrawFan(to, command.b);
        return;
    }
    /* The depth stays that of the new picture: it says what covers what, and two shapes that change
       places would have the same on the way. */
    const GameVertex *from = &picture->before[command.a];
    for (DWORD c = 0; c < command.b; c++)
    {
        corners[c] = to[c];
        corners[c].x = from[c].x + (to[c].x - from[c].x) * part;
        corners[c].y = from[c].y + (to[c].y - from[c].y) * part;
        corners[c].rhw = from[c].rhw + (to[c].rhw - from[c].rhw) * part;
        corners[c].colour = Between(from[c].colour, to[c].colour, part);
        corners[c].specular = Between(from[c].specular, to[c].specular, part);
    }
    RendererDrawFan(corners, command.b);
}

static void Draw(const Picture *picture, size_t first, size_t end, float part)
{
    Texture *texture = NULL;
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
            texture = command.texture;
            TextureSelect(texture);
            break;
        case ALL_STATES:
        {
            const States &states = picture->states[command.a];
            for (DWORD state = 0; state < 256; state++)
                if (states.set[state])
                    RendererSetState(state, states.values[state]);
            texture = states.texture;
            TextureSelect(texture);
            break;
        }
        case LEAVING:
            if (part >= 1)
                break;
            TextureSelect(command.texture);
            DrawBetween(picture, command, part);
            TextureSelect(texture);
            break;
        case FAN:
            DrawBetween(picture, command, part);
            break;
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
    /* A wide picture shows more than the game draws by itself. */
    if (!Smooth() && !(Recording() && RendererMargin()))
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

/* -- a wide picture: platform/wide.c in the game asks -- */

extern "C" int __cdecl WideMargin()
{
    return RendererMargin();
}

/* While this is on, what lies in the left or right part of the 640 x 480 picture moves out to the edge. */
extern "C" void __cdecl WideSides(int on)
{
    g_sides = on;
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
