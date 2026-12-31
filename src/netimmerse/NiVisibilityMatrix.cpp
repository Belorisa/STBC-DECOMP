// NiVisibilityMatrix.cpp -- ordering items by a pairwise comparison
//
// The file name is AnimOnly.exe's: its NiMain\NiVisibilityMatrix.cpp holds the
// debug copies of the constructor (0x466AD0) and ComputeMatrix (0x466DD2), and
// asserts on the members at 0xC-0x14.

#include "NiRTLib.h"
#include <assert.h>
#include "NiVisibilityMatrix.h"
// the items' class: DamageTool.exe's initialiser numbers count its three static members and
// NiPoint3.h's in this object
#include "NiClusterSortEntry.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00825b70 _$E64
// FUNCTION: STBC 0x00825b90 _$E17
// FUNCTION: STBC 0x00825bb0 _$E15
// FUNCTION: STBC 0x00825bc0 _$E23
// FUNCTION: STBC 0x00825be0 _$E21

/*
================
NiVisibilityMatrix::NiVisibilityMatrix
================
*/
// FUNCTION: STBC 0x8257F0
NiVisibilityMatrix::NiVisibilityMatrix( int maxItems_ ) {
	maxItems = maxItems_;
	maxEdges = maxItems_ * maxItems_;
	matrix = new char[maxEdges];
	assert( matrix );
	numBehind = new int[maxItems];
	assert( numBehind );
	numDepend = new int[maxItems];
	assert( numDepend );
	unsorted = new NiBoxSortableItem *[maxItems];
	assert( unsorted );
}

/*
================
NiVisibilityMatrix::~NiVisibilityMatrix
================
*/
// FUNCTION: STBC 0x825840
NiVisibilityMatrix::~NiVisibilityMatrix() {
	delete [] matrix;
	delete [] numBehind;
	delete [] numDepend;
	delete [] unsorted;
}

/*
================
NiVisibilityMatrix::SortItems
================
*/
// FUNCTION: STBC 0x825870
bool NiVisibilityMatrix::SortItems( NiBoxSortableItem **items, int count, NiTopologicalCompare compare, void *data ) {
	if ( count > maxItems ) {
		maxItems = count;
		maxEdges = count * count;
		delete [] matrix;
		delete [] numBehind;
		delete [] numDepend;
		delete [] unsorted;
		matrix = new char[maxEdges];
		assert( matrix );
		numBehind = new int[maxItems];
		assert( numBehind );
		numDepend = new int[maxItems];
		assert( numDepend );
		unsorted = new NiBoxSortableItem *[maxItems];
		assert( unsorted );
	}

	ComputeMatrix( items, count, compare, data );
	return TraverseMatrix( items, count );
}

/*
================
NiVisibilityMatrix::ComputeMatrix

Compares every pair once. An edge runs from the item that goes later to
the item that goes first.
Written as AnimOnly.exe's debug copy (0x466DD2) has it: the items walked
through a local copy, the diagonal indexed i * ( count + 1 ), each pair read
into locals before the comparison, and the matrix indexed column first.
================
*/
// FUNCTION: STBC 0x825910
void NiVisibilityMatrix::ComputeMatrix( NiBoxSortableItem **items, int count, NiTopologicalCompare compare, void *data ) {
	int *behind = numBehind;
	int *depend = numDepend;
	NiBoxSortableItem **item = items;
	NiBoxSortableItem **node = unsorted;
	int i;
	for ( i = 0; i < count; i++ ) {
		*behind++ = 0;
		*depend++ = 0;
		*node++ = *item++;
		matrix[i * ( count + 1 )] = 0;
	}

	for ( i = 0; i < count; i++ ) {
		for ( int j = i + 1; j < count; j++ ) {
			NiBoxSortableItem *a = unsorted[i];
			NiBoxSortableItem *b = unsorted[j];
			int order = compare( a, b, data );
			if ( order == 0 ) {
				matrix[i + j * count] = 0;
				matrix[j + i * count] = 0;
			} else if ( order < 0 ) {
				matrix[i + j * count] = 1;
				matrix[j + i * count] = 0;
				numBehind[i]++;
				numDepend[j]++;
			} else {
				matrix[i + j * count] = 0;
				matrix[j + i * count] = 1;
				numBehind[j]++;
				numDepend[i]++;
			}
		}
	}
}

/*
================
NiVisibilityMatrix::TraverseMatrix

Fills the items from the last to the first, each time with an item no
remaining edge leads to. When every remaining item has incoming edges the
graph has a cycle: the item with the fewest incoming edges goes next, the
one with the most outgoing edges among those.
================
*/
// FUNCTION: STBC 0x825A70
bool NiVisibilityMatrix::TraverseMatrix( NiBoxSortableItem **items, int count ) {
	bool cycle = false;

	for ( int k = count - 1; k >= 0; k-- ) {
		int i;
		for ( i = 0; i < count; i++ ) {
			if ( numBehind[i] == 0 ) {
				break;
			}
		}

		if ( i == count ) {
			cycle = true;
			int fewestIn = count + 1;
			int mostOut;
			for ( int j = 0; j < count; j++ ) {
				if ( numBehind[j] > 0 && numBehind[j] <= fewestIn ) {
					if ( numBehind[j] == fewestIn ) {
						if ( numDepend[j] > mostOut ) {
							mostOut = numDepend[j];
							i = j;
						}
					} else {
						fewestIn = numBehind[j];
						mostOut = numDepend[j];
						i = j;
					}
				}
			}
		}

		items[k] = unsorted[i];
		for ( int j = 0; j < count; j++ ) {
			if ( matrix[j + i * count] ) {
				numBehind[j]--;
			}
		}
		numDepend[i] = 0;
		numBehind[i] = -1;
	}

	return cycle;
}
