/*
===============================================================================

	TGStream.h

	A binary stream over a C runtime FILE, the base of TGBufferStream. Errors
	are reported by throwing the stream's TGStreamException (by pointer: the
	throw information at 0x8ADE80 names "PAVTGStreamException@@"), with its
	code set to one of the tgStreamError_t values.

	The class name is SWIG's type string "TGStream *" (0x912788), and the
	method names are those of the TGBufferStream_* wrappers for the same
	vtable slots. The destructor is not virtual: TGBufferStream's destructor
	calls it directly, and slot 0 opens a file.

	Slots 34-47 read and write vectors compressed to three signed bytes (one
	byte per axis, 127 = 1.0), with the length kept as a float, a 16-bit
	value or a byte scaled to a maximum. They use no member, but they are
	virtual all the same.

===============================================================================
*/

#ifndef __TGSTREAM_H__
#define __TGSTREAM_H__

#include <stdio.h>

// The code a TGStreamException carries. The names are invented; the values
// are the ones each failure stores.
enum tgStreamError_t {
	TGSTREAM_OK				= 0,
	TGSTREAM_OPEN_FAILED	= -1,
	TGSTREAM_NOT_OPEN		= -2,
	TGSTREAM_ALREADY_OPEN	= -3,
	TGSTREAM_READ_FAILED	= -4,
	TGSTREAM_WRITE_FAILED	= -5,
	TGSTREAM_SEEK_FAILED	= -6
};

/*
===============================================================================

	TGStreamException

	What a stream throws. 0x14 bytes; only the first two members are ever
	written.

===============================================================================
*/

class TGStreamException {
public:
					TGStreamException( int code );
					~TGStreamException( void );

	int				code;			// 0x00 a tgStreamError_t
	int				unknown04;		// 0x04
	int				unknown08;		// 0x08
	int				unknown0C;		// 0x0C
	int				unknown10;		// 0x10
};

// The 16-bit length codec of the compressed vectors, in the unit after
// TGStream's (0x6D3290..); its owner is unknown, and the names are
// invented from what the two do (the speed of a state update goes
// through it too).
unsigned short		PackLength( float length );
float				UnpackLength( unsigned short packed );

/*
===============================================================================

	TGStream

	0x1C bytes.

===============================================================================
*/

class TGStream {
public:
					TGStream( void );
					~TGStream( void );

	// fopen()s the file (name invented).
	virtual void	Open( char *fileName, char *mode );
	virtual void	Close( void );
	virtual void	SetWriteMode( int writeMode );
	virtual int		GetWriteMode( void );
	virtual void	Read( void *buffer, int size );
	virtual void	Write( void *buffer, int size );
	virtual void	ReadCLine( char *buffer, int size, char terminator );
	virtual void	WriteCLine( char *string );
	virtual void	ReadCString( char *buffer, int size );
	virtual void	WriteCString( char *string );
	virtual char *	ReadAllocatedString( int maxLength );
	// Writes what ReadAllocatedString reads: the length, then the string
	// with its terminator (name invented).
	virtual void	WriteAllocatedString( char *string );
	virtual void	ReadCWLine( unsigned short *buffer, int size, unsigned short terminator );
	virtual void	WriteCWLine( unsigned short *string );
	virtual short	ReadWChar( void );
	virtual void	WriteWChar( unsigned short c );
	// A pointer saved as a long: the Save/Load code of the game objects
	// writes its nodes' addresses and maps the saved ones to the loaded
	// nodes (names invented).
	virtual long	ReadPointer( void );
	virtual void	WritePointer( long value );
	virtual bool	ReadBool( void );
	virtual void	WriteBool( bool value );
	virtual char	ReadChar( void );
	virtual void	WriteChar( char value );
	virtual short	ReadShort( void );
	virtual void	WriteShort( short value );
	virtual int		ReadInt( void );
	virtual void	WriteInt( int value );
	virtual long	ReadLong( void );
	virtual void	WriteLong( long value );
	virtual float	ReadFloat( void );
	virtual void	WriteFloat( float value );
	virtual double	ReadDouble( void );
	virtual void	WriteDouble( double value );
	virtual long	ReadID( void );
	virtual void	WriteID( long id );
	// The compressed vectors (names invented): a unit vector in three
	// bytes, a vector with its length as a float or a packed 16-bit value,
	// and a vector with its length as a byte of maxLength (bounded). The
	// Compress/Expand slots convert without reading or writing.
	virtual void	WriteUnitVector( float x, float y, float z );
	virtual void	ReadUnitVector( float *x, float *y, float *z );
	virtual void	WriteVector( float x, float y, float z, bool packedLength );
	virtual void	ReadVector( float *x, float *y, float *z, bool packedLength );
	virtual void	WriteBoundedVector( float x, float y, float z, float maxLength );
	virtual void	ReadBoundedVector( float *x, float *y, float *z, float maxLength );
	virtual void	CompressVector( float x, float y, float z, char *outX, char *outY, char *outZ, float *outLength );
	virtual void	CompressVectorPackedLength( float x, float y, float z, char *outX, char *outY, char *outZ, unsigned short *outLength );
	virtual void	CompressUnitVector( float x, float y, float z, char *outX, char *outY, char *outZ );
	virtual void	CompressBoundedVector( float x, float y, float z, char *outX, char *outY, char *outZ, unsigned char *outLength, float maxLength );
	virtual void	ExpandVector( float *outX, float *outY, float *outZ, char x, char y, char z, float length );
	virtual void	ExpandVectorPackedLength( float *outX, float *outY, float *outZ, char x, char y, char z, unsigned short length );
	virtual void	ExpandUnitVector( float *outX, float *outY, float *outZ, char x, char y, char z );
	virtual void	ExpandBoundedVector( float *outX, float *outY, float *outZ, char x, char y, char z, unsigned char length, float maxLength );
	// Read a compressed vector into vectorX..vectorZ, and return its axes
	// (names invented).
	virtual void	LoadBoundedVector( float maxLength );
	virtual void	LoadUnitVector( void );
	virtual void	LoadVector( void );
	virtual float	GetVectorX( void );
	virtual float	GetVectorY( void );
	virtual float	GetVectorZ( void );
	virtual long	GetPos( void );
	// fseek()s: GetPos's counterpart. SWON's name: its TGBufferStream asserts
	// "SetPosition() for buffered write files hasn't been written yet." in the
	// same slot after GetPos's (Tesla_pt.exe 0xD23CF5).
	virtual void	SetPosition( long offset, int origin );
	virtual int		GetLength( void );
	virtual bool	Eof( void );
	// The code of the last failure, and clearing it (names invented).
	virtual int		GetErrorCode( void );
	virtual void	ClearError( void );

protected:
	void			Fail( int code );				// (invented)
	void			PutWChar( unsigned short c );	// (invented)
	unsigned short	GetWChar( void );				// (invented)

	TGStreamException *	exception;		// 0x04 thrown on every failure
	FILE *			file;			// 0x08
	int				writeMode;		// 0x0C
	float			vectorX;		// 0x10 the vector LoadVector and its kind read (names invented)
	float			vectorY;		// 0x14
	float			vectorZ;		// 0x18
};

/*
================
TGStream::Fail

Records code in the stream's exception and throws it (invented).
================
*/
inline void TGStream::Fail( int code ) {
	exception->code = code;
	throw exception;
}

/*
================
TGStream::PutWChar

Writes one wide character, unchecked. The name is invented, the helper is
not: WriteWChar loads its argument and stores it back before the fwrite
(0x6D2770: mov eax, [esp+8]; mov [esp+8], eax), the inline's parameter.
================
*/
inline void TGStream::PutWChar( unsigned short c ) {
	fwrite( &c, sizeof( c ), 1, file );
}

/*
================
TGStream::GetWChar

Reads one wide character, unchecked (invented). Only ReadWChar's frame
shows it: its value and the thrown pointer share one slot, where the
written-out ReadShort keeps two.
================
*/
inline unsigned short TGStream::GetWChar( void ) {
	unsigned short c;
	fread( &c, sizeof( c ), 1, file );
	return c;
}

/*
================
TGStream::ReadPointer
================
*/
// FUNCTION: STBC 0x006cf010 @game/TGBufferStream
inline long TGStream::ReadPointer( void ) {
	return ReadLong();
}

/*
================
TGStream::WritePointer
================
*/
// FUNCTION: STBC 0x006cf020 @game/TGBufferStream
inline void TGStream::WritePointer( long value ) {
	WriteLong( value );
}

/*
================
TGStream::ReadBool
================
*/
// FUNCTION: STBC 0x006d2030 @game/TGStream
inline bool TGStream::ReadBool( void ) {
	return ReadChar() ? true : false;
}

/*
================
TGStream::WriteBool
================
*/
// FUNCTION: STBC 0x006d2040 @game/TGStream
inline void TGStream::WriteBool( bool value ) {
	WriteChar( value );
}

/*
================
TGStream::LoadBoundedVector

Reads a vector of slot 39 into vectorX..vectorZ.
================
*/
// FUNCTION: STBC 0x006cf030 @game/TGBufferStream
inline void TGStream::LoadBoundedVector( float maxLength ) {
	ReadBoundedVector( &vectorX, &vectorY, &vectorZ, maxLength );
}

/*
================
TGStream::LoadUnitVector

Reads a vector of slot 35 into vectorX..vectorZ.
================
*/
// FUNCTION: STBC 0x006cf050 @game/TGBufferStream
inline void TGStream::LoadUnitVector( void ) {
	ReadUnitVector( &vectorX, &vectorY, &vectorZ );
}

/*
================
TGStream::LoadVector

Reads a vector of slot 37 into vectorX..vectorZ.
================
*/
// FUNCTION: STBC 0x006cf070 @game/TGBufferStream
inline void TGStream::LoadVector( void ) {
	ReadVector( &vectorX, &vectorY, &vectorZ, false );
}

/*
================
TGStream::GetVectorX
================
*/
// FUNCTION: STBC 0x006cf090 @game/TGBufferStream
inline float TGStream::GetVectorX( void ) {
	return vectorX;
}

/*
================
TGStream::GetVectorY
================
*/
// FUNCTION: STBC 0x006cf0a0 @game/TGBufferStream
inline float TGStream::GetVectorY( void ) {
	return vectorY;
}

/*
================
TGStream::GetVectorZ
================
*/
// FUNCTION: STBC 0x006cf0b0 @game/TGBufferStream
inline float TGStream::GetVectorZ( void ) {
	return vectorZ;
}

#endif /* !__TGSTREAM_H__ */
