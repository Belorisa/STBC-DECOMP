/*
===============================================================================

	ObjectEmitterProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ObjectEmitterProperty.h"
#include <string.h>

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00684e30 _$E36
// FUNCTION: STBC 0x00684e40 _$E33
// FUNCTION: STBC 0x00684e50 _$E35
// FUNCTION: STBC 0x00684e60 _$E34
// FUNCTION: STBC 0x00684e70 _$E42
// FUNCTION: STBC 0x00684e80 _$E39
// FUNCTION: STBC 0x00684e90 _$E41
// FUNCTION: STBC 0x00684ea0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00684eb0 _$E87
// FUNCTION: STBC 0x00684ec0 _$E86
// FUNCTION: STBC 0x00684ed0 _$E91
// FUNCTION: STBC 0x00684ee0 _$E90
// FUNCTION: STBC 0x00684ef0 _$E111
// FUNCTION: STBC 0x00684f00 _$E110
// FUNCTION: STBC 0x00684f10 _$E115
// FUNCTION: STBC 0x00684f20 _$E114
// FUNCTION: STBC 0x00684f30 _$E119
// FUNCTION: STBC 0x00684f40 _$E118
// FUNCTION: STBC 0x00684f50 _$E123
// FUNCTION: STBC 0x00684f60 _$E122
// FUNCTION: STBC 0x00684f70 _$E129
// FUNCTION: STBC 0x00684f80 _$E128
// FUNCTION: STBC 0x00684f90 _$E140
// FUNCTION: STBC 0x00684fa0 _$E139
// FUNCTION: STBC 0x00684fb0 _$E154
// FUNCTION: STBC 0x00684fc0 _$E153
// FUNCTION: STBC 0x00684fd0 _$E159
// FUNCTION: STBC 0x00684fe0 _$E158
// FUNCTION: STBC 0x00684ff0 _$E168
// FUNCTION: STBC 0x00685000 _$E167
// FUNCTION: STBC 0x00685010 _$E172
// FUNCTION: STBC 0x00685020 _$E171
// FUNCTION: STBC 0x00685030 _$E179
// FUNCTION: STBC 0x00685040 _$E178
// FUNCTION: STBC 0x00685050 _$E186
// FUNCTION: STBC 0x00685060 _$E185
// FUNCTION: STBC 0x00685070 _$E196
// FUNCTION: STBC 0x00685080 _$E195
// FUNCTION: STBC 0x00685090 _$E200
// FUNCTION: STBC 0x006850a0 _$E199
// FUNCTION: STBC 0x006850b0 _$E205
// FUNCTION: STBC 0x006850c0 _$E204
// FUNCTION: STBC 0x006850d0 _$E210
// FUNCTION: STBC 0x006850e0 _$E209
// FUNCTION: STBC 0x006850f0 _$E219
// FUNCTION: STBC 0x00685100 _$E218
// FUNCTION: STBC 0x00685110 _$E223
// FUNCTION: STBC 0x00685120 _$E222
// FUNCTION: STBC 0x00685130 _$E230
// FUNCTION: STBC 0x00685140 _$E229
// FUNCTION: STBC 0x00685150 _$E234
// FUNCTION: STBC 0x00685160 _$E233
// FUNCTION: STBC 0x00685170 _$E240
// FUNCTION: STBC 0x00685180 _$E239
// FUNCTION: STBC 0x00685190 _$E244
// FUNCTION: STBC 0x006851a0 _$E243
// FUNCTION: STBC 0x006851b0 _$E248
// FUNCTION: STBC 0x006851c0 _$E247
// FUNCTION: STBC 0x006851d0 _$E252
// FUNCTION: STBC 0x006851e0 _$E251
// FUNCTION: STBC 0x006851f0 _$E256
// FUNCTION: STBC 0x00685200 _$E255
// FUNCTION: STBC 0x00685210 _$E260
// FUNCTION: STBC 0x00685220 _$E259
// FUNCTION: STBC 0x00685230 _$E264
// FUNCTION: STBC 0x00685240 _$E263
// FUNCTION: STBC 0x00685250 _$E268
// FUNCTION: STBC 0x00685260 _$E267
// FUNCTION: STBC 0x006852a0 _$E272
// FUNCTION: STBC 0x006852b0 _$E271
// FUNCTION: STBC 0x006852c0 _$E276
// FUNCTION: STBC 0x006852d0 _$E275
// FUNCTION: STBC 0x006852e0 _$E281
// FUNCTION: STBC 0x006852f0 _$E280
// FUNCTION: STBC 0x00685300 _$E286
// FUNCTION: STBC 0x00685310 _$E285
// FUNCTION: STBC 0x00685320 _$E290
// FUNCTION: STBC 0x00685330 _$E289
// FUNCTION: STBC 0x00685340 _$E295
// FUNCTION: STBC 0x00685350 _$E294
// FUNCTION: STBC 0x00685360 _$E299
// FUNCTION: STBC 0x00685370 _$E298
// FUNCTION: STBC 0x00685380 _$E303
// FUNCTION: STBC 0x00685390 _$E302
// FUNCTION: STBC 0x006853a0 _$E307
// FUNCTION: STBC 0x006853b0 _$E306
// FUNCTION: STBC 0x006853c0 _$E311
// FUNCTION: STBC 0x006853d0 _$E310
// FUNCTION: STBC 0x006853e0 _$E316
// FUNCTION: STBC 0x006853f0 _$E315
// FUNCTION: STBC 0x00685400 _$E320
// FUNCTION: STBC 0x00685410 _$E319
// FUNCTION: STBC 0x00685420 _$E324
// FUNCTION: STBC 0x00685430 _$E323
// FUNCTION: STBC 0x00685440 _$E328
// FUNCTION: STBC 0x00685450 _$E327
// FUNCTION: STBC 0x00685460 _$E334
// FUNCTION: STBC 0x00685470 _$E333
// FUNCTION: STBC 0x00685480 _$E339
// FUNCTION: STBC 0x00685490 _$E338
// FUNCTION: STBC 0x006854a0 _$E344
// FUNCTION: STBC 0x006854b0 _$E343
// FUNCTION: STBC 0x006854c0 _$E348
// FUNCTION: STBC 0x006854d0 _$E347
// FUNCTION: STBC 0x006854e0 _$E353
// FUNCTION: STBC 0x006854f0 _$E352
// FUNCTION: STBC 0x00685500 _$E357
// FUNCTION: STBC 0x00685510 _$E356
// FUNCTION: STBC 0x00685520 _$E361
// FUNCTION: STBC 0x00685530 _$E360
// FUNCTION: STBC 0x00685540 _$E366
// FUNCTION: STBC 0x00685550 _$E365
// FUNCTION: STBC 0x00685560 _$E370
// FUNCTION: STBC 0x00685570 _$E369
// FUNCTION: STBC 0x00685580 _$E375
// FUNCTION: STBC 0x00685590 _$E374
// FUNCTION: STBC 0x006855a0 _$E379
// FUNCTION: STBC 0x006855b0 _$E378
// FUNCTION: STBC 0x006855c0 _$E383
// FUNCTION: STBC 0x006855d0 _$E382
// FUNCTION: STBC 0x006855e0 _$E388
// FUNCTION: STBC 0x006855f0 _$E387
// FUNCTION: STBC 0x00685600 _$E393
// FUNCTION: STBC 0x00685610 _$E392
// FUNCTION: STBC 0x00685620 _$E397
// FUNCTION: STBC 0x00685630 _$E396
// FUNCTION: STBC 0x00685640 _$E401
// FUNCTION: STBC 0x00685650 _$E400
// FUNCTION: STBC 0x00685660 _$E406
// FUNCTION: STBC 0x00685670 _$E405
// FUNCTION: STBC 0x00685680 _$E410
// FUNCTION: STBC 0x00685690 _$E409
// FUNCTION: STBC 0x006856a0 _$E414
// FUNCTION: STBC 0x006856b0 _$E413
// FUNCTION: STBC 0x006856c0 _$E418
// FUNCTION: STBC 0x006856d0 _$E417
// FUNCTION: STBC 0x006856e0 _$E422
// FUNCTION: STBC 0x006856f0 _$E421
// FUNCTION: STBC 0x00685700 _$E431
// FUNCTION: STBC 0x00685710 _$E430
// FUNCTION: STBC 0x00685720 _$E436
// FUNCTION: STBC 0x00685730 _$E435
// FUNCTION: STBC 0x00685740 _$E440
// FUNCTION: STBC 0x00685750 _$E439
// FUNCTION: STBC 0x00685760 _$E445
// FUNCTION: STBC 0x00685770 _$E444
// FUNCTION: STBC 0x00685780 _$E450
// FUNCTION: STBC 0x00685790 _$E449
// FUNCTION: STBC 0x006857a0 _$E520
// FUNCTION: STBC 0x006857b0 _$E519
// FUNCTION: STBC 0x006857c0 _$E525
// FUNCTION: STBC 0x006857d0 _$E524
// FUNCTION: STBC 0x006857e0 _$E529
// FUNCTION: STBC 0x006857f0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00685270 _$E552
// FUNCTION: STBC 0x00685290 _$E551

/*
================
ObjectEmitterProperty::Cast

The property as a ObjectEmitterProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00684a80 ?Cast@ObjectEmitterProperty@@SAPAV1@PAVTGModelProperty@@@Z
ObjectEmitterProperty *ObjectEmitterProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_OBJECT_EMITTER_PROPERTY ) ) {
		return (ObjectEmitterProperty *)property;
	}
	return NULL;
}

/*
================
ObjectEmitterProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00684ab0
ObjectEmitterProperty *ObjectEmitterProperty::Create( char *name ) {
	ObjectEmitterProperty *property = new ObjectEmitterProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
ObjectEmitterProperty::ObjectEmitterProperty
================
*/
// FUNCTION: STBC 0x00684b00
ObjectEmitterProperty::ObjectEmitterProperty( long id ) : PositionOrientationProperty( id ) {
	emittedObjectType = OEP_UNKNOWN;
}

/*
================
ObjectEmitterProperty::~ObjectEmitterProperty
================
*/
// FUNCTION: STBC 0x00684cd0
ObjectEmitterProperty::~ObjectEmitterProperty( void ) {
}

/*
================
ObjectEmitterProperty::Copy
================
*/
// FUNCTION: STBC 0x00684ce0
bool ObjectEmitterProperty::Copy( TGModelProperty *property ) {
	ObjectEmitterProperty *objectEmitter = Cast( property );
	bool copied = PositionOrientationProperty::Copy( property );
	if ( copied == true ) {
		SetEmittedObjectType( objectEmitter->GetEmittedObjectType() );
	}
	return copied;
}

/*
================
ObjectEmitterProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00684d10
void ObjectEmitterProperty::WriteInit( TGStream *stream, char *variableName ) {
	char line[512];

	PositionOrientationProperty::WriteInit( stream, variableName );

	sprintf( line, "%s.SetEmittedObjectType(%s.", variableName, variableName );
	switch ( GetEmittedObjectType() ) {
		case OEP_SHUTTLE:
			strcat( line, "OEP_SHUTTLE)\n" );
			break;
		case OEP_PROBE:
			strcat( line, "OEP_PROBE)\n" );
			break;
		case OEP_DECOY:
			strcat( line, "OEP_DECOY)\n" );
			break;
		case OEP_UNKNOWN:
			strcat( line, "OEP_UNKNOWN)\n" );
			break;
		default:
			strcat( line, "OEP_UNKNOWN)\n" );
			break;
	}
	stream->WriteCLine( line );
}

/*
================
ObjectEmitterProperty::Serialize
================
*/
// FUNCTION: STBC 0x00684dd0
bool ObjectEmitterProperty::Serialize( TGStream *stream ) {
	if ( !PositionOrientationProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( emittedObjectType );
	return true;
}

/*
================
ObjectEmitterProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00684e00
bool ObjectEmitterProperty::UnSerialize( TGStream *stream ) {
	if ( !PositionOrientationProperty::UnSerialize( stream ) ) {
		return false;
	}
	emittedObjectType = stream->ReadLong();
	return true;
}
