/*
===============================================================================

	TGBufferStream.cpp

===============================================================================
*/

#include <string.h>

#include "TGBufferStream.h"

/*
================
TGBufferStream::TGBufferStream
================
*/
// FUNCTION: STBC 0x006cefe0
TGBufferStream::TGBufferStream( void ) {
	buffer = NULL;
	bufferSize = 0;
	offset = 0;
	boolPosition = 0;
	boolMask = 0;
}

/*
================
TGBufferStream::GetBuffer
================
*/
// FUNCTION: STBC 0x006cf0c0
char *TGBufferStream::GetBuffer( void ) {
	return buffer;
}

/*
================
TGBufferStream::OpenBuffer

Starts a stream over a new buffer of size bytes.
================
*/
// FUNCTION: STBC 0x006cf0d0
void TGBufferStream::OpenBuffer( int size ) {
	AttachBuffer( new char[size], size );
}

/*
================
TGBufferStream::CloseBuffer

Closes the stream and frees its buffer.
================
*/
// FUNCTION: STBC 0x006cf100
void TGBufferStream::CloseBuffer( void ) {
	char *data = buffer;
	Close();
	delete [] data;
}

/*
================
TGBufferStream::~TGBufferStream
================
*/
// FUNCTION: STBC 0x006cf120
TGBufferStream::~TGBufferStream( void ) {
	Close();
}

/*
================
TGBufferStream::Open

A buffer stream can't open a file.
================
*/
// FUNCTION: STBC 0x006cf170
void TGBufferStream::Open( char *fileName, char *mode ) {
	exception->code = TGSTREAM_NOT_OPEN;
}

/*
================
TGBufferStream::AttachBuffer

Starts a stream over size bytes of data, which the caller keeps.
================
*/
// FUNCTION: STBC 0x006cf180
void TGBufferStream::AttachBuffer( char *data, int size ) {
	if ( buffer != NULL ) {
		exception->code = TGSTREAM_ALREADY_OPEN;
		return;
	}
	writeMode = 0;
	exception->code = TGSTREAM_OK;
	buffer = data;
	this->bufferSize = size;
	offset = 0;
	boolPosition = 0;
	boolMask = 0;
}

/*
================
TGBufferStream::Close
================
*/
// FUNCTION: STBC 0x006cf1c0
void TGBufferStream::Close( void ) {
	if ( buffer != NULL ) {
		buffer = NULL;
		bufferSize = 0;
		offset = 0;
		boolPosition = 0;
		boolMask = 0;
	} else {
		exception->code = TGSTREAM_NOT_OPEN;
	}
}

/*
================
TGBufferStream::GetLength
================
*/
// FUNCTION: STBC 0x006cf1f0
int TGBufferStream::GetLength( void ) {
	if ( buffer != NULL ) {
		return bufferSize;
	}
	exception->code = TGSTREAM_NOT_OPEN;
	return -1;
}

/*
================
TGBufferStream::SetWriteMode
================
*/
// FUNCTION: STBC 0x006cf210
void TGBufferStream::SetWriteMode( int writeMode ) {
}

/*
================
TGBufferStream::GetWriteMode
================
*/
// FUNCTION: STBC 0x006cf220
int TGBufferStream::GetWriteMode( void ) {
	return writeMode;
}

/*
================
TGBufferStream::Read

Copies what is left when the buffer runs out.
================
*/
// FUNCTION: STBC 0x006cf230
void TGBufferStream::Read( void *data, int count ) {
	if ( offset + count > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		int remaining = bufferSize - offset;
		if ( remaining > 0 ) {
			memcpy( data, buffer + offset, remaining );
			offset += remaining;
		}
		return;
	}
	memcpy( data, buffer + offset, count );
	offset += count;
}

/*
================
TGBufferStream::Write

Copies what fits when the buffer runs out.
================
*/
// FUNCTION: STBC 0x006cf2b0
void TGBufferStream::Write( void *data, int count ) {
	if ( offset + count > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		int remaining = bufferSize - offset;
		if ( remaining > 0 ) {
			memcpy( buffer + offset, data, remaining );
			offset += remaining;
		}
		return;
	}
	memcpy( buffer + offset, data, count );
	offset += count;
}

/*
================
TGBufferStream::ReadCLine

Reads up to the terminator, which is kept, or until the line or the buffer
is full, as TGStream::ReadCLine does from a file.
================
*/
// FUNCTION: STBC 0x006cf330
void TGBufferStream::ReadCLine( char *line, int lineSize, char terminator ) {
	int i;
	for ( i = 0; i < lineSize - 1 && offset < bufferSize; i++ ) {
		line[i] = buffer[offset];
		offset++;
		if ( line[i] == terminator ) {
			i++;
			break;
		}
	}
	line[i] = '\0';
}

/*
================
TGBufferStream::WriteCLine

Writes the line and a newline; a line that doesn't fit fills the buffer.
================
*/
// FUNCTION: STBC 0x006cf3a0
void TGBufferStream::WriteCLine( char *string ) {
	int length = strlen( string );
	if ( offset + length + 1 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		offset = bufferSize;
		return;
	}
	memcpy( buffer + offset, string, length );
	offset += length;
	buffer[offset] = '\n';
	offset++;
}

/*
================
TGBufferStream::ReadCString
================
*/
// FUNCTION: STBC 0x006cf410
void TGBufferStream::ReadCString( char *string, int stringSize ) {
	long length = ReadLong();
	if ( length > stringSize - 1 ) {
		length = stringSize - 1;
	}
	if ( length > 0 ) {
		Read( string, length );
	}
	string[length] = '\0';
}

/*
================
TGBufferStream::WriteCString
================
*/
// FUNCTION: STBC 0x006cf460
void TGBufferStream::WriteCString( char *string ) {
	int length;
	for ( length = 0; string[length] != '\0'; length++ ) {
	}
	WriteLong( length );
	Write( string, length );
}

/*
================
TGBufferStream::ReadCWLine
================
*/
// FUNCTION: STBC 0x006cf4a0
void TGBufferStream::ReadCWLine( unsigned short *line, int lineSize, unsigned short terminator ) {
	for ( int i = 0; i < lineSize - 1 && offset + 1 < bufferSize; i++ ) {
		unsigned short c = ReadShort();
		line[i] = c;
		if ( c == 0 ) {
			return;
		}
		if ( c == terminator ) {
			line[i + 1] = 0;
			return;
		}
	}
}

/*
================
TGBufferStream::WriteCWLine

Writes the wide characters and the terminator.
================
*/
// FUNCTION: STBC 0x006cf500
void TGBufferStream::WriteCWLine( unsigned short *string ) {
	while ( *string != 0 ) {
		WriteShort( *string );
		string++;
	}
	WriteShort( 0 );
}

/*
================
TGBufferStream::ReadChar
================
*/
// FUNCTION: STBC 0x006cf540
char TGBufferStream::ReadChar( void ) {
	if ( offset + 1 > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		return 0;
	}
	return buffer[offset++];
}

/*
================
TGBufferStream::ReadWChar
================
*/
// FUNCTION: STBC 0x006cf570
short TGBufferStream::ReadWChar( void ) {
	return ReadShort();
}

/*
================
TGBufferStream::ReadBool

Takes the next bit of the current packed byte.
================
*/
// FUNCTION: STBC 0x006cf580
bool TGBufferStream::ReadBool( void ) {
	if ( boolMask == 0 ) {
		if ( offset + 1 > bufferSize ) {
			// BUG: a read failure recorded as a write failure.
			exception->code = TGSTREAM_WRITE_FAILED;
			return false;
		}
		boolPosition = offset;
		boolMask = 1;
		offset++;
	}
	unsigned char packed = buffer[boolPosition];
	unsigned char count = packed >> MAX_PACKED_BOOLS;
	packed &= 0x1F;
	bool value;
	if ( packed & boolMask ) {
		value = true;
	} else {
		value = false;
	}
	unsigned char lastMask = 1 << count;
	boolMask <<= 1;
	if ( boolMask >= lastMask ) {
		boolMask = 0;
	}
	return value;
}

/*
================
TGBufferStream::ReadShort
================
*/
// FUNCTION: STBC 0x006cf600
short TGBufferStream::ReadShort( void ) {
	if ( offset + 2 > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		offset += 2;
		return 0;
	}
	short value = *(short *)( buffer + offset );
	offset += 2;
	return value;
}

/*
================
TGBufferStream::ReadInt
================
*/
// FUNCTION: STBC 0x006cf640
int TGBufferStream::ReadInt( void ) {
	if ( offset + 4 > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		offset += 4;
		return 0;
	}
	int value = *(int *)( buffer + offset );
	offset += 4;
	return value;
}

/*
================
TGBufferStream::ReadLong
================
*/
// FUNCTION: STBC 0x006cf670
long TGBufferStream::ReadLong( void ) {
	if ( offset + 4 > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		offset += 4;
		return 0;
	}
	long value = *(long *)( buffer + offset );
	offset += 4;
	return value;
}

/*
================
TGBufferStream::ReadID
================
*/
// FUNCTION: STBC 0x006cf6a0
long TGBufferStream::ReadID( void ) {
	return ReadLong();
}

/*
================
TGBufferStream::ReadFloat
================
*/
// FUNCTION: STBC 0x006cf6b0
float TGBufferStream::ReadFloat( void ) {
	if ( offset + 4 > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		offset += 4;
		return 0.0f;
	}
	float value = *(float *)( buffer + offset );
	offset += 4;
	return value;
}

/*
================
TGBufferStream::ReadDouble
================
*/
// FUNCTION: STBC 0x006cf6f0
double TGBufferStream::ReadDouble( void ) {
	if ( offset + 8 > bufferSize ) {
		exception->code = TGSTREAM_READ_FAILED;
		offset += 8;
		return 0.0;
	}
	double value = *(double *)( buffer + offset );
	offset += 8;
	return value;
}

/*
================
TGBufferStream::WriteChar
================
*/
// FUNCTION: STBC 0x006cf730
void TGBufferStream::WriteChar( char value ) {
	if ( offset + 1 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		return;
	}
	buffer[offset] = value;
	offset++;
}

/*
================
TGBufferStream::WriteWChar
================
*/
// FUNCTION: STBC 0x006cf760
void TGBufferStream::WriteWChar( unsigned short c ) {
	WriteShort( c );
}

/*
================
TGBufferStream::WriteBool

Sets the next bit of the current packed byte, starting a new byte after
MAX_PACKED_BOOLS.
================
*/
// FUNCTION: STBC 0x006cf770
void TGBufferStream::WriteBool( bool value ) {
	unsigned char packed;
	if ( boolMask == 0 ) {
		if ( offset + 1 > bufferSize ) {
			exception->code = TGSTREAM_WRITE_FAILED;
			offset = bufferSize;
			return;
		}
		boolPosition = offset;
		packed = 0;
		boolMask = 1;
		offset++;
	} else {
		packed = buffer[boolPosition];
	}
	unsigned char count = packed >> MAX_PACKED_BOOLS;
	packed &= 0x1F;
	if ( value ) {
		packed |= boolMask;
	}
	boolMask <<= 1;
	count++;
	packed |= count << MAX_PACKED_BOOLS;
	if ( count >= MAX_PACKED_BOOLS ) {
		boolMask = 0;
	}
	buffer[boolPosition] = packed;
}

/*
================
TGBufferStream::WriteShort
================
*/
// FUNCTION: STBC 0x006cf7f0
void TGBufferStream::WriteShort( short value ) {
	if ( offset + 2 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		offset = bufferSize;
		return;
	}
	*(short *)( buffer + offset ) = value;
	offset += 2;
}

/*
================
TGBufferStream::WriteInt
================
*/
// FUNCTION: STBC 0x006cf830
void TGBufferStream::WriteInt( int value ) {
	if ( offset + 4 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		offset = bufferSize;
		return;
	}
	*(int *)( buffer + offset ) = value;
	offset += 4;
}

/*
================
TGBufferStream::WriteLong
================
*/
// FUNCTION: STBC 0x006cf870
void TGBufferStream::WriteLong( long value ) {
	if ( offset + 4 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		offset = bufferSize;
		return;
	}
	*(long *)( buffer + offset ) = value;
	offset += 4;
}

/*
================
TGBufferStream::WriteFloat
================
*/
// FUNCTION: STBC 0x006cf8b0
void TGBufferStream::WriteFloat( float value ) {
	if ( offset + 4 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		offset = bufferSize;
		return;
	}
	*(float *)( buffer + offset ) = value;
	offset += 4;
}

/*
================
TGBufferStream::WriteDouble
================
*/
// FUNCTION: STBC 0x006cf8f0
void TGBufferStream::WriteDouble( double value ) {
	if ( offset + 8 > bufferSize ) {
		exception->code = TGSTREAM_WRITE_FAILED;
		offset = bufferSize;
		return;
	}
	*(double *)( buffer + offset ) = value;
	offset += 8;
}

/*
================
TGBufferStream::WriteID
================
*/
// FUNCTION: STBC 0x006cf930
void TGBufferStream::WriteID( long id ) {
	WriteLong( id );
}

/*
================
TGBufferStream::SetPosition

Moves to offset, fseek style.
================
*/
// FUNCTION: STBC 0x006cf940
void TGBufferStream::SetPosition( long offset, int origin ) {
	if ( origin == SEEK_SET ) {
		if ( offset >= bufferSize ) {
			exception->code = TGSTREAM_SEEK_FAILED;
			return;
		}
		this->offset = offset;
	} else if ( origin == SEEK_CUR ) {
		if ( this->offset + offset > bufferSize ) {
			exception->code = TGSTREAM_SEEK_FAILED;
			return;
		}
		this->offset += offset;
	} else {
		if ( offset >= bufferSize ) {
			exception->code = TGSTREAM_SEEK_FAILED;
			this->offset = 0;
			return;
		}
		this->offset = bufferSize - offset;
	}
}

/*
================
TGBufferStream::GetPos
================
*/
// FUNCTION: STBC 0x006cf9b0
long TGBufferStream::GetPos( void ) {
	return offset;
}

/*
================
TGBufferStream::Eof
================
*/
// FUNCTION: STBC 0x006cf9c0
bool TGBufferStream::Eof( void ) {
	return offset >= bufferSize ? true : false;
}
