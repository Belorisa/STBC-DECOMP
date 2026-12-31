// NiProvider_Info.cpp -- the Miles 3D providers

#include "NiRTLib.h"
#include <string.h>
#include "NiStream.h"
#include "NiProvider_Info.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiListener.h"
#include "NiObjectNET.h"
#include "NiProperty.h"
#include "NiSoundSystem.h"
#include "NiTimeController.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00790f00 _$E56
// FUNCTION: STBC 0x00790f10 _$E55
// FUNCTION: STBC 0x00790f20 _$E77
// FUNCTION: STBC 0x00790f30 _$E76
// FUNCTION: STBC 0x00790f40 _$E81
// FUNCTION: STBC 0x00790f50 _$E80
// FUNCTION: STBC 0x00790f60 _$E85
// FUNCTION: STBC 0x00790f70 _$E84
// FUNCTION: STBC 0x00790f80 _$E89
// FUNCTION: STBC 0x00790f90 _$E88
// FUNCTION: STBC 0x00790fa0 _$E95
// FUNCTION: STBC 0x00790fb0 _$E94
// FUNCTION: STBC 0x00790fc0 _$E99
// FUNCTION: STBC 0x00790fd0 _$E98
// FUNCTION: STBC 0x00790fe0 _$E104
// FUNCTION: STBC 0x00790ff0 _$E103

// The rtti's construction and exit destruction.
// FUNCTION: STBC 0x00790ca0 _$E110
// FUNCTION: STBC 0x00790cb0 _$E106
// FUNCTION: STBC 0x00790cd0 _$E109
// FUNCTION: STBC 0x00790ce0 _$E107

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x00790e50 _$E117
// FUNCTION: STBC 0x00790e70 _$E116
// FUNCTION: STBC 0x00790e80 _$E17
// FUNCTION: STBC 0x00790e90 _$E14
// FUNCTION: STBC 0x00790ea0 _$E16
// FUNCTION: STBC 0x00790eb0 _$E15
// FUNCTION: STBC 0x00790ec0 _$E23
// FUNCTION: STBC 0x00790ed0 _$E20
// FUNCTION: STBC 0x00790ee0 _$E22
// FUNCTION: STBC 0x00790ef0 _$E21

// DATA: STBC 0x99FE1C ?rtti@NiProvider_Info@@2VNiRTTI@@B
const NiRTTI NiProvider_Info::rtti( "NiProvider_Info", &NiObject::rtti );

/*
================
NiProvider_Info::NiProvider_Info
================
*/
// FUNCTION: STBC 0x790D00
NiProvider_Info::NiProvider_Info( const char *name_, HPROVIDER provider_ ) {
	name = new char[strlen( name_ ) + 1];
	const char *source = name_;
	char *dest = name;
	char c;
	do {
		c = *source++;
		*dest++ = c;
	} while ( c );
	provider = provider_;
	open = false;
}

/*
================
NiProvider_Info::~NiProvider_Info

Closes an open provider itself, as Close does: under the unit's /Ob1 a
call to Close stays out of line, and retail's destructor has the test and
the Miles call in place.
================
*/
// FUNCTION: STBC 0x790DA0
NiProvider_Info::~NiProvider_Info() {
	if ( open ) {
		AIL_close_3D_provider( provider );
		provider = 0;
	}
	delete [] name;
}

/*
================
NiProvider_Info::Open
================
*/
// FUNCTION: STBC 0x790DE0
bool NiProvider_Info::Open() {
	if ( AIL_open_3D_provider( provider ) == 0 ) {
		open = true;
		return true;
	}
	return false;
}

/*
================
NiProvider_Info::Close
================
*/
// FUNCTION: STBC 0x790E00
bool NiProvider_Info::Close() {
	if ( open ) {
		AIL_close_3D_provider( provider );
		provider = 0;
		return true;
	}
	return false;
}

/*
================
NiProvider_Info::GetActiveSampleCount
================
*/
// FUNCTION: STBC 0x790E30
int NiProvider_Info::GetActiveSampleCount() const {
	if ( !open ) {
		return 0;
	}
	return AIL_active_3D_sample_count( provider );
}
