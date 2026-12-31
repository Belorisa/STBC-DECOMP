/*
===============================================================================

	NiRawImageData.h

	An image's raw pixels: a format, a size, the strides of a pixel and of
	a row, the pixel buffer and, for a palettized image, its palette of 256
	entries.

	Evidence: the vtable at 0x898D44 holds NiObject's 12 slots and adds
	none (it is followed by its load record's vtable, 0x898D74); its
	CreateClone (0x7E0300) returns the image itself. The viewer strings
	(0x7E0590) name the members "m_eFormat" ("FORMAT_PALETTIZED",
	"FORMAT_RGB", "FORMAT_RGBA"), "m_uiWidth", "m_uiHeight",
	"m_uiPixelStride", "m_uiRowStride", "m_pPal" and "m_pData" at 0x08 to
	0x20. The constructors (0x7DE3E0, 0x7DE420) and the stream (0x7E0400)
	size the image through 0x7DE4A0, which allocates the palette (0x400
	bytes) and the pixels (through 0x8221F0, freed by 0x822210). NiImage
	reads the files of its images into one; the D3D renderer converts it
	to and from surface memory. The names of the members are the viewer
	strings' without the prefixes; the method names are invented.

===============================================================================
*/

#ifndef __NIRAWIMAGEDATA_H__
#define __NIRAWIMAGEDATA_H__

#include "NiObject.h"
#include "NiPixelDesc.h"
#include "NiStream.h"
#include "NiStreamMacros.h"

class NiFile;

/*
================
NiPaletteEntry

A palette entry: four bytes, cleared on construction (the palette's
allocation clears each). The name is invented.
================
*/
struct NiPaletteEntry {
							NiPaletteEntry() { red = 0; green = 0; blue = 0; alpha = 0; }

	unsigned char			red;
	unsigned char			green;
	unsigned char			blue;
	unsigned char			alpha;
};

// FUNCTION: STBC 0x7E0900 ??_GNiRawImageData@@UAEPAXI@Z @netimmerse/NiRawImageData
class NiRawImageData : public NiObject {
public:
	// FUNCTION: STBC 0x7E08F0 ?GetRTTI@NiRawImageData@@UBEPBVNiRTTI@@XZ @netimmerse/NiRawImageData
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// CopyMembers is empty: an image is shared by its clones (DamageTool.exe's name; 0x7E0310)
	NiDeclareClone( NiRawImageData );
public:

	/*
	================
	NiRawImageData::LinkRecord

	The record CreateFromStream hands the stream: NiObject's link ID under a vtable
	of its own (0x898D74). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x7E03D0 ??_GLinkRecord@NiRawImageData@@UAEPAXI@Z @netimmerse/NiRawImageData
	// FUNCTION: STBC 0x7E03F0 ??1LinkRecord@NiRawImageData@@UAE@XZ @netimmerse/NiRawImageData
	class LinkRecord : public NiObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiRawImageData();

	// the pixel formats ("m_eFormat")
	enum Format {
		FORMAT_PALETTIZED,		// one byte per pixel, indexing the palette
		FORMAT_RGB,				// three bytes per pixel
		FORMAT_RGBA				// four bytes per pixel
	};

	// an empty RGB image
							NiRawImageData();
							NiRawImageData( Format format_, unsigned int width_, unsigned int height_ );

	// reallocates the image for a format and size, keeping it when they do
	// not change; false when an allocation fails
	bool					Reset( Format format_, unsigned int width_, unsigned int height_ );

	// a copy of another image's format, size, palette and pixels
	bool					Copy( const NiRawImageData *source );

	// resizes the pixels to a size that fits the buffer; false when it
	// does not
	bool					Downsize( unsigned int width_, unsigned int height_ );

	// a copy of another image at a new size, each pixel the nearest to its
	// place in the source
	bool					Resize( const NiRawImageData *source, unsigned int newWidth, unsigned int newHeight );

	// reduces the pixels of another image into these
	bool					Halve( const NiRawImageData *source );

	// a new RGBA image from two of one size: the color of the first and
	// the first channel of the second as alpha; NULL when they differ or
	// either is missing
	static NiRawImageData *	MergeColorAndAlpha( const NiRawImageData *color, const NiRawImageData *alpha );

	// takes over another image's format, size and pixels; the other image
	// keeps no buffers
	void					KidnapDataFrom( NiRawImageData *source );

	// copies the pixels, converted to a pixel format, into locked surface
	// memory of a pitch
	bool					ConvertToFormattedData( const NiPixelDesc &format, unsigned int pitch, unsigned char *bits );
	// takes the pixels of locked surface memory of a pixel format, pitch
	// and size (NiDDBufferImage::CopyBufferToRawData reads a frame buffer with it)
	bool					ConvertFromFormattedData( const NiPixelDesc &format, unsigned int pitch, unsigned int width, unsigned int height,
										   const unsigned char *bits );

	// an RGBA copy of another image, the alpha of each pixel keyAlpha when
	// its color lies within the ranges given, else alpha (DamageTool.exe's
	// name)
	bool					ConvertColorkeyToAlpha( const NiRawImageData *source, unsigned char redMin, unsigned char redMax,
										   unsigned char greenMin, unsigned char greenMax, unsigned char blueMin,
										   unsigned char blueMax, unsigned char keyAlpha, unsigned char alpha );

	// copies another image from a column and row on into this one's top
	// left corner, converting the format; alpha (0 to 1) fills an RGBA
	// image from an RGB or palettized one
	bool					Blt( const NiRawImageData *source, unsigned int x, unsigned int y, float alpha );

	// the fields (Gamebryo lineage: NiPixelData's accessors)
	unsigned int			GetWidth() const;
	unsigned int			GetHeight() const;
	unsigned int			GetPixelStride() const;
	unsigned int			GetRowStride() const;
	Format					GetFormat() const;
	NiPaletteEntry *		GetPalette() const;
	const unsigned char *	GetPixels() const;
	unsigned char *			GetPixels();
	// the pixel at a column and row; NiFrameRate's digit textures call the
	// out-of-line copy 0x7BC990 (DamageTool.exe's symbol: operator(); the
	// const overload as Gamebryo's NiPixelData has it)
	const unsigned char *	operator()( unsigned int x, unsigned int y ) const;
	unsigned char *			operator()( unsigned int x, unsigned int y );

	// the "%s = FORMAT_..." viewer string of a format
	static char *			GetViewerString( const char *prefix, Format format_ );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the formats of the raw formats (DamageTool.exe's names)
	static const NiPixelDesc	PALETTIZED_DESC;
	static const NiPixelDesc	RGB_DESC;
	static const NiPixelDesc	RGBA_DESC;

protected:
	// the image file readers fill the image in place
	friend bool				NiReadBMP( NiFile &file, NiRawImageData *image );
	friend bool				NiReadSGI( NiFile &file, NiRawImageData *image );
	friend bool				NiReadTGA( NiFile &file, NiRawImageData *image );

	// the pixel buffer of a size in bytes, and its release (defined in
	// another unit, 0x8221F0 and 0x822210)
	void					AllocateImage( unsigned int size );
	void					FreeImage();

	Format					format;
	unsigned int			width;
	unsigned int			height;
	unsigned int			pixelStride;	// bytes per pixel
	unsigned int			rowStride;		// bytes per row
	NiPaletteEntry *		palette;		// 256 entries for a palettized image, else NULL
	unsigned char *			data;
};

NiRegisterStream( NiRawImageData );

// The bodies stand behind the registration: NiFrameRate keeps its copy of
// operator() (0x7BC990) between this class's (0x7BC980) and NiImage's
// (0x7BC9B0). The accessors' order is that of AnimOnly.exe's copies (0x40E5F0
// to 0x40E6D0) and of Gamebryo's NiPixelData.inl.

/*
================
NiRawImageData::GetWidth
================
*/
inline unsigned int NiRawImageData::GetWidth() const {
	return width;
}

/*
================
NiRawImageData::GetHeight
================
*/
inline unsigned int NiRawImageData::GetHeight() const {
	return height;
}

/*
================
NiRawImageData::GetPixelStride
================
*/
inline unsigned int NiRawImageData::GetPixelStride() const {
	return pixelStride;
}

/*
================
NiRawImageData::GetRowStride
================
*/
inline unsigned int NiRawImageData::GetRowStride() const {
	return rowStride;
}

/*
================
NiRawImageData::GetFormat
================
*/
inline NiRawImageData::Format NiRawImageData::GetFormat() const {
	return format;
}

/*
================
NiRawImageData::GetPalette
================
*/
inline NiPaletteEntry *NiRawImageData::GetPalette() const {
	return palette;
}

/*
================
NiRawImageData::GetPixels
================
*/
inline const unsigned char *NiRawImageData::GetPixels() const {
	return data;
}

/*
================
NiRawImageData::GetPixels
================
*/
inline unsigned char *NiRawImageData::GetPixels() {
	return data;
}

/*
================
NiRawImageData::operator()

The row's offset first, as in AnimOnly.exe's copy (0x466AA0) and in
Gamebryo's NiPixelData.
================
*/
inline const unsigned char *NiRawImageData::operator()( unsigned int x, unsigned int y ) const {
	return data + y * rowStride + x * pixelStride;
}

/*
================
NiRawImageData::operator()
================
*/
// FUNCTION: STBC 0x7BC990 ??RNiRawImageData@@QAEPAEII@Z @netimmerse/NiFrameRate
inline unsigned char *NiRawImageData::operator()( unsigned int x, unsigned int y ) {
	return data + y * rowStride + x * pixelStride;
}

#endif /* !__NIRAWIMAGEDATA_H__ */
