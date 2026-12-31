/*
===============================================================================

	NiDDImage.h

	The Direct3D renderer's image: an NiImage with the DirectDraw surfaces
	made from it, one per renderer that uses it. NiDDBufferImage is the image
	of a frame buffer's own front or back surface.

	Evidence: the static initializers at 0x7C4CC0 and 0x7C4D00 register
	"NiDDImage" (base NiImage) and "NiDDBufferImage" (base NiDDImage); the
	creation functions allocate 0x5C bytes (0x7C6490) and 0x60 bytes
	(0x7C6C40) and store the vtables at 0x898A7C and 0x898AB4 (14 slots each:
	NiImage's 13 and a new slot 13); the destructor (0x7C4F50) empties the
	surface list at 0x30, releasing each surface, and removes the image from
	the static list of images (0x9A11E8) that the constructor adds it to.

===============================================================================
*/

#ifndef __NIDDIMAGE_H__
#define __NIDDIMAGE_H__

#include "NiImage.h"
#include "NiTList.h"
#include "NiD3D7.h"

class NiPixelDesc;
class NiDDPixelDesc;
class NiRawImageData;

// a surface made from the image (name invented)
class NiDDImageSurface {
public:
	IDirectDrawSurface7 *	surf;			// AnimOnly.exe 0x517307 (NiDDImage.cpp): assert( pImSurf->pSurf )
	unsigned int			format;			// the surface's NiDDPixelDesc index
	IDirectDraw7 *			directDraw;		// the DirectDraw object of the surface
	bool					needsReload;	// set for every surface by ReloadFromSource: filled again from the pixels on its next use (name invented)
};

// the texture entry of the image in one texture manager table. NiDDImage
// embeds the first one, which also heads the chain of the others (name
// invented)
class NiDDImageBlock {
public:
	void *					entry;			// the renderer's data: a D3DTextureManager::_DPSetupTexture
	unsigned int			entryId;		// the id of the manager table that holds entry
	NiDDImageBlock *		next;
};

// the record at NiDDImage's 0x58: the destructor frees its buffer at 0x04,
// then the record (layout from the destructor; name invented)
class NiDDImageBuffer {
public:
							~NiDDImageBuffer() { delete [] buffer; }

	unsigned int			format;			// the NiDDPixelDesc index of the pixels
	unsigned char *			buffer;
};

class NiDDImage : public NiImage {
public:
	// FUNCTION: STBC 0x7C75C0 ?GetRTTI@NiDDImage@@UBEPBVNiRTTI@@XZ @netimmerse/renderer/NiDDImage
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

protected:
	virtual					~NiDDImage();
public:

	virtual bool			ReloadFromSource();
protected:
	virtual bool			ClearImages( IDirectDraw7 *directDraw );	// releases the surfaces

							NiDDImage();
public:

	// the image's texture entry in the manager table of an id; NULL when
	// it has none (name invented). As plain data, as SetRendererData takes it: this header
	// doesn't see D3DTextureManager, whose four static members DamageTool.exe's NiDDImage and
	// D3DRenderState objects don't count
	void *					GetEntry( unsigned int id ) const;

	// sets the image's texture entry in the manager table of an id (DamageTool.exe's name)
	void					SetRendererData( unsigned int id, void *entry_ );

	// drops the texture entries of a manager table from every image (DamageTool.exe's name)
	static void				ClearAllRenderData( unsigned int id );

protected:
	// a system-memory texture surface of the image's size in a format,
	// with the image's mipmaps when it wants them (DamageTool.exe's name);
	// the bool is not read (its name and the callers' unused, below: name invented)
	bool					CreateDDSurf( IDirectDraw7 *directDraw, const NiDDPixelDesc &format,
										   IDirectDrawSurface7 *&surface, bool unused );
public:

	// iteration over the surfaces, through the image's own position
	IDirectDrawSurface7 *	FirstDDSurface();
	IDirectDrawSurface7 *	NextDDSurface();
	// writes the first surface and its mipmaps to a file (DamageTool.exe's name)
	bool					WriteFormattedData( const char *name );

	// the surface of the image for a DirectDraw object in one of the
	// manager's pixel formats, made when there is none, and its format;
	// false when there is none (DamageTool.exe's name). unused, here and
	// below, only goes down to CreateDDSurf, which ignores it (name invented)
	bool					GetDDSurface( IDirectDraw7 *directDraw, const NiDDPixelDesc **formats, bool trueColor, bool unused,
										   IDirectDrawSurface7 *&surface, const NiDDPixelDesc *&format );

	// the surface of the image for a DirectDraw object in a pixel format,
	// made when there is none (DamageTool.exe's name)
	bool					GetDDSurface( IDirectDraw7 *directDraw, const NiDDPixelDesc *format, bool unused,
										   IDirectDrawSurface7 *&surface );

protected:
	// makes the image's surface from its buffer (formatted) or from its
	// pixels; with no single format, in the first of the formats that works
	bool					CreateDDFromFormatted( IDirectDraw7 *directDraw, const NiDDPixelDesc *&format, bool unused,
										   IDirectDrawSurface7 *&surface, const NiDDPixelDesc *single,
										   const NiDDPixelDesc **formats );
	bool					CreateDDFromSource( IDirectDraw7 *directDraw, const NiDDPixelDesc *&format, bool unused,
										   IDirectDrawSurface7 *&surface, const NiDDPixelDesc *single,
										   const NiDDPixelDesc **formats, bool trueColor );

	// copies raw pixels into a surface and its mipmap levels
	bool					CopyExtRawDataToDDSurface( NiRawImageData *raw, const NiDDPixelDesc &format, IDirectDrawSurface7 *surface );

	// fills a marked surface again from the image's pixels; preferRaw takes
	// the raw pixels in memory before the image file (name invented)
	bool					ReloadDDFromSource( const NiDDPixelDesc *format, IDirectDrawSurface7 *surface, bool preferRaw );
public:

	// NiImage's creation function (0x7C6490)
	static NiImage *		CreateDDImage();
	// has NiImage create images of this class (name invented; AnimOnly.exe
	// 0x5130B0, which NiD3DRender::NiUseDirect3D calls)
	static void				SetImageCreator() { imageCreator = CreateDDImage; }
	// an image read from a file of raw pixels (DamageTool.exe's name)
	static NiDDImage *		CreateFromFormattedData( const char *filename );

	// runs slot 13 on every image, when the DirectDraw object goes (DamageTool.exe's name)
	static bool				ClearAllDDImages( IDirectDraw7 *directDraw );

	static const NiRTTI		rtti;

protected:
	NiTList<NiDDImageSurface *>	surfaces;
	NiTListIterator			surfacePos;	// the iteration's position
	NiDDImageBlock			entries;		// the entry in the first table to ask (entryId 0 for none), heading the
											// chain of the entries in other tables (name invented)
	NiDDImageBuffer *		formatted;		// freed by the destructor (AnimOnly.exe 0x516532, NiDDImage.cpp: m_pFormatted)

	static NiTList<NiDDImage *>	allImages;	// every live NiDDImage
	static unsigned int		numAllocated;	// live NiDDImages (DamageTool.exe: ms_uiNumAllocated)
};

class NiDDBufferImage : public NiDDImage {
public:
	// FUNCTION: STBC 0x7C75D0 ?GetRTTI@NiDDBufferImage@@UBEPBVNiRTTI@@XZ @netimmerse/renderer/NiDDImage
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

protected:
	virtual					~NiDDBufferImage();

	virtual bool			ClearImages( IDirectDraw7 *directDraw );
public:

							NiDDBufferImage() { bufferSurface = NULL; }

	bool					GetDDSourceSurface( IDirectDrawSurface7 *&surface );

	// reads the frame buffer surface's pixels into raw pixels; false when
	// there is no surface or it cannot be read
	bool					CopyBufferToRawData( NiRawImageData *raw );

	// the image of a frame buffer's surface; NULL without a surface
	static NiDDBufferImage *	Create( IDirectDrawSurface7 *surface, IDirectDraw7 *directDraw );

	static const NiRTTI		rtti;

protected:
	NiDDImageSurface *		bufferSurface;	// the frame buffer surface's record, also in the surface list (name invented)
};

/*
================
NiDDImage::GetEntry

As the debug copy has it (AnimOnly.exe 0x531AF0).
================
*/
inline void *NiDDImage::GetEntry( unsigned int id ) const {
	if ( id == entries.entryId ) {
		return entries.entry;
	}
	if ( entries.next ) {
		NiDDImageBlock *block = entries.next;
		do {
			if ( id == block->entryId ) {
				return block->entry;
			}
			block = block->next;
		} while ( block );
	}
	return NULL;
}

/*
================
NiDDImage::SetRendererData

The walk is a while, as in the SDK's debug copy (AnimOnly.exe 0x531A20).
================
*/
// FUNCTION: STBC 0x7D7B00 @netimmerse/renderer/D3DTextureManager
inline void NiDDImage::SetRendererData( unsigned int id, void *entry_ ) {
	if ( id == entries.entryId ) {
		entries.entry = entry_;
		return;
	}
	if ( entries.entryId ) {
		NiDDImageBlock *block = entries.next;
		while ( block ) {
			if ( id == block->entryId ) {
				block->entry = entry_;
				return;
			}
			block = block->next;
		}
		block = new NiDDImageBlock;
		block->next = entries.next;
		block->entryId = id;
		block->entry = entry_;
		entries.next = block;
		return;
	}
	entries.entryId = id;
	entries.entry = entry_;
}

#endif /* !__NIDDIMAGE_H__ */
