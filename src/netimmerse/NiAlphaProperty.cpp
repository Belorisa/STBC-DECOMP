// NiAlphaProperty.cpp -- alpha blending and alpha testing

#include "NiRTLib.h"
#include <stdio.h>
#include <string.h>

#include "NiAlphaProperty.h"
#include "NiStream.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007ec8d0 _$E101
// FUNCTION: STBC 0x007ec8f0 _$E17
// FUNCTION: STBC 0x007ec910 _$E15
// FUNCTION: STBC 0x007ec920 _$E23
// FUNCTION: STBC 0x007ec940 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007ec950 _$E56
// FUNCTION: STBC 0x007ec960 _$E60
// FUNCTION: STBC 0x007ec970 _$E64
// FUNCTION: STBC 0x007ec980 _$E68
// FUNCTION: STBC 0x007ec990 _$E72
// FUNCTION: STBC 0x007ec9a0 _$E77

// FUNCTION: STBC 0x007ec040 _$E83
// FUNCTION: STBC 0x007ec060 _$E80
// DATA: STBC 0x9A1A10 ?rtti@NiAlphaProperty@@2VNiRTTI@@B
const NiRTTI NiAlphaProperty::rtti( "NiAlphaProperty", &NiProperty::rtti );

/*
================
NiAlphaProperty::RegisterLoader
================
*/
// FUNCTION: STBC 0x7EC080 ?RegisterLoader@NiAlphaProperty@@SAHXZ
NiImplementRegister( NiAlphaProperty )

// FUNCTION: STBC 0x007ec1d0 _$E89
// FUNCTION: STBC 0x007ec1f0 _$E86
// DATA: STBC 0x9A19F8
NiPointer<NiAlphaProperty> NiAlphaProperty::defaultProperty;

/*
===============================================================================

	_NiAlphaPropertyInit (DamageTool.exe's name, as its object's)

	A file-scope object whose constructor creates the default property and
	whose destructor releases it.

===============================================================================
*/
class _NiAlphaPropertyInit {
public:
	// FUNCTION: STBC 0x7EC250 ??0_NiAlphaPropertyInit@@QAE@XZ
	_NiAlphaPropertyInit() { NiAlphaProperty::defaultProperty = new NiAlphaProperty; }
	~_NiAlphaPropertyInit() { NiAlphaProperty::defaultProperty = 0; }
};

// FUNCTION: STBC 0x007ec230 _$E94
// FUNCTION: STBC 0x007ec2f0 _$E92
static _NiAlphaPropertyInit _NiAlphaPropertyInitObject;

/*
================
NiAlphaProperty::CreateClone
================
*/
// FUNCTION: STBC 0x7EC320
NiObject *NiAlphaProperty::CreateClone() {
	NiAlphaProperty *clone = new NiAlphaProperty;
	CopyMembers( clone );
	return clone;
}

/*
================
NiAlphaProperty::CopyMembers
================
*/
// FUNCTION: STBC 0x7EC3A0
void NiAlphaProperty::CopyMembers( NiAlphaProperty *dest ) {
	NiProperty::CopyMembers( dest );
	dest->testRef = testRef;
}

/*
================
NiAlphaProperty::CreateFromStream

Creates the property and loads it, with a record for NiObjectNET's link
IDs.
================
*/
// FUNCTION: STBC 0x7EC3C0
void NiAlphaProperty::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiAlphaProperty *alpha = new NiAlphaProperty;
	stream.SetLoadRecord( new NiAlphaProperty::LinkRecord );
	alpha->LoadBinary( stream );
	object = alpha;
}

/*
================
NiAlphaProperty::LoadBinary
================
*/
// FUNCTION: STBC 0x7EC4C0
void NiAlphaProperty::LoadBinary( NiStream &stream ) {
	NiProperty::LoadBinary( stream );
	NiStreamLoadBinary( stream, testRef );
}

/*
================
NiAlphaProperty::LinkObject
================
*/
// FUNCTION: STBC 0x7EC4F0
void NiAlphaProperty::LinkObject( NiStream &stream ) {
	NiProperty::LinkObject( stream );
}

/*
================
NiAlphaProperty::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7EC500
bool NiAlphaProperty::RegisterStreamables( NiStream &stream ) {
	return NiProperty::RegisterStreamables( stream );
}

/*
================
NiAlphaProperty::SaveBinary
================
*/
// FUNCTION: STBC 0x7EC510
void NiAlphaProperty::SaveBinary( NiStream &stream ) {
	NiProperty::SaveBinary( stream );
	NiStreamSaveBinary( stream, testRef );
}

/*
================
NiAlphaProperty::IsEqual
================
*/
// FUNCTION: STBC 0x7EC540
bool NiAlphaProperty::IsEqual( NiObject *object ) {
	if ( !NiProperty::IsEqual( object ) ) {
		return false;
	}

	NiAlphaProperty *alpha = (NiAlphaProperty *)object;
	if ( GetAlphaBlending() != alpha->GetAlphaBlending()
		|| GetSrcBlendMode() != alpha->GetSrcBlendMode()
		|| GetDestBlendMode() != alpha->GetDestBlendMode()
		|| GetAlphaTesting() != alpha->GetAlphaTesting()
		|| GetTestMode() != alpha->GetTestMode()
		|| GetTestRef() != alpha->GetTestRef() ) {
		return false;
	}
	return true;
}

/*
================
NiAlphaProperty::GetViewerStrings

The blending flag and the destination factor; the source factor and the
test are left out.
================
*/
// FUNCTION: STBC 0x7EC5B0
void NiAlphaProperty::GetViewerStrings( NiTArray<char *> *strings ) {
	NiProperty::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_bAlpha", GetAlphaBlending() ) );
	strings->Add( GetViewerString( "m_destBlend", GetDestBlendMode() ) );
}

/*
================
NiAlphaProperty::GetViewerString
================
*/
// FUNCTION: STBC 0x7EC780
char *NiAlphaProperty::GetViewerString( const char *prefix, AlphaFunction mode ) {
	char *string = new char[strlen( prefix ) + 22];
	switch ( mode ) {
	case ALPHA_ONE:
		sprintf( string, "%s = ALPHA_ONE", prefix );
		break;
	case ALPHA_ZERO:
		sprintf( string, "%s = ALPHA_ZERO", prefix );
		break;
	case ALPHA_SRCCOLOR:
		sprintf( string, "%s = ALPHA_SRCCOLOR", prefix );
		break;
	case ALPHA_INVSRCCOLOR:
		sprintf( string, "%s = ALPHA_INVSRCCOLOR", prefix );
		break;
	case ALPHA_DESTCOLOR:
		sprintf( string, "%s = ALPHA_DESTCOLOR", prefix );
		break;
	case ALPHA_INVDESTCOLOR:
		sprintf( string, "%s = ALPHA_INVDESTCOLOR", prefix );
		break;
	case ALPHA_SRCALPHA:
		sprintf( string, "%s = ALPHA_SRCALPHA", prefix );
		break;
	case ALPHA_INVSRCALPHA:
		sprintf( string, "%s = ALPHA_INVSRCALPHA", prefix );
		break;
	case ALPHA_DESTALPHA:
		sprintf( string, "%s = ALPHA_DESTALPHA", prefix );
		break;
	case ALPHA_INVDESTALPHA:
		sprintf( string, "%s = ALPHA_INVDESTALPHA", prefix );
		break;
	case ALPHA_SRCALPHASAT:
		sprintf( string, "%s = ALPHA_SRCALPHASAT", prefix );
		break;
	}
	return string;
}
