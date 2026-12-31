/*
===============================================================================

	PoweredSubsystemProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "PoweredSubsystemProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068a8c0 _$E36
// FUNCTION: STBC 0x0068a8d0 _$E33
// FUNCTION: STBC 0x0068a8e0 _$E35
// FUNCTION: STBC 0x0068a8f0 _$E34
// FUNCTION: STBC 0x0068a900 _$E42
// FUNCTION: STBC 0x0068a910 _$E39
// FUNCTION: STBC 0x0068a920 _$E41
// FUNCTION: STBC 0x0068a930 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068a940 _$E87
// FUNCTION: STBC 0x0068a950 _$E86
// FUNCTION: STBC 0x0068a960 _$E91
// FUNCTION: STBC 0x0068a970 _$E90
// FUNCTION: STBC 0x0068a980 _$E111
// FUNCTION: STBC 0x0068a990 _$E110
// FUNCTION: STBC 0x0068a9a0 _$E115
// FUNCTION: STBC 0x0068a9b0 _$E114
// FUNCTION: STBC 0x0068a9c0 _$E119
// FUNCTION: STBC 0x0068a9d0 _$E118
// FUNCTION: STBC 0x0068a9e0 _$E123
// FUNCTION: STBC 0x0068a9f0 _$E122
// FUNCTION: STBC 0x0068aa00 _$E129
// FUNCTION: STBC 0x0068aa10 _$E128
// FUNCTION: STBC 0x0068aa20 _$E140
// FUNCTION: STBC 0x0068aa30 _$E139
// FUNCTION: STBC 0x0068aa40 _$E154
// FUNCTION: STBC 0x0068aa50 _$E153
// FUNCTION: STBC 0x0068aa60 _$E159
// FUNCTION: STBC 0x0068aa70 _$E158
// FUNCTION: STBC 0x0068aa80 _$E168
// FUNCTION: STBC 0x0068aa90 _$E167
// FUNCTION: STBC 0x0068aaa0 _$E172
// FUNCTION: STBC 0x0068aab0 _$E171
// FUNCTION: STBC 0x0068aac0 _$E179
// FUNCTION: STBC 0x0068aad0 _$E178
// FUNCTION: STBC 0x0068aae0 _$E186
// FUNCTION: STBC 0x0068aaf0 _$E185
// FUNCTION: STBC 0x0068ab00 _$E196
// FUNCTION: STBC 0x0068ab10 _$E195
// FUNCTION: STBC 0x0068ab20 _$E200
// FUNCTION: STBC 0x0068ab30 _$E199
// FUNCTION: STBC 0x0068ab40 _$E205
// FUNCTION: STBC 0x0068ab50 _$E204
// FUNCTION: STBC 0x0068ab60 _$E210
// FUNCTION: STBC 0x0068ab70 _$E209
// FUNCTION: STBC 0x0068ab80 _$E219
// FUNCTION: STBC 0x0068ab90 _$E218
// FUNCTION: STBC 0x0068aba0 _$E223
// FUNCTION: STBC 0x0068abb0 _$E222
// FUNCTION: STBC 0x0068abc0 _$E230
// FUNCTION: STBC 0x0068abd0 _$E229
// FUNCTION: STBC 0x0068abe0 _$E234
// FUNCTION: STBC 0x0068abf0 _$E233
// FUNCTION: STBC 0x0068ac00 _$E240
// FUNCTION: STBC 0x0068ac10 _$E239
// FUNCTION: STBC 0x0068ac20 _$E244
// FUNCTION: STBC 0x0068ac30 _$E243
// FUNCTION: STBC 0x0068ac40 _$E248
// FUNCTION: STBC 0x0068ac50 _$E247
// FUNCTION: STBC 0x0068ac60 _$E252
// FUNCTION: STBC 0x0068ac70 _$E251
// FUNCTION: STBC 0x0068ac80 _$E256
// FUNCTION: STBC 0x0068ac90 _$E255
// FUNCTION: STBC 0x0068aca0 _$E260
// FUNCTION: STBC 0x0068acb0 _$E259
// FUNCTION: STBC 0x0068acc0 _$E264
// FUNCTION: STBC 0x0068acd0 _$E263
// FUNCTION: STBC 0x0068ace0 _$E268
// FUNCTION: STBC 0x0068acf0 _$E267
// FUNCTION: STBC 0x0068ad30 _$E272
// FUNCTION: STBC 0x0068ad40 _$E271
// FUNCTION: STBC 0x0068ad50 _$E276
// FUNCTION: STBC 0x0068ad60 _$E275
// FUNCTION: STBC 0x0068ad70 _$E281
// FUNCTION: STBC 0x0068ad80 _$E280
// FUNCTION: STBC 0x0068ad90 _$E286
// FUNCTION: STBC 0x0068ada0 _$E285
// FUNCTION: STBC 0x0068adb0 _$E290
// FUNCTION: STBC 0x0068adc0 _$E289
// FUNCTION: STBC 0x0068add0 _$E295
// FUNCTION: STBC 0x0068ade0 _$E294
// FUNCTION: STBC 0x0068adf0 _$E299
// FUNCTION: STBC 0x0068ae00 _$E298
// FUNCTION: STBC 0x0068ae10 _$E303
// FUNCTION: STBC 0x0068ae20 _$E302
// FUNCTION: STBC 0x0068ae30 _$E307
// FUNCTION: STBC 0x0068ae40 _$E306
// FUNCTION: STBC 0x0068ae50 _$E311
// FUNCTION: STBC 0x0068ae60 _$E310
// FUNCTION: STBC 0x0068ae70 _$E316
// FUNCTION: STBC 0x0068ae80 _$E315
// FUNCTION: STBC 0x0068ae90 _$E320
// FUNCTION: STBC 0x0068aea0 _$E319
// FUNCTION: STBC 0x0068aeb0 _$E324
// FUNCTION: STBC 0x0068aec0 _$E323
// FUNCTION: STBC 0x0068aed0 _$E328
// FUNCTION: STBC 0x0068aee0 _$E327
// FUNCTION: STBC 0x0068aef0 _$E334
// FUNCTION: STBC 0x0068af00 _$E333
// FUNCTION: STBC 0x0068af10 _$E339
// FUNCTION: STBC 0x0068af20 _$E338
// FUNCTION: STBC 0x0068af30 _$E344
// FUNCTION: STBC 0x0068af40 _$E343
// FUNCTION: STBC 0x0068af50 _$E348
// FUNCTION: STBC 0x0068af60 _$E347
// FUNCTION: STBC 0x0068af70 _$E353
// FUNCTION: STBC 0x0068af80 _$E352
// FUNCTION: STBC 0x0068af90 _$E357
// FUNCTION: STBC 0x0068afa0 _$E356
// FUNCTION: STBC 0x0068afb0 _$E361
// FUNCTION: STBC 0x0068afc0 _$E360
// FUNCTION: STBC 0x0068afd0 _$E366
// FUNCTION: STBC 0x0068afe0 _$E365
// FUNCTION: STBC 0x0068aff0 _$E370
// FUNCTION: STBC 0x0068b000 _$E369
// FUNCTION: STBC 0x0068b010 _$E375
// FUNCTION: STBC 0x0068b020 _$E374
// FUNCTION: STBC 0x0068b030 _$E379
// FUNCTION: STBC 0x0068b040 _$E378
// FUNCTION: STBC 0x0068b050 _$E383
// FUNCTION: STBC 0x0068b060 _$E382
// FUNCTION: STBC 0x0068b070 _$E388
// FUNCTION: STBC 0x0068b080 _$E387
// FUNCTION: STBC 0x0068b090 _$E393
// FUNCTION: STBC 0x0068b0a0 _$E392
// FUNCTION: STBC 0x0068b0b0 _$E397
// FUNCTION: STBC 0x0068b0c0 _$E396
// FUNCTION: STBC 0x0068b0d0 _$E401
// FUNCTION: STBC 0x0068b0e0 _$E400
// FUNCTION: STBC 0x0068b0f0 _$E406
// FUNCTION: STBC 0x0068b100 _$E405
// FUNCTION: STBC 0x0068b110 _$E410
// FUNCTION: STBC 0x0068b120 _$E409
// FUNCTION: STBC 0x0068b130 _$E414
// FUNCTION: STBC 0x0068b140 _$E413
// FUNCTION: STBC 0x0068b150 _$E418
// FUNCTION: STBC 0x0068b160 _$E417
// FUNCTION: STBC 0x0068b170 _$E422
// FUNCTION: STBC 0x0068b180 _$E421
// FUNCTION: STBC 0x0068b190 _$E431
// FUNCTION: STBC 0x0068b1a0 _$E430
// FUNCTION: STBC 0x0068b1b0 _$E436
// FUNCTION: STBC 0x0068b1c0 _$E435
// FUNCTION: STBC 0x0068b1d0 _$E440
// FUNCTION: STBC 0x0068b1e0 _$E439
// FUNCTION: STBC 0x0068b1f0 _$E445
// FUNCTION: STBC 0x0068b200 _$E444
// FUNCTION: STBC 0x0068b210 _$E450
// FUNCTION: STBC 0x0068b220 _$E449
// FUNCTION: STBC 0x0068b230 _$E520
// FUNCTION: STBC 0x0068b240 _$E519
// FUNCTION: STBC 0x0068b250 _$E525
// FUNCTION: STBC 0x0068b260 _$E524
// FUNCTION: STBC 0x0068b270 _$E529
// FUNCTION: STBC 0x0068b280 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0068ad00 _$E552
// FUNCTION: STBC 0x0068ad20 _$E551

/*
================
PoweredSubsystemProperty::Cast

The property as a PoweredSubsystemProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0068a580 ?Cast@PoweredSubsystemProperty@@SAPAV1@PAVTGModelProperty@@@Z
PoweredSubsystemProperty *PoweredSubsystemProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_POWERED_SUBSYSTEM_PROPERTY ) ) {
		return (PoweredSubsystemProperty *)property;
	}
	return NULL;
}

/*
================
PoweredSubsystemProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0068a5b0
PoweredSubsystemProperty *PoweredSubsystemProperty::Create( char *name ) {
	PoweredSubsystemProperty *property = new PoweredSubsystemProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
PoweredSubsystemProperty::PoweredSubsystemProperty
================
*/
// FUNCTION: STBC 0x0068a600
PoweredSubsystemProperty::PoweredSubsystemProperty( long id ) : SubsystemProperty( id ) {
	normalPowerPerSecond = 1.0f;
}

/*
================
PoweredSubsystemProperty::~PoweredSubsystemProperty
================
*/
// FUNCTION: STBC 0x0068a7d0
PoweredSubsystemProperty::~PoweredSubsystemProperty( void ) {
}

/*
================
PoweredSubsystemProperty::Copy
================
*/
// FUNCTION: STBC 0x0068a7e0
bool PoweredSubsystemProperty::Copy( TGModelProperty *property ) {
	PoweredSubsystemProperty *poweredSubsystem = Cast( property );
	bool copied = SubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetNormalPowerPerSecond( poweredSubsystem->GetNormalPowerPerSecond() );
	}
	return copied;
}

/*
================
PoweredSubsystemProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0068a810
void PoweredSubsystemProperty::WriteInit( TGStream *stream, char *variableName ) {
	SubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetNormalPowerPerSecond(%f)\n", variableName, GetNormalPowerPerSecond() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
PoweredSubsystemProperty::Serialize
================
*/
// FUNCTION: STBC 0x0068a860
bool PoweredSubsystemProperty::Serialize( TGStream *stream ) {
	if ( !SubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( normalPowerPerSecond );
	return true;
}

/*
================
PoweredSubsystemProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0068a890
bool PoweredSubsystemProperty::UnSerialize( TGStream *stream ) {
	if ( !SubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	normalPowerPerSecond = stream->ReadFloat();
	return true;
}
