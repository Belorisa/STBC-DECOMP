/*
===============================================================================

	EngineGlowProperty.cpp

===============================================================================
*/

#include <iostream>
#include "EngineGlowProperty.h"
#include "TGStream.h"
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0067cbd0 _$E445
// FUNCTION: STBC 0x0067cbf0 _$E444

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0067c7d0 _$E32
// FUNCTION: STBC 0x0067c7e0 _$E29
// FUNCTION: STBC 0x0067c7f0 _$E31
// FUNCTION: STBC 0x0067c800 _$E30
// FUNCTION: STBC 0x0067c810 _$E38
// FUNCTION: STBC 0x0067c820 _$E35
// FUNCTION: STBC 0x0067c830 _$E37
// FUNCTION: STBC 0x0067c840 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0067c850 _$E76
// FUNCTION: STBC 0x0067c860 _$E75
// FUNCTION: STBC 0x0067c870 _$E80
// FUNCTION: STBC 0x0067c880 _$E79
// FUNCTION: STBC 0x0067c890 _$E84
// FUNCTION: STBC 0x0067c8a0 _$E83
// FUNCTION: STBC 0x0067c8b0 _$E88
// FUNCTION: STBC 0x0067c8c0 _$E87
// FUNCTION: STBC 0x0067c8d0 _$E92
// FUNCTION: STBC 0x0067c8e0 _$E91
// FUNCTION: STBC 0x0067c8f0 _$E96
// FUNCTION: STBC 0x0067c900 _$E95
// FUNCTION: STBC 0x0067c910 _$E118
// FUNCTION: STBC 0x0067c920 _$E117
// FUNCTION: STBC 0x0067c930 _$E125
// FUNCTION: STBC 0x0067c940 _$E124
// FUNCTION: STBC 0x0067c950 _$E138
// FUNCTION: STBC 0x0067c960 _$E137
// FUNCTION: STBC 0x0067c970 _$E143
// FUNCTION: STBC 0x0067c980 _$E142
// FUNCTION: STBC 0x0067c990 _$E150
// FUNCTION: STBC 0x0067c9a0 _$E149
// FUNCTION: STBC 0x0067c9b0 _$E154
// FUNCTION: STBC 0x0067c9c0 _$E153
// FUNCTION: STBC 0x0067c9d0 _$E158
// FUNCTION: STBC 0x0067c9e0 _$E157
// FUNCTION: STBC 0x0067c9f0 _$E165
// FUNCTION: STBC 0x0067ca00 _$E164
// FUNCTION: STBC 0x0067ca10 _$E175
// FUNCTION: STBC 0x0067ca20 _$E174
// FUNCTION: STBC 0x0067ca30 _$E179
// FUNCTION: STBC 0x0067ca40 _$E178
// FUNCTION: STBC 0x0067ca50 _$E184
// FUNCTION: STBC 0x0067ca60 _$E183
// FUNCTION: STBC 0x0067ca70 _$E196
// FUNCTION: STBC 0x0067ca80 _$E195
// FUNCTION: STBC 0x0067ca90 _$E200
// FUNCTION: STBC 0x0067caa0 _$E199
// FUNCTION: STBC 0x0067cab0 _$E204
// FUNCTION: STBC 0x0067cac0 _$E203
// FUNCTION: STBC 0x0067cad0 _$E211
// FUNCTION: STBC 0x0067cae0 _$E210
// FUNCTION: STBC 0x0067caf0 _$E215
// FUNCTION: STBC 0x0067cb00 _$E214
// FUNCTION: STBC 0x0067cb10 _$E221
// FUNCTION: STBC 0x0067cb20 _$E220
// FUNCTION: STBC 0x0067cb30 _$E225
// FUNCTION: STBC 0x0067cb40 _$E224
// FUNCTION: STBC 0x0067cb50 _$E229
// FUNCTION: STBC 0x0067cb60 _$E228
// FUNCTION: STBC 0x0067cb70 _$E233
// FUNCTION: STBC 0x0067cb80 _$E232
// FUNCTION: STBC 0x0067cb90 _$E237
// FUNCTION: STBC 0x0067cba0 _$E236
// FUNCTION: STBC 0x0067cbb0 _$E241
// FUNCTION: STBC 0x0067cbc0 _$E240
// FUNCTION: STBC 0x0067cc00 _$E245
// FUNCTION: STBC 0x0067cc10 _$E244
// FUNCTION: STBC 0x0067cc20 _$E249
// FUNCTION: STBC 0x0067cc30 _$E248
// FUNCTION: STBC 0x0067cc40 _$E253
// FUNCTION: STBC 0x0067cc50 _$E252
// FUNCTION: STBC 0x0067cc60 _$E257
// FUNCTION: STBC 0x0067cc70 _$E256
// FUNCTION: STBC 0x0067cc80 _$E261
// FUNCTION: STBC 0x0067cc90 _$E260
// FUNCTION: STBC 0x0067cca0 _$E266
// FUNCTION: STBC 0x0067ccb0 _$E265
// FUNCTION: STBC 0x0067ccc0 _$E270
// FUNCTION: STBC 0x0067ccd0 _$E269
// FUNCTION: STBC 0x0067cce0 _$E275
// FUNCTION: STBC 0x0067ccf0 _$E274
// FUNCTION: STBC 0x0067cd00 _$E279
// FUNCTION: STBC 0x0067cd10 _$E278
// FUNCTION: STBC 0x0067cd20 _$E283
// FUNCTION: STBC 0x0067cd30 _$E282
// FUNCTION: STBC 0x0067cd40 _$E287
// FUNCTION: STBC 0x0067cd50 _$E286
// FUNCTION: STBC 0x0067cd60 _$E291
// FUNCTION: STBC 0x0067cd70 _$E290
// FUNCTION: STBC 0x0067cd80 _$E296
// FUNCTION: STBC 0x0067cd90 _$E295
// FUNCTION: STBC 0x0067cda0 _$E300
// FUNCTION: STBC 0x0067cdb0 _$E299
// FUNCTION: STBC 0x0067cdc0 _$E304
// FUNCTION: STBC 0x0067cdd0 _$E303
// FUNCTION: STBC 0x0067cde0 _$E308
// FUNCTION: STBC 0x0067cdf0 _$E307
// FUNCTION: STBC 0x0067ce00 _$E314
// FUNCTION: STBC 0x0067ce10 _$E313
// FUNCTION: STBC 0x0067ce20 _$E319
// FUNCTION: STBC 0x0067ce30 _$E318
// FUNCTION: STBC 0x0067ce40 _$E324
// FUNCTION: STBC 0x0067ce50 _$E323
// FUNCTION: STBC 0x0067ce60 _$E328
// FUNCTION: STBC 0x0067ce70 _$E327
// FUNCTION: STBC 0x0067ce80 _$E333
// FUNCTION: STBC 0x0067ce90 _$E332
// FUNCTION: STBC 0x0067cea0 _$E337
// FUNCTION: STBC 0x0067ceb0 _$E336
// FUNCTION: STBC 0x0067cec0 _$E341
// FUNCTION: STBC 0x0067ced0 _$E340
// FUNCTION: STBC 0x0067cee0 _$E346
// FUNCTION: STBC 0x0067cef0 _$E345
// FUNCTION: STBC 0x0067cf00 _$E350
// FUNCTION: STBC 0x0067cf10 _$E349
// FUNCTION: STBC 0x0067cf20 _$E355
// FUNCTION: STBC 0x0067cf30 _$E354
// FUNCTION: STBC 0x0067cf40 _$E359
// FUNCTION: STBC 0x0067cf50 _$E358
// FUNCTION: STBC 0x0067cf60 _$E363
// FUNCTION: STBC 0x0067cf70 _$E362
// FUNCTION: STBC 0x0067cf80 _$E368
// FUNCTION: STBC 0x0067cf90 _$E367
// FUNCTION: STBC 0x0067cfa0 _$E373
// FUNCTION: STBC 0x0067cfb0 _$E372
// FUNCTION: STBC 0x0067cfc0 _$E377
// FUNCTION: STBC 0x0067cfd0 _$E376
// FUNCTION: STBC 0x0067cfe0 _$E381
// FUNCTION: STBC 0x0067cff0 _$E380
// FUNCTION: STBC 0x0067d000 _$E385
// FUNCTION: STBC 0x0067d010 _$E384
// FUNCTION: STBC 0x0067d020 _$E389
// FUNCTION: STBC 0x0067d030 _$E388
// FUNCTION: STBC 0x0067d040 _$E393
// FUNCTION: STBC 0x0067d050 _$E392
// FUNCTION: STBC 0x0067d060 _$E397
// FUNCTION: STBC 0x0067d070 _$E396
// FUNCTION: STBC 0x0067d080 _$E401
// FUNCTION: STBC 0x0067d090 _$E400
// FUNCTION: STBC 0x0067d0a0 _$E405
// FUNCTION: STBC 0x0067d0b0 _$E404
// FUNCTION: STBC 0x0067d0c0 _$E410
// FUNCTION: STBC 0x0067d0d0 _$E409
// FUNCTION: STBC 0x0067d0e0 _$E414
// FUNCTION: STBC 0x0067d0f0 _$E413
// FUNCTION: STBC 0x0067d100 _$E419
// FUNCTION: STBC 0x0067d110 _$E418
// FUNCTION: STBC 0x0067d120 _$E424
// FUNCTION: STBC 0x0067d130 _$E423
// FUNCTION: STBC 0x0067d140 _$E428
// FUNCTION: STBC 0x0067d150 _$E427
// FUNCTION: STBC 0x0067d160 _$E433
// FUNCTION: STBC 0x0067d170 _$E432
// FUNCTION: STBC 0x0067d180 _$E437
// FUNCTION: STBC 0x0067d190 _$E436

/*
================
EngineGlowProperty::Cast

The property as a EngineGlowProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0067d1a0 ?Cast@EngineGlowProperty@@SAPAV1@PAVTGModelProperty@@@Z
EngineGlowProperty *EngineGlowProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_ENGINE_GLOW_PROPERTY ) ) {
		return (EngineGlowProperty *)property;
	}
	return NULL;
}

/*
================
EngineGlowProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0067d1d0
EngineGlowProperty *EngineGlowProperty::Create( char *name ) {
	EngineGlowProperty *property = new EngineGlowProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
EngineGlowProperty::EngineGlowProperty
================
*/
// FUNCTION: STBC 0x0067d220
EngineGlowProperty::EngineGlowProperty( long id ) : TGModelProperty( id ) {
}

/*
================
EngineGlowProperty::WriteScript

Writes "<variable> = App.EngineGlowProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x0067d2b0
void EngineGlowProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.EngineGlowProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}
