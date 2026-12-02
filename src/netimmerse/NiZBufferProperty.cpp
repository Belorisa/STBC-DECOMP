// NiZBufferProperty.cpp -- the depth test and depth writes

#include "NiRTLib.h"
#include "NiZBufferProperty.h"
#include "NiStream.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x008114c0 _$E82
// FUNCTION: STBC 0x008114e0 _$E17
// FUNCTION: STBC 0x00811500 _$E15
// FUNCTION: STBC 0x00811510 _$E23
// FUNCTION: STBC 0x00811530 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00811540 _$E37
// FUNCTION: STBC 0x00811550 _$E41
// FUNCTION: STBC 0x00811560 _$E45
// FUNCTION: STBC 0x00811570 _$E49
// FUNCTION: STBC 0x00811580 _$E53
// FUNCTION: STBC 0x00811590 _$E58

// FUNCTION: STBC 0x00810e40 _$E64
// FUNCTION: STBC 0x00810e60 _$E61
// DATA: STBC 0x9A27E8 ?rtti@NiZBufferProperty@@2VNiRTTI@@B
const NiRTTI NiZBufferProperty::rtti( "NiZBufferProperty", &NiProperty::rtti );

/*
================
NiZBufferProperty::RegisterLoader
================
*/
// FUNCTION: STBC 0x810E80 ?RegisterLoader@NiZBufferProperty@@SAHXZ
NiImplementRegister( NiZBufferProperty )

// FUNCTION: STBC 0x00810fd0 _$E70
// FUNCTION: STBC 0x00810ff0 _$E67
// DATA: STBC 0x9A27D4
NiPointer<NiZBufferProperty> NiZBufferProperty::defaultProperty;

/*
===============================================================================

	_NiZBufferPropertyInit (DamageTool.exe's name)

	A file-scope object whose constructor creates the default property and
	whose destructor releases it.

===============================================================================
*/
class _NiZBufferPropertyInit {
public:
	// FUNCTION: STBC 0x811050 ??0_NiZBufferPropertyInit@@QAE@XZ
	_NiZBufferPropertyInit() { NiZBufferProperty::defaultProperty = new NiZBufferProperty; }
	~_NiZBufferPropertyInit() { NiZBufferProperty::defaultProperty = 0; }
};

// FUNCTION: STBC 0x00811030 _$E75
// FUNCTION: STBC 0x008110f0 _$E73
static _NiZBufferPropertyInit init;

/*
================
NiZBufferProperty::CreateClone

NiZBufferProperty has no members of its own to copy.
================
*/
// FUNCTION: STBC 0x811120
NiObject *NiZBufferProperty::CreateClone() {
	NiZBufferProperty *clone = new NiZBufferProperty;
	CopyMembers( clone );
	return clone;
}

/*
================
NiZBufferProperty::CopyMembers

NiZBufferProperty has no members of its own: NiProperty's are copied.
CreateClone expands it. The name is DamageTool.exe's, as for the other properties' copies.
================
*/
// FUNCTION: STBC 0x811190
void NiZBufferProperty::CopyMembers( NiZBufferProperty *dest ) {
	NiProperty::CopyMembers( dest );
}

/*
================
NiZBufferProperty::CreateFromStream

Creates the property and loads it, with a record for NiObjectNET's link
IDs.
================
*/
// FUNCTION: STBC 0x8111A0
void NiZBufferProperty::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiZBufferProperty *zbuffer = new NiZBufferProperty;
	stream.SetLoadRecord( new NiZBufferProperty::LinkRecord );
	zbuffer->LoadBinary( stream );
	object = zbuffer;
}

/*
================
NiZBufferProperty::LoadBinary
================
*/
// FUNCTION: STBC 0x811270
void NiZBufferProperty::LoadBinary( NiStream &stream ) {
	NiProperty::LoadBinary( stream );
}

/*
================
NiZBufferProperty::LinkObject
================
*/
// FUNCTION: STBC 0x811280
void NiZBufferProperty::LinkObject( NiStream &stream ) {
	NiProperty::LinkObject( stream );
}

/*
================
NiZBufferProperty::RegisterStreamables
================
*/
// FUNCTION: STBC 0x811290
bool NiZBufferProperty::RegisterStreamables( NiStream &stream ) {
	return NiProperty::RegisterStreamables( stream );
}

/*
================
NiZBufferProperty::SaveBinary
================
*/
// FUNCTION: STBC 0x8112A0
void NiZBufferProperty::SaveBinary( NiStream &stream ) {
	NiProperty::SaveBinary( stream );
}

/*
================
NiZBufferProperty::IsEqual
================
*/
// FUNCTION: STBC 0x8112B0
bool NiZBufferProperty::IsEqual( NiObject *object ) {
	if ( !NiProperty::IsEqual( object ) ) {
		return false;
	}

	NiZBufferProperty *zbuffer = (NiZBufferProperty *)object;
	if ( GetZBufferTest() != zbuffer->GetZBufferTest()
		|| GetZBufferWrite() != zbuffer->GetZBufferWrite() ) {
		return false;
	}
	return true;
}

/*
================
NiZBufferProperty::GetViewerStrings
================
*/
// FUNCTION: STBC 0x8112F0
void NiZBufferProperty::GetViewerStrings( NiTArray<char *> *strings ) {
	NiProperty::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_bZTest", GetZBufferTest() ) );
	strings->Add( NiGetViewerString( "m_bZWrite", GetZBufferWrite() ) );
}
