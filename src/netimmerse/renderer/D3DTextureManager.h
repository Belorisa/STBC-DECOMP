/*
===============================================================================

	D3DTextureManager.h

	The abstract texture manager: the texture memory budget, the texture
	format preferences and the texture stage bindings. The renderer's
	Direct3D texture manager derives from it.

	Evidence: the constructor (0x7D45E0) stores the vtable at 0x898B34 (9
	slots: slot 0 at 0x7D7B70, slots 1-7 _purecall, slot 8 the scalar
	deleting destructor 0x7D4680), sets the four 0x4000 limits at 0x78-0x84
	and the 1 at 0xA0, and adds the manager to a static list (0x9A1400).
	NiD3DRender's destructor ("(Shutdown): Destroying texture manager")
	releases it through the reference count at 0xB4. The class name is
	DamageTool.exe's (D3DTextureManager::D3DTextureManager, 0x4AAF20,
	byte-identical to 0x7D45E0), and AnimOnly.exe's asserts name the file
	D3DTextureManager.cpp.

===============================================================================
*/

#ifndef __D3DTEXTUREMANAGER_H__
#define __D3DTEXTUREMANAGER_H__

#include <assert.h>
#include <stddef.h>

#include "NiD3D7.h"
#include "NiImage.h"
#include "NiPointer.h"
#include "NiTMap.h"
#include "NiTSimpleList.h"

class NiDDImage;
class NiDDPixelDesc;
class NiObject;

class D3DTextureManager;

// the static list of every texture manager (DamageTool.exe:
// NiTSimpleList<D3DTextureManager *>::AddHead, 0x4AE200)
typedef NiTSimpleList<D3DTextureManager *>	NiTextureManagerList;

// the entries a manager allocates at once
#define ENTRY_BLOCK_SIZE		0x20

// the kinds of texture format a manager looks for in its device, by their
// bits per channel (names invented)
enum textureFormat_t {
	TEXTURE_FORMAT_555,
	TEXTURE_FORMAT_565,
	TEXTURE_FORMAT_888,
	TEXTURE_FORMAT_1555,
	TEXTURE_FORMAT_4444,
	TEXTURE_FORMAT_8888,
	TEXTURE_FORMAT_PALETTE8,
	NUM_TEXTURE_FORMATS
};

// the flags at 0xA8 (names invented)
enum textureManagerFlags_t {
	TEXTURE_MANAGER_VIDEO_MEMORY	= 0x01,		// D3DDEVCAPS_TEXTUREVIDEOMEMORY: textures in video memory
	TEXTURE_MANAGER_SQUARE			= 0x02,		// D3DPTEXTURECAPS_SQUAREONLY
	TEXTURE_MANAGER_TRUE_COLOR		= 0x04		// the renderer's true colour choice, passed on to NiDDImage::GetDDSurface
};

class D3DTextureManager {
public:
	// A texture the manager made for an image: a node of one of the
	// manager's hash tables (by the key at 0x0C), or of its free list, both
	// chained through next. The constructor allocates them 0x20 at a time.
	// The name is DamageTool.exe's (D3DTextureManager::_DPSetupTexture, which
	// FindTextureToEvict returns and GetDestinationTextureSurface fills).
	// destSurf, flags and TEXT_LOCKED are AnimOnly.exe's (0x530926 and
	// 0x52FB7E, D3DTextureManager.cpp: assert( pText->pDestSurf ) and
	// assert( !(pText->uiFlags & DPSetupTexture::TEXT_LOCKED) )); the other
	// member names are invented.
	struct _DPSetupTexture {
		enum {
			TEXT_LOCKED		= 0x02		// precached to stay: out of the buckets, in the manager's lockedEntries list
		};

		IDirectDrawSurface7 *	destSurf;		// released when the entry is freed
		unsigned int		table;			// which of the manager's tables holds it
		unsigned int		flags;			// 1 mipmapped, TEXT_LOCKED, 4 with alpha
		unsigned int		key;
		NiDDImage *			image;
		unsigned int		revisionID;		// the image's GetRevisionID (name invented)
		int					changeCount;	// the image's changeCount when the texture was filled; -1 after LostSurfaceRestore (name invented)
		unsigned int		lastUsedFrame;	// the manager's frameCount when it was last drawn with (name invented)
		unsigned int		byteCount;		// the texture's size in bytes (name invented)
		_DPSetupTexture *	next;
		_DPSetupTexture *	prev;
	};

	virtual void			NextFrame();
	// the texture of an image, made on first use (0x7D52B0 in the Direct3D
	// manager)
	virtual unsigned int	GetTextureFormat( NiDDImage *image ) = 0;
	virtual bool			PreloadTexture( NiDDImage *image ) = 0;
	virtual bool			PrecacheTexture( NiDDImage *image, bool forceLoad, bool locked, int table ) = 0;
	// a small texture of one of the pixel formats (textureFormats), NULL when
	// there is none; the pipeline tests multitexturing with them
	virtual IDirectDrawSurface7 *	CreateTestTexture( NiImage::TexFormat format, int stage ) = 0;
	// purges what the manager holds for an image, or for every image when
	// it is NULL (see Release, NiD3DRender::PurgeImage)
	virtual bool			PurgeTextures( NiDDImage *image, bool purgeLocked, int table ) = 0;
	// the texture of an image for a device stage, given the stage's current
	// texture: whether the stage needs it set, and whether it has mipmaps;
	// false when there is none (see D3DTexturePipeline::LoadTwoTextures)
	virtual bool			PrepareTextureForRendering( int table, NiDDImage *image, NiPointer<NiDDImage> &current, IDirectDrawSurface7 *&surface,
										  bool &changed, bool &mipmapped ) = 0;
	virtual void			LostSurfaceRestore() = 0;
protected:
	virtual					~D3DTextureManager();

							D3DTextureManager();

	// finds the device's format of each kind, keeping and registering it;
	// false when the device has none or a query fails (DamageTool.exe's name, 0x4A9DA0)
	bool					TextureFormatInit( IDirect3DDevice7 *device );
public:

	// the manager of a DirectDraw object, shared when the renderer asks for
	// multitexturing (DamageTool.exe's name, 0x4AB290)
	static D3DTextureManager *	Create( bool multitexture, bool trueColor, IDirectDraw7 *directDraw,
										IDirect3DDevice7 *device, D3DDEVICEDESC7 &deviceDesc, bool hardware );

	// releases an owner's reference: the last one deletes the manager, any
	// other purges every texture the manager holds (name invented)
	void					Release();

	// takes an owner's reference and purges every texture the manager
	// holds, as Release does for any reference but the last (name invented)
	void					AddReference() { refCount++; PurgeTextures( 0, true, -1 ); }

	// whether any of the flags at 0xA8 are set (name invented; AnimOnly.exe
	// 0x513F50, which D3DTextureManager.cpp and NiD3DRender::CreateDeviceAndBuffers
	// call with one TEXTURE_MANAGER_ bit)
	bool					TestFlags( unsigned int mask ) const { return ( flags & mask ) != 0; }
	// (names invented; AnimOnly.exe 0x531990, 0x531960)
	void					SetFlags( unsigned int mask ) { flags |= mask; }
	void					ClearFlags( unsigned int mask ) { flags &= ~mask; }
	void					ResetFlags() { flags = 0; }		// (AnimOnly.exe 0x531840; name after NiImage's)

	// whether the device has a texture format with alpha (name invented;
	// AnimOnly.exe 0x513F00)
	bool					SupportsAlpha() const {
								return formatAvailable[TEXTURE_FORMAT_4444] || formatAvailable[TEXTURE_FORMAT_1555]
									|| formatAvailable[TEXTURE_FORMAT_8888];
							}

	// every texture manager (name invented; AnimOnly.exe 0x513DF0)
	static NiTextureManagerList *	GetManagerList() { return &managerList; }

	// the renderer's reads and writes of the manager (names invented;
	// AnimOnly.exe 0x513B80, 0x513DD0, 0x513D80): the device's pixel format
	// of each kind, mipmapSkipLevel, and maxTextureWidth and maxTextureHeight set together
	// where the value does not exceed their limits
	const NiDDPixelDesc **	GetTextureFormats() { return textureFormats; }
	// (AnimOnly.exe 0x5321E0, which CreateTestTexture calls)
	const NiDDPixelDesc *	GetPixelDesc( unsigned int format ) const { return textureFormats[format]; }
	unsigned int			GetMipmapSkipLevel() const { return mipmapSkipLevel; }
	// (names invented; AnimOnly.exe 0x513D40, 0x513D60, 0x513CF0)
	unsigned int			GetStatus() const { return status; }
	void					SetMipmapSkipLevel( unsigned int value ) { mipmapSkipLevel = value; }
	bool					GetTextureStats( unsigned int *loaded, unsigned int *used, unsigned int *created, unsigned int *evicted ) const {
								*loaded = loadedTextures;
								*used = usedTextures;
								*created = newTextures;
								*evicted = evictedTextures;
								return true;
							}
	void					SetMaxTextureSize( unsigned int value ) {
								if ( value <= deviceMaxTextureWidth ) {
									maxTextureWidth = value;
								}
								if ( value <= deviceMaxTextureHeight ) {
									maxTextureHeight = value;
								}
							}

	unsigned int			unknown04;			// nothing reads or writes it
	// Member names invented from their uses, except where noted. The
	// statistics follow the renderer's slots that read them: GetTextureStats'
	// arguments in the Gamebryo lineage (Gamebryo 1.2.2: NiRenderer::
	// GetTextureStats( uiLoadedTextures, uiUsedTextures, uiStateChanges,
	// uiNewTextures, uiEvictedTextures, ... ), in this order),
	// GetTextureManagerStatus, SetMipmapSkipLevel and SetMaxTextureSize.
	const NiDDPixelDesc *	textureFormats[NUM_TEXTURE_FORMATS];	// the device's format of each kind; NULL when it has none
	unsigned int			sizeShifts[NUM_TEXTURE_FORMATS];	// log2 of its bytes per pixel
	bool					formatAvailable[NUM_TEXTURE_FORMATS];	// the device has the format
	_DPSetupTexture		invalidEntry;		// zeroed: the entry of an image that cannot be a texture
	_DPSetupTexture *		invalidTexture;		// &invalidEntry: the renderer data of such an image
	unsigned int			maxTextureWidth;		// 0x4000 at construction; SetMaxTextureSize
	unsigned int			maxTextureHeight;		// 0x4000 at construction; SetMaxTextureSize
	unsigned int			deviceMaxTextureWidth;	// 0x4000 at construction, then D3DDEVICEDESC7::dwMaxTextureWidth: the limit of maxTextureWidth
	unsigned int			deviceMaxTextureHeight;	// 0x4000 at construction, then dwMaxTextureHeight: the limit of maxTextureHeight
	unsigned int			mipmapSkipLevel;	// the largest mipmap levels a texture skips
	unsigned int			loadedTextures;		// textures in the tables
	unsigned int			usedTextures;		// of the current frame
	unsigned int			stateChanges;		// cleared each frame; nothing counts it
	unsigned int			newTextures;		// of the current frame
	unsigned int			evictedTextures;	// of the current frame
	unsigned int			status;				// 1 each frame, with bits for how textures were made room for
	unsigned int			frameCount;			// counts NextFrame
	unsigned int			flags;				// TEXTURE_MANAGER_
	IDirectDraw7 *			directDraw;		// the key of the manager maps; released by the destructor
	IDirect3DDevice7 *		device;			// released by the destructor
	int						refCount;

	// the managers of each DirectDraw object, by Create's last argument; the
	// destructor (0x7D46A0) removes a manager from both (DamageTool.exe's
	// ms_HWManagers and ms_SWManagers)
	static NiTMap<IDirectDraw7 *, D3DTextureManager *>	hwManagers;
	static NiTMap<IDirectDraw7 *, D3DTextureManager *>	swManagers;

	// every texture manager; behind the maps, as retail's template copies
	// stand (0x7D7880-0x7D78D0, then AddHead, 0x7D78E0)
	static NiTextureManagerList	managerList;

	// the next table id (DamageTool.exe's ms_uiNextManagerID)
	static unsigned int		nextManagerID;
};

/*
================
D3DTextureManager::NextFrame

Starts a new frame: clears the per-frame counters. Inline: AnimOnly.exe keeps
its copy (0x5317D0, slot 0 of the vtable 0x6B0F40) among D3DTextureManager.cpp's
inline copies, beside the deleting destructor's.
================
*/
// FUNCTION: STBC 0x7D7B70 ?NextFrame@D3DTextureManager@@UAEXXZ @netimmerse/renderer/D3DTextureManager
inline void D3DTextureManager::NextFrame() {
	frameCount++;
	stateChanges = 0;
	newTextures = 0;
	usedTextures = 0;
	evictedTextures = 0;
	status = 1;
}

/*
================
D3DTextureManager::Release

Its assert is the debug NetImmerse 3.1's (AnimOnly.exe 0x5135D0,
D3DTextureManager.h line 38).
================
*/
inline void D3DTextureManager::Release() {
	assert( refCount > 0 );
	if ( --refCount == 0 ) {
		delete this;
	} else {
		PurgeTextures( 0, true, -1 );
	}
}

#endif /* !__D3DTEXTUREMANAGER_H__ */
