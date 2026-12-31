/*
===============================================================================

	TGOverlayController.cpp

===============================================================================
*/

#include <iostream>
#include "renderer/NiImage.h"
#include "NiImageFile.h"
#include "NiRawImageData.h"
#include "NiTList.h"
#include "NiTextureProperty.h"
// last: retail keeps TGOverlayController::GetRTTI (0x458890) behind NiTextureProperty's registration (0x458880)
#include "TGOverlayController.h"

// The standard streams' initialisers and exit-time destructors (<iostream>), and the
// locale id's guard.
// FUNCTION: STBC 0x004585d0 _$E36
// FUNCTION: STBC 0x004585e0 _$E33
// FUNCTION: STBC 0x004585f0 _$E35
// FUNCTION: STBC 0x00458600 _$E34
// FUNCTION: STBC 0x00458610 _$E42
// FUNCTION: STBC 0x00458620 _$E39
// FUNCTION: STBC 0x00458630 _$E41
// FUNCTION: STBC 0x00458640 _$E40
// FUNCTION: STBC 0x004586c0 _$E131
// FUNCTION: STBC 0x004586e0 _$E130

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00458790 _$E75
// FUNCTION: STBC 0x004587a0 _$E74
// FUNCTION: STBC 0x004587b0 _$E82
// FUNCTION: STBC 0x004587c0 _$E81
// FUNCTION: STBC 0x004587d0 _$E96
// FUNCTION: STBC 0x004587e0 _$E95
// FUNCTION: STBC 0x004587f0 _$E100
// FUNCTION: STBC 0x00458800 _$E99
// FUNCTION: STBC 0x00458810 _$E104
// FUNCTION: STBC 0x00458820 _$E103
// FUNCTION: STBC 0x00458830 _$E108
// FUNCTION: STBC 0x00458840 _$E107
// FUNCTION: STBC 0x00458850 _$E112
// FUNCTION: STBC 0x00458860 _$E111
// FUNCTION: STBC 0x00458870 _$E117
// FUNCTION: STBC 0x00458880 _$E116

// FUNCTION: STBC 0x00457540 _$E124
// FUNCTION: STBC 0x00457550 _$E120
// FUNCTION: STBC 0x00457570 _$E123
// FUNCTION: STBC 0x00457580 _$E121
// DATA: STBC 0x980B20 ?rtti@TGOverlayController@@2VNiRTTI@@B
const NiRTTI TGOverlayController::rtti( "TGOverlayController", &NiObject::rtti );

/*
================
TGImageOverlay::TGImageOverlay
================
*/
// FUNCTION: STBC 0x004575a0
TGImageOverlay::TGImageOverlay() {
	pixelStride = 0;
	runCount = 0;
	runs = NULL;
	pixels = NULL;
}

/*
================
TGImageOverlay::~TGImageOverlay
================
*/
// FUNCTION: STBC 0x004575e0
TGImageOverlay::~TGImageOverlay() {
	delete [] runs;
	delete [] pixels;
}

/*
================
TGImageOverlay::Apply

Copies each run's packed pixels to its place in the image.
================
*/
// FUNCTION: STBC 0x00457610
void TGImageOverlay::Apply( NiRawImageData *dest ) {
	for ( unsigned int i = 0; i < runCount; i++ ) {
		memcpy( dest->GetPixels() + runs[i * 3] * pixelStride, pixels + runs[i * 3 + 1] * pixelStride,
			runs[i * 3 + 2] * pixelStride );
	}
}

/*
================
TGImageOverlay::Build

Walks both images pixel by pixel and collects the runs of pixels that
differ (at most 0xFFFF pixels a run), then packs those pixels of overlay
one run after another.
================
*/
// FUNCTION: STBC 0x00457680
void TGImageOverlay::Build( NiRawImageData *base, NiRawImageData *overlay ) {
	unsigned int stride = base->GetPixelStride();
	unsigned int width = base->GetWidth();
	unsigned int height = base->GetHeight();
	pixelStride = stride;
	NiTList<RLEData> runList( 2 );
	unsigned char *basePixel = base->GetPixels();
	unsigned char *overlayPixel = overlay->GetPixels();
	unsigned int packedCount = 0;
	unsigned int pixelCount = width * height;

	unsigned int i = 0;
	do {
		if ( memcmp( basePixel, overlayPixel, stride ) != 0 ) {
			RLEData run;
			run.destStart = (unsigned short)i;
			unsigned int length = 0;
			do {
				i++;
				length++;
				basePixel += stride;
				overlayPixel += stride;
			} while ( i < pixelCount && length < 0xFFFF && memcmp( basePixel, overlayPixel, stride ) != 0 );
			run.sourceStart = (unsigned short)packedCount;
			run.length = (unsigned short)length;
			packedCount += run.length;
			runList.AddTail( run );
		} else {
			i++;
			basePixel += stride;
			overlayPixel += stride;
		}
	} while ( i < pixelCount );

	overlayPixel = overlay->GetPixels();
	if ( packedCount > 0 ) {
		pixels = new unsigned char[packedCount * stride];
		runCount = runList.GetSize();
		runs = new unsigned short[runCount * 3];
		NiTListIterator pos = runList.GetHeadPos();
		unsigned int index = 0;
		while ( pos != NULL ) {
			RLEData run = runList.GetNext( pos );
			runs[index++] = run.destStart;
			runs[index++] = run.sourceStart;
			runs[index++] = run.length;
			memcpy( pixels + run.sourceStart * stride, overlayPixel + run.destStart * stride, run.length * stride );
		}
	}
}

/*
================
TGOverlayController::TGOverlayController
================
*/
// FUNCTION: STBC 0x00457930
TGOverlayController::TGOverlayController() {
}

/*
================
TGOverlayController::~TGOverlayController

Releases each overlay before the map goes.
================
*/
// FUNCTION: STBC 0x004579e0
TGOverlayController::~TGOverlayController() {
	NiTMapIterator pos = overlays.GetFirstPos();
	while ( pos != NULL ) {
		const char *name;
		NiPointer<TGImageOverlay> overlay;
		overlays.GetNext( pos, name, overlay );
		overlay = NULL;
	}
}

/*
================
TGOverlayController::AttachTargetImage

An image without pixels of its own is read again from its file into a new
image.
================
*/
// FUNCTION: STBC 0x00457b90
NiImage *TGOverlayController::AttachTargetImage( NiImage *newImage, char *file ) {
	if ( !newImage && !file ) {
		return NULL;
	}

	NiPointer<NiRawImageData> raw;
	if ( newImage ) {
		raw = newImage->GetRawImageData();
	}

	if ( raw == NULL ) {
		if ( newImage ) {
			if ( newImage->GetURL() ) {
				raw = new NiRawImageData;
				if ( NiImageFilter::ReadImageFile( newImage->GetURL(), raw ) ) {
					newImage = NiImage::Create( raw, NiImage::NO, NiImage::TEX_DEFAULT, NiImage::FLAG_DEFAULT );
				} else {
					return NULL;
				}
			} else {
				return NULL;
			}
		} else {
			raw = new NiRawImageData;
			if ( NiImageFilter::ReadImageFile( file, raw ) ) {
				newImage = NiImage::Create( raw, NiImage::NO, NiImage::TEX_DEFAULT, NiImage::FLAG_DEFAULT );
			} else {
				return NULL;
			}
		}
	}

	image = newImage;
	baseImage = new NiRawImageData;
	baseImage->Copy( raw );
	return image;
}

/*
================
TGOverlayController::AddOverlay
================
*/
// FUNCTION: STBC 0x00457e10
TGImageOverlay *TGOverlayController::AddOverlay( const char *name, const char *file ) {
	if ( baseImage == NULL ) {
		return NULL;
	}

	NiPointer<NiRawImageData> raw = new NiRawImageData;
	if ( !NiImageFilter::ReadImageFile( file, raw ) ) {
		return NULL;
	}

	NiPointer<TGImageOverlay> overlay = new TGImageOverlay;
	overlay->Build( baseImage, raw );
	overlays.SetAt( name, overlay );
	return overlay;
}

/*
================
TGOverlayController::BeginOverlay
================
*/
// FUNCTION: STBC 0x00457f80
void TGOverlayController::BeginOverlay() {
	image->GetRawImageData()->Copy( baseImage );
	image->IncChangeCount();
}

/*
================
TGOverlayController::ApplyOverlay
================
*/
// FUNCTION: STBC 0x00457fa0
void TGOverlayController::ApplyOverlay( const char *name ) {
	NiPointer<TGImageOverlay> overlay;
	if ( overlays.GetAt( name, overlay ) ) {
		overlay->Apply( image->GetRawImageData() );
	}
}

/*
================
TGOverlayController::EndOverlay
================
*/
// FUNCTION: STBC 0x00458060
void TGOverlayController::EndOverlay() {
	image->ReloadFromSource();
}
