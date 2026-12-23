/* directx.h - DirectDraw, Direct3D and DirectInput set-up of the Windows version.
   Names are ours unless a comment says otherwise. */

#ifndef DIRECTX_H
#define DIRECTX_H

#define DIRECTDRAW_VERSION  0x0500
#define DIRECTINPUT_VERSION 0x0500

#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <d3d.h>
#include <dinput.h>
#include <dsound.h>
#include "trackobj.h"

#define MAX_DRIVERS         3
#define MAX_MODES           20
#define MAX_DRIVER_MODES    3
#define MAX_TEXTURES        540
#define NUM_CONTROL_SETS    17
#define KEYBOARD_STATE_SIZE 256

#define TEXTURE_PAGES 256
#define TEXTURE_SIZE 256
#define MAX_MATERIALS 512
#define MAX_SOUND_BUFFERS 540
#define VOLUME_LEVELS 128

#define REGISTRY_KEY "Software\\Toolbox Design\\Micro Machines V3"

/* Joystick direction bits; the buttons follow from bit 4 */
#define JOY_RIGHT       0x00000001
#define JOY_LEFT        0x00000002
#define JOY_DOWN        0x00000004
#define JOY_UP          0x00000008
#define JOY_FEW_BUTTONS 0x80000000 /* fewer than five buttons */
#define JOY_ABSENT      0xFFFFFFFF

typedef struct
{
    int width;
    int height;
} displayMode_t;

/* One DirectDraw driver and what its Direct3D hardware device can do (0x98 bytes) */
typedef struct
{
    GUID *deviceGuid;                      /* 00: points at deviceId */
    GUID deviceId;                         /* 04 */
    GUID *driverGuid;                      /* 14: points at driverId, NULL for the primary driver */
    GUID driverId;                         /* 18 */
    int unk_28;                            /* 28 */
    int zBufferlessHsr;                    /* 2C */
    int texturing;                         /* 30 */
    int bilinear;                          /* 34 */
    int trilinear;                         /* 38 */
    int specular;                          /* 3C */
    int additiveBlend;                     /* 40 */
    int zBuffer;                           /* 44 */
    int zBufferDepth;                      /* 48 */
    int videoMemoryTextures;               /* 4C */
    int agpTextures;                       /* 50 */
    int systemMemoryTextures;              /* 54 */
    DWORD videoMemory;                     /* 58: rounded down to a power of two */
    int numModes8;                         /* 5C */
    displayMode_t modes8[MAX_DRIVER_MODES];  /* 60 */
    int numModes16;                        /* 78 */
    displayMode_t modes16[MAX_DRIVER_MODES]; /* 7C */
    DWORD score;                           /* 94: number of useful features */
} driver_t;

typedef struct
{
    DWORD count;
    DWORD best;
    DWORD current;
    driver_t drivers[MAX_DRIVERS];
} driverList_t;

/* Texture format picked by the enumeration callback */
typedef struct
{
    DWORD pixelFlags; /* DDPF_ flag of the kind of format */
    DDSURFACEDESC desc;
} textureFormat_t;

/* everything that is kept for the texture pages */
typedef struct
{
    D3DTEXTUREHANDLE handles[TEXTURE_PAGES];
    LPDIRECT3DTEXTURE2 textures[TEXTURE_PAGES];
    LPDIRECTDRAWSURFACE3 surfaces[TEXTURE_PAGES];
} textureCache_t;

/* the samples of one entry in the sound file */
typedef struct
{
    int first;
    int count;
} soundGroup_t;

/* a rectangle of a texture page */
typedef struct
{
    unsigned int flags;
    unsigned char u;
    unsigned char v;
    unsigned char width;
    unsigned char height;
} texRect_t;

/* Report a failed call and leave the program */
#define DD_CHECK(call)                                                                             \
    {                                                                                              \
        HRESULT result = call;                                                                     \
        if (result != DD_OK)                                                                       \
            sub_43fb60(result, __FILE__, __LINE__);                                                \
    }
#define DS_CHECK(call)                                                                             \
    {                                                                                              \
        HRESULT result = call;                                                                     \
        if (result != DS_OK)                                                                       \
            sub_440430(result, __FILE__, __LINE__);                                                \
    }
#define D3D_CHECK(call)                                                                            \
    {                                                                                              \
        HRESULT result = call;                                                                     \
        if (result != D3D_OK)                                                                      \
            sub_440610(result, __FILE__, __LINE__);                                                \
    }
#define DI_CHECK(call)                                                                             \
    {                                                                                              \
        HRESULT result = call;                                                                     \
        if (result != DI_OK)                                                                       \
            sub_440880(result, __FILE__, __LINE__);                                                \
    }

#define RELEASE(object)                                                                            \
    if (object)                                                                                    \
    {                                                                                              \
        (object)->Release();                                                                       \
        (object) = NULL;                                                                           \
    }

void sub_43fb60(HRESULT result, const char *file, int line);
void sub_440430(HRESULT result, const char *file, int line);
void sub_440610(HRESULT result, const char *file, int line);
void sub_440880(HRESULT result, const char *file, int line);
int sub_440a70(void);
int sub_440ca0(HWND window, HINSTANCE instance);
int sub_440ea0(void);
int sub_4410a0(void);
BOOL CALLBACK sub_441260(GUID *guid, LPSTR description, LPSTR name, LPVOID context);
int sub_4412e0(driver_t *driver, IDirectDraw2 *ddraw);
HRESULT CALLBACK sub_441530(DDSURFACEDESC *desc, LPVOID context);
void sub_4415f0(driver_t *driver, IDirectDraw2 *ddraw);
HRESULT CALLBACK sub_441650(GUID *guid, LPSTR description, LPSTR name, D3DDEVICEDESC *hardware,
                            D3DDEVICEDESC *software, LPVOID context);
HRESULT CALLBACK sub_441820(DDSURFACEDESC *desc, LPVOID context);
void sub_4419b0(void);
void sub_441a80(void);
int sub_441b00(HWND window, HINSTANCE instance, int software);
int sub_441dc0(void);
int sub_441f60(void);
int sub_441fa0(void);
int sub_441fe0(void);
int sub_442230(void);
int sub_442340(int red, int green, int blue);
int sub_4423d0(void);
int sub_442720(void);
void sub_4429f0(int depth);
void sub_442a20(void);
void sub_442a50(void);
void sub_442aa0(void);
int sub_442ae0(int width, int height);
int sub_442c10(void);
int sub_442d60(void);
void sub_442e50(void);
int sub_442fa0(int page);
int sub_443170(int page);
void sub_443370(void);
int sub_443440(void);
int sub_443490(void);
void sub_443530(void);
void sub_443cf0(texRect_t *sprite, short x, short y, int doubled, int z, DWORD *colors);
int sub_443f40(void);
void sub_444110(void);
void sub_444190(int arg);

extern "C" const DIDATAFORMAT c_dfDIKeyboard;             // 0x004629c0 from dinput.lib

extern int g_depthBias;                                 // 0x0046cd74
extern int g_470b00;                                    // no stippled alpha when set
extern int g_linearFiltering;                           // 0x00470b04
extern int g_spriteDepthForced;                         // 0x00470b08
extern int g_470b0c;                                    // specular available
extern int g_spriteDepth;                               // 0x00470b10
extern int g_470b14;                                    // frames until F-key toggle is read again
extern int g_inScene;                                   // 0x00470b18
extern int g_colorKeyOn;                                // 0x00470b1c
extern int g_blendOn;                                   // 0x00470b20
extern D3DTEXTUREHANDLE g_currentTexture;               // 0x00470b28
extern displayMode_t g_4c6e08[MAX_MODES];               // 8-bit modes found
extern HINSTANCE g_4c6ea8;
extern HWND g_window;                                   // 0x004c6eac
extern DWORD g_4c6eb0;                                  // drivers enumerated so far
extern int g_4c6eb8[MAX_JOYSTICKS];                     // x below this is left
extern int g_4c6ef8[MAX_JOYSTICKS];                     // x above this is right
extern driverList_t g_drivers;                          // 0x004c6f38
extern int g_4c7110[MAX_JOYSTICKS];                     // y below this is up
extern int g_4c7150[MAX_JOYSTICKS];                     // y above this is down
extern displayMode_t g_4c71b0[MAX_MODES];               // 16-bit modes found
extern int g_4c7250;                                    // set when the materials are created
extern int g_screenWidth;                               // 0x004c7258
extern int g_screenHeight;                              // 0x004c725c
extern int g_screenDepth;                               // 0x004c7260
extern LPDIRECTDRAWSURFACE g_primarySurface;            // 0x004c7264
extern LPDIRECTDRAWSURFACE g_backSurface;               // 0x004c7268
extern int g_fullScreen;                                // 0x004c726c
extern textureFormat_t g_textureFormat;                 // 0x004c7270
extern int g_4c72e0;
extern int g_soundAvailable;                            // 0x004c72e4
extern LPDIRECTDRAW g_directDraw;                       // 0x004c72e8
extern LPDIRECTDRAW2 g_directDraw2;                     // 0x004c72ec
extern LPDIRECT3D2 g_direct3D;                          // 0x004c72f0
extern LPDIRECTSOUND g_directSound;                     // 0x004c72f4
extern LPDIRECTDRAWSURFACE g_zBuffer;                   // 0x004c72f8
extern LPDIRECTDRAWPALETTE g_palette;                   // 0x004c72fc
extern LPDIRECT3DVIEWPORT2 g_viewport;                  // 0x004c7300
extern LPDIRECT3DDEVICE2 g_device;                      // 0x004c7304
extern LPDIRECT3DMATERIAL2 g_background;                // 0x004c7308
extern LPDIRECT3DMATERIAL2 g_materials[MAX_MATERIALS];  // 0x004c730c
extern D3DMATERIALHANDLE g_materialHandles[MAX_MATERIALS];// 0x004c7b0c
extern textureCache_t g_textureCache;                   // 0x004c830c
extern LPDIRECTDRAWSURFACE3 g_stagingSurface;           // 0x004c8f0c
extern LPDIRECTSOUNDBUFFER g_soundBuffers[MAX_SOUND_BUFFERS];// 0x004c8f10
extern soundGroup_t g_soundGroups[256];                 // 0x004c9780
extern DWORD g_palette16[256];                          // 0x004c9f80
extern IDirectInputDevice *g_4ca380;                    // keyboard
extern int g_4ca3a8;                                    // keyboard acquired
extern IDirectInput *g_4ca3ac;
extern UINT g_4ca3b0;                                   // joysticks supported by the driver
extern joystickState_t *g_4ca3b4;
extern int g_volumes[VOLUME_LEVELS];                    // 0x004ca3b8
extern int g_4ca5bc;                                    // number of 8-bit modes
extern int g_4cadc0;                                    // number of 16-bit modes
extern JOYCAPS g_4cadc8[MAX_JOYSTICKS];
extern int (*g_4cc708)[NUM_CONTROLS];                   // control settings
extern int g_hardware3D;                                // 0x004cc7b0
extern D3DTLVERTEX g_polyVerts[4];                      // 0x004cc7b8
extern BYTE *g_4cc838;                                  // keyboard state

#endif
