/*
===============================================================================

	ShipProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ShipProperty.h"

#include <stdio.h>

#include <string.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00691a20 _$E36
// FUNCTION: STBC 0x00691a30 _$E33
// FUNCTION: STBC 0x00691a40 _$E35
// FUNCTION: STBC 0x00691a50 _$E34
// FUNCTION: STBC 0x00691a60 _$E42
// FUNCTION: STBC 0x00691a70 _$E39
// FUNCTION: STBC 0x00691a80 _$E41
// FUNCTION: STBC 0x00691a90 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00691aa0 _$E87
// FUNCTION: STBC 0x00691ab0 _$E86
// FUNCTION: STBC 0x00691ac0 _$E91
// FUNCTION: STBC 0x00691ad0 _$E90
// FUNCTION: STBC 0x00691ae0 _$E111
// FUNCTION: STBC 0x00691af0 _$E110
// FUNCTION: STBC 0x00691b00 _$E115
// FUNCTION: STBC 0x00691b10 _$E114
// FUNCTION: STBC 0x00691b20 _$E119
// FUNCTION: STBC 0x00691b30 _$E118
// FUNCTION: STBC 0x00691b40 _$E123
// FUNCTION: STBC 0x00691b50 _$E122
// FUNCTION: STBC 0x00691b60 _$E129
// FUNCTION: STBC 0x00691b70 _$E128
// FUNCTION: STBC 0x00691b80 _$E140
// FUNCTION: STBC 0x00691b90 _$E139
// FUNCTION: STBC 0x00691ba0 _$E154
// FUNCTION: STBC 0x00691bb0 _$E153
// FUNCTION: STBC 0x00691bc0 _$E159
// FUNCTION: STBC 0x00691bd0 _$E158
// FUNCTION: STBC 0x00691be0 _$E168
// FUNCTION: STBC 0x00691bf0 _$E167
// FUNCTION: STBC 0x00691c00 _$E172
// FUNCTION: STBC 0x00691c10 _$E171
// FUNCTION: STBC 0x00691c20 _$E179
// FUNCTION: STBC 0x00691c30 _$E178
// FUNCTION: STBC 0x00691c40 _$E186
// FUNCTION: STBC 0x00691c50 _$E185
// FUNCTION: STBC 0x00691c60 _$E196
// FUNCTION: STBC 0x00691c70 _$E195
// FUNCTION: STBC 0x00691c80 _$E200
// FUNCTION: STBC 0x00691c90 _$E199
// FUNCTION: STBC 0x00691ca0 _$E205
// FUNCTION: STBC 0x00691cb0 _$E204
// FUNCTION: STBC 0x00691cc0 _$E210
// FUNCTION: STBC 0x00691cd0 _$E209
// FUNCTION: STBC 0x00691ce0 _$E219
// FUNCTION: STBC 0x00691cf0 _$E218
// FUNCTION: STBC 0x00691d00 _$E223
// FUNCTION: STBC 0x00691d10 _$E222
// FUNCTION: STBC 0x00691d20 _$E230
// FUNCTION: STBC 0x00691d30 _$E229
// FUNCTION: STBC 0x00691d40 _$E234
// FUNCTION: STBC 0x00691d50 _$E233
// FUNCTION: STBC 0x00691d60 _$E240
// FUNCTION: STBC 0x00691d70 _$E239
// FUNCTION: STBC 0x00691d80 _$E244
// FUNCTION: STBC 0x00691d90 _$E243
// FUNCTION: STBC 0x00691da0 _$E248
// FUNCTION: STBC 0x00691db0 _$E247
// FUNCTION: STBC 0x00691dc0 _$E252
// FUNCTION: STBC 0x00691dd0 _$E251
// FUNCTION: STBC 0x00691de0 _$E256
// FUNCTION: STBC 0x00691df0 _$E255
// FUNCTION: STBC 0x00691e00 _$E260
// FUNCTION: STBC 0x00691e10 _$E259
// FUNCTION: STBC 0x00691e20 _$E264
// FUNCTION: STBC 0x00691e30 _$E263
// FUNCTION: STBC 0x00691e40 _$E268
// FUNCTION: STBC 0x00691e50 _$E267
// FUNCTION: STBC 0x00691e60 _$E272
// FUNCTION: STBC 0x00691e70 _$E271
// FUNCTION: STBC 0x00691e80 _$E276
// FUNCTION: STBC 0x00691e90 _$E275
// FUNCTION: STBC 0x00691ed0 _$E281
// FUNCTION: STBC 0x00691ee0 _$E280
// FUNCTION: STBC 0x00691ef0 _$E286
// FUNCTION: STBC 0x00691f00 _$E285
// FUNCTION: STBC 0x00691f10 _$E290
// FUNCTION: STBC 0x00691f20 _$E289
// FUNCTION: STBC 0x00691f30 _$E295
// FUNCTION: STBC 0x00691f40 _$E294
// FUNCTION: STBC 0x00691f50 _$E299
// FUNCTION: STBC 0x00691f60 _$E298
// FUNCTION: STBC 0x00691f70 _$E303
// FUNCTION: STBC 0x00691f80 _$E302
// FUNCTION: STBC 0x00691f90 _$E307
// FUNCTION: STBC 0x00691fa0 _$E306
// FUNCTION: STBC 0x00691fb0 _$E311
// FUNCTION: STBC 0x00691fc0 _$E310
// FUNCTION: STBC 0x00691fd0 _$E316
// FUNCTION: STBC 0x00691fe0 _$E315
// FUNCTION: STBC 0x00691ff0 _$E320
// FUNCTION: STBC 0x00692000 _$E319
// FUNCTION: STBC 0x00692010 _$E324
// FUNCTION: STBC 0x00692020 _$E323
// FUNCTION: STBC 0x00692030 _$E328
// FUNCTION: STBC 0x00692040 _$E327
// FUNCTION: STBC 0x00692050 _$E334
// FUNCTION: STBC 0x00692060 _$E333
// FUNCTION: STBC 0x00692070 _$E339
// FUNCTION: STBC 0x00692080 _$E338
// FUNCTION: STBC 0x00692090 _$E344
// FUNCTION: STBC 0x006920a0 _$E343
// FUNCTION: STBC 0x006920b0 _$E348
// FUNCTION: STBC 0x006920c0 _$E347
// FUNCTION: STBC 0x006920d0 _$E353
// FUNCTION: STBC 0x006920e0 _$E352
// FUNCTION: STBC 0x006920f0 _$E357
// FUNCTION: STBC 0x00692100 _$E356
// FUNCTION: STBC 0x00692110 _$E361
// FUNCTION: STBC 0x00692120 _$E360
// FUNCTION: STBC 0x00692130 _$E366
// FUNCTION: STBC 0x00692140 _$E365
// FUNCTION: STBC 0x00692150 _$E370
// FUNCTION: STBC 0x00692160 _$E369
// FUNCTION: STBC 0x00692170 _$E375
// FUNCTION: STBC 0x00692180 _$E374
// FUNCTION: STBC 0x00692190 _$E379
// FUNCTION: STBC 0x006921a0 _$E378
// FUNCTION: STBC 0x006921b0 _$E383
// FUNCTION: STBC 0x006921c0 _$E382
// FUNCTION: STBC 0x006921d0 _$E388
// FUNCTION: STBC 0x006921e0 _$E387
// FUNCTION: STBC 0x006921f0 _$E393
// FUNCTION: STBC 0x00692200 _$E392
// FUNCTION: STBC 0x00692210 _$E397
// FUNCTION: STBC 0x00692220 _$E396
// FUNCTION: STBC 0x00692230 _$E401
// FUNCTION: STBC 0x00692240 _$E400
// FUNCTION: STBC 0x00692250 _$E406
// FUNCTION: STBC 0x00692260 _$E405
// FUNCTION: STBC 0x00692270 _$E410
// FUNCTION: STBC 0x00692280 _$E409
// FUNCTION: STBC 0x00692290 _$E414
// FUNCTION: STBC 0x006922a0 _$E413
// FUNCTION: STBC 0x006922b0 _$E418
// FUNCTION: STBC 0x006922c0 _$E417
// FUNCTION: STBC 0x006922d0 _$E422
// FUNCTION: STBC 0x006922e0 _$E421
// FUNCTION: STBC 0x006922f0 _$E431
// FUNCTION: STBC 0x00692300 _$E430
// FUNCTION: STBC 0x00692310 _$E436
// FUNCTION: STBC 0x00692320 _$E435
// FUNCTION: STBC 0x00692330 _$E440
// FUNCTION: STBC 0x00692340 _$E439
// FUNCTION: STBC 0x00692350 _$E445
// FUNCTION: STBC 0x00692360 _$E444
// FUNCTION: STBC 0x00692370 _$E450
// FUNCTION: STBC 0x00692380 _$E449
// FUNCTION: STBC 0x00692390 _$E520
// FUNCTION: STBC 0x006923a0 _$E519
// FUNCTION: STBC 0x006923b0 _$E525
// FUNCTION: STBC 0x006923c0 _$E524
// FUNCTION: STBC 0x006923d0 _$E529
// FUNCTION: STBC 0x006923e0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00691ea0 _$E552
// FUNCTION: STBC 0x00691ec0 _$E551

/*
================
ShipProperty::Cast

The property as a ShipProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00691190
ShipProperty *ShipProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_SHIP_PROPERTY ) ) {
		return (ShipProperty *)property;
	}
	return NULL;
}

/*
================
ShipProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x006911c0
ShipProperty *ShipProperty::Create( char *name ) {
	ShipProperty *property = new ShipProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
ShipProperty::ShipProperty
================
*/
// FUNCTION: STBC 0x00691210
ShipProperty::ShipProperty( long id ) : TGModelProperty( id ) {
	genus = GENUS_UNKNOWN;
	species = SPECIES_UNKNOWN;
	mass = 1.0f;
	rotationalInertia = 1.0f;
	shipName = NULL;
	modelFilename = NULL;
	damageResolution = 15.0f;
	affiliation = 0;
	stationary = false;
	aiString = new char[strlen( "" ) + 1];
	strcpy( aiString, "" );
	deathExplosionSound = new char[strlen( "" ) + 1];
	strcpy( deathExplosionSound, "" );
}

/*
================
ShipProperty::~ShipProperty
================
*/
// FUNCTION: STBC 0x006914a0
ShipProperty::~ShipProperty( void ) {
	if ( shipName != NULL ) {
		delete shipName;
		shipName = NULL;
	}
	if ( modelFilename != NULL ) {
		delete modelFilename;
		modelFilename = NULL;
	}
	if ( aiString != NULL ) {
		delete aiString;
		aiString = NULL;
	}
	if ( deathExplosionSound != NULL ) {
		delete deathExplosionSound;
		deathExplosionSound = NULL;
	}
}

/*
================
ShipProperty::Copy
================
*/
// FUNCTION: STBC 0x00691510
bool ShipProperty::Copy( TGModelProperty *property ) {
	ShipProperty *ship = Cast( property );
	bool copied = TGModelProperty::Copy( property );
	if ( copied == true ) {
		SetGenus( ship->GetGenus() );
		SetSpecies( ship->GetSpecies() );
		SetMass( ship->GetMass() );
		SetRotationalInertia( ship->GetRotationalInertia() );
		SetShipName( ship->GetShipName() );
		SetModelFilename( ship->GetModelFilename() );
		SetDamageResolution( ship->GetDamageResolution() );
		SetAffiliation( ship->GetAffiliation() );
		SetStationary( ship->IsStationary() );
		SetAIString( ship->GetAIString() );
		SetDeathExplosionSound( ship->GetDeathExplosionSound() );
	}
	return copied;
}

/*
================
ShipProperty::ShowDisplayModel

A ship property has nothing to show on the model.
================
*/
// FUNCTION: STBC 0x006915a0
void ShipProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
}

/*
================
ShipProperty::SetShipName

Keeps a copy of the name.
================
*/
// FUNCTION: STBC 0x006915b0
void ShipProperty::SetShipName( char *name ) {
	if ( shipName != NULL ) {
		delete shipName;
		shipName = NULL;
	}
	if ( name != NULL ) {
		shipName = new char[strlen( name ) + 1];
		strcpy( shipName, name );
	}
}

/*
================
ShipProperty::SetModelFilename

Keeps a copy of the file name.
================
*/
// FUNCTION: STBC 0x00691620
void ShipProperty::SetModelFilename( char *filename ) {
	if ( modelFilename != NULL ) {
		delete modelFilename;
		modelFilename = NULL;
	}
	if ( filename != NULL ) {
		modelFilename = new char[strlen( filename ) + 1];
		strcpy( modelFilename, filename );
	}
}

/*
================
ShipProperty::SetAIString

Keeps a copy of the string.
================
*/
// FUNCTION: STBC 0x00691690
void ShipProperty::SetAIString( char *string ) {
	if ( aiString != NULL ) {
		delete aiString;
		aiString = NULL;
	}
	if ( string != NULL ) {
		aiString = new char[strlen( string ) + 1];
		strcpy( aiString, string );
	}
}

/*
================
ShipProperty::SetDeathExplosionSound

Keeps a copy of the sound's name.
================
*/
// FUNCTION: STBC 0x00691700
void ShipProperty::SetDeathExplosionSound( char *sound ) {
	if ( deathExplosionSound != NULL ) {
		delete deathExplosionSound;
		deathExplosionSound = NULL;
	}
	if ( sound != NULL ) {
		deathExplosionSound = new char[strlen( sound ) + 1];
		strcpy( deathExplosionSound, sound );
	}
}

/*
================
ShipProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00691770
void ShipProperty::WriteInit( TGStream *stream, char *variableName ) {
	TGModelProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetGenus(%d)\n", variableName, GetGenus() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetSpecies(%d)\n", variableName, GetSpecies() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMass(%f)\n", variableName, GetMass() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetRotationalInertia(%f)\n", variableName, GetRotationalInertia() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShipName(\"%s\")\n", variableName, GetShipName() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetModelFilename(\"%s\")\n", variableName, GetModelFilename() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetDamageResolution(%f)\n", variableName, GetDamageResolution() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetAffiliation(%d)\n", variableName, GetAffiliation() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetStationary(%d)\n", variableName, IsStationary() == true );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetAIString(\"%s\")\n", variableName, GetAIString() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetDeathExplosionSound(\"%s\")\n", variableName, GetDeathExplosionSound() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
ShipProperty::Serialize
================
*/
// FUNCTION: STBC 0x006918e0
bool ShipProperty::Serialize( TGStream *stream ) {
	if ( !TGModelProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( genus );
	stream->WriteLong( species );
	stream->WriteFloat( mass );
	stream->WriteFloat( rotationalInertia );
	stream->WriteAllocatedString( shipName );
	stream->WriteAllocatedString( modelFilename );
	stream->WriteFloat( damageResolution );
	stream->WriteLong( affiliation );
	stream->WriteBool( stationary );
	stream->WriteAllocatedString( aiString );
	stream->WriteAllocatedString( deathExplosionSound );
	return true;
}

/*
================
ShipProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00691980
bool ShipProperty::UnSerialize( TGStream *stream ) {
	if ( !TGModelProperty::UnSerialize( stream ) ) {
		return false;
	}
	genus = (genus_t)stream->ReadLong();
	species = stream->ReadLong();
	mass = stream->ReadFloat();
	rotationalInertia = stream->ReadFloat();
	shipName = stream->ReadAllocatedString( -1 );
	modelFilename = stream->ReadAllocatedString( -1 );
	damageResolution = stream->ReadFloat();
	affiliation = stream->ReadLong();
	stationary = stream->ReadBool();
	aiString = stream->ReadAllocatedString( -1 );
	deathExplosionSound = stream->ReadAllocatedString( -1 );
	return true;
}
