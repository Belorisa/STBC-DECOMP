/*
===============================================================================

	BridgeSet.cpp

===============================================================================
*/

#include <iostream>

#include <string.h>

#include "NiMain.h"
#include "BridgeSet.h"
#include "ViewScreenObject.h"
#include "CameraObjectClass.h"
#include "TGStream.h"
#include "VarManagerClass.h"
#include "TGEventHandlerTable.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00666130 _$E68
// FUNCTION: STBC 0x00666140 _$E67
// FUNCTION: STBC 0x00666150 _$E72
// FUNCTION: STBC 0x00666160 _$E71
// FUNCTION: STBC 0x00666170 _$E76
// FUNCTION: STBC 0x00666180 _$E75
// FUNCTION: STBC 0x00666190 _$E80
// FUNCTION: STBC 0x006661a0 _$E79
// FUNCTION: STBC 0x006661b0 _$E84
// FUNCTION: STBC 0x006661c0 _$E83
// FUNCTION: STBC 0x006661d0 _$E88
// FUNCTION: STBC 0x006661e0 _$E87
// FUNCTION: STBC 0x006661f0 _$E110
// FUNCTION: STBC 0x00666200 _$E109
// FUNCTION: STBC 0x00666210 _$E117
// FUNCTION: STBC 0x00666220 _$E116
// FUNCTION: STBC 0x00666230 _$E130
// FUNCTION: STBC 0x00666240 _$E129
// FUNCTION: STBC 0x00666250 _$E135
// FUNCTION: STBC 0x00666260 _$E134
// FUNCTION: STBC 0x00666270 _$E142
// FUNCTION: STBC 0x00666280 _$E141
// FUNCTION: STBC 0x00666290 _$E146
// FUNCTION: STBC 0x006662a0 _$E145
// FUNCTION: STBC 0x006662b0 _$E150
// FUNCTION: STBC 0x006662c0 _$E149
// FUNCTION: STBC 0x006662d0 _$E157
// FUNCTION: STBC 0x006662e0 _$E156
// FUNCTION: STBC 0x006662f0 _$E167
// FUNCTION: STBC 0x00666300 _$E166
// FUNCTION: STBC 0x00666310 _$E171
// FUNCTION: STBC 0x00666320 _$E170
// FUNCTION: STBC 0x00666330 _$E176
// FUNCTION: STBC 0x00666340 _$E175
// FUNCTION: STBC 0x00666350 _$E188
// FUNCTION: STBC 0x00666360 _$E187
// FUNCTION: STBC 0x00666370 _$E192
// FUNCTION: STBC 0x00666380 _$E191
// FUNCTION: STBC 0x00666390 _$E196
// FUNCTION: STBC 0x006663a0 _$E195
// FUNCTION: STBC 0x006663b0 _$E203
// FUNCTION: STBC 0x006663c0 _$E202
// FUNCTION: STBC 0x006663d0 _$E207
// FUNCTION: STBC 0x006663e0 _$E206
// FUNCTION: STBC 0x006663f0 _$E213
// FUNCTION: STBC 0x00666400 _$E212
// FUNCTION: STBC 0x00666410 _$E217
// FUNCTION: STBC 0x00666420 _$E216
// FUNCTION: STBC 0x00666430 _$E221
// FUNCTION: STBC 0x00666440 _$E220
// FUNCTION: STBC 0x00666450 _$E225
// FUNCTION: STBC 0x00666460 _$E224
// FUNCTION: STBC 0x00666470 _$E229
// FUNCTION: STBC 0x00666480 _$E228
// FUNCTION: STBC 0x00666490 _$E233
// FUNCTION: STBC 0x006664a0 _$E232
// FUNCTION: STBC 0x006664b0 _$E237
// FUNCTION: STBC 0x006664c0 _$E236
// FUNCTION: STBC 0x006664d0 _$E241
// FUNCTION: STBC 0x006664e0 _$E240
// FUNCTION: STBC 0x006664f0 _$E245
// FUNCTION: STBC 0x00666500 _$E244
// FUNCTION: STBC 0x00666510 _$E249
// FUNCTION: STBC 0x00666520 _$E248
// FUNCTION: STBC 0x00666530 _$E253
// FUNCTION: STBC 0x00666540 _$E252
// FUNCTION: STBC 0x00666550 _$E258
// FUNCTION: STBC 0x00666560 _$E257
// FUNCTION: STBC 0x00666570 _$E262
// FUNCTION: STBC 0x00666580 _$E261
// FUNCTION: STBC 0x00666590 _$E267
// FUNCTION: STBC 0x006665a0 _$E266
// FUNCTION: STBC 0x006665b0 _$E271
// FUNCTION: STBC 0x006665c0 _$E270
// FUNCTION: STBC 0x006665d0 _$E275
// FUNCTION: STBC 0x006665e0 _$E274
// FUNCTION: STBC 0x006665f0 _$E279
// FUNCTION: STBC 0x00666600 _$E278
// FUNCTION: STBC 0x00666610 _$E283
// FUNCTION: STBC 0x00666620 _$E282
// FUNCTION: STBC 0x00666630 _$E288
// FUNCTION: STBC 0x00666640 _$E287
// FUNCTION: STBC 0x00666650 _$E292
// FUNCTION: STBC 0x00666660 _$E291
// FUNCTION: STBC 0x00666670 _$E296
// FUNCTION: STBC 0x00666680 _$E295
// FUNCTION: STBC 0x00666690 _$E300
// FUNCTION: STBC 0x006666a0 _$E299
// FUNCTION: STBC 0x006666b0 _$E306
// FUNCTION: STBC 0x006666c0 _$E305
// FUNCTION: STBC 0x006666d0 _$E311
// FUNCTION: STBC 0x006666e0 _$E310
// FUNCTION: STBC 0x006666f0 _$E316
// FUNCTION: STBC 0x00666700 _$E315
// FUNCTION: STBC 0x00666710 _$E320
// FUNCTION: STBC 0x00666720 _$E319
// FUNCTION: STBC 0x00666730 _$E325
// FUNCTION: STBC 0x00666740 _$E324
// FUNCTION: STBC 0x00666750 _$E329
// FUNCTION: STBC 0x00666760 _$E328
// FUNCTION: STBC 0x00666770 _$E333
// FUNCTION: STBC 0x00666780 _$E332
// FUNCTION: STBC 0x006667c0 _$E338
// FUNCTION: STBC 0x006667d0 _$E337
// FUNCTION: STBC 0x006667e0 _$E342
// FUNCTION: STBC 0x006667f0 _$E341
// FUNCTION: STBC 0x00666800 _$E347
// FUNCTION: STBC 0x00666810 _$E346
// FUNCTION: STBC 0x00666820 _$E351
// FUNCTION: STBC 0x00666830 _$E350
// FUNCTION: STBC 0x00666840 _$E355
// FUNCTION: STBC 0x00666850 _$E354
// FUNCTION: STBC 0x00666860 _$E360
// FUNCTION: STBC 0x00666870 _$E359
// FUNCTION: STBC 0x00666880 _$E365
// FUNCTION: STBC 0x00666890 _$E364
// FUNCTION: STBC 0x006668a0 _$E369
// FUNCTION: STBC 0x006668b0 _$E368
// FUNCTION: STBC 0x006668c0 _$E373
// FUNCTION: STBC 0x006668d0 _$E372
// FUNCTION: STBC 0x006668e0 _$E377
// FUNCTION: STBC 0x006668f0 _$E376
// FUNCTION: STBC 0x00666900 _$E381
// FUNCTION: STBC 0x00666910 _$E380
// FUNCTION: STBC 0x00666920 _$E385
// FUNCTION: STBC 0x00666930 _$E384
// FUNCTION: STBC 0x00666940 _$E389
// FUNCTION: STBC 0x00666950 _$E388
// FUNCTION: STBC 0x00666960 _$E393
// FUNCTION: STBC 0x00666970 _$E392
// FUNCTION: STBC 0x00666980 _$E397
// FUNCTION: STBC 0x00666990 _$E396
// FUNCTION: STBC 0x006669a0 _$E402
// FUNCTION: STBC 0x006669b0 _$E401
// FUNCTION: STBC 0x006669c0 _$E406
// FUNCTION: STBC 0x006669d0 _$E405
// FUNCTION: STBC 0x006669e0 _$E411
// FUNCTION: STBC 0x006669f0 _$E410
// FUNCTION: STBC 0x00666a00 _$E416
// FUNCTION: STBC 0x00666a10 _$E415
// FUNCTION: STBC 0x00666a20 _$E448
// FUNCTION: STBC 0x00666a30 _$E447
// FUNCTION: STBC 0x00666a40 _$E453
// FUNCTION: STBC 0x00666a50 _$E452
// FUNCTION: STBC 0x00666a60 _$E457
// FUNCTION: STBC 0x00666a70 _$E456

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006660b0 _$E32
// FUNCTION: STBC 0x006660c0 _$E29
// FUNCTION: STBC 0x006660d0 _$E31
// FUNCTION: STBC 0x006660e0 _$E30
// FUNCTION: STBC 0x006660f0 _$E38
// FUNCTION: STBC 0x00666100 _$E35
// FUNCTION: STBC 0x00666110 _$E37
// FUNCTION: STBC 0x00666120 _$E36
// FUNCTION: STBC 0x00666790 _$E471
// FUNCTION: STBC 0x006667b0 _$E470

// The camera mode RenderActiveCamera puts the active camera in while the view
// screen shows it (the value of CameraObjectClass's 0xE4; the meaning is open)
// (name invented).
#define VIEWSCREEN_CAMERA_MODE	4

// The class handler table's construction and its destruction at exit.
// FUNCTION: STBC 0x00665c70 _$E463
// FUNCTION: STBC 0x00665c80 _$E459
// FUNCTION: STBC 0x00665c90 _$E462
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
BridgeSet::GetObjType
================
*/
// FUNCTION: STBC 0x00665d00
int BridgeSet::GetObjType( void ) {
	return CT_BRIDGE_SET;
}

/*
================
BridgeSet::IsTypeOf
================
*/
// FUNCTION: STBC 0x00665d10
bool BridgeSet::IsTypeOf( int type ) {
	if ( type == CT_BRIDGE_SET ) {
		return true;
	}
	return SetClass::IsTypeOf( type );
}

/*
================
BridgeSet::GetClassName
================
*/
// FUNCTION: STBC 0x00665d60
char *BridgeSet::GetClassName( void ) {
	return "BridgeSet";
}

/*
================
BridgeSet::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00665d70
char *BridgeSet::GetSwigTypeName( void ) {
	return "_p_BridgeSet";
}

/*
================
BridgeSet::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00665d80
char *BridgeSet::GetPythonClassName( void ) {
	return "BridgeSetPtr";
}

/*
================
BridgeSet::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00665d90
TGEventHandlerTable *BridgeSet::GetClassHandlers( void ) {
	return &classHandlers;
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
