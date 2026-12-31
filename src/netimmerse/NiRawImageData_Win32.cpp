// NiRawImageData_Win32.cpp -- the pixel buffer of a raw image
//
// Retail keeps these two members apart from the rest of the class (0x8221F0,
// 0x822210, beside NiBoundingVolume and NiDrawableItem), out of reach of the
// inliner. The file name is AnimOnly.exe's: its Win32\NiRawImageData_Win32.cpp
// holds the debug copies of both (0x4578D0, 0x457914).

#include "NiRTLib.h"
#include "NiRawImageData.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00822220 _$E70
// FUNCTION: STBC 0x00822240 _$E17
// FUNCTION: STBC 0x00822260 _$E15
// FUNCTION: STBC 0x00822270 _$E23
// FUNCTION: STBC 0x00822290 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x008222a0 _$E56
// FUNCTION: STBC 0x008222b0 _$E63

/*
================
NiRawImageData::AllocateImage

The pixel buffer, of a size in bytes.
================
*/
// FUNCTION: STBC 0x8221F0
void NiRawImageData::AllocateImage( unsigned int size ) {
	data = new unsigned char[size];
	assert( data != NULL );
}

/*
================
NiRawImageData::FreeImage
================
*/
// FUNCTION: STBC 0x822210
void NiRawImageData::FreeImage() {
	delete [] data;
}
