/*
===============================================================================

	WeaponProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "WeaponProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0069a590 _$E36
// FUNCTION: STBC 0x0069a5a0 _$E33
// FUNCTION: STBC 0x0069a5b0 _$E35
// FUNCTION: STBC 0x0069a5c0 _$E34
// FUNCTION: STBC 0x0069a5d0 _$E42
// FUNCTION: STBC 0x0069a5e0 _$E39
// FUNCTION: STBC 0x0069a5f0 _$E41
// FUNCTION: STBC 0x0069a600 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0069a610 _$E87
// FUNCTION: STBC 0x0069a620 _$E86
// FUNCTION: STBC 0x0069a630 _$E91
// FUNCTION: STBC 0x0069a640 _$E90
// FUNCTION: STBC 0x0069a650 _$E111
// FUNCTION: STBC 0x0069a660 _$E110
// FUNCTION: STBC 0x0069a670 _$E115
// FUNCTION: STBC 0x0069a680 _$E114
// FUNCTION: STBC 0x0069a690 _$E119
// FUNCTION: STBC 0x0069a6a0 _$E118
// FUNCTION: STBC 0x0069a6b0 _$E123
// FUNCTION: STBC 0x0069a6c0 _$E122
// FUNCTION: STBC 0x0069a6d0 _$E129
// FUNCTION: STBC 0x0069a6e0 _$E128
// FUNCTION: STBC 0x0069a6f0 _$E140
// FUNCTION: STBC 0x0069a700 _$E139
// FUNCTION: STBC 0x0069a710 _$E154
// FUNCTION: STBC 0x0069a720 _$E153
// FUNCTION: STBC 0x0069a730 _$E159
// FUNCTION: STBC 0x0069a740 _$E158
// FUNCTION: STBC 0x0069a750 _$E168
// FUNCTION: STBC 0x0069a760 _$E167
// FUNCTION: STBC 0x0069a770 _$E172
// FUNCTION: STBC 0x0069a780 _$E171
// FUNCTION: STBC 0x0069a790 _$E179
// FUNCTION: STBC 0x0069a7a0 _$E178
// FUNCTION: STBC 0x0069a7b0 _$E186
// FUNCTION: STBC 0x0069a7c0 _$E185
// FUNCTION: STBC 0x0069a7d0 _$E196
// FUNCTION: STBC 0x0069a7e0 _$E195
// FUNCTION: STBC 0x0069a7f0 _$E200
// FUNCTION: STBC 0x0069a800 _$E199
// FUNCTION: STBC 0x0069a810 _$E205
// FUNCTION: STBC 0x0069a820 _$E204
// FUNCTION: STBC 0x0069a830 _$E210
// FUNCTION: STBC 0x0069a840 _$E209
// FUNCTION: STBC 0x0069a850 _$E219
// FUNCTION: STBC 0x0069a860 _$E218
// FUNCTION: STBC 0x0069a870 _$E223
// FUNCTION: STBC 0x0069a880 _$E222
// FUNCTION: STBC 0x0069a890 _$E230
// FUNCTION: STBC 0x0069a8a0 _$E229
// FUNCTION: STBC 0x0069a8b0 _$E234
// FUNCTION: STBC 0x0069a8c0 _$E233
// FUNCTION: STBC 0x0069a8d0 _$E240
// FUNCTION: STBC 0x0069a8e0 _$E239
// FUNCTION: STBC 0x0069a8f0 _$E244
// FUNCTION: STBC 0x0069a900 _$E243
// FUNCTION: STBC 0x0069a910 _$E248
// FUNCTION: STBC 0x0069a920 _$E247
// FUNCTION: STBC 0x0069a930 _$E252
// FUNCTION: STBC 0x0069a940 _$E251
// FUNCTION: STBC 0x0069a950 _$E256
// FUNCTION: STBC 0x0069a960 _$E255
// FUNCTION: STBC 0x0069a970 _$E260
// FUNCTION: STBC 0x0069a980 _$E259
// FUNCTION: STBC 0x0069a990 _$E264
// FUNCTION: STBC 0x0069a9a0 _$E263
// FUNCTION: STBC 0x0069a9b0 _$E268
// FUNCTION: STBC 0x0069a9c0 _$E267
// FUNCTION: STBC 0x0069a9d0 _$E272
// FUNCTION: STBC 0x0069a9e0 _$E271
// FUNCTION: STBC 0x0069a9f0 _$E276
// FUNCTION: STBC 0x0069aa00 _$E275
// FUNCTION: STBC 0x0069aa40 _$E281
// FUNCTION: STBC 0x0069aa50 _$E280
// FUNCTION: STBC 0x0069aa60 _$E286
// FUNCTION: STBC 0x0069aa70 _$E285
// FUNCTION: STBC 0x0069aa80 _$E290
// FUNCTION: STBC 0x0069aa90 _$E289
// FUNCTION: STBC 0x0069aaa0 _$E295
// FUNCTION: STBC 0x0069aab0 _$E294
// FUNCTION: STBC 0x0069aac0 _$E299
// FUNCTION: STBC 0x0069aad0 _$E298
// FUNCTION: STBC 0x0069aae0 _$E303
// FUNCTION: STBC 0x0069aaf0 _$E302
// FUNCTION: STBC 0x0069ab00 _$E307
// FUNCTION: STBC 0x0069ab10 _$E306
// FUNCTION: STBC 0x0069ab20 _$E311
// FUNCTION: STBC 0x0069ab30 _$E310
// FUNCTION: STBC 0x0069ab40 _$E316
// FUNCTION: STBC 0x0069ab50 _$E315
// FUNCTION: STBC 0x0069ab60 _$E320
// FUNCTION: STBC 0x0069ab70 _$E319
// FUNCTION: STBC 0x0069ab80 _$E324
// FUNCTION: STBC 0x0069ab90 _$E323
// FUNCTION: STBC 0x0069aba0 _$E328
// FUNCTION: STBC 0x0069abb0 _$E327
// FUNCTION: STBC 0x0069abc0 _$E334
// FUNCTION: STBC 0x0069abd0 _$E333
// FUNCTION: STBC 0x0069abe0 _$E339
// FUNCTION: STBC 0x0069abf0 _$E338
// FUNCTION: STBC 0x0069ac00 _$E344
// FUNCTION: STBC 0x0069ac10 _$E343
// FUNCTION: STBC 0x0069ac20 _$E348
// FUNCTION: STBC 0x0069ac30 _$E347
// FUNCTION: STBC 0x0069ac40 _$E353
// FUNCTION: STBC 0x0069ac50 _$E352
// FUNCTION: STBC 0x0069ac60 _$E357
// FUNCTION: STBC 0x0069ac70 _$E356
// FUNCTION: STBC 0x0069ac80 _$E361
// FUNCTION: STBC 0x0069ac90 _$E360
// FUNCTION: STBC 0x0069aca0 _$E366
// FUNCTION: STBC 0x0069acb0 _$E365
// FUNCTION: STBC 0x0069acc0 _$E370
// FUNCTION: STBC 0x0069acd0 _$E369
// FUNCTION: STBC 0x0069ace0 _$E375
// FUNCTION: STBC 0x0069acf0 _$E374
// FUNCTION: STBC 0x0069ad00 _$E379
// FUNCTION: STBC 0x0069ad10 _$E378
// FUNCTION: STBC 0x0069ad20 _$E383
// FUNCTION: STBC 0x0069ad30 _$E382
// FUNCTION: STBC 0x0069ad40 _$E388
// FUNCTION: STBC 0x0069ad50 _$E387
// FUNCTION: STBC 0x0069ad60 _$E393
// FUNCTION: STBC 0x0069ad70 _$E392
// FUNCTION: STBC 0x0069ad80 _$E397
// FUNCTION: STBC 0x0069ad90 _$E396
// FUNCTION: STBC 0x0069ada0 _$E401
// FUNCTION: STBC 0x0069adb0 _$E400
// FUNCTION: STBC 0x0069adc0 _$E406
// FUNCTION: STBC 0x0069add0 _$E405
// FUNCTION: STBC 0x0069ade0 _$E410
// FUNCTION: STBC 0x0069adf0 _$E409
// FUNCTION: STBC 0x0069ae00 _$E414
// FUNCTION: STBC 0x0069ae10 _$E413
// FUNCTION: STBC 0x0069ae20 _$E418
// FUNCTION: STBC 0x0069ae30 _$E417
// FUNCTION: STBC 0x0069ae40 _$E422
// FUNCTION: STBC 0x0069ae50 _$E421
// FUNCTION: STBC 0x0069ae60 _$E431
// FUNCTION: STBC 0x0069ae70 _$E430
// FUNCTION: STBC 0x0069ae80 _$E436
// FUNCTION: STBC 0x0069ae90 _$E435
// FUNCTION: STBC 0x0069aea0 _$E440
// FUNCTION: STBC 0x0069aeb0 _$E439
// FUNCTION: STBC 0x0069aec0 _$E445
// FUNCTION: STBC 0x0069aed0 _$E444
// FUNCTION: STBC 0x0069aee0 _$E450
// FUNCTION: STBC 0x0069aef0 _$E449
// FUNCTION: STBC 0x0069af00 _$E520
// FUNCTION: STBC 0x0069af10 _$E519
// FUNCTION: STBC 0x0069af20 _$E525
// FUNCTION: STBC 0x0069af30 _$E524
// FUNCTION: STBC 0x0069af40 _$E529
// FUNCTION: STBC 0x0069af50 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0069aa10 _$E552
// FUNCTION: STBC 0x0069aa30 _$E551

/*
================
WeaponProperty::Cast

The property as a WeaponProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0069a070 ?Cast@WeaponProperty@@SAPAV1@PAVTGModelProperty@@@Z
WeaponProperty *WeaponProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_WEAPON_PROPERTY ) ) {
		return (WeaponProperty *)property;
	}
	return NULL;
}

/*
================
WeaponProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0069a0a0
WeaponProperty *WeaponProperty::Create( char *name ) {
	WeaponProperty *property = new WeaponProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
WeaponProperty::WeaponProperty
================
*/
// FUNCTION: STBC 0x0069a0f0
WeaponProperty::WeaponProperty( long id ) : SubsystemProperty( id ) {
	dumbfire = false;
	weaponID = 0;
	groups = 0;
	damageRadiusFactor = 0.3f;
	iconNum = 0;
	iconPositionX = 0.0f;
	iconPositionY = 0.0f;
	iconAboveShip = true;
}

/*
================
WeaponProperty::~WeaponProperty
================
*/
// FUNCTION: STBC 0x0069a2e0
WeaponProperty::~WeaponProperty( void ) {
}

/*
================
WeaponProperty::Copy
================
*/
// FUNCTION: STBC 0x0069a2f0
bool WeaponProperty::Copy( TGModelProperty *property ) {
	WeaponProperty *weapon = Cast( property );
	bool copied = SubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetDumbfire( weapon->IsDumbfire() );
		SetWeaponID( weapon->GetWeaponID() );
		SetGroups( weapon->GetGroups() );
		SetDamageRadiusFactor( weapon->GetDamageRadiusFactor() );
		SetIconNum( weapon->GetIconNum() );
		SetIconPositionX( weapon->GetIconPositionX() );
		SetIconPositionY( weapon->GetIconPositionY() );
		SetIconAboveShip( weapon->IsIconAboveShip() );
	}
	return copied;
}

/*
================
WeaponProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0069a350
void WeaponProperty::WriteInit( TGStream *stream, char *variableName ) {
	SubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetDumbfire(%d)\n", variableName, IsDumbfire() == true );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetWeaponID(%d)\n", variableName, GetWeaponID() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetGroups(%d)\n", variableName, GetGroups() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetDamageRadiusFactor(%f)\n", variableName, GetDamageRadiusFactor() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIconNum(%d)\n", variableName, GetIconNum() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIconPositionX(%f)\n", variableName, GetIconPositionX() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIconPositionY(%f)\n", variableName, GetIconPositionY() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIconAboveShip(%d)\n", variableName, IsIconAboveShip() == true );
	stream->WriteCLine( line );

	delete line;
}

/*
================
WeaponProperty::IsMemberOfGroup

Whether the weapon fires with group number group (1-based bits of groups);
every weapon is a member of group 0.
================
*/
// FUNCTION: STBC 0x0069a480 ?IsMemberOfGroup@WeaponProperty@@QAE_NH@Z
bool WeaponProperty::IsMemberOfGroup( int group ) {
	if ( group == 0 ) {
		return true;
	}
	return ( groups & ( 1 << ( group - 1 ) ) ) ? true : false;
}

/*
================
WeaponProperty::Serialize
================
*/
// FUNCTION: STBC 0x0069a4a0
bool WeaponProperty::Serialize( TGStream *stream ) {
	if ( !SubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteBool( dumbfire );
	stream->WriteLong( weaponID );
	stream->WriteLong( groups );
	stream->WriteFloat( damageRadiusFactor );
	stream->WriteInt( iconNum );
	stream->WriteFloat( iconPositionX );
	stream->WriteFloat( iconPositionY );
	stream->WriteBool( iconAboveShip );
	return true;
}

/*
================
WeaponProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0069a520
bool WeaponProperty::UnSerialize( TGStream *stream ) {
	if ( !SubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	dumbfire = stream->ReadBool();
	weaponID = stream->ReadLong();
	groups = stream->ReadLong();
	damageRadiusFactor = stream->ReadFloat();
	iconNum = stream->ReadInt();
	iconPositionX = stream->ReadFloat();
	iconPositionY = stream->ReadFloat();
	iconAboveShip = stream->ReadBool();
	return true;
}
