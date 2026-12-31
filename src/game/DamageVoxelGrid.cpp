/*
===============================================================================

	DamageVoxelGrid.cpp

	A box of voxel cells, one bit each, that MetaVolumePolygonizer turns into
	triangles: the set operations between two grids and the debug lines.
	Its own unit: retail lays its code out after MetaVolumePolygonizer's and
	follows it with its own <iostream> bytes, locale pair and registrations
	(NiLines and the three properties CreateLines uses, without
	MetaVolumePolygonizer's texture properties). The file name is invented.

===============================================================================
*/

#include <iostream>
#include <stdlib.h>
#include "DamageVoxelGrid.h"
#include "NiLines.h"
#include "NiMaterialProperty.h"
#include "NiVertexColorProperty.h"
// Nothing here uses the alpha property, but retail's run registers it, between
// the vertex colour and z-buffer properties (0x4C6700); the header that brought it
// is unknown.
#include "NiAlphaProperty.h"
#include "NiZBufferProperty.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004c64d0 _$E36
// FUNCTION: STBC 0x004c64e0 _$E33
// FUNCTION: STBC 0x004c64f0 _$E35
// FUNCTION: STBC 0x004c6500 _$E34
// FUNCTION: STBC 0x004c6510 _$E42
// FUNCTION: STBC 0x004c6520 _$E39
// FUNCTION: STBC 0x004c6530 _$E41
// FUNCTION: STBC 0x004c6540 _$E40

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004c6550 _$E174
// FUNCTION: STBC 0x004c6570 _$E173

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c6580 _$E91
// FUNCTION: STBC 0x004c6590 _$E90
// FUNCTION: STBC 0x004c65a0 _$E95
// FUNCTION: STBC 0x004c65b0 _$E94
// FUNCTION: STBC 0x004c65c0 _$E99
// FUNCTION: STBC 0x004c65d0 _$E98
// FUNCTION: STBC 0x004c65e0 _$E103
// FUNCTION: STBC 0x004c65f0 _$E102
// FUNCTION: STBC 0x004c6600 _$E107
// FUNCTION: STBC 0x004c6610 _$E106
// FUNCTION: STBC 0x004c6620 _$E113
// FUNCTION: STBC 0x004c6630 _$E112
// FUNCTION: STBC 0x004c6640 _$E127
// FUNCTION: STBC 0x004c6650 _$E126
// FUNCTION: STBC 0x004c6660 _$E137
// FUNCTION: STBC 0x004c6670 _$E136
// FUNCTION: STBC 0x004c6680 _$E141
// FUNCTION: STBC 0x004c6690 _$E140
// FUNCTION: STBC 0x004c66a0 _$E145
// FUNCTION: STBC 0x004c66b0 _$E144
// FUNCTION: STBC 0x004c66c0 _$E151
// FUNCTION: STBC 0x004c66d0 _$E150
// FUNCTION: STBC 0x004c66e0 _$E156
// FUNCTION: STBC 0x004c66f0 _$E155
// FUNCTION: STBC 0x004c6700 _$E161
// FUNCTION: STBC 0x004c6710 _$E160
// FUNCTION: STBC 0x004c6720 _$E166
// FUNCTION: STBC 0x004c6730 _$E165

/*
================
DamageVoxelGrid::Overlaps

Whether a cell is set in both grids, searched over the boxes' common range
the way Intersect searches it (invented name; retail has no caller).
================
*/
// FUNCTION: STBC 0x004c5210
// PARKED: reload order at the x loop's exit: ours toY, z, y (webs #13, #14, #15), retail y, toY, z. The webs' numbers follow the records freed by the inlined IsSet calls' parameters, taken in the order fromX .. toZ, z, y, x: y before toY needs eight freed records, these two calls leave six (a reading, replayed in the trace)
bool DamageVoxelGrid::Overlaps( DamageVoxelGrid *other ) {
	if ( other->lower[0] < upper[0] && other->lower[1] < upper[1] && other->lower[2] < upper[2]
	  && other->upper[0] > lower[0] && other->upper[1] > lower[1] && other->upper[2] > lower[2] ) {
		unsigned short fromX = __min( other->lower[0], lower[0] );
		unsigned short fromY = __min( other->lower[1], lower[1] );
		unsigned short fromZ = __min( other->lower[2], lower[2] );
		unsigned short toX = __min( other->upper[0], upper[0] );
		unsigned short toY = __min( other->upper[1], upper[1] );
		unsigned short toZ = __min( other->upper[2], upper[2] );
		for ( unsigned short z = fromZ; z < toZ; z++ ) {
			for ( unsigned short y = fromY; y < toY; y++ ) {
				for ( unsigned short x = fromX; x < toX; x++ ) {
					if ( IsSet( x, y, z ) && other->IsSet( x, y, z ) ) {
						return true;
					}
				}
			}
		}
	}
	return false;
}

/*
================
DamageVoxelGrid::Intersect
================
*/
// FUNCTION: STBC 0x004c53e0
DamageVoxelGrid *DamageVoxelGrid::Intersect( DamageVoxelGrid *other ) {
	DamageVoxelGrid *result = NULL;
	if ( other->lower[0] < upper[0] && other->lower[1] < upper[1] && other->lower[2] < upper[2]
	  && other->upper[0] > lower[0] && other->upper[1] > lower[1] && other->upper[2] > lower[2] ) {
		unsigned short fromX = __min( other->lower[0], lower[0] );
		unsigned short fromY = __min( other->lower[1], lower[1] );
		unsigned short fromZ = __min( other->lower[2], lower[2] );
		unsigned short toX = __min( other->upper[0], upper[0] );
		unsigned short toY = __min( other->upper[1], upper[1] );
		unsigned short toZ = __min( other->upper[2], upper[2] );
		for ( unsigned short z = fromZ; z < toZ; z++ ) {
			for ( unsigned short y = fromY; y < toY; y++ ) {
				for ( unsigned short x = fromX; x < toX; x++ ) {
					if ( IsSet( x, y, z ) && other->IsSet( x, y, z ) ) {
						if ( result == NULL ) {
							unsigned short cell[3];
							unsigned short cellUpper[3];
							cell[0] = x;
							cell[1] = y;
							cell[2] = z;
							cellUpper[0] = x;
							cellUpper[1] = y;
							cellUpper[2] = z;
							result = new DamageVoxelGrid( NULL, size, 0, cell, cellUpper, origin, cellSize, debugNode );
						}
						if ( !result->cells.TestAndSet( result->GetIndex( x, y, z ) ) ) {
							result->setCount++;
						}
						if ( x < result->lower[0] ) {
							result->lower[0] = x;
						}
						if ( x > result->upper[0] ) {
							result->upper[0] = x;
						}
						if ( y < result->lower[1] ) {
							result->lower[1] = y;
						}
						if ( y > result->upper[1] ) {
							result->upper[1] = y;
						}
						if ( z < result->lower[2] ) {
							result->lower[2] = z;
						}
						if ( z > result->upper[2] ) {
							result->upper[2] = z;
						}
					}
				}
			}
		}
	}
	return result;
}

/*
================
DamageVoxelGrid::Difference

A new grid of the cells set in one grid but not the other, over the boxes'
common range; NULL when there are none. Intersect with the test turned
around (invented name; retail has no caller).
================
*/
// FUNCTION: STBC 0x004c5700
DamageVoxelGrid *DamageVoxelGrid::Difference( DamageVoxelGrid *other ) {
	DamageVoxelGrid *result = NULL;
	if ( other->lower[0] < upper[0] && other->lower[1] < upper[1] && other->lower[2] < upper[2]
	  && other->upper[0] > lower[0] && other->upper[1] > lower[1] && other->upper[2] > lower[2] ) {
		unsigned short fromX = __min( other->lower[0], lower[0] );
		unsigned short fromY = __min( other->lower[1], lower[1] );
		unsigned short fromZ = __min( other->lower[2], lower[2] );
		unsigned short toX = __min( other->upper[0], upper[0] );
		unsigned short toY = __min( other->upper[1], upper[1] );
		unsigned short toZ = __min( other->upper[2], upper[2] );
		for ( unsigned short z = fromZ; z < toZ; z++ ) {
			for ( unsigned short y = fromY; y < toY; y++ ) {
				for ( unsigned short x = fromX; x < toX; x++ ) {
					bool inThis = IsSet( x, y, z );
					bool inOther = other->IsSet( x, y, z );
					if ( ( inThis && !inOther ) || ( !inThis && inOther ) ) {
						if ( result == NULL ) {
							unsigned short cell[3];
							unsigned short cellUpper[3];
							cell[0] = x;
							cell[1] = y;
							cell[2] = z;
							cellUpper[0] = x;
							cellUpper[1] = y;
							cellUpper[2] = z;
							result = new DamageVoxelGrid( NULL, size, 0, cell, cellUpper, origin, cellSize, debugNode );
						}
						if ( !result->cells.TestAndSet( result->GetIndex( x, y, z ) ) ) {
							result->setCount++;
						}
						if ( x < result->lower[0] ) {
							result->lower[0] = x;
						}
						if ( x > result->upper[0] ) {
							result->upper[0] = x;
						}
						if ( y < result->lower[1] ) {
							result->lower[1] = y;
						}
						if ( y > result->upper[1] ) {
							result->upper[1] = y;
						}
						if ( z < result->lower[2] ) {
							result->lower[2] = z;
						}
						if ( z > result->upper[2] ) {
							result->upper[2] = z;
						}
					}
				}
			}
		}
	}
	return result;
}

/*
================
DamageVoxelGrid::DamageVoxelGrid

The box runs from lower to upper, both included. The bits are copied
from source when there is one; otherwise they start clear, or all set
when setCount_ covers the whole grid.
================
*/
// FUNCTION: STBC 0x004c5a50
DamageVoxelGrid::DamageVoxelGrid( const unsigned char *source, const unsigned short *size_, unsigned int setCount_,
								  const unsigned short *lower_, const unsigned short *upper_, const NiPoint3 &origin_,
								  float cellSize_, NiNode *debugNode_ ) {
	center = ( NiPoint3( lower_[0] * cellSize_, lower_[1] * cellSize_, lower_[2] * cellSize_ )
			 + NiPoint3( upper_[0] * cellSize_, upper_[1] * cellSize_, upper_[2] * cellSize_ ) ) * 0.5f + origin_;
	origin = origin_;
	cellSize = cellSize_;
	debugNode = debugNode_;
	setCount = setCount_;
	size[0] = size_[0];
	size[1] = size_[1];
	size[2] = size_[2];
	lower[0] = lower_[0];
	lower[1] = lower_[1];
	lower[2] = lower_[2];
	upper[0] = upper_[0] + 1;
	upper[1] = upper_[1] + 1;
	upper[2] = upper_[2] + 1;
	cells.SetSize( GetCellCount() );
	if ( source != NULL ) {
		memcpy( cells.bits, source, cells.GetByteCount() );
	} else if ( setCount_ == 0 ) {
		cells.ClearAll();
	} else if ( setCount_ == GetCellCount() ) {
		if ( cells.bits != NULL ) {
			memset( cells.bits, 0xFF, cells.GetByteCount() );
		}
	}
}

/*
================
CellMiddle

The middle of a cell along one axis, in cells (invented: only CreateLines'
schedule shows that the half is added in an inline).
================
*/
static inline float CellMiddle( unsigned short cell ) {
	return cell + 0.5f;
}

/*
================
DamageVoxelGrid::CreateLines

Three crossed diagonals inside each set cell, half a cell long, and the
twelve edges of the box, as one NiLines in an unlit, depth-tested colour.
A vertex's flag joins it to the next one (invented name).
================
*/
// FUNCTION: STBC 0x004c5d00
NiAVObject *DamageVoxelGrid::CreateLines( const NiColor *color ) {
	// MATCH-PENDING: R17, the inline CellMiddle is invented: only the schedule shows it (retail 0x4C5FB7 stores the fifth connect flag before the count goes up, where a scheduling region is cut)
	unsigned int setCells = 0;
	unsigned short x, y, z;
	for ( z = 0; z < size[2]; z++ ) {
		for ( y = 0; y < size[1]; y++ ) {
			for ( x = 0; x < size[0]; x++ ) {
				if ( IsSet( x, y, z ) ) {
					setCells++;
				}
			}
		}
	}

	// six vertices per cell, sixteen for the box
	NiPoint3 *vertices = new NiPoint3[setCells * 6 + 16];
	unsigned char *connect = new unsigned char[setCells * 6 + 16];
	unsigned int n = 0;

	for ( z = 0; z < size[2]; z++ ) {
		for ( y = 0; y < size[1]; y++ ) {
			for ( x = 0; x < size[0]; x++ ) {
				if ( cells.IsSet( GetIndex( x, y, z ) ) ) {
					NiPoint3 cellCenter( CellMiddle( x ) * cellSize + origin.x, CellMiddle( y ) * cellSize + origin.y,
										 CellMiddle( z ) * cellSize + origin.z );
					float half = cellSize * 0.25f;
					vertices[n] = cellCenter - NiPoint3( half, half, half );
					connect[n++] = true;
					vertices[n] = cellCenter + NiPoint3( half, half, half );
					connect[n++] = false;
					vertices[n] = cellCenter - NiPoint3( half, -half, half );
					connect[n++] = true;
					vertices[n] = cellCenter + NiPoint3( half, -half, half );
					connect[n++] = false;
					vertices[n] = cellCenter - NiPoint3( -half, half, half );
					connect[n++] = true;
					vertices[n] = cellCenter + NiPoint3( -half, half, half );
					connect[n++] = false;
				}
			}
		}
	}

	// the bottom face as a loop
	NiPoint3 bottom0( lower[0] * cellSize + origin.x, lower[1] * cellSize + origin.y, lower[2] * cellSize + origin.z );
	NiPoint3 bottom1( upper[0] * cellSize + origin.x, lower[1] * cellSize + origin.y, lower[2] * cellSize + origin.z );
	NiPoint3 bottom2( upper[0] * cellSize + origin.x, upper[1] * cellSize + origin.y, lower[2] * cellSize + origin.z );
	NiPoint3 bottom3( lower[0] * cellSize + origin.x, upper[1] * cellSize + origin.y, lower[2] * cellSize + origin.z );
	vertices[n] = bottom0;
	connect[n++] = true;
	vertices[n] = bottom1;
	connect[n++] = true;
	vertices[n] = bottom2;
	connect[n++] = true;
	vertices[n] = bottom3;
	connect[n++] = true;
	vertices[n] = bottom0;
	connect[n++] = true;

	// up to the top face, as a loop
	NiPoint3 top0( lower[0] * cellSize + origin.x, lower[1] * cellSize + origin.y, upper[2] * cellSize + origin.z );
	NiPoint3 top1( upper[0] * cellSize + origin.x, lower[1] * cellSize + origin.y, upper[2] * cellSize + origin.z );
	NiPoint3 top2( upper[0] * cellSize + origin.x, upper[1] * cellSize + origin.y, upper[2] * cellSize + origin.z );
	NiPoint3 top3( lower[0] * cellSize + origin.x, upper[1] * cellSize + origin.y, upper[2] * cellSize + origin.z );
	vertices[n] = top0;
	connect[n++] = true;
	vertices[n] = top1;
	connect[n++] = true;
	vertices[n] = top2;
	connect[n++] = true;
	vertices[n] = top3;
	connect[n++] = true;
	vertices[n] = top0;
	connect[n++] = false;

	// the other three upright edges
	vertices[n] = top1;
	connect[n++] = true;
	vertices[n] = bottom1;
	connect[n++] = false;
	vertices[n] = top2;
	connect[n++] = true;
	vertices[n] = bottom2;
	connect[n++] = false;
	vertices[n] = top3;
	connect[n++] = true;
	vertices[n] = bottom3;
	connect[n++] = false;

	NiLines *lines = new NiLines( n, vertices, NULL, NULL, connect );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( *color );
	lines->AttachProperty( material );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	lines->AttachProperty( vertexColor );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( true );
	lines->AttachProperty( zBuffer );

	lines->UpdateProperties();
	return lines;
}
