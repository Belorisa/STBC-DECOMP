/*
===============================================================================

	ShieldProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>

#include "ShieldProperty.h"
#include "ShieldClass.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006907c0 _$E36
// FUNCTION: STBC 0x006907d0 _$E33
// FUNCTION: STBC 0x006907e0 _$E35
// FUNCTION: STBC 0x006907f0 _$E34
// FUNCTION: STBC 0x00690800 _$E42
// FUNCTION: STBC 0x00690810 _$E39
// FUNCTION: STBC 0x00690820 _$E41
// FUNCTION: STBC 0x00690830 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00690840 _$E87
// FUNCTION: STBC 0x00690850 _$E86
// FUNCTION: STBC 0x00690860 _$E91
// FUNCTION: STBC 0x00690870 _$E90
// FUNCTION: STBC 0x00690880 _$E111
// FUNCTION: STBC 0x00690890 _$E110
// FUNCTION: STBC 0x006908a0 _$E115
// FUNCTION: STBC 0x006908b0 _$E114
// FUNCTION: STBC 0x006908c0 _$E119
// FUNCTION: STBC 0x006908d0 _$E118
// FUNCTION: STBC 0x006908e0 _$E123
// FUNCTION: STBC 0x006908f0 _$E122
// FUNCTION: STBC 0x00690900 _$E129
// FUNCTION: STBC 0x00690910 _$E128
// FUNCTION: STBC 0x00690920 _$E140
// FUNCTION: STBC 0x00690930 _$E139
// FUNCTION: STBC 0x00690940 _$E154
// FUNCTION: STBC 0x00690950 _$E153
// FUNCTION: STBC 0x00690960 _$E159
// FUNCTION: STBC 0x00690970 _$E158
// FUNCTION: STBC 0x00690980 _$E168
// FUNCTION: STBC 0x00690990 _$E167
// FUNCTION: STBC 0x006909a0 _$E172
// FUNCTION: STBC 0x006909b0 _$E171
// FUNCTION: STBC 0x006909c0 _$E179
// FUNCTION: STBC 0x006909d0 _$E178
// FUNCTION: STBC 0x006909e0 _$E186
// FUNCTION: STBC 0x006909f0 _$E185
// FUNCTION: STBC 0x00690a00 _$E196
// FUNCTION: STBC 0x00690a10 _$E195
// FUNCTION: STBC 0x00690a20 _$E200
// FUNCTION: STBC 0x00690a30 _$E199
// FUNCTION: STBC 0x00690a40 _$E205
// FUNCTION: STBC 0x00690a50 _$E204
// FUNCTION: STBC 0x00690a60 _$E210
// FUNCTION: STBC 0x00690a70 _$E209
// FUNCTION: STBC 0x00690a80 _$E219
// FUNCTION: STBC 0x00690a90 _$E218
// FUNCTION: STBC 0x00690aa0 _$E223
// FUNCTION: STBC 0x00690ab0 _$E222
// FUNCTION: STBC 0x00690ac0 _$E230
// FUNCTION: STBC 0x00690ad0 _$E229
// FUNCTION: STBC 0x00690ae0 _$E234
// FUNCTION: STBC 0x00690af0 _$E233
// FUNCTION: STBC 0x00690b00 _$E240
// FUNCTION: STBC 0x00690b10 _$E239
// FUNCTION: STBC 0x00690b20 _$E244
// FUNCTION: STBC 0x00690b30 _$E243
// FUNCTION: STBC 0x00690b40 _$E248
// FUNCTION: STBC 0x00690b50 _$E247
// FUNCTION: STBC 0x00690b60 _$E252
// FUNCTION: STBC 0x00690b70 _$E251
// FUNCTION: STBC 0x00690b80 _$E256
// FUNCTION: STBC 0x00690b90 _$E255
// FUNCTION: STBC 0x00690ba0 _$E260
// FUNCTION: STBC 0x00690bb0 _$E259
// FUNCTION: STBC 0x00690bc0 _$E264
// FUNCTION: STBC 0x00690bd0 _$E263
// FUNCTION: STBC 0x00690be0 _$E268
// FUNCTION: STBC 0x00690bf0 _$E267
// FUNCTION: STBC 0x00690c00 _$E272
// FUNCTION: STBC 0x00690c10 _$E271
// FUNCTION: STBC 0x00690c20 _$E276
// FUNCTION: STBC 0x00690c30 _$E275
// FUNCTION: STBC 0x00690c40 _$E281
// FUNCTION: STBC 0x00690c50 _$E280
// FUNCTION: STBC 0x00690c60 _$E286
// FUNCTION: STBC 0x00690c70 _$E285
// FUNCTION: STBC 0x00690c80 _$E290
// FUNCTION: STBC 0x00690c90 _$E289
// FUNCTION: STBC 0x00690cd0 _$E295
// FUNCTION: STBC 0x00690ce0 _$E294
// FUNCTION: STBC 0x00690cf0 _$E299
// FUNCTION: STBC 0x00690d00 _$E298
// FUNCTION: STBC 0x00690d10 _$E303
// FUNCTION: STBC 0x00690d20 _$E302
// FUNCTION: STBC 0x00690d30 _$E307
// FUNCTION: STBC 0x00690d40 _$E306
// FUNCTION: STBC 0x00690d50 _$E311
// FUNCTION: STBC 0x00690d60 _$E310
// FUNCTION: STBC 0x00690d70 _$E316
// FUNCTION: STBC 0x00690d80 _$E315
// FUNCTION: STBC 0x00690d90 _$E320
// FUNCTION: STBC 0x00690da0 _$E319
// FUNCTION: STBC 0x00690db0 _$E324
// FUNCTION: STBC 0x00690dc0 _$E323
// FUNCTION: STBC 0x00690dd0 _$E328
// FUNCTION: STBC 0x00690de0 _$E327
// FUNCTION: STBC 0x00690df0 _$E334
// FUNCTION: STBC 0x00690e00 _$E333
// FUNCTION: STBC 0x00690e10 _$E339
// FUNCTION: STBC 0x00690e20 _$E338
// FUNCTION: STBC 0x00690e30 _$E344
// FUNCTION: STBC 0x00690e40 _$E343
// FUNCTION: STBC 0x00690e50 _$E348
// FUNCTION: STBC 0x00690e60 _$E347
// FUNCTION: STBC 0x00690e70 _$E353
// FUNCTION: STBC 0x00690e80 _$E352
// FUNCTION: STBC 0x00690e90 _$E357
// FUNCTION: STBC 0x00690ea0 _$E356
// FUNCTION: STBC 0x00690eb0 _$E361
// FUNCTION: STBC 0x00690ec0 _$E360
// FUNCTION: STBC 0x00690ed0 _$E366
// FUNCTION: STBC 0x00690ee0 _$E365
// FUNCTION: STBC 0x00690ef0 _$E370
// FUNCTION: STBC 0x00690f00 _$E369
// FUNCTION: STBC 0x00690f10 _$E375
// FUNCTION: STBC 0x00690f20 _$E374
// FUNCTION: STBC 0x00690f30 _$E379
// FUNCTION: STBC 0x00690f40 _$E378
// FUNCTION: STBC 0x00690f50 _$E383
// FUNCTION: STBC 0x00690f60 _$E382
// FUNCTION: STBC 0x00690f70 _$E388
// FUNCTION: STBC 0x00690f80 _$E387
// FUNCTION: STBC 0x00690f90 _$E393
// FUNCTION: STBC 0x00690fa0 _$E392
// FUNCTION: STBC 0x00690fb0 _$E397
// FUNCTION: STBC 0x00690fc0 _$E396
// FUNCTION: STBC 0x00690fd0 _$E401
// FUNCTION: STBC 0x00690fe0 _$E400
// FUNCTION: STBC 0x00690ff0 _$E406
// FUNCTION: STBC 0x00691000 _$E405
// FUNCTION: STBC 0x00691010 _$E410
// FUNCTION: STBC 0x00691020 _$E409
// FUNCTION: STBC 0x00691030 _$E414
// FUNCTION: STBC 0x00691040 _$E413
// FUNCTION: STBC 0x00691050 _$E418
// FUNCTION: STBC 0x00691060 _$E417
// FUNCTION: STBC 0x00691070 _$E422
// FUNCTION: STBC 0x00691080 _$E421
// FUNCTION: STBC 0x00691090 _$E431
// FUNCTION: STBC 0x006910a0 _$E430
// FUNCTION: STBC 0x006910b0 _$E436
// FUNCTION: STBC 0x006910c0 _$E435
// FUNCTION: STBC 0x006910d0 _$E440
// FUNCTION: STBC 0x006910e0 _$E439
// FUNCTION: STBC 0x006910f0 _$E445
// FUNCTION: STBC 0x00691100 _$E444
// FUNCTION: STBC 0x00691110 _$E450
// FUNCTION: STBC 0x00691120 _$E449
// FUNCTION: STBC 0x00691130 _$E520
// FUNCTION: STBC 0x00691140 _$E519
// FUNCTION: STBC 0x00691150 _$E525
// FUNCTION: STBC 0x00691160 _$E524
// FUNCTION: STBC 0x00691170 _$E529
// FUNCTION: STBC 0x00691180 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00690ca0 _$E557
// FUNCTION: STBC 0x00690cc0 _$E556

/*
================
ShieldProperty::Cast

The property as a ShieldProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006900f0 ?Cast@ShieldProperty@@SAPAV1@PAVTGModelProperty@@@Z
ShieldProperty *ShieldProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_SHIELD_PROPERTY ) ) {
		return (ShieldProperty *)property;
	}
	return NULL;
}

/*
================
ShieldProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00690120
ShieldProperty *ShieldProperty::Create( char *name ) {
	ShieldProperty *property = new ShieldProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
ShieldProperty::ShieldProperty
================
*/
// FUNCTION: STBC 0x00690180
ShieldProperty::ShieldProperty( long id ) : PoweredSubsystemProperty( id ) {
	shieldGlowDecay = 1.0f;
	shieldGlowColor.SetRGBA( 0.0f, 0.0f, 0.0f, 0.0f );
	for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
		maxShields[i] = 1000.0f;
		shieldChargePerSecond[i] = 1.0f;
	}
}

/*
================
ShieldProperty::~ShieldProperty
================
*/
// FUNCTION: STBC 0x00690390
ShieldProperty::~ShieldProperty( void ) {
}

/*
================
ShieldProperty::Copy
================
*/
// FUNCTION: STBC 0x006903a0
bool ShieldProperty::Copy( TGModelProperty *property ) {
	ShieldProperty *shield = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetShieldGlowColor( shield->GetShieldGlowColor() );
		SetShieldGlowDecay( shield->GetShieldGlowDecay() );
		for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
			maxShields[i] = shield->maxShields[i];
			shieldChargePerSecond[i] = shield->shieldChargePerSecond[i];
		}
	}
	return copied;
}

/*
================
ShieldProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00690410
void ShieldProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%sShieldGlowColor = App.TGColorA()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sShieldGlowColor.SetRGBA(%f, %f, %f, %f)\n", variableName, shieldGlowColor.r, shieldGlowColor.g, shieldGlowColor.b, shieldGlowColor.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldGlowColor(%sShieldGlowColor)\n", variableName, variableName );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldGlowDecay(%f)\n", variableName, GetShieldGlowDecay() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.FRONT_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::FRONT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.REAR_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::REAR_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.TOP_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::TOP_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.BOTTOM_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::BOTTOM_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.LEFT_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::LEFT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.RIGHT_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::RIGHT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.FRONT_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::FRONT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.REAR_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::REAR_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.TOP_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::TOP_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.BOTTOM_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::BOTTOM_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.LEFT_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::LEFT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.RIGHT_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::RIGHT_SHIELDS ) );
	stream->WriteCLine( line );

	delete line;
}

/*
================
ShieldProperty::Serialize
================
*/
// FUNCTION: STBC 0x006906b0
bool ShieldProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( shieldGlowColor.GetR() );
	stream->WriteFloat( shieldGlowColor.GetG() );
	stream->WriteFloat( shieldGlowColor.GetB() );
	stream->WriteFloat( shieldGlowColor.GetA() );
	stream->WriteFloat( shieldGlowDecay );
	for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
		stream->WriteFloat( maxShields[i] );
		stream->WriteFloat( shieldChargePerSecond[i] );
	}
	return true;
}

/*
================
ShieldProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00690740
bool ShieldProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	shieldGlowColor.r = stream->ReadFloat();
	shieldGlowColor.g = stream->ReadFloat();
	shieldGlowColor.b = stream->ReadFloat();
	shieldGlowColor.a = stream->ReadFloat();
	shieldGlowDecay = stream->ReadFloat();
	for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
		maxShields[i] = stream->ReadFloat();
		shieldChargePerSecond[i] = stream->ReadFloat();
	}
	return true;
}
