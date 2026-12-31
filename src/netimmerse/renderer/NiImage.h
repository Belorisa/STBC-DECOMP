/*
===============================================================================

	NiImage.h

	A texture image: a file name or raw pixel data, with the mipmap and
	format preferences a renderer uses when it creates the texture. Each
	renderer derives its own image class (NiDDImage for Direct3D).

	Evidence: the static initializer at 0x7E0950 registers "NiImage" with
	NiObject's NiRTTI as its base; the constructor (0x7E12F0) stores the
	vtable at 0x898D78 (13 slots; slot 12, 0x7E1FE0, returns false) and gives
	each image a serial number from a static counter (0x9783D0); the viewer
	strings (0x7E1AD0) name the members ("m_pURL", "m_spRaw", "m_uiWidth",
	"m_uiHeight", "m_uiMipLevels", "m_uiFlags", "m_ePrefTexFormat",
	"m_fImageScale").

	The NiImage unit lives with the renderer, which uses it.

===============================================================================
*/

#ifndef __NIIMAGE_H__
#define __NIIMAGE_H__

#include "NiObject.h"
#include "NiPointer.h"
#include "NiRawImageData.h"
#include "NiStream.h"
#include "NiTList.h"
#include "NiStreamMacros.h"

class NiRender;

class NiImage;

class NiImage : public NiObject {
public:
	// registers the class's loader once; every unit that includes this
	// header calls it from a static initializer (0x7E0990)
	static int				RegisterLoader();

	// FUNCTION: STBC 0x7E1F70 ?GetRTTI@NiImage@@UBEPBVNiRTTI@@XZ @netimmerse/renderer/NiImage
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// CopyMembers is empty: images are not cloned (DamageTool.exe's name; 0x7E1620)
	NiDeclareClone( NiImage );
public:

	// What LoadBinary (0x7E16B0) reads for CreateFromStream (0x7E1630) and
	// LinkObject (0x7E1790): whether the image names a file, the image already
	// loaded from that file in the same stream, and otherwise the link ID of
	// the raw pixels. CreateFromStream builds it inline (vtable 0x898DAC). The
	// class name is DamageTool.exe's (~LinkRecord 0x442360); the member names
	// are invented.
	// FUNCTION: STBC 0x007E1FA0 ??_GLinkRecord@NiImage@@UAEPAXI@Z @netimmerse/renderer/NiImage
	// FUNCTION: STBC 0x7E1FC0 ??1LinkRecord@NiImage@@UAE@XZ @netimmerse/renderer/NiImage
	class LinkRecord : public NiObject::LinkRecord {
	public:
								LinkRecord() { rawLinkID = 0; external = true; sharedImage = 0; }

		unsigned char			external;		// a bool, saved as a byte: the image names a file rather than linking raw pixels
		NiImage *				sharedImage;	// the stream's image of the same file, NULL for the first
		NiRawImageData *		rawLinkID;
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiImage();

	virtual bool			ReloadFromSource();

	// the preferred texture formats; the viewer strings (0x7E1D10) give
	// the names by value (DamageTool.exe's type name)
	enum TexFormat {
		TEX_RGB555,
		TEX_RGB565,
		TEX_RGB888,
		TEX_RGBA5551,
		TEX_RGBA4444,
		TEX_RGBA8888,
		TEX_PAL8,
		TEX_DEFAULT
	};

	// Create's mipmap and compression arguments (DamageTool.exe's type name;
	// NO and YES are Gamebryo 1.1.2's NiTexture::FormatPrefs::MipFlag's, whose
	// third is MIP_DEFAULT; FLAG_DEFAULT: name invented)
	enum Flag {
		NO,
		YES,
		FLAG_DEFAULT		// what defMipmap or defCompression says
	};

protected:
							NiImage();
public:

	// streaming: an image of a file already loaded by the stream is that
	// image
	static void				CreateFromStream( NiStream &stream, NiObject *&object );

	// the file the image was loaded from, or NULL (Gamebryo lineage: m_pURL)
	char *					GetURL() const;
	// the pixels, when not loaded from a file (name invented)
	NiRawImageData *		GetRawImageData() const;
	unsigned int			GetWidth() const;
	unsigned int			GetHeight() const;
	// the serial number (Gamebryo lineage name, as NiPixelData's;
	// AnimOnly.exe 0x5319E0, which D3DTextureManager.cpp calls)
	unsigned int			GetRevisionID() const;
	// the pixels changed (name invented; AnimOnly.exe 0x513870, which
	// NiD3DRender::EndPaint and DDFramebuffer::SwapBuffers call)
	unsigned int			GetChangeCount() const;	// (name invented; AnimOnly.exe 0x531A00)
	unsigned int			IncChangeCount();
	// whether any of the flag bits are set: bit 1 asks for mipmaps (name
	// invented; AnimOnly.exe 0x518490, which CreateSurface and
	// NiDDImage::CreateDDFromSource call with 2)
	bool					TestFlags( unsigned int mask ) const;
	// clears the flag bits (name invented; AnimOnly.exe 0x410AF0, which the
	// constructor calls)
	void					ResetFlags();
	// sets flag bits (name invented; AnimOnly.exe 0x410B10)
	void					AddFlags( unsigned int flags_ );
	// (name invented, after the viewer string "m_fImageScale".) Retail has no
	// caller; the SDK's STBCExporter.dlu expands it (0x10043E49, 0x1004404B)
	void					SetImageScale( float scale );
	// (name invented.) Retail has no caller; Tennis Masters Series compares an
	// image's format through it before it creates another (0x54CAA5, 0x54CB75)
	TexFormat				GetPrefTexFormat() const;

	static const NiRTTI		rtti;

	// makes the renderer's kind of image; NiD3DRender::Create (0x7C09C0)
	// installs NiDDImage::CreateDDImage, and two functions of the NiImage unit
	// (0x7E0C50, 0x7E1630) call it (DamageTool.exe's name)
	static NiImage *		(*imageCreator)();

	// makes an image of raw pixels through imageCreator (0x7E0D60;
	// DamageTool.exe's name)
	static NiImage *		Create( NiPointer<NiRawImageData> raw, Flag mipmap, TexFormat format, Flag compression );
	// the same for an image file (0x7E0C50)
	static NiImage *		Create( const char *file, Flag mipmap, TexFormat format, Flag compression );

	// what Create does for a mipmap (or compression) argument of FLAG_DEFAULT; the
	// application sets them (DamageTool.exe's names)
	static bool				defMipmap;
	static bool				defCompression;

	// why the last image or surface creation failed: the NiImage unit's
	// creation functions set 4 to 6, NiDDImage's surface creation 11 and
	// 12 (DamageTool.exe's name, of a type of its own there, NiImage::ErType,
	// whose enumerators no build names)
	static unsigned int		lastError;
	static unsigned int		GetError();	// (name invented; AnimOnly.exe 0x531B60)

protected:
	// the pixels of an image file, NULL when it cannot be read; the
	// object is tempRaw, shared by every call (DamageTool.exe's name)
	static NiRawImageData *	ReadImageFile( const char *file );
public:
	// the pixels ReadImageFile reads image files into, shared by every call
	// (DamageTool.exe's name)
	static NiPointer<NiRawImageData>	tempRaw;

protected:
	// the mipmap levels below the top one for a size: the smaller of the
	// two powers of two, 0 when a side is not a power of two
	// (Gamebryo 1.1.2: NiPixelData::ComputeMipmapLevels, which by then counts
	// the top level and takes the larger side)
	static unsigned int		ComputeNumMipmapLevels( unsigned int width, unsigned int height );
public:

	// the preloadRenderers told of each new image; the application adds its
	// renderer (DamageTool.exe's name)
	static NiTList<NiRender *>	preloadRenderers;
	// a position in preloadRenderers that DeleteRendererFromPreloadList moves past the renderer
	// it removes; nothing else in the binary reads it (DamageTool.exe's name)
	static NiTListIterator	preloadIter;

	// the next image's serial number (revisionID), from 1 (DamageTool.exe's name)
	static unsigned int		lastID;

	// DamageTool.exe's ms_uiDefPers, 1 in both builds between lastID and saveURL; nothing in
	// retail reads it
	static unsigned int		defPers;

	// SaveBinary saves the file name of an image that has one rather than
	// its pixels; true unless the application clears it (DamageTool.exe's name)
	static bool				saveURL;
	static void				AddRendererToPreloadList( NiRender *renderer );
	// (Gamebryo lineage name; UtopiaModule's ReleaseRenderer calls it)
	static void				DeleteRendererFromPreloadList( NiRender *renderer );
	// drops every renderer (0x7E1260), and walks them through preloadIter:
	// from the first (0x7E12C0), the next or NULL (0x7E12D0) (DamageTool.exe's
	// names)
	static void				ClearPreloadList();
	static void				BrowsePreloadList();
	static NiRender *		NextPreloaded();
protected:
	// the default creation function: a plain image (0x7E1500)
	static NiImage *		CreateNiImage();
public:

	// the image file, as a standardized copy (name invented after GetURL)
	void					SetURL( const char *file );
	// the pixels (DamageTool.exe's name)
	void					SetRawData( NiRawImageData *raw_ );
	// a copy of the pixels, NULL when there are none or the copy fails (DamageTool.exe's name)
	NiRawImageData *		DuplicateRawImageData();

	// tells every renderer of the image (their slot 53); false as soon as
	// one refuses it (DamageTool.exe's name)
	bool					PreloadImage();
	// turns the image's file into a NIF file of its pixels beside it and
	// takes that file instead; false when the file cannot be read (DamageTool.exe's name; 0x7E0F30)
	bool					ConvertSourceToNIF();

	// the viewer string of a texture format: the prefix and the format's name
	static char *			GetViewerString( const char *prefix, TexFormat format );

protected:
	char *					url;			// the image file
	NiPointer<NiRawImageData>	raw;		// the pixels, when not loaded from a file
	unsigned int			width;
	unsigned int			height;
	unsigned int			mipLevels;

public:
	unsigned int			revisionID;		// a serial number, unique per image (name invented after GetRevisionID)
	unsigned int			changeCount;	// raised whenever the pixels change (the renderer's frame buffer presents, the game's image edits), so the texture manager fills the texture again (name invented)

protected:
	unsigned int			flags;
	TexFormat				prefTexFormat;	// TEX_DEFAULT, TEX_PAL8, TEX_RGBA8888, ...
	float					imageScale;		// 128.5 at construction
};

NiRegisterStream( NiImage );

// The bodies stand behind the registration, as NiRawImageData's do in retail and
// as ReloadFromSource's copy does (AnimOnly.exe's object has it behind AddFlags')

/*
================
NiImage::GetURL
================
*/
inline char *NiImage::GetURL() const {
	return url;
}

/*
================
NiImage::GetRawImageData
================
*/
inline NiRawImageData *NiImage::GetRawImageData() const {
	return raw;
}

/*
================
NiImage::GetWidth
================
*/
inline unsigned int NiImage::GetWidth() const {
	return width;
}

/*
================
NiImage::GetHeight
================
*/
inline unsigned int NiImage::GetHeight() const {
	return height;
}

/*
================
NiImage::GetRevisionID
================
*/
inline unsigned int NiImage::GetRevisionID() const {
	return revisionID;
}

/*
================
NiImage::GetChangeCount
================
*/
inline unsigned int NiImage::GetChangeCount() const {
	return changeCount;
}

/*
================
NiImage::IncChangeCount
================
*/
inline unsigned int NiImage::IncChangeCount() {
	return ++changeCount;
}

/*
================
NiImage::TestFlags

Written as the SDK's debug NetImmerse 3.1 compiles it (AnimOnly.exe
0x518490).
================
*/
inline bool NiImage::TestFlags( unsigned int mask ) const {
	return ( flags & mask ) ? true : false;
}

/*
================
NiImage::ResetFlags
================
*/
inline void NiImage::ResetFlags() {
	flags = 0;
}

/*
================
NiImage::AddFlags
================
*/
inline void NiImage::AddFlags( unsigned int flags_ ) {
	flags |= flags_;
}

/*
================
NiImage::SetImageScale
================
*/
inline void NiImage::SetImageScale( float scale ) {
	imageScale = scale;
}

/*
================
NiImage::GetPrefTexFormat
================
*/
inline NiImage::TexFormat NiImage::GetPrefTexFormat() const {
	return prefTexFormat;
}

/*
================
NiImage::GetError
================
*/
inline unsigned int NiImage::GetError() {
	return lastError;
}

/*
================
NiImage::ReloadFromSource

A plain image has nothing to reload.
================
*/
// FUNCTION: STBC 0x7E1FE0 ?ReloadFromSource@NiImage@@UAE_NXZ @netimmerse/renderer/NiImage
inline bool NiImage::ReloadFromSource() {
	return false;
}

#endif /* !__NIIMAGE_H__ */
