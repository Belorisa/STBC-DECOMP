/*
===============================================================================

	BlinkingLightProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>
#include <string.h>

#include "BlinkingLightProperty.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0067bb90 _$E36
// FUNCTION: STBC 0x0067bba0 _$E33
// FUNCTION: STBC 0x0067bbb0 _$E35
// FUNCTION: STBC 0x0067bbc0 _$E34
// FUNCTION: STBC 0x0067bbd0 _$E42
// FUNCTION: STBC 0x0067bbe0 _$E39
// FUNCTION: STBC 0x0067bbf0 _$E41
// FUNCTION: STBC 0x0067bc00 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0067bc10 _$E87
// FUNCTION: STBC 0x0067bc20 _$E86
// FUNCTION: STBC 0x0067bc30 _$E91
// FUNCTION: STBC 0x0067bc40 _$E90
// FUNCTION: STBC 0x0067bc50 _$E111
// FUNCTION: STBC 0x0067bc60 _$E110
// FUNCTION: STBC 0x0067bc70 _$E115
// FUNCTION: STBC 0x0067bc80 _$E114
// FUNCTION: STBC 0x0067bc90 _$E119
// FUNCTION: STBC 0x0067bca0 _$E118
// FUNCTION: STBC 0x0067bcb0 _$E123
// FUNCTION: STBC 0x0067bcc0 _$E122
// FUNCTION: STBC 0x0067bcd0 _$E129
// FUNCTION: STBC 0x0067bce0 _$E128
// FUNCTION: STBC 0x0067bcf0 _$E140
// FUNCTION: STBC 0x0067bd00 _$E139
// FUNCTION: STBC 0x0067bd10 _$E154
// FUNCTION: STBC 0x0067bd20 _$E153
// FUNCTION: STBC 0x0067bd30 _$E159
// FUNCTION: STBC 0x0067bd40 _$E158
// FUNCTION: STBC 0x0067bd50 _$E168
// FUNCTION: STBC 0x0067bd60 _$E167
// FUNCTION: STBC 0x0067bd70 _$E172
// FUNCTION: STBC 0x0067bd80 _$E171
// FUNCTION: STBC 0x0067bd90 _$E179
// FUNCTION: STBC 0x0067bda0 _$E178
// FUNCTION: STBC 0x0067bdb0 _$E186
// FUNCTION: STBC 0x0067bdc0 _$E185
// FUNCTION: STBC 0x0067bdd0 _$E196
// FUNCTION: STBC 0x0067bde0 _$E195
// FUNCTION: STBC 0x0067bdf0 _$E200
// FUNCTION: STBC 0x0067be00 _$E199
// FUNCTION: STBC 0x0067be10 _$E205
// FUNCTION: STBC 0x0067be20 _$E204
// FUNCTION: STBC 0x0067be30 _$E210
// FUNCTION: STBC 0x0067be40 _$E209
// FUNCTION: STBC 0x0067be50 _$E219
// FUNCTION: STBC 0x0067be60 _$E218
// FUNCTION: STBC 0x0067be70 _$E223
// FUNCTION: STBC 0x0067be80 _$E222
// FUNCTION: STBC 0x0067be90 _$E230
// FUNCTION: STBC 0x0067bea0 _$E229
// FUNCTION: STBC 0x0067beb0 _$E234
// FUNCTION: STBC 0x0067bec0 _$E233
// FUNCTION: STBC 0x0067bed0 _$E240
// FUNCTION: STBC 0x0067bee0 _$E239
// FUNCTION: STBC 0x0067bef0 _$E244
// FUNCTION: STBC 0x0067bf00 _$E243
// FUNCTION: STBC 0x0067bf10 _$E248
// FUNCTION: STBC 0x0067bf20 _$E247
// FUNCTION: STBC 0x0067bf30 _$E252
// FUNCTION: STBC 0x0067bf40 _$E251
// FUNCTION: STBC 0x0067bf50 _$E256
// FUNCTION: STBC 0x0067bf60 _$E255
// FUNCTION: STBC 0x0067bf70 _$E260
// FUNCTION: STBC 0x0067bf80 _$E259
// FUNCTION: STBC 0x0067bf90 _$E264
// FUNCTION: STBC 0x0067bfa0 _$E263
// FUNCTION: STBC 0x0067bfb0 _$E268
// FUNCTION: STBC 0x0067bfc0 _$E267
// FUNCTION: STBC 0x0067bfd0 _$E272
// FUNCTION: STBC 0x0067bfe0 _$E271
// FUNCTION: STBC 0x0067bff0 _$E276
// FUNCTION: STBC 0x0067c000 _$E275
// FUNCTION: STBC 0x0067c010 _$E281
// FUNCTION: STBC 0x0067c020 _$E280
// FUNCTION: STBC 0x0067c060 _$E286
// FUNCTION: STBC 0x0067c070 _$E285
// FUNCTION: STBC 0x0067c080 _$E290
// FUNCTION: STBC 0x0067c090 _$E289
// FUNCTION: STBC 0x0067c0a0 _$E295
// FUNCTION: STBC 0x0067c0b0 _$E294
// FUNCTION: STBC 0x0067c0c0 _$E299
// FUNCTION: STBC 0x0067c0d0 _$E298
// FUNCTION: STBC 0x0067c0e0 _$E303
// FUNCTION: STBC 0x0067c0f0 _$E302
// FUNCTION: STBC 0x0067c100 _$E307
// FUNCTION: STBC 0x0067c110 _$E306
// FUNCTION: STBC 0x0067c120 _$E311
// FUNCTION: STBC 0x0067c130 _$E310
// FUNCTION: STBC 0x0067c140 _$E316
// FUNCTION: STBC 0x0067c150 _$E315
// FUNCTION: STBC 0x0067c160 _$E320
// FUNCTION: STBC 0x0067c170 _$E319
// FUNCTION: STBC 0x0067c180 _$E324
// FUNCTION: STBC 0x0067c190 _$E323
// FUNCTION: STBC 0x0067c1a0 _$E328
// FUNCTION: STBC 0x0067c1b0 _$E327
// FUNCTION: STBC 0x0067c1c0 _$E334
// FUNCTION: STBC 0x0067c1d0 _$E333
// FUNCTION: STBC 0x0067c1e0 _$E339
// FUNCTION: STBC 0x0067c1f0 _$E338
// FUNCTION: STBC 0x0067c200 _$E344
// FUNCTION: STBC 0x0067c210 _$E343
// FUNCTION: STBC 0x0067c220 _$E348
// FUNCTION: STBC 0x0067c230 _$E347
// FUNCTION: STBC 0x0067c240 _$E353
// FUNCTION: STBC 0x0067c250 _$E352
// FUNCTION: STBC 0x0067c260 _$E357
// FUNCTION: STBC 0x0067c270 _$E356
// FUNCTION: STBC 0x0067c280 _$E361
// FUNCTION: STBC 0x0067c290 _$E360
// FUNCTION: STBC 0x0067c2a0 _$E366
// FUNCTION: STBC 0x0067c2b0 _$E365
// FUNCTION: STBC 0x0067c2c0 _$E370
// FUNCTION: STBC 0x0067c2d0 _$E369
// FUNCTION: STBC 0x0067c2e0 _$E375
// FUNCTION: STBC 0x0067c2f0 _$E374
// FUNCTION: STBC 0x0067c300 _$E379
// FUNCTION: STBC 0x0067c310 _$E378
// FUNCTION: STBC 0x0067c320 _$E383
// FUNCTION: STBC 0x0067c330 _$E382
// FUNCTION: STBC 0x0067c340 _$E388
// FUNCTION: STBC 0x0067c350 _$E387
// FUNCTION: STBC 0x0067c360 _$E393
// FUNCTION: STBC 0x0067c370 _$E392
// FUNCTION: STBC 0x0067c380 _$E397
// FUNCTION: STBC 0x0067c390 _$E396
// FUNCTION: STBC 0x0067c3a0 _$E401
// FUNCTION: STBC 0x0067c3b0 _$E400
// FUNCTION: STBC 0x0067c3c0 _$E406
// FUNCTION: STBC 0x0067c3d0 _$E405
// FUNCTION: STBC 0x0067c3e0 _$E410
// FUNCTION: STBC 0x0067c3f0 _$E409
// FUNCTION: STBC 0x0067c400 _$E414
// FUNCTION: STBC 0x0067c410 _$E413
// FUNCTION: STBC 0x0067c420 _$E418
// FUNCTION: STBC 0x0067c430 _$E417
// FUNCTION: STBC 0x0067c440 _$E422
// FUNCTION: STBC 0x0067c450 _$E421
// FUNCTION: STBC 0x0067c460 _$E431
// FUNCTION: STBC 0x0067c470 _$E430
// FUNCTION: STBC 0x0067c480 _$E436
// FUNCTION: STBC 0x0067c490 _$E435
// FUNCTION: STBC 0x0067c4a0 _$E440
// FUNCTION: STBC 0x0067c4b0 _$E439
// FUNCTION: STBC 0x0067c4c0 _$E445
// FUNCTION: STBC 0x0067c4d0 _$E444
// FUNCTION: STBC 0x0067c4e0 _$E450
// FUNCTION: STBC 0x0067c4f0 _$E449
// FUNCTION: STBC 0x0067c500 _$E520
// FUNCTION: STBC 0x0067c510 _$E519
// FUNCTION: STBC 0x0067c520 _$E525
// FUNCTION: STBC 0x0067c530 _$E524
// FUNCTION: STBC 0x0067c540 _$E529
// FUNCTION: STBC 0x0067c550 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0067c030 _$E552
// FUNCTION: STBC 0x0067c050 _$E551

/*
================
BlinkingLightProperty::Cast

The property as a BlinkingLightProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0067b510 ?Cast@BlinkingLightProperty@@SAPAV1@PAVTGModelProperty@@@Z
BlinkingLightProperty *BlinkingLightProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_BLINKING_LIGHT_PROPERTY ) ) {
		return (BlinkingLightProperty *)property;
	}
	return NULL;
}

/*
================
BlinkingLightProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0067b540
BlinkingLightProperty *BlinkingLightProperty::Create( char *name ) {
	BlinkingLightProperty *property = new BlinkingLightProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
BlinkingLightProperty::BlinkingLightProperty
================
*/
// FUNCTION: STBC 0x0067b590
BlinkingLightProperty::BlinkingLightProperty( long id ) : EffectEmitterProperty( id ) {
	color = NiColorA::WHITE;
	textureName = NULL;
	radius = 0.1f;
	period = 3.0f;
	duration = 1.0f;
}

/*
================
BlinkingLightProperty::~BlinkingLightProperty
================
*/
// FUNCTION: STBC 0x0067b820
BlinkingLightProperty::~BlinkingLightProperty( void ) {
	delete textureName;
}

/*
================
BlinkingLightProperty::Copy
================
*/
// FUNCTION: STBC 0x0067b840
bool BlinkingLightProperty::Copy( TGModelProperty *property ) {
	BlinkingLightProperty *blinkingLight = Cast( property );
	bool copied = EffectEmitterProperty::Copy( property );
	if ( copied == true ) {
		SetColor( blinkingLight->GetColor() );
		SetRadius( blinkingLight->GetRadius() );
		SetPeriod( blinkingLight->GetPeriod() );
		SetDuration( blinkingLight->GetDuration() );
		SetTextureName( blinkingLight->GetTextureName() );
	}
	return copied;
}

/*
================
BlinkingLightProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0067b8a0
void BlinkingLightProperty::WriteInit( TGStream *stream, char *variableName ) {
	char line[2048];

	EffectEmitterProperty::WriteInit( stream, variableName );

	sprintf( line, "%sLightColor = App.TGColorA()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sLightColor.SetRGBA(%f, %f, %f, %f)\n", variableName, color.r, color.g, color.b, color.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetColor(%sLightColor)\n", variableName, variableName );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetRadius(%f)\n", variableName, GetRadius() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPeriod(%f)\n", variableName, GetPeriod() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetDuration(%f)\n", variableName, GetDuration() );
	stream->WriteCLine( line );
	if ( textureName != NULL ) {
		sprintf( line, "%s.SetTextureName(\"%s\")\n", variableName, textureName );
		stream->WriteCLine( line );
	}
}

/*
================
BlinkingLightProperty::SetTextureName

Keeps a copy of the name of the light's texture.
================
*/
// FUNCTION: STBC 0x0067b9f0 ?SetTextureName@BlinkingLightProperty@@QAEXPAD@Z
void BlinkingLightProperty::SetTextureName( char *name ) {
	if ( textureName != NULL ) {
		delete [] textureName;
		textureName = NULL;
	}
	if ( name != NULL ) {
		textureName = new char[strlen( name ) + 1];
		strcpy( textureName, name );
	}
}

/*
================
BlinkingLightProperty::Serialize
================
*/
// FUNCTION: STBC 0x0067ba60
bool BlinkingLightProperty::Serialize( TGStream *stream ) {
	if ( !EffectEmitterProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( color.GetR() );
	stream->WriteFloat( color.GetG() );
	stream->WriteFloat( color.GetB() );
	stream->WriteFloat( color.GetA() );
	stream->WriteFloat( radius );
	stream->WriteFloat( period );
	stream->WriteFloat( duration );
	stream->WriteAllocatedString( textureName );
	return true;
}

/*
================
BlinkingLightProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0067baf0
bool BlinkingLightProperty::UnSerialize( TGStream *stream ) {
	if ( !EffectEmitterProperty::UnSerialize( stream ) ) {
		return false;
	}
	color.SetRGBA( stream->ReadFloat(), stream->ReadFloat(), stream->ReadFloat(), stream->ReadFloat() );
	radius = stream->ReadFloat();
	period = stream->ReadFloat();
	duration = stream->ReadFloat();
	textureName = stream->ReadAllocatedString( -1 );
	return true;
}
