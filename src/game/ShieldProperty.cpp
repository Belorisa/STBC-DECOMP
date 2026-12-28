/*
===============================================================================

	ShieldProperty.cpp

===============================================================================
*/

#include <iostream>

#include <stdio.h>

#include "ShieldProperty.h"
#include "ShieldClass.h"
#include "TGStream.h"
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068f720 _$E32
// FUNCTION: STBC 0x0068f730 _$E29
// FUNCTION: STBC 0x0068f740 _$E31
// FUNCTION: STBC 0x0068f750 _$E30
// FUNCTION: STBC 0x0068f760 _$E38
// FUNCTION: STBC 0x0068f770 _$E35
// FUNCTION: STBC 0x0068f780 _$E37
// FUNCTION: STBC 0x0068f790 _$E36
// FUNCTION: STBC 0x0068fba0 _$E458
// FUNCTION: STBC 0x0068fbc0 _$E457

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068f7a0 _$E101
// FUNCTION: STBC 0x0068f7b0 _$E100
// FUNCTION: STBC 0x0068f7c0 _$E105
// FUNCTION: STBC 0x0068f7d0 _$E104
// FUNCTION: STBC 0x0068f7e0 _$E109
// FUNCTION: STBC 0x0068f7f0 _$E108
// FUNCTION: STBC 0x0068f800 _$E113
// FUNCTION: STBC 0x0068f810 _$E112
// FUNCTION: STBC 0x0068f820 _$E117
// FUNCTION: STBC 0x0068f830 _$E116
// FUNCTION: STBC 0x0068f840 _$E121
// FUNCTION: STBC 0x0068f850 _$E120
// FUNCTION: STBC 0x0068f860 _$E138
// FUNCTION: STBC 0x0068f870 _$E137
// FUNCTION: STBC 0x0068f880 _$E145
// FUNCTION: STBC 0x0068f890 _$E144
// FUNCTION: STBC 0x0068f8a0 _$E158
// FUNCTION: STBC 0x0068f8b0 _$E157
// FUNCTION: STBC 0x0068f8c0 _$E163
// FUNCTION: STBC 0x0068f8d0 _$E162
// FUNCTION: STBC 0x0068f8e0 _$E170
// FUNCTION: STBC 0x0068f8f0 _$E169
// FUNCTION: STBC 0x0068f900 _$E174
// FUNCTION: STBC 0x0068f910 _$E173
// FUNCTION: STBC 0x0068f920 _$E178
// FUNCTION: STBC 0x0068f930 _$E177
// FUNCTION: STBC 0x0068f940 _$E185
// FUNCTION: STBC 0x0068f950 _$E184
// FUNCTION: STBC 0x0068f960 _$E195
// FUNCTION: STBC 0x0068f970 _$E194
// FUNCTION: STBC 0x0068f980 _$E199
// FUNCTION: STBC 0x0068f990 _$E198
// FUNCTION: STBC 0x0068f9a0 _$E204
// FUNCTION: STBC 0x0068f9b0 _$E203
// FUNCTION: STBC 0x0068f9c0 _$E209
// FUNCTION: STBC 0x0068f9d0 _$E208
// FUNCTION: STBC 0x0068f9e0 _$E213
// FUNCTION: STBC 0x0068f9f0 _$E212
// FUNCTION: STBC 0x0068fa00 _$E217
// FUNCTION: STBC 0x0068fa10 _$E216
// FUNCTION: STBC 0x0068fa20 _$E224
// FUNCTION: STBC 0x0068fa30 _$E223
// FUNCTION: STBC 0x0068fa40 _$E228
// FUNCTION: STBC 0x0068fa50 _$E227
// FUNCTION: STBC 0x0068fa60 _$E234
// FUNCTION: STBC 0x0068fa70 _$E233
// FUNCTION: STBC 0x0068fa80 _$E238
// FUNCTION: STBC 0x0068fa90 _$E237
// FUNCTION: STBC 0x0068faa0 _$E242
// FUNCTION: STBC 0x0068fab0 _$E241
// FUNCTION: STBC 0x0068fac0 _$E246
// FUNCTION: STBC 0x0068fad0 _$E245
// FUNCTION: STBC 0x0068fae0 _$E250
// FUNCTION: STBC 0x0068faf0 _$E249
// FUNCTION: STBC 0x0068fb00 _$E254
// FUNCTION: STBC 0x0068fb10 _$E253
// FUNCTION: STBC 0x0068fb20 _$E258
// FUNCTION: STBC 0x0068fb30 _$E257
// FUNCTION: STBC 0x0068fb40 _$E262
// FUNCTION: STBC 0x0068fb50 _$E261
// FUNCTION: STBC 0x0068fb60 _$E266
// FUNCTION: STBC 0x0068fb70 _$E265
// FUNCTION: STBC 0x0068fb80 _$E270
// FUNCTION: STBC 0x0068fb90 _$E269
// FUNCTION: STBC 0x0068fbd0 _$E274
// FUNCTION: STBC 0x0068fbe0 _$E273
// FUNCTION: STBC 0x0068fbf0 _$E279
// FUNCTION: STBC 0x0068fc00 _$E278
// FUNCTION: STBC 0x0068fc10 _$E283
// FUNCTION: STBC 0x0068fc20 _$E282
// FUNCTION: STBC 0x0068fc30 _$E288
// FUNCTION: STBC 0x0068fc40 _$E287
// FUNCTION: STBC 0x0068fc50 _$E292
// FUNCTION: STBC 0x0068fc60 _$E291
// FUNCTION: STBC 0x0068fc70 _$E296
// FUNCTION: STBC 0x0068fc80 _$E295
// FUNCTION: STBC 0x0068fc90 _$E300
// FUNCTION: STBC 0x0068fca0 _$E299
// FUNCTION: STBC 0x0068fcb0 _$E304
// FUNCTION: STBC 0x0068fcc0 _$E303
// FUNCTION: STBC 0x0068fcd0 _$E309
// FUNCTION: STBC 0x0068fce0 _$E308
// FUNCTION: STBC 0x0068fcf0 _$E313
// FUNCTION: STBC 0x0068fd00 _$E312
// FUNCTION: STBC 0x0068fd10 _$E317
// FUNCTION: STBC 0x0068fd20 _$E316
// FUNCTION: STBC 0x0068fd30 _$E321
// FUNCTION: STBC 0x0068fd40 _$E320
// FUNCTION: STBC 0x0068fd50 _$E327
// FUNCTION: STBC 0x0068fd60 _$E326
// FUNCTION: STBC 0x0068fd70 _$E332
// FUNCTION: STBC 0x0068fd80 _$E331
// FUNCTION: STBC 0x0068fd90 _$E337
// FUNCTION: STBC 0x0068fda0 _$E336
// FUNCTION: STBC 0x0068fdb0 _$E341
// FUNCTION: STBC 0x0068fdc0 _$E340
// FUNCTION: STBC 0x0068fdd0 _$E346
// FUNCTION: STBC 0x0068fde0 _$E345
// FUNCTION: STBC 0x0068fdf0 _$E350
// FUNCTION: STBC 0x0068fe00 _$E349
// FUNCTION: STBC 0x0068fe10 _$E354
// FUNCTION: STBC 0x0068fe20 _$E353
// FUNCTION: STBC 0x0068fe30 _$E359
// FUNCTION: STBC 0x0068fe40 _$E358
// FUNCTION: STBC 0x0068fe50 _$E363
// FUNCTION: STBC 0x0068fe60 _$E362
// FUNCTION: STBC 0x0068fe70 _$E368
// FUNCTION: STBC 0x0068fe80 _$E367
// FUNCTION: STBC 0x0068fe90 _$E372
// FUNCTION: STBC 0x0068fea0 _$E371
// FUNCTION: STBC 0x0068feb0 _$E376
// FUNCTION: STBC 0x0068fec0 _$E375
// FUNCTION: STBC 0x0068fed0 _$E381
// FUNCTION: STBC 0x0068fee0 _$E380
// FUNCTION: STBC 0x0068fef0 _$E386
// FUNCTION: STBC 0x0068ff00 _$E385
// FUNCTION: STBC 0x0068ff10 _$E390
// FUNCTION: STBC 0x0068ff20 _$E389
// FUNCTION: STBC 0x0068ff30 _$E394
// FUNCTION: STBC 0x0068ff40 _$E393
// FUNCTION: STBC 0x0068ff50 _$E398
// FUNCTION: STBC 0x0068ff60 _$E397
// FUNCTION: STBC 0x0068ff70 _$E402
// FUNCTION: STBC 0x0068ff80 _$E401
// FUNCTION: STBC 0x0068ff90 _$E406
// FUNCTION: STBC 0x0068ffa0 _$E405
// FUNCTION: STBC 0x0068ffb0 _$E410
// FUNCTION: STBC 0x0068ffc0 _$E409
// FUNCTION: STBC 0x0068ffd0 _$E414
// FUNCTION: STBC 0x0068ffe0 _$E413
// FUNCTION: STBC 0x0068fff0 _$E418
// FUNCTION: STBC 0x00690000 _$E417
// FUNCTION: STBC 0x00690010 _$E423
// FUNCTION: STBC 0x00690020 _$E422
// FUNCTION: STBC 0x00690030 _$E427
// FUNCTION: STBC 0x00690040 _$E426
// FUNCTION: STBC 0x00690050 _$E432
// FUNCTION: STBC 0x00690060 _$E431
// FUNCTION: STBC 0x00690070 _$E437
// FUNCTION: STBC 0x00690080 _$E436
// FUNCTION: STBC 0x00690090 _$E441
// FUNCTION: STBC 0x006900a0 _$E440
// FUNCTION: STBC 0x006900b0 _$E446
// FUNCTION: STBC 0x006900c0 _$E445
// FUNCTION: STBC 0x006900d0 _$E450
// FUNCTION: STBC 0x006900e0 _$E449

/*
================
ShieldProperty::Cast

The property as a ShieldProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006900f0 ?Cast@ShieldProperty@@SAPAV1@PAVTGModelProperty@@@Z
ShieldProperty *ShieldProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_SHIELD_PROPERTY ) ) {
		return (ShieldProperty *)property;
	}
	return NULL;
}

/*
================
ShieldProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00690120
ShieldProperty *ShieldProperty::Create( char *name ) {
	ShieldProperty *property = new ShieldProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
ShieldProperty::ShieldProperty
================
*/
// FUNCTION: STBC 0x00690180
ShieldProperty::ShieldProperty( long id ) : PoweredSubsystemProperty( id ) {
	shieldGlowDecay = 1.0f;
	shieldGlowColor.SetRGBA( 0.0f, 0.0f, 0.0f, 0.0f );
	for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
		maxShields[i] = 1000.0f;
		shieldChargePerSecond[i] = 1.0f;
	}
}

/*
================
ShieldProperty::WriteScript

Writes "<variable> = App.ShieldProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x00690260
void ShieldProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.ShieldProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}

/*
================
ShieldProperty::~ShieldProperty
================
*/
// FUNCTION: STBC 0x00690390
ShieldProperty::~ShieldProperty( void ) {
}

/*
================
ShieldProperty::Copy
================
*/
// FUNCTION: STBC 0x006903a0
bool ShieldProperty::Copy( TGModelProperty *property ) {
	ShieldProperty *shield = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetShieldGlowColor( shield->GetShieldGlowColor() );
		SetShieldGlowDecay( shield->GetShieldGlowDecay() );
		for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
			maxShields[i] = shield->maxShields[i];
			shieldChargePerSecond[i] = shield->shieldChargePerSecond[i];
		}
	}
	return copied;
}

/*
================
ShieldProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00690410
void ShieldProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%sShieldGlowColor = App.TGColorA()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sShieldGlowColor.SetRGBA(%f, %f, %f, %f)\n", variableName, shieldGlowColor.r, shieldGlowColor.g, shieldGlowColor.b, shieldGlowColor.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldGlowColor(%sShieldGlowColor)\n", variableName, variableName );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldGlowDecay(%f)\n", variableName, GetShieldGlowDecay() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.FRONT_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::FRONT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.REAR_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::REAR_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.TOP_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::TOP_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.BOTTOM_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::BOTTOM_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.LEFT_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::LEFT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxShields(%s.RIGHT_SHIELDS, %f)\n", variableName, variableName, GetMaxShields( ShieldClass::RIGHT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.FRONT_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::FRONT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.REAR_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::REAR_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.TOP_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::TOP_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.BOTTOM_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::BOTTOM_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.LEFT_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::LEFT_SHIELDS ) );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetShieldChargePerSecond(%s.RIGHT_SHIELDS, %f)\n", variableName, variableName, GetShieldChargePerSecond( ShieldClass::RIGHT_SHIELDS ) );
	stream->WriteCLine( line );

	delete line;
}

/*
================
ShieldProperty::Serialize
================
*/
// FUNCTION: STBC 0x006906b0
bool ShieldProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( shieldGlowColor.GetR() );
	stream->WriteFloat( shieldGlowColor.GetG() );
	stream->WriteFloat( shieldGlowColor.GetB() );
	stream->WriteFloat( shieldGlowColor.GetA() );
	stream->WriteFloat( shieldGlowDecay );
	for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
		stream->WriteFloat( maxShields[i] );
		stream->WriteFloat( shieldChargePerSecond[i] );
	}
	return true;
}

/*
================
ShieldProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00690740
bool ShieldProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	shieldGlowColor.r = stream->ReadFloat();
	shieldGlowColor.g = stream->ReadFloat();
	shieldGlowColor.b = stream->ReadFloat();
	shieldGlowColor.a = stream->ReadFloat();
	shieldGlowDecay = stream->ReadFloat();
	for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
		maxShields[i] = stream->ReadFloat();
		shieldChargePerSecond[i] = stream->ReadFloat();
	}
	return true;
}
