// NiCubicMorphKey.cpp -- TCB float keys that pick a morph target

#include "NiCubicMorphKey.h"
#include "NiRTLib.h"
#include <assert.h>
#include <string.h>

#include "NiInterpolation.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x0079e200 _$E48
// FUNCTION: STBC 0x0079e220 _$E47
// FUNCTION: STBC 0x0079e230 _$E26
// FUNCTION: STBC 0x0079e240 _$E23
// FUNCTION: STBC 0x0079e250 _$E25
// FUNCTION: STBC 0x0079e260 _$E24
// FUNCTION: STBC 0x0079e270 _$E32
// FUNCTION: STBC 0x0079e280 _$E29
// FUNCTION: STBC 0x0079e290 _$E31
// FUNCTION: STBC 0x0079e2a0 _$E30

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0079e1e0 _$E8
// FUNCTION: STBC 0x0079e1f0 _$E7
// FUNCTION: STBC 0x0079e2b0 _$E35
// FUNCTION: STBC 0x0079e2c0 _$E34
// FUNCTION: STBC 0x0079e2d0 _$E38
// FUNCTION: STBC 0x0079e2e0 _$E37
// FUNCTION: STBC 0x0079e2f0 _$E41
// FUNCTION: STBC 0x0079e300 _$E40

/*
================
NiCubicMorphKey::RegisterLoader
================
*/
// FUNCTION: STBC 0x79DFD0
int NiCubicMorphKey::RegisterLoader() {
	static bool registered = false;
	if ( registered ) {
		return 0;
	}
	registered = true;
	createFunctions[CUBICKEY] = Create;
	saveFunctions[CUBICKEY] = Save;
	interpFunctions[CUBICKEY] = Interpolate;
	equalFunctions[CUBICKEY] = Equal;
	copyFunctions[CUBICKEY] = Copy;
	fillDerivedValuesFunctions[CUBICKEY] = FillDerivedValues;
	return 1;
}

/*
================
NiCubicMorphKey::FillDerivedValues

The TCB tangents of the target indices.
================
*/
// FUNCTION: STBC 0x79E030
void NiCubicMorphKey::FillDerivedValues( NiFloatKey **keys, unsigned int numKeys, int unknown ) {
	NiTCBFloatKey::FillDerivedValues( keys, numKeys, unknown );
}

/*
================
NiCubicMorphKey::NiCubicMorphKey
================
*/
// FUNCTION: STBC 0x79E050
NiCubicMorphKey::NiCubicMorphKey( float time_, float tension_, float continuity_, float bias_, int target ) {
	time = time_;
	tension = tension_;
	value = (float)target;
	continuity = continuity_;
	bias = bias_;
}

/*
================
NiCubicMorphKey::Equal
================
*/
// FUNCTION: STBC 0x79E080
bool NiCubicMorphKey::Equal( NiFloatKey *key0, NiFloatKey *key1, int unknown ) {
	return NiMorphKey::Equal( key0, key1, unknown );
}

/*
================
NiCubicMorphKey::Copy
================
*/
// FUNCTION: STBC 0x79E0A0
NiFloatKey *NiCubicMorphKey::Copy( NiFloatKey *key, int unknown ) {
	NiCubicMorphKey *source = (NiCubicMorphKey *)key;
	NiCubicMorphKey *copy = new NiCubicMorphKey( source->time, source->tension, source->continuity, source->bias, (int)source->value );
	return copy;
}

/*
================
NiCubicMorphKey::Interpolate

The target index does not interpolate as a float; InterpolateValues
splits the weight instead.
================
*/
// FUNCTION: STBC 0x79E0E0
float NiCubicMorphKey::Interpolate( float t, NiFloatKey *key0, NiFloatKey *key1 ) {
	assert( false );
	return 0.0f;
}

/*
================
NiCubicMorphKey::InterpolateValues
================
*/
// FUNCTION: STBC 0x79E0F0
float *NiCubicMorphKey::InterpolateValues( float t, NiFloatKey *key0, NiFloatKey *key1, unsigned int numValues ) {
	float *results = new float[numValues];
	assert( results );
	memset( results, 0, numValues * sizeof( float ) );
	float weight = NiHermiteInterp( t, key0->value, ( (NiCubicMorphKey *)key0 )->dd, key1->value, ( (NiCubicMorphKey *)key1 )->ds );
	weight = ( weight - key0->value ) / ( key1->value - key0->value );
	results[(int)key0->value] = 1.0f - weight;
	results[(int)key1->value] = weight;
	return results;
}

/*
================
NiCubicMorphKey::Create
================
*/
// FUNCTION: STBC 0x79E170
NiFloatKey *NiCubicMorphKey::Create( NiStream &stream, int unknown ) {
	NiCubicMorphKey *key = new NiCubicMorphKey;
	key->LoadBinary( stream, unknown );
	return key;
}

/*
================
NiCubicMorphKey::LoadBinary
================
*/
// FUNCTION: STBC 0x79E1A0
void NiCubicMorphKey::LoadBinary( NiStream &stream, int unknown ) {
	NiMorphKey::LoadBinary( stream, unknown );
}

/*
================
NiCubicMorphKey::Save
================
*/
// FUNCTION: STBC 0x79E1C0
void NiCubicMorphKey::Save( NiStream &stream, NiFloatKey *key, int unknown ) {
	NiMorphKey::Save( stream, key, unknown );
}
