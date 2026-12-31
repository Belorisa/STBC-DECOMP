// NiAlphaController.cpp -- material alpha animation

#include "NiRTLib.h"
#include <assert.h>
#include "NiAlphaController.h"
#include "NiObjectNET.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x00795d00 _$E116
// FUNCTION: STBC 0x00795d20 _$E115
// FUNCTION: STBC 0x00795d30 _$E17
// FUNCTION: STBC 0x00795d40 _$E14
// FUNCTION: STBC 0x00795d50 _$E16
// FUNCTION: STBC 0x00795d60 _$E15
// FUNCTION: STBC 0x00795d70 _$E23
// FUNCTION: STBC 0x00795d80 _$E20
// FUNCTION: STBC 0x00795d90 _$E22
// FUNCTION: STBC 0x00795da0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00795db0 _$E60
// FUNCTION: STBC 0x00795dc0 _$E59
// FUNCTION: STBC 0x00795dd0 _$E64
// FUNCTION: STBC 0x00795de0 _$E63
// FUNCTION: STBC 0x00795df0 _$E68
// FUNCTION: STBC 0x00795e00 _$E67
// FUNCTION: STBC 0x00795e10 _$E72
// FUNCTION: STBC 0x00795e20 _$E71
// FUNCTION: STBC 0x00795e30 _$E76
// FUNCTION: STBC 0x00795e40 _$E75
// FUNCTION: STBC 0x00795e50 _$E82
// FUNCTION: STBC 0x00795e60 _$E81
// FUNCTION: STBC 0x00795e70 _$E91
// FUNCTION: STBC 0x00795e80 _$E90
// FUNCTION: STBC 0x00795e90 _$E95
// FUNCTION: STBC 0x00795ea0 _$E94
// FUNCTION: STBC 0x00795eb0 _$E99
// FUNCTION: STBC 0x00795ec0 _$E98
// FUNCTION: STBC 0x00795ed0 _$E103
// FUNCTION: STBC 0x00795ee0 _$E102

// FUNCTION: STBC 0x007957d0 _$E109
// FUNCTION: STBC 0x007957e0 _$E105
// FUNCTION: STBC 0x00795800 _$E108
// FUNCTION: STBC 0x00795810 _$E106
// DATA: STBC 0x9A0138 ?rtti@NiAlphaController@@2VNiRTTI@@B
const NiRTTI NiAlphaController::rtti( "NiAlphaController", &NiFloatController::rtti );

/*
================
NiAlphaController::RegisterLoader
================
*/
// FUNCTION: STBC 0x795830 ?RegisterLoader@NiAlphaController@@SAHXZ
NiImplementRegister( NiAlphaController )

/*
================
NiAlphaController::GetController
================
*/
// FUNCTION: STBC 0x795980
NiAlphaController *NiAlphaController::GetController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		NiAlphaController *alphaController = NiDynamicCast( NiAlphaController, controller );
		if ( alphaController ) {
			return alphaController;
		}
	}
	return 0;
}

/*
================
NiAlphaController::Update

Sets the material's alpha to the keys' value at the scaled time.
================
*/
// FUNCTION: STBC 0x7959D0
void NiAlphaController::Update( float time ) {
	if ( !target || DontDoUpdate( time ) ) {
		return;
	}

	unsigned int num;	// (name invented; fits the /Od frame order)
	NiFloatKey::KeyType type;	// (name invented; fits the /Od frame order)
	NiFloatKey **anim = GetAnim( num, type );	// (name invented; fits the /Od frame order)
	float sTime = ComputeScaledTime( time );	// (name invented; fits the /Od frame order)
	float alphaValue = NiFloatKey::GenInterp( sTime, anim, type, num, lastIndex );	// (name invented; fits the /Od frame order)
	assert( NiIsKindOf( NiMaterialProperty, target ) );
	( (NiMaterialProperty *)target )->SetAlpha( alphaValue );
}

/*
================
NiAlphaController::CreateClone
================
*/
// FUNCTION: STBC 0x795A50
NiObject *NiAlphaController::CreateClone() {
	NiAlphaController *clone = new NiAlphaController;
	CopyMembers( clone );
	return clone;
}

/*
================
NiAlphaController::CopyMembers
================
*/
// FUNCTION: STBC 0x795AD0
void NiAlphaController::CopyMembers( NiAlphaController *dest ) {
	NiFloatController::CopyMembers( dest );
}

/*
================
NiAlphaController::CreateFromStream
================
*/
// FUNCTION: STBC 0x795AE0
void NiAlphaController::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiAlphaController *controller = new NiAlphaController;
	stream.SetLoadRecord( new NiAlphaController::LinkRecord );
	controller->LoadBinary( stream );
	object = controller;
}

/*
================
NiAlphaController::LoadBinary
================
*/
// FUNCTION: STBC 0x795BB0
void NiAlphaController::LoadBinary( NiStream &stream ) {
	NiFloatController::LoadBinary( stream );
}

/*
================
NiAlphaController::LinkObject
================
*/
// FUNCTION: STBC 0x795BC0
void NiAlphaController::LinkObject( NiStream &stream ) {
	NiFloatController::LinkObject( stream );
}

/*
================
NiAlphaController::RegisterStreamables
================
*/
// FUNCTION: STBC 0x795BD0
bool NiAlphaController::RegisterStreamables( NiStream &stream ) {
	return NiFloatController::RegisterStreamables( stream );
}

/*
================
NiAlphaController::SaveBinary
================
*/
// FUNCTION: STBC 0x795BE0
void NiAlphaController::SaveBinary( NiStream &stream ) {
	NiFloatController::SaveBinary( stream );
}

/*
================
NiAlphaController::IsEqual
================
*/
// FUNCTION: STBC 0x795BF0
bool NiAlphaController::IsEqual( NiObject *object ) {
	return NiFloatController::IsEqual( object );
}

/*
================
NiAlphaController::GetViewerStrings

Skips NiFloatController's strings: NiTimeController's come first, then
the class banner.
================
*/
// FUNCTION: STBC 0x795C00
void NiAlphaController::GetViewerStrings( NiTArray<char *> *strings ) {
	NiTimeController::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
}
