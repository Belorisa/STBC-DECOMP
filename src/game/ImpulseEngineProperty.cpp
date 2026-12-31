/*
===============================================================================

	ImpulseEngineProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "ImpulseEngineProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006840b0 _$E36
// FUNCTION: STBC 0x006840c0 _$E33
// FUNCTION: STBC 0x006840d0 _$E35
// FUNCTION: STBC 0x006840e0 _$E34
// FUNCTION: STBC 0x006840f0 _$E42
// FUNCTION: STBC 0x00684100 _$E39
// FUNCTION: STBC 0x00684110 _$E41
// FUNCTION: STBC 0x00684120 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00684130 _$E87
// FUNCTION: STBC 0x00684140 _$E86
// FUNCTION: STBC 0x00684150 _$E91
// FUNCTION: STBC 0x00684160 _$E90
// FUNCTION: STBC 0x00684170 _$E111
// FUNCTION: STBC 0x00684180 _$E110
// FUNCTION: STBC 0x00684190 _$E115
// FUNCTION: STBC 0x006841a0 _$E114
// FUNCTION: STBC 0x006841b0 _$E119
// FUNCTION: STBC 0x006841c0 _$E118
// FUNCTION: STBC 0x006841d0 _$E123
// FUNCTION: STBC 0x006841e0 _$E122
// FUNCTION: STBC 0x006841f0 _$E129
// FUNCTION: STBC 0x00684200 _$E128
// FUNCTION: STBC 0x00684210 _$E140
// FUNCTION: STBC 0x00684220 _$E139
// FUNCTION: STBC 0x00684230 _$E154
// FUNCTION: STBC 0x00684240 _$E153
// FUNCTION: STBC 0x00684250 _$E159
// FUNCTION: STBC 0x00684260 _$E158
// FUNCTION: STBC 0x00684270 _$E168
// FUNCTION: STBC 0x00684280 _$E167
// FUNCTION: STBC 0x00684290 _$E172
// FUNCTION: STBC 0x006842a0 _$E171
// FUNCTION: STBC 0x006842b0 _$E179
// FUNCTION: STBC 0x006842c0 _$E178
// FUNCTION: STBC 0x006842d0 _$E186
// FUNCTION: STBC 0x006842e0 _$E185
// FUNCTION: STBC 0x006842f0 _$E196
// FUNCTION: STBC 0x00684300 _$E195
// FUNCTION: STBC 0x00684310 _$E200
// FUNCTION: STBC 0x00684320 _$E199
// FUNCTION: STBC 0x00684330 _$E205
// FUNCTION: STBC 0x00684340 _$E204
// FUNCTION: STBC 0x00684350 _$E210
// FUNCTION: STBC 0x00684360 _$E209
// FUNCTION: STBC 0x00684370 _$E219
// FUNCTION: STBC 0x00684380 _$E218
// FUNCTION: STBC 0x00684390 _$E223
// FUNCTION: STBC 0x006843a0 _$E222
// FUNCTION: STBC 0x006843b0 _$E230
// FUNCTION: STBC 0x006843c0 _$E229
// FUNCTION: STBC 0x006843d0 _$E234
// FUNCTION: STBC 0x006843e0 _$E233
// FUNCTION: STBC 0x006843f0 _$E240
// FUNCTION: STBC 0x00684400 _$E239
// FUNCTION: STBC 0x00684410 _$E244
// FUNCTION: STBC 0x00684420 _$E243
// FUNCTION: STBC 0x00684430 _$E248
// FUNCTION: STBC 0x00684440 _$E247
// FUNCTION: STBC 0x00684450 _$E252
// FUNCTION: STBC 0x00684460 _$E251
// FUNCTION: STBC 0x00684470 _$E256
// FUNCTION: STBC 0x00684480 _$E255
// FUNCTION: STBC 0x00684490 _$E260
// FUNCTION: STBC 0x006844a0 _$E259
// FUNCTION: STBC 0x006844b0 _$E264
// FUNCTION: STBC 0x006844c0 _$E263
// FUNCTION: STBC 0x006844d0 _$E268
// FUNCTION: STBC 0x006844e0 _$E267
// FUNCTION: STBC 0x006844f0 _$E272
// FUNCTION: STBC 0x00684500 _$E271
// FUNCTION: STBC 0x00684510 _$E276
// FUNCTION: STBC 0x00684520 _$E275
// FUNCTION: STBC 0x00684560 _$E281
// FUNCTION: STBC 0x00684570 _$E280
// FUNCTION: STBC 0x00684580 _$E286
// FUNCTION: STBC 0x00684590 _$E285
// FUNCTION: STBC 0x006845a0 _$E290
// FUNCTION: STBC 0x006845b0 _$E289
// FUNCTION: STBC 0x006845c0 _$E295
// FUNCTION: STBC 0x006845d0 _$E294
// FUNCTION: STBC 0x006845e0 _$E299
// FUNCTION: STBC 0x006845f0 _$E298
// FUNCTION: STBC 0x00684600 _$E303
// FUNCTION: STBC 0x00684610 _$E302
// FUNCTION: STBC 0x00684620 _$E307
// FUNCTION: STBC 0x00684630 _$E306
// FUNCTION: STBC 0x00684640 _$E311
// FUNCTION: STBC 0x00684650 _$E310
// FUNCTION: STBC 0x00684660 _$E316
// FUNCTION: STBC 0x00684670 _$E315
// FUNCTION: STBC 0x00684680 _$E320
// FUNCTION: STBC 0x00684690 _$E319
// FUNCTION: STBC 0x006846a0 _$E324
// FUNCTION: STBC 0x006846b0 _$E323
// FUNCTION: STBC 0x006846c0 _$E328
// FUNCTION: STBC 0x006846d0 _$E327
// FUNCTION: STBC 0x006846e0 _$E334
// FUNCTION: STBC 0x006846f0 _$E333
// FUNCTION: STBC 0x00684700 _$E339
// FUNCTION: STBC 0x00684710 _$E338
// FUNCTION: STBC 0x00684720 _$E344
// FUNCTION: STBC 0x00684730 _$E343
// FUNCTION: STBC 0x00684740 _$E348
// FUNCTION: STBC 0x00684750 _$E347
// FUNCTION: STBC 0x00684760 _$E353
// FUNCTION: STBC 0x00684770 _$E352
// FUNCTION: STBC 0x00684780 _$E357
// FUNCTION: STBC 0x00684790 _$E356
// FUNCTION: STBC 0x006847a0 _$E361
// FUNCTION: STBC 0x006847b0 _$E360
// FUNCTION: STBC 0x006847c0 _$E366
// FUNCTION: STBC 0x006847d0 _$E365
// FUNCTION: STBC 0x006847e0 _$E370
// FUNCTION: STBC 0x006847f0 _$E369
// FUNCTION: STBC 0x00684800 _$E375
// FUNCTION: STBC 0x00684810 _$E374
// FUNCTION: STBC 0x00684820 _$E379
// FUNCTION: STBC 0x00684830 _$E378
// FUNCTION: STBC 0x00684840 _$E383
// FUNCTION: STBC 0x00684850 _$E382
// FUNCTION: STBC 0x00684860 _$E388
// FUNCTION: STBC 0x00684870 _$E387
// FUNCTION: STBC 0x00684880 _$E393
// FUNCTION: STBC 0x00684890 _$E392
// FUNCTION: STBC 0x006848a0 _$E397
// FUNCTION: STBC 0x006848b0 _$E396
// FUNCTION: STBC 0x006848c0 _$E401
// FUNCTION: STBC 0x006848d0 _$E400
// FUNCTION: STBC 0x006848e0 _$E406
// FUNCTION: STBC 0x006848f0 _$E405
// FUNCTION: STBC 0x00684900 _$E410
// FUNCTION: STBC 0x00684910 _$E409
// FUNCTION: STBC 0x00684920 _$E414
// FUNCTION: STBC 0x00684930 _$E413
// FUNCTION: STBC 0x00684940 _$E418
// FUNCTION: STBC 0x00684950 _$E417
// FUNCTION: STBC 0x00684960 _$E422
// FUNCTION: STBC 0x00684970 _$E421
// FUNCTION: STBC 0x00684980 _$E431
// FUNCTION: STBC 0x00684990 _$E430
// FUNCTION: STBC 0x006849a0 _$E436
// FUNCTION: STBC 0x006849b0 _$E435
// FUNCTION: STBC 0x006849c0 _$E440
// FUNCTION: STBC 0x006849d0 _$E439
// FUNCTION: STBC 0x006849e0 _$E445
// FUNCTION: STBC 0x006849f0 _$E444
// FUNCTION: STBC 0x00684a00 _$E450
// FUNCTION: STBC 0x00684a10 _$E449
// FUNCTION: STBC 0x00684a20 _$E520
// FUNCTION: STBC 0x00684a30 _$E519
// FUNCTION: STBC 0x00684a40 _$E525
// FUNCTION: STBC 0x00684a50 _$E524
// FUNCTION: STBC 0x00684a60 _$E529
// FUNCTION: STBC 0x00684a70 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00684530 _$E552
// FUNCTION: STBC 0x00684550 _$E551

/*
================
ImpulseEngineProperty::Cast

The property as a ImpulseEngineProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00683bc0 ?Cast@ImpulseEngineProperty@@SAPAV1@PAVTGModelProperty@@@Z
ImpulseEngineProperty *ImpulseEngineProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_IMPULSE_ENGINE_PROPERTY ) ) {
		return (ImpulseEngineProperty *)property;
	}
	return NULL;
}

/*
================
ImpulseEngineProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00683bf0
ImpulseEngineProperty *ImpulseEngineProperty::Create( char *name ) {
	ImpulseEngineProperty *property = new ImpulseEngineProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
ImpulseEngineProperty::ImpulseEngineProperty
================
*/
// FUNCTION: STBC 0x00683c40
ImpulseEngineProperty::ImpulseEngineProperty( long id ) : PoweredSubsystemProperty( id ) {
	maxAccel = 10.0f;
	maxAngularAccel = 0.1f;
	maxAngularVelocity = 0.25f;
	maxSpeed = 25.0f;
	engineSound = NULL;
}

/*
================
ImpulseEngineProperty::~ImpulseEngineProperty
================
*/
// FUNCTION: STBC 0x00683e30
ImpulseEngineProperty::~ImpulseEngineProperty( void ) {
	if ( engineSound != NULL ) {
		delete engineSound;
		engineSound = NULL;
	}
}

/*
================
ImpulseEngineProperty::SetEngineSound

Keeps a copy of the name of the engine sound.
================
*/
// FUNCTION: STBC 0x00683e60 ?SetEngineSound@ImpulseEngineProperty@@QAEXPAD@Z
void ImpulseEngineProperty::SetEngineSound( char *sound ) {
	if ( engineSound != NULL ) {
		delete [] engineSound;
		engineSound = NULL;
	}
	if ( sound != NULL ) {
		engineSound = new char[strlen( sound ) + 1];
		strcpy( engineSound, sound );
	}
}

/*
================
ImpulseEngineProperty::Copy
================
*/
// FUNCTION: STBC 0x00683ed0
bool ImpulseEngineProperty::Copy( TGModelProperty *property ) {
	ImpulseEngineProperty *impulseEngine = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetMaxAccel( impulseEngine->GetMaxAccel() );
		SetMaxAngularAccel( impulseEngine->GetMaxAngularAccel() );
		SetMaxAngularVelocity( impulseEngine->GetMaxAngularVelocity() );
		SetMaxSpeed( impulseEngine->GetMaxSpeed() );
		SetEngineSound( impulseEngine->GetEngineSound() );
	}
	return copied;
}

/*
================
ImpulseEngineProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00683f20
void ImpulseEngineProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetMaxAccel(%f)\n", variableName, GetMaxAccel() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxAngularAccel(%f)\n", variableName, GetMaxAngularAccel() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxAngularVelocity(%f)\n", variableName, GetMaxAngularVelocity() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxSpeed(%f)\n", variableName, GetMaxSpeed() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetEngineSound(\"%s\")\n", variableName, GetEngineSound() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
ImpulseEngineProperty::Serialize
================
*/
// FUNCTION: STBC 0x00683ff0
bool ImpulseEngineProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( maxSpeed );
	stream->WriteFloat( maxAccel );
	stream->WriteFloat( maxAngularVelocity );
	stream->WriteFloat( maxAngularAccel );
	stream->WriteAllocatedString( engineSound );
	return true;
}

/*
================
ImpulseEngineProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00684050
bool ImpulseEngineProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	maxSpeed = stream->ReadFloat();
	maxAccel = stream->ReadFloat();
	maxAngularVelocity = stream->ReadFloat();
	maxAngularAccel = stream->ReadFloat();
	engineSound = stream->ReadAllocatedString( -1 );
	return true;
}
