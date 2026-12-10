// NiBezierRectangle2.cpp -- rectangular Bezier patches of degree 2

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiBezierRectangle2.h"
#include "NiBezierTriangle.h"
#include "NiBezierTriangle2.h"
#include "NiBezierTriangle3.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00849170 _$E17
// FUNCTION: STBC 0x00849190 _$E15
// FUNCTION: STBC 0x008491a0 _$E23
// FUNCTION: STBC 0x008491c0 _$E21
// FUNCTION: STBC 0x008491d0 _$E142

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00847fa0 _$E134
// FUNCTION: STBC 0x00847fc0 _$E131
// FUNCTION: STBC 0x008491f0 _$E37
// FUNCTION: STBC 0x00849200 _$E41
// FUNCTION: STBC 0x00849210 _$E45
// FUNCTION: STBC 0x00849220 _$E49
// FUNCTION: STBC 0x00849230 _$E53
// FUNCTION: STBC 0x00849240 _$E75
// FUNCTION: STBC 0x00849250 _$E87
// FUNCTION: STBC 0x00849260 _$E91
// FUNCTION: STBC 0x00849270 _$E95
// FUNCTION: STBC 0x00849280 _$E99
// FUNCTION: STBC 0x00849290 _$E104
// FUNCTION: STBC 0x008492a0 _$E110
// FUNCTION: STBC 0x008492f0 _$E114

// DATA: STBC 0x9B3218 ?rtti@NiBezierRectangle2@@2VNiRTTI@@B
const NiRTTI NiBezierRectangle2::rtti( "NiBezierRectangle2", &NiBezierRectangle::rtti );

/*
================
NiBezierRectangle2::RegisterLoader
================
*/
// FUNCTION: STBC 0x847FE0 ?RegisterLoader@NiBezierRectangle2@@SAHXZ
NiImplementRegister( NiBezierRectangle2 )

/*
================
NiBezierRectangle2::NiBezierRectangle2
================
*/
// FUNCTION: STBC 0x848130 ??0NiBezierRectangle2@@QAE@PAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_N@Z
NiBezierRectangle2::NiBezierRectangle2( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals )
	: NiBezierRectangle( 2, vertices_, textures_, colors_, computeNormals ) {
}

/*
================
NiBezierRectangle2::NiBezierRectangle2
================
*/
// FUNCTION: STBC 0x848160 ??0NiBezierRectangle2@@QAE@PAGPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_NG@Z
NiBezierRectangle2::NiBezierRectangle2( unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ )
	: NiBezierRectangle( 2, ctrlIndex_, vertices_, textures_, colors_, computeNormals, ctrlArraySize_ ) {
}

/*
================
NiBezierRectangle2::ExceedsFlatnessTolerance

Whether the grid segment bends enough to split: the patch's row (or
column) through the segment is a quadratic curve whose control points
blend the patch's columns (or rows) at the segment's parameter; its second
derivative, scaled by the segment's parameter length squared, is tested
against flatnessTolerance times the squared chord of that curve.
================
*/
// FUNCTION: STBC 0x8481A0 ?ExceedsFlatnessTolerance@NiBezierRectangle2@@UAE_NGGGG@Z
// The statements are the debug copy's (AnimOnly.exe 0x4EE6BA): its weights sit in
// three ascending slots per branch, an array as NiBezierTriangle2's weight[6].
bool NiBezierRectangle2::ExceedsFlatnessTolerance( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1 ) {
	NiPoint3 points[3];
	unsigned short start;
	unsigned short end;
	if ( v0 == v1 ) {
		// along a row: the curve in u at v
		end = u1;
		start = u0;
		float t = v0 * GRID_STEP;
		float s = 1.0f - t;
		float weight[3];	// the curve's blending weights
		weight[0] = s * s;
		weight[1] = 2.0f * t * s;
		weight[2] = t * t;
		// BUG: the second and third curve points take control points 2
		// and 3 where 1 and 2 belong
		if ( ctrlIndex ) {
			points[0] = weight[0] * ctrlPoint[ctrlIndex[0]] + weight[1] * ctrlPoint[ctrlIndex[3]] + weight[2] * ctrlPoint[ctrlIndex[6]];
			points[1] = weight[0] * ctrlPoint[ctrlIndex[2]] + weight[1] * ctrlPoint[ctrlIndex[4]] + weight[2] * ctrlPoint[ctrlIndex[7]];
			points[2] = weight[0] * ctrlPoint[ctrlIndex[3]] + weight[1] * ctrlPoint[ctrlIndex[5]] + weight[2] * ctrlPoint[ctrlIndex[8]];
		} else {
			points[0] = weight[0] * ctrlPoint[0] + weight[1] * ctrlPoint[3] + weight[2] * ctrlPoint[6];
			points[1] = weight[0] * ctrlPoint[2] + weight[1] * ctrlPoint[4] + weight[2] * ctrlPoint[7];
			points[2] = weight[0] * ctrlPoint[3] + weight[1] * ctrlPoint[5] + weight[2] * ctrlPoint[8];
		}
	} else {
		// along a column: the curve in v at u
		end = v1;
		start = v0;
		float t = u0 * GRID_STEP;
		float s = 1.0f - t;
		float weight[3];	// the curve's blending weights
		weight[0] = s * s;
		weight[1] = 2.0f * t * s;
		weight[2] = t * t;
		if ( ctrlIndex ) {
			points[0] = weight[0] * ctrlPoint[ctrlIndex[0]] + weight[1] * ctrlPoint[ctrlIndex[1]] + weight[2] * ctrlPoint[ctrlIndex[2]];
			points[1] = weight[0] * ctrlPoint[ctrlIndex[3]] + weight[1] * ctrlPoint[ctrlIndex[4]] + weight[2] * ctrlPoint[ctrlIndex[5]];
			points[2] = weight[0] * ctrlPoint[ctrlIndex[6]] + weight[1] * ctrlPoint[ctrlIndex[7]] + weight[2] * ctrlPoint[ctrlIndex[8]];
		} else {
			points[0] = weight[0] * ctrlPoint[0] + weight[1] * ctrlPoint[1] + weight[2] * ctrlPoint[2];
			points[1] = weight[0] * ctrlPoint[3] + weight[1] * ctrlPoint[4] + weight[2] * ctrlPoint[5];
			points[2] = weight[0] * ctrlPoint[6] + weight[1] * ctrlPoint[7] + weight[2] * ctrlPoint[8];
		}
	}

	NiPoint3 chord = points[2] - points[0];
	float chordLength = chord.x * chord.x + chord.y * chord.y + chord.z * chord.z;
	float step = ( end - start ) * GRID_STEP;
	NiPoint3 bend = 2.0f * ( points[2] - 2.0f * points[1] + points[0] );
	float bendLength = bend.x * bend.x + bend.y * bend.y + bend.z * bend.z;
	if ( bendLength * step * step > chordLength * flatnessTolerance ) {
		return true;
	}
	return false;
}

/*
================
NiBezierRectangle2::CreateClone
================
*/
// FUNCTION: STBC 0x848F20
NiObject *NiBezierRectangle2::CreateClone() {
	NiBezierRectangle2 *rect = new NiBezierRectangle2;
	assert( rect );
	CopyMembers( rect );
	return rect;
}

/*
================
NiBezierRectangle2::CopyMembers
================
*/
// FUNCTION: STBC 0x848FB0
void NiBezierRectangle2::CopyMembers( NiBezierRectangle2 *dest ) {
	NiBezierRectangle::CopyMembers( dest );

	if ( !dest->ctrlIndex ) {
		dest->Tessellate( dest->level );
	}
}

/*
================
NiBezierRectangle2::CreateFromStream

Creates the patch and loads it.
================
*/
// FUNCTION: STBC 0x848FE0
void NiBezierRectangle2::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBezierRectangle2 *rectangle = new NiBezierRectangle2;
	stream.SetLoadRecord( new NiBezierRectangle2::LinkRecord );
	rectangle->LoadBinary( stream );
	object = rectangle;
}

/*
================
NiBezierRectangle2::LoadBinary

Tessellates at the loaded level unless the patch owns ctrlIndex.
================
*/
// FUNCTION: STBC 0x849100
void NiBezierRectangle2::LoadBinary( NiStream &stream ) {
	NiBezierRectangle::LoadBinary( stream );

	if ( !ctrlIndex ) {
		Tessellate( level );
	}
}

/*
================
NiBezierRectangle2::LinkObject
================
*/
// FUNCTION: STBC 0x849130
void NiBezierRectangle2::LinkObject( NiStream &stream ) {
	NiBezierRectangle::LinkObject( stream );
}

/*
================
NiBezierRectangle2::RegisterStreamables
================
*/
// FUNCTION: STBC 0x849140
bool NiBezierRectangle2::RegisterStreamables( NiStream &stream ) {
	return NiBezierRectangle::RegisterStreamables( stream );
}

/*
================
NiBezierRectangle2::SaveBinary
================
*/
// FUNCTION: STBC 0x849150
void NiBezierRectangle2::SaveBinary( NiStream &stream ) {
	NiBezierRectangle::SaveBinary( stream );
}

/*
================
NiBezierRectangle2::IsEqual
================
*/
// FUNCTION: STBC 0x849160
bool NiBezierRectangle2::IsEqual( NiObject *object ) {
	return NiBezierRectangle::IsEqual( object );
}
