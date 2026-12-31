/*
===============================================================================

	NiCubicMorphKey.h

	The float keys of key type NiFloatKey::CUBICKEY: TCB keys whose value
	is the index of a morph target. Interpolated as a whole, the value
	picks the two targets of the keys around the time and splits a weight
	of one between them along the TCB curve; the float value itself does
	not interpolate (zero). The class has the name of its file in
	AnimOnly.exe (NiAnimation\NiCubicMorphKey.cpp), whose asserts at lines
	57 and 68 are those of 0x79E0E0 and 0x79E0F0.

	Evidence: 0x79DFD0 fills entry 6 of the float key tables (so the
	tables hold seven entries); the key is 0x1C bytes, an
	NiMorphKey whose comparison, load and save it calls, with
	NiTCBFloatKey's tangents (0x79E030); the copy (0x79E0A0) converts the
	value to an int for the constructor (0x79E050), which stores it back
	as a float. NiMorphController's update (0x7A8880) calls the weight
	split (0x79E0F0) for these keys in place of NiBaryMorphKey's
	InterpolateValues.

===============================================================================
*/

#ifndef __NICUBICMORPHKEY_H__
#define __NICUBICMORPHKEY_H__

#include "NiMorphKey.h"
#include "NiStreamMacros.h"

class NiCubicMorphKey : public NiMorphKey {
public:
							NiCubicMorphKey() {}
							NiCubicMorphKey( float time_, float tension_, float continuity_, float bias_, int target );

	// fills in the CUBICKEY entries of the tables, once; 1 on the first
	// call (name invented)
	static int				RegisterLoader();

	// the CUBICKEY entries (names invented)
	static NiFloatKey *		Create( NiStream &stream, int unknown );
	static float			Interpolate( float t, NiFloatKey *key0, NiFloatKey *key1 );
	static void				FillDerivedValues( NiFloatKey **keys, unsigned int numKeys, int unknown );
	static bool				Equal( NiFloatKey *key0, NiFloatKey *key1, int unknown );
	static void				Save( NiStream &stream, NiFloatKey *key, int unknown );
	static NiFloatKey *		Copy( NiFloatKey *key, int unknown );

	// a new array of numValues target weights, zero but for the targets of
	// the two keys, which share a weight of one by the TCB curve at t
	// (name invented)
	static float *			InterpolateValues( float t, NiFloatKey *key0, NiFloatKey *key1, unsigned int numValues );

	void					LoadBinary( NiStream &stream, int unknown );
};

NiRegisterStream( NiCubicMorphKey );

#endif /* !__NICUBICMORPHKEY_H__ */
