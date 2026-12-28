// NiBezierTriangle4.cpp -- triangular Bezier patches of degree 4

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiBezierTriangle2.h"
#include "NiBezierTriangle3.h"
#include "NiBezierTriangle4.h"
#include "NiTriShapeDynamicData.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00842120 _$E17
// FUNCTION: STBC 0x00842140 _$E15
// FUNCTION: STBC 0x00842150 _$E23
// FUNCTION: STBC 0x00842170 _$E21
// FUNCTION: STBC 0x008421a0 _$E154

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0083d810 _$E144
// FUNCTION: STBC 0x0083d830 _$E141
// FUNCTION: STBC 0x0083d800 _$E138
// FUNCTION: STBC 0x00842180 _$E53
// FUNCTION: STBC 0x00842190 _$E57
// FUNCTION: STBC 0x008421c0 _$E61
// FUNCTION: STBC 0x008421d0 _$E65
// FUNCTION: STBC 0x008421e0 _$E69
// FUNCTION: STBC 0x008421f0 _$E91
// FUNCTION: STBC 0x00842200 _$E103
// FUNCTION: STBC 0x00842210 _$E107
// FUNCTION: STBC 0x00842220 _$E111
// FUNCTION: STBC 0x00842230 _$E115
// FUNCTION: STBC 0x00842240 _$E120
// FUNCTION: STBC 0x00842250 _$E126
// FUNCTION: STBC 0x00842260 _$E130
// FUNCTION: STBC 0x00842270 _$E134

// DATA: STBC 0x9B3160 ?rtti@NiBezierTriangle4@@2VNiRTTI@@B
const NiRTTI NiBezierTriangle4::rtti( "NiBezierTriangle4", &NiBezierTriangle::rtti );

/*
================
NiBezierTriangle4::RegisterLoader
================
*/
// FUNCTION: STBC 0x83D850 ?RegisterLoader@NiBezierTriangle4@@SAHXZ
NiImplementRegister( NiBezierTriangle4 )

/*
================
NiBezierTriangle4::NiBezierTriangle4
================
*/
// FUNCTION: STBC 0x83D9A0 ??0NiBezierTriangle4@@QAE@PAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_N@Z
NiBezierTriangle4::NiBezierTriangle4( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals )
	: NiBezierTriangle( 4, vertices_, textures_, colors_, computeNormals ) {
}

/*
================
NiBezierTriangle4::NiBezierTriangle4
================
*/
// FUNCTION: STBC 0x83DA10 ??0NiBezierTriangle4@@QAE@PAGPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_NG@Z
NiBezierTriangle4::NiBezierTriangle4( unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ )
	: NiBezierTriangle( 4, ctrlIndex_, vertices_, textures_, colors_, computeNormals, ctrlArraySize_ ) {
}

/*
================
NiBezierTriangle4::ExceedsFlatnessTolerance

As NiBezierTriangle3::ExceedsFlatnessTolerance for the quartic patch: the weights are
the second derivatives of the quartic Bernstein basis along the segment's
side direction at its midpoint, built from the squares (times 12) and the
cross products (times 24) of the barycentric coordinates.
================
*/
// FUNCTION: STBC 0x83DA50 ?ExceedsFlatnessTolerance@NiBezierTriangle4@@UAE_NGGGG@Z
// The statements are the debug copy's (AnimOnly.exe 0x4E4821).
bool NiBezierTriangle4::ExceedsFlatnessTolerance( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1 ) {
	unsigned short u = ( u1 + u0 ) >> 1;
	unsigned short v = ( v1 + v0 ) >> 1;
	float sideLength;
	unsigned short start;
	unsigned short end;
	float weight[15];	// the second difference along the side, per control point
	if ( v0 == v1 ) {
		// along the first row
		sideLength = rowLengthSquared;
		end = u1;
		start = u0;
		float s = u * GRID_STEP;
		float t = v0 * GRID_STEP;
		float w = 1.0f - s - t;
		float ss = 12.0f * s * s;	// (names invented)
		float tt = 12.0f * t * t;
		float ww = 12.0f * w * w;
		float st = 24.0f * s * t;
		float sw = 24.0f * s * w;
		float tw = 24.0f * t * w;
		weight[0] = ww;
		weight[1] = sw - 2.0f * ww;
		weight[2] = ss + ww - 2.0f * sw;
		weight[3] = sw - 2.0f * ss;
		weight[4] = ss;
		weight[5] = tw;
		weight[6] = st - 2.0f * tw;
		weight[7] = tw - 2.0f * st;
		weight[8] = st;
		weight[9] = tt;
		weight[10] = -2.0f * tt;
		weight[11] = tt;
		weight[12] = 0.0f;
		weight[13] = 0.0f;
		weight[14] = 0.0f;
	} else if ( u0 == u1 ) {
		// along the first column
		sideLength = columnLengthSquared;
		end = v1;
		start = v0;
		float s = u0 * GRID_STEP;
		float t = v * GRID_STEP;
		float w = 1.0f - s - t;
		float ss = 12.0f * s * s;	// (names invented)
		float tt = 12.0f * t * t;
		float ww = 12.0f * w * w;
		float st = 24.0f * s * t;
		float sw = 24.0f * s * w;
		float tw = 24.0f * t * w;
		weight[0] = ww;
		weight[1] = sw;
		weight[2] = ss;
		weight[3] = 0.0f;
		weight[4] = 0.0f;
		weight[5] = tw - 2.0f * ww;
		weight[6] = st - 2.0f * sw;
		weight[7] = -2.0f * ss;
		weight[8] = 0.0f;
		weight[9] = tt + ww - 2.0f * tw;
		weight[10] = sw - 2.0f * st;
		weight[11] = ss;
		weight[12] = tw - 2.0f * tt;
		weight[13] = st;
		weight[14] = tt;
	} else {
		// along the diagonal
		sideLength = diagonalLengthSquared;
		end = v1;
		start = v0;
		float s = u * GRID_STEP;
		float t = v * GRID_STEP;
		float w = 1.0f - s - t;
		float ss = 12.0f * s * s;	// (names invented)
		float tt = 12.0f * t * t;
		float ww = 12.0f * w * w;
		float st = 24.0f * s * t;
		float sw = 24.0f * s * w;
		float tw = 24.0f * t * w;
		weight[0] = 0.0f;
		weight[1] = 0.0f;
		weight[2] = ww;
		weight[3] = sw;
		weight[4] = ss;
		weight[5] = 0.0f;
		weight[6] = -2.0f * ww;
		weight[7] = tw - 2.0f * sw;
		weight[8] = st - 2.0f * ss;
		weight[9] = ww;
		weight[10] = sw - 2.0f * tw;
		weight[11] = ss + tt - 2.0f * st;
		weight[12] = tw;
		weight[13] = st - 2.0f * tt;
		weight[14] = tt;
	}
	float step = ( end - start ) * GRID_STEP;

	NiPoint3 bend;
	if ( ctrlIndex ) {
		bend = ctrlPoint[ctrlIndex[0]] * weight[0] + ctrlPoint[ctrlIndex[1]] * weight[1] + ctrlPoint[ctrlIndex[2]] * weight[2] +
			ctrlPoint[ctrlIndex[3]] * weight[3] + ctrlPoint[ctrlIndex[4]] * weight[4] + ctrlPoint[ctrlIndex[5]] * weight[5] +
			ctrlPoint[ctrlIndex[6]] * weight[6] + ctrlPoint[ctrlIndex[7]] * weight[7] + ctrlPoint[ctrlIndex[8]] * weight[8] +
			ctrlPoint[ctrlIndex[9]] * weight[9] + ctrlPoint[ctrlIndex[10]] * weight[10] + ctrlPoint[ctrlIndex[11]] * weight[11] +
			ctrlPoint[ctrlIndex[12]] * weight[12] + ctrlPoint[ctrlIndex[13]] * weight[13] + ctrlPoint[ctrlIndex[14]] * weight[14];
	} else {
		bend = ctrlPoint[0] * weight[0] + ctrlPoint[1] * weight[1] + ctrlPoint[2] * weight[2] +
			ctrlPoint[3] * weight[3] + ctrlPoint[4] * weight[4] + ctrlPoint[5] * weight[5] +
			ctrlPoint[6] * weight[6] + ctrlPoint[7] * weight[7] + ctrlPoint[8] * weight[8] +
			ctrlPoint[9] * weight[9] + ctrlPoint[10] * weight[10] + ctrlPoint[11] * weight[11] +
			ctrlPoint[12] * weight[12] + ctrlPoint[13] * weight[13] + ctrlPoint[14] * weight[14];
	}
	float bendLength = bend.x * bend.x + bend.y * bend.y + bend.z * bend.z;	// squared
	if ( bendLength * step * step > sideLength * flatnessTolerance ) {
		return true;
	}
	return false;
}

/*
================
NiBezierTriangle4::CreateTriangle3

Lowers the quartic patch to degree 3: the corners stay, the edge points
are the cubic edge's least-squares fit of the quartic edge, and the
centre is a blend of the quartic's control points less those of the new
corners and edges. The texture coordinates and colours of the cubic's
control points are those of the patch evaluated at the cubic's control
parameters (multiples of a third), through slot 41 into fresh sets.
================
*/
// FUNCTION: STBC 0x83EA40
NiBezierTriangle3 *NiBezierTriangle4::CreateTriangle3() {
	NiPoint3 *newVertices = new NiPoint3[10];
	// unused: the debug copy declares them (AnimOnly.exe 0x4E5584), and
	// their constructors are inline sites that spend the release budget
	NiPoint3 point0;	// (name invented)
	NiPoint3 point1;	// (name invented)
	NiPoint2 texture;	// (name invented)
	NiColorA color( 0.0f, 0.0f, 0.0f, 0.0f );	// (name invented)
	float oneThird = 1.0f / 3.0f;
	float scale;
	CreateSets();

	if ( ctrlIndex ) {
		newVertices[0] = ctrlPoint[ctrlIndex[0]];
		newVertices[3] = ctrlPoint[ctrlIndex[4]];
		newVertices[9] = ctrlPoint[ctrlIndex[14]];
		scale = 1.0f / 42.0f;
		newVertices[1] = scale * ( -11.0f * ctrlPoint[ctrlIndex[0]] + 44.0f * ctrlPoint[ctrlIndex[1]] + 18.0f * ctrlPoint[ctrlIndex[2]] - 12.0f * ctrlPoint[ctrlIndex[3]] + 3.0f * ctrlPoint[ctrlIndex[4]] );
		newVertices[2] = scale * ( 3.0f * ctrlPoint[ctrlIndex[0]] - 12.0f * ctrlPoint[ctrlIndex[1]] + 18.0f * ctrlPoint[ctrlIndex[2]] + 44.0f * ctrlPoint[ctrlIndex[3]] - 11.0f * ctrlPoint[ctrlIndex[4]] );
		newVertices[4] = scale * ( -11.0f * ctrlPoint[ctrlIndex[0]] + 44.0f * ctrlPoint[ctrlIndex[5]] + 18.0f * ctrlPoint[ctrlIndex[9]] - 12.0f * ctrlPoint[ctrlIndex[12]] + 3.0f * ctrlPoint[ctrlIndex[14]] );
		newVertices[7] = scale * ( 3.0f * ctrlPoint[ctrlIndex[0]] - 12.0f * ctrlPoint[ctrlIndex[5]] + 18.0f * ctrlPoint[ctrlIndex[9]] + 44.0f * ctrlPoint[ctrlIndex[12]] - 11.0f * ctrlPoint[ctrlIndex[14]] );
		newVertices[6] = scale * ( -11.0f * ctrlPoint[ctrlIndex[4]] + 44.0f * ctrlPoint[ctrlIndex[8]] + 18.0f * ctrlPoint[ctrlIndex[11]] - 12.0f * ctrlPoint[ctrlIndex[13]] + 3.0f * ctrlPoint[ctrlIndex[14]] );
		newVertices[8] = scale * ( 3.0f * ctrlPoint[ctrlIndex[4]] - 12.0f * ctrlPoint[ctrlIndex[8]] + 18.0f * ctrlPoint[ctrlIndex[11]] + 44.0f * ctrlPoint[ctrlIndex[13]] - 11.0f * ctrlPoint[ctrlIndex[14]] );
		scale = 1.0f / 2520.0f;
		newVertices[5] = scale * ( 5.0f * ( ctrlPoint[ctrlIndex[0]] + ctrlPoint[ctrlIndex[4]] + ctrlPoint[ctrlIndex[14]] ) + 8.0f * ( ctrlPoint[ctrlIndex[1]] + ctrlPoint[ctrlIndex[3]] + ctrlPoint[ctrlIndex[5]] + ctrlPoint[ctrlIndex[8]] + ctrlPoint[ctrlIndex[12]] + ctrlPoint[ctrlIndex[13]] ) + 9.0f * ( ctrlPoint[ctrlIndex[2]] + ctrlPoint[ctrlIndex[9]] + ctrlPoint[ctrlIndex[11]] ) + 12.0f * ( ctrlPoint[ctrlIndex[6]] + ctrlPoint[ctrlIndex[7]] + ctrlPoint[ctrlIndex[10]] ) );
		scale = 1.0f / 280.0f;
		newVertices[5] -= scale * ( newVertices[0] + newVertices[3] + newVertices[9] );
		scale = 3.0f / 560.0f;
		newVertices[5] -= scale * ( newVertices[1] + newVertices[2] + newVertices[4] + newVertices[6] + newVertices[7] + newVertices[8] );
	} else {
		newVertices[0] = ctrlPoint[0];
		newVertices[3] = ctrlPoint[4];
		newVertices[9] = ctrlPoint[14];
		scale = 1.0f / 42.0f;
		newVertices[1] = scale * ( -11.0f * ctrlPoint[0] + 44.0f * ctrlPoint[1] + 18.0f * ctrlPoint[2] - 12.0f * ctrlPoint[3] + 3.0f * ctrlPoint[4] );
		newVertices[2] = scale * ( 3.0f * ctrlPoint[0] - 12.0f * ctrlPoint[1] + 18.0f * ctrlPoint[2] + 44.0f * ctrlPoint[3] - 11.0f * ctrlPoint[4] );
		newVertices[4] = scale * ( -11.0f * ctrlPoint[0] + 44.0f * ctrlPoint[5] + 18.0f * ctrlPoint[9] - 12.0f * ctrlPoint[12] + 3.0f * ctrlPoint[14] );
		newVertices[7] = scale * ( 3.0f * ctrlPoint[0] - 12.0f * ctrlPoint[5] + 18.0f * ctrlPoint[9] + 44.0f * ctrlPoint[12] - 11.0f * ctrlPoint[14] );
		newVertices[6] = scale * ( -11.0f * ctrlPoint[4] + 44.0f * ctrlPoint[8] + 18.0f * ctrlPoint[11] - 12.0f * ctrlPoint[13] + 3.0f * ctrlPoint[14] );
		newVertices[8] = scale * ( 3.0f * ctrlPoint[4] - 12.0f * ctrlPoint[8] + 18.0f * ctrlPoint[11] + 44.0f * ctrlPoint[13] - 11.0f * ctrlPoint[14] );
		scale = 1.0f / 2520.0f;
		newVertices[5] = scale * ( 5.0f * ( ctrlPoint[0] + ctrlPoint[4] + ctrlPoint[14] ) + 8.0f * ( ctrlPoint[1] + ctrlPoint[3] + ctrlPoint[5] + ctrlPoint[8] + ctrlPoint[12] + ctrlPoint[13] ) + 9.0f * ( ctrlPoint[2] + ctrlPoint[9] + ctrlPoint[11] ) + 12.0f * ( ctrlPoint[6] + ctrlPoint[7] + ctrlPoint[10] ) );
		scale = 1.0f / 280.0f;
		newVertices[5] -= scale * ( newVertices[0] + newVertices[3] + newVertices[9] );
		scale = 3.0f / 560.0f;
		newVertices[5] -= scale * ( newVertices[1] + newVertices[2] + newVertices[4] + newVertices[6] + newVertices[7] + newVertices[8] );
	}

	int row;
	int column;
	int index;
	// BUG: the cubic has four rows of points, but this walks five (the
	// quartic's), evaluating past the patch at parameters up to 4/3
	for ( row = 0; row <= 4; row++ ) {
		for ( column = 0; column <= 4 - row; column++ ) {
			AddVertex( column * oneThird, row * oneThird );
		}
	}

	NiPoint2 *newTextures;
	if ( ctrlTexture ) {
		newTextures = new NiPoint2[textureSets * 10];
		for ( unsigned short set = 0; set < textureSets; set++ ) {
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
NiBezierTriangle4::CreateTriangle2

Lowers the quartic patch to degree 2: the corners stay, and each edge's
quadratic point is the least-squares fit of the quartic edge. The
texture coordinates and colours of the quadratic's control points are
those of the patch evaluated at the quadratic's control parameters
(multiples of a half), through slot 41 into fresh sets.
================
*/
// FUNCTION: STBC 0x840F10
NiBezierTriangle2 *NiBezierTriangle4::CreateTriangle2() {
	NiPoint3 *newVertices = new NiPoint3[6];
	// unused: the debug copy declares them (AnimOnly.exe 0x4E7130), and
	// their constructors are inline sites that spend the release budget
	NiPoint3 point0;	// (name invented)
	NiPoint3 point1;	// (name invented)
	NiPoint2 texture;	// (name invented)
	NiColorA color( 0.0f, 0.0f, 0.0f, 0.0f );	// (name invented)
	float scale = 1.0f / 28.0f;
	CreateSets();

	if ( ctrlIndex ) {
		newVertices[0] = ctrlPoint[ctrlIndex[0]];
		newVertices[2] = ctrlPoint[ctrlIndex[4]];
		newVertices[5] = ctrlPoint[ctrlIndex[14]];
		newVertices[1] = scale * ( -11.0f * ctrlPoint[ctrlIndex[0]] + 16.0f * ctrlPoint[ctrlIndex[1]] + 18.0f * ctrlPoint[ctrlIndex[2]] + 16.0f * ctrlPoint[ctrlIndex[3]] - 11.0f * ctrlPoint[ctrlIndex[4]] );
		newVertices[3] = scale * ( -11.0f * ctrlPoint[ctrlIndex[0]] + 16.0f * ctrlPoint[ctrlIndex[5]] + 18.0f * ctrlPoint[ctrlIndex[9]] + 16.0f * ctrlPoint[ctrlIndex[12]] - 11.0f * ctrlPoint[ctrlIndex[14]] );
		newVertices[4] = scale * ( -11.0f * ctrlPoint[ctrlIndex[4]] + 16.0f * ctrlPoint[ctrlIndex[8]] + 18.0f * ctrlPoint[ctrlIndex[11]] + 16.0f * ctrlPoint[ctrlIndex[13]] - 11.0f * ctrlPoint[ctrlIndex[14]] );
	} else {
		newVertices[0] = ctrlPoint[0];
		newVertices[2] = ctrlPoint[4];
		newVertices[5] = ctrlPoint[14];
		newVertices[1] = scale * ( -11.0f * ctrlPoint[0] + 16.0f * ctrlPoint[1] + 18.0f * ctrlPoint[2] + 16.0f * ctrlPoint[3] - 11.0f * ctrlPoint[4] );
		newVertices[3] = scale * ( -11.0f * ctrlPoint[0] + 16.0f * ctrlPoint[5] + 18.0f * ctrlPoint[9] + 16.0f * ctrlPoint[12] - 11.0f * ctrlPoint[14] );
		newVertices[4] = scale * ( -11.0f * ctrlPoint[4] + 16.0f * ctrlPoint[8] + 18.0f * ctrlPoint[11] + 16.0f * ctrlPoint[13] - 11.0f * ctrlPoint[14] );
	}

	int row;
	int column;
	int index;
	for ( row = 0; row <= 2; row++ ) {
		for ( column = 0; column <= 2 - row; column++ ) {
			AddVertex( column * 0.5f, row * 0.5f );
		}
	}

	NiPoint2 *newTextures;
	if ( ctrlTexture ) {
		newTextures = new NiPoint2[textureSets * 6];
		for ( unsigned short set = 0; set < textureSets; set++ ) {
			for ( row = 0, index = 0; row <= 2; row++ ) {
				for ( column = 0; column <= 2 - row; column++ ) {
					newTextures[set * 6 + index] = textureCoordinates->GetAt( set, index );
					index++;
				}
			}
		}
	} else {
		newTextures = 0;
	}

	NiColorA *newColors;
	if ( ctrlColor ) {
		newColors = new NiColorA[6];
		for ( row = 0, index = 0; row <= 2; row++ ) {
			for ( column = 0; column <= 2 - row; column++ ) {
				newColors[index] = vertexColors->GetAt( index );
				index++;
			}
		}
	} else {
		newColors = 0;
	}

	NiBezierTriangle2 *patch = new NiBezierTriangle2( newVertices, newTextures, newColors, GetComputeNormals() );
	patch->SetTextureSets( textureSets );
	return patch;
}

/*
================
NiBezierTriangle4::CreateClone
================
*/
// FUNCTION: STBC 0x841ED0
NiObject *NiBezierTriangle4::CreateClone() {
	NiBezierTriangle4 *tri = new NiBezierTriangle4;
	assert( tri );
	CopyMembers( tri );
	return tri;
}

/*
================
NiBezierTriangle4::CopyMembers
================
*/
// FUNCTION: STBC 0x841F60
void NiBezierTriangle4::CopyMembers( NiBezierTriangle4 *dest ) {
	NiBezierTriangle::CopyMembers( dest );

	if ( !dest->ctrlIndex ) {
		dest->Tessellate( dest->level );
	}
}

/*
================
NiBezierTriangle4::CreateFromStream

Creates the patch and loads it.
================
*/
// FUNCTION: STBC 0x841F90
void NiBezierTriangle4::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBezierTriangle4 *triangle = new NiBezierTriangle4;
	stream.SetLoadRecord( new NiBezierTriangle4::LinkRecord );
	triangle->LoadBinary( stream );
	object = triangle;
}

/*
================
NiBezierTriangle4::LoadBinary

Tessellates at the loaded level unless the patch owns ctrlIndex.
================
*/
// FUNCTION: STBC 0x8420B0
void NiBezierTriangle4::LoadBinary( NiStream &stream ) {
	NiBezierTriangle::LoadBinary( stream );

	if ( !ctrlIndex ) {
		Tessellate( level );
	}
}

/*
================
NiBezierTriangle4::LinkObject
================
*/
// FUNCTION: STBC 0x8420E0
void NiBezierTriangle4::LinkObject( NiStream &stream ) {
	NiBezierTriangle::LinkObject( stream );
}

/*
================
NiBezierTriangle4::RegisterStreamables
================
*/
// FUNCTION: STBC 0x8420F0
bool NiBezierTriangle4::RegisterStreamables( NiStream &stream ) {
	return NiBezierTriangle::RegisterStreamables( stream );
}

/*
================
NiBezierTriangle4::SaveBinary
================
*/
// FUNCTION: STBC 0x842100
void NiBezierTriangle4::SaveBinary( NiStream &stream ) {
	NiBezierTriangle::SaveBinary( stream );
}

/*
================
NiBezierTriangle4::IsEqual
================
*/
// FUNCTION: STBC 0x842110
bool NiBezierTriangle4::IsEqual( NiObject *object ) {
	return NiBezierTriangle::IsEqual( object );
}
