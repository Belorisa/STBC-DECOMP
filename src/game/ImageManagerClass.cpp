/*
===============================================================================

	ImageManagerClass.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "ImageManagerClass.h"
#include "renderer/NiImage.h"
#include "renderer/NiRender.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0044f170 _$E178
// FUNCTION: STBC 0x0044f190 _$E177

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0044ef20 _$E36
// FUNCTION: STBC 0x0044ef30 _$E33
// FUNCTION: STBC 0x0044ef40 _$E35
// FUNCTION: STBC 0x0044ef50 _$E34
// FUNCTION: STBC 0x0044ef60 _$E42
// FUNCTION: STBC 0x0044ef70 _$E39
// FUNCTION: STBC 0x0044ef80 _$E41
// FUNCTION: STBC 0x0044ef90 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0044f1a0 _$E75
// FUNCTION: STBC 0x0044f1b0 _$E74
// FUNCTION: STBC 0x0044f1c0 _$E82
// FUNCTION: STBC 0x0044f1d0 _$E81
// FUNCTION: STBC 0x0044f1e0 _$E96
// FUNCTION: STBC 0x0044f1f0 _$E95
// FUNCTION: STBC 0x0044f200 _$E100
// FUNCTION: STBC 0x0044f210 _$E99
// FUNCTION: STBC 0x0044f220 _$E104
// FUNCTION: STBC 0x0044f230 _$E103
// FUNCTION: STBC 0x0044f240 _$E108
// FUNCTION: STBC 0x0044f250 _$E107
// FUNCTION: STBC 0x0044f260 _$E112
// FUNCTION: STBC 0x0044f270 _$E111
// FUNCTION: STBC 0x0044f280 _$E117
// FUNCTION: STBC 0x0044f290 _$E116
// FUNCTION: STBC 0x0044f2a0 _$E122
// FUNCTION: STBC 0x0044f2b0 _$E121
// FUNCTION: STBC 0x0044f2c0 _$E126
// FUNCTION: STBC 0x0044f2d0 _$E125
// FUNCTION: STBC 0x0044f2e0 _$E152
// FUNCTION: STBC 0x0044f2f0 _$E151
// FUNCTION: STBC 0x0044f320 _$E166
// FUNCTION: STBC 0x0044f330 _$E165

// The path of the image being looked up, and the path of its version at the

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x0044f300 _$E157
// FUNCTION: STBC 0x0044f310 _$E156
// current detail (the string FindDetailPath returns) (names invented).
// DATA: STBC 0x00980644
static char imagePath[256];
// DATA: STBC 0x00980504
static char detailPath[256];

// The details' texture subdirectories (retail keeps them in .rdata ahead of
// the unit's vtables, so they are constants; names invented).
// DATA: STBC 0x0088b674
static const char LOW_DETAIL_DIRECTORY[] = "/Low";
// DATA: STBC 0x0088b67c
static const char MEDIUM_DETAIL_DIRECTORY[] = "/Medium";
// DATA: STBC 0x0088b684
static const char HIGH_DETAIL_DIRECTORY[] = "/High";

// The image manager (the SWIG variable g_kImageManager).
// FUNCTION: STBC 0x0044e2d0 _$E171
// FUNCTION: STBC 0x0044e2e0 _$E168
// FUNCTION: STBC 0x0044e2f0 _$E170
// FUNCTION: STBC 0x0044e300 _$E169
// DATA: STBC 0x00980618
ImageManagerClass	g_kImageManager;

/*
================
ImageManagerClass::ImageManagerClass

High detail and trilinear filtering, no renderer and no size limit.
================
*/
// FUNCTION: STBC 0x0044e3d0
ImageManagerClass::ImageManagerClass( void ) {
	textureFilterQuality = 2;
	textureFilterMode = NiTextureModeProperty::FILTER_TRILERP;
	imageDetail = HIGH_IMAGE_DETAIL;
	renderer = NULL;
	maxImageSize = 0;
	mipmapSkipLevel = 0;
}

/*
================
ImageManagerClass::SetRenderer
================
*/
// FUNCTION: STBC 0x0044e440
void ImageManagerClass::SetRenderer( NiRender *renderer_ ) {
	if ( renderer_ != NULL ) {
		renderer_->SetMaxTextureSize( maxImageSize );
	}
	renderer = renderer_;
}

/*
================
ImageManagerClass::SetImageDetail

Low and medium detail limit the images to 128 and 256 pixels, high detail
doesn't limit them.
================
*/
// FUNCTION: STBC 0x0044e470
void ImageManagerClass::SetImageDetail( int detail ) {
	switch ( detail ) {
	case LOW_IMAGE_DETAIL:
		SetMaxImageSize( 128 );
		break;
	case MED_IMAGE_DETAIL:
		SetMaxImageSize( 256 );
		break;
	case HIGH_IMAGE_DETAIL:
		SetMaxImageSize( 0 );
		break;
	}
	imageDetail = detail;
}

/*
================
ImageManagerClass::FindDetailPath

The path of the image's version at the current detail: its directory plus
the detail's subdirectory plus its file name. The result is kept in a
static buffer.
================
*/
// FUNCTION: STBC 0x0044e4c0 ?FindDetailPath@ImageManagerClass@@QAEPADPAD@Z
char *ImageManagerClass::FindDetailPath( char *path ) {
	strcpy( imagePath, path );
	const char *detailDirectory;	// BUG: left unset for an unknown detail (retail reads its slot, path's own, 0x44E50F: the path itself)
	switch ( imageDetail ) {
	case LOW_IMAGE_DETAIL:
		detailDirectory = LOW_DETAIL_DIRECTORY;
		break;
	case MED_IMAGE_DETAIL:
		detailDirectory = MEDIUM_DETAIL_DIRECTORY;
		break;
	case HIGH_IMAGE_DETAIL:
		detailDirectory = HIGH_DETAIL_DIRECTORY;
		break;
	}
	char *separator = strrchr( imagePath, '/' );
	if ( separator != NULL ) {
		*separator = '\0';
		strcpy( detailPath, imagePath );
		*separator = '/';
		strcat( detailPath, detailDirectory );
		strcat( detailPath, separator );
	} else {
		strcpy( detailPath, detailDirectory + 1 );
		strcat( detailPath, "/" );
		strcat( detailPath, path );
	}
	return detailPath;
}

/*
================
ImageManagerClass::GetImage

The image of the file, loaded once and kept by name. Unless it is to be
mipmapped, the image comes from the detail directory, at lower details
until it fits the renderer's largest texture size, and from the file
itself when there is none. NULL when it isn't loaded yet and load is
false, or when the file can't be read.
================
*/
// FUNCTION: STBC 0x0044e610
NiImage *ImageManagerClass::GetImage( char *file, bool load, bool mipMap ) {
	NiPointer<NiImage> image;
	if ( images.GetAt( file, image ) ) {
		return image;
	}
	if ( mipMap ) {
		mipMap = NiImage::defMipmap;
	}
	if ( load ) {
		int savedDetail = imageDetail;
		unsigned int maxWidth;
		unsigned int maxHeight;
		if ( !mipMap ) {
			renderer->GetMaxTextureSize( &maxWidth, &maxHeight );
		}
		for ( ;; ) {
			char *detailPath = FindDetailPath( file );
			image = NiImage::Create( detailPath, (NiImage::Flag)mipMap, NiImage::TEX_DEFAULT, NiImage::FLAG_DEFAULT );
			if ( image == NULL || mipMap || imageDetail <= 0 ) {
				break;
			}
			if ( image->GetWidth() <= maxWidth && image->GetHeight() <= maxHeight ) {
				break;
			}
			imageDetail--;
		}
		imageDetail = savedDetail;
		if ( image == NULL ) {
			image = NiImage::Create( file, (NiImage::Flag)mipMap, NiImage::TEX_DEFAULT, NiImage::FLAG_DEFAULT );
		}
		if ( image != NULL ) {
			images.SetAt( file, image );
		}
		return image;
	}
	return NULL;
}

/*
================
ImageManagerClass::SetMipmapSkipLevel

Keeps the value and hands it to the renderer's SetMipmapSkipLevel, then
bumps every loaded image's changeCount so the renderer takes it up again.
Nothing in retail calls it (name invented, after the renderer's).
================
*/
// FUNCTION: STBC 0x0044e840
void ImageManagerClass::SetMipmapSkipLevel( unsigned int level ) {
	mipmapSkipLevel = level;
	if ( renderer != NULL ) {
		renderer->SetMipmapSkipLevel( level );
		NiTMapIterator pos = images.GetFirstPos();
		while ( pos != NULL ) {
			const char *name;
			NiPointer<NiImage> image;
			images.GetNext( pos, name, image );
			image->IncChangeCount();
		}
	}
}

/*
================
ImageManagerClass::GetMipmapSkipLevel

The renderer's level; 0 without a renderer. Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x0044e930
unsigned int ImageManagerClass::GetMipmapSkipLevel( void ) {
	if ( renderer == NULL ) {
		return 0;
	}
	return renderer->GetMipmapSkipLevel();
}

/*
================
ImageManagerClass::EnableMipMaps

Whether images get mipmaps unless they say otherwise.
================
*/
// FUNCTION: STBC 0x0044e950
void ImageManagerClass::EnableMipMaps( bool enable ) {
	NiImage::defMipmap = enable;
}

/*
================
ImageManagerClass::AreMipMapsEnabled
================
*/
// FUNCTION: STBC 0x0044e960
bool ImageManagerClass::AreMipMapsEnabled( void ) {
	return NiImage::defMipmap;
}

/*
================
ImageManagerClass::SetMaxImageSize

Keeps the size, and tells the renderer.
================
*/
// FUNCTION: STBC 0x0044e970
void ImageManagerClass::SetMaxImageSize( int size ) {
	maxImageSize = size;
	if ( renderer != NULL ) {
		renderer->SetMaxTextureSize( size );
	}
}

/*
================
ImageManagerClass::SetDefaultTextureFilterQuality

Point, bilinear or trilinear filtering for the textures made from now on.
================
*/
// FUNCTION: STBC 0x0044e990
void ImageManagerClass::SetDefaultTextureFilterQuality( int quality ) {
	textureFilterQuality = quality;
	switch ( quality ) {
	case 0:
		textureFilterMode = NiTextureModeProperty::FILTER_NEAREST;
		break;
	case 1:
		textureFilterMode = NiTextureModeProperty::FILTER_BILERP;
		break;
	case 2:
		textureFilterMode = NiTextureModeProperty::FILTER_TRILERP;
		break;
	}
}

/*
================
ImageManagerClass::PurgeImages

Releases every image loaded.
================
*/
// FUNCTION: STBC 0x0044e9c0 ?PurgeImages@ImageManagerClass@@QAEXXZ
void ImageManagerClass::PurgeImages( void ) {
	images.RemoveAll();
}

/*
================
ImageManagerClass::PurgeUnusedImages

Releases every image that only the map and this walk hold.
================
*/
// FUNCTION: STBC 0x0044ea30
void ImageManagerClass::PurgeUnusedImages( void ) {
	const char *name;
	NiPointer<NiImage> image;
	NiTMapIterator pos = images.GetFirstPos();
	while ( pos != NULL ) {
		images.GetNext( pos, name, image );
		if ( image->GetRefCount() == 2 ) {
			images.RemoveAt( name );
		}
	}
}
