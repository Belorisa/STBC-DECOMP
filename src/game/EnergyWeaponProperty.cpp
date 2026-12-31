/*
===============================================================================

	EnergyWeaponProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "EnergyWeaponProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006817f0 _$E36
// FUNCTION: STBC 0x00681800 _$E33
// FUNCTION: STBC 0x00681810 _$E35
// FUNCTION: STBC 0x00681820 _$E34
// FUNCTION: STBC 0x00681830 _$E42
// FUNCTION: STBC 0x00681840 _$E39
// FUNCTION: STBC 0x00681850 _$E41
// FUNCTION: STBC 0x00681860 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00681870 _$E87
// FUNCTION: STBC 0x00681880 _$E86
// FUNCTION: STBC 0x00681890 _$E91
// FUNCTION: STBC 0x006818a0 _$E90
// FUNCTION: STBC 0x006818b0 _$E111
// FUNCTION: STBC 0x006818c0 _$E110
// FUNCTION: STBC 0x006818d0 _$E115
// FUNCTION: STBC 0x006818e0 _$E114
// FUNCTION: STBC 0x006818f0 _$E119
// FUNCTION: STBC 0x00681900 _$E118
// FUNCTION: STBC 0x00681910 _$E123
// FUNCTION: STBC 0x00681920 _$E122
// FUNCTION: STBC 0x00681930 _$E129
// FUNCTION: STBC 0x00681940 _$E128
// FUNCTION: STBC 0x00681950 _$E140
// FUNCTION: STBC 0x00681960 _$E139
// FUNCTION: STBC 0x00681970 _$E154
// FUNCTION: STBC 0x00681980 _$E153
// FUNCTION: STBC 0x00681990 _$E159
// FUNCTION: STBC 0x006819a0 _$E158
// FUNCTION: STBC 0x006819b0 _$E168
// FUNCTION: STBC 0x006819c0 _$E167
// FUNCTION: STBC 0x006819d0 _$E172
// FUNCTION: STBC 0x006819e0 _$E171
// FUNCTION: STBC 0x006819f0 _$E179
// FUNCTION: STBC 0x00681a00 _$E178
// FUNCTION: STBC 0x00681a10 _$E186
// FUNCTION: STBC 0x00681a20 _$E185
// FUNCTION: STBC 0x00681a30 _$E196
// FUNCTION: STBC 0x00681a40 _$E195
// FUNCTION: STBC 0x00681a50 _$E200
// FUNCTION: STBC 0x00681a60 _$E199
// FUNCTION: STBC 0x00681a70 _$E205
// FUNCTION: STBC 0x00681a80 _$E204
// FUNCTION: STBC 0x00681a90 _$E210
// FUNCTION: STBC 0x00681aa0 _$E209
// FUNCTION: STBC 0x00681ab0 _$E219
// FUNCTION: STBC 0x00681ac0 _$E218
// FUNCTION: STBC 0x00681ad0 _$E223
// FUNCTION: STBC 0x00681ae0 _$E222
// FUNCTION: STBC 0x00681af0 _$E230
// FUNCTION: STBC 0x00681b00 _$E229
// FUNCTION: STBC 0x00681b10 _$E234
// FUNCTION: STBC 0x00681b20 _$E233
// FUNCTION: STBC 0x00681b30 _$E240
// FUNCTION: STBC 0x00681b40 _$E239
// FUNCTION: STBC 0x00681b50 _$E244
// FUNCTION: STBC 0x00681b60 _$E243
// FUNCTION: STBC 0x00681b70 _$E248
// FUNCTION: STBC 0x00681b80 _$E247
// FUNCTION: STBC 0x00681b90 _$E252
// FUNCTION: STBC 0x00681ba0 _$E251
// FUNCTION: STBC 0x00681bb0 _$E256
// FUNCTION: STBC 0x00681bc0 _$E255
// FUNCTION: STBC 0x00681bd0 _$E260
// FUNCTION: STBC 0x00681be0 _$E259
// FUNCTION: STBC 0x00681bf0 _$E264
// FUNCTION: STBC 0x00681c00 _$E263
// FUNCTION: STBC 0x00681c10 _$E268
// FUNCTION: STBC 0x00681c20 _$E267
// FUNCTION: STBC 0x00681c30 _$E272
// FUNCTION: STBC 0x00681c40 _$E271
// FUNCTION: STBC 0x00681c50 _$E276
// FUNCTION: STBC 0x00681c60 _$E275
// FUNCTION: STBC 0x00681c70 _$E281
// FUNCTION: STBC 0x00681c80 _$E280
// FUNCTION: STBC 0x00681c90 _$E286
// FUNCTION: STBC 0x00681ca0 _$E285
// FUNCTION: STBC 0x00681cb0 _$E290
// FUNCTION: STBC 0x00681cc0 _$E289
// FUNCTION: STBC 0x00681d00 _$E295
// FUNCTION: STBC 0x00681d10 _$E294
// FUNCTION: STBC 0x00681d20 _$E299
// FUNCTION: STBC 0x00681d30 _$E298
// FUNCTION: STBC 0x00681d40 _$E303
// FUNCTION: STBC 0x00681d50 _$E302
// FUNCTION: STBC 0x00681d60 _$E307
// FUNCTION: STBC 0x00681d70 _$E306
// FUNCTION: STBC 0x00681d80 _$E311
// FUNCTION: STBC 0x00681d90 _$E310
// FUNCTION: STBC 0x00681da0 _$E316
// FUNCTION: STBC 0x00681db0 _$E315
// FUNCTION: STBC 0x00681dc0 _$E320
// FUNCTION: STBC 0x00681dd0 _$E319
// FUNCTION: STBC 0x00681de0 _$E324
// FUNCTION: STBC 0x00681df0 _$E323
// FUNCTION: STBC 0x00681e00 _$E328
// FUNCTION: STBC 0x00681e10 _$E327
// FUNCTION: STBC 0x00681e20 _$E334
// FUNCTION: STBC 0x00681e30 _$E333
// FUNCTION: STBC 0x00681e40 _$E339
// FUNCTION: STBC 0x00681e50 _$E338
// FUNCTION: STBC 0x00681e60 _$E344
// FUNCTION: STBC 0x00681e70 _$E343
// FUNCTION: STBC 0x00681e80 _$E348
// FUNCTION: STBC 0x00681e90 _$E347
// FUNCTION: STBC 0x00681ea0 _$E353
// FUNCTION: STBC 0x00681eb0 _$E352
// FUNCTION: STBC 0x00681ec0 _$E357
// FUNCTION: STBC 0x00681ed0 _$E356
// FUNCTION: STBC 0x00681ee0 _$E361
// FUNCTION: STBC 0x00681ef0 _$E360
// FUNCTION: STBC 0x00681f00 _$E366
// FUNCTION: STBC 0x00681f10 _$E365
// FUNCTION: STBC 0x00681f20 _$E370
// FUNCTION: STBC 0x00681f30 _$E369
// FUNCTION: STBC 0x00681f40 _$E375
// FUNCTION: STBC 0x00681f50 _$E374
// FUNCTION: STBC 0x00681f60 _$E379
// FUNCTION: STBC 0x00681f70 _$E378
// FUNCTION: STBC 0x00681f80 _$E383
// FUNCTION: STBC 0x00681f90 _$E382
// FUNCTION: STBC 0x00681fa0 _$E388
// FUNCTION: STBC 0x00681fb0 _$E387
// FUNCTION: STBC 0x00681fc0 _$E393
// FUNCTION: STBC 0x00681fd0 _$E392
// FUNCTION: STBC 0x00681fe0 _$E397
// FUNCTION: STBC 0x00681ff0 _$E396
// FUNCTION: STBC 0x00682000 _$E401
// FUNCTION: STBC 0x00682010 _$E400
// FUNCTION: STBC 0x00682020 _$E406
// FUNCTION: STBC 0x00682030 _$E405
// FUNCTION: STBC 0x00682040 _$E410
// FUNCTION: STBC 0x00682050 _$E409
// FUNCTION: STBC 0x00682060 _$E414
// FUNCTION: STBC 0x00682070 _$E413
// FUNCTION: STBC 0x00682080 _$E418
// FUNCTION: STBC 0x00682090 _$E417
// FUNCTION: STBC 0x006820a0 _$E422
// FUNCTION: STBC 0x006820b0 _$E421
// FUNCTION: STBC 0x006820c0 _$E431
// FUNCTION: STBC 0x006820d0 _$E430
// FUNCTION: STBC 0x006820e0 _$E436
// FUNCTION: STBC 0x006820f0 _$E435
// FUNCTION: STBC 0x00682100 _$E440
// FUNCTION: STBC 0x00682110 _$E439
// FUNCTION: STBC 0x00682120 _$E445
// FUNCTION: STBC 0x00682130 _$E444
// FUNCTION: STBC 0x00682140 _$E450
// FUNCTION: STBC 0x00682150 _$E449
// FUNCTION: STBC 0x00682160 _$E520
// FUNCTION: STBC 0x00682170 _$E519
// FUNCTION: STBC 0x00682180 _$E525
// FUNCTION: STBC 0x00682190 _$E524
// FUNCTION: STBC 0x006821a0 _$E529
// FUNCTION: STBC 0x006821b0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00681cd0 _$E552
// FUNCTION: STBC 0x00681cf0 _$E551

/*
================
EnergyWeaponProperty::Cast

The property as a EnergyWeaponProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00681150 ?Cast@EnergyWeaponProperty@@SAPAV1@PAVTGModelProperty@@@Z
EnergyWeaponProperty *EnergyWeaponProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_ENERGY_WEAPON_PROPERTY ) ) {
		return (EnergyWeaponProperty *)property;
	}
	return NULL;
}

/*
================
EnergyWeaponProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00681180
EnergyWeaponProperty *EnergyWeaponProperty::Create( char *name ) {
	EnergyWeaponProperty *property = new EnergyWeaponProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
EnergyWeaponProperty::EnergyWeaponProperty
================
*/
// FUNCTION: STBC 0x006811e0
EnergyWeaponProperty::EnergyWeaponProperty( long id ) : WeaponProperty( id ) {
	maxCharge = 5.0f;
	rechargeRate = 0.3f;
	normalDischargeRate = 1.0f;
	minFiringCharge = 3.0f;
	maxDamage = 25.0f;
	maxDamageDistance = 100.0f;
	fireSound = NULL;
	indicatorIconNum = 0;
	indicatorIconPositionX = 0.0f;
	indicatorIconPositionY = 0.0f;
}

/*
================
EnergyWeaponProperty::~EnergyWeaponProperty
================
*/
// FUNCTION: STBC 0x006813f0
EnergyWeaponProperty::~EnergyWeaponProperty( void ) {
	if ( fireSound != NULL ) {
		delete fireSound;
		fireSound = NULL;
	}
}

/*
================
EnergyWeaponProperty::SetFireSound

Keeps a copy of the name of the firing sound; setting the name it already
holds does nothing.
================
*/
// FUNCTION: STBC 0x00681420 ?SetFireSound@EnergyWeaponProperty@@QAEXPAD@Z
void EnergyWeaponProperty::SetFireSound( char *sound ) {
	if ( sound != fireSound ) {
		if ( fireSound != NULL ) {
			delete [] fireSound;
			fireSound = NULL;
		}
		if ( sound != NULL ) {
			fireSound = new char[strlen( sound ) + 1];
			strcpy( fireSound, sound );
		}
	}
}

/*
================
EnergyWeaponProperty::Copy
================
*/
// FUNCTION: STBC 0x00681490
bool EnergyWeaponProperty::Copy( TGModelProperty *property ) {
	EnergyWeaponProperty *energyWeapon = Cast( property );
	bool copied = WeaponProperty::Copy( property );
	if ( copied == true ) {
		SetMaxDamage( energyWeapon->GetMaxDamage() );
		SetMaxDamageDistance( energyWeapon->GetMaxDamageDistance() );
		SetMinFiringCharge( energyWeapon->GetMinFiringCharge() );
		SetMaxCharge( energyWeapon->GetMaxCharge() );
		SetNormalDischargeRate( energyWeapon->GetNormalDischargeRate() );
		SetRechargeRate( energyWeapon->GetRechargeRate() );
		SetFireSound( energyWeapon->GetFireSound() );
		SetIndicatorIconNum( energyWeapon->GetIndicatorIconNum() );
		SetIndicatorIconPositionX( energyWeapon->GetIndicatorIconPositionX() );
		SetIndicatorIconPositionY( energyWeapon->GetIndicatorIconPositionY() );
	}
	return copied;
}

/*
================
EnergyWeaponProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00681520
void EnergyWeaponProperty::WriteInit( TGStream *stream, char *variableName ) {
	WeaponProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetFireSound(\"%s\")\n", variableName, GetFireSound() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxCharge(%f)\n", variableName, GetMaxCharge() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxDamage(%f)\n", variableName, GetMaxDamage() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxDamageDistance(%f)\n", variableName, GetMaxDamageDistance() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMinFiringCharge(%f)\n", variableName, GetMinFiringCharge() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetNormalDischargeRate(%f)\n", variableName, GetNormalDischargeRate() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetRechargeRate(%f)\n", variableName, GetRechargeRate() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIndicatorIconNum(%d)\n", variableName, GetIndicatorIconNum() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIndicatorIconPositionX(%f)\n", variableName, GetIndicatorIconPositionX() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetIndicatorIconPositionY(%f)\n", variableName, GetIndicatorIconPositionY() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
EnergyWeaponProperty::Serialize
================
*/
// FUNCTION: STBC 0x006816c0
bool EnergyWeaponProperty::Serialize( TGStream *stream ) {
	if ( !WeaponProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( maxCharge );
	stream->WriteFloat( rechargeRate );
	stream->WriteFloat( normalDischargeRate );
	stream->WriteFloat( minFiringCharge );
	stream->WriteFloat( maxDamage );
	stream->WriteFloat( maxDamageDistance );
	stream->WriteAllocatedString( fireSound );
	stream->WriteInt( indicatorIconNum );
	stream->WriteFloat( indicatorIconPositionX );
	stream->WriteFloat( indicatorIconPositionY );
	return true;
}

/*
================
EnergyWeaponProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00681760
bool EnergyWeaponProperty::UnSerialize( TGStream *stream ) {
	if ( !WeaponProperty::UnSerialize( stream ) ) {
		return false;
	}
	maxCharge = stream->ReadFloat();
	rechargeRate = stream->ReadFloat();
	normalDischargeRate = stream->ReadFloat();
	minFiringCharge = stream->ReadFloat();
	maxDamage = stream->ReadFloat();
	maxDamageDistance = stream->ReadFloat();
	fireSound = stream->ReadAllocatedString( -1 );
	indicatorIconNum = stream->ReadInt();
	indicatorIconPositionX = stream->ReadFloat();
	indicatorIconPositionY = stream->ReadFloat();
	return true;
}
