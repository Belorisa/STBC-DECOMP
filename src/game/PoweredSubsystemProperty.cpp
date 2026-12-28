/*
===============================================================================

	PoweredSubsystemProperty.cpp

===============================================================================
*/

#include <iostream>

#include "PoweredSubsystemProperty.h"
#include "TGStream.h"

#include <stdio.h>
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00689bb0 _$E32
// FUNCTION: STBC 0x00689bc0 _$E29
// FUNCTION: STBC 0x00689bd0 _$E31
// FUNCTION: STBC 0x00689be0 _$E30
// FUNCTION: STBC 0x00689bf0 _$E38
// FUNCTION: STBC 0x00689c00 _$E35
// FUNCTION: STBC 0x00689c10 _$E37
// FUNCTION: STBC 0x00689c20 _$E36
// FUNCTION: STBC 0x0068a050 _$E449
// FUNCTION: STBC 0x0068a070 _$E448

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00689c30 _$E88
// FUNCTION: STBC 0x00689c40 _$E87
// FUNCTION: STBC 0x00689c50 _$E92
// FUNCTION: STBC 0x00689c60 _$E91
// FUNCTION: STBC 0x00689c70 _$E96
// FUNCTION: STBC 0x00689c80 _$E95
// FUNCTION: STBC 0x00689c90 _$E100
// FUNCTION: STBC 0x00689ca0 _$E99
// FUNCTION: STBC 0x00689cb0 _$E104
// FUNCTION: STBC 0x00689cc0 _$E103
// FUNCTION: STBC 0x00689cd0 _$E108
// FUNCTION: STBC 0x00689ce0 _$E107
// FUNCTION: STBC 0x00689cf0 _$E125
// FUNCTION: STBC 0x00689d00 _$E124
// FUNCTION: STBC 0x00689d10 _$E132
// FUNCTION: STBC 0x00689d20 _$E131
// FUNCTION: STBC 0x00689d30 _$E145
// FUNCTION: STBC 0x00689d40 _$E144
// FUNCTION: STBC 0x00689d50 _$E150
// FUNCTION: STBC 0x00689d60 _$E149
// FUNCTION: STBC 0x00689d70 _$E157
// FUNCTION: STBC 0x00689d80 _$E156
// FUNCTION: STBC 0x00689d90 _$E161
// FUNCTION: STBC 0x00689da0 _$E160
// FUNCTION: STBC 0x00689db0 _$E165
// FUNCTION: STBC 0x00689dc0 _$E164
// FUNCTION: STBC 0x00689dd0 _$E172
// FUNCTION: STBC 0x00689de0 _$E171
// FUNCTION: STBC 0x00689df0 _$E182
// FUNCTION: STBC 0x00689e00 _$E181
// FUNCTION: STBC 0x00689e10 _$E186
// FUNCTION: STBC 0x00689e20 _$E185
// FUNCTION: STBC 0x00689e30 _$E191
// FUNCTION: STBC 0x00689e40 _$E190
// FUNCTION: STBC 0x00689e50 _$E200
// FUNCTION: STBC 0x00689e60 _$E199
// FUNCTION: STBC 0x00689e70 _$E204
// FUNCTION: STBC 0x00689e80 _$E203
// FUNCTION: STBC 0x00689e90 _$E208
// FUNCTION: STBC 0x00689ea0 _$E207
// FUNCTION: STBC 0x00689eb0 _$E215
// FUNCTION: STBC 0x00689ec0 _$E214
// FUNCTION: STBC 0x00689ed0 _$E219
// FUNCTION: STBC 0x00689ee0 _$E218
// FUNCTION: STBC 0x00689ef0 _$E225
// FUNCTION: STBC 0x00689f00 _$E224
// FUNCTION: STBC 0x00689f10 _$E229
// FUNCTION: STBC 0x00689f20 _$E228
// FUNCTION: STBC 0x00689f30 _$E233
// FUNCTION: STBC 0x00689f40 _$E232
// FUNCTION: STBC 0x00689f50 _$E237
// FUNCTION: STBC 0x00689f60 _$E236
// FUNCTION: STBC 0x00689f70 _$E241
// FUNCTION: STBC 0x00689f80 _$E240
// FUNCTION: STBC 0x00689f90 _$E245
// FUNCTION: STBC 0x00689fa0 _$E244
// FUNCTION: STBC 0x00689fb0 _$E249
// FUNCTION: STBC 0x00689fc0 _$E248
// FUNCTION: STBC 0x00689fd0 _$E253
// FUNCTION: STBC 0x00689fe0 _$E252
// FUNCTION: STBC 0x00689ff0 _$E257
// FUNCTION: STBC 0x0068a000 _$E256
// FUNCTION: STBC 0x0068a010 _$E261
// FUNCTION: STBC 0x0068a020 _$E260
// FUNCTION: STBC 0x0068a030 _$E265
// FUNCTION: STBC 0x0068a040 _$E264
// FUNCTION: STBC 0x0068a080 _$E270
// FUNCTION: STBC 0x0068a090 _$E269
// FUNCTION: STBC 0x0068a0a0 _$E274
// FUNCTION: STBC 0x0068a0b0 _$E273
// FUNCTION: STBC 0x0068a0c0 _$E279
// FUNCTION: STBC 0x0068a0d0 _$E278
// FUNCTION: STBC 0x0068a0e0 _$E283
// FUNCTION: STBC 0x0068a0f0 _$E282
// FUNCTION: STBC 0x0068a100 _$E287
// FUNCTION: STBC 0x0068a110 _$E286
// FUNCTION: STBC 0x0068a120 _$E291
// FUNCTION: STBC 0x0068a130 _$E290
// FUNCTION: STBC 0x0068a140 _$E295
// FUNCTION: STBC 0x0068a150 _$E294
// FUNCTION: STBC 0x0068a160 _$E300
// FUNCTION: STBC 0x0068a170 _$E299
// FUNCTION: STBC 0x0068a180 _$E304
// FUNCTION: STBC 0x0068a190 _$E303
// FUNCTION: STBC 0x0068a1a0 _$E308
// FUNCTION: STBC 0x0068a1b0 _$E307
// FUNCTION: STBC 0x0068a1c0 _$E312
// FUNCTION: STBC 0x0068a1d0 _$E311
// FUNCTION: STBC 0x0068a1e0 _$E318
// FUNCTION: STBC 0x0068a1f0 _$E317
// FUNCTION: STBC 0x0068a200 _$E323
// FUNCTION: STBC 0x0068a210 _$E322
// FUNCTION: STBC 0x0068a220 _$E328
// FUNCTION: STBC 0x0068a230 _$E327
// FUNCTION: STBC 0x0068a240 _$E332
// FUNCTION: STBC 0x0068a250 _$E331
// FUNCTION: STBC 0x0068a260 _$E337
// FUNCTION: STBC 0x0068a270 _$E336
// FUNCTION: STBC 0x0068a280 _$E341
// FUNCTION: STBC 0x0068a290 _$E340
// FUNCTION: STBC 0x0068a2a0 _$E345
// FUNCTION: STBC 0x0068a2b0 _$E344
// FUNCTION: STBC 0x0068a2c0 _$E350
// FUNCTION: STBC 0x0068a2d0 _$E349
// FUNCTION: STBC 0x0068a2e0 _$E354
// FUNCTION: STBC 0x0068a2f0 _$E353
// FUNCTION: STBC 0x0068a300 _$E359
// FUNCTION: STBC 0x0068a310 _$E358
// FUNCTION: STBC 0x0068a320 _$E363
// FUNCTION: STBC 0x0068a330 _$E362
// FUNCTION: STBC 0x0068a340 _$E367
// FUNCTION: STBC 0x0068a350 _$E366
// FUNCTION: STBC 0x0068a360 _$E372
// FUNCTION: STBC 0x0068a370 _$E371
// FUNCTION: STBC 0x0068a380 _$E377
// FUNCTION: STBC 0x0068a390 _$E376
// FUNCTION: STBC 0x0068a3a0 _$E381
// FUNCTION: STBC 0x0068a3b0 _$E380
// FUNCTION: STBC 0x0068a3c0 _$E385
// FUNCTION: STBC 0x0068a3d0 _$E384
// FUNCTION: STBC 0x0068a3e0 _$E389
// FUNCTION: STBC 0x0068a3f0 _$E388
// FUNCTION: STBC 0x0068a400 _$E393
// FUNCTION: STBC 0x0068a410 _$E392
// FUNCTION: STBC 0x0068a420 _$E397
// FUNCTION: STBC 0x0068a430 _$E396
// FUNCTION: STBC 0x0068a440 _$E401
// FUNCTION: STBC 0x0068a450 _$E400
// FUNCTION: STBC 0x0068a460 _$E405
// FUNCTION: STBC 0x0068a470 _$E404
// FUNCTION: STBC 0x0068a480 _$E409
// FUNCTION: STBC 0x0068a490 _$E408
// FUNCTION: STBC 0x0068a4a0 _$E414
// FUNCTION: STBC 0x0068a4b0 _$E413
// FUNCTION: STBC 0x0068a4c0 _$E418
// FUNCTION: STBC 0x0068a4d0 _$E417
// FUNCTION: STBC 0x0068a4e0 _$E423
// FUNCTION: STBC 0x0068a4f0 _$E422
// FUNCTION: STBC 0x0068a500 _$E428
// FUNCTION: STBC 0x0068a510 _$E427
// FUNCTION: STBC 0x0068a520 _$E432
// FUNCTION: STBC 0x0068a530 _$E431
// FUNCTION: STBC 0x0068a540 _$E437
// FUNCTION: STBC 0x0068a550 _$E436
// FUNCTION: STBC 0x0068a560 _$E441
// FUNCTION: STBC 0x0068a570 _$E440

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
PoweredSubsystemProperty::WriteScript

Writes "<variable> = App.PoweredSubsystemProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x0068a6a0
void PoweredSubsystemProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.PoweredSubsystemProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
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
