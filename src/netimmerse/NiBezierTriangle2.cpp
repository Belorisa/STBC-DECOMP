// NiBezierTriangle2.cpp -- triangular Bezier patches of degree 2

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiTriShapeDynamicData.h"
#include "NiBezierTriangle2.h"
#include "NiBezierTriangle3.h"
#include "NiBezierTriangle4.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x0083a4c0 _$E17
// FUNCTION: STBC 0x0083a4e0 _$E15
// FUNCTION: STBC 0x0083a4f0 _$E23
// FUNCTION: STBC 0x0083a510 _$E21
// FUNCTION: STBC 0x0083a580 _$E137

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00838e60 _$E128
// FUNCTION: STBC 0x00838e80 _$E125
// FUNCTION: STBC 0x0083a5a0 _$E48
// FUNCTION: STBC 0x0083a5b0 _$E72
// FUNCTION: STBC 0x0083a5c0 _$E76
// FUNCTION: STBC 0x0083a5d0 _$E80
// FUNCTION: STBC 0x0083a5e0 _$E84
// FUNCTION: STBC 0x0083a5f0 _$E99
// FUNCTION: STBC 0x0083a600 _$E56
// FUNCTION: STBC 0x0083a610 _$E60
// FUNCTION: STBC 0x0083a620 _$E64
// FUNCTION: STBC 0x0083a630 _$E68
// FUNCTION: STBC 0x0083a640 _$E104
// FUNCTION: STBC 0x0083a700 _$E110
// FUNCTION: STBC 0x0083a750 _$E114
// FUNCTION: STBC 0x0083a760 _$E118

// DATA: STBC 0x9B30D8 ?rtti@NiBezierTriangle2@@2VNiRTTI@@B
const NiRTTI NiBezierTriangle2::rtti( "NiBezierTriangle2", &NiBezierTriangle::rtti );

/*
================
NiBezierTriangle2::RegisterLoader
================
*/
// FUNCTION: STBC 0x838EA0 ?RegisterLoader@NiBezierTriangle2@@SAHXZ
NiImplementRegister( NiBezierTriangle2 )

/*
================
NiBezierTriangle2::NiBezierTriangle2
================
*/
// FUNCTION: STBC 0x838FF0 ??0NiBezierTriangle2@@QAE@PAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_N@Z
NiBezierTriangle2::NiBezierTriangle2( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals )
	: NiBezierTriangle( 2, vertices_, textures_, colors_, computeNormals ) {
}

/*
================
NiBezierTriangle2::NiBezierTriangle2
================
*/
// FUNCTION: STBC 0x839020 ??0NiBezierTriangle2@@QAE@PAGPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_NG@Z
NiBezierTriangle2::NiBezierTriangle2( unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ )
	: NiBezierTriangle( 2, ctrlIndex_, vertices_, textures_, colors_, computeNormals, ctrlArraySize_ ) {
}

/*
================
NiBezierTriangle2::ExceedsFlatnessTolerance

Whether the grid segment bends enough to split: the patch's second
derivative along the segment's side direction (constant for a quadratic
patch), scaled by the segment's parameter length squared, against
flatnessTolerance times that side's squared length.
================
*/
// FUNCTION: STBC 0x839060
// The statements are the debug copy's (AnimOnly.exe 0x4E005A).
bool NiBezierTriangle2::ExceedsFlatnessTolerance( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1 ) {
	float sideLength;
	unsigned short start;
	unsigned short end;
	float weight[6];	// the second difference along the side, per control point
	if ( v0 == v1 ) {
		// along the first row
		sideLength = rowLengthSquared;
		end = u1;
		start = u0;
		weight[0] = 2.0f;
		weight[1] = -4.0f;
		weight[2] = 2.0f;
		weight[3] = 0.0f;
		weight[4] = 0.0f;
		weight[5] = 0.0f;
	} else if ( u0 == u1 ) {
		// along the first column
		sideLength = columnLengthSquared;
		end = v1;
		start = v0;
		weight[0] = 2.0f;
		weight[1] = 0.0f;
		weight[2] = 0.0f;
		weight[3] = -4.0f;
		weight[4] = 0.0f;
		weight[5] = 2.0f;
	} else {
		// along the diagonal
		sideLength = diagonalLengthSquared;
		end = v1;
		start = v0;
		weight[0] = 0.0f;
		weight[1] = 0.0f;
		weight[2] = 2.0f;
		weight[3] = 0.0f;
		weight[4] = -4.0f;
		weight[5] = 2.0f;
	}
	float step = ( end - start ) * GRID_STEP;

	NiPoint3 bend;
	if ( ctrlIndex ) {
		bend = ctrlPoint[ctrlIndex[0]] * weight[0] + ctrlPoint[ctrlIndex[1]] * weight[1] + ctrlPoint[ctrlIndex[2]] * weight[2] +
			ctrlPoint[ctrlIndex[3]] * weight[3] + ctrlPoint[ctrlIndex[4]] * weight[4] + ctrlPoint[ctrlIndex[5]] * weight[5];
	} else {
		bend = ctrlPoint[0] * weight[0] + ctrlPoint[1] * weight[1] + ctrlPoint[2] * weight[2] + ctrlPoint[3] * weight[3] +
			ctrlPoint[4] * weight[4] + ctrlPoint[5] * weight[5];
	}
	float bendLength = bend.x * bend.x + bend.y * bend.y + bend.z * bend.z;	// squared
	if ( bendLength * step * step > sideLength * flatnessTolerance ) {
		return true;
	}
	return false;
}

/*
================
NiBezierTriangle2::CreateTriangle3

Raises the quadratic patch to degree 3: the corners stay, each edge's
cubic points are a third of the way between a corner and twice the edge's
quadratic point, and the centre is the mean of the three interior
quadratic points. The texture coordinates and colours of the cubic's
control points are those of the patch evaluated at the cubic's control
parameters (multiples of a third), through slot 41 into fresh sets.

The literal third (AnimOnly.exe 0x4E04A5 stores it as an immediate) has its
retail copy here, at 0x89AB5C, read again by NiBezierTriangle4::CreateTriangle3:
the readers linked before this object divide by three, which reads C2's
reciprocal (0x88BA90) instead.
================
*/
// FUNCTION: STBC 0x8395C0
NiBezierTriangle3 *NiBezierTriangle2::CreateTriangle3() {
	NiPoint3 *newVertices = new NiPoint3[10];
	float oneThird = 1.0f / 3.0f;	// the step between the cubic's control parameters
	CreateSets();

	if ( ctrlIndex ) {
		newVertices[0] = ctrlPoint[ctrlIndex[0]];
		newVertices[3] = ctrlPoint[ctrlIndex[2]];
		newVertices[9] = ctrlPoint[ctrlIndex[5]];
		newVertices[1] = oneThird * ( ctrlPoint[ctrlIndex[0]] + 2.0f * ctrlPoint[ctrlIndex[1]] );
		newVertices[2] = oneThird * ( 2.0f * ctrlPoint[ctrlIndex[1]] + ctrlPoint[ctrlIndex[2]] );
		newVertices[4] = oneThird * ( ctrlPoint[ctrlIndex[0]] + 2.0f * ctrlPoint[ctrlIndex[3]] );
		newVertices[7] = oneThird * ( 2.0f * ctrlPoint[ctrlIndex[3]] + ctrlPoint[ctrlIndex[5]] );
		newVertices[6] = oneThird * ( ctrlPoint[ctrlIndex[2]] + 2.0f * ctrlPoint[ctrlIndex[4]] );
		newVertices[8] = oneThird * ( 2.0f * ctrlPoint[ctrlIndex[4]] + ctrlPoint[ctrlIndex[5]] );
		newVertices[5] = oneThird * ( ctrlPoint[ctrlIndex[3]] + ctrlPoint[ctrlIndex[1]] + ctrlPoint[ctrlIndex[4]] );
	} else {
		newVertices[0] = ctrlPoint[0];
		newVertices[3] = ctrlPoint[2];
		newVertices[9] = ctrlPoint[5];
		newVertices[1] = oneThird * ( ctrlPoint[0] + 2.0f * ctrlPoint[1] );
		newVertices[2] = oneThird * ( 2.0f * ctrlPoint[1] + ctrlPoint[2] );
		newVertices[4] = oneThird * ( ctrlPoint[0] + 2.0f * ctrlPoint[3] );
		newVertices[7] = oneThird * ( 2.0f * ctrlPoint[3] + ctrlPoint[5] );
		newVertices[6] = oneThird * ( ctrlPoint[2] + 2.0f * ctrlPoint[4] );
		newVertices[8] = oneThird * ( 2.0f * ctrlPoint[4] + ctrlPoint[5] );
		newVertices[5] = oneThird * ( ctrlPoint[3] + ctrlPoint[1] + ctrlPoint[4] );
	}

	int row;
	int column;
	int index;
	for ( row = 0; row <= 3; row++ ) {
		for ( column = 0; column <= 3 - row; column++ ) {
			AddVertex( column * oneThird, row * oneThird );
		}
	}

	NiPoint2 *newTextures;
	if ( ctrlTexture ) {
		newTextures = new NiPoint2[textureSets * 10];
		unsigned short set;
		for ( set = 0; set < textureSets; set++ ) {
			for ( row = 0, index = 0; row <= 3; row++ ) {
				for ( column = 0; column <= 3 - row; column++ ) {
					newTextures[set * 10 + index] = textureCoordinates->GetAt( set, index );
					index++;
				}
			}
		}
	} else {
		newTextures = 0;
	}

	NiColorA *newColors;
	if ( ctrlColor ) {
		newColors = new NiColorA[10];
		for ( row = 0, index = 0; row <= 3; row++ ) {
			for ( column = 0; column <= 3 - row; column++ ) {
				newColors[index] = vertexColors->GetAt( index );
				index++;
			}
		}
	} else {
		newColors = 0;
	}

	NiBezierTriangle3 *patch = new NiBezierTriangle3( newVertices, newTextures, newColors, GetComputeNormals() );
	patch->SetTextureSets( textureSets );
	return patch;
}

/*
================
NiBezierTriangle2::CreateClone
================
*/
// FUNCTION: STBC 0x83A270
NiObject *NiBezierTriangle2::CreateClone() {
	NiBezierTriangle2 *tri = new NiBezierTriangle2;
	assert( tri );
	CopyMembers( tri );
	return tri;
}

/*
================
NiBezierTriangle2::CopyMembers
================
*/
// FUNCTION: STBC 0x83A300
void NiBezierTriangle2::CopyMembers( NiBezierTriangle2 *dest ) {
	NiBezierTriangle::CopyMembers( dest );

	if ( !dest->ctrlIndex ) {
		dest->Tessellate( dest->level );
	}
}

/*
================
NiBezierTriangle2::CreateFromStream

Creates the patch and loads it.
================
*/
// FUNCTION: STBC 0x83A330
void NiBezierTriangle2::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBezierTriangle2 *triangle = new NiBezierTriangle2;
	stream.SetLoadRecord( new NiBezierTriangle2::LinkRecord );
	triangle->LoadBinary( stream );
	object = triangle;
}

/*
================
NiBezierTriangle2::LoadBinary

Tessellates at the loaded level unless the patch owns ctrlIndex.
================
*/
// FUNCTION: STBC 0x83A450
void NiBezierTriangle2::LoadBinary( NiStream &stream ) {
	NiBezierTriangle::LoadBinary( stream );

	if ( !ctrlIndex ) {
		Tessellate( level );
	}
}

/*
================
NiBezierTriangle2::LinkObject
================
*/
// FUNCTION: STBC 0x83A480
void NiBezierTriangle2::LinkObject( NiStream &stream ) {
	NiBezierTriangle::LinkObject( stream );
}

/*
================
NiBezierTriangle2::RegisterStreamables
================
*/
// FUNCTION: STBC 0x83A490
bool NiBezierTriangle2::RegisterStreamables( NiStream &stream ) {
	return NiBezierTriangle::RegisterStreamables( stream );
}

/*
================
NiBezierTriangle2::SaveBinary
================
*/
// FUNCTION: STBC 0x83A4A0
void NiBezierTriangle2::SaveBinary( NiStream &stream ) {
	NiBezierTriangle::SaveBinary( stream );
}

/*
================
NiBezierTriangle2::IsEqual
================
*/
// FUNCTION: STBC 0x83A4B0
bool NiBezierTriangle2::IsEqual( NiObject *object ) {
	return NiBezierTriangle::IsEqual( object );
}
