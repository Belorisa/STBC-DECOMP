/*
===============================================================================

	TorpedoSystemProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>

#include "TorpedoSystemProperty.h"
#include "TorpedoAmmoType.h"
#include "PyEmbed.h"
#include <string.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00694610 _$E36
// FUNCTION: STBC 0x00694620 _$E33
// FUNCTION: STBC 0x00694630 _$E35
// FUNCTION: STBC 0x00694640 _$E34
// FUNCTION: STBC 0x00694650 _$E42
// FUNCTION: STBC 0x00694660 _$E39
// FUNCTION: STBC 0x00694670 _$E41
// FUNCTION: STBC 0x00694680 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00694690 _$E87
// FUNCTION: STBC 0x006946a0 _$E86
// FUNCTION: STBC 0x006946b0 _$E91
// FUNCTION: STBC 0x006946c0 _$E90
// FUNCTION: STBC 0x006946d0 _$E111
// FUNCTION: STBC 0x006946e0 _$E110
// FUNCTION: STBC 0x006946f0 _$E115
// FUNCTION: STBC 0x00694700 _$E114
// FUNCTION: STBC 0x00694710 _$E119
// FUNCTION: STBC 0x00694720 _$E118
// FUNCTION: STBC 0x00694730 _$E123
// FUNCTION: STBC 0x00694740 _$E122
// FUNCTION: STBC 0x00694750 _$E129
// FUNCTION: STBC 0x00694760 _$E128
// FUNCTION: STBC 0x00694770 _$E140
// FUNCTION: STBC 0x00694780 _$E139
// FUNCTION: STBC 0x00694790 _$E154
// FUNCTION: STBC 0x006947a0 _$E153
// FUNCTION: STBC 0x006947b0 _$E159
// FUNCTION: STBC 0x006947c0 _$E158
// FUNCTION: STBC 0x006947d0 _$E168
// FUNCTION: STBC 0x006947e0 _$E167
// FUNCTION: STBC 0x006947f0 _$E172
// FUNCTION: STBC 0x00694800 _$E171
// FUNCTION: STBC 0x00694810 _$E179
// FUNCTION: STBC 0x00694820 _$E178
// FUNCTION: STBC 0x00694830 _$E186
// FUNCTION: STBC 0x00694840 _$E185
// FUNCTION: STBC 0x00694850 _$E196
// FUNCTION: STBC 0x00694860 _$E195
// FUNCTION: STBC 0x00694870 _$E200
// FUNCTION: STBC 0x00694880 _$E199
// FUNCTION: STBC 0x00694890 _$E205
// FUNCTION: STBC 0x006948a0 _$E204
// FUNCTION: STBC 0x006948b0 _$E210
// FUNCTION: STBC 0x006948c0 _$E209
// FUNCTION: STBC 0x006948d0 _$E219
// FUNCTION: STBC 0x006948e0 _$E218
// FUNCTION: STBC 0x006948f0 _$E223
// FUNCTION: STBC 0x00694900 _$E222
// FUNCTION: STBC 0x00694910 _$E230
// FUNCTION: STBC 0x00694920 _$E229
// FUNCTION: STBC 0x00694930 _$E234
// FUNCTION: STBC 0x00694940 _$E233
// FUNCTION: STBC 0x00694950 _$E240
// FUNCTION: STBC 0x00694960 _$E239
// FUNCTION: STBC 0x00694970 _$E244
// FUNCTION: STBC 0x00694980 _$E243
// FUNCTION: STBC 0x00694990 _$E248
// FUNCTION: STBC 0x006949a0 _$E247
// FUNCTION: STBC 0x006949b0 _$E252
// FUNCTION: STBC 0x006949c0 _$E251
// FUNCTION: STBC 0x006949d0 _$E256
// FUNCTION: STBC 0x006949e0 _$E255
// FUNCTION: STBC 0x006949f0 _$E260
// FUNCTION: STBC 0x00694a00 _$E259
// FUNCTION: STBC 0x00694a10 _$E264
// FUNCTION: STBC 0x00694a20 _$E263
// FUNCTION: STBC 0x00694a30 _$E268
// FUNCTION: STBC 0x00694a40 _$E267
// FUNCTION: STBC 0x00694a50 _$E272
// FUNCTION: STBC 0x00694a60 _$E271
// FUNCTION: STBC 0x00694a70 _$E276
// FUNCTION: STBC 0x00694a80 _$E275
// FUNCTION: STBC 0x00694a90 _$E281
// FUNCTION: STBC 0x00694aa0 _$E280
// FUNCTION: STBC 0x00694ab0 _$E286
// FUNCTION: STBC 0x00694ac0 _$E285
// FUNCTION: STBC 0x00694ad0 _$E290
// FUNCTION: STBC 0x00694ae0 _$E289
// FUNCTION: STBC 0x00694af0 _$E295
// FUNCTION: STBC 0x00694b00 _$E294
// FUNCTION: STBC 0x00694b40 _$E299
// FUNCTION: STBC 0x00694b50 _$E298
// FUNCTION: STBC 0x00694b60 _$E303
// FUNCTION: STBC 0x00694b70 _$E302
// FUNCTION: STBC 0x00694b80 _$E307
// FUNCTION: STBC 0x00694b90 _$E306
// FUNCTION: STBC 0x00694ba0 _$E311
// FUNCTION: STBC 0x00694bb0 _$E310
// FUNCTION: STBC 0x00694bc0 _$E316
// FUNCTION: STBC 0x00694bd0 _$E315
// FUNCTION: STBC 0x00694be0 _$E320
// FUNCTION: STBC 0x00694bf0 _$E319
// FUNCTION: STBC 0x00694c00 _$E324
// FUNCTION: STBC 0x00694c10 _$E323
// FUNCTION: STBC 0x00694c20 _$E328
// FUNCTION: STBC 0x00694c30 _$E327
// FUNCTION: STBC 0x00694c40 _$E334
// FUNCTION: STBC 0x00694c50 _$E333
// FUNCTION: STBC 0x00694c60 _$E339
// FUNCTION: STBC 0x00694c70 _$E338
// FUNCTION: STBC 0x00694c80 _$E344
// FUNCTION: STBC 0x00694c90 _$E343
// FUNCTION: STBC 0x00694ca0 _$E348
// FUNCTION: STBC 0x00694cb0 _$E347
// FUNCTION: STBC 0x00694cc0 _$E353
// FUNCTION: STBC 0x00694cd0 _$E352
// FUNCTION: STBC 0x00694ce0 _$E357
// FUNCTION: STBC 0x00694cf0 _$E356
// FUNCTION: STBC 0x00694d00 _$E361
// FUNCTION: STBC 0x00694d10 _$E360
// FUNCTION: STBC 0x00694d20 _$E366
// FUNCTION: STBC 0x00694d30 _$E365
// FUNCTION: STBC 0x00694d40 _$E370
// FUNCTION: STBC 0x00694d50 _$E369
// FUNCTION: STBC 0x00694d60 _$E375
// FUNCTION: STBC 0x00694d70 _$E374
// FUNCTION: STBC 0x00694d80 _$E379
// FUNCTION: STBC 0x00694d90 _$E378
// FUNCTION: STBC 0x00694da0 _$E383
// FUNCTION: STBC 0x00694db0 _$E382
// FUNCTION: STBC 0x00694dc0 _$E388
// FUNCTION: STBC 0x00694dd0 _$E387
// FUNCTION: STBC 0x00694de0 _$E393
// FUNCTION: STBC 0x00694df0 _$E392
// FUNCTION: STBC 0x00694e00 _$E397
// FUNCTION: STBC 0x00694e10 _$E396
// FUNCTION: STBC 0x00694e20 _$E401
// FUNCTION: STBC 0x00694e30 _$E400
// FUNCTION: STBC 0x00694e40 _$E406
// FUNCTION: STBC 0x00694e50 _$E405
// FUNCTION: STBC 0x00694e60 _$E410
// FUNCTION: STBC 0x00694e70 _$E409
// FUNCTION: STBC 0x00694e80 _$E414
// FUNCTION: STBC 0x00694e90 _$E413
// FUNCTION: STBC 0x00694ea0 _$E418
// FUNCTION: STBC 0x00694eb0 _$E417
// FUNCTION: STBC 0x00694ec0 _$E422
// FUNCTION: STBC 0x00694ed0 _$E421
// FUNCTION: STBC 0x00694ee0 _$E431
// FUNCTION: STBC 0x00694ef0 _$E430
// FUNCTION: STBC 0x00694f00 _$E436
// FUNCTION: STBC 0x00694f10 _$E435
// FUNCTION: STBC 0x00694f20 _$E440
// FUNCTION: STBC 0x00694f30 _$E439
// FUNCTION: STBC 0x00694f40 _$E445
// FUNCTION: STBC 0x00694f50 _$E444
// FUNCTION: STBC 0x00694f60 _$E450
// FUNCTION: STBC 0x00694f70 _$E449
// FUNCTION: STBC 0x00694f80 _$E520
// FUNCTION: STBC 0x00694f90 _$E519
// FUNCTION: STBC 0x00694fa0 _$E525
// FUNCTION: STBC 0x00694fb0 _$E524
// FUNCTION: STBC 0x00694fc0 _$E529
// FUNCTION: STBC 0x00694fd0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00694b10 _$E572
// FUNCTION: STBC 0x00694b30 _$E571

/*
================
TorpedoSystemProperty::Cast

The property as a TorpedoSystemProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00693ed0
TorpedoSystemProperty *TorpedoSystemProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_TORPEDO_SYSTEM_PROPERTY ) ) {
		return (TorpedoSystemProperty *)property;
	}
	return NULL;
}

/*
================
TorpedoSystemProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00693f00
TorpedoSystemProperty *TorpedoSystemProperty::Create( char *name ) {
	TorpedoSystemProperty *property = new TorpedoSystemProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
TorpedoSystemProperty::TorpedoSystemProperty
================
*/
// FUNCTION: STBC 0x00693f60
TorpedoSystemProperty::TorpedoSystemProperty( long id ) : WeaponSystemProperty( id ) {
	SetWeaponSystemType(WST_TORPEDO);
	numAmmoTypes = 1;
}

/*
================
TorpedoSystemProperty::~TorpedoSystemProperty
================
*/
// FUNCTION: STBC 0x006941a0
TorpedoSystemProperty::~TorpedoSystemProperty( void ) {
}

/*
================
TorpedoAmmoType::TorpedoAmmoType
================
*/
// FUNCTION: STBC 0x00694200
TorpedoAmmoType::TorpedoAmmoType( void ) {
	maxTorpedoes = 400;
	torpedoScript = NULL;
	launchSound = NULL;
	launchSpeed = 1.0f;
}

/*
================
TorpedoAmmoType::~TorpedoAmmoType
================
*/
// FUNCTION: STBC 0x00694220
TorpedoAmmoType::~TorpedoAmmoType( void ) {
	SetTorpedoScript( NULL );
	launchSound = NULL;
}

/*
================
TorpedoAmmoType::SetTorpedoScript

Replaces the script with a copy, and asks it for the launch speed and
sound.
================
*/
// FUNCTION: STBC 0x00694240
void TorpedoAmmoType::SetTorpedoScript( char *script ) {
	if ( torpedoScript != NULL ) {
		delete torpedoScript;
		torpedoScript = NULL;
	}
	launchSpeed = 1.0f;
	launchSound = NULL;
	if ( script != NULL ) {
		torpedoScript = new char[strlen( script ) + 1];
		strcpy( torpedoScript, script );
		PyEmbed::CallFunction( torpedoScript, "GetLaunchSpeed", "f", &launchSpeed, "" );
		PyEmbed::CallFunction( torpedoScript, "GetLaunchSound", "z", &launchSound, "" );
	}
}

/*
================
TorpedoAmmoType::GetPowerCost

The script's GetPowerCost; 0 without a script.
================
*/
// FUNCTION: STBC 0x006942f0
float TorpedoAmmoType::GetPowerCost( void ) {
	float powerCost = 0.0f;
	if ( torpedoScript != NULL ) {
		PyEmbed::CallFunction( torpedoScript, "GetPowerCost", "f", &powerCost, "" );
	}
	return powerCost;
}

/*
================
TorpedoAmmoType::GetAmmoName

The script's GetName; NULL without a script.
================
*/
// FUNCTION: STBC 0x00694330
char *TorpedoAmmoType::GetAmmoName( void ) {
	char *name = NULL;
	if ( torpedoScript != NULL ) {
		PyEmbed::CallFunction( torpedoScript, "GetName", "z", &name, "" );
	}
	return name;
}

/*
================
TorpedoSystemProperty::Copy
================
*/
// FUNCTION: STBC 0x00694370
bool TorpedoSystemProperty::Copy( TGModelProperty *property ) {
	TorpedoSystemProperty *torpedoSystem = Cast( property );
	bool copied = WeaponSystemProperty::Copy( property );
	if ( copied == true ) {
		for ( int i = 0; i < MAX_AMMO_TYPES; i++ ) {
			SetMaxTorpedoes( i, torpedoSystem->GetMaxTorpedoes( i ) );
			SetTorpedoScript( i, torpedoSystem->GetTorpedoScript( i ) );
		}
		SetNumAmmoTypes( torpedoSystem->GetNumAmmoTypes() );
	}
	return copied;
}

/*
================
TorpedoSystemProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x006943e0
void TorpedoSystemProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	WeaponSystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
TorpedoSystemProperty::WriteInit

Writes the count and script of each torpedo type in use, then the number of
types.
================
*/
// FUNCTION: STBC 0x00694400
void TorpedoSystemProperty::WriteInit( TGStream *stream, char *variableName ) {
	char *line = new char[2048];

	WeaponSystemProperty::WriteInit( stream, variableName );

	for ( int i = 0; i < MAX_AMMO_TYPES; i++ ) {
		if ( i < numAmmoTypes ) {
			sprintf( line, "%s.SetMaxTorpedoes(%d, %d)\n", variableName, i, GetMaxTorpedoes( i ) );
			stream->WriteCLine( line );
			sprintf( line, "%s.SetTorpedoScript(%d, \"%s\")\n", variableName, i, GetTorpedoScript( i ) );
			stream->WriteCLine( line );
		}
	}
	sprintf( line, "%s.SetNumAmmoTypes(%d)\n", variableName, numAmmoTypes );
	stream->WriteCLine( line );

	delete line;
}

/*
================
TorpedoSystemProperty::GetAmmoType

The torpedo type with the given number (invented name).
================
*/
// FUNCTION: STBC 0x006944c0
TorpedoAmmoType *TorpedoSystemProperty::GetAmmoType( int index ) {
	return &ammoTypes[index];
}

/*
================
TorpedoSystemProperty::GetMaxTorpedoes

How many torpedoes of the type the system carries.
================
*/
// FUNCTION: STBC 0x006944d0
int TorpedoSystemProperty::GetMaxTorpedoes( int index ) {
	return ammoTypes[index].GetMaxTorpedoes();
}

/*
================
TorpedoSystemProperty::GetTorpedoScript

The script that describes the torpedoes of the type.
================
*/
// FUNCTION: STBC 0x006944e0
char *TorpedoSystemProperty::GetTorpedoScript( int index ) {
	return ammoTypes[index].GetTorpedoScript();
}

/*
================
TorpedoSystemProperty::SetMaxTorpedoes
================
*/
// FUNCTION: STBC 0x006944f0
void TorpedoSystemProperty::SetMaxTorpedoes( int index, int maxTorpedoes ) {
	ammoTypes[index].SetMaxTorpedoes( maxTorpedoes );
}

/*
================
TorpedoSystemProperty::SetTorpedoScript

Replaces the script that describes the torpedoes of the type.
================
*/
// FUNCTION: STBC 0x00694510
void TorpedoSystemProperty::SetTorpedoScript( int index, char *script ) {
	ammoTypes[index].SetTorpedoScript( script );
}

/*
================
TorpedoSystemProperty::Serialize
================
*/
// FUNCTION: STBC 0x00694530
bool TorpedoSystemProperty::Serialize( TGStream *stream ) {
	if ( !WeaponSystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( numAmmoTypes );
	for ( int i = 0; i < MAX_AMMO_TYPES; i++ ) {
		stream->WriteInt( ammoTypes[i].GetMaxTorpedoes() );
		stream->WriteAllocatedString( ammoTypes[i].GetTorpedoScript() );
		stream->WriteFloat( ammoTypes[i].launchSpeed );
		stream->WriteAllocatedString( ammoTypes[i].GetLaunchSound() );
	}
	return true;
}

/*
================
TorpedoSystemProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x006945a0
bool TorpedoSystemProperty::UnSerialize( TGStream *stream ) {
	if ( !WeaponSystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	numAmmoTypes = stream->ReadLong();
	for ( int i = 0; i < MAX_AMMO_TYPES; i++ ) {
		ammoTypes[i].SetMaxTorpedoes(stream->ReadInt());
		ammoTypes[i].SetModuleName(stream->ReadAllocatedString( -1 ));
		ammoTypes[i].SetLaunchSpeed(stream->ReadFloat());
		ammoTypes[i].SetLaunchSound(stream->ReadAllocatedString( -1 ));
	}
	return true;
}
