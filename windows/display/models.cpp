/*
 * Shows a 3D model in place of a character's video, at the full size of the output.
 *
 * The videos are 96 x 128 dots. The game copies each picture of a video into a page of textures and
 * draws it as a rectangle. If there is a model for the video, this file draws the same moment of it
 * into a texture of its own, and renderer.cpp uses that for the rectangle. The video keeps running:
 * its sound and its timing stay the game's, and the model follows the number of the picture.
 *
 * The models are files, characters\<folder of the video>.model beside the program. This project
 * doesn't supply any. Without one, or for a video that the file doesn't have, the video is shown.
 *
 *   char magic[8] = "MRMODEL2"; u32 materials, corners, triangles, stills, clips;
 *   Material[]; Corner[]; u32 triangles[][3]; Still[];
 *   for each clip: ClipHeader; then for each picture: float open; float bones[][3][4];
 *
 * A still is a picture of the character that is not a video, such as those on the character choice's
 * film. The file says where it is in its page of textures and has a checksum to know it by.
 *
 * Lengths are in dots of the video, y points up and z to the viewer.
 */
#include <d3d9.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "display.h"

static const char MAGIC[8] = {'M', 'R', 'M', 'O', 'D', 'E', 'L', '2'};
static const DWORD MOST = 1 << 20;          /* corners, triangles or pictures in a file that is not broken */
static const int SHADOW_SIZE = 320;         /* of the shadows that parts of a model cast on each other */
static const float SHADOW_REACH = 200;      /* how much the shadow map covers */
static const float SHADOW_SLACK = 1.0f;     /* else a surface shades itself, */
static const float SHADOW_LEAN = 1.3f;      /* more so where it leans away from the light, */
static const float MOST_SLACK = 4.0f;       /* up to this much */
static const int LARGEST = 2048;

struct Material
{
    float colour[3];            /* 0 to 255 */
    float shine, sharpness;     /* of the highlight; a sharpness below 0 is for what casts no shadow */
};

struct Corner
{
    float place[3], normal[3];
    float openPlace[3], openNormal[3];      /* with the mouth wide open */
    float weight;                           /* of the first bone; the rest is the second's */
    BYTE bones[2];
    WORD material;
};

struct ClipHeader
{
    char name[16];              /* the video's file, without folder and .smk */
    DWORD pictures, bones;
    float rate;                 /* pictures a second */
    float width, height;        /* of the video */
    float centre[2];            /* where x = 0, y = 0 is in it, from the top left */
    float distance;             /* of the camera from z = 0 */
    float light[3], ambient;
    float wall;                 /* the z of the background */
    float edge[2];              /* the background has the second colour below y = edge[0] + edge[1] * x */
    float colours[2][3];
    float shade;                /* how bright the background is in the shadow */
};

struct Still
{
    DWORD left, top, width, height;
    DWORD sum;                  /* FNV-1a of its pixels */
    DWORD picture;              /* the one of the clip that looks the same */
    char clip[16];
};

struct Clip
{
    ClipHeader header;
    std::vector<float> poses;
    size_t PoseSize() const { return 1 + header.bones * 12; }
};

struct Model
{
    std::vector<Material> materials;
    std::vector<Corner> corners;
    std::vector<DWORD> triangles;
    std::vector<Still> stills;
    std::map<std::string, Clip> clips;
};

/* smackw32.dll's description of a video, as far as it is needed (see include/video.h) */
struct Smack
{
    DWORD version, width, height, frames;
    BYTE unknown[0x364];
    DWORD frame;                /* the picture that SmackDoFrame makes next */
};
static_assert(offsetof(Smack, frame) == 0x374);

typedef Smack *(WINAPI *open_t)(const char *, DWORD, DWORD);
typedef DWORD(WINAPI *doFrame_t)(Smack *);
typedef void(WINAPI *toBuffer_t)(Smack *, DWORD, DWORD, DWORD, DWORD, void *, DWORD);

static open_t g_open;
static doFrame_t g_doFrame;
static toBuffer_t g_toBuffer;

/* The video that was opened last */
static struct
{
    Smack *smack;
    std::shared_ptr<const Model> model;
    const Clip *clip;
    const BYTE *page;           /* where its pictures go, or NULL */
    int left, top, width, height;
} g_video;

/* The last picture of a video, also after its end */
static struct
{
    std::shared_ptr<const Model> model;
    const Clip *clip;
    std::vector<BYTE> pixels;
    int left, top, width, height;
    DWORD picture;
    double since;
} g_shown;

/* A picture of a model, drawn at the size it is seen at */
struct View
{
    std::shared_ptr<const Model> model;     /* keeps the clip */
    const Clip *clip;
    int width, height;          /* of the video or still */
    float dots;                 /* pixels of the output for each of its dots, as last seen; 0 if not yet */
    float position;             /* in the clip */
    IDirect3DTexture9 *texture;
    int textureWidth, textureHeight;
    float drawnPosition;
    const Clip *drawnClip;
};

/* Where a page of textures has something that a model stands in for */
struct Spot
{
    int left, top, width, height;
    View *view;
};

static View g_videoView;
static std::map<std::pair<const Clip *, DWORD>, View> g_stillViews;
static std::map<const Texture *, std::vector<Spot>> g_spots;

/* -- files -- */

template <typename T> static bool Read(FILE *file, T *to, size_t count)
{
    return fread(to, sizeof(T), count, file) == count;
}

static std::shared_ptr<const Model> ReadModel(FILE *file)
{
    char magic[8];
    DWORD counts[5];
    auto model = std::make_shared<Model>();
    if (!Read(file, magic, 8) || memcmp(magic, MAGIC, 8) || !Read(file, counts, 5) ||
        *std::max_element(counts, counts + 5) > MOST)
        return NULL;
    model->materials.resize(counts[0]);
    model->corners.resize(counts[1]);
    model->triangles.resize(counts[2] * 3);
    model->stills.resize(counts[3]);
    if (!Read(file, model->materials.data(), counts[0]) || !Read(file, model->corners.data(), counts[1]) ||
        !Read(file, model->triangles.data(), model->triangles.size()) ||
        !Read(file, model->stills.data(), counts[3]))
        return NULL;
    BYTE bones = 0;
    for (const Corner &corner : model->corners)
    {
        bones = std::max({bones, corner.bones[0], corner.bones[1]});
        if (corner.material >= counts[0])
            return NULL;
    }
    for (DWORD corner : model->triangles)
        if (corner >= counts[1])
            return NULL;
    for (DWORD i = 0; i < counts[4]; i++)
    {
        Clip clip;
        if (!Read(file, &clip.header, 1) || !clip.header.pictures || clip.header.pictures > MOST ||
            clip.header.bones <= bones || clip.header.bones > 256 || clip.header.width < 1 || clip.header.height < 1)
            return NULL;
        clip.header.name[sizeof(clip.header.name) - 1] = 0;
        clip.poses.resize(clip.header.pictures * clip.PoseSize());
        if (!Read(file, clip.poses.data(), clip.poses.size()))
            return NULL;
        const std::string name = clip.header.name;
        model->clips[name] = std::move(clip);
    }
    for (Still &still : model->stills)
    {
        still.clip[sizeof(still.clip) - 1] = 0;
        if (still.left > (DWORD)TEXTURE_SIZE || still.width > TEXTURE_SIZE - still.left || !still.width ||
            still.top > (DWORD)TEXTURE_SIZE || still.height > TEXTURE_SIZE - still.top || !still.height)
            return NULL;
    }
    return model;
}

/* All models, by the folder of their videos */
static const std::map<std::string, std::shared_ptr<const Model>> &Models()
{
    static std::map<std::string, std::shared_ptr<const Model>> models;
    static bool read;
    if (read)
        return models;
    read = true;
    char path[MAX_PATH] = "";
    GetModuleFileNameA(NULL, path, sizeof(path));
    std::string folder(path);
    folder = folder.substr(0, folder.rfind('\\') + 1) + "characters\\";
    WIN32_FIND_DATAA found;
    HANDLE search = FindFirstFileA((folder + "*.model").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE)
        return models;
    do
    {
        const double start = Now();
        std::string name(found.cFileName);
        for (char &c : name)
            c = (char)tolower((unsigned char)c);
        name = name.substr(0, name.rfind('.'));
        FILE *file = fopen((folder + found.cFileName).c_str(), "rb");
        std::shared_ptr<const Model> model = file ? ReadModel(file) : NULL;
        if (file)
            fclose(file);
        if (!model)
        {
            Log("Model %s is broken", name.c_str());
            continue;
        }
        models[name] = model;
        Log("Model %s: %u triangles, read in %.0f ms", name.c_str(), (unsigned)model->triangles.size() / 3,
            Now() - start);
    } while (FindNextFileA(search, &found));
    FindClose(search);
    return models;
}

/* -- following the video -- */

static Smack *WINAPI OpenVideo(const char *name, DWORD flags, DWORD extra)
{
    Smack *smack = g_open(name, flags, extra);
    g_video = {};
    if (!smack)
        return NULL;
    /* ...\streams\<character>\<clip>.smk */
    std::string path(name);
    for (char &c : path)
        c = (char)tolower((unsigned char)c);
    const size_t file = path.rfind('\\'), folder = file ? path.rfind('\\', file - 1) : file, end = path.rfind(".smk");
    g_video.smack = smack;
    if (file == std::string::npos || folder == std::string::npos || end == std::string::npos || end < file)
        return smack;
    auto model = Models().find(path.substr(folder + 1, file - folder - 1));
    if (model != Models().end())
    {
        g_video.model = model->second;
        auto clip = g_video.model->clips.find(path.substr(file + 1, end - file - 1));
        g_video.clip = clip == g_video.model->clips.end() ? NULL : &clip->second;
    }
    return smack;
}

static void WINAPI SendVideoTo(Smack *smack, DWORD left, DWORD top, DWORD pitch, DWORD height, void *buffer,
                               DWORD flags)
{
    g_toBuffer(smack, left, top, pitch, height, buffer, flags);
    if (smack != g_video.smack || pitch != (DWORD)TEXTURE_SIZE || left + smack->width > (DWORD)TEXTURE_SIZE ||
        top + smack->height > (DWORD)TEXTURE_SIZE)
        return;
    g_video.page = (const BYTE *)buffer;
    g_video.left = left;
    g_video.top = top;
    g_video.width = smack->width;
    g_video.height = smack->height;
}

static DWORD WINAPI MakePicture(Smack *smack)
{
    const DWORD picture = smack->frame;
    const DWORD result = g_doFrame(smack);
    if (smack != g_video.smack || !g_video.page)
        return result;
    g_shown.model = g_video.model;
    g_shown.clip = g_video.clip;
    g_shown.left = g_video.left;
    g_shown.top = g_video.top;
    g_shown.width = g_video.width;
    g_shown.height = g_video.height;
    g_shown.picture = picture;
    g_shown.since = Now();
    g_shown.pixels.resize(g_shown.width * g_shown.height);
    for (int y = 0; y < g_shown.height; y++)
        memcpy(&g_shown.pixels[y * g_shown.width],
               g_video.page + (g_shown.top + y) * TEXTURE_SIZE + g_shown.left, g_shown.width);
    return result;
}

void ReplaceVideos()
{
    HMODULE library = GetModuleHandleW(L"smackw32.dll");
    if (!library)
        return;
    g_open = (open_t)(void *)GetProcAddress(library, MAKEINTRESOURCEA(14));
    g_doFrame = (doFrame_t)(void *)GetProcAddress(library, MAKEINTRESOURCEA(19));
    g_toBuffer = (toBuffer_t)(void *)GetProcAddress(library, MAKEINTRESOURCEA(23));
    if (!g_open || !g_doFrame || !g_toBuffer)
        return;
    ReplaceImport("smackw32.dll", MAKEINTRESOURCEA(14), (void *)OpenVideo);
    ReplaceImport("smackw32.dll", MAKEINTRESOURCEA(19), (void *)MakePicture);
    ReplaceImport("smackw32.dll", MAKEINTRESOURCEA(23), (void *)SendVideoTo);
}

static bool ShowsVideo(const BYTE *page)
{
    if (!g_shown.clip || g_shown.pixels.empty())
        return false;
    for (int y = 0; y < g_shown.height; y++)
        if (memcmp(page + (g_shown.top + y) * TEXTURE_SIZE + g_shown.left, &g_shown.pixels[y * g_shown.width],
                   g_shown.width))
            return false;
    return true;
}

static bool ShowsStill(const BYTE *page, const Still &still)
{
    DWORD sum = 2166136261u;
    for (DWORD y = still.top; y < still.top + still.height; y++)
        for (DWORD x = still.left; x < still.left + still.width; x++)
            sum = (sum ^ page[y * TEXTURE_SIZE + x]) * 16777619u;
    return sum == still.sum;
}

void FindModelPictures(const Texture *texture, const BYTE *page)
{
    std::vector<Spot> spots;
    if (ShowsVideo(page))
    {
        g_videoView.width = g_shown.width;
        g_videoView.height = g_shown.height;
        spots.push_back({g_shown.left, g_shown.top, g_shown.width, g_shown.height, &g_videoView});
    }
    for (const auto &[name, model] : Models())
        for (const Still &still : model->stills)
        {
            auto clip = model->clips.find(still.clip);
            if (clip == model->clips.end() || !ShowsStill(page, still))
                continue;
            View &view = g_stillViews[{&clip->second, still.picture}];
            view.model = model;
            view.clip = &clip->second;
            view.position = std::min(still.picture, clip->second.header.pictures - 1);
            view.width = still.width;
            view.height = still.height;
            spots.push_back({(int)still.left, (int)still.top, (int)still.width, (int)still.height, &view});
        }
    if (spots.empty())
        g_spots.erase(texture);
    else
        g_spots[texture] = std::move(spots);
}

void ForgetModelPictures(const Texture *texture)
{
    g_spots.erase(texture);
}

/* -- drawing -- */

struct Vector
{
    float x, y, z;
};

static Vector operator*(const Vector &a, float b) { return {a.x * b, a.y * b, a.z * b}; }
static Vector operator+(const Vector &a, const Vector &b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
static float Dot(const Vector &a, const Vector &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static Vector Unit(const Vector &a) { return a * (1 / sqrtf(std::max(Dot(a, a), 1e-12f))); }

/* The corners in their places at one moment */
static void Pose(const Model &model, const Clip &clip, float position, std::vector<Vector> &places,
                 std::vector<Vector> &normals)
{
    const size_t size = clip.PoseSize();
    const DWORD first = std::min((DWORD)position, clip.header.pictures - 1);
    const DWORD second = std::min(first + 1, clip.header.pictures - 1);
    const float part = std::min(position - first, 1.0f);
    std::vector<float> pose(size);
    for (size_t i = 0; i < size; i++)
        pose[i] = clip.poses[first * size + i] * (1 - part) + clip.poses[second * size + i] * part;
    const float open = pose[0], shut = 1 - open;

    places.resize(model.corners.size());
    normals.resize(model.corners.size());
    for (size_t i = 0; i < model.corners.size(); i++)
    {
        const Corner &corner = model.corners[i];
        const float *a = &pose[1 + corner.bones[0] * 12], *b = &pose[1 + corner.bones[1] * 12];
        float bone[12], place[3], normal[3];
        for (int k = 0; k < 12; k++)
            bone[k] = a[k] * corner.weight + b[k] * (1 - corner.weight);
        for (int k = 0; k < 3; k++)
        {
            place[k] = corner.place[k] * shut + corner.openPlace[k] * open;
            normal[k] = corner.normal[k] * shut + corner.openNormal[k] * open;
        }
        const Vector at = {place[0], place[1], place[2]}, up = {normal[0], normal[1], normal[2]};
        const Vector rows[3] = {{bone[0], bone[1], bone[2]}, {bone[4], bone[5], bone[6]}, {bone[8], bone[9], bone[10]}};
        places[i] = {Dot(rows[0], at) + bone[3], Dot(rows[1], at) + bone[7], Dot(rows[2], at) + bone[11]};
        normals[i] = Unit({Dot(rows[0], up), Dot(rows[1], up), Dot(rows[2], up)});
    }
}

/* How much of the light reaches each corner: 0 to 1 */
static void CastShadows(const Model &model, const std::vector<Vector> &places,
                        const std::vector<Vector> &normals, const Vector &light, std::vector<float> &lit)
{
    static std::vector<float> nearest;
    const std::vector<DWORD> &triangles = model.triangles;
    const float scale = SHADOW_SIZE / SHADOW_REACH;
    const Vector side = Unit({light.z, 0, -light.x});
    const Vector up = {light.y * side.z, light.z * side.x - light.x * side.z, -light.y * side.x};
    static std::vector<Vector> seen;
    seen.resize(places.size());
    for (size_t i = 0; i < places.size(); i++)
        seen[i] = {Dot(places[i], side) * scale + SHADOW_SIZE / 2, Dot(places[i], up) * scale + SHADOW_SIZE / 2,
                   Dot(places[i], light)};
    nearest.assign(SHADOW_SIZE * SHADOW_SIZE, -1e9f);
    for (size_t i = 0; i < triangles.size(); i += 3)
    {
        if (model.materials[model.corners[triangles[i]].material].sharpness < 0)
            continue;
        const Vector &a = seen[triangles[i]], &b = seen[triangles[i + 1]], &c = seen[triangles[i + 2]];
        /* from the first middle of a square inside to the last; most triangles have none */
        const int left = (int)std::max(0.0f, std::min(a.x, std::min(b.x, c.x)) + 0.5f),
                  right = (int)std::min(SHADOW_SIZE - 0.5f, std::max(a.x, std::max(b.x, c.x)) + 0.5f) - 1,
                  top = (int)std::max(0.0f, std::min(a.y, std::min(b.y, c.y)) + 0.5f),
                  bottom = (int)std::min(SHADOW_SIZE - 0.5f, std::max(a.y, std::max(b.y, c.y)) + 0.5f) - 1;
        if (left > right || top > bottom)
            continue;
        const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
        if (area < 1e-9f && area > -1e-9f)
            continue;
        const float share = 1 / area;
        for (int y = top; y <= bottom; y++)
            for (int x = left; x <= right; x++)
            {
                const float px = x + 0.5f, py = y + 0.5f;
                const float u = ((c.x - b.x) * (py - b.y) - (c.y - b.y) * (px - b.x)) * share;
                const float v = ((a.x - c.x) * (py - c.y) - (a.y - c.y) * (px - c.x)) * share;
                if (u < 0 || v < 0 || u + v > 1)
                    continue;
                float &depth = nearest[y * SHADOW_SIZE + x];
                depth = std::max(depth, u * a.z + v * b.z + (1 - u - v) * c.z);
            }
    }
    lit.resize(places.size());
    for (size_t i = 0; i < places.size(); i++)
    {
        lit[i] = 1;
        if (!(seen[i].x >= 2 && seen[i].y >= 2 && seen[i].x < SHADOW_SIZE - 2 && seen[i].y < SHADOW_SIZE - 2))
            continue;
        const float facing = Dot(normals[i], light);
        if (facing <= 0)
            continue;           /* no light on it anyway */
        const float lean = std::sqrt(std::max(0.0f, 1 - facing * facing)) / facing;
        const float limit = seen[i].z + std::min(SHADOW_SLACK + SHADOW_LEAN * lean, MOST_SLACK);
        /* three squares each way around the corner, those at the ends counted in part */
        const int x = (int)(seen[i].x - 0.5f), y = (int)(seen[i].y - 0.5f);
        const float right = seen[i].x - 0.5f - x, below = seen[i].y - 0.5f - y;
        const float across[4] = {1 - right, 1, 1, right}, down[4] = {1 - below, 1, 1, below};
        float free = 0;
        for (int row = 0; row < 4; row++)
            for (int column = 0; column < 4; column++)
                if (nearest[(y + row - 1) * SHADOW_SIZE + x + column - 1] <= limit)
                    free += down[row] * across[column];
        lit[i] = free / 9;
    }
}

struct Point                    /* D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR */
{
    float x, y, z, rhw;
    DWORD colour, shine;
};

static DWORD Colour(float red, float green, float blue)
{
    auto level = [](float value) { return (DWORD)std::clamp(value + 0.5f, 0.0f, 255.0f); };
    return D3DCOLOR_XRGB(level(red), level(green), level(blue));
}

/* Draws all of it into the render target that is set. */
static void DrawModel(IDirect3DDevice9 *device, const Model &model, const Clip &clip, float position, float width,
                      float height)
{
    static std::vector<Vector> places, normals;
    static std::vector<float> lit;
    static std::vector<Point> points;
    const ClipHeader &header = clip.header;
    const Vector light = Unit({header.light[0], header.light[1], header.light[2]});
    const float scaleX = width / header.width, scaleY = height / header.height;
    /* what lies between is drawn: from half the camera's distance to twice as far, behind the background */
    const float nearest = 1 / (header.distance / 2), farthest = 1 / (header.distance * 2);
    auto project = [&](const Vector &place) {
        const float rhw = 1 / std::max(header.distance - place.z, 1.0f), size = header.distance * rhw;
        return Point{(header.centre[0] + place.x * size) * scaleX - 0.5f,
                     (header.centre[1] - place.y * size) * scaleY - 0.5f,
                     std::clamp((nearest - rhw) / (nearest - farthest), 0.0f, 1.0f), rhw, 0, 0};
    };

    Pose(model, clip, position, places, normals);
    CastShadows(model, places, normals, light, lit);

    const DWORD count = (DWORD)places.size(), triangles = (DWORD)model.triangles.size() / 3;
    device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR);
    device->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                  Colour(header.colours[0][0], header.colours[0][1], header.colours[0][2]) | 0xff000000, 1, 0);

    /* the lower part of the background, from its edge to far below */
    const DWORD lower = Colour(header.colours[1][0], header.colours[1][1], header.colours[1][2]);
    Point floor[4];
    for (int i = 0; i < 4; i++)
    {
        const float x = i == 0 || i == 3 ? -header.centre[0] : header.width - header.centre[0];
        const float y = i < 2 ? header.edge[0] + header.edge[1] * x : -4 * header.height;
        floor[i] = {(header.centre[0] + x) * scaleX - 0.5f, (header.centre[1] - y) * scaleY - 0.5f, 1, 1, lower, 0};
    }
    device->SetRenderState(D3DRS_ZENABLE, FALSE);
    device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, floor, sizeof(Point));

    /* The shadow on it: the model pressed flat. All of it has the same depth, so that no place gets
       darker twice. */
    points.resize(count);
    const DWORD shade = Colour(header.shade * 255, header.shade * 255, header.shade * 255);
    for (DWORD i = 0; i < count; i++)
    {
        points[i] = project(places[i] + light * (std::min(header.wall - places[i].z, 0.0f) / std::max(light.z, 0.1f)));
        points[i].z = 0.999f;
        points[i].colour = shade;
    }
    device->SetRenderState(D3DRS_ZENABLE, TRUE);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    device->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, count, triangles, model.triangles.data(), D3DFMT_INDEX32,
                                   points.data(), sizeof(Point));
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

    /* The background never covers the model: a head that is thrown back reaches behind it. */
    device->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0, 1, 0);
    for (DWORD i = 0; i < count; i++)
    {
        const Material &material = model.materials[model.corners[i].material];
        const Vector view = Unit({-places[i].x, -places[i].y, header.distance - places[i].z});
        const float bright = header.ambient +
                             (1 - header.ambient) * std::max(Dot(normals[i], light), 0.0f) * lit[i];
        const float along = std::max(Dot(normals[i], Unit(light + view)), 0.0f);
        const float shine = material.shine > 0 ? 255 * material.shine * lit[i] * powf(along, fabsf(material.sharpness))
                                               : 0;
        points[i] = project(places[i]);
        points[i].colour = Colour(material.colour[0] * bright, material.colour[1] * bright,
                                  material.colour[2] * bright);
        points[i].shine = Colour(shine, shine, shine);
    }
    device->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, count, triangles, model.triangles.data(), D3DFMT_INDEX32,
                                   points.data(), sizeof(Point));
}

static void Release(View &view)
{
    if (view.texture)
        view.texture->Release();
    view.texture = NULL;
    view.drawnClip = NULL;
}

void ReleaseModelPictures()
{
    Release(g_videoView);
    for (auto &[key, view] : g_stillViews)
        Release(view);
}

/* Draws a view again if it has changed. Returns whether it used the device. */
static bool Update(View &view, IDirect3DDevice9 *device, D3DMULTISAMPLE_TYPE samples, float scale)
{
    if (!view.clip)
        return false;
    const float dots = view.dots ? view.dots : 2 * scale;   /* the game shows most of them at twice their size */
    const int width = std::clamp((int)ceilf(view.width * dots), 1, LARGEST);
    const int height = std::clamp((int)ceilf(view.height * dots), 1, LARGEST);
    if (view.texture && (width != view.textureWidth || height != view.textureHeight))
        Release(view);
    if (view.texture && view.drawnClip == view.clip && view.drawnPosition == view.position)
        return false;
    if (!view.texture && FAILED(device->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_X8R8G8B8,
                                                      D3DPOOL_DEFAULT, &view.texture, NULL)))
    {
        view.texture = NULL;
        return false;
    }
    view.textureWidth = width;
    view.textureHeight = height;

    IDirect3DSurface9 *target = NULL, *depth = NULL, *before = NULL, *depthBefore = NULL, *surface = NULL;
    const bool ready =
        SUCCEEDED(device->CreateRenderTarget(width, height, D3DFMT_X8R8G8B8, samples, 0, FALSE, &target, NULL)) &&
        SUCCEEDED(device->CreateDepthStencilSurface(width, height, D3DFMT_D24S8, samples, 0, TRUE, &depth, NULL)) &&
        SUCCEEDED(view.texture->GetSurfaceLevel(0, &surface)) && SUCCEEDED(device->GetRenderTarget(0, &before));
    if (ready)
    {
        device->GetDepthStencilSurface(&depthBefore);
        const std::pair<D3DRENDERSTATETYPE, DWORD> states[] = {
            {D3DRS_ZENABLE, TRUE}, {D3DRS_ZWRITEENABLE, TRUE}, {D3DRS_ZFUNC, D3DCMP_LESS},
            {D3DRS_CULLMODE, D3DCULL_NONE}, {D3DRS_FILLMODE, D3DFILL_SOLID}, {D3DRS_SHADEMODE, D3DSHADE_GOURAUD},
            {D3DRS_ALPHATESTENABLE, FALSE}, {D3DRS_ALPHABLENDENABLE, FALSE}, {D3DRS_SRCBLEND, D3DBLEND_ZERO},
            {D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR}, {D3DRS_SPECULARENABLE, TRUE}, {D3DRS_SCISSORTESTENABLE, FALSE},
            {D3DRS_MULTISAMPLEANTIALIAS, TRUE}};
        DWORD old[std::size(states)] = {};
        for (size_t i = 0; i < std::size(states); i++)
        {
            device->GetRenderState(states[i].first, &old[i]);
            device->SetRenderState(states[i].first, states[i].second);
        }
        device->SetTexture(0, NULL);
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        device->SetRenderTarget(0, target);
        device->SetDepthStencilSurface(depth);
        const double start = Now();
        device->BeginScene();
        DrawModel(device, *view.model, *view.clip, view.position, (float)width, (float)height);
        device->EndScene();
        if (!view.drawnClip)
            Log("Model drawn at %d x %d, %.1f ms", width, height, Now() - start);
        device->StretchRect(target, NULL, surface, NULL, D3DTEXF_NONE);
        device->SetRenderTarget(0, before);
        device->SetDepthStencilSurface(depthBefore);
        for (size_t i = 0; i < std::size(states); i++)
            device->SetRenderState(states[i].first, old[i]);
        view.drawnClip = view.clip;
        view.drawnPosition = view.position;
    }
    else
        Release(view);
    for (IDirect3DSurface9 *used : {target, depth, before, depthBefore, surface})
        if (used)
            used->Release();
    return true;
}

bool UpdateModelPictures(IDirect3DDevice9 *device, D3DMULTISAMPLE_TYPE samples, float scale)
{
    if (g_shown.clip)
    {
        const ClipHeader &header = g_shown.clip->header;
        const float later = std::clamp((float)(Now() - g_shown.since) * header.rate / 1000, 0.0f, 1.0f);
        g_videoView.model = g_shown.model;
        g_videoView.clip = g_shown.clip;
        g_videoView.position = std::min(g_shown.picture + later, header.pictures - 1.0f);
    }
    bool used = false;
    for (auto &[texture, spots] : g_spots)
        for (Spot &spot : spots)
            used |= Update(*spot.view, device, samples, scale);
    return used;
}

IDirect3DTexture9 *ModelPicture(const Texture *texture, GameVertex *vertices, int count)
{
    auto found = g_spots.find(texture);
    if (found == g_spots.end())
        return NULL;
    float low[2] = {1e9f, 1e9f}, high[2] = {-1e9f, -1e9f}, top = 1e9f, bottom = -1e9f;
    for (int i = 0; i < count; i++)
    {
        const float place[2] = {vertices[i].u * TEXTURE_SIZE, vertices[i].v * TEXTURE_SIZE};
        for (int k = 0; k < 2; k++)
        {
            low[k] = std::min(low[k], place[k]);
            high[k] = std::max(high[k], place[k]);
        }
        top = std::min(top, vertices[i].y);
        bottom = std::max(bottom, vertices[i].y);
    }
    for (const Spot &spot : found->second)
    {
        View &view = *spot.view;
        if (low[0] < spot.left - 1 || low[1] < spot.top - 1 || high[0] > spot.left + spot.width + 1 ||
            high[1] > spot.top + spot.height + 1)
            continue;
        if (!view.texture || view.drawnClip != view.clip)
            return NULL;
        for (int i = 0; i < count; i++)
        {
            vertices[i].u = (vertices[i].u * TEXTURE_SIZE - spot.left) / spot.width;
            vertices[i].v = (vertices[i].v * TEXTURE_SIZE - spot.top) / spot.height;
        }
        /* The next one is made as large as this one is shown. */
        if (high[1] - low[1] > spot.height / 2)
            view.dots = std::max(roundf((bottom - top) / (high[1] - low[1]) * 4) / 4, 0.25f);
        return view.texture;
    }
    return NULL;
}
