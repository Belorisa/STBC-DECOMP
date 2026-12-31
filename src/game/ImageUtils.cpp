/*
===============================================================================

	ImageUtils.cpp

	The screen shot writers and the colour lookup tables (the unit and the
	file name are invented).

===============================================================================
*/

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "ImageUtils.h"
// the order of retail's initialisers (0x459390-0x459590)
#include <iostream>
#include "renderer/NiRender.h"
#include "NiRawImageData.h"
#include "renderer/NiImage.h"
#include "renderer/NiDDPixelDesc.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00459390 _$E36
// FUNCTION: STBC 0x004593a0 _$E33
// FUNCTION: STBC 0x004593b0 _$E35
// FUNCTION: STBC 0x004593c0 _$E34
// FUNCTION: STBC 0x004593d0 _$E42
// FUNCTION: STBC 0x004593e0 _$E39
// FUNCTION: STBC 0x004593f0 _$E41
// FUNCTION: STBC 0x00459400 _$E40

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00459410 _$E164
// FUNCTION: STBC 0x00459430 _$E163

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00459440 _$E75
// FUNCTION: STBC 0x00459450 _$E74
// FUNCTION: STBC 0x00459460 _$E79
// FUNCTION: STBC 0x00459470 _$E78
// FUNCTION: STBC 0x00459490 _$E90
// FUNCTION: STBC 0x004594a0 _$E89
// FUNCTION: STBC 0x004594b0 _$E104
// FUNCTION: STBC 0x004594c0 _$E103
// FUNCTION: STBC 0x004594d0 _$E124
// FUNCTION: STBC 0x004594e0 _$E123
// FUNCTION: STBC 0x004594f0 _$E128
// FUNCTION: STBC 0x00459500 _$E127
// FUNCTION: STBC 0x00459510 _$E132
// FUNCTION: STBC 0x00459520 _$E131
// FUNCTION: STBC 0x00459530 _$E136
// FUNCTION: STBC 0x00459540 _$E135
// FUNCTION: STBC 0x00459550 _$E142
// FUNCTION: STBC 0x00459560 _$E141
// FUNCTION: STBC 0x00459570 _$E147
// FUNCTION: STBC 0x00459580 _$E146
// FUNCTION: STBC 0x00459590 _$E156
// FUNCTION: STBC 0x004595a0 _$E155

// The TGA file's footer: no extension or developer area, and the signature.
// Not const: retail has it in .data, ahead of the unit's string literals.
// DATA: STBC 0x008daf0c _TGA_SIGNATURE
static char TGA_SIGNATURE[] = "TRUEVISION-XFILE.";

/*
================
SaveTGAFile

The rows go bottom up, in the file's blue, green, red (and alpha) order:
converted in one block through the image's pixel format conversion, or
written pixel by pixel when the buffers can't be had.
================
*/
// FUNCTION: STBC 0x004588a0
// PARKED: frame: retail gives the header 0x18 bytes, 4 more than its fields; exact with an unused last member, which is padding and is not kept; the 4 bytes are unexplained
bool SaveTGAFile( const char *fileName, NiRawImageData *image ) {
	if ( fileName == NULL || image == NULL ) {
		return false;
	}
	FILE *file = fopen( fileName, "w+b" );
	if ( file == NULL ) {
		return false;
	}

	TGAFileHeader header;
	header.idLength = 0;
	fwrite( &header.idLength, 1, sizeof( header.idLength ), file );
	header.colorMapType = 0;
	fwrite( &header.colorMapType, 1, sizeof( header.colorMapType ), file );
	header.imageType = 2;
	fwrite( &header.imageType, 1, sizeof( header.imageType ), file );
	header.colorMapStart = 0;
	header.colorMapLength = 0;
	header.colorMapDepth = 0;
	fwrite( &header.colorMapStart, 1, sizeof( header.colorMapStart ), file );
	fwrite( &header.colorMapLength, 1, sizeof( header.colorMapLength ), file );
	fwrite( &header.colorMapDepth, 1, sizeof( header.colorMapDepth ), file );
	header.xOrigin = 0;
	header.yOrigin = 0;
	fwrite( &header.xOrigin, 1, sizeof( header.xOrigin ), file );
	fwrite( &header.yOrigin, 1, sizeof( header.yOrigin ), file );
	header.width = image->GetWidth();
	header.height = image->GetHeight();
	fwrite( &header.width, 1, sizeof( header.width ), file );
	fwrite( &header.height, 1, sizeof( header.height ), file );
	if ( image->GetFormat() == NiRawImageData::FORMAT_RGB || image->GetFormat() == NiRawImageData::FORMAT_PALETTIZED ) {
		header.bitsPerPixel = 24;
	} else {
		header.bitsPerPixel = 32;
	}
	fwrite( &header.bitsPerPixel, 1, sizeof( header.bitsPerPixel ), file );
	header.descriptor = 0;
	fwrite( &header.descriptor, 1, sizeof( header.descriptor ), file );

	int pixelStride = image->GetPixelStride();
	int rowStride = image->GetRowStride();
	unsigned char *pixels = new unsigned char[image->GetHeight() * rowStride];
	unsigned char *row = new unsigned char[rowStride];
	if ( pixels != NULL && row != NULL ) {
		NiPixelDesc format;
		if ( image->GetFormat() == NiRawImageData::FORMAT_RGB || image->GetFormat() == NiRawImageData::FORMAT_PALETTIZED ) {
			format = NiPixelDesc( 24, false, 0xFF0000, 0xFF00, 0xFF, 0, 8, 8, 8, 0, 16, 8, 0, 0 );
		} else {
			// BUG: the green channel sits at bit 16, not 12
			format = NiPixelDesc( 32, false, 0xFF000000, 0xFF0000, 0xFF00, 0xFF, 8, 8, 8, 8, 24, 12, 8, 0 );
		}
		if ( !image->ConvertToFormattedData( format, rowStride, pixels ) ) {
			delete pixels;
			delete row;
			fclose( file );
			return false;
		}
		for ( int bottom = image->GetHeight() - 1, top = 0; bottom > top; bottom--, top++ ) {
			memcpy( row, pixels + bottom * rowStride, rowStride );
			memcpy( pixels + bottom * rowStride, pixels + top * rowStride, rowStride );
			memcpy( pixels + top * rowStride, row, rowStride );
		}
		fwrite( pixels, image->GetHeight() * rowStride, 1, file );
	} else {
		unsigned char *source = image->GetPixels() + ( header.height - 1 ) * rowStride;
		if ( image->GetFormat() == NiRawImageData::FORMAT_RGB ) {
			for ( unsigned int y = 0; y < header.height; y++ ) {
				unsigned char *pixel = source;
				for ( unsigned int x = 0; x < header.width; x++ ) {
					fwrite( &pixel[2], 1, 1, file );
					fwrite( &pixel[1], 1, 1, file );
					fwrite( &pixel[0], 1, 1, file );
					pixel += pixelStride;
				}
				source -= rowStride;
			}
		} else if ( image->GetFormat() == NiRawImageData::FORMAT_RGBA ) {
			for ( unsigned int y = 0; y < header.height; y++ ) {
				unsigned char *pixel = source;
				for ( unsigned int x = 0; x < header.width; x++ ) {
					fwrite( &pixel[2], 1, 1, file );
					fwrite( &pixel[1], 1, 1, file );
					fwrite( &pixel[0], 1, 1, file );
					fwrite( &pixel[3], 1, 1, file );
					pixel += pixelStride;
				}
				source -= rowStride;
			}
		} else {
			delete pixels;
			delete row;
			fclose( file );
			return false;
		}
	}

	unsigned int offset = 0;
	fwrite( &offset, sizeof( offset ), 1, file );
	fwrite( &offset, sizeof( offset ), 1, file );
	fwrite( TGA_SIGNATURE, 1, sizeof( TGA_SIGNATURE ), file );
	delete pixels;
	delete row;
	fclose( file );
	return true;
}

/*
================
SaveBMPFile

The rows go bottom up, each padded to an even pixel count, through the
image's pixel format conversion.
================
*/
// FUNCTION: STBC 0x00458e40
// PARKED: declaration count: moved by the four constants of TGPoolManager.h, which every unit reads; source unchanged since it was exact
bool SaveBMPFile( const char *fileName, NiRawImageData *image ) {
	if ( fileName != NULL && image != NULL ) {
		FILE *file = fopen( fileName, "w+b" );
		if ( file != NULL ) {
			unsigned int width = image->GetWidth();
			int padding = 0;
			if ( width & 1 ) {
				padding = 3;
			}
			unsigned int rowSize = width * 3 + padding;

			BITMAPFILEHEADER fileHeader;
			memset( &fileHeader, 0, sizeof( fileHeader ) );
			fileHeader.bfType = 0x4D42;	// "BM"
			fileHeader.bfSize = image->GetHeight() * rowSize + sizeof( BITMAPFILEHEADER ) + sizeof( BITMAPINFOHEADER );
			fileHeader.bfOffBits = sizeof( BITMAPFILEHEADER ) + sizeof( BITMAPINFOHEADER );
			fwrite( &fileHeader, sizeof( fileHeader ), 1, file );

			BITMAPINFOHEADER infoHeader;
			memset( &infoHeader, 0, sizeof( infoHeader ) );
			infoHeader.biSize = sizeof( infoHeader );
			infoHeader.biWidth = width;
			if ( image->GetWidth() & 1 ) {
				infoHeader.biWidth++;
			}
			infoHeader.biHeight = image->GetHeight();
			infoHeader.biPlanes = 1;
			infoHeader.biBitCount = 24;
			infoHeader.biSizeImage = image->GetHeight() * rowSize;
			fwrite( &infoHeader, sizeof( infoHeader ), 1, file );

			unsigned char *pixels = new unsigned char[image->GetHeight() * rowSize];
			unsigned char *row = new unsigned char[rowSize];
			if ( pixels != NULL && row != NULL ) {
				NiPixelDesc format( 24, false, 0xFF0000, 0xFF00, 0xFF, 0, 8, 8, 8, 0, 16, 8, 0, 0 );
				if ( !image->ConvertToFormattedData( format, rowSize, pixels ) ) {
					delete pixels;
					delete row;
					fclose( file );
					return false;
				}
				for ( int bottom = image->GetHeight() - 1, top = 0; bottom > top; bottom--, top++ ) {
					memcpy( row, pixels + bottom * rowSize, rowSize );
					memcpy( pixels + bottom * rowSize, pixels + top * rowSize, rowSize );
					memcpy( pixels + top * rowSize, row, rowSize );
				}
				fwrite( pixels, image->GetHeight() * rowSize, 1, file );
				delete pixels;
				delete row;
				fclose( file );
				return true;
			}
			delete pixels;
			delete row;
			fclose( file );
		}
	}
	return false;
}

/*
================
BuildIdentityTable

Fills a 256-entry table with each index: a table that changes nothing (name
invented, as the builders after it). Nothing in retail calls it, and no
header declares it: nothing shows that one did.
================
*/
// FUNCTION: STBC 0x00459110
void BuildIdentityTable( unsigned char *table ) {
	for ( int i = 0; i < 256; i++ ) {
		table[i] = i;
	}
}

/*
================
BuildScaleTable
================
*/
// FUNCTION: STBC 0x00459130
void BuildScaleTable( unsigned char *table, float scale ) {
	for ( int i = 0; i < 256; i++ ) {
		table[i] = (unsigned char)( i * scale );
	}
}

/*
================
BuildGammaTable
================
*/
// FUNCTION: STBC 0x00459160
void BuildGammaTable( unsigned char *table, float gamma ) {
	float exponent = 1.0f / gamma;
	float scale = 255.0f / (float)pow( 255.0, exponent );
	for ( int i = 0; i < 256; i++ ) {
		table[i] = (unsigned char)( pow( i, exponent ) * scale );
	}
}

/*
================
BuildGammaRangeTable
================
*/
// FUNCTION: STBC 0x004591d0
void BuildGammaRangeTable( unsigned char *table, float inLow, float gamma, float inHigh, float outLow,
						   float outHigh ) {
	gamma = 1.0f / gamma;
	float top = pow( 1.0, gamma );
	float scale = ( inHigh - inLow ) / top;
	outHigh -= outLow;
	outLow *= 255.0f;
	for ( int i = 0; i < 256; i++ ) {
		table[i] = (unsigned char)( ( pow( i * ( 1.0f / 255.0f ), gamma ) * scale + inLow ) * outHigh + outLow );
	}
}

/*
================
BuildLevelsTable
================
*/
// FUNCTION: STBC 0x00459270
void BuildLevelsTable( unsigned char *table, float brightness, float contrast ) {
	float offset = brightness * 255.0f;
	for ( int i = 0; i < 256; i++ ) {
		float value = i * contrast + offset;
		if ( value > 255.0f ) {
			table[i] = 255;
		} else if ( value < 0.0f ) {
			table[i] = 0;
		} else {
			table[i] = (unsigned char)value;
		}
	}
}

/*
================
ApplyColorTable
================
*/
// FUNCTION: STBC 0x004592e0 ?ApplyColorTable@@YAXPAVNiRawImageData@@PBE@Z
void ApplyColorTable( NiRawImageData *image, const unsigned char *table ) {
	if ( image != NULL ) {
		int width = image->GetWidth();
		int pixelStride = image->GetPixelStride();
		int rowStride = image->GetRowStride();
		int height = image->GetHeight();
		unsigned char *pixel = image->GetPixels();
		int rowPadding = rowStride - pixelStride * width;
		for ( int y = 0; y < height; y++ ) {
			for ( int x = 0; x < width; x++ ) {
				*pixel = table[*pixel];
				pixel++;
				*pixel = table[*pixel];
				pixel++;
				*pixel = table[*pixel];
				pixel += pixelStride - 2;
			}
			pixel += rowPadding;
		}
	}
}

/*
================
ApplyColorTable
================
*/
// FUNCTION: STBC 0x00459360 ?ApplyColorTable@@YAXPAVNiImage@@PBE@Z
void ApplyColorTable( NiImage *image, const unsigned char *table ) {
	if ( image != NULL ) {
		ApplyColorTable( image->GetRawImageData(), table );
		image->IncChangeCount();
		image->ReloadFromSource();
	}
}
