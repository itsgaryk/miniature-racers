/* What the parts of the display layer share. See ddraw.cpp for what the layer does. */
#pragma once

#include <windows.h>
#include <mmsystem.h>

/* The game's own picture: everything it draws is in these coordinates. */
constexpr int GAME_WIDTH = 640;
constexpr int GAME_HEIGHT = 480;
/* The widest picture, in hundredths of its height: 21:9 screens are up to 2.4 times as wide as high. */
constexpr int WIDEST = 240;

/* -- log.cpp: mm3.log -- */

void StartLog(HMODULE self);
void Log(const char *format, ...) __attribute__((format(printf, 1, 2)));
/* Also logs the files that the game does not find, and from where it ends itself. */
void WatchProgram();
/* "micro.exe+0x3a4b0": the module that an address is in */
void NameAddress(const void *address, char *text, size_t size);
/* Copies a stack, up to its end. Returns how many values. */
int CopyStack(const DWORD *stack, DWORD *copy, int most);
/* Collects the values on a stack that point into the program's code, as offsets in micro.exe: each
   is likely a caller. Returns how many. */
int FindCallers(const DWORD *stack, int length, DWORD *callers, int most);

/* -- timing.cpp: the game's clock; also logs the frame rate and what takes long -- */

void WatchTime();
void LogIfSlow(const char *name, DWORD start);
/* Milliseconds */
double Now();
/* What the game takes for the time: the same, until the debug menu stops it, slows it down or sets it. */
double GameNow();
double GameSpeed();
void SetGameSpeed(double speed);        /* 1 is normal, 0 stands still */
void SetGameTime(double time);
/* For the frame rate in mm3.log: a step of the game, and a picture with the time it took to draw and
   to show. */
void CountStep();
void CountPicture(double drawing, double showing);
/* Lets the watch for standstills know that the game waits on purpose. */
void CountTurn();

/* -- music.cpp: plays music without holding up the game -- */

void MoveMusicToThread();

/* -- tunes.cpp: our own MIDI player -- */

/* Gets the player ready. Without the instruments or a sound device it can't play. */
bool StartTunes();
/* Takes the MIDI commands of mciSendCommand that the game uses. */
MCIERROR WINAPI TuneCommand(MCIDEVICEID device, UINT message, DWORD_PTR flags, DWORD_PTR parameters);

/* -- window.cpp: the window, the screen mode and display.ini -- */

void LoadSettings(HMODULE self);
void AdoptWindow(HWND window);
bool IsWindowReady();
HWND GameWindow();
/* The size to draw at: the inside of the window, or the whole screen. */
SIZE OutputSize();
/* The largest 4:3 area in the middle of the output. */
RECT PictureArea();
/* The same with what the 3D card shows to the left and right of it, on a wider output. */
RECT WideArea();
/* Called by the window when it has to be painted again. */
extern void (*g_repaint)(HDC dc);

/* -- registry.cpp: tells the game where its files are -- */

void RedirectRegistry();
/* Points the program's import of one Windows function at another. The name may be an ordinal. */
void ReplaceImport(const char *library, const char *name, void *replacement);

/* -- smacker.cpp: mends two faults in the video library -- */

void MendSmacker();

/* -- renderer.cpp: the 3D picture, drawn with Direct3D 9 -- */

struct GameVertex               /* D3DTLVERTEX, in the game's 640 x 480 coordinates */
{
    float x, y, z, rhw;
    DWORD colour, specular;
    float u, v;
};

/* Whether this computer can draw the 3D picture. Else the game draws it itself, at 640 x 480. */
bool RendererAvailable();
bool RendererStart();
void RendererStop();
void RendererClear(DWORD colour, bool target, bool depth);
void RendererBeginScene();
void RendererEndScene();
void RendererPresent();
void RendererSetState(DWORD state, DWORD value);        /* an old render state, by its number */
void RendererDrawFan(const GameVertex *vertices, int count);

/* Whether it draws now, and how many pictures a second the screen shows. */
bool RendererRunning();
/* How many of the game's pixels there are to see on each side of its 640 x 480 picture */
int RendererMargin();
int RendererRefreshRate();

struct Texture;
constexpr int TEXTURE_SIZE = 256;

Texture *TextureCreate();
void TextureRelease(Texture *texture);
/* Colour 0 becomes transparent when colour keying is on. */
void TextureLoad(Texture *texture, const BYTE *pixels, const PALETTEENTRY *palette);
void TextureSelect(Texture *texture);

/* models.cpp: finds what models stand in for in a page of textures that was loaded. */
void FindModelPictures(const Texture *texture, const BYTE *page);
void ForgetModelPictures(const Texture *texture);

/* Draws a picture of width x height pixels, with alpha, over the 3D picture. There is room for two;
   the pixels are only read again if they are new. */
constexpr int PANELS = 2;
void RendererDrawPanel(int panel, const DWORD *pixels, int left, int top, int width, int height, bool isNew);

/* -- frames.cpp: draws pictures between those of the game -- */

/* What the game draws: recorded, or drawn at once if there are no pictures in between. */
void FrameClear(DWORD colour, bool target, bool depth);
void FrameBeginScene();
void FrameEndScene();
void FrameSetState(DWORD state, DWORD value);
void FrameSelectTexture(Texture *texture);
void FrameDrawFan(const GameVertex *vertices, int count);
void FrameTextureLoaded();
void FrameTextureGone(Texture *texture);
/* Returns whether it took care of showing the picture. */
bool FrameFlip();

void FramesSetRate(int rate);
/* Every turn of the game's main loop */
void FrameTurn();
/* Before something that takes long: shows the last picture as the game made it. */
void FrameFinish();
/* The time for the game, which decides when it takes a step. */
DWORD FrameTime();
/* Shows the present picture again, because what lies over it has changed. */
void FrameShowAgain();
/* The pictures so far have nothing to do with what the game draws next, at this time. */
void FrameStartAt(double time);

/* -- models.cpp: 3D models in place of the characters' videos and pictures -- */

/* Follows the videos that the game plays. */
void ReplaceVideos();

/* -- debug.cpp: the debug menu, F12 -- */

void DebugStart(HMODULE self);
/* Every turn of the game's main loop. Waits here while the menu is open or the game is paused. Returns
   whether there is a message for the game. */
bool DebugNextMessage(MSG *message, HWND window, UINT first, UINT last, UINT remove);
/* Lies the menu over a picture: with the 3D card, or with Windows. */
void DebugDrawOver();
void DebugPaintOver(HDC dc);
void DebugCountPicture();
