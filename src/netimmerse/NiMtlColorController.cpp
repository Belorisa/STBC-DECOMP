// NiMtlColorController.cpp -- material colour animation

#include "NiRTLib.h"
#include <assert.h>
#include "NiMtlColorController.h"
#include "NiObjectNET.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007ac970 _$E60
// FUNCTION: STBC 0x007ac980 _$E59
// FUNCTION: STBC 0x007ac990 _$E64
// FUNCTION: STBC 0x007ac9a0 _$E63
// FUNCTION: STBC 0x007ac9b0 _$E68
// FUNCTION: STBC 0x007ac9c0 _$E67
// FUNCTION: STBC 0x007ac9d0 _$E72
// FUNCTION: STBC 0x007ac9e0 _$E71
// FUNCTION: STBC 0x007ac9f0 _$E76
// FUNCTION: STBC 0x007aca00 _$E75
// FUNCTION: STBC 0x007aca10 _$E82
// FUNCTION: STBC 0x007aca20 _$E81
// FUNCTION: STBC 0x007aca30 _$E101
// FUNCTION: STBC 0x007aca40 _$E100
// FUNCTION: STBC 0x007aca50 _$E105
// FUNCTION: STBC 0x007aca60 _$E104
// FUNCTION: STBC 0x007acad0 _$E109
// FUNCTION: STBC 0x007acae0 _$E108

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007ac8c0 _$E122
// FUNCTION: STBC 0x007ac8e0 _$E121
// FUNCTION: STBC 0x007ac8f0 _$E17
// FUNCTION: STBC 0x007ac900 _$E14
// FUNCTION: STBC 0x007ac910 _$E16
// FUNCTION: STBC 0x007ac920 _$E15
// FUNCTION: STBC 0x007ac930 _$E23
// FUNCTION: STBC 0x007ac940 _$E20
// FUNCTION: STBC 0x007ac950 _$E22
// FUNCTION: STBC 0x007ac960 _$E21

// FUNCTION: STBC 0x007abfc0 _$E115
// FUNCTION: STBC 0x007abfd0 _$E111
// FUNCTION: STBC 0x007abff0 _$E114
// FUNCTION: STBC 0x007ac000 _$E112
// DATA: STBC 0x9A06D0 ?rtti@NiMaterialColorController@@2VNiRTTI@@B
const NiRTTI NiMaterialColorController::rtti( "NiMaterialColorController", &NiTimeController::rtti );

/*
================
NiMaterialColorController::RegisterLoader
================
*/
// FUNCTION: STBC 0x7AC020 ?RegisterLoader@NiMaterialColorController@@SAHXZ
NiImplementRegister( NiMaterialColorController )

/*
================
NiMaterialColorController::GetController
================
*/
// FUNCTION: STBC 0x7AC170
NiMaterialColorController *NiMaterialColorController::GetController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		NiMaterialColorController *colorController = NiDynamicCast( NiMaterialColorController, controller );
		if ( colorController ) {
			return colorController;
		}
	}
	return 0;
}

/*
================
NiMaterialColorController::NiMaterialColorController

A new controller animates the ambient colour.
================
*/
// FUNCTION: STBC 0x7AC1C0
NiMaterialColorController::NiMaterialColorController( NiPosData *data_ ) : data( data_ ) {
	lastIndex = 0;
	SetField( AMB );
}

/*
================
NiMaterialColorController::~NiMaterialColorController
================
*/
// FUNCTION: STBC 0x7AC1F0
NiMaterialColorController::~NiMaterialColorController() {
	data = 0;
}

/*
================
NiMaterialColorController::ReplaceAnim
================
*/
// FUNCTION: STBC 0x7AC290
void NiMaterialColorController::ReplaceAnim( unsigned int numKeys, NiPosKey **keys, NiPosKey::KeyType keyType ) {
	if ( !data ) {
		data = new NiPosData;
	}
	data->ReplaceAnim( keys, numKeys, keyType );
	lastIndex = 0;
	loKeyTime = keys[0]->GetTime();
	hiKeyTime = keys[numKeys - 1]->GetTime();
}

/*
================
NiMaterialColorController::Update

Sets the field's colour of the material to the keys' value at the scaled
time, each channel clamped to [0, 1].
================
*/
// FUNCTION: STBC 0x7AC3B0
void NiMaterialColorController::Update( float time ) {
	if ( DontDoUpdate( time ) ) {
		return;
	}

	unsigned int num;	// (name invented; fits the /Od frame order)
	NiPosKey::KeyType type;	// (name invented; fits the /Od frame order)
	NiPosKey **anim = GetAnim( num, type );	// (name invented; fits the /Od frame order)
	float sTime = ComputeScaledTime( time );	// (name invented; fits the /Od frame order)
	NiPoint3 keyValue = NiPosKey::GenInterp( sTime, anim, type, num, lastIndex );	// (name invented; fits the /Od frame order)

	NiColor col( keyValue.x, keyValue.y, keyValue.z );	// (name invented; fits the /Od frame order)
	if ( col.r < 0.0f ) {
		col.r = 0.0f;
	} else if ( col.r > 1.0f ) {
		col.r = 1.0f;
	}
	if ( col.g < 0.0f ) {
		col.g = 0.0f;
	} else if ( col.g > 1.0f ) {
		col.g = 1.0f;
	}
	if ( col.b < 0.0f ) {
		col.b = 0.0f;
	} else if ( col.b > 1.0f ) {
		col.b = 1.0f;
	}

	if ( target ) {
		NiMaterialProperty *material = (NiMaterialProperty *)target;
		switch ( GetField() ) {
		case AMB:
			material->SetAmbientColor( col );
			break;
		case DIFF:
			material->SetDiffuseColor( col );
			break;
		case SPEC:
			material->SetSpecularColor( col );
			break;
		case SELF_ILLUM:
			material->SetEmittance( col );
			break;
		}
	}
}

/*
================
NiMaterialColorController::CreateClone
================
*/
// FUNCTION: STBC 0x7AC570
NiObject *NiMaterialColorController::CreateClone() {
	NiMaterialColorController *clone = new NiMaterialColorController;
	CopyMembers( clone );
	return clone;
}

/*
================
NiMaterialColorController::CopyMembers

The clone gets a clone of the data; the field is not copied.
================
*/
// FUNCTION: STBC 0x7AC5D0
void NiMaterialColorController::CopyMembers( NiMaterialColorController *dest ) {
	NiTimeController::CopyMembers( dest );
	dest->SetPosData( (NiPosData *)data->CreateClone() );
}

/*
================
NiMaterialColorController::CreateFromStream
================
*/
// FUNCTION: STBC 0x7AC620
void NiMaterialColorController::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiMaterialColorController *controller = new NiMaterialColorController;
	stream.SetLoadRecord( new NiMaterialColorController::LinkRecord );
	controller->LoadBinary( stream );
	object = controller;
}

/*
================
NiMaterialColorController::LoadBinary

The data's link ID.
================
*/
// FUNCTION: STBC 0x7AC6B0
void NiMaterialColorController::LoadBinary( NiStream &stream ) {
	NiTimeController::LoadBinary( stream );
	NiMaterialColorController::LinkRecord *record = (NiMaterialColorController::LinkRecord *)stream.GetLoadRecord();
	assert( record );
	NiStreamLoadBinary( stream, record->dataLinkID );
	assert( record->dataLinkID );
}

/*
================
NiMaterialColorController::LinkObject
================
*/
// FUNCTION: STBC 0x7AC6D0
void NiMaterialColorController::LinkObject( NiStream &stream ) {
	NiTimeController::LinkObject( stream );
	NiMaterialColorController::LinkRecord *record = (NiMaterialColorController::LinkRecord *)stream.GetLoadRecord();
	assert( record );
	data = (NiPosData *)stream.GetObjectFromLinkID( record->dataLinkID );
}

/*
================
NiMaterialColorController::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7AC720
bool NiMaterialColorController::RegisterStreamables( NiStream &stream ) {
	if ( !NiTimeController::RegisterStreamables( stream ) ) {
		return false;
	}
	data->RegisterStreamables( stream );
	return true;
}

/*
================
NiMaterialColorController::SaveBinary
================
*/
// FUNCTION: STBC 0x7AC750
void NiMaterialColorController::SaveBinary( NiStream &stream ) {
	NiTimeController::SaveBinary( stream );
	NiStreamSaveBinary( stream, data );
}

/*
================
NiMaterialColorController::IsEqual
================
*/
// FUNCTION: STBC 0x7AC780
bool NiMaterialColorController::IsEqual( NiObject *object ) {
	if ( !NiTimeController::IsEqual( object ) ) {
		return false;
	}

	NiMaterialColorController *controller = (NiMaterialColorController *)object;
	if ( GetField() != controller->GetField() ) {
		return false;
	}
	if ( !data->IsEqual( controller->data ) ) {
		return false;
	}
	return true;
}

/*
================
NiMaterialColorController::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7AC7C0
void NiMaterialColorController::GetViewerStrings( NiTArray<char *> *strings ) {
	NiTimeController::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
}
