/*
===============================================================================

	DisplayModelExtraData.cpp

===============================================================================
*/

#include <iostream>

#include "DisplayModelExtraData.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00681080 _$E36
// FUNCTION: STBC 0x00681090 _$E33
// FUNCTION: STBC 0x006810a0 _$E35
// FUNCTION: STBC 0x006810b0 _$E34
// FUNCTION: STBC 0x006810c0 _$E42
// FUNCTION: STBC 0x006810d0 _$E39
// FUNCTION: STBC 0x006810e0 _$E41
// FUNCTION: STBC 0x006810f0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00681100 _$E75
// FUNCTION: STBC 0x00681110 _$E74
// FUNCTION: STBC 0x00681120 _$E79
// FUNCTION: STBC 0x00681130 _$E78

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00681050 _$E93
// FUNCTION: STBC 0x00681070 _$E92

// The NiRTTI's static initialiser, its exit-time thunk, the exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x00680fa0 _$E86
// FUNCTION: STBC 0x00680fb0 _$E82
// FUNCTION: STBC 0x00680fd0 _$E85
// FUNCTION: STBC 0x00680fe0 _$E83
// DATA: STBC 0x992D78 ?rtti@DisplayModelExtraData@@2VNiRTTI@@B
const NiRTTI DisplayModelExtraData::rtti( "DisplayModelExtraData", &NiExtraData::rtti );

/*
================
DisplayModelExtraData::DisplayModelExtraData
================
*/
// FUNCTION: STBC 0x00681000
DisplayModelExtraData::DisplayModelExtraData() {
}

/*
================
DisplayModelExtraData::~DisplayModelExtraData
================
*/
// FUNCTION: STBC 0x00681040
DisplayModelExtraData::~DisplayModelExtraData() {
}
