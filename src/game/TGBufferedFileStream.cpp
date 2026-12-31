/*
===============================================================================

	TGBufferedFileStream.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGBufferedFileStream.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006d3250 _$E36
// FUNCTION: STBC 0x006d3260 _$E33
// FUNCTION: STBC 0x006d3270 _$E35
// FUNCTION: STBC 0x006d3280 _$E34
// FUNCTION: STBC 0x006d3290 _$E42
// FUNCTION: STBC 0x006d32a0 _$E39
// FUNCTION: STBC 0x006d32b0 _$E41
// FUNCTION: STBC 0x006d32c0 _$E40

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006d3a60 _$E49
// FUNCTION: STBC 0x006d3a80 _$E48

/*
================
TGBufferedFileStream::TGBufferedFileStream

A closed stream with the buffer size; SetBufferSize makes the buffer.
================
*/
// FUNCTION: STBC 0x006d32d0
TGBufferedFileStream::TGBufferedFileStream( int bufferSize_ ) : buffer( NULL ), filePos( 0 ), bufferPos( 0 ) {
	bufferSize = bufferSize_;
	writing = false;
}

/*
================
TGBufferedFileStream::Open

Opens the file, and sizes the buffer when that worked.
================
*/
// FUNCTION: STBC 0x006d3350
void TGBufferedFileStream::Open( char *fileName, char *mode ) {
	TGStream::Open( fileName, mode );
	filePos = 0;
	bufferPos = 0;
	writing = false;
	if ( strchr( mode, 'w' ) || strchr( mode, 'W' ) ) {
		writing = true;
	}
	if ( GetErrorCode() == 0 ) {
		SetBufferSize( bufferSize );
	}
}

/*
================
TGBufferedFileStream::Close

Writes out what is pending, frees the buffer and closes the file.
================
*/
// FUNCTION: STBC 0x006d33c0
void TGBufferedFileStream::Close( void ) {
	if ( writing ) {
		Flush();
	}
	if ( buffer ) {
		delete buffer;
	}
	buffer = NULL;
	bufferSize = 0;
	filePos = 0;
	bufferPos = 0;
	writing = false;
	TGStream::Close();
}

/*
================
TGBufferedFileStream::SetBufferSize

Replaces the buffer, writing out what the old one held; a reading stream
fills the new one from where it was.
================
*/
// FUNCTION: STBC 0x006d3400
void TGBufferedFileStream::SetBufferSize( int size ) {
	if ( writing && buffer && bufferPos > 0 ) {
		Flush();
	}
	if ( buffer ) {
		delete buffer;
	}
	bufferSize = size;
	buffer = new char[size + 1];
	if ( !writing ) {
		TGStream::SetPosition( bufferPos + filePos, SEEK_SET );
		Refill();
	}
}

/*
================
TGBufferedFileStream::Flush

Writes the buffered bytes to the file.
================
*/
// FUNCTION: STBC 0x006d3470
void TGBufferedFileStream::Flush( void ) {
	if ( bufferPos > 0 ) {
		TGStream::Write( buffer, bufferPos );
		bufferPos = 0;
		filePos = TGStream::GetPos();
	}
}

/*
================
TGBufferedFileStream::Refill

Reads the next buffer's worth from where the buffer left off.
================
*/
// FUNCTION: STBC 0x006d34a0
void TGBufferedFileStream::Refill( void ) {
	if ( bufferPos > 0 ) {
		TGStream::SetPosition( filePos + bufferPos, SEEK_SET );
	}
	filePos = TGStream::GetPos();
	bufferPos = 0;
	TGStream::Read( buffer, bufferSize );
}

/*
================
TGBufferedFileStream::Read

A read as big as the buffer skips it.
================
*/
// FUNCTION: STBC 0x006d34e0
void TGBufferedFileStream::Read( void *data, int size ) {
	if ( size >= bufferSize ) {
		TGStream::SetPosition( bufferPos + filePos, SEEK_SET );
		TGStream::Read( data, size );
		filePos = TGStream::GetPos();
		Refill();
		return;
	}
	if ( bufferPos + size >= bufferSize ) {
		Refill();
	}
	memcpy( data, buffer + bufferPos, size );
	bufferPos += size;
}

/*
================
TGBufferedFileStream::Write

A write as big as the buffer skips it.
================
*/
// FUNCTION: STBC 0x006d3570
void TGBufferedFileStream::Write( void *data, int size ) {
	if ( size >= bufferSize ) {
		Flush();
		TGStream::SetPosition( bufferPos + filePos, SEEK_SET );
		TGStream::Write( data, size );
		filePos = TGStream::GetPos();
		return;
	}
	if ( bufferPos + size >= bufferSize ) {
		Flush();
	}
	memcpy( buffer + bufferPos, data, size );
	bufferPos += size;
}

/*
================
TGBufferedFileStream::ReadCLine

The string functions go through the file: the buffer is written out
first, or filled again after.
================
*/
// FUNCTION: STBC 0x006d3600
void TGBufferedFileStream::ReadCLine( char *string, int size, char terminator ) {
	TGStream::ReadCLine( string, size, terminator );
	Refill();
}

/*
================
TGBufferedFileStream::WriteCLine
================
*/
// FUNCTION: STBC 0x006d3630
void TGBufferedFileStream::WriteCLine( char *string ) {
	Flush();
	TGStream::WriteCLine( string );
	filePos = TGStream::GetPos();
}

/*
================
TGBufferedFileStream::ReadCString
================
*/
// FUNCTION: STBC 0x006d3660
void TGBufferedFileStream::ReadCString( char *string, int size ) {
	TGStream::ReadCString( string, size );
	Refill();
}

/*
================
TGBufferedFileStream::WriteCString
================
*/
// FUNCTION: STBC 0x006d3680
void TGBufferedFileStream::WriteCString( char *string ) {
	Flush();
	TGStream::WriteCString( string );
	filePos = TGStream::GetPos();
}

/*
================
TGBufferedFileStream::ReadCWLine
================
*/
// FUNCTION: STBC 0x006d36b0
void TGBufferedFileStream::ReadCWLine( unsigned short *string, int size, unsigned short terminator ) {
	TGStream::ReadCWLine( string, size, terminator );
	Refill();
}

/*
================
TGBufferedFileStream::WriteCWLine
================
*/
// FUNCTION: STBC 0x006d36e0
void TGBufferedFileStream::WriteCWLine( unsigned short *string ) {
	Flush();
	TGStream::WriteCWLine( string );
	filePos = TGStream::GetPos();
}

/*
================
TGBufferedFileStream::ReadChar

The value functions read from the buffer, filling it again when the
value may not fit.
================
*/
// FUNCTION: STBC 0x006d3710
char TGBufferedFileStream::ReadChar( void ) {
	if ( bufferPos + 1 >= bufferSize ) {
		Refill();
	}
	char value = buffer[bufferPos];
	bufferPos++;
	return value;
}

/*
================
TGBufferedFileStream::ReadWChar
================
*/
// FUNCTION: STBC 0x006d3740
short TGBufferedFileStream::ReadWChar( void ) {
	return ReadShort();
}

/*
================
TGBufferedFileStream::ReadShort
================
*/
// FUNCTION: STBC 0x006d3750
short TGBufferedFileStream::ReadShort( void ) {
	if ( bufferPos + 2 >= bufferSize ) {
		Refill();
	}
	short value = *(short *)( buffer + bufferPos );
	bufferPos += 2;
	return value;
}

/*
================
TGBufferedFileStream::ReadInt
================
*/
// FUNCTION: STBC 0x006d3780
int TGBufferedFileStream::ReadInt( void ) {
	if ( bufferPos + 4 >= bufferSize ) {
		Refill();
	}
	int value = *(int *)( buffer + bufferPos );
	bufferPos += 4;
	return value;
}

/*
================
TGBufferedFileStream::ReadLong
================
*/
// FUNCTION: STBC 0x006d37b0
long TGBufferedFileStream::ReadLong( void ) {
	if ( bufferPos + 4 >= bufferSize ) {
		Refill();
	}
	long value = *(long *)( buffer + bufferPos );
	bufferPos += 4;
	return value;
}

/*
================
TGBufferedFileStream::ReadID

An object's ID, as a long. Out of line: UtopiaModule::ProcessInternalLoad
calls it (0x445110) on its stream object.
================
*/
// FUNCTION: STBC 0x006d37e0
long TGBufferedFileStream::ReadID( void ) {
	return ReadLong();
}

/*
================
TGBufferedFileStream::ReadFloat
================
*/
// FUNCTION: STBC 0x006d37f0
float TGBufferedFileStream::ReadFloat( void ) {
	if ( bufferPos + 4 >= bufferSize ) {
		Refill();
	}
	float value = *(float *)( buffer + bufferPos );
	bufferPos += 4;
	return value;
}

/*
================
TGBufferedFileStream::ReadDouble
================
*/
// FUNCTION: STBC 0x006d3820
double TGBufferedFileStream::ReadDouble( void ) {
	// BUG: makes room for four bytes, not eight.
	if ( bufferPos + 4 >= bufferSize ) {
		Refill();
	}
	double value = *(double *)( buffer + bufferPos );
	bufferPos += 8;
	return value;
}

/*
================
TGBufferedFileStream::WriteChar

The value functions write to the buffer, writing it out first when the
value may not fit.
================
*/
// FUNCTION: STBC 0x006d3850
void TGBufferedFileStream::WriteChar( char value ) {
	if ( bufferPos + 1 >= bufferSize ) {
		Flush();
	}
	buffer[bufferPos] = value;
	bufferPos++;
}

/*
================
TGBufferedFileStream::WriteWChar
================
*/
// FUNCTION: STBC 0x006d3880
void TGBufferedFileStream::WriteWChar( unsigned short c ) {
	WriteShort( c );
}

/*
================
TGBufferedFileStream::WriteShort
================
*/
// FUNCTION: STBC 0x006d3890
void TGBufferedFileStream::WriteShort( short value ) {
	if ( bufferPos + 2 >= bufferSize ) {
		Flush();
	}
	*(short *)( buffer + bufferPos ) = value;
	bufferPos += 2;
}

/*
================
TGBufferedFileStream::WriteInt
================
*/
// FUNCTION: STBC 0x006d38d0
void TGBufferedFileStream::WriteInt( int value ) {
	if ( bufferPos + 4 >= bufferSize ) {
		Flush();
	}
	*(int *)( buffer + bufferPos ) = value;
	bufferPos += 4;
}

/*
================
TGBufferedFileStream::WriteLong
================
*/
// FUNCTION: STBC 0x006d3910
void TGBufferedFileStream::WriteLong( long value ) {
	if ( bufferPos + 4 >= bufferSize ) {
		Flush();
	}
	*(long *)( buffer + bufferPos ) = value;
	bufferPos += 4;
}

/*
================
TGBufferedFileStream::WriteFloat
================
*/
// FUNCTION: STBC 0x006d3950
void TGBufferedFileStream::WriteFloat( float value ) {
	if ( bufferPos + 4 >= bufferSize ) {
		Flush();
	}
	*(float *)( buffer + bufferPos ) = value;
	bufferPos += 4;
}

/*
================
TGBufferedFileStream::WriteDouble
================
*/
// FUNCTION: STBC 0x006d3990
void TGBufferedFileStream::WriteDouble( double value ) {
	if ( bufferPos + 8 >= bufferSize ) {
		Flush();
	}
	*(double *)( buffer + bufferPos ) = value;
	bufferPos += 8;
}

/*
================
TGBufferedFileStream::WriteID

An object's ID, as a long. Out of line: UtopiaModule::ProcessSave calls it
(0x44428F) on its stream object.
================
*/
// FUNCTION: STBC 0x006d39d0
void TGBufferedFileStream::WriteID( long id ) {
	WriteLong( id );
}

/*
================
TGBufferedFileStream::GetPos
================
*/
// FUNCTION: STBC 0x006d39e0
long TGBufferedFileStream::GetPos( void ) {
	return bufferPos + filePos;
}

/*
================
TGBufferedFileStream::SetPosition

Moves to offset, dropping the buffer.
================
*/
// FUNCTION: STBC 0x006d39f0
void TGBufferedFileStream::SetPosition( long offset, int origin ) {
	if ( writing ) {
		Flush();
	}
	TGStream::SetPosition( offset, origin );
	filePos = TGStream::GetPos();
	bufferPos = 0;
	if ( !writing ) {
		Refill();
	}
}

/*
================
TGBufferedFileStream::Eof

Whether the read position is at the file's end.
================
*/
// FUNCTION: STBC 0x006d3a40
bool TGBufferedFileStream::Eof( void ) {
	return bufferPos + filePos >= GetLength() ? true : false;
}
