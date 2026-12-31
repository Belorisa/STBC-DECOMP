/*
===============================================================================

	PowerProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "PowerProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068b720 _$E36
// FUNCTION: STBC 0x0068b730 _$E33
// FUNCTION: STBC 0x0068b740 _$E35
// FUNCTION: STBC 0x0068b750 _$E34
// FUNCTION: STBC 0x0068b760 _$E42
// FUNCTION: STBC 0x0068b770 _$E39
// FUNCTION: STBC 0x0068b780 _$E41
// FUNCTION: STBC 0x0068b790 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068b7a0 _$E87
// FUNCTION: STBC 0x0068b7b0 _$E86
// FUNCTION: STBC 0x0068b7c0 _$E91
// FUNCTION: STBC 0x0068b7d0 _$E90
// FUNCTION: STBC 0x0068b7e0 _$E111
// FUNCTION: STBC 0x0068b7f0 _$E110
// FUNCTION: STBC 0x0068b800 _$E115
// FUNCTION: STBC 0x0068b810 _$E114
// FUNCTION: STBC 0x0068b820 _$E119
// FUNCTION: STBC 0x0068b830 _$E118
// FUNCTION: STBC 0x0068b840 _$E123
// FUNCTION: STBC 0x0068b850 _$E122
// FUNCTION: STBC 0x0068b860 _$E129
// FUNCTION: STBC 0x0068b870 _$E128
// FUNCTION: STBC 0x0068b880 _$E140
// FUNCTION: STBC 0x0068b890 _$E139
// FUNCTION: STBC 0x0068b8a0 _$E154
// FUNCTION: STBC 0x0068b8b0 _$E153
// FUNCTION: STBC 0x0068b8c0 _$E159
// FUNCTION: STBC 0x0068b8d0 _$E158
// FUNCTION: STBC 0x0068b8e0 _$E168
// FUNCTION: STBC 0x0068b8f0 _$E167
// FUNCTION: STBC 0x0068b900 _$E172
// FUNCTION: STBC 0x0068b910 _$E171
// FUNCTION: STBC 0x0068b920 _$E179
// FUNCTION: STBC 0x0068b930 _$E178
// FUNCTION: STBC 0x0068b940 _$E186
// FUNCTION: STBC 0x0068b950 _$E185
// FUNCTION: STBC 0x0068b960 _$E196
// FUNCTION: STBC 0x0068b970 _$E195
// FUNCTION: STBC 0x0068b980 _$E200
// FUNCTION: STBC 0x0068b990 _$E199
// FUNCTION: STBC 0x0068b9a0 _$E205
// FUNCTION: STBC 0x0068b9b0 _$E204
// FUNCTION: STBC 0x0068b9c0 _$E210
// FUNCTION: STBC 0x0068b9d0 _$E209
// FUNCTION: STBC 0x0068b9e0 _$E219
// FUNCTION: STBC 0x0068b9f0 _$E218
// FUNCTION: STBC 0x0068ba00 _$E223
// FUNCTION: STBC 0x0068ba10 _$E222
// FUNCTION: STBC 0x0068ba20 _$E230
// FUNCTION: STBC 0x0068ba30 _$E229
// FUNCTION: STBC 0x0068ba40 _$E234
// FUNCTION: STBC 0x0068ba50 _$E233
// FUNCTION: STBC 0x0068ba60 _$E240
// FUNCTION: STBC 0x0068ba70 _$E239
// FUNCTION: STBC 0x0068ba80 _$E244
// FUNCTION: STBC 0x0068ba90 _$E243
// FUNCTION: STBC 0x0068baa0 _$E248
// FUNCTION: STBC 0x0068bab0 _$E247
// FUNCTION: STBC 0x0068bac0 _$E252
// FUNCTION: STBC 0x0068bad0 _$E251
// FUNCTION: STBC 0x0068bae0 _$E256
// FUNCTION: STBC 0x0068baf0 _$E255
// FUNCTION: STBC 0x0068bb00 _$E260
// FUNCTION: STBC 0x0068bb10 _$E259
// FUNCTION: STBC 0x0068bb20 _$E264
// FUNCTION: STBC 0x0068bb30 _$E263
// FUNCTION: STBC 0x0068bb40 _$E268
// FUNCTION: STBC 0x0068bb50 _$E267
// FUNCTION: STBC 0x0068bb60 _$E272
// FUNCTION: STBC 0x0068bb70 _$E271
// FUNCTION: STBC 0x0068bb80 _$E276
// FUNCTION: STBC 0x0068bb90 _$E275
// FUNCTION: STBC 0x0068bbd0 _$E281
// FUNCTION: STBC 0x0068bbe0 _$E280
// FUNCTION: STBC 0x0068bbf0 _$E286
// FUNCTION: STBC 0x0068bc00 _$E285
// FUNCTION: STBC 0x0068bc10 _$E290
// FUNCTION: STBC 0x0068bc20 _$E289
// FUNCTION: STBC 0x0068bc30 _$E295
// FUNCTION: STBC 0x0068bc40 _$E294
// FUNCTION: STBC 0x0068bc50 _$E299
// FUNCTION: STBC 0x0068bc60 _$E298
// FUNCTION: STBC 0x0068bc70 _$E303
// FUNCTION: STBC 0x0068bc80 _$E302
// FUNCTION: STBC 0x0068bc90 _$E307
// FUNCTION: STBC 0x0068bca0 _$E306
// FUNCTION: STBC 0x0068bcb0 _$E311
// FUNCTION: STBC 0x0068bcc0 _$E310
// FUNCTION: STBC 0x0068bcd0 _$E316
// FUNCTION: STBC 0x0068bce0 _$E315
// FUNCTION: STBC 0x0068bcf0 _$E320
// FUNCTION: STBC 0x0068bd00 _$E319
// FUNCTION: STBC 0x0068bd10 _$E324
// FUNCTION: STBC 0x0068bd20 _$E323
// FUNCTION: STBC 0x0068bd30 _$E328
// FUNCTION: STBC 0x0068bd40 _$E327
// FUNCTION: STBC 0x0068bd50 _$E334
// FUNCTION: STBC 0x0068bd60 _$E333
// FUNCTION: STBC 0x0068bd70 _$E339
// FUNCTION: STBC 0x0068bd80 _$E338
// FUNCTION: STBC 0x0068bd90 _$E344
// FUNCTION: STBC 0x0068bda0 _$E343
// FUNCTION: STBC 0x0068bdb0 _$E348
// FUNCTION: STBC 0x0068bdc0 _$E347
// FUNCTION: STBC 0x0068bdd0 _$E353
// FUNCTION: STBC 0x0068bde0 _$E352
// FUNCTION: STBC 0x0068bdf0 _$E357
// FUNCTION: STBC 0x0068be00 _$E356
// FUNCTION: STBC 0x0068be10 _$E361
// FUNCTION: STBC 0x0068be20 _$E360
// FUNCTION: STBC 0x0068be30 _$E366
// FUNCTION: STBC 0x0068be40 _$E365
// FUNCTION: STBC 0x0068be50 _$E370
// FUNCTION: STBC 0x0068be60 _$E369
// FUNCTION: STBC 0x0068be70 _$E375
// FUNCTION: STBC 0x0068be80 _$E374
// FUNCTION: STBC 0x0068be90 _$E379
// FUNCTION: STBC 0x0068bea0 _$E378
// FUNCTION: STBC 0x0068beb0 _$E383
// FUNCTION: STBC 0x0068bec0 _$E382
// FUNCTION: STBC 0x0068bed0 _$E388
// FUNCTION: STBC 0x0068bee0 _$E387
// FUNCTION: STBC 0x0068bef0 _$E393
// FUNCTION: STBC 0x0068bf00 _$E392
// FUNCTION: STBC 0x0068bf10 _$E397
// FUNCTION: STBC 0x0068bf20 _$E396
// FUNCTION: STBC 0x0068bf30 _$E401
// FUNCTION: STBC 0x0068bf40 _$E400
// FUNCTION: STBC 0x0068bf50 _$E406
// FUNCTION: STBC 0x0068bf60 _$E405
// FUNCTION: STBC 0x0068bf70 _$E410
// FUNCTION: STBC 0x0068bf80 _$E409
// FUNCTION: STBC 0x0068bf90 _$E414
// FUNCTION: STBC 0x0068bfa0 _$E413
// FUNCTION: STBC 0x0068bfb0 _$E418
// FUNCTION: STBC 0x0068bfc0 _$E417
// FUNCTION: STBC 0x0068bfd0 _$E422
// FUNCTION: STBC 0x0068bfe0 _$E421
// FUNCTION: STBC 0x0068bff0 _$E431
// FUNCTION: STBC 0x0068c000 _$E430
// FUNCTION: STBC 0x0068c010 _$E436
// FUNCTION: STBC 0x0068c020 _$E435
// FUNCTION: STBC 0x0068c030 _$E440
// FUNCTION: STBC 0x0068c040 _$E439
// FUNCTION: STBC 0x0068c050 _$E445
// FUNCTION: STBC 0x0068c060 _$E444
// FUNCTION: STBC 0x0068c070 _$E450
// FUNCTION: STBC 0x0068c080 _$E449
// FUNCTION: STBC 0x0068c090 _$E520
// FUNCTION: STBC 0x0068c0a0 _$E519
// FUNCTION: STBC 0x0068c0b0 _$E525
// FUNCTION: STBC 0x0068c0c0 _$E524
// FUNCTION: STBC 0x0068c0d0 _$E529
// FUNCTION: STBC 0x0068c0e0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0068bba0 _$E552
// FUNCTION: STBC 0x0068bbc0 _$E551

/*
================
PowerProperty::Cast

The property as a PowerProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0068b290 ?Cast@PowerProperty@@SAPAV1@PAVTGModelProperty@@@Z
PowerProperty *PowerProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_POWER_PROPERTY ) ) {
		return (PowerProperty *)property;
	}
	return NULL;
}

/*
================
PowerProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0068b2c0
PowerProperty *PowerProperty::Create( char *name ) {
	PowerProperty *property = new PowerProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
PowerProperty::PowerProperty
================
*/
// FUNCTION: STBC 0x0068b310
PowerProperty::PowerProperty( long id ) : SubsystemProperty( id ) {
	mainBatteryLimit = 70000.0f;
	backupBatteryLimit = 10000.0f;
	mainConduitCapacity = 400.0f;
	backupConduitCapacity = 200.0f;
	powerOutput = 100.0f;
}

/*
================
PowerProperty::~PowerProperty
================
*/
// FUNCTION: STBC 0x0068b500
PowerProperty::~PowerProperty( void ) {
}

/*
================
PowerProperty::Copy
================
*/
// FUNCTION: STBC 0x0068b510
bool PowerProperty::Copy( TGModelProperty *property ) {
	PowerProperty *power = Cast( property );
	bool copied = SubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetMainBatteryLimit( power->GetMainBatteryLimit() );
		SetBackupBatteryLimit( power->GetBackupBatteryLimit() );
		SetMainConduitCapacity( power->GetMainConduitCapacity() );
		SetBackupConduitCapacity( power->GetBackupConduitCapacity() );
		SetPowerOutput( power->GetPowerOutput() );
	}
	return copied;
}

/*
================
PowerProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x0068b560
void PowerProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	SubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
PowerProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0068b580
void PowerProperty::WriteInit( TGStream *stream, char *variableName ) {
	SubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetMainBatteryLimit(%f)\n", variableName, GetMainBatteryLimit() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetBackupBatteryLimit(%f)\n", variableName, GetBackupBatteryLimit() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMainConduitCapacity(%f)\n", variableName, GetMainConduitCapacity() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetBackupConduitCapacity(%f)\n", variableName, GetBackupConduitCapacity() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPowerOutput(%f)\n", variableName, GetPowerOutput() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
PowerProperty::Serialize
================
*/
// FUNCTION: STBC 0x0068b670
bool PowerProperty::Serialize( TGStream *stream ) {
	if ( !SubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( mainBatteryLimit );
	stream->WriteFloat( backupBatteryLimit );
	stream->WriteFloat( mainConduitCapacity );
	stream->WriteFloat( backupConduitCapacity );
	stream->WriteFloat( powerOutput );
	return true;
}

/*
================
PowerProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0068b6d0
bool PowerProperty::UnSerialize( TGStream *stream ) {
	if ( !SubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	mainBatteryLimit = stream->ReadFloat();
	backupBatteryLimit = stream->ReadFloat();
	mainConduitCapacity = stream->ReadFloat();
	backupConduitCapacity = stream->ReadFloat();
	powerOutput = stream->ReadFloat();
	return true;
}
