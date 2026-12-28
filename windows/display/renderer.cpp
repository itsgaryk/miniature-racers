/*
 * Draws the 3D picture with Direct3D 9, at the size of the window or the screen.
 *
 * The game hands over triangles that are already projected to its 640 x 480 screen, so a larger
 * picture only needs those coordinates scaled. The corners stay on whole pixels of the 640 x 480
 * screen, because the game rounds them.
 */
#include <d3d9.h>

#include <utility>
#include <vector>

#include <float.h>
#include <math.h>

#include "display.h"

/* the old Direct3D's numbers for the render states that need more than passing on */
enum
{
    OLD_TEXTUREMAG = 17,
    OLD_TEXTUREMIN = 18,
    OLD_COLORKEYENABLE = 41,
    OLD_FILTER_LINEAR = 2
};

struct Texture
{
    IDirect3DTexture9 *surface = NULL;
    DWORD *pixels;      /* kept, in case the texture has to be made again */
};

typedef IDirect3D9 *(WINAPI *create_t)(UINT);

/* -- models.cpp -- */

/* Draws the models as they are now, if they have moved. Not between BeginScene and EndScene. Returns
   whether it changed the settings of the device. scale is the size of a pixel of the game. */
bool UpdateModelPictures(IDirect3DDevice9 *device, D3DMULTISAMPLE_TYPE samples, float scale);
/* If a model stands in for the part of the texture that a shape shows, returns the picture of the
   model, and changes u and v to suit it. */
IDirect3DTexture9 *ModelPicture(const Texture *texture, GameVertex *vertices, int count);
/* Before the device is reset or released */
void ReleaseModelPictures();

static IDirect3D9 *g_direct3D;
static IDirect3DDevice9 *g_device;
static D3DPRESENT_PARAMETERS g_parameters;
static D3DMULTISAMPLE_TYPE g_samples = D3DMULTISAMPLE_NONE;
static RECT g_area;             /* where the game's 640 x 480 pixels go in the output */
static RECT g_wideArea;         /* the same with what is to be seen beside them */
static float g_scale = 1.0f;
static const float NUDGE = 0.02f; /* see RendererDrawFan */
static bool g_lost;
static bool g_colourKey;
static Texture *g_selected;

/* old and new render states that have the same number and values */
static const DWORD SHARED_STATES[] = {D3DRS_ZENABLE, D3DRS_FILLMODE, D3DRS_SHADEMODE, D3DRS_ZWRITEENABLE,
                                      D3DRS_SRCBLEND, D3DRS_DESTBLEND, D3DRS_CULLMODE, D3DRS_ZFUNC,
                                      D3DRS_DITHERENABLE, D3DRS_ALPHABLENDENABLE, D3DRS_SPECULARENABLE};
/* what lies over the picture */
static struct
{
    IDirect3DTexture9 *texture;
    int size;                   /* its sides, a power of two for old cards */
} g_panels[PANELS];

static DWORD g_states[256];
static bool g_stateSet[256];

bool RendererAvailable()
{
    static bool tried;
    if (!tried)
    {
        tried = true;
        HMODULE library = LoadLibraryW(L"d3d9.dll");
        create_t create = library ? (create_t)(void *)GetProcAddress(library, "Direct3DCreate9") : NULL;
        g_direct3D = create ? create(D3D_SDK_VERSION) : NULL;
        D3DCAPS9 caps;
        if (g_direct3D &&
            (FAILED(g_direct3D->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &caps)) ||
             caps.MaxTextureWidth < (DWORD)TEXTURE_SIZE))
        {
            g_direct3D->Release();
            g_direct3D = NULL;
        }
        D3DADAPTER_IDENTIFIER9 card;
        if (!g_direct3D)
            Log("No usable 3D card");
        else if (SUCCEEDED(g_direct3D->GetAdapterIdentifier(D3DADAPTER_DEFAULT, 0, &card)))
            Log("3D card: %s", card.Description);
    }
    return g_direct3D != NULL;
}

static void ApplyColourKey()
{
    /* Without colour keying, colour 0 is an ordinary colour, so its alpha must not count. */
    g_device->SetTextureStageState(0, D3DTSS_ALPHAOP,
                                   g_colourKey && g_selected ? D3DTOP_MODULATE : D3DTOP_SELECTARG2);
    g_device->SetRenderState(D3DRS_ALPHATESTENABLE, g_colourKey && g_selected);
}

static void ApplyState(DWORD state, DWORD value)
{
    if (state == OLD_TEXTUREMAG || state == OLD_TEXTUREMIN)
    {
        g_device->SetSamplerState(0, state == OLD_TEXTUREMAG ? D3DSAMP_MAGFILTER : D3DSAMP_MINFILTER,
                                  value == OLD_FILTER_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT);
        return;
    }
    if (state == OLD_COLORKEYENABLE)
    {
        g_colourKey = value != 0;
        ApplyColourKey();
        return;
    }
    for (DWORD shared : SHARED_STATES)
        if (state == shared)
            g_device->SetRenderState((D3DRENDERSTATETYPE)state, value);
}

/* Sets up a new device, or one that was reset. */
static void PrepareDevice()
{
    g_device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1);
    g_device->SetRenderState(D3DRS_LIGHTING, FALSE);
    g_device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    g_device->SetRenderState(D3DRS_ALPHAREF, 0x40);
    g_device->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    g_device->SetScissorRect(&g_wideArea);
    g_device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    g_device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    g_device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    g_device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    g_device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    for (DWORD state = 0; state < 256; state++)
        if (g_stateSet[state])
            ApplyState(state, g_states[state]);
    Texture *selected = g_selected;
    TextureSelect(NULL);
    TextureSelect(selected);
}

bool RendererStart()
{
    if (g_device)
        return true;
    if (!RendererAvailable())
        return false;
    const SIZE size = OutputSize();
    g_area = PictureArea();
    g_wideArea = WideArea();
    g_scale = (float)(g_area.right - g_area.left) / GAME_WIDTH;

    memset(&g_parameters, 0, sizeof(g_parameters));
    g_parameters.BackBufferWidth = size.cx;
    g_parameters.BackBufferHeight = size.cy;
    g_parameters.BackBufferFormat = D3DFMT_X8R8G8B8;
    g_parameters.BackBufferCount = 1;
    g_parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
    g_parameters.hDeviceWindow = GameWindow();
    g_parameters.Windowed = TRUE;   /* window.cpp changes the resolution of the screen */
    g_parameters.EnableAutoDepthStencil = TRUE;
    /* 16 bits, as the game expects: surfaces that lie on each other must get the same depth */
    g_parameters.AutoDepthStencilFormat = D3DFMT_D16;
    g_parameters.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    for (D3DMULTISAMPLE_TYPE samples : {D3DMULTISAMPLE_4_SAMPLES, D3DMULTISAMPLE_2_SAMPLES, D3DMULTISAMPLE_NONE})
    {
        g_samples = samples;
        if (samples != D3DMULTISAMPLE_NONE &&
            (FAILED(g_direct3D->CheckDeviceMultiSampleType(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8,
                                                           TRUE, samples, NULL)) ||
             FAILED(g_direct3D->CheckDeviceMultiSampleType(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D3DFMT_D16, TRUE,
                                                           samples, NULL))))
            continue;
        g_parameters.MultiSampleType = samples;
        for (DWORD processing : {D3DCREATE_HARDWARE_VERTEXPROCESSING, D3DCREATE_SOFTWARE_VERTEXPROCESSING})
        {
            /* FPU_PRESERVE: the game's own sums must not change */
            if (SUCCEEDED(g_direct3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, GameWindow(),
                                                   processing | D3DCREATE_FPU_PRESERVE, &g_parameters, &g_device)))
            {
                Log("Direct3D 9 draws at %ld x %ld, %d samples, %d more to see on each side", size.cx, size.cy,
                    samples, RendererMargin());
                g_lost = false;
                PrepareDevice();
                return true;
            }
        }
    }
    g_device = NULL;
    return false;
}

bool RendererRunning()
{
    return g_device != NULL;
}

int RendererMargin()
{
    return RendererRunning() ? (int)ceilf((g_area.left - g_wideArea.left) / g_scale) : 0;
}

int RendererRefreshRate()
{
    D3DDISPLAYMODE mode;
    static int rate;
    if (!rate)
        rate = SUCCEEDED(g_direct3D->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode)) && mode.RefreshRate >= 50
            ? mode.RefreshRate : 60;
    return rate;
}

void RendererStop()
{
    ReleaseModelPictures();
    for (auto &panel : g_panels)
    {
        if (panel.texture)
            panel.texture->Release();
        panel.texture = NULL;
    }
    if (g_device)
        g_device->Release();
    g_device = NULL;
}

void RendererClear(DWORD colour, bool target, bool depth)
{
    if (!g_device || g_lost)
        return;
    if (target)
    {
        /* the bars beside the picture too, which stay black */
        g_device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        g_device->Clear(0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
        g_device->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    }
    const DWORD flags = (target ? D3DCLEAR_TARGET : 0) | (depth ? D3DCLEAR_ZBUFFER : 0);
    if (flags)
        g_device->Clear(0, NULL, flags, colour, 1.0f, 0);
}

void RendererBeginScene()
{
    if (!g_device || g_lost)
        return;
    if (UpdateModelPictures(g_device, g_samples, g_scale))
        PrepareDevice();
    g_device->BeginScene();
}

void RendererEndScene()
{
    if (g_device && !g_lost)
        g_device->EndScene();
}

void RendererPresent()
{
    if (!g_device)
        return;
    if (!g_lost)
    {
        const HRESULT result = g_device->Present(NULL, NULL, NULL, NULL);
        g_lost = FAILED(result);
        if (g_lost)
            Log("The 3D card was lost (0x%08lx)", result);
    }
    else if (g_device->TestCooperativeLevel() == D3DERR_DEVICENOTRESET)
    {
        ReleaseModelPictures();
        D3DPRESENT_PARAMETERS parameters = g_parameters;
        if (SUCCEEDED(g_device->Reset(&parameters)))
        {
            Log("The 3D card is back");
            g_lost = false;
            PrepareDevice();
        }
    }
}

void RendererSetState(DWORD state, DWORD value)
{
    if (state >= 256)
        return;
    g_states[state] = value;
    g_stateSet[state] = true;
    if (g_device)
        ApplyState(state, value);
}

void RendererDrawFan(const GameVertex *vertices, int count)
{
    GameVertex scaled[8];
    if (!g_device || g_lost || count < 3 || count > 8)
        return;
    /* Behind the camera, where a shape has no place on the screen. The game hands those over too, and
       a modern card spreads some of them over the whole picture. */
    for (int i = 0; i < count; i++)
        if (!(vertices[i].rhw > 0 && vertices[i].rhw < FLT_MAX))
            return;
    for (int i = 0; i < count; i++)
    {
        /* Whole numbers are the middles of pixels in both pictures. The game's textures start there too,
           so at the original's size each pixel would look up its texture just between two of its
           pixels. A little to the left and up it is always the right one. */
        scaled[i] = vertices[i];
        scaled[i].x = g_area.left + (vertices[i].x + 0.5f) * g_scale - 0.5f - NUDGE;
        scaled[i].y = g_area.top + (vertices[i].y + 0.5f) * g_scale - 0.5f - NUDGE;
    }
    /* The smoothing of edges looks up the texture a little outside the shape there, which shows as
       lines between the pieces of the menu map. Upright rectangles don't need it. */
    const bool upright = count == 4 && ((vertices[0].x == vertices[3].x && vertices[1].x == vertices[2].x &&
                                         vertices[0].y == vertices[1].y && vertices[2].y == vertices[3].y) ||
                                        (vertices[0].x == vertices[1].x && vertices[2].x == vertices[3].x &&
                                         vertices[0].y == vertices[3].y && vertices[1].y == vertices[2].y));
    g_device->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, !upright);

    /* What is left out is a quarter or less of the texture's own alpha, however faint the shape is.
       Else smoke that fades away gets holes, and is gone before its time. */
    const DWORD least = (vertices[0].colour >> 24) / 4;
    g_device->SetRenderState(D3DRS_ALPHAREF, least ? least : 1);
    IDirect3DTexture9 *model = g_selected ? ModelPicture(g_selected, scaled, count) : NULL;
    if (!model)
    {
        g_device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, count - 2, scaled, sizeof(GameVertex));
        return;
    }
    const std::pair<D3DSAMPLERSTATETYPE, DWORD> samplers[] = {
        {D3DSAMP_MAGFILTER, D3DTEXF_LINEAR}, {D3DSAMP_MINFILTER, D3DTEXF_LINEAR},
        {D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP}, {D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP}};
    DWORD before[std::size(samplers)] = {};
    for (size_t i = 0; i < std::size(samplers); i++)
    {
        g_device->GetSamplerState(0, samplers[i].first, &before[i]);
        g_device->SetSamplerState(0, samplers[i].first, samplers[i].second);
    }
    g_device->SetTexture(0, model);
    g_device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, count - 2, scaled, sizeof(GameVertex));
    for (size_t i = 0; i < std::size(samplers); i++)
        g_device->SetSamplerState(0, samplers[i].first, before[i]);
    g_device->SetTexture(0, g_selected->surface);
}

/* -- what lies over the picture -- */

void RendererDrawPanel(int panel, const DWORD *pixels, int left, int top, int width, int height, bool isNew)
{
    if (!g_device || g_lost)
        return;
    auto &[texture, size] = g_panels[panel];
    if (!texture || width > size || height > size)
    {
        if (texture)
            texture->Release();
        texture = NULL;
        for (size = 256; size < width || size < height; size *= 2)
            ;
        if (FAILED(g_device->CreateTexture(size, size, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &texture, NULL)))
            return;
        isNew = true;
    }
    D3DLOCKED_RECT locked;
    if (isNew && SUCCEEDED(texture->LockRect(0, &locked, NULL, 0)))
    {
        for (int y = 0; y < height; y++)
            memcpy((BYTE *)locked.pBits + y * locked.Pitch, pixels + y * width, width * 4);
        texture->UnlockRect(0);
    }

    const float right = left + width - 0.5f, bottom = top + height - 0.5f;
    const float u = (float)width / size, v = (float)height / size;
    const GameVertex corners[4] = {{left - 0.5f, top - 0.5f, 0, 1, ~0u, 0, 0, 0},
                                   {right, top - 0.5f, 0, 1, ~0u, 0, u, 0},
                                   {right, bottom, 0, 1, ~0u, 0, u, v},
                                   {left - 0.5f, bottom, 0, 1, ~0u, 0, 0, v}};
    g_device->SetTexture(0, texture);
    g_device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    g_device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    g_device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
    g_device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
    std::pair<D3DRENDERSTATETYPE, DWORD> states[] = {
        {D3DRS_ZENABLE, FALSE}, {D3DRS_ZWRITEENABLE, FALSE}, {D3DRS_CULLMODE, D3DCULL_NONE},
        {D3DRS_FILLMODE, D3DFILL_SOLID}, {D3DRS_ALPHATESTENABLE, FALSE}, {D3DRS_ALPHABLENDENABLE, TRUE},
        {D3DRS_SRCBLEND, D3DBLEND_SRCALPHA}, {D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA},
        {D3DRS_SPECULARENABLE, FALSE}, {D3DRS_SCISSORTESTENABLE, FALSE}};
    for (auto &[state, value] : states)
    {
        DWORD before = 0;
        g_device->GetRenderState(state, &before);
        g_device->SetRenderState(state, value);
        value = before;
    }
    g_device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, corners, sizeof(GameVertex));
    for (auto [state, value] : states)
        g_device->SetRenderState(state, value);
    PrepareDevice();
}

/* ------------------------------------------------------------------------------------------ */

static void CopyPixels(Texture *texture)
{
    if (!texture->surface && g_device)
        g_device->CreateTexture(TEXTURE_SIZE, TEXTURE_SIZE, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &texture->surface,
                                NULL);
    D3DLOCKED_RECT locked;
    if (!texture->surface || FAILED(texture->surface->LockRect(0, &locked, NULL, 0)))
        return;
    for (int y = 0; y < TEXTURE_SIZE; y++)
        memcpy((BYTE *)locked.pBits + y * locked.Pitch, texture->pixels + y * TEXTURE_SIZE, TEXTURE_SIZE * 4);
    texture->surface->UnlockRect(0);
}

Texture *TextureCreate()
{
    Texture *texture = new Texture;
    texture->pixels = new DWORD[TEXTURE_SIZE * TEXTURE_SIZE]();
    return texture;
}

void TextureRelease(Texture *texture)
{
    if (g_selected == texture)
        TextureSelect(NULL);
    ForgetModelPictures(texture);
    if (texture->surface)
        texture->surface->Release();
    delete[] texture->pixels;
    delete texture;
}

void TextureLoad(Texture *texture, const BYTE *pixels, const PALETTEENTRY *palette)
{
    DWORD colours[256];
    for (int i = 0; i < 256; i++)
        colours[i] = D3DCOLOR_ARGB(i ? 255 : 0, palette[i].peRed, palette[i].peGreen, palette[i].peBlue);
    for (int i = 0; i < TEXTURE_SIZE * TEXTURE_SIZE; i++)
        texture->pixels[i] = colours[pixels[i]];
    FindModelPictures(texture, pixels);
    CopyPixels(texture);
}

void TextureSelect(Texture *texture)
{
    g_selected = texture;
    if (!g_device)
        return;
    if (texture && !texture->surface)
        CopyPixels(texture);
    g_device->SetTexture(0, texture ? texture->surface : NULL);
    g_device->SetTextureStageState(0, D3DTSS_COLOROP, texture ? D3DTOP_MODULATE : D3DTOP_SELECTARG2);
    ApplyColourKey();
}
