/*
===============================================================================

	BridgeSet.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "BridgeSet.h"
#include "ViewScreenObject.h"
#include "CameraObjectClass.h"
#include "VarManagerClass.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00666130 _$E87
// FUNCTION: STBC 0x00666140 _$E86
// FUNCTION: STBC 0x00666150 _$E91
// FUNCTION: STBC 0x00666160 _$E90
// FUNCTION: STBC 0x00666170 _$E111
// FUNCTION: STBC 0x00666180 _$E110
// FUNCTION: STBC 0x00666190 _$E115
// FUNCTION: STBC 0x006661a0 _$E114
// FUNCTION: STBC 0x006661b0 _$E119
// FUNCTION: STBC 0x006661c0 _$E118
// FUNCTION: STBC 0x006661d0 _$E123
// FUNCTION: STBC 0x006661e0 _$E122
// FUNCTION: STBC 0x006661f0 _$E129
// FUNCTION: STBC 0x00666200 _$E128
// FUNCTION: STBC 0x00666210 _$E140
// FUNCTION: STBC 0x00666220 _$E139
// FUNCTION: STBC 0x00666230 _$E154
// FUNCTION: STBC 0x00666240 _$E153
// FUNCTION: STBC 0x00666250 _$E159
// FUNCTION: STBC 0x00666260 _$E158
// FUNCTION: STBC 0x00666270 _$E168
// FUNCTION: STBC 0x00666280 _$E167
// FUNCTION: STBC 0x00666290 _$E172
// FUNCTION: STBC 0x006662a0 _$E171
// FUNCTION: STBC 0x006662b0 _$E179
// FUNCTION: STBC 0x006662c0 _$E178
// FUNCTION: STBC 0x006662d0 _$E186
// FUNCTION: STBC 0x006662e0 _$E185
// FUNCTION: STBC 0x006662f0 _$E196
// FUNCTION: STBC 0x00666300 _$E195
// FUNCTION: STBC 0x00666310 _$E200
// FUNCTION: STBC 0x00666320 _$E199
// FUNCTION: STBC 0x00666330 _$E205
// FUNCTION: STBC 0x00666340 _$E204
// FUNCTION: STBC 0x00666350 _$E210
// FUNCTION: STBC 0x00666360 _$E209
// FUNCTION: STBC 0x00666370 _$E219
// FUNCTION: STBC 0x00666380 _$E218
// FUNCTION: STBC 0x00666390 _$E223
// FUNCTION: STBC 0x006663a0 _$E222
// FUNCTION: STBC 0x006663b0 _$E230
// FUNCTION: STBC 0x006663c0 _$E229
// FUNCTION: STBC 0x006663d0 _$E234
// FUNCTION: STBC 0x006663e0 _$E233
// FUNCTION: STBC 0x006663f0 _$E240
// FUNCTION: STBC 0x00666400 _$E239
// FUNCTION: STBC 0x00666410 _$E244
// FUNCTION: STBC 0x00666420 _$E243
// FUNCTION: STBC 0x00666430 _$E248
// FUNCTION: STBC 0x00666440 _$E247
// FUNCTION: STBC 0x00666450 _$E252
// FUNCTION: STBC 0x00666460 _$E251
// FUNCTION: STBC 0x00666470 _$E256
// FUNCTION: STBC 0x00666480 _$E255
// FUNCTION: STBC 0x00666490 _$E260
// FUNCTION: STBC 0x006664a0 _$E259
// FUNCTION: STBC 0x006664b0 _$E264
// FUNCTION: STBC 0x006664c0 _$E263
// FUNCTION: STBC 0x006664d0 _$E268
// FUNCTION: STBC 0x006664e0 _$E267
// FUNCTION: STBC 0x006664f0 _$E272
// FUNCTION: STBC 0x00666500 _$E271
// FUNCTION: STBC 0x00666510 _$E276
// FUNCTION: STBC 0x00666520 _$E275
// FUNCTION: STBC 0x00666530 _$E281
// FUNCTION: STBC 0x00666540 _$E280
// FUNCTION: STBC 0x00666550 _$E286
// FUNCTION: STBC 0x00666560 _$E285
// FUNCTION: STBC 0x00666570 _$E290
// FUNCTION: STBC 0x00666580 _$E289
// FUNCTION: STBC 0x00666590 _$E295
// FUNCTION: STBC 0x006665a0 _$E294
// FUNCTION: STBC 0x006665b0 _$E299
// FUNCTION: STBC 0x006665c0 _$E298
// FUNCTION: STBC 0x006665d0 _$E303
// FUNCTION: STBC 0x006665e0 _$E302
// FUNCTION: STBC 0x006665f0 _$E307
// FUNCTION: STBC 0x00666600 _$E306
// FUNCTION: STBC 0x00666610 _$E311
// FUNCTION: STBC 0x00666620 _$E310
// FUNCTION: STBC 0x00666630 _$E316
// FUNCTION: STBC 0x00666640 _$E315
// FUNCTION: STBC 0x00666650 _$E320
// FUNCTION: STBC 0x00666660 _$E319
// FUNCTION: STBC 0x00666670 _$E324
// FUNCTION: STBC 0x00666680 _$E323
// FUNCTION: STBC 0x00666690 _$E328
// FUNCTION: STBC 0x006666a0 _$E327
// FUNCTION: STBC 0x006666b0 _$E334
// FUNCTION: STBC 0x006666c0 _$E333
// FUNCTION: STBC 0x006666d0 _$E339
// FUNCTION: STBC 0x006666e0 _$E338
// FUNCTION: STBC 0x006666f0 _$E344
// FUNCTION: STBC 0x00666700 _$E343
// FUNCTION: STBC 0x00666710 _$E348
// FUNCTION: STBC 0x00666720 _$E347
// FUNCTION: STBC 0x00666730 _$E353
// FUNCTION: STBC 0x00666740 _$E352
// FUNCTION: STBC 0x00666750 _$E357
// FUNCTION: STBC 0x00666760 _$E356
// FUNCTION: STBC 0x00666770 _$E361
// FUNCTION: STBC 0x00666780 _$E360
// FUNCTION: STBC 0x006667c0 _$E366
// FUNCTION: STBC 0x006667d0 _$E365
// FUNCTION: STBC 0x006667e0 _$E370
// FUNCTION: STBC 0x006667f0 _$E369
// FUNCTION: STBC 0x00666800 _$E375
// FUNCTION: STBC 0x00666810 _$E374
// FUNCTION: STBC 0x00666820 _$E379
// FUNCTION: STBC 0x00666830 _$E378
// FUNCTION: STBC 0x00666840 _$E383
// FUNCTION: STBC 0x00666850 _$E382
// FUNCTION: STBC 0x00666860 _$E388
// FUNCTION: STBC 0x00666870 _$E387
// FUNCTION: STBC 0x00666880 _$E393
// FUNCTION: STBC 0x00666890 _$E392
// FUNCTION: STBC 0x006668a0 _$E397
// FUNCTION: STBC 0x006668b0 _$E396
// FUNCTION: STBC 0x006668c0 _$E401
// FUNCTION: STBC 0x006668d0 _$E400
// FUNCTION: STBC 0x006668e0 _$E406
// FUNCTION: STBC 0x006668f0 _$E405
// FUNCTION: STBC 0x00666900 _$E410
// FUNCTION: STBC 0x00666910 _$E409
// FUNCTION: STBC 0x00666920 _$E414
// FUNCTION: STBC 0x00666930 _$E413
// FUNCTION: STBC 0x00666940 _$E418
// FUNCTION: STBC 0x00666950 _$E417
// FUNCTION: STBC 0x00666960 _$E422
// FUNCTION: STBC 0x00666970 _$E421
// FUNCTION: STBC 0x00666980 _$E431
// FUNCTION: STBC 0x00666990 _$E430
// FUNCTION: STBC 0x006669a0 _$E436
// FUNCTION: STBC 0x006669b0 _$E435
// FUNCTION: STBC 0x006669c0 _$E440
// FUNCTION: STBC 0x006669d0 _$E439
// FUNCTION: STBC 0x006669e0 _$E445
// FUNCTION: STBC 0x006669f0 _$E444
// FUNCTION: STBC 0x00666a00 _$E450
// FUNCTION: STBC 0x00666a10 _$E449
// FUNCTION: STBC 0x00666a20 _$E520
// FUNCTION: STBC 0x00666a30 _$E519
// FUNCTION: STBC 0x00666a40 _$E525
// FUNCTION: STBC 0x00666a50 _$E524
// FUNCTION: STBC 0x00666a60 _$E529
// FUNCTION: STBC 0x00666a70 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006660b0 _$E36
// FUNCTION: STBC 0x006660c0 _$E33
// FUNCTION: STBC 0x006660d0 _$E35
// FUNCTION: STBC 0x006660e0 _$E34
// FUNCTION: STBC 0x006660f0 _$E42
// FUNCTION: STBC 0x00666100 _$E39
// FUNCTION: STBC 0x00666110 _$E41
// FUNCTION: STBC 0x00666120 _$E40
// FUNCTION: STBC 0x00666790 _$E571
// FUNCTION: STBC 0x006667b0 _$E570

// The camera mode RenderActiveCamera puts the active camera in while the view
// screen shows it (the value of CameraObjectClass's 0xE4; the meaning is open)
// (name invented).
#define VIEWSCREEN_CAMERA_MODE	4

// The class handler table's construction and its destruction at exit.
// FUNCTION: STBC 0x00665c70 _$E560
// FUNCTION: STBC 0x00665c80 _$E556
// FUNCTION: STBC 0x00665c90 _$E559
// FUNCTION: STBC 0x00665ca0 _$E557
// DATA: STBC 0x00991ad8
TGEventHandlerTable BridgeSet::classHandlers;

/*
================
BridgeSet::BridgeSet
================
*/
// FUNCTION: STBC 0x00665cc0
BridgeSet::BridgeSet( long id ) : SetClass( id ) {
	splitAllowed = false;
	glowIntensity = 0.0f;
	viewScreen = NULL;
	config = NULL;
}

/*
================
BridgeSet::~BridgeSet
================
*/
// FUNCTION: STBC 0x00665dd0
BridgeSet::~BridgeSet( void ) {
	if ( config != NULL ) {
		delete config;
	}
}

/*
================
BridgeSet::Cast

The set as a BridgeSet; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00665e00 ?Cast@BridgeSet@@SAPAV1@PAVSetClass@@@Z
BridgeSet *BridgeSet::Cast( SetClass *set ) {
	if ( set != NULL && set->IsTypeOf( CT_BRIDGE_SET ) ) {
		return (BridgeSet *)set;
	}
	return NULL;
}

/*
================
BridgeSet::SetConfig

Keeps a copy of the configuration name.
================
*/
// FUNCTION: STBC 0x00665e30 ?SetConfig@BridgeSet@@QAEXPAD@Z
void BridgeSet::SetConfig( char *config_ ) {
	if ( config != NULL ) {
		delete [] config;
	}
	config = new char[strlen( config_ ) + 1];
	strcpy( config, config_ );
}

/*
================
BridgeSet::IsSameConfig
================
*/
// FUNCTION: STBC 0x00665e90 ?IsSameConfig@BridgeSet@@QAE_NPAD@Z
bool BridgeSet::IsSameConfig( char *config_ ) {
	if ( config_ != NULL && config != NULL ) {
		return strcmp( config_, config ) == 0;
	}
	return false;
}

/*
================
BridgeSet::SetViewScreen

Puts the view screen in the set under the name.
================
*/
// FUNCTION: STBC 0x00665f00 ?SetViewScreen@BridgeSet@@QAEXPAVViewScreenObject@@PAD@Z
void BridgeSet::SetViewScreen( ViewScreenObject *viewScreen_, char *name_ ) {
	viewScreen = viewScreen_;
	AddObjectToSet( viewScreen_, name_ );
}

/*
================
BridgeSet::RenderActiveCamera

Renders the set through its active camera, in the view screen's camera mode
while the view screen shows that camera.
================
*/
// FUNCTION: STBC 0x00665f20
void BridgeSet::RenderActiveCamera( void ) {
	CameraObjectClass *camera = GetActiveCamera();
	if ( camera != NULL ) {
		bool onViewScreen = viewScreen != NULL && viewScreen->RenderScreen( camera );
		int mode = camera->renderMode;
		if ( onViewScreen ) {
			camera->renderMode = VIEWSCREEN_CAMERA_MODE;
		}
		SetClass::Render( camera->GetNiCamera(), false, true, true );
		camera->renderMode = mode;
	}
}

/*
================
BridgeSet::Serialize

The set, then the view screen's ID, the configuration name and the mouse
lock setting.
================
*/
// FUNCTION: STBC 0x00665f80
bool BridgeSet::Serialize( TGStream *stream ) {
	if ( !SetClass::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( GetSavedID( viewScreen ) );
	stream->WriteAllocatedString( config );
	float lockMouse = g_kVarManager.GetFloatVariable( "global", "fLockMouse" );
	stream->WriteFloat( lockMouse );
	return true;
}

/*
================
BridgeSet::UnSerialize

Reads what Serialize wrote; the view screen stays an ID until PostFixUp.
================
*/
// FUNCTION: STBC 0x00665ff0
bool BridgeSet::UnSerialize( TGStream *stream ) {
	config = NULL;
	if ( !SetClass::UnSerialize( stream ) ) {
		return false;
	}
	viewScreen = (ViewScreenObject *)stream->ReadID();
	config = stream->ReadAllocatedString( -1 );
	g_kVarManager.SetFloatVariable( "global", "fLockMouse", stream->ReadFloat() );
	return true;
}

/*
================
BridgeSet::FixUpPointers

False while the view screen's ID names no object yet.
================
*/
// FUNCTION: STBC 0x00666060
bool BridgeSet::FixUpPointers( void ) {
	if ( !SetClass::FixUpPointers() ) {
		return false;
	}
	if ( viewScreen != NULL && GetTGObjectPtr( (long)viewScreen ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
BridgeSet::PostFixUp

Turns the view screen's ID back into the object.
================
*/
// FUNCTION: STBC 0x00666090
void BridgeSet::PostFixUp( void ) {
	SetClass::PostFixUp();
	viewScreen = (ViewScreenObject *)GetTGObjectPtr( (long)viewScreen );
}
