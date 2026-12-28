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
// FUNCTION: STBC 0x006fc200 _$E32
// FUNCTION: STBC 0x006fc210 _$E29
// FUNCTION: STBC 0x006fc220 _$E31
// FUNCTION: STBC 0x006fc230 _$E30
// FUNCTION: STBC 0x006fc240 _$E38
// FUNCTION: STBC 0x006fc250 _$E35
// FUNCTION: STBC 0x006fc260 _$E37
// FUNCTION: STBC 0x006fc270 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006fc280 _$E75
// FUNCTION: STBC 0x006fc290 _$E74
// FUNCTION: STBC 0x006fc2a0 _$E79
// FUNCTION: STBC 0x006fc2b0 _$E78
// FUNCTION: STBC 0x006fc2c0 _$E83
// FUNCTION: STBC 0x006fc2d0 _$E82
// FUNCTION: STBC 0x006fc2e0 _$E87
// FUNCTION: STBC 0x006fc2f0 _$E86
// FUNCTION: STBC 0x006fc300 _$E91
// FUNCTION: STBC 0x006fc310 _$E90
// FUNCTION: STBC 0x006fc320 _$E113
// FUNCTION: STBC 0x006fc330 _$E112
// FUNCTION: STBC 0x006fc340 _$E118
// FUNCTION: STBC 0x006fc350 _$E117
// FUNCTION: STBC 0x006fc360 _$E122
// FUNCTION: STBC 0x006fc370 _$E121
// FUNCTION: STBC 0x006fc380 _$E137
// FUNCTION: STBC 0x006fc390 _$E136
// FUNCTION: STBC 0x006fc3a0 _$E150
// FUNCTION: STBC 0x006fc3b0 _$E149
// FUNCTION: STBC 0x006fc3c0 _$E155
// FUNCTION: STBC 0x006fc3d0 _$E154
// FUNCTION: STBC 0x006fc3e0 _$E186
// FUNCTION: STBC 0x006fc3f0 _$E185
// FUNCTION: STBC 0x006fc400 _$E193
// FUNCTION: STBC 0x006fc410 _$E192
// FUNCTION: STBC 0x006fc420 _$E197
// FUNCTION: STBC 0x006fc430 _$E196
// FUNCTION: STBC 0x006fc440 _$E204
// FUNCTION: STBC 0x006fc450 _$E203
// FUNCTION: STBC 0x006fc460 _$E220
// FUNCTION: STBC 0x006fc470 _$E219
// FUNCTION: STBC 0x006fc480 _$E224
// FUNCTION: STBC 0x006fc490 _$E223
// FUNCTION: STBC 0x006fc4a0 _$E229
// FUNCTION: STBC 0x006fc4b0 _$E228
// FUNCTION: STBC 0x006fc4c0 _$E237
// FUNCTION: STBC 0x006fc4d0 _$E236
// FUNCTION: STBC 0x006fc4e0 _$E241
// FUNCTION: STBC 0x006fc4f0 _$E240
// FUNCTION: STBC 0x006fc500 _$E245
// FUNCTION: STBC 0x006fc510 _$E244
// FUNCTION: STBC 0x006fc520 _$E252
// FUNCTION: STBC 0x006fc530 _$E251
// FUNCTION: STBC 0x006fc540 _$E256
// FUNCTION: STBC 0x006fc550 _$E255
// FUNCTION: STBC 0x006fc560 _$E262
// FUNCTION: STBC 0x006fc570 _$E261
// FUNCTION: STBC 0x006fc580 _$E266
// FUNCTION: STBC 0x006fc590 _$E265
// FUNCTION: STBC 0x006fc5a0 _$E270
// FUNCTION: STBC 0x006fc5b0 _$E269
// FUNCTION: STBC 0x006fc5c0 _$E274
// FUNCTION: STBC 0x006fc5d0 _$E273
// FUNCTION: STBC 0x006fc5e0 _$E278
// FUNCTION: STBC 0x006fc5f0 _$E277
// FUNCTION: STBC 0x006fc600 _$E282
// FUNCTION: STBC 0x006fc610 _$E281
// FUNCTION: STBC 0x006fc620 _$E286
// FUNCTION: STBC 0x006fc630 _$E285
// FUNCTION: STBC 0x006fc640 _$E290
// FUNCTION: STBC 0x006fc650 _$E289
// FUNCTION: STBC 0x006fc660 _$E294
// FUNCTION: STBC 0x006fc670 _$E293
// FUNCTION: STBC 0x006fc680 _$E298
// FUNCTION: STBC 0x006fc690 _$E297
// FUNCTION: STBC 0x006fc6a0 _$E302
// FUNCTION: STBC 0x006fc6b0 _$E301
// FUNCTION: STBC 0x006fc6c0 _$E307
// FUNCTION: STBC 0x006fc6d0 _$E306
// FUNCTION: STBC 0x006fc6e0 _$E311
// FUNCTION: STBC 0x006fc6f0 _$E310
// FUNCTION: STBC 0x006fc700 _$E316
// FUNCTION: STBC 0x006fc710 _$E315
// FUNCTION: STBC 0x006fc720 _$E320
// FUNCTION: STBC 0x006fc730 _$E319
// FUNCTION: STBC 0x006fc740 _$E324
// FUNCTION: STBC 0x006fc750 _$E323
// FUNCTION: STBC 0x006fc760 _$E328
// FUNCTION: STBC 0x006fc770 _$E327
// FUNCTION: STBC 0x006fc780 _$E332
// FUNCTION: STBC 0x006fc790 _$E331
// FUNCTION: STBC 0x006fc7a0 _$E337
// FUNCTION: STBC 0x006fc7b0 _$E336
// FUNCTION: STBC 0x006fc7c0 _$E341
// FUNCTION: STBC 0x006fc7d0 _$E340
// FUNCTION: STBC 0x006fc7e0 _$E345
// FUNCTION: STBC 0x006fc7f0 _$E344
// FUNCTION: STBC 0x006fc800 _$E349
// FUNCTION: STBC 0x006fc810 _$E348
// FUNCTION: STBC 0x006fc820 _$E355
// FUNCTION: STBC 0x006fc830 _$E354
// FUNCTION: STBC 0x006fc840 _$E360
// FUNCTION: STBC 0x006fc850 _$E359
// FUNCTION: STBC 0x006fc860 _$E365
// FUNCTION: STBC 0x006fc870 _$E364
// FUNCTION: STBC 0x006fc880 _$E369
// FUNCTION: STBC 0x006fc890 _$E368
// FUNCTION: STBC 0x006fc8a0 _$E374
// FUNCTION: STBC 0x006fc8b0 _$E373
// FUNCTION: STBC 0x006fc8c0 _$E378
// FUNCTION: STBC 0x006fc8d0 _$E377
// FUNCTION: STBC 0x006fc8e0 _$E382
// FUNCTION: STBC 0x006fc8f0 _$E381
// FUNCTION: STBC 0x006fc900 _$E387
// FUNCTION: STBC 0x006fc910 _$E386
// FUNCTION: STBC 0x006fc920 _$E391
// FUNCTION: STBC 0x006fc930 _$E390
// FUNCTION: STBC 0x006fc940 _$E396
// FUNCTION: STBC 0x006fc950 _$E395
// FUNCTION: STBC 0x006fc960 _$E400
// FUNCTION: STBC 0x006fc970 _$E399
// FUNCTION: STBC 0x006fc980 _$E404
// FUNCTION: STBC 0x006fc990 _$E403
// FUNCTION: STBC 0x006fc9a0 _$E409
// FUNCTION: STBC 0x006fc9b0 _$E408
// FUNCTION: STBC 0x006fc9c0 _$E413
// FUNCTION: STBC 0x006fc9d0 _$E412
// FUNCTION: STBC 0x006fc9e0 _$E417
// FUNCTION: STBC 0x006fc9f0 _$E416
// FUNCTION: STBC 0x006fca00 _$E421
// FUNCTION: STBC 0x006fca10 _$E420
// FUNCTION: STBC 0x006fca20 _$E425
// FUNCTION: STBC 0x006fca30 _$E424
// FUNCTION: STBC 0x006fca40 _$E429
// FUNCTION: STBC 0x006fca50 _$E428
// FUNCTION: STBC 0x006fca60 _$E433
// FUNCTION: STBC 0x006fca70 _$E432
// FUNCTION: STBC 0x006fca80 _$E437
// FUNCTION: STBC 0x006fca90 _$E436
// FUNCTION: STBC 0x006fcaa0 _$E441
// FUNCTION: STBC 0x006fcab0 _$E440
// FUNCTION: STBC 0x006fcac0 _$E446
// FUNCTION: STBC 0x006fcad0 _$E445
// FUNCTION: STBC 0x006fcae0 _$E450
// FUNCTION: STBC 0x006fcaf0 _$E449
// FUNCTION: STBC 0x006fcb00 _$E455
// FUNCTION: STBC 0x006fcb10 _$E454
// FUNCTION: STBC 0x006fcb20 _$E460
// FUNCTION: STBC 0x006fcb30 _$E459

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006fdaf0 _$E473
// FUNCTION: STBC 0x006fdb10 _$E472

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x006fcb40 _$E465
// FUNCTION: STBC 0x006fcb50 _$E462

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
