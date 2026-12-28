// NiSGIReader.cpp -- the SGI image reader of NiImageFilter::ReadImageFile (unit name invented)

#include "NiRTLib.h"
#include "NiFile.h"
#include "NiRawImageData.h"
#include "NiImageFile.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00824670 _$E70
// FUNCTION: STBC 0x00824690 _$E17
// FUNCTION: STBC 0x008246b0 _$E15
// FUNCTION: STBC 0x008246c0 _$E23
// FUNCTION: STBC 0x008246e0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x008246f0 _$E56
// FUNCTION: STBC 0x00824700 _$E63

// the SGI image file's magic number
#define SGI_MAGIC				474
// the header's storage formats
#define SGI_STORAGE_VERBATIM	0
#define SGI_STORAGE_RLE			1
// the size of the header block; the pixels or the RLE tables follow it
#define SGI_HEADER_SIZE			512

// the leading fields of the 512 byte SGI header, in the file's order
// (DamageTool.exe's name: ProcessNormalRow takes a _SGIHeader *)
struct _SGIHeader {
	unsigned short			magic;
	unsigned char			storage;		// SGI_STORAGE_VERBATIM or SGI_STORAGE_RLE
	unsigned char			bpc;			// bytes per channel: 1 or 2
	unsigned short			dimension;
	unsigned short			xsize;
	unsigned short			ysize;
	unsigned short			zsize;			// channels: 1 grey, 2 grey and alpha, 3 RGB, 4 RGBA
	unsigned int			pixmin;
	unsigned int			pixmax;
	char					dummy[4];
	char					name[80];
	unsigned int			colormap;
};

// reads one channel value from the pixel data, advancing the cursor
typedef unsigned char ( *NiSGIGetChannel )( unsigned char *&cursor );

// reads one row of one channel into dest, a channel value every stride bytes
typedef void ( *NiSGIReadRow )( unsigned char *dest, int row, int channel, _SGIHeader *header,
	unsigned long *starts, NiSGIGetChannel getChannel, unsigned char *&cursor, int stride );

/*
================
GetByte

The file's numbers are big-endian.
================
*/
static unsigned char GetByte( NiFile &file ) {
	unsigned char value;
	NiStreamLoadBinary( file, value );
	return value;
}

/*
================
GetShort
================
*/
static unsigned short GetShort( NiFile &file ) {
	unsigned char bytes[2];
	NiStreamLoadBinary( file, bytes, sizeof( bytes ) );
	return ( bytes[0] << 8 ) + bytes[1];
}

/*
================
GetLong
================
*/
static unsigned int GetLong( NiFile &file ) {
	unsigned char bytes[4];
	NiStreamLoadBinary( file, bytes, sizeof( bytes ) );
	return ( ( ( ( ( bytes[0] << 8 ) + bytes[1] ) << 8 ) + bytes[2] ) << 8 ) + bytes[3];
}

/*
================
GetBytePixel

The name is DamageTool.exe's (0x474740, a file-local function in its symbol table).
================
*/
// FUNCTION: STBC 0x824500
static unsigned char GetBytePixel( unsigned char *&cursor ) {
	return *cursor++;
}

/*
================
GetWordPixel

The name is DamageTool.exe's (0x474750, a file-local function in its symbol table).

A 16 bit value, scaled down to a byte (as 255 to 1).
================
*/
// FUNCTION: STBC 0x824510
static unsigned char GetWordPixel( unsigned char *&cursor ) {
	unsigned short value;
	( (unsigned char *)&value )[1] = *cursor++;
	( (unsigned char *)&value )[0] = *cursor++;
	return value / 255;
}

/*
================
ProcessNormalRow

The name is DamageTool.exe's (0x474790, a file-local function in its symbol table).

The values follow one another in the data.
================
*/
// FUNCTION: STBC 0x824550
static void ProcessNormalRow( unsigned char *dest, int row, int channel, _SGIHeader *header,
	unsigned long *starts, NiSGIGetChannel getChannel, unsigned char *&cursor, int stride ) {
	unsigned short width = header->xsize;
	for ( unsigned short x = 0; x < width; x++ ) {
		*dest = getChannel( cursor );
		dest += stride;
	}
}

/*
================
ProcessRLERow

The name is DamageTool.exe's (0x4747D0, a file-local function in its symbol table).

The row starts where the start table says, as an offset into the file;
the data holds the file from the end of the two tables on. A count byte
with the high bit set is followed by that many values; without it, by one
value repeated that many times. A zero byte ends the row.
================
*/
// FUNCTION: STBC 0x824590
static void ProcessRLERow( unsigned char *dest, int row, int channel, _SGIHeader *header,
	unsigned long *starts, NiSGIGetChannel getChannel, unsigned char *&cursor, int stride ) {
	// a copy of dest moves, as in the debug NetImmerse 3.1 (AnimOnly 0x465054 stores the parameter into a local first);
	// retail keeps count in dest's own parameter slot (0x8245EC)
	unsigned char *out = dest;
	int dataStart = header->ysize * header->zsize * sizeof( unsigned int ) * 2 + SGI_HEADER_SIZE;	// (name invented)
	int offset = starts[row + channel * header->ysize] - dataStart;
	while ( true ) {
		unsigned char pixel = cursor[offset];
		if ( !pixel ) {
			break;
		}
		unsigned char *run = cursor + offset + 1;
		unsigned char count = pixel & 0x7F;
		if ( pixel & 0x80 ) {
			offset += count + 1;
			while ( count-- ) {
				*out = getChannel( run );
				out += stride;
			}
		} else {
			offset += 2;
			unsigned char value = getChannel( run );
			while ( count-- ) {
				*out = value;
				out += stride;
			}
		}
	}
}

/*
================
ResetImage

Gives the image the size of the header, with or without alpha (name
invented; AnimOnly.exe 0x46518A, which only NiReadSGI calls).
================
*/
static bool ResetImage( _SGIHeader *header, bool alpha, NiRawImageData *image ) {
	return image->Reset( alpha ? NiRawImageData::FORMAT_RGBA : NiRawImageData::FORMAT_RGB, header->xsize, header->ysize );
}

/*
================
NiReadSGI

Reads an SGI image of 1 to 4 channels, verbatim or run-length encoded,
with 8 or 16 bits a channel (RLE only with 8). Grey images are spread to
RGB; a second or fourth channel is the alpha. The rows are stored bottom
up.
================
*/
// FUNCTION: STBC 0x823F60
bool NiReadSGI( NiFile &file, NiRawImageData *image ) {
	unsigned long *starts = NULL;
	unsigned char *data = NULL;
	int dataSize = 0;
	int tableSize = 0;
	bool result = false;
	unsigned char *buffer = NULL;
	unsigned char *pixels = NULL;
	unsigned int stride = 0;
	_SGIHeader header;
	NiSGIReadRow readRow;

	header.magic = GetShort( file );
	if ( header.magic != SGI_MAGIC ) {
		return false;
	}
	if ( !file ) {
		return false;
	}
	header.storage = GetByte( file );
	if ( header.storage != SGI_STORAGE_RLE && header.storage != SGI_STORAGE_VERBATIM ) {
		return false;
	}
	if ( !file ) {
		return false;
	}
	header.bpc = GetByte( file );
	if ( header.bpc > 2 || header.bpc < 1 ) {
		return false;
	}
	header.dimension = GetShort( file );
	header.xsize = GetShort( file );
	header.ysize = GetShort( file );
	header.zsize = GetShort( file );
	header.pixmin = GetLong( file );
	header.pixmax = GetLong( file );
	file.Seek( sizeof( header.dummy ) + sizeof( header.name ), NiFile::seekCur );
	header.colormap = GetLong( file );
	file.Seek( SGI_HEADER_SIZE, NiFile::seekSet );

	if ( header.storage == SGI_STORAGE_RLE ) {
		// the start table, then the length table, a row of a channel each
		tableSize = header.ysize * header.zsize;
		if ( header.bpc != 1 ) {
			return false;
		}
		starts = new unsigned long[tableSize];
		if ( !starts ) {
			return false;
		}
		unsigned long *start = starts;
		int i;
		for ( i = 0; i < tableSize; i++ ) {
			*start++ = GetLong( file );
		}
		for ( i = 0; i < tableSize; i++ ) {
			dataSize += GetLong( file );
		}
		readRow = ProcessRLERow;
	} else {
		dataSize = header.xsize * header.ysize * header.zsize * header.bpc;
		readRow = ProcessNormalRow;
	}

	bool alpha = header.zsize > 3 || header.zsize == 2;
	if ( ResetImage( &header, alpha, image ) ) {
		int channels = header.zsize >= 3 ? 3 : 1;
		NiSGIGetChannel getChannel = header.bpc == 2 ? GetWordPixel : GetBytePixel;
		data = new unsigned char[dataSize];
		if ( data ) {
			if ( header.bpc == 1 ) {
				NiStreamLoadBinary( file, data, dataSize );
			} else {
				unsigned short *sample = (unsigned short *)data;
				for ( int i = 0; i < dataSize >> 1; i++ ) {
					*sample++ = GetShort( file );
				}
			}
			// AnimOnly.exe 0x4648D0 reads the image through its accessors, the
			// buffer kept between the two
			stride = image->GetRowStride();
			buffer = data;
			pixels = image->GetPixels();
			int pixelSize = alpha ? 4 : 3;
			int channel, row;
			for ( channel = 0; channel < 3; channel++ ) {
				// a grey image is read again for each color
				if ( channels == 1 ) {
					data = buffer;
				}
				for ( row = 0; row < header.ysize; row++ ) {
					unsigned char *dest = pixels + stride * ( header.ysize - row - 1 ) + channel;	// (name invented)
					readRow( dest, row,
						channels == 3 ? channel : 0, &header, starts, getChannel, data, pixelSize );
				}
			}
			if ( alpha ) {
				for ( row = 0; row < header.ysize; row++ ) {
					unsigned char *dest = pixels + stride * ( header.ysize - row - 1 ) + 3;	// (name invented)
					readRow( dest, row,
						channels, &header, starts, getChannel, data, pixelSize );
				}
			}
			result = true;
		}
	}

	if ( buffer ) {
		delete [] buffer;
	}
	if ( starts ) {
		delete [] starts;
	}
	return result;
}
