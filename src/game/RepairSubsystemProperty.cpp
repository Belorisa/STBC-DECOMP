/*
===============================================================================

	RepairSubsystemProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "RepairSubsystemProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068e990 _$E36
// FUNCTION: STBC 0x0068e9a0 _$E33
// FUNCTION: STBC 0x0068e9b0 _$E35
// FUNCTION: STBC 0x0068e9c0 _$E34
// FUNCTION: STBC 0x0068e9d0 _$E42
// FUNCTION: STBC 0x0068e9e0 _$E39
// FUNCTION: STBC 0x0068e9f0 _$E41
// FUNCTION: STBC 0x0068ea00 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068ea10 _$E87
// FUNCTION: STBC 0x0068ea20 _$E86
// FUNCTION: STBC 0x0068ea30 _$E91
// FUNCTION: STBC 0x0068ea40 _$E90
// FUNCTION: STBC 0x0068ea50 _$E111
// FUNCTION: STBC 0x0068ea60 _$E110
// FUNCTION: STBC 0x0068ea70 _$E115
// FUNCTION: STBC 0x0068ea80 _$E114
// FUNCTION: STBC 0x0068ea90 _$E119
// FUNCTION: STBC 0x0068eaa0 _$E118
// FUNCTION: STBC 0x0068eab0 _$E123
// FUNCTION: STBC 0x0068eac0 _$E122
// FUNCTION: STBC 0x0068ead0 _$E129
// FUNCTION: STBC 0x0068eae0 _$E128
// FUNCTION: STBC 0x0068eaf0 _$E140
// FUNCTION: STBC 0x0068eb00 _$E139
// FUNCTION: STBC 0x0068eb10 _$E154
// FUNCTION: STBC 0x0068eb20 _$E153
// FUNCTION: STBC 0x0068eb30 _$E159
// FUNCTION: STBC 0x0068eb40 _$E158
// FUNCTION: STBC 0x0068eb50 _$E168
// FUNCTION: STBC 0x0068eb60 _$E167
// FUNCTION: STBC 0x0068eb70 _$E172
// FUNCTION: STBC 0x0068eb80 _$E171
// FUNCTION: STBC 0x0068eb90 _$E179
// FUNCTION: STBC 0x0068eba0 _$E178
// FUNCTION: STBC 0x0068ebb0 _$E186
// FUNCTION: STBC 0x0068ebc0 _$E185
// FUNCTION: STBC 0x0068ebd0 _$E196
// FUNCTION: STBC 0x0068ebe0 _$E195
// FUNCTION: STBC 0x0068ebf0 _$E200
// FUNCTION: STBC 0x0068ec00 _$E199
// FUNCTION: STBC 0x0068ec10 _$E205
// FUNCTION: STBC 0x0068ec20 _$E204
// FUNCTION: STBC 0x0068ec30 _$E210
// FUNCTION: STBC 0x0068ec40 _$E209
// FUNCTION: STBC 0x0068ec50 _$E219
// FUNCTION: STBC 0x0068ec60 _$E218
// FUNCTION: STBC 0x0068ec70 _$E223
// FUNCTION: STBC 0x0068ec80 _$E222
// FUNCTION: STBC 0x0068ec90 _$E230
// FUNCTION: STBC 0x0068eca0 _$E229
// FUNCTION: STBC 0x0068ecb0 _$E234
// FUNCTION: STBC 0x0068ecc0 _$E233
// FUNCTION: STBC 0x0068ecd0 _$E240
// FUNCTION: STBC 0x0068ece0 _$E239
// FUNCTION: STBC 0x0068ecf0 _$E244
// FUNCTION: STBC 0x0068ed00 _$E243
// FUNCTION: STBC 0x0068ed10 _$E248
// FUNCTION: STBC 0x0068ed20 _$E247
// FUNCTION: STBC 0x0068ed30 _$E252
// FUNCTION: STBC 0x0068ed40 _$E251
// FUNCTION: STBC 0x0068ed50 _$E256
// FUNCTION: STBC 0x0068ed60 _$E255
// FUNCTION: STBC 0x0068ed70 _$E260
// FUNCTION: STBC 0x0068ed80 _$E259
// FUNCTION: STBC 0x0068ed90 _$E264
// FUNCTION: STBC 0x0068eda0 _$E263
// FUNCTION: STBC 0x0068edb0 _$E268
// FUNCTION: STBC 0x0068edc0 _$E267
// FUNCTION: STBC 0x0068edd0 _$E272
// FUNCTION: STBC 0x0068ede0 _$E271
// FUNCTION: STBC 0x0068edf0 _$E276
// FUNCTION: STBC 0x0068ee00 _$E275
// FUNCTION: STBC 0x0068ee40 _$E281
// FUNCTION: STBC 0x0068ee50 _$E280
// FUNCTION: STBC 0x0068ee60 _$E286
// FUNCTION: STBC 0x0068ee70 _$E285
// FUNCTION: STBC 0x0068ee80 _$E290
// FUNCTION: STBC 0x0068ee90 _$E289
// FUNCTION: STBC 0x0068eea0 _$E295
// FUNCTION: STBC 0x0068eeb0 _$E294
// FUNCTION: STBC 0x0068eec0 _$E299
// FUNCTION: STBC 0x0068eed0 _$E298
// FUNCTION: STBC 0x0068eee0 _$E303
// FUNCTION: STBC 0x0068eef0 _$E302
// FUNCTION: STBC 0x0068ef00 _$E307
// FUNCTION: STBC 0x0068ef10 _$E306
// FUNCTION: STBC 0x0068ef20 _$E311
// FUNCTION: STBC 0x0068ef30 _$E310
// FUNCTION: STBC 0x0068ef40 _$E316
// FUNCTION: STBC 0x0068ef50 _$E315
// FUNCTION: STBC 0x0068ef60 _$E320
// FUNCTION: STBC 0x0068ef70 _$E319
// FUNCTION: STBC 0x0068ef80 _$E324
// FUNCTION: STBC 0x0068ef90 _$E323
// FUNCTION: STBC 0x0068efa0 _$E328
// FUNCTION: STBC 0x0068efb0 _$E327
// FUNCTION: STBC 0x0068efc0 _$E334
// FUNCTION: STBC 0x0068efd0 _$E333
// FUNCTION: STBC 0x0068efe0 _$E339
// FUNCTION: STBC 0x0068eff0 _$E338
// FUNCTION: STBC 0x0068f000 _$E344
// FUNCTION: STBC 0x0068f010 _$E343
// FUNCTION: STBC 0x0068f020 _$E348
// FUNCTION: STBC 0x0068f030 _$E347
// FUNCTION: STBC 0x0068f040 _$E353
// FUNCTION: STBC 0x0068f050 _$E352
// FUNCTION: STBC 0x0068f060 _$E357
// FUNCTION: STBC 0x0068f070 _$E356
// FUNCTION: STBC 0x0068f080 _$E361
// FUNCTION: STBC 0x0068f090 _$E360
// FUNCTION: STBC 0x0068f0a0 _$E366
// FUNCTION: STBC 0x0068f0b0 _$E365
// FUNCTION: STBC 0x0068f0c0 _$E370
// FUNCTION: STBC 0x0068f0d0 _$E369
// FUNCTION: STBC 0x0068f0e0 _$E375
// FUNCTION: STBC 0x0068f0f0 _$E374
// FUNCTION: STBC 0x0068f100 _$E379
// FUNCTION: STBC 0x0068f110 _$E378
// FUNCTION: STBC 0x0068f120 _$E383
// FUNCTION: STBC 0x0068f130 _$E382
// FUNCTION: STBC 0x0068f140 _$E388
// FUNCTION: STBC 0x0068f150 _$E387
// FUNCTION: STBC 0x0068f160 _$E393
// FUNCTION: STBC 0x0068f170 _$E392
// FUNCTION: STBC 0x0068f180 _$E397
// FUNCTION: STBC 0x0068f190 _$E396
// FUNCTION: STBC 0x0068f1a0 _$E401
// FUNCTION: STBC 0x0068f1b0 _$E400
// FUNCTION: STBC 0x0068f1c0 _$E406
// FUNCTION: STBC 0x0068f1d0 _$E405
// FUNCTION: STBC 0x0068f1e0 _$E410
// FUNCTION: STBC 0x0068f1f0 _$E409
// FUNCTION: STBC 0x0068f200 _$E414
// FUNCTION: STBC 0x0068f210 _$E413
// FUNCTION: STBC 0x0068f220 _$E418
// FUNCTION: STBC 0x0068f230 _$E417
// FUNCTION: STBC 0x0068f240 _$E422
// FUNCTION: STBC 0x0068f250 _$E421
// FUNCTION: STBC 0x0068f260 _$E431
// FUNCTION: STBC 0x0068f270 _$E430
// FUNCTION: STBC 0x0068f280 _$E436
// FUNCTION: STBC 0x0068f290 _$E435
// FUNCTION: STBC 0x0068f2a0 _$E440
// FUNCTION: STBC 0x0068f2b0 _$E439
// FUNCTION: STBC 0x0068f2c0 _$E445
// FUNCTION: STBC 0x0068f2d0 _$E444
// FUNCTION: STBC 0x0068f2e0 _$E450
// FUNCTION: STBC 0x0068f2f0 _$E449
// FUNCTION: STBC 0x0068f300 _$E520
// FUNCTION: STBC 0x0068f310 _$E519
// FUNCTION: STBC 0x0068f320 _$E525
// FUNCTION: STBC 0x0068f330 _$E524
// FUNCTION: STBC 0x0068f340 _$E529
// FUNCTION: STBC 0x0068f350 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0068ee10 _$E552
// FUNCTION: STBC 0x0068ee30 _$E551

/*
================
RepairSubsystemProperty::Cast

The property as a RepairSubsystemProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0068e5d0 ?Cast@RepairSubsystemProperty@@SAPAV1@PAVTGModelProperty@@@Z
RepairSubsystemProperty *RepairSubsystemProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_REPAIR_SUBSYSTEM_PROPERTY ) ) {
		return (RepairSubsystemProperty *)property;
	}
	return NULL;
}

/*
================
RepairSubsystemProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0068e600
RepairSubsystemProperty *RepairSubsystemProperty::Create( char *name ) {
	RepairSubsystemProperty *property = new RepairSubsystemProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
RepairSubsystemProperty::RepairSubsystemProperty
================
*/
// FUNCTION: STBC 0x0068e650
RepairSubsystemProperty::RepairSubsystemProperty( long id ) : PoweredSubsystemProperty( id ) {
	maxRepairPoints = 0.0f;
	numRepairTeams = 1;
}

/*
================
RepairSubsystemProperty::~RepairSubsystemProperty
================
*/
// FUNCTION: STBC 0x0068e830
RepairSubsystemProperty::~RepairSubsystemProperty( void ) {
}

/*
================
RepairSubsystemProperty::Copy
================
*/
// FUNCTION: STBC 0x0068e840
bool RepairSubsystemProperty::Copy( TGModelProperty *property ) {
	RepairSubsystemProperty *repairSubsystem = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetMaxRepairPoints( repairSubsystem->GetMaxRepairPoints() );
		SetNumRepairTeams( repairSubsystem->GetNumRepairTeams() );
	}
	return copied;
}

/*
================
RepairSubsystemProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x0068e880
void RepairSubsystemProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	PoweredSubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
RepairSubsystemProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0068e8a0
void RepairSubsystemProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetMaxRepairPoints(%f)\n", variableName, GetMaxRepairPoints() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetNumRepairTeams(%d)\n", variableName, GetNumRepairTeams() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
RepairSubsystemProperty::Serialize
================
*/
// FUNCTION: STBC 0x0068e910
bool RepairSubsystemProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( maxRepairPoints );
	stream->WriteLong( numRepairTeams );
	return true;
}

/*
================
RepairSubsystemProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0068e950
bool RepairSubsystemProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	maxRepairPoints = stream->ReadFloat();
	numRepairTeams = stream->ReadLong();
	return true;
}
