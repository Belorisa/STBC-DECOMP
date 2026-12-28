// NiMath.cpp -- NetImmerse math constants and fast approximations

#include "NiRTLib.h"
#include <float.h>

#include "NiMath.h"

// NI_TWO_PI's dynamic initialiser.
// FUNCTION: STBC 0x00812d70 _$E29

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00812eb0 _$E36
// FUNCTION: STBC 0x00812ed0 _$E17
// FUNCTION: STBC 0x00812ef0 _$E15
// FUNCTION: STBC 0x00812f00 _$E23
// FUNCTION: STBC 0x00812f20 _$E21

// DATA: STBC 0x89A730 ?NI_INFINITY@@3MB
const float NI_INFINITY = FLT_MAX;

// One declaration: retail's single initialiser (0x812D40) stores pi and
// multiplies the value still loaded by one half, and the SDK's debug build
// (AnimOnly.exe) has one initialiser for the two as well, computing
// 0.5f * NI_PI from the stored value.
// DATA: STBC 0x9A28D4 ?NI_PI@@3MB
// DATA: STBC 0x9A28CC ?NI_HALF_PI@@3MB
// FUNCTION: STBC 0x00812d40 _$E26
const float NI_PI = (float)( 4.0 * atan( 1.0 ) ), NI_HALF_PI = 0.5f * NI_PI;
// DATA: STBC 0x9A28D0 ?NI_TWO_PI@@3MB
const float NI_TWO_PI = 2.0f * NI_PI;

/*
================
NiFastATan2

atan2 from a fifth-order polynomial in the smaller ratio (Abramowitz and
Stegun 4.4.49), folded into the right quadrant.
================
*/
// FUNCTION: STBC 0x812D80
float NiFastATan2( float y, float x ) {
	if ( x == 0.0f && y == 0.0f ) {
		return 0.0f;
	}

	float offset = 0.0f;
	float ratio;
	if ( NiAbs( y ) > NiAbs( x ) ) {
		ratio = x / y;
		if ( ratio > 0.0f ) {
			offset = NI_HALF_PI;
		} else if ( ratio < 0.0f ) {
			offset = -NI_HALF_PI;
		}
	} else {
		ratio = y / x;
	}

	float ratioSqr = ratio * ratio;
	float angle = 0.0208351f;
	angle *= ratioSqr;
	angle -= 0.0851330f;
	angle *= ratioSqr;
	angle += 0.1801410f;
	angle *= ratioSqr;
	angle -= 0.3302995f;
	angle *= ratioSqr;
	angle += 0.9998660f;
	angle *= ratio;
	if ( offset != 0.0f ) {
		angle = offset - angle;
	}

	if ( y < 0.0f && x < 0.0f ) {
		angle -= NI_PI;
	}
	if ( y > 0.0f && x < 0.0f ) {
		angle += NI_PI;
	}
	return angle;
}
