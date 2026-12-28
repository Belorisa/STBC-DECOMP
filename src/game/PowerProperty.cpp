/*
===============================================================================

	PowerProperty.cpp

===============================================================================
*/

#include <iostream>

#include "PowerProperty.h"
#include "TGStream.h"

#include <stdio.h>
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068a8c0 _$E32
// FUNCTION: STBC 0x0068a8d0 _$E29
// FUNCTION: STBC 0x0068a8e0 _$E31
// FUNCTION: STBC 0x0068a8f0 _$E30
// FUNCTION: STBC 0x0068a900 _$E38
// FUNCTION: STBC 0x0068a910 _$E35
// FUNCTION: STBC 0x0068a920 _$E37
// FUNCTION: STBC 0x0068a930 _$E36
// FUNCTION: STBC 0x0068ad00 _$E449
// FUNCTION: STBC 0x0068ad20 _$E448

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068a940 _$E88
// FUNCTION: STBC 0x0068a950 _$E87
// FUNCTION: STBC 0x0068a960 _$E92
// FUNCTION: STBC 0x0068a970 _$E91
// FUNCTION: STBC 0x0068a980 _$E96
// FUNCTION: STBC 0x0068a990 _$E95
// FUNCTION: STBC 0x0068a9a0 _$E100
// FUNCTION: STBC 0x0068a9b0 _$E99
// FUNCTION: STBC 0x0068a9c0 _$E104
// FUNCTION: STBC 0x0068a9d0 _$E103
// FUNCTION: STBC 0x0068a9e0 _$E108
// FUNCTION: STBC 0x0068a9f0 _$E107
// FUNCTION: STBC 0x0068aa00 _$E125
// FUNCTION: STBC 0x0068aa10 _$E124
// FUNCTION: STBC 0x0068aa20 _$E132
// FUNCTION: STBC 0x0068aa30 _$E131
// FUNCTION: STBC 0x0068aa40 _$E145
// FUNCTION: STBC 0x0068aa50 _$E144
// FUNCTION: STBC 0x0068aa60 _$E150
// FUNCTION: STBC 0x0068aa70 _$E149
// FUNCTION: STBC 0x0068aa80 _$E157
// FUNCTION: STBC 0x0068aa90 _$E156
// FUNCTION: STBC 0x0068aaa0 _$E161
// FUNCTION: STBC 0x0068aab0 _$E160
// FUNCTION: STBC 0x0068aac0 _$E165
// FUNCTION: STBC 0x0068aad0 _$E164
// FUNCTION: STBC 0x0068aae0 _$E172
// FUNCTION: STBC 0x0068aaf0 _$E171
// FUNCTION: STBC 0x0068ab00 _$E182
// FUNCTION: STBC 0x0068ab10 _$E181
// FUNCTION: STBC 0x0068ab20 _$E186
// FUNCTION: STBC 0x0068ab30 _$E185
// FUNCTION: STBC 0x0068ab40 _$E191
// FUNCTION: STBC 0x0068ab50 _$E190
// FUNCTION: STBC 0x0068ab60 _$E200
// FUNCTION: STBC 0x0068ab70 _$E199
// FUNCTION: STBC 0x0068ab80 _$E204
// FUNCTION: STBC 0x0068ab90 _$E203
// FUNCTION: STBC 0x0068aba0 _$E208
// FUNCTION: STBC 0x0068abb0 _$E207
// FUNCTION: STBC 0x0068abc0 _$E215
// FUNCTION: STBC 0x0068abd0 _$E214
// FUNCTION: STBC 0x0068abe0 _$E219
// FUNCTION: STBC 0x0068abf0 _$E218
// FUNCTION: STBC 0x0068ac00 _$E225
// FUNCTION: STBC 0x0068ac10 _$E224
// FUNCTION: STBC 0x0068ac20 _$E229
// FUNCTION: STBC 0x0068ac30 _$E228
// FUNCTION: STBC 0x0068ac40 _$E233
// FUNCTION: STBC 0x0068ac50 _$E232
// FUNCTION: STBC 0x0068ac60 _$E237
// FUNCTION: STBC 0x0068ac70 _$E236
// FUNCTION: STBC 0x0068ac80 _$E241
// FUNCTION: STBC 0x0068ac90 _$E240
// FUNCTION: STBC 0x0068aca0 _$E245
// FUNCTION: STBC 0x0068acb0 _$E244
// FUNCTION: STBC 0x0068acc0 _$E249
// FUNCTION: STBC 0x0068acd0 _$E248
// FUNCTION: STBC 0x0068ace0 _$E253
// FUNCTION: STBC 0x0068acf0 _$E252
// FUNCTION: STBC 0x0068ad30 _$E257
// FUNCTION: STBC 0x0068ad40 _$E256
// FUNCTION: STBC 0x0068ad50 _$E261
// FUNCTION: STBC 0x0068ad60 _$E260
// FUNCTION: STBC 0x0068ad70 _$E265
// FUNCTION: STBC 0x0068ad80 _$E264
// FUNCTION: STBC 0x0068ad90 _$E270
// FUNCTION: STBC 0x0068ada0 _$E269
// FUNCTION: STBC 0x0068adb0 _$E274
// FUNCTION: STBC 0x0068adc0 _$E273
// FUNCTION: STBC 0x0068add0 _$E279
// FUNCTION: STBC 0x0068ade0 _$E278
// FUNCTION: STBC 0x0068adf0 _$E283
// FUNCTION: STBC 0x0068ae00 _$E282
// FUNCTION: STBC 0x0068ae10 _$E287
// FUNCTION: STBC 0x0068ae20 _$E286
// FUNCTION: STBC 0x0068ae30 _$E291
// FUNCTION: STBC 0x0068ae40 _$E290
// FUNCTION: STBC 0x0068ae50 _$E295
// FUNCTION: STBC 0x0068ae60 _$E294
// FUNCTION: STBC 0x0068ae70 _$E300
// FUNCTION: STBC 0x0068ae80 _$E299
// FUNCTION: STBC 0x0068ae90 _$E304
// FUNCTION: STBC 0x0068aea0 _$E303
// FUNCTION: STBC 0x0068aeb0 _$E308
// FUNCTION: STBC 0x0068aec0 _$E307
// FUNCTION: STBC 0x0068aed0 _$E312
// FUNCTION: STBC 0x0068aee0 _$E311
// FUNCTION: STBC 0x0068aef0 _$E318
// FUNCTION: STBC 0x0068af00 _$E317
// FUNCTION: STBC 0x0068af10 _$E323
// FUNCTION: STBC 0x0068af20 _$E322
// FUNCTION: STBC 0x0068af30 _$E328
// FUNCTION: STBC 0x0068af40 _$E327
// FUNCTION: STBC 0x0068af50 _$E332
// FUNCTION: STBC 0x0068af60 _$E331
// FUNCTION: STBC 0x0068af70 _$E337
// FUNCTION: STBC 0x0068af80 _$E336
// FUNCTION: STBC 0x0068af90 _$E341
// FUNCTION: STBC 0x0068afa0 _$E340
// FUNCTION: STBC 0x0068afb0 _$E345
// FUNCTION: STBC 0x0068afc0 _$E344
// FUNCTION: STBC 0x0068afd0 _$E350
// FUNCTION: STBC 0x0068afe0 _$E349
// FUNCTION: STBC 0x0068aff0 _$E354
// FUNCTION: STBC 0x0068b000 _$E353
// FUNCTION: STBC 0x0068b010 _$E359
// FUNCTION: STBC 0x0068b020 _$E358
// FUNCTION: STBC 0x0068b030 _$E363
// FUNCTION: STBC 0x0068b040 _$E362
// FUNCTION: STBC 0x0068b050 _$E367
// FUNCTION: STBC 0x0068b060 _$E366
// FUNCTION: STBC 0x0068b070 _$E372
// FUNCTION: STBC 0x0068b080 _$E371
// FUNCTION: STBC 0x0068b090 _$E377
// FUNCTION: STBC 0x0068b0a0 _$E376
// FUNCTION: STBC 0x0068b0b0 _$E381
// FUNCTION: STBC 0x0068b0c0 _$E380
// FUNCTION: STBC 0x0068b0d0 _$E385
// FUNCTION: STBC 0x0068b0e0 _$E384
// FUNCTION: STBC 0x0068b0f0 _$E389
// FUNCTION: STBC 0x0068b100 _$E388
// FUNCTION: STBC 0x0068b110 _$E393
// FUNCTION: STBC 0x0068b120 _$E392
// FUNCTION: STBC 0x0068b130 _$E397
// FUNCTION: STBC 0x0068b140 _$E396
// FUNCTION: STBC 0x0068b150 _$E401
// FUNCTION: STBC 0x0068b160 _$E400
// FUNCTION: STBC 0x0068b170 _$E405
// FUNCTION: STBC 0x0068b180 _$E404
// FUNCTION: STBC 0x0068b190 _$E409
// FUNCTION: STBC 0x0068b1a0 _$E408
// FUNCTION: STBC 0x0068b1b0 _$E414
// FUNCTION: STBC 0x0068b1c0 _$E413
// FUNCTION: STBC 0x0068b1d0 _$E418
// FUNCTION: STBC 0x0068b1e0 _$E417
// FUNCTION: STBC 0x0068b1f0 _$E423
// FUNCTION: STBC 0x0068b200 _$E422
// FUNCTION: STBC 0x0068b210 _$E428
// FUNCTION: STBC 0x0068b220 _$E427
// FUNCTION: STBC 0x0068b230 _$E432
// FUNCTION: STBC 0x0068b240 _$E431
// FUNCTION: STBC 0x0068b250 _$E437
// FUNCTION: STBC 0x0068b260 _$E436
// FUNCTION: STBC 0x0068b270 _$E441
// FUNCTION: STBC 0x0068b280 _$E440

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
PowerProperty::WriteScript

Writes "<variable> = App.PowerProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x0068b3d0
void PowerProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.PowerProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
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
