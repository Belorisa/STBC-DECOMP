/*
===============================================================================

	ExplodeEmitterProperty.cpp

===============================================================================
*/

#include <iostream>
#include "ExplodeEmitterProperty.h"
#include "TGStream.h"
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0067d7c0 _$E449
// FUNCTION: STBC 0x0067d7e0 _$E448

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0067d400 _$E32
// FUNCTION: STBC 0x0067d410 _$E29
// FUNCTION: STBC 0x0067d420 _$E31
// FUNCTION: STBC 0x0067d430 _$E30
// FUNCTION: STBC 0x0067d440 _$E38
// FUNCTION: STBC 0x0067d450 _$E35
// FUNCTION: STBC 0x0067d460 _$E37
// FUNCTION: STBC 0x0067d470 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0067d480 _$E85
// FUNCTION: STBC 0x0067d490 _$E84
// FUNCTION: STBC 0x0067d4a0 _$E89
// FUNCTION: STBC 0x0067d4b0 _$E88
// FUNCTION: STBC 0x0067d4c0 _$E93
// FUNCTION: STBC 0x0067d4d0 _$E92
// FUNCTION: STBC 0x0067d4e0 _$E97
// FUNCTION: STBC 0x0067d4f0 _$E96
// FUNCTION: STBC 0x0067d500 _$E101
// FUNCTION: STBC 0x0067d510 _$E100
// FUNCTION: STBC 0x0067d520 _$E105
// FUNCTION: STBC 0x0067d530 _$E104
// FUNCTION: STBC 0x0067d540 _$E122
// FUNCTION: STBC 0x0067d550 _$E121
// FUNCTION: STBC 0x0067d560 _$E129
// FUNCTION: STBC 0x0067d570 _$E128
// FUNCTION: STBC 0x0067d580 _$E142
// FUNCTION: STBC 0x0067d590 _$E141
// FUNCTION: STBC 0x0067d5a0 _$E147
// FUNCTION: STBC 0x0067d5b0 _$E146
// FUNCTION: STBC 0x0067d5c0 _$E154
// FUNCTION: STBC 0x0067d5d0 _$E153
// FUNCTION: STBC 0x0067d5e0 _$E158
// FUNCTION: STBC 0x0067d5f0 _$E157
// FUNCTION: STBC 0x0067d600 _$E162
// FUNCTION: STBC 0x0067d610 _$E161
// FUNCTION: STBC 0x0067d620 _$E169
// FUNCTION: STBC 0x0067d630 _$E168
// FUNCTION: STBC 0x0067d640 _$E179
// FUNCTION: STBC 0x0067d650 _$E178
// FUNCTION: STBC 0x0067d660 _$E183
// FUNCTION: STBC 0x0067d670 _$E182
// FUNCTION: STBC 0x0067d680 _$E188
// FUNCTION: STBC 0x0067d690 _$E187
// FUNCTION: STBC 0x0067d6a0 _$E200
// FUNCTION: STBC 0x0067d6b0 _$E199
// FUNCTION: STBC 0x0067d6c0 _$E204
// FUNCTION: STBC 0x0067d6d0 _$E203
// FUNCTION: STBC 0x0067d6e0 _$E208
// FUNCTION: STBC 0x0067d6f0 _$E207
// FUNCTION: STBC 0x0067d700 _$E215
// FUNCTION: STBC 0x0067d710 _$E214
// FUNCTION: STBC 0x0067d720 _$E219
// FUNCTION: STBC 0x0067d730 _$E218
// FUNCTION: STBC 0x0067d740 _$E225
// FUNCTION: STBC 0x0067d750 _$E224
// FUNCTION: STBC 0x0067d760 _$E229
// FUNCTION: STBC 0x0067d770 _$E228
// FUNCTION: STBC 0x0067d780 _$E233
// FUNCTION: STBC 0x0067d790 _$E232
// FUNCTION: STBC 0x0067d7a0 _$E237
// FUNCTION: STBC 0x0067d7b0 _$E236
// FUNCTION: STBC 0x0067d7f0 _$E241
// FUNCTION: STBC 0x0067d800 _$E240
// FUNCTION: STBC 0x0067d810 _$E245
// FUNCTION: STBC 0x0067d820 _$E244
// FUNCTION: STBC 0x0067d830 _$E249
// FUNCTION: STBC 0x0067d840 _$E248
// FUNCTION: STBC 0x0067d850 _$E253
// FUNCTION: STBC 0x0067d860 _$E252
// FUNCTION: STBC 0x0067d870 _$E257
// FUNCTION: STBC 0x0067d880 _$E256
// FUNCTION: STBC 0x0067d890 _$E261
// FUNCTION: STBC 0x0067d8a0 _$E260
// FUNCTION: STBC 0x0067d8b0 _$E265
// FUNCTION: STBC 0x0067d8c0 _$E264
// FUNCTION: STBC 0x0067d8d0 _$E270
// FUNCTION: STBC 0x0067d8e0 _$E269
// FUNCTION: STBC 0x0067d8f0 _$E274
// FUNCTION: STBC 0x0067d900 _$E273
// FUNCTION: STBC 0x0067d910 _$E279
// FUNCTION: STBC 0x0067d920 _$E278
// FUNCTION: STBC 0x0067d930 _$E283
// FUNCTION: STBC 0x0067d940 _$E282
// FUNCTION: STBC 0x0067d950 _$E287
// FUNCTION: STBC 0x0067d960 _$E286
// FUNCTION: STBC 0x0067d970 _$E291
// FUNCTION: STBC 0x0067d980 _$E290
// FUNCTION: STBC 0x0067d990 _$E295
// FUNCTION: STBC 0x0067d9a0 _$E294
// FUNCTION: STBC 0x0067d9b0 _$E300
// FUNCTION: STBC 0x0067d9c0 _$E299
// FUNCTION: STBC 0x0067d9d0 _$E304
// FUNCTION: STBC 0x0067d9e0 _$E303
// FUNCTION: STBC 0x0067d9f0 _$E308
// FUNCTION: STBC 0x0067da00 _$E307
// FUNCTION: STBC 0x0067da10 _$E312
// FUNCTION: STBC 0x0067da20 _$E311
// FUNCTION: STBC 0x0067da30 _$E318
// FUNCTION: STBC 0x0067da40 _$E317
// FUNCTION: STBC 0x0067da50 _$E323
// FUNCTION: STBC 0x0067da60 _$E322
// FUNCTION: STBC 0x0067da70 _$E328
// FUNCTION: STBC 0x0067da80 _$E327
// FUNCTION: STBC 0x0067da90 _$E332
// FUNCTION: STBC 0x0067daa0 _$E331
// FUNCTION: STBC 0x0067dab0 _$E337
// FUNCTION: STBC 0x0067dac0 _$E336
// FUNCTION: STBC 0x0067dad0 _$E341
// FUNCTION: STBC 0x0067dae0 _$E340
// FUNCTION: STBC 0x0067daf0 _$E345
// FUNCTION: STBC 0x0067db00 _$E344
// FUNCTION: STBC 0x0067db10 _$E350
// FUNCTION: STBC 0x0067db20 _$E349
// FUNCTION: STBC 0x0067db30 _$E354
// FUNCTION: STBC 0x0067db40 _$E353
// FUNCTION: STBC 0x0067db50 _$E359
// FUNCTION: STBC 0x0067db60 _$E358
// FUNCTION: STBC 0x0067db70 _$E363
// FUNCTION: STBC 0x0067db80 _$E362
// FUNCTION: STBC 0x0067db90 _$E367
// FUNCTION: STBC 0x0067dba0 _$E366
// FUNCTION: STBC 0x0067dbb0 _$E372
// FUNCTION: STBC 0x0067dbc0 _$E371
// FUNCTION: STBC 0x0067dbd0 _$E377
// FUNCTION: STBC 0x0067dbe0 _$E376
// FUNCTION: STBC 0x0067dbf0 _$E381
// FUNCTION: STBC 0x0067dc00 _$E380
// FUNCTION: STBC 0x0067dc10 _$E385
// FUNCTION: STBC 0x0067dc20 _$E384
// FUNCTION: STBC 0x0067dc30 _$E389
// FUNCTION: STBC 0x0067dc40 _$E388
// FUNCTION: STBC 0x0067dc50 _$E393
// FUNCTION: STBC 0x0067dc60 _$E392
// FUNCTION: STBC 0x0067dc70 _$E397
// FUNCTION: STBC 0x0067dc80 _$E396
// FUNCTION: STBC 0x0067dc90 _$E401
// FUNCTION: STBC 0x0067dca0 _$E400
// FUNCTION: STBC 0x0067dcb0 _$E405
// FUNCTION: STBC 0x0067dcc0 _$E404
// FUNCTION: STBC 0x0067dcd0 _$E409
// FUNCTION: STBC 0x0067dce0 _$E408
// FUNCTION: STBC 0x0067dcf0 _$E414
// FUNCTION: STBC 0x0067dd00 _$E413
// FUNCTION: STBC 0x0067dd10 _$E418
// FUNCTION: STBC 0x0067dd20 _$E417
// FUNCTION: STBC 0x0067dd30 _$E423
// FUNCTION: STBC 0x0067dd40 _$E422
// FUNCTION: STBC 0x0067dd50 _$E428
// FUNCTION: STBC 0x0067dd60 _$E427
// FUNCTION: STBC 0x0067dd70 _$E432
// FUNCTION: STBC 0x0067dd80 _$E431
// FUNCTION: STBC 0x0067dd90 _$E437
// FUNCTION: STBC 0x0067dda0 _$E436
// FUNCTION: STBC 0x0067ddb0 _$E441
// FUNCTION: STBC 0x0067ddc0 _$E440

/*
================
ExplodeEmitterProperty::Cast

The property as a ExplodeEmitterProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0067dde0 ?Cast@ExplodeEmitterProperty@@SAPAV1@PAVTGModelProperty@@@Z
ExplodeEmitterProperty *ExplodeEmitterProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_EXPLODE_EMITTER_PROPERTY ) ) {
		return (ExplodeEmitterProperty *)property;
	}
	return NULL;
}

/*
================
ExplodeEmitterProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0067de10
ExplodeEmitterProperty *ExplodeEmitterProperty::Create( char *name ) {
	ExplodeEmitterProperty *property = new ExplodeEmitterProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
ExplodeEmitterProperty::ExplodeEmitterProperty
================
*/
// FUNCTION: STBC 0x0067de60
ExplodeEmitterProperty::ExplodeEmitterProperty( long id ) : EffectEmitterProperty( id ) {
}

/*
================
ExplodeEmitterProperty::WriteScript

Writes "<variable> = App.ExplodeEmitterProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x0067df00
void ExplodeEmitterProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.ExplodeEmitterProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}
