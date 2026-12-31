/*
===============================================================================

	TGStream.cpp

===============================================================================
*/

#include <io.h>
#include <math.h>
#include <string.h>

#include "TGStream.h"

// The smallest vector length the compressed vectors normalize (name invented).
#define VECTOR_EPSILON		1.0e-6f

// One axis of a compressed vector: a signed byte, 127 = 1.0 (name invented).
#define AXIS_SCALE			127.0f

// A compressed length relative to its maximum: an unsigned byte, 255 = 1.0
// (name invented).
#define LENGTH_SCALE		255.0f

/*
================
TGStream::TGStream
================
*/
// FUNCTION: STBC 0x006d1fc0
TGStream::TGStream( void ) {
	file = NULL;
	writeMode = 0;
	exception = new TGStreamException( TGSTREAM_OK );
	vectorX = 0.0f;
	vectorY = 0.0f;
	vectorZ = 0.0f;
}

/*
================
TGStream::~TGStream
================
*/
// FUNCTION: STBC 0x006d2050
TGStream::~TGStream( void ) {
	Close();
	delete exception;
}

/*
================
TGStream::Open

Opens fileName with the fopen mode.
================
*/
// FUNCTION: STBC 0x006d2080
void TGStream::Open( char *fileName, char *mode ) {
	if ( file != NULL ) {
		Fail( TGSTREAM_ALREADY_OPEN );
	}
	writeMode = 0;
	exception->code = TGSTREAM_OK;
	file = fopen( fileName, mode );
	if ( file == NULL ) {
		exception->code = TGSTREAM_OPEN_FAILED;
	}
}

/*
================
TGStream::Close
================
*/
// FUNCTION: STBC 0x006d20e0
void TGStream::Close( void ) {
	if ( file != NULL ) {
		fclose( file );
		file = NULL;
	}
}

/*
================
TGStream::GetLength

The file's length, or -1 with TGSTREAM_NOT_OPEN recorded (not thrown).
================
*/
// FUNCTION: STBC 0x006d2100
int TGStream::GetLength( void ) {
	if ( file != NULL ) {
		return _filelength( file->_file );
	}
	exception->code = TGSTREAM_NOT_OPEN;
	return -1;
}

/*
================
TGStream::SetWriteMode

A file stream takes its mode from fopen.
================
*/
// FUNCTION: STBC 0x006d2130
void TGStream::SetWriteMode( int writeMode ) {
}

/*
================
TGStream::GetWriteMode
================
*/
// FUNCTION: STBC 0x006d2140
int TGStream::GetWriteMode( void ) {
	return writeMode;
}

/*
================
TGStream::Read
================
*/
// FUNCTION: STBC 0x006d2150
void TGStream::Read( void *buffer, int size ) {
	fread( buffer, size, 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
}

/*
================
TGStream::Write
================
*/
// FUNCTION: STBC 0x006d21a0
void TGStream::Write( void *buffer, int size ) {
	fwrite( buffer, size, 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::ReadCLine

Reads up to size - 1 characters, through terminator. A newline terminator
reads with fgets, and running into the end of the file isn't an error.
================
*/
// FUNCTION: STBC 0x006d21f0
void TGStream::ReadCLine( char *buffer, int size, char terminator ) {
	if ( terminator == '\n' ) {
		if ( fgets( buffer, size, file ) == NULL ) {
			exception->code = TGSTREAM_READ_FAILED;
			if ( !feof( file ) ) {
				throw exception;
			}
		}
		return;
	}

	int i;
	for ( i = 0; i < size - 1 && !feof( file ); i++ ) {
		buffer[i] = fgetc( file );
		if ( buffer[i] == terminator ) {
			i++;
			break;
		}
	}
	buffer[i] = '\0';
}

/*
================
TGStream::WriteCLine
================
*/
// FUNCTION: STBC 0x006d22a0
void TGStream::WriteCLine( char *string ) {
	if ( fputs( string, file ) == EOF ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::ReadCString

Reads a string WriteCString wrote, cut to size - 1 characters.
================
*/
// FUNCTION: STBC 0x006d22e0
void TGStream::ReadCString( char *buffer, int size ) {
	long length = ReadLong();
	if ( length > size - 1 ) {
		length = size - 1;
	}
	if ( length > 0 ) {
		Read( buffer, length );
	}
	buffer[length] = '\0';
}

/*
================
TGStream::WriteCString

Writes the length, then the characters without the terminator.
================
*/
// FUNCTION: STBC 0x006d2330
void TGStream::WriteCString( char *string ) {
	int length;
	for ( length = 0; string[length] != '\0'; length++ ) {
	}
	WriteLong( length );
	Write( string, length );
}

/*
================
TGStream::ReadAllocatedString

Reads a string WriteAllocatedString wrote into a new buffer; NULL for an empty
string or one longer than a positive maxLength. The name is SWON's: in its
Placement Tool build the same slot 10 of TGStream's vtable (Tesla_pt.exe
0xD269D1, TGStream.cpp; its slot 4 is TGBufferStream::Read, as ours) asserts
"ReadAllocatedString appears to be reading invalid data" on the length it
reads first.
================
*/
// FUNCTION: STBC 0x006d2370
char *TGStream::ReadAllocatedString( int maxLength ) {
	long length = ReadLong();
	if ( length <= 0 ) {
		return NULL;
	}
	if ( length > maxLength && maxLength > 0 ) {
		return NULL;
	}
	char *string = new char[length];
	Read( string, length );
	return string;
}

/*
================
TGStream::WriteAllocatedString

Writes the length with the terminator, then the characters and the
terminator; 0 alone for NULL.
================
*/
// FUNCTION: STBC 0x006d23c0
void TGStream::WriteAllocatedString( char *string ) {
	if ( string == NULL ) {
		WriteLong( 0 );
		return;
	}
	int length = strlen( string ) + 1;
	WriteLong( length );
	Write( string, length );
}

/*
================
TGStream::ReadCWLine

Reads up to size - 1 wide characters, through terminator.
================
*/
// FUNCTION: STBC 0x006d2400
void TGStream::ReadCWLine( unsigned short *buffer, int size, unsigned short terminator ) {
	for ( int i = 0; i < size - 1 && !feof( file ); i++ ) {
		unsigned short c;
		fread( &c, sizeof( c ), 1, file );
		buffer[i] = c;
		if ( c == 0 ) {
			return;
		}
		if ( c == terminator ) {
			buffer[i + 1] = 0;
			return;
		}
	}
}

/*
================
TGStream::WriteCWLine

Writes the wide characters without the terminator.
================
*/
// FUNCTION: STBC 0x006d2470
void TGStream::WriteCWLine( unsigned short *string ) {
	while ( *string != 0 ) {
		PutWChar( *string );
		string++;
	}
}

/*
================
TGStream::ReadChar
================
*/
// FUNCTION: STBC 0x006d24b0
char TGStream::ReadChar( void ) {
	char value = fgetc( file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::ReadWChar
================
*/
// FUNCTION: STBC 0x006d24f0
short TGStream::ReadWChar( void ) {
	// MATCH-PENDING: R17, the value is read through GetWChar (invented): only the frame slot it shares with the thrown pointer shows it
	unsigned short value = GetWChar();
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::ReadShort
================
*/
// FUNCTION: STBC 0x006d2540
short TGStream::ReadShort( void ) {
	short value;
	fread( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::ReadInt
================
*/
// FUNCTION: STBC 0x006d2590
int TGStream::ReadInt( void ) {
	int value;
	fread( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::ReadLong
================
*/
// FUNCTION: STBC 0x006d25e0
long TGStream::ReadLong( void ) {
	long value;
	fread( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::ReadID
================
*/
// FUNCTION: STBC 0x006d2630
long TGStream::ReadID( void ) {
	long id;
	fread( &id, sizeof( id ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return id;
}

/*
================
TGStream::ReadFloat
================
*/
// FUNCTION: STBC 0x006d2680
float TGStream::ReadFloat( void ) {
	float value;
	fread( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::ReadDouble
================
*/
// FUNCTION: STBC 0x006d26d0
double TGStream::ReadDouble( void ) {
	double value;
	fread( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_READ_FAILED );
	}
	return value;
}

/*
================
TGStream::WriteChar
================
*/
// FUNCTION: STBC 0x006d2720
void TGStream::WriteChar( char value ) {
	fputc( value, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteWChar
================
*/
// FUNCTION: STBC 0x006d2770
void TGStream::WriteWChar( unsigned short c ) {
	PutWChar( c );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteShort
================
*/
// FUNCTION: STBC 0x006d27c0
void TGStream::WriteShort( short value ) {
	fwrite( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteInt
================
*/
// FUNCTION: STBC 0x006d2810
void TGStream::WriteInt( int value ) {
	fwrite( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteLong
================
*/
// FUNCTION: STBC 0x006d2860
void TGStream::WriteLong( long value ) {
	fwrite( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteFloat
================
*/
// FUNCTION: STBC 0x006d28b0
void TGStream::WriteFloat( float value ) {
	fwrite( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteDouble
================
*/
// FUNCTION: STBC 0x006d2900
void TGStream::WriteDouble( double value ) {
	fwrite( &value, sizeof( value ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::WriteID
================
*/
// FUNCTION: STBC 0x006d2950
void TGStream::WriteID( long id ) {
	fwrite( &id, sizeof( id ), 1, file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_WRITE_FAILED );
	}
}

/*
================
TGStream::CompressVector

Compresses a vector to its direction and its length.
================
*/
// FUNCTION: STBC 0x006d29a0
void TGStream::CompressVector( float x, float y, float z, char *outX, char *outY, char *outZ, float *outLength ) {
	float length = (float)sqrt( x * x + y * y + z * z );
	*outLength = length;
	if ( length > VECTOR_EPSILON ) {
		float scale = 1.0f / length;
		x *= scale;
		y *= scale;
		z *= scale;
	} else {
		x = 0.0f;
		y = 0.0f;
		z = 0.0f;
		*outLength = 0.0f;
	}
	*outX = (char)( x * AXIS_SCALE );
	*outY = (char)( y * AXIS_SCALE );
	*outZ = (char)( z * AXIS_SCALE );
}

/*
================
TGStream::ExpandVector

Expands a vector of CompressVector.
================
*/
// FUNCTION: STBC 0x006d2a60
void TGStream::ExpandVector( float *outX, float *outY, float *outZ, char x, char y, char z, float length ) {
	// MATCH-PENDING: R17, the axes are converted into float locals before the scale only for the schedule: retail widens the y axis after the x store's pointer load; `(float)` casts, `* ( 1.0f / AXIS_SCALE )` and int locals give ours; no fld/fstp copy shows the locals
	float fx = x;
	float fy = y;
	float fz = z;
	*outX = fx / AXIS_SCALE;
	*outY = fy / AXIS_SCALE;
	*outZ = fz / AXIS_SCALE;
	*outX *= length;
	*outY *= length;
	*outZ *= length;
}

/*
================
TGStream::CompressVectorPackedLength

Compresses a vector to its direction and a 16-bit length.
================
*/
// FUNCTION: STBC 0x006d2ad0
void TGStream::CompressVectorPackedLength( float x, float y, float z, char *outX, char *outY, char *outZ, unsigned short *outLength ) {
	float length = (float)sqrt( x * x + y * y + z * z );
	if ( length > VECTOR_EPSILON ) {
		float scale = 1.0f / length;
		x *= scale;
		y *= scale;
		z *= scale;
	} else {
		x = 0.0f;
		y = 0.0f;
		z = 0.0f;
		length = 0.0f;
	}
	*outX = (char)( x * AXIS_SCALE );
	*outY = (char)( y * AXIS_SCALE );
	*outZ = (char)( z * AXIS_SCALE );
	*outLength = PackLength( length );
}

/*
================
TGStream::ExpandVectorPackedLength

Expands a vector of CompressVectorPackedLength.
================
*/
// FUNCTION: STBC 0x006d2ba0
void TGStream::ExpandVectorPackedLength( float *outX, float *outY, float *outZ, char x, char y, char z, unsigned short length ) {
	// MATCH-PENDING: R17, the axes are converted into float locals before the scale only for the schedule: retail widens the y axis after the x store's pointer load; `(float)` casts, `* ( 1.0f / AXIS_SCALE )` and int locals give ours; no fld/fstp copy shows the locals
	float scale = UnpackLength( length );
	float fx = x;
	float fy = y;
	float fz = z;
	*outX = fx / AXIS_SCALE;
	*outY = fy / AXIS_SCALE;
	*outZ = fz / AXIS_SCALE;
	*outX *= scale;
	*outY *= scale;
	*outZ *= scale;
}

/*
================
TGStream::CompressUnitVector

Compresses a unit vector without its length.
================
*/
// FUNCTION: STBC 0x006d2c10
void TGStream::CompressUnitVector( float x, float y, float z, char *outX, char *outY, char *outZ ) {
	*outX = (char)( x * AXIS_SCALE );
	*outY = (char)( y * AXIS_SCALE );
	*outZ = (char)( z * AXIS_SCALE );
}

/*
================
ExpandDirection

The direction of a compressed vector: its axes, normalized again (name
invented).
================
*/
static inline void ExpandDirection( float *outX, float *outY, float *outZ, char x, char y, char z ) {
	float fx = x;
	float fy = y;
	float fz = z;
	*outX = fx / AXIS_SCALE;
	*outY = fy / AXIS_SCALE;
	*outZ = fz / AXIS_SCALE;
	float length = (float)sqrt( *outX * *outX + *outY * *outY + *outZ * *outZ );
	if ( length > VECTOR_EPSILON ) {
		float scale = 1.0f / length;
		*outX *= scale;
		*outY *= scale;
		*outZ *= scale;
	} else {
		*outX = 0.0f;
		*outY = 0.0f;
		*outZ = 0.0f;
	}
}

/*
================
TGStream::ExpandUnitVector

Expands a vector of CompressUnitVector, normalized again.
================
*/
// FUNCTION: STBC 0x006d2c60
void TGStream::ExpandUnitVector( float *outX, float *outY, float *outZ, char x, char y, char z ) {
	// MATCH-PENDING: R17, the axes are converted into float locals before the scale only for the schedule: retail widens the y axis after the x store's pointer load; `(float)` casts, `* ( 1.0f / AXIS_SCALE )` and int locals give ours; no fld/fstp copy shows the locals
	ExpandDirection( outX, outY, outZ, x, y, z );
}

/*
================
TGStream::CompressBoundedVector

Compresses a vector to its direction and a byte of its length relative to
maxLength.
================
*/
// FUNCTION: STBC 0x006d2d10
void TGStream::CompressBoundedVector( float x, float y, float z, char *outX, char *outY, char *outZ, unsigned char *outLength, float maxLength ) {
	float length;
	CompressVector( x, y, z, outX, outY, outZ, &length );
	if ( length > maxLength ) {
		length = maxLength;
	}
	*outLength = (unsigned char)( length / maxLength * LENGTH_SCALE );
}

/*
================
TGStream::ExpandBoundedVector

Expands a vector of CompressBoundedVector.
================
*/
// FUNCTION: STBC 0x006d2d70
void TGStream::ExpandBoundedVector( float *outX, float *outY, float *outZ, char x, char y, char z, unsigned char length, float maxLength ) {
	// MATCH-PENDING: R17, the axes are converted into float locals before the scale only for the schedule: retail widens the y axis after the x store's pointer load; `(float)` casts, `* ( 1.0f / AXIS_SCALE )` and int locals give ours; no fld/fstp copy shows the locals
	ExpandDirection( outX, outY, outZ, x, y, z );
	float scale = length * maxLength * ( 1.0f / LENGTH_SCALE );
	*outX *= scale;
	*outY *= scale;
	*outZ *= scale;
}

/*
================
TGStream::WriteUnitVector

Writes a unit vector in three bytes.
================
*/
// FUNCTION: STBC 0x006d2e50
void TGStream::WriteUnitVector( float x, float y, float z ) {
	char packedX, packedY, packedZ;
	CompressUnitVector( x, y, z, &packedX, &packedY, &packedZ );
	WriteChar( packedX );
	WriteChar( packedY );
	WriteChar( packedZ );
}

/*
================
TGStream::ReadUnitVector

Reads a vector of WriteUnitVector.
================
*/
// FUNCTION: STBC 0x006d2eb0
void TGStream::ReadUnitVector( float *x, float *y, float *z ) {
	char packedX = ReadChar();
	char packedY = ReadChar();
	char packedZ = ReadChar();
	ExpandUnitVector( x, y, z, packedX, packedY, packedZ );
}

/*
================
TGStream::WriteVector

Writes a vector in three bytes and its length as a float or, with
packedLength, in 16 bits.
================
*/
// FUNCTION: STBC 0x006d2f10
void TGStream::WriteVector( float x, float y, float z, bool packedLength ) {
	char packedX, packedY, packedZ;
	unsigned short shortLength;
	float length;
	if ( packedLength ) {
		CompressVectorPackedLength( x, y, z, &packedX, &packedY, &packedZ, &shortLength );
	} else {
		CompressVector( x, y, z, &packedX, &packedY, &packedZ, &length );
	}
	WriteChar( packedX );
	WriteChar( packedY );
	WriteChar( packedZ );
	if ( packedLength ) {
		WriteShort( shortLength );
	} else {
		WriteFloat( length );
	}
}

/*
================
TGStream::ReadVector

Reads a vector of WriteVector.
================
*/
// FUNCTION: STBC 0x006d2fd0
void TGStream::ReadVector( float *x, float *y, float *z, bool packedLength ) {
	char packedX = ReadChar();
	char packedY = ReadChar();
	char packedZ = ReadChar();
	if ( packedLength ) {
		unsigned short length = ReadShort();
		ExpandVectorPackedLength( x, y, z, packedX, packedY, packedZ, length );
	} else {
		float length = ReadFloat();
		ExpandVector( x, y, z, packedX, packedY, packedZ, length );
	}
}

/*
================
TGStream::WriteBoundedVector

Writes a vector in four bytes, its length relative to maxLength.
================
*/
// FUNCTION: STBC 0x006d3070
void TGStream::WriteBoundedVector( float x, float y, float z, float maxLength ) {
	char packedX, packedY, packedZ;
	unsigned char packedLength;
	CompressBoundedVector( x, y, z, &packedX, &packedY, &packedZ, &packedLength, maxLength );
	WriteChar( packedX );
	WriteChar( packedY );
	WriteChar( packedZ );
	WriteChar( packedLength );
}

/*
================
TGStream::ReadBoundedVector

Reads a vector of WriteBoundedVector.
================
*/
// FUNCTION: STBC 0x006d30e0
void TGStream::ReadBoundedVector( float *x, float *y, float *z, float maxLength ) {
	char packedX = ReadChar();
	char packedY = ReadChar();
	char packedZ = ReadChar();
	unsigned char packedLength = ReadChar();
	ExpandBoundedVector( x, y, z, packedX, packedY, packedZ, packedLength, maxLength );
}

/*
================
TGStream::SetPosition

Moves to offset, fseek style.
================
*/
// FUNCTION: STBC 0x006d3150
void TGStream::SetPosition( long offset, int origin ) {
	fseek( file, offset, origin );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_SEEK_FAILED );
	}
}

/*
================
TGStream::GetPos
================
*/
// FUNCTION: STBC 0x006d31a0
long TGStream::GetPos( void ) {
	long position = ftell( file );
	if ( ferror( file ) ) {
		Fail( TGSTREAM_SEEK_FAILED );
	}
	return position;
}

/*
================
TGStream::Eof
================
*/
// FUNCTION: STBC 0x006d31e0
bool TGStream::Eof( void ) {
	return feof( file ) ? true : false;
}

/*
================
TGStream::GetErrorCode

The code of the last failure.
================
*/
// FUNCTION: STBC 0x006d31f0
int TGStream::GetErrorCode( void ) {
	return exception->code;
}

/*
================
TGStream::ClearError

Clears the last failure.
================
*/
// FUNCTION: STBC 0x006d3200
void TGStream::ClearError( void ) {
	exception->code = TGSTREAM_OK;
	clearerr( file );
}

/*
================
TGStreamException::TGStreamException
================
*/
// FUNCTION: STBC 0x006d3220
TGStreamException::TGStreamException( int code ) {
	this->code = code;
	unknown04 = 0;
}

/*
================
TGStreamException::~TGStreamException
================
*/
// FUNCTION: STBC 0x006d3240
TGStreamException::~TGStreamException( void ) {
}
