/*
===============================================================================

	NiSystem.h

	NetImmerse's platform services. The names follow the Gamebryo lineage
	(invented for this binary: no strings name them).

===============================================================================
*/

#ifndef __NISYSTEM_H__
#define __NISYSTEM_H__

#include "NiRTLib.h"
// as Gamebryo's NiSystem.h, through NiOS.h; DamageTool.exe's symbol numbers count the whole
// of it in the library's objects, but not in NiFile's and NiMemStream's
#include <windows.h>
#include "NiFile.h"

// the performance counter in seconds (QueryPerformanceCounter over
// QueryPerformanceFrequency)
float						NiGetCurrentTimeInSec();

// writes a string to the standard error stream (no callers)
void						NiWriteToStdErr( char *text );

// _access on the name: 0 when the file is accessible in the mode
int							NiAccess( const char *name, int mode );
// brings a path to the platform's form; nothing to do on Win32
void						NiStandardizeFilePath( char *&path );
// the size of the named file, 0 when it cannot be found
unsigned int				NiGetFileSize( const char *name );

// writes a string to the debugger
void						NiOutputDebugString( char *text );

// case-insensitive string comparisons, as _stricmp and _strnicmp
int							NiStricmp( const char *s1, const char *s2 );
int							NiStrnicmp( const char *s1, const char *s2, unsigned int count );

// a message box with an OK button and no owner
void						NiMessageBox( const char *text, const char *title );

// rotates a value right by a bit count (no callers; Gamebryo 1.2.2: NiRotr)
unsigned int				NiRotr( unsigned int value, int shift );

#endif /* !__NISYSTEM_H__ */
