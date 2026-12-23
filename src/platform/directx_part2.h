/*
 * DirectDraw, Direct3D and DirectSound layer, second half (D:\prog\micro_sdk\directx.cpp).
 * Addresses are those of the Windows executable. Names are guesses from use unless noted.
 */

#ifndef DIRECTX_PART2_H
#define DIRECTX_PART2_H

#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <dsound.h>

#define TEXTURE_PAGES		256
#define TEXTURE_SIZE		256
#define MAX_MATERIALS		512
#define MAX_SOUND_BUFFERS	540
#define VOLUME_LEVELS		128

/* one display device found at start-up */
typedef struct {
	int			field_0;
	GUID		d3dGuid;
	GUID		*ddGuid;
	char		unknown_18[0x14];
	int			field_2C;			/* 0: z-buffer is created here; 1: linear filtering is not used */
	char		unknown_30[4];
	int			linearFilter;
	char		unknown_38[0xc];
	int			hasZBuffer;
	int			zBufferDepth;
	char		unknown_4C[0x2c];
	int			numModes16;
	SIZE		modes16[3];			/* 16-bit display modes */
	char		unknown_94[4];
} displayDevice_t;

typedef struct {
	int				count;
	int				best;
	int				current;
	displayDevice_t	devices[3];
} deviceList_t;

/* the texture format chosen during enumeration; type is a DDPF_ value */
typedef struct {
	DWORD			type;
	DDSURFACEDESC	desc;
} textureFormat_t;

/* everything that is kept for the texture pages */
typedef struct {
	D3DTEXTUREHANDLE		handles[TEXTURE_PAGES];
	LPDIRECT3DTEXTURE2		textures[TEXTURE_PAGES];
	LPDIRECTDRAWSURFACE3	surfaces[TEXTURE_PAGES];
} textureCache_t;

/* the samples of one entry in the sound file */
typedef struct {
	int		first;
	int		count;
} soundGroup_t;

/* shared: move to common headers */
typedef struct {
	int				field_0;
	unsigned char	*pages[TEXTURE_PAGES];
	char			unknown_404[0xc04];
	RGBQUAD			*palette;
} graphicsData_t;

/* a rectangle of a texture page */
typedef struct {
	unsigned int	flags;
	unsigned char	u;
	unsigned char	v;
	unsigned char	width;
	unsigned char	height;
} sprite_t;
/* end of shared */

extern int						g_depthBias;			/* 0x46cd74 */
extern int						g_470b00;				/* 0x470b00, no stippled alpha when set */
extern int						g_linearFiltering;		/* 0x470b04 */
extern int						g_spriteDepthForced;	/* 0x470b08 */
extern int						g_spriteDepth;			/* 0x470b10 */
extern int						g_inScene;				/* 0x470b18 */
extern int						g_colorKeyOn;			/* 0x470b1c */
extern int						g_blendOn;				/* 0x470b20 */
extern D3DTEXTUREHANDLE			g_currentTexture;		/* 0x470b28 */
extern graphicsData_t			*g_graphics;			/* 0x47bdcc */
extern HWND						g_window;				/* 0x4c6eac */
extern deviceList_t				g_displays;				/* 0x4c6f38 */
extern int						g_4c7250;				/* 0x4c7250, set when the materials are created */
extern int						g_screenWidth;			/* 0x4c7258 */
extern int						g_screenHeight;			/* 0x4c725c */
extern int						g_screenDepth;			/* 0x4c7260 */
extern LPDIRECTDRAWSURFACE		g_primarySurface;		/* 0x4c7264 */
extern LPDIRECTDRAWSURFACE		g_backSurface;			/* 0x4c7268 */
extern int						g_fullScreen;			/* 0x4c726c */
extern textureFormat_t			g_textureFormat;		/* 0x4c7270 */
extern int						g_soundAvailable;		/* 0x4c72e4 */
extern LPDIRECTDRAW				g_directDraw;			/* 0x4c72e8 */
extern LPDIRECTDRAW2			g_directDraw2;			/* 0x4c72ec */
extern LPDIRECT3D2				g_direct3D;				/* 0x4c72f0 */
extern LPDIRECTSOUND			g_directSound;			/* 0x4c72f4 */
extern LPDIRECTDRAWSURFACE		g_zBuffer;				/* 0x4c72f8 */
extern LPDIRECTDRAWPALETTE		g_palette;				/* 0x4c72fc */
extern LPDIRECT3DVIEWPORT2		g_viewport;				/* 0x4c7300 */
extern LPDIRECT3DDEVICE2		g_device;				/* 0x4c7304 */
extern LPDIRECT3DMATERIAL2		g_background;			/* 0x4c7308 */
extern LPDIRECT3DMATERIAL2		g_materials[MAX_MATERIALS];			/* 0x4c730c */
extern D3DMATERIALHANDLE		g_materialHandles[MAX_MATERIALS];	/* 0x4c7b0c */
extern textureCache_t			g_textureCache;						/* 0x4c830c */
extern LPDIRECTDRAWSURFACE3		g_stagingSurface;					/* 0x4c8f0c */
extern LPDIRECTSOUNDBUFFER		g_soundBuffers[MAX_SOUND_BUFFERS];	/* 0x4c8f10 */
extern soundGroup_t				g_soundGroups[256];					/* 0x4c9780 */
extern DWORD					g_palette16[256];					/* 0x4c9f80 */
extern int						g_volumes[VOLUME_LEVELS];			/* 0x4ca3b8 */
extern int						g_hardware3D;						/* 0x4cc7b0 */
extern D3DTLVERTEX				g_polyVerts[4];						/* 0x4cc7b8 */

/* first half of the file: error reports, set-up */
int		sub_43fb60( HRESULT hr, char *file, int line );		/* DirectDraw */
int		sub_440430( HRESULT hr, char *file, int line );		/* DirectSound */
int		sub_440610( HRESULT hr, char *file, int line );		/* Direct3D */
HRESULT CALLBACK sub_441820( LPDDSURFACEDESC desc, LPVOID context );
int		sub_4419b0( void );
int		sub_441dc0( void );

#define DIRECTX_FILE	"D:\\prog\\micro_sdk\\directx.cpp"

#define DD_CHECK( call )	{ HRESULT hr = ( call ); if ( hr != DD_OK ) sub_43fb60( hr, DIRECTX_FILE, __LINE__ ); }
#define DS_CHECK( call )	{ HRESULT hr = ( call ); if ( hr != DS_OK ) sub_440430( hr, DIRECTX_FILE, __LINE__ ); }
#define D3D_CHECK( call )	{ HRESULT hr = ( call ); if ( hr != D3D_OK ) sub_440610( hr, DIRECTX_FILE, __LINE__ ); }

/* other areas */
void	sub_4133e0( char **data, int *size );

int		sub_441f60( void );
int		sub_441fa0( void );
int		sub_441fe0( void );
int		sub_442230( void );
int		sub_442340( int red, int green, int blue );
int		sub_4423d0( void );
int		sub_442720( void );
void	sub_4429f0( int depth );
void	sub_442a20( void );
void	sub_442a50( void );
void	sub_442aa0( void );
int		sub_442ae0( int width, int height );
int		sub_442c10( void );
int		sub_442d60( void );
void	sub_442e50( void );
int		sub_442fa0( int page );
int		sub_443170( int page );
void	sub_443370( void );
int		sub_443440( void );
int		sub_443490( void );
void	sub_443530( void );
void	sub_443cf0( sprite_t *sprite, short x, short y, int doubled, int z, DWORD *colors );
int		sub_443f40( void );
void	sub_444110( void );
void	sub_444190( int arg );

#endif
