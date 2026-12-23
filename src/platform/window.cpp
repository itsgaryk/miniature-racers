#include <windows.h>
#include <objbase.h>
#include <ddraw.h>
#include <stdlib.h>
#include <string.h>

#include "window.h"

int g_47bdcc;
static HACCEL g_47bdd0;
static long g_47bdd4;				/* time of the last frame, in ms */
static unsigned char g_47bdd8[640 * 480];	/* 8-bit frame buffer */
static HINSTANCE g_4c6dd8;
static int g_4c6ddc;				/* a menu is open */
static int g_4c6de4;				/* application is active */
static HWND g_4c6de8;

/* the screen saver setting found at start-up, restored on exit */
static BOOL g_470ab4 = FALSE;
static int g_470ab8 = 640;			/* screen width */
static int g_470abc = 480;			/* screen height */

/* tells the other players about a car's sound effect (name is a guess) */
static __inline void SendCarSound(Car *car, int sound)
{
	NetMessage *message;

	if (g_473580->field_6D == 4 && g_46e658) {
		message = g_58fcd4;
		message->sound = sound;
		message->volume = 0x80;
		message->car = car->index;
		sub_43a3f0(9);
	}
}

/* starts state 1 and creates its sprite */
void sub_43d740(Car *car)
{
	static short offset[4] = { 0, 0, 0, 0 };
	static unsigned char colour[4] = { 200, 200, 200 };
	short id;

	car->state = 1;
	car->u.state1.sprite = NULL;
	car->u.state1.timer = 1;
	car->u.state1.size = 40;
	sub_40da20(car);
	id = g_5940f8->field_04 + 2;
	car->u.state1.sprite = sub_408630(id, car->pos, offset,
		car->u.state1.size, car->u.state1.size, colour, 1, 1, 4);
	car->u.state1.timer = 60;
}

/* state 1: the sprite grows until the timer runs out */
void sub_43d7b0(Car *car)
{
	car->u.state1.size += (150 - car->u.state1.size) / 10;
	car->u.state1.sprite->field_5C -= 4;
	sub_408e80(car->u.state1.sprite, car->u.state1.size, car->u.state1.size);
	if (--car->u.state1.timer == 0)
		sub_43cd20(car);
}

/* leaves state 1 */
void sub_43d820(Car *car)
{
	sub_408f00(car->u.state1.sprite);
	car->state = 0;
}

/* starts state 6 */
void sub_43d840(Car *car)
{
	static short offset[4] = { 0, 0, 0, 0 };
	static unsigned char colour[4] = { 200, 200, 200 };
	short id;

	car->state = 6;
	car->u.state6.scale = g_50d1c4.field_368;
	car->u.state6.sound = sub_41d140(0, 60, car->index, 0, 0x80, car->pos);
	id = g_5940f8->field_44;
	car->u.state6.spriteSize = 100;
	car->u.state6.sprite = sub_408630(id, car->pos, offset,
		car->u.state6.spriteSize, car->u.state6.spriteSize, colour, 1, 1, 4);
	car->u.state6.sprite->field_96 = -100;
	car->u.state6.spin = 0;
	car->u.state6.timer = 60;
	car->u.state6.frameDelay = 0;
	car->u.state6.frame = 0;
}

/* state 6: the car shrinks away inside an animated sprite */
void sub_43d8f0(Car *car)
{
	long scale[3];
	short frame;
	int angle;

	frame = car->u.state6.frame;
	if (++car->u.state6.frameDelay == 2) {
		car->u.state6.frameDelay = 0;
		if (++frame == 8)
			frame = 0;
	}
	car->u.state6.frame = frame;
	sub_408cd0(car->u.state6.sprite, g_5940f8->field_44 + frame);
	angle = car->u.state6.timer * 34;
	car->u.state6.spriteSize = sub_429550(angle) / -40 + 170;
	sub_408e80(car->u.state6.sprite, car->u.state6.spriteSize, car->u.state6.spriteSize);
	car->u.state6.sprite->field_64 = car->u.state6.spin;
	car->u.state6.spin += 200;
	car->u.state6.scale -= 60;
	car->scale = car->u.state6.scale;
	scale[0] = car->scale;
	scale[1] = car->scale;
	scale[2] = car->scale;
	sub_44a7c0(g_4734f8, car->matrix_58);
	sub_449870(car->matrix_58, scale);
	sub_408e80(car->sprite, car->scale * 75 / 4096, car->scale * 75 / 4096);
	if (--car->u.state6.timer == 0)
		sub_43cd20(car);
}

/* leaves state 6 */
void sub_43da20(Car *car)
{
	sub_41d350(car->u.state6.sound, car->index);
	sub_408f00(car->u.state6.sprite);
	car->state = 0;
	sub_45dfa0(car);
}

/* starts state 7: fly to a fixed point */
void sub_43da60(Car *car)
{
	car->u.fly.targetZ = -215;
	car->state = 7;
	car->u.fly.speed = 10;
	car->u.fly.phase = 0;
	car->u.fly.angle = 0;
	car->u.fly.velocity[0] = 3738 - car->pos[0];
	car->u.fly.velocity[1] = 7270 - car->pos[1];
	car->u.fly.velocity[2] = -215 - car->pos[2];
	car->u.fly.timer = 0;
}

/* state 7 */
void sub_43dad0(Car *car)
{
	sub_43dbd0(car, car->u.fly.speed);
	if (car->u.fly.phase == 0) {
		car->pos[2] += sub_429550(car->u.fly.angle) / 512;
		car->u.fly.angle += 800;
		if (++car->u.fly.timer == 50) {
			car->u.fly.phase = 1;
			sub_427670(car);
		}
		if (car->u.fly.timer == 40)
			sub_41d070(0x35, car->index, 0, 0x80, car->pos);
	} else {
		car->u.fly.speed += 32;
		if (car->pos[2] < car->u.fly.targetZ)
			sub_43cd20(car);
	}
	sub_410040(car, car->field_110);
}

/* leaves state 7 */
void sub_43dba0(Car *car)
{
	car->state = 0;
	sub_40da20(car);
	car->field_3C = 0;
	car->field_3E = 0;
	car->field_40 = 0;
	sub_45dfa0(car);
}

/* moves the car along its flight velocity */
void sub_43dbd0(Car *car, int speed)
{
	car->x += car->u.fly.velocity[0] * speed / 16;
	car->y += car->u.fly.velocity[1] * speed / 16;
	car->z += car->u.fly.velocity[2] * speed / 16;
	car->pos[0] = car->x >> 8;
	car->pos[1] = car->y >> 8;
	car->pos[2] = car->z >> 8;
}

/* starts state 8: fly straight up (or down) to a fixed height */
void sub_43dc50(Car *car)
{
	car->u.fly.targetZ = -1000;
	car->state = 8;
	car->u.fly.speed = 10;
	car->u.fly.phase = 0;
	car->u.fly.angle = 0;
	car->u.fly.velocity[0] = 0;
	car->u.fly.velocity[1] = 0;
	car->u.fly.velocity[2] = -1000 - car->pos[2];
	car->u.fly.timer = 0;
}

/* state 8 */
void sub_43dcb0(Car *car)
{
	sub_43dbd0(car, car->u.fly.speed);
	if (car->u.fly.phase == 0) {
		car->field_28 += sub_429550(car->u.fly.angle) / 512;
		car->u.fly.angle += 800;
		if (++car->u.fly.timer == 50)
			car->u.fly.phase = 1;
	} else {
		car->u.fly.speed += 32;
		car->field_28 -= 100;
		if (car->field_28 < car->u.fly.targetZ)
			sub_43cd20(car);
	}
	sub_410040(car, car->field_110);
}

/* leaves state 8 */
void sub_43dd50(Car *car)
{
	car->state = 0;
	sub_40da20(car);
	car->field_3C = 0;
	car->field_3E = 0;
	car->field_40 = 0;
	sub_45dfa0(car);
}

/* NON-MATCHING: same size and operations, the compiler orders the initial stores differently */
/* starts state 3: the car bounces and sinks */
void sub_43dd80(Car *car)
{
	car->u.bounce.time = 0;
	car->u.bounce.step = 0;
	car->u.bounce.z = car->z;
	car->u.bounce.sinkSpeed = 156;
	car->state = 3;
	car->u.bounce.count = 0;
	car->field_94 = 1;
	car->u.bounce.height = 0;
	car->field_284 = 0;
	car->u.bounce.velocity = 0;
	g_50d1c4.field_3C4 = car->angle[2];
	car->angle[0] = 0;
	car->angle[1] = 0;
	g_50d1c4.field_3C6 = 0;
	sub_41d070(6, car->index, 0, 0x80, car->pos);
	SendCarSound(car, 6);
	if (car->index < g_50d1c4.field_158) {
		if (g_50d1c4.field_1C4 && -500 - g_50d1c4.field_238 < g_50d1c4.field_B8)
			sub_4578d0(&g_50d1c4, 450, 400, 400, 70);
		else
			sub_4578d0(&g_50d1c4, 250, 200, 200, 70);
	}
}

/* NON-MATCHING: one store of the table initialiser is scheduled differently */
/* state 3 */
void sub_43dec0(Car *car)
{
	/* pairs of acceleration and duration; -1 sets the velocity, -2 starts again */
	short table[10] = { 0, -1, 200, 8, -800, 4, 200, 8, 0, -2 };
	static short sign = 1;
	CarStateData::BounceState *bounce = &car->u.bounce;
	short d;
	short step;
	short count;

	g_50d1c4.field_54 = 0;
	bounce->z -= bounce->sinkSpeed * 4;
	if (bounce->time < 7) {
		bounce->sinkSpeed += 260;
	} else {
		bounce->sinkSpeed -= 156;
		if (bounce->sinkSpeed < 0)
			bounce->sinkSpeed = 0;
	}
	d = g_50d1c4.field_3C4 - 2200;
	if (d < 0) {
		if (d > -48)
			g_50d1c4.field_3C4 = 2200;
		else
			g_50d1c4.field_3C4 += 48;
	} else {
		if (d < 48)
			g_50d1c4.field_3C4 = 2200;
		else
			g_50d1c4.field_3C4 -= 48;
	}
	if (bounce->count == 0) {
		step = bounce->step;
		while ((count = table[step + 1]) < 0) {
			if (count == -1) {
				bounce->velocity = table[step];
				step += 2;
			} else {
				step = 0;
				sign = -sign;
				sub_41d070(100, car->index, 0, 0x80, car->pos);
				SendCarSound(car, 100);
			}
		}
		bounce->count = count;
		bounce->accel = table[step];
		if (step == 4) {
			sub_41d070(101, car->index, 0, 0x80, car->pos);
			SendCarSound(car, 101);
		}
		step += 2;
		bounce->step = step;
	}
	bounce->height += bounce->velocity;
	car->z = bounce->height + bounce->z;
	bounce->velocity += bounce->accel;
	bounce->count--;
	car->pos[2] = car->z / 256;
	g_50d1c4.field_1C = bounce->z / 256;
	car->angle[0] = -(sub_429550(car->u.bounce.time * 205 + 2048) / 16);
	car->angle[2] = g_50d1c4.field_3C4 + bounce->height * sign / 12;
	car->angle[2] = g_50d1c4.field_3C4 + sub_429550(car->u.bounce.time * 103) / 8;
	car->angle[1] = sub_429550(car->u.bounce.time * 103) / 12;
	if (++car->u.bounce.time == 90)
		sub_43cd20(car);
}

/* leaves state 3 */
void sub_43e1d0(Car *car)
{
	g_50d1c4.field_6C = 1000;
	car->state = 0;
}

/* builds the matrix for a placement and passes it on */
void sub_43e1f0(int unused, Placement *placement, void *a, int b)
{
	SVector rotation;
	Matrix matrix;

	rotation.vx = placement->rotation.vx;
	rotation.vy = placement->rotation.vy;
	rotation.vz = placement->rotation.vz;
	sub_4495b0(&rotation, &matrix);
	matrix.t[0] = placement->position.vx;
	matrix.t[1] = placement->position.vy;
	matrix.t[2] = placement->position.vz;
	sub_448fe0(&matrix);
	sub_448fa0(&matrix);
	sub_4491c0(a, g_5445a0, b);
}

/* starts state 9 */
void sub_43e270(Car *car)
{
	car->u.state9.time = 0;
	car->u.state9.height = 0;
	car->state = 9;
	car->u.state9.z = car->z;
	if (car->field_40 < -500)
		car->u.state9.angle = car->field_40 * 3 / 2 - 5000;
	else
		car->u.state9.angle = -5000;
	car->u.state9.impact = car->u.state9.angle;
	if (car->u.state9.impact < -6000) {
		sub_4578d0(&g_50d1c4, 800, 800, 512, 70);
		sub_427060(car);
		sub_41d070(4, car->index, 0, 0x80, car->pos);
	}
	sub_41d070(8, car->index, 0, 0x80, car->pos);
	SendCarSound(car, 8);
	car->u.state9.field_1A8 = 1;
	if (car->field_1C)
		car->u.state9.field_1A8 = 0;
	car->angle[0] = 0;
	car->field_284 = 0;
	car->field_94 = 1;
	car->angle[1] = 0;
	sub_40da10(car);
}

/* NON-MATCHING: 9 bytes short: the original reloads z, field_1A4 and impact where ours keeps them in registers */
/* state 9: the car falls and bounces until it comes to rest */
void sub_43e3b0(Car *car)
{
	g_50d1c4.field_54 = 0;
	car->u.state9.height += car->u.state9.angle * 60 / 50;
	if (car->u.state9.height <= 0) {
		car->field_98 = 0;
	} else {
		car->u.state9.height = 0;
		car->u.state9.angle = car->u.state9.impact;
		sub_41d070(8, car->index, (car->u.state9.impact + 5000) / 800, 0x80, car->pos);
		SendCarSound(car, 8);
		if (car->u.state9.impact < -6000) {
			sub_427060(car);
			sub_41d070(4, car->index, 0, 0x80, car->pos);
		}
		car->field_98 = car->u.state9.field_1A8;
		sub_444d40(car);
		if (car->field_1F8 == 6 && car->field_98
				&& (!g_50d1c4.field_E8 || car->index <= 0)
				&& (g_50d1c4.field_F4 == 13 || g_50d1c4.field_F4 == 16 || g_50d1c4.field_F4 == 17)
				&& (car->field_138 == 6 || car->field_138 == 10)) {
			sub_41d070(0x37, car->index, 0, 0x80, car->pos);
			sub_44d680(car->pos, 500);
		}
	}
	car->z = car->u.state9.height + car->u.state9.z;
	car->u.state9.angle += 360;
	if (car->field_28) {
		if (abs(car->field_28) < 512)
			car->field_28 = 0;
		else if (car->field_28 < 0)
			car->field_28 += 512;
		else
			car->field_28 -= 512;
	}
	car->pos[2] = car->z / 256;
	if (g_473580->field_6D != 4 || g_473580->field_6E != 1 || car->index == g_592df8)
		g_50d1c4.field_1C = car->u.state9.z / 256;
	car->angle[2] += (-2500 - car->u.state9.impact) / 25;
	car->sprite->field_64 = car->angle[2];
	sub_410040(car, car->field_110);
	if (++car->u.state9.time == 9000)
		sub_43cd20(car);
}

/* leaves state 9 */
void sub_43e630(Car *car)
{
	g_50d1c4.field_6C = 1000;
	car->state = 0;
}

/* registers the window class, creates the window and starts up the subsystems */
int sub_43e650(HINSTANCE instance, HINSTANCE previous, int show, LPSTR commandLine)
{
	WNDCLASS wc;
	int hasArguments;

	hasArguments = strlen(commandLine) != 0;
	g_4c6dd8 = instance;
	if (!previous) {
		wc.hCursor = NULL;
		wc.hIcon = LoadIcon(instance, "AppIcon");
		wc.lpszMenuName = NULL;
		wc.lpszClassName = "Micro Machines V3";
		wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
		wc.hInstance = instance;
		wc.style = CS_HREDRAW | CS_VREDRAW;
		wc.lpfnWndProc = sub_43ec90;
		wc.cbClsExtra = 0;
		wc.cbWndExtra = 0;
		if (!RegisterClass(&wc))
			return FALSE;
	}
	g_47bdd0 = LoadAccelerators(instance, "AppAccel");
	g_4c6de8 = CreateWindowEx(WS_EX_APPWINDOW, "Micro Machines V3", "Micro Machines V3",
		WS_POPUP | WS_CAPTION | WS_SYSMENU, 0, 0, 320, 240, NULL, NULL, instance, NULL);
	ShowWindow(g_4c6de8, show);
	UpdateWindow(g_4c6de8);
	if (!sub_441b00(g_4c6de8, g_4c6dd8, hasArguments))
		return FALSE;
	sub_440ca0(g_4c6de8, g_4c6dd8);
	sub_409f80(g_4cc7b0);
	g_47bdcc = sub_4133d0();
	sub_4473c0();
	sub_443f40();
	sub_45f190(g_4c6de8);
	sub_45d060(g_4c72f4);
	SystemParametersInfo(SPI_GETSCREENSAVEACTIVE, 0, &g_470ab4, 0);
	if (g_470ab4)
		SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, FALSE, NULL, 0);
	CoInitialize(NULL);
	sub_422900();
	return TRUE;
}

/* program entry: the message loop, rendering frames while there are no messages */
int PASCAL WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR commandLine, int show)
{
	MSG msg;

	if (!sub_43e650(instance, previous, show, commandLine))
		return FALSE;
	for (;;) {
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if (msg.message == WM_QUIT)
				break;
			if (!g_4c6de8 || !TranslateAccelerator(g_4c6de8, g_47bdd0, &msg)) {
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		} else if (sub_43e910()) {
			WaitMessage();
		}
	}
	sub_45cce0();
	sub_441a80();
	sub_45f2c0();
	if (g_470ab4)
		SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, TRUE, NULL, SPIF_SENDWININICHANGE);
	CoUninitialize();
	sub_422ab0();
	return msg.wParam;
}

/* remembers whether a menu is open and redraws it */
void sub_43e8d0(int open)
{
	if (open) {
		g_4c6ddc = TRUE;
		DrawMenuBar(g_4c6de8);
		RedrawWindow(g_4c6de8, NULL, NULL, RDW_FRAME);
	} else {
		g_4c6ddc = FALSE;
	}
}

/* runs when the message queue is empty; returns whether to wait for a message */
int sub_43e910(void)
{
	if (g_4c6de4 && !g_4c6ddc) {
		sub_43e940();
		return 0;
	}
	sub_43ec80();
	return 0;
}

/* runs one frame once 40 ms have passed */
void sub_43e940(void)
{
	DDSURFACEDESC desc;
	int keys;
	int y;
	unsigned char *dest;
	unsigned char *source;

	if (sub_45ccc0())
		sub_45cd10();
	g_58f864 = timeGetTime();
	if (g_592b08) {
		if (g_46e658) {
			sub_423270();
			if (g_58f864 - g_47bdd4 < 40)
				return;
			sub_423dd0();
			sub_423c20();
		} else {
			if (g_58f864 - g_47bdd4 < 40)
				return;
			if (sub_423190() == -1)
				sub_404d40(0);
			else
				sub_423090();
		}
	} else {
		if (g_58f864 - g_47bdd4 < 40)
			return;
	}
	g_47bdd4 = g_58f864;
	sub_440ea0();
	if (!g_4cc7b0) {
		if (g_4c7264->IsLost() == DDERR_SURFACELOST)
			g_4c7264->Restore();
		desc.dwSize = sizeof(desc);
		sub_40ca10(g_47bdd8, g_470ab8);
		sub_40ca80(g_47bdd8, g_470ab8);
		keys = sub_40cb20(g_47bdd8, g_470ab8);
		if (g_4c7268->Lock(NULL, &desc, DDLOCK_WAIT, NULL) == DD_OK) {
			if (desc.ddpfPixelFormat.dwRGBBitCount == 8) {
				dest = (unsigned char *)desc.lpSurface;
				source = g_47bdd8;
				for (y = 0; y < g_470abc; y++) {
					memcpy(dest, source, g_470ab8);
					dest += desc.lPitch;
					source += g_470ab8;
				}
			}
			g_4c7268->Unlock(NULL);
			if (keys != 1) {
				if (keys & 4)
					sub_43ec00(320, 240);
				if (keys & 8)
					sub_43ec00(640, 480);
				if (keys & 2)
					sub_43ebf0();
				if (keys & 0x10)
					sub_444190(1);
				if (keys & 0x80)
					sub_444190(0);
			}
		}
		g_4c7264->Flip(NULL, DDFLIP_WAIT);
	} else {
		sub_441fe0();
		sub_45c5f0();
		sub_442230();
		sub_441f60();
		sub_40ca10(NULL, 0);
		keys = sub_40cb20(NULL, 0);
		if (keys != 1) {
			if (keys & 4)
				sub_43ec00(320, 240);
			if (keys & 8)
				sub_43ec00(640, 480);
			if (keys & 2)
				sub_43ebf0();
			if (keys & 0x10)
				sub_444190(1);
			if (keys & 0x80)
				sub_444190(0);
		}
		sub_45c630();
		sub_441fa0();
	}
}

/* reloads after a change of display settings */
void sub_43ebf0(void)
{
	sub_40c960();
	sub_442c10();
}

/* NON-MATCHING: one compare has its operands swapped; it flips with the number of declarations in the unit */
/* changes the screen resolution */
void sub_43ec00(int width, int height)
{
	if (g_4cc7b0) {
		sub_442340(0, 0, 0);
		if (sub_443440()) {
			sub_443490();
			if (sub_442d60())
				sub_40c9c0(640, 480);
		}
	} else {
		g_590e24 = 0;
		sub_40c9c0(width, height);
		if (width != g_470ab8) {
			sub_442ae0(width, height);
			g_470ab8 = width;
			g_470abc = height;
		}
	}
}

/* does nothing while the game is not running */
void sub_43ec80(void)
{
}

/* the main window procedure */
LRESULT CALLBACK sub_43ec90(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
	RECT rect;

	switch (message) {
	case WM_DESTROY:
		g_4c6de8 = NULL;
		PostQuitMessage(0);
		break;
	case WM_MOVE:
	case WM_SIZE:
	case WM_DISPLAYCHANGE:
		if (g_4c6de4 && !IsIconic(window)) {
			SetRect(&rect, 0, GetSystemMetrics(SM_CYCAPTION), GetSystemMetrics(SM_CXSCREEN),
				GetSystemMetrics(SM_CYSCREEN));
			AdjustWindowRectEx(&rect, WS_POPUP | WS_CAPTION, FALSE, 0);
			SetWindowPos(window, NULL, rect.left, rect.top, rect.right - rect.left,
				rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE);
		}
		break;
	case WM_ACTIVATEAPP:
		g_4c6de4 = wParam;
		break;
	case WM_SETCURSOR:
		if (g_4c6de4 && !g_4c6ddc) {
			SetCursor(NULL);
			return TRUE;
		}
		break;
	case WM_KEYUP:
		sub_450ca0(wParam);
		return 0;
	case WM_CHAR:
		sub_450bf0(wParam);
		return 0;
	case WM_COMMAND:
		switch (LOWORD(wParam)) {
		case IDCANCEL:
			PostMessage(window, WM_CLOSE, 0, 0);
			break;
		case IDM_TOGGLE_9C46:
			if (g_4cc7b0) {
				g_4734d0 ^= 1;
				CheckMenuItem(GetMenu(g_4c6de8), IDM_TOGGLE_9C46,
					g_4734d0 ? MF_CHECKED : MF_UNCHECKED);
			}
			break;
		case IDM_HIGH_RES:
			if (!g_4cc7b0 && g_4734f0 == 4 && g_592e00 == 2 && !sub_447760()) {
				if (g_4734cc == 1) {
					sub_43ec00(320, 240);
					g_4734cc = 0;
					sub_43ebf0();
					sub_447770();
					CheckMenuItem(GetMenu(g_4c6de8), IDM_HIGH_RES, MF_UNCHECKED);
				} else {
					sub_43ec00(640, 480);
					g_4734cc = 1;
					sub_43ebf0();
					sub_447770();
					CheckMenuItem(GetMenu(g_4c6de8), IDM_HIGH_RES, MF_CHECKED);
				}
			}
			break;
		}
		return 0;
	case WM_SYSCOMMAND:
		/* stop the keyboard menu, screen saver and monitor power-off */
		if (wParam == SC_KEYMENU || wParam == SC_SCREENSAVE || wParam == SC_MONITORPOWER)
			return 0;
		break;
	case WM_ENTERMENULOOP:
		sub_43e8d0(TRUE);
		break;
	case WM_EXITMENULOOP:
		sub_43e8d0(FALSE);
		break;
	case MM_MCINOTIFY:
		sub_45f290(wParam, lParam);
		return 0;
	}
	return DefWindowProc(window, message, wParam, lParam);
}
