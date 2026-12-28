/*
===============================================================================

	SmokeEmitterProperty.cpp

===============================================================================
*/

#include <iostream>
#include "SmokeEmitterProperty.h"
#include "TGStream.h"
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0067e480 _$E449
// FUNCTION: STBC 0x0067e4a0 _$E448

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0067e040 _$E32
// FUNCTION: STBC 0x0067e050 _$E29
// FUNCTION: STBC 0x0067e060 _$E31
// FUNCTION: STBC 0x0067e070 _$E30
// FUNCTION: STBC 0x0067e080 _$E38
// FUNCTION: STBC 0x0067e090 _$E35
// FUNCTION: STBC 0x0067e0a0 _$E37
// FUNCTION: STBC 0x0067e0b0 _$E36

// The standard streams' initialisers and exit-time destructors (<iostream>).

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0067e0c0 _$E85
// FUNCTION: STBC 0x0067e0d0 _$E84
// FUNCTION: STBC 0x0067e0e0 _$E89
// FUNCTION: STBC 0x0067e0f0 _$E88
// FUNCTION: STBC 0x0067e100 _$E93
// FUNCTION: STBC 0x0067e110 _$E92
// FUNCTION: STBC 0x0067e120 _$E97
// FUNCTION: STBC 0x0067e130 _$E96
// FUNCTION: STBC 0x0067e140 _$E101
// FUNCTION: STBC 0x0067e150 _$E100
// FUNCTION: STBC 0x0067e160 _$E105
// FUNCTION: STBC 0x0067e170 _$E104
// FUNCTION: STBC 0x0067e180 _$E122
// FUNCTION: STBC 0x0067e190 _$E121
// FUNCTION: STBC 0x0067e1a0 _$E129
// FUNCTION: STBC 0x0067e1b0 _$E128
// FUNCTION: STBC 0x0067e1c0 _$E142
// FUNCTION: STBC 0x0067e1d0 _$E141
// FUNCTION: STBC 0x0067e1e0 _$E147
// FUNCTION: STBC 0x0067e1f0 _$E146
// FUNCTION: STBC 0x0067e200 _$E154
// FUNCTION: STBC 0x0067e210 _$E153
// FUNCTION: STBC 0x0067e220 _$E158
// FUNCTION: STBC 0x0067e230 _$E157
// FUNCTION: STBC 0x0067e240 _$E162
// FUNCTION: STBC 0x0067e250 _$E161
// FUNCTION: STBC 0x0067e260 _$E169
// FUNCTION: STBC 0x0067e270 _$E168
// FUNCTION: STBC 0x0067e280 _$E179
// FUNCTION: STBC 0x0067e290 _$E178
// FUNCTION: STBC 0x0067e2a0 _$E183
// FUNCTION: STBC 0x0067e2b0 _$E182
// FUNCTION: STBC 0x0067e2c0 _$E188
// FUNCTION: STBC 0x0067e2d0 _$E187
// FUNCTION: STBC 0x0067e2e0 _$E200
// FUNCTION: STBC 0x0067e2f0 _$E199
// FUNCTION: STBC 0x0067e300 _$E204
// FUNCTION: STBC 0x0067e310 _$E203
// FUNCTION: STBC 0x0067e320 _$E208
// FUNCTION: STBC 0x0067e330 _$E207
// FUNCTION: STBC 0x0067e340 _$E215
// FUNCTION: STBC 0x0067e350 _$E214
// FUNCTION: STBC 0x0067e360 _$E219
// FUNCTION: STBC 0x0067e370 _$E218
// FUNCTION: STBC 0x0067e380 _$E225
// FUNCTION: STBC 0x0067e390 _$E224
// FUNCTION: STBC 0x0067e3a0 _$E229
// FUNCTION: STBC 0x0067e3b0 _$E228
// FUNCTION: STBC 0x0067e3c0 _$E233
// FUNCTION: STBC 0x0067e3d0 _$E232
// FUNCTION: STBC 0x0067e3e0 _$E237
// FUNCTION: STBC 0x0067e3f0 _$E236
// FUNCTION: STBC 0x0067e400 _$E241
// FUNCTION: STBC 0x0067e410 _$E240
// FUNCTION: STBC 0x0067e420 _$E245
// FUNCTION: STBC 0x0067e430 _$E244
// FUNCTION: STBC 0x0067e440 _$E249
// FUNCTION: STBC 0x0067e450 _$E248
// FUNCTION: STBC 0x0067e460 _$E253
// FUNCTION: STBC 0x0067e470 _$E252
// FUNCTION: STBC 0x0067e4b0 _$E257
// FUNCTION: STBC 0x0067e4c0 _$E256
// FUNCTION: STBC 0x0067e4d0 _$E261
// FUNCTION: STBC 0x0067e4e0 _$E260
// FUNCTION: STBC 0x0067e4f0 _$E265
// FUNCTION: STBC 0x0067e500 _$E264
// FUNCTION: STBC 0x0067e510 _$E270
// FUNCTION: STBC 0x0067e520 _$E269
// FUNCTION: STBC 0x0067e530 _$E274
// FUNCTION: STBC 0x0067e540 _$E273
// FUNCTION: STBC 0x0067e550 _$E279
// FUNCTION: STBC 0x0067e560 _$E278
// FUNCTION: STBC 0x0067e570 _$E283
// FUNCTION: STBC 0x0067e580 _$E282
// FUNCTION: STBC 0x0067e590 _$E287
// FUNCTION: STBC 0x0067e5a0 _$E286
// FUNCTION: STBC 0x0067e5b0 _$E291
// FUNCTION: STBC 0x0067e5c0 _$E290
// FUNCTION: STBC 0x0067e5d0 _$E295
// FUNCTION: STBC 0x0067e5e0 _$E294
// FUNCTION: STBC 0x0067e5f0 _$E300
// FUNCTION: STBC 0x0067e600 _$E299
// FUNCTION: STBC 0x0067e610 _$E304
// FUNCTION: STBC 0x0067e620 _$E303
// FUNCTION: STBC 0x0067e630 _$E308
// FUNCTION: STBC 0x0067e640 _$E307
// FUNCTION: STBC 0x0067e650 _$E312
// FUNCTION: STBC 0x0067e660 _$E311
// FUNCTION: STBC 0x0067e670 _$E318
// FUNCTION: STBC 0x0067e680 _$E317
// FUNCTION: STBC 0x0067e690 _$E323
// FUNCTION: STBC 0x0067e6a0 _$E322
// FUNCTION: STBC 0x0067e6b0 _$E328
// FUNCTION: STBC 0x0067e6c0 _$E327
// FUNCTION: STBC 0x0067e6d0 _$E332
// FUNCTION: STBC 0x0067e6e0 _$E331
// FUNCTION: STBC 0x0067e6f0 _$E337
// FUNCTION: STBC 0x0067e700 _$E336
// FUNCTION: STBC 0x0067e710 _$E341
// FUNCTION: STBC 0x0067e720 _$E340
// FUNCTION: STBC 0x0067e730 _$E345
// FUNCTION: STBC 0x0067e740 _$E344
// FUNCTION: STBC 0x0067e750 _$E350
// FUNCTION: STBC 0x0067e760 _$E349
// FUNCTION: STBC 0x0067e770 _$E354
// FUNCTION: STBC 0x0067e780 _$E353
// FUNCTION: STBC 0x0067e790 _$E359
// FUNCTION: STBC 0x0067e7a0 _$E358
// FUNCTION: STBC 0x0067e7b0 _$E363
// FUNCTION: STBC 0x0067e7c0 _$E362
// FUNCTION: STBC 0x0067e7d0 _$E367
// FUNCTION: STBC 0x0067e7e0 _$E366
// FUNCTION: STBC 0x0067e7f0 _$E372
// FUNCTION: STBC 0x0067e800 _$E371
// FUNCTION: STBC 0x0067e810 _$E377
// FUNCTION: STBC 0x0067e820 _$E376
// FUNCTION: STBC 0x0067e830 _$E381
// FUNCTION: STBC 0x0067e840 _$E380
// FUNCTION: STBC 0x0067e850 _$E385
// FUNCTION: STBC 0x0067e860 _$E384
// FUNCTION: STBC 0x0067e870 _$E389
// FUNCTION: STBC 0x0067e880 _$E388
// FUNCTION: STBC 0x0067e890 _$E393
// FUNCTION: STBC 0x0067e8a0 _$E392
// FUNCTION: STBC 0x0067e8b0 _$E397
// FUNCTION: STBC 0x0067e8c0 _$E396
// FUNCTION: STBC 0x0067e8d0 _$E401
// FUNCTION: STBC 0x0067e8e0 _$E400
// FUNCTION: STBC 0x0067e8f0 _$E405
// FUNCTION: STBC 0x0067e900 _$E404
// FUNCTION: STBC 0x0067e910 _$E409
// FUNCTION: STBC 0x0067e920 _$E408
// FUNCTION: STBC 0x0067e930 _$E414
// FUNCTION: STBC 0x0067e940 _$E413
// FUNCTION: STBC 0x0067e950 _$E418
// FUNCTION: STBC 0x0067e960 _$E417
// FUNCTION: STBC 0x0067e970 _$E423
// FUNCTION: STBC 0x0067e980 _$E422
// FUNCTION: STBC 0x0067e990 _$E428
// FUNCTION: STBC 0x0067e9a0 _$E427
// FUNCTION: STBC 0x0067e9b0 _$E432
// FUNCTION: STBC 0x0067e9c0 _$E431
// FUNCTION: STBC 0x0067e9d0 _$E437
// FUNCTION: STBC 0x0067e9e0 _$E436
// FUNCTION: STBC 0x0067e9f0 _$E441
// FUNCTION: STBC 0x0067ea00 _$E440

/*
================
SmokeEmitterProperty::Cast

The property as a SmokeEmitterProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0067ea10 ?Cast@SmokeEmitterProperty@@SAPAV1@PAVTGModelProperty@@@Z
SmokeEmitterProperty *SmokeEmitterProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_SMOKE_EMITTER_PROPERTY ) ) {
		return (SmokeEmitterProperty *)property;
	}
	return NULL;
}

/*
================
SmokeEmitterProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0067ea40
SmokeEmitterProperty *SmokeEmitterProperty::Create( char *name ) {
	SmokeEmitterProperty *property = new SmokeEmitterProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
SmokeEmitterProperty::SmokeEmitterProperty
================
*/
// FUNCTION: STBC 0x0067ea90
SmokeEmitterProperty::SmokeEmitterProperty( long id ) : EffectEmitterProperty( id ) {
}

/*
================
SmokeEmitterProperty::WriteScript

Writes "<variable> = App.SmokeEmitterProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x0067eb30
void SmokeEmitterProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.SmokeEmitterProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}
