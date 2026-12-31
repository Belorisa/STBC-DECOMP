// NiBezierTriangle4Slot43.cpp -- NiBezierTriangle4::ComputeWeights, in a unit of its own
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
// FUNCTION: STBC 0x00854980 _$E143
// FUNCTION: STBC 0x00854da0 _$E72
// FUNCTION: STBC 0x00854db0 _$E76
// FUNCTION: STBC 0x00854dc0 _$E80
// FUNCTION: STBC 0x00854dd0 _$E84
// FUNCTION: STBC 0x00854de0 _$E88
// FUNCTION: STBC 0x00854df0 _$E94
// FUNCTION: STBC 0x00854e00 _$E106
// FUNCTION: STBC 0x00854e10 _$E110
// FUNCTION: STBC 0x00854e20 _$E114
// FUNCTION: STBC 0x00854e30 _$E118
// FUNCTION: STBC 0x00854e40 _$E123
// FUNCTION: STBC 0x00854e50 _$E131
// FUNCTION: STBC 0x00854e60 _$E135
// FUNCTION: STBC 0x00854e70 _$E139

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00854d20 _$E151
// FUNCTION: STBC 0x00854d40 _$E17
// FUNCTION: STBC 0x00854d60 _$E15
// FUNCTION: STBC 0x00854d70 _$E23
// FUNCTION: STBC 0x00854d90 _$E21

/*
================
NiBezierTriangle4::ComputeWeights

Sets the weights of the fifteen control points at barycentric (u, v) from
the quartic Bernstein basis, and their derivatives with u and v when the
patch has normals.
================
*/
// FUNCTION: STBC 0x854990
void NiBezierTriangle4::ComputeWeights( float u, float v ) {
	float w = 1.0f - u - v;
	float u2 = u * u;
	float v2 = v * v;
	float w2 = w * w;
	float fourU3 = 4.0f * u2 * u;
	float fourV3 = 4.0f * v2 * v;
	float fourW3 = 4.0f * w2 * w;
	float twelveW2U = 12.0f * w2 * u;
	float twelveU2W = 12.0f * u2 * w;
	float twelveV2U = 12.0f * v2 * u;

	weights[0] = w2 * w2;
	weights[1] = fourW3 * u;
	weights[2] = 6.0f * w2 * u2;
	weights[3] = fourU3 * w;
	weights[4] = u2 * u2;
	weights[5] = fourW3 * v;
	weights[6] = twelveW2U * v;
	weights[7] = twelveU2W * v;
	weights[8] = fourU3 * v;
	weights[9] = 6.0f * w2 * v2;
	weights[10] = twelveV2U * w;
	weights[11] = 6.0f * v2 * u2;
	weights[12] = fourV3 * w;
	weights[13] = fourV3 * u;
	weights[14] = v2 * v2;

	if ( normals ) {
		float twelveW2V = 12.0f * w2 * v;
		float twelveWV2 = 12.0f * v2 * w;
		float twelveU2V = 12.0f * u2 * v;
		float twentyFourWUV = 24.0f * w * u * v;

		duWeight[0] = -fourW3;
		duWeight[1] = fourW3 - twelveW2U;
		duWeight[2] = twelveW2U - twelveU2W;
		duWeight[3] = twelveU2W - fourU3;
		duWeight[4] = fourU3;
		duWeight[5] = -twelveW2V;
		duWeight[6] = twelveW2V - twentyFourWUV;
		duWeight[7] = twentyFourWUV - twelveU2V;
		duWeight[8] = twelveU2V;
		duWeight[9] = -twelveWV2;
		duWeight[10] = twelveWV2 - twelveV2U;
		duWeight[11] = twelveV2U;
		duWeight[12] = -fourV3;
		duWeight[13] = fourV3;
		duWeight[14] = 0.0f;

		dvWeight[0] = -fourW3;
		dvWeight[1] = -twelveW2U;
		dvWeight[2] = -twelveU2W;
		dvWeight[3] = -fourU3;
		dvWeight[4] = 0.0f;
		dvWeight[5] = fourW3 - twelveW2V;
		dvWeight[6] = twelveW2U - twentyFourWUV;
		dvWeight[7] = twelveU2W - twelveU2V;
		dvWeight[8] = fourU3;
		dvWeight[9] = twelveW2V - twelveWV2;
		dvWeight[10] = twentyFourWUV - twelveV2U;
		dvWeight[11] = twelveU2V;
		dvWeight[12] = twelveWV2 - fourV3;
		dvWeight[13] = twelveV2U;
		dvWeight[14] = fourV3;
	}
}
