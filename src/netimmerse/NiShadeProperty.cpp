// NiShadeProperty.cpp -- smooth or flat shading

#include "NiRTLib.h"
#include "NiShadeProperty.h"
#include "NiStream.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x008046e0 _$E101
// FUNCTION: STBC 0x00804700 _$E17
// FUNCTION: STBC 0x00804720 _$E15
// FUNCTION: STBC 0x00804730 _$E23
// FUNCTION: STBC 0x00804750 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00804760 _$E56
// FUNCTION: STBC 0x00804770 _$E60
// FUNCTION: STBC 0x00804780 _$E64
// FUNCTION: STBC 0x00804790 _$E68
// FUNCTION: STBC 0x008047a0 _$E72
// FUNCTION: STBC 0x008047f0 _$E77

// FUNCTION: STBC 0x008040a0 _$E83
// FUNCTION: STBC 0x008040c0 _$E80
// DATA: STBC 0x9A22F0 ?rtti@NiShadeProperty@@2VNiRTTI@@B
const NiRTTI NiShadeProperty::rtti( "NiShadeProperty", &NiProperty::rtti );

/*
================
NiShadeProperty::RegisterLoader
================
*/
// FUNCTION: STBC 0x8040E0 ?RegisterLoader@NiShadeProperty@@SAHXZ
NiImplementRegister( NiShadeProperty )

// FUNCTION: STBC 0x00804230 _$E89
// FUNCTION: STBC 0x00804250 _$E86
// DATA: STBC 0x9A22DC
NiPointer<NiShadeProperty> NiShadeProperty::defaultProperty;

/*
===============================================================================

	_NiShadePropertyInit (DamageTool.exe's name, as its object's)

	A file-scope object whose constructor creates the default property and
	whose destructor releases it.

===============================================================================
*/
class _NiShadePropertyInit {
public:
	// FUNCTION: STBC 0x8042B0 ??0_NiShadePropertyInit@@QAE@XZ
	_NiShadePropertyInit() { NiShadeProperty::defaultProperty = new NiShadeProperty; }
	~_NiShadePropertyInit() { NiShadeProperty::defaultProperty = 0; }
};

// FUNCTION: STBC 0x00804290 _$E94
// FUNCTION: STBC 0x00804350 _$E92
static _NiShadePropertyInit _NiShadePropertyInitObject;

/*
================
NiShadeProperty::CreateClone

NiShadeProperty has no members of its own to copy.
================
*/
// FUNCTION: STBC 0x804380
NiObject *NiShadeProperty::CreateClone() {
	NiShadeProperty *clone = new NiShadeProperty;
	CopyMembers( clone );
	return clone;
}

/*
================
NiShadeProperty::CopyMembers

NiShadeProperty has no members of its own: NiProperty's are copied.
CreateClone expands it. The name is DamageTool.exe's (0x45BFE0).
================
*/
// FUNCTION: STBC 0x8043F0
void NiShadeProperty::CopyMembers( NiShadeProperty *dest ) {
	NiProperty::CopyMembers( dest );
}

/*
================
NiShadeProperty::CreateFromStream

Creates the property and loads it, with a record for NiObjectNET's link
IDs.
================
*/
// FUNCTION: STBC 0x804400
void NiShadeProperty::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiShadeProperty *shade = new NiShadeProperty;
	stream.SetLoadRecord( new NiShadeProperty::LinkRecord );
	shade->LoadBinary( stream );
	object = shade;
}

/*
================
NiShadeProperty::LoadBinary
================
*/
// FUNCTION: STBC 0x8044D0
void NiShadeProperty::LoadBinary( NiStream &stream ) {
	NiProperty::LoadBinary( stream );
}

/*
================
NiShadeProperty::LinkObject
================
*/
// FUNCTION: STBC 0x8044E0
void NiShadeProperty::LinkObject( NiStream &stream ) {
	NiProperty::LinkObject( stream );
}

/*
================
NiShadeProperty::RegisterStreamables
================
*/
// FUNCTION: STBC 0x8044F0
bool NiShadeProperty::RegisterStreamables( NiStream &stream ) {
	return NiProperty::RegisterStreamables( stream );
}

/*
================
NiShadeProperty::SaveBinary
================
*/
// FUNCTION: STBC 0x804500
void NiShadeProperty::SaveBinary( NiStream &stream ) {
	NiProperty::SaveBinary( stream );
}

/*
================
NiShadeProperty::IsEqual
================
*/
// FUNCTION: STBC 0x804510
bool NiShadeProperty::IsEqual( NiObject *object ) {
	if ( !NiProperty::IsEqual( object ) ) {
		return false;
	}

	NiShadeProperty *shade = (NiShadeProperty *)object;
	if ( GetSmooth() != shade->GetSmooth() ) {
		return false;
	}
	return true;
}

/*
================
NiShadeProperty::GetViewerStrings
================
*/
// FUNCTION: STBC 0x804540
void NiShadeProperty::GetViewerStrings( NiTArray<char *> *strings ) {
	NiProperty::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_bSmooth", GetSmooth() ) );
}
