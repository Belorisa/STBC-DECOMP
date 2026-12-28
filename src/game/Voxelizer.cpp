/*
===============================================================================

	Voxelizer.cpp

===============================================================================
*/

#include <iostream>
#include <stdlib.h>
#include <string.h>

#include "NiMath.h"
// retail's registration run has only these engine classes, in this order: no NiMain.h
#include "NiNode.h"
#include "NiPlane.h"
#include "NiTriShape.h"
#include "NiTriShapeData.h"
#include "Voxelizer.h"
#include "NiBinaryVoxelExtraData.h"
#include "NiLines.h"
#include "OBBNode.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004b0fa0 _$E187
// FUNCTION: STBC 0x004b0fc0 _$E186

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004b08c0 _$E32
// FUNCTION: STBC 0x004b08d0 _$E29
// FUNCTION: STBC 0x004b08e0 _$E31
// FUNCTION: STBC 0x004b08f0 _$E30
// FUNCTION: STBC 0x004b0900 _$E38
// FUNCTION: STBC 0x004b0910 _$E35
// FUNCTION: STBC 0x004b0920 _$E37
// FUNCTION: STBC 0x004b0930 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004b0e10 _$E68
// FUNCTION: STBC 0x004b0e20 _$E67
// FUNCTION: STBC 0x004b0e30 _$E72
// FUNCTION: STBC 0x004b0e40 _$E71
// FUNCTION: STBC 0x004b0e50 _$E76
// FUNCTION: STBC 0x004b0e60 _$E75
// FUNCTION: STBC 0x004b0e70 _$E80
// FUNCTION: STBC 0x004b0e80 _$E79
// FUNCTION: STBC 0x004b0e90 _$E84
// FUNCTION: STBC 0x004b0ea0 _$E83
// FUNCTION: STBC 0x004b0eb0 _$E106
// FUNCTION: STBC 0x004b0ec0 _$E105
// FUNCTION: STBC 0x004b0ed0 _$E111
// FUNCTION: STBC 0x004b0ee0 _$E110
// FUNCTION: STBC 0x004b0ef0 _$E115
// FUNCTION: STBC 0x004b0f00 _$E114
// FUNCTION: STBC 0x004b0f30 _$E128
// FUNCTION: STBC 0x004b0f40 _$E127
// FUNCTION: STBC 0x004b0fd0 _$E132
// FUNCTION: STBC 0x004b0fe0 _$E131
// FUNCTION: STBC 0x004b0ff0 _$E136
// FUNCTION: STBC 0x004b1000 _$E135
// FUNCTION: STBC 0x004b1010 _$E143
// FUNCTION: STBC 0x004b1020 _$E142
// FUNCTION: STBC 0x004b1030 _$E147
// FUNCTION: STBC 0x004b1040 _$E146
// FUNCTION: STBC 0x004b1050 _$E153
// FUNCTION: STBC 0x004b1060 _$E152
// FUNCTION: STBC 0x004b1070 _$E157
// FUNCTION: STBC 0x004b1080 _$E156
// FUNCTION: STBC 0x004b1090 _$E163
// FUNCTION: STBC 0x004b10a0 _$E162
// FUNCTION: STBC 0x004b1280 _$E167
// FUNCTION: STBC 0x004b1290 _$E166
// FUNCTION: STBC 0x004b12a0 _$E171
// FUNCTION: STBC 0x004b12b0 _$E170

char *BinaryVoxelizer::fileName;
FILE *BinaryVoxelizer::debugFile;

// a corner this close to a splitting plane lies on it (name invented)
// DATA: STBC 0x0088c5b4
static const float SPLIT_EPSILON = 0.002f;

// The debug file's name: what replaces the model file's extension, and the
// whole name without a model file (retail keeps both in .rdata between
// SPLIT_EPSILON and the unit's vtables; names invented).
// DATA: STBC 0x0088c5b8
static const char DEBUG_FILE_SUFFIX[] = "_VoxelizerDebug.txt";
// DATA: STBC 0x0088c5cc
static const char DEBUG_FILE_NAME[] = "VoxelizerDebug.txt";

/*
================
BinaryVoxelizer::GetDebugFileName

The model file's name with its extension replaced by
"_VoxelizerDebug.txt", or "VoxelizerDebug.txt" when there is no model
file.
================
*/
// FUNCTION: STBC 0x004ac830
char *BinaryVoxelizer::GetDebugFileName() {
	static char name[_MAX_PATH];
	if ( fileName != NULL ) {
		strcpy( name, fileName );
		*strrchr( name, '.' ) = '\0';
		strcat( name, DEBUG_FILE_SUFFIX );
		return name;
	}
	return (char *)DEBUG_FILE_NAME;
}

/*
================
BinaryVoxelizer::GetDebugFile
================
*/
// FUNCTION: STBC 0x004ac8b0
FILE *BinaryVoxelizer::GetDebugFile() {
	if ( debugFile == NULL ) {
		debugFile = fopen( GetDebugFileName(), "w+" );
	}
	return debugFile;
}

/*
================
BinaryVoxelizer::CloseDebugFile

Closes the log and forgets the model file.
================
*/
// FUNCTION: STBC 0x004ac8e0
void BinaryVoxelizer::CloseDebugFile() {
	if ( debugFile != NULL ) {
		fclose( debugFile );
		debugFile = NULL;
	}
	fileName = NULL;
}

/*
================
BinaryVoxelizer::SetFileName
================
*/
// FUNCTION: STBC 0x004ac910
void BinaryVoxelizer::SetFileName( char *name ) {
	fileName = name;
}

/*
===============================================================================

	Surface cell trees

===============================================================================
*/

/*
================
BinaryVoxelizer::VoxelBspNode::Clip

Splits a polygon by the node's plane into the corners in front of it and
the corners behind it, adding the points where its edges cross the plane
to both sides. A corner on the plane goes to the side of the corner
before it. The name is DamageTool.exe's (Clip, 0x4066B0), which takes six
arguments; retail's takes the planes as a seventh (ret 0x1C).
================
*/
// FUNCTION: STBC 0x004ac920
// PARKED: schedule only: the back-to-front crossing's scheduling region is cut at 81 tuples one place too early (an inc ecx at 0x4ACADF and the load of back at 0x4ACAFB): one tuple without code too many before the cut; the two after the dots are needed (the fchs before the division, the copy at 0x4ACA71)
void BinaryVoxelizer::VoxelBspNode::Clip( NiPoint3 *corners, unsigned short count, NiPoint3 *front, unsigned short &frontCount,
							  NiPoint3 *back, unsigned short &backCount, NiPlane *planes ) {
	frontCount = 0;
	backCount = 0;
	NiPlane &splitter = planes[plane];
	unsigned short previous = count - 1;
	NiPoint3 origin = splitter.GetConstant() * splitter.GetNormal();
	for ( unsigned short i = 0; i < count; i++ ) {
		float distance = splitter.Distance( corners[i] );
		float previousDistance = splitter.Distance( corners[previous] );
		NiPoint3 &last = corners[previous];
		bool on = (float)fabs( distance ) < SPLIT_EPSILON;
		bool previousOn = (float)fabs( previousDistance ) < SPLIT_EPSILON;
		if ( on || previousOn ) {
			// a corner on the plane goes to the side of the other one
			if ( !on || !previousOn ) {
				if ( on ) {
					if ( previousDistance > 0.0f ) {
						front[frontCount++] = corners[i];
					} else {
						back[backCount++] = corners[i];
					}
				} else {
					if ( distance > 0.0f ) {
						front[frontCount++] = corners[i];
					} else {
						back[backCount++] = corners[i];
					}
				}
			}
		} else {
			if ( distance >= 0.0f ) {
				if ( previousDistance < 0.0f ) {
					// the edge crosses from the back to the front
					NiPoint3 direction = corners[i] - last;
					float t = splitter.GetNormal().Dot( last - origin );
					t = t / ( 0.0f - splitter.GetNormal().Dot( direction ) );
					NiPoint3 crossing = direction * t + last;
					front[frontCount++] = crossing;
					front[frontCount++] = corners[i];
					back[backCount++] = crossing;
				} else {
					front[frontCount++] = corners[i];
				}
			} else if ( previousDistance >= 0.0f ) {
				// the edge crosses from the front to the back
				NiPoint3 direction = corners[i] - last;
				float t = splitter.GetNormal().Dot( last - origin );
				t = t / ( 0.0f - splitter.GetNormal().Dot( direction ) );
				NiPoint3 crossing = direction * t + last;
				front[frontCount++] = crossing;
				back[backCount++] = crossing;
				back[backCount++] = corners[i];
			} else {
				back[backCount++] = corners[i];
			}
		}
		previous = i;
	}
}

/*
================
BinaryVoxelizer::VoxelBspNode::PackSelf
================
*/
// FUNCTION: STBC 0x004acd50
void BinaryVoxelizer::VoxelBspNode::PackSelf( NiBinaryVoxelData::VoxelPackedBsp *node, NiPlane *planes_ ) {
	node->front = frontIndex;
	node->back = backIndex;
	node->plane = plane;
}

/*
================
BinaryVoxelizer::VoxelBspNode::PackNodes
================
*/
// FUNCTION: STBC 0x004acd70
void BinaryVoxelizer::VoxelBspNode::PackNodes( NiBinaryVoxelData::VoxelPackedBsp *nodes, unsigned int &next, NiPlane *planes_ ) {
	if ( front != NULL ) {
		front->PackNodes( nodes, next, planes_ );
		front->PackSelf( &nodes[next], planes_ );
		frontIndex = next;
		next++;
	} else {
		frontIndex = 0;
	}
	if ( back != NULL ) {
		back->PackNodes( nodes, next, planes_ );
		back->PackSelf( &nodes[next], planes_ );
		backIndex = next;
		next++;
	} else {
		backIndex = 0;
	}
}

/*
================
BinaryVoxelizer::VoxelBspNode::CountNodes
================
*/
// FUNCTION: STBC 0x004ace00
int BinaryVoxelizer::VoxelBspNode::CountNodes() {
	int nodes = 0;
	if ( front != NULL ) {
		nodes = front->CountNodes();
	}
	if ( back != NULL ) {
		nodes += back->CountNodes();
	}
	return nodes + 1;
}

/*
================
BinaryVoxelizer::VoxelBspNode::PointInsideBsp

A point on a plane counts as behind it. Where the plane has subtrees on
both sides, a point on it is tried down both.
================
*/
// FUNCTION: STBC 0x004ace30
bool BinaryVoxelizer::VoxelBspNode::PointInsideBsp( const NiPoint3 &point, NiPlane *planes ) {
	bool inside = false;
	float distance = planes[plane].GetNormal().Dot( point ) - planes[plane].GetConstant();
	if ( back != NULL && front != NULL ) {
		if ( distance >= 0.0f ) {
			inside = front->PointInsideBsp( point, planes );
		}
		if ( !inside && distance <= 0.0f ) {
			inside = back->PointInsideBsp( point, planes );
		}
	} else if ( front != NULL ) {
		if ( distance <= 0.0f ) {
			inside = true;
		} else {
			inside = front->PointInsideBsp( point, planes );
		}
	} else if ( distance <= 0.0f ) {
		if ( back != NULL ) {
			inside = back->PointInsideBsp( point, planes );
		} else {
			inside = true;
		}
	}
	return inside;
}

/*
================
BinaryVoxelizer::VoxelBspNode::IsSegmentInside

IsInside for a segment: a segment that crosses a plane with subtrees on
both sides is split where it crosses, and each half is tried on its side.
================
*/
// FUNCTION: STBC 0x004acf00
// PARKED: inline: the one-child crossing's three NiPoint3 constructors (end - start, start - origin, + start) are out of line in retail and inline here: 211 to 233 more budget units before it give that; the order of its two dots' products (y, z, x at 0x4AD246) is a second difference, which probably (a reading of the allocator, not proven) means the original's text expanded more here; nothing in the bytes shows what
bool BinaryVoxelizer::VoxelBspNode::IsSegmentInside( const NiPoint3 &start, const NiPoint3 &end, NiPlane *planes ) {
	bool inside = false;
	NiPlane &splitter = planes[plane];
	float startDistance = splitter.Distance( start );
	float endDistance = splitter.Distance( end );
	if ( back != NULL && front != NULL ) {
		if ( startDistance >= 0.0f && endDistance >= 0.0f ) {
			inside = front->IsSegmentInside( start, end, planes );
		}
		if ( !inside ) {
			if ( startDistance <= 0.0f && endDistance <= 0.0f ) {
				inside = back->IsSegmentInside( start, end, planes );
			}
			if ( !inside && ( startDistance <= 0.0f ) != ( endDistance <= 0.0f ) ) {
				NiPoint3 origin = splitter.GetConstant() * splitter.GetNormal();
				NiPoint3 direction = end - start;
				float t = splitter.GetNormal().Dot( start - origin );
				t = t / ( 0.0f - splitter.GetNormal().Dot( direction ) );
				NiPoint3 crossing = direction * t + start;
				if ( startDistance >= 0.0f ) {
					inside = front->IsSegmentInside( start, crossing, planes );
					if ( !inside ) {
						inside = back->IsSegmentInside( crossing, end, planes );
					}
				} else {
					inside = front->IsSegmentInside( end, crossing, planes );
					if ( !inside ) {
						inside = back->IsSegmentInside( crossing, start, planes );
					}
				}
			}
		}
	} else if ( front != NULL ) {
		if ( startDistance <= 0.0f || endDistance <= 0.0f ) {
			inside = true;
		} else {
			inside = front->IsSegmentInside( start, end, planes );
		}
	} else if ( startDistance <= 0.0f || endDistance <= 0.0f ) {
		if ( back != NULL ) {
			if ( startDistance <= 0.0f && endDistance <= 0.0f ) {
				inside = back->IsSegmentInside( start, end, planes );
			} else {
				NiPoint3 origin = splitter.GetConstant() * splitter.GetNormal();
				NiPoint3 direction = end - start;
				float t = splitter.GetNormal().Dot( start - origin );
				t = t / ( 0.0f - splitter.GetNormal().Dot( direction ) );
				NiPoint3 crossing = direction * t + start;
				if ( startDistance <= 0.0f ) {
					inside = back->IsSegmentInside( start, crossing, planes );
				} else {
					inside = back->IsSegmentInside( end, crossing, planes );
				}
			}
		} else {
			inside = true;
		}
	}
	return inside;
}

/*
===============================================================================

	InsideData

===============================================================================
*/

/*
================
BinaryVoxelizer::InsideData::InsideData
================
*/
// FUNCTION: STBC 0x004ad320
BinaryVoxelizer::InsideData::InsideData() {
	count = 0;
	head = new InsideData::InsideChunk;
	tail = head;
	written = false;
	refs = 0;
	offset = -1;
}

/*
================
BinaryVoxelizer::InsideData::~InsideData
================
*/
// FUNCTION: STBC 0x004ad390
BinaryVoxelizer::InsideData::~InsideData() {
	delete head;
}

/*
================
BinaryVoxelizer::InsideData::Refer
================
*/
// FUNCTION: STBC 0x004ad3c0
void BinaryVoxelizer::InsideData::Refer() {
	refs++;
}

/*
================
BinaryVoxelizer::InsideData::Unrefer
================
*/
// FUNCTION: STBC 0x004ad3d0
void BinaryVoxelizer::InsideData::Unrefer() {
	if ( --refs < 1 ) {
		delete this;
	}
}

/*
================
BinaryVoxelizer::InsideData::operator==

Whether the rows hold the same runs.
================
*/
// FUNCTION: STBC 0x004ad3f0 ??8InsideData@BinaryVoxelizer@@QAE_NABV01@@Z
bool BinaryVoxelizer::InsideData::operator==( const InsideData &row ) {
	// MATCH-PENDING: R17, `blocks` is a named local on the file's habit; the register priorities show no need for it
	if ( count != row.count ) {
		return false;
	}
	InsideData::InsideChunk *block = head;
	InsideData::InsideChunk *other = row.head;
	int i;
	int j;
	int blocks = count / 8;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 16; j++ ) {
			if ( block->values[j] != other->values[j] ) {
				return false;
			}
		}
		block = block->next;
		other = other->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest * 2; j++ ) {
		if ( block->values[j] != other->values[j] ) {
			return false;
		}
	}
	return true;
}

/*
================
BinaryVoxelizer::InsideData::AddRange
================
*/
// FUNCTION: STBC 0x004ad4a0
void BinaryVoxelizer::InsideData::AddRange( unsigned short start, unsigned short end ) {
	tail->values[count % 8 * 2] = start;
	tail->values[count % 8 * 2 + 1] = end;
	count++;
	if ( count % 8 <= 0 ) {
		tail->next = new InsideData::InsideChunk;
		tail = tail->next;
	}
}

/*
================
BinaryVoxelizer::InsideData::GetSize
================
*/
// FUNCTION: STBC 0x004ad540 ?GetSize@InsideData@BinaryVoxelizer@@QBEIH@Z
unsigned int BinaryVoxelizer::InsideData::GetSize( int spanCount ) const {
	return spanCount * sizeof( VoxelSpan ) + sizeof( int );
}

/*
================
BinaryVoxelizer::InsideData::Collect
================
*/
// FUNCTION: STBC 0x004ad550
// DamageTool.exe 0x406ED0 (InsideData::Collect)
void BinaryVoxelizer::InsideData::Collect( void *block, unsigned int &offset_ ) {
	NiBinaryVoxelData::Inside *row = (NiBinaryVoxelData::Inside *)( (char *)block + offset_ );
	InsideData::InsideChunk *chunk = head;
	int n = 0;
	int i;
	int j;
	int blocks = count / 8;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 8; j++ ) {
			row->spans[n].start = chunk->values[j * 2];
			row->spans[n].end = chunk->values[j * 2 + 1];
			n++;
		}
		chunk = chunk->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest; j++ ) {
		row->spans[n].start = chunk->values[j * 2];
		row->spans[n].end = chunk->values[j * 2 + 1];
		n++;
	}
	row->count = count;
	written = true;
	offset = offset_;
	offset_ += row->count * sizeof( VoxelSpan ) + sizeof( int );
}

/*
================
BinaryVoxelizer::BoundaryData::GetBspSize
================
*/
// FUNCTION: STBC 0x004ad630
unsigned int BinaryVoxelizer::BoundaryData::GetBspSize() const {
	VoxelizerCellBlock *block = cellHead;
	int size = 0;
	int blocks = count / 8;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 8; j++ ) {
			size += block->lists[j]->GetNodeSize();
		}
		block = block->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest; j++ ) {
		size += block->lists[j]->GetNodeSize();
	}
	return size;
}

/*
================
BinaryVoxelizer::BoundaryData::AddBoundaryRange
================
*/
// FUNCTION: STBC 0x004ad6d0
void BinaryVoxelizer::BoundaryData::AddBoundaryRange( unsigned short start, unsigned short end, BoundaryBspsData *cells ) {
	InsideData::AddRange( start, end );
	int index = count - 1;
	cellTail->lists[index % 8] = cells;
	if ( ( index + 1 ) % 8 == 0 ) {
		cellTail->next = new VoxelizerCellBlock;
		cellTail = cellTail->next;
	}
}

/*
================
BinaryVoxelizer::BoundaryData::CollectBsps
================
*/
// FUNCTION: STBC 0x004ad760
void BinaryVoxelizer::BoundaryData::CollectBsps( NiBinaryVoxelData::VoxelPackedBsp *nodes, unsigned int &next, NiPlane *planes_ ) {
	VoxelizerCellBlock *block = cellHead;
	int blocks = count / 8;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 8; j++ ) {
			unsigned int first = next;
			unsigned int nextChild = next + block->lists[j]->count;
			// the count is not used
			block->lists[j]->CountNodes();
			block->lists[j]->Collect( nodes, first, nextChild, planes_ );
			next = nextChild;
		}
		block = block->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest; j++ ) {
		unsigned int first = next;
		unsigned int nextChild = next + block->lists[j]->count;
		block->lists[j]->CountNodes();
		block->lists[j]->Collect( nodes, first, nextChild, planes_ );
		next = nextChild;
	}
}

/*
================
BinaryVoxelizer::BoundaryData::Collect
================
*/
// FUNCTION: STBC 0x004ad850
// DamageTool.exe 0x4075F0 (BoundaryData::Collect)
void BinaryVoxelizer::BoundaryData::Collect( void *block, unsigned int &offset_ ) {
	VoxelizerCellBlock *cellBlock = cellHead;
	NiBinaryVoxelData::Boundary *row = (NiBinaryVoxelData::Boundary *)( (char *)block + offset_ );
	InsideData::InsideChunk *chunk = head;
	int n = 0;
	int i;
	int j;
	int blocks = count / 8;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 8; j++ ) {
			row->spans[n].start = chunk->values[j * 2];
			row->spans[n].end = chunk->values[j * 2 + 1];
			row->spans[n].cells = (const NiBinaryVoxelData::VoxelPackedBsp *)cellBlock->lists[j]->offset;
			n++;
		}
		cellBlock = cellBlock->next;
		chunk = chunk->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest; j++ ) {
		row->spans[n].start = chunk->values[j * 2];
		row->spans[n].end = chunk->values[j * 2 + 1];
		row->spans[n].cells = (const NiBinaryVoxelData::VoxelPackedBsp *)cellBlock->lists[j]->offset;
		n++;
	}
	row->count = count;
	written = true;
	offset = offset_;
	offset_ += row->count * sizeof( VoxelSurfaceSpan ) + sizeof( int );
}

/*
================
BinaryVoxelizer::BoundaryBspsData::BspChunk::BspChunk
================
*/
// FUNCTION: STBC 0x004ad960
BinaryVoxelizer::BoundaryBspsData::BspChunk::BspChunk() {
	memset( trees, 0, sizeof( trees ) );
	next = NULL;
}

/*
================
BinaryVoxelizer::BoundaryBspsData::BspChunk::~BspChunk
================
*/
// FUNCTION: STBC 0x004ad980
BinaryVoxelizer::BoundaryBspsData::BspChunk::~BspChunk() {
	for ( int i = 0; i < 8; i++ ) {
		delete trees[i];
	}
	delete next;
}

/*
================
BinaryVoxelizer::BoundaryBspsData::BoundaryBspsData
================
*/
// FUNCTION: STBC 0x004ada10
BinaryVoxelizer::BoundaryBspsData::BoundaryBspsData() {
	offset = -1;
	count = 0;
	head = new BoundaryBspsData::BspChunk;
	tail = head;
}

/*
================
BinaryVoxelizer::BoundaryBspsData::AddBsp
================
*/
// FUNCTION: STBC 0x004ada50
void BinaryVoxelizer::BoundaryBspsData::AddBsp( VoxelBspRoot *tree ) {
	tail->trees[count % 8] = tree;
	count++;
	if ( count % 8 == 0 ) {
		tail->next = new BoundaryBspsData::BspChunk;
		tail = tail->next;
	}
}

/*
================
BinaryVoxelizer::BoundaryBspsData::CountNodes
================
*/
// FUNCTION: STBC 0x004adac0
int BinaryVoxelizer::BoundaryBspsData::CountNodes() const {
	BoundaryBspsData::BspChunk *block = head;
	int nodes = 0;
	int blocks = count / 8;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 8; j++ ) {
			nodes += block->trees[j]->CountNodes() - 1;
		}
		block = block->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest; j++ ) {
		nodes += block->trees[j]->CountNodes() - 1;
	}
	return nodes;
}

/*
================
BinaryVoxelizer::BoundaryBspsData::Collect
================
*/
// FUNCTION: STBC 0x004adb40
void BinaryVoxelizer::BoundaryBspsData::Collect( NiBinaryVoxelData::VoxelPackedBsp *nodes, unsigned int &next, unsigned int &nextChild, NiPlane *planes_ ) {
	offset = next;
	BoundaryBspsData::BspChunk *block = head;
	int blocks = count / 8;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 8; j++ ) {
			block->trees[j]->PackNodes( nodes, nextChild, planes_ );
			block->trees[j]->PackSelf( &nodes[next], planes_ );
			next++;
		}
		block = block->next;
	}
	int rest = count % 8;
	for ( j = 0; j < rest; j++ ) {
		block->trees[j]->PackNodes( nodes, nextChild, planes_ );
		block->trees[j]->PackSelf( &nodes[next], planes_ );
		next++;
	}
}

/*
===============================================================================

	BoundaryData

===============================================================================
*/

/*
===============================================================================

	SliceData

===============================================================================
*/

/*
================
BinaryVoxelizer::SliceData::SliceChunk::SliceChunk
================
*/
// FUNCTION: STBC 0x004adc30
BinaryVoxelizer::SliceData::SliceChunk::SliceChunk() {
	for ( int i = 0; i < 32; i++ ) {
		rows[i] = NULL;
	}
	next = NULL;
	ys[0] = 0xFFFF;
}

/*
================
BinaryVoxelizer::SliceData::SliceChunk::~SliceChunk
================
*/
// FUNCTION: STBC 0x004adc50
BinaryVoxelizer::SliceData::SliceChunk::~SliceChunk() {
	for ( int i = 0; i < 32; i++ ) {
		if ( rows[i] != NULL ) {
			rows[i]->Unrefer();
		}
	}
	delete next;
}

/*
================
BinaryVoxelizer::SliceData::SliceData
================
*/
// FUNCTION: STBC 0x004adc90
BinaryVoxelizer::SliceData::SliceData() {
	written = false;
	refs = 0;
	offset = -1;
	solidCount = 0;
	solidTail = solidHead = new SliceData::SliceChunk;
	surfaceCount = 0;
	surfaceTail = surfaceHead = new SliceData::SliceChunk;
}

/*
================
BinaryVoxelizer::SliceData::~SliceData
================
*/
// FUNCTION: STBC 0x004add10
BinaryVoxelizer::SliceData::~SliceData() {
	delete solidHead;
	delete surfaceHead;
}

/*
================
BinaryVoxelizer::SliceData::Refer
================
*/
// FUNCTION: STBC 0x004add50
void BinaryVoxelizer::SliceData::Refer() {
	refs++;
}

/*
================
BinaryVoxelizer::SliceData::Unrefer
================
*/
// FUNCTION: STBC 0x004add60
void BinaryVoxelizer::SliceData::Unrefer() {
	if ( --refs < 1 ) {
		delete this;
	}
}

/*
================
BinaryVoxelizer::SliceData::AddInside
================
*/
// FUNCTION: STBC 0x004add90
void BinaryVoxelizer::SliceData::AddInside( unsigned short y, InsideData *row ) {
	row->Refer();
	SliceData::SliceChunk *block = solidTail;
	block->ys[solidCount % 32] = y;
	block->rows[solidCount % 32] = row;
	solidCount++;
	if ( solidCount % 32 <= 0 ) {
		solidTail = block->next = new SliceData::SliceChunk;
	}
}

/*
================
BinaryVoxelizer::SliceData::AddBoundary
================
*/
// FUNCTION: STBC 0x004ade20
void BinaryVoxelizer::SliceData::AddBoundary( unsigned short y, BoundaryData *row ) {
	row->Refer();
	SliceData::SliceChunk *block = surfaceTail;
	block->ys[surfaceCount % 32] = y;
	block->rows[surfaceCount % 32] = row;
	surfaceCount++;
	if ( surfaceCount % 32 <= 0 ) {
		surfaceTail = block->next = new SliceData::SliceChunk;
	}
}

/*
================
BinaryVoxelizer::SliceData::CollectInsideEntries
================
*/
// FUNCTION: STBC 0x004adec0
int BinaryVoxelizer::SliceData::CollectInsideEntries( NiBinaryVoxelData::Slice::InsideEntry *entries ) const {
	const SliceData::SliceChunk *block = solidHead;
	int count = 0;
	int blocks = solidCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			entries[count++].offset = block->rows[j]->offset;
		}
		block = block->next;
	}
	int remaining = solidCount % 32;
	for ( j = 0; j < remaining; j++ ) {
		entries[count++].offset = block->rows[j]->offset;
	}
	return count;
}

/*
================
BinaryVoxelizer::SliceData::CollectBoundaryEntries
================
*/
// FUNCTION: STBC 0x004adf60
int BinaryVoxelizer::SliceData::CollectBoundaryEntries( NiBinaryVoxelData::Slice::BoundaryEntry *entries ) const {
	const SliceData::SliceChunk *block = surfaceHead;
	int count = 0;
	int blocks = surfaceCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			entries[count++].offset = block->rows[j]->offset;
		}
		block = block->next;
	}
	int remaining = surfaceCount % 32;
	for ( j = 0; j < remaining; j++ ) {
		entries[count++].offset = block->rows[j]->offset;
	}
	return count;
}

/*
================
BinaryVoxelizer::SliceData::CountSliceRanges
================
*/
// FUNCTION: STBC 0x004ae000
int BinaryVoxelizer::SliceData::CountSliceRanges( const SliceData::SliceChunk *block, int count ) const {
	int runs = 0;
	int last = block->ys[0] - 2;
	int i;
	int j;
	for ( i = 0; i < count / 32; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( last != block->ys[j] - 1 ) {
				runs++;
			}
			last = block->ys[j];
		}
		block = block->next;
	}
	for ( j = 0; j < count % 32; j++ ) {
		if ( last != block->ys[j] - 1 ) {
			runs++;
		}
		last = block->ys[j];
	}
	return runs;
}

/*
================
BinaryVoxelizer::SliceData::CountInsideSliceRanges
================
*/
// FUNCTION: STBC 0x004ae0a0
int BinaryVoxelizer::SliceData::CountInsideSliceRanges() const {
	return CountSliceRanges( solidHead, solidCount );
}

/*
================
BinaryVoxelizer::SliceData::CountBoundarySliceRanges
================
*/
// FUNCTION: STBC 0x004ae0b0
int BinaryVoxelizer::SliceData::CountBoundarySliceRanges() const {
	return CountSliceRanges( surfaceHead, surfaceCount );
}

/*
================
BinaryVoxelizer::SliceData::CollectInsideSliceRanges
================
*/
// FUNCTION: STBC 0x004ae0c0
int BinaryVoxelizer::SliceData::CollectInsideSliceRanges( NiBinaryVoxelData::Slice::Range *runs ) const {
	if ( solidCount < 1 ) {
		return 0;
	}

	const SliceData::SliceChunk *block = solidHead;
	int run = 0;
	int row = 0;
	int last = block->ys[0] - 1;
	int start = block->ys[0];
	int blocks = solidCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( last != block->ys[j] - 1 ) {
				runs[run].start = start;
				runs[run].end = last + 1;
				runs[run].firstRow = row - ( last + 1 - start );
				start = block->ys[j];
				run++;
			}
			last = block->ys[j];
			row++;
		}
		block = block->next;
	}
	int remaining = solidCount % 32;
	for ( j = 0; j < remaining; j++ ) {
		if ( last != block->ys[j] - 1 ) {
			runs[run].start = start;
			runs[run].end = last + 1;
			runs[run].firstRow = row - ( last + 1 - start );
			start = block->ys[j];
			run++;
		}
		last = block->ys[j];
		row++;
	}
	runs[run].start = start;
	runs[run].end = last + 1;
	runs[run].firstRow = row - ( last + 1 - start );

	// the count is not used
	CountInsideSliceRanges();
	return run + 1;
}

/*
================
BinaryVoxelizer::SliceData::CollectBoundarySliceRanges
================
*/
// FUNCTION: STBC 0x004ae220
int BinaryVoxelizer::SliceData::CollectBoundarySliceRanges( NiBinaryVoxelData::Slice::Range *runs ) const {
	if ( surfaceCount < 1 ) {
		return 0;
	}

	const SliceData::SliceChunk *block = surfaceHead;
	int run = 0;
	int row = 0;
	int last = block->ys[0] - 1;
	int start = block->ys[0];
	int blocks = surfaceCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( last != block->ys[j] - 1 ) {
				runs[run].start = start;
				runs[run].end = last + 1;
				runs[run].firstRow = row - ( last + 1 - start );
				start = block->ys[j];
				run++;
			}
			last = block->ys[j];
			row++;
		}
		block = block->next;
	}
	int remaining = surfaceCount % 32;
	for ( j = 0; j < remaining; j++ ) {
		if ( last != block->ys[j] - 1 ) {
			runs[run].start = start;
			runs[run].end = last + 1;
			runs[run].firstRow = row - ( last + 1 - start );
			start = block->ys[j];
			run++;
		}
		last = block->ys[j];
		row++;
	}
	runs[run].start = start;
	runs[run].end = last + 1;
	runs[run].firstRow = row - ( last + 1 - start );

	// the count is not used
	CountBoundarySliceRanges();
	return run + 1;
}

/*
================
BinaryVoxelizer::SliceData::CollectBsps
================
*/
// FUNCTION: STBC 0x004ae380
void BinaryVoxelizer::SliceData::CollectBsps( void *nodes, unsigned int &next, NiPlane *planes_ ) const {
	SliceData::SliceChunk *block = surfaceHead;
	int blocks = surfaceCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			static_cast<BoundaryData *>( block->rows[j] )->CollectBsps( (NiBinaryVoxelData::VoxelPackedBsp *)nodes, next, planes_ );
		}
		block = block->next;
	}
	int rest = surfaceCount % 32;
	for ( j = 0; j < rest; j++ ) {
		static_cast<BoundaryData *>( block->rows[j] )->CollectBsps( (NiBinaryVoxelData::VoxelPackedBsp *)nodes, next, planes_ );
	}
}

/*
================
BinaryVoxelizer::SliceData::GetInsideSize
================
*/
// FUNCTION: STBC 0x004ae430
unsigned int BinaryVoxelizer::SliceData::GetInsideSize() const {
	SliceData::SliceChunk *block = solidHead;
	int size = 0;
	int blocks = solidCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( !block->rows[j]->written ) {
				size += block->rows[j]->GetSize();
				block->rows[j]->written = true;
			}
		}
		block = block->next;
	}
	int rest = solidCount % 32;
	for ( j = 0; j < rest; j++ ) {
		if ( !block->rows[j]->written ) {
			size += block->rows[j]->GetSize();
			block->rows[j]->written = true;
		}
	}
	return size;
}

/*
================
BinaryVoxelizer::SliceData::GetBoundaryAndBspSizes
================
*/
// FUNCTION: STBC 0x004ae4d0
void BinaryVoxelizer::SliceData::GetBoundaryAndBspSizes( unsigned int &rowSize, unsigned int &nodeSize ) const {
	rowSize = 0;
	nodeSize = 0;
	SliceData::SliceChunk *block = surfaceHead;
	int blocks = surfaceCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( !block->rows[j]->written ) {
				rowSize += block->rows[j]->GetSize();
				nodeSize += static_cast<BoundaryData *>( block->rows[j] )->GetBspSize();
				block->rows[j]->written = true;
			}
		}
		block = block->next;
	}
	int rest = surfaceCount % 32;
	for ( j = 0; j < rest; j++ ) {
		if ( !block->rows[j]->written ) {
			rowSize += block->rows[j]->GetSize();
			nodeSize += static_cast<BoundaryData *>( block->rows[j] )->GetBspSize();
			block->rows[j]->written = true;
		}
	}
}

/*
================
BinaryVoxelizer::SliceData::Unmark
================
*/
// FUNCTION: STBC 0x004ae5c0
// DamageTool.exe 0x408810 (SliceData::Unmark): const, the chunk list walked through a local
void BinaryVoxelizer::SliceData::Unmark( const SliceData::SliceChunk *first, int count ) const {
	const SliceChunk *chunk = first;
	int j;
	for ( int i = 0; i < count / 32; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			chunk->rows[j]->written = false;
		}
		chunk = chunk->next;
	}
	for ( j = 0; j < count % 32; j++ ) {
		chunk->rows[j]->written = false;
	}
}

/*
================
BinaryVoxelizer::SliceData::UnmarkRefered
================
*/
// FUNCTION: STBC 0x004ae630
void BinaryVoxelizer::SliceData::UnmarkRefered() const {
	Unmark( solidHead, solidCount );
	Unmark( surfaceHead, surfaceCount );
}

/*
================
BinaryVoxelizer::SliceData::GetSize

Two counts, the runs, then a row pointer per row.
================
*/
// FUNCTION: STBC 0x004ae660
unsigned int BinaryVoxelizer::SliceData::GetSize() const {
	// MATCH-PENDING: R17, exact only with CountBoundarySliceRanges declared before CountInsideSliceRanges in Voxelizer.h:
	// the two same-shaped calls are ordered by their symbol numbers, so retail (inside count called first) had them in
	// that order; only this function shows it, and retail defines the two the other way round (0x4AE0A0 inside,
	// 0x4AE0B0 boundary), so the header order is open (user's ruling, 2026-12-07)
	return ( CountInsideSliceRanges() + CountBoundarySliceRanges() ) * sizeof( NiBinaryVoxelData::Slice::Range ) + ( surfaceCount + solidCount ) * sizeof( NiBinaryVoxelData::Inside * ) + sizeof( int );
}

/*
================
BinaryVoxelizer::SliceData::CollectInsides
================
*/
// FUNCTION: STBC 0x004ae690
void BinaryVoxelizer::SliceData::CollectInsides( void *block, unsigned int &offset_ ) const {
	SliceData::SliceChunk *rowBlock = solidHead;
	int blocks = solidCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( !rowBlock->rows[j]->written ) {
				rowBlock->rows[j]->Collect( block, offset_ );
			}
		}
		rowBlock = rowBlock->next;
	}
	int rest = solidCount % 32;
	for ( j = 0; j < rest; j++ ) {
		if ( !rowBlock->rows[j]->written ) {
			rowBlock->rows[j]->Collect( block, offset_ );
		}
	}
}

/*
================
BinaryVoxelizer::SliceData::CollectBoundaries
================
*/
// FUNCTION: STBC 0x004ae730
void BinaryVoxelizer::SliceData::CollectBoundaries( void *block, unsigned int &offset_ ) const {
	SliceData::SliceChunk *rowBlock = surfaceHead;
	int blocks = surfaceCount / 32;
	int i;
	int j;
	for ( i = 0; i < blocks; i++ ) {
		for ( j = 0; j < 32; j++ ) {
			if ( !rowBlock->rows[j]->written ) {
				static_cast<BoundaryData *>( rowBlock->rows[j] )->Collect( block, offset_ );
			}
		}
		rowBlock = rowBlock->next;
	}
	int rest = surfaceCount % 32;
	for ( j = 0; j < rest; j++ ) {
		if ( !rowBlock->rows[j]->written ) {
			static_cast<BoundaryData *>( rowBlock->rows[j] )->Collect( block, offset_ );
		}
	}
}

/*
================
BinaryVoxelizer::SliceData::Convert

The runs are written over the slice's spans.
================
*/
// FUNCTION: STBC 0x004ae7d0
unsigned int BinaryVoxelizer::SliceData::Convert( NiBinaryVoxelData::Slice *slice ) const {
	slice->solidCount = CollectInsideSliceRanges( slice->spans );
	slice->surfaceCount = CollectBoundarySliceRanges( slice->GetSurfaceSpans() );
	CollectInsideEntries( slice->GetRows() );
	CollectBoundaryEntries( slice->GetSurfaceRows() );
	// MATCH-PENDING: R17, GetRows()'s body is written out here: only the registers of the two counts' sum show it (the call gives the sum in the other one)
	return (char *)( (NiBinaryVoxelData::Slice::InsideEntry *)&slice->spans[slice->GetSolidCount() + slice->GetSurfaceCount()] + slice->GetRowCount() + slice->GetNumBoundaryEntries() ) - (char *)slice;
}

/*
================
BinaryVoxelizer::BinaryVoxelizer
================
*/
// FUNCTION: STBC 0x004ae900
BinaryVoxelizer::BinaryVoxelizer() {
	state = 0;
	cellSize = 1.0f;
	cellsX = 0;
	cellsY = 0;
	cellsZ = 0;
	currentSlice = 0;
	slices = NULL;
	planeCount = 0;
	planes = NULL;
}

/*
================
BinaryVoxelizer::~BinaryVoxelizer
================
*/
// FUNCTION: STBC 0x004ae940
BinaryVoxelizer::~BinaryVoxelizer() {
	Flush();
}

/*
================
BinaryVoxelizer::Flush
================
*/
// FUNCTION: STBC 0x004aea30
void BinaryVoxelizer::Flush() {
	obbModel = NULL;
	model = NULL;

	for ( int i = 0; i < cellsZ; i++ ) {
		if ( slices[i] != NULL ) {
			delete slices[i];
		}
	}
	delete [] slices;
	slices = NULL;

	cellsX = 0;
	cellsY = 0;
	cellsZ = 0;
	state = 0;
	cellSize = 1.0f;

	delete [] planes;
	planes = NULL;
	planeCount = 0;
}

/*
================
BinaryVoxelizer::CalculateAABBoxRecursive
================
*/
// FUNCTION: STBC 0x004aeae0
void BinaryVoxelizer::CalculateAABBoxRecursive( NiAVObject *object ) {
	NiGeometry *geometry = NiDynamicCast( NiGeometry, object );
	if ( geometry != NULL ) {
		geometry->CreateWorldVertices();
		geometry->UpdateWorldVertices();
		NiPoint3 *vertices = geometry->GetWorldVertices();
		int count = geometry->GetVertexCount();
		for ( int i = 0; i < count; i++ ) {
			if ( vertices[i].x < boundMin.x ) {
				boundMin.x = vertices[i].x;
			}
			if ( vertices[i].x > boundMax.x ) {
				boundMax.x = vertices[i].x;
			}
			if ( vertices[i].y < boundMin.y ) {
				boundMin.y = vertices[i].y;
			}
			if ( vertices[i].y > boundMax.y ) {
				boundMax.y = vertices[i].y;
			}
			if ( vertices[i].z < boundMin.z ) {
				boundMin.z = vertices[i].z;
			}
			if ( vertices[i].z > boundMax.z ) {
				boundMax.z = vertices[i].z;
			}
		}
		return;
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			CalculateAABBoxRecursive( node->GetAt( i ) );
		}
	}
}

/*
================
BinaryVoxelizer::CountTriangles
================
*/
// FUNCTION: STBC 0x004aec30
int BinaryVoxelizer::CountTriangles( NiAVObject *object ) {
	int count = 0;

	NiTriShape *shape = NiDynamicCast( NiTriShape, object );
	if ( shape != NULL ) {
		return shape->GetShapeData()->GetTriangleCount();
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			count += CountTriangles( node->GetAt( i ) );
		}
	}
	return count;
}

/*
================
BinaryVoxelizer::SetUp

The name is DamageTool.exe's (?SetUp@BinaryVoxelizer@@QAEXXZ, 0x4090C0).
================
*/
// FUNCTION: STBC 0x004aece0
// PARKED: x87 schedule: retail pushes the slice array's size between the center's halving multiplies
void BinaryVoxelizer::SetUp() {
	parent = model->GetParent();
	if ( parent != NULL ) {
		parent->DetachChild( model );
	}
	model->Update( 0.0f );

	if ( obbModel == NULL ) {
		obbModel = new OBBForest( model, 8 );
	}

	boundMax = NiPoint3( -NI_INFINITY, -NI_INFINITY, -NI_INFINITY );
	boundMin = NiPoint3( NI_INFINITY, NI_INFINITY, NI_INFINITY );
	CalculateAABBoxRecursive( model );

	float sizeX = boundMax.x - boundMin.x;
	float sizeY = boundMax.y - boundMin.y;
	float sizeZ = boundMax.z - boundMin.z;
	cellsX = (int)( sizeX / cellSize + 1.0f );
	cellsY = (int)( sizeY / cellSize + 1.0f );
	cellsZ = (int)( sizeZ / cellSize + 1.0f );
	cellDiagonal = sqrtf( cellSize * cellSize * 3.0f );

	float gridX = cellsX * cellSize;
	float gridY = cellsY * cellSize;
	float gridZ = cellsZ * cellSize;
	NiPoint3 center = ( boundMax + boundMin ) * 0.5f;
	boundMax.x = center.x + gridX * 0.5f;
	boundMax.y = center.y + gridY * 0.5f;
	boundMax.z = center.z + gridZ * 0.5f;
	boundMin.x = center.x - gridX * 0.5f;
	boundMin.y = center.y - gridY * 0.5f;
	boundMin.z = center.z - gridZ * 0.5f;

	slices = new SliceData *[cellsZ];
	memset( slices, 0, cellsZ * sizeof( SliceData * ) );
	rowZ = 0;
	rowY = 0;

	planes = new NiPlane[CountTriangles( model )];
}

/*
================
BinaryVoxelizer::BuildBSPNode

Builds the subtree of node from count polygons: the polygon whose plane
faces x most closely splits the others into the pieces in front of it and
behind it, which build the two subtrees. Polygons in the splitter's own
plane are dropped.
================
*/
// FUNCTION: STBC 0x004af000
void BinaryVoxelizer::BuildBSPNode( VoxelBspNode *node, ClipPoly *polygons, int count, NiPlane *planes_ ) {
	if ( count > 1 ) {
		int best = 0;
		float bestValue = (float)fabs( planes_[polygons[0].plane].GetNormal().x );
		int i;
		unsigned short j;
		for ( i = 1; i < count; i++ ) {
			float value = (float)fabs( planes_[polygons[i].plane].GetNormal().x );
			if ( value > bestValue ) {
				bestValue = value;
				best = i;
			}
		}
		ClipPoly *splitter = &polygons[best];
		node->plane = splitter->plane;

		ClipPoly *front = new ClipPoly[count];
		ClipPoly *back = new ClipPoly[count];
		int frontCount = 0;
		int backCount = 0;
		for ( i = 0; i < count; i++ ) {
			if ( splitter->plane == polygons[i].plane ) {
				continue;
			}

			int capacity = polygons[i].count + 1;
			NiPoint3 *frontCorners = new NiPoint3[capacity];
			NiPoint3 *backCorners = new NiPoint3[capacity];
			unsigned short frontCornerCount;
			unsigned short backCornerCount;
			node->Clip( polygons[i].corners, polygons[i].count, frontCorners, frontCornerCount, backCorners, backCornerCount, planes_ );

			if ( frontCornerCount > 0 ) {
				if ( frontCornerCount <= front[frontCount].capacity ) {
					for ( j = 0; j < frontCornerCount; j++ ) {
						front[frontCount].corners[j] = frontCorners[j];
					}
					delete [] frontCorners;
				} else {
					delete [] front[frontCount].corners;
					front[frontCount].corners = frontCorners;
					front[frontCount].capacity = capacity;
				}
				front[frontCount].count = frontCornerCount;
				front[frontCount].plane = polygons[i].plane;
				frontCount++;
			} else {
				delete [] frontCorners;
			}

			if ( backCornerCount > 0 ) {
				if ( backCornerCount <= back[backCount].capacity ) {
					for ( j = 0; j < backCornerCount; j++ ) {
						back[backCount].corners[j] = backCorners[j];
					}
					delete [] backCorners;
				} else {
					delete [] back[backCount].corners;
					back[backCount].corners = backCorners;
					back[backCount].capacity = capacity;
				}
				back[backCount].count = backCornerCount;
				back[backCount].plane = polygons[i].plane;
				backCount++;
			} else {
				delete [] backCorners;
			}
		}

		if ( frontCount != 0 ) {
			node->front = new VoxelBspNode;
			BuildBSPNode( node->front, front, frontCount, planes_ );
		} else {
			node->front = NULL;
		}
		if ( backCount != 0 ) {
			node->back = new VoxelBspNode;
			BuildBSPNode( node->back, back, backCount, planes_ );
		} else {
			node->back = NULL;
		}

		delete [] front;
		delete [] back;
	} else {
		node->plane = polygons[0].plane;
		node->front = NULL;
		node->back = NULL;
	}
}

/*
================
BinaryVoxelizer::BuildBSP

The tree of a surface cell's polygons, with the cell's center (invented
name).
================
*/
// FUNCTION: STBC 0x004af4a0
BinaryVoxelizer::VoxelBspRoot *BinaryVoxelizer::BuildBSP( ClipPoly *polygons, int count, const NiPoint3 &point ) {
	VoxelBspRoot *tree = new VoxelBspRoot;
	tree->point = point;
	BuildBSPNode( tree, polygons, count, planes );
	return tree;
}

/*
================
EXTEND_RANGE

Widens the range low to high to take in value. Macro and name invented: the
parenthesised argument is what leaves retail's copies of the corner's x on
the FPU (0x4AFF55, 0x4AFF6B; DamageTool's copy has the same two), where a
plain member read gives integer moves.
================
*/
#define EXTEND_RANGE( value, low, high ) \
	if ( ( value ) < low ) { \
		low = ( value ); \
	} \
	if ( ( value ) > high ) { \
		high = ( value ); \
	}

/*
================
CROSS_LOW, CROSS_HIGH

How far along the edge between two corners it crosses a bound, from 0 at
from to 1 at to: CROSS_LOW for a lower bound, CROSS_HIGH for an upper one.
Macros and names invented, in EXTEND_RANGE's manner: each negates one half
of the quotient as retail does (0x4AF9D0, 0x4B050A), and only the numbers
the compiler gives its temporaries show the parentheses.
================
*/
#define CROSS_LOW( from, to, limit )	( ( 0.0f - ( ( from ) - ( limit ) ) ) / ( ( to ) - ( from ) ) )
#define CROSS_HIGH( from, to, limit )	( ( ( from ) - ( limit ) ) / ( 0.0f - ( ( to ) - ( from ) ) ) )

/*
================
BinaryVoxelizer::Build

Slices one row of cells, the one at rowY and rowZ: the model's
triangles that meet the row's box are clipped to it, and a triangle whose
plane faces another one's the other way is taken for double sided and
drops both. The polygons left are grouped into runs that overlap along x;
each run is a run of surface cells, each cell with the tree of its
polygons clipped to it, and the gap after a run that lies inside the model
is a run of solid cells. The rows go into the plane's slice, and the next
call takes the next row. Once the last plane is done the data is built and
false comes back. The name and the float & are DamageTool.exe's
(Build( float & ), 0x409880, the same role and place); a reference and a
pointer give the same code here and in the one caller (0x450580).
================
*/
// FUNCTION: STBC 0x004af4f0
bool BinaryVoxelizer::Build( float &progress ) {
	// MATCH-PENDING: R17, CROSS_LOW and CROSS_HIGH are invented; only the operand orders (0x4B0536, 0x4B02D9, 0x4AFF33), DecRefCount's inlining (0x4AFFFD) and the schedule (0x4B07B4, 0x4B0831) show their parentheses, the previous corner written out in each crossing, the corner arrays' place in the inner blocks (0x4AF8C9) and the sum with the box's center second
	if ( state == 0 || state == 3 ) {
		SetUp();
		state = 1;
	}
	int row = cellsY * rowZ + rowY;

	// the row's box: the grid's width, a cell high and deep
	float width = boundMax.x - boundMin.x;
	NiBox box;
	box.center = NiPoint3( width * 0.5f + boundMin.x, ( rowY + 0.5f ) * cellSize + boundMin.y,
						   ( rowZ + 0.5f ) * cellSize + boundMin.z );
	box.axis[0] = NiPoint3::UNIT_X;
	box.axis[1] = NiPoint3::UNIT_Y;
	box.axis[2] = NiPoint3::UNIT_Z;
	box.extent[0] = width * 0.5f;
	float half = cellSize * 0.5f;
	box.extent[1] = half;
	box.extent[2] = half;

	NiTArray<TriCollection *> lists;
	if ( obbModel->FindBoxIntersections( box, lists, 64000 ) ) {
		int listCount = lists.GetSize();
		int triangleCount = 0;
		int polygon = 0;		// the next free one, then the first of the run
		int l;
		for ( l = 0; l < listCount; l++ ) {
			triangleCount += lists.GetAt( l )->count;
		}

		// the triangles clipped to the box, in the model's frame
		ClipPoly *polygons = new ClipPoly[triangleCount];
		for ( l = 0; l < listCount; l++ ) {
			int doubleSided = 0;
			TriCollection *list = lists.GetAt( l );
			int count = list->count;
			NiTriShape *shape = list->shape;
			NiPoint3 *vertices = shape->GetWorldVertices();
			unsigned short *triList = shape->GetShapeData()->GetTriList();
			for ( int triangle = 0; triangle < count; triangle++ ) {
				NiPoint3 corners[9];
				NiPoint3 clipped[9];
				unsigned short corner = list->triangles[triangle] * 3;
				corners[0] = vertices[triList[corner++]];
				corners[1] = vertices[triList[corner++]];
				corners[2] = vertices[triList[corner]];
				NiPlane plane( corners[0], corners[1], corners[2] );
				int opposite = FindOppositePlane( plane );
				if ( opposite != -1 ) {
					// both faces go: the last polygon takes the place of the
					// one dropped, its corner array swapped so that each
					// array keeps one owner
					doubleSided++;
					for ( int k = 0; k < polygon; k++ ) {
						if ( polygons[k].plane == opposite ) {
							NiPoint3 *keptCorners = polygons[k].corners;
							polygons[k].corners = polygons[polygon - 1].corners;
							polygons[polygon - 1].corners = keptCorners;
							polygons[k].plane = polygons[polygon - 1].plane;
							polygons[k].count = polygons[polygon - 1].count;
							int keptCapacity = polygons[k].capacity;
							polygons[k].capacity = polygons[polygon - 1].capacity;
							polygons[polygon - 1].capacity = keptCapacity;
							polygons[k].minX = polygons[polygon - 1].minX;
							polygons[k].maxX = polygons[polygon - 1].maxX;
							polygon--;
						}
					}
				} else {
					polygons[polygon].plane = AddPlane( plane );
					corners[0] -= box.center;
					corners[1] -= box.center;
					corners[2] -= box.center;

					// clipped to the box's y range, then its z range; each
					// pass keeps the corners inside and adds where the
					// edges cross
					float low = -half;
					int cornerCount;
					int oldCount;
					int i;
					int prev;
					float t;
					cornerCount = 0;
					for ( i = 0, prev = 3 - 1; i < 3; prev = i, i++ ) {
						if ( corners[i].y >= low ) {
							NiPoint3 &last = corners[prev];
							if ( last.y >= low ) {
								clipped[cornerCount++] = corners[i];
							} else {
								t = CROSS_LOW( last.y, corners[i].y, low );
								clipped[cornerCount++] = ( corners[i] - corners[prev] ) * t + corners[prev];
								clipped[cornerCount++] = corners[i];
							}
						} else {
							NiPoint3 &last = corners[prev];
							if ( last.y >= low ) {
								t = CROSS_LOW( last.y, corners[i].y, low );
								clipped[cornerCount++] = ( corners[i] - corners[prev] ) * t + corners[prev];
							}
						}
					}
					oldCount = cornerCount;
					cornerCount = 0;
					for ( i = 0, prev = oldCount - 1; i < oldCount; prev = i, i++ ) {
						if ( clipped[i].y <= half ) {
							NiPoint3 &last = clipped[prev];
							if ( last.y <= half ) {
								corners[cornerCount++] = clipped[i];
							} else {
								t = CROSS_HIGH( last.y, clipped[i].y, half );
								corners[cornerCount++] = ( clipped[i] - clipped[prev] ) * t + clipped[prev];
								corners[cornerCount++] = clipped[i];
							}
						} else {
							NiPoint3 &last = clipped[prev];
							if ( last.y <= half ) {
								t = CROSS_HIGH( last.y, clipped[i].y, half );
								corners[cornerCount++] = ( clipped[i] - clipped[prev] ) * t + clipped[prev];
							}
						}
					}
					oldCount = cornerCount;
					cornerCount = 0;
					for ( i = 0, prev = oldCount - 1; i < oldCount; prev = i, i++ ) {
						if ( corners[i].z >= low ) {
							NiPoint3 &last = corners[prev];
							if ( last.z >= low ) {
								clipped[cornerCount++] = corners[i];
							} else {
								t = CROSS_LOW( last.z, corners[i].z, low );
								clipped[cornerCount++] = ( corners[i] - corners[prev] ) * t + corners[prev];
								clipped[cornerCount++] = corners[i];
							}
						} else {
							NiPoint3 &last = corners[prev];
							if ( last.z >= low ) {
								t = CROSS_LOW( last.z, corners[i].z, low );
								clipped[cornerCount++] = ( corners[i] - corners[prev] ) * t + corners[prev];
							}
						}
					}
					oldCount = cornerCount;
					cornerCount = 0;
					for ( i = 0, prev = oldCount - 1; i < oldCount; prev = i, i++ ) {
						if ( clipped[i].z <= half ) {
							NiPoint3 &last = clipped[prev];
							if ( last.z <= half ) {
								corners[cornerCount++] = clipped[i];
							} else {
								t = CROSS_HIGH( last.z, clipped[i].z, half );
								corners[cornerCount++] = ( clipped[i] - clipped[prev] ) * t + clipped[prev];
								corners[cornerCount++] = clipped[i];
							}
						} else {
							NiPoint3 &last = clipped[prev];
							if ( last.z <= half ) {
								t = CROSS_HIGH( last.z, clipped[i].z, half );
								corners[cornerCount++] = ( clipped[i] - clipped[prev] ) * t + clipped[prev];
							}
						}
					}
					if ( cornerCount >= 3 ) {
						polygons[polygon].minX = NI_INFINITY;
						polygons[polygon].maxX = -NI_INFINITY;
						polygons[polygon].count = cornerCount;
						for ( int c = 0; c < cornerCount; c++ ) {
							polygons[polygon].corners[c] = corners[c] + box.center;
							EXTEND_RANGE( polygons[polygon].corners[c].x, polygons[polygon].minX, polygons[polygon].maxX )
						}
						polygon++;
					}
				}
			}
			if ( doubleSided > 0 ) {
				FILE *file = GetDebugFile();
				if ( file != NULL ) {
					if ( list->shape->GetName() == NULL ) {
						fprintf( file, "%d double sided triangle(s) detected in unnamed geometry.\n", doubleSided );
					} else {
						fprintf( file, "%d double sided triangle(s) detected in %s.\n", doubleSided, list->shape->GetName() );
					}
				}
			}
			delete list;
		}

		int numPolygons = polygon;
		qsort( polygons, numPolygons, sizeof( ClipPoly ), ClipPoly::CompareMinX );

		InsideData *solidRow = NULL;
		BoundaryData *surfaceRow = new BoundaryData;
		polygon = 0;
		int x;
		do {
			// the run of cells the polygons from polygon on cover
			int start = (int)( ( polygons[polygon].minX - boundMin.x ) / cellSize );
			int end = (int)( ( polygons[polygon].maxX - boundMin.x ) / cellSize ) + 1;
			int next = polygon + 1;
			for ( int other = polygon + 1; other < numPolygons; other++ ) {
				if ( (int)( ( polygons[other].minX - boundMin.x ) / cellSize ) > end ) {
					break;
				}
				int nextEnd = (int)( ( polygons[other].maxX - boundMin.x ) / cellSize ) + 1;
				if ( end < nextEnd ) {
					end = nextEnd;
				}
				next = other + 1;
			}
			BoundaryBspsData *cells = new BoundaryBspsData;
			surfaceRow->AddBoundaryRange( start, end, cells );

			// each cell's tree, from the run's polygons clipped to it
			ClipPoly *cellPolygons = new ClipPoly[next - polygon];
			VoxelBspRoot *tree = NULL;
			for ( x = start; x < end; x++ ) {
				float cellMin = x * cellSize + boundMin.x;
				float cellMax = ( x + 1 ) * cellSize + boundMin.x;
				int cellCount = 0;
				for ( int k = polygon; k < next; k++ ) {
					if ( polygons[k].minX < cellMax && polygons[k].maxX > cellMin ) {
						NiPoint3 corners[9];
						NiPoint3 clipped[9];
						NiPoint3 *polygonCorners = polygons[k].corners;
						int count = polygons[k].count;
						float t;
						int i;
						int prev;
						int clippedCount = 0;
						for ( i = 0, prev = count - 1; i < count; prev = i, i++ ) {
							if ( polygonCorners[i].x >= cellMin ) {
								NiPoint3 &last = polygonCorners[prev];
								if ( last.x >= cellMin ) {
									clipped[clippedCount++] = polygonCorners[i];
								} else {
									t = CROSS_LOW( last.x, polygonCorners[i].x, cellMin );
									clipped[clippedCount++] = ( polygonCorners[i] - polygonCorners[prev] ) * t + polygonCorners[prev];
									clipped[clippedCount++] = polygonCorners[i];
								}
							} else {
								NiPoint3 &last = polygonCorners[prev];
								if ( last.x >= cellMin ) {
									t = CROSS_LOW( last.x, polygonCorners[i].x, cellMin );
									clipped[clippedCount++] = ( polygonCorners[i] - polygonCorners[prev] ) * t + polygonCorners[prev];
								}
							}
						}
						int cornerCount = 0;
						for ( i = 0, prev = clippedCount - 1; i < clippedCount; prev = i, i++ ) {
							if ( clipped[i].x <= cellMax ) {
								NiPoint3 &last = clipped[prev];
								if ( last.x <= cellMax ) {
									corners[cornerCount++] = clipped[i];
								} else {
									t = CROSS_HIGH( last.x, clipped[i].x, cellMax );
									corners[cornerCount++] = ( clipped[i] - clipped[prev] ) * t + clipped[prev];
									corners[cornerCount++] = clipped[i];
								}
							} else {
								NiPoint3 &last = clipped[prev];
								if ( last.x <= cellMax ) {
									t = CROSS_HIGH( last.x, clipped[i].x, cellMax );
									corners[cornerCount++] = ( clipped[i] - clipped[prev] ) * t + clipped[prev];
								}
							}
						}
						cellPolygons[cellCount].count = cornerCount;
						cellPolygons[cellCount].plane = polygons[k].plane;
						for ( int c = 0; c < cornerCount; c++ ) {
							cellPolygons[cellCount].corners[c] = corners[c];
						}
						cellCount++;
					}
				}
				tree = BuildBSP( cellPolygons, cellCount, boundMin + NiPoint3( x * cellSize, rowY * cellSize, rowZ * cellSize ) );
				cells->AddBsp( tree );
			}

			// the cells up to the next run are solid when the corner past
			// the run is inside the last cell's tree
			polygon = next;
			if ( polygon < numPolygons ) {
				NiPoint3 corner = boundMin + NiPoint3( x * cellSize, rowY * cellSize, rowZ * cellSize );
				if ( tree->PointInsideBsp( corner, planes ) ) {
					if ( solidRow == NULL ) {
						solidRow = new InsideData;
					}
					int firstCell = x - 1;
					solidRow->AddRange( firstCell, (int)( ( polygons[polygon].minX - boundMin.x ) / cellSize ) );
				}
			}
			delete [] cellPolygons;
		} while ( x < cellsX && polygon < numPolygons );
		delete [] polygons;

		if ( surfaceRow->count > 0 ) {
			if ( currentSlice == NULL ) {
				currentSlice = new SliceData;
				slices[rowZ] = currentSlice;
			}
			currentSlice->AddBoundary( rowY, surfaceRow );
			if ( solidRow != NULL && solidRow->count > 0 ) {
				currentSlice->AddInside( rowY, solidRow );
			}
		} else {
			delete surfaceRow;
			delete solidRow;
		}
	}

	if ( rowY < cellsY ) {
		rowY++;
	} else {
		currentSlice = NULL;
		rowY = 0;
		rowZ++;
	}
	int rows = cellsZ * cellsY;
	progress = (float)row / rows;
	if ( row == rows ) {
		state = 2;
		CloseDebugFile();
		Finalize();
		return false;
	}
	return true;
}

/*
================
BinaryVoxelizer::Finalize

Builds the NiBinaryVoxelData: the grid and the planes, then one block that
holds a reference per grid plane, the slices, the solid rows, the surface
rows and the surface cells' trees. Slices and rows shared between planes are
written once.
================
*/
// FUNCTION: STBC 0x004b0940
void BinaryVoxelizer::Finalize() {
	voxelData = new NiBinaryVoxelData;
	voxelData->boundMin = boundMin;
	voxelData->boundMax = boundMax;
	voxelData->cellSize = cellSize;

	unsigned int sliceSize;
	unsigned int solidRowSize;
	unsigned int surfaceRowSize;
	int size = GetDataSizes( sliceSize, solidRowSize, surfaceRowSize );
	voxelData->sizeX = cellsX;
	voxelData->sizeY = cellsY;
	voxelData->sizeZ = cellsZ;

	voxelData->planeCount = planeCount;
	voxelData->planes = new NiPlane[planeCount];
	memcpy( voxelData->planes, planes, planeCount * sizeof( NiPlane ) );

	char *block = new char[size];
	voxelData->block = block;
	voxelData->blockSize = size;
	size = cellsZ * sizeof( NiBinaryVoxelData::Dim3 );
	voxelData->sliceRefs = (NiBinaryVoxelData::Dim3 *)block;
	block += size;
	voxelData->slices = (NiBinaryVoxelData::Slice *)block;
	voxelData->rows = block + sliceSize;
	voxelData->surfaceRows = block + sliceSize + solidRowSize;
	voxelData->nodes = (NiBinaryVoxelData::VoxelPackedBsp *)( block + sliceSize + solidRowSize + surfaceRowSize );

	int offset = 0;
	unsigned int solidOffset = 0;
	unsigned int surfaceOffset = 0;
	unsigned int nextNode = 0;
	NiBinaryVoxelData::Dim3 *refs = voxelData->sliceRefs;
	char *sliceBlock = (char *)voxelData->slices;
	char *rows = voxelData->rows;
	SliceData **list = slices;
	for ( int i = 0; i < cellsZ; i++ ) {
		if ( *list != NULL ) {
			if ( !(*list)->written ) {
				(*list)->written = true;
				(*list)->offset = offset;
				(*list)->CollectBsps( voxelData->nodes, nextNode, planes );
				(*list)->CollectBoundaries( voxelData->surfaceRows, surfaceOffset );
				(*list)->CollectInsides( rows, solidOffset );
				offset += (*list)->Convert( (NiBinaryVoxelData::Slice *)( sliceBlock + offset ) );
			}
			refs[i].slice = (NiBinaryVoxelData::Slice *)(*list)->offset;
		} else {
			refs[i].slice = (NiBinaryVoxelData::Slice *)-1;
		}
		list++;
	}
	voxelData->ConvertToPointers();
	voxelData->BuildBits();

	if ( parent != NULL ) {
		parent->AttachChild( model, false );
	}
	state = 3;
}

/*
================
BinaryVoxelizer::AddPlane
================
*/
// FUNCTION: STBC 0x004b0bf0
int BinaryVoxelizer::AddPlane( const NiPlane &plane ) {
	float constant = plane.GetConstant();
	for ( int i = 0; i < planeCount; i++ ) {
		if ( (float)fabs( constant - planes[i].GetConstant() ) < 0.001f && planes[i].GetNormal() * plane.GetNormal() > 0.999f ) {
			return i;
		}
	}
	planes[planeCount++] = plane;
	return planeCount - 1;
}

/*
================
BinaryVoxelizer::FindOppositePlane
================
*/
// FUNCTION: STBC 0x004b0c80
int BinaryVoxelizer::FindOppositePlane( const NiPlane &plane ) {
	float constant = plane.GetConstant();
	for ( int i = 0; i < planeCount; i++ ) {
		if ( (float)fabs( planes[i].GetConstant() + constant ) < 0.001f && plane.GetNormal() * planes[i].GetNormal() < -0.999f ) {
			return i;
		}
	}
	return -1;
}

/*
================
BinaryVoxelizer::GetDataSizes

Counts each shared slice and row once: the marks are cleared before and
after.
================
*/
// FUNCTION: STBC 0x004b0cf0
int BinaryVoxelizer::GetDataSizes( unsigned int &sliceSize, unsigned int &solidRowSize, unsigned int &surfaceRowSize ) const {
	// MATCH-PENDING: R17, exact only with the references' size in a local taken before the loops: only the sum's order (the separate lea at 0x4B0DCF) and the registers show it
	unsigned int count = cellsZ;
	sliceSize = 0;
	solidRowSize = 0;
	surfaceRowSize = 0;
	SliceData **list = slices;
	int nodeSize = 0;
	int refsSize = count * sizeof( NiBinaryVoxelData::Dim3 );
	unsigned int i;
	for ( i = 0; i < count; i++ ) {
		if ( list[i] != NULL ) {
			list[i]->UnmarkRefered();
			list[i]->written = false;
		}
	}
	for ( i = 0; i < count; i++ ) {
		if ( list[i] != NULL ) {
			solidRowSize += list[i]->GetInsideSize();
			unsigned int rowSize;
			unsigned int nodes;
			list[i]->GetBoundaryAndBspSizes( rowSize, nodes );
			surfaceRowSize += rowSize;
			nodeSize += nodes;
			sliceSize += list[i]->GetSize();
			list[i]->written = true;
		}
	}
	int size = sliceSize + solidRowSize + surfaceRowSize + refsSize + nodeSize;
	for ( i = 0; i < count; i++ ) {
		if ( list[i] != NULL ) {
			list[i]->UnmarkRefered();
			list[i]->written = false;
		}
	}
	return size;
}

/*
================
BinaryVoxelizer::ClipPoly::CompareMinX

qsort's order for the row's polygons: by their least x
================
*/
// FUNCTION: STBC 0x004b10f0
int BinaryVoxelizer::ClipPoly::CompareMinX( const void *a, const void *b ) {
	const ClipPoly *first = (const ClipPoly *)a;
	const ClipPoly *second = (const ClipPoly *)b;
	if ( first->minX < second->minX ) {
		return -1;
	}
	if ( first->minX > second->minX ) {
		return 1;
	}
	return 0;
}

/*
================
BinaryVoxelizer::BoundaryData::~BoundaryData
================
*/
// FUNCTION: STBC 0x004b11d0
BinaryVoxelizer::BoundaryData::~BoundaryData() {
	delete cellHead;
}
