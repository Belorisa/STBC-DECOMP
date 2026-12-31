/*
===============================================================================

	SensorProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "SensorProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068f720 _$E36
// FUNCTION: STBC 0x0068f730 _$E33
// FUNCTION: STBC 0x0068f740 _$E35
// FUNCTION: STBC 0x0068f750 _$E34
// FUNCTION: STBC 0x0068f760 _$E42
// FUNCTION: STBC 0x0068f770 _$E39
// FUNCTION: STBC 0x0068f780 _$E41
// FUNCTION: STBC 0x0068f790 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068f7a0 _$E87
// FUNCTION: STBC 0x0068f7b0 _$E86
// FUNCTION: STBC 0x0068f7c0 _$E91
// FUNCTION: STBC 0x0068f7d0 _$E90
// FUNCTION: STBC 0x0068f7e0 _$E111
// FUNCTION: STBC 0x0068f7f0 _$E110
// FUNCTION: STBC 0x0068f800 _$E115
// FUNCTION: STBC 0x0068f810 _$E114
// FUNCTION: STBC 0x0068f820 _$E119
// FUNCTION: STBC 0x0068f830 _$E118
// FUNCTION: STBC 0x0068f840 _$E123
// FUNCTION: STBC 0x0068f850 _$E122
// FUNCTION: STBC 0x0068f860 _$E129
// FUNCTION: STBC 0x0068f870 _$E128
// FUNCTION: STBC 0x0068f880 _$E140
// FUNCTION: STBC 0x0068f890 _$E139
// FUNCTION: STBC 0x0068f8a0 _$E154
// FUNCTION: STBC 0x0068f8b0 _$E153
// FUNCTION: STBC 0x0068f8c0 _$E159
// FUNCTION: STBC 0x0068f8d0 _$E158
// FUNCTION: STBC 0x0068f8e0 _$E168
// FUNCTION: STBC 0x0068f8f0 _$E167
// FUNCTION: STBC 0x0068f900 _$E172
// FUNCTION: STBC 0x0068f910 _$E171
// FUNCTION: STBC 0x0068f920 _$E179
// FUNCTION: STBC 0x0068f930 _$E178
// FUNCTION: STBC 0x0068f940 _$E186
// FUNCTION: STBC 0x0068f950 _$E185
// FUNCTION: STBC 0x0068f960 _$E196
// FUNCTION: STBC 0x0068f970 _$E195
// FUNCTION: STBC 0x0068f980 _$E200
// FUNCTION: STBC 0x0068f990 _$E199
// FUNCTION: STBC 0x0068f9a0 _$E205
// FUNCTION: STBC 0x0068f9b0 _$E204
// FUNCTION: STBC 0x0068f9c0 _$E210
// FUNCTION: STBC 0x0068f9d0 _$E209
// FUNCTION: STBC 0x0068f9e0 _$E219
// FUNCTION: STBC 0x0068f9f0 _$E218
// FUNCTION: STBC 0x0068fa00 _$E223
// FUNCTION: STBC 0x0068fa10 _$E222
// FUNCTION: STBC 0x0068fa20 _$E230
// FUNCTION: STBC 0x0068fa30 _$E229
// FUNCTION: STBC 0x0068fa40 _$E234
// FUNCTION: STBC 0x0068fa50 _$E233
// FUNCTION: STBC 0x0068fa60 _$E240
// FUNCTION: STBC 0x0068fa70 _$E239
// FUNCTION: STBC 0x0068fa80 _$E244
// FUNCTION: STBC 0x0068fa90 _$E243
// FUNCTION: STBC 0x0068faa0 _$E248
// FUNCTION: STBC 0x0068fab0 _$E247
// FUNCTION: STBC 0x0068fac0 _$E252
// FUNCTION: STBC 0x0068fad0 _$E251
// FUNCTION: STBC 0x0068fae0 _$E256
// FUNCTION: STBC 0x0068faf0 _$E255
// FUNCTION: STBC 0x0068fb00 _$E260
// FUNCTION: STBC 0x0068fb10 _$E259
// FUNCTION: STBC 0x0068fb20 _$E264
// FUNCTION: STBC 0x0068fb30 _$E263
// FUNCTION: STBC 0x0068fb40 _$E268
// FUNCTION: STBC 0x0068fb50 _$E267
// FUNCTION: STBC 0x0068fb60 _$E272
// FUNCTION: STBC 0x0068fb70 _$E271
// FUNCTION: STBC 0x0068fb80 _$E276
// FUNCTION: STBC 0x0068fb90 _$E275
// FUNCTION: STBC 0x0068fbd0 _$E281
// FUNCTION: STBC 0x0068fbe0 _$E280
// FUNCTION: STBC 0x0068fbf0 _$E286
// FUNCTION: STBC 0x0068fc00 _$E285
// FUNCTION: STBC 0x0068fc10 _$E290
// FUNCTION: STBC 0x0068fc20 _$E289
// FUNCTION: STBC 0x0068fc30 _$E295
// FUNCTION: STBC 0x0068fc40 _$E294
// FUNCTION: STBC 0x0068fc50 _$E299
// FUNCTION: STBC 0x0068fc60 _$E298
// FUNCTION: STBC 0x0068fc70 _$E303
// FUNCTION: STBC 0x0068fc80 _$E302
// FUNCTION: STBC 0x0068fc90 _$E307
// FUNCTION: STBC 0x0068fca0 _$E306
// FUNCTION: STBC 0x0068fcb0 _$E311
// FUNCTION: STBC 0x0068fcc0 _$E310
// FUNCTION: STBC 0x0068fcd0 _$E316
// FUNCTION: STBC 0x0068fce0 _$E315
// FUNCTION: STBC 0x0068fcf0 _$E320
// FUNCTION: STBC 0x0068fd00 _$E319
// FUNCTION: STBC 0x0068fd10 _$E324
// FUNCTION: STBC 0x0068fd20 _$E323
// FUNCTION: STBC 0x0068fd30 _$E328
// FUNCTION: STBC 0x0068fd40 _$E327
// FUNCTION: STBC 0x0068fd50 _$E334
// FUNCTION: STBC 0x0068fd60 _$E333
// FUNCTION: STBC 0x0068fd70 _$E339
// FUNCTION: STBC 0x0068fd80 _$E338
// FUNCTION: STBC 0x0068fd90 _$E344
// FUNCTION: STBC 0x0068fda0 _$E343
// FUNCTION: STBC 0x0068fdb0 _$E348
// FUNCTION: STBC 0x0068fdc0 _$E347
// FUNCTION: STBC 0x0068fdd0 _$E353
// FUNCTION: STBC 0x0068fde0 _$E352
// FUNCTION: STBC 0x0068fdf0 _$E357
// FUNCTION: STBC 0x0068fe00 _$E356
// FUNCTION: STBC 0x0068fe10 _$E361
// FUNCTION: STBC 0x0068fe20 _$E360
// FUNCTION: STBC 0x0068fe30 _$E366
// FUNCTION: STBC 0x0068fe40 _$E365
// FUNCTION: STBC 0x0068fe50 _$E370
// FUNCTION: STBC 0x0068fe60 _$E369
// FUNCTION: STBC 0x0068fe70 _$E375
// FUNCTION: STBC 0x0068fe80 _$E374
// FUNCTION: STBC 0x0068fe90 _$E379
// FUNCTION: STBC 0x0068fea0 _$E378
// FUNCTION: STBC 0x0068feb0 _$E383
// FUNCTION: STBC 0x0068fec0 _$E382
// FUNCTION: STBC 0x0068fed0 _$E388
// FUNCTION: STBC 0x0068fee0 _$E387
// FUNCTION: STBC 0x0068fef0 _$E393
// FUNCTION: STBC 0x0068ff00 _$E392
// FUNCTION: STBC 0x0068ff10 _$E397
// FUNCTION: STBC 0x0068ff20 _$E396
// FUNCTION: STBC 0x0068ff30 _$E401
// FUNCTION: STBC 0x0068ff40 _$E400
// FUNCTION: STBC 0x0068ff50 _$E406
// FUNCTION: STBC 0x0068ff60 _$E405
// FUNCTION: STBC 0x0068ff70 _$E410
// FUNCTION: STBC 0x0068ff80 _$E409
// FUNCTION: STBC 0x0068ff90 _$E414
// FUNCTION: STBC 0x0068ffa0 _$E413
// FUNCTION: STBC 0x0068ffb0 _$E418
// FUNCTION: STBC 0x0068ffc0 _$E417
// FUNCTION: STBC 0x0068ffd0 _$E422
// FUNCTION: STBC 0x0068ffe0 _$E421
// FUNCTION: STBC 0x0068fff0 _$E431
// FUNCTION: STBC 0x00690000 _$E430
// FUNCTION: STBC 0x00690010 _$E436
// FUNCTION: STBC 0x00690020 _$E435
// FUNCTION: STBC 0x00690030 _$E440
// FUNCTION: STBC 0x00690040 _$E439
// FUNCTION: STBC 0x00690050 _$E445
// FUNCTION: STBC 0x00690060 _$E444
// FUNCTION: STBC 0x00690070 _$E450
// FUNCTION: STBC 0x00690080 _$E449
// FUNCTION: STBC 0x00690090 _$E520
// FUNCTION: STBC 0x006900a0 _$E519
// FUNCTION: STBC 0x006900b0 _$E525
// FUNCTION: STBC 0x006900c0 _$E524
// FUNCTION: STBC 0x006900d0 _$E529
// FUNCTION: STBC 0x006900e0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0068fba0 _$E552
// FUNCTION: STBC 0x0068fbc0 _$E551

/*
================
SensorProperty::Cast

The property as a SensorProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0068f360 ?Cast@SensorProperty@@SAPAV1@PAVTGModelProperty@@@Z
SensorProperty *SensorProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_SENSOR_PROPERTY ) ) {
		return (SensorProperty *)property;
	}
	return NULL;
}

/*
================
SensorProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0068f390
SensorProperty *SensorProperty::Create( char *name ) {
	SensorProperty *property = new SensorProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
SensorProperty::SensorProperty
================
*/
// FUNCTION: STBC 0x0068f3e0
SensorProperty::SensorProperty( long id ) : PoweredSubsystemProperty( id ) {
	baseSensorRange = 1000.0f;
	maxProbes = 10;
}

/*
================
SensorProperty::~SensorProperty
================
*/
// FUNCTION: STBC 0x0068f5c0
SensorProperty::~SensorProperty( void ) {
}

/*
================
SensorProperty::Copy
================
*/
// FUNCTION: STBC 0x0068f5d0
bool SensorProperty::Copy( TGModelProperty *property ) {
	SensorProperty *sensor = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetBaseSensorRange( sensor->GetBaseSensorRange() );
		SetMaxProbes( sensor->GetMaxProbes() );
	}
	return copied;
}

/*
================
SensorProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x0068f610
void SensorProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	PoweredSubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
SensorProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0068f630
void SensorProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetBaseSensorRange(%f)\n", variableName, GetBaseSensorRange() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxProbes(%d)\n", variableName, GetMaxProbes() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
SensorProperty::Serialize
================
*/
// FUNCTION: STBC 0x0068f6a0
bool SensorProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( baseSensorRange );
	stream->WriteInt( maxProbes );
	return true;
}

/*
================
SensorProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0068f6e0
bool SensorProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	baseSensorRange = stream->ReadFloat();
	maxProbes = stream->ReadInt();
	return true;
}
