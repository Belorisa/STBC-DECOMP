// NiBoundingVolume.cpp -- the collision dispatch of the alternate bounding volumes

#include "NiRTLib.h"
#include "NiBoundingVolume.h"
#include "NiBound.h"
#include "NiStream.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00822170 _$E70
// FUNCTION: STBC 0x00822190 _$E17
// FUNCTION: STBC 0x008221b0 _$E15
// FUNCTION: STBC 0x008221c0 _$E23
// FUNCTION: STBC 0x008221e0 _$E21

// DATA: STBC 0x9A2CE4 ?loaders@NiBoundingVolume@@2PAP6APAV1@AAVNiStream@@@ZA
NiBoundingVolume::LoadFunction NiBoundingVolume::loaders[MAX_TYPES];
// DATA: STBC 0x9A2CFC
NiBoundingVolume::TestFunction *NiBoundingVolume::testFuncTable;
// DATA: STBC 0x9A2D00
NiBoundingVolume::FindFunction *NiBoundingVolume::findFuncTable;
// DATA: STBC 0x9A2D04
NiBoundingVolume::TestTriFunction *NiBoundingVolume::triTestFuncTable;
// DATA: STBC 0x9A2D08
NiBoundingVolume::FindTriFunction *NiBoundingVolume::triFindFuncTable;
// DATA: STBC 0x9A2D0C
NiBoundingVolume::SphereFunction NiBoundingVolume::sphereFunction;
// DATA: STBC 0x9A2D10
NiBoundingVolume::DataFunction NiBoundingVolume::dataFunction;

/*
================
NiBoundingVolume::TestIntersect
================
*/
// FUNCTION: STBC 0x821EA0
bool NiBoundingVolume::TestIntersect( float deltaTime, const NiBoundingVolume &volume0, const NiPoint3 &velocity0,
	const NiBoundingVolume &volume1, const NiPoint3 &velocity1 ) {
	TestFunction test = testFuncTable[volume0.GetType() * MAX_TYPES + volume1.GetType()];
	bool swapped = false;	// (name invented)
	if ( !test ) {
		test = testFuncTable[volume1.GetType() * MAX_TYPES + volume0.GetType()];
		swapped = true;
	}
	assert( test );
	if ( test ) {
		if ( swapped ) {
			return test( deltaTime, volume1, velocity1, volume0, velocity0 );
		} else {
			return test( deltaTime, volume0, velocity0, volume1, velocity1 );
		}
	}
	return false;
}

/*
================
NiBoundingVolume::FindIntersect
================
*/
// FUNCTION: STBC 0x821F30
bool NiBoundingVolume::FindIntersect( float deltaTime, const NiBoundingVolume &volume0, const NiPoint3 &velocity0,
	const NiBoundingVolume &volume1, const NiPoint3 &velocity1, float &time, NiPoint3 &point,
	bool calcNormals, NiPoint3 &normal0, NiPoint3 &normal1 ) {
	FindFunction find = findFuncTable[volume0.GetType() * MAX_TYPES + volume1.GetType()];
	bool swapped = false;	// (name invented)
	if ( !find ) {
		find = findFuncTable[volume1.GetType() * MAX_TYPES + volume0.GetType()];
		swapped = true;
	}
	assert( find );
	if ( find ) {
		if ( swapped ) {
			return find( deltaTime, volume1, velocity1, volume0, velocity0, time, point, calcNormals, normal1, normal0 );
		} else {
			return find( deltaTime, volume0, velocity0, volume1, velocity1, time, point, calcNormals, normal0, normal1 );
		}
	}
	return false;
}

/*
================
NiBoundingVolume::TestTriIntersect
================
*/
// FUNCTION: STBC 0x821FF0
bool NiBoundingVolume::TestTriIntersect( float deltaTime, const NiBoundingVolume &volume, const NiPoint3 &velocity0,
	const NiPoint3 &vertex0, const NiPoint3 &vertex1, const NiPoint3 &vertex2, const NiPoint3 &velocity1 ) {
	TestTriFunction test = triTestFuncTable[volume.GetType()];
	assert( test );
	if ( test ) {
		return test( deltaTime, volume, velocity0, vertex0, vertex1, vertex2, velocity1 );
	}
	return false;
}

/*
================
NiBoundingVolume::FindTriIntersect
================
*/
// FUNCTION: STBC 0x822040
bool NiBoundingVolume::FindTriIntersect( float deltaTime, const NiBoundingVolume &volume, const NiPoint3 &velocity0,
	const NiPoint3 &vertex0, const NiPoint3 &vertex1, const NiPoint3 &vertex2, const NiPoint3 &velocity1,
	float &time, NiPoint3 &point, bool calcNormals, NiPoint3 &normal0, NiPoint3 &normal1 ) {
	FindTriFunction find = triFindFuncTable[volume.GetType()];
	assert( find );
	if ( find ) {
		return find( deltaTime, volume, velocity0, vertex0, vertex1, vertex2, velocity1, time, point, calcNormals, normal0, normal1 );
	}
	return false;
}

/*
================
NiBoundingVolume::ConvertToSphereBV
================
*/
// FUNCTION: STBC 0x8220A0
NiBoundingVolume *NiBoundingVolume::ConvertToSphereBV( const NiBound &bound ) {
	if ( sphereFunction ) {
		return sphereFunction( bound.GetRadius(), bound.GetCenter() );
	}
	return 0;
}

/*
================
NiBoundingVolume::ConvertToBoxBV
================
*/
// FUNCTION: STBC 0x8220D0
NiBoundingVolume *NiBoundingVolume::ConvertToBoxBV( unsigned short count, const NiPoint3 *points ) {
	if ( dataFunction ) {
		return dataFunction( count, points );
	}
	return 0;
}

/*
================
NiBoundingVolume::CreateFromStream

The type, then the volume its loader reads; NULL for a type out of range.
================
*/
// FUNCTION: STBC 0x8220F0
NiBoundingVolume *NiBoundingVolume::CreateFromStream( NiStream &stream ) {
	int type;
	NiStreamLoadBinary( stream, type );
	assert( type != -1 && type < MAX_TYPES );
	if ( type < 0 || type >= MAX_TYPES ) {
		return 0;
	}
	LoadFunction load = loaders[type];
	assert( load );
	return load( stream );
}

/*
================
NiBoundingVolume::LoadBinary

The type was read by CreateFromStream.
================
*/
// FUNCTION: STBC 0x822130
void NiBoundingVolume::LoadBinary( NiStream &stream ) {
}

/*
================
NiBoundingVolume::SaveBinary

The type, which CreateFromStream reads back.
================
*/
// FUNCTION: STBC 0x822140
void NiBoundingVolume::SaveBinary( NiStream &stream ) {
	int type = GetType();
	NiStreamSaveBinary( stream, type );
}
