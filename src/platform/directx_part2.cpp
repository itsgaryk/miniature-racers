#include <math.h>
#include <string.h>
#include "directx_part2.h"

#line 1506
/* Starts a scene. */
int sub_441f60( void ) {
	D3D_CHECK( g_device->BeginScene() );
	g_inScene = 1;
	return 1;
}

/* Ends the scene, if one was started. */
int sub_441fa0( void ) {
	if ( !g_inScene ) return 0;
	D3D_CHECK( g_device->EndScene() );
	g_inScene = 0;
	return 1;
}


/* Restores lost surfaces, then shows the back buffer. */
int sub_441fe0( void ) {
	LPDIRECTDRAWSURFACE	surface;
	POINT				origin;
	RECT				source, client;
	DDSURFACEDESC		desc;
	int					i;

	if ( g_inScene )
		sub_441fa0();

	if ( g_primarySurface->IsLost() == DDERR_SURFACELOST )
		DD_CHECK( g_primarySurface->Restore() );



	if ( g_backSurface->IsLost() == DDERR_SURFACELOST )
		DD_CHECK( g_backSurface->Restore() );



	if ( g_zBuffer ) {

		if ( g_zBuffer->IsLost() == DDERR_SURFACELOST )
			DD_CHECK( g_zBuffer->Restore() );
	}

	/* the texture pages go through a surface in system memory */
	desc = g_textureFormat.desc;
	desc.dwSize = sizeof( desc );
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
	desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
	desc.dwHeight = TEXTURE_SIZE;
	desc.dwWidth = TEXTURE_SIZE;

	DD_CHECK( g_directDraw2->CreateSurface( &desc, &surface, NULL ) );

	/*
	 * A lost texture is made again from the page in the game's memory: its texture and its surface
	 * are released, then sub_442fa0 creates both and sub_443170 copies the page. The surface that
	 * was created above is not used for it.
	 */




	for ( i = 0; i < TEXTURE_PAGES; i++ ) {
		if ( g_textureCache.surfaces[i] && g_textureCache.surfaces[i]->IsLost() == DDERR_SURFACELOST ) {

			if ( g_textureCache.textures[i] ) {
				g_textureCache.textures[i]->Release();
				g_textureCache.textures[i] = NULL;
			}

			if ( g_textureCache.surfaces[i] ) {
				g_textureCache.surfaces[i]->Release();
				g_textureCache.surfaces[i] = NULL;
			}

			g_textureCache.handles[i] = 0;

			sub_442fa0( i );
			sub_443170( i );
		}
	}

	surface->Release();





	/* In a window the back buffer is copied to the client area, else the two surfaces are swapped. */




	if ( !g_fullScreen ) {

		source.left = 0;
		source.top = 0;
		source.right = g_screenWidth;
		source.bottom = g_screenHeight;


		GetClientRect( g_window, &client );
		origin.x = client.left;
		origin.y = client.top;


		ClientToScreen( g_window, &origin );



		g_directDraw2->WaitForVerticalBlank( DDWAITVB_BLOCKBEGIN, NULL );

		DD_CHECK( g_primarySurface->BltFast( origin.x, origin.y, g_backSurface, &source, DDBLTFAST_WAIT ) );
	} else
		DD_CHECK( g_primarySurface->Flip( NULL, DDFLIP_WAIT ) );

	return 1;
}











/* Clears the back buffer and the z-buffer. */
int sub_442230( void ) {
	D3DRECT			rect;
	DDBLTFX			fx;
	DDSURFACEDESC	desc;
	DWORD			flags;

	if ( !g_viewport )
		return 0;

	flags = D3DCLEAR_TARGET;
	rect.x1 = rect.y1 = 0;
	rect.x2 = g_screenWidth;
	rect.y2 = g_screenHeight;

	if ( g_zBuffer ) {
		desc.dwSize = sizeof( desc );
		memset( &fx, 0, sizeof( fx ) );
		fx.dwSize = sizeof( fx );
		fx.dwFillDepth = ( 1 << g_displays.devices[g_displays.current].zBufferDepth ) - 1;
		if ( g_zBuffer->Lock( NULL, &desc, DDLOCK_WAIT, NULL ) == DD_OK )
			g_zBuffer->Unlock( NULL );
		if ( g_zBuffer->Blt( (LPRECT)&rect, NULL, NULL, DDBLT_DEPTHFILL, &fx ) != DD_OK )
			flags = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
	}

	g_viewport->Clear( 1, &rect, flags );
	return 1;
}










/* Sets the colour that the back buffer is cleared to. */
int sub_442340( int red, int green, int blue ) {
	D3DMATERIAL	material;

	memset( &material, 0, sizeof( material ) );
	material.dwSize = sizeof( material );
	g_background->GetMaterial( &material );
	material.diffuse.r = red * ( 1.0f / 255.0f );
	material.diffuse.g = green * ( 1.0f / 255.0f );
	material.diffuse.b = blue * ( 1.0f / 255.0f );
	material.diffuse.a = 0.0f;
	g_background->SetMaterial( &material );
	return 1;
}










/* Creates the z-buffer, the Direct3D device, the viewport and the background material. */
int sub_4423d0( void ) {
	D3DMATERIALHANDLE	handle;
	D3DVIEWPORT2		viewport;
	D3DMATERIAL			material;

	if ( g_displays.devices[g_displays.current].field_2C == 0 ) {
		if ( g_displays.devices[g_displays.current].hasZBuffer ) {
			DDSURFACEDESC	desc;

			desc.dwSize = sizeof( desc );
			desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_ZBUFFERBITDEPTH;
			desc.dwWidth = g_screenWidth;
			desc.dwHeight = g_screenHeight;
			desc.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | DDSCAPS_VIDEOMEMORY;
			desc.dwZBufferBitDepth = g_displays.devices[g_displays.current].zBufferDepth;
			DD_CHECK( g_directDraw2->CreateSurface( &desc, &g_zBuffer, NULL ) );


			/* the device finds it there */
			DD_CHECK( g_backSurface->AddAttachedSurface( g_zBuffer ) );
		}
	} else {
		g_zBuffer = NULL;
	}



	D3D_CHECK( g_direct3D->CreateDevice( g_displays.devices[g_displays.current].d3dGuid, g_backSurface, &g_device ) );



	g_textureFormat.type = 0;
	D3D_CHECK( g_device->EnumTextureFormats( sub_441820, &g_textureFormat ) );

	if ( g_textureFormat.type == 0 )
		return 0;

	if ( g_displays.devices[g_displays.current].field_2C == 1 )
		g_displays.devices[g_displays.current].linearFilter = 0;









	D3D_CHECK( g_direct3D->CreateViewport( &g_viewport, NULL ) );



	D3D_CHECK( g_device->AddViewport( g_viewport ) );

	memset( &viewport, 0, sizeof( viewport ) );
	viewport.dwSize = sizeof( viewport );
	viewport.dwX = viewport.dwY = 0;
	viewport.dwWidth = g_screenWidth;
	viewport.dwHeight = g_screenHeight;
	viewport.dvClipX = -1.0f;
	viewport.dvClipWidth = 2.0f;
	viewport.dvClipHeight = (float)g_screenHeight / (float)g_screenWidth * 2.0f;
	viewport.dvClipY = viewport.dvClipHeight * 0.5f;
	viewport.dvMinZ = 0.0f;
	viewport.dvMaxZ = 1.0f;




	D3D_CHECK( g_viewport->SetViewport2( &viewport ) );


	D3D_CHECK( g_device->SetCurrentViewport( g_viewport ) );

	if ( g_zBuffer )
		DD_CHECK( g_viewport->SetBackgroundDepth( g_zBuffer ) );

	D3D_CHECK( g_direct3D->CreateMaterial( &g_background, NULL ) );
	memset( &material, 0, sizeof( material ) );
	material.dwSize = sizeof( material );
	material.dwRampSize = 1;
	g_background->SetMaterial( &material );
	g_background->GetHandle( g_device, &handle );
	g_viewport->SetBackground( handle );
	return 1;
}








/* Sets the render states that the game starts with. */
int sub_442720( void ) {
	D3D_CHECK( g_device->BeginScene() );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_TEXTUREPERSPECTIVE, TRUE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_ZENABLE, TRUE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_ZWRITEENABLE, TRUE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST ) );

	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMAPBLEND, D3DTBLEND_MODULATEALPHA ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_FILLMODE, D3DFILL_SOLID ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_DITHERENABLE, TRUE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_SPECULARENABLE, TRUE ) );

	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_COLORKEYENABLE, FALSE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_ANTIALIAS, D3DANTIALIAS_NONE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_FOGENABLE, FALSE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_FOGCOLOR, 0 ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, FALSE ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA ) );
	D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA ) );
	D3D_CHECK( g_device->EndScene() );
	return 1;
}




/* Draws sprites at a fixed depth and without the depth test, until sub_442a20. */
void sub_4429f0( int depth ) {
	if ( g_hardware3D ) {
		g_device->SetRenderState( D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS );
		g_spriteDepthForced = 1;
		g_spriteDepth = depth;
	}
}



/* Undoes sub_4429f0. */
void sub_442a20( void ) {
	if ( g_hardware3D ) {
		g_device->SetRenderState( D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL );
		g_spriteDepthForced = 0;
	}
}



/* Turns linear filtering on, if the device is up to it. */
void sub_442a50( void ) {
	if ( g_hardware3D && g_displays.devices[g_displays.current].linearFilter ) {
		g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_LINEAR );
		g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_LINEAR );
		g_linearFiltering = 1;
	}
}



/* Turns linear filtering off. */
void sub_442aa0( void ) {
	if ( g_hardware3D ) {
		g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMAG, D3DFILTER_NEAREST );
		g_device->SetRenderState( D3DRENDERSTATE_TEXTUREMIN, D3DFILTER_NEAREST );
		g_linearFiltering = 0;
	}
}



/* Changes the display mode. A 3D device always uses its first 16-bit mode. */
int sub_442ae0( int width, int height ) {
	sub_4419b0();

	if ( g_hardware3D ) {
		if ( width != 640 && height != 480 )
			return 0;

		g_screenWidth = g_displays.devices[g_displays.current].modes16[0].cx;
		g_screenHeight = g_displays.devices[g_displays.current].modes16[0].cy;
		g_screenDepth = 16;
		if ( g_fullScreen )
			DD_CHECK( g_directDraw2->SetDisplayMode( g_screenWidth, g_screenHeight, g_screenDepth, 0, 0 ) );

		sub_441dc0();
		sub_4423d0();
		sub_442720();
	} else {
		if ( width != 640 && height != 480 && width != 320 && height != 240 )
			return 0;








		g_screenWidth = width;
		g_screenHeight = height;
		g_screenDepth = 8;
		if ( g_fullScreen )
			DD_CHECK( g_directDraw2->SetDisplayMode( g_screenWidth, g_screenHeight, g_screenDepth, 0, 0 ) );

		sub_441dc0();
	}

	return 1;
}






/* Hands the game palette to the screen or to the textures. */
int sub_442c10( void ) {
	PALETTEENTRY	entries[256];
	int				i;

	sub_443370();
	for ( i = 0; i < 256; i++ ) {
		entries[i].peRed = g_graphics->palette[i].rgbRed;
		entries[i].peGreen = g_graphics->palette[i].rgbGreen;
		entries[i].peBlue = g_graphics->palette[i].rgbBlue;
		entries[i].peFlags = 0;
	}

	if ( !g_hardware3D ) {
		if ( g_palette ) {
			g_palette->Release();
			g_palette = NULL;
		}
		DD_CHECK( g_directDraw2->CreatePalette( DDPCAPS_8BIT | DDPCAPS_INITIALIZE, entries, &g_palette, NULL ) );
		g_primarySurface->SetPalette( g_palette );
		g_backSurface->SetPalette( g_palette );


	} else {



		if ( g_textureFormat.type == DDPF_PALETTEINDEXED8 ) {

			DD_CHECK( g_palette->SetEntries( 0, 0, 256, entries ) );


			for ( i = 0; i < TEXTURE_PAGES; i++ ) {
				if ( g_textureCache.textures[i] )
					DD_CHECK( g_textureCache.textures[i]->PaletteChanged( 0, 256 ) );
			}
		}
	}

	return 1;
}





/* Creates the one material that the polygons are drawn with. */
int sub_442d60( void ) {
	D3DMATERIAL	material;
	int			i;

	g_4c7250 = 1;
	for ( i = 0; i < MAX_MATERIALS; i++ ) {
		if ( g_materials[i] ) {
			g_materials[i]->Release();
			g_materials[i] = NULL;
		}
	}

	memset( &material, 0, sizeof( material ) );
	material.dwSize = sizeof( material );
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
	g_direct3D->CreateMaterial( &g_materials[0], NULL );
	g_materials[0]->SetMaterial( &material );
	g_materials[0]->GetHandle( g_device, &g_materialHandles[0] );
	g_device->SetLightState( D3DLIGHTSTATE_MATERIAL, g_materialHandles[0] );
	return 1;
}





/* Creates the texture palette and the surface in system memory that pages are loaded into. */
void sub_442e50( void ) {
	LPDIRECTDRAWSURFACE	surface;
	DDSURFACEDESC		desc;
	PALETTEENTRY		entries[256];
	int					i;

	if ( g_textureFormat.type == DDPF_PALETTEINDEXED8 ) {
		memset( entries, 0, sizeof( entries ) );
		for ( i = 0; i < 256; i++ ) {
			entries[i].peRed = g_graphics->palette[i].rgbRed;
			entries[i].peGreen = g_graphics->palette[i].rgbGreen;
			entries[i].peBlue = g_graphics->palette[i].rgbBlue;
		}
		if ( g_palette ) {
			g_palette->Release();
			g_palette = NULL;
		}
		DD_CHECK( g_directDraw->CreatePalette( DDPCAPS_8BIT | DDPCAPS_ALLOW256 | DDPCAPS_INITIALIZE, entries, &g_palette, NULL ) );
	}

	desc = g_textureFormat.desc;
	desc.dwSize = sizeof( desc );
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
	desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_SYSTEMMEMORY;
	desc.dwHeight = TEXTURE_SIZE;
	desc.dwWidth = TEXTURE_SIZE;



	DD_CHECK( g_directDraw2->CreateSurface( &desc, &surface, NULL ) );
	DD_CHECK( surface->QueryInterface( IID_IDirectDrawSurface3, (LPVOID *)&g_stagingSurface ) );
	surface->Release();
}

/* Creates the texture of one page in video memory. */
int sub_442fa0( int page ) {
	LPDIRECTDRAWSURFACE	surface;
	LPDIRECT3DTEXTURE2	staging;
	DDCOLORKEY			colorKey;
	DDSURFACEDESC		desc;
	DD_CHECK( g_stagingSurface->QueryInterface( IID_IDirect3DTexture2, (LPVOID *)&staging ) );

	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	DD_CHECK( g_stagingSurface->GetSurfaceDesc( &desc ) );

	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
	desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_ALLOCONLOAD;

	DD_CHECK( g_directDraw2->CreateSurface( &desc, &surface, NULL ) );
	DD_CHECK( surface->QueryInterface( IID_IDirectDrawSurface3, (LPVOID *)&g_textureCache.surfaces[page] ) );

	if ( g_textureFormat.type == DDPF_PALETTEINDEXED8 ) {
		/* colour 0 is transparent */
		memset( &colorKey, 0, sizeof( colorKey ) );

		DD_CHECK( g_textureCache.surfaces[page]->SetColorKey( DDCKEY_SRCBLT, &colorKey ) );
		DD_CHECK( g_textureCache.surfaces[page]->SetPalette( g_palette ) );
	}

	DD_CHECK( g_textureCache.surfaces[page]->QueryInterface( IID_IDirect3DTexture2, (LPVOID *)&g_textureCache.textures[page] ) );




	if ( g_textureCache.textures[page]->Load( staging ) == D3D_OK ) {

		DD_CHECK( g_textureCache.textures[page]->GetHandle( g_device, &g_textureCache.handles[page] ) );
	}

	staging->Release();
	surface->Release();
	return 1;
}

/* Copies one page of the game's textures to its texture. */
int sub_443170( int page ) {
	int					y, x;
	unsigned char		*src;
	unsigned char		*dest;
	unsigned short		*dest16;
	LPDIRECT3DTEXTURE2	staging;
	DDSURFACEDESC		desc;

	if ( !g_textureCache.surfaces[page] ) return 0;

	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	DD_CHECK( g_stagingSurface->Lock( NULL, &desc, 0, NULL ) );

	if ( g_textureFormat.type == DDPF_PALETTEINDEXED8 ) {
		/* the pages already have the right format */
		for ( y = 0; y < TEXTURE_SIZE; y++ ) {
			dest = (unsigned char *)desc.lpSurface + y * desc.lPitch;
			src = g_graphics->pages[page] + y * TEXTURE_SIZE;

			for ( x = 0; x < TEXTURE_SIZE; x++ )
				*dest++ = *src++;
		}
	} else if ( g_textureFormat.type == DDPF_RGB ) {
		/* 5 bits for each colour */
		for ( y = 0; y < TEXTURE_SIZE; y++ ) {
			dest16 = (unsigned short *)( (unsigned char *)desc.lpSurface + y * desc.lPitch );
			src = g_graphics->pages[page] + y * TEXTURE_SIZE;

			for ( x = 0; x < TEXTURE_SIZE; x++ )
				*dest16++ = (unsigned short)g_palette16[*src++];
		}
	} else {
		/* 4 bits for each colour. Only the contents of g_palette16 differ from the case above. */
		for ( y = 0; y < TEXTURE_SIZE; y++ ) {
			dest16 = (unsigned short *)( (unsigned char *)desc.lpSurface + y * desc.lPitch );
			src = g_graphics->pages[page] + y * TEXTURE_SIZE;

			for ( x = 0; x < TEXTURE_SIZE; x++ )
				*dest16++ = (unsigned short)g_palette16[*src++];
		}
	}








	DD_CHECK( g_stagingSurface->Unlock( &desc ) );

	if ( g_textureFormat.type == DDPF_PALETTEINDEXED8 )
		DD_CHECK( g_textureCache.surfaces[page]->SetPalette( g_palette ) );

	DD_CHECK( g_stagingSurface->QueryInterface( IID_IDirect3DTexture2, (LPVOID *)&staging ) );
	g_textureCache.textures[page]->Load( staging );
	staging->Release();
	return 1;
}



















/* Converts the game palette to the 16-bit texture format. Colour 0 is transparent. */
void sub_443370( void ) {
	int	i;
	int	red, green, blue;

	if ( g_textureFormat.type == DDPF_RGB ) {
		g_palette16[0] = 0;
		for ( i = 1; i < 256; i++ ) {
			red = g_graphics->palette[i].rgbRed & 0xf8;
			green = g_graphics->palette[i].rgbGreen & 0xf8;
			blue = g_graphics->palette[i].rgbBlue >> 3;
			g_palette16[i] = 0x8000 | ( red << 7 ) | ( green << 2 ) | blue;
		}
	} else if ( g_textureFormat.type == DDPF_ALPHAPIXELS ) {
		g_palette16[0] = 0;
		for ( i = 1; i < 256; i++ ) {
			red = g_graphics->palette[i].rgbRed & 0xf0;
			green = g_graphics->palette[i].rgbGreen & 0xf0;
			blue = g_graphics->palette[i].rgbBlue >> 4;
			g_palette16[i] = 0xf000 | ( red << 4 ) | green | blue;
		}
	}
}


















/* Frees all textures. */
int sub_443440( void ) {
	int	i;

	for ( i = 0; i < TEXTURE_PAGES; i++ ) {
		if ( g_textureCache.textures[i] ) {
			g_textureCache.textures[i]->Release();
			g_textureCache.textures[i] = NULL;
		}
		if ( g_textureCache.surfaces[i] ) {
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
int sub_443490( void ) {
	int	count;
	int	page;
	int	i;

	if ( !g_stagingSurface )
		sub_442e50();

	count = 0;
	sub_443370();
	for ( page = SHARED_PAGES; page < SHARED_PAGES + 3; page++ ) {
		if ( g_graphics->pages[page] ) {
			if ( !g_textureCache.surfaces[page] ) {
				sub_442fa0( page );
				sub_443170( page );
				count++;
			} else {
				sub_443170( page );
				count++;
			}
		}
	}

	for ( i = 0; i < TRACK_PAGES; i++ ) {
		if ( g_graphics->pages[i] ) {
			if ( !g_textureCache.surfaces[i] ) {
				sub_442fa0( i );
				sub_443170( i );
			} else {
				sub_443170( i );
			}
		}
	}

	return 1;
}


















/* Loads the pages 128 and 129 again. */
void sub_443530( void ) {
	int	i;

	if ( !g_stagingSurface )
		sub_442e50();

	for ( i = SHARED_PAGES; i < SHARED_PAGES + 2; i++ ) {
		if ( g_graphics->pages[i] ) {
			if ( !g_textureCache.surfaces[i] ) {
				sub_442fa0( i );
				sub_443170( i );
			} else {
				sub_443170( i );
			}
		}
	}
}

struct screenPoint_t {
	short			x;
	short			y;
	int				z;
};

struct polyVertex_t {
	unsigned short	point;			/* index into the points passed with the polygon */
	unsigned short	flags;			/* POLY_ flags, only used in the first vertex */
	unsigned int	u;				/* 8.16 fixed point */
	unsigned int	v;
};

struct poly_t {
	short			field_0;
	unsigned short	numVerts;
	polyVertex_t	verts[7];
};

#define POLY_PAGE_MASK		0x00ff	/* texture page, or palette index when not textured */
#define POLY_BLEND			0x0600
#define POLY_COLORKEY		0x4000
#define POLY_TEXTURED		0x8000


















/*
 * Draws a triangle or a quad. colors holds a colour and a specular colour for each vertex if the
 * polygon is textured, else only a colour. It may be NULL.
 */
void sub_443590( poly_t *poly, screenPoint_t *points, DWORD *colors ) {
	if ( poly->numVerts == 4 ) {
		if ( points[poly->verts[0].point].z > 500 && points[poly->verts[1].point].z > 500
			&& points[poly->verts[2].point].z > 500 && points[poly->verts[3].point].z > 500 ) {
			g_polyVerts[0].rhw = (float)( 1.0 / ( (float)points[poly->verts[0].point].z + (float)g_depthBias ) );
			g_polyVerts[1].rhw = (float)( 1.0 / ( (float)points[poly->verts[1].point].z + (float)g_depthBias ) );
			g_polyVerts[2].rhw = (float)( 1.0 / ( (float)points[poly->verts[2].point].z + (float)g_depthBias ) );
			g_polyVerts[3].rhw = (float)( 1.0 / ( (float)points[poly->verts[3].point].z + (float)g_depthBias ) );
		} else {
			g_polyVerts[0].rhw = (float)( 1.0 / ( (float)points[poly->verts[0].point].z + 500.0 ) );
			g_polyVerts[1].rhw = (float)( 1.0 / ( (float)points[poly->verts[1].point].z + 500.0 ) );
			g_polyVerts[2].rhw = (float)( 1.0 / ( (float)points[poly->verts[2].point].z + 500.0 ) );
			g_polyVerts[3].rhw = (float)( 1.0 / ( (float)points[poly->verts[3].point].z + 500.0 ) );
		}
	} else {
		if ( points[poly->verts[0].point].z > 500 && points[poly->verts[1].point].z > 500
			&& points[poly->verts[2].point].z > 500 ) {
			g_polyVerts[0].rhw = (float)( 1.0 / ( (float)points[poly->verts[0].point].z + (float)g_depthBias ) );
			g_polyVerts[1].rhw = (float)( 1.0 / ( (float)points[poly->verts[1].point].z + (float)g_depthBias ) );
			g_polyVerts[2].rhw = (float)( 1.0 / ( (float)points[poly->verts[2].point].z + (float)g_depthBias ) );
		} else {
			g_polyVerts[0].rhw = (float)( 1.0 / ( (float)points[poly->verts[0].point].z + 500.0 ) );
			g_polyVerts[1].rhw = (float)( 1.0 / ( (float)points[poly->verts[1].point].z + 500.0 ) );
			g_polyVerts[2].rhw = (float)( 1.0 / ( (float)points[poly->verts[2].point].z + 500.0 ) );
		}
	}

	g_polyVerts[0].sx = (float)points[poly->verts[0].point].x;
	g_polyVerts[0].sy = (float)points[poly->verts[0].point].y;
	g_polyVerts[0].sz = ( points[poly->verts[0].point].z + g_depthBias ) * ( 1.0f / 65536.0f );
	g_polyVerts[0].tu = poly->verts[0].u * ( 1.0f / 16777216.0f );
	g_polyVerts[0].tv = poly->verts[0].v * ( 1.0f / 16777216.0f );

	g_polyVerts[1].sx = (float)points[poly->verts[1].point].x;
	g_polyVerts[1].sy = (float)points[poly->verts[1].point].y;
	g_polyVerts[1].sz = ( points[poly->verts[1].point].z + g_depthBias ) * ( 1.0f / 65536.0f );
	g_polyVerts[1].tu = poly->verts[1].u * ( 1.0f / 16777216.0f );
	g_polyVerts[1].tv = poly->verts[1].v * ( 1.0f / 16777216.0f );

	g_polyVerts[2].sx = (float)points[poly->verts[2].point].x;
	g_polyVerts[2].sy = (float)points[poly->verts[2].point].y;
	g_polyVerts[2].sz = ( points[poly->verts[2].point].z + g_depthBias ) * ( 1.0f / 65536.0f );
	g_polyVerts[2].tu = poly->verts[2].u * ( 1.0f / 16777216.0f );
	g_polyVerts[2].tv = poly->verts[2].v * ( 1.0f / 16777216.0f );

	if ( poly->numVerts == 4 ) {
		g_polyVerts[3].sx = (float)points[poly->verts[3].point].x;
		g_polyVerts[3].sy = (float)points[poly->verts[3].point].y;
		g_polyVerts[3].sz = ( points[poly->verts[3].point].z + g_depthBias ) * ( 1.0f / 65536.0f );
		g_polyVerts[3].tu = poly->verts[3].u * ( 1.0f / 16777216.0f );
		g_polyVerts[3].tv = poly->verts[3].v * ( 1.0f / 16777216.0f );
	}

	if ( poly->verts[0].flags & POLY_TEXTURED ) {
		if ( g_currentTexture != g_textureCache.handles[poly->verts[0].flags & POLY_PAGE_MASK] ) {
			g_currentTexture = g_textureCache.handles[poly->verts[0].flags & POLY_PAGE_MASK];
			DD_CHECK( g_device->SetRenderState( D3DRENDERSTATE_TEXTUREHANDLE, g_textureCache.handles[poly->verts[0].flags & POLY_PAGE_MASK] ) );
		}

		/* a colour and a specular colour for each vertex */
		if ( colors ) {
			g_polyVerts[0].color = colors[0];
			g_polyVerts[0].specular = colors[1];
			g_polyVerts[1].color = colors[2];
			g_polyVerts[1].specular = colors[3];
			g_polyVerts[2].color = colors[4];
			g_polyVerts[2].specular = colors[5];
			g_polyVerts[3].color = colors[6];
			g_polyVerts[3].specular = colors[7];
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
		if ( g_currentTexture ) {
			g_currentTexture = 0;
			if ( g_device->SetRenderState( D3DRENDERSTATE_TEXTUREHANDLE, 0 ) != D3D_OK )
				return;
		}


		/* a colour for each vertex, or one from the palette */
		if ( colors ) {
			g_polyVerts[0].color = colors[0];
			g_polyVerts[1].color = colors[1];
			g_polyVerts[2].color = colors[2];
			g_polyVerts[3].color = colors[3];
			g_polyVerts[0].specular = 0;
			g_polyVerts[1].specular = 0;
			g_polyVerts[2].specular = 0;
			g_polyVerts[3].specular = 0;
		} else {
			g_polyVerts[3].color = g_polyVerts[2].color = g_polyVerts[1].color = g_polyVerts[0].color =
				*(DWORD *)&g_graphics->palette[poly->verts[0].flags & POLY_PAGE_MASK] | 0xff000000;
		}
	}

	/*
	 * With 8-bit textures colour 0 is keyed out, the other formats need blending for that.
	 */
	if ( g_textureFormat.type == DDPF_PALETTEINDEXED8 ) {
		if ( poly->verts[0].flags & POLY_COLORKEY ) {
			if ( !g_colorKeyOn ) {
				D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_COLORKEYENABLE, TRUE ) );
				g_colorKeyOn = 1;
			}
		} else {
			if ( g_colorKeyOn == 1 ) {

				D3D_CHECK( g_device->SetRenderState( D3DRENDERSTATE_COLORKEYENABLE, FALSE ) );
				g_colorKeyOn = 0;
			}
		}

		if ( poly->verts[0].flags & POLY_BLEND ) {
			if ( !g_blendOn ) {
				g_device->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE );
				if ( !g_470b00 )
					g_device->SetRenderState( D3DRENDERSTATE_STIPPLEDALPHA, TRUE );
				g_blendOn = 1;
			}
		} else {
			if ( g_blendOn == 1 ) {
				g_device->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, FALSE );
				if ( !g_470b00 )
					g_device->SetRenderState( D3DRENDERSTATE_STIPPLEDALPHA, FALSE );
				g_blendOn = 0;
			}
		}
	} else {
		if ( poly->verts[0].flags & ( POLY_COLORKEY | POLY_BLEND ) ) {
			if ( !g_colorKeyOn ) {
				g_device->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, TRUE );
				if ( !g_470b00 )
					g_device->SetRenderState( D3DRENDERSTATE_STIPPLEDALPHA, TRUE );
				g_colorKeyOn = 1;
			}
		} else {
			if ( g_colorKeyOn == 1 ) {
				g_device->SetRenderState( D3DRENDERSTATE_ALPHABLENDENABLE, FALSE );
				if ( !g_470b00 )
					g_device->SetRenderState( D3DRENDERSTATE_STIPPLEDALPHA, FALSE );
				g_colorKeyOn = 0;
			}
		}
	}

	g_device->DrawPrimitive( D3DPT_TRIANGLEFAN, D3DVT_TLVERTEX, g_polyVerts, poly->numVerts, 0 );
}






































/* Draws a sprite as a quad. doubled is set when the screen has twice the resolution of the coordinates. */
void sub_443cf0( sprite_t *sprite, short x, short y, int doubled, int z, DWORD *colors ) {
	screenPoint_t	points[4];
	poly_t			poly;
	int				depth;

	if ( g_spriteDepthForced )
		depth = g_spriteDepth;
	else
		depth = z + 700;

	if ( !doubled ) {
		points[0].x = x;
		points[0].y = y;
		points[0].z = depth;
		points[1].x = x + sprite->width;
		points[1].y = y;
		points[1].z = depth;
		points[2].x = x + sprite->width;
		points[2].y = y + sprite->height;
		points[2].z = depth;
		points[3].x = x;
		points[3].y = y + sprite->height;
		points[3].z = depth;
	} else {
		points[0].x = x * 2;
		points[0].y = y * 2;
		points[0].z = depth;
		points[1].x = ( x + sprite->width ) * 2;
		points[1].y = y * 2;
		points[1].z = depth;
		points[2].x = ( x + sprite->width ) * 2;
		points[2].y = ( y + sprite->height ) * 2;
		points[2].z = depth;
		points[3].x = x * 2;
		points[3].y = ( y + sprite->height ) * 2;
		points[3].z = depth;
	}

	poly.numVerts = 4;
	poly.verts[0].flags = ( ( sprite->flags >> 2 ) & POLY_COLORKEY ) | sprite->flags;
	poly.verts[0].point = 0;
	poly.verts[1].point = 1;
	poly.verts[2].point = 2;
	poly.verts[3].point = 3;
	poly.verts[4].point = 0;

	if ( g_linearFiltering == 1 ) {
		poly.verts[0].u = ( sprite->u << 16 ) + 0x8000;
		poly.verts[0].v = ( sprite->v << 16 ) + 0x8000;
		poly.verts[1].u = ( ( sprite->u + sprite->width ) << 16 ) - 0x18000;
		poly.verts[1].v = ( sprite->v << 16 ) + 0x8000;
		poly.verts[2].u = ( ( sprite->u + sprite->width ) << 16 ) - 0x18000;
		poly.verts[2].v = ( ( sprite->v + sprite->height ) << 16 ) - 0x18000;
		poly.verts[3].u = ( sprite->u + 1 ) << 16;
		poly.verts[3].v = ( ( sprite->v + sprite->height ) << 16 ) - 0x18000;
		poly.verts[4].u = ( sprite->u << 16 ) + 0x8000;
		poly.verts[4].v = ( sprite->v << 16 ) + 0x8000;
	} else {
		poly.verts[0].u = sprite->u << 16;
		poly.verts[0].v = sprite->v << 16;
		poly.verts[1].u = ( sprite->u + sprite->width - 1 ) << 16;
		poly.verts[1].v = sprite->v << 16;
		poly.verts[2].u = ( sprite->u + sprite->width - 1 ) << 16;
		poly.verts[2].v = ( sprite->v + sprite->height - 1 ) << 16;
		poly.verts[3].u = ( sprite->u << 16 ) + 0x8000;
		poly.verts[3].v = ( sprite->v + sprite->height - 1 ) << 16;
		poly.verts[4].u = sprite->u << 16;
		poly.verts[4].v = sprite->v << 16;
	}

	poly.verts[1].u += 0x10000;
	poly.verts[2].u += 0x10000;
	poly.verts[2].v += 0x10000;
	poly.verts[3].v += 0x10000;

	sub_443590( &poly, points, colors );
}






































/* Starts DirectSound. */
int sub_443f40( void ) {
	g_soundAvailable = DirectSoundCreate( NULL, &g_directSound, NULL ) == DS_OK;
	if ( g_soundAvailable ) {
		DS_CHECK( g_directSound->SetCooperativeLevel( g_window, DSSCL_EXCLUSIVE ) );
		memset( g_soundBuffers, 0, sizeof( g_soundBuffers ) );
	} else {
		g_directSound = NULL;
	}

	return 1;
}

















/* Creates a sound buffer and fills it. The last argument is not used. */
int sub_443fb0( int slot, void *samples, int size, int rate, int bits, int blockAlign, int stereo, int unused ) {
	PCMWAVEFORMAT	format;
	DSBUFFERDESC	desc;
	LPVOID			data1, data2;
	DWORD			size1, size2;

	memset( &format, 0, sizeof( format ) );
	format.wf.wFormatTag = WAVE_FORMAT_PCM;
	format.wf.nChannels = stereo ? 2 : 1;
	format.wf.nSamplesPerSec = rate;
	format.wf.nBlockAlign = blockAlign;
	format.wf.nAvgBytesPerSec = format.wf.nSamplesPerSec * format.wf.nBlockAlign;
	format.wBitsPerSample = bits;

	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	desc.dwFlags = DSBCAPS_LOCSOFTWARE | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLVOLUME;
	desc.dwBufferBytes = size;
	desc.lpwfxFormat = (LPWAVEFORMATEX)&format;
	DS_CHECK( g_directSound->CreateSoundBuffer( &desc, &g_soundBuffers[slot], NULL ) );

	if ( g_soundBuffers[slot]->Lock( 0, size, &data1, &size1, &data2, &size2, DSBLOCK_ENTIREBUFFER ) != DS_OK )
		return 0;
	if ( size1 )
		memcpy( data1, samples, size1 );
	if ( size2 )
		memcpy( data2, (char *)samples + size1, size2 );
	return g_soundBuffers[slot]->Unlock( data1, size1, data2, size2 ) == DS_OK;
}





































/* Stops all sounds. */
void sub_444110( void ) {
	DWORD	status;
	int		i;

	if ( g_soundAvailable ) {
		for ( i = 0; i < MAX_SOUND_BUFFERS; i++ ) {
			if ( g_soundBuffers[i] ) {
				DS_CHECK( g_soundBuffers[i]->GetStatus( &status ) );



				if ( ( status & DSBSTATUS_PLAYING ) == DSBSTATUS_PLAYING )
					DS_CHECK( g_soundBuffers[i]->Stop() );
			}
		}
	}
}

#define SOUND_CHUNK_DUPLICATE	'LPUD'	/* "DUPL": how many can play at once, for the samples after it */
#define SOUND_CHUNK_SAMPLE		'PMAS'	/* "SAMP" */

/* what follows the id of a sample chunk */
typedef struct {
	int		size;				/* from field_4 on; 0 if there is no sound */
	int		field_4;
	int		bits;
	int		blockAlign;
	int		stereo;
	char	samples[1];
} sampleChunk_t;

#define SAMPLE_HEADER_SIZE	20

/* Makes the sound buffers from the loaded sound file. */
void sub_444190( int arg ) {
	char			*data;
	char			*p;
	sampleChunk_t	*chunk;
	int				size;
	int				copies;
	int				slot;
	int				group;
	int				id;
	int				i;
	double			scale;

	slot = 0;
	copies = 1;
	if ( g_soundAvailable ) {
		sub_444110();

		scale = 10000.0 / log10( 128.0 );
		for ( i = 1; i < VOLUME_LEVELS + 1; i++ )
			g_volumes[i - 1] = (int)( log10( i ) * scale ) - 10000;

		for ( i = 0; i < 500; i++ ) {
			if ( g_soundBuffers[i] ) {
				g_soundBuffers[i]->Release();
				g_soundBuffers[i] = NULL;
			}
		}

		sub_4133e0( &data, &size );
		memset( g_soundGroups, 0, sizeof( g_soundGroups ) );
		if ( data ) {
			p = data;
			group = 0;
			while ( p - data < size ) {
				id = *(int *)p;
				p += sizeof( int );
				switch ( id ) {
				case SOUND_CHUNK_DUPLICATE:
					copies = *(int *)p;
					p += sizeof( int );
					break;
				case SOUND_CHUNK_SAMPLE:
					chunk = (sampleChunk_t *)p;
					if ( chunk->size ) {
						g_soundGroups[group].first = slot;
						g_soundGroups[group].count = copies;
						sub_443fb0( slot, chunk->samples, chunk->size - SAMPLE_HEADER_SIZE, 22050, chunk->bits, chunk->blockAlign, chunk->stereo, arg );
						for ( i = 1; i < copies; i++ )
							g_directSound->DuplicateSoundBuffer( g_soundBuffers[slot], &g_soundBuffers[slot + i] );
						slot += copies;
					}
					group++;
					p += chunk->size + sizeof( int );
					break;
				default:
					return;
				}
			}
		}
	}
}
