/*
===============================================================================

	NiFile.h

	The disk implementation of NiBinaryStream: a stdio file read or written
	through a buffer of its own.

	Evidence: the vtable at 0x89C4D0 holds the scalar deleting destructor
	(0x86E600), the good-state test (0x86E690), the read (0x86E740) and the
	write (0x86E860). The constructor (0x86E550) opens the file "rb" or
	"wb", allocates the buffer and clears the read size at 0x10 and the
	position at 0x18; the destructor (0x86E620) flushes a written buffer and
	closes the file. The member and method names follow the Gamebryo lineage,
	which keeps the class.

===============================================================================
*/

#ifndef __NIFILE_H__
#define __NIFILE_H__

#include <stdio.h>
#include "NiBinaryStream.h"

// FUNCTION: STBC 0x86E600 ??_GNiFile@@UAEPAXI@Z @netimmerse/NiFile
class NiFile : public NiBinaryStream {
public:
	enum OpenMode {
		READ_ONLY,
		WRITE_ONLY
	};

							NiFile( const char *name, OpenMode mode, unsigned int bufferSize );
	virtual					~NiFile();

	virtual					operator bool() const;
	virtual unsigned int	Read( void *buffer_, unsigned int bytes );
	virtual unsigned int	Write( const void *buffer_, unsigned int bytes );

	// moves the file position as fseek does (SEEK_SET, SEEK_CUR, SEEK_END);
	// a move inside the read buffer keeps the buffer
	void					Seek( int offset, int whence );

protected:
	// writes out a written buffer, or drops a read one; false when the
	// write fails
	bool					Flush();

	// unbuffered transfers
	unsigned int			DiskRead( void *buffer_, unsigned int bytes );
	unsigned int			DiskWrite( const void *buffer_, unsigned int bytes );
public:

	// the fseek origins as data, which the image format readers load (Gamebryo
	// lineage: ms_iSeekSet, ms_iSeekCur, ms_iSeekEnd)
	static const int		seekSet;
	static const int		seekCur;
	static const int		seekEnd;

protected:
	FILE *					file;
	char *					buffer;
	unsigned int			bufferAllocSize;	// the buffer's size
	unsigned int			bufferReadSize;		// the bytes read into the buffer
	unsigned int			unknown14;			// TODO identity: never read or written by the class (Gamebryo 1.1.2's NiFile has m_uiPos right after m_uiBufferReadSize)
	unsigned int			pos;				// the position in the buffer
	bool					reading;			// opened READ_ONLY
	bool					good;				// opened, and no transfer has failed
};

#endif /* !__NIFILE_H__ */
