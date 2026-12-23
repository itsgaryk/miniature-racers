/* directplay.c - stands in for DirectPlay, which the game must not depend on.

   Windows no longer turns DirectPlay on by default, and a program that imports DPLAYX.dll then
   does not start (error 0xc0000022). The game asks for a DirectPlay lobby once, at start-up. If
   that fails it goes on without a network, and its network menu says that there is no connection.

   Multiplayer will get a replacement for DirectPlay later. Until then nothing uses the network. */
#include <windows.h>
#include <dplay.h>
#include <dplobby.h>

HRESULT WINAPI DirectPlayLobbyCreateA(LPGUID provider, LPDIRECTPLAYLOBBYA *lobby, IUnknown *outer,
                                      LPVOID data, DWORD size)
{
    *lobby = NULL;
    return DPERR_UNAVAILABLE;
}
