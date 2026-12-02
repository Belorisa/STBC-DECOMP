// NiBezierMesh.cpp -- nodes of Bezier patches sharing control vertices

#include "NiRTLib.h"
#include <assert.h>
#include "NiStream.h"
#include "NiBezierMesh.h"
#include "NiBezierPatch.h"
#include "NiBezierSkinController.h"
#include "NiBezierTriangle2.h"
#include "NiBezierTriangle3.h"
#include "NiBezierTriangle4.h"
#include "NiBezierRectangle2.h"
#include "NiBezierRectangle3.h"
#include "NiBezierCylinder.h"
#include "NiColor.h"
#include "NiPick.h"
#include "NiPoint2.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00832000 _$E185
// FUNCTION: STBC 0x00831e70 _$E17
// FUNCTION: STBC 0x00831e90 _$E15
// FUNCTION: STBC 0x00831ea0 _$E23
// FUNCTION: STBC 0x00831ec0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0082e080 _$E167
// FUNCTION: STBC 0x0082e0a0 _$E164
// FUNCTION: STBC 0x00831f10 _$E37
// FUNCTION: STBC 0x00831f20 _$E41
// FUNCTION: STBC 0x00831f50 _$E45
// FUNCTION: STBC 0x00831fa0 _$E49
// FUNCTION: STBC 0x00831fb0 _$E53
// FUNCTION: STBC 0x00831ff0 _$E75
// FUNCTION: STBC 0x00832020 _$E80
// FUNCTION: STBC 0x00832030 _$E84
// FUNCTION: STBC 0x00832040 _$E96
// FUNCTION: STBC 0x00832050 _$E100
// FUNCTION: STBC 0x00832060 _$E104
// FUNCTION: STBC 0x00832070 _$E108
// FUNCTION: STBC 0x00832080 _$E113
// FUNCTION: STBC 0x008320c0 _$E117
// FUNCTION: STBC 0x008320d0 _$E121
// FUNCTION: STBC 0x008320e0 _$E125
// FUNCTION: STBC 0x008320f0 _$E131
// FUNCTION: STBC 0x00832100 _$E135
// FUNCTION: STBC 0x00832110 _$E139
// FUNCTION: STBC 0x00832120 _$E143
// FUNCTION: STBC 0x00832130 _$E149
// FUNCTION: STBC 0x00832140 _$E153
// FUNCTION: STBC 0x00832150 _$E157
// FUNCTION: STBC 0x00832160 _$E161

// DATA: STBC 0x9B2F28 ?rtti@NiBezierMesh@@2VNiRTTI@@B
const NiRTTI NiBezierMesh::rtti( "NiBezierMesh", &NiNode::rtti );

/*
================
NiBezierMesh::RegisterLoader
================
*/
// FUNCTION: STBC 0x82E0C0 ?RegisterLoader@NiBezierMesh@@SAHXZ
NiImplementRegister( NiBezierMesh )

/*
================
NiBezierMesh::SetComputeNormals
================
*/
inline void NiBezierMesh::SetComputeNormals( bool computeNormals ) {
	if ( computeNormals ) {
		flags |= COMPUTE_NORMALS_MASK;
	} else {
		flags &= ~COMPUTE_NORMALS_MASK;
	}
}

/*
================
NiBezierMesh::SetAdaptive

Hands the setting to every patch child as the patch's flag 0x10 when it
changes.
================
*/
inline void NiBezierMesh::SetAdaptive( bool adaptive ) {
	if ( adaptive != ( ( flags & ADAPTIVE_MASK ) != 0 ) ) {
		for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
			NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
			if ( patch ) {
				patch->SetAdaptive( adaptive );
			}
		}
		SetField( adaptive, ADAPTIVE_BITS, ADAPTIVE_POS );
	}
}

/*
================
NiBezierMesh::NiBezierMesh

A mesh on the given control vertex arrays, which it takes.
================
*/
// FUNCTION: STBC 0x82E210 ??0NiBezierMesh@@QAE@GPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_N@Z
NiBezierMesh::NiBezierMesh( unsigned short vertexCount_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals ) {
	vertexCount = vertexCount_;
	edgeCount = 0;
	maxTrianglePatchSides = 0;
	ctrlPoint = vertices_;
	ctrlTexture = textures_;
	if ( textures_ ) {
		textureSets = 1;
	} else {
		textureSets = 0;
	}
	ctrlColor = colors_;
	SetComputeNormals( computeNormals );
	SetAdaptive( false );
	level = 0;
	maxLevel = 0xFF;
}

/*
================
NiBezierMesh::NiBezierMesh
================
*/
// FUNCTION: STBC 0x82E3B0 ??0NiBezierMesh@@QAE@XZ
NiBezierMesh::NiBezierMesh() {
	vertexCount = 0;
	edgeCount = 0;
	maxTrianglePatchSides = 0;
	ctrlPoint = 0;
	ctrlTexture = 0;
	textureSets = 0;
	ctrlColor = 0;
	SetComputeNormals( false );
	SetAdaptive( false );
	level = 0;
	maxLevel = 0;
}

/*
================
NiBezierMesh::~NiBezierMesh

The mesh owns the edge array and the control vertex arrays.
================
*/
// FUNCTION: STBC 0x82E530
NiBezierMesh::~NiBezierMesh() {
	delete maxTrianglePatchSides;
	delete [] ctrlPoint;
	delete [] ctrlTexture;
	delete [] ctrlColor;
}

/*
================
NiBezierMesh::AddTriangle
================
*/
// FUNCTION: STBC 0x82E5C0
void NiBezierMesh::AddTriangle( unsigned short degree, unsigned short *indices ) {
	NiBezierTriangle *patch;
	switch ( degree ) {
	case 2:
		patch = new NiBezierTriangle2( indices, ctrlPoint, ctrlTexture, ctrlColor, GetComputeNormals(), vertexCount );
		if ( maxLevel > patch->GetMaxLevel() ) {
			maxLevel = patch->GetMaxLevel();
		}
		AttachChild( patch, false );
		break;
	case 3:
		patch = new NiBezierTriangle3( indices, ctrlPoint, ctrlTexture, ctrlColor, GetComputeNormals(), vertexCount );
		if ( maxLevel > patch->GetMaxLevel() ) {
			maxLevel = patch->GetMaxLevel();
		}
		AttachChild( patch, false );
		break;
	case 4:
		patch = new NiBezierTriangle4( indices, ctrlPoint, ctrlTexture, ctrlColor, GetComputeNormals(), vertexCount );
		if ( maxLevel > patch->GetMaxLevel() ) {
			maxLevel = patch->GetMaxLevel();
		}
		AttachChild( patch, false );
		break;
	default:
		assert( 0 );
		break;
	}
}

/*
================
NiBezierMesh::AddQuarticTriangle
================
*/
// FUNCTION: STBC 0x82E770
void NiBezierMesh::AddQuarticTriangle( unsigned short degree, unsigned short *points ) {
	if ( edgeCount == 0 ) {
		maxTrianglePatchSides = new NiTSimpleArray<unsigned short>( 12, 2 );
	}

	assert( degree == 3 );

	unsigned short *indices = new unsigned short[15];
	bool found[3] = { false, false, false };
	indices[0] = points[0];
	indices[4] = points[3];
	indices[6] = points[5];
	indices[7] = points[6];
	indices[10] = points[9];
	indices[14] = points[11];
	for ( unsigned short i = 0; i < edgeCount * 4; i += 4 ) {
		if ( found[0] && found[1] && found[2] ) {
			break;
		}
		unsigned short edge0 = maxTrianglePatchSides->GetAt( i );
		unsigned short edge1 = maxTrianglePatchSides->GetAt( i + 1 );
		unsigned short edge2 = maxTrianglePatchSides->GetAt( i + 2 );
		unsigned short edge3 = maxTrianglePatchSides->GetAt( i + 3 );
		if ( !found[0] ) {
			if ( points[0] == edge0 && points[1] == edge1 && points[2] == edge2 && points[3] == edge3 ) {
				unsigned short first = i * 3 / 4 + vertexCount;
				indices[1] = first;
				indices[2] = first + 1;
				indices[3] = first + 2;
				found[0] = true;
			} else if ( points[3] == edge0 && points[2] == edge1 && points[1] == edge2 && points[0] == edge3 ) {
				unsigned short first = i * 3 / 4 + vertexCount;
				indices[3] = first;
				indices[2] = first + 1;
				indices[1] = first + 2;
				found[0] = true;
			}
		}
		if ( !found[1] ) {
			if ( points[0] == edge0 && points[4] == edge1 && points[8] == edge2 && points[11] == edge3 ) {
				unsigned short first = i * 3 / 4 + vertexCount;
				indices[5] = first;
				indices[9] = first + 1;
				indices[12] = first + 2;
				found[1] = true;
			} else if ( points[11] == edge0 && points[8] == edge1 && points[4] == edge2 && points[0] == edge3 ) {
				unsigned short first = i * 3 / 4 + vertexCount;
				indices[12] = first;
				indices[9] = first + 1;
				indices[5] = first + 2;
				found[1] = true;
			}
		}
		if ( !found[2] ) {
			if ( points[3] == edge0 && points[7] == edge1 && points[10] == edge2 && points[11] == edge3 ) {
				unsigned short first = i * 3 / 4 + vertexCount;
				indices[8] = first;
				indices[11] = first + 1;
				indices[13] = first + 2;
				found[2] = true;
			} else if ( points[11] == edge0 && points[10] == edge1 && points[7] == edge2 && points[3] == edge3 ) {
				unsigned short first = i * 3 / 4 + vertexCount;
				indices[13] = first;
				indices[11] = first + 1;
				indices[8] = first + 2;
				found[2] = true;
			}
		}
	}

	if ( !found[0] ) {
		unsigned short first = maxTrianglePatchSides->GetSize() * 3 / 4 + vertexCount;
		indices[1] = first;
		indices[2] = first + 1;
		indices[3] = first + 2;
		maxTrianglePatchSides->Add( points[0] );
		maxTrianglePatchSides->Add( points[1] );
		maxTrianglePatchSides->Add( points[2] );
		maxTrianglePatchSides->Add( points[3] );
		edgeCount++;
	}
	if ( !found[1] ) {
		unsigned short first = maxTrianglePatchSides->GetSize() * 3 / 4 + vertexCount;
		indices[5] = first;
		indices[9] = first + 1;
		indices[12] = first + 2;
		maxTrianglePatchSides->Add( points[0] );
		maxTrianglePatchSides->Add( points[4] );
		maxTrianglePatchSides->Add( points[8] );
		maxTrianglePatchSides->Add( points[11] );
		edgeCount++;
	}
	if ( !found[2] ) {
		unsigned short first = maxTrianglePatchSides->GetSize() * 3 / 4 + vertexCount;
		indices[8] = first;
		indices[11] = first + 1;
		indices[13] = first + 2;
		maxTrianglePatchSides->Add( points[3] );
		maxTrianglePatchSides->Add( points[7] );
		maxTrianglePatchSides->Add( points[10] );
		maxTrianglePatchSides->Add( points[11] );
		edgeCount++;
	}
	delete [] points;

	NiBezierTriangle4 *patch = new NiBezierTriangle4( indices, ctrlPoint, ctrlTexture, ctrlColor, GetComputeNormals(), vertexCount );
	if ( maxLevel > patch->GetMaxLevel() ) {
		maxLevel = patch->GetMaxLevel();
	}
	AttachChild( patch, false );
}

/*
================
NiBezierMesh::AddRectangle
================
*/
// FUNCTION: STBC 0x82F2B0
void NiBezierMesh::AddRectangle( unsigned short degree, unsigned short *indices ) {
	NiBezierRectangle *patch;
	switch ( degree ) {
	case 2:
		patch = new NiBezierRectangle2( indices, ctrlPoint, ctrlTexture, ctrlColor, GetComputeNormals(), vertexCount );
		if ( maxLevel > patch->GetMaxLevel() ) {
			maxLevel = patch->GetMaxLevel();
		}
		AttachChild( patch, false );
		break;
	case 3:
		patch = new NiBezierRectangle3( indices, ctrlPoint, ctrlTexture, ctrlColor, GetComputeNormals(), vertexCount );
		if ( maxLevel > patch->GetMaxLevel() ) {
			maxLevel = patch->GetMaxLevel();
		}
		AttachChild( patch, false );
		break;
	default:
		assert( 0 );
		break;
	}
}

/*
================
NiBezierMesh::SetTextureSets
================
*/
// FUNCTION: STBC 0x82F400
void NiBezierMesh::SetTextureSets( unsigned short textureSets_ ) {
	if ( textureSets_ != textureSets ) {
		for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
			NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
			if ( patch ) {
				patch->SetTextureSets( textureSets_ );
			}
		}
		textureSets = textureSets_;
	}
}

/*
================
NiBezierMesh::SetLevel

Retessellates every patch child at the level, when it is a new one within
the limit.
================
*/
// FUNCTION: STBC 0x82F5F0
void NiBezierMesh::SetLevel( unsigned char level_ ) {
	if ( level == level_ || level_ > maxLevel ) {
		return;
	}

	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->SetLevel( level_ );
		}
	}
	level = level_;
}

/*
================
NiBezierMesh::SetAdaptive

SetAdaptive's work as a flag field: hands the setting to every patch child
as the patch's ADAPTIVE flag when it changes. Nothing in retail calls it.
The name is invented, from what it sets.

TODO identity: the SDK's debug build (AnimOnly.exe) has this function at
0x4D6CA8 (paired by sdkdebug.py search: the same compare of the field
against the argument, the patch loop, the field store at width 1,
position 6), and both its constructors (0x4D5799, 0x4D58B5) call it with
0. Retail's constructors expand the inline SetAdaptive( bool ) instead, so
the two may be one function of the original's.
================
*/
// FUNCTION: STBC 0x82F730 ?SetAdaptive@NiBezierMesh@@QAEXH@Z
void NiBezierMesh::SetAdaptive( int adaptive ) {
	if ( ( ( flags & ADAPTIVE_MASK ) >> ADAPTIVE_POS ) != adaptive ) {
		for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
			NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
			if ( patch ) {
				patch->SetAdaptive( adaptive );
			}
		}
		flags = ( flags & ~ADAPTIVE_MASK ) | ( adaptive << ADAPTIVE_POS );
	}
}

/*
================
NiBezierMesh::SetFlatnessTolerance
================
*/
// FUNCTION: STBC 0x82F880
void NiBezierMesh::SetFlatnessTolerance( float flatnessTolerance ) {
	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->SetFlatnessTolerance( flatnessTolerance );
		}
	}
}

/*
================
NiBezierMesh::SetScreenTolerance
================
*/
// FUNCTION: STBC 0x82F960
void NiBezierMesh::SetScreenTolerance( float screenTolerance ) {
	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->SetScreenTolerance( screenTolerance );
		}
	}
}

/*
================
NiBezierMesh::Retessellate

Tessellates every patch child at its own level.
================
*/
// FUNCTION: STBC 0x82FA40
void NiBezierMesh::Retessellate() {
	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->Retessellate();
		}
	}
}

/*
================
NiBezierMesh::SetLodCamera
================
*/
// FUNCTION: STBC 0x82FB60
void NiBezierMesh::SetLodCamera( NiCamera *camera ) {
	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->SetLodCamera( camera );
		}
	}
}

/*
================
NiBezierMesh::FindIntersections

Searches every patch child; true when one is hit.
================
*/
// FUNCTION: STBC 0x82FC40
bool NiBezierMesh::FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick ) {
	if ( pick.GetObserveAppCullFlag() && GetAppCulled() ) {
		return false;
	}

	bool found = false;
	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			if ( patch->FindIntersections( origin, dir, pick ) ) {
				found = true;
			}
		}
	}
	return found;
}

/*
================
NiBezierMesh::LinkNeighbors
================
*/
// FUNCTION: STBC 0x82FDA0
void NiBezierMesh::LinkNeighbors() {
	// AnimOnly.exe 0x4D7281 (NiBezierMesh.cpp)
	children.Compact();

	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch0 = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		assert( patch0 );
		for ( unsigned int j = i + 1; j < GetArrayCount(); j++ ) {
			NiPointer<NiBezierPatch> patch1 = NiDynamicCast( NiBezierPatch, GetAt( j ) );
			assert( patch1 );

			// the corner indices of each side: a rectangle's first row,
			// first column, last column and last row; a triangle's first
			// row, first column and diagonal end at its apex
			unsigned short degree0 = patch0->GetDegree();
			unsigned short degree1 = patch1->GetDegree();
			unsigned short start0[4] = { 0, 0, degree0, degree0 * ( degree0 + 1 ) };
			unsigned short end0[4] = { degree0, degree0 * ( degree0 + 1 ), degree0 * ( degree0 + 2 ), degree0 * ( degree0 + 2 ) };
			unsigned short start1[4] = { 0, 0, degree1, degree1 * ( degree1 + 1 ) };
			unsigned short end1[4] = { degree1, degree1 * ( degree1 + 1 ), degree1 * ( degree1 + 2 ), degree1 * ( degree1 + 2 ) };
			unsigned short sides0;
			unsigned short sides1;
			if ( NiIsKindOf( NiBezierRectangle, patch0 ) ) {
				sides0 = 4;
			} else if ( NiIsKindOf( NiBezierTriangle, patch0 ) ) {
				sides0 = 3;
				end0[1] = end0[2] = ( degree0 + 1 ) * ( degree0 + 2 ) / 2 - 1;
			}
			if ( NiIsKindOf( NiBezierRectangle, patch1 ) ) {
				sides1 = 4;
			} else if ( NiIsKindOf( NiBezierTriangle, patch1 ) ) {
				sides1 = 3;
				end1[1] = end1[2] = ( degree1 + 1 ) * ( degree1 + 2 ) / 2 - 1;
			}

			for ( unsigned short side0 = 0; side0 < sides0; side0++ ) {
				NiPoint3 corner0;
				NiPoint3 corner1;
				if ( patch0->GetCtrlIndex() ) {
					corner0 = ctrlPoint[patch0->GetCtrlIndex()[start0[side0]]];
					corner1 = ctrlPoint[patch0->GetCtrlIndex()[end0[side0]]];
				} else {
					corner0 = patch0->GetCtrlPoint()[start0[side0]];
					corner1 = patch0->GetCtrlPoint()[end0[side0]];
				}
				for ( unsigned short side1 = 0; side1 < sides1; side1++ ) {
					NiPoint3 corner2;
					NiPoint3 corner3;
					if ( patch1->GetCtrlIndex() ) {
						corner2 = ctrlPoint[patch1->GetCtrlIndex()[start1[side1]]];
						corner3 = ctrlPoint[patch1->GetCtrlIndex()[end1[side1]]];
					} else {
						corner2 = patch1->GetCtrlPoint()[start1[side1]];
						corner3 = patch1->GetCtrlPoint()[end1[side1]];
					}
					if ( corner0.x == corner2.x && corner0.y == corner2.y && corner0.z == corner2.z &&
						 corner1.x == corner3.x && corner1.y == corner3.y && corner1.z == corner3.z ) {
						NiPointer<NiBezierRectangle> rectangle0 = NiDynamicCast( NiBezierRectangle, patch0 );
						NiPointer<NiBezierTriangle> triangle0 = NiDynamicCast( NiBezierTriangle, patch0 );
						NiPointer<NiBezierRectangle> rectangle1 = NiDynamicCast( NiBezierRectangle, patch1 );
						NiPointer<NiBezierTriangle> triangle1 = NiDynamicCast( NiBezierTriangle, patch1 );
						if ( rectangle0 ) {
							rectangle0->SetNeighbor( side0, j, side1 + 1 );
						} else if ( triangle0 ) {
							triangle0->SetNeighbor( side0, j, side1 + 1 );
						} else {
							assert( 0 );
						}
						if ( rectangle1 ) {
							rectangle1->SetNeighbor( side1, i, side0 + 1 );
						} else if ( triangle1 ) {
							triangle1->SetNeighbor( side1, i, side0 + 1 );
						} else {
							assert( 0 );
						}
					} else if ( corner0.x == corner3.x && corner0.y == corner3.y && corner0.z == corner3.z &&
								corner1.x == corner2.x && corner1.y == corner2.y && corner1.z == corner2.z ) {
						NiPointer<NiBezierRectangle> rectangle0 = NiDynamicCast( NiBezierRectangle, patch0 );
						NiPointer<NiBezierTriangle> triangle0 = NiDynamicCast( NiBezierTriangle, patch0 );
						NiPointer<NiBezierRectangle> rectangle1 = NiDynamicCast( NiBezierRectangle, patch1 );
						NiPointer<NiBezierTriangle> triangle1 = NiDynamicCast( NiBezierTriangle, patch1 );
						if ( rectangle0 ) {
							rectangle0->SetNeighbor( side0, j, -( side1 + 1 ) );
						} else if ( triangle0 ) {
							triangle0->SetNeighbor( side0, j, -( side1 + 1 ) );
						} else {
							assert( 0 );
						}
						if ( rectangle1 ) {
							rectangle1->SetNeighbor( side1, i, -( side0 + 1 ) );
						} else if ( triangle1 ) {
							triangle1->SetNeighbor( side1, i, -( side0 + 1 ) );
						} else {
							assert( 0 );
						}
					}
				}
			}
		}
	}
}

/*
================
NiBezierMesh::AddEdgePoints
================
*/
// FUNCTION: STBC 0x8308D0
void NiBezierMesh::AddEdgePoints() {
	if ( edgeCount == 0 ) {
		return;
	}

	NiPoint2 *newTextures = 0;
	unsigned short newCount = vertexCount + 3 * edgeCount;
	NiPoint3 *newVertices = new NiPoint3[newCount];
	memcpy( newVertices, ctrlPoint, vertexCount * sizeof( NiPoint3 ) );
	delete [] ctrlPoint;

	if ( ctrlTexture ) {
		newTextures = new NiPoint2[newCount];
		memcpy( newTextures, ctrlTexture, vertexCount * sizeof( NiPoint2 ) );
		delete [] ctrlTexture;
	}

	NiColorA *newColors = 0;
	if ( ctrlColor ) {
		// BUG: the grown colors are copied into a block that is never
		// stored: it leaks, and the mesh is left without colors
		NiColorA *grownColors = new NiColorA[newCount];
		memcpy( grownColors, ctrlColor, vertexCount * sizeof( NiColorA ) );
		delete [] ctrlColor;
	}

	vertexCount = newCount;
	ctrlPoint = newVertices;
	ctrlTexture = newTextures;
	ctrlColor = newColors;
	PlaceEdgePoints();

	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->SetArrays( ctrlPoint, ctrlTexture, ctrlColor );
			patch->Tessellate( level );
		}
	}
}

/*
================
NiBezierMesh::PlaceEdgePoints

Places each edge's three interior control points, at the quarter steps
between consecutive points of the edge's index list, at the end of the
vertex arrays.
================
*/
// FUNCTION: STBC 0x830B80
// The statements are the debug copy's (AnimOnly.exe 0x4D82C7).
void NiBezierMesh::PlaceEdgePoints() {
	unsigned int i;
	unsigned int j;

	for ( i = 0; i < edgeCount; i++ ) {
		for ( j = 0; j < 3; j++ ) {
			unsigned short index = vertexCount + j - 3 * ( edgeCount - i );
			unsigned short first = maxTrianglePatchSides->GetAt( 4 * i + j );
			unsigned short second = maxTrianglePatchSides->GetAt( 4 * i + j + 1 );
			float firstWeight = ( j + 1 ) / 4.0f;
			float secondWeight = ( 3 - j ) / 4.0f;
			ctrlPoint[index] = firstWeight * ctrlPoint[first] + secondWeight * ctrlPoint[second];
			if ( ctrlTexture ) {
				ctrlTexture[index] = firstWeight * ctrlTexture[first] + secondWeight * ctrlTexture[second];
			}
			if ( ctrlColor ) {
				ctrlColor[index] = firstWeight * ctrlColor[first] + secondWeight * ctrlColor[second];
			}
		}
	}
}

/*
================
NiBezierMesh::CreateClone
================
*/
// FUNCTION: STBC 0x830F50
NiObject *NiBezierMesh::CreateClone() {
	NiBezierMesh *mesh = new NiBezierMesh;
	assert( mesh );
	CopyMembers( mesh );
	return mesh;
}

/*
================
NiBezierMesh::CopyMembers

The clone gets its own copies of the control vertex arrays and of the edge
indices.
================
*/
// FUNCTION: STBC 0x8310E0
void NiBezierMesh::CopyMembers( NiBezierMesh *dest ) {
	NiNode::CopyMembers( dest );

	dest->vertexCount = vertexCount;
	dest->maxLevel = maxLevel;
	dest->SetLevel( GetLevel() );

	dest->ctrlPoint = new NiPoint3[vertexCount];
	assert( dest->ctrlPoint );
	memcpy( dest->ctrlPoint, ctrlPoint, vertexCount * sizeof( NiPoint3 ) );
	if ( ctrlTexture ) {
		dest->ctrlTexture = new NiPoint2[vertexCount];
		assert( dest->ctrlTexture );
		memcpy( dest->ctrlTexture, ctrlTexture, vertexCount * sizeof( NiPoint2 ) );
	}
	if ( ctrlColor ) {
		dest->ctrlColor = new NiColorA[vertexCount];
		assert( dest->ctrlColor );
		memcpy( dest->ctrlColor, ctrlColor, vertexCount * sizeof( NiColorA ) );
	}

	if ( edgeCount ) {
		dest->maxTrianglePatchSides = new NiTSimpleArray<unsigned short>( edgeCount, 2 );
		assert( dest->maxTrianglePatchSides );
		for ( unsigned short i = 0; i < edgeCount * 4; i++ ) {
			dest->maxTrianglePatchSides->Add( maxTrianglePatchSides->GetAt( i ) );
		}
	}
	dest->edgeCount = edgeCount;
}

/*
================
NiBezierMesh::ProcessClone

The clone's patches are handed the clone's own arrays and tessellate at the
clone's level.
================
*/
// FUNCTION: STBC 0x8313D0
void NiBezierMesh::ProcessClone( NiObject *clone ) {
	NiNode::ProcessClone( clone );

	assert( NiIsKindOf( NiBezierMesh, clone ) );
	NiBezierMesh *mesh = (NiBezierMesh *)clone;
	for ( unsigned int i = 0; i < mesh->GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, mesh->GetAt( i ) );
		if ( patch ) {
			patch->SetArrays( mesh->ctrlPoint, mesh->ctrlTexture, mesh->ctrlColor );
			patch->Tessellate( mesh->level );
		}
	}
}

/*
================
NiBezierMesh::CreateFromStream

Creates the mesh and loads it.
================
*/
// FUNCTION: STBC 0x831510
void NiBezierMesh::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBezierMesh *mesh = new NiBezierMesh;
	stream.SetLoadRecord( new NiBezierMesh::LinkRecord );
	mesh->LoadBinary( stream );
	object = mesh;
}

/*
================
NiBezierMesh::LoadBinary

The pointers are read as presence flags, each followed by its array; the
edge indices are read one at a time. The vertices are read as floats, three
per vertex, as the SDK's debug NetImmerse 3.1 reads them (AnimOnly.exe
0x4D8CB3, NiBezierMesh.cpp).
================
*/
// FUNCTION: STBC 0x831730
void NiBezierMesh::LoadBinary( NiStream &stream ) {
	NiNode::LoadBinary( stream );

	NiStreamLoadBinary( stream, vertexCount );
	NiStreamLoadBinary( stream, level );
	NiStreamLoadBinary( stream, maxLevel );

	ctrlPoint = new NiPoint3[vertexCount];
	NiStreamLoadBinary( stream, &ctrlPoint->x, vertexCount * 3 );

	NiStreamLoadBinary( stream, ctrlTexture );
	if ( ctrlTexture ) {
		textureSets = 1;
		ctrlTexture = new NiPoint2[vertexCount];
		NiStreamLoadBinary( stream, &ctrlTexture->x, vertexCount * 2 );
	}

	NiStreamLoadBinary( stream, ctrlColor );
	if ( ctrlColor ) {
		ctrlColor = new NiColorA[vertexCount];
		NiStreamLoadBinary( stream, &ctrlColor->r, vertexCount * 4 );
	}

	NiStreamLoadBinary( stream, edgeCount );
	if ( edgeCount > 0 ) {
		maxTrianglePatchSides = new NiTSimpleArray<unsigned short>( edgeCount, 2 );
		assert( maxTrianglePatchSides );
		for ( unsigned short i = 0; i < edgeCount * 4; i++ ) {
			unsigned short index;
			NiStreamLoadBinary( stream, index );
			maxTrianglePatchSides->Add( index );
		}
	}
}

/*
================
NiBezierMesh::LinkObject

The patches take the mesh's arrays and tessellate at its level.
================
*/
// FUNCTION: STBC 0x8319F0
void NiBezierMesh::LinkObject( NiStream &stream ) {
	NiNode::LinkObject( stream );

	for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
		NiPointer<NiBezierPatch> patch = NiDynamicCast( NiBezierPatch, GetAt( i ) );
		if ( patch ) {
			patch->SetArrays( ctrlPoint, ctrlTexture, ctrlColor );
			if ( ctrlTexture ) {
				patch->textureSets = 1;
			}
			patch->Tessellate( level );
		}
	}
}

/*
================
NiBezierMesh::RegisterStreamables
================
*/
// FUNCTION: STBC 0x831B40
bool NiBezierMesh::RegisterStreamables( NiStream &stream ) {
	return NiNode::RegisterStreamables( stream );
}

/*
================
NiBezierMesh::SaveBinary

The arrays follow their pointers, which stand as presence flags; the edge
indices are written one at a time, when there are edges.
================
*/
// FUNCTION: STBC 0x831B50
void NiBezierMesh::SaveBinary( NiStream &stream ) {
	NiNode::SaveBinary( stream );

	NiStreamSaveBinary( stream, vertexCount );
	NiStreamSaveBinary( stream, level );
	NiStreamSaveBinary( stream, maxLevel );
	NiStreamSaveBinary( stream, (float *)ctrlPoint, vertexCount * 3 );

	NiStreamSaveBinary( stream, ctrlTexture );
	if ( ctrlTexture ) {
		NiStreamSaveBinary( stream, (float *)ctrlTexture, vertexCount * 2 );
	}

	NiStreamSaveBinary( stream, ctrlColor );
	if ( ctrlColor ) {
		NiStreamSaveBinary( stream, (float *)ctrlColor, vertexCount * 4 );
	}

	NiStreamSaveBinary( stream, edgeCount );
	if ( edgeCount > 0 ) {
		for ( unsigned short i = 0; i < edgeCount * 4; i++ ) {
			unsigned short index = maxTrianglePatchSides->GetAt( i );
			NiStreamSaveBinary( stream, index );
		}
	}
}

/*
================
NiBezierMesh::IsEqual

The vertices and the optional texture coordinates and colors are compared
element by element.
================
*/
// FUNCTION: STBC 0x831C70
bool NiBezierMesh::IsEqual( NiObject *object ) {
	if ( !NiNode::IsEqual( object ) ) {
		return false;
	}

	NiBezierMesh *mesh = (NiBezierMesh *)object;
	if ( ( flags & ADAPTIVE_MASK ) != ( mesh->flags & ADAPTIVE_MASK )
		|| vertexCount != mesh->vertexCount
		|| GetComputeNormals() != mesh->GetComputeNormals()
		|| level != mesh->level
		|| maxLevel != mesh->maxLevel ) {
		return false;
	}

	if ( ( ctrlTexture && !mesh->ctrlTexture ) || ( !ctrlTexture && mesh->ctrlTexture ) ) {
		return false;
	}
	if ( ( ctrlColor && !mesh->ctrlColor ) || ( !ctrlColor && mesh->ctrlColor ) ) {
		return false;
	}

	unsigned short i;
	for ( i = 0; i < vertexCount; i++ ) {
		if ( ctrlPoint[i] != mesh->ctrlPoint[i] ) {
			return false;
		}
	}
	if ( ctrlTexture ) {
		for ( i = 0; i < vertexCount; i++ ) {
			if ( ctrlTexture[i] != mesh->ctrlTexture[i] ) {
				return false;
			}
		}
	}
	if ( ctrlColor ) {
		for ( i = 0; i < vertexCount; i++ ) {
			if ( ctrlColor[i] != mesh->ctrlColor[i] ) {
				return false;
			}
		}
	}
	return true;
}
