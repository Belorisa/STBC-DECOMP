/*
===============================================================================

	NiPixelDesc.h

	A pixel format's fields: the size of a pixel, and per channel the mask,
	the bit count, the bits lost against 8 and the shift. The class name is
	DamageTool.exe's; NiDDPixelDesc.h describes the evidence.

	A header of its own, which NiRawImageData.h includes: NiDDImage's unit
	keeps the copy constructor (0x7C7520) between the registrations of NiObject
	(0x7C7510) and NiRawImageData (0x7C75A0), and NiD3DPixelFormat's unit,
	which uses the class, registers neither.

===============================================================================
*/

#ifndef __NIPIXELDESC_H__
#define __NIPIXELDESC_H__

#include <string.h>

class NiPixelDesc {
public:
							NiPixelDesc();
	// a format from its fields; the losses follow from the bits (AnimOnly.exe
	// 0x40E460, which NiRawImageData's static formats call)
							NiPixelDesc( unsigned char bitsPerPixel_, bool palettized_, unsigned int redMask,
										 unsigned int greenMask, unsigned int blueMask, unsigned int alphaMask,
										 unsigned char redBits, unsigned char greenBits, unsigned char blueBits,
										 unsigned char alphaBits, unsigned char redShift, unsigned char greenShift,
										 unsigned char blueShift, unsigned char alphaShift );
	// declared, though empty: DDFramebuffer's destructor (0x7CABB0) keeps
	// an unwind state for the frame buffer's pixel format; the unwind
	// funclets call the out-of-line copy
	// FUNCTION: STBC 0x459480 ??1NiPixelDesc@@QAE@XZ @game/ImageUtils
							~NiPixelDesc() {}
	// guards against self-copy as the assignment does, though it copies
	// textureFormat too
							NiPixelDesc( const NiPixelDesc &format );

	NiPixelDesc &		operator=( const NiPixelDesc &format );
	// palettized formats are all equal; others compare their masks
	bool					operator==( const NiPixelDesc &format ) const;

	// the pixel's size (name after the member; AnimOnly.exe 0x5185A0, which
	// D3DTextureManager's format search and NiDDImage's surface creation call)
	unsigned char			GetBitsPerPixel() const { return bitsPerPixel; }
	// a channel's bit count (name after GetMask; AnimOnly.exe 0x5317B0, which
	// the texture format callbacks call)
	unsigned char			GetBits( unsigned int channel ) const { return bits[channel]; }
	// a channel's mask (name invented; AnimOnly.exe 0x40E550, which
	// NiRawImageData.cpp's conversions call)
	unsigned int			GetMask( unsigned int channel ) const { return masks[channel]; }

	bool					palettized;		// true at construction
	unsigned char			bitsPerPixel;
	unsigned int			masks[4];		// red, green, blue, alpha
	unsigned char			bits[4];
	unsigned char			losses[4];		// 8 - bits; all 8 at construction
	unsigned char			shifts[4];
	unsigned int			textureFormat;		// the texture manager's kind of format (textureFormat_t); not copied by operator= (name invented)
};

/*
================
NiPixelDesc::NiPixelDesc

Retail keeps an out-of-line copy at 0x7CAF40 for
DDFramebuffer::UseAppBuffers, which does not inline it.
================
*/
// FUNCTION: STBC 0x7CAF40 ??0NiPixelDesc@@QAE@XZ @netimmerse/renderer/DDFramebuffer
inline NiPixelDesc::NiPixelDesc() {
	palettized = true;
	bitsPerPixel = 0;
	textureFormat = 0;
	memset( masks, 0, sizeof( masks ) );
	memset( shifts, 0, sizeof( shifts ) );
	memset( bits, 0, sizeof( bits ) );
	losses[0] = losses[1] = losses[2] = losses[3] = 8;
}

/*
================
NiPixelDesc::NiPixelDesc

Written as the SDK's debug NetImmerse 3.1 compiles it (AnimOnly.exe
0x40E460): the fields in order, each loss as 8 less the channel's bits,
and textureFormat cleared. The parameter names are invented.
================
*/
inline NiPixelDesc::NiPixelDesc( unsigned char bitsPerPixel_, bool palettized_, unsigned int redMask,
								 unsigned int greenMask, unsigned int blueMask, unsigned int alphaMask,
								 unsigned char redBits, unsigned char greenBits, unsigned char blueBits,
								 unsigned char alphaBits, unsigned char redShift, unsigned char greenShift,
								 unsigned char blueShift, unsigned char alphaShift ) {
	palettized = palettized_;
	bitsPerPixel = bitsPerPixel_;
	masks[0] = redMask;
	masks[1] = greenMask;
	masks[2] = blueMask;
	masks[3] = alphaMask;
	bits[0] = redBits;
	bits[1] = greenBits;
	bits[2] = blueBits;
	bits[3] = alphaBits;
	losses[0] = 8 - redBits;
	losses[1] = 8 - greenBits;
	losses[2] = 8 - blueBits;
	losses[3] = 8 - alphaBits;
	shifts[0] = redShift;
	shifts[1] = greenShift;
	shifts[2] = blueShift;
	shifts[3] = alphaShift;
	textureFormat = 0;
}

/*
================
NiPixelDesc::NiPixelDesc
================
*/
// FUNCTION: STBC 0x7C7520 ??0NiPixelDesc@@QAE@ABV0@@Z @netimmerse/renderer/NiDDImage
inline NiPixelDesc::NiPixelDesc( const NiPixelDesc &format ) {
	if ( this == &format ) {
		return;
	}
	palettized = format.palettized;
	bitsPerPixel = format.bitsPerPixel;
	masks[0] = format.masks[0];
	masks[1] = format.masks[1];
	masks[2] = format.masks[2];
	masks[3] = format.masks[3];
	bits[0] = format.bits[0];
	bits[1] = format.bits[1];
	bits[2] = format.bits[2];
	bits[3] = format.bits[3];
	losses[0] = format.losses[0];
	losses[1] = format.losses[1];
	losses[2] = format.losses[2];
	losses[3] = format.losses[3];
	shifts[0] = format.shifts[0];
	shifts[1] = format.shifts[1];
	shifts[2] = format.shifts[2];
	shifts[3] = format.shifts[3];
	textureFormat = format.textureFormat;
}

/*
================
NiPixelDesc::operator=

textureFormat is not copied. Retail keeps the out-of-line copy at 0x7CAF80 for
DDFramebuffer::UseAppBuffers, which does not inline it.
================
*/
// FUNCTION: STBC 0x7CAF80 ??4NiPixelDesc@@QAEAAV0@ABV0@@Z @netimmerse/renderer/DDFramebuffer
inline NiPixelDesc &NiPixelDesc::operator=( const NiPixelDesc &format ) {
	if ( this == &format ) {
		return *this;
	}
	palettized = format.palettized;
	bitsPerPixel = format.bitsPerPixel;
	memcpy( masks, format.masks, sizeof( masks ) );
	memcpy( bits, format.bits, sizeof( bits ) );
	memcpy( shifts, format.shifts, sizeof( shifts ) );
	memcpy( losses, format.losses, sizeof( losses ) );
	return *this;
}

/*
================
NiPixelDesc::operator==

Written as the SDK's debug NetImmerse 3.1 compiles it (AnimOnly.exe
0x518A80).
================
*/
inline bool NiPixelDesc::operator==( const NiPixelDesc &format ) const {
	if ( ( palettized && format.palettized ) || memcmp( masks, format.masks, sizeof( masks ) ) == 0 ) {
		return true;
	}
	return false;
}

#endif /* !__NIPIXELDESC_H__ */
