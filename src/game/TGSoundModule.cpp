/*
===============================================================================

	TGSoundModule.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "NiApplication.h"
#include "NiAppWindow.h"

#include "TGMusic.h"
#include "TGMusicFadeEvent.h"
#include "TGEventHandlerTable.h"
#include "TGObject.h"
#include "TGRedbookClass.h"
#include "TGSoundManager.h"
#include "TGSoundModule.h"
#include "TGSoundRegion.h"

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).
// FUNCTION: STBC 0x00709a40 _$E36
// FUNCTION: STBC 0x00709a50 _$E33
// FUNCTION: STBC 0x00709a60 _$E35
// FUNCTION: STBC 0x00709a70 _$E34
// FUNCTION: STBC 0x00709a80 _$E42
// FUNCTION: STBC 0x00709a90 _$E39
// FUNCTION: STBC 0x00709aa0 _$E41
// FUNCTION: STBC 0x00709ab0 _$E40

// The sound module's global: its dynamic initialiser and exit-time destructor, after the locale id's guard and registration.
// FUNCTION: STBC 0x00709c00 _$E496
// FUNCTION: STBC 0x00709c20 _$E495
// FUNCTION: STBC 0x00709670 _$E486
// FUNCTION: STBC 0x00709680 _$E483
// FUNCTION: STBC 0x00709690 _$E485
// FUNCTION: STBC 0x007096a0 _$E484
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00709ac0 _$E75
// FUNCTION: STBC 0x00709ad0 _$E74
// FUNCTION: STBC 0x00709ae0 _$E79
// FUNCTION: STBC 0x00709af0 _$E78
// FUNCTION: STBC 0x00709b00 _$E99
// FUNCTION: STBC 0x00709b10 _$E98
// FUNCTION: STBC 0x00709b20 _$E103
// FUNCTION: STBC 0x00709b30 _$E102
// FUNCTION: STBC 0x00709b40 _$E107
// FUNCTION: STBC 0x00709b50 _$E106
// FUNCTION: STBC 0x00709b60 _$E111
// FUNCTION: STBC 0x00709b70 _$E110
// FUNCTION: STBC 0x00709b80 _$E117
// FUNCTION: STBC 0x00709b90 _$E116
// FUNCTION: STBC 0x00709ba0 _$E128
// FUNCTION: STBC 0x00709bb0 _$E127
// FUNCTION: STBC 0x00709bc0 _$E142
// FUNCTION: STBC 0x00709bd0 _$E141
// FUNCTION: STBC 0x00709be0 _$E147
// FUNCTION: STBC 0x00709bf0 _$E146
// FUNCTION: STBC 0x00709c30 _$E156
// FUNCTION: STBC 0x00709c40 _$E155
// FUNCTION: STBC 0x00709c50 _$E160
// FUNCTION: STBC 0x00709c60 _$E159
// FUNCTION: STBC 0x00709c70 _$E167
// FUNCTION: STBC 0x00709c80 _$E166
// FUNCTION: STBC 0x00709c90 _$E174
// FUNCTION: STBC 0x00709ca0 _$E173
// FUNCTION: STBC 0x00709cb0 _$E184
// FUNCTION: STBC 0x00709cc0 _$E183
// FUNCTION: STBC 0x00709cd0 _$E188
// FUNCTION: STBC 0x00709ce0 _$E187
// FUNCTION: STBC 0x00709cf0 _$E193
// FUNCTION: STBC 0x00709d00 _$E192
// FUNCTION: STBC 0x00709d10 _$E198
// FUNCTION: STBC 0x00709d20 _$E197
// FUNCTION: STBC 0x00709d30 _$E207
// FUNCTION: STBC 0x00709d40 _$E206
// FUNCTION: STBC 0x00709d50 _$E211
// FUNCTION: STBC 0x00709d60 _$E210
// FUNCTION: STBC 0x00709d70 _$E218
// FUNCTION: STBC 0x00709d80 _$E217
// FUNCTION: STBC 0x00709d90 _$E222
// FUNCTION: STBC 0x00709da0 _$E221
// FUNCTION: STBC 0x00709db0 _$E228
// FUNCTION: STBC 0x00709dc0 _$E227
// FUNCTION: STBC 0x00709dd0 _$E232
// FUNCTION: STBC 0x00709de0 _$E231
// FUNCTION: STBC 0x00709df0 _$E236
// FUNCTION: STBC 0x00709e00 _$E235
// FUNCTION: STBC 0x00709e10 _$E240
// FUNCTION: STBC 0x00709e20 _$E239
// FUNCTION: STBC 0x00709e30 _$E244
// FUNCTION: STBC 0x00709e40 _$E243
// FUNCTION: STBC 0x00709e50 _$E248
// FUNCTION: STBC 0x00709e60 _$E247
// FUNCTION: STBC 0x00709e70 _$E252
// FUNCTION: STBC 0x00709e80 _$E251
// FUNCTION: STBC 0x00709e90 _$E256
// FUNCTION: STBC 0x00709ea0 _$E255
// FUNCTION: STBC 0x00709eb0 _$E260
// FUNCTION: STBC 0x00709ec0 _$E259
// FUNCTION: STBC 0x00709ed0 _$E264
// FUNCTION: STBC 0x00709ee0 _$E263
// FUNCTION: STBC 0x00709ef0 _$E269
// FUNCTION: STBC 0x00709f00 _$E268
// FUNCTION: STBC 0x00709f10 _$E274
// FUNCTION: STBC 0x00709f20 _$E273
// FUNCTION: STBC 0x00709f30 _$E278
// FUNCTION: STBC 0x00709f40 _$E277
// FUNCTION: STBC 0x00709f50 _$E283
// FUNCTION: STBC 0x00709f60 _$E282
// FUNCTION: STBC 0x00709f70 _$E287
// FUNCTION: STBC 0x00709f80 _$E286
// FUNCTION: STBC 0x00709f90 _$E291
// FUNCTION: STBC 0x00709fa0 _$E290
// FUNCTION: STBC 0x00709fb0 _$E295
// FUNCTION: STBC 0x00709fc0 _$E294
// FUNCTION: STBC 0x00709fd0 _$E299
// FUNCTION: STBC 0x00709fe0 _$E298
// FUNCTION: STBC 0x00709ff0 _$E304
// FUNCTION: STBC 0x0070a000 _$E303
// FUNCTION: STBC 0x0070a010 _$E308
// FUNCTION: STBC 0x0070a020 _$E307
// FUNCTION: STBC 0x0070a030 _$E312
// FUNCTION: STBC 0x0070a040 _$E311
// FUNCTION: STBC 0x0070a050 _$E316
// FUNCTION: STBC 0x0070a060 _$E315
// FUNCTION: STBC 0x0070a070 _$E322
// FUNCTION: STBC 0x0070a080 _$E321
// FUNCTION: STBC 0x0070a090 _$E327
// FUNCTION: STBC 0x0070a0a0 _$E326
// FUNCTION: STBC 0x0070a0b0 _$E332
// FUNCTION: STBC 0x0070a0c0 _$E331
// FUNCTION: STBC 0x0070a0d0 _$E336
// FUNCTION: STBC 0x0070a0e0 _$E335
// FUNCTION: STBC 0x0070a0f0 _$E341
// FUNCTION: STBC 0x0070a100 _$E340
// FUNCTION: STBC 0x0070a110 _$E345
// FUNCTION: STBC 0x0070a120 _$E344
// FUNCTION: STBC 0x0070a130 _$E349
// FUNCTION: STBC 0x0070a140 _$E348
// FUNCTION: STBC 0x0070a150 _$E354
// FUNCTION: STBC 0x0070a160 _$E353
// FUNCTION: STBC 0x0070a170 _$E358
// FUNCTION: STBC 0x0070a180 _$E357
// FUNCTION: STBC 0x0070a190 _$E363
// FUNCTION: STBC 0x0070a1a0 _$E362
// FUNCTION: STBC 0x0070a1b0 _$E367
// FUNCTION: STBC 0x0070a1c0 _$E366
// FUNCTION: STBC 0x0070a1d0 _$E371
// FUNCTION: STBC 0x0070a1e0 _$E370
// FUNCTION: STBC 0x0070a1f0 _$E376
// FUNCTION: STBC 0x0070a200 _$E375
// FUNCTION: STBC 0x0070a210 _$E381
// FUNCTION: STBC 0x0070a220 _$E380
// FUNCTION: STBC 0x0070a230 _$E385
// FUNCTION: STBC 0x0070a240 _$E384
// FUNCTION: STBC 0x0070a250 _$E389
// FUNCTION: STBC 0x0070a260 _$E388
// FUNCTION: STBC 0x0070a270 _$E394
// FUNCTION: STBC 0x0070a280 _$E393
// FUNCTION: STBC 0x0070a290 _$E398
// FUNCTION: STBC 0x0070a2a0 _$E397
// FUNCTION: STBC 0x0070a2b0 _$E402
// FUNCTION: STBC 0x0070a2c0 _$E401
// FUNCTION: STBC 0x0070a2d0 _$E406
// FUNCTION: STBC 0x0070a2e0 _$E405
// FUNCTION: STBC 0x0070a2f0 _$E410
// FUNCTION: STBC 0x0070a300 _$E409
// FUNCTION: STBC 0x0070a310 _$E419
// FUNCTION: STBC 0x0070a320 _$E418
// FUNCTION: STBC 0x0070a330 _$E424
// FUNCTION: STBC 0x0070a340 _$E423
// FUNCTION: STBC 0x0070a350 _$E428
// FUNCTION: STBC 0x0070a360 _$E427
// FUNCTION: STBC 0x0070a370 _$E433
// FUNCTION: STBC 0x0070a380 _$E432
// FUNCTION: STBC 0x0070a390 _$E438
// FUNCTION: STBC 0x0070a3a0 _$E437
// FUNCTION: STBC 0x0070a3b0 _$E472
// FUNCTION: STBC 0x0070a3c0 _$E471
// FUNCTION: STBC 0x0070a3d0 _$E477
// FUNCTION: STBC 0x0070a3e0 _$E476
// FUNCTION: STBC 0x0070a3f0 _$E481
// FUNCTION: STBC 0x0070a400 _$E480

// DATA: STBC 0x0099b748
TGSoundModule g_kTGSoundModule;		// g_k and the class's name, which fits retail's .bss order

/*
================
TGSoundModule::TGSoundModule
================
*/
// FUNCTION: STBC 0x007096c0
TGSoundModule::TGSoundModule( void ) : TGModule( 0x80000000 ) {
}

// The directory of the Miles files the sound manager starts with (name invented).
#define MILES_DIRECTORY		"./data/Miles"

/*
================
TGSoundModule::Initialize

The startup: the classes, the handler names, then the sound manager on
the application's window (the render window when windowed).
================
*/
// FUNCTION: STBC 0x007096e0
void TGSoundModule::Initialize( void ) {
	RegisterClasses();
	RegisterHandlerNames();

	NiApplication *application = NiApplication::application;
	HWND window;
	if ( application->GetFullscreen() ) {
		window = application->GetWindowReference();
	} else {
		window = application->GetRenderWindowReference();
	}
	g_kSoundManager.Startup( window, MILES_DIRECTORY );
}

/*
================
TGSoundModule::Terminate

At the shutdown: the sound manager shuts down.
================
*/
// FUNCTION: STBC 0x00709730
void TGSoundModule::Terminate( void ) {
	g_kSoundManager.Shutdown();
}

/*
================
TGSoundModule::Load

At each game load: the sound handlers.
================
*/
// FUNCTION: STBC 0x00709740
void TGSoundModule::Load( void ) {
	RegisterHandlers();
}

/*
================
TGSoundModule::Update

The CD player and the music move on each frame.
================
*/
// FUNCTION: STBC 0x00709750
void TGSoundModule::Update( void ) {
	g_kRedbook.UpdateRedbookCD();
	g_kMusicManager.Update();
}

/*
================
TGSoundModule::RegisterClasses

Each class's creator; the manager's and the player's handler tables take
TGEventHandlerObject's as their parent and join the array of the class
tables.
================
*/
// FUNCTION: STBC 0x00709770
void TGSoundModule::RegisterClasses( void ) {
	TGObject::RegisterCreator( CT_SOUND_MANAGER, CreateTGSoundManager );
	TGSoundManager::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
	TGEventHandlerObject::classTables.Add( TGSoundManager::GetClassTable() );

	TGObject::RegisterCreator( CT_MUSIC, CreateTGMusic );
	TGMusic::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
	TGEventHandlerObject::classTables.Add( TGMusic::GetClassTable() );

	TGObject::RegisterCreator( CT_MUSIC_FADE_EVENT, CreateTGMusicFadeEvent );
	TGObject::RegisterCreator( CT_SOUND_REGION, CreateTGSoundRegion );
}

/*
================
TGSoundModule::RegisterHandlerNames

Files the names of the sound manager's and the music's handlers.
================
*/
// FUNCTION: STBC 0x00709a10
void TGSoundModule::RegisterHandlerNames( void ) {
	TGSoundManager::RegisterHandlerNames();
	TGMusic::RegisterHandlerNames();
}

/*
================
TGSoundModule::RegisterHandlers

Files the sound manager's and the music's handlers.
================
*/
// FUNCTION: STBC 0x00709a20
void TGSoundModule::RegisterHandlers( void ) {
	TGSoundManager::RegisterHandlers();
	TGMusic::RegisterHandlers();
}

/*
================
TGSoundModule::PreUnload

Nothing to do before the unload.
================
*/
// FUNCTION: STBC 0x00709a30
void TGSoundModule::PreUnload( void ) {
}

/*
================
TGSoundModule::CreateTGSoundManager
================
*/
// FUNCTION: STBC 0x0070a410
TGObject *TGSoundModule::CreateTGSoundManager( long id ) {
	return new TGSoundManager( id );
}

/*
================
TGSoundModule::CreateTGMusic
================
*/
// FUNCTION: STBC 0x0070aa20
TGObject *TGSoundModule::CreateTGMusic( long id ) {
	return new TGMusic( id );
}

/*
================
TGSoundModule::CreateTGMusicFadeEvent
================
*/
// FUNCTION: STBC 0x0070aea0
TGObject *TGSoundModule::CreateTGMusicFadeEvent( long id ) {
	return new TGMusicFadeEvent( id );
}

/*
================
TGSoundModule::CreateTGSoundRegion
================
*/
// FUNCTION: STBC 0x0070afb0
TGObject *TGSoundModule::CreateTGSoundRegion( long id ) {
	return new TGSoundRegion( id );
}
