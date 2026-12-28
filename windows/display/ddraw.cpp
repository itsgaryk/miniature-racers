/*
 * ddraw.dll for the game: stands in for the DirectDraw and Direct3D 5 of Windows, which need an
 * exclusive 640 x 480 screen with 256 or 65,536 colours. It lies beside the program, so Windows
 * loads it instead of its own, and the game's source stays as the original was.
 *
 * It has only what the game uses (src/directx.cpp and src/winmain.cpp). Everything else reports
 * "unsupported". The game draws in one of two ways:
 *
 *   - 3D card: it hands over triangles, and renderer.cpp draws them at the full size of the output
 *   - software: it draws 256-colour pictures itself, and Surface::Flip stretches them. The game
 *     does this if the program has any argument, or if there is no usable 3D card.
 */
#define INITGUID
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <string.h>

#include <map>
#include <vector>

#include "display.h"

#define UNSUPPORTED(name, parameters) \
    STDMETHODIMP name parameters override { return DDERR_UNSUPPORTED; }

static_assert(sizeof(GameVertex) == sizeof(D3DTLVERTEX));

/* Reference counting for a class that implements one or more interfaces. */
#define COUNTED                                                             \
    ULONG count = 1;                                                        \
    STDMETHODIMP_(ULONG) AddRef() override { return ++count; }              \
    STDMETHODIMP_(ULONG) Release() override                                 \
    {                                                                       \
        const ULONG left = --count;                                         \
        if (!left)                                                          \
            delete this;                                                    \
        return left;                                                        \
    }

/* ------------------------------------------------------------------------------------------ */

struct Palette final : IDirectDrawPalette
{
    PALETTEENTRY entries[256];

    virtual ~Palette() {}
    COUNTED
    STDMETHODIMP QueryInterface(REFIID, void **) override { return E_NOINTERFACE; }
    STDMETHODIMP GetEntries(DWORD, DWORD first, DWORD number, PALETTEENTRY *to) override
    {
        if (first > 256 || number > 256 - first)
            return DDERR_INVALIDPARAMS;
        memcpy(to, entries + first, number * sizeof(*to));
        return DD_OK;
    }
    STDMETHODIMP SetEntries(DWORD, DWORD first, DWORD number, PALETTEENTRY *from) override
    {
        if (first > 256 || number > 256 - first)
            return DDERR_INVALIDPARAMS;
        memcpy(entries + first, from, number * sizeof(*from));
        return DD_OK;
    }
    UNSUPPORTED(GetCaps, (DWORD *))
    UNSUPPORTED(Initialize, (IDirectDraw *, DWORD, PALETTEENTRY *))
};

/* ------------------------------------------------------------------------------------------ */

/* The picture of the last Flip, kept to paint the window again while the game is paused. */
static std::vector<BYTE> g_shown;
static int g_shownWidth, g_shownHeight;
static RGBQUAD g_shownColours[256];

static void PaintShown(HDC dc)
{
    struct
    {
        BITMAPINFOHEADER header;
        RGBQUAD colours[256];
    } info = {};
    const SIZE size = OutputSize();
    const RECT area = PictureArea();
    if (!g_shown.empty())
    {
        info.header.biSize = sizeof(info.header);
        info.header.biWidth = g_shownWidth;
        info.header.biHeight = -g_shownHeight;
        info.header.biPlanes = 1;
        info.header.biBitCount = 8;
        memcpy(info.colours, g_shownColours, sizeof(info.colours));
        SetStretchBltMode(dc, COLORONCOLOR);
        StretchDIBits(dc, area.left, area.top, area.right - area.left, area.bottom - area.top, 0, 0, g_shownWidth,
                      g_shownHeight, g_shown.data(), (BITMAPINFO *)&info, DIB_RGB_COLORS, SRCCOPY);
        ExcludeClipRect(dc, area.left, area.top, area.right, area.bottom);
    }
    const RECT all = {0, 0, size.cx, size.cy};
    FillRect(dc, &all, (HBRUSH)GetStockObject(BLACK_BRUSH));
    SelectClipRgn(dc, NULL);
    DebugPaintOver(dc);
}

static void PaintNothing(HDC)
{
}

/* -- textures by the number that the game selects them with. A number is never used twice. -- */

static std::map<DWORD, Texture *> g_textures;
static DWORD g_lastHandle;

/* A screen buffer, a z-buffer, or a page of textures. Pictures have 256 colours. */
struct Surface final : IDirectDrawSurface, IDirectDrawSurface3, IDirect3DTexture2
{
    DWORD caps, width, height;
    std::vector<BYTE> pixels;
    Palette *palette = NULL;
    Surface *back = NULL;       /* the buffer behind the screen */
    Texture *texture = NULL;
    DWORD handle = 0;

    Surface(DWORD caps, DWORD width, DWORD height) : caps(caps), width(width), height(height)
    {
        if (!(caps & DDSCAPS_ZBUFFER))
            pixels.resize(width * height);
    }

    virtual ~Surface()
    {
        if (back)
            back->Release();
        if (palette)
            palette->Release();
        g_textures.erase(handle);
        if (texture)
        {
            FrameTextureGone(texture);
            TextureRelease(texture);
        }
    }

    COUNTED

    STDMETHODIMP QueryInterface(REFIID id, void **object) override
    {
        if (id == IID_IDirectDrawSurface3)
            *object = static_cast<IDirectDrawSurface3 *>(this);
        else if (id == IID_IDirect3DTexture2)
            *object = static_cast<IDirect3DTexture2 *>(this);
        else if (id == IID_IDirectDrawSurface || id == IID_IUnknown)
            *object = static_cast<IDirectDrawSurface *>(this);
        else
        {
            *object = NULL;
            return E_NOINTERFACE;
        }
        AddRef();
        return DD_OK;
    }

    void Describe(DDSURFACEDESC *desc)
    {
        memset(desc, 0, sizeof(*desc));
        desc->dwSize = sizeof(*desc);
        desc->dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PITCH | DDSD_PIXELFORMAT;
        desc->dwHeight = height;
        desc->dwWidth = width;
        desc->lPitch = width;
        desc->ddpfPixelFormat.dwSize = sizeof(desc->ddpfPixelFormat);
        desc->ddpfPixelFormat.dwFlags = DDPF_RGB | DDPF_PALETTEINDEXED8;
        desc->ddpfPixelFormat.dwRGBBitCount = 8;
        desc->ddsCaps.dwCaps = caps;
    }

    STDMETHODIMP GetSurfaceDesc(DDSURFACEDESC *desc) override
    {
        Describe(desc);
        return DD_OK;
    }
    STDMETHODIMP Lock(RECT *, DDSURFACEDESC *desc, DWORD, HANDLE) override
    {
        if (pixels.empty())
            return DDERR_CANTLOCKSURFACE;
        Describe(desc);
        desc->dwFlags |= DDSD_LPSURFACE;
        desc->lpSurface = pixels.data();
        return DD_OK;
    }
    STDMETHODIMP Unlock(void *) override { return DD_OK; }
    STDMETHODIMP IsLost() override { return DD_OK; }
    STDMETHODIMP Restore() override { return DD_OK; }
    STDMETHODIMP SetColorKey(DWORD, DDCOLORKEY *) override { return DD_OK; } /* always colour 0 */
    STDMETHODIMP SetPalette(IDirectDrawPalette *to) override
    {
        if (to)
            to->AddRef();
        if (palette)
            palette->Release();
        palette = static_cast<Palette *>(to);
        return DD_OK;
    }
    STDMETHODIMP GetAttachedSurface(DDSCAPS *, IDirectDrawSurface **surface) override
    {
        if (!back)
            return DDERR_NOTFOUND;
        back->AddRef();
        *surface = back;
        return DD_OK;
    }
    /* The only one is the z-buffer, which renderer.cpp has too. */
    STDMETHODIMP AddAttachedSurface(IDirectDrawSurface *) override { return DD_OK; }

    /* Only to clear the z-buffer. */
    STDMETHODIMP Blt(RECT *, IDirectDrawSurface *, RECT *, DWORD flags, DDBLTFX *) override
    {
        if (!(flags & DDBLT_DEPTHFILL))
            return DDERR_UNSUPPORTED;
        FrameClear(0, false, true);
        return DD_OK;
    }

    STDMETHODIMP Flip(IDirectDrawSurface *, DWORD) override
    {
        const double start = Now();
        if (caps & DDSCAPS_3DDEVICE && g_repaint == PaintNothing && FrameFlip())
            return DD_OK;
        const HRESULT result = Show();
        CountPicture(0, Now() - start);
        return result;
    }
    HRESULT Show()
    {
        if (caps & DDSCAPS_3DDEVICE && g_repaint == PaintNothing)
        {
            RendererPresent();
            return DD_OK;
        }
        if (!back)
            return DDERR_NOTFLIPPABLE;
        if (g_shown.empty())
            Log("First picture, drawn by the game at %lu x %lu", width, height);
        g_shown = back->pixels;
        g_shownWidth = width;
        g_shownHeight = height;
        if (palette)
            for (int i = 0; i < 256; i++)
                g_shownColours[i] = {palette->entries[i].peBlue, palette->entries[i].peGreen,
                                     palette->entries[i].peRed, 0};
        g_repaint = PaintShown;
        if (HDC dc = ::GetDC(GameWindow()))
        {
            PaintShown(dc);
            ::ReleaseDC(GameWindow(), dc);
        }
        return DD_OK;
    }

    /* -- texture -- */

    void Refresh()
    {
        if (texture && palette)
        {
            TextureLoad(texture, pixels.data(), palette->entries);
            FrameTextureLoaded();
        }
    }
    STDMETHODIMP Load(IDirect3DTexture2 *from) override
    {
        const Surface *source = static_cast<Surface *>(from);
        if (width != (DWORD)TEXTURE_SIZE || height != (DWORD)TEXTURE_SIZE || source->pixels.size() != pixels.size())
            return D3DERR_TEXTURE_LOAD_FAILED;
        pixels = source->pixels;
        if (!texture)
            texture = TextureCreate();
        Refresh();
        return D3D_OK;
    }
    STDMETHODIMP GetHandle(IDirect3DDevice2 *, D3DTEXTUREHANDLE *to) override
    {
        if (!handle)
            handle = ++g_lastHandle;
        g_textures[handle] = texture;
        *to = handle;
        return D3D_OK;
    }
    STDMETHODIMP PaletteChanged(DWORD, DWORD) override
    {
        Refresh();
        return D3D_OK;
    }

    UNSUPPORTED(AddAttachedSurface, (IDirectDrawSurface3 *))
    UNSUPPORTED(AddOverlayDirtyRect, (RECT *))
    UNSUPPORTED(Blt, (RECT *, IDirectDrawSurface3 *, RECT *, DWORD, DDBLTFX *))
    UNSUPPORTED(BltBatch, (DDBLTBATCH *, DWORD, DWORD))
    UNSUPPORTED(BltFast, (DWORD, DWORD, IDirectDrawSurface *, RECT *, DWORD))
    UNSUPPORTED(BltFast, (DWORD, DWORD, IDirectDrawSurface3 *, RECT *, DWORD))
    UNSUPPORTED(DeleteAttachedSurface, (DWORD, IDirectDrawSurface *))
    UNSUPPORTED(DeleteAttachedSurface, (DWORD, IDirectDrawSurface3 *))
    UNSUPPORTED(EnumAttachedSurfaces, (void *, LPDDENUMSURFACESCALLBACK))
    UNSUPPORTED(EnumOverlayZOrders, (DWORD, void *, LPDDENUMSURFACESCALLBACK))
    UNSUPPORTED(Flip, (IDirectDrawSurface3 *, DWORD))
    UNSUPPORTED(GetAttachedSurface, (DDSCAPS *, IDirectDrawSurface3 **))
    UNSUPPORTED(GetBltStatus, (DWORD))
    UNSUPPORTED(GetCaps, (DDSCAPS *))
    UNSUPPORTED(GetClipper, (IDirectDrawClipper **))
    UNSUPPORTED(GetColorKey, (DWORD, DDCOLORKEY *))
    UNSUPPORTED(GetDC, (HDC *))
    UNSUPPORTED(GetFlipStatus, (DWORD))
    UNSUPPORTED(GetOverlayPosition, (LONG *, LONG *))
    UNSUPPORTED(GetPalette, (IDirectDrawPalette **))
    UNSUPPORTED(GetPixelFormat, (DDPIXELFORMAT *))
    UNSUPPORTED(Initialize, (IDirectDraw *, DDSURFACEDESC *))
    UNSUPPORTED(ReleaseDC, (HDC))
    UNSUPPORTED(SetClipper, (IDirectDrawClipper *))
    UNSUPPORTED(SetOverlayPosition, (LONG, LONG))
    UNSUPPORTED(UpdateOverlay, (RECT *, IDirectDrawSurface *, RECT *, DWORD, DDOVERLAYFX *))
    UNSUPPORTED(UpdateOverlay, (RECT *, IDirectDrawSurface3 *, RECT *, DWORD, DDOVERLAYFX *))
    UNSUPPORTED(UpdateOverlayDisplay, (DWORD))
    UNSUPPORTED(UpdateOverlayZOrder, (DWORD, IDirectDrawSurface *))
    UNSUPPORTED(UpdateOverlayZOrder, (DWORD, IDirectDrawSurface3 *))
    UNSUPPORTED(GetDDInterface, (void **))
    UNSUPPORTED(PageLock, (DWORD))
    UNSUPPORTED(PageUnlock, (DWORD))
    UNSUPPORTED(SetSurfaceDesc, (DDSURFACEDESC *, DWORD))
};

/* ------------------------------------------------------------------------------------------ */

/* Only the colour behind the picture is a material that matters. */
static std::map<DWORD, D3DMATERIAL> g_materials;

struct Material final : IDirect3DMaterial2
{
    D3DMATERIALHANDLE handle = ++g_lastHandle;

    virtual ~Material() { g_materials.erase(handle); }
    COUNTED
    STDMETHODIMP QueryInterface(REFIID, void **) override { return E_NOINTERFACE; }
    STDMETHODIMP SetMaterial(D3DMATERIAL *from) override
    {
        g_materials[handle] = *from;
        return D3D_OK;
    }
    STDMETHODIMP GetMaterial(D3DMATERIAL *to) override
    {
        *to = g_materials[handle];
        return D3D_OK;
    }
    STDMETHODIMP GetHandle(IDirect3DDevice2 *, D3DMATERIALHANDLE *to) override
    {
        *to = handle;
        return D3D_OK;
    }
};

struct Viewport final : IDirect3DViewport2
{
    D3DMATERIALHANDLE background = 0;

    virtual ~Viewport() {}
    COUNTED
    STDMETHODIMP QueryInterface(REFIID, void **) override { return E_NOINTERFACE; }
    STDMETHODIMP SetViewport2(D3DVIEWPORT2 *) override { return D3D_OK; }   /* always all of it */
    STDMETHODIMP SetBackground(D3DMATERIALHANDLE to) override
    {
        background = to;
        return D3D_OK;
    }
    STDMETHODIMP SetBackgroundDepth(IDirectDrawSurface *) override { return D3D_OK; }
    STDMETHODIMP Clear(DWORD, D3DRECT *, DWORD flags) override
    {
        const D3DCOLORVALUE &colour = g_materials[background].diffuse;
        FrameClear(RGB(colour.b * 255, colour.g * 255, colour.r * 255), flags & D3DCLEAR_TARGET,
                      flags & D3DCLEAR_ZBUFFER);
        return D3D_OK;
    }
    UNSUPPORTED(Initialize, (IDirect3D *))
    UNSUPPORTED(GetViewport, (D3DVIEWPORT *))
    UNSUPPORTED(SetViewport, (D3DVIEWPORT *))
    UNSUPPORTED(TransformVertices, (DWORD, D3DTRANSFORMDATA *, DWORD, DWORD *))
    UNSUPPORTED(LightElements, (DWORD, D3DLIGHTDATA *))
    UNSUPPORTED(GetBackground, (D3DMATERIALHANDLE *, WINBOOL *))
    UNSUPPORTED(GetBackgroundDepth, (IDirectDrawSurface **, WINBOOL *))
    UNSUPPORTED(AddLight, (IDirect3DLight *))
    UNSUPPORTED(DeleteLight, (IDirect3DLight *))
    UNSUPPORTED(NextLight, (IDirect3DLight *, IDirect3DLight **, DWORD))
    UNSUPPORTED(GetViewport2, (D3DVIEWPORT2 *))
};

struct Device final : IDirect3DDevice2
{
    virtual ~Device()
    {
        g_repaint = NULL;
        RendererStop();
    }
    COUNTED
    STDMETHODIMP QueryInterface(REFIID, void **) override { return E_NOINTERFACE; }
    STDMETHODIMP AddViewport(IDirect3DViewport2 *) override { return D3D_OK; }
    STDMETHODIMP SetCurrentViewport(IDirect3DViewport2 *) override { return D3D_OK; }
    STDMETHODIMP EnumTextureFormats(LPD3DENUMTEXTUREFORMATSCALLBACK callback, void *context) override
    {
        /* 256 colours, which the game prefers */
        Surface sample(DDSCAPS_TEXTURE, 0, 0);
        DDSURFACEDESC desc;
        sample.Describe(&desc);
        desc.dwFlags = DDSD_CAPS | DDSD_PIXELFORMAT;
        callback(&desc, context);
        return D3D_OK;
    }
    STDMETHODIMP BeginScene() override
    {
        FrameBeginScene();
        return D3D_OK;
    }
    STDMETHODIMP EndScene() override
    {
        FrameEndScene();
        return D3D_OK;
    }
    STDMETHODIMP SetRenderState(D3DRENDERSTATETYPE state, DWORD value) override
    {
        if (state == D3DRENDERSTATE_TEXTUREHANDLE)
        {
            auto found = g_textures.find(value);
            FrameSelectTexture(found == g_textures.end() ? NULL : found->second);
        }
        else
            FrameSetState(state, value);
        return D3D_OK;
    }
    STDMETHODIMP SetLightState(D3DLIGHTSTATETYPE, DWORD) override { return D3D_OK; }
    STDMETHODIMP DrawPrimitive(D3DPRIMITIVETYPE type, D3DVERTEXTYPE format, void *vertices, DWORD number,
                               DWORD) override
    {
        if (type != D3DPT_TRIANGLEFAN || format != D3DVT_TLVERTEX)
            return D3DERR_INVALIDVERTEXTYPE;
        FrameDrawFan((const GameVertex *)vertices, number);
        return D3D_OK;
    }
    UNSUPPORTED(GetCaps, (D3DDEVICEDESC *, D3DDEVICEDESC *))
    UNSUPPORTED(SwapTextureHandles, (IDirect3DTexture2 *, IDirect3DTexture2 *))
    UNSUPPORTED(GetStats, (D3DSTATS *))
    UNSUPPORTED(DeleteViewport, (IDirect3DViewport2 *))
    UNSUPPORTED(NextViewport, (IDirect3DViewport2 *, IDirect3DViewport2 **, DWORD))
    UNSUPPORTED(GetDirect3D, (IDirect3D2 **))
    UNSUPPORTED(GetCurrentViewport, (IDirect3DViewport2 **))
    UNSUPPORTED(SetRenderTarget, (IDirectDrawSurface *, DWORD))
    UNSUPPORTED(GetRenderTarget, (IDirectDrawSurface **))
    UNSUPPORTED(Begin, (D3DPRIMITIVETYPE, D3DVERTEXTYPE, DWORD))
    UNSUPPORTED(BeginIndexed, (D3DPRIMITIVETYPE, D3DVERTEXTYPE, void *, DWORD, DWORD))
    UNSUPPORTED(Vertex, (void *))
    UNSUPPORTED(Index, (WORD))
    UNSUPPORTED(End, (DWORD))
    UNSUPPORTED(GetRenderState, (D3DRENDERSTATETYPE, DWORD *))
    UNSUPPORTED(GetLightState, (D3DLIGHTSTATETYPE, DWORD *))
    UNSUPPORTED(SetTransform, (D3DTRANSFORMSTATETYPE, D3DMATRIX *))
    UNSUPPORTED(GetTransform, (D3DTRANSFORMSTATETYPE, D3DMATRIX *))
    UNSUPPORTED(MultiplyTransform, (D3DTRANSFORMSTATETYPE, D3DMATRIX *))
    UNSUPPORTED(DrawIndexedPrimitive,
                (D3DPRIMITIVETYPE, D3DVERTEXTYPE, void *, DWORD, WORD *, DWORD, DWORD))
    UNSUPPORTED(SetClipStatus, (D3DCLIPSTATUS *))
    UNSUPPORTED(GetClipStatus, (D3DCLIPSTATUS *))
};

/* ------------------------------------------------------------------------------------------ */

static HRESULT ListDevices(LPD3DENUMDEVICESCALLBACK callback, void *context)
{
    char name[] = "Direct3D HAL", description[] = "Miniature Racers Direct3D 9 hardware";
    GUID id = IID_IDirect3DHALDevice;
    D3DDEVICEDESC hardware = {}, software = {};
    hardware.dwSize = software.dwSize = sizeof(D3DDEVICEDESC);
    hardware.dwDevCaps = D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_TEXTURESYSTEMMEMORY;
    hardware.dwDeviceZBufferBitDepth = DDBD_16;
    hardware.dpcTriCaps.dwTextureFilterCaps = D3DPTFILTERCAPS_NEAREST | D3DPTFILTERCAPS_LINEAR;
    hardware.dpcTriCaps.dwSrcBlendCaps = D3DPBLENDCAPS_ONE;
    hardware.dpcTriCaps.dwShadeCaps = D3DPSHADECAPS_SPECULARGOURAUDRGB;
    callback(&id, description, name, &hardware, &software, context);
    return D3D_OK;
}

struct Direct3D final : IDirect3D
{
    virtual ~Direct3D() {}
    COUNTED
    STDMETHODIMP QueryInterface(REFIID, void **) override { return E_NOINTERFACE; }
    STDMETHODIMP EnumDevices(LPD3DENUMDEVICESCALLBACK callback, void *context) override
    {
        return ListDevices(callback, context);
    }
    UNSUPPORTED(Initialize, (REFIID))
    UNSUPPORTED(CreateLight, (IDirect3DLight **, IUnknown *))
    UNSUPPORTED(CreateMaterial, (IDirect3DMaterial **, IUnknown *))
    UNSUPPORTED(CreateViewport, (IDirect3DViewport **, IUnknown *))
    UNSUPPORTED(FindDevice, (D3DFINDDEVICESEARCH *, D3DFINDDEVICERESULT *))
};

struct Direct3D2 final : IDirect3D2
{
    virtual ~Direct3D2() {}
    COUNTED
    STDMETHODIMP QueryInterface(REFIID, void **) override { return E_NOINTERFACE; }
    STDMETHODIMP CreateMaterial(IDirect3DMaterial2 **material, IUnknown *) override
    {
        *material = new Material;
        return D3D_OK;
    }
    STDMETHODIMP CreateViewport(IDirect3DViewport2 **viewport, IUnknown *) override
    {
        *viewport = new Viewport;
        return D3D_OK;
    }
    STDMETHODIMP CreateDevice(REFCLSID, IDirectDrawSurface *, IDirect3DDevice2 **device) override
    {
        if (!RendererStart())
        {
            Log("Direct3D 9 could not start");
            return DDERR_GENERIC;
        }
        g_repaint = PaintNothing;       /* the window keeps the last picture by itself */
        *device = new Device;
        return D3D_OK;
    }
    UNSUPPORTED(EnumDevices, (LPD3DENUMDEVICESCALLBACK, void *))
    UNSUPPORTED(CreateLight, (IDirect3DLight **, IUnknown *))
    UNSUPPORTED(FindDevice, (D3DFINDDEVICESEARCH *, D3DFINDDEVICERESULT *))
};

/* ------------------------------------------------------------------------------------------ */

struct DirectDraw final : IDirectDraw, IDirectDraw2
{
    DWORD width = GAME_WIDTH, height = GAME_HEIGHT;     /* of the mode that the game asked for */

    virtual ~DirectDraw() {}
    COUNTED

    STDMETHODIMP QueryInterface(REFIID id, void **object) override
    {
        if (id == IID_IDirectDraw2)
        {
            AddRef();
            *object = static_cast<IDirectDraw2 *>(this);
        }
        else if (id == IID_IDirect3D)
            *object = static_cast<IDirect3D *>(new Direct3D);
        else if (id == IID_IDirect3D2)
            *object = static_cast<IDirect3D2 *>(new Direct3D2);
        else
        {
            *object = NULL;
            return E_NOINTERFACE;
        }
        return DD_OK;
    }
    STDMETHODIMP CreatePalette(DWORD, PALETTEENTRY *colours, IDirectDrawPalette **to, IUnknown *) override
    {
        Palette *palette = new Palette;
        memcpy(palette->entries, colours, sizeof(palette->entries));
        *to = palette;
        return DD_OK;
    }
    STDMETHODIMP CreateSurface(DDSURFACEDESC *desc, IDirectDrawSurface **to, IUnknown *) override
    {
        const DWORD caps = desc->ddsCaps.dwCaps;
        const bool screen = caps & DDSCAPS_PRIMARYSURFACE;
        Surface *surface = new Surface(caps, screen ? width : desc->dwWidth, screen ? height : desc->dwHeight);
        if (screen)
            surface->back = new Surface(caps & ~DDSCAPS_PRIMARYSURFACE, width, height);
        *to = surface;
        return DD_OK;
    }
    STDMETHODIMP EnumDisplayModes(DWORD, DDSURFACEDESC *, void *context, LPDDENUMMODESCALLBACK callback) override
    {
        for (DWORD depth : {8, 16})
        {
            for (DWORD size : {1, 2})
            {
                Surface mode(DDSCAPS_ZBUFFER, 320 * size, 240 * size);
                DDSURFACEDESC desc;
                mode.Describe(&desc);
                desc.ddpfPixelFormat.dwFlags = depth == 8 ? DDPF_RGB | DDPF_PALETTEINDEXED8 : DDPF_RGB;
                desc.ddpfPixelFormat.dwRGBBitCount = depth;
                if (callback(&desc, context) == DDENUMRET_CANCEL)
                    return DD_OK;
            }
        }
        return DD_OK;
    }
    STDMETHODIMP GetCaps(DDCAPS *hardware, DDCAPS *software) override
    {
        for (DDCAPS *caps : {hardware, software})
        {
            if (!caps)
                continue;
            const DWORD size = caps->dwSize;
            memset(caps, 0, size);
            caps->dwSize = size;
        }
        if (hardware && RendererAvailable())
            hardware->dwCaps = DDCAPS_3D;
        return DD_OK;
    }
    STDMETHODIMP SetCooperativeLevel(HWND window, DWORD) override
    {
        AdoptWindow(window);
        return DD_OK;
    }
    STDMETHODIMP SetDisplayMode(DWORD newWidth, DWORD newHeight, DWORD) override
    {
        width = newWidth;
        height = newHeight;
        return DD_OK;
    }
    STDMETHODIMP SetDisplayMode(DWORD newWidth, DWORD newHeight, DWORD depth, DWORD, DWORD) override
    {
        return SetDisplayMode(newWidth, newHeight, depth);
    }
    STDMETHODIMP GetMonitorFrequency(DWORD *frequency) override
    {
        *frequency = 60;
        return DD_OK;
    }
    STDMETHODIMP WaitForVerticalBlank(DWORD, HANDLE) override { return DD_OK; }
    STDMETHODIMP RestoreDisplayMode() override { return DD_OK; }
    STDMETHODIMP GetAvailableVidMem(DDSCAPS *, DWORD *total, DWORD *available) override
    {
        *total = *available = 64 << 20;
        return DD_OK;
    }

    UNSUPPORTED(Compact, ())
    UNSUPPORTED(CreateClipper, (DWORD, IDirectDrawClipper **, IUnknown *))
    UNSUPPORTED(DuplicateSurface, (IDirectDrawSurface *, IDirectDrawSurface **))
    UNSUPPORTED(EnumSurfaces, (DWORD, DDSURFACEDESC *, void *, LPDDENUMSURFACESCALLBACK))
    UNSUPPORTED(FlipToGDISurface, ())
    UNSUPPORTED(GetDisplayMode, (DDSURFACEDESC *))
    UNSUPPORTED(GetFourCCCodes, (DWORD *, DWORD *))
    UNSUPPORTED(GetGDISurface, (IDirectDrawSurface **))
    UNSUPPORTED(GetScanLine, (DWORD *))
    UNSUPPORTED(GetVerticalBlankStatus, (WINBOOL *))
    UNSUPPORTED(Initialize, (GUID *))
};

/* -- exports -- */

extern "C" HRESULT WINAPI DirectDrawCreate(GUID *, IDirectDraw **object, IUnknown *)
{
    MendSmacker();  /* loaded by now, which is not certain in DllMain */
    ReplaceVideos();
    *object = new DirectDraw;
    return DD_OK;
}

extern "C" HRESULT WINAPI DirectDrawEnumerateA(LPDDENUMCALLBACKA callback, void *context)
{
    char description[] = "Primary Display Driver", name[] = "display";
    callback(NULL, description, name, context);
    return DD_OK;
}

extern "C" BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, void *)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(self);
        SetProcessDPIAware();   /* else Windows enlarges the window once more on a dense screen */
        StartLog(self);
        LoadSettings(self);
        DebugStart(self);
        RedirectRegistry();
        WatchProgram();
        WatchTime();
        MoveMusicToThread();
    }
    else if (reason == DLL_PROCESS_DETACH)
        Log("The program ended");
    return TRUE;
}
