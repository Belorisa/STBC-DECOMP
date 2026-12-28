// NiBezierRectangle3Slot43.cpp -- NiBezierRectangle3::ComputeWeights, in a unit of its own
//
// The file name is invented: retail keeps this function in a unit of its own,
// after the Bezier patch units, holding only it, its <iostream> run and the
// headers' class registrations; nothing names the unit.

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiBezierRectangle2.h"
#include "NiBezierRectangle3.h"
#include "NiTriShapeDynamicData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00855140 _$E134
// FUNCTION: STBC 0x008553f0 _$E53
// FUNCTION: STBC 0x00855400 _$E57
// FUNCTION: STBC 0x00855410 _$E61
// FUNCTION: STBC 0x00855420 _$E65
// FUNCTION: STBC 0x00855430 _$E69
// FUNCTION: STBC 0x00855440 _$E91
// FUNCTION: STBC 0x00855450 _$E103
// FUNCTION: STBC 0x00855460 _$E107
// FUNCTION: STBC 0x00855470 _$E111
// FUNCTION: STBC 0x00855480 _$E115
// FUNCTION: STBC 0x00855490 _$E120
// FUNCTION: STBC 0x008554a0 _$E126
// FUNCTION: STBC 0x008554b0 _$E130

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00855370 _$E142
// FUNCTION: STBC 0x00855390 _$E17
// FUNCTION: STBC 0x008553b0 _$E15
// FUNCTION: STBC 0x008553c0 _$E23
// FUNCTION: STBC 0x008553e0 _$E21

/*
================
NiBezierRectangle3::ComputeWeights

Sets the weights of the sixteen control points at (u, v) as the products of
the cubic Bernstein basis in each parameter, and their derivatives with u
and v when the patch has normals.
================
*/
// FUNCTION: STBC 0x855150
void NiBezierRectangle3::ComputeWeights( float u, float v ) {
	float omu = 1.0f - u;
	float omuu = u * omu;
	float omv = 1.0f - v;
	float omvv = v * omv;
	float basisU[4];
	float basisV[4];
	basisU[0] = omu * omu * omu;
	basisU[1] = 3.0f * omuu * omu;
	basisU[2] = 3.0f * u * omuu;
	basisU[3] = u * u * u;
	basisV[0] = omv * omv * omv;
	basisV[1] = 3.0f * omvv * omv;
	basisV[2] = 3.0f * v * omvv;
	basisV[3] = v * v * v;

	int i;
	int j;
	int index;
	for ( j = 0, index = 0; j < 4; j++ ) {
		for ( i = 0; i < 4; i++ ) {
			weights[index++] = basisU[i] * basisV[j];
		}
	}

	if ( normals ) {
		float u2 = u * u;
		float omu2 = omu * omu;
		float threeU = 3.0f * u;
		float v2 = v * v;
		float omv2 = omv * omv;
		float threeV = 3.0f * v;
		float slopeU[4];
		float slopeV[4];
		slopeU[0] = -3.0f * omu2;
		slopeU[1] = 3.0f * omu * ( 1.0f - threeU );
		slopeU[2] = 3.0f * u * ( 2.0f - threeU );
		slopeU[3] = 3.0f * u2;
		slopeV[0] = -3.0f * omv2;
		slopeV[1] = 3.0f * omv * ( 1.0f - threeV );
		slopeV[2] = 3.0f * v * ( 2.0f - threeV );
		slopeV[3] = 3.0f * v2;

		for ( j = 0, index = 0; j < 4; j++ ) {
			for ( i = 0; i < 4; i++ ) {
				duWeight[index++] = slopeU[i] * basisV[j];
			}
		}
		for ( j = 0, index = 0; j < 4; j++ ) {
			for ( i = 0; i < 4; i++ ) {
				dvWeight[index++] = basisU[i] * slopeV[j];
			}
		}
	}
}
