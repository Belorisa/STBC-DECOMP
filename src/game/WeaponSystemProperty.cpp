/*
===============================================================================

	WeaponSystemProperty.cpp

===============================================================================
*/

#include <iostream>

#include "WeaponSystemProperty.h"
#include "TGStream.h"
#include <string.h>

#include <stdio.h>
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0069a590 _$E32
// FUNCTION: STBC 0x0069a5a0 _$E29
// FUNCTION: STBC 0x0069a5b0 _$E31
// FUNCTION: STBC 0x0069a5c0 _$E30
// FUNCTION: STBC 0x0069a5d0 _$E38
// FUNCTION: STBC 0x0069a5e0 _$E35
// FUNCTION: STBC 0x0069a5f0 _$E37
// FUNCTION: STBC 0x0069a600 _$E36
// FUNCTION: STBC 0x0069aa10 _$E449
// FUNCTION: STBC 0x0069aa30 _$E448

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0069a610 _$E88
// FUNCTION: STBC 0x0069a620 _$E87
// FUNCTION: STBC 0x0069a630 _$E92
// FUNCTION: STBC 0x0069a640 _$E91
// FUNCTION: STBC 0x0069a650 _$E96
// FUNCTION: STBC 0x0069a660 _$E95
// FUNCTION: STBC 0x0069a670 _$E100
// FUNCTION: STBC 0x0069a680 _$E99
// FUNCTION: STBC 0x0069a690 _$E104
// FUNCTION: STBC 0x0069a6a0 _$E103
// FUNCTION: STBC 0x0069a6b0 _$E108
// FUNCTION: STBC 0x0069a6c0 _$E107
// FUNCTION: STBC 0x0069a6d0 _$E125
// FUNCTION: STBC 0x0069a6e0 _$E124
// FUNCTION: STBC 0x0069a6f0 _$E132
// FUNCTION: STBC 0x0069a700 _$E131
// FUNCTION: STBC 0x0069a710 _$E145
// FUNCTION: STBC 0x0069a720 _$E144
// FUNCTION: STBC 0x0069a730 _$E150
// FUNCTION: STBC 0x0069a740 _$E149
// FUNCTION: STBC 0x0069a750 _$E157
// FUNCTION: STBC 0x0069a760 _$E156
// FUNCTION: STBC 0x0069a770 _$E161
// FUNCTION: STBC 0x0069a780 _$E160
// FUNCTION: STBC 0x0069a790 _$E165
// FUNCTION: STBC 0x0069a7a0 _$E164
// FUNCTION: STBC 0x0069a7b0 _$E172
// FUNCTION: STBC 0x0069a7c0 _$E171
// FUNCTION: STBC 0x0069a7d0 _$E182
// FUNCTION: STBC 0x0069a7e0 _$E181
// FUNCTION: STBC 0x0069a7f0 _$E186
// FUNCTION: STBC 0x0069a800 _$E185
// FUNCTION: STBC 0x0069a810 _$E191
// FUNCTION: STBC 0x0069a820 _$E190
// FUNCTION: STBC 0x0069a830 _$E200
// FUNCTION: STBC 0x0069a840 _$E199
// FUNCTION: STBC 0x0069a850 _$E204
// FUNCTION: STBC 0x0069a860 _$E203
// FUNCTION: STBC 0x0069a870 _$E208
// FUNCTION: STBC 0x0069a880 _$E207
// FUNCTION: STBC 0x0069a890 _$E215
// FUNCTION: STBC 0x0069a8a0 _$E214
// FUNCTION: STBC 0x0069a8b0 _$E219
// FUNCTION: STBC 0x0069a8c0 _$E218
// FUNCTION: STBC 0x0069a8d0 _$E225
// FUNCTION: STBC 0x0069a8e0 _$E224
// FUNCTION: STBC 0x0069a8f0 _$E229
// FUNCTION: STBC 0x0069a900 _$E228
// FUNCTION: STBC 0x0069a910 _$E233
// FUNCTION: STBC 0x0069a920 _$E232
// FUNCTION: STBC 0x0069a930 _$E237
// FUNCTION: STBC 0x0069a940 _$E236
// FUNCTION: STBC 0x0069a950 _$E241
// FUNCTION: STBC 0x0069a960 _$E240
// FUNCTION: STBC 0x0069a970 _$E245
// FUNCTION: STBC 0x0069a980 _$E244
// FUNCTION: STBC 0x0069a990 _$E249
// FUNCTION: STBC 0x0069a9a0 _$E248
// FUNCTION: STBC 0x0069a9b0 _$E253
// FUNCTION: STBC 0x0069a9c0 _$E252
// FUNCTION: STBC 0x0069a9d0 _$E257
// FUNCTION: STBC 0x0069a9e0 _$E256
// FUNCTION: STBC 0x0069a9f0 _$E261
// FUNCTION: STBC 0x0069aa00 _$E260
// FUNCTION: STBC 0x0069aa40 _$E265
// FUNCTION: STBC 0x0069aa50 _$E264
// FUNCTION: STBC 0x0069aa60 _$E270
// FUNCTION: STBC 0x0069aa70 _$E269
// FUNCTION: STBC 0x0069aa80 _$E274
// FUNCTION: STBC 0x0069aa90 _$E273
// FUNCTION: STBC 0x0069aaa0 _$E279
// FUNCTION: STBC 0x0069aab0 _$E278
// FUNCTION: STBC 0x0069aac0 _$E283
// FUNCTION: STBC 0x0069aad0 _$E282
// FUNCTION: STBC 0x0069aae0 _$E287
// FUNCTION: STBC 0x0069aaf0 _$E286
// FUNCTION: STBC 0x0069ab00 _$E291
// FUNCTION: STBC 0x0069ab10 _$E290
// FUNCTION: STBC 0x0069ab20 _$E295
// FUNCTION: STBC 0x0069ab30 _$E294
// FUNCTION: STBC 0x0069ab40 _$E300
// FUNCTION: STBC 0x0069ab50 _$E299
// FUNCTION: STBC 0x0069ab60 _$E304
// FUNCTION: STBC 0x0069ab70 _$E303
// FUNCTION: STBC 0x0069ab80 _$E308
// FUNCTION: STBC 0x0069ab90 _$E307
// FUNCTION: STBC 0x0069aba0 _$E312
// FUNCTION: STBC 0x0069abb0 _$E311
// FUNCTION: STBC 0x0069abc0 _$E318
// FUNCTION: STBC 0x0069abd0 _$E317
// FUNCTION: STBC 0x0069abe0 _$E323
// FUNCTION: STBC 0x0069abf0 _$E322
// FUNCTION: STBC 0x0069ac00 _$E328
// FUNCTION: STBC 0x0069ac10 _$E327
// FUNCTION: STBC 0x0069ac20 _$E332
// FUNCTION: STBC 0x0069ac30 _$E331
// FUNCTION: STBC 0x0069ac40 _$E337
// FUNCTION: STBC 0x0069ac50 _$E336
// FUNCTION: STBC 0x0069ac60 _$E341
// FUNCTION: STBC 0x0069ac70 _$E340
// FUNCTION: STBC 0x0069ac80 _$E345
// FUNCTION: STBC 0x0069ac90 _$E344
// FUNCTION: STBC 0x0069aca0 _$E350
// FUNCTION: STBC 0x0069acb0 _$E349
// FUNCTION: STBC 0x0069acc0 _$E354
// FUNCTION: STBC 0x0069acd0 _$E353
// FUNCTION: STBC 0x0069ace0 _$E359
// FUNCTION: STBC 0x0069acf0 _$E358
// FUNCTION: STBC 0x0069ad00 _$E363
// FUNCTION: STBC 0x0069ad10 _$E362
// FUNCTION: STBC 0x0069ad20 _$E367
// FUNCTION: STBC 0x0069ad30 _$E366
// FUNCTION: STBC 0x0069ad40 _$E372
// FUNCTION: STBC 0x0069ad50 _$E371
// FUNCTION: STBC 0x0069ad60 _$E377
// FUNCTION: STBC 0x0069ad70 _$E376
// FUNCTION: STBC 0x0069ad80 _$E381
// FUNCTION: STBC 0x0069ad90 _$E380
// FUNCTION: STBC 0x0069ada0 _$E385
// FUNCTION: STBC 0x0069adb0 _$E384
// FUNCTION: STBC 0x0069adc0 _$E389
// FUNCTION: STBC 0x0069add0 _$E388
// FUNCTION: STBC 0x0069ade0 _$E393
// FUNCTION: STBC 0x0069adf0 _$E392
// FUNCTION: STBC 0x0069ae00 _$E397
// FUNCTION: STBC 0x0069ae10 _$E396
// FUNCTION: STBC 0x0069ae20 _$E401
// FUNCTION: STBC 0x0069ae30 _$E400
// FUNCTION: STBC 0x0069ae40 _$E405
// FUNCTION: STBC 0x0069ae50 _$E404
// FUNCTION: STBC 0x0069ae60 _$E409
// FUNCTION: STBC 0x0069ae70 _$E408
// FUNCTION: STBC 0x0069ae80 _$E414
// FUNCTION: STBC 0x0069ae90 _$E413
// FUNCTION: STBC 0x0069aea0 _$E418
// FUNCTION: STBC 0x0069aeb0 _$E417
// FUNCTION: STBC 0x0069aec0 _$E423
// FUNCTION: STBC 0x0069aed0 _$E422
// FUNCTION: STBC 0x0069aee0 _$E428
// FUNCTION: STBC 0x0069aef0 _$E427
// FUNCTION: STBC 0x0069af00 _$E432
// FUNCTION: STBC 0x0069af10 _$E431
// FUNCTION: STBC 0x0069af20 _$E437
// FUNCTION: STBC 0x0069af30 _$E436
// FUNCTION: STBC 0x0069af40 _$E441
// FUNCTION: STBC 0x0069af50 _$E440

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
WeaponSystemProperty::WriteScript

Writes "<variable> = App.WeaponSystemProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x0069b0e0
void WeaponSystemProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.WeaponSystemProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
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
