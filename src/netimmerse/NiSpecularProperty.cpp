// NiSpecularProperty.cpp -- specular lighting on or off

#include "NiRTLib.h"
#include "NiSpecularProperty.h"
#include "NiStream.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00806a00 _$E101
// FUNCTION: STBC 0x00806a20 _$E17
// FUNCTION: STBC 0x00806a40 _$E15
// FUNCTION: STBC 0x00806a50 _$E23
// FUNCTION: STBC 0x00806a70 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00806a80 _$E56
// FUNCTION: STBC 0x00806a90 _$E60
// FUNCTION: STBC 0x00806aa0 _$E64
// FUNCTION: STBC 0x00806ab0 _$E68
// FUNCTION: STBC 0x00806ac0 _$E72
// FUNCTION: STBC 0x00806ad0 _$E77

// FUNCTION: STBC 0x008063c0 _$E83
// FUNCTION: STBC 0x008063e0 _$E80
// DATA: STBC 0x9A23B0 ?rtti@NiSpecularProperty@@2VNiRTTI@@B
const NiRTTI NiSpecularProperty::rtti( "NiSpecularProperty", &NiProperty::rtti );

/*
================
NiSpecularProperty::RegisterLoader
================
*/
// FUNCTION: STBC 0x806400 ?RegisterLoader@NiSpecularProperty@@SAHXZ
NiImplementRegister( NiSpecularProperty )

// FUNCTION: STBC 0x00806550 _$E89
// FUNCTION: STBC 0x00806570 _$E86
// DATA: STBC 0x9A23AC
NiPointer<NiSpecularProperty> NiSpecularProperty::defaultProperty;

/*
===============================================================================

	_NiSpecularPropertyInit (DamageTool.exe's name, as its object's)

	A file-scope object whose constructor creates the default property and
	whose destructor releases it.

===============================================================================
*/
class _NiSpecularPropertyInit {
public:
	// FUNCTION: STBC 0x8065D0 ??0_NiSpecularPropertyInit@@QAE@XZ
	_NiSpecularPropertyInit() { NiSpecularProperty::defaultProperty = new NiSpecularProperty; }
	~_NiSpecularPropertyInit() { NiSpecularProperty::defaultProperty = 0; }
};

// FUNCTION: STBC 0x008065b0 _$E94
// FUNCTION: STBC 0x00806670 _$E92
static _NiSpecularPropertyInit _NiSpecularPropertyInitObject;

/*
================
NiSpecularProperty::CreateClone

NiSpecularProperty has no members of its own to copy.
================
*/
// FUNCTION: STBC 0x8066A0
NiObject *NiSpecularProperty::CreateClone() {
	NiSpecularProperty *clone = new NiSpecularProperty;
	CopyMembers( clone );
	return clone;
}

/*
================
NiSpecularProperty::CopyMembers

NiSpecularProperty has no members of its own: NiProperty's are copied.
CreateClone expands it. The name is DamageTool.exe's (0x45E300).
================
*/
// FUNCTION: STBC 0x806710
void NiSpecularProperty::CopyMembers( NiSpecularProperty *dest ) {
	NiProperty::CopyMembers( dest );
}

/*
================
NiSpecularProperty::CreateFromStream

Creates the property and loads it, with a record for NiObjectNET's link
IDs.
================
*/
// FUNCTION: STBC 0x806720
void NiSpecularProperty::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiSpecularProperty *specular = new NiSpecularProperty;
	stream.SetLoadRecord( new NiSpecularProperty::LinkRecord );
	specular->LoadBinary( stream );
	object = specular;
}

/*
================
NiSpecularProperty::LoadBinary
================
*/
// FUNCTION: STBC 0x8067F0
void NiSpecularProperty::LoadBinary( NiStream &stream ) {
	NiProperty::LoadBinary( stream );
}

/*
================
NiSpecularProperty::LinkObject
================
*/
// FUNCTION: STBC 0x806800
void NiSpecularProperty::LinkObject( NiStream &stream ) {
	NiProperty::LinkObject( stream );
}

/*
================
NiSpecularProperty::RegisterStreamables
================
*/
// FUNCTION: STBC 0x806810
bool NiSpecularProperty::RegisterStreamables( NiStream &stream ) {
	return NiProperty::RegisterStreamables( stream );
}

/*
================
NiSpecularProperty::SaveBinary
================
*/
// FUNCTION: STBC 0x806820
void NiSpecularProperty::SaveBinary( NiStream &stream ) {
	NiProperty::SaveBinary( stream );
}

/*
================
NiSpecularProperty::IsEqual
================
*/
// FUNCTION: STBC 0x806830
bool NiSpecularProperty::IsEqual( NiObject *object ) {
	if ( !NiProperty::IsEqual( object ) ) {
		return false;
	}

	NiSpecularProperty *specular = (NiSpecularProperty *)object;
	if ( GetSpecular() != specular->GetSpecular() ) {
		return false;
	}
	return true;
}

/*
================
NiSpecularProperty::GetViewerStrings
================
*/
// FUNCTION: STBC 0x806860
void NiSpecularProperty::GetViewerStrings( NiTArray<char *> *strings ) {
	NiProperty::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_bSpec", GetSpecular() ) );
}
