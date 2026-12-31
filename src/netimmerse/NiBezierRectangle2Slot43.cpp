// NiBezierRectangle2Slot43.cpp -- NiBezierRectangle2::ComputeWeights, in a unit of its own
//
// The file name is invented: retail keeps this function in a unit of its own,
// after the Bezier patch units, holding only it, its <iostream> run and the
// headers' class registrations; nothing names the unit.

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiBezierRectangle2.h"
#include "NiTriShapeDynamicData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00855070 _$E72
// FUNCTION: STBC 0x00855080 _$E76
// FUNCTION: STBC 0x00855090 _$E80
// FUNCTION: STBC 0x008550a0 _$E84
// FUNCTION: STBC 0x008550b0 _$E88
// FUNCTION: STBC 0x008550c0 _$E94
// FUNCTION: STBC 0x008550d0 _$E106
// FUNCTION: STBC 0x008550e0 _$E110
// FUNCTION: STBC 0x008550f0 _$E114
// FUNCTION: STBC 0x00855100 _$E118
// FUNCTION: STBC 0x00855110 _$E123
// FUNCTION: STBC 0x00855120 _$E131
// FUNCTION: STBC 0x00855130 _$E135

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00854ff0 _$E143
// FUNCTION: STBC 0x00855010 _$E17
// FUNCTION: STBC 0x00855030 _$E15
// FUNCTION: STBC 0x00855040 _$E23
// FUNCTION: STBC 0x00855060 _$E21

/*
================
NiBezierRectangle2::ComputeWeights

Sets the weights of the nine control points at (u, v) as the products of
the quadratic Bernstein basis in each parameter, and their derivatives
with u and v when the patch has normals.
================
*/
// FUNCTION: STBC 0x854E80
void NiBezierRectangle2::ComputeWeights( float u, float v ) {
	float omu = 1.0f - u;
	float omv = 1.0f - v;
	float basisU[3];
	float basisV[3];
	basisU[0] = omu * omu;
	basisU[1] = 2.0f * u * omu;
	basisU[2] = u * u;
	basisV[0] = omv * omv;
	basisV[1] = 2.0f * v * omv;
	basisV[2] = v * v;

	int i;
	int j;
	int index;
	for ( j = 0, index = 0; j < 3; j++ ) {
		for ( i = 0; i < 3; i++ ) {
			weights[index++] = basisU[i] * basisV[j];
		}
	}

	if ( normals ) {
		float twoU = 2.0f * u;
		float twoV = 2.0f * v;
		float slopeU[3];
		float slopeV[3];
		slopeU[0] = -2.0f * omu;
		slopeU[1] = 2.0f * ( 1.0f - twoU );
		slopeU[2] = twoU;
		slopeV[0] = -2.0f * omv;
		slopeV[1] = 2.0f * ( 1.0f - twoV );
		slopeV[2] = twoV;

		for ( j = 0, index = 0; j < 3; j++ ) {
			for ( i = 0; i < 3; i++ ) {
				duWeight[index++] = slopeU[i] * basisV[j];
			}
		}
		for ( j = 0, index = 0; j < 3; j++ ) {
			for ( i = 0; i < 3; i++ ) {
				dvWeight[index++] = basisU[i] * slopeV[j];
			}
		}
	}
}
