/*
===============================================================================

	WarpEngineProperty.cpp

===============================================================================
*/

#include <iostream>

#include "WarpEngineProperty.h"
#include "TGStream.h"
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00698a10 _$E32
// FUNCTION: STBC 0x00698a20 _$E29
// FUNCTION: STBC 0x00698a30 _$E31
// FUNCTION: STBC 0x00698a40 _$E30
// FUNCTION: STBC 0x00698a50 _$E38
// FUNCTION: STBC 0x00698a60 _$E35
// FUNCTION: STBC 0x00698a70 _$E37
// FUNCTION: STBC 0x00698a80 _$E36
// FUNCTION: STBC 0x00699070 _$E449
// FUNCTION: STBC 0x00699090 _$E448

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00698a90 _$E88
// FUNCTION: STBC 0x00698aa0 _$E87
// FUNCTION: STBC 0x00698ab0 _$E92
// FUNCTION: STBC 0x00698ac0 _$E91
// FUNCTION: STBC 0x00698ad0 _$E96
// FUNCTION: STBC 0x00698ae0 _$E95
// FUNCTION: STBC 0x00698af0 _$E100
// FUNCTION: STBC 0x00698b00 _$E99
// FUNCTION: STBC 0x00698b10 _$E104
// FUNCTION: STBC 0x00698b20 _$E103
// FUNCTION: STBC 0x00698b30 _$E108
// FUNCTION: STBC 0x00698b40 _$E107
// FUNCTION: STBC 0x00698b50 _$E125
// FUNCTION: STBC 0x00698b60 _$E124
// FUNCTION: STBC 0x00698b70 _$E132
// FUNCTION: STBC 0x00698b80 _$E131
// FUNCTION: STBC 0x00698b90 _$E145
// FUNCTION: STBC 0x00698ba0 _$E144
// FUNCTION: STBC 0x00698bb0 _$E150
// FUNCTION: STBC 0x00698bc0 _$E149
// FUNCTION: STBC 0x00698bd0 _$E157
// FUNCTION: STBC 0x00698be0 _$E156
// FUNCTION: STBC 0x00698bf0 _$E161
// FUNCTION: STBC 0x00698c00 _$E160
// FUNCTION: STBC 0x00698c10 _$E165
// FUNCTION: STBC 0x00698c20 _$E164
// FUNCTION: STBC 0x00698c30 _$E172
// FUNCTION: STBC 0x00698c40 _$E171
// FUNCTION: STBC 0x00698c50 _$E182
// FUNCTION: STBC 0x00698c60 _$E181
// FUNCTION: STBC 0x00698c70 _$E186
// FUNCTION: STBC 0x00698c80 _$E185
// FUNCTION: STBC 0x00698c90 _$E191
// FUNCTION: STBC 0x00698ca0 _$E190
// FUNCTION: STBC 0x00698cb0 _$E200
// FUNCTION: STBC 0x00698cc0 _$E199
// FUNCTION: STBC 0x00698cd0 _$E204
// FUNCTION: STBC 0x00698ce0 _$E203
// FUNCTION: STBC 0x00698cf0 _$E208
// FUNCTION: STBC 0x00698d00 _$E207
// FUNCTION: STBC 0x00698d10 _$E215
// FUNCTION: STBC 0x00698d20 _$E214
// FUNCTION: STBC 0x00698d30 _$E219
// FUNCTION: STBC 0x00698d40 _$E218
// FUNCTION: STBC 0x00698d50 _$E225
// FUNCTION: STBC 0x00698d60 _$E224
// FUNCTION: STBC 0x00698d70 _$E229
// FUNCTION: STBC 0x00698d80 _$E228
// FUNCTION: STBC 0x00698d90 _$E233
// FUNCTION: STBC 0x00698da0 _$E232
// FUNCTION: STBC 0x00698db0 _$E237
// FUNCTION: STBC 0x00698dc0 _$E236
// FUNCTION: STBC 0x00698dd0 _$E241
// FUNCTION: STBC 0x00698de0 _$E240
// FUNCTION: STBC 0x00698df0 _$E245
// FUNCTION: STBC 0x00698e00 _$E244
// FUNCTION: STBC 0x00698e10 _$E249
// FUNCTION: STBC 0x00698e20 _$E248
// FUNCTION: STBC 0x00698e30 _$E253
// FUNCTION: STBC 0x00698e40 _$E252
// FUNCTION: STBC 0x00698e50 _$E257
// FUNCTION: STBC 0x00698e60 _$E256
// FUNCTION: STBC 0x00698e70 _$E261
// FUNCTION: STBC 0x00698e80 _$E260
// FUNCTION: STBC 0x00698e90 _$E265
// FUNCTION: STBC 0x00698ea0 _$E264
// FUNCTION: STBC 0x00698eb0 _$E270
// FUNCTION: STBC 0x00698ec0 _$E269
// FUNCTION: STBC 0x00698ed0 _$E274
// FUNCTION: STBC 0x00698ee0 _$E273
// FUNCTION: STBC 0x00698ef0 _$E279
// FUNCTION: STBC 0x00698f00 _$E278
// FUNCTION: STBC 0x00698f10 _$E283
// FUNCTION: STBC 0x00698f20 _$E282
// FUNCTION: STBC 0x00698f30 _$E287
// FUNCTION: STBC 0x00698f40 _$E286
// FUNCTION: STBC 0x00698f50 _$E291
// FUNCTION: STBC 0x00698f60 _$E290
// FUNCTION: STBC 0x00698f70 _$E295
// FUNCTION: STBC 0x00698f80 _$E294
// FUNCTION: STBC 0x00698f90 _$E300
// FUNCTION: STBC 0x00698fa0 _$E299
// FUNCTION: STBC 0x00698fb0 _$E304
// FUNCTION: STBC 0x00698fc0 _$E303
// FUNCTION: STBC 0x00698fd0 _$E308
// FUNCTION: STBC 0x00698fe0 _$E307
// FUNCTION: STBC 0x00698ff0 _$E312
// FUNCTION: STBC 0x00699000 _$E311
// FUNCTION: STBC 0x00699010 _$E318
// FUNCTION: STBC 0x00699020 _$E317
// FUNCTION: STBC 0x00699030 _$E323
// FUNCTION: STBC 0x00699040 _$E322
// FUNCTION: STBC 0x00699050 _$E328
// FUNCTION: STBC 0x00699060 _$E327
// FUNCTION: STBC 0x006990a0 _$E332
// FUNCTION: STBC 0x006990b0 _$E331
// FUNCTION: STBC 0x006990c0 _$E337
// FUNCTION: STBC 0x006990d0 _$E336
// FUNCTION: STBC 0x006990e0 _$E341
// FUNCTION: STBC 0x006990f0 _$E340
// FUNCTION: STBC 0x00699100 _$E345
// FUNCTION: STBC 0x00699110 _$E344
// FUNCTION: STBC 0x00699120 _$E350
// FUNCTION: STBC 0x00699130 _$E349
// FUNCTION: STBC 0x00699140 _$E354
// FUNCTION: STBC 0x00699150 _$E353
// FUNCTION: STBC 0x00699160 _$E359
// FUNCTION: STBC 0x00699170 _$E358
// FUNCTION: STBC 0x00699180 _$E363
// FUNCTION: STBC 0x00699190 _$E362
// FUNCTION: STBC 0x006991a0 _$E367
// FUNCTION: STBC 0x006991b0 _$E366
// FUNCTION: STBC 0x006991c0 _$E372
// FUNCTION: STBC 0x006991d0 _$E371
// FUNCTION: STBC 0x006991e0 _$E377
// FUNCTION: STBC 0x006991f0 _$E376
// FUNCTION: STBC 0x00699200 _$E381
// FUNCTION: STBC 0x00699210 _$E380
// FUNCTION: STBC 0x00699220 _$E385
// FUNCTION: STBC 0x00699230 _$E384
// FUNCTION: STBC 0x00699240 _$E389
// FUNCTION: STBC 0x00699250 _$E388
// FUNCTION: STBC 0x00699260 _$E393
// FUNCTION: STBC 0x00699270 _$E392
// FUNCTION: STBC 0x00699280 _$E397
// FUNCTION: STBC 0x00699290 _$E396
// FUNCTION: STBC 0x006992a0 _$E401
// FUNCTION: STBC 0x006992b0 _$E400
// FUNCTION: STBC 0x006992c0 _$E405
// FUNCTION: STBC 0x006992d0 _$E404
// FUNCTION: STBC 0x006992e0 _$E409
// FUNCTION: STBC 0x006992f0 _$E408
// FUNCTION: STBC 0x00699300 _$E414
// FUNCTION: STBC 0x00699310 _$E413
// FUNCTION: STBC 0x00699320 _$E418
// FUNCTION: STBC 0x00699330 _$E417
// FUNCTION: STBC 0x00699340 _$E423
// FUNCTION: STBC 0x00699350 _$E422
// FUNCTION: STBC 0x00699360 _$E428
// FUNCTION: STBC 0x00699370 _$E427
// FUNCTION: STBC 0x00699380 _$E432
// FUNCTION: STBC 0x00699390 _$E431
// FUNCTION: STBC 0x006993a0 _$E437
// FUNCTION: STBC 0x006993b0 _$E436
// FUNCTION: STBC 0x006993c0 _$E441
// FUNCTION: STBC 0x006993d0 _$E440

/*
================
WarpEngineProperty::Cast

The property as a WarpEngineProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006993e0 ?Cast@WarpEngineProperty@@SAPAV1@PAVTGModelProperty@@@Z
WarpEngineProperty *WarpEngineProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_WARP_ENGINE_PROPERTY ) ) {
		return (WarpEngineProperty *)property;
	}
	return NULL;
}

/*
================
WarpEngineProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00699410
WarpEngineProperty *WarpEngineProperty::Create( char *name ) {
	WarpEngineProperty *property = new WarpEngineProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
WarpEngineProperty::WarpEngineProperty
================
*/
// FUNCTION: STBC 0x00699460
WarpEngineProperty::WarpEngineProperty( long id ) : PoweredSubsystemProperty( id ) {
}

/*
================
WarpEngineProperty::WriteScript

Writes "<variable> = App.WarpEngineProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x00699500
void WarpEngineProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.WarpEngineProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}

/*
================
WarpEngineProperty::~WarpEngineProperty
================
*/
// FUNCTION: STBC 0x00699630
WarpEngineProperty::~WarpEngineProperty( void ) {
}

/*
================
WarpEngineProperty::Copy
================
*/
// FUNCTION: STBC 0x00699640
bool WarpEngineProperty::Copy( TGModelProperty *property ) {
	WarpEngineProperty *warpEngine = Cast( property );
	return PoweredSubsystemProperty::Copy( property );
}

/*
================
WarpEngineProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x00699660
void WarpEngineProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	PoweredSubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
WarpEngineProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00699680
void WarpEngineProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );
}
