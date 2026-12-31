/*
===============================================================================

	TGPoolManager.cpp

	The pool allocator behind every game allocation. This unit allocates its
	own buffers from the C runtime heap directly (the CRT malloc, realloc and
	free at 0x85B028, 0x85B536 and 0x85ADC4), so it undoes the game-wide
	macros of TGMemory.h.

	The TGMEMORY_DEBUG build kept the allocating file and line of every
	object and could dump them; in this build the dump functions are empty
	and DisplayFile says so.

===============================================================================
*/

#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <windows.h>

#include "TGPoolManager.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00718480 _$E453
// FUNCTION: STBC 0x007184a0 _$E452

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00718340 _$E36
// FUNCTION: STBC 0x00718350 _$E33
// FUNCTION: STBC 0x00718360 _$E35
// FUNCTION: STBC 0x00718370 _$E34
// FUNCTION: STBC 0x00718380 _$E42
// FUNCTION: STBC 0x00718390 _$E39
// FUNCTION: STBC 0x007183a0 _$E41
// FUNCTION: STBC 0x007183b0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007183c0 _$E75
// FUNCTION: STBC 0x007183d0 _$E74
// FUNCTION: STBC 0x007183e0 _$E79
// FUNCTION: STBC 0x007183f0 _$E78
// FUNCTION: STBC 0x00718400 _$E99
// FUNCTION: STBC 0x00718410 _$E98
// FUNCTION: STBC 0x00718420 _$E103
// FUNCTION: STBC 0x00718430 _$E102
// FUNCTION: STBC 0x00718440 _$E107
// FUNCTION: STBC 0x00718450 _$E106
// FUNCTION: STBC 0x00718460 _$E111
// FUNCTION: STBC 0x00718470 _$E110
// FUNCTION: STBC 0x007184b0 _$E117
// FUNCTION: STBC 0x007184c0 _$E116
// FUNCTION: STBC 0x007184d0 _$E128
// FUNCTION: STBC 0x007184e0 _$E127
// FUNCTION: STBC 0x007184f0 _$E142
// FUNCTION: STBC 0x00718500 _$E141
// FUNCTION: STBC 0x00718510 _$E147
// FUNCTION: STBC 0x00718520 _$E146
// FUNCTION: STBC 0x00718530 _$E156
// FUNCTION: STBC 0x00718540 _$E155
// FUNCTION: STBC 0x00718550 _$E160
// FUNCTION: STBC 0x00718560 _$E159
// FUNCTION: STBC 0x00718570 _$E167
// FUNCTION: STBC 0x00718580 _$E166
// FUNCTION: STBC 0x00718590 _$E174
// FUNCTION: STBC 0x007185a0 _$E173
// FUNCTION: STBC 0x007185b0 _$E184
// FUNCTION: STBC 0x007185c0 _$E183
// FUNCTION: STBC 0x007185d0 _$E188
// FUNCTION: STBC 0x007185e0 _$E187
// FUNCTION: STBC 0x007185f0 _$E193
// FUNCTION: STBC 0x00718600 _$E192
// FUNCTION: STBC 0x00718610 _$E198
// FUNCTION: STBC 0x00718620 _$E197
// FUNCTION: STBC 0x00718630 _$E207
// FUNCTION: STBC 0x00718640 _$E206
// FUNCTION: STBC 0x00718650 _$E211
// FUNCTION: STBC 0x00718660 _$E210
// FUNCTION: STBC 0x00718670 _$E218
// FUNCTION: STBC 0x00718680 _$E217
// FUNCTION: STBC 0x00718690 _$E222
// FUNCTION: STBC 0x007186a0 _$E221
// FUNCTION: STBC 0x007186b0 _$E228
// FUNCTION: STBC 0x007186c0 _$E227
// FUNCTION: STBC 0x007186d0 _$E232
// FUNCTION: STBC 0x007186e0 _$E231
// FUNCTION: STBC 0x007186f0 _$E236
// FUNCTION: STBC 0x00718700 _$E235
// FUNCTION: STBC 0x00718710 _$E240
// FUNCTION: STBC 0x00718720 _$E239
// FUNCTION: STBC 0x00718730 _$E244
// FUNCTION: STBC 0x00718740 _$E243
// FUNCTION: STBC 0x00718750 _$E248
// FUNCTION: STBC 0x00718760 _$E247
// FUNCTION: STBC 0x00718770 _$E252
// FUNCTION: STBC 0x00718780 _$E251
// FUNCTION: STBC 0x00718790 _$E256
// FUNCTION: STBC 0x007187a0 _$E255
// FUNCTION: STBC 0x007187b0 _$E260
// FUNCTION: STBC 0x007187c0 _$E259
// FUNCTION: STBC 0x007187d0 _$E264
// FUNCTION: STBC 0x007187e0 _$E263
// FUNCTION: STBC 0x007187f0 _$E269
// FUNCTION: STBC 0x00718800 _$E268
// FUNCTION: STBC 0x00718810 _$E274
// FUNCTION: STBC 0x00718820 _$E273
// FUNCTION: STBC 0x00718830 _$E278
// FUNCTION: STBC 0x00718840 _$E277
// FUNCTION: STBC 0x00718850 _$E283
// FUNCTION: STBC 0x00718860 _$E282
// FUNCTION: STBC 0x00718870 _$E287
// FUNCTION: STBC 0x00718880 _$E286
// FUNCTION: STBC 0x00718890 _$E291
// FUNCTION: STBC 0x007188a0 _$E290
// FUNCTION: STBC 0x007188b0 _$E295
// FUNCTION: STBC 0x007188c0 _$E294
// FUNCTION: STBC 0x007188d0 _$E299
// FUNCTION: STBC 0x007188e0 _$E298
// FUNCTION: STBC 0x007188f0 _$E304
// FUNCTION: STBC 0x00718900 _$E303
// FUNCTION: STBC 0x00718910 _$E308
// FUNCTION: STBC 0x00718920 _$E307
// FUNCTION: STBC 0x00718930 _$E312
// FUNCTION: STBC 0x00718940 _$E311
// FUNCTION: STBC 0x00718950 _$E316
// FUNCTION: STBC 0x00718960 _$E315
// FUNCTION: STBC 0x00718970 _$E322
// FUNCTION: STBC 0x00718980 _$E321
// FUNCTION: STBC 0x00718990 _$E327
// FUNCTION: STBC 0x007189a0 _$E326
// FUNCTION: STBC 0x007189b0 _$E332
// FUNCTION: STBC 0x007189c0 _$E331
// FUNCTION: STBC 0x007189d0 _$E336
// FUNCTION: STBC 0x007189e0 _$E335
// FUNCTION: STBC 0x007189f0 _$E341
// FUNCTION: STBC 0x00718a00 _$E340
// FUNCTION: STBC 0x00718a10 _$E345
// FUNCTION: STBC 0x00718a20 _$E344
// FUNCTION: STBC 0x00718a30 _$E349
// FUNCTION: STBC 0x00718a40 _$E348
// FUNCTION: STBC 0x00718a50 _$E354
// FUNCTION: STBC 0x00718a60 _$E353
// FUNCTION: STBC 0x00718a70 _$E358
// FUNCTION: STBC 0x00718a80 _$E357
// FUNCTION: STBC 0x00718a90 _$E363
// FUNCTION: STBC 0x00718aa0 _$E362
// FUNCTION: STBC 0x00718ab0 _$E367
// FUNCTION: STBC 0x00718ac0 _$E366
// FUNCTION: STBC 0x00718ad0 _$E371
// FUNCTION: STBC 0x00718ae0 _$E370
// FUNCTION: STBC 0x00718af0 _$E376
// FUNCTION: STBC 0x00718b00 _$E375
// FUNCTION: STBC 0x00718b10 _$E381
// FUNCTION: STBC 0x00718b20 _$E380
// FUNCTION: STBC 0x00718b30 _$E385
// FUNCTION: STBC 0x00718b40 _$E384
// FUNCTION: STBC 0x00718b50 _$E389
// FUNCTION: STBC 0x00718b60 _$E388
// FUNCTION: STBC 0x00718b70 _$E394
// FUNCTION: STBC 0x00718b80 _$E393
// FUNCTION: STBC 0x00718b90 _$E398
// FUNCTION: STBC 0x00718ba0 _$E397
// FUNCTION: STBC 0x00718bb0 _$E402
// FUNCTION: STBC 0x00718bc0 _$E401
// FUNCTION: STBC 0x00718bd0 _$E406
// FUNCTION: STBC 0x00718be0 _$E405
// FUNCTION: STBC 0x00718bf0 _$E410
// FUNCTION: STBC 0x00718c00 _$E409
// FUNCTION: STBC 0x00718c10 _$E419
// FUNCTION: STBC 0x00718c20 _$E418
// FUNCTION: STBC 0x00718c30 _$E424
// FUNCTION: STBC 0x00718c40 _$E423
// FUNCTION: STBC 0x00718c50 _$E428
// FUNCTION: STBC 0x00718c60 _$E427
// FUNCTION: STBC 0x00718c70 _$E433
// FUNCTION: STBC 0x00718c80 _$E432
// FUNCTION: STBC 0x00718c90 _$E438
// FUNCTION: STBC 0x00718ca0 _$E437

// The pools' own buffers come from the C runtime heap.
#undef malloc
#undef realloc
#undef free

// The instance's construction (its constructor is empty) and its destruction at exit.
// FUNCTION: STBC 0x007177d0 _$E443
// FUNCTION: STBC 0x007177e0 _$E440
// FUNCTION: STBC 0x007177f0 _$E442
// FUNCTION: STBC 0x00717800 _$E441

// DATA: STBC 0x00896acc
const int TGPool::INITIAL_GROWTH = 2;
// DATA: STBC 0x00896ad0
const int TGPool::MAX_GROWTH = 64;
// DATA: STBC 0x00896ad4
const int TGPoolManager::MAX_POOLED_SIZE = 128;
// DATA: STBC 0x00896ad8
const int TGPoolManager::MIN_SHRINK = 32;

// DATA: STBC 0x0099c478
TGPoolManager g_kPoolManager;

// DATA: STBC 0x0099c480
unsigned int TGPoolManager::numPools;
// DATA: STBC 0x0099c484
TGPool *TGPoolManager::pools;
// DATA: STBC 0x0099c488
unsigned int TGPoolManager::numUsedObjects;
// DATA: STBC 0x0099c48c
unsigned int TGPoolManager::usedObjectBytes;
// DATA: STBC 0x0099c490
unsigned int TGPoolManager::numPooledObjects;
// DATA: STBC 0x0099c494
unsigned int TGPoolManager::pooledBytes;
// DATA: STBC 0x0099c498
unsigned int TGPoolManager::numBlocks;
// DATA: STBC 0x0099c49c
unsigned int TGPoolManager::blockBytes;
// DATA: STBC 0x0099c4a0
unsigned int TGPoolManager::bytesInUse;
// DATA: STBC 0x0099c4a4
unsigned int TGPoolManager::highWaterBytes;
// DATA: STBC 0x0099c4a8
unsigned int TGPoolManager::lastHighWaterDump;
// DATA: STBC 0x0099c4ac
unsigned int TGPoolManager::highWaterDumpStart;
// DATA: STBC 0x0095c390
bool TGPoolManager::isAlive = true;
// DATA: STBC 0x0095c394
unsigned int TGPoolManager::highWaterDumpStep = 0xFFFFF;
// DATA: STBC 0x0095c398
unsigned short TGPoolManager::initialGrowth = TGPool::INITIAL_GROWTH;

/*
================
TGPoolBlock::GetSlot

The address of slot index.
================
*/
// FUNCTION: STBC 0x00717810
void *TGPoolBlock::GetSlot( int index ) {
	return data + objectSize * index;
}

/*
================
TGPoolManager::~TGPoolManager

From here on a pool is purged as soon as its last object is freed.
================
*/
// FUNCTION: STBC 0x00717830
TGPoolManager::~TGPoolManager( void ) {
	isAlive = false;
	Purge();
}

/*
================
TGPoolManager::AddBytesInUse

Counts bytes newly in use and, once the use passes highWaterDumpStart,
dumps the allocations at every new high water mark highWaterDumpStep
bytes above the last one. The helper is ours (invented): retail repeats
these statements in Malloc, Realloc and TGPool::Allocate, which are exact
with them written out too.
================
*/
inline void TGPoolManager::AddBytesInUse( unsigned int bytes ) {
	bytesInUse += bytes;
	if ( highWaterBytes < bytesInUse ) {
		highWaterBytes = bytesInUse;
		if ( highWaterDumpStart != 0 && bytesInUse > highWaterDumpStart && bytesInUse - lastHighWaterDump > highWaterDumpStep ) {
			lastHighWaterDump = bytesInUse;
			g_kPoolManager.DumpFile( "HighWaterUsage.mem" );
		}
	}
}

/*
================
TGPoolManager::Malloc

Allocates size bytes: game code's malloc.
================
*/
// FUNCTION: STBC 0x00717840
void *TGPoolManager::Malloc( size_t size, const char *file, int line ) {
	if ( size == 0 ) {
		size = 1;
	}
	if ( size & 3 ) {
		size += 4 - ( size & 3 );
	}

	void *block;
	if ( size > MAX_POOLED_SIZE ) {
		size_t *header = (size_t *)malloc( size + sizeof( size_t ) );
		*header = size;
		block = header + 1;
		numBlocks++;
		blockBytes += size;
		AddBytesInUse( size );
	} else {
		size_t *header = (size_t *)GetPool( size + sizeof( size_t ) )->Allocate( file, line );
		*header = size;
		block = header + 1;
	}
	return block;
}

/*
================
TGPoolManager::Calloc

Allocates count zeroed elements of size bytes: game code's calloc.
================
*/
// FUNCTION: STBC 0x00717920
void *TGPoolManager::Calloc( size_t count, size_t size, const char *file, int line ) {
	size_t total = count * size;
	void *block = Malloc( total, file, line );
	if ( total != 0 ) {
		memset( block, 0, total );
	}
	return block;
}

/*
================
TGPoolManager::Free

Frees a block of Malloc: game code's free.
================
*/
// FUNCTION: STBC 0x00717960
void TGPoolManager::Free( void *block ) {
	if ( block != NULL ) {
		size_t *header = (size_t *)block - 1;
		size_t size = *header;
		if ( size > MAX_POOLED_SIZE ) {
			numBlocks--;
			blockBytes -= size;
			bytesInUse -= size;
			free( header );
			return;
		}
		FindPool( size + sizeof( size_t ) )->Free( header );
	}
}

/*
================
TGPoolManager::Realloc

Resizes a block of Malloc: game code's realloc. A pooled block
that shrinks by less than half, and by less than MIN_SHRINK bytes, stays
where it is.
================
*/
// FUNCTION: STBC 0x007179c0
void *TGPoolManager::Realloc( void *block, size_t size, const char *file, int line ) {
	if ( block == NULL && size == 0 ) {
		return NULL;
	}
	if ( size & 3 ) {
		size += 4 - ( size & 3 );
	}

	size_t oldSize = 0;
	if ( block != NULL ) {
		size_t *header = (size_t *)block - 1;
		oldSize = *header;
		if ( oldSize == size ) {
			return block;
		}
		if ( oldSize > MAX_POOLED_SIZE && size > MAX_POOLED_SIZE ) {
			header = (size_t *)realloc( header, size + sizeof( size_t ) );
			*header++ = size;
			size_t growth = size - oldSize;
			blockBytes += growth;
			AddBytesInUse( growth );
			return header;
		}
	}

	if ( oldSize <= MAX_POOLED_SIZE && size <= MAX_POOLED_SIZE && oldSize >= size && size >= oldSize / 2 && oldSize - size < MIN_SHRINK ) {
		return block;
	}

	void *newBlock = NULL;
	if ( size != 0 ) {
		newBlock = Malloc( size, file, line );
		if ( block != NULL ) {
			memcpy( newBlock, block, oldSize < size ? oldSize : size );
		}
	}
	if ( block != NULL ) {
		Free( block );
	}
	return newBlock;
}

/*
================
TGPoolManager::FindPool

The pool of objectSize, by binary search, or NULL.
================
*/
// FUNCTION: STBC 0x00717b20
TGPool *TGPoolManager::FindPool( unsigned int objectSize ) {
	int low = 0;
	int high = numPools - 1;
	while ( high >= low ) {
		int mid = ( low + high ) >> 1;
		if ( objectSize == pools[mid].objectSize ) {
			return &pools[mid];
		}
		if ( objectSize < pools[mid].objectSize ) {
			high = mid - 1;
		} else {
			low = mid + 1;
		}
	}
	return NULL;
}

/*
================
TGPoolManager::GetPool

The pool of objectSize; a new one is inserted in order when there is none.
================
*/
// FUNCTION: STBC 0x00717b70
TGPool *TGPoolManager::GetPool( unsigned int objectSize ) {
	int low = 0;
	int high = numPools - 1;
	while ( high >= low ) {
		int mid = ( low + high ) >> 1;
		if ( objectSize == pools[mid].objectSize ) {
			return &pools[mid];
		}
		if ( objectSize < pools[mid].objectSize ) {
			high = mid - 1;
		} else {
			low = mid + 1;
		}
	}

	pools = (TGPool *)realloc( pools, ( numPools + 1 ) * sizeof( TGPool ) );
	if ( (int)numPools > low ) {
		memmove( &pools[low + 1], &pools[low], ( numPools - low ) * sizeof( TGPool ) );
	}
	numPools++;
	pools[low].Init( objectSize );
	return &pools[low];
}

/*
================
TGPoolManager::Purge

Releases the pools that have no object in use.
================
*/
// FUNCTION: STBC 0x00717c30
void TGPoolManager::Purge( void ) {
	int count = numPools;
	for ( int i = numPools - 1; i >= 0; i-- ) {
		if ( pools[i].numUsed == 0 ) {
			pools[i].Release();
			count--;
			if ( count > i ) {
				memmove( &pools[i], &pools[i + 1], ( count - i ) * sizeof( TGPool ) );
			}
		} else {
			pools[i].Purge();
		}
	}

	if ( count == 0 ) {
		if ( pools != NULL ) {
			free( pools );
			pools = NULL;
		}
		numPools = 0;
	} else if ( count < numPools ) {
		// BUG: resizes the array to its old size, not to count pools.
		pools = (TGPool *)realloc( pools, numPools * sizeof( TGPool ) );
		numPools = count;
	}
}

/*
================
TGPoolManager::WalkObjects

Calls callback for every pooled object in use. Only the SWIG wrapper
TGPoolManager_WalkObjects calls it.
================
*/
// FUNCTION: STBC 0x00717cf0
void TGPoolManager::WalkObjects( TGPoolObjectCallback callback, void *userData ) {
	for ( unsigned int i = 0; i < numPools; i++ ) {
		pools[i].WalkObjects( callback, userData );
	}
}

/*
================
TGPoolManager::PrintPoolSummary

Writes the counters and one line per pool to the debugger.
================
*/
// FUNCTION: STBC 0x00717d30
void TGPoolManager::PrintPoolSummary( void ) {
	char buffer[256];

	sprintf( buffer, "\n**************************** TGPoolManager summary ****************************\nTGPoolManager: %d Pool%s of objects still in existence\n",
		numPools, numPools == 1 ? "" : "s" );
	OutputDebugString( buffer );
	sprintf( buffer, "\t\t%d used object%s\t\t%d used object bytes\t",
		numUsedObjects, numUsedObjects == 1 ? "" : "s", usedObjectBytes );
	OutputDebugString( buffer );
	sprintf( buffer, "(%d unused object%s, %d bytes in remaining buffers)\n",
		numPooledObjects, numPooledObjects == 1 ? "" : "s", pooledBytes );
	OutputDebugString( buffer );
	sprintf( buffer, "\t\t%d block%s\t\t\t%d block bytes\n",
		numBlocks, numBlocks == 1 ? "" : "s", blockBytes );
	OutputDebugString( buffer );
	sprintf( buffer, "\t\t%d total bytes leaked\n\n", bytesInUse );
	OutputDebugString( buffer );

	for ( unsigned int i = 0; i < numPools; i++ ) {
		sprintf( buffer, "\tPool of object size %d:\n\t\t%d total objects for %d total bytes.  %d remaining in use for %d used bytes\n",
			pools[i].objectSize, pools[i].numObjects, pools[i].totalBytes, pools[i].numUsed, pools[i].usedBytes );
		OutputDebugString( buffer );
	}
	OutputDebugString( "*******************************************************************************\n" );
}

/*
================
TGPoolManager::Unknown717EA0

Empty in this build; nothing calls it.
================
*/
// FUNCTION: STBC 0x00717ea0
void TGPoolManager::Unknown717EA0( int, int ) {
}

/*
================
TGPoolManager::PrintFull

Empty without TGMEMORY_DEBUG.
================
*/
// FUNCTION: STBC 0x00717eb0
void TGPoolManager::PrintFull( void ) {
}

/*
================
TGPoolManager::PrintSummary

Empty without TGMEMORY_DEBUG.
================
*/
// FUNCTION: STBC 0x00717ec0
void TGPoolManager::PrintSummary( void ) {
}

/*
================
TGPoolManager::DumpFile

Empty without TGMEMORY_DEBUG.
================
*/
// FUNCTION: STBC 0x00717ed0
void TGPoolManager::DumpFile( char *fileName ) {
}

/*
================
TGPoolManager::DumpObjects

Empty without TGMEMORY_DEBUG.
================
*/
// FUNCTION: STBC 0x00717ee0
void TGPoolManager::DumpObjects( char *fileName ) {
}

/*
================
TGPoolManager::DumpBlocks

Empty without TGMEMORY_DEBUG.
================
*/
// FUNCTION: STBC 0x00717ef0
void TGPoolManager::DumpBlocks( char *fileName ) {
}

/*
================
TGPoolManager::DisplayFile
================
*/
// FUNCTION: STBC 0x00717f00
void TGPoolManager::DisplayFile( char *fileName, bool ) {
	OutputDebugString( "Define TGMEMORY_DEBUG if you want to see mem-info.\n" );
}

/*
================
TGPool::Init
================
*/
// FUNCTION: STBC 0x00717f10
void TGPool::Init( unsigned int objectSize ) {
	this->objectSize = objectSize;
	numObjects = 0;
	totalBytes = 0;
	numUsed = 0;
	usedBytes = 0;
	numBlocks = 0;
	blocks = NULL;
	freeList = NULL;
	growth = TGPoolManager::initialGrowth;
	maxGrowth = MAX_GROWTH;
}

/*
================
TGPool::Release

Releases every block and the block array. totalBytes is left as it was.
================
*/
// FUNCTION: STBC 0x00717f50
void TGPool::Release( void ) {
	if ( numBlocks != 0 ) {
		for ( unsigned int i = 0; i < numBlocks; i++ ) {
			unsigned int count = blocks[i].numObjects;
			numObjects -= count;
			unsigned int bytes = objectSize * count;
			TGPoolManager::numPooledObjects -= count;
			TGPoolManager::pooledBytes -= bytes;
			TGPoolManager::bytesInUse -= bytes;
			blocks[i].Free();
		}
		free( blocks );
	}
}

/*
================
TGPoolBlock::Init
================
*/
// FUNCTION: STBC 0x00717fd0
void TGPoolBlock::Init( unsigned short numObjects, unsigned short objectSize ) {
	this->numObjects = numObjects;
	this->objectSize = objectSize;
	data = (char *)malloc( numObjects * objectSize );
}

/*
================
TGPoolBlock::Free
================
*/
// FUNCTION: STBC 0x00718000
void TGPoolBlock::Free( void ) {
	if ( data != NULL ) {
		free( data );
	}
}

/*
================
TGPool::Allocate

Takes a slot off the free list. An empty pool grows by a block holding as
many objects as are in use (growth for the first block), at most
maxGrowth.
================
*/
// FUNCTION: STBC 0x00718010
void *TGPool::Allocate( const char *file, int line ) {
	if ( freeList == NULL ) {
		unsigned int count = numUsed;
		if ( count == 0 ) {
			count = growth;
		}
		if ( count > maxGrowth ) {
			count = maxGrowth;
		}

		numBlocks++;
		blocks = (TGPoolBlock *)realloc( blocks, numBlocks * sizeof( TGPoolBlock ) );
		blocks[numBlocks - 1].Init( count, objectSize );
		for ( int i = count - 1; i >= 0; i-- ) {
			Free( blocks[numBlocks - 1].GetSlot( i ) );
		}

		// Free counted the new slots as released; take them back.
		numUsed += count;
		usedBytes += objectSize * count;
		TGPoolManager::numUsedObjects += count;
		TGPoolManager::usedObjectBytes += objectSize * count;

		unsigned int bytes = objectSize * count;
		numObjects += count;
		totalBytes += bytes;
		TGPoolManager::numPooledObjects += count;
		TGPoolManager::pooledBytes += bytes;
		TGPoolManager::AddBytesInUse( bytes );
	}

	void *object = freeList;
	freeList = *(void **)object;
	numUsed++;
	usedBytes += objectSize;
	TGPoolManager::numUsedObjects++;
	TGPoolManager::usedObjectBytes += objectSize;
	return object;
}

/*
================
TGPool::Free

Returns a slot to the free list. Once the pool manager is gone, an empty
pool is purged at once.
================
*/
// FUNCTION: STBC 0x00718180
void TGPool::Free( void *object ) {
	*(void **)object = freeList;
	freeList = object;
	numUsed--;
	usedBytes -= objectSize;
	TGPoolManager::numUsedObjects--;
	TGPoolManager::usedObjectBytes -= objectSize;
	if ( numUsed == 0 && !TGPoolManager::isAlive ) {
		g_kPoolManager.Purge();
	}
}

/*
================
TGPool::Purge

Releases the blocks' buffers of a pool with no object in use. Purge only
calls it for pools that have objects in use, so it never does anything.
================
*/
// FUNCTION: STBC 0x007181e0
void TGPool::Purge( void ) {
	if ( numUsed == 0 ) {
		for ( unsigned int i = 0; i < numBlocks; i++ ) {
			unsigned int count = blocks[i].numObjects;
			numObjects -= count;
			unsigned int bytes = objectSize * count;
			TGPoolManager::numPooledObjects -= count;
			TGPoolManager::pooledBytes -= bytes;
			TGPoolManager::bytesInUse -= bytes;
			blocks[i].Free();
		}
		freeList = NULL;
	}
}

/*
================
TGPool::WalkObjects

Calls callback for each slot in use, that is, each slot not on the free
list. Found free slots are moved out of the part of the list still to
be searched.
================
*/
// FUNCTION: STBC 0x00718260
void TGPool::WalkObjects( TGPoolObjectCallback callback, void *userData ) {
	if ( numUsed == 0 ) {
		return;
	}

	unsigned int remaining = numUsed;
	void **head = (void **)freeList;
	void **tail = head;
	for ( unsigned int b = 0; b < numBlocks; b++ ) {
		for ( unsigned int i = 0; i < blocks[b].numObjects; i++ ) {
			void **prev = tail;
			void **node = head;
			void *object = blocks[b].GetSlot( i );
			for ( ; node != NULL; prev = node, node = (void **)*node ) {
				if ( node == object ) {
					if ( head == node ) {
						tail = head;
						head = (void **)*node;
					} else {
						*prev = *node;
						*node = freeList;
						freeList = node;
					}
					break;
				}
			}
			if ( node == NULL ) {
				callback( object, objectSize, userData );
				if ( --remaining == 0 ) {
					return;
				}
			}
		}
	}
}
