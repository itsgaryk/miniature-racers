/* directx.h - DirectDraw, Direct3D and DirectInput set-up of the Windows version.
   Names are ours unless a comment says otherwise. */

#ifndef DIRECTX_H
#define DIRECTX_H

#define DIRECTDRAW_VERSION	0x0500
#define DIRECTINPUT_VERSION	0x0500

#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <d3d.h>
#include <dinput.h>
#include <dsound.h>

#define MAX_JOYSTICKS		16
#define MAX_DRIVERS		3
#define MAX_MODES		20
#define MAX_DRIVER_MODES	3
#define MAX_TEXTURES		540
#define NUM_CONTROL_SETS	17
#define NUM_CONTROLS		16
#define KEYBOARD_STATE_SIZE	256

#define REGISTRY_KEY		"Software\\Toolbox Design\\Micro Machines V3"

/* Joystick direction bits; the buttons follow from bit 4 */
#define JOY_RIGHT		0x00000001
#define JOY_LEFT		0x00000002
#define JOY_DOWN		0x00000004
#define JOY_UP			0x00000008
#define JOY_FEW_BUTTONS		0x80000000	/* fewer than five buttons */
#define JOY_ABSENT		0xFFFFFFFF

typedef struct {
	int width;
	int height;
} DisplayMode;

/* One DirectDraw driver and what its Direct3D hardware device can do (0x98 bytes) */
typedef struct {
	GUID *deviceGuid;			/* 00: points at deviceId */
	GUID deviceId;				/* 04 */
	GUID *driverGuid;			/* 14: points at driverId, NULL for the primary driver */
	GUID driverId;				/* 18 */
	int field_28;				/* 28 */
	int zBufferlessHsr;			/* 2C */
	int texturing;				/* 30 */
	int bilinear;				/* 34 */
	int trilinear;				/* 38 */
	int specular;				/* 3C */
	int additiveBlend;			/* 40 */
	int zBuffer;				/* 44 */
	int zBufferDepth;			/* 48 */
	int videoMemoryTextures;		/* 4C */
	int agpTextures;			/* 50 */
	int systemMemoryTextures;		/* 54 */
	DWORD videoMemory;			/* 58: rounded down to a power of two */
	int numModes8;				/* 5C */
	DisplayMode modes8[MAX_DRIVER_MODES];	/* 60 */
	int numModes16;				/* 78 */
	DisplayMode modes16[MAX_DRIVER_MODES];	/* 7C */
	DWORD score;				/* 94: number of useful features */
} Driver;

typedef struct {
	DWORD count;
	DWORD best;
	DWORD current;
	Driver drivers[MAX_DRIVERS];
} DriverList;

typedef struct {
	int count;
	DWORD state[MAX_JOYSTICKS];		/* JOY_ bits */
} JoystickState;

/* Texture format picked by the enumeration callback */
typedef struct {
	DWORD pixelFlags;			/* DDPF_ flag of the kind of format */
	DDSURFACEDESC desc;
} TextureFormat;

/* The error reporters show nothing: they release DirectX and leave the program */
void sub_43fb60(HRESULT result, const char *file, int line);
void sub_440430(HRESULT result, const char *file, int line);
void sub_440610(HRESULT result, const char *file, int line);
void sub_440880(HRESULT result, const char *file, int line);

#define DD_CHECK(call)		{ HRESULT result = call; if (result != DD_OK) sub_43fb60(result, __FILE__, __LINE__); }
#define D3D_CHECK(call)		{ HRESULT result = call; if (result != D3D_OK) sub_440610(result, __FILE__, __LINE__); }
#define DI_CHECK(call)		{ HRESULT result = call; if (result != DI_OK) sub_440880(result, __FILE__, __LINE__); }

#define RELEASE(object)		if (object) { (object)->Release(); (object) = NULL; }

int sub_440a70(void);
int sub_440ca0(HWND window, HINSTANCE instance);
int sub_440ea0(void);
int sub_4410a0(void);
BOOL CALLBACK sub_441260(GUID *guid, LPSTR description, LPSTR name, LPVOID context);
int sub_4412e0(Driver *driver, IDirectDraw2 *ddraw);
HRESULT CALLBACK sub_441530(DDSURFACEDESC *desc, LPVOID context);
void sub_4415f0(Driver *driver, IDirectDraw2 *ddraw);
HRESULT CALLBACK sub_441650(GUID *guid, LPSTR description, LPSTR name, D3DDEVICEDESC *hardware,
	D3DDEVICEDESC *software, LPVOID context);
HRESULT CALLBACK sub_441820(DDSURFACEDESC *desc, LPVOID context);
void sub_4419b0(void);
void sub_441a80(void);
int sub_441b00(HWND window, HINSTANCE instance, int software);
int sub_441dc0(void);

/* Second half of directx.cpp */
int sub_4423d0(void);
int sub_442720(void);

/* Other files */
int sub_448c30(void);
BYTE *sub_450bc0(void);
JoystickState *sub_450bd0(void);
int (*sub_450be0(void))[NUM_CONTROLS];

/* Globals of directx.cpp, by address */
extern int g_470b00;			/* 470B00: additive blending available */
extern int g_470b0c;			/* 470B0C: specular available */
extern int g_470b14;			/* 470B14: frames until F-key toggle is read again */

extern DisplayMode g_4c6e08[MAX_MODES];	/* 4C6E08: 8-bit modes found */
extern HINSTANCE g_4c6ea8;		/* 4C6EA8 */
extern HWND g_4c6eac;			/* 4C6EAC */
extern DWORD g_4c6eb0;			/* 4C6EB0: drivers enumerated so far */
extern int g_4c6eb8[MAX_JOYSTICKS];	/* 4C6EB8: x below this is left */
extern int g_4c6ef8[MAX_JOYSTICKS];	/* 4C6EF8: x above this is right */
extern DriverList g_4c6f38;		/* 4C6F38 */
extern int g_4c7110[MAX_JOYSTICKS];	/* 4C7110: y below this is up */
extern int g_4c7150[MAX_JOYSTICKS];	/* 4C7150: y above this is down */
extern DisplayMode g_4c71b0[MAX_MODES];	/* 4C71B0: 16-bit modes found */
extern int g_4c7258;			/* 4C7258: screen width */
extern int g_4c725c;			/* 4C725C: screen height */
extern int g_4c7260;			/* 4C7260: bits per pixel */
extern IDirectDrawSurface *g_4c7264;	/* 4C7264: front buffer */
extern IDirectDrawSurface *g_4c7268;	/* 4C7268: back buffer */
extern int g_4c726c;			/* 4C726C: exclusive full-screen mode */
extern int g_4c72e0;			/* 4C72E0 */
extern IDirectDraw *g_4c72e8;		/* 4C72E8 */
extern IDirectDraw2 *g_4c72ec;		/* 4C72EC */
extern IDirect3D2 *g_4c72f0;		/* 4C72F0 */
extern IUnknown *g_4c72f4;		/* 4C72F4: type unknown */
extern IUnknown *g_4c72f8;		/* 4C72F8: type unknown */
extern int g_4c72fc;			/* 4C72FC */
extern IUnknown *g_4c7300;		/* 4C7300: type unknown */
extern IDirect3DDevice2 *g_4c7304;	/* 4C7304 */
extern IUnknown *g_4c7308;		/* 4C7308: type unknown */
extern IUnknown *g_4c8f0c;		/* 4C8F0C: type unknown */
extern IUnknown *g_4c8f10[MAX_TEXTURES];	/* 4C8F10: type unknown */
extern IDirectInputDevice *g_4ca380;	/* 4CA380: keyboard */
extern int g_4ca3a8;			/* 4CA3A8: keyboard acquired */
extern IDirectInput *g_4ca3ac;		/* 4CA3AC */
extern UINT g_4ca3b0;			/* 4CA3B0: joysticks supported by the driver */
extern JoystickState *g_4ca3b4;		/* 4CA3B4 */
extern int g_4ca5bc;			/* 4CA5BC: number of 8-bit modes */
extern int g_4cadc0;			/* 4CADC0: number of 16-bit modes */
extern JOYCAPS g_4cadc8[MAX_JOYSTICKS];	/* 4CADC8 */
extern int (*g_4cc708)[NUM_CONTROLS];	/* 4CC708: control settings */
extern int g_4cc7b0;			/* 4CC7B0: Direct3D hardware in use */
extern BYTE *g_4cc838;			/* 4CC838: keyboard state */

/* Globals of other files */
extern int g_4734cc;
extern int g_4734d0;
extern int g_4734d4;
extern int g_4734f0;
extern int g_592e00;

#endif
