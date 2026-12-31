/*
===============================================================================

	WeaponSystemProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "WeaponSystemProperty.h"
#include <string.h>

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0069b580 _$E36
// FUNCTION: STBC 0x0069b590 _$E33
// FUNCTION: STBC 0x0069b5a0 _$E35
// FUNCTION: STBC 0x0069b5b0 _$E34
// FUNCTION: STBC 0x0069b5c0 _$E42
// FUNCTION: STBC 0x0069b5d0 _$E39
// FUNCTION: STBC 0x0069b5e0 _$E41
// FUNCTION: STBC 0x0069b5f0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0069b600 _$E87
// FUNCTION: STBC 0x0069b610 _$E86
// FUNCTION: STBC 0x0069b620 _$E91
// FUNCTION: STBC 0x0069b630 _$E90
// FUNCTION: STBC 0x0069b640 _$E111
// FUNCTION: STBC 0x0069b650 _$E110
// FUNCTION: STBC 0x0069b660 _$E115
// FUNCTION: STBC 0x0069b670 _$E114
// FUNCTION: STBC 0x0069b680 _$E119
// FUNCTION: STBC 0x0069b690 _$E118
// FUNCTION: STBC 0x0069b6a0 _$E123
// FUNCTION: STBC 0x0069b6b0 _$E122
// FUNCTION: STBC 0x0069b6c0 _$E129
// FUNCTION: STBC 0x0069b6d0 _$E128
// FUNCTION: STBC 0x0069b6e0 _$E140
// FUNCTION: STBC 0x0069b6f0 _$E139
// FUNCTION: STBC 0x0069b700 _$E154
// FUNCTION: STBC 0x0069b710 _$E153
// FUNCTION: STBC 0x0069b720 _$E159
// FUNCTION: STBC 0x0069b730 _$E158
// FUNCTION: STBC 0x0069b740 _$E168
// FUNCTION: STBC 0x0069b750 _$E167
// FUNCTION: STBC 0x0069b760 _$E172
// FUNCTION: STBC 0x0069b770 _$E171
// FUNCTION: STBC 0x0069b780 _$E179
// FUNCTION: STBC 0x0069b790 _$E178
// FUNCTION: STBC 0x0069b7a0 _$E186
// FUNCTION: STBC 0x0069b7b0 _$E185
// FUNCTION: STBC 0x0069b7c0 _$E196
// FUNCTION: STBC 0x0069b7d0 _$E195
// FUNCTION: STBC 0x0069b7e0 _$E200
// FUNCTION: STBC 0x0069b7f0 _$E199
// FUNCTION: STBC 0x0069b800 _$E205
// FUNCTION: STBC 0x0069b810 _$E204
// FUNCTION: STBC 0x0069b820 _$E210
// FUNCTION: STBC 0x0069b830 _$E209
// FUNCTION: STBC 0x0069b840 _$E219
// FUNCTION: STBC 0x0069b850 _$E218
// FUNCTION: STBC 0x0069b860 _$E223
// FUNCTION: STBC 0x0069b870 _$E222
// FUNCTION: STBC 0x0069b880 _$E230
// FUNCTION: STBC 0x0069b890 _$E229
// FUNCTION: STBC 0x0069b8a0 _$E234
// FUNCTION: STBC 0x0069b8b0 _$E233
// FUNCTION: STBC 0x0069b8c0 _$E240
// FUNCTION: STBC 0x0069b8d0 _$E239
// FUNCTION: STBC 0x0069b8e0 _$E244
// FUNCTION: STBC 0x0069b8f0 _$E243
// FUNCTION: STBC 0x0069b900 _$E248
// FUNCTION: STBC 0x0069b910 _$E247
// FUNCTION: STBC 0x0069b920 _$E252
// FUNCTION: STBC 0x0069b930 _$E251
// FUNCTION: STBC 0x0069b940 _$E256
// FUNCTION: STBC 0x0069b950 _$E255
// FUNCTION: STBC 0x0069b960 _$E260
// FUNCTION: STBC 0x0069b970 _$E259
// FUNCTION: STBC 0x0069b980 _$E264
// FUNCTION: STBC 0x0069b990 _$E263
// FUNCTION: STBC 0x0069b9a0 _$E268
// FUNCTION: STBC 0x0069b9b0 _$E267
// FUNCTION: STBC 0x0069b9c0 _$E272
// FUNCTION: STBC 0x0069b9d0 _$E271
// FUNCTION: STBC 0x0069b9e0 _$E276
// FUNCTION: STBC 0x0069b9f0 _$E275
// FUNCTION: STBC 0x0069ba30 _$E281
// FUNCTION: STBC 0x0069ba40 _$E280
// FUNCTION: STBC 0x0069ba50 _$E286
// FUNCTION: STBC 0x0069ba60 _$E285
// FUNCTION: STBC 0x0069ba70 _$E290
// FUNCTION: STBC 0x0069ba80 _$E289
// FUNCTION: STBC 0x0069ba90 _$E295
// FUNCTION: STBC 0x0069baa0 _$E294
// FUNCTION: STBC 0x0069bab0 _$E299
// FUNCTION: STBC 0x0069bac0 _$E298
// FUNCTION: STBC 0x0069bad0 _$E303
// FUNCTION: STBC 0x0069bae0 _$E302
// FUNCTION: STBC 0x0069baf0 _$E307
// FUNCTION: STBC 0x0069bb00 _$E306
// FUNCTION: STBC 0x0069bb10 _$E311
// FUNCTION: STBC 0x0069bb20 _$E310
// FUNCTION: STBC 0x0069bb30 _$E316
// FUNCTION: STBC 0x0069bb40 _$E315
// FUNCTION: STBC 0x0069bb50 _$E320
// FUNCTION: STBC 0x0069bb60 _$E319
// FUNCTION: STBC 0x0069bb70 _$E324
// FUNCTION: STBC 0x0069bb80 _$E323
// FUNCTION: STBC 0x0069bb90 _$E328
// FUNCTION: STBC 0x0069bba0 _$E327
// FUNCTION: STBC 0x0069bbb0 _$E334
// FUNCTION: STBC 0x0069bbc0 _$E333
// FUNCTION: STBC 0x0069bbd0 _$E339
// FUNCTION: STBC 0x0069bbe0 _$E338
// FUNCTION: STBC 0x0069bbf0 _$E344
// FUNCTION: STBC 0x0069bc00 _$E343
// FUNCTION: STBC 0x0069bc10 _$E348
// FUNCTION: STBC 0x0069bc20 _$E347
// FUNCTION: STBC 0x0069bc30 _$E353
// FUNCTION: STBC 0x0069bc40 _$E352
// FUNCTION: STBC 0x0069bc50 _$E357
// FUNCTION: STBC 0x0069bc60 _$E356
// FUNCTION: STBC 0x0069bc70 _$E361
// FUNCTION: STBC 0x0069bc80 _$E360
// FUNCTION: STBC 0x0069bc90 _$E366
// FUNCTION: STBC 0x0069bca0 _$E365
// FUNCTION: STBC 0x0069bcb0 _$E370
// FUNCTION: STBC 0x0069bcc0 _$E369
// FUNCTION: STBC 0x0069bcd0 _$E375
// FUNCTION: STBC 0x0069bce0 _$E374
// FUNCTION: STBC 0x0069bcf0 _$E379
// FUNCTION: STBC 0x0069bd00 _$E378
// FUNCTION: STBC 0x0069bd10 _$E383
// FUNCTION: STBC 0x0069bd20 _$E382
// FUNCTION: STBC 0x0069bd30 _$E388
// FUNCTION: STBC 0x0069bd40 _$E387
// FUNCTION: STBC 0x0069bd50 _$E393
// FUNCTION: STBC 0x0069bd60 _$E392
// FUNCTION: STBC 0x0069bd70 _$E397
// FUNCTION: STBC 0x0069bd80 _$E396
// FUNCTION: STBC 0x0069bd90 _$E401
// FUNCTION: STBC 0x0069bda0 _$E400
// FUNCTION: STBC 0x0069bdb0 _$E406
// FUNCTION: STBC 0x0069bdc0 _$E405
// FUNCTION: STBC 0x0069bdd0 _$E410
// FUNCTION: STBC 0x0069bde0 _$E409
// FUNCTION: STBC 0x0069bdf0 _$E414
// FUNCTION: STBC 0x0069be00 _$E413
// FUNCTION: STBC 0x0069be10 _$E418
// FUNCTION: STBC 0x0069be20 _$E417
// FUNCTION: STBC 0x0069be30 _$E422
// FUNCTION: STBC 0x0069be40 _$E421
// FUNCTION: STBC 0x0069be50 _$E431
// FUNCTION: STBC 0x0069be60 _$E430
// FUNCTION: STBC 0x0069be70 _$E436
// FUNCTION: STBC 0x0069be80 _$E435
// FUNCTION: STBC 0x0069be90 _$E440
// FUNCTION: STBC 0x0069bea0 _$E439
// FUNCTION: STBC 0x0069beb0 _$E445
// FUNCTION: STBC 0x0069bec0 _$E444
// FUNCTION: STBC 0x0069bed0 _$E450
// FUNCTION: STBC 0x0069bee0 _$E449
// FUNCTION: STBC 0x0069bef0 _$E520
// FUNCTION: STBC 0x0069bf00 _$E519
// FUNCTION: STBC 0x0069bf10 _$E525
// FUNCTION: STBC 0x0069bf20 _$E524
// FUNCTION: STBC 0x0069bf30 _$E529
// FUNCTION: STBC 0x0069bf40 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0069ba00 _$E552
// FUNCTION: STBC 0x0069ba20 _$E551

/*
================
WeaponSystemProperty::Cast

The property as a WeaponSystemProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0069af60 ?Cast@WeaponSystemProperty@@SAPAV1@PAVTGModelProperty@@@Z
WeaponSystemProperty *WeaponSystemProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_WEAPON_SYSTEM_PROPERTY ) ) {
		return (WeaponSystemProperty *)property;
	}
	return NULL;
}

/*
================
WeaponSystemProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0069af90
WeaponSystemProperty *WeaponSystemProperty::Create( char *name ) {
	WeaponSystemProperty *property = new WeaponSystemProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
WeaponSystemProperty::WeaponSystemProperty
================
*/
// FUNCTION: STBC 0x0069afe0
WeaponSystemProperty::WeaponSystemProperty( long id ) : PoweredSubsystemProperty( id ) {
	weaponSystemType = WST_UNKNOWN;
	singleFire = true;
	aimedWeapon = false;
	firingChainString.AssignC( "" );
}

/*
================
WeaponSystemProperty::~WeaponSystemProperty
================
*/
// FUNCTION: STBC 0x0069b210
WeaponSystemProperty::~WeaponSystemProperty( void ) {
}

/*
================
WeaponSystemProperty::Copy
================
*/
// FUNCTION: STBC 0x0069b270
bool WeaponSystemProperty::Copy( TGModelProperty *property ) {
	WeaponSystemProperty *weaponSystem = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetWeaponSystemType( weaponSystem->GetWeaponSystemType() );
		SetSingleFire( weaponSystem->IsSingleFire() );
		SetAimedWeapon( weaponSystem->IsAimedWeapon() );
		SetFiringChainString( &weaponSystem->GetFiringChainString() );
	}
	return copied;
}

/*
================
WeaponSystemProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x0069b310
void WeaponSystemProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	PoweredSubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
WeaponSystemProperty::WriteInit

The firing chain goes through a script TGString, kFiringChainString.
================
*/
// FUNCTION: STBC 0x0069b330
void WeaponSystemProperty::WriteInit( TGStream *stream, char *variableName ) {
	char *line = new char[2048];
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	sprintf( line, "%s.SetWeaponSystemType(%s.", variableName, variableName );
	switch ( GetWeaponSystemType() ) {
		case WST_UNKNOWN:
			strcat( line, "WST_UNKNOWN)\n" );
			break;
		case WST_PHASER:
			strcat( line, "WST_PHASER)\n" );
			break;
		case WST_TORPEDO:
			strcat( line, "WST_TORPEDO)\n" );
			break;
		case WST_PULSE:
			strcat( line, "WST_PULSE)\n" );
			break;
		case WST_TRACTOR:
			strcat( line, "WST_TRACTOR)\n" );
			break;
	}
	stream->WriteCLine( line );
	sprintf( line, "%s.SetSingleFire(%d)\n", variableName, IsSingleFire() == true );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetAimedWeapon(%d)\n", variableName, IsAimedWeapon() == true );
	stream->WriteCLine( line );

	char *chain = GetFiringChainString().GetCString();
	sprintf( line, "kFiringChainString = App.TGString()\n" );
	stream->WriteCLine( line );
	sprintf( line, "kFiringChainString.SetString(\"%s\")\n", chain );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetFiringChainString(kFiringChainString)\n", variableName );
	stream->WriteCLine( line );

	delete[] chain;
	delete line;
}

/*
================
WeaponSystemProperty::Serialize
================
*/
// FUNCTION: STBC 0x0069b4e0
bool WeaponSystemProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( weaponSystemType );
	stream->WriteBool( singleFire );
	stream->WriteBool( aimedWeapon );
	firingChainString.Serialize( stream );
	return true;
}

/*
================
WeaponSystemProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0069b530
bool WeaponSystemProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	weaponSystemType = stream->ReadLong();
	singleFire = stream->ReadBool();
	aimedWeapon = stream->ReadBool();
	firingChainString.UnSerialize( stream );
	return true;
}
