// NiImage.cpp -- the texture image

#include "NiRTLib.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "NiImage.h"
#include "NiRender.h"
#include "NiRawImageData.h"
#include "NiStream.h"
#include "NiFile.h"
#include "NiImageFile.h"
#include "NiFilename.h"
#include "NiSystem.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007e1e70 _$E56
// FUNCTION: STBC 0x007e1f60 _$E63
// FUNCTION: STBC 0x007e1fd0 _$E77
// FUNCTION: STBC 0x007e1ff0 _$E81
// FUNCTION: STBC 0x007e2000 _$E105
// FUNCTION: STBC 0x007e2010 _$E109
// FUNCTION: STBC 0x007e2020 _$E113
// FUNCTION: STBC 0x007e2030 _$E117
// FUNCTION: STBC 0x007e2040 _$E123
// FUNCTION: STBC 0x007e2050 _$E128
// FUNCTION: STBC 0x007e2060 _$E137

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007e1f40 _$E161
// FUNCTION: STBC 0x007e1e10 _$E17
// FUNCTION: STBC 0x007e1e30 _$E15
// FUNCTION: STBC 0x007e1e40 _$E23
// FUNCTION: STBC 0x007e1e60 _$E21

// FUNCTION: STBC 0x007e0950 _$E143
// FUNCTION: STBC 0x007e0970 _$E140
// DATA: STBC 0x9A1648 ?rtti@NiImage@@2VNiRTTI@@B
const NiRTTI NiImage::rtti( "NiImage", &NiObject::rtti );

// DATA: STBC 0x9A168C ?lastError@NiImage@@2IA
unsigned int NiImage::lastError;

// DATA: STBC 0x9A1694 ?imageCreator@NiImage@@2P6APAV1@XZA
NiImage *(*NiImage::imageCreator)();

// DATA: STBC 0x9A1690
NiTListIterator NiImage::preloadIter;

// DATA: STBC 0x9A1689
bool NiImage::defMipmap;

// DATA: STBC 0x9A168A
bool NiImage::defCompression;

// DATA: STBC 0x9783D0
unsigned int NiImage::lastID = 1;

// DATA: STBC 0x9783D4 ?defPers@NiImage@@2IA
unsigned int NiImage::defPers = 1;

// DATA: STBC 0x9783D8
bool NiImage::saveURL = true;

/*
================
NiImage::RegisterLoader
================
*/
// FUNCTION: STBC 0x7e0990 ?RegisterLoader@NiImage@@SAHXZ
NiImplementRegister( NiImage )

// FUNCTION: STBC 0x007e0ae0 _$E149
// FUNCTION: STBC 0x007e0b00 _$E145
// FUNCTION: STBC 0x007e0b60 _$E146
// DATA: STBC 0x9A165C ?tempRaw@NiImage@@2V?$NiPointer@VNiRawImageData@@@@A
NiPointer<NiRawImageData> NiImage::tempRaw = new NiRawImageData;

// FUNCTION: STBC 0x007e0ba0 _$E154
// FUNCTION: STBC 0x007e0be0 _$E152
// DATA: STBC 0x9A1660 ?preloadRenderers@NiImage@@2V?$NiTList@PAVNiRender@@@@A
NiTList<NiRender *> NiImage::preloadRenderers( 2 );

/*
================
NiImage::Create

Makes the renderer's kind of image for an image file, keeping the file
name standardized; the arguments as for raw pixels.
================
*/
// FUNCTION: STBC 0x7E0C50 ?Create@NiImage@@SAPAV1@PBDW4Flag@1@W4TexFormat@1@1@Z
NiImage *NiImage::Create( const char *file, Flag mipmap, TexFormat format, Flag compression ) {
	if ( !file ) {
		lastError = 5;
		return 0;
	}
	if ( !imageCreator ) {
		assert( imageCreator );
		return 0;
	}
	NiImage *image = imageCreator();
	if ( !image ) {
		lastError = 4;
		return 0;
	}

	image->SetURL( file );
	if ( mipmap == YES || ( mipmap == FLAG_DEFAULT && defMipmap ) ) {
		image->AddFlags( 2 );
	}
	if ( compression == YES || ( compression == FLAG_DEFAULT && defCompression ) ) {
		image->AddFlags( 4 );
	}
	image->prefTexFormat = format;
	if ( !image->PreloadImage() ) {
		delete image;
		return 0;
	}
	return image;
}

/*
================
NiImage::Create

Makes the renderer's kind of image for raw pixels: mipmapped for a
mipmap of YES, or of FLAG_DEFAULT when images are by default; told to every renderer,
and deleted when one refuses it.
================
*/
// FUNCTION: STBC 0x7E0D60 ?Create@NiImage@@SAPAV1@V?$NiPointer@VNiRawImageData@@@@W4Flag@1@W4TexFormat@1@1@Z
NiImage *NiImage::Create( NiPointer<NiRawImageData> raw, Flag mipmap, TexFormat format, Flag compression ) {
	if ( !raw ) {
		lastError = 6;
		return 0;
	}
	if ( !imageCreator ) {
		assert( imageCreator );
		return 0;
	}
	NiImage *image = imageCreator();
	if ( !image ) {
		lastError = 4;
		return 0;
	}

	image->SetRawData( raw );
	if ( mipmap == YES || ( mipmap == FLAG_DEFAULT && defMipmap ) ) {
		image->AddFlags( 2 );
	}
	if ( compression == YES || ( compression == FLAG_DEFAULT && defCompression ) ) {
		image->AddFlags( 4 );
	}
	image->prefTexFormat = format;
	if ( !image->PreloadImage() ) {
		delete image;
		return 0;
	}
	return image;
}

/*
================
NiImage::PreloadImage
================
*/
// FUNCTION: STBC 0x7E0EF0
bool NiImage::PreloadImage() {
	NiTListIterator pos = preloadRenderers.GetHeadPos();
	while ( pos ) {
		NiRender *renderer = preloadRenderers.GetNext( pos );
		if ( !renderer->PreloadTexture( this ) ) {
			return false;
		}
	}
	return true;
}

/*
================
NiImage::ConvertSourceToNIF

Reads the image's file and saves its pixels as a NIF file of the same
name, which the image then names.
================
*/
// FUNCTION: STBC 0x7E0F30
bool NiImage::ConvertSourceToNIF() {
	if ( !url ) {
		return false;
	}

	bool result = true;
	NiFilename filename( url );
	if ( NiStricmp( filename.GetExt(), ".nif" ) ) {
		filename.SetExt( ".nif" );
	}
	char *nifPath = new char[NiFilename::GetMaxPathLen()];
	filename.GetFullPath( nifPath );

	NiPointer<NiRawImageData> data = new NiRawImageData;
	if ( NiImageFilter::ReadImageFile( url, data ) ) {
		NiStream stream;
		stream.InsertObject( data );
		stream.Save( nifPath );
		delete [] url;
		url = nifPath;
	} else {
		delete [] nifPath;
		result = false;
	}
	return result;
}

/*
================
NiImage::AddRendererToPreloadList
================
*/
// FUNCTION: STBC 0x7E10E0
void NiImage::AddRendererToPreloadList( NiRender *renderer ) {
	if ( renderer ) {
		preloadRenderers.AddTail( renderer );
	}
}

/*
================
NiImage::DeleteRendererFromPreloadList
================
*/
// FUNCTION: STBC 0x7E1150
void NiImage::DeleteRendererFromPreloadList( NiRender *renderer ) {
	NiTListIterator pos = preloadRenderers.FindPos( renderer );
	if ( pos ) {
		if ( preloadIter == pos ) {
			preloadIter = preloadRenderers.GetNextPos( preloadIter );
		}
		preloadRenderers.RemovePos( pos );
	}
}

/*
================
NiImage::ClearPreloadList

Drops every renderer.
================
*/
// FUNCTION: STBC 0x7E1260
void NiImage::ClearPreloadList() {
	while ( preloadRenderers.GetSize() ) {
		preloadRenderers.RemoveHead();
	}
	preloadIter = 0;
}

/*
================
NiImage::BrowsePreloadList

Starts a walk of the preloadRenderers.
================
*/
// FUNCTION: STBC 0x7E12C0
void NiImage::BrowsePreloadList() {
	preloadIter = preloadRenderers.GetHeadPos();
}

/*
================
NiImage::NextPreloaded

The next renderer of the walk, or NULL at its end.
================
*/
// FUNCTION: STBC 0x7E12D0
NiRender *NiImage::NextPreloaded() {
	if ( preloadIter ) {
		return preloadRenderers.GetNext( preloadIter );
	}
	return 0;
}

/*
================
NiImage::NiImage

An empty image with no file or pixels, at the default scale, and the
next serial number.
================
*/
// FUNCTION: STBC 0x7E12F0
NiImage::NiImage() : url( 0 ), raw( 0 ), width( 0 ), height( 0 ), mipLevels( 0 ), changeCount( 0 ), flags( 0 ),
	imageScale( 128.5f ) {
	revisionID = lastID++;
	ResetFlags();		// cleared a second time; the preferred format is left unset (both as retail)
}

/*
================
NiImage::~NiImage
================
*/
// FUNCTION: STBC 0x7E1340
// FUNCTION: STBC 0x7E1F80 ??_GNiImage@@UAEPAXI@Z
NiImage::~NiImage() {
	if ( url ) {
		delete [] url;
	}
}

/*
================
NiImage::SetURL
================
*/
// FUNCTION: STBC 0x7E13C0
void NiImage::SetURL( const char *file ) {
	if ( url ) {
		delete [] url;
	}
	url = new char[strlen( file ) + 1];
	strcpy( url, file );
	NiStandardizeFilePath( url );
}

/*
================
NiImage::SetRawData
================
*/
// FUNCTION: STBC 0x7E1420
void NiImage::SetRawData( NiRawImageData *raw_ ) {
	raw = raw_;
}

/*
================
NiImage::DuplicateRawImageData
================
*/
// FUNCTION: STBC 0x7E1460
NiRawImageData *NiImage::DuplicateRawImageData() {
	if ( raw == 0 ) {
		return 0;
	}
	NiRawImageData *copy = new NiRawImageData;
	if ( copy && !copy->Copy( raw ) ) {
		delete copy;
		copy = 0;
	}
	return copy;
}

/*
================
NiImage::CreateNiImage
================
*/
// FUNCTION: STBC 0x7E1500
NiImage *NiImage::CreateNiImage() {
	NiImage *image = new NiImage;
	return image;
}

/*
================
NiImage::ReadImageFile
================
*/
// FUNCTION: STBC 0x7E15A0
NiRawImageData *NiImage::ReadImageFile( const char *file ) {
	if ( !NiImageFilter::ReadImageFile( file, tempRaw ) ) {
		return 0;
	}
	return tempRaw;
}

/*
================
NiImage::ComputeNumMipmapLevels

Counts the halvings of each side down to 1: 0 when a side is 0 or not a
power of two, else the smaller count.
================
*/
// FUNCTION: STBC 0x7E15C0
unsigned int NiImage::ComputeNumMipmapLevels( unsigned int width, unsigned int height ) {
	if ( !width || !height ) {
		return 0;
	}

	unsigned int levels = 0;
	while ( !( width & 1 ) ) {
		levels++;
		width >>= 1;
	}
	width >>= 1;
	if ( width ) {
		return 0;
	}

	unsigned int widthLevels = levels;
	levels = 0;
	while ( !( height & 1 ) ) {
		levels++;
		height >>= 1;
	}
	height >>= 1;
	if ( height ) {
		return 0;
	}

	if ( levels < widthLevels ) {
		return levels;
	}
	return widthLevels;
}

/*
================
NiImage::CreateClone

Images are not cloned.
================
*/
// FUNCTION: STBC 0x7E1610
NiObject *NiImage::CreateClone() {
	assert( false );
	return 0;
}

/*
================
NiImage::CopyMembers

Copies nothing: images are not cloned. The name is DamageTool.exe's
(0x4419C0).
================
*/
// FUNCTION: STBC 0x7E1620
void NiImage::CopyMembers( NiImage *dest ) {
	assert( false );
}

/*
================
NiImage::CreateFromStream

Makes the renderer's kind of image and loads it; when the stream already
holds an image of the same file, the new one is deleted and the stream's
image takes its link ID.
================
*/
// FUNCTION: STBC 0x7E1630
void NiImage::CreateFromStream( NiStream &stream, NiObject *&object ) {
	if ( !imageCreator ) {
		assert( imageCreator );
		return;
	}
	NiImage *image = imageCreator();
	assert( image );
	NiImage::LinkRecord *record = new NiImage::LinkRecord;
	assert( record );
	stream.SetLoadRecord( record );
	image->LoadBinary( stream );
	if ( record->sharedImage ) {
		delete image;
		image = record->sharedImage;
		stream.ChangeHashObject( record->linkID, image );
	}
	object = image;
}

/*
================
NiImage::LoadBinary

Reads the file name, standardized, or the link ID of the raw pixels, then
the preferred format and, from version 3.04, the scale. The first image
of a file in the stream names itself after it; a later one only records
the first (CreateFromStream then uses that one).
================
*/
// FUNCTION: STBC 0x7E16B0
void NiImage::LoadBinary( NiStream &stream ) {
	NiObject::LoadBinary( stream );

	NiImage::LinkRecord *record = (NiImage::LinkRecord *)stream.GetLoadRecord();
	NiStreamLoadBinary( stream, record->external );
	if ( record->external ) {
		stream.LoadCString( url );
		stream.ResolveFilePath( url );
		record->sharedImage = stream.GetImage( url );
		if ( !record->sharedImage ) {
			stream.SetImage( url, this );
		}
	} else {
		NiStreamLoadBinary( stream, record->rawLinkID );
	}

	if ( defMipmap ) {
		AddFlags( 2 );		// the mipmap flag TestFlags( 2 ) reads
	}

	NiStreamLoadEnum( stream, prefTexFormat );
	if ( strcmp( stream.GetFileVersion(), "3.04" ) >= 0 ) {
		NiStreamLoadBinary( stream, imageScale );
	}
}

/*
================
NiImage::LinkObject

Takes the raw pixels of an image that names no file, then tells every
renderer of the image.
================
*/
// FUNCTION: STBC 0x7E1790
void NiImage::LinkObject( NiStream &stream ) {
	NiObject::LinkObject( stream );

	NiImage::LinkRecord *record = (NiImage::LinkRecord *)stream.GetLoadRecord();
	if ( !record->external ) {
		NiRawImageData *rawImage = (NiRawImageData *)stream.GetObjectFromLinkID( record->rawLinkID );
		SetRawData( rawImage );
	}
	bool bResult = PreloadImage();
	assert( bResult );
}

/*
================
NiImage::RegisterStreamables

An image that saves its pixels, or has no file, registers its raw pixels,
reading them from the file first when they are not loaded yet.
================
*/
// FUNCTION: STBC 0x7E1810
bool NiImage::RegisterStreamables( NiStream &stream ) {
	if ( !NiObject::RegisterStreamables( stream ) ) {
		return false;
	}

	if ( !saveURL && !raw ) {
		raw = new NiRawImageData;
		assert( raw );
		NiImageFilter::ReadImageFile( url, raw );
	}
	if ( !saveURL || !url ) {
		assert( raw );
		raw->RegisterStreamables( stream );
	}
	return true;
}

/*
================
NiImage::SaveBinary

Saved under NiImage's own name whatever the renderer's image class, then
either the file name (flagged true) or the link to the raw pixels
(flagged false); an image with neither saves an empty file name.
================
*/
// FUNCTION: STBC 0x7E1900
void NiImage::SaveBinary( NiStream &stream ) {
	stream.SaveCString( "NiImage" );
	NiStreamSaveBinary( stream, this );	// the link ID: AnimOnly.exe 0x40F960 (NiImage.cpp)

	if ( saveURL && url ) {
		NiStreamSaveBinary( stream, (unsigned char)true );
		stream.SaveCString( url );
	} else if ( raw ) {
		NiStreamSaveBinary( stream, (unsigned char)false );
		NiStreamSaveBinary( stream, raw );
	} else if ( url ) {
		NiStreamSaveBinary( stream, (unsigned char)true );
		stream.SaveCString( url );
	} else {
		assert( 0 );
		NiStreamSaveBinary( stream, (unsigned char)true );
		stream.SaveCString( "" );
	}

	NiStreamSaveEnum( stream, prefTexFormat );
	NiStreamSaveBinary( stream, imageScale );
}

/*
================
NiImage::IsEqual

The same raw pixels, or without them the same file, and the same
preferred format and scale.
================
*/
// FUNCTION: STBC 0x7E19E0
bool NiImage::IsEqual( NiObject *object ) {
	if ( !NiObject::IsEqual( object ) ) {
		return false;
	}

	NiImage *image = (NiImage *)object;
	if ( ( raw && !image->raw ) || ( !raw && image->raw ) ) {
		return false;
	}
	if ( raw && !raw->IsEqual( image->raw ) ) {
		return false;
	}
	if ( !raw ) {
		if ( ( url && !image->url ) || ( !url && image->url ) ) {
			return false;
		}
		if ( url && strcmp( url, image->url ) ) {
			return false;
		}
	}
	if ( prefTexFormat != image->prefTexFormat ) {
		return false;
	}
	if ( imageScale != image->imageScale ) {
		return false;
	}
	return true;
}

/*
================
NiImage::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7E1AD0
void NiImage::GetViewerStrings( NiTArray<char *> *strings ) {
	NiObject::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_pURL", url ) );
	strings->Add( NiGetViewerString( "m_uiWidth", width ) );
	strings->Add( NiGetViewerString( "m_uiHeight", height ) );
	strings->Add( NiGetViewerString( "m_uiMipLevels", mipLevels ) );
	strings->Add( NiGetViewerString( "m_uiFlags", flags ) );
	strings->Add( NiGetViewerString( "m_fImageScale", imageScale ) );
	strings->Add( GetViewerString( "m_ePrefTexFormat", prefTexFormat ) );
	strings->Add( NiGetViewerString( "m_spRaw", raw ) );
}

/*
================
NiImage::GetViewerString

The texture format by name.
================
*/
// FUNCTION: STBC 0x7E1D10
char *NiImage::GetViewerString( const char *prefix, TexFormat format ) {
	char *string = new char[strlen( prefix ) + 16];
	switch ( format ) {
	case TEX_RGB555:
		sprintf( string, "%s = TEX_RGB555", prefix );
		break;
	case TEX_RGB565:
		sprintf( string, "%s = TEX_RGB565", prefix );
		break;
	case TEX_RGB888:
		sprintf( string, "%s = TEX_RGB888", prefix );
		break;
	case TEX_RGBA5551:
		sprintf( string, "%s = TEX_RGBA5551", prefix );
		break;
	case TEX_RGBA4444:
		sprintf( string, "%s = TEX_RGBA4444", prefix );
		break;
	case TEX_RGBA8888:
		sprintf( string, "%s = TEX_RGBA8888", prefix );
		break;
	case TEX_PAL8:
		sprintf( string, "%s = TEX_PAL8", prefix );
		break;
	case TEX_DEFAULT:
		sprintf( string, "%s = TEX_DEFAULT", prefix );
		break;
	}
	return string;
}
