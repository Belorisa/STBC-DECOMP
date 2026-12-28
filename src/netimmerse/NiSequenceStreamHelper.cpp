// NiSequenceStreamHelper.cpp -- the root of a keyframe sequence file

#include "NiRTLib.h"
#include "NiSequenceStreamHelper.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007b4770 _$E82
// FUNCTION: STBC 0x007b4790 _$E81
// FUNCTION: STBC 0x007b47a0 _$E17
// FUNCTION: STBC 0x007b47b0 _$E14
// FUNCTION: STBC 0x007b47c0 _$E16
// FUNCTION: STBC 0x007b47d0 _$E15
// FUNCTION: STBC 0x007b47e0 _$E23
// FUNCTION: STBC 0x007b47f0 _$E20
// FUNCTION: STBC 0x007b4800 _$E22
// FUNCTION: STBC 0x007b4810 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007b4820 _$E53
// FUNCTION: STBC 0x007b4830 _$E52
// FUNCTION: STBC 0x007b4840 _$E57
// FUNCTION: STBC 0x007b4850 _$E56
// FUNCTION: STBC 0x007b4860 _$E61
// FUNCTION: STBC 0x007b4870 _$E60
// FUNCTION: STBC 0x007b4880 _$E65
// FUNCTION: STBC 0x007b4890 _$E64
// FUNCTION: STBC 0x007b48e0 _$E69
// FUNCTION: STBC 0x007b48f0 _$E68

// FUNCTION: STBC 0x007b44a0 _$E75
// FUNCTION: STBC 0x007b44b0 _$E71
// FUNCTION: STBC 0x007b44d0 _$E74
// FUNCTION: STBC 0x007b44e0 _$E72
// DATA: STBC 0x9A0808 ?rtti@NiSequenceStreamHelper@@2VNiRTTI@@B
const NiRTTI NiSequenceStreamHelper::rtti( "NiSequenceStreamHelper", &NiObjectNET::rtti );

/*
================
NiSequenceStreamHelper::RegisterLoader
================
*/
// FUNCTION: STBC 0x7B4500 ?RegisterLoader@NiSequenceStreamHelper@@SAHXZ
NiImplementRegister( NiSequenceStreamHelper )

/*
================
NiSequenceStreamHelper::CreateFromStream
================
*/
// FUNCTION: STBC 0x7B4650
void NiSequenceStreamHelper::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiSequenceStreamHelper *helper = new NiSequenceStreamHelper;
	stream.SetLoadRecord( new NiSequenceStreamHelper::LinkRecord );
	helper->LoadBinary( stream );
	object = helper;
}

/*
================
NiSequenceStreamHelper::LoadBinary
================
*/
// FUNCTION: STBC 0x7B4720
void NiSequenceStreamHelper::LoadBinary( NiStream &stream ) {
	NiObjectNET::LoadBinary( stream );
}

/*
================
NiSequenceStreamHelper::LinkObject
================
*/
// FUNCTION: STBC 0x7B4730
void NiSequenceStreamHelper::LinkObject( NiStream &stream ) {
	NiObjectNET::LinkObject( stream );
}

/*
================
NiSequenceStreamHelper::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7B4740
bool NiSequenceStreamHelper::RegisterStreamables( NiStream &stream ) {
	return NiObjectNET::RegisterStreamables( stream );
}

/*
================
NiSequenceStreamHelper::SaveBinary
================
*/
// FUNCTION: STBC 0x7B4750
void NiSequenceStreamHelper::SaveBinary( NiStream &stream ) {
	NiObjectNET::SaveBinary( stream );
}

/*
================
NiSequenceStreamHelper::IsEqual
================
*/
// FUNCTION: STBC 0x7B4760
bool NiSequenceStreamHelper::IsEqual( NiObject *object ) {
	return NiObjectNET::IsEqual( object );
}
