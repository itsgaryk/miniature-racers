/* directx.cpp -- DirectDraw, Direct3D, DirectSound and DirectInput

   The error reports record the line number, so the blank lines and the compact brace style are
   there to put each call on the line it had in the original file.

   sub_440ea0 does not match: the original reads g_592e00 as an int there, although comm.c defines
   it as a short, so this file must have had its own wrong declaration of it. Every other file reads
   it as a short. */

#define INITGUID                    /* the GUIDs used here are defined in this file */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "directx_local.h"
#include "comm.h"
#include "geometry.h"
#include "loader.h"
#include "hud.h"
#include "savefile.h"
#include "scene.h"
#include "trackobj.h"
#include "winmain.h"

// GLOBAL: 0x00470b00
int g_470b00 = 0;
// GLOBAL: 0x00470b04
int g_linearFiltering = 0;
// GLOBAL: 0x00470b08
int g_spriteDepthForced = 0;
// GLOBAL: 0x00470b0c
int g_470b0c = 0;
// GLOBAL: 0x00470b10
int g_spriteDepth = 1;
// GLOBAL: 0x00470b14
int g_470b14 = 50;
// GLOBAL: 0x00470b18
int g_inScene = 0;
// GLOBAL: 0x00470b1c
int g_colorKeyOn = 0;
// GLOBAL: 0x00470b20
int g_blendOn = 0;
// GLOBAL: 0x00470b28
D3DTEXTUREHANDLE g_currentTexture = -1;
// GLOBAL: 0x00470b30
int g_470b30[90] =
{
       974,   1032,   1093,   1158,   1127,   1300,   1378,   1459,   1546,   1638,
      1736,   1839,   1948,   2064,   2187,   2317,   2455,   2601,   2756,   2919,
      3093,   3277,   3472,   3678,   3897,   4129,   4374,   4635,   4910,   5202,
      5512,   5839,   6187,   6554,   6944,   7357,   7795,   8258,   8749,   9270,
      9821,  10405,  11025,  11680,  12375,  13111,  13890,  14716,  15591,  16518,
     17501,  18541,  19644,  20812,  22050,  23361,  24750,  26222,  27781,  29433,
     31183,  33037,  35002,  37083,  39288,  41624,  44100,  46722,  49500,  52444,
     55562,  58866,  62366,  66075,  70004,  74167,  78577,  83249,  88200, 934444,
     99001,  99001,  99001,  99001,  99001,  99001,  99001,  99001,  99001,  99001
};
// GLOBAL: 0x004734c8
s32 g_4734c8 = 0;

// GLOBAL: 0x004c6e08
displayMode_t g_4c6e08[MAX_MODES];
// GLOBAL: 0x004c6ea8
HINSTANCE g_4c6ea8;
// GLOBAL: 0x004c6eac
HWND g_window;
// GLOBAL: 0x004c6eb0
DWORD g_4c6eb0;
// GLOBAL: 0x004c6eb8
int g_4c6eb8[MAX_JOYSTICKS];
// GLOBAL: 0x004c6ef8
int g_4c6ef8[MAX_JOYSTICKS];
// GLOBAL: 0x004c6f38
driverList_t g_drivers;
// GLOBAL: 0x004c7110
int g_4c7110[MAX_JOYSTICKS];
// GLOBAL: 0x004c7150
int g_4c7150[MAX_JOYSTICKS];
// GLOBAL: 0x004c7190
int g_4c7190[CAR_SLOTS];
// GLOBAL: 0x004c71b0
displayMode_t g_4c71b0[MAX_MODES];
// GLOBAL: 0x004c7250
int g_4c7250;
// GLOBAL: 0x004c7258
int g_screenWidth;
// GLOBAL: 0x004c725c
int g_screenHeight;
// GLOBAL: 0x004c7260
int g_screenDepth;
// GLOBAL: 0x004c7264
LPDIRECTDRAWSURFACE g_primarySurface;
// GLOBAL: 0x004c7268
LPDIRECTDRAWSURFACE g_backSurface;
// GLOBAL: 0x004c726c
int g_fullScreen;
// GLOBAL: 0x004c7270
textureFormat_t g_textureFormat;
// GLOBAL: 0x004c72e0
int g_4c72e0;
// GLOBAL: 0x004c72e4
int g_soundAvailable;
// GLOBAL: 0x004c72e8
LPDIRECTDRAW g_directDraw;
// GLOBAL: 0x004c72ec
LPDIRECTDRAW2 g_directDraw2;
// GLOBAL: 0x004c72f0
LPDIRECT3D2 g_direct3D;
// GLOBAL: 0x004c72f4
LPDIRECTSOUND g_directSound;
// GLOBAL: 0x004c72f8
LPDIRECTDRAWSURFACE g_zBuffer;
// GLOBAL: 0x004c72fc
LPDIRECTDRAWPALETTE g_palette;
// GLOBAL: 0x004c7300
LPDIRECT3DVIEWPORT2 g_viewport;
// GLOBAL: 0x004c7304
LPDIRECT3DDEVICE2 g_device;
// GLOBAL: 0x004c7308
LPDIRECT3DMATERIAL2 g_background;
// GLOBAL: 0x004c730c
LPDIRECT3DMATERIAL2 g_materials[MAX_MATERIALS];
// GLOBAL: 0x004c7b0c
D3DMATERIALHANDLE g_materialHandles[MAX_MATERIALS];
// GLOBAL: 0x004c830c
textureCache_t g_textureCache;
// GLOBAL: 0x004c8f0c
LPDIRECTDRAWSURFACE3 g_stagingSurface;
// GLOBAL: 0x004c8f10
LPDIRECTSOUNDBUFFER g_soundBuffers[MAX_SOUND_BUFFERS];
// GLOBAL: 0x004c9780
soundGroup_t g_soundGroups[256];
// GLOBAL: 0x004c9f80
DWORD g_palette16[256];
// GLOBAL: 0x004ca380
IDirectInputDevice *g_4ca380;
// GLOBAL: 0x004ca388
int g_4ca388[8];
// GLOBAL: 0x004ca3a8
int g_4ca3a8;
// GLOBAL: 0x004ca3ac
IDirectInput *g_4ca3ac;
// GLOBAL: 0x004ca3b0
UINT g_4ca3b0;
// GLOBAL: 0x004ca3b4
joystickState_t *g_4ca3b4;
// GLOBAL: 0x004ca3b8
int g_volumes[VOLUME_LEVELS];
// GLOBAL: 0x004ca5b8
char *g_4ca5b8;
// GLOBAL: 0x004ca5bc
int g_4ca5bc;
// GLOBAL: 0x004cadc0
int g_4cadc0;
// GLOBAL: 0x004cadc8
JOYCAPS g_4cadc8[MAX_JOYSTICKS];
// GLOBAL: 0x004cc708
controls_t *g_4cc708;
// GLOBAL: 0x004cc710
sampleChunk_t *g_4cc710[CAR_SLOTS * CAR_SAMPLES];
// GLOBAL: 0x004cc7b0
int g_hardware3D;
// GLOBAL: 0x004cc7b8
D3DTLVERTEX g_polyVerts[4];
// GLOBAL: 0x004cc838
BYTE *g_4cc838;

#line 1 "D:\\prog\\micro_sdk\\directx.cpp"
/* Reports a failed DirectDraw call, then leaves the program */
// FUNCTION: 0x0043fb60
void sub_43fb60(HRESULT result, const char *file, int line) {
    char error[256];
    char message[1024];

    switch (result) {
    case DDERR_ALREADYINITIALIZED: sprintf(error, "DDERR_ALREADYINITIALIZED"); break;
    case DDERR_CANNOTATTACHSURFACE: sprintf(error, "DDERR_CANNOTATTACHSURFACE"); break;
    case DDERR_CANNOTDETACHSURFACE: sprintf(error, "DDERR_CANNOTDETACHSURFACE"); break;
    case DDERR_CURRENTLYNOTAVAIL: sprintf(error, "DDERR_CURRENTLYNOTAVAIL"); break;
    case DDERR_EXCEPTION: sprintf(error, "DDERR_EXCEPTION"); break;
    case DDERR_GENERIC: sprintf(error, "DDERR_GENERIC"); break;
    case DDERR_HEIGHTALIGN: sprintf(error, "DDERR_HEIGHTALIGN"); break;
    case DDERR_INCOMPATIBLEPRIMARY: sprintf(error, "DDERR_INCOMPATIBLEPRIMARY"); break;
    case DDERR_INVALIDCAPS: sprintf(error, "DDERR_INVALIDCAPS"); break;
    case DDERR_INVALIDCLIPLIST: sprintf(error, "DDERR_INVALIDCLIPLIST"); break;
    case DDERR_INVALIDMODE: sprintf(error, "DDERR_INVALIDMODE"); break;
    case DDERR_INVALIDOBJECT: sprintf(error, "DDERR_INVALIDOBJECT"); break;
    case DDERR_INVALIDPARAMS: sprintf(error, "DDERR_INVALIDPARAMS"); break;
    case DDERR_INVALIDPIXELFORMAT: sprintf(error, "DDERR_INVALIDPIXELFORMAT"); break;
    case DDERR_INVALIDRECT: sprintf(error, "DDERR_INVALIDRECT"); break;
    case DDERR_LOCKEDSURFACES: sprintf(error, "DDERR_LOCKEDSURFACES"); break;
    case DDERR_NO3D: sprintf(error, "DDERR_NO3D"); break;
    case DDERR_NOALPHAHW: sprintf(error, "DDERR_NOALPHAHW"); break;
    case DDERR_NOCLIPLIST: sprintf(error, "DDERR_NOCLIPLIST"); break;
    case DDERR_NOCOLORCONVHW: sprintf(error, "DDERR_NOCOLORCONVHW"); break;
    case DDERR_NOCOOPERATIVELEVELSET: sprintf(error, "DDERR_NOCOOPERATIVELEVELSET"); break;
    case DDERR_NOCOLORKEY: sprintf(error, "DDERR_NOCOLORKEY"); break;
    case DDERR_NOCOLORKEYHW: sprintf(error, "DDERR_NOCOLORKEYHW"); break;
    case DDERR_NODIRECTDRAWSUPPORT: sprintf(error, "DDERR_NODIRECTDRAWSUPPORT"); break;
    case DDERR_NOEXCLUSIVEMODE: sprintf(error, "DDERR_NOEXCLUSIVEMODE"); break;
    case DDERR_NOFLIPHW: sprintf(error, "DDERR_NOFLIPHW"); break;
    case DDERR_NOGDI: sprintf(error, "DDERR_NOGDI"); break;
    case DDERR_NOMIRRORHW: sprintf(error, "DDERR_NOMIRRORHW"); break;
    case DDERR_NOTFOUND: sprintf(error, "DDERR_NOTFOUND"); break;
    case DDERR_NOOVERLAYHW: sprintf(error, "DDERR_NOOVERLAYHW"); break;
    case DDERR_NORASTEROPHW: sprintf(error, "DDERR_NORASTEROPHW"); break;
    case DDERR_NOROTATIONHW: sprintf(error, "DDERR_NOROTATIONHW"); break;
    case DDERR_NOSTRETCHHW: sprintf(error, "DDERR_NOSTRETCHHW"); break;
    case DDERR_NOT4BITCOLOR: sprintf(error, "DDERR_NOT4BITCOLOR"); break;
    case DDERR_NOT4BITCOLORINDEX: sprintf(error, "DDERR_NOT4BITCOLORINDEX"); break;
    case DDERR_NOT8BITCOLOR: sprintf(error, "DDERR_NOT8BITCOLOR"); break;
    case DDERR_NOTEXTUREHW: sprintf(error, "DDERR_NOTEXTUREHW"); break;
    case DDERR_NOVSYNCHW: sprintf(error, "DDERR_NOVSYNCHW"); break;
    case DDERR_NOZBUFFERHW: sprintf(error, "DDERR_NOZBUFFERHW"); break;
    case DDERR_NOZOVERLAYHW: sprintf(error, "DDERR_NOZOVERLAYHW"); break;
    case DDERR_OUTOFCAPS: sprintf(error, "DDERR_OUTOFCAPS"); break;
    case DDERR_OUTOFMEMORY: sprintf(error, "DDERR_OUTOFMEMORY"); break;
    case DDERR_OUTOFVIDEOMEMORY: sprintf(error, "DDERR_OUTOFVIDEOMEMORY"); break;
    case DDERR_OVERLAYCANTCLIP: sprintf(error, "DDERR_OVERLAYCANTCLIP"); break;
    case DDERR_OVERLAYCOLORKEYONLYONEACTIVE: sprintf(error, "DDERR_OVERLAYCOLORKEYONLYONEACTIVE"); break;
    case DDERR_PALETTEBUSY: sprintf(error, "DDERR_PALETTEBUSY"); break;
    case DDERR_COLORKEYNOTSET: sprintf(error, "DDERR_COLORKEYNOTSET"); break;
    case DDERR_SURFACEALREADYATTACHED: sprintf(error, "DDERR_SURFACEALREADYATTACHED"); break;
    case DDERR_SURFACEALREADYDEPENDENT: sprintf(error, "DDERR_SURFACEALREADYDEPENDENT"); break;
    case DDERR_SURFACEBUSY: sprintf(error, "DDERR_SURFACEBUSY"); break;
    case DDERR_CANTLOCKSURFACE: sprintf(error, "DDERR_CANTLOCKSURFACE"); break;
    case DDERR_SURFACEISOBSCURED: sprintf(error, "DDERR_SURFACEISOBSCURED"); break;
    case DDERR_SURFACELOST: sprintf(error, "DDERR_SURFACELOST"); break;
    case DDERR_SURFACENOTATTACHED: sprintf(error, "DDERR_SURFACENOTATTACHED"); break;
    case DDERR_TOOBIGHEIGHT: sprintf(error, "DDERR_TOOBIGHEIGHT"); break;
    case DDERR_TOOBIGSIZE: sprintf(error, "DDERR_TOOBIGSIZE"); break;
    case DDERR_TOOBIGWIDTH: sprintf(error, "DDERR_TOOBIGWIDTH"); break;
    case DDERR_UNSUPPORTED: sprintf(error, "DDERR_UNSUPPORTED"); break;
    case DDERR_UNSUPPORTEDFORMAT: sprintf(error, "DDERR_UNSUPPORTEDFORMAT"); break;
    case DDERR_UNSUPPORTEDMASK: sprintf(error, "DDERR_UNSUPPORTEDMASK"); break;
    case DDERR_VERTICALBLANKINPROGRESS: sprintf(error, "DDERR_VERTICALBLANKINPROGRESS"); break;
    case DDERR_WASSTILLDRAWING: sprintf(error, "DDERR_WASSTILLDRAWING"); break;
    case DDERR_XALIGN: sprintf(error, "DDERR_XALIGN"); break;
    case DDERR_INVALIDDIRECTDRAWGUID: sprintf(error, "DDERR_INVALIDDIRECTDRAWGUID"); break;
    case DDERR_DIRECTDRAWALREADYCREATED: sprintf(error, "DDERR_DIRECTDRAWALREADYCREATED"); break;
    case DDERR_NODIRECTDRAWHW: sprintf(error, "DDERR_NODIRECTDRAWHW"); break;
    case DDERR_PRIMARYSURFACEALREADYEXISTS: sprintf(error, "DDERR_PRIMARYSURFACEALREADYEXISTS"); break;
    case DDERR_NOEMULATION: sprintf(error, "DDERR_NOEMULATION"); break;
    case DDERR_REGIONTOOSMALL: sprintf(error, "DDERR_REGIONTOOSMALL"); break;
    case DDERR_CLIPPERISUSINGHWND: sprintf(error, "DDERR_CLIPPERISUSINGHWND"); break;
    case DDERR_NOCLIPPERATTACHED: sprintf(error, "DDERR_NOCLIPPERATTACHED"); break;
    case DDERR_NOHWND: sprintf(error, "DDERR_NOHWND"); break;
    case DDERR_HWNDSUBCLASSED: sprintf(error, "DDERR_HWNDSUBCLASSED"); break;
    case DDERR_HWNDALREADYSET: sprintf(error, "DDERR_HWNDALREADYSET"); break;
    case DDERR_NOPALETTEATTACHED: sprintf(error, "DDERR_NOPALETTEATTACHED"); break;
    case DDERR_NOPALETTEHW: sprintf(error, "DDERR_NOPALETTEHW"); break;
    case DDERR_BLTFASTCANTCLIP: sprintf(error, "DDERR_BLTFASTCANTCLIP"); break;
    case DDERR_NOBLTHW: sprintf(error, "DDERR_NOBLTHW"); break;
    case DDERR_NODDROPSHW: sprintf(error, "DDERR_NODDROPSHW"); break;
    case DDERR_OVERLAYNOTVISIBLE: sprintf(error, "DDERR_OVERLAYNOTVISIBLE"); break;
    case DDERR_NOOVERLAYDEST: sprintf(error, "DDERR_NOOVERLAYDEST"); break;
    case DDERR_INVALIDPOSITION: sprintf(error, "DDERR_INVALIDPOSITION"); break;
    case DDERR_NOTAOVERLAYSURFACE: sprintf(error, "DDERR_NOTAOVERLAYSURFACE"); break;
    case DDERR_EXCLUSIVEMODEALREADYSET: sprintf(error, "DDERR_EXCLUSIVEMODEALREADYSET"); break;
    case DDERR_NOTFLIPPABLE: sprintf(error, "DDERR_NOTFLIPPABLE"); break;
    case DDERR_CANTDUPLICATE: sprintf(error, "DDERR_CANTDUPLICATE"); break;
    case DDERR_NOTLOCKED: sprintf(error, "DDERR_NOTLOCKED"); break;
    case DDERR_CANTCREATEDC: sprintf(error, "DDERR_CANTCREATEDC"); break;
    case DDERR_NODC: sprintf(error, "DDERR_NODC"); break;
    case DDERR_WRONGMODE: sprintf(error, "DDERR_WRONGMODE"); break;
    case DDERR_IMPLICITLYCREATED: sprintf(error, "DDERR_IMPLICITLYCREATED"); break;
    case DDERR_NOTPALETTIZED: sprintf(error, "DDERR_NOTPALETTIZED"); break;
    case DDERR_UNSUPPORTEDMODE: sprintf(error, "DDERR_UNSUPPORTEDMODE"); break;
    case DDERR_NOMIPMAPHW: sprintf(error, "DDERR_NOMIPMAPHW"); break;
    case DDERR_INVALIDSURFACETYPE: sprintf(error, "DDERR_INVALIDSURFACETYPE"); break;
    case DDERR_DCALREADYCREATED: sprintf(error, "DDERR_DCALREADYCREATED"); break;
    case DDERR_CANTPAGELOCK: sprintf(error, "DDERR_CANTPAGELOCK"); break;
    case DDERR_CANTPAGEUNLOCK: sprintf(error, "DDERR_CANTPAGEUNLOCK"); break;
    case DDERR_NOTPAGELOCKED: sprintf(error, "DDERR_NOTPAGELOCKED"); break;
    case DDERR_NOTINITIALIZED: sprintf(error, "DDERR_NOTINITIALIZED"); break;
    default: sprintf(error, "Unknown Error %xd", result); break;
    }
    sprintf(message, "DirectDraw Error %s\nin file %s at line %d\n", error, file, line);
    sub_441a80();
    exit(0);
}
/* Reports a failed DirectSound call, then leaves the program */
// FUNCTION: 0x00440430
void sub_440430(HRESULT result, const char *file, int line) {
    char error[256];
    char message[1024];

    switch (result) {
    case DSERR_ALLOCATED: sprintf(error, "DSERR_ALLOCATED"); break;
    case DSERR_CONTROLUNAVAIL: sprintf(error, "DSERR_CONTROLUNAVAIL"); break;
    case DSERR_INVALIDPARAM: sprintf(error, "DSERR_INVALIDPARAM"); break;
    case DSERR_INVALIDCALL: sprintf(error, "DSERR_INVALIDCALL"); break;
    case DSERR_GENERIC: sprintf(error, "DSERR_GENERIC"); break;
    case DSERR_PRIOLEVELNEEDED: sprintf(error, "DSERR_PRIOLEVELNEEDED"); break;
    case DSERR_OUTOFMEMORY: sprintf(error, "DSERR_OUTOFMEMORY"); break;
    case DSERR_BADFORMAT: sprintf(error, "DSERR_BADFORMAT"); break;
    case DSERR_UNSUPPORTED: sprintf(error, "DSERR_UNSUPPORTED"); break;
    case DSERR_NODRIVER: sprintf(error, "DSERR_NODRIVER"); break;
    case DSERR_ALREADYINITIALIZED: sprintf(error, "DSERR_ALREADYINITIALIZED"); break;
    case DSERR_NOAGGREGATION: sprintf(error, "DSERR_NOAGGREGATION"); break;
    case DSERR_BUFFERLOST: sprintf(error, "DSERR_BUFFERLOST"); break;
    case DSERR_OTHERAPPHASPRIO: sprintf(error, "DSERR_OTHERAPPHASPRIO"); break;
    case DSERR_UNINITIALIZED: sprintf(error, "DSERR_UNINITIALIZED"); break;
    default: sprintf(error, "Unknown Error"); break;
    }
    sprintf(message, "DirectSound Error %s\nin file %s at line %d\n", error, file, line);
    sub_441a80();
    exit(0);
}
/* Reports a failed Direct3D call, then leaves the program */
// FUNCTION: 0x00440610
void sub_440610(HRESULT result, const char *file, int line) {
    char error[256];
    char message[1024];

    switch (result) {
    case D3DERR_BADMAJORVERSION: sprintf(error, "D3DERR_BADMAJORVERSION"); break;
    case D3DERR_BADMINORVERSION: sprintf(error, "D3DERR_BADMINORVERSION"); break;
    case D3DERR_EXECUTE_CREATE_FAILED: sprintf(error, "D3DERR_EXECUTE_CREATE_FAILED"); break;
    case D3DERR_EXECUTE_DESTROY_FAILED: sprintf(error, "D3DERR_EXECUTE_DESTROY_FAILED"); break;
    case D3DERR_EXECUTE_LOCK_FAILED: sprintf(error, "D3DERR_EXECUTE_LOCK_FAILED"); break;
    case D3DERR_EXECUTE_UNLOCK_FAILED: sprintf(error, "D3DERR_EXECUTE_UNLOCK_FAILED"); break;
    case D3DERR_EXECUTE_LOCKED: sprintf(error, "D3DERR_EXECUTE_LOCKED"); break;
    case D3DERR_EXECUTE_NOT_LOCKED: sprintf(error, "D3DERR_EXECUTE_NOT_LOCKED"); break;
    case D3DERR_EXECUTE_FAILED: sprintf(error, "D3DERR_EXECUTE_FAILED"); break;
    case D3DERR_EXECUTE_CLIPPED_FAILED: sprintf(error, "D3DERR_EXECUTE_CLIPPED_FAILED"); break;
    case D3DERR_TEXTURE_NO_SUPPORT: sprintf(error, "D3DERR_TEXTURE_NO_SUPPORT"); break;
    case D3DERR_TEXTURE_CREATE_FAILED: sprintf(error, "D3DERR_TEXTURE_CREATE_FAILED"); break;
    case D3DERR_TEXTURE_DESTROY_FAILED: sprintf(error, "D3DERR_TEXTURE_DESTROY_FAILED"); break;
    case D3DERR_TEXTURE_LOCK_FAILED: sprintf(error, "D3DERR_TEXTURE_LOCK_FAILED"); break;
    case D3DERR_TEXTURE_UNLOCK_FAILED: sprintf(error, "D3DERR_TEXTURE_UNLOCK_FAILED"); break;
    case D3DERR_TEXTURE_LOAD_FAILED: sprintf(error, "D3DERR_TEXTURE_LOAD_FAILED"); break;
    case D3DERR_TEXTURE_SWAP_FAILED: sprintf(error, "D3DERR_TEXTURE_SWAP_FAILED"); break;
    case D3DERR_TEXTURE_LOCKED: sprintf(error, "D3DERR_TEXTURE_LOCKED"); break;
    case D3DERR_TEXTURE_NOT_LOCKED: sprintf(error, "D3DERR_TEXTURE_NOT_LOCKED"); break;
    case D3DERR_TEXTURE_GETSURF_FAILED: sprintf(error, "D3DERR_TEXTURE_GETSURF_FAILED"); break;
    case D3DERR_MATRIX_CREATE_FAILED: sprintf(error, "D3DERR_MATRIX_CREATE_FAILED"); break;
    case D3DERR_MATRIX_DESTROY_FAILED: sprintf(error, "D3DERR_MATRIX_DESTROY_FAILED"); break;
    case D3DERR_MATRIX_SETDATA_FAILED: sprintf(error, "D3DERR_MATRIX_SETDATA_FAILED"); break;
    case D3DERR_MATRIX_GETDATA_FAILED: sprintf(error, "D3DERR_MATRIX_GETDATA_FAILED"); break;
    case D3DERR_SETVIEWPORTDATA_FAILED: sprintf(error, "D3DERR_SETVIEWPORTDATA_FAILED"); break;
    case D3DERR_MATERIAL_CREATE_FAILED: sprintf(error, "D3DERR_MATERIAL_CREATE_FAILED"); break;
    case D3DERR_MATERIAL_DESTROY_FAILED: sprintf(error, "D3DERR_MATERIAL_DESTROY_FAILED"); break;
    case D3DERR_MATERIAL_SETDATA_FAILED: sprintf(error, "D3DERR_MATERIAL_SETDATA_FAILED"); break;
    case D3DERR_MATERIAL_GETDATA_FAILED: sprintf(error, "D3DERR_MATERIAL_GETDATA_FAILED"); break;
    case D3DERR_LIGHT_SET_FAILED: sprintf(error, "D3DERR_LIGHT_SET_FAILED"); break;
    case D3DERR_SCENE_IN_SCENE: sprintf(error, "D3DERR_SCENE_IN_SCENE"); break;
    case D3DERR_SCENE_NOT_IN_SCENE: sprintf(error, "D3DERR_SCENE_NOT_IN_SCENE"); break;
    case D3DERR_SCENE_BEGIN_FAILED: sprintf(error, "D3DERR_SCENE_BEGIN_FAILED"); break;
    case D3DERR_SCENE_END_FAILED: sprintf(error, "D3DERR_SCENE_END_FAILED"); break;
    default: sub_43fb60(result, file, line); break;
    }
    sprintf(message, "Direct3D Error %s\nin file %s at line %d\n", error, file, line);
    sub_441a80();
    exit(0);
}
/* Reports a failed DirectInput call, then leaves the program */
// FUNCTION: 0x00440880
void sub_440880(HRESULT result, const char *file, int line) {
    char error[256];
    char message[1024];

    switch (result) {
    case DI_NOTATTACHED: sprintf(error, "DI_NOTATTACHED"); break;
    case DI_POLLEDDEVICE: sprintf(error, "DI_POLLEDDEVICE"); break;
    case DIERR_OLDDIRECTINPUTVERSION: sprintf(error, "DIERR_OLDDIRECTINPUTVERSION"); break;
    case DIERR_BETADIRECTINPUTVERSION: sprintf(error, "DIERR_BETADIRECTINPUTVERSION"); break;
    case DIERR_BADDRIVERVER: sprintf(error, "DIERR_BADDRIVERVER"); break;
    case DIERR_DEVICENOTREG: sprintf(error, "DIERR_DEVICENOTREG"); break;
    case DIERR_OBJECTNOTFOUND: sprintf(error, "DIERR_OBJECTNOTFOUND"); break;
    case DIERR_INVALIDPARAM: sprintf(error, "DIERR_INVALIDPARAM"); break;
    case DIERR_NOINTERFACE: sprintf(error, "DIERR_NOINTERFACE"); break;
    case DIERR_GENERIC: sprintf(error, "DIERR_GENERIC"); break;
    case DIERR_OUTOFMEMORY: sprintf(error, "DIERR_OUTOFMEMORY"); break;
    case DIERR_UNSUPPORTED: sprintf(error, "DIERR_UNSUPPORTED"); break;
    case DIERR_NOTINITIALIZED: sprintf(error, "DIERR_NOTINITIALIZED"); break;
    case DIERR_ALREADYINITIALIZED: sprintf(error, "DIERR_ALREADYINITIALIZED"); break;
    case DIERR_NOAGGREGATION: sprintf(error, "DIERR_NOAGGREGATION"); break;
    case DIERR_OTHERAPPHASPRIO: sprintf(error, "DIERR_OTHERAPPHASPRIO"); break;
    case DIERR_INPUTLOST: sprintf(error, "DIERR_INPUTLOST"); break;
    case DIERR_ACQUIRED: sprintf(error, "DIERR_ACQUIRED"); break;
    case DIERR_NOTACQUIRED: sprintf(error, "DIERR_NOTACQUIRED"); break;
    default: sprintf(error, "Unknown Error"); break;
    }
    sprintf(message, "Direct Input Error %s\nin file %s at line %d\n", error, file, line);
    sub_441a80();
    exit(0);
}
/* Looks for joysticks and works out the direction thresholds of each */
// FUNCTION: 0x00440a70
int sub_440a70(void) {
    JOYINFOEX info;
    char message[2048];
    BOOL present;
    UINT i;

    info.dwSize = sizeof(info);
    info.dwFlags = JOY_RETURNBUTTONS;
    present = joyGetPosEx(JOYSTICKID1, &info) == JOYERR_NOERROR;
    if (!present) {
        g_4ca3b4->count = 0;
        for (int j = 0; j < MAX_JOYSTICKS; j++)
            g_4ca3b4->state[j] = JOY_ABSENT;
    } else {
        g_4ca3b0 = joyGetNumDevs();
        if (g_4ca3b0 > MAX_JOYSTICKS)
            g_4ca3b0 = MAX_JOYSTICKS;
        sprintf(message, "Driver supports %d joysticks\n", g_4ca3b0);

        g_4ca3b4->count = 0;
        if (g_4ca3b0) {
            for (i = 0; i < g_4ca3b0; i++) {
                if (joyGetDevCaps(i, &g_4cadc8[i], sizeof(JOYCAPS)) != JOYERR_NOERROR) {
                    g_4ca3b4->state[i] = JOY_ABSENT;
                    sprintf(message, "%d - not present\n", i);
                } else if (g_4cadc8[i].wNumButtons < 4) {
                    g_4ca3b4->state[i] = JOY_ABSENT;
                    sprintf(message, "%d - not enough buttons\n", i);
                } else {
                    g_4ca3b4->count++;
                    g_4ca3b4->state[i] = 0;
                    sprintf(message, "%d - Okay\n", i);

                    int margin = (g_4cadc8[i].wXmax - g_4cadc8[i].wXmin) * 20 / 100;
                    g_4c6ef8[i] = (g_4cadc8[i].wXmax - g_4cadc8[i].wXmin) / 2 + margin / 2;
                    g_4c6eb8[i] = g_4c6ef8[i] - margin;

                    margin = (g_4cadc8[i].wYmax - g_4cadc8[i].wYmin) * 20 / 100;
                    g_4c7150[i] = (g_4cadc8[i].wYmax - g_4cadc8[i].wYmin) / 2 + margin / 2;
                    g_4c7110[i] = g_4c7150[i] - margin;
                }
            }
        }
    }
    return 1;
}
/* Sets up the keyboard, loads the control settings and looks for joysticks */
// FUNCTION: 0x00440ca0
int sub_440ca0(HWND window, HINSTANCE instance) {
    HRESULT result;
    HKEY key;
    DWORD type;
    DWORD size;
    int i;
    int j;

    g_window = window;
    g_4c6ea8 = instance;
    g_4cc838 = sub_450bc0();
    g_4ca3b4 = sub_450bd0();
    g_4cc708 = sub_450be0();






































































































































    DI_CHECK(DirectInputCreate(g_4c6ea8, DIRECTINPUT_VERSION, &g_4ca3ac, NULL));


    DI_CHECK(g_4ca3ac->CreateDevice(GUID_SysKeyboard, &g_4ca380, NULL));


    DI_CHECK(g_4ca380->SetDataFormat(&c_dfDIKeyboard));


    DI_CHECK(g_4ca380->SetCooperativeLevel(g_window, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND));

    result = g_4ca380->Acquire();
    g_4ca3a8 = TRUE;
    if (FAILED(result))
        g_4ca3a8 = FALSE;

    RegOpenKeyEx(HKEY_LOCAL_MACHINE, REGISTRY_KEY, 0, KEY_ALL_ACCESS, &key);
    RegQueryValueEx(key, "Config", NULL, &type, NULL, &size);
    if (type == REG_BINARY && size == sizeof(int) * NUM_CONTROLS * (NUM_CONTROL_SETS - 1))
        RegQueryValueEx(key, "Config", NULL, &type, (LPBYTE)g_4cc708[1], &size);

    for (i = 1; i < NUM_CONTROL_SETS; i++) {
        for (j = NUM_CONTROLS - 1; j >= 4; j--) {
            if (g_4cc708[i][j - 4])
                g_4cc708[i][j] = 1 << (g_4cc708[i][j - 4] + 3);
            else
                g_4cc708[i][j] = 0;
        }
        g_4cc708[i][0] = JOY_LEFT;
        g_4cc708[i][1] = JOY_RIGHT;
        g_4cc708[i][2] = JOY_UP;
        g_4cc708[i][3] = JOY_DOWN;
        g_4cc708[i][8] = 0;
    }

    sub_440a70();
    return 1;
}
/* Reads the keyboard and the joysticks. F8 looks for joysticks again; P pauses */
// STUB: 0x00440ea0
int sub_440ea0(void) {
    JOYINFOEX info;
    HRESULT result;
    UINT i;

    result = g_4ca380->GetDeviceState(KEYBOARD_STATE_SIZE, g_4cc838);
    if (result != DI_OK) {
        if (result == DIERR_INPUTLOST)
            g_4ca3a8 = FALSE;
    }
    if (!g_4ca3a8) {
        if (SUCCEEDED(g_4ca380->Acquire()))
            g_4ca3a8 = TRUE;
    }

    if (g_4cc838[DIK_F8] & 0x80)
        sub_440a70();

    if (g_470b14) {
        g_470b14--;
    } else if (g_4734f0 == 4 && g_592e00 == 2 && (g_4cc838[DIK_P] & 0x80)) {
        g_4734d4 = sub_448c30() ^ 1;
        g_470b14 = 10;
    }

    info.dwSize = sizeof(info);
    info.dwFlags = JOY_RETURNX | JOY_RETURNY | JOY_RETURNBUTTONS;
    g_4ca3b4->count = 0;
    for (i = 0; i < g_4ca3b0; i++) {
        if (joyGetPosEx(i, &info) != JOYERR_NOERROR) {
            g_4ca3b4->state[i] = JOY_ABSENT;
        } else {
            g_4ca3b4->count++;
            DWORD buttons = 0xFFFFFFFF >> (32 - g_4cadc8[i].wNumButtons);
            g_4ca3b4->state[i] = (info.dwButtons & buttons) << 4;
            if ((int)info.dwXpos > g_4c6ef8[i])
                g_4ca3b4->state[i] |= JOY_RIGHT;
            if (g_4c6eb8[i] > (int)info.dwXpos)
                g_4ca3b4->state[i] |= JOY_LEFT;
            if ((int)info.dwYpos > g_4c7150[i])
                g_4ca3b4->state[i] |= JOY_DOWN;
            if (g_4c7110[i] > (int)info.dwYpos)
                g_4ca3b4->state[i] |= JOY_UP;
            g_4ca3b4->state[i] &= ~JOY_FEW_BUTTONS;
            if (g_4cadc8[i].wNumButtons < 5)
                g_4ca3b4->state[i] |= JOY_FEW_BUTTONS;
        }
    }
    return 0;
}
/* Lists the DirectDraw drivers with their abilities and picks the best one */
// FUNCTION: 0x004410a0
int sub_4410a0(void) {
    IDirectDraw *ddraw = NULL;
    IDirectDraw2 *ddraw2 = NULL;
    DDCAPS hardwareCaps;
    DDCAPS softwareCaps;

    g_4c6eb0 = 0;
    memset(&g_drivers, 0, sizeof(g_drivers));













































































































































    DD_CHECK(DirectDrawEnumerate(sub_441260, &g_drivers));
    g_drivers.count = g_4c6eb0;

    for (DWORD i = 0; i < g_drivers.count; i++) {







        DD_CHECK(DirectDrawCreate(g_drivers.drivers[i].driverGuid, &ddraw, NULL));
        DD_CHECK(ddraw->QueryInterface(IID_IDirectDraw2, (LPVOID *)&ddraw2));


        DD_CHECK(ddraw2->SetCooperativeLevel(g_window, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX));
        sub_4412e0(&g_drivers.drivers[i], ddraw2);
        DD_CHECK(ddraw2->SetCooperativeLevel(g_window, DDSCL_NORMAL));

        hardwareCaps.dwSize = sizeof(hardwareCaps);
        softwareCaps.dwSize = sizeof(softwareCaps);
        ddraw2->GetCaps(&hardwareCaps, &softwareCaps);
        if (hardwareCaps.dwCaps & DDCAPS_3D)
            sub_4415f0(&g_drivers.drivers[i], ddraw2);

        ddraw2->Release();
        ddraw->Release();
    }

    DWORD score = 0;
    DWORD best = 0;
    for (DWORD j = 0; j < g_drivers.count; j++) {
        if (g_drivers.drivers[j].score >= score) {
            best = j;
            score = g_drivers.drivers[j].score;
        }
    }
    g_drivers.best = best;
    g_drivers.current = best;
    return 1;
}
/* DirectDrawEnumerate callback: notes the identifier of a driver */
// FUNCTION: 0x00441260
BOOL CALLBACK sub_441260(GUID *guid, LPSTR description, LPSTR name, LPVOID context) {
    if (g_4c6eb0 == MAX_DRIVERS)
        return DDENUMRET_CANCEL;

    if (guid == NULL) {
        g_drivers.drivers[g_4c6eb0].driverGuid = NULL;
    } else {
        g_drivers.drivers[g_4c6eb0].driverId = *guid;
        g_drivers.drivers[g_4c6eb0].driverGuid = &g_drivers.drivers[g_4c6eb0].driverId;
    }
    g_4c6eb0++;
    return DDENUMRET_OK;
}
/* Finds how much texture memory a driver has and which useful screen modes */
// FUNCTION: 0x004412e0
int sub_4412e0(driver_t *driver, IDirectDraw2 *ddraw) {
    DDSCAPS caps;
    DWORD total;
    DWORD available;
    DWORD size;
    int swapped;
    int count;
    int i;

    caps.dwCaps = DDSCAPS_TEXTURE;
    ddraw->GetAvailableVidMem(&caps, &total, &available);
    for (size = 0x80000000; size != 1; size >>= 1) {
        if (total & size)
            break;
    }
    driver->videoMemory = size;

    g_4ca5bc = 0;
    g_4cadc0 = 0;









































    DD_CHECK(ddraw->EnumDisplayModes(0, NULL, NULL, sub_441530));

    do {
        swapped = FALSE;
        for (i = 0; i < g_4ca5bc - 1; i++) {
            if (g_4c6e08[i].width >= g_4c6e08[i + 1].width && g_4c6e08[i].height >= g_4c6e08[i + 1].height) {
                displayMode_t mode = g_4c6e08[i];
                g_4c6e08[i] = g_4c6e08[i + 1];
                g_4c6e08[i + 1] = mode;
                swapped = TRUE;
            }
        }
    } while (swapped);

    do {
        swapped = FALSE;
        for (i = 0; i < g_4cadc0 - 1; i++) {
            if (g_4c71b0[i].width >= g_4c71b0[i + 1].width && g_4c71b0[i].height >= g_4c71b0[i + 1].height) {
                displayMode_t mode = g_4c71b0[i];
                g_4c71b0[i] = g_4c71b0[i + 1];
                g_4c71b0[i + 1] = mode;
                swapped = TRUE;
            }
        }
    } while (swapped);

    if (g_4ca5bc) {
        count = g_4ca5bc;
        g_4ca5bc = 0;
        driver->modes8[0].width = -1;
        driver->modes8[0].height = -1;
        driver->modes8[1].width = -1;
        driver->modes8[1].height = -1;
        driver->modes8[2].width = -1;
        driver->modes8[2].height = -1;
        for (i = 0; i < count; i++) {
            if (g_4c6e08[i].width == 320 && g_4c6e08[i].height == 240) {
                driver->modes8[0] = g_4c6e08[i];
                g_4ca5bc++;
            }
            if (g_4c6e08[i].width == 640 && g_4c6e08[i].height == 480) {
                driver->modes8[1] = g_4c6e08[i];
                g_4ca5bc++;
            }
        }
    }

    if (g_4cadc0) {
        count = g_4cadc0;
        g_4cadc0 = 0;
        driver->modes16[0].width = -1;
        driver->modes16[0].height = -1;
        driver->modes16[1].width = -1;
        driver->modes16[1].height = -1;
        driver->modes16[2].width = -1;
        driver->modes16[2].height = -1;
        for (i = 0; i < count; i++) {
            if (g_4c71b0[i].width == 640 && g_4c71b0[i].height == 480) {
                driver->modes16[0] = g_4c71b0[i];
                g_4cadc0++;
            }
        }
    }

    driver->numModes8 = g_4ca5bc;
    driver->numModes16 = g_4cadc0;
    return 1;
}
/* EnumDisplayModes callback: collects the 8-bit and 16-bit modes up to 640 x 480 */
// FUNCTION: 0x00441530
HRESULT CALLBACK sub_441530(DDSURFACEDESC *desc, LPVOID context) {
    int width = desc->dwWidth;
    int height = desc->dwHeight;
    int depth = desc->ddpfPixelFormat.dwRGBBitCount;

    if (width > 640 || height > 480)
        return DDENUMRET_OK;

    if (depth != 8) {
        if (depth != 16)
            return DDENUMRET_OK;
        if (g_4cadc0 >= MAX_MODES)
            return DDENUMRET_OK;
        g_4c71b0[g_4cadc0].width = width;
        g_4c71b0[g_4cadc0].height = height;
        g_4cadc0++;
        return DDENUMRET_OK;
    }

    if (g_4ca5bc >= MAX_MODES)
        return DDENUMRET_OK;
    g_4c6e08[g_4ca5bc].width = width;
    g_4c6e08[g_4ca5bc].height = height;
    g_4ca5bc++;
    return DDENUMRET_OK;
}
/* Finds what the Direct3D hardware device of a driver can do */
// FUNCTION: 0x004415f0
void sub_4415f0(driver_t *driver, IDirectDraw2 *ddraw) {
    IDirect3D *d3d;












































































    D3D_CHECK(ddraw->QueryInterface(IID_IDirect3D, (LPVOID *)&d3d));

    D3D_CHECK(d3d->EnumDevices(sub_441650, driver));
    d3d->Release();
}
/* EnumDevices callback: fills in the abilities of the hardware device */
// FUNCTION: 0x00441650
HRESULT CALLBACK sub_441650(GUID *guid, LPSTR description, LPSTR name, D3DDEVICEDESC *hardware,
                            D3DDEVICEDESC *software, LPVOID context) {
    driver_t *driver = (driver_t *)context;
    int isHardware = FALSE;
    int score = 0;

    if (strstr(description, "Hardware"))
        isHardware = TRUE;
    if (strstr(description, "hardware"))
        isHardware = TRUE;
    if (strstr(description, "HARDWARE"))
        isHardware = TRUE;
    if (strstr(description, "HAL"))
        isHardware = TRUE;

    if (isHardware) {
        driver->deviceId = *guid;
        driver->deviceGuid = &driver->deviceId;
        if (hardware->dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_NEAREST) {
            driver->texturing = TRUE;
            score++;
        } else {
            driver->score = 0;
            return D3DENUMRET_OK;
        }
        if (hardware->dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ZBUFFERLESSHSR)
            driver->zBufferlessHsr = TRUE;
        if (hardware->dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_ONE) {
            driver->additiveBlend = TRUE;
            score++;
        }
        if (hardware->dpcTriCaps.dwShadeCaps & D3DPSHADECAPS_SPECULARGOURAUDRGB) {
            driver->specular = TRUE;
            score++;
        }
        if (hardware->dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEAR) {
            driver->bilinear = TRUE;
            score++;
        }
        if (hardware->dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEARMIPLINEAR)
            driver->trilinear = TRUE;
        if (hardware->dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY) {
            driver->videoMemoryTextures = TRUE;
            score++;
        }
        if (hardware->dwDevCaps & D3DDEVCAPS_TEXTURENONLOCALVIDMEM)
            driver->agpTextures = TRUE;
        if (hardware->dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY) {
            driver->systemMemoryTextures = TRUE;
            score++;
        }
        switch (hardware->dwDeviceZBufferBitDepth) {
        case DDBD_32:
            driver->zBufferDepth = 32;
            driver->zBuffer = TRUE;
            score++;
            break;
        case DDBD_24:
            driver->zBufferDepth = 24;
            driver->zBuffer = TRUE;
            score++;
            break;
        case DDBD_16:
            driver->zBufferDepth = 16;
            driver->zBuffer = TRUE;
            score++;
            break;
        }
        driver->score = score;
    } else {
        driver->score = 0;
    }
    return D3DENUMRET_OK;
}
/* EnumTextureFormats callback: prefers 8-bit palettes, then 5551, then 4444 */
// FUNCTION: 0x00441820
HRESULT CALLBACK sub_441820(DDSURFACEDESC *desc, LPVOID context) {
    textureFormat_t *format = (textureFormat_t *)context;
    DWORD mask;
    int red;
    int green;
    int blue;
    int alpha;

    if (desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8) {
        format->pixelFlags = DDPF_PALETTEINDEXED8;
        format->desc = *desc;
        return D3DENUMRET_OK;
    }
    if (format->pixelFlags == DDPF_PALETTEINDEXED8)
        return D3DENUMRET_OK;

    if (!(desc->ddpfPixelFormat.dwFlags & (DDPF_PALETTEINDEXED1 | DDPF_PALETTEINDEXED2 | DDPF_PALETTEINDEXED4))) {
        if (desc->ddpfPixelFormat.dwFlags & DDPF_ALPHAPIXELS) {
            for (mask = desc->ddpfPixelFormat.dwRBitMask; !(mask & 1); mask >>= 1)
                ;
            for (red = 0; mask & 1; red++)
                mask >>= 1;
            for (mask = desc->ddpfPixelFormat.dwGBitMask; !(mask & 1); mask >>= 1)
                ;
            for (green = 0; mask & 1; green++)
                mask >>= 1;
            for (mask = desc->ddpfPixelFormat.dwBBitMask; !(mask & 1); mask >>= 1)
                ;
            for (blue = 0; mask & 1; blue++)
                mask >>= 1;
            for (mask = desc->ddpfPixelFormat.dwRGBAlphaBitMask; !(mask & 1); mask >>= 1)
                ;
            for (alpha = 0; mask & 1; alpha++)
                mask >>= 1;

            if (red == 5 && green == 5 && blue == 5 && alpha == 1 && !g_drivers.drivers[g_drivers.current].zBufferlessHsr) {
                format->pixelFlags = DDPF_RGB;
                format->desc = *desc;
                return D3DENUMRET_OK;
            }
            if (red == 4 && green == 4 && blue == 4 && alpha == 4 && format->pixelFlags != DDPF_RGB) {
                format->pixelFlags = DDPF_ALPHAPIXELS;
                format->desc = *desc;
                return D3DENUMRET_OK;
            }
        }
        return D3DENUMRET_OK;
    }
    return D3DENUMRET_OK;
}
/* Releases everything that depends on the screen mode */
// FUNCTION: 0x004419b0
void sub_4419b0(void) {
    RELEASE(g_background);
    RELEASE(g_stagingSurface);
    RELEASE(g_zBuffer);
    RELEASE(g_viewport);
    RELEASE(g_device);
    RELEASE(g_direct3D);
    RELEASE(g_backSurface);
    RELEASE(g_primarySurface);
}
/* Releases DirectDraw, Direct3D and all textures */
// FUNCTION: 0x00441a80
void sub_441a80(void) {
    int i;

    sub_4419b0();
    RELEASE(g_directDraw2);
    RELEASE(g_directDraw);
    for (i = 0; i < MAX_TEXTURES; i++)
        RELEASE(g_soundBuffers[i]);
    RELEASE(g_directSound);
}
/* Starts DirectDraw on the best driver, or on the primary one without
   Direct3D hardware, and sets the screen mode */
// FUNCTION: 0x00441b00
int sub_441b00(HWND window, HINSTANCE instance, int software) {
    int mode = 0;

    g_window = window;
    g_4c6ea8 = instance;
    g_primarySurface = NULL;
    g_backSurface = NULL;
    g_palette = 0;
    g_4c72e0 = 0;
    g_stagingSurface = NULL;
    sub_4410a0();

    if (software) {
















































































































































































        DD_CHECK(DirectDrawCreate(NULL, &g_directDraw, NULL));
        g_hardware3D = FALSE;
    } else {
        if (g_drivers.drivers[g_drivers.current].texturing &&
            g_drivers.drivers[g_drivers.current].zBuffer &&
            g_drivers.drivers[g_drivers.current].videoMemoryTextures &&
            g_drivers.drivers[g_drivers.current].numModes16) {
            g_hardware3D = TRUE;



            DD_CHECK(DirectDrawCreate(g_drivers.drivers[g_drivers.current].driverGuid, &g_directDraw, NULL));
        } else {

            DD_CHECK(DirectDrawCreate(NULL, &g_directDraw, NULL));
            g_hardware3D = FALSE;
        }
    }





















    DD_CHECK(g_directDraw->QueryInterface(IID_IDirectDraw2, (LPVOID *)&g_directDraw2));
    g_fullScreen = TRUE;
    if (g_fullScreen)
        g_directDraw2->SetCooperativeLevel(g_window, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX);
    else
        g_directDraw2->SetCooperativeLevel(g_window, DDSCL_NORMAL);
    D3D_CHECK(g_directDraw2->QueryInterface(IID_IDirect3D2, (LPVOID *)&g_direct3D));

    if (g_hardware3D == TRUE) {
        g_4734cc = 1;
        g_4734d0 = 1;
        if (mode > g_drivers.drivers[g_drivers.current].numModes16 - 1)
            mode = g_drivers.drivers[g_drivers.current].numModes16 - 1;
        if (mode == -1)
            mode = g_drivers.drivers[g_drivers.current].numModes16 - 1;
        int width = g_drivers.drivers[g_drivers.current].modes16[mode].width;
        int height = g_drivers.drivers[g_drivers.current].modes16[mode].height;
        g_screenWidth = width;
        g_screenHeight = height;
        g_screenDepth = 16;
        if (g_4734cc) {














            DD_CHECK(g_directDraw2->SetDisplayMode(width, height, g_screenDepth, 0, 0));
        }
        sub_441dc0();
        sub_4423d0();
        sub_442720();
    } else {
        g_4734cc = 0;
        g_4734d0 = 0;
        if (mode > g_drivers.drivers[g_drivers.current].numModes8 - 1)
            mode = g_drivers.drivers[g_drivers.current].numModes8 - 1;
        if (mode == -1)
            mode = g_drivers.drivers[g_drivers.current].numModes8 - 1;
        g_screenWidth = 640;
        g_screenHeight = 480;
        g_screenDepth = 8;























        DD_CHECK(g_directDraw2->SetDisplayMode(g_screenWidth, g_screenHeight, g_screenDepth, 0, 0));
        sub_441dc0();
    }

    g_470b0c = g_drivers.drivers[g_drivers.current].specular;
    g_470b00 = g_drivers.drivers[g_drivers.current].additiveBlend;
    return 1;
}
/* Creates the front and back buffers */
// FUNCTION: 0x00441dc0
int sub_441dc0(void) {
    DDSURFACEDESC desc;
    DWORD frequency;

    if (!g_fullScreen) {
        g_directDraw2->GetMonitorFrequency(&frequency);

        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;














        DD_CHECK(g_directDraw2->CreateSurface(&desc, &g_primarySurface, NULL));

        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
        desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE;
        desc.dwHeight = g_screenHeight;
        desc.dwWidth = g_screenWidth;



        DD_CHECK(g_directDraw2->CreateSurface(&desc, &g_backSurface, NULL));
    } else {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE | DDSCAPS_MODEX;
        desc.dwBackBufferCount = 1;





        DD_CHECK(g_directDraw2->CreateSurface(&desc, &g_primarySurface, NULL));

        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_BACKBUFFER | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE | DDSCAPS_MODEX;





















        DD_CHECK(g_primarySurface->GetAttachedSurface(&desc.ddsCaps, &g_backSurface));
    }
    return 1;
}


/* Starts a scene. */
// FUNCTION: 0x00441f60
int sub_441f60(void) {
    D3D_CHECK(g_device->BeginScene());
    g_inScene = 1;
    return 1;
}
/* Ends the scene, if one was started. */
// FUNCTION: 0x00441fa0
int sub_441fa0(void) {
    if (!g_inScene) return 0;
    D3D_CHECK(g_device->EndScene());
    g_inScene = 0;
    return 1;
}

/* Restores lost surfaces, then shows the back buffer. */
// FUNCTION: 0x00441fe0
int sub_441fe0(void) {
    LPDIRECTDRAWSURFACE surface;
    POINT origin;
    RECT source, client;
    DDSURFACEDESC desc;
    int i;

    if (g_inScene)
        sub_441fa0();

    if (g_primarySurface->IsLost() == DDERR_SURFACELOST)
        DD_CHECK(g_primarySurface->Restore());



    if (g_backSurface->IsLost() == DDERR_SURFACELOST)
        DD_CHECK(g_backSurface->Restore());



    if (g_zBuffer) {

        if (g_zBuffer->IsLost() == DDERR_SURFACELOST)
            DD_CHECK(g_zBuffer->Restore());
    }

    /* the texture pages go through a surface in system memory */
    desc = g_textureFormat.desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
    desc.dwHeight = TEXTURE_SIZE;
    desc.dwWidth = TEXTURE_SIZE;

    DD_CHECK(g_directDraw2->CreateSurface(&desc, &surface, NULL));

    /*
	 * A lost texture is made again from the page in the game's memory: its texture and its surface
	 * are released, then sub_442fa0 creates both and sub_443170 copies the page. The surface that
	 * was created above is not used for it.
	 */




    for (i = 0; i < TEXTURE_PAGES; i++) {
        if (g_textureCache.surfaces[i] && g_textureCache.surfaces[i]->IsLost() == DDERR_SURFACELOST) {

            if (g_textureCache.textures[i]) {
                g_textureCache.textures[i]->Release();
                g_textureCache.textures[i] = NULL;
            }

            if (g_textureCache.surfaces[i]) {
                g_textureCache.surfaces[i]->Release();
                g_textureCache.surfaces[i] = NULL;
            }

            g_textureCache.handles[i] = 0;

            sub_442fa0(i);
            sub_443170(i);
        }
    }

    surface->Release();





    /* In a window the back buffer is copied to the client area, else the two surfaces are swapped. */




    if (!g_fullScreen) {

        source.left = 0;
        source.top = 0;
        source.right = g_screenWidth;
        source.bottom = g_screenHeight;


        GetClientRect(g_window, &client);
        origin.x = client.left;
        origin.y = client.top;


        ClientToScreen(g_window, &origin);



        g_directDraw2->WaitForVerticalBlank(DDWAITVB_BLOCKBEGIN, NULL);

        DD_CHECK(g_primarySurface->BltFast(origin.x, origin.y, g_backSurface, &source, DDBLTFAST_WAIT));
    } else
        DD_CHECK(g_primarySurface->Flip(NULL, DDFLIP_WAIT));

    return 1;
}










/* Clears the back buffer and the z-buffer. */
// FUNCTION: 0x00442230
int sub_442230(void) {
    D3DRECT rect;
    DDBLTFX fx;
    DDSURFACEDESC desc;
    DWORD flags;

    if (!g_viewport)
        return 0;

    flags = D3DCLEAR_TARGET;
    rect.x1 = rect.y1 = 0;
    rect.x2 = g_screenWidth;
    rect.y2 = g_screenHeight;

    if (g_zBuffer) {
        desc.dwSize = sizeof(desc);
        memset(&fx, 0, sizeof(fx));
        fx.dwSize = sizeof(fx);
        fx.dwFillDepth = (1 << g_drivers.drivers[g_drivers.current].zBufferDepth) - 1;
        if (g_zBuffer->Lock(NULL, &desc, DDLOCK_WAIT, NULL) == DD_OK)
            g_zBuffer->Unlock(NULL);
        if (g_zBuffer->Blt((LPRECT)&rect, NULL, NULL, DDBLT_DEPTHFILL, &fx) != DD_OK)
            flags = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
    }

    g_viewport->Clear(1, &rect, flags);
    return 1;
}









/* Sets the colour that the back buffer is cleared to. */
// FUNCTION: 0x00442340
int sub_442340(int red, int green, int blue) {
    D3DMATERIAL material;

    memset(&material, 0, sizeof(material));
    material.dwSize = sizeof(material);
    g_background->GetMaterial(&material);
    material.diffuse.r = red * (1.0f / 255.0f);
    material.diffuse.g = green * (1.0f / 255.0f);
    material.diffuse.b = blue * (1.0f / 255.0f);
    material.diffuse.a = 0.0f;
    g_background->SetMaterial(&material);
    return 1;
}









/* Creates the z-buffer, the Direct3D device, the viewport and the background material. */
// FUNCTION: 0x004423d0
int sub_4423d0(void) {
    D3DMATERIALHANDLE handle;
    D3DVIEWPORT2 viewport;
    D3DMATERIAL material;

    if (g_drivers.drivers[g_drivers.current].zBufferlessHsr == 0) {
        if (g_drivers.drivers[g_drivers.current].zBuffer) {
            DDSURFACEDESC desc;

            desc.dwSize = sizeof(desc);
            desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_ZBUFFERBITDEPTH;
            desc.dwWidth = g_screenWidth;
            desc.dwHeight = g_screenHeight;
            desc.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | DDSCAPS_VIDEOMEMORY;
            desc.dwZBufferBitDepth = g_drivers.drivers[g_drivers.current].zBufferDepth;
            DD_CHECK(g_directDraw2->CreateSurface(&desc, &g_zBuffer, NULL));


            /* the device finds it there */
            DD_CHECK(g_backSurface->AddAttachedSurface(g_zBuffer));
        }
    } else {
        g_zBuffer = NULL;
    }



    D3D_CHECK(g_direct3D->CreateDevice(g_drivers.drivers[g_drivers.current].deviceId, g_backSurface, &g_device));



    g_textureFormat.pixelFlags = 0;
    D3D_CHECK(g_device->EnumTextureFormats(sub_441820, &g_textureFormat));

    if (g_textureFormat.pixelFlags == 0)
        return 0;

    if (g_drivers.drivers[g_drivers.current].zBufferlessHsr == 1)
        g_drivers.drivers[g_drivers.current].bilinear = 0;









    D3D_CHECK(g_direct3D->CreateViewport(&g_viewport, NULL));



    D3D_CHECK(g_device->AddViewport(g_viewport));

    memset(&viewport, 0, sizeof(viewport));
    viewport.dwSize = sizeof(viewport);
    viewport.dwX = viewport.dwY = 0;
    viewport.dwWidth = g_screenWidth;
    viewport.dwHeight = g_screenHeight;
    viewport.dvClipX = -1.0f;
    viewport.dvClipWidth = 2.0f;
    viewport.dvClipHeight = (float)g_screenHeight / (float)g_screenWidth * 2.0f;
    viewport.dvClipY = viewport.dvClipHeight * 0.5f;
    viewport.dvMinZ = 0.0f;
    viewport.dvMaxZ = 1.0f;




    D3D_CHECK(g_viewport->SetViewport2(&viewport));


    D3D_CHECK(g_device->SetCurrentViewport(g_viewport));

    if (g_zBuffer)
        DD_CHECK(g_viewport->SetBackgroundDepth(g_zBuffer));

    D3D_CHECK(g_direct3D->CreateMaterial(&g_background, NULL));
    memset(&material, 0, sizeof(material));
    material.dwSize = sizeof(material);
    material.dwRampSize = 1;
    g_background->SetMaterial(&material);
    g_background->GetHandle(g_device, &handle);
    g_viewport->SetBackground(handle);
    return 1;
}







/* Sets the render states that the game starts with. */
// FUNCTION: 0x00442720
int sub_442720(void) {
    D3D_CHECK(g_device->BeginScene());
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_ZENABLE, TRUE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, TRUE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST));

    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATEALPHA));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_DITHERENABLE, TRUE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_SPECULARENABLE, TRUE));

    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_FOGCOLOR, 0));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA));
    D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA));
    D3D_CHECK(g_device->EndScene());
    return 1;
}



/* Draws sprites at a fixed depth and without the depth test, until sub_442a20. */
// FUNCTION: 0x004429f0
void sub_4429f0(int depth) {
    if (g_hardware3D) {
        g_device->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
        g_spriteDepthForced = 1;
        g_spriteDepth = depth;
    }
}


/* Undoes sub_4429f0. */
// FUNCTION: 0x00442a20
void sub_442a20(void) {
    if (g_hardware3D) {
        g_device->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
        g_spriteDepthForced = 0;
    }
}


/* Turns linear filtering on, if the device is up to it. */
// FUNCTION: 0x00442a50
void sub_442a50(void) {
    if (g_hardware3D && g_drivers.drivers[g_drivers.current].bilinear) {
        g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR);
        g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_LINEAR);
        g_linearFiltering = 1;
    }
}


/* Turns linear filtering off. */
// FUNCTION: 0x00442aa0
void sub_442aa0(void) {
    if (g_hardware3D) {
        g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST);
        g_device->SetRenderState(D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST);
        g_linearFiltering = 0;
    }
}


/* Changes the display mode. A 3D device always uses its first 16-bit mode. */
// FUNCTION: 0x00442ae0
int sub_442ae0(int width, int height) {
    sub_4419b0();

    if (g_hardware3D) {
        if (width != 640 && height != 480)
            return 0;

        g_screenWidth = g_drivers.drivers[g_drivers.current].modes16[0].width;
        g_screenHeight = g_drivers.drivers[g_drivers.current].modes16[0].height;
        g_screenDepth = 16;
        if (g_fullScreen)
            DD_CHECK(g_directDraw2->SetDisplayMode(g_screenWidth, g_screenHeight, g_screenDepth, 0, 0));

        sub_441dc0();
        sub_4423d0();
        sub_442720();
    } else {
        if (width != 640 && height != 480 && width != 320 && height != 240)
            return 0;








        g_screenWidth = width;
        g_screenHeight = height;
        g_screenDepth = 8;
        if (g_fullScreen)
            DD_CHECK(g_directDraw2->SetDisplayMode(g_screenWidth, g_screenHeight, g_screenDepth, 0, 0));

        sub_441dc0();
    }

    return 1;
}





/* Hands the game palette to the screen or to the textures. */
// FUNCTION: 0x00442c10
int sub_442c10(void) {
    PALETTEENTRY entries[256];
    int i;

    sub_443370();
    for (i = 0; i < 256; i++) {
        entries[i].peRed = g_level->palette[i].rgbRed;
        entries[i].peGreen = g_level->palette[i].rgbGreen;
        entries[i].peBlue = g_level->palette[i].rgbBlue;
        entries[i].peFlags = 0;
    }

    if (!g_hardware3D) {
        if (g_palette) {
            g_palette->Release();
            g_palette = NULL;
        }
        DD_CHECK(g_directDraw2->CreatePalette(DDPCAPS_8BIT | DDPCAPS_INITIALIZE, entries, &g_palette, NULL));
        g_primarySurface->SetPalette(g_palette);
        g_backSurface->SetPalette(g_palette);


    } else {



        if (g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8) {

            DD_CHECK(g_palette->SetEntries(0, 0, 256, entries));


            for (i = 0; i < TEXTURE_PAGES; i++) {
                if (g_textureCache.textures[i])
                    DD_CHECK(g_textureCache.textures[i]->PaletteChanged(0, 256));
            }
        }
    }

    return 1;
}




/* Creates the one material that the polygons are drawn with. */
// FUNCTION: 0x00442d60
int sub_442d60(void) {
    D3DMATERIAL material;
    int i;

    g_4c7250 = 1;
    for (i = 0; i < MAX_MATERIALS; i++) {
        if (g_materials[i]) {
            g_materials[i]->Release();
            g_materials[i] = NULL;
        }
    }

    memset(&material, 0, sizeof(material));
    material.dwSize = sizeof(material);
    material.diffuse.r = 1.0f;
    material.diffuse.g = 1.0f;
    material.diffuse.b = 1.0f;
    material.ambient.r = 1.0f;
    material.ambient.g = 1.0f;
    material.ambient.b = 1.0f;
    material.specular.r = 1.0f;
    material.specular.g = 1.0f;
    material.specular.b = 1.0f;
    material.power = 40.0f;
    material.hTexture = 0;
    material.dwRampSize = 16;
    g_direct3D->CreateMaterial(&g_materials[0], NULL);
    g_materials[0]->SetMaterial(&material);
    g_materials[0]->GetHandle(g_device, &g_materialHandles[0]);
    g_device->SetLightState(D3DLIGHTSTATE_MATERIAL, g_materialHandles[0]);
    return 1;
}




/* Creates the texture palette and the surface in system memory that pages are loaded into. */
// FUNCTION: 0x00442e50
void sub_442e50(void) {
    LPDIRECTDRAWSURFACE surface;
    DDSURFACEDESC desc;
    PALETTEENTRY entries[256];
    int i;

    if (g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8) {
        memset(entries, 0, sizeof(entries));
        for (i = 0; i < 256; i++) {
            entries[i].peRed = g_level->palette[i].rgbRed;
            entries[i].peGreen = g_level->palette[i].rgbGreen;
            entries[i].peBlue = g_level->palette[i].rgbBlue;
        }
        if (g_palette) {
            g_palette->Release();
            g_palette = NULL;
        }
        DD_CHECK(g_directDraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_INITIALIZE, entries, &g_palette, NULL));
    }

    desc = g_textureFormat.desc;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
    desc.dwHeight = TEXTURE_SIZE;
    desc.dwWidth = TEXTURE_SIZE;



    DD_CHECK(g_directDraw2->CreateSurface(&desc, &surface, NULL));
    DD_CHECK(surface->QueryInterface(IID_IDirectDrawSurface3, (LPVOID *)&g_stagingSurface));
    surface->Release();
}
/* Creates the texture of one page in video memory. */
// FUNCTION: 0x00442fa0
int sub_442fa0(int page) {
    LPDIRECTDRAWSURFACE surface;
    LPDIRECT3DTEXTURE2 staging;
    DDCOLORKEY colorKey;
    DDSURFACEDESC desc;
    DD_CHECK(g_stagingSurface->QueryInterface(IID_IDirect3DTexture2, (LPVOID *)&staging));

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    DD_CHECK(g_stagingSurface->GetSurfaceDesc(&desc));

    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_ALLOCONLOAD;

    DD_CHECK(g_directDraw2->CreateSurface(&desc, &surface, NULL));
    DD_CHECK(surface->QueryInterface(IID_IDirectDrawSurface3, (LPVOID *)&g_textureCache.surfaces[page]));

    if (g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8) {
        /* colour 0 is transparent */
        memset(&colorKey, 0, sizeof(colorKey));

        DD_CHECK(g_textureCache.surfaces[page]->SetColorKey(DDCKEY_SRCBLT, &colorKey));
        DD_CHECK(g_textureCache.surfaces[page]->SetPalette(g_palette));
    }

    DD_CHECK(g_textureCache.surfaces[page]->QueryInterface(IID_IDirect3DTexture2, (LPVOID *)&g_textureCache.textures[page]));




    if (g_textureCache.textures[page]->Load(staging) == D3D_OK) {

        DD_CHECK(g_textureCache.textures[page]->GetHandle(g_device, &g_textureCache.handles[page]));
    }

    staging->Release();
    surface->Release();
    return 1;
}
/* Copies one page of the game's textures to its texture. */
// FUNCTION: 0x00443170
int sub_443170(int page) {
    int y, x;
    unsigned char *src;
    unsigned char *dest;
    unsigned short *dest16;
    LPDIRECT3DTEXTURE2 staging;
    DDSURFACEDESC desc;

    if (!g_textureCache.surfaces[page]) return 0;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    DD_CHECK(g_stagingSurface->Lock(NULL, &desc, 0, NULL));

    if (g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8) {
        /* the pages already have the right format */
        for (y = 0; y < TEXTURE_SIZE; y++) {
            dest = (unsigned char *)desc.lpSurface + y * desc.lPitch;
            src = g_level->pages[page] + y * TEXTURE_SIZE;

            for (x = 0; x < TEXTURE_SIZE; x++)
                *dest++ = *src++;
        }
    } else if (g_textureFormat.pixelFlags == DDPF_RGB) {
        /* 5 bits for each colour */
        for (y = 0; y < TEXTURE_SIZE; y++) {
            dest16 = (unsigned short *)((unsigned char *)desc.lpSurface + y * desc.lPitch);
            src = g_level->pages[page] + y * TEXTURE_SIZE;

            for (x = 0; x < TEXTURE_SIZE; x++)
                *dest16++ = (unsigned short)g_palette16[*src++];
        }
    } else {
        /* 4 bits for each colour. Only the contents of g_palette16 differ from the case above. */
        for (y = 0; y < TEXTURE_SIZE; y++) {
            dest16 = (unsigned short *)((unsigned char *)desc.lpSurface + y * desc.lPitch);
            src = g_level->pages[page] + y * TEXTURE_SIZE;

            for (x = 0; x < TEXTURE_SIZE; x++)
                *dest16++ = (unsigned short)g_palette16[*src++];
        }
    }








    DD_CHECK(g_stagingSurface->Unlock(&desc));

    if (g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8)
        DD_CHECK(g_textureCache.surfaces[page]->SetPalette(g_palette));

    DD_CHECK(g_stagingSurface->QueryInterface(IID_IDirect3DTexture2, (LPVOID *)&staging));
    g_textureCache.textures[page]->Load(staging);
    staging->Release();
    return 1;
}


















/* Converts the game palette to the 16-bit texture format. Colour 0 is transparent. */
// FUNCTION: 0x00443370
void sub_443370(void) {
    int i;
    int red, green, blue;

    if (g_textureFormat.pixelFlags == DDPF_RGB) {
        g_palette16[0] = 0;
        for (i = 1; i < 256; i++) {
            red = g_level->palette[i].rgbRed & 0xf8;
            green = g_level->palette[i].rgbGreen & 0xf8;
            blue = g_level->palette[i].rgbBlue >> 3;
            g_palette16[i] = 0x8000 | (red << 7) | (green << 2) | blue;
        }
    } else if (g_textureFormat.pixelFlags == DDPF_ALPHAPIXELS) {
        g_palette16[0] = 0;
        for (i = 1; i < 256; i++) {
            red = g_level->palette[i].rgbRed & 0xf0;
            green = g_level->palette[i].rgbGreen & 0xf0;
            blue = g_level->palette[i].rgbBlue >> 4;
            g_palette16[i] = 0xf000 | (red << 4) | green | blue;
        }
    }
}

















/* Frees all textures. */
// FUNCTION: 0x00443440
int sub_443440(void) {
    int i;

    for (i = 0; i < TEXTURE_PAGES; i++) {
        if (g_textureCache.textures[i]) {
            g_textureCache.textures[i]->Release();
            g_textureCache.textures[i] = NULL;
        }
        if (g_textureCache.surfaces[i]) {
            g_textureCache.surfaces[i]->Release();
            g_textureCache.surfaces[i] = NULL;
        }
        g_textureCache.handles[i] = 0;
    }

    return 1;
}


















/* texture pages that are loaded for a race (names are guesses) */
enum {
    SHARED_PAGES = 128,
    TRACK_PAGES = 26
};

















/* Loads the pages 128 to 130 and 0 to 25. */
// FUNCTION: 0x00443490
int sub_443490(void) {
    int count;
    int page;
    int i;

    if (!g_stagingSurface)
        sub_442e50();

    count = 0;
    sub_443370();
    for (page = SHARED_PAGES; page < SHARED_PAGES + 3; page++) {
        if (g_level->pages[page]) {
            if (!g_textureCache.surfaces[page]) {
                sub_442fa0(page);
                sub_443170(page);
                count++;
            } else {
                sub_443170(page);
                count++;
            }
        }
    }

    for (i = 0; i < TRACK_PAGES; i++) {
        if (g_level->pages[i]) {
            if (!g_textureCache.surfaces[i]) {
                sub_442fa0(i);
                sub_443170(i);
            } else {
                sub_443170(i);
            }
        }
    }

    return 1;
}

















/* Loads the pages 128 and 129 again. */
// FUNCTION: 0x00443530
void sub_443530(void) {
    int i;

    if (!g_stagingSurface)
        sub_442e50();

    for (i = SHARED_PAGES; i < SHARED_PAGES + 2; i++) {
        if (g_level->pages[i]) {
            if (!g_textureCache.surfaces[i]) {
                sub_442fa0(i);
                sub_443170(i);
            } else {
                sub_443170(i);
            }
        }
    }
}

#define POLY_PAGE_MASK 0x00ff /* texture page, or palette index when not textured */
#define POLY_BLEND     0x0600








































/*
 * Draws a triangle or a quad. colours holds a colour and a specular colour for each vertex if the
 * polygon is textured, else only a colour. It may be NULL.
 */
// FUNCTION: 0x00443590
void sub_443590(poly_t *poly, screenVertex_t *points, s32 *colours) {
    if (poly->cornerCount == 4) {
        if (points[poly->corners[0].vertex].z > 500 && points[poly->corners[1].vertex].z > 500 && points[poly->corners[2].vertex].z > 500 && points[poly->corners[3].vertex].z > 500) {
            g_polyVerts[0].rhw = (float)(1.0 / ((float)points[poly->corners[0].vertex].z + (float)g_depthBias));
            g_polyVerts[1].rhw = (float)(1.0 / ((float)points[poly->corners[1].vertex].z + (float)g_depthBias));
            g_polyVerts[2].rhw = (float)(1.0 / ((float)points[poly->corners[2].vertex].z + (float)g_depthBias));
            g_polyVerts[3].rhw = (float)(1.0 / ((float)points[poly->corners[3].vertex].z + (float)g_depthBias));
        } else {
            g_polyVerts[0].rhw = (float)(1.0 / ((float)points[poly->corners[0].vertex].z + 500.0));
            g_polyVerts[1].rhw = (float)(1.0 / ((float)points[poly->corners[1].vertex].z + 500.0));
            g_polyVerts[2].rhw = (float)(1.0 / ((float)points[poly->corners[2].vertex].z + 500.0));
            g_polyVerts[3].rhw = (float)(1.0 / ((float)points[poly->corners[3].vertex].z + 500.0));
        }
    } else {
        if (points[poly->corners[0].vertex].z > 500 && points[poly->corners[1].vertex].z > 500 && points[poly->corners[2].vertex].z > 500) {
            g_polyVerts[0].rhw = (float)(1.0 / ((float)points[poly->corners[0].vertex].z + (float)g_depthBias));
            g_polyVerts[1].rhw = (float)(1.0 / ((float)points[poly->corners[1].vertex].z + (float)g_depthBias));
            g_polyVerts[2].rhw = (float)(1.0 / ((float)points[poly->corners[2].vertex].z + (float)g_depthBias));
        } else {
            g_polyVerts[0].rhw = (float)(1.0 / ((float)points[poly->corners[0].vertex].z + 500.0));
            g_polyVerts[1].rhw = (float)(1.0 / ((float)points[poly->corners[1].vertex].z + 500.0));
            g_polyVerts[2].rhw = (float)(1.0 / ((float)points[poly->corners[2].vertex].z + 500.0));
        }
    }

    g_polyVerts[0].sx = (float)points[poly->corners[0].vertex].pos.x;
    g_polyVerts[0].sy = (float)points[poly->corners[0].vertex].pos.y;
    g_polyVerts[0].sz = (points[poly->corners[0].vertex].z + g_depthBias) * (1.0f / 65536.0f);
    g_polyVerts[0].tu = (u32)poly->corners[0].u * (1.0f / 16777216.0f);
    g_polyVerts[0].tv = (u32)poly->corners[0].v * (1.0f / 16777216.0f);

    g_polyVerts[1].sx = (float)points[poly->corners[1].vertex].pos.x;
    g_polyVerts[1].sy = (float)points[poly->corners[1].vertex].pos.y;
    g_polyVerts[1].sz = (points[poly->corners[1].vertex].z + g_depthBias) * (1.0f / 65536.0f);
    g_polyVerts[1].tu = (u32)poly->corners[1].u * (1.0f / 16777216.0f);
    g_polyVerts[1].tv = (u32)poly->corners[1].v * (1.0f / 16777216.0f);

    g_polyVerts[2].sx = (float)points[poly->corners[2].vertex].pos.x;
    g_polyVerts[2].sy = (float)points[poly->corners[2].vertex].pos.y;
    g_polyVerts[2].sz = (points[poly->corners[2].vertex].z + g_depthBias) * (1.0f / 65536.0f);
    g_polyVerts[2].tu = (u32)poly->corners[2].u * (1.0f / 16777216.0f);
    g_polyVerts[2].tv = (u32)poly->corners[2].v * (1.0f / 16777216.0f);

    if (poly->cornerCount == 4) {
        g_polyVerts[3].sx = (float)points[poly->corners[3].vertex].pos.x;
        g_polyVerts[3].sy = (float)points[poly->corners[3].vertex].pos.y;
        g_polyVerts[3].sz = (points[poly->corners[3].vertex].z + g_depthBias) * (1.0f / 65536.0f);
        g_polyVerts[3].tu = (u32)poly->corners[3].u * (1.0f / 16777216.0f);
        g_polyVerts[3].tv = (u32)poly->corners[3].v * (1.0f / 16777216.0f);
    }

    if (poly->corners[0].texture & POLY_TEXTURED) {
        if (g_currentTexture != g_textureCache.handles[poly->corners[0].texture & POLY_PAGE_MASK]) {
            g_currentTexture = g_textureCache.handles[poly->corners[0].texture & POLY_PAGE_MASK];
            DD_CHECK(g_device->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, g_textureCache.handles[poly->corners[0].texture & POLY_PAGE_MASK]));
        }

        /* a colour and a specular colour for each vertex */
        if (colours) {
            g_polyVerts[0].color = colours[0];
            g_polyVerts[0].specular = colours[1];
            g_polyVerts[1].color = colours[2];
            g_polyVerts[1].specular = colours[3];
            g_polyVerts[2].color = colours[4];
            g_polyVerts[2].specular = colours[5];
            g_polyVerts[3].color = colours[6];
            g_polyVerts[3].specular = colours[7];
        } else {
            g_polyVerts[0].color = 0xffffffff;
            g_polyVerts[1].color = 0xffffffff;
            g_polyVerts[2].color = 0xffffffff;
            g_polyVerts[3].color = 0xffffffff;
            g_polyVerts[0].specular = 0;
            g_polyVerts[1].specular = 0;
            g_polyVerts[2].specular = 0;
            g_polyVerts[3].specular = 0;
        }
    } else {

        /* no texture */
        if (g_currentTexture) {
            g_currentTexture = 0;
            if (g_device->SetRenderState(D3DRENDERSTATE_TEXTUREHANDLE, 0) != D3D_OK)
                return;
        }


        /* a colour for each vertex, or one from the palette */
        if (colours) {
            g_polyVerts[0].color = colours[0];
            g_polyVerts[1].color = colours[1];
            g_polyVerts[2].color = colours[2];
            g_polyVerts[3].color = colours[3];
            g_polyVerts[0].specular = 0;
            g_polyVerts[1].specular = 0;
            g_polyVerts[2].specular = 0;
            g_polyVerts[3].specular = 0;
        } else {
            g_polyVerts[3].color = g_polyVerts[2].color = g_polyVerts[1].color = g_polyVerts[0].color =
                *(DWORD *)&g_level->palette[poly->corners[0].texture & POLY_PAGE_MASK] | 0xff000000;
        }
    }

    /*
	 * With 8-bit textures colour 0 is keyed out, the other formats need blending for that.
	 */
    if (g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8) {
        if (poly->corners[0].texture & POLY_MASKED) {
            if (!g_colorKeyOn) {
                D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, TRUE));
                g_colorKeyOn = 1;
            }
        } else {
            if (g_colorKeyOn == 1) {

                D3D_CHECK(g_device->SetRenderState(D3DRENDERSTATE_COLORKEYENABLE, FALSE));
                g_colorKeyOn = 0;
            }
        }

        if (poly->corners[0].texture & POLY_BLEND) {
            if (!g_blendOn) {
                g_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
                if (!g_470b00)
                    g_device->SetRenderState(D3DRENDERSTATE_STIPPLEDALPHA, TRUE);
                g_blendOn = 1;
            }
        } else {
            if (g_blendOn == 1) {
                g_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
                if (!g_470b00)
                    g_device->SetRenderState(D3DRENDERSTATE_STIPPLEDALPHA, FALSE);
                g_blendOn = 0;
            }
        }
    } else {
        if (poly->corners[0].texture & (POLY_MASKED | POLY_BLEND)) {
            if (!g_colorKeyOn) {
                g_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
                if (!g_470b00)
                    g_device->SetRenderState(D3DRENDERSTATE_STIPPLEDALPHA, TRUE);
                g_colorKeyOn = 1;
            }
        } else {
            if (g_colorKeyOn == 1) {
                g_device->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
                if (!g_470b00)
                    g_device->SetRenderState(D3DRENDERSTATE_STIPPLEDALPHA, FALSE);
                g_colorKeyOn = 0;
            }
        }
    }

    g_device->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DVT_TLVERTEX, g_polyVerts, poly->cornerCount, 0);
}





































/* Draws a sprite as a quad. doubled is set when the screen has twice the resolution of the coordinates. */
// FUNCTION: 0x00443cf0
void sub_443cf0(image_t *image, s16 x, s16 y, s32 doubled, s32 z, s32 *colours) {
    screenVertex_t points[4];
    poly_t poly;
    int depth;

    if (g_spriteDepthForced)
        depth = g_spriteDepth;
    else
        depth = z + 700;

    if (!doubled) {
        points[0].pos.x = x;
        points[0].pos.y = y;
        points[0].z = depth;
        points[1].pos.x = x + image->size.w;
        points[1].pos.y = y;
        points[1].z = depth;
        points[2].pos.x = x + image->size.w;
        points[2].pos.y = y + image->size.h;
        points[2].z = depth;
        points[3].pos.x = x;
        points[3].pos.y = y + image->size.h;
        points[3].z = depth;
    } else {
        points[0].pos.x = x * 2;
        points[0].pos.y = y * 2;
        points[0].z = depth;
        points[1].pos.x = (x + image->size.w) * 2;
        points[1].pos.y = y * 2;
        points[1].z = depth;
        points[2].pos.x = (x + image->size.w) * 2;
        points[2].pos.y = (y + image->size.h) * 2;
        points[2].z = depth;
        points[3].pos.x = x * 2;
        points[3].pos.y = (y + image->size.h) * 2;
        points[3].z = depth;
    }

    poly.cornerCount = 4;
    poly.corners[0].texture = ((image->flags.all >> 2) & POLY_MASKED) | image->flags.all;
    poly.corners[0].vertex = 0;
    poly.corners[1].vertex = 1;
    poly.corners[2].vertex = 2;
    poly.corners[3].vertex = 3;
    poly.corners[4].vertex = 0;

    if (g_linearFiltering == 1) {
        poly.corners[0].u = (image->u << 16) + 0x8000;
        poly.corners[0].v = (image->v << 16) + 0x8000;
        poly.corners[1].u = ((image->u + image->size.w) << 16) - 0x18000;
        poly.corners[1].v = (image->v << 16) + 0x8000;
        poly.corners[2].u = ((image->u + image->size.w) << 16) - 0x18000;
        poly.corners[2].v = ((image->v + image->size.h) << 16) - 0x18000;
        poly.corners[3].u = (image->u + 1) << 16;
        poly.corners[3].v = ((image->v + image->size.h) << 16) - 0x18000;
        poly.corners[4].u = (image->u << 16) + 0x8000;
        poly.corners[4].v = (image->v << 16) + 0x8000;
    } else {
        poly.corners[0].u = image->u << 16;
        poly.corners[0].v = image->v << 16;
        poly.corners[1].u = (image->u + image->size.w - 1) << 16;
        poly.corners[1].v = image->v << 16;
        poly.corners[2].u = (image->u + image->size.w - 1) << 16;
        poly.corners[2].v = (image->v + image->size.h - 1) << 16;
        poly.corners[3].u = (image->u << 16) + 0x8000;
        poly.corners[3].v = (image->v + image->size.h - 1) << 16;
        poly.corners[4].u = image->u << 16;
        poly.corners[4].v = image->v << 16;
    }

    poly.corners[1].u += 0x10000;
    poly.corners[2].u += 0x10000;
    poly.corners[2].v += 0x10000;
    poly.corners[3].v += 0x10000;

    sub_443590(&poly, points, colours);
}





































/* Starts DirectSound. */
// FUNCTION: 0x00443f40
int sub_443f40(void) {
    g_soundAvailable = DirectSoundCreate(NULL, &g_directSound, NULL) == DS_OK;
    if (g_soundAvailable) {
        DS_CHECK(g_directSound->SetCooperativeLevel(g_window, DSSCL_EXCLUSIVE));
        memset(g_soundBuffers, 0, sizeof(g_soundBuffers));
    } else {
        g_directSound = NULL;
    }

    return 1;
}
















/* Creates a sound buffer and fills it. The last argument is not used. */
// FUNCTION: 0x00443fb0
int sub_443fb0(int slot, void *samples, int size, int rate, int bits, int blockAlign, int stereo, int unused) {
    PCMWAVEFORMAT format;
    DSBUFFERDESC desc;
    LPVOID data1, data2;
    DWORD size1, size2;

    memset(&format, 0, sizeof(format));
    format.wf.wFormatTag = WAVE_FORMAT_PCM;
    format.wf.nChannels = stereo ? 2 : 1;
    format.wf.nSamplesPerSec = rate;
    format.wf.nBlockAlign = blockAlign;
    format.wf.nAvgBytesPerSec = format.wf.nSamplesPerSec * format.wf.nBlockAlign;
    format.wBitsPerSample = bits;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_LOCSOFTWARE | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLVOLUME;
    desc.dwBufferBytes = size;
    desc.lpwfxFormat = (LPWAVEFORMATEX)&format;
    DS_CHECK(g_directSound->CreateSoundBuffer(&desc, &g_soundBuffers[slot], NULL));

    if (g_soundBuffers[slot]->Lock(0, size, &data1, &size1, &data2, &size2, DSBLOCK_ENTIREBUFFER) != DS_OK)
        return 0;
    if (size1)
        memcpy(data1, samples, size1);
    if (size2)
        memcpy(data2, (char *)samples + size1, size2);
    return g_soundBuffers[slot]->Unlock(data1, size1, data2, size2) == DS_OK;
}




































/* Stops all sounds. */
// FUNCTION: 0x00444110
void sub_444110(void) {
    DWORD status;
    int i;

    if (g_soundAvailable) {
        for (i = 0; i < MAX_SOUND_BUFFERS; i++) {
            if (g_soundBuffers[i]) {
                DS_CHECK(g_soundBuffers[i]->GetStatus(&status));



                if ((status & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING)
                    DS_CHECK(g_soundBuffers[i]->Stop());
            }
        }
    }
}

#define SOUND_CHUNK_DUPLICATE 'LPUD' /* "DUPL": how many can play at once, for the samples after it */
#define SOUND_CHUNK_SAMPLE    'PMAS' /* "SAMP" */












/* Makes the sound buffers from the loaded sound file. */
// FUNCTION: 0x00444190
void sub_444190(int arg) {
    char *data;
    char *p;
    sampleChunk_t *chunk;
    int size;
    int copies;
    int slot;
    int group;
    int id;
    int i;
    double scale;

    slot = 0;
    copies = 1;
    if (g_soundAvailable) {
        sub_444110();

        scale = 10000.0 / log10(128.0);
        for (i = 1; i < VOLUME_LEVELS + 1; i++)
            g_volumes[i - 1] = (int)(log10(i) * scale) - 10000;

        for (i = 0; i < FIRST_CAR_BUFFER; i++) {
            if (g_soundBuffers[i]) {
                g_soundBuffers[i]->Release();
                g_soundBuffers[i] = NULL;
            }
        }

        sub_4133e0(&data, &size);
        memset(g_soundGroups, 0, sizeof(g_soundGroups));
        if (data) {
            p = data;
            group = 0;
            while (p - data < size) {
                id = *(int *)p;
                p += sizeof(int);
                switch (id) {
                case SOUND_CHUNK_DUPLICATE:
                    copies = *(int *)p;
                    p += sizeof(int);
                    break;
                case SOUND_CHUNK_SAMPLE:
                    chunk = (sampleChunk_t *)p;
                    if (chunk->size) {
                        g_soundGroups[group].first = slot;
                        g_soundGroups[group].count = copies;
                        sub_443fb0(slot, chunk->samples, chunk->size - SAMPLE_HEADER_SIZE, 22050, chunk->bits, chunk->blockAlign, chunk->stereo, arg);
                        for (i = 1; i < copies; i++)
                            g_directSound->DuplicateSoundBuffer(g_soundBuffers[slot], &g_soundBuffers[slot + i]);
                        slot += copies;
                    }
                    group++;
                    p += chunk->size + sizeof(int);
                    break;
                default:
                    return;
                }
            }
        }
    }
}














/* Starts a sample. Flag 1 repeats it; flag 2 means one of a player's car samples. */
// FUNCTION: 0x00444320
void sub_444320(s32 sample, s32 handle, s32 pitch, s32 volume, s32 flags) {
    DWORD status;
    int slot;

    if (g_soundAvailable) {
        if (flags & 2)
            slot = FIRST_CAR_BUFFER + handle * CAR_SAMPLES + sample;
        else {
            if (g_soundGroups[sample].count <= handle) handle = 0;
            slot = g_soundGroups[sample].first + handle;
        }
        if (g_soundBuffers[slot]) {
            if (pitch > 80) pitch = 80;
            g_soundBuffers[slot]->SetFrequency(g_470b30[pitch]);
            if (volume < 0) volume = 0; else if (volume > 127) volume = 127;
            DS_CHECK(g_soundBuffers[slot]->GetStatus(&status));
            DS_CHECK(g_soundBuffers[slot]->SetCurrentPosition(0));
            g_soundBuffers[slot]->SetVolume(g_volumes[volume] >> 1);

            if (status != DSBSTATUS_LOOPING && status != DSBSTATUS_PLAYING)
                DS_CHECK(g_soundBuffers[slot]->Play(0, 0, flags & 1));
        }
    }
}

/* Stops a sample */
// FUNCTION: 0x00444450
void sub_444450(s32 sample, s32 handle) {
    if (g_soundAvailable) {
        if (sample < FIRST_CAR_BUFFER) {
            if (g_soundGroups[sample].count < handle)
                handle = 0;
            sample = g_soundGroups[sample].first + handle;
        }
        if (g_soundBuffers[sample])
            g_soundBuffers[sample]->Stop();
    }
}

/* Changes the volume of a sample; volume has 7 fraction bits */
// FUNCTION: 0x00444490
void sub_444490(s32 sample, s32 handle, s32 volume) {
    if (g_soundAvailable) {
        if (sample < FIRST_CAR_BUFFER) {
            if (g_soundGroups[sample].count <= handle)
                handle = 0;
            sample = g_soundGroups[sample].first + handle;
        }
        if (g_soundBuffers[sample]) {
            volume >>= 7;
            if (volume < 0)
                volume = 0;
            else if (volume > 127)
                volume = 127;
            g_soundBuffers[sample]->SetVolume(g_volumes[volume] >> 1);
        }
    }
}

/* Changes the pitch of a sample; pitch has 7 fraction bits */
// FUNCTION: 0x004444f0
void sub_4444f0(s32 sample, s32 handle, s32 pitch) {
    int rate;

    if (g_soundAvailable) {
        if (sample < FIRST_CAR_BUFFER) {
            if (g_soundGroups[sample].count <= handle)
                handle = 0;
            sample = g_soundGroups[sample].first + handle;
        } else
            pitch -= 12 << 7;
        if (g_soundBuffers[sample]) {
            rate = g_470b30[pitch / 128];
            g_soundBuffers[sample]->SetFrequency(rate + (g_470b30[pitch / 128 + 1] - rate) * (pitch & 127) / 128);
        }
    }
}

/* Releases the car sounds and keeps a copy of the new samples */
// FUNCTION: 0x00444570
void sub_444570(s32 **samples, s32 *sizes) {
    char *data;
    int total;
    int i;

    total = 0;
    if (g_soundAvailable) {
        for (i = 0; i < CAR_SLOTS * CAR_SAMPLES; i++)
            RELEASE(g_soundBuffers[FIRST_CAR_BUFFER + i]);
        memset(g_4c7190, 0, sizeof(g_4c7190));
        if (g_4ca5b8) {
            free(g_4ca5b8);
            g_4ca5b8 = NULL;
        }

        for (i = 0; i < CAR_SLOTS * CAR_SAMPLES; i++)
            total += sizes[i];
        g_4ca5b8 = (char *)malloc(total);
        data = g_4ca5b8;
        for (i = 0; i < CAR_SLOTS * CAR_SAMPLES; i++) {
            if (samples[i]) {
                memcpy(data, samples[i], sizes[i]);
                g_4cc710[i] = (sampleChunk_t *)data;
                data += sizes[i];
            }
        }
    }
}

/* Makes the sound buffers of a player's car, sharing those of another player with the same car.
   Player 0 is stored as 0, which also means nobody, so that player's buffers are never shared. */
// FUNCTION: 0x00444640
void sub_444640(s32 player, s32 car) {
    sampleChunk_t *sample;
    int i;

    if (g_soundAvailable) {
        if (g_4c7190[car] == 0) {
            for (i = 0; i < CAR_SAMPLES; i++) {
                sample = g_4cc710[car * CAR_SAMPLES + i];
                if (sample->size != SAMPLE_HEADER_SIZE)
                    sub_443fb0(FIRST_CAR_BUFFER + player * CAR_SAMPLES + i, sample->samples, sample->size - SAMPLE_HEADER_SIZE, 22050, sample->bits, sample->blockAlign, sample->stereo, 0);
            }
            g_4c7190[car] = player;
            g_4ca388[player] = car;
        } else {
            for (i = 0; i < CAR_SAMPLES; i++)
                g_directSound->DuplicateSoundBuffer(g_soundBuffers[FIRST_CAR_BUFFER + g_4c7190[car] * CAR_SAMPLES + i], &g_soundBuffers[FIRST_CAR_BUFFER + player * CAR_SAMPLES + i]);
            g_4ca388[player] = car & 0x8000;
        }
    }
}

/* Whether the textures have a palette */
// FUNCTION: 0x00444710
int sub_444710(void) {
    return g_textureFormat.pixelFlags == DDPF_PALETTEINDEXED8;
}
