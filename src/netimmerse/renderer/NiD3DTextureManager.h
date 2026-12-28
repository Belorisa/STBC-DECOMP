/*
===============================================================================

	NiD3DTextureManager.h

	The Direct3D texture manager: D3DTextureManager on a DirectDraw object
	and a device.

	Evidence: NiD3DRender's creation (0x7C3480) gets it from 0x7D4950,
	which reuses a manager of the same DirectDraw object found in a static
	map (0x9A1408) or creates one (0x7D5080); the manager is 0xF8 bytes with
	the vtable 0x898B58. The class name is DamageTool.exe's
	(D3DLRUTextureManager::D3DLRUTextureManager, 0x4AB4D0, and its vtable
	slots, paired with 0x7D4B90 and retail's slots by their bodies).

===============================================================================
*/

#ifndef __NID3DTEXTUREMANAGER_H__
#define __NID3DTEXTUREMANAGER_H__

#include "D3DTextureManager.h"
#include "NiD3D7.h"
#include "NiTMap.h"
#include "NiTList.h"
#include "NiDDImage.h"

// what a texture format callback gives back: whether the device has the
// format, and a copy of it (names invented)
struct NiD3DTextureFormatSearch {
	bool					found;
	NiDDPixelDesc *	format;			// allocated; the manager keeps it
};

class D3DLRUTextureManager : public D3DTextureManager {
public:
	virtual unsigned int	GetTextureFormat( NiDDImage *image );
	virtual bool			PreloadTexture( NiDDImage *image );
	virtual bool			PrecacheTexture( NiDDImage *image, bool forceLoad, bool locked, int table );
	virtual IDirectDrawSurface7 *	CreateTestTexture( NiImage::TexFormat format, int stage );
	virtual bool			PurgeTextures( NiDDImage *image, bool purgeLocked, int table );
	virtual bool			PrepareTextureForRendering( int table, NiDDImage *image, NiPointer<NiDDImage> &current, IDirectDrawSurface7 *&surface,
										  bool &changed, bool &mipmapped );
	virtual void			LostSurfaceRestore();
protected:
	virtual					~D3DLRUTextureManager();

	// the entry of a key in the current table; whether it is older than
	// the current frame (DamageTool.exe's name)
	bool					FindCooptableTextureSurface( unsigned int key, _DPSetupTexture *&entry );
public:
	// the hash bucket of a key (name invented; AnimOnly.exe 0x5319C0)
	unsigned int			GetBucket( unsigned int key ) { return ( key >> 11 ) & 0xFF; }

protected:
	// the surface of an image in one of the manager's formats, the
	// description of a texture for it, less the mipmap levels the size
	// limits skip, and the key of the texture: its format, size, aspect
	// and mipmapping (DamageTool.exe's name)
	bool					PrepareTextureForLoading( NiDDImage *image, IDirectDrawSurface7 *&surface, DDSURFACEDESC2 &desc, unsigned int &key );
public:
	// that key from the size's logarithms, the format and mipmapping (name
	// invented; AnimOnly.exe 0x531BC0, D3DTextureManager.cpp, whose only
	// caller is PrepareTextureForLoading)
	unsigned int			MakeKey( unsigned int widthLog, unsigned int heightLog, unsigned int formatIndex, bool mipmapped );
protected:
	// the key of a texture of the description, sized by its bytes per
	// pixel where PrepareTextureForLoading uses the format's bias; nothing in retail
	// calls it
	unsigned int			CreateTextureFormatIDFromSurfaceDesc( DDSURFACEDESC2 &desc );

	// makes or refills the texture of an image from its surface (DamageTool.exe's name)
	bool					GetDestinationTextureSurface( NiDDImage *image, IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc, unsigned int key,
										   _DPSetupTexture *&entry );

	// whether an image can be a texture: its surface is made when its
	// size is not known yet, and both sides are powers of two (DamageTool.exe's name)
	bool					TextureApply( NiDDImage *image );
public:
	// whether a side is a power of two: a member, as AnimOnly.exe 0x531B70
	// (D3DTextureManager.cpp) calls it (name invented)
	bool					IsPowerOfTwo( unsigned int value );

protected:
	// copies a surface into a texture, level by level; cdecl, the device
	// is not used (DamageTool.exe's name)
	static void				UploadTexture( IDirect3DDevice7 *device, IDirectDrawSurface7 *source, IDirectDrawSurface7 *texture );

	// makes the texture of an image and its entry in the current table
	// (DamageTool.exe's name)
	bool					AllocateNewTextureSurface( NiDDImage *image, unsigned int key, IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc,
										   _DPSetupTexture *&entry );

	// gives an image an entry and copies the image into the entry's
	// texture (DamageTool.exe's name)
	bool					CooptGivenTextureSurface( NiDDImage *image, IDirectDrawSurface7 *surface, _DPSetupTexture *entry );

	// the least recently used entry of the current table in a range of
	// bucket groups (DamageTool.exe's name)
	_DPSetupTexture *		FindTextureToEvict( int &low, int &high, bool any );

	// frees the least recently used textures until the texture of an
	// image can be made (DamageTool.exe's name)
	bool					ReplaceExistingTextureSurfaces( NiDDImage *image, unsigned int key, IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc,
										   _DPSetupTexture *&entry, bool any );

	// fills an entry's texture again from its image (DamageTool.exe's name)
	bool					UpdateTexture( _DPSetupTexture *entry, NiDDImage *image );

	// makes the texture of an image (DamageTool.exe's name)
	bool					LoadTexture( NiDDImage *image );

	// returns an entry to the free list (DamageTool.exe's name)
	void					TextureFreeTexture( _DPSetupTexture *entry );

	// takes an entry from the free list, allocating a block when it is
	// empty, for an image in a table (DamageTool.exe's name)
	_DPSetupTexture *		TextureAllocTexture( NiDDImage *image, unsigned int key, int table );
public:

	// links an entry at the end of its bucket (name invented)
	void					LinkEntry( _DPSetupTexture *entry );

	// moves a linked entry to the end of its bucket, the most recently
	// used place (name invented)
	void					MoveEntryToEnd( _DPSetupTexture *entry );

protected:
	// unlinks an entry from its table (DamageTool.exe's name)
	void					TextureRemoveFromActive( _DPSetupTexture *entry );

	// releases an entry's texture and returns the entry to the free list
	// (DamageTool.exe's name)
	void					UnloadTexture( _DPSetupTexture *entry );

							D3DLRUTextureManager();
public:

	// makes a manager; cdecl (DamageTool.exe's name, after its "Attempting to create
	// texture manager" message)
	static D3DLRUTextureManager *	Create( bool multitexture, bool trueColor, IDirectDraw7 *directDraw,
												   IDirect3DDevice7 *device, D3DDEVICEDESC7 &deviceDesc );

	_DPSetupTexture **	tables[2];		// 256 buckets each, by bits 11-18 of the key: the first entry of each
	// lockedEntries-noEviction: names invented from their uses; staged is
	// AnimOnly.exe's (0x530926, D3DTextureManager.cpp: assert( !m_iCurrentStage || m_bStaged ))
	_DPSetupTexture *		lockedEntries[2];	// the entries flagged TEXT_LOCKED, outside the buckets
	_DPSetupTexture **	tableTails[2];	// the last entry of each bucket of tables
	unsigned int *			groupCounts[2];	// 16 counters each: the entries of 16 buckets
	int						textureBytes[2];	// texture bytes of each table (byteCount of its entries)
	bool					noEviction;		// set by a PrecacheTexture without forceLoad: no texture is freed to make room
	bool					staged;		// the second table is in use
	int						currentStage;	// the texture stage: index of tables, lockedEntries-textureBytes and ids (AnimOnly.exe 0x531D29, D3DTextureManager.cpp: assert( iStage == m_iCurrentStage ))
	_DPSetupTexture *		freeEntries;
	NiTList<_DPSetupTexture *> *	entryBlocks;	// the blocks of 0x20 entries
	unsigned int			ids[2];			// from nextId; an image keeps the id of its entry's table

	static unsigned int		nextId;			// the next table id (name invented)
};

#endif /* !__NID3DTEXTUREMANAGER_H__ */
