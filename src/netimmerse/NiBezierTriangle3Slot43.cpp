// NiBezierTriangle3Slot43.cpp -- NiBezierTriangle3::ComputeWeights, in a unit of its own
//
// The file name is invented: retail keeps this function in a unit of its own,
// after the Bezier patch units, holding only it, its <iostream> run and the
// headers' class registrations; nothing names the unit.

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiBezierTriangle2.h"
#include "NiBezierTriangle3.h"
#include "NiBezierTriangle4.h"
#include "NiTriShapeDynamicData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x008545c0 _$E138
// FUNCTION: STBC 0x008548a0 _$E53
// FUNCTION: STBC 0x008548b0 _$E57
// FUNCTION: STBC 0x008548c0 _$E61
// FUNCTION: STBC 0x008548d0 _$E65
// FUNCTION: STBC 0x008548e0 _$E69
// FUNCTION: STBC 0x008548f0 _$E91
// FUNCTION: STBC 0x00854900 _$E103
// FUNCTION: STBC 0x00854910 _$E107
// FUNCTION: STBC 0x00854920 _$E111
// FUNCTION: STBC 0x00854930 _$E115
// FUNCTION: STBC 0x00854940 _$E120
// FUNCTION: STBC 0x00854950 _$E126
// FUNCTION: STBC 0x00854960 _$E130
// FUNCTION: STBC 0x00854970 _$E134

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00854820 _$E146
// FUNCTION: STBC 0x00854840 _$E17
// FUNCTION: STBC 0x00854860 _$E15
// FUNCTION: STBC 0x00854870 _$E23
// FUNCTION: STBC 0x00854890 _$E21

/*
================
NiBezierTriangle3::ComputeWeights

Sets the weights of the ten control points at barycentric (u, v) from the
cubic Bernstein basis, and their derivatives with u and v when the patch
has normals.
================
*/
// FUNCTION: STBC 0x8545D0
void NiBezierTriangle3::ComputeWeights( float u, float v ) {
	float w = 1.0f - u - v;
	float u2 = u * u;
	float v2 = v * v;
	float w2 = w * w;
	float threeU2 = 3.0f * u2;
	float threeV2 = 3.0f * v2;
	float threeW2 = 3.0f * w2;
	float sixUV = 6.0f * u * v;

	weights[0] = w2 * w;
	weights[1] = threeW2 * u;
	weights[2] = threeU2 * w;
	weights[3] = u2 * u;
	weights[4] = threeW2 * v;
	weights[5] = sixUV * w;
	weights[6] = threeU2 * v;
	weights[7] = threeV2 * w;
	weights[8] = threeV2 * u;
	weights[9] = v2 * v;

	if ( normals ) {
		float sixWU = 6.0f * w * u;
		float sixWV = 6.0f * w * v;

		duWeight[0] = -threeW2;
		duWeight[1] = threeW2 - sixWU;
		duWeight[2] = sixWU - threeU2;
		duWeight[3] = threeU2;
		duWeight[4] = -sixWV;
		duWeight[5] = sixWV - sixUV;
		duWeight[6] = sixUV;
		duWeight[7] = -threeV2;
		duWeight[8] = threeV2;
		duWeight[9] = 0.0f;

		dvWeight[0] = -threeW2;
		dvWeight[1] = -sixWU;
		dvWeight[2] = -threeU2;
		dvWeight[3] = 0.0f;
		dvWeight[4] = threeW2 - sixWV;
		dvWeight[5] = sixWU - sixUV;
		dvWeight[6] = threeU2;
		dvWeight[7] = sixWV - threeV2;
		dvWeight[8] = sixUV;
		dvWeight[9] = threeV2;
	}
}
