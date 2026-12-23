#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "directx.h"

/* Reports a failed DirectDraw call, then leaves the program */
void sub_43fb60(HRESULT result, const char *file, int line)
{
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
void sub_440430(HRESULT result, const char *file, int line)
{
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
void sub_440610(HRESULT result, const char *file, int line)
{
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
void sub_440880(HRESULT result, const char *file, int line)
{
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
int sub_440a70(void)
{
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
int sub_440ca0(HWND window, HINSTANCE instance)
{
	HRESULT result;
	HKEY key;
	DWORD type;
	DWORD size;
	int i;
	int j;

	g_4c6eac = window;
	g_4c6ea8 = instance;
	g_4cc838 = sub_450bc0();
	g_4ca3b4 = sub_450bd0();
	g_4cc708 = sub_450be0();

#line 418
	DI_CHECK(DirectInputCreate(g_4c6ea8, DIRECTINPUT_VERSION, &g_4ca3ac, NULL));

#line 421
	DI_CHECK(g_4ca3ac->CreateDevice(GUID_SysKeyboard, &g_4ca380, NULL));

#line 424
	DI_CHECK(g_4ca380->SetDataFormat(&c_dfDIKeyboard));

#line 427
	DI_CHECK(g_4ca380->SetCooperativeLevel(g_4c6eac, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND));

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
int sub_440ea0(void)
{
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
int sub_4410a0(void)
{
	IDirectDraw *ddraw = NULL;
	IDirectDraw2 *ddraw2 = NULL;
	DDCAPS hardwareCaps;
	DDCAPS softwareCaps;

	g_4c6eb0 = 0;
	memset(&g_4c6f38, 0, sizeof(g_4c6f38));
#line 659
	DD_CHECK(DirectDrawEnumerate(sub_441260, &g_4c6f38));
	g_4c6f38.count = g_4c6eb0;

	for (DWORD i = 0; i < g_4c6f38.count; i++) {
#line 670
		DD_CHECK(DirectDrawCreate(g_4c6f38.drivers[i].driverGuid, &ddraw, NULL));
		DD_CHECK(ddraw->QueryInterface(IID_IDirectDraw2, (LPVOID *)&ddraw2));

#line 674
		DD_CHECK(ddraw2->SetCooperativeLevel(g_4c6eac, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX));
		sub_4412e0(&g_4c6f38.drivers[i], ddraw2);
		DD_CHECK(ddraw2->SetCooperativeLevel(g_4c6eac, DDSCL_NORMAL));

		hardwareCaps.dwSize = sizeof(hardwareCaps);
		softwareCaps.dwSize = sizeof(softwareCaps);
		ddraw2->GetCaps(&hardwareCaps, &softwareCaps);
		if (hardwareCaps.dwCaps & DDCAPS_3D)
			sub_4415f0(&g_4c6f38.drivers[i], ddraw2);

		ddraw2->Release();
		ddraw->Release();
	}

	DWORD score = 0;
	DWORD best = 0;
	for (DWORD j = 0; j < g_4c6f38.count; j++) {
		if (g_4c6f38.drivers[j].score >= score) {
			best = j;
			score = g_4c6f38.drivers[j].score;
		}
	}
	g_4c6f38.best = best;
	g_4c6f38.current = best;
	return 1;
}

/* DirectDrawEnumerate callback: notes the identifier of a driver */
BOOL CALLBACK sub_441260(GUID *guid, LPSTR description, LPSTR name, LPVOID context)
{
	if (g_4c6eb0 == MAX_DRIVERS)
		return DDENUMRET_CANCEL;

	if (guid == NULL) {
		g_4c6f38.drivers[g_4c6eb0].driverGuid = NULL;
	} else {
		g_4c6f38.drivers[g_4c6eb0].driverId = *guid;
		g_4c6f38.drivers[g_4c6eb0].driverGuid = &g_4c6f38.drivers[g_4c6eb0].driverId;
	}
	g_4c6eb0++;
	return DDENUMRET_OK;
}

/* Finds how much texture memory a driver has and which useful screen modes */
int sub_4412e0(Driver *driver, IDirectDraw2 *ddraw)
{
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
#line 777
	DD_CHECK(ddraw->EnumDisplayModes(0, NULL, NULL, sub_441530));

	do {
		swapped = FALSE;
		for (i = 0; i < g_4ca5bc - 1; i++) {
			if (g_4c6e08[i].width >= g_4c6e08[i + 1].width && g_4c6e08[i].height >= g_4c6e08[i + 1].height) {
				DisplayMode mode = g_4c6e08[i];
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
				DisplayMode mode = g_4c71b0[i];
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
HRESULT CALLBACK sub_441530(DDSURFACEDESC *desc, LPVOID context)
{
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
void sub_4415f0(Driver *driver, IDirectDraw2 *ddraw)
{
	IDirect3D *d3d;

#line 953
	D3D_CHECK(ddraw->QueryInterface(IID_IDirect3D, (LPVOID *)&d3d));

	D3D_CHECK(d3d->EnumDevices(sub_441650, driver));
	d3d->Release();
}

/* EnumDevices callback: fills in the abilities of the hardware device */
HRESULT CALLBACK sub_441650(GUID *guid, LPSTR description, LPSTR name, D3DDEVICEDESC *hardware,
	D3DDEVICEDESC *software, LPVOID context)
{
	Driver *driver = (Driver *)context;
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
HRESULT CALLBACK sub_441820(DDSURFACEDESC *desc, LPVOID context)
{
	TextureFormat *format = (TextureFormat *)context;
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

			if (red == 5 && green == 5 && blue == 5 && alpha == 1 && !g_4c6f38.drivers[g_4c6f38.current].zBufferlessHsr) {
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
void sub_4419b0(void)
{
	RELEASE(g_4c7308);
	RELEASE(g_4c8f0c);
	RELEASE(g_4c72f8);
	RELEASE(g_4c7300);
	RELEASE(g_4c7304);
	RELEASE(g_4c72f0);
	RELEASE(g_4c7268);
	RELEASE(g_4c7264);
}

/* Releases DirectDraw, Direct3D and all textures */
void sub_441a80(void)
{
	int i;

	sub_4419b0();
	RELEASE(g_4c72ec);
	RELEASE(g_4c72e8);
	for (i = 0; i < MAX_TEXTURES; i++)
		RELEASE(g_4c8f10[i]);
	RELEASE(g_4c72f4);
}

/* Starts DirectDraw on the best driver, or on the primary one without
   Direct3D hardware, and sets the screen mode */
int sub_441b00(HWND window, HINSTANCE instance, int software)
{
	int mode = 0;

	g_4c6eac = window;
	g_4c6ea8 = instance;
	g_4c7264 = NULL;
	g_4c7268 = NULL;
	g_4c72fc = 0;
	g_4c72e0 = 0;
	g_4c8f0c = NULL;
	sub_4410a0();

	if (software) {
#line 1302
		DD_CHECK(DirectDrawCreate(NULL, &g_4c72e8, NULL));
		g_4cc7b0 = FALSE;
	} else {
		if (g_4c6f38.drivers[g_4c6f38.current].texturing &&
		    g_4c6f38.drivers[g_4c6f38.current].zBuffer &&
		    g_4c6f38.drivers[g_4c6f38.current].videoMemoryTextures &&
		    g_4c6f38.drivers[g_4c6f38.current].numModes16) {
			g_4cc7b0 = TRUE;
#line 1313
			DD_CHECK(DirectDrawCreate(g_4c6f38.drivers[g_4c6f38.current].driverGuid, &g_4c72e8, NULL));
		} else {
#line 1316
			DD_CHECK(DirectDrawCreate(NULL, &g_4c72e8, NULL));
			g_4cc7b0 = FALSE;
		}
	}

#line 1341
	DD_CHECK(g_4c72e8->QueryInterface(IID_IDirectDraw2, (LPVOID *)&g_4c72ec));
	g_4c726c = TRUE;
	if (g_4c726c)
		g_4c72ec->SetCooperativeLevel(g_4c6eac, DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX);
	else
		g_4c72ec->SetCooperativeLevel(g_4c6eac, DDSCL_NORMAL);
#line 1347
	D3D_CHECK(g_4c72ec->QueryInterface(IID_IDirect3D2, (LPVOID *)&g_4c72f0));

	if (g_4cc7b0 == TRUE) {
		g_4734cc = 1;
		g_4734d0 = 1;
		if (mode > g_4c6f38.drivers[g_4c6f38.current].numModes16 - 1)
			mode = g_4c6f38.drivers[g_4c6f38.current].numModes16 - 1;
		if (mode == -1)
			mode = g_4c6f38.drivers[g_4c6f38.current].numModes16 - 1;
		int width = g_4c6f38.drivers[g_4c6f38.current].modes16[mode].width;
		int height = g_4c6f38.drivers[g_4c6f38.current].modes16[mode].height;
		g_4c7258 = width;
		g_4c725c = height;
		g_4c7260 = 16;
		if (g_4734cc) {
#line 1376
			DD_CHECK(g_4c72ec->SetDisplayMode(width, height, g_4c7260, 0, 0));
		}
		sub_441dc0();
		sub_4423d0();
		sub_442720();
	} else {
		g_4734cc = 0;
		g_4734d0 = 0;
		if (mode > g_4c6f38.drivers[g_4c6f38.current].numModes8 - 1)
			mode = g_4c6f38.drivers[g_4c6f38.current].numModes8 - 1;
		if (mode == -1)
			mode = g_4c6f38.drivers[g_4c6f38.current].numModes8 - 1;
		g_4c7258 = 640;
		g_4c725c = 480;
		g_4c7260 = 8;
#line 1414
		DD_CHECK(g_4c72ec->SetDisplayMode(g_4c7258, g_4c725c, g_4c7260, 0, 0));
		sub_441dc0();
	}

	g_470b0c = g_4c6f38.drivers[g_4c6f38.current].specular;
	g_470b00 = g_4c6f38.drivers[g_4c6f38.current].additiveBlend;
	return 1;
}

/* Creates the front and back buffers */
int sub_441dc0(void)
{
	DDSURFACEDESC desc;
	DWORD frequency;

	if (!g_4c726c) {
		g_4c72ec->GetMonitorFrequency(&frequency);

		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwFlags = DDSD_CAPS;
		desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
#line 1449
		DD_CHECK(g_4c72ec->CreateSurface(&desc, &g_4c7264, NULL));

		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
		desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE;
		desc.dwHeight = g_4c725c;
		desc.dwWidth = g_4c7258;
#line 1460
		DD_CHECK(g_4c72ec->CreateSurface(&desc, &g_4c7268, NULL));
	} else {
		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
		desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE | DDSCAPS_MODEX;
		desc.dwBackBufferCount = 1;
#line 1472
		DD_CHECK(g_4c72ec->CreateSurface(&desc, &g_4c7264, NULL));

		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwFlags = DDSD_CAPS;
		desc.ddsCaps.dwCaps = DDSCAPS_BACKBUFFER | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE | DDSCAPS_MODEX;
#line 1499
		DD_CHECK(g_4c7264->GetAttachedSurface(&desc.ddsCaps, &g_4c7268));
	}
	return 1;
}
