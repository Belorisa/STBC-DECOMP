/*
===============================================================================

	TGSoundModule.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "NiApplication.h"
#include "NiAppWindow.h"

// windows.h renames GetClassName, a TGObject member, to GetClassNameA.
#undef GetClassName

#include "TGMusic.h"
#include "TGMusicFadeEvent.h"
#include "TGEventHandlerTable.h"
#include "TGObject.h"
#include "TGRedbookClass.h"
#include "TGSoundManager.h"
#include "TGSoundModule.h"
#include "TGSoundRegion.h"

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).
// FUNCTION: STBC 0x00709a40 _$E32
// FUNCTION: STBC 0x00709a50 _$E29
// FUNCTION: STBC 0x00709a60 _$E31
// FUNCTION: STBC 0x00709a70 _$E30
// FUNCTION: STBC 0x00709a80 _$E38
// FUNCTION: STBC 0x00709a90 _$E35
// FUNCTION: STBC 0x00709aa0 _$E37
// FUNCTION: STBC 0x00709ab0 _$E36

// The sound module's global: its dynamic initialiser and exit-time destructor, after the locale id's guard and registration.
// FUNCTION: STBC 0x00709c00 _$E464
// FUNCTION: STBC 0x00709c20 _$E463
// FUNCTION: STBC 0x00709670 _$E456
// FUNCTION: STBC 0x00709680 _$E453
// FUNCTION: STBC 0x00709690 _$E455
// FUNCTION: STBC 0x007096a0 _$E454
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00709ac0 _$E68
// FUNCTION: STBC 0x00709ad0 _$E67
// FUNCTION: STBC 0x00709ae0 _$E72
// FUNCTION: STBC 0x00709af0 _$E71
// FUNCTION: STBC 0x00709b00 _$E76
// FUNCTION: STBC 0x00709b10 _$E75
// FUNCTION: STBC 0x00709b20 _$E80
// FUNCTION: STBC 0x00709b30 _$E79
// FUNCTION: STBC 0x00709b40 _$E84
// FUNCTION: STBC 0x00709b50 _$E83
// FUNCTION: STBC 0x00709b60 _$E88
// FUNCTION: STBC 0x00709b70 _$E87
// FUNCTION: STBC 0x00709b80 _$E110
// FUNCTION: STBC 0x00709b90 _$E109
// FUNCTION: STBC 0x00709ba0 _$E117
// FUNCTION: STBC 0x00709bb0 _$E116
// FUNCTION: STBC 0x00709bc0 _$E130
// FUNCTION: STBC 0x00709bd0 _$E129
// FUNCTION: STBC 0x00709be0 _$E135
// FUNCTION: STBC 0x00709bf0 _$E134
// FUNCTION: STBC 0x00709c30 _$E142
// FUNCTION: STBC 0x00709c40 _$E141
// FUNCTION: STBC 0x00709c50 _$E146
// FUNCTION: STBC 0x00709c60 _$E145
// FUNCTION: STBC 0x00709c70 _$E150
// FUNCTION: STBC 0x00709c80 _$E149
// FUNCTION: STBC 0x00709c90 _$E157
// FUNCTION: STBC 0x00709ca0 _$E156
// FUNCTION: STBC 0x00709cb0 _$E167
// FUNCTION: STBC 0x00709cc0 _$E166
// FUNCTION: STBC 0x00709cd0 _$E171
// FUNCTION: STBC 0x00709ce0 _$E170
// FUNCTION: STBC 0x00709cf0 _$E176
// FUNCTION: STBC 0x00709d00 _$E175
// FUNCTION: STBC 0x00709d10 _$E188
// FUNCTION: STBC 0x00709d20 _$E187
// FUNCTION: STBC 0x00709d30 _$E192
// FUNCTION: STBC 0x00709d40 _$E191
// FUNCTION: STBC 0x00709d50 _$E196
// FUNCTION: STBC 0x00709d60 _$E195
// FUNCTION: STBC 0x00709d70 _$E203
// FUNCTION: STBC 0x00709d80 _$E202
// FUNCTION: STBC 0x00709d90 _$E207
// FUNCTION: STBC 0x00709da0 _$E206
// FUNCTION: STBC 0x00709db0 _$E213
// FUNCTION: STBC 0x00709dc0 _$E212
// FUNCTION: STBC 0x00709dd0 _$E217
// FUNCTION: STBC 0x00709de0 _$E216
// FUNCTION: STBC 0x00709df0 _$E221
// FUNCTION: STBC 0x00709e00 _$E220
// FUNCTION: STBC 0x00709e10 _$E225
// FUNCTION: STBC 0x00709e20 _$E224
// FUNCTION: STBC 0x00709e30 _$E229
// FUNCTION: STBC 0x00709e40 _$E228
// FUNCTION: STBC 0x00709e50 _$E233
// FUNCTION: STBC 0x00709e60 _$E232
// FUNCTION: STBC 0x00709e70 _$E237
// FUNCTION: STBC 0x00709e80 _$E236
// FUNCTION: STBC 0x00709e90 _$E241
// FUNCTION: STBC 0x00709ea0 _$E240
// FUNCTION: STBC 0x00709eb0 _$E245
// FUNCTION: STBC 0x00709ec0 _$E244
// FUNCTION: STBC 0x00709ed0 _$E249
// FUNCTION: STBC 0x00709ee0 _$E248
// FUNCTION: STBC 0x00709ef0 _$E253
// FUNCTION: STBC 0x00709f00 _$E252
// FUNCTION: STBC 0x00709f10 _$E258
// FUNCTION: STBC 0x00709f20 _$E257
// FUNCTION: STBC 0x00709f30 _$E262
// FUNCTION: STBC 0x00709f40 _$E261
// FUNCTION: STBC 0x00709f50 _$E267
// FUNCTION: STBC 0x00709f60 _$E266
// FUNCTION: STBC 0x00709f70 _$E271
// FUNCTION: STBC 0x00709f80 _$E270
// FUNCTION: STBC 0x00709f90 _$E275
// FUNCTION: STBC 0x00709fa0 _$E274
// FUNCTION: STBC 0x00709fb0 _$E279
// FUNCTION: STBC 0x00709fc0 _$E278
// FUNCTION: STBC 0x00709fd0 _$E283
// FUNCTION: STBC 0x00709fe0 _$E282
// FUNCTION: STBC 0x00709ff0 _$E288
// FUNCTION: STBC 0x0070a000 _$E287
// FUNCTION: STBC 0x0070a010 _$E292
// FUNCTION: STBC 0x0070a020 _$E291
// FUNCTION: STBC 0x0070a030 _$E296
// FUNCTION: STBC 0x0070a040 _$E295
// FUNCTION: STBC 0x0070a050 _$E300
// FUNCTION: STBC 0x0070a060 _$E299
// FUNCTION: STBC 0x0070a070 _$E306
// FUNCTION: STBC 0x0070a080 _$E305
// FUNCTION: STBC 0x0070a090 _$E311
// FUNCTION: STBC 0x0070a0a0 _$E310
// FUNCTION: STBC 0x0070a0b0 _$E316
// FUNCTION: STBC 0x0070a0c0 _$E315
// FUNCTION: STBC 0x0070a0d0 _$E320
// FUNCTION: STBC 0x0070a0e0 _$E319
// FUNCTION: STBC 0x0070a0f0 _$E325
// FUNCTION: STBC 0x0070a100 _$E324
// FUNCTION: STBC 0x0070a110 _$E329
// FUNCTION: STBC 0x0070a120 _$E328
// FUNCTION: STBC 0x0070a130 _$E333
// FUNCTION: STBC 0x0070a140 _$E332
// FUNCTION: STBC 0x0070a150 _$E338
// FUNCTION: STBC 0x0070a160 _$E337
// FUNCTION: STBC 0x0070a170 _$E342
// FUNCTION: STBC 0x0070a180 _$E341
// FUNCTION: STBC 0x0070a190 _$E347
// FUNCTION: STBC 0x0070a1a0 _$E346
// FUNCTION: STBC 0x0070a1b0 _$E351
// FUNCTION: STBC 0x0070a1c0 _$E350
// FUNCTION: STBC 0x0070a1d0 _$E355
// FUNCTION: STBC 0x0070a1e0 _$E354
// FUNCTION: STBC 0x0070a1f0 _$E360
// FUNCTION: STBC 0x0070a200 _$E359
// FUNCTION: STBC 0x0070a210 _$E365
// FUNCTION: STBC 0x0070a220 _$E364
// FUNCTION: STBC 0x0070a230 _$E369
// FUNCTION: STBC 0x0070a240 _$E368
// FUNCTION: STBC 0x0070a250 _$E373
// FUNCTION: STBC 0x0070a260 _$E372
// FUNCTION: STBC 0x0070a270 _$E377
// FUNCTION: STBC 0x0070a280 _$E376
// FUNCTION: STBC 0x0070a290 _$E381
// FUNCTION: STBC 0x0070a2a0 _$E380
// FUNCTION: STBC 0x0070a2b0 _$E385
// FUNCTION: STBC 0x0070a2c0 _$E384
// FUNCTION: STBC 0x0070a2d0 _$E389
// FUNCTION: STBC 0x0070a2e0 _$E388
// FUNCTION: STBC 0x0070a2f0 _$E393
// FUNCTION: STBC 0x0070a300 _$E392
// FUNCTION: STBC 0x0070a310 _$E397
// FUNCTION: STBC 0x0070a320 _$E396
// FUNCTION: STBC 0x0070a330 _$E402
// FUNCTION: STBC 0x0070a340 _$E401
// FUNCTION: STBC 0x0070a350 _$E406
// FUNCTION: STBC 0x0070a360 _$E405
// FUNCTION: STBC 0x0070a370 _$E411
// FUNCTION: STBC 0x0070a380 _$E410
// FUNCTION: STBC 0x0070a390 _$E416
// FUNCTION: STBC 0x0070a3a0 _$E415
// FUNCTION: STBC 0x0070a3b0 _$E442
// FUNCTION: STBC 0x0070a3c0 _$E441
// FUNCTION: STBC 0x0070a3d0 _$E447
// FUNCTION: STBC 0x0070a3e0 _$E446
// FUNCTION: STBC 0x0070a3f0 _$E451
// FUNCTION: STBC 0x0070a400 _$E450

// DATA: STBC 0x0099b748
TGSoundModule soundModule;		// invented name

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
