#include "TGMemory.h"

/*
===============================================================================

	TGMemory.cpp

	The global operator new and delete of the game: every C++ allocation goes
	to the pool manager, like the C allocations TGMemory.h routes there.

	Evidence: new-expressions in game code call 0x718CB0, which passes
	"UNKNOWN", 0 to the pool manager's allocator, and the standard library's
	allocator<T>::deallocate calls 0x718CF0, which passes its pointer to the
	pool manager's free.

===============================================================================
*/

/*
================
operator new
================
*/
// FUNCTION: STBC 0x00718cb0 ??2@YAPAXI@Z
void *operator new( size_t size ) {
	return g_kPoolManager.Malloc( size, TGMEMORY_FILE, TGMEMORY_LINE );
}

/*
================
operator new

With the caller's file and line, for a TGMEMORY_DEBUG build: nothing in
retail calls it. A later Totally Games debug build passes __FILE__ and
__LINE__ to the same operator at its new-expressions (Tesla_pt.exe 0xCE8BEA).
================
*/
// FUNCTION: STBC 0x00718cd0 ??2@YAPAXIPBDH@Z
void *operator new( size_t size, const char *file, int line ) {
	return g_kPoolManager.Malloc( size, file, line );
}

/*
================
operator delete
================
*/
// FUNCTION: STBC 0x00718cf0 ??3@YAXPAX@Z
void operator delete( void *block ) {
	g_kPoolManager.Free( block );
}

/*
===============================================================================

	The C allocation entry points: the Python units (and other C code built
	with the game's prelude) reach the pool manager through these, each
	passing its own file name for the TGMEMORY_DEBUG reports. Their names
	are invented (TGMalloc ... TGFree, the Debug forms taking the file and
	line; names invented); they have C linkage because C units call them.

===============================================================================
*/

/*
================
TGMallocDebug

The C malloc of the pool manager, with the caller's file and line.
================
*/
// FUNCTION: STBC 0x00718d00
void *TGMallocDebug( size_t size, const char *file, int line ) {
	return g_kPoolManager.Malloc( size, file, line );
}

/*
================
TGCallocDebug

The C calloc of the pool manager, with the caller's file and line.
================
*/
// FUNCTION: STBC 0x00718d20
void *TGCallocDebug( size_t count, size_t size, const char *file, int line ) {
	return g_kPoolManager.Calloc( count, size, file, line );
}

/*
================
TGReallocDebug

The C realloc of the pool manager, with the caller's file and line.
================
*/
// FUNCTION: STBC 0x00718d40
void *TGReallocDebug( void *block, size_t size, const char *file, int line ) {
	return g_kPoolManager.Realloc( block, size, file, line );
}

/*
================
TGMalloc

The C malloc of the pool manager.
================
*/
// FUNCTION: STBC 0x00718d60
void *TGMalloc( size_t size ) {
	return g_kPoolManager.Malloc( size, "UNKNOWN C malloc()", 0 );
}

/*
================
TGCalloc

The C calloc of the pool manager.
================
*/
// FUNCTION: STBC 0x00718d80
void *TGCalloc( size_t count, size_t size ) {
	return g_kPoolManager.Calloc( count, size, "UNKNOWN C calloc()", 0 );
}

/*
================
TGRealloc

The C realloc of the pool manager.
================
*/
// FUNCTION: STBC 0x00718da0
void *TGRealloc( void *block, size_t size ) {
	return g_kPoolManager.Realloc( block, size, "UNKNOWN C realloc()", 0 );
}

/*
================
TGFree

The C free of the pool manager.
================
*/
// FUNCTION: STBC 0x00718dc0
void TGFree( void *block ) {
	g_kPoolManager.Free( block );
}
