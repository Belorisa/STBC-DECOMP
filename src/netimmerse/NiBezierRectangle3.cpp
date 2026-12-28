// NiBezierRectangle3.cpp -- triangular Bezier patches of degree 3

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiBezierRectangle2.h"
#include "NiBezierRectangle3.h"
#include "NiTriShapeDynamicData.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x0084c8d0 _$E17
// FUNCTION: STBC 0x0084c8f0 _$E15
// FUNCTION: STBC 0x0084c900 _$E23
// FUNCTION: STBC 0x0084c920 _$E21
// FUNCTION: STBC 0x0084c930 _$E149

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00849310 _$E140
// FUNCTION: STBC 0x00849330 _$E137
// FUNCTION: STBC 0x00849300 _$E134
// FUNCTION: STBC 0x0084c950 _$E53
// FUNCTION: STBC 0x0084c960 _$E57
// FUNCTION: STBC 0x0084c970 _$E61
// FUNCTION: STBC 0x0084c980 _$E65
// FUNCTION: STBC 0x0084c990 _$E69
// FUNCTION: STBC 0x0084c9a0 _$E91
// FUNCTION: STBC 0x0084c9b0 _$E103
// FUNCTION: STBC 0x0084c9c0 _$E107
// FUNCTION: STBC 0x0084c9d0 _$E111
// FUNCTION: STBC 0x0084c9e0 _$E115
// FUNCTION: STBC 0x0084c9f0 _$E120
// FUNCTION: STBC 0x0084ca00 _$E126
// FUNCTION: STBC 0x0084ca10 _$E130

// DATA: STBC 0x9B3268 ?rtti@NiBezierRectangle3@@2VNiRTTI@@B
const NiRTTI NiBezierRectangle3::rtti( "NiBezierRectangle3", &NiBezierRectangle::rtti );

/*
================
NiBezierRectangle3::RegisterLoader
================
*/
// FUNCTION: STBC 0x849350 ?RegisterLoader@NiBezierRectangle3@@SAHXZ
NiImplementRegister( NiBezierRectangle3 )

/*
================
NiBezierRectangle3::NiBezierRectangle3
================
*/
// FUNCTION: STBC 0x8494A0 ??0NiBezierRectangle3@@QAE@PAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_N@Z
NiBezierRectangle3::NiBezierRectangle3( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals )
	: NiBezierRectangle( 3, vertices_, textures_, colors_, computeNormals ) {
}

/*
================
NiBezierRectangle3::NiBezierRectangle3
================
*/
// FUNCTION: STBC 0x849510 ??0NiBezierRectangle3@@QAE@PAGPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_NG@Z
NiBezierRectangle3::NiBezierRectangle3( unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ )
	: NiBezierRectangle( 3, ctrlIndex_, vertices_, textures_, colors_, computeNormals, ctrlArraySize_ ) {
}

/*
================
NiBezierRectangle3::ExceedsFlatnessTolerance

As NiBezierRectangle2::ExceedsFlatnessTolerance for the cubic patch: the row (or
column) through the segment is a cubic curve whose four control points
blend the patch's columns (or rows) at the segment's parameter; its second
derivative at the segment's midpoint, scaled by the segment's parameter
length squared, is tested against flatnessTolerance times the squared chord of
that curve.
================
*/
// FUNCTION: STBC 0x849550 ?ExceedsFlatnessTolerance@NiBezierRectangle3@@UAE_NGGGG@Z
// The statements are the debug copy's (AnimOnly.exe 0x4EFAF1): its weights sit in
// four ascending slots per branch, an array as NiBezierTriangle2's weight[6].
bool NiBezierRectangle3::ExceedsFlatnessTolerance( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1 ) {
	NiPoint3 points[4];
	unsigned short start;
	unsigned short end;
	if ( v0 == v1 ) {
		// along a row: the curve in u at v
		end = u1;
		start = u0;
		float t = v0 * GRID_STEP;
		float s = 1.0f - t;
		float st = t * s;
		float weight[4];	// the curve's blending weights
		weight[0] = s * s * s;
		weight[1] = 3.0f * st * s;
		weight[2] = 3.0f * t * st;
		weight[3] = t * t * t;
		if ( ctrlIndex ) {
			points[0] = weight[0] * ctrlPoint[ctrlIndex[0]] + weight[1] * ctrlPoint[ctrlIndex[4]] + weight[2] * ctrlPoint[ctrlIndex[8]] + weight[3] * ctrlPoint[ctrlIndex[12]];
			points[1] = weight[0] * ctrlPoint[ctrlIndex[1]] + weight[1] * ctrlPoint[ctrlIndex[5]] + weight[2] * ctrlPoint[ctrlIndex[9]] + weight[3] * ctrlPoint[ctrlIndex[13]];
			points[2] = weight[0] * ctrlPoint[ctrlIndex[2]] + weight[1] * ctrlPoint[ctrlIndex[6]] + weight[2] * ctrlPoint[ctrlIndex[10]] + weight[3] * ctrlPoint[ctrlIndex[14]];
			points[3] = weight[0] * ctrlPoint[ctrlIndex[3]] + weight[1] * ctrlPoint[ctrlIndex[7]] + weight[2] * ctrlPoint[ctrlIndex[11]] + weight[3] * ctrlPoint[ctrlIndex[15]];
		} else {
			points[0] = weight[0] * ctrlPoint[0] + weight[1] * ctrlPoint[4] + weight[2] * ctrlPoint[8] + weight[3] * ctrlPoint[12];
			points[1] = weight[0] * ctrlPoint[1] + weight[1] * ctrlPoint[5] + weight[2] * ctrlPoint[9] + weight[3] * ctrlPoint[13];
			points[2] = weight[0] * ctrlPoint[2] + weight[1] * ctrlPoint[6] + weight[2] * ctrlPoint[10] + weight[3] * ctrlPoint[14];
			points[3] = weight[0] * ctrlPoint[3] + weight[1] * ctrlPoint[7] + weight[2] * ctrlPoint[11] + weight[3] * ctrlPoint[15];
		}
	} else {
		// along a column: the curve in v at u
		end = v1;
		start = v0;
		float t = u0 * GRID_STEP;
		float s = 1.0f - t;
		float st = t * s;
		float weight[4];	// the curve's blending weights
		weight[0] = s * s * s;
		weight[1] = 3.0f * st * s;
		weight[2] = 3.0f * t * st;
		weight[3] = t * t * t;
		if ( ctrlIndex ) {
			points[0] = weight[0] * ctrlPoint[ctrlIndex[0]] + weight[1] * ctrlPoint[ctrlIndex[1]] + weight[2] * ctrlPoint[ctrlIndex[2]] + weight[3] * ctrlPoint[ctrlIndex[3]];
			points[1] = weight[0] * ctrlPoint[ctrlIndex[4]] + weight[1] * ctrlPoint[ctrlIndex[5]] + weight[2] * ctrlPoint[ctrlIndex[6]] + weight[3] * ctrlPoint[ctrlIndex[7]];
			points[2] = weight[0] * ctrlPoint[ctrlIndex[8]] + weight[1] * ctrlPoint[ctrlIndex[9]] + weight[2] * ctrlPoint[ctrlIndex[10]] + weight[3] * ctrlPoint[ctrlIndex[11]];
			points[3] = weight[0] * ctrlPoint[ctrlIndex[12]] + weight[1] * ctrlPoint[ctrlIndex[13]] + weight[2] * ctrlPoint[ctrlIndex[14]] + weight[3] * ctrlPoint[ctrlIndex[15]];
		} else {
			points[0] = weight[0] * ctrlPoint[0] + weight[1] * ctrlPoint[1] + weight[2] * ctrlPoint[2] + weight[3] * ctrlPoint[3];
			points[1] = weight[0] * ctrlPoint[4] + weight[1] * ctrlPoint[5] + weight[2] * ctrlPoint[6] + weight[3] * ctrlPoint[7];
			points[2] = weight[0] * ctrlPoint[8] + weight[1] * ctrlPoint[9] + weight[2] * ctrlPoint[10] + weight[3] * ctrlPoint[11];
			points[3] = weight[0] * ctrlPoint[12] + weight[1] * ctrlPoint[13] + weight[2] * ctrlPoint[14] + weight[3] * ctrlPoint[15];
		}
	}

	NiPoint3 chord = points[3] - points[0];
	float chordLength = chord.x * chord.x + chord.y * chord.y + chord.z * chord.z;
	float step = ( end - start ) * GRID_STEP;
	float middle = ( ( end + start ) >> 1 ) * GRID_STEP;
	float oneMinusMiddle = 1.0f - middle;
	NiPoint3 bend = 6.0f * ( oneMinusMiddle * ( points[2] - 2.0f * points[1] + points[0] ) + middle * ( points[3] - 2.0f * points[2] + points[1] ) );
	float bendLength = bend.x * bend.x + bend.y * bend.y + bend.z * bend.z;
	if ( bendLength * step * step > chordLength * flatnessTolerance ) {
		return true;
	}
	return false;
}

/*
================
NiBezierRectangle3::CreateRectangle2

Lowers the bicubic patch to degree 2: the corners stay, each edge's
quadratic point reproduces the cubic edge's midpoint,
( 3 ( P1 + P2 ) - P0 - P3 ) / 4, and the centre is the tensor product of
that rule. The texture coordinates and colours of the quadratic's control
points are those of the patch evaluated at the quadratic's control
parameters (multiples of a half), through slot 41 into fresh sets.
================
*/
// FUNCTION: STBC 0x84ACF0
NiBezierRectangle2 *NiBezierRectangle3::CreateRectangle2() {
	NiPoint3 *newVertices = new NiPoint3[9];
	CreateSets();

	if ( ctrlIndex ) {
		newVertices[0] = ctrlPoint[ctrlIndex[0]];
		newVertices[2] = ctrlPoint[ctrlIndex[3]];
		newVertices[6] = ctrlPoint[ctrlIndex[12]];
		newVertices[8] = ctrlPoint[ctrlIndex[15]];
		newVertices[3] = 0.25f * ( -ctrlPoint[ctrlIndex[0]] + 3.0f * ctrlPoint[ctrlIndex[4]] + 3.0f * ctrlPoint[ctrlIndex[8]] - ctrlPoint[ctrlIndex[12]] );
		newVertices[1] = 0.25f * ( -ctrlPoint[ctrlIndex[0]] + 3.0f * ctrlPoint[ctrlIndex[1]] + 3.0f * ctrlPoint[ctrlIndex[2]] - ctrlPoint[ctrlIndex[3]] );
		newVertices[7] = 0.25f * ( -ctrlPoint[ctrlIndex[12]] + 3.0f * ctrlPoint[ctrlIndex[13]] + 3.0f * ctrlPoint[ctrlIndex[14]] - ctrlPoint[ctrlIndex[15]] );
		newVertices[5] = 0.25f * ( -ctrlPoint[ctrlIndex[3]] + 3.0f * ctrlPoint[ctrlIndex[7]] + 3.0f * ctrlPoint[ctrlIndex[11]] - ctrlPoint[ctrlIndex[15]] );
		newVertices[4] = 0.0625f * ( ctrlPoint[ctrlIndex[0]] - 3.0f * ctrlPoint[ctrlIndex[4]] - 3.0f * ctrlPoint[ctrlIndex[8]] + ctrlPoint[ctrlIndex[12]] - 3.0f * ctrlPoint[ctrlIndex[1]] + 9.0f * ctrlPoint[ctrlIndex[5]] + 9.0f * ctrlPoint[ctrlIndex[9]] - 3.0f * ctrlPoint[ctrlIndex[13]] -
			3.0f * ctrlPoint[ctrlIndex[2]] + 9.0f * ctrlPoint[ctrlIndex[6]] + 9.0f * ctrlPoint[ctrlIndex[10]] - 3.0f * ctrlPoint[ctrlIndex[14]] + ctrlPoint[ctrlIndex[3]] - 3.0f * ctrlPoint[ctrlIndex[7]] - 3.0f * ctrlPoint[ctrlIndex[11]] + ctrlPoint[ctrlIndex[15]] );
	} else {
		newVertices[0] = ctrlPoint[0];
		newVertices[2] = ctrlPoint[3];
		newVertices[6] = ctrlPoint[12];
		newVertices[8] = ctrlPoint[15];
		newVertices[3] = 0.25f * ( -ctrlPoint[0] + 3.0f * ctrlPoint[4] + 3.0f * ctrlPoint[8] - ctrlPoint[12] );
		newVertices[1] = 0.25f * ( -ctrlPoint[0] + 3.0f * ctrlPoint[1] + 3.0f * ctrlPoint[2] - ctrlPoint[3] );
		newVertices[7] = 0.25f * ( -ctrlPoint[12] + 3.0f * ctrlPoint[13] + 3.0f * ctrlPoint[14] - ctrlPoint[15] );
		newVertices[5] = 0.25f * ( -ctrlPoint[3] + 3.0f * ctrlPoint[7] + 3.0f * ctrlPoint[11] - ctrlPoint[15] );
		newVertices[4] = 0.0625f * ( ctrlPoint[0] - 3.0f * ctrlPoint[4] - 3.0f * ctrlPoint[8] + ctrlPoint[12] - 3.0f * ctrlPoint[1] + 9.0f * ctrlPoint[5] + 9.0f * ctrlPoint[9] - 3.0f * ctrlPoint[13] -
			3.0f * ctrlPoint[2] + 9.0f * ctrlPoint[6] + 9.0f * ctrlPoint[10] - 3.0f * ctrlPoint[14] + ctrlPoint[3] - 3.0f * ctrlPoint[7] - 3.0f * ctrlPoint[11] + ctrlPoint[15] );
	}

	int row;
	int column;
	for ( row = 0; row < 3; row++ ) {
		for ( column = 0; column < 3; column++ ) {
			AddVertex( column * 0.5f, row * 0.5f );
		}
	}

	NiPoint2 *newTextures;
	if ( ctrlTexture ) {
		newTextures = new NiPoint2[textureSets * 9];
		for ( unsigned short set = 0; set < textureSets; set++ ) {
			for ( row = 0; row < 3; row++ ) {
				for ( column = 0; column < 3; column++ ) {
					newTextures[set * 9 + column + row * 3] = textureCoordinates->GetAt( set, column + row * 3 );
				}
			}
		}
	} else {
		newTextures = 0;
	}

	NiColorA *newColors;
	if ( ctrlColor ) {
		newColors = new NiColorA[9];
		for ( row = 0; row < 3; row++ ) {
			for ( column = 0; column < 3; column++ ) {
				newColors[column + row * 3] = vertexColors->GetAt( column + row * 3 );
			}
		}
	} else {
		newColors = 0;
	}

	NiBezierRectangle2 *patch = new NiBezierRectangle2( newVertices, newTextures, newColors, GetComputeNormals() );
	patch->SetTextureSets( textureSets );
	return patch;
}

/*
================
NiBezierRectangle3::CreateClone
================
*/
// FUNCTION: STBC 0x84C680
NiObject *NiBezierRectangle3::CreateClone() {
	NiBezierRectangle3 *rect = new NiBezierRectangle3;
	assert( rect );
	CopyMembers( rect );
	return rect;
}

/*
================
NiBezierRectangle3::CopyMembers
================
*/
// FUNCTION: STBC 0x84C710
void NiBezierRectangle3::CopyMembers( NiBezierRectangle3 *dest ) {
	NiBezierRectangle::CopyMembers( dest );

	if ( !dest->ctrlIndex ) {
		dest->Tessellate( dest->level );
	}
}

/*
================
NiBezierRectangle3::CreateFromStream

Creates the patch and loads it.
================
*/
// FUNCTION: STBC 0x84C740
void NiBezierRectangle3::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBezierRectangle3 *rectangle = new NiBezierRectangle3;
	stream.SetLoadRecord( new NiBezierRectangle3::LinkRecord );
	rectangle->LoadBinary( stream );
	object = rectangle;
}

/*
================
NiBezierRectangle3::LoadBinary

Tessellates at the loaded level unless the patch owns ctrlIndex.
================
*/
// FUNCTION: STBC 0x84C860
void NiBezierRectangle3::LoadBinary( NiStream &stream ) {
	NiBezierRectangle::LoadBinary( stream );

	if ( !ctrlIndex ) {
		Tessellate( level );
	}
}

/*
================
NiBezierRectangle3::LinkObject
================
*/
// FUNCTION: STBC 0x84C890
void NiBezierRectangle3::LinkObject( NiStream &stream ) {
	NiBezierRectangle::LinkObject( stream );
}

/*
================
NiBezierRectangle3::RegisterStreamables
================
*/
// FUNCTION: STBC 0x84C8A0
bool NiBezierRectangle3::RegisterStreamables( NiStream &stream ) {
	return NiBezierRectangle::RegisterStreamables( stream );
}

/*
================
NiBezierRectangle3::SaveBinary
================
*/
// FUNCTION: STBC 0x84C8B0
void NiBezierRectangle3::SaveBinary( NiStream &stream ) {
	NiBezierRectangle::SaveBinary( stream );
}

/*
================
NiBezierRectangle3::IsEqual
================
*/
// FUNCTION: STBC 0x84C8C0
bool NiBezierRectangle3::IsEqual( NiObject *object ) {
	return NiBezierRectangle::IsEqual( object );
}
