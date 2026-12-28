// NiDrawableItem.cpp -- the cluster sorter's objects and their pool

#include "NiRTLib.h"
#include "NiSortedObject.h"
#include "NiNode.h"
#include "NiDynamicEffect.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00822440 _$E160
// FUNCTION: STBC 0x00822460 _$E17
// FUNCTION: STBC 0x00822480 _$E15
// FUNCTION: STBC 0x00822490 _$E23
// FUNCTION: STBC 0x008224b0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x008224c0 _$E53
// FUNCTION: STBC 0x008224d0 _$E57
// FUNCTION: STBC 0x008224e0 _$E102
// FUNCTION: STBC 0x008224f0 _$E115
// FUNCTION: STBC 0x00822500 _$E61
// FUNCTION: STBC 0x00822510 _$E65
// FUNCTION: STBC 0x00822520 _$E69
// FUNCTION: STBC 0x00822530 _$E73
// FUNCTION: STBC 0x00822540 _$E95
// FUNCTION: STBC 0x00822560 _$E127
// FUNCTION: STBC 0x00822550 _$E120
// FUNCTION: STBC 0x00822570 _$E131

// DATA: STBC 0x9A2D60 ?freeList@NiDrawableItem@@2PAV1@A
NiDrawableItem *NiDrawableItem::freeList;

// FUNCTION: STBC 0x008222c0 _$E148
// DATA: STBC 0x9A2D40 ?blocks@NiDrawableItem@@2V?$NiTSimpleList@PAD@@A
NiTSimpleList<char *> NiDrawableItem::blocks;

/*
================
NiDrawableItemShutdown

Frees the pool's heap blocks at exit; the list's own heap nodes are
not freed. The class has only its destructor: retail registers it
with atexit from a static initialiser of its own (0x8222D0), apart from
the list's constructor (0x8222C0), and expands it in 0x8222E0. DamageTool.exe
has the same three initialisers for its pooled NiBoxSortableItem,
whose list ms_blocks is a NiTSimpleList<char *> (as NiDrawableItem's). The class and object names
are invented.
================
*/
class NiDrawableItemShutdown {
public:
	~NiDrawableItemShutdown() {
		for ( NiTSimpleList<char *> *list = &NiDrawableItem::blocks; list; list = list->GetNext() ) {
			delete [] list->GetItem();
		}
	}
};

// FUNCTION: STBC 0x008222d0 _$E153
// FUNCTION: STBC 0x008222e0 _$E151
static NiDrawableItemShutdown shutdown;

// DATA: STBC 0x9797B8 ?blockSize@NiDrawableItem@@2HA
int NiDrawableItem::blockSize = 4;

/*
================
NiDrawableItem::operator new

Takes an object from the free list, refilling the list with a new block
when it is empty. Other sizes go to the heap.
================
*/
// FUNCTION: STBC 0x822300 ??2NiDrawableItem@@SAPAXIPBDH@Z
void *NiDrawableItem::operator new( size_t size, const char *file, int line ) {
	if ( size != sizeof( NiDrawableItem ) ) {
		return new char[size];
	}

	NiDrawableItem *object = freeList;
	if ( object ) {
		freeList = object->nextFree;
	} else {
		// a new block: the first object is returned, the others chained into
		// the free list
		size_t blockBytes = sizeof( NiDrawableItem ) * blockSize;
		object = (NiDrawableItem *)new char[blockBytes];
		if ( !object ) {
			return 0;
		}
		blocks.AddHead( (char *)object );
		for ( int i = 1; i < blockSize; i++ ) {
			object[i - 1].nextFree = &object[i];
		}
		object[blockSize - 1].nextFree = 0;
		freeList = &object[1];
	}
	return object;
}

/*
================
NiDrawableItem::operator delete

Returns the object to the free list.
================
*/
// FUNCTION: STBC 0x8223A0 ??3NiDrawableItem@@SAXPAX@Z
void NiDrawableItem::operator delete( void *block ) {
	NiDrawableItem *object = (NiDrawableItem *)block;
	object->nextFree = freeList;
	freeList = object;
}

/*
================
NiDrawableItem::DisplaySorted
================
*/
// FUNCTION: STBC 0x8223C0
void NiDrawableItem::DisplaySorted( NiCamera *camera ) {
	NiTimeController *controllers = geometry->GetControllers();
	if ( controllers ) {
		controllers->OnPreDisplay();
	}
	geometry->Display( camera );
}
