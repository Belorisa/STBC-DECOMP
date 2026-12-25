/*
===============================================================================

	NiBinaryVoxelData.cpp

===============================================================================
*/

#include <iostream>

#include "NiBinaryVoxelData.h"
#include "NiBinaryVoxelExtraData.h"
#include "NiStream.h"
#include "NiNode.h"
#include "NiLines.h"
#include "NiMaterialProperty.h"
#include "NiAlphaProperty.h"
#include "NiVertexColorProperty.h"
#include "NiMain.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004abeb0 _$E52
// FUNCTION: STBC 0x004abec0 _$E51
// FUNCTION: STBC 0x004ac1e0 _$E65
// FUNCTION: STBC 0x004ac1f0 _$E64
// FUNCTION: STBC 0x004ac530 _$E61
// FUNCTION: STBC 0x004ac540 _$E60
// FUNCTION: STBC 0x004ac580 _$E69
// FUNCTION: STBC 0x004ac590 _$E68
// FUNCTION: STBC 0x004ac5a0 _$E73
// FUNCTION: STBC 0x004ac5b0 _$E72
// FUNCTION: STBC 0x004ac5c0 _$E77
// FUNCTION: STBC 0x004ac5d0 _$E76
// FUNCTION: STBC 0x004ac5e0 _$E81
// FUNCTION: STBC 0x004ac5f0 _$E80
// FUNCTION: STBC 0x004ac600 _$E98
// FUNCTION: STBC 0x004ac610 _$E97
// FUNCTION: STBC 0x004ac620 _$E120
// FUNCTION: STBC 0x004ac630 _$E119
// FUNCTION: STBC 0x004ac640 _$E124
// FUNCTION: STBC 0x004ac650 _$E123
// FUNCTION: STBC 0x004ac750 _$E128
// FUNCTION: STBC 0x004ac760 _$E127
// FUNCTION: STBC 0x004ac770 _$E132
// FUNCTION: STBC 0x004ac780 _$E131
// FUNCTION: STBC 0x004ac790 _$E103
// FUNCTION: STBC 0x004ac7a0 _$E102
// FUNCTION: STBC 0x004ac7b0 _$E107
// FUNCTION: STBC 0x004ac7c0 _$E106
// FUNCTION: STBC 0x004ac7d0 _$E143
// FUNCTION: STBC 0x004ac7e0 _$E142
// FUNCTION: STBC 0x004ac7f0 _$E138
// FUNCTION: STBC 0x004ac800 _$E137
// FUNCTION: STBC 0x004ac810 _$E148
// FUNCTION: STBC 0x004ac820 _$E147

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004aa770 _$E32
// FUNCTION: STBC 0x004aa780 _$E29
// FUNCTION: STBC 0x004aa790 _$E31
// FUNCTION: STBC 0x004aa7a0 _$E30
// FUNCTION: STBC 0x004aa7b0 _$E38
// FUNCTION: STBC 0x004aa7c0 _$E35
// FUNCTION: STBC 0x004aa7d0 _$E37
// FUNCTION: STBC 0x004aa7e0 _$E36
// and the locale facet id's pair that <iostream> brings
// FUNCTION: STBC 0x004ac720 _$E435
// FUNCTION: STBC 0x004ac740 _$E434

// The initialisers and exit-time destructors of the two classes' NiRTTI.
// FUNCTION: STBC 0x004a7a80 _$E414
// FUNCTION: STBC 0x004a7a90 _$E410
// FUNCTION: STBC 0x004a7ab0 _$E413
// FUNCTION: STBC 0x004a7ac0 _$E411
// FUNCTION: STBC 0x004abed0 _$E426
// FUNCTION: STBC 0x004abee0 _$E422
// FUNCTION: STBC 0x004abf00 _$E425
// FUNCTION: STBC 0x004abf10 _$E423

// How far from a tree's plane a point still counts as on it.
static const float EPSILON = 0.0001f;

// DATA: STBC 0x983930 ?rtti@NiBinaryVoxelData@@2VNiRTTI@@B
const NiRTTI NiBinaryVoxelData::rtti( "NiBinaryVoxelData", &NiObject::rtti );

/*
================
NiBinaryVoxelData::RegisterLoader
================
*/
// FUNCTION: STBC 0x004a56a0 ?RegisterLoader@NiBinaryVoxelData@@SAHXZ
NiImplementRegister( NiBinaryVoxelData )

/*
================
NiBinaryVoxelData::CreateFromStream

Creates the data and loads it.
================
*/
// FUNCTION: STBC 0x004a57f0
void NiBinaryVoxelData::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBinaryVoxelData *data = new NiBinaryVoxelData;
	stream.SetLoadRecord( new NiObject::LinkRecord );
	data->LoadBinary( stream );
	object = data;
}

/*
================
NiBinaryVoxelData::LinkObject
================
*/
// FUNCTION: STBC 0x004a5880
void NiBinaryVoxelData::LinkObject( NiStream &stream ) {
	NiObject::LinkObject( stream );
}

/*
================
NiBinaryVoxelData::LoadBinary

The bit arrays hold one bit per cell. The block's pointers are saved as
offsets from its start.
================
*/
// FUNCTION: STBC 0x004a5890
void NiBinaryVoxelData::LoadBinary( NiStream &stream ) {
	NiObject::LoadBinary( stream );

	stream.GetIstr()->Read( &sizeX, sizeof( sizeX ) );
	stream.GetIstr()->Read( &sizeY, sizeof( sizeY ) );
	stream.GetIstr()->Read( &sizeZ, sizeof( sizeZ ) );
	stream.GetIstr()->Read( &cellSize, sizeof( cellSize ) );
	stream.GetIstr()->Read( &boundMin, sizeof( boundMin ) );
	stream.GetIstr()->Read( &boundMax, sizeof( boundMax ) );

	int bitBytes = GetCellCount() / 8 + 1;
	cellBits = new unsigned char[bitBytes];
	stream.GetIstr()->Read( cellBits, bitBytes );
	edgeBits[0] = new unsigned char[bitBytes];
	stream.GetIstr()->Read( edgeBits[0], bitBytes );
	edgeBits[1] = new unsigned char[bitBytes];
	stream.GetIstr()->Read( edgeBits[1], bitBytes );
	edgeBits[2] = new unsigned char[bitBytes];
	stream.GetIstr()->Read( edgeBits[2], bitBytes );
	faceBits[0] = new unsigned char[bitBytes];
	stream.GetIstr()->Read( faceBits[0], bitBytes );
	faceBits[1] = new unsigned char[bitBytes];
	stream.GetIstr()->Read( faceBits[1], bitBytes );
	faceBits[2] = new unsigned char[bitBytes];
	stream.GetIstr()->Read( faceBits[2], bitBytes );

	stream.GetIstr()->Read( &planeCount, sizeof( planeCount ) );
	planes = new NiPlane[planeCount];
	stream.GetIstr()->Read( planes, planeCount * sizeof( NiPlane ) );

	stream.GetIstr()->Read( &blockSize, sizeof( blockSize ) );
	block = new char[blockSize];
	stream.GetIstr()->Read( block, blockSize );

	unsigned int offset;
	stream.GetIstr()->Read( &offset, sizeof( offset ) );
	nodes = (VoxelPackedBsp *)( block + offset );
	stream.GetIstr()->Read( &offset, sizeof( offset ) );
	rows = block + offset;
	stream.GetIstr()->Read( &offset, sizeof( offset ) );
	surfaceRows = block + offset;
	stream.GetIstr()->Read( &offset, sizeof( offset ) );
	slices = (Slice *)( block + offset );
	stream.GetIstr()->Read( &offset, sizeof( offset ) );
	sliceRefs = (Dim3 *)( block + offset );

	ConvertToPointers();
}

/*
================
NiBinaryVoxelData::RegisterStreamables
================
*/
// FUNCTION: STBC 0x004a5b10
bool NiBinaryVoxelData::RegisterStreamables( NiStream &stream ) {
	return NiObject::RegisterStreamables( stream );
}

/*
================
NiBinaryVoxelData::SaveBinary

Writes the block with its pointers turned into offsets, then turns them
back.
================
*/
// FUNCTION: STBC 0x004a5b20
void NiBinaryVoxelData::SaveBinary( NiStream &stream ) {
	NiObject::SaveBinary( stream );

	stream.GetOstr()->Write( &sizeX, sizeof( sizeX ) );
	stream.GetOstr()->Write( &sizeY, sizeof( sizeY ) );
	stream.GetOstr()->Write( &sizeZ, sizeof( sizeZ ) );
	stream.GetOstr()->Write( &cellSize, sizeof( cellSize ) );
	stream.GetOstr()->Write( &boundMin, sizeof( boundMin ) );
	stream.GetOstr()->Write( &boundMax, sizeof( boundMax ) );

	int bitBytes = GetCellCount() / 8 + 1;
	stream.GetOstr()->Write( cellBits, bitBytes );
	stream.GetOstr()->Write( edgeBits[0], bitBytes );
	stream.GetOstr()->Write( edgeBits[1], bitBytes );
	stream.GetOstr()->Write( edgeBits[2], bitBytes );
	stream.GetOstr()->Write( faceBits[0], bitBytes );
	stream.GetOstr()->Write( faceBits[1], bitBytes );
	stream.GetOstr()->Write( faceBits[2], bitBytes );

	stream.GetOstr()->Write( &planeCount, sizeof( planeCount ) );
	stream.GetOstr()->Write( planes, planeCount * sizeof( NiPlane ) );

	stream.GetOstr()->Write( &blockSize, sizeof( blockSize ) );
	ConvertToOffsets();
	stream.GetOstr()->Write( block, blockSize );

	unsigned int offset;
	offset = (char *)nodes - block;
	stream.GetOstr()->Write( &offset, sizeof( offset ) );
	offset = rows - block;
	stream.GetOstr()->Write( &offset, sizeof( offset ) );
	offset = surfaceRows - block;
	stream.GetOstr()->Write( &offset, sizeof( offset ) );
	offset = (char *)slices - block;
	stream.GetOstr()->Write( &offset, sizeof( offset ) );
	offset = (char *)sliceRefs - block;
	stream.GetOstr()->Write( &offset, sizeof( offset ) );

	ConvertToPointers();
}

/*
================
NiBinaryVoxelData::IsEqual

Any other object counts as equal.
================
*/
// FUNCTION: STBC 0x004a5ce0
bool NiBinaryVoxelData::IsEqual( NiObject *object ) {
	return object ? true : false;
}

/*
===============================================================================

	The surface cells' BSP trees

===============================================================================
*/

/*
================
NiBinaryVoxelData::VoxelPackedBsp::IsInside

Walks down to the side of each plane the point lies on.
================
*/
// FUNCTION: STBC 0x004a5cf0
bool NiBinaryVoxelData::VoxelPackedBsp::IsInside( VoxelPackedBsp *nodes, NiPlane *planes, const NiPoint3 &point ) {
	float distance = planes[plane].Distance( point );
	if ( front != 0 && back != 0 ) {
		if ( distance > 0.0f ) {
			return nodes[front].IsInside( nodes, planes, point );
		}
		return nodes[back].IsInside( nodes, planes, point );
	}
	if ( front != 0 ) {
		if ( distance < 0.0f ) {
			return true;
		}
		return nodes[front].IsInside( nodes, planes, point );
	}
	if ( distance < 0.0f ) {
		if ( back != 0 ) {
			return nodes[back].IsInside( nodes, planes, point );
		}
		return true;
	}
	return false;
}


/*
================
NiBinaryVoxelData::VoxelPackedBsp::IsSegmentInside

A segment wholly on one side of the plane goes down that side; one that
crosses it is split where it crosses, and each part goes down its side.
================
*/
// FUNCTION: STBC 0x004a5dc0
bool NiBinaryVoxelData::VoxelPackedBsp::IsSegmentInside( VoxelPackedBsp *nodes, NiPlane *planes, const NiPoint3 *start, const NiPoint3 *end ) {
	NiPlane &splitter = planes[plane];
	float startDistance = splitter.Distance( *start );
	float endDistance = splitter.Distance( *end );
	if ( startDistance >= -EPSILON && endDistance >= -EPSILON ) {
		if ( front != 0 && nodes[front].IsSegmentInside( nodes, planes, start, end ) ) {
			return true;
		}
		return false;
	}
	if ( startDistance <= EPSILON && endDistance <= EPSILON ) {
		if ( back == 0 ) {
			return true;
		}
		return nodes[back].IsSegmentInside( nodes, planes, start, end );
	}
	if ( ( startDistance <= EPSILON || endDistance <= EPSILON ) && back == 0 ) {
		return true;
	}

	// where the segment crosses the plane
	NiPoint3 onPlane = splitter.GetNormal() * splitter.GetConstant();
	NiPoint3 direction = *end - *start;
	NiPoint3 crossing = direction * ( ( *start - onPlane ).Dot( splitter.GetNormal() ) / ( 0.0f - direction.Dot( splitter.GetNormal() ) ) ) + *start;

	if ( front != 0 && ( startDistance >= -EPSILON || endDistance >= -EPSILON ) ) {
		if ( startDistance >= 0.0f ) {
			if ( nodes[front].IsSegmentInside( nodes, planes, start, &crossing ) ) {
				return true;
			}
		} else {
			if ( nodes[front].IsSegmentInside( nodes, planes, &crossing, end ) ) {
				return true;
			}
		}
	}
	if ( back != 0 && ( startDistance <= EPSILON || endDistance <= EPSILON ) ) {
		if ( startDistance <= 0.0f ) {
			if ( nodes[back].IsSegmentInside( nodes, planes, start, &crossing ) ) {
				return true;
			}
		} else {
			if ( nodes[back].IsSegmentInside( nodes, planes, &crossing, end ) ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::VoxelPackedBsp::IsTriangleInside

A triangle wholly on one side of the plane goes down that side; one that
crosses it is cut along the plane into a front and a back polygon of
three or four corners, as Split cuts a polygon, and each goes down its
side as one or two triangles.
================
*/
// FUNCTION: STBC 0x004a6090
// PARKED: schedule: in three crossings retail has one more tuple without code before the crossing's constructor call: the numerator's store after Dot's call (0x4A6AD7) comes a cycle later, and two scheduling regions end one instruction earlier (0x4A66C2, 0x4A6A4B); parentheses around the numerator give the tuple but change the dots' operand order
bool NiBinaryVoxelData::VoxelPackedBsp::IsTriangleInside( VoxelPackedBsp *nodes, NiPlane *planes, const NiPoint3 *point0, const NiPoint3 *point1, const NiPoint3 *point2 ) {
	NiPlane &splitter = planes[plane];
	float distance0 = splitter.Distance( *point0 );
	float distance1 = splitter.Distance( *point1 );
	float distance2 = splitter.Distance( *point2 );
	// BUG: the two tests for a triangle on one side leave out the third corner
	if ( distance0 >= -EPSILON && distance1 >= -EPSILON ) {
		if ( front != 0 ) {
			return nodes[front].IsTriangleInside( nodes, planes, point0, point1, point2 );
		}
		return false;
	}
	if ( distance0 <= EPSILON && distance1 <= EPSILON ) {
		if ( back != 0 ) {
			return nodes[back].IsTriangleInside( nodes, planes, point0, point1, point2 );
		}
		return true;
	}
	// BUG: redundant: the test above has returned for these distances
	if ( back == 0 && distance0 <= EPSILON && distance1 <= EPSILON ) {
		return true;
	}

	int backCount = 0;
	int frontCount = 0;
	const NiPoint3 &normal = splitter.GetNormal();
	NiPoint3 onPlane = normal * splitter.GetConstant();
	NiPoint3 frontPoints[4];
	NiPoint3 backPoints[4];
	bool isOnPlane0 = (float)fabs( distance0 ) <= EPSILON;
	bool isOnPlane1 = (float)fabs( distance1 ) <= EPSILON;
	bool isOnPlane2 = (float)fabs( distance2 ) <= EPSILON;

	// the edge from point0 to point1
	if ( isOnPlane0 || isOnPlane1 ) {
		if ( isOnPlane0 && isOnPlane1 ) {
			backPoints[backCount++] = *point1;
			frontPoints[frontCount++] = *point1;
		} else if ( ( isOnPlane0 ? distance1 : distance0 ) <= 0.0f ) {
			backPoints[backCount++] = *point1;
		} else {
			frontPoints[frontCount++] = *point1;
		}
	} else if ( distance1 >= 0.0f ) {
		if ( distance0 >= 0.0f ) {
			frontPoints[frontCount++] = *point1;
		} else {
			NiPoint3 direction = *point1 - *point0;
			float numerator = ( *point0 - onPlane ).Dot( normal );
			float denominator = 0.0f - normal.Dot( direction );
			float t = numerator / denominator;
			NiPoint3 crossing = direction * t + *point0;
			frontPoints[frontCount++] = crossing;
			frontPoints[frontCount++] = *point1;
			backPoints[backCount++] = crossing;
		}
	} else if ( distance0 >= 0.0f ) {
		NiPoint3 direction = *point1 - *point0;
		float numerator = ( *point0 - onPlane ).Dot( normal );
		float denominator = 0.0f - normal.Dot( direction );
		float t = numerator / denominator;
		NiPoint3 crossing = direction * t + *point0;
		frontPoints[frontCount++] = crossing;
		backPoints[backCount++] = crossing;
		backPoints[backCount++] = *point1;
	} else {
		backPoints[backCount++] = *point1;
	}

	// the edge from point1 to point2
	if ( isOnPlane1 || isOnPlane2 ) {
		if ( isOnPlane1 && isOnPlane2 ) {
			backPoints[backCount++] = *point2;
			frontPoints[frontCount++] = *point2;
		} else if ( ( isOnPlane1 ? distance2 : distance1 ) <= 0.0f ) {
			backPoints[backCount++] = *point2;
		} else {
			frontPoints[frontCount++] = *point2;
		}
	} else if ( distance2 >= 0.0f ) {
		if ( distance1 >= 0.0f ) {
			frontPoints[frontCount++] = *point2;
		} else {
			NiPoint3 direction = *point2 - *point1;
			float numerator = ( *point1 - onPlane ).Dot( normal );
			float denominator = 0.0f - normal.Dot( direction );
			float t = numerator / denominator;
			NiPoint3 crossing = direction * t + *point1;
			frontPoints[frontCount++] = crossing;
			frontPoints[frontCount++] = *point2;
			backPoints[backCount++] = crossing;
		}
	} else if ( distance1 >= 0.0f ) {
		NiPoint3 direction = *point2 - *point1;
		float numerator = ( *point1 - onPlane ).Dot( normal );
		float denominator = 0.0f - normal.Dot( direction );
		float t = numerator / denominator;
		NiPoint3 crossing = direction * t + *point1;
		frontPoints[frontCount++] = crossing;
		backPoints[backCount++] = crossing;
		backPoints[backCount++] = *point2;
	} else {
		backPoints[backCount++] = *point2;
	}

	// the edge from point2 to point0
	if ( isOnPlane2 || isOnPlane0 ) {
		if ( isOnPlane2 && isOnPlane0 ) {
			backPoints[backCount++] = *point0;
			frontPoints[frontCount++] = *point0;
		} else if ( ( isOnPlane2 ? distance0 : distance2 ) <= 0.0f ) {
			backPoints[backCount++] = *point0;
		} else {
			frontPoints[frontCount++] = *point0;
		}
	} else if ( distance0 >= 0.0f ) {
		if ( distance2 >= 0.0f ) {
			frontPoints[frontCount++] = *point0;
		} else {
			NiPoint3 direction = *point0 - *point2;
			float numerator = ( *point2 - onPlane ).Dot( normal );
			float denominator = 0.0f - normal.Dot( direction );
			float t = numerator / denominator;
			NiPoint3 crossing = direction * t + *point2;
			frontPoints[frontCount++] = crossing;
			frontPoints[frontCount++] = *point0;
			backPoints[backCount++] = crossing;
		}
	} else if ( distance2 >= 0.0f ) {
		// retail's out-of-line calls here take the normal as Dot's object and the scale first
		NiPoint3 direction = *point0 - *point2;
		float numerator = normal.Dot( *point2 - onPlane );
		float denominator = 0.0f - normal.Dot( direction );
		float t = numerator / denominator;
		NiPoint3 crossing = *point2 + t * direction;
		frontPoints[frontCount++] = crossing;
		backPoints[backCount++] = crossing;
		backPoints[backCount++] = *point0;
	} else {
		backPoints[backCount++] = *point0;
	}

	if ( frontCount >= 3 && front != 0 ) {
		if ( nodes[front].IsTriangleInside( nodes, planes, &frontPoints[0], &frontPoints[1], &frontPoints[2] ) ) {
			return true;
		}
		if ( frontCount == 4 && nodes[front].IsTriangleInside( nodes, planes, &frontPoints[0], &frontPoints[2], &frontPoints[3] ) ) {
			return true;
		}
	}
	if ( backCount >= 3 && back != 0 ) {
		if ( nodes[back].IsTriangleInside( nodes, planes, &backPoints[0], &backPoints[1], &backPoints[2] ) ) {
			return true;
		}
		if ( backCount == 4 && nodes[back].IsTriangleInside( nodes, planes, &backPoints[0], &backPoints[2], &backPoints[3] ) ) {
			return true;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::VoxelPackedBsp::ClipNeg

Walks the polygon's edges and keeps the vertices behind the plane, with
the points where the edges cross it.
================
*/
// FUNCTION: STBC 0x004a6d50
void NiBinaryVoxelData::VoxelPackedBsp::ClipNeg( VoxelPackedBsp *nodes, NiPlane *planes, VoxelBsp::ClipedPoly *polygon, VoxelBsp::ClipedPoly **back ) {
	NiPlane &splitter = planes[plane];
	*back = NULL;
	NiPoint3 onPlane = splitter.GetNormal() * splitter.GetConstant();
	unsigned short previous = polygon->count - 1;
	NiPoint3 *vertices = polygon->vertices;
	for ( unsigned short i = 0; i < polygon->count; i++ ) {
		float distance = splitter.Distance( vertices[i] );
		float lastDistance = splitter.Distance( vertices[previous] );
		NiPoint3 &vertex = vertices[i];
		NiPoint3 &last = vertices[previous];
		bool isOnPlane = NiAbs( distance ) <= EPSILON;
		bool lastIsOnPlane = NiAbs( lastDistance ) <= EPSILON;
		if ( isOnPlane || lastIsOnPlane ) {
			if ( ( isOnPlane ? lastDistance : distance ) < 0.0f || ( isOnPlane && lastIsOnPlane ) ) {
				if ( *back == NULL ) {
					*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *back )->vertices[( *back )->count++] = vertex;
			}
		} else if ( distance >= 0.0f ) {
			if ( lastDistance < 0.0f ) {
				NiPoint3 direction = vertex - last;
				float t = ( last - onPlane ).Dot( splitter.GetNormal() );
				t = t / ( 0.0f - direction.Dot( splitter.GetNormal() ) );
				NiPoint3 crossing = direction * t + last;
				if ( *back == NULL ) {
					*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *back )->vertices[( *back )->count++] = crossing;
			}
		} else if ( lastDistance >= 0.0f ) {
			NiPoint3 direction = vertex - last;
			float t = ( last - onPlane ).Dot( splitter.GetNormal() );
			t = t / ( 0.0f - direction.Dot( splitter.GetNormal() ) );
			NiPoint3 crossing = direction * t + last;
			if ( *back == NULL ) {
				*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
			}
			( *back )->vertices[( *back )->count++] = crossing;
			( *back )->vertices[( *back )->count++] = vertex;
		} else {
			if ( *back == NULL ) {
				*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
			}
			( *back )->vertices[( *back )->count++] = vertex;
		}
		previous = i;
	}
}

/*
================
NiBinaryVoxelData::VoxelPackedBsp::ClipPosNeg

Walks the polygon's edges and sorts the vertices by their side of the
plane; a point where an edge crosses the plane goes to both parts, and
so does a vertex of an edge that lies in the plane.
================
*/
// FUNCTION: STBC 0x004a7150
void NiBinaryVoxelData::VoxelPackedBsp::ClipPosNeg( VoxelPackedBsp *nodes, NiPlane *planes, VoxelBsp::ClipedPoly *polygon, VoxelBsp::ClipedPoly **front, VoxelBsp::ClipedPoly **back ) {
	NiPlane &splitter = planes[plane];
	*front = NULL;
	*back = NULL;
	unsigned short previous = polygon->count - 1;
	NiPoint3 onPlane = splitter.GetNormal() * splitter.GetConstant();
	// MATCH-PENDING: R17, the reference `normal`, the local `side` and `previous` set before onPlane are shown only by the operand order of the first crossing's dot and the reload order at the loop's head
	const NiPoint3 &normal = splitter.GetNormal();
	NiPoint3 *vertices = polygon->vertices;
	for ( unsigned short i = 0; i < polygon->count; i++ ) {
		float distance = splitter.Distance( vertices[i] );
		float lastDistance = splitter.Distance( vertices[previous] );
		NiPoint3 &vertex = vertices[i];
		NiPoint3 &last = vertices[previous];
		bool isOnPlane = (float)fabs( distance ) <= EPSILON;
		bool lastIsOnPlane = (float)fabs( lastDistance ) <= EPSILON;
		if ( isOnPlane || lastIsOnPlane ) {
			if ( isOnPlane && lastIsOnPlane ) {
				if ( *front == NULL ) {
					*front = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *front )->vertices[( *front )->count++] = vertex;
				if ( *back == NULL ) {
					*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *back )->vertices[( *back )->count++] = vertex;
			} else {
				float side = isOnPlane ? lastDistance : distance;
				if ( side > 0.0f ) {
					if ( *front == NULL ) {
						*front = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
					}
					( *front )->vertices[( *front )->count++] = vertex;
				} else {
					if ( *back == NULL ) {
						*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
					}
					( *back )->vertices[( *back )->count++] = vertex;
				}
			}
		} else if ( distance >= 0.0f ) {
			if ( lastDistance >= 0.0f ) {
				if ( *front == NULL ) {
					*front = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *front )->vertices[( *front )->count++] = vertex;
			} else {
				NiPoint3 direction = vertex - last;
				float t = ( last - onPlane ).Dot( normal );
				t = t / ( 0.0f - direction.Dot( normal ) );
				NiPoint3 crossing = direction * t + last;
				if ( *front == NULL ) {
					*front = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *front )->vertices[( *front )->count++] = crossing;
				( *front )->vertices[( *front )->count++] = vertex;
				if ( *back == NULL ) {
					*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
				}
				( *back )->vertices[( *back )->count++] = crossing;
			}
		} else if ( lastDistance >= 0.0f ) {
			NiPoint3 direction = vertex - last;
			float t = ( last - onPlane ).Dot( normal );
			t = t / ( 0.0f - direction.Dot( normal ) );
			NiPoint3 crossing = direction * t + last;
			if ( *front == NULL ) {
				*front = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
			}
			( *front )->vertices[( *front )->count++] = crossing;
			if ( *back == NULL ) {
				*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
			}
			( *back )->vertices[( *back )->count++] = crossing;
			( *back )->vertices[( *back )->count++] = vertex;
		} else {
			if ( *back == NULL ) {
				*back = new VoxelBsp::ClipedPoly( polygon->capacity + 1 );
			}
			( *back )->vertices[( *back )->count++] = vertex;
		}
		previous = i;
	}
}

/*
================
NiBinaryVoxelData::VoxelPackedBsp::Clip

Sends the polygon's parts down the tree. What ends up behind a plane
with no node on its negative side is inside the model.
================
*/
// FUNCTION: STBC 0x004a7730
void NiBinaryVoxelData::VoxelPackedBsp::Clip( VoxelPackedBsp *nodes, NiPlane *planes, VoxelBsp::ClipedPoly *polygon, NiTList<VoxelBsp::ClipedPoly *> *inside ) {
	if ( back != 0 && front != 0 ) {
		VoxelBsp::ClipedPoly *frontPart = NULL;
		VoxelBsp::ClipedPoly *backPart = NULL;
		ClipPosNeg( nodes, planes, polygon, &frontPart, &backPart );
		delete polygon;
		if ( frontPart != NULL ) {
			nodes[front].Clip( nodes, planes, frontPart, inside );
		}
		if ( backPart != NULL ) {
			nodes[back].Clip( nodes, planes, backPart, inside );
		}
	} else if ( front != 0 ) {
		VoxelBsp::ClipedPoly *frontPart = NULL;
		VoxelBsp::ClipedPoly *backPart = NULL;
		ClipPosNeg( nodes, planes, polygon, &frontPart, &backPart );
		delete polygon;
		if ( frontPart != NULL ) {
			nodes[front].Clip( nodes, planes, frontPart, inside );
		}
		if ( backPart != NULL ) {
			inside->AddTail( backPart );
		}
	} else {
		VoxelBsp::ClipedPoly *backPart = NULL;
		ClipNeg( nodes, planes, polygon, &backPart );
		delete polygon;
		if ( backPart != NULL ) {
			if ( back != 0 ) {
				nodes[back].Clip( nodes, planes, backPart, inside );
			} else {
				inside->AddTail( backPart );
			}
		}
	}
}

/*
================
VoxelBsp::Clip
================
*/
// FUNCTION: STBC 0x004a7980
void VoxelBsp::Clip( ClipedPoly *polygon, NiTList<ClipedPoly *> *inside ) {
	nodes[root].Clip( nodes, planes, polygon, inside );
}

/*
================
VoxelBsp::IsInside
================
*/
// FUNCTION: STBC 0x004a79b0
bool VoxelBsp::IsInside( const NiPoint3 &point ) {
	return nodes[root].IsInside( nodes, planes, point );
}

/*
================
VoxelBsp::IsSegmentInside
================
*/
// FUNCTION: STBC 0x004a79d0
bool VoxelBsp::IsSegmentInside( const NiPoint3 *start, const NiPoint3 *end ) {
	return nodes[root].IsSegmentInside( nodes, planes, start, end );
}

/*
================
VoxelBsp::IsTriangleInside
================
*/
// FUNCTION: STBC 0x004a7a00
bool VoxelBsp::IsTriangleInside( const NiPoint3 *point0, const NiPoint3 *point1, const NiPoint3 *point2 ) {
	return nodes[root].IsTriangleInside( nodes, planes, point0, point1, point2 );
}

/*
================
VoxelBsp::IsQuadInside
================
*/
// FUNCTION: STBC 0x004a7a30
bool VoxelBsp::IsQuadInside( const NiPoint3 *point0, const NiPoint3 *point1, const NiPoint3 *point2, const NiPoint3 *point3 ) {
	return IsTriangleInside( point0, point1, point2 ) || IsTriangleInside( point0, point2, point3 );
}

/*
================
NiBinaryVoxelData::NiBinaryVoxelData
================
*/
// FUNCTION: STBC 0x004a7ae0
NiBinaryVoxelData::NiBinaryVoxelData() {
	rows = NULL;
	slices = NULL;
	sliceRefs = NULL;
	nodes = NULL;
	surfaceRows = NULL;
	boundMin.x = 0.0f;
	boundMin.y = 0.0f;
	boundMin.z = 0.0f;
	boundMax.x = 0.0f;
	boundMax.y = 0.0f;
	boundMax.z = 0.0f;
	cellSize = 0.0f;
	block = NULL;
	planes = NULL;
	cellBits = NULL;
	edgeBits[0] = NULL;
	edgeBits[1] = NULL;
	edgeBits[2] = NULL;
	faceBits[0] = NULL;
	faceBits[1] = NULL;
	faceBits[2] = NULL;
}

/*
================
NiBinaryVoxelData::~NiBinaryVoxelData
================
*/
// FUNCTION: STBC 0x004a7b60
NiBinaryVoxelData::~NiBinaryVoxelData() {
	delete [] planes;
	delete [] cellBits;
	delete [] edgeBits[0];
	delete [] edgeBits[1];
	delete [] edgeBits[2];
	delete [] faceBits[0];
	delete [] faceBits[1];
	delete [] faceBits[2];
	delete [] block;
}

/*
===============================================================================

	Line geometry of the voxel data, for looking at it. Nothing in the game
	calls these functions. The names are invented.

===============================================================================
*/

// how many line vertices a run of solid cells takes: the edges of its box
#define SOLID_SPAN_VERTICES		16
// the bits GetSurfaceCrossings returns: a cell's 26 neighbours
#define EDGE_BITS				26

/*
================
NiBinaryVoxelData::BuildBits

Fills the bit arrays from the block, for the voxelizer (0x4B0940), once
the block has its pointers. A bit of cellBits says the lowest corner of
the cell is inside the model, a bit of edgeBits[axis] that the edge of
the cell from that corner along the axis meets the model, and a bit of
faceBits that the face of the cell from that corner meets it (0 the xz
face, 1 the xy face, 2 the yz face). The second pass clears the bits
that give edges to a cell with nothing in it. The name is invented.
================
*/
// FUNCTION: STBC 0x004a7bd0
// PARKED: operand sort in the second pass's bit clears where the z argument is z + 1: retail multiplies with z's term first; both terms have the same size, so the 16-bit hash of sizeY - 1's temporary decides (key 455 mod 1024 here, retail's in 6 to about 84: 18 to 20 more blocks of 32 keys)
void NiBinaryVoxelData::BuildBits() {
	int bitBytes = GetCellCount() / 8 + 1;
	cellBits = new unsigned char[bitBytes];
	memset( cellBits, 0, bitBytes );
	edgeBits[0] = new unsigned char[bitBytes];
	memset( edgeBits[0], 0, bitBytes );
	edgeBits[1] = new unsigned char[bitBytes];
	memset( edgeBits[1], 0, bitBytes );
	edgeBits[2] = new unsigned char[bitBytes];
	memset( edgeBits[2], 0, bitBytes );
	faceBits[0] = new unsigned char[bitBytes];
	memset( faceBits[0], 0, bitBytes );
	faceBits[1] = new unsigned char[bitBytes];
	memset( faceBits[1], 0, bitBytes );
	faceBits[2] = new unsigned char[bitBytes];
	memset( faceBits[2], 0, bitBytes );

	unsigned int index = 0;
	unsigned short x;
	unsigned short y;
	unsigned short z;
	for ( z = 1; z < sizeZ; z++ ) {
		for ( y = 1; y < sizeY; y++ ) {
			for ( x = 1; x < sizeX; x++ ) {
				const VoxelPackedBsp *cell;
				unsigned int byte = index >> 3;
				unsigned char mask = 1 << ( index & 7 );
				if ( VoxelIsInside( x, y, z ) ) {
					cellBits[byte] |= mask;
					edgeBits[0][byte] |= mask;
					edgeBits[1][byte] |= mask;
					edgeBits[2][byte] |= mask;
					faceBits[0][byte] |= mask;
					faceBits[1][byte] |= mask;
					faceBits[2][byte] |= mask;
				} else if ( VoxelIsBoundary( x, y, z, cell ) ) {
					NiPoint3 corner( x * cellSize + boundMin.x, y * cellSize + boundMin.y, z * cellSize + boundMin.z );
					VoxelBsp *tree = Unpack( cell );
					if ( tree->IsInside( corner ) ) {
						cellBits[byte] |= mask;
						edgeBits[0][byte] |= mask;
						edgeBits[1][byte] |= mask;
						edgeBits[2][byte] |= mask;
						faceBits[0][byte] |= mask;
						faceBits[1][byte] |= mask;
						faceBits[2][byte] |= mask;
					} else {
						NiPoint3 cornerX( ( x + 1 ) * cellSize + boundMin.x, y * cellSize + boundMin.y, z * cellSize + boundMin.z );
						if ( tree->IsSegmentInside( &corner, &cornerX ) ) {
							edgeBits[0][byte] |= mask;
							faceBits[0][byte] |= mask;
							faceBits[1][byte] |= mask;
						}
						NiPoint3 cornerY( x * cellSize + boundMin.x, ( y + 1 ) * cellSize + boundMin.y, z * cellSize + boundMin.z );
						if ( tree->IsSegmentInside( &corner, &cornerY ) ) {
							edgeBits[1][byte] |= mask;
							faceBits[1][byte] |= mask;
							faceBits[2][byte] |= mask;
						}
						NiPoint3 cornerZ( x * cellSize + boundMin.x, y * cellSize + boundMin.y, ( z + 1 ) * cellSize + boundMin.z );
						if ( tree->IsSegmentInside( &corner, &cornerZ ) ) {
							edgeBits[2][byte] |= mask;
							faceBits[0][byte] |= mask;
							faceBits[2][byte] |= mask;
						}
						if ( !( faceBits[0][byte] & mask ) ) {
							NiPoint3 cornerXZ( ( x + 1 ) * cellSize + boundMin.x, y * cellSize + boundMin.y, ( z + 1 ) * cellSize + boundMin.z );
							if ( tree->IsQuadInside( &corner, &cornerX, &cornerXZ, &cornerZ ) ) {
								faceBits[0][byte] |= mask;
							}
						}
						if ( !( faceBits[1][byte] & mask ) ) {
							NiPoint3 cornerXY( ( x + 1 ) * cellSize + boundMin.x, ( y + 1 ) * cellSize + boundMin.y, z * cellSize + boundMin.z );
							if ( tree->IsQuadInside( &corner, &cornerY, &cornerXY, &cornerX ) ) {
								faceBits[1][byte] |= mask;
							}
						}
						if ( !( faceBits[2][byte] & mask ) ) {
							NiPoint3 cornerYZ( x * cellSize + boundMin.x, ( y + 1 ) * cellSize + boundMin.y, ( z + 1 ) * cellSize + boundMin.z );
							if ( tree->IsQuadInside( &corner, &cornerYZ, &cornerZ, &cornerY ) ) {
								faceBits[2][byte] |= mask;
							}
						}
					}
				}
				index++;
			}
		}
	}

	for ( z = 0; z < sizeZ; z++ ) {
		for ( y = 0; y < sizeY; y++ ) {
			for ( x = 0; x < sizeX; x++ ) {
				unsigned int edges = GetSurfaceCrossings( x, y, z );
				const VoxelPackedBsp *cell;
				if ( edges != 0 ) {
					if ( !VoxelIsInside( x, y, z ) && !VoxelIsBoundary( x, y, z, cell ) ) {
						if ( edges & 0x1 ) {
							ClearCellBit( x, y, z );
						}
						if ( edges & 0x2 ) {
							ClearEdgeBit( 0, x, y, z );
						}
						if ( edges & 0x4 ) {
							ClearCellBit( x + 1, y, z );
						}
						if ( edges & 0x8 ) {
							ClearEdgeBit( 1, x, y, z );
						}
						if ( edges & 0x10 ) {
							ClearFaceBit( 1, x, y, z );
						}
						if ( edges & 0x20 ) {
							ClearEdgeBit( 1, x + 1, y, z );
						}
						if ( edges & 0x40 ) {
							ClearCellBit( x, y + 1, z );
						}
						if ( edges & 0x80 ) {
							ClearEdgeBit( 0, x, y + 1, z );
						}
						if ( edges & 0x100 ) {
							ClearCellBit( x + 1, y + 1, z );
						}
						if ( edges & 0x200 ) {
							ClearEdgeBit( 2, x, y, z );
						}
						if ( edges & 0x400 ) {
							ClearFaceBit( 0, x, y, z );
						}
						if ( edges & 0x800 ) {
							ClearEdgeBit( 2, x + 1, y, z );
						}
						if ( edges & 0x1000 ) {
							ClearFaceBit( 2, x, y, z );
						}
						if ( edges & 0x2000 ) {
							ClearFaceBit( 2, x + 1, y, z );
						}
						if ( edges & 0x4000 ) {
							ClearEdgeBit( 2, x, y + 1, z );
						}
						if ( edges & 0x8000 ) {
							ClearFaceBit( 0, x, y + 1, z );
						}
						if ( edges & 0x10000 ) {
							ClearEdgeBit( 2, x + 1, y + 1, z );
						}
						if ( edges & 0x20000 ) {
							ClearCellBit( x, y, z + 1 );
						}
						if ( edges & 0x40000 ) {
							ClearEdgeBit( 0, x, y, z + 1 );
						}
						if ( edges & 0x80000 ) {
							ClearCellBit( x + 1, y, z + 1 );
						}
						if ( edges & 0x100000 ) {
							ClearEdgeBit( 1, x, y, z + 1 );
						}
						if ( edges & 0x200000 ) {
							ClearFaceBit( 1, x, y, z + 1 );
						}
						if ( edges & 0x400000 ) {
							ClearEdgeBit( 1, x + 1, y, z + 1 );
						}
						if ( edges & 0x800000 ) {
							ClearCellBit( x, y + 1, z + 1 );
						}
						if ( edges & 0x1000000 ) {
							ClearEdgeBit( 0, x, y + 1, z + 1 );
						}
						if ( edges & 0x2000000 ) {
							ClearCellBit( x + 1, y + 1, z + 1 );
						}
						edges = GetSurfaceCrossings( x, y, z );
					}
					// BUG: redundant: the edges of each neighbour are worked out and dropped
					if ( edges & 0x1 ) {
						GetSurfaceCrossings( x - 1, y - 1, z - 1 );
					}
					if ( edges & 0x2 ) {
						GetSurfaceCrossings( x, y - 1, z - 1 );
					}
					if ( edges & 0x4 ) {
						GetSurfaceCrossings( x + 1, y - 1, z - 1 );
					}
					if ( edges & 0x8 ) {
						GetSurfaceCrossings( x - 1, y, z - 1 );
					}
					if ( edges & 0x10 ) {
						GetSurfaceCrossings( x, y, z - 1 );
					}
					if ( edges & 0x20 ) {
						GetSurfaceCrossings( x + 1, y, z - 1 );
					}
					if ( edges & 0x40 ) {
						GetSurfaceCrossings( x - 1, y + 1, z - 1 );
					}
					if ( edges & 0x80 ) {
						GetSurfaceCrossings( x, y + 1, z - 1 );
					}
					if ( edges & 0x100 ) {
						GetSurfaceCrossings( x + 1, y + 1, z - 1 );
					}
					if ( edges & 0x200 ) {
						GetSurfaceCrossings( x - 1, y - 1, z );
					}
					if ( edges & 0x400 ) {
						GetSurfaceCrossings( x, y - 1, z );
					}
					if ( edges & 0x800 ) {
						GetSurfaceCrossings( x + 1, y - 1, z );
					}
					if ( edges & 0x1000 ) {
						GetSurfaceCrossings( x - 1, y, z );
					}
					if ( edges & 0x2000 ) {
						GetSurfaceCrossings( x + 1, y, z );
					}
					if ( edges & 0x4000 ) {
						GetSurfaceCrossings( x - 1, y + 1, z );
					}
					if ( edges & 0x8000 ) {
						GetSurfaceCrossings( x, y + 1, z );
					}
					if ( edges & 0x10000 ) {
						GetSurfaceCrossings( x + 1, y + 1, z );
					}
					if ( edges & 0x20000 ) {
						GetSurfaceCrossings( x - 1, y - 1, z + 1 );
					}
					if ( edges & 0x40000 ) {
						GetSurfaceCrossings( x, y - 1, z + 1 );
					}
					if ( edges & 0x80000 ) {
						GetSurfaceCrossings( x + 1, y - 1, z + 1 );
					}
					if ( edges & 0x100000 ) {
						GetSurfaceCrossings( x - 1, y, z + 1 );
					}
					if ( edges & 0x200000 ) {
						GetSurfaceCrossings( x, y, z + 1 );
					}
					if ( edges & 0x400000 ) {
						GetSurfaceCrossings( x + 1, y, z + 1 );
					}
					if ( edges & 0x800000 ) {
						GetSurfaceCrossings( x - 1, y + 1, z + 1 );
					}
					if ( edges & 0x1000000 ) {
						GetSurfaceCrossings( x, y + 1, z + 1 );
					}
					if ( edges & 0x2000000 ) {
						GetSurfaceCrossings( x + 1, y + 1, z + 1 );
					}
				}
			}
		}
	}
}

/*
================
NiBinaryVoxelData::GetSurfaceCrossings

The surface's crossings around the cell at x, y, z as a bit per edge,
from the bits of the cell and of its seven neighbours towards higher
x, y and z.
================
*/
// FUNCTION: STBC 0x004a9190
unsigned int NiBinaryVoxelData::GetSurfaceCrossings( unsigned short x, unsigned short y, unsigned short z ) {
	// MATCH-PENDING: R17, the bit tests' locals cellX, cellY and cellZ are shown only by the inline budget here (ten tests expanded, the other sixteen called)
	unsigned int edges = 0;
	if ( TestCellBit( x, y, z ) ) {
		edges = 0x161B;
	} else {
		if ( TestEdgeBit( 0, x, y, z ) ) {
			edges = 0x412;
		} else {
			if ( TestFaceBit( 0, x, y, z ) ) {
				edges = 0x400;
			}
			if ( TestFaceBit( 1, x, y, z ) ) {
				edges |= 0x10;
			}
		}
		if ( TestEdgeBit( 1, x, y, z ) ) {
			edges |= 0x1018;
		} else if ( TestFaceBit( 2, x, y, z ) ) {
			edges |= 0x1000;
		}
		if ( TestEdgeBit( 2, x, y, z ) ) {
			edges |= 0x1600;
		}
	}
	if ( TestCellBit( x + 1, y, z ) ) {
		edges |= 0x2824;
	} else {
		if ( TestEdgeBit( 1, x + 1, y, z ) ) {
			edges |= 0x2020;
		} else if ( TestFaceBit( 2, x + 1, y, z ) ) {
			edges |= 0x2000;
		}
		if ( TestEdgeBit( 2, x + 1, y, z ) ) {
			edges |= 0x2800;
		}
	}
	if ( TestCellBit( x, y + 1, z ) ) {
		edges |= 0xC0C0;
	} else {
		if ( TestEdgeBit( 0, x, y + 1, z ) ) {
			edges |= 0x8080;
		} else if ( TestFaceBit( 0, x, y + 1, z ) ) {
			edges |= 0x8000;
		}
		if ( TestEdgeBit( 2, x, y + 1, z ) ) {
			edges |= 0xC000;
		}
	}
	if ( TestCellBit( x + 1, y + 1, z ) ) {
		edges |= 0x10100;
	} else if ( TestEdgeBit( 2, x + 1, y + 1, z ) ) {
		edges |= 0x10000;
	}
	if ( TestCellBit( x, y, z + 1 ) ) {
		edges |= 0x360000;
	} else {
		if ( TestEdgeBit( 0, x, y, z + 1 ) ) {
			edges |= 0x240000;
		} else if ( TestFaceBit( 1, x, y, z + 1 ) ) {
			edges |= 0x200000;
		}
		if ( TestEdgeBit( 1, x, y, z + 1 ) ) {
			edges |= 0x100000;
		}
	}
	if ( TestCellBit( x + 1, y, z + 1 ) ) {
		edges |= 0x480000;
	} else if ( TestEdgeBit( 1, x + 1, y, z + 1 ) ) {
		edges |= 0x400000;
	}
	if ( TestCellBit( x, y + 1, z + 1 ) ) {
		edges |= 0x1800000;
	} else if ( TestEdgeBit( 0, x, y + 1, z + 1 ) ) {
		edges |= 0x1000000;
	}
	if ( TestCellBit( x + 1, y + 1, z + 1 ) ) {
		edges |= 0x2000000;
	}
	return edges;
}

/*
================
NiBinaryVoxelData::ConvertToOffsets
================
*/
// FUNCTION: STBC 0x004a98c0
void NiBinaryVoxelData::ConvertToOffsets() {
	int count = sizeZ;
	Slice *slice = slices;
	for ( int i = 0; i < count; i++ ) {
		sliceRefs[i].ConvertToOffsets( slice );
	}
	do {
		slice = slice->ConvertToOffsets( (Inside *)rows, (Boundary *)surfaceRows, nodes );
	} while ( (char *)slice < rows );
}

/*
================
NiBinaryVoxelData::ConvertToPointers
================
*/
// FUNCTION: STBC 0x004a9910
void NiBinaryVoxelData::ConvertToPointers() {
	int count = sizeZ;
	Slice *slice = slices;
	for ( int i = 0; i < count; i++ ) {
		sliceRefs[i].ConvertToPointers( slice );
	}
	do {
		slice = slice->ConvertToPointers( (Inside *)rows, (Boundary *)surfaceRows, nodes );
	} while ( (char *)slice < rows );
}

/*
================
NiBinaryVoxelData::VoxelIsInside

Whether the cell is inside the model.
================
*/
// FUNCTION: STBC 0x004a9960 ?VoxelIsInside@NiBinaryVoxelData@@QBE_NGGG@Z
bool NiBinaryVoxelData::VoxelIsInside( unsigned short x, unsigned short y, unsigned short z ) const {
	Slice *slice = sliceRefs[z].slice;
	if ( slice != NULL ) {
		return slice->IsInside( x, y );
	}
	return false;
}

/*
================
NiBinaryVoxelData::VoxelIsInside

The run of solid cells along x that holds the cell.
================
*/
// FUNCTION: STBC 0x004a9990 ?VoxelIsInside@NiBinaryVoxelData@@QBE_NGGGAAG0@Z
bool NiBinaryVoxelData::VoxelIsInside( unsigned short x, unsigned short y, unsigned short z, unsigned short &start, unsigned short &end ) const {
	Slice *slice = sliceRefs[z].slice;
	if ( slice != NULL ) {
		return slice->IsInside( x, y, start, end );
	}
	return false;
}

/*
================
NiBinaryVoxelData::VoxelIsBoundary

The data of the cell when it is on the model's surface.
================
*/
// FUNCTION: STBC 0x004a99d0 ?VoxelIsBoundary@NiBinaryVoxelData@@QBE_NGGGAAPBUVoxelPackedBsp@1@@Z
bool NiBinaryVoxelData::VoxelIsBoundary( unsigned short x, unsigned short y, unsigned short z, const VoxelPackedBsp *&cell ) const {
	Slice *slice = sliceRefs[z].slice;
	if ( slice != NULL ) {
		return slice->IsBoundary( x, y, cell );
	}
	return false;
}

/*
================
NiBinaryVoxelData::VoxelIsBoundary

The run of surface cells along x that holds the cell.
================
*/
// FUNCTION: STBC 0x004a9a00 ?VoxelIsBoundary@NiBinaryVoxelData@@QBE_NGGGAAG0AAPBUVoxelPackedBsp@1@@Z
bool NiBinaryVoxelData::VoxelIsBoundary( unsigned short x, unsigned short y, unsigned short z, unsigned short &start, unsigned short &end, const VoxelPackedBsp *&cell ) const {
	Slice *slice = sliceRefs[z].slice;
	if ( slice != NULL ) {
		return slice->IsBoundary( x, y, start, end, cell );
	}
	return false;
}

/*
================
NiBinaryVoxelData::CreateEdgeLines

A node with a star of lines in every cell: one line from the cell's
centre towards each neighbour whose bit GetSurfaceCrossings sets.
================
*/
// FUNCTION: STBC 0x004a9a40
// PARKED: register, one frame slot: every instruction and call is retail's; retail's emittance colour shares the slot of the 0x40 direction's offset (-0x6C), here the last direction's sum's, which reorders the 12-byte temporaries
NiNode *NiBinaryVoxelData::CreateEdgeLines() {
	NiNode *node = new NiNode;
	float reach = cellSize * 0.4f;
	for ( int z = 0; z < sizeZ; z++ ) {
		for ( int y = 0; y < sizeY; y++ ) {
			for ( int x = 0; x < sizeX; x++ ) {
				int edges = GetSurfaceCrossings( x, y, z );
				if ( edges <= 0 ) {
					continue;
				}
				int count = 0;
				float centreZ = ( z + 0.5f ) * cellSize + boundMin.z;
				float centreY = ( y + 0.5f ) * cellSize + boundMin.y;
				float centreX = ( x + 0.5f ) * cellSize + boundMin.x;
				NiPoint3 centre( centreX, centreY, centreZ );
				for ( int bit = 0; bit < EDGE_BITS; bit++ ) {
					if ( edges & ( 1 << bit ) ) {
						count++;
					}
				}
				NiPoint3 *vertices = new NiPoint3[count * 2];
				bool *flags = new bool[count * 2];
				int vertex = 0;
				if ( edges & 0x1 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, -reach, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x2 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, -reach, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x4 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, -reach, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x8 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, 0.0f, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x10 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, 0.0f, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x20 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, 0.0f, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x40 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, reach, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x80 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, reach, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x100 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, reach, -reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x200 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, -reach, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x400 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, -reach, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x800 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, -reach, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x1000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, 0.0f, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x2000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, 0.0f, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x4000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, reach, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x8000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, reach, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x10000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, reach, 0.0f );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x20000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, -reach, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x40000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, -reach, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x80000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, -reach, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x100000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, 0.0f, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x200000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, 0.0f, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x400000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, 0.0f, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x800000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( -reach, reach, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x1000000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( 0.0f, reach, reach );
					flags[vertex] = false;
					vertex++;
				}
				if ( edges & 0x2000000 ) {
					vertices[vertex] = centre;
					flags[vertex] = true;
					vertex++;
					vertices[vertex] = centre + NiPoint3( reach, reach, reach );
					flags[vertex] = false;
					vertex++;
				}
				node->AttachChild( new NiLines( count * 2, vertices, NULL, NULL, flags ), false );
			}
		}
	}

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor( 1.0f, 1.0f, 1.0f ) );
	node->AttachProperty( material );
	NiVertexColorProperty *vertexColors = new NiVertexColorProperty;
	vertexColors->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	vertexColors->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	node->AttachProperty( vertexColors );
	return node;
}

/*
================
NiBinaryVoxelData::GetInsideVisualRep

A node with the boxes of every row of solid cells.
================
*/
// FUNCTION: STBC 0x004aa7f0
NiAVObject *NiBinaryVoxelData::GetInsideVisualRep() const {
	// the rows drawn so far (DamageTool.exe's function static iDebugNumLines)
	// DATA: STBC 0x983978 _?debugNumLines@?1??GetInsideVisualRep@NiBinaryVoxelData@@QBEPAVNiAVObject@@XZ@4HA
	static int debugNumLines;
	NiNode *node = new NiNode;
	for ( int z = 0; z < sizeZ; z++ ) {
		Slice *slice = sliceRefs[z].slice;
		if ( slice != NULL ) {
			Slice::Range *spans = slice->spans;
			unsigned short runs = slice->GetSolidCount();
			for ( int run = 0; run < runs; run++ ) {
				Slice::Range *span = &spans[run];
				Slice::InsideEntry *rows = sliceRefs[z].slice->GetRows();
				for ( unsigned short y = span->start; y < span->end; y++ ) {
					float size = cellSize;
					NiPoint3 origin = boundMin + NiPoint3( 0.0f, y * cellSize, z * size );
					node->AttachChild( rows[y - span->start + span->firstRow].row->GetVisualRep( origin, size ), false );
					debugNumLines++;
				}
			}
		}
	}

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor( 0.0f, 0.0f, 0.0f ) );
	material->SetDiffuseColor( NiColor( 0.0f, 0.0f, 0.0f ) );
	node->AttachProperty( material );
	return node;
}

/*
================
NiBinaryVoxelData::GetBoundaryVisualRep

A node with a line along every run of surface cells.
================
*/
// FUNCTION: STBC 0x004aa9f0
NiAVObject *NiBinaryVoxelData::GetBoundaryVisualRep() const {
	// the rows drawn so far (DamageTool.exe's function static iDebugNumLines)
	// DATA: STBC 0x98397c _?debugNumLines@?1??GetBoundaryVisualRep@NiBinaryVoxelData@@QBEPAVNiAVObject@@XZ@4HA
	static int debugNumLines;
	NiNode *node = new NiNode;
	for ( int z = 0; z < sizeZ; z++ ) {
		Slice *slice = sliceRefs[z].slice;
		if ( slice != NULL ) {
			unsigned short runs = slice->GetSurfaceCount();
			const Slice::Range *spans = slice->GetSurfaceSpans();
			for ( int run = 0; run < runs; run++ ) {
				const Slice::Range *span = &spans[run];
				Slice::BoundaryEntry *rows = sliceRefs[z].slice->GetSurfaceRows();
				for ( unsigned short y = span->start; y < span->end; y++ ) {
					NiPoint3 origin = boundMin + NiPoint3( 0.0f, y * cellSize, z * cellSize );
					node->AttachChild( rows[span->firstRow - span->start + y].row->GetVisualRep( origin, cellSize ), false );
					debugNumLines++;
				}
			}
		}
	}
	return node;
}

/*
================
NiBinaryVoxelData::GetVoxelGridVisualRep

The lines of the grid along each axis, nearly transparent.
================
*/
// FUNCTION: STBC 0x004aabe0
NiAVObject *NiBinaryVoxelData::GetVoxelGridVisualRep() const {
	int linesYZ = ( sizeY + 1 ) * ( sizeZ + 1 );
	int linesXZ = ( sizeX + 1 ) * ( sizeZ + 1 );
	int linesXY = ( sizeX + 1 ) * ( sizeY + 1 );
	int count = linesXY + linesXZ + linesYZ;
	NiPoint3 *vertices = new NiPoint3[count * 2];
	bool *flags = new bool[count * 2];
	NiColorA *colors = new NiColorA[count * 2];
	int vertex = 0;
	int i;
	int j;

	float length = boundMax.x - boundMin.x;
	for ( i = 0; i <= sizeY; i++ ) {
		for ( j = 0; j <= sizeZ; j++ ) {
			vertices[vertex] = boundMin + NiPoint3( 0.0f, i * cellSize, j * cellSize );
			vertices[vertex + 1] = vertices[vertex];
			vertices[vertex + 1].x += length;
			vertex += 2;
		}
	}
	length = boundMax.y - boundMin.y;
	for ( i = 0; i <= sizeX; i++ ) {
		for ( j = 0; j <= sizeZ; j++ ) {
			vertices[vertex] = boundMin + NiPoint3( i * cellSize, 0.0f, j * cellSize );
			vertices[vertex + 1] = vertices[vertex];
			vertices[vertex + 1].y += length;
			vertex += 2;
		}
	}
	length = boundMax.z - boundMin.z;
	for ( i = 0; i <= sizeX; i++ ) {
		for ( j = 0; j <= sizeY; j++ ) {
			vertices[vertex] = boundMin + NiPoint3( i * cellSize, j * cellSize, 0.0f );
			vertices[vertex + 1] = vertices[vertex];
			vertices[vertex + 1].z += length;
			vertex += 2;
		}
	}

	for ( i = 0; i < count; i++ ) {
		flags[i * 2] = true;
		flags[i * 2 + 1] = false;
		colors[i * 2] = NiColorA( 1.0f, 1.0f, 1.0f, 0.1f );
		colors[i * 2 + 1] = NiColorA( 1.0f, 1.0f, 1.0f, 0.1f );
	}

	NiLines *lines = new NiLines( count * 2, vertices, colors, NULL, flags );
	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	lines->AttachProperty( alpha );
	lines->UpdateProperties();
	return lines;
}

/*
================
NiBinaryVoxelData::Unpack
================
*/
// FUNCTION: STBC 0x004aafc0
VoxelBsp *NiBinaryVoxelData::Unpack( const VoxelPackedBsp *cell ) {
	static VoxelBsp tree;
	tree.nodes = nodes;
	tree.planes = planes;
	tree.root = cell - nodes;
	return &tree;
}

/*
===============================================================================

	The block's rows and slices

===============================================================================
*/

/*
================
NiBinaryVoxelData::Inside::IsInside
================
*/
// FUNCTION: STBC 0x004ab000 ?IsInside@Inside@NiBinaryVoxelData@@QBE_NGAAG0@Z
bool NiBinaryVoxelData::Inside::IsInside( unsigned short x, unsigned short &start, unsigned short &end ) const {
	int high = count - 1;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		if ( x >= spans[middle].start ) {
			if ( x < spans[middle].end ) {
				start = spans[middle].start;
				end = spans[middle].end;
				return true;
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Inside::IsInside
================
*/
// FUNCTION: STBC 0x004ab060 ?IsInside@Inside@NiBinaryVoxelData@@QBE_NG@Z
bool NiBinaryVoxelData::Inside::IsInside( unsigned short x ) const {
	int high = count - 1;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		if ( x >= spans[middle].start ) {
			if ( x < spans[middle].end ) {
				return true;
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Boundary::IsInside

The cell's data is filled in only when cell is not NULL on entry.
================
*/
// FUNCTION: STBC 0x004ab0b0 ?IsInside@Boundary@NiBinaryVoxelData@@QBE_NGAAG0AAPBUVoxelPackedBsp@2@@Z
bool NiBinaryVoxelData::Boundary::IsInside( unsigned short x, unsigned short &start, unsigned short &end, const VoxelPackedBsp *&cell ) const {
	int high = count - 1;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		if ( x >= spans[middle].start ) {
			if ( x < spans[middle].end ) {
				start = spans[middle].start;
				end = spans[middle].end;
				if ( cell != NULL ) {
					cell = &spans[middle].cells[x - spans[middle].start];
				}
				return true;
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Boundary::IsInside
================
*/
// FUNCTION: STBC 0x004ab130 ?IsInside@Boundary@NiBinaryVoxelData@@QBE_NGAAPBUVoxelPackedBsp@2@@Z
bool NiBinaryVoxelData::Boundary::IsInside( unsigned short x, const VoxelPackedBsp *&cell ) const {
	int high = count - 1;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		if ( x >= spans[middle].start ) {
			if ( x < spans[middle].end ) {
				cell = &spans[middle].cells[x - spans[middle].start];
				return true;
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Boundary::ConvertToPointers
================
*/
// FUNCTION: STBC 0x004ab190
void NiBinaryVoxelData::Boundary::ConvertToPointers( const VoxelPackedBsp *nodes ) {
	for ( int i = 0; i < count; i++ ) {
		spans[i].cells = nodes + (int)spans[i].cells;
	}
}

/*
================
NiBinaryVoxelData::Boundary::ConvertToOffsets
================
*/
// FUNCTION: STBC 0x004ab1c0
void NiBinaryVoxelData::Boundary::ConvertToOffsets( const VoxelPackedBsp *nodes ) {
	for ( int i = 0; i < count; i++ ) {
		spans[i].cells = (const VoxelPackedBsp *)( spans[i].cells - nodes );
	}
}

/*
================
NiBinaryVoxelData::Inside::GetVisualRep

The edges of a box around each run of the row. The row starts at origin
and its cells are size wide.
================
*/
// FUNCTION: STBC 0x004ab200
NiAVObject *NiBinaryVoxelData::Inside::GetVisualRep( const NiPoint3 &origin, float size ) const {
	NiPoint3 *vertices = new NiPoint3[count * SOLID_SPAN_VERTICES];
	bool *flags = new bool[count * SOLID_SPAN_VERTICES];
	int i;
	for ( i = 0; i < count; i++ ) {
		const unsigned short &start = spans[i].start;
		const unsigned short &end = spans[i].end;
		NiPoint3 *corner = &vertices[i * SOLID_SPAN_VERTICES];

		// the four edges along the row
		corner[0] = origin;
		corner[0].x += start * size;
		corner[1] = origin;
		corner[1].x += end * size;
		corner[2] = NiPoint3( origin.x, origin.y + size, origin.z );
		corner[2].x += start * size;
		corner[3] = NiPoint3( origin.x, origin.y + size, origin.z );
		corner[3].x += end * size;
		corner[4] = NiPoint3( origin.x, origin.y, origin.z + size );
		corner[4].x += start * size;
		corner[5] = NiPoint3( origin.x, origin.y, origin.z + size );
		corner[5].x += end * size;
		corner[6] = NiPoint3( origin.x, origin.y + size, origin.z + size );
		corner[6].x += start * size;
		corner[7] = NiPoint3( origin.x, origin.y + size, origin.z + size );
		corner[7].x += end * size;

		// the square at each end
		corner[8] = origin + NiPoint3( start * size, 0.0f, 0.0f );
		corner[9] = origin + NiPoint3( start * size, size, 0.0f );
		corner[10] = origin + NiPoint3( start * size, size, size );
		corner[11] = origin + NiPoint3( start * size, 0.0f, size );
		corner[12] = origin + NiPoint3( end * size, 0.0f, 0.0f );
		corner[13] = origin + NiPoint3( end * size, size, 0.0f );
		corner[14] = origin + NiPoint3( end * size, size, size );
		corner[15] = origin + NiPoint3( end * size, 0.0f, size );
	}
	for ( i = 0; i < count; i++ ) {
		bool *connect = &flags[i * SOLID_SPAN_VERTICES];
		connect[0] = true;
		connect[1] = false;
		connect[2] = true;
		connect[3] = false;
		connect[4] = true;
		connect[5] = false;
		connect[6] = true;
		connect[7] = false;
		connect[8] = true;
		connect[9] = true;
		connect[10] = true;
		connect[11] = false;
		connect[12] = true;
		connect[13] = true;
		connect[14] = true;
		connect[15] = false;
	}
	return new NiLines( count * SOLID_SPAN_VERTICES, vertices, NULL, NULL, flags );
}

/*
================
NiBinaryVoxelData::Boundary::GetVisualRep

A line along each run of the row.
================
*/
// FUNCTION: STBC 0x004ab690
NiAVObject *NiBinaryVoxelData::Boundary::GetVisualRep( const NiPoint3 &origin, float size ) const {
	NiPoint3 *vertices = new NiPoint3[count * 2];
	bool *flags = new bool[count * 2];
	int i;
	for ( i = 0; i < count; i++ ) {
		vertices[i * 2] = origin;
		vertices[i * 2].x += spans[i].start * size;
		vertices[i * 2 + 1] = origin;
		vertices[i * 2 + 1].x += spans[i].end * size;
	}
	for ( i = 0; i < count; i++ ) {
		flags[i * 2] = true;
		flags[i * 2 + 1] = false;
	}
	return new NiLines( count * 2, vertices, NULL, NULL, flags );
}

/*
================
NiBinaryVoxelData::Slice::IsInside
================
*/
// FUNCTION: STBC 0x004ab7c0 ?IsInside@Slice@NiBinaryVoxelData@@QBE_NGGAAG0@Z
bool NiBinaryVoxelData::Slice::IsInside( unsigned short x, unsigned short y, unsigned short &start, unsigned short &end ) const {
	int high = GetSolidCount() - 1;
	const Slice::Range *solidSpans = spans;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		const Slice::Range *span = &solidSpans[middle];
		unsigned short first = span->start;
		if ( y >= first ) {
			if ( y < span->end ) {
				return GetRows()[solidSpans[middle].firstRow - first + y].row->IsInside( x, start, end );
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Slice::IsInside
================
*/
// FUNCTION: STBC 0x004ab870 ?IsInside@Slice@NiBinaryVoxelData@@QBE_NGG@Z
bool NiBinaryVoxelData::Slice::IsInside( unsigned short x, unsigned short y ) const {
	int high = GetSolidCount() - 1;
	const Slice::Range *solidSpans = spans;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		const Slice::Range *span = &solidSpans[middle];
		unsigned short first = span->start;
		if ( y >= first ) {
			if ( y < span->end ) {
				return GetRows()[solidSpans[middle].firstRow - first + y].row->IsInside( x );
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Slice::IsBoundary

The entry is held by reference: retail computes the address of the row's
entry before pushing the arguments and reads the row after them.
================
*/
// FUNCTION: STBC 0x004ab910 ?IsBoundary@Slice@NiBinaryVoxelData@@QBE_NGGAAG0AAPBUVoxelPackedBsp@2@@Z
bool NiBinaryVoxelData::Slice::IsBoundary( unsigned short x, unsigned short y, unsigned short &start, unsigned short &end, const VoxelPackedBsp *&cell ) const {
	int high = GetSurfaceCount() - 1;
	const Slice::Range *surfaceSpans = GetSurfaceSpans();
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		const Slice::Range *span = &surfaceSpans[middle];
		unsigned short first = span->start;
		if ( y >= first ) {
			if ( y < span->end ) {
				// MATCH-PENDING: R17, the row's entry is held in a reference (`const BoundaryEntry &entry`, DamageTool.exe's entry type; the plain GetSurfaceRows()[...].row-> form gives 57.5, a pointer to the entry is identical) and GetRowCount / GetNumBoundaryEntries hold the runs' base in a local `runs`; DamageTool's out-of-line GetNumBoundaryEntries shows the last run's index cut to an unsigned short and the base as values of their own, not the base's form (as the earlier invented GetEndRow( runs, index ) helper, byte-identical): the reference and the base's spelling rest on the bytes alone
				const BoundaryEntry &entry = GetSurfaceRows()[surfaceSpans[middle].firstRow - first + y];
				return entry.row->IsInside( x, start, end, cell );
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Slice::IsBoundary

The entry is held by reference: retail computes the address of the row's
entry before pushing the arguments and reads the row after them.
================
*/
// FUNCTION: STBC 0x004aba20 ?IsBoundary@Slice@NiBinaryVoxelData@@QBE_NGGAAPBUVoxelPackedBsp@2@@Z
bool NiBinaryVoxelData::Slice::IsBoundary( unsigned short x, unsigned short y, const VoxelPackedBsp *&cell ) const {
	int high = GetSurfaceCount() - 1;
	const Slice::Range *surfaceSpans = GetSurfaceSpans();
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		const Slice::Range *span = &surfaceSpans[middle];
		unsigned short first = span->start;
		if ( y >= first ) {
			if ( y < span->end ) {
				// MATCH-PENDING: R17, the row's entry is held in a reference (`const BoundaryEntry &entry`, DamageTool.exe's entry type; the plain GetSurfaceRows()[...].row-> form gives 57.5, a pointer to the entry is identical) and GetRowCount / GetNumBoundaryEntries hold the runs' base in a local `runs`; DamageTool's out-of-line GetNumBoundaryEntries shows the last run's index cut to an unsigned short and the base as values of their own, not the base's form (as the earlier invented GetEndRow( runs, index ) helper, byte-identical): the reference and the base's spelling rest on the bytes alone
				const BoundaryEntry &entry = GetSurfaceRows()[surfaceSpans[middle].firstRow - first + y];
				return entry.row->IsInside( x, cell );
			}
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return false;
}

/*
================
NiBinaryVoxelData::Slice::ConvertToPointers
================
*/
// FUNCTION: STBC 0x004abb20
NiBinaryVoxelData::Slice *NiBinaryVoxelData::Slice::ConvertToPointers( Inside *rows, Boundary *surfaceRows, VoxelPackedBsp *nodes ) {
	InsideEntry *solid = GetRows();
	unsigned short count = GetRowCount();
	for ( int i = 0; i < count; i++ ) {
		solid[i].row = (Inside *)( (char *)rows + solid[i].offset );
	}
	BoundaryEntry *surface = GetSurfaceRows();
	count = GetNumBoundaryEntries();
	for ( i = 0; i < count; i++ ) {
		surface[i].row = (Boundary *)( (char *)surfaceRows + surface[i].offset );
		surface[i].row->ConvertToPointers( nodes );
	}
	// MATCH-PENDING: R17, GetRows()'s body is written out here: only the registers of the two counts' sum show it (the call gives the sum in the other one)
	return (Slice *)( (InsideEntry *)&spans[GetSolidCount() + GetSurfaceCount()] + GetRowCount() + GetNumBoundaryEntries() );
}

/*
================
NiBinaryVoxelData::Slice::ConvertToOffsets
================
*/
// FUNCTION: STBC 0x004abcb0
NiBinaryVoxelData::Slice *NiBinaryVoxelData::Slice::ConvertToOffsets( Inside *rows, Boundary *surfaceRows, VoxelPackedBsp *nodes ) {
	InsideEntry *solid = GetRows();
	unsigned short count = GetRowCount();
	for ( int i = 0; i < count; i++ ) {
		solid[i].offset = (char *)solid[i].row - (char *)rows;
	}
	BoundaryEntry *surface = GetSurfaceRows();
	count = GetNumBoundaryEntries();
	for ( i = 0; i < count; i++ ) {
		surface[i].row->ConvertToOffsets( nodes );
		surface[i].offset = (char *)surface[i].row - (char *)surfaceRows;
	}
	// MATCH-PENDING: R17, GetRows()'s body is written out here: only the registers of the two counts' sum show it (the call gives the sum in the other one)
	return (Slice *)( (InsideEntry *)&spans[GetSolidCount() + GetSurfaceCount()] + GetRowCount() + GetNumBoundaryEntries() );
}

/*
================
NiBinaryVoxelData::Dim3::ConvertToPointers
================
*/
// FUNCTION: STBC 0x004abe40
void NiBinaryVoxelData::Dim3::ConvertToPointers( Slice *slices ) {
	if ( (int)slice == -1 ) {
		slice = NULL;
	} else {
		slice = (Slice *)( (char *)slices + (int)slice );
	}
}

/*
================
NiBinaryVoxelData::Dim3::ConvertToOffsets
================
*/
// FUNCTION: STBC 0x004abe80
void NiBinaryVoxelData::Dim3::ConvertToOffsets( Slice *slices ) {
	if ( slice == NULL ) {
		slice = (Slice *)-1;
	} else {
		slice = (Slice *)( (char *)slice - (char *)slices );
	}
}

/*
===============================================================================

	NiBinaryVoxelExtraData

===============================================================================
*/

// DATA: STBC 0x983910 ?rtti@NiBinaryVoxelExtraData@@2VNiRTTI@@B
const NiRTTI NiBinaryVoxelExtraData::rtti( "NiBinaryVoxelExtraData", &NiExtraData::rtti );

/*
================
NiBinaryVoxelExtraData::CreateClone
================
*/
// FUNCTION: STBC 0x004abf30
NiObject *NiBinaryVoxelExtraData::CreateClone() {
	NiBinaryVoxelExtraData *clone = new NiBinaryVoxelExtraData;
	CopyMembers( clone );
	return clone;
}

/*
================
NiBinaryVoxelExtraData::CopyMembers

The clone shares the voxel data.
================
*/
// FUNCTION: STBC 0x004abfb0
void NiBinaryVoxelExtraData::CopyMembers( NiBinaryVoxelExtraData *dest ) {
	NiExtraData::CopyMembers( dest );
	dest->voxelData = voxelData;
}

/*
================
NiBinaryVoxelExtraData::RegisterLoader
================
*/
// FUNCTION: STBC 0x004ac000 ?RegisterLoader@NiBinaryVoxelExtraData@@SAHXZ
NiImplementRegister( NiBinaryVoxelExtraData )

/*
================
NiBinaryVoxelExtraData::CreateFromStream

Creates the block and loads it.
================
*/
// FUNCTION: STBC 0x004ac150
void NiBinaryVoxelExtraData::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBinaryVoxelExtraData *data = new NiBinaryVoxelExtraData;
	stream.SetLoadRecord( new NiBinaryVoxelExtraDataLoadRecord );
	data->LoadBinary( stream );
	object = data;
}

/*
================
NiBinaryVoxelExtraData::LoadBinary
================
*/
// FUNCTION: STBC 0x004ac200
void NiBinaryVoxelExtraData::LoadBinary( NiStream &stream ) {
	NiExtraData::LoadBinary( stream );
	NiBinaryVoxelExtraDataLoadRecord *record = (NiBinaryVoxelExtraDataLoadRecord *)stream.GetLoadRecord();
	NiStreamLoadBinary( stream, record->voxelDataLinkID );
}

/*
================
VoxelBsp::ClipedPoly::ClipedPoly
================
*/
// FUNCTION: STBC 0x004ac220
VoxelBsp::ClipedPoly::ClipedPoly( int capacity_ ) {
	count = 0;
	capacity = capacity_;
	vertices = new NiPoint3[capacity_];
}

/*
================
NiBinaryVoxelExtraData::LinkObject
================
*/
// FUNCTION: STBC 0x004ac260
void NiBinaryVoxelExtraData::LinkObject( NiStream &stream ) {
	NiExtraData::LinkObject( stream );
	NiBinaryVoxelExtraDataLoadRecord *record = (NiBinaryVoxelExtraDataLoadRecord *)stream.GetLoadRecord();
	if ( record->voxelDataLinkID ) {
		voxelData = (NiBinaryVoxelData *)stream.GetObjectFromLinkID( record->voxelDataLinkID );
	}
}

/*
================
NiBinaryVoxelExtraData::RegisterStreamables
================
*/
// FUNCTION: STBC 0x004ac2b0
bool NiBinaryVoxelExtraData::RegisterStreamables( NiStream &stream ) {
	if ( !NiExtraData::RegisterStreamables( stream ) ) {
		return false;
	}
	if ( voxelData && !voxelData->RegisterStreamables( stream ) ) {
		return false;
	}
	return true;
}

/*
================
NiBinaryVoxelExtraData::SaveBinary
================
*/
// FUNCTION: STBC 0x004ac2f0
void NiBinaryVoxelExtraData::SaveBinary( NiStream &stream ) {
	NiExtraData::SaveBinary( stream );
	stream.SaveLinkID( voxelData );
}

/*
================
NiBinaryVoxelExtraData::IsEqual

Equal when both blocks share the same voxel data.
================
*/
// FUNCTION: STBC 0x004ac320
bool NiBinaryVoxelExtraData::IsEqual( NiObject *object ) {
	if ( !object ) {
		return false;
	}
	return ( (NiBinaryVoxelExtraData *)object )->voxelData == voxelData;
}
