// NiMorphKey.cpp -- TCB-laid-out float keys that do not interpolate

#include "NiMorphKey.h"
#include "NiRTLib.h"
#include <assert.h>

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x0079bed0 _$E45
// FUNCTION: STBC 0x0079bef0 _$E44
// FUNCTION: STBC 0x0079bf00 _$E26
// FUNCTION: STBC 0x0079bf10 _$E23
// FUNCTION: STBC 0x0079bf20 _$E25
// FUNCTION: STBC 0x0079bf30 _$E24
// FUNCTION: STBC 0x0079bf40 _$E32
// FUNCTION: STBC 0x0079bf50 _$E29
// FUNCTION: STBC 0x0079bf60 _$E31
// FUNCTION: STBC 0x0079bf70 _$E30

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0079beb0 _$E8
// FUNCTION: STBC 0x0079bec0 _$E7
// FUNCTION: STBC 0x0079bf80 _$E35
// FUNCTION: STBC 0x0079bf90 _$E34
// FUNCTION: STBC 0x0079bfa0 _$E38
// FUNCTION: STBC 0x0079bfb0 _$E37

/*
================
NiMorphKey::RegisterLoader
================
*/
// FUNCTION: STBC 0x79BDA0
int NiMorphKey::RegisterLoader() {
	static bool registered = false;
	if ( registered ) {
		return 0;
	}
	registered = true;
	createFunctions[MORPHKEY] = Create;
	saveFunctions[MORPHKEY] = Save;
	interpFunctions[MORPHKEY] = Interpolate;
	equalFunctions[MORPHKEY] = Equal;
	copyFunctions[MORPHKEY] = Copy;
	fillDerivedValuesFunctions[MORPHKEY] = FillDerivedValues;
	return 1;
}

/*
================
NiMorphKey::FillDerivedValues
================
*/
// FUNCTION: STBC 0x79BE00
void NiMorphKey::FillDerivedValues( NiFloatKey **keys, unsigned int numKeys, int unknown ) {
	assert( false );
}

/*
================
NiMorphKey::Copy
================
*/
// FUNCTION: STBC 0x79BE10
NiFloatKey *NiMorphKey::Copy( NiFloatKey *key, int unknown ) {
	return NiTCBFloatKey::Copy( key, unknown );
}

/*
================
NiMorphKey::Equal
================
*/
// FUNCTION: STBC 0x79BE30
bool NiMorphKey::Equal( NiFloatKey *key0, NiFloatKey *key1, int unknown ) {
	return NiTCBFloatKey::Equal( key0, key1, unknown );
}

/*
================
NiMorphKey::Interpolate

These keys stay at zero.
================
*/
// FUNCTION: STBC 0x79BE50
float NiMorphKey::Interpolate( float t, NiFloatKey *key0, NiFloatKey *key1 ) {
	assert( false );
	return 0.0f;
}

/*
================
NiMorphKey::Create

These keys are not read from a stream.
================
*/
// FUNCTION: STBC 0x79BE60
NiFloatKey *NiMorphKey::Create( NiStream &stream, int unknown ) {
	assert( false );
	return 0;
}

/*
================
NiMorphKey::LoadBinary
================
*/
// FUNCTION: STBC 0x79BE70
void NiMorphKey::LoadBinary( NiStream &stream, int unknown ) {
	NiTCBFloatKey::LoadBinary( stream, unknown );
}

/*
================
NiMorphKey::Save
================
*/
// FUNCTION: STBC 0x79BE90
void NiMorphKey::Save( NiStream &stream, NiFloatKey *key, int unknown ) {
	NiTCBFloatKey::Save( stream, key, unknown );
}
