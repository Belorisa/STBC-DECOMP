/*
===============================================================================

	EngineProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "EngineProperty.h"
#include <string.h>

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00682560 _$E36
// FUNCTION: STBC 0x00682570 _$E33
// FUNCTION: STBC 0x00682580 _$E35
// FUNCTION: STBC 0x00682590 _$E34
// FUNCTION: STBC 0x006825a0 _$E42
// FUNCTION: STBC 0x006825b0 _$E39
// FUNCTION: STBC 0x006825c0 _$E41
// FUNCTION: STBC 0x006825d0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006825e0 _$E87
// FUNCTION: STBC 0x006825f0 _$E86
// FUNCTION: STBC 0x00682600 _$E91
// FUNCTION: STBC 0x00682610 _$E90
// FUNCTION: STBC 0x00682620 _$E111
// FUNCTION: STBC 0x00682630 _$E110
// FUNCTION: STBC 0x00682640 _$E115
// FUNCTION: STBC 0x00682650 _$E114
// FUNCTION: STBC 0x00682660 _$E119
// FUNCTION: STBC 0x00682670 _$E118
// FUNCTION: STBC 0x00682680 _$E123
// FUNCTION: STBC 0x00682690 _$E122
// FUNCTION: STBC 0x006826a0 _$E129
// FUNCTION: STBC 0x006826b0 _$E128
// FUNCTION: STBC 0x006826c0 _$E140
// FUNCTION: STBC 0x006826d0 _$E139
// FUNCTION: STBC 0x006826e0 _$E154
// FUNCTION: STBC 0x006826f0 _$E153
// FUNCTION: STBC 0x00682700 _$E159
// FUNCTION: STBC 0x00682710 _$E158
// FUNCTION: STBC 0x00682720 _$E168
// FUNCTION: STBC 0x00682730 _$E167
// FUNCTION: STBC 0x00682740 _$E172
// FUNCTION: STBC 0x00682750 _$E171
// FUNCTION: STBC 0x00682760 _$E179
// FUNCTION: STBC 0x00682770 _$E178
// FUNCTION: STBC 0x00682780 _$E186
// FUNCTION: STBC 0x00682790 _$E185
// FUNCTION: STBC 0x006827a0 _$E196
// FUNCTION: STBC 0x006827b0 _$E195
// FUNCTION: STBC 0x006827c0 _$E200
// FUNCTION: STBC 0x006827d0 _$E199
// FUNCTION: STBC 0x006827e0 _$E205
// FUNCTION: STBC 0x006827f0 _$E204
// FUNCTION: STBC 0x00682800 _$E210
// FUNCTION: STBC 0x00682810 _$E209
// FUNCTION: STBC 0x00682820 _$E219
// FUNCTION: STBC 0x00682830 _$E218
// FUNCTION: STBC 0x00682840 _$E223
// FUNCTION: STBC 0x00682850 _$E222
// FUNCTION: STBC 0x00682860 _$E230
// FUNCTION: STBC 0x00682870 _$E229
// FUNCTION: STBC 0x00682880 _$E234
// FUNCTION: STBC 0x00682890 _$E233
// FUNCTION: STBC 0x006828a0 _$E240
// FUNCTION: STBC 0x006828b0 _$E239
// FUNCTION: STBC 0x006828c0 _$E244
// FUNCTION: STBC 0x006828d0 _$E243
// FUNCTION: STBC 0x006828e0 _$E248
// FUNCTION: STBC 0x006828f0 _$E247
// FUNCTION: STBC 0x00682900 _$E252
// FUNCTION: STBC 0x00682910 _$E251
// FUNCTION: STBC 0x00682920 _$E256
// FUNCTION: STBC 0x00682930 _$E255
// FUNCTION: STBC 0x00682940 _$E260
// FUNCTION: STBC 0x00682950 _$E259
// FUNCTION: STBC 0x00682960 _$E264
// FUNCTION: STBC 0x00682970 _$E263
// FUNCTION: STBC 0x00682980 _$E268
// FUNCTION: STBC 0x00682990 _$E267
// FUNCTION: STBC 0x006829a0 _$E272
// FUNCTION: STBC 0x006829b0 _$E271
// FUNCTION: STBC 0x006829f0 _$E276
// FUNCTION: STBC 0x00682a00 _$E275
// FUNCTION: STBC 0x00682a10 _$E281
// FUNCTION: STBC 0x00682a20 _$E280
// FUNCTION: STBC 0x00682a30 _$E286
// FUNCTION: STBC 0x00682a40 _$E285
// FUNCTION: STBC 0x00682a50 _$E290
// FUNCTION: STBC 0x00682a60 _$E289
// FUNCTION: STBC 0x00682a70 _$E295
// FUNCTION: STBC 0x00682a80 _$E294
// FUNCTION: STBC 0x00682a90 _$E299
// FUNCTION: STBC 0x00682aa0 _$E298
// FUNCTION: STBC 0x00682ab0 _$E303
// FUNCTION: STBC 0x00682ac0 _$E302
// FUNCTION: STBC 0x00682ad0 _$E307
// FUNCTION: STBC 0x00682ae0 _$E306
// FUNCTION: STBC 0x00682af0 _$E311
// FUNCTION: STBC 0x00682b00 _$E310
// FUNCTION: STBC 0x00682b10 _$E316
// FUNCTION: STBC 0x00682b20 _$E315
// FUNCTION: STBC 0x00682b30 _$E320
// FUNCTION: STBC 0x00682b40 _$E319
// FUNCTION: STBC 0x00682b50 _$E324
// FUNCTION: STBC 0x00682b60 _$E323
// FUNCTION: STBC 0x00682b70 _$E328
// FUNCTION: STBC 0x00682b80 _$E327
// FUNCTION: STBC 0x00682b90 _$E334
// FUNCTION: STBC 0x00682ba0 _$E333
// FUNCTION: STBC 0x00682bb0 _$E339
// FUNCTION: STBC 0x00682bc0 _$E338
// FUNCTION: STBC 0x00682bd0 _$E344
// FUNCTION: STBC 0x00682be0 _$E343
// FUNCTION: STBC 0x00682bf0 _$E348
// FUNCTION: STBC 0x00682c00 _$E347
// FUNCTION: STBC 0x00682c10 _$E353
// FUNCTION: STBC 0x00682c20 _$E352
// FUNCTION: STBC 0x00682c30 _$E357
// FUNCTION: STBC 0x00682c40 _$E356
// FUNCTION: STBC 0x00682c50 _$E361
// FUNCTION: STBC 0x00682c60 _$E360
// FUNCTION: STBC 0x00682c70 _$E366
// FUNCTION: STBC 0x00682c80 _$E365
// FUNCTION: STBC 0x00682c90 _$E370
// FUNCTION: STBC 0x00682ca0 _$E369
// FUNCTION: STBC 0x00682cb0 _$E375
// FUNCTION: STBC 0x00682cc0 _$E374
// FUNCTION: STBC 0x00682cd0 _$E379
// FUNCTION: STBC 0x00682ce0 _$E378
// FUNCTION: STBC 0x00682cf0 _$E383
// FUNCTION: STBC 0x00682d00 _$E382
// FUNCTION: STBC 0x00682d10 _$E388
// FUNCTION: STBC 0x00682d20 _$E387
// FUNCTION: STBC 0x00682d30 _$E393
// FUNCTION: STBC 0x00682d40 _$E392
// FUNCTION: STBC 0x00682d50 _$E397
// FUNCTION: STBC 0x00682d60 _$E396
// FUNCTION: STBC 0x00682d70 _$E401
// FUNCTION: STBC 0x00682d80 _$E400
// FUNCTION: STBC 0x00682d90 _$E406
// FUNCTION: STBC 0x00682da0 _$E405
// FUNCTION: STBC 0x00682db0 _$E410
// FUNCTION: STBC 0x00682dc0 _$E409
// FUNCTION: STBC 0x00682dd0 _$E414
// FUNCTION: STBC 0x00682de0 _$E413
// FUNCTION: STBC 0x00682df0 _$E418
// FUNCTION: STBC 0x00682e00 _$E417
// FUNCTION: STBC 0x00682e10 _$E422
// FUNCTION: STBC 0x00682e20 _$E421
// FUNCTION: STBC 0x00682e30 _$E431
// FUNCTION: STBC 0x00682e40 _$E430
// FUNCTION: STBC 0x00682e50 _$E436
// FUNCTION: STBC 0x00682e60 _$E435
// FUNCTION: STBC 0x00682e70 _$E440
// FUNCTION: STBC 0x00682e80 _$E439
// FUNCTION: STBC 0x00682e90 _$E445
// FUNCTION: STBC 0x00682ea0 _$E444
// FUNCTION: STBC 0x00682eb0 _$E450
// FUNCTION: STBC 0x00682ec0 _$E449
// FUNCTION: STBC 0x00682ed0 _$E520
// FUNCTION: STBC 0x00682ee0 _$E519
// FUNCTION: STBC 0x00682ef0 _$E525
// FUNCTION: STBC 0x00682f00 _$E524
// FUNCTION: STBC 0x00682f10 _$E529
// FUNCTION: STBC 0x00682f20 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006829c0 _$E552
// FUNCTION: STBC 0x006829e0 _$E551

/*
================
EngineProperty::Cast

The property as a EngineProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006821c0 ?Cast@EngineProperty@@SAPAV1@PAVTGModelProperty@@@Z
EngineProperty *EngineProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_ENGINE_PROPERTY ) ) {
		return (EngineProperty *)property;
	}
	return NULL;
}

/*
================
EngineProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x006821f0
EngineProperty *EngineProperty::Create( char *name ) {
	EngineProperty *property = new EngineProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
EngineProperty::EngineProperty
================
*/
// FUNCTION: STBC 0x00682240
EngineProperty::EngineProperty( long id ) : SubsystemProperty( id ) {
	engineType = EP_IMPULSE;
}

/*
================
EngineProperty::~EngineProperty
================
*/
// FUNCTION: STBC 0x00682410
EngineProperty::~EngineProperty( void ) {
}

/*
================
EngineProperty::Copy
================
*/
// FUNCTION: STBC 0x00682420
bool EngineProperty::Copy( TGModelProperty *property ) {
	EngineProperty *engine = Cast( property );
	bool copied = SubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetEngineType( engine->GetEngineType() );
	}
	return copied;
}

/*
================
EngineProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x00682450
void EngineProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	SubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
EngineProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00682470
void EngineProperty::WriteInit( TGStream *stream, char *variableName ) {
	SubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetEngineType(%s.", variableName, variableName );
	strcat( line, GetEngineType() == EP_IMPULSE ? "EP_IMPULSE)\n" : "EP_WARP)\n" );
	stream->WriteCLine( line );

	delete line;
}

/*
================
EngineProperty::Serialize
================
*/
// FUNCTION: STBC 0x00682500
bool EngineProperty::Serialize( TGStream *stream ) {
	if ( !SubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( engineType );
	return true;
}

/*
================
EngineProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00682530
bool EngineProperty::UnSerialize( TGStream *stream ) {
	if ( !SubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	engineType = stream->ReadLong();
	return true;
}
