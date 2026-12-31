// NiBaryMorphKey.cpp -- TCB keys with a value per morph target

#include "NiBaryMorphKey.h"
// <new> declares operator delete throw(): the destructor below has no EH
// frame for its base, which it would get with delete assumed to throw.
#include "NiRTLib.h"
#include <new>

#include <string.h>

#include "NiInterpolation.h"
#include "NiStream.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x0079c550 _$E74
// FUNCTION: STBC 0x0079c570 _$E73
// FUNCTION: STBC 0x0079c580 _$E26
// FUNCTION: STBC 0x0079c590 _$E23
// FUNCTION: STBC 0x0079c5a0 _$E25
// FUNCTION: STBC 0x0079c5b0 _$E24
// FUNCTION: STBC 0x0079c5c0 _$E32
// FUNCTION: STBC 0x0079c5d0 _$E29
// FUNCTION: STBC 0x0079c5e0 _$E31
// FUNCTION: STBC 0x0079c5f0 _$E30

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0079c530 _$E8
// FUNCTION: STBC 0x0079c540 _$E7
// FUNCTION: STBC 0x0079c600 _$E35
// FUNCTION: STBC 0x0079c610 _$E34
// FUNCTION: STBC 0x0079c620 _$E38
// FUNCTION: STBC 0x0079c630 _$E37
// FUNCTION: STBC 0x0079c640 _$E41
// FUNCTION: STBC 0x0079c650 _$E40

/*
================
NiBaryMorphKey::RegisterLoader
================
*/
// FUNCTION: STBC 0x79BFC0
int NiBaryMorphKey::RegisterLoader() {
	static bool registered = false;
	if ( registered ) {
		return 0;
	}
	registered = true;
	createFunctions[BARYKEY] = Create;
	saveFunctions[BARYKEY] = Save;
	interpFunctions[BARYKEY] = Interpolate;
	equalFunctions[BARYKEY] = Equal;
	copyFunctions[BARYKEY] = Copy;
	fillDerivedValuesFunctions[BARYKEY] = FillDerivedValues;
	return 1;
}

/*
================
NiBaryMorphKey::NiBaryMorphKey

The key's own value is unused; the tangents are derived later.
================
*/
// FUNCTION: STBC 0x79C020
NiBaryMorphKey::NiBaryMorphKey( float time_, float tension_, float continuity_, float bias_, float *values_ )
	: NiMorphKey( time_, 0.0f, tension_, continuity_, bias_ ) {
	values = values_;
	dsValues = 0;
	ddValues = 0;
}

/*
================
NiBaryMorphKey::~NiBaryMorphKey
================
*/
// FUNCTION: STBC 0x79C060
NiBaryMorphKey::~NiBaryMorphKey() {
	delete [] values;
	delete [] dsValues;
	delete [] ddValues;
}

/*
================
NiBaryMorphKey::Equal
================
*/
// FUNCTION: STBC 0x79C090
bool NiBaryMorphKey::Equal( NiFloatKey *key0, NiFloatKey *key1, int numValues ) {
	if ( !NiMorphKey::Equal( key0, key1, numValues ) ) {
		return false;
	}

	NiBaryMorphKey *morphKey0 = (NiBaryMorphKey *)key0;
	NiBaryMorphKey *morphKey1 = (NiBaryMorphKey *)key1;
	unsigned int size = numValues * sizeof( float );
	if ( memcmp( morphKey0->values, morphKey1->values, size ) != 0 ) {
		return false;
	}
	if ( memcmp( morphKey0->dsValues, morphKey1->dsValues, size ) != 0 ) {
		return false;
	}
	if ( memcmp( morphKey0->ddValues, morphKey1->ddValues, size ) != 0 ) {
		return false;
	}
	return true;
}

/*
================
NiBaryMorphKey::SetValues
================
*/
// FUNCTION: STBC 0x79C100
void NiBaryMorphKey::SetValues( float *values_ ) {
	delete [] values;
	values = values_;
}

/*
================
NiBaryMorphKey::Copy
================
*/
// FUNCTION: STBC 0x79C120
NiFloatKey *NiBaryMorphKey::Copy( NiFloatKey *key, int numValues ) {
	NiBaryMorphKey *morphKey = (NiBaryMorphKey *)key;
	float *values = 0;
	unsigned int size = numValues * sizeof( float );
	if ( morphKey->values ) {
		values = new float[numValues];
		assert( values );
		memcpy( values, morphKey->values, size );
	}

	NiBaryMorphKey *copy = new NiBaryMorphKey( morphKey->time, morphKey->tension, morphKey->continuity, morphKey->bias, values );
	// BUG: a failed allocation of the copy is written to
	copy->value = morphKey->value;
	copy->dd = morphKey->dd;
	copy->ds = morphKey->ds;

	if ( morphKey->dsValues ) {
		copy->dsValues = new float[numValues];
		memcpy( copy->dsValues, morphKey->dsValues, size );
	} else {
		copy->dsValues = 0;
	}

	if ( morphKey->ddValues ) {
		copy->ddValues = new float[numValues];
		memcpy( copy->ddValues, morphKey->ddValues, size );
	} else {
		copy->ddValues = 0;
	}

	return copy;
}

/*
================
NiBaryMorphKey::FillDerivedValues

Derives the tangents of every value in turn: the keys' own value takes each
value of the keys around the one derived, and the TCB tangents are kept in
the arrays.
================
*/
// FUNCTION: STBC 0x79C220
void NiBaryMorphKey::FillDerivedValues( NiFloatKey **keys, unsigned int numKeys, int numValues ) {
	NiBaryMorphKey **morphKeys = (NiBaryMorphKey **)keys;
	if ( morphKeys && numKeys >= 2 ) {
		unsigned int i;
		for ( i = 0; i < numKeys; i++ ) {
			delete [] morphKeys[i]->dsValues;
			delete [] morphKeys[i]->ddValues;
			morphKeys[i]->dsValues = new float[numValues];
			assert( morphKeys[i]->dsValues );
			morphKeys[i]->ddValues = new float[numValues];
			assert( morphKeys[i]->ddValues );
		}

		for ( i = 0; i < (unsigned int)numValues; i++ ) {
			morphKeys[0]->value = morphKeys[0]->values[i];
			morphKeys[1]->value = morphKeys[1]->values[i];
			CalculateDVals( morphKeys[0], 2.0f * morphKeys[0]->value - morphKeys[1]->value, morphKeys[1]->value, 1.0f, 1.0f );
			morphKeys[0]->ddValues[i] = morphKeys[0]->dd;
			morphKeys[0]->dsValues[i] = morphKeys[0]->ds;

			unsigned int last = numKeys - 1;
			for ( unsigned int j = 1; j < last; j++ ) {
				morphKeys[j - 1]->value = morphKeys[j - 1]->values[i];
				morphKeys[j]->value = morphKeys[j]->values[i];
				morphKeys[j + 1]->value = morphKeys[j + 1]->values[i];
				CalculateDVals( morphKeys[j], morphKeys[j - 1]->value, morphKeys[j + 1]->value,
					morphKeys[j]->time - morphKeys[j - 1]->time, morphKeys[j + 1]->time - morphKeys[j]->time );
				morphKeys[j]->ddValues[i] = morphKeys[j]->dd;
				morphKeys[j]->dsValues[i] = morphKeys[j]->ds;
			}

			unsigned int previous = numKeys - 2;	// (name invented)
			morphKeys[previous]->value = morphKeys[previous]->values[i];
			morphKeys[last]->value = morphKeys[last]->values[i];
			CalculateDVals( morphKeys[last], morphKeys[previous]->value, 2.0f * morphKeys[last]->value - morphKeys[previous]->value, 1.0f, 1.0f );
			morphKeys[last]->ddValues[i] = morphKeys[last]->dd;
			morphKeys[last]->dsValues[i] = morphKeys[last]->ds;
		}
	}
}

/*
================
NiBaryMorphKey::Interpolate

A morph key's own value does not interpolate; its values do, through
InterpolateValues.
================
*/
// FUNCTION: STBC 0x79C3F0
float NiBaryMorphKey::Interpolate( float t, NiFloatKey *key0, NiFloatKey *key1 ) {
	assert( false );
	return 0.0f;
}

/*
================
NiBaryMorphKey::InterpolateValues
================
*/
// FUNCTION: STBC 0x79C400
float *NiBaryMorphKey::InterpolateValues( float t, NiBaryMorphKey *key0, NiBaryMorphKey *key1, unsigned int numValues ) {
	float *values = new float[numValues];
	assert( values );
	for ( unsigned int i = 0; i < numValues; i++ ) {
		values[i] = NiHermiteInterp( t, key0->values[i], key0->ddValues[i], key1->values[i], key1->dsValues[i] );
	}
	return values;
}

/*
================
NiBaryMorphKey::Create
================
*/
// FUNCTION: STBC 0x79C470
NiFloatKey *NiBaryMorphKey::Create( NiStream &stream, int numValues ) {
	NiBaryMorphKey *key = new NiBaryMorphKey;
	key->LoadBinary( stream, numValues );
	return key;
}

/*
================
NiBaryMorphKey::LoadBinary
================
*/
// FUNCTION: STBC 0x79C4B0
void NiBaryMorphKey::LoadBinary( NiStream &stream, int numValues ) {
	NiMorphKey::LoadBinary( stream, numValues );
	values = new float[numValues];
	assert( values );
	NiStreamLoadBinary( stream, values, numValues );
}

/*
================
NiBaryMorphKey::Save
================
*/
// FUNCTION: STBC 0x79C4F0
void NiBaryMorphKey::Save( NiStream &stream, NiFloatKey *key, int numValues ) {
	NiMorphKey::Save( stream, key, numValues );

	NiBaryMorphKey *morphKey = (NiBaryMorphKey *)key;
	NiStreamSaveBinary( stream, morphKey->values, numValues );
}
