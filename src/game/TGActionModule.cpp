/*
===============================================================================

	TGActionModule.cpp

===============================================================================
*/

#include <iostream>
#include "TGAction.h"
#include "TGAnimAction.h"
#include "TGActionManager.h"
#include "TGAnimPosition.h"
#include "TGActionModule.h"
#include "TGConditionAction.h"
#include "TGEventHandlerTable.h"
#include "TGOverlayAction.h"
#include "TGPhonemeAction.h"
#include "TGPhonemeSequence.h"
#include "TGScriptAction.h"
#include "TGSequence.h"
#include "TGSequenceEvent.h"
#include "TGSoundAction.h"
#include "TGTimedAction.h"
#include "PyEmbed.h"
#include "UtopiaApp.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006fc200 _$E36
// FUNCTION: STBC 0x006fc210 _$E33
// FUNCTION: STBC 0x006fc220 _$E35
// FUNCTION: STBC 0x006fc230 _$E34
// FUNCTION: STBC 0x006fc240 _$E42
// FUNCTION: STBC 0x006fc250 _$E39
// FUNCTION: STBC 0x006fc260 _$E41
// FUNCTION: STBC 0x006fc270 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006fc280 _$E98
// FUNCTION: STBC 0x006fc290 _$E97
// FUNCTION: STBC 0x006fc2a0 _$E102
// FUNCTION: STBC 0x006fc2b0 _$E101
// FUNCTION: STBC 0x006fc2c0 _$E106
// FUNCTION: STBC 0x006fc2d0 _$E105
// FUNCTION: STBC 0x006fc2e0 _$E110
// FUNCTION: STBC 0x006fc2f0 _$E109
// FUNCTION: STBC 0x006fc300 _$E114
// FUNCTION: STBC 0x006fc310 _$E113
// FUNCTION: STBC 0x006fc320 _$E120
// FUNCTION: STBC 0x006fc330 _$E119
// FUNCTION: STBC 0x006fc340 _$E125
// FUNCTION: STBC 0x006fc350 _$E124
// FUNCTION: STBC 0x006fc360 _$E129
// FUNCTION: STBC 0x006fc370 _$E128
// FUNCTION: STBC 0x006fc380 _$E146
// FUNCTION: STBC 0x006fc390 _$E145
// FUNCTION: STBC 0x006fc3a0 _$E160
// FUNCTION: STBC 0x006fc3b0 _$E159
// FUNCTION: STBC 0x006fc3c0 _$E165
// FUNCTION: STBC 0x006fc3d0 _$E164
// FUNCTION: STBC 0x006fc3e0 _$E192
// FUNCTION: STBC 0x006fc3f0 _$E191
// FUNCTION: STBC 0x006fc400 _$E205
// FUNCTION: STBC 0x006fc410 _$E204
// FUNCTION: STBC 0x006fc420 _$E217
// FUNCTION: STBC 0x006fc430 _$E216
// FUNCTION: STBC 0x006fc440 _$E224
// FUNCTION: STBC 0x006fc450 _$E223
// FUNCTION: STBC 0x006fc460 _$E234
// FUNCTION: STBC 0x006fc470 _$E233
// FUNCTION: STBC 0x006fc480 _$E238
// FUNCTION: STBC 0x006fc490 _$E237
// FUNCTION: STBC 0x006fc4a0 _$E243
// FUNCTION: STBC 0x006fc4b0 _$E242
// FUNCTION: STBC 0x006fc4c0 _$E248
// FUNCTION: STBC 0x006fc4d0 _$E247
// FUNCTION: STBC 0x006fc4e0 _$E257
// FUNCTION: STBC 0x006fc4f0 _$E256
// FUNCTION: STBC 0x006fc500 _$E261
// FUNCTION: STBC 0x006fc510 _$E260
// FUNCTION: STBC 0x006fc520 _$E268
// FUNCTION: STBC 0x006fc530 _$E267
// FUNCTION: STBC 0x006fc540 _$E272
// FUNCTION: STBC 0x006fc550 _$E271
// FUNCTION: STBC 0x006fc560 _$E278
// FUNCTION: STBC 0x006fc570 _$E277
// FUNCTION: STBC 0x006fc580 _$E282
// FUNCTION: STBC 0x006fc590 _$E281
// FUNCTION: STBC 0x006fc5a0 _$E286
// FUNCTION: STBC 0x006fc5b0 _$E285
// FUNCTION: STBC 0x006fc5c0 _$E290
// FUNCTION: STBC 0x006fc5d0 _$E289
// FUNCTION: STBC 0x006fc5e0 _$E294
// FUNCTION: STBC 0x006fc5f0 _$E293
// FUNCTION: STBC 0x006fc600 _$E298
// FUNCTION: STBC 0x006fc610 _$E297
// FUNCTION: STBC 0x006fc620 _$E302
// FUNCTION: STBC 0x006fc630 _$E301
// FUNCTION: STBC 0x006fc640 _$E306
// FUNCTION: STBC 0x006fc650 _$E305
// FUNCTION: STBC 0x006fc660 _$E310
// FUNCTION: STBC 0x006fc670 _$E309
// FUNCTION: STBC 0x006fc680 _$E314
// FUNCTION: STBC 0x006fc690 _$E313
// FUNCTION: STBC 0x006fc6a0 _$E319
// FUNCTION: STBC 0x006fc6b0 _$E318
// FUNCTION: STBC 0x006fc6c0 _$E324
// FUNCTION: STBC 0x006fc6d0 _$E323
// FUNCTION: STBC 0x006fc6e0 _$E328
// FUNCTION: STBC 0x006fc6f0 _$E327
// FUNCTION: STBC 0x006fc700 _$E333
// FUNCTION: STBC 0x006fc710 _$E332
// FUNCTION: STBC 0x006fc720 _$E337
// FUNCTION: STBC 0x006fc730 _$E336
// FUNCTION: STBC 0x006fc740 _$E341
// FUNCTION: STBC 0x006fc750 _$E340
// FUNCTION: STBC 0x006fc760 _$E345
// FUNCTION: STBC 0x006fc770 _$E344
// FUNCTION: STBC 0x006fc780 _$E349
// FUNCTION: STBC 0x006fc790 _$E348
// FUNCTION: STBC 0x006fc7a0 _$E354
// FUNCTION: STBC 0x006fc7b0 _$E353
// FUNCTION: STBC 0x006fc7c0 _$E358
// FUNCTION: STBC 0x006fc7d0 _$E357
// FUNCTION: STBC 0x006fc7e0 _$E362
// FUNCTION: STBC 0x006fc7f0 _$E361
// FUNCTION: STBC 0x006fc800 _$E366
// FUNCTION: STBC 0x006fc810 _$E365
// FUNCTION: STBC 0x006fc820 _$E372
// FUNCTION: STBC 0x006fc830 _$E371
// FUNCTION: STBC 0x006fc840 _$E377
// FUNCTION: STBC 0x006fc850 _$E376
// FUNCTION: STBC 0x006fc860 _$E382
// FUNCTION: STBC 0x006fc870 _$E381
// FUNCTION: STBC 0x006fc880 _$E386
// FUNCTION: STBC 0x006fc890 _$E385
// FUNCTION: STBC 0x006fc8a0 _$E391
// FUNCTION: STBC 0x006fc8b0 _$E390
// FUNCTION: STBC 0x006fc8c0 _$E395
// FUNCTION: STBC 0x006fc8d0 _$E394
// FUNCTION: STBC 0x006fc8e0 _$E399
// FUNCTION: STBC 0x006fc8f0 _$E398
// FUNCTION: STBC 0x006fc900 _$E404
// FUNCTION: STBC 0x006fc910 _$E403
// FUNCTION: STBC 0x006fc920 _$E408
// FUNCTION: STBC 0x006fc930 _$E407
// FUNCTION: STBC 0x006fc940 _$E413
// FUNCTION: STBC 0x006fc950 _$E412
// FUNCTION: STBC 0x006fc960 _$E417
// FUNCTION: STBC 0x006fc970 _$E416
// FUNCTION: STBC 0x006fc980 _$E421
// FUNCTION: STBC 0x006fc990 _$E420
// FUNCTION: STBC 0x006fc9a0 _$E426
// FUNCTION: STBC 0x006fc9b0 _$E425
// FUNCTION: STBC 0x006fc9c0 _$E430
// FUNCTION: STBC 0x006fc9d0 _$E429
// FUNCTION: STBC 0x006fc9e0 _$E434
// FUNCTION: STBC 0x006fc9f0 _$E433
// FUNCTION: STBC 0x006fca00 _$E439
// FUNCTION: STBC 0x006fca10 _$E438
// FUNCTION: STBC 0x006fca20 _$E443
// FUNCTION: STBC 0x006fca30 _$E442
// FUNCTION: STBC 0x006fca40 _$E447
// FUNCTION: STBC 0x006fca50 _$E446
// FUNCTION: STBC 0x006fca60 _$E451
// FUNCTION: STBC 0x006fca70 _$E450
// FUNCTION: STBC 0x006fca80 _$E455
// FUNCTION: STBC 0x006fca90 _$E454
// FUNCTION: STBC 0x006fcaa0 _$E464
// FUNCTION: STBC 0x006fcab0 _$E463
// FUNCTION: STBC 0x006fcac0 _$E469
// FUNCTION: STBC 0x006fcad0 _$E468
// FUNCTION: STBC 0x006fcae0 _$E473
// FUNCTION: STBC 0x006fcaf0 _$E472
// FUNCTION: STBC 0x006fcb00 _$E478
// FUNCTION: STBC 0x006fcb10 _$E477
// FUNCTION: STBC 0x006fcb20 _$E483
// FUNCTION: STBC 0x006fcb30 _$E482

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006fdaf0 _$E512
// FUNCTION: STBC 0x006fdb10 _$E511

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x006fcb40 _$E502
// FUNCTION: STBC 0x006fcb80 _$E501
// FUNCTION: STBC 0x006fcb90 _$E500
// FUNCTION: STBC 0x006fcb50 _$E499

// DATA: STBC 0x0099aeb0
TGActionModule actionModule;		// invented name

/*
================
TGActionModule::Initialize

The startup: the classes, the handler names and the Python method of
TGConditionAction.
================
*/
// FUNCTION: STBC 0x006fcbb0
void TGActionModule::Initialize( void ) {
	RegisterClasses();
	RegisterHandlerNames();
	PyEmbed::AddClassMethod( TGConditionAction_SetEvaluationFunction, "TGConditionAction", "SetEvaluationFunction" );
	g_kTGActionManager.Unknown6FEBA0();
}

/*
================
TGActionModule::RegisterClasses

Files the creator of each action class by its class type, and links the
action manager's handler table under TGEventHandlerObject's.
================
*/
// FUNCTION: STBC 0x006fcbf0
void TGActionModule::RegisterClasses( void ) {
	TGObject::RegisterCreator( CT_TG_ACTION_MANAGER, CreateTGActionManager );
	TGObject::RegisterCreator( CT_TG_ACTION, CreateTGAction );
	TGObject::RegisterCreator( CT_TG_SEQUENCE, CreateTGSequence );
	TGObject::RegisterCreator( CT_TG_TIMED_ACTION, CreateTGTimedAction );
	TGObject::RegisterCreator( CT_TG_ANIM_ACTION, CreateTGAnimAction );
	TGObject::RegisterCreator( CT_TG_SCRIPT_ACTION, CreateTGScriptAction );
	TGObject::RegisterCreator( CT_TG_ANIM_POSITION, CreateTGAnimPosition );
	TGObject::RegisterCreator( CT_TG_CONDITION_ACTION, CreateTGConditionAction );
	TGObject::RegisterCreator( CT_TG_PHONEME_ACTION, CreateTGPhonemeAction );
	TGObject::RegisterCreator( CT_TG_OVERLAY_ACTION, CreateTGOverlayAction );
	TGObject::RegisterCreator( CT_TG_PHONEME_SEQUENCE, CreateTGPhonemeSequence );
	TGObject::RegisterCreator( CT_TG_SOUND_ACTION, CreateTGSoundAction );

	TGActionManager::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
	TGEventHandlerObject::classTables.Add( TGActionManager::GetClassTable() );

	TGObject::RegisterCreator( CT_TG_SEQUENCE_EVENT, CreateTGSequenceEvent );
}

/*
================
TGActionModule::CreateTGAction

The creators the load calls by class type: each builds an empty object
of its class with the saved ID.
================
*/
// FUNCTION: STBC 0x006fcec0
TGObject *TGActionModule::CreateTGAction( long id ) {
	return new TGAction( id );
}

/*
================
TGActionModule::CreateTGActionManager
================
*/
// FUNCTION: STBC 0x006fcef0
TGObject *TGActionModule::CreateTGActionManager( long id ) {
	return new TGActionManager( id );
}

/*
================
TGActionModule::CreateTGSequence
================
*/
// FUNCTION: STBC 0x006fd090
TGObject *TGActionModule::CreateTGSequence( long id ) {
	return new TGSequence( id );
}

/*
================
TGActionModule::CreateTGSequenceEvent
================
*/
// FUNCTION: STBC 0x006fd0c0
TGObject *TGActionModule::CreateTGSequenceEvent( long id ) {
	return new TGSequenceEvent( id );
}

/*
================
TGActionModule::CreateTGConditionAction
================
*/
// FUNCTION: STBC 0x006fd110
TGObject *TGActionModule::CreateTGConditionAction( long id ) {
	return new TGConditionAction( id );
}

/*
================
TGActionModule::CreateTGScriptAction
================
*/
// FUNCTION: STBC 0x006fd240
TGObject *TGActionModule::CreateTGScriptAction( long id ) {
	return new TGScriptAction( id );
}

/*
================
TGActionModule::CreateTGTimedAction
================
*/
// FUNCTION: STBC 0x006fd2a0
TGObject *TGActionModule::CreateTGTimedAction( long id ) {
	return new TGTimedAction( id );
}

/*
================
TGActionModule::CreateTGAnimAction
================
*/
// FUNCTION: STBC 0x006fd2d0
TGObject *TGActionModule::CreateTGAnimAction( long id ) {
	return new TGAnimAction( id );
}

/*
================
TGActionModule::CreateTGAnimPosition
================
*/
// FUNCTION: STBC 0x006fd3d0
TGObject *TGActionModule::CreateTGAnimPosition( long id ) {
	return new TGAnimPosition( id );
}

/*
================
TGActionModule::CreateTGSoundAction
================
*/
// FUNCTION: STBC 0x006fd4c0
TGObject *TGActionModule::CreateTGSoundAction( long id ) {
	return new TGSoundAction( id );
}

/*
================
TGActionModule::CreateTGPhonemeAction
================
*/
// FUNCTION: STBC 0x006fd5b0
TGObject *TGActionModule::CreateTGPhonemeAction( long id ) {
	return new TGPhonemeAction( id );
}

/*
================
TGActionModule::CreateTGPhonemeSequence
================
*/
// FUNCTION: STBC 0x006fd710
TGObject *TGActionModule::CreateTGPhonemeSequence( long id ) {
	return new TGPhonemeSequence( id );
}

/*
================
TGActionModule::CreateTGOverlayAction
================
*/
// FUNCTION: STBC 0x006fd890
TGObject *TGActionModule::CreateTGOverlayAction( long id ) {
	return new TGOverlayAction( id );
}

/*
================
TGActionModule::RegisterHandlerNames

Files the names of the action manager's event handlers.
================
*/
// FUNCTION: STBC 0x006fd9f0
void TGActionModule::RegisterHandlerNames( void ) {
	TGActionManager::RegisterHandlerNames();
}

/*
================
TGActionModule::RegisterHandlers

Files the action manager's event handlers.
================
*/
// FUNCTION: STBC 0x006fda00
void TGActionModule::RegisterHandlers( void ) {
	TGActionManager::RegisterHandlers();
}

/*
================
TGActionModule::Load

At each game load: the action manager's handlers.
================
*/
// FUNCTION: STBC 0x006fda10
void TGActionModule::Load( void ) {
	RegisterHandlers();
}

/*
================
TGActionModule::Update

The phoneme sequences advance by the frame's game time, at most the
time rate.
================
*/
// FUNCTION: STBC 0x006fda20
void TGActionModule::Update( void ) {
	TGPhonemeSequence::UpdateAll( UtopiaApp::GetApp()->GetGameFrameStep() );
}

/*
================
TGActionModule::Unload

At each game unload: deletes the live actions.
================
*/
// FUNCTION: STBC 0x006fda70
void TGActionModule::Unload( void ) {
	g_kTGActionManager.DeleteAllActions();
	g_kTGActionManager.Unknown6FEBA0();
}

/*
================
TGActionModule::Terminate

At the shutdown: deletes the live actions.
================
*/
// FUNCTION: STBC 0x006fda90
void TGActionModule::Terminate( void ) {
	g_kTGActionManager.DeleteAllActions();
}
