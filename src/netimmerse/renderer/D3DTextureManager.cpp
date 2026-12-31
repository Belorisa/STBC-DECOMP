// D3DTextureManager.cpp -- the abstract texture manager

#include "NiRTLib.h"
// first: MaskToValues (0x7D77F0) stands ahead of every registration
#include "NiDDPixelDesc.h"
// next: its NiRender.h registers NiAccumulator (0x7D7850) before
// NiRawImageData (0x7D7860), as retail's .CRT$XCU table lists them
#include "NiDirect3D.h"
#include "D3DTextureManager.h"
#include "NiD3DTextureManager.h"
#include "NiDDImage.h"

#include <assert.h>
#include <string.h>

// Static objects' construction and exit-time destruction.
// FUNCTION: STBC 0x007d3290 _$E172
// FUNCTION: STBC 0x007d32e0 _$E169
// FUNCTION: STBC 0x007d3370 _$E177
// FUNCTION: STBC 0x007d33c0 _$E175
// FUNCTION: STBC 0x007d3450 _$E180

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007d7a70 _$E187
// FUNCTION: STBC 0x007d7790 _$E36
// FUNCTION: STBC 0x007d77b0 _$E34
// FUNCTION: STBC 0x007d77c0 _$E42
// FUNCTION: STBC 0x007d77e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007d7840 _$E76
// FUNCTION: STBC 0x007d7850 _$E80
// FUNCTION: STBC 0x007d7860 _$E91
// FUNCTION: STBC 0x007d7870 _$E105
// FUNCTION: STBC 0x007d7a90 _$E125
// FUNCTION: STBC 0x007d7aa0 _$E129
// FUNCTION: STBC 0x007d7ab0 _$E133
// FUNCTION: STBC 0x007d7ac0 _$E137
// FUNCTION: STBC 0x007d7ad0 _$E143
// FUNCTION: STBC 0x007d7ae0 _$E148
// FUNCTION: STBC 0x007d7af0 _$E157

// The hardware map is built first: its initialiser (0x7D3290) and its
// destructor's guard bit come before the software map's. The list is built
// last, as in retail's .CRT$XCU table, and its AddHead (0x7D78E0) stands
// behind the maps' copies (0x7D7880-0x7D78D0).
// DATA: STBC 0x9A1408 ?hwManagers@D3DTextureManager@@2V?$NiTMap@PAUIDirectDraw7@@PAVD3DTextureManager@@@@A
NiTMap<IDirectDraw7 *, D3DTextureManager *> D3DTextureManager::hwManagers;

// DATA: STBC 0x9A13F0 ?swManagers@D3DTextureManager@@2V?$NiTMap@PAUIDirectDraw7@@PAVD3DTextureManager@@@@A
NiTMap<IDirectDraw7 *, D3DTextureManager *> D3DTextureManager::swManagers;

// DATA: STBC 0x9A1400 ?managerList@D3DTextureManager@@2V?$NiTSimpleList@PAVD3DTextureManager@@@@A
NiTextureManagerList D3DTextureManager::managerList;

// The EnumTextureFormats callbacks for each kind of format, file-local in DamageTool.exe's symbol table: each stops
// at the first format of its kind, giving a copy of it to the NiD3DTextureFormatSearch.
static HRESULT CALLBACK FindRGB555TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );
static HRESULT CALLBACK FindRGB565TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );
static HRESULT CALLBACK FindRGB888TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );
static HRESULT CALLBACK FindRGBA5551TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );
static HRESULT CALLBACK FindRGBA4444TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );
static HRESULT CALLBACK FindRGBA8888TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );
static HRESULT CALLBACK Find8BitTextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context );

/*
================
GetSizeShift

Log2 of the bytes of a pixel. A function of this file in the debug
NetImmerse 3.1 (AnimOnly.exe 0x52E8D5; name invented).
================
*/
static unsigned int GetSizeShift( unsigned int bitsPerPixel ) {
	switch ( bitsPerPixel ) {
	case 8:
		return 0;
	case 16:
		return 1;
	case 24:
	case 32:
		return 2;
	}
	return 2;
}

/*
================
QUERY_TEXTURE_FORMAT

Asks the device for its format of one kind; when it has one, keeps and
registers it, records log2 of its bytes per pixel and sets found. Jumps to
failed when the query fails. (name invented)
================
*/
#define QUERY_TEXTURE_FORMAT( callback, type )								\
	search.found = false;													\
	search.format = NULL;													\
	if ( device->EnumTextureFormats( callback, &search ) != D3D_OK ) {		\
		goto failed;														\
	}																		\
	if ( search.found ) {													\
		textureFormats[type] = search.format;									\
		NiDDPixelDescTable::Register( *search.format );					\
		search.format->textureFormat = type;									\
		sizeShifts[type] = GetSizeShift( search.format->GetBitsPerPixel() );		\
		formatAvailable[type] = true;												\
		found = true;														\
	}

/*
================
D3DTextureManager::TextureFormatInit

Asks the device for one format of each kind, alpha formats first.
================
*/
// FUNCTION: STBC 0x7D3460
bool D3DTextureManager::TextureFormatInit( IDirect3DDevice7 *device ) {
	bool found = false;
	NiD3DTextureFormatSearch search;

	QUERY_TEXTURE_FORMAT( FindRGBA4444TextureFormatCallback, TEXTURE_FORMAT_4444 )
	QUERY_TEXTURE_FORMAT( FindRGBA8888TextureFormatCallback, TEXTURE_FORMAT_8888 )
	QUERY_TEXTURE_FORMAT( FindRGBA5551TextureFormatCallback, TEXTURE_FORMAT_1555 )
	QUERY_TEXTURE_FORMAT( FindRGB555TextureFormatCallback, TEXTURE_FORMAT_555 )
	QUERY_TEXTURE_FORMAT( FindRGB565TextureFormatCallback, TEXTURE_FORMAT_565 )
	QUERY_TEXTURE_FORMAT( FindRGB888TextureFormatCallback, TEXTURE_FORMAT_888 )
	QUERY_TEXTURE_FORMAT( Find8BitTextureFormatCallback, TEXTURE_FORMAT_PALETTE8 )

	if ( !found ) {
		return false;
	}
	return true;

failed:
	NiD3DRender::Error( "Creation failed: Texture format query failed" );
	return false;
}

/*
================
Find8BitTextureFormatCallback

The name is DamageTool.exe's (0x4AA2A0, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D3960
static HRESULT CALLBACK Find8BitTextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_PALETTEINDEXED8 ) && !( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) ) {
		search->found = true;
		search->format = new NiDDPixelDesc( pixelFormat );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

#undef QUERY_TEXTURE_FORMAT

/*
================
FindRGB555TextureFormatCallback

The name is DamageTool.exe's (0x4AA4A0, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D3B60
static HRESULT CALLBACK FindRGB555TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_RGB ) && !( pixelFormat->dwFlags & DDPF_PALETTEINDEXED8 )
		&& pixelFormat->dwRGBBitCount == 16 && !( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) ) {
		NiDDPixelDesc format( pixelFormat );
		if ( format.GetBits( 0 ) != 5 || format.GetBits( 1 ) != 5 || format.GetBits( 2 ) != 5 ) {
			return D3DENUMRET_OK;
		}
		search->found = true;
		search->format = new NiDDPixelDesc( format );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

/*
================
FindRGB565TextureFormatCallback

The name is DamageTool.exe's (0x4AA660, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D3D20
static HRESULT CALLBACK FindRGB565TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_RGB ) && !( pixelFormat->dwFlags & DDPF_PALETTEINDEXED8 )
		&& pixelFormat->dwRGBBitCount == 16 && !( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) ) {
		NiDDPixelDesc format( pixelFormat );
		if ( format.GetBits( 0 ) != 5 || format.GetBits( 1 ) != 6 || format.GetBits( 2 ) != 5 ) {
			return D3DENUMRET_OK;
		}
		search->found = true;
		search->format = new NiDDPixelDesc( format );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

/*
================
FindRGB888TextureFormatCallback

The name is DamageTool.exe's (0x4AA820, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D3EE0
static HRESULT CALLBACK FindRGB888TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_RGB ) && !( pixelFormat->dwFlags & DDPF_PALETTEINDEXED8 )
		&& pixelFormat->dwRGBBitCount == 32 && !( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) ) {
		NiDDPixelDesc format( pixelFormat );
		if ( format.GetBits( 0 ) != 8 || format.GetBits( 1 ) != 8 || format.GetBits( 2 ) != 8 ) {
			return D3DENUMRET_OK;
		}
		search->found = true;
		search->format = new NiDDPixelDesc( format );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

/*
================
FindRGBA4444TextureFormatCallback

The name is DamageTool.exe's (0x4AA9E0, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D40A0
static HRESULT CALLBACK FindRGBA4444TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_RGB ) && ( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) && pixelFormat->dwRGBBitCount == 16 ) {
		NiDDPixelDesc format( pixelFormat );
		if ( format.GetBits( 0 ) != 4 || format.GetBits( 1 ) != 4 || format.GetBits( 2 ) != 4 || format.GetBits( 3 ) != 4 ) {
			return D3DENUMRET_OK;
		}
		search->found = true;
		search->format = new NiDDPixelDesc( format );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

/*
================
FindRGBA5551TextureFormatCallback

The name is DamageTool.exe's (0x4AABA0, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D4260
static HRESULT CALLBACK FindRGBA5551TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_RGB ) && ( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) && pixelFormat->dwRGBBitCount == 16 ) {
		NiDDPixelDesc format( pixelFormat );
		if ( format.GetBits( 0 ) != 5 || format.GetBits( 1 ) != 5 || format.GetBits( 2 ) != 5 || format.GetBits( 3 ) != 1 ) {
			return D3DENUMRET_OK;
		}
		search->found = true;
		search->format = new NiDDPixelDesc( format );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

/*
================
FindRGBA8888TextureFormatCallback

The name is DamageTool.exe's (0x4AAD60, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x7D4420
static HRESULT CALLBACK FindRGBA8888TextureFormatCallback( LPDDPIXELFORMAT pixelFormat, LPVOID context ) {
	NiD3DTextureFormatSearch *search = (NiD3DTextureFormatSearch *)context;
	if ( ( pixelFormat->dwFlags & DDPF_RGB ) && ( pixelFormat->dwFlags & DDPF_ALPHAPIXELS ) && pixelFormat->dwRGBBitCount == 32 ) {
		NiDDPixelDesc format( pixelFormat );
		if ( format.GetBits( 0 ) != 8 || format.GetBits( 1 ) != 8 || format.GetBits( 2 ) != 8 || format.GetBits( 3 ) != 8 ) {
			return D3DENUMRET_OK;
		}
		search->found = true;
		search->format = new NiDDPixelDesc( format );
		return D3DENUMRET_CANCEL;
	}
	return D3DENUMRET_OK;
}

/*
================
D3DTextureManager::D3DTextureManager

Sets the default texture memory limits and joins the list of managerList.
================
*/
// FUNCTION: STBC 0x7D45E0
D3DTextureManager::D3DTextureManager() {
	loadedTextures = 0;
	usedTextures = 0;
	newTextures = 0;
	evictedTextures = 0;
	memset( &invalidEntry, 0, sizeof( invalidEntry ) );
	invalidTexture = &invalidEntry;
	maxTextureWidth = 0x4000;
	deviceMaxTextureWidth = 0x4000;
	maxTextureHeight = 0x4000;
	deviceMaxTextureHeight = 0x4000;
	mipmapSkipLevel = 0;
	status = 1;
	directDraw = NULL;
	for ( unsigned int i = 0; i < 7; i++ ) {
		formatAvailable[i] = false;
		textureFormats[i] = NULL;
	}
	ResetFlags();
	frameCount = 0;
	refCount = 0;
	managerList.AddHead( this );
}

/*
================
D3DTextureManager::~D3DTextureManager

Leaves the list of managers and the maps of shared managers, frees the
pixel formats and releases the DirectDraw object and the device.
================
*/
// FUNCTION: STBC 0x7D46A0
// FUNCTION: STBC 0x7D4680 ??_GD3DTextureManager@@MAEPAXI@Z
D3DTextureManager::~D3DTextureManager() {
	managerList.Remove( this );

	D3DTextureManager *manager = NULL;
	if ( hwManagers.GetAt( directDraw, manager ) && this == manager ) {
		hwManagers.RemoveAt( directDraw );
	}
	if ( swManagers.GetAt( directDraw, manager ) && this == manager ) {
		swManagers.RemoveAt( directDraw );
	}

	for ( unsigned int i = 0; i < 7; i++ ) {
		if ( textureFormats[i] ) {
			delete textureFormats[i];
			textureFormats[i] = NULL;
		}
	}

	if ( directDraw ) {
		directDraw->Release();
	}
	if ( device ) {
		device->Release();
	}
}

/*
================
D3DTextureManager::Create

Shares the manager of a DirectDraw object, making it on first use, and
takes a reference to it.
================
*/
// FUNCTION: STBC 0x7D4950 ?Create@D3DTextureManager@@SAPAV1@_N0PAUIDirectDraw7@@PAUIDirect3DDevice7@@AAU_D3DDeviceDesc7@@0@Z
D3DTextureManager *D3DTextureManager::Create( bool multitexture, bool trueColor, IDirectDraw7 *directDraw,
												  IDirect3DDevice7 *device, D3DDEVICEDESC7 &deviceDesc, bool hardware ) {
	// LINEAGE: AnimOnly.exe 0x52EC0C (D3DTextureManager.cpp) stores the NULL; release drops it
	D3DTextureManager *manager = NULL;
	if ( hardware ) {
		if ( !hwManagers.GetAt( directDraw, manager ) ) {
			manager = D3DLRUTextureManager::Create( multitexture, trueColor, directDraw, device, deviceDesc );
			if ( !manager ) {
				return NULL;
			}
			hwManagers.SetAt( directDraw, manager );
		}
	} else {
		if ( !swManagers.GetAt( directDraw, manager ) ) {
			manager = D3DLRUTextureManager::Create( multitexture, trueColor, directDraw, device, deviceDesc );
			if ( !manager ) {
				return NULL;
			}
			swManagers.SetAt( directDraw, manager );
		}
	}
	manager->AddReference();
	return manager;
}

// DATA: STBC 0x977EC8 ?nextManagerID@D3DTextureManager@@2IA
unsigned int D3DTextureManager::nextManagerID = 1;

/*
================
D3DLRUTextureManager::D3DLRUTextureManager

Allocates the first block of free entries and takes the ids of its two
tables; the tables themselves are made later.
================
*/
// FUNCTION: STBC 0x7D4B90
D3DLRUTextureManager::D3DLRUTextureManager() {
	entryBlocks = new NiTList<_DPSetupTexture *>( 2 );
	// LINEAGE: AnimOnly.exe 0x52ECF1 (D3DTextureManager.cpp 536 and 543) asserts 0 inside both tests; release drops them
	if ( !entryBlocks ) {
		assert( 0 );
	}
	freeEntries = (_DPSetupTexture *)calloc( ENTRY_BLOCK_SIZE, sizeof( _DPSetupTexture ) );
	if ( !freeEntries ) {
		assert( 0 );
	}
	entryBlocks->AddHead( freeEntries );
	for ( unsigned int i = 1; i < ENTRY_BLOCK_SIZE; i++ ) {
		freeEntries[i - 1].next = &freeEntries[i];
	}
	freeEntries[ENTRY_BLOCK_SIZE - 1].next = NULL;

	tables[0] = NULL;
	tables[1] = NULL;
	lockedEntries[0] = NULL;
	lockedEntries[1] = NULL;
	tableTails[0] = NULL;
	tableTails[1] = NULL;
	textureBytes[0] = 0;
	textureBytes[1] = 0;
	groupCounts[0] = NULL;
	groupCounts[1] = NULL;
	noEviction = false;
	staged = false;
	currentStage = 0;
	ids[0] = nextManagerID++;
	ids[1] = nextManagerID++;
}

/*
================
D3DLRUTextureManager::~D3DLRUTextureManager

Drops the images' entries of both tables, releases every texture and
frees the entry blocks and the tables.
================
*/
// FUNCTION: STBC 0x7D4DB0
// FUNCTION: STBC 0x7D4D90 ??_GD3DLRUTextureManager@@MAEPAXI@Z
D3DLRUTextureManager::~D3DLRUTextureManager() {
	NiDDImage::ClearAllRenderData( ids[0] );
	NiDDImage::ClearAllRenderData( ids[1] );

	for ( unsigned int t = 0; t < 2; t++ ) {
		if ( tables[t] ) {
			for ( unsigned int i = 0; i < 256; i++ ) {
				while ( tables[t][i] ) {
					UnloadTexture( tables[t][i] );
				}
			}
		}
		while ( lockedEntries[t] ) {
			UnloadTexture( lockedEntries[t] );
		}
	}

	_DPSetupTexture *entry = freeEntries;
	while ( entry ) {
		_DPSetupTexture *save = entry;
		entry = entry->next;
		save->image = NULL;
	}

	if ( entryBlocks ) {
		while ( !entryBlocks->IsEmpty() ) {
			free( entryBlocks->RemoveHead() );
		}
		delete entryBlocks;
	}

	delete [] tables[0];
	delete [] tableTails[0];
	delete [] groupCounts[0];
	if ( staged ) {
		delete [] tables[1];
		delete [] tableTails[1];
		delete [] groupCounts[1];
	}
}

/*
================
D3DLRUTextureManager::Create

Makes a manager on a device: takes references to the DirectDraw object and
the device, the texture size limits and the flags from the device's caps,
finds its texture formats, and makes the bucket tables, a second set only
for multitexturing on a device with separate texture memories.
================
*/
// FUNCTION: STBC 0x7D5080 ?Create@D3DLRUTextureManager@@SAPAV1@_N0PAUIDirectDraw7@@PAUIDirect3DDevice7@@AAU_D3DDeviceDesc7@@@Z
D3DLRUTextureManager *D3DLRUTextureManager::Create( bool multitexture, bool trueColor, IDirectDraw7 *directDraw,
														 IDirect3DDevice7 *device, D3DDEVICEDESC7 &deviceDesc ) {
	NiD3DRender::Message( "(Creation): Attempting to create texture manager" );
	D3DLRUTextureManager *manager = new D3DLRUTextureManager;

	manager->directDraw = directDraw;
	assert( manager->directDraw );
	manager->directDraw->AddRef();
	manager->device = device;
	assert( manager->device );
	manager->device->AddRef();
	manager->loadedTextures = 0;
	manager->maxTextureWidth = manager->deviceMaxTextureWidth = deviceDesc.dwMaxTextureWidth;
	manager->maxTextureHeight = manager->deviceMaxTextureHeight = deviceDesc.dwMaxTextureHeight;
	if ( deviceDesc.dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY ) {
		manager->SetFlags( TEXTURE_MANAGER_VIDEO_MEMORY );
	} else {
		manager->ClearFlags( TEXTURE_MANAGER_VIDEO_MEMORY );
	}
	if ( deviceDesc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY ) {
		manager->SetFlags( TEXTURE_MANAGER_SQUARE );
	} else {
		manager->ClearFlags( TEXTURE_MANAGER_SQUARE );
	}
	if ( trueColor ) {
		manager->SetFlags( TEXTURE_MANAGER_TRUE_COLOR );
	} else {
		manager->ClearFlags( TEXTURE_MANAGER_TRUE_COLOR );
	}

	if ( !manager->TextureFormatInit( device ) ) {
		delete manager;
		return NULL;
	}

	unsigned int i;
	manager->tables[0] = new _DPSetupTexture *[256];
	manager->tableTails[0] = new _DPSetupTexture *[256];
	for ( i = 0; i < 256; i++ ) {
		manager->tableTails[0][i] = NULL;
		manager->tables[0][i] = NULL;
	}
	manager->groupCounts[0] = new unsigned int[16];
	for ( i = 0; i < 16; i++ ) {
		manager->groupCounts[0][i] = 0;
	}
	if ( ( deviceDesc.dwDevCaps & D3DDEVCAPS_SEPARATETEXTUREMEMORIES ) && multitexture ) {
		manager->staged = true;
		manager->tables[1] = new _DPSetupTexture *[256];
		manager->tableTails[1] = new _DPSetupTexture *[256];
		for ( i = 0; i < 256; i++ ) {
			manager->tableTails[1][i] = NULL;
			manager->tables[1][i] = NULL;
		}
		manager->groupCounts[1] = new unsigned int[16];
		for ( i = 0; i < 16; i++ ) {
			manager->groupCounts[1][i] = 0;
		}
	} else {
		manager->staged = false;
		manager->currentStage = 0;
	}

	NiD3DRender::Message( "(Creation): Texture manager creation succeeded" );
	return manager;
}

/*
================
D3DLRUTextureManager::GetTextureFormat

The pixel format value (textureFormat) of the image's surface, 7 without one.
================
*/
// FUNCTION: STBC 0x7D52B0
unsigned int D3DLRUTextureManager::GetTextureFormat( NiDDImage *image ) {
	IDirectDrawSurface7 *ddSurface;	// (name invented; fits the /Od frame order)
	NiDDPixelDesc *format;
	if ( !image || !image->GetDDSurface( directDraw, textureFormats, TestFlags( TEXTURE_MANAGER_TRUE_COLOR ), true, ddSurface, format )
		 || !ddSurface || !format ) {
		return 7;
	}
	return format->textureFormat;
}

/*
================
D3DLRUTextureManager::UploadTexture

Copies a surface's pixels into a texture, level by level: source levels
larger than the texture's top level are skipped. Takes a reference to both
chains and releases each level when done. The device is not used.
================
*/
// FUNCTION: STBC 0x7D5310
void D3DLRUTextureManager::UploadTexture( IDirect3DDevice7 *device, IDirectDrawSurface7 *source, IDirectDrawSurface7 *texture ) {
	DDSCAPS2 caps;
	memset( &caps, 0, sizeof( caps ) );
	caps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;

	source->AddRef();
	texture->AddRef();

	DDSURFACEDESC2 desc;
	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	source->GetSurfaceDesc( &desc );
	unsigned int sourceWidth = desc.dwWidth;
	texture->GetSurfaceDesc( &desc );
	unsigned int textureWidth = desc.dwWidth;

	if ( sourceWidth > textureWidth ) {
		do {
			IDirectDrawSurface7 *level;
			if ( source->GetAttachedSurface( &caps, &level ) != DD_OK ) {
				level = NULL;
			}
			source->Release();
			source = level;
			sourceWidth >>= 1;
		} while ( sourceWidth > textureWidth );
	}

	do {
		HRESULT result;
		do {
			result = texture->Blt( NULL, source, NULL, 0, NULL );
		} while ( result == DDERR_WASSTILLDRAWING );
		if ( result != DD_OK ) {
			OutputDebugString( "Texture Upload Failed\n" );
		}

		IDirectDrawSurface7 *nextSource;
		if ( source->GetAttachedSurface( &caps, &nextSource ) != DD_OK ) {
			nextSource = NULL;
		}
		IDirectDrawSurface7 *nextTexture;
		if ( texture->GetAttachedSurface( &caps, &nextTexture ) != DD_OK ) {
			nextTexture = NULL;
		}
		source->Release();
		texture->Release();
		source = nextSource;
		texture = nextTexture;
	} while ( source && texture );
}

/*
================
D3DLRUTextureManager::AllocateNewTextureSurface

Makes a texture for an image in the current table: the texture surface,
its entry, linked at the end of its bucket, its palette and an empty
source color key, then copies the image's surface into it and counts its
bytes against the table.
================
*/
// FUNCTION: STBC 0x7D5440
bool D3DLRUTextureManager::AllocateNewTextureSurface( NiDDImage *image, unsigned int key, IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc,
										 _DPSetupTexture *&entry ) {
	if ( staged ) {
		desc.dwFlags |= DDSD_TEXTURESTAGE;
		desc.dwTextureStage = currentStage;
	}
	IDirectDrawSurface7 *texture = NULL;
	if ( directDraw->CreateSurface( &desc, &texture, NULL ) != DD_OK ) {
		return false;
	}

	entry = TextureAllocTexture( image, key, currentStage );
	LinkEntry( entry );
	// BUG: a NULL entry (no free entry and no memory for a block) is used here
	entry->destSurf = texture;

	if ( desc.ddsCaps.dwCaps & DDSCAPS_MIPMAP ) {
		entry->flags |= 1;
	}
	if ( desc.ddpfPixelFormat.dwFlags & DDPF_ALPHAPIXELS ) {
		entry->flags |= 4;
	}
	if ( desc.ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8 ) {
		IDirectDrawPalette *palette;
		if ( surface->GetPalette( &palette ) != DD_OK ) {
			return false;
		}
		if ( entry->destSurf->SetPalette( palette ) != DD_OK ) {
			return false;
		}
		palette->Release();
	}

	DDCOLORKEY colorKey;
	memset( &colorKey, 0, sizeof( colorKey ) );
	colorKey.dwColorSpaceLowValue = 0;
	colorKey.dwColorSpaceHighValue = 0;
	if ( entry->destSurf->SetColorKey( DDCKEY_SRCBLT, &colorKey ) != DD_OK ) {
		entry->destSurf->Release();
		return false;
	}

	UploadTexture( device, surface, entry->destSurf );
	entry->byteCount = desc.dwHeight * desc.dwWidth * ( desc.ddpfPixelFormat.dwRGBBitCount >> 3 );
	textureBytes[currentStage] += entry->byteCount;
	return true;
}

/*
================
D3DLRUTextureManager::FindCooptableTextureSurface
================
*/
// FUNCTION: STBC 0x7D5640
// The debug NetImmerse 3.1's statements (AnimOnly 0x52FADA).
bool D3DLRUTextureManager::FindCooptableTextureSurface( unsigned int key, _DPSetupTexture *&entry ) {
	unsigned int bucket = GetBucket( key );
	_DPSetupTexture *found = tables[currentStage][bucket];
	while ( found ) {
		if ( found->key == key ) {
			break;
		}
		found = found->next;
	}
	if ( found ) {
		entry = found;
		return found->lastUsedFrame < frameCount ? true : false;
	}
	entry = NULL;
	return false;
}

/*
================
D3DLRUTextureManager::CooptGivenTextureSurface

Gives an image an entry whose texture it reuses: the entry takes the
image's serial and presentation numbers, the image's surface is copied
into the texture with its palette, and the entry moves to the end of its
bucket.
================
*/
// FUNCTION: STBC 0x7D56A0
bool D3DLRUTextureManager::CooptGivenTextureSurface( NiDDImage *image, IDirectDrawSurface7 *surface, _DPSetupTexture *entry ) {
	// the debug copy's assert names flag 2 TEXT_LOCKED (AnimOnly.exe 0x52FB7E, D3DTextureManager.cpp)
	assert( !( entry->flags & _DPSetupTexture::TEXT_LOCKED ) );
	entry->revisionID = image->GetRevisionID();
	entry->changeCount = image->GetChangeCount();
	entry->image = image;
	image->SetRendererData( ids[entry->table], entry );
	UploadTexture( device, surface, entry->destSurf );

	IDirectDrawPalette *palette;
	if ( surface->GetPalette( &palette ) == DD_OK && palette ) {
		if ( entry->destSurf->SetPalette( palette ) != DD_OK ) {
			return false;
		}
		palette->Release();
	}

	MoveEntryToEnd( entry );
	evictedTextures++;
	return true;
}

/*
================
D3DLRUTextureManager::FindTextureToEvict

The least recently used entry of the current table: the oldest head of
the buckets in the groups of 16 from group down to lowest. Without one,
lowest moves down to the next group that holds entries and the search
starts again there. Without any, only an entry older than the current
frame qualifies as the first candidate.
================
*/
// FUNCTION: STBC 0x7D57F0
D3DTextureManager::_DPSetupTexture *D3DLRUTextureManager::FindTextureToEvict( int &low, int &high, bool any ) {
	_DPSetupTexture *oldest = NULL;
	while ( !groupCounts[currentStage][high] && high > low ) {
		high--;
	}

	while ( 1 ) {
		for ( int group = high; group >= low; group-- ) {
			if ( groupCounts[currentStage][group] ) {
				int first = group << 4;
				int end = first + 16;
				for ( int bucket = first; bucket < end; bucket++ ) {
					_DPSetupTexture *entry = tables[currentStage][bucket];
					if ( entry ) {
						if ( oldest ) {
							if ( oldest->lastUsedFrame > entry->lastUsedFrame ) {
								oldest = entry;
							}
						} else if ( any || entry->lastUsedFrame < frameCount ) {
							oldest = entry;
						}
					}
				}
			}
		}
		if ( !oldest ) {
			low--;
			while ( low >= 0 && !groupCounts[currentStage][low] ) {
				low--;
			}
			if ( low >= 0 ) {
				high = low;
				continue;
			}
			return NULL;
		}
		return oldest;
	}
	return oldest;
}

/*
================
D3DLRUTextureManager::ReplaceExistingTextureSurfaces

Makes room for a texture: frees the least recently used entry, starting
from the groups of the key's buckets, until the texture can be made.
================
*/
// FUNCTION: STBC 0x7D5910
bool D3DLRUTextureManager::ReplaceExistingTextureSurfaces( NiDDImage *image, unsigned int key, IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc,
										 _DPSetupTexture *&entry, bool any ) {
	int low = ( key >> 15 ) & 15;
	int high = 15;
	while ( 1 ) {
		_DPSetupTexture *oldest = FindTextureToEvict( low, high, any );
		if ( !oldest ) {
			break;
		}
		// the debug copy's assert (AnimOnly 0x52FE5F, D3DTextureManager.cpp line 1057):
		// !(pMatch->uiFlags & DPSetupTexture::TEXT_LOCKED)
		assert( !( oldest->flags & _DPSetupTexture::TEXT_LOCKED ) );
		UnloadTexture( oldest );
		if ( AllocateNewTextureSurface( image, key, surface, desc, entry ) ) {
			return true;
		}
	}
	return false;
}

/*
================
D3DLRUTextureManager::GetDestinationTextureSurface

Makes the texture of an image, making room when the texture memory is
full: a texture of the same key older than the current frame is reused,
else the least recently used textures older than the frame are freed,
else the found texture of the same key is reused, else any texture is
freed. status records which way was taken.
================
*/
// FUNCTION: STBC 0x7D5B30
// The debug NetImmerse 3.1's statements (AnimOnly 0x52FF24): the first eviction is ReplaceExistingTextureSurfaces's,
// which retail expands here and calls for the second.
bool D3DLRUTextureManager::GetDestinationTextureSurface( NiDDImage *image, IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc, unsigned int key,
										 _DPSetupTexture *&entry ) {
	entry = NULL;
	if ( !AllocateNewTextureSurface( image, key, surface, desc, entry ) ) {
		if ( noEviction ) {
			return false;
		}

		if ( FindCooptableTextureSurface( key, entry ) ) {
			CooptGivenTextureSurface( image, surface, entry );
			status |= 2;
			return true;
		}

		_DPSetupTexture *found = entry;
		if ( !ReplaceExistingTextureSurfaces( image, key, surface, desc, entry, false ) ) {
			if ( found ) {
				CooptGivenTextureSurface( image, surface, entry );
				status |= 8;
				return true;
			}

			status |= 0x10;
			if ( !ReplaceExistingTextureSurfaces( image, key, surface, desc, entry, true ) ) {
				status |= 0x20;
				return false;
			}
		} else {
			status |= 4;
			return true;
		}
	}
	return true;
}

/*
================
D3DLRUTextureManager::PurgeTextures

Purges textures: an image's textures that are still current, or with no
image, every texture of a table, or of both tables for -1. The textures
of the lists of locked entries (lockedEntries) go only when asked.
================
*/
// FUNCTION: STBC 0x7D5E50
bool D3DLRUTextureManager::PurgeTextures( NiDDImage *image, bool purgeLocked, int table ) {
	if ( !staged ) {
		table = 0;
	}

	if ( image ) {
		_DPSetupTexture *entry = (_DPSetupTexture *)image->GetEntry( ids[0] );
		if ( entry && entry->revisionID == image->GetRevisionID() ) {
			UnloadTexture( entry );
		}
		if ( staged ) {
			entry = (_DPSetupTexture *)image->GetEntry( ids[1] );
			if ( entry && entry->revisionID == image->GetRevisionID() ) {
				UnloadTexture( entry );
			}
		}
	} else if ( table == -1 ) {
		unsigned int i;
		currentStage = 0;
		for ( i = 0; i < 256; i++ ) {
			while ( tables[0][i] ) {
				UnloadTexture( tables[0][i] );
			}
		}
		currentStage = 1;
		for ( i = 0; i < 256; i++ ) {
			while ( tables[1][i] ) {
				UnloadTexture( tables[1][i] );
			}
		}
		if ( purgeLocked ) {
			currentStage = 0;
			while ( lockedEntries[0] ) {
				UnloadTexture( lockedEntries[0] );
			}
			currentStage = 1;
			while ( lockedEntries[1] ) {
				UnloadTexture( lockedEntries[1] );
			}
		}
	} else {
		currentStage = table;
		for ( unsigned int i = 0; i < 256; i++ ) {
			while ( tables[currentStage][i] ) {
				UnloadTexture( tables[currentStage][i] );
			}
		}
		if ( purgeLocked ) {
			while ( lockedEntries[currentStage] ) {
				UnloadTexture( lockedEntries[currentStage] );
			}
		}
	}
	return true;
}

/*
================
D3DLRUTextureManager::LostSurfaceRestore

Marks every entry of the tables in use.
================
*/
// FUNCTION: STBC 0x7D6240
void D3DLRUTextureManager::LostSurfaceRestore() {
	unsigned int i;
	for ( i = 0; i < 256; i++ ) {
		_DPSetupTexture *entry = tables[0][i];
		while ( entry ) {
			entry->changeCount = -1;
			entry = entry->next;
		}
	}
	if ( staged ) {
		for ( i = 0; i < 256; i++ ) {
			_DPSetupTexture *entry = tables[1][i];
			while ( entry ) {
				entry->changeCount = -1;
				entry = entry->next;
			}
		}
	}
}

/*
================
D3DLRUTextureManager::IsPowerOfTwo
================
*/
inline bool D3DLRUTextureManager::IsPowerOfTwo( unsigned int value ) {
	if ( !value ) {
		return false;
	}
	while ( !( value & 1 ) ) {
		value >>= 1;
	}
	value >>= 1;
	return value == 0;
}

/*
================
D3DLRUTextureManager::TextureApply
================
*/
// FUNCTION: STBC 0x7D62A0
bool D3DLRUTextureManager::TextureApply( NiDDImage *image ) {
	if ( !image ) {
		return true;
	}

	if ( !image->GetWidth() ) {
		NiDDPixelDesc *format = NULL;
		IDirectDrawSurface7 *ddSurface = NULL;	// (name invented; fits the /Od frame order)
		if ( !image->GetDDSurface( directDraw, textureFormats, TestFlags( TEXTURE_MANAGER_TRUE_COLOR ), true, ddSurface, format ) || !ddSurface ) {
			unsigned int error = NiImage::GetError();
			if ( error == 5 || error == 7 ) {
				NiD3DRender::Error( "(TexDebug): Create Texture failed: image file not found or of invalid format" );
			} else {
				NiD3DRender::Error( "(TexDebug): Create Texture failed: image get failed (possible DirectDraw error)" );
			}
			return false;
		}
	}

	if ( !IsPowerOfTwo( image->GetWidth() ) || !IsPowerOfTwo( image->GetHeight() ) ) {
		return false;
	}
	return true;
}

/*
================
D3DLRUTextureManager::MakeKey

The texture key: the mipmap bias of the format's bytes per pixel and the
size, the aspect, the format, mipmapping and the size's logarithms.
================
*/
inline unsigned int D3DLRUTextureManager::MakeKey( unsigned int widthLog, unsigned int heightLog, unsigned int formatIndex,
												  bool mipmapped ) {
	int aspect = widthLog - heightLog;
	unsigned int aspectBits;
	if ( aspect >= 3 ) {
		aspectBits = 7 << 12;
	} else if ( aspect <= -4 ) {
		aspectBits = 0;
	} else {
		aspectBits = ( aspect + 4 ) << 12;
	}

	int bias = sizeShifts[formatIndex] + widthLog + heightLog - 8;
	unsigned int biasBits;
	if ( bias < 0 ) {
		biasBits = 0;
	} else if ( bias >= 15 ) {
		biasBits = 15 << 15;
	} else {
		biasBits = ( bias & 15 ) << 15;
	}

	return biasBits | aspectBits | ( ( formatIndex + 1 ) << 9 ) | ( mipmapped ? 0x100 : 0 ) | ( widthLog << 4 ) | heightLog;
}

/*
================
D3DLRUTextureManager::PrepareTextureForLoading

The size limits (maxTextureWidth, maxTextureHeight) skip the image's largest mipmap
levels, from mipmapSkipLevel on; the last level always stays. Hardware that
wants square textures (bit 1 of flags) refuses others. Statements as
the debug copy has them (AnimOnly.exe 0x530510, D3DTextureManager.cpp),
which computes the key in MakeKey.
================
*/
// FUNCTION: STBC 0x7D6380
bool D3DLRUTextureManager::PrepareTextureForLoading( NiDDImage *image, IDirectDrawSurface7 *&surface, DDSURFACEDESC2 &desc, unsigned int &key ) {
	assert( image );
	surface = NULL;
	NiDDPixelDesc *format = NULL;
	if ( !image->GetDDSurface( directDraw, textureFormats, TestFlags( TEXTURE_MANAGER_TRUE_COLOR ), true, surface, format ) || !surface ) {
		return false;
	}

	unsigned int skip = mipmapSkipLevel;
	if ( maxTextureWidth ) {
		unsigned int width = image->GetWidth();
		while ( ( width >> skip ) > maxTextureWidth ) {
			skip++;
		}
	}
	if ( maxTextureHeight ) {
		unsigned int height = image->GetHeight();
		while ( ( height >> skip ) > maxTextureHeight ) {
			skip++;
		}
	}

	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	HRESULT result = surface->GetSurfaceDesc( &desc );
	if ( result != DD_OK ) {
		NiD3DRender::Error( "(TexDebug): Texture surface get description failed" );
		surface->Release();
		return false;
	}

	if ( !desc.dwMipMapCount ) {
		desc.dwMipMapCount = 1;
	}
	if ( skip >= desc.dwMipMapCount ) {
		skip = desc.dwMipMapCount - 1;
	}
	desc.dwWidth >>= skip;
	desc.dwHeight >>= skip;
	desc.dwMipMapCount -= skip;
	assert( desc.dwMipMapCount );

	unsigned int widthLog = 0;
	unsigned int heightLog = 0;
	unsigned int value = desc.dwWidth >> 1;
	while ( value ) {
		value >>= 1;
		widthLog++;
	}
	value = desc.dwHeight >> 1;
	while ( value ) {
		value >>= 1;
		heightLog++;
	}

	if ( TestFlags( TEXTURE_MANAGER_SQUARE ) && widthLog != heightLog ) {
		NiD3DRender::Error( "(TexDebug): Non-square texture cannot be loaded to this hardware" );
		surface->Release();
		return false;
	}

	key = MakeKey( widthLog, heightLog, format->textureFormat, ( desc.ddsCaps.dwCaps & DDSCAPS_MIPMAP ) ? true : false );
	return true;
}

/*
================
D3DLRUTextureManager::LoadTexture

Makes the texture of an image in the current table: a mipmapped texture
when the image's surface has mipmaps, in video memory when the manager
asks for it.
================
*/
// FUNCTION: STBC 0x7D6550
bool D3DLRUTextureManager::LoadTexture( NiDDImage *image ) {
	assert( image );
	unsigned int key;
	IDirectDrawSurface7 *surface;
	_DPSetupTexture *entry = (_DPSetupTexture *)image->GetEntry( ids[currentStage] );
	DDSURFACEDESC2 desc;
	if ( !PrepareTextureForLoading( image, surface, desc, key ) ) {
		return false;
	}

	if ( desc.ddsCaps.dwCaps & DDSCAPS_MIPMAP ) {
		desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
		desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_COMPLEX | DDSCAPS_MIPMAP;
	} else {
		desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
		desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
	}
	desc.ddsCaps.dwCaps |= TestFlags( TEXTURE_MANAGER_VIDEO_MEMORY ) ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY;
	if ( !GetDestinationTextureSurface( image, surface, desc, key, entry ) ) {
		return false;
	}
	newTextures++;
	return true;
}

/*
================
D3DLRUTextureManager::UnloadTexture

Retail keeps an out-of-line copy at 0x7D6650 for the callers that do
not inline it.
================
*/
// FUNCTION: STBC 0x7D6650
void D3DLRUTextureManager::UnloadTexture( _DPSetupTexture *entry ) {
	if ( entry ) {
		currentStage = entry->table;
		entry->image->SetRendererData( ids[entry->table], NULL );
		assert( !currentStage || staged );
		textureBytes[currentStage] -= entry->byteCount;
		assert( entry->destSurf );
		entry->destSurf->Release();
		entry->destSurf = NULL;
		TextureRemoveFromActive( entry );
		TextureFreeTexture( entry );
		evictedTextures++;
	}
}

/*
================
D3DLRUTextureManager::UpdateTexture

Fills an entry's texture again from its image: in place when the image's
texture key is unchanged, else the entry is freed and the image gets a
new texture, which stays in the list of kept entries when the old one
was kept.
================
*/
// FUNCTION: STBC 0x7D6800
bool D3DLRUTextureManager::UpdateTexture( _DPSetupTexture *entry, NiDDImage *image ) {
	IDirectDrawSurface7 *surface;
	DDSURFACEDESC2 desc;
	unsigned int key;
	if ( !PrepareTextureForLoading( image, surface, desc, key ) ) {
		return false;
	}

	if ( entry->key == key ) {
		UploadTexture( device, surface, entry->destSurf );
		entry->changeCount = image->GetChangeCount();
	} else {
		bool kept = ( entry->flags & _DPSetupTexture::TEXT_LOCKED ) ? true : false;
		UnloadTexture( entry );

		if ( desc.ddsCaps.dwCaps & DDSCAPS_MIPMAP ) {
			desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
			desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_COMPLEX | DDSCAPS_MIPMAP;
		} else {
			desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
			desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
		}
		desc.ddsCaps.dwCaps |= TestFlags( TEXTURE_MANAGER_VIDEO_MEMORY ) ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY;
		if ( !GetDestinationTextureSurface( image, surface, desc, key, entry ) ) {
			return false;
		}

		if ( kept ) {
			TextureRemoveFromActive( entry );
			if ( lockedEntries[currentStage] ) {
				lockedEntries[currentStage]->prev = entry;
			}
			lockedEntries[currentStage] = entry;
			entry->prev = NULL;
		}
		newTextures++;
	}
	return true;
}

/*
================
D3DLRUTextureManager::PrepareTextureForRendering

The texture of an image for a stage whose texture was current: whether
the stage needs it set, and whether it has mipmaps. A frame buffer image
gives its own surface. The texture comes from the given table, or for -1
from the table that holds it, else the one with fewer texture bytes; it
is made when missing or out of date, refilled when the image changed,
and moved to the end of its bucket as the most recently used.
================
*/
// FUNCTION: STBC 0x7D6B50
bool D3DLRUTextureManager::PrepareTextureForRendering( int table, NiDDImage *image, NiPointer<NiDDImage> &current, IDirectDrawSurface7 *&surface,
										 bool &changed, bool &mipmapped ) {
	// AnimOnly.exe 0x530C40 (D3DTextureManager.cpp)
	NiDDImage *previous = current;
	_DPSetupTexture *entry = NULL;
	changed = false;
	mipmapped = false;
	if ( previous ) {
		if ( image ) {
			if ( image->GetRevisionID() != previous->GetRevisionID() ) {
				changed = true;
			}
		} else {
			changed = true;
		}
	} else if ( image ) {
		changed = true;
	}
	current = image;

	if ( !image ) {
		surface = NULL;
	} else {
		if ( NiIsExactKindOf( NiDDBufferImage, image ) ) {
			static_cast<NiDDBufferImage *>( image )->GetDDSourceSurface( surface );
			return true;
		}

		if ( !staged ) {
			entry = (_DPSetupTexture *)image->GetEntry( ids[0] );
			currentStage = 0;
		} else if ( table == -1 ) {
			entry = (_DPSetupTexture *)image->GetEntry( ids[0] );
			currentStage = 0;
			if ( !entry ) {
				entry = (_DPSetupTexture *)image->GetEntry( ids[1] );
				currentStage = 1;
				if ( !entry ) {
					currentStage = textureBytes[0] >= textureBytes[1];
				}
			}
		} else {
			entry = (_DPSetupTexture *)image->GetEntry( ids[table] );
			currentStage = table;
		}

		if ( !entry ) {
			if ( !TextureApply( image ) ) {
				image->SetRendererData( ids[currentStage], invalidTexture );
				surface = NULL;
				return false;
			}
		} else if ( entry == invalidTexture ) {
			surface = NULL;
			return false;
		}

		if ( !entry || entry->revisionID != image->GetRevisionID() ) {
			if ( !LoadTexture( image ) ) {
				surface = NULL;
				return false;
			}
			changed = true;
		} else {
			if ( entry->changeCount != image->GetChangeCount() && !UpdateTexture( entry, image ) ) {
				surface = NULL;
				return false;
			}
			MoveEntryToEnd( entry );
		}

		entry = (_DPSetupTexture *)image->GetEntry( ids[currentStage] );
		if ( entry && entry->lastUsedFrame < frameCount ) {
			entry->lastUsedFrame = frameCount;
			usedTextures++;
		}
	}

	if ( entry ) {
		mipmapped = ( entry->flags & 1 ) ? true : false;
		surface = entry->destSurf;
	} else {
		surface = NULL;
	}
	return true;
}

/*
================
D3DLRUTextureManager::PreloadTexture

Makes the image's surface for the manager's DirectDraw object.
================
*/
// FUNCTION: STBC 0x7D6F30
bool D3DLRUTextureManager::PreloadTexture( NiDDImage *image ) {
	IDirectDrawSurface7 *surface = NULL;
	NiDDPixelDesc *format = NULL;
	return image->GetDDSurface( directDraw, textureFormats, TestFlags( TEXTURE_MANAGER_TRUE_COLOR ), true, surface, format );
}

/*
================
D3DLRUTextureManager::PrecacheTexture

Makes sure an image has a texture in one of the tables: the given table,
or with the second table in use and no table given, the table that
already holds it, else the one with fewer texture bytes. An image that
cannot be a texture gets the manager's empty entry. An image whose serial
number changed is made again. A locked texture moves to the table's list of
locked entries.
================
*/
// FUNCTION: STBC 0x7D6F70
bool D3DLRUTextureManager::PrecacheTexture( NiDDImage *image, bool forceLoad, bool locked, int table ) {
	_DPSetupTexture *entry = NULL;
	if ( !staged ) {
		entry = (_DPSetupTexture *)image->GetEntry( ids[0] );
		currentStage = 0;
	} else if ( table != 0 && table != 1 ) {
		entry = (_DPSetupTexture *)image->GetEntry( ids[0] );
		currentStage = 0;
		if ( !entry ) {
			entry = (_DPSetupTexture *)image->GetEntry( ids[1] );
			currentStage = 1;
		}
		if ( !entry ) {
			currentStage = textureBytes[0] >= textureBytes[1];
		}
	} else {
		entry = (_DPSetupTexture *)image->GetEntry( ids[table] );
		currentStage = table;
	}

	if ( !forceLoad ) {
		noEviction = true;
	}

	if ( !entry ) {
		if ( !TextureApply( image ) ) {
			image->SetRendererData( ids[currentStage], invalidTexture );
			noEviction = false;
			return false;
		}
	} else if ( entry == invalidTexture ) {
		noEviction = false;
		return false;
	}

	if ( !entry || entry->revisionID != image->GetRevisionID() ) {
		if ( !LoadTexture( image ) ) {
			noEviction = false;
			return false;
		}
		entry = (_DPSetupTexture *)image->GetEntry( ids[currentStage] );
	}

	if ( locked && !( entry->flags & _DPSetupTexture::TEXT_LOCKED ) ) {
		TextureRemoveFromActive( entry );
		entry->flags |= _DPSetupTexture::TEXT_LOCKED;
		if ( lockedEntries[currentStage] ) {
			lockedEntries[currentStage]->prev = entry;
		}
		lockedEntries[currentStage] = entry;
		entry->prev = NULL;
	}
	noEviction = false;
	return true;
}

/*
================
D3DLRUTextureManager::TextureAllocTexture

Takes the first free entry for an image, allocating a new block of entries
when none is left.
================
*/
// FUNCTION: STBC 0x7D7240
D3DTextureManager::_DPSetupTexture *D3DLRUTextureManager::TextureAllocTexture( NiDDImage *image, unsigned int key, int table ) {
	if ( !freeEntries ) {
		freeEntries = (_DPSetupTexture *)calloc( ENTRY_BLOCK_SIZE, sizeof( _DPSetupTexture ) );
		if ( !freeEntries ) {
			return NULL;
		}
		entryBlocks->AddHead( freeEntries );
		memset( freeEntries, 0, ENTRY_BLOCK_SIZE * sizeof( _DPSetupTexture ) );
		// BUG: stops one entry short of the constructor's loop, so a later block's last entry is never handed out
		for ( unsigned int i = 1; i < ENTRY_BLOCK_SIZE - 1; i++ ) {
			freeEntries[i - 1].next = &freeEntries[i];
		}
		freeEntries[ENTRY_BLOCK_SIZE - 1].next = NULL;
	}

	_DPSetupTexture *entry = freeEntries;
	freeEntries = freeEntries->next;
	entry->next = NULL;
	entry->image = image;
	image->SetRendererData( ids[table], entry );
	entry->table = table;
	entry->revisionID = image->GetRevisionID();
	entry->changeCount = image->GetChangeCount();
	entry->lastUsedFrame = 0;
	entry->flags = 0;
	entry->key = key;
	entry->destSurf = NULL;
	return entry;
}

/*
================
D3DLRUTextureManager::TextureFreeTexture
================
*/
// FUNCTION: STBC 0x7D73A0
inline void D3DLRUTextureManager::TextureFreeTexture( _DPSetupTexture *entry ) {
	if ( !entry ) {
		return;
	}
	entry->revisionID = 0;
	entry->next = freeEntries;
	entry->prev = NULL;
	freeEntries = entry;
	entry->image = NULL;
}

/*
================
D3DLRUTextureManager::LinkEntry

The counterpart of TextureRemoveFromActive for an entry outside the flagged list.
================
*/
inline void D3DLRUTextureManager::LinkEntry( _DPSetupTexture *entry ) {
	if ( !entry ) {
		return;
	}
	unsigned int table = entry->table;
	assert( table == currentStage );
	assert( !( entry->flags & _DPSetupTexture::TEXT_LOCKED ) );
	loadedTextures++;
	unsigned int bucket = GetBucket( entry->key );
	if ( tables[table][bucket] ) {
		entry->next = NULL;
		entry->prev = tableTails[table][bucket];
		tableTails[table][bucket]->next = entry;
		tableTails[table][bucket] = entry;
	} else {
		tableTails[table][bucket] = entry;
		tables[table][bucket] = entry;
		entry->prev = NULL;
		entry->next = NULL;
	}
	groupCounts[table][bucket >> 4]++;
}

/*
================
D3DLRUTextureManager::TextureRemoveFromActive

Unlinks an entry from its bucket, or from the list of flagged entries.
================
*/
// FUNCTION: STBC 0x7D73D0
inline void D3DLRUTextureManager::TextureRemoveFromActive( _DPSetupTexture *entry ) {
	if ( !entry ) {
		return;
	}
	unsigned int table = entry->table;
	if ( entry->flags & _DPSetupTexture::TEXT_LOCKED ) {
		if ( entry == lockedEntries[table] ) {
			lockedEntries[table] = entry->next;
			if ( entry->next ) {
				entry->next->prev = NULL;
			}
		} else {
			entry->prev->next = entry->next;
			if ( entry->next ) {
				entry->next->prev = entry->prev;
			}
		}
	} else {
		loadedTextures--;
		unsigned int bucket = GetBucket( entry->key );
		if ( entry == tableTails[table][bucket] ) {
			if ( entry == tables[table][bucket] ) {
				tableTails[table][bucket] = NULL;
				tables[table][bucket] = NULL;
			} else {
				tableTails[table][bucket] = entry->prev;
				tableTails[table][bucket]->next = NULL;
			}
		} else if ( entry == tables[table][bucket] ) {
			tables[table][bucket] = entry->next;
			if ( entry->next ) {
				entry->next->prev = NULL;
			}
		} else {
			entry->next->prev = entry->prev;
			entry->prev->next = entry->next;
		}
		groupCounts[table][bucket >> 4]--;
	}
}

/*
================
D3DLRUTextureManager::MoveEntryToEnd
================
*/
inline void D3DLRUTextureManager::MoveEntryToEnd( _DPSetupTexture *entry ) {
	if ( !entry || ( entry->flags & _DPSetupTexture::TEXT_LOCKED ) ) {
		return;
	}
	if ( entry->next ) {
		unsigned int bucket = GetBucket( entry->key );
		unsigned int table = entry->table;
		if ( entry == tables[table][bucket] ) {
			tables[table][bucket] = entry->next;
			if ( entry->next ) {
				entry->next->prev = NULL;
			}
		} else {
			assert( entry->prev );
			entry->next->prev = entry->prev;
			entry->prev->next = entry->next;
		}
		entry->next = NULL;
		entry->prev = tableTails[table][bucket];
		tableTails[table][bucket]->next = entry;
		tableTails[table][bucket] = entry;
	}
}

/*
================
D3DLRUTextureManager::CreateTextureFormatIDFromSurfaceDesc

The texture key of a surface description, as PrepareTextureForLoading builds it,
with the pixel size in bytes in place of the format's bias and no format
index.
================
*/
// FUNCTION: STBC 0x7D74E0
unsigned int D3DLRUTextureManager::CreateTextureFormatIDFromSurfaceDesc( DDSURFACEDESC2 &desc ) {
	unsigned int widthLog = 0;
	unsigned int heightLog = 0;
	unsigned int value = desc.dwWidth >> 1;
	while ( value ) {
		value >>= 1;
		widthLog++;
	}
	value = desc.dwHeight >> 1;
	while ( value ) {
		value >>= 1;
		heightLog++;
	}

	int bytes = 1;
	switch ( desc.ddpfPixelFormat.dwRGBBitCount ) {
		case 8:
			bytes = 1;
			break;
		case 16:
			bytes = 2;
			break;
		case 24:
			bytes = 3;
			break;
		case 32:
			bytes = 4;
			break;
	}

	bool mipmapped = ( desc.ddsCaps.dwCaps & DDSCAPS_MIPMAP ) ? true : false;

	int aspect = widthLog - heightLog;
	unsigned int aspectBits;
	if ( aspect >= 3 ) {
		aspectBits = 7 << 12;
	} else if ( aspect <= -4 ) {
		aspectBits = 0;
	} else {
		aspectBits = ( aspect + 4 ) << 12;
	}

	int bias = bytes + widthLog + heightLog - 8;
	unsigned int biasBits;
	if ( bias < 0 ) {
		biasBits = 0;
	} else if ( bias >= 15 ) {
		biasBits = 15 << 15;
	} else {
		biasBits = ( bias & 15 ) << 15;
	}

	return biasBits | aspectBits | ( mipmapped ? 0x100 : 0 ) | ( widthLog << 4 ) | heightLog;
}

/*
================
D3DLRUTextureManager::CreateTestTexture

A 16 by 16 texture in the pixel format of a texture stage, for the
device stage given unless it is -1; a palettized one gets a black
palette.
================
*/
// FUNCTION: STBC 0x7D75E0
IDirectDrawSurface7 *D3DLRUTextureManager::CreateTestTexture( NiImage::TexFormat format, int stage ) {
	const NiDDPixelDesc *entry = GetPixelDesc( format );
	if ( !entry ) {
		return NULL;
	}

	DDSURFACEDESC2 desc;
	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	NiDDPixelDesc::GetDDPixelFormat( entry, &desc.ddpfPixelFormat );
	desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
	desc.ddsCaps.dwCaps = TestFlags( TEXTURE_MANAGER_VIDEO_MEMORY ) ? DDSCAPS_VIDEOMEMORY : DDSCAPS_SYSTEMMEMORY;
	desc.ddsCaps.dwCaps |= DDSCAPS_TEXTURE;
	if ( !entry->palettized ) {
		desc.ddsCaps.dwCaps |= DDSCAPS_COMPLEX | DDSCAPS_MIPMAP;
	}
	desc.dwHeight = 16;
	desc.dwWidth = 16;
	if ( stage != -1 ) {
		desc.dwFlags |= DDSD_TEXTURESTAGE;
		desc.dwTextureStage = stage;
	}

	IDirectDrawSurface7 *surface;
	if ( directDraw->CreateSurface( &desc, &surface, NULL ) != DD_OK ) {
		return NULL;
	}

	if ( entry->palettized ) {
		PALETTEENTRY colors[256];
		memset( colors, 0, sizeof( colors ) );
		IDirectDrawPalette *palette = NULL;
		if ( directDraw->CreatePalette( DDPCAPS_8BIT | DDPCAPS_ALLOW256, colors, &palette, NULL ) != DD_OK ) {
			surface->Release();
			return NULL;
		}
		surface->SetPalette( palette );
		palette->Release();
	}
	return surface;
}
