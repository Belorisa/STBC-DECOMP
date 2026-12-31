// NiRollController.cpp -- roll animation

#include "NiRTLib.h"
// retail's run registers it before NiFloatKey (0x8D5C98); Gamebryo 1.2.2's
// NiRollController.cpp lists it before its own header too
#include "NiAVObject.h"
#include "NiRollController.h"
#include "NiObjectNET.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007b42f0 _$E72
// FUNCTION: STBC 0x007b4300 _$E71
// FUNCTION: STBC 0x007b4310 _$E76
// FUNCTION: STBC 0x007b4320 _$E75
// FUNCTION: STBC 0x007b4330 _$E80
// FUNCTION: STBC 0x007b4340 _$E79
// FUNCTION: STBC 0x007b4350 _$E84
// FUNCTION: STBC 0x007b4360 _$E83
// FUNCTION: STBC 0x007b4370 _$E88
// FUNCTION: STBC 0x007b4380 _$E87
// FUNCTION: STBC 0x007b4390 _$E94
// FUNCTION: STBC 0x007b43a0 _$E93
// FUNCTION: STBC 0x007b43b0 _$E103
// FUNCTION: STBC 0x007b43c0 _$E102
// FUNCTION: STBC 0x007b43d0 _$E107
// FUNCTION: STBC 0x007b43e0 _$E106
// FUNCTION: STBC 0x007b43f0 _$E111
// FUNCTION: STBC 0x007b4400 _$E110
// FUNCTION: STBC 0x007b4450 _$E115
// FUNCTION: STBC 0x007b4460 _$E114

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007b4240 _$E128
// FUNCTION: STBC 0x007b4260 _$E127
// FUNCTION: STBC 0x007b4270 _$E17
// FUNCTION: STBC 0x007b4280 _$E14
// FUNCTION: STBC 0x007b4290 _$E16
// FUNCTION: STBC 0x007b42a0 _$E15
// FUNCTION: STBC 0x007b42b0 _$E23
// FUNCTION: STBC 0x007b42c0 _$E20
// FUNCTION: STBC 0x007b42d0 _$E22
// FUNCTION: STBC 0x007b42e0 _$E21

// FUNCTION: STBC 0x007b3cb0 _$E121
// FUNCTION: STBC 0x007b3cc0 _$E117
// FUNCTION: STBC 0x007b3ce0 _$E120
// FUNCTION: STBC 0x007b3cf0 _$E118
// DATA: STBC 0x9A07D8 ?rtti@NiRollController@@2VNiRTTI@@B
const NiRTTI NiRollController::rtti( "NiRollController", &NiFloatController::rtti );

/*
================
NiRollController::RegisterLoader
================
*/
// FUNCTION: STBC 0x7B3D10 ?RegisterLoader@NiRollController@@SAHXZ
NiImplementRegister( NiRollController )

/*
================
NiRollController::GetController
================
*/
// FUNCTION: STBC 0x7B3E60
NiRollController *NiRollController::GetController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		NiRollController *rollController = NiDynamicCast( NiRollController, controller );
		if ( rollController ) {
			return rollController;
		}
	}
	return 0;
}

/*
================
NiRollController::Update

Rolls the target's local rotation by the keys' angle at the scaled time.
================
*/
// FUNCTION: STBC 0x7B3EB0
void NiRollController::Update( float time ) {
	if ( !target || DontDoUpdate( time ) ) {
		return;
	}

	unsigned int keysCount;	// (name invented; fits the /Od frame order)
	NiFloatKey::KeyType type;	// (name invented; fits the /Od frame order)
	NiFloatKey **anim = GetAnim( keysCount, type );	// (name invented; fits the /Od frame order)
	float sTime = ComputeScaledTime( time );	// (name invented; fits the /Od frame order)
	float rollAngle = NiFloatKey::GenInterp( sTime, anim, type, keysCount, lastIndex );	// (name invented; fits the /Od frame order)

	NiMatrix3 rotate = ( (NiAVObject *)target )->GetRotate();
	NiMatrix3 rollMat;	// (name invented; fits the /Od frame order)
	rollMat.MakeZRotation( -rollAngle );
	rotate = rotate * rollMat;
	( (NiAVObject *)target )->SetRotate( rotate );
}

/*
================
NiRollController::CreateClone
================
*/
// FUNCTION: STBC 0x7B3F90
NiObject *NiRollController::CreateClone() {
	NiRollController *clone = new NiRollController;
	CopyMembers( clone );
	return clone;
}

/*
================
NiRollController::CopyMembers
================
*/
// FUNCTION: STBC 0x7B4010
void NiRollController::CopyMembers( NiRollController *dest ) {
	NiFloatController::CopyMembers( dest );
}

/*
================
NiRollController::CreateFromStream
================
*/
// FUNCTION: STBC 0x7B4020
void NiRollController::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiRollController *controller = new NiRollController;
	stream.SetLoadRecord( new NiRollController::LinkRecord );
	controller->LoadBinary( stream );
	object = controller;
}

/*
================
NiRollController::LoadBinary
================
*/
// FUNCTION: STBC 0x7B40F0
void NiRollController::LoadBinary( NiStream &stream ) {
	NiFloatController::LoadBinary( stream );
}

/*
================
NiRollController::LinkObject
================
*/
// FUNCTION: STBC 0x7B4100
void NiRollController::LinkObject( NiStream &stream ) {
	NiFloatController::LinkObject( stream );
}

/*
================
NiRollController::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7B4110
bool NiRollController::RegisterStreamables( NiStream &stream ) {
	return NiFloatController::RegisterStreamables( stream );
}

/*
================
NiRollController::SaveBinary
================
*/
// FUNCTION: STBC 0x7B4120
void NiRollController::SaveBinary( NiStream &stream ) {
	NiFloatController::SaveBinary( stream );
}

/*
================
NiRollController::IsEqual
================
*/
// FUNCTION: STBC 0x7B4130
bool NiRollController::IsEqual( NiObject *object ) {
	return NiFloatController::IsEqual( object );
}

/*
================
NiRollController::GetViewerStrings

Skips NiFloatController's strings: NiTimeController's come first, then
the class banner.
================
*/
// FUNCTION: STBC 0x7B4140
void NiRollController::GetViewerStrings( NiTArray<char *> *strings ) {
	NiTimeController::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
}
