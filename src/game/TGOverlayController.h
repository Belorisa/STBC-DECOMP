/*
===============================================================================

	TGOverlayController.h

	A controller that draws named overlays into a character's face texture.
	It keeps the face image, a pristine copy of its pixels and the overlays
	by name; each overlay holds only the pixels in which its image file
	differs from the face. Showing overlays restores the pristine pixels,
	copies each shown overlay's pixels over them, then tells the image it
	changed (TGOverlayManager::ApplyOverlays, 0x707120).

	A NetImmerse object (reference counted, held through NiPointer). Its
	NiRTTI is at 0x980B20 ("TGOverlayController"; the vtable 0x88B954
	returns it from 0x458890). The vtable is NiObject's twelve slots with
	only GetRTTI and the destructor replaced. Evidence:
	CharacterClass::ReplaceBodyAndHead (0x668430) constructs one (0x457930,
	0x20 bytes), keeps it at 0x180 and hands it the head image file
	(0x457B90); CharacterClass::AddFacialImage passes it each image's name
	and file (0x457E10).

===============================================================================
*/

#ifndef __TGOVERLAYCONTROLLER_H__
#define __TGOVERLAYCONTROLLER_H__

#include "NiObject.h"
#include "NiPointer.h"
#include "NiTStringMap.h"

class NiImage;
class NiRawImageData;

/*
================
RLEData

One run of an overlay's pixels: where the run starts in the face image
and in the overlay's packed pixels, and how many pixels it covers, all in
pixels. Six bytes. The
struct's name is DamageTool.exe's (NiTList<struct RLEData>, in the
controller's object there); the member names are invented. It has an
empty constructor: the item block of its list (0x458710, and DamageTool's
copy 0x41FEC0) is NULL-tested after the new, as no list of pointers is
(0x7C9530 and DamageTool's 0x49FEE0). The overlay keeps its runs apart from
these, as three shorts each in an array of shorts: Build stores them one
index step at a time (re-reading the array and stepping its offset by 2),
and allocates it with an untested new of shorts.
================
*/
struct RLEData {
							RLEData() {}
	unsigned short			destStart;		// the first pixel of the face image
	unsigned short			sourceStart;	// the first pixel of the packed pixels
	unsigned short			length;			// pixels
};

/*
================
TGImageOverlay

An overlay: the runs of pixels in which its image file differs from the
face, with those pixels packed one run after another. A NetImmerse object
without an NiRTTI of its own (its vtable 0x88B924 returns NiObject's).
0x18 bytes (TGOverlayController::AddOverlay allocates it). The class's
name is DamageTool.exe's (??0TGImageOverlay, 0x41EEA0, with Apply and
Build); the member names are invented.
================
*/
// FUNCTION: STBC 0x4575C0 ??_GTGImageOverlay@@UAEPAXI@Z @game/TGOverlayController
class TGImageOverlay : public NiObject {
public:
							TGImageOverlay();
	virtual					~TGImageOverlay();

	// copies the overlay's pixels into an image of the face's size
	void					Apply( NiRawImageData *dest );

	// takes the pixels in which overlay differs from base
	void					Build( NiRawImageData *base, NiRawImageData *overlay );

protected:
	unsigned int			pixelStride;	// 0x08 bytes per pixel
	unsigned int			runCount;		// 0x0C
	unsigned short *		runs;			// 0x10 heap block of runCount runs, three shorts each
	unsigned char *			pixels;			// 0x14 heap block of the runs' pixels
};

// FUNCTION: STBC 0x4579C0 ??_GTGOverlayController@@UAEPAXI@Z @game/TGOverlayController
class TGOverlayController : public NiObject {
public:
	// FUNCTION: STBC 0x458890 ?GetRTTI@TGOverlayController@@UBEPBVNiRTTI@@XZ @game/TGOverlayController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

							TGOverlayController();
	virtual					~TGOverlayController();

	// Takes an image (or, without one, the image file) as the face image and
	// keeps a copy of its pixels; returns the face image, NULL when neither
	// is given or the file can't be read. The name is DamageTool.exe's
	// (AttachTargetImage( NiImage * ), 0x41F430); retail's takes the file
	// too (ret 8).
	NiImage *				AttachTargetImage( NiImage *newImage, char *file );

	// Reads the image file and files it under the name as an overlay of the
	// face image; returns the overlay, NULL when the file can't be read or
	// there is no face image yet (DamageTool.exe's
	// AddOverlay( const char *, const char * ), 0x41F630).
	TGImageOverlay *		AddOverlay( const char *name, const char *file );

	// restores the face image's pristine pixels (DamageTool.exe 0x41F790)
	void					BeginOverlay();

	// copies the named overlay's pixels into the face image (DamageTool.exe
	// 0x41F7B0)
	void					ApplyOverlay( const char *name );

	// tells the face image its pixels changed (DamageTool.exe's
	// EndOverlay( void ), 0x41F8C0; retail's tail call jumps to the image's
	// slot, the same code for either return type)
	void					EndOverlay();

	static const NiRTTI		rtti;

protected:
	NiPointer<NiImage>		image;			// 0x08 the face image
	NiPointer<NiRawImageData>	baseImage;	// 0x0C the face image's pixels before any overlay
	NiTStringMap<NiPointer<TGImageOverlay> >	overlays;	// 0x10 by name
};

#endif /* !__TGOVERLAYCONTROLLER_H__ */
