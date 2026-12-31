/*
===============================================================================

	PhaserSystem.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "PhaserSystem.h"
#include "PhaserBank.h"
#include "ObjectClass.h"
#include "StartFiringEvent.h"
#include "UtopiaModule.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005742b0 _$E36
// FUNCTION: STBC 0x005742c0 _$E33
// FUNCTION: STBC 0x005742d0 _$E35
// FUNCTION: STBC 0x005742e0 _$E34
// FUNCTION: STBC 0x005742f0 _$E42
// FUNCTION: STBC 0x00574300 _$E39
// FUNCTION: STBC 0x00574310 _$E41
// FUNCTION: STBC 0x00574320 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00574330 _$E87
// FUNCTION: STBC 0x00574340 _$E86
// FUNCTION: STBC 0x00574350 _$E91
// FUNCTION: STBC 0x00574360 _$E90
// FUNCTION: STBC 0x00574370 _$E111
// FUNCTION: STBC 0x00574380 _$E110
// FUNCTION: STBC 0x00574390 _$E115
// FUNCTION: STBC 0x005743a0 _$E114
// FUNCTION: STBC 0x005743b0 _$E119
// FUNCTION: STBC 0x005743c0 _$E118
// FUNCTION: STBC 0x005743d0 _$E123
// FUNCTION: STBC 0x005743e0 _$E122
// FUNCTION: STBC 0x005743f0 _$E129
// FUNCTION: STBC 0x00574400 _$E128
// FUNCTION: STBC 0x00574410 _$E140
// FUNCTION: STBC 0x00574420 _$E139
// FUNCTION: STBC 0x00574430 _$E154
// FUNCTION: STBC 0x00574440 _$E153
// FUNCTION: STBC 0x00574450 _$E159
// FUNCTION: STBC 0x00574460 _$E158
// FUNCTION: STBC 0x00574470 _$E168
// FUNCTION: STBC 0x00574480 _$E167
// FUNCTION: STBC 0x00574490 _$E172
// FUNCTION: STBC 0x005744a0 _$E171
// FUNCTION: STBC 0x005744b0 _$E179
// FUNCTION: STBC 0x005744c0 _$E178
// FUNCTION: STBC 0x005744d0 _$E186
// FUNCTION: STBC 0x005744e0 _$E185
// FUNCTION: STBC 0x005744f0 _$E196
// FUNCTION: STBC 0x00574500 _$E195
// FUNCTION: STBC 0x00574510 _$E200
// FUNCTION: STBC 0x00574520 _$E199
// FUNCTION: STBC 0x00574530 _$E205
// FUNCTION: STBC 0x00574540 _$E204
// FUNCTION: STBC 0x00574550 _$E210
// FUNCTION: STBC 0x00574560 _$E209
// FUNCTION: STBC 0x00574570 _$E219
// FUNCTION: STBC 0x00574580 _$E218
// FUNCTION: STBC 0x00574590 _$E223
// FUNCTION: STBC 0x005745a0 _$E222
// FUNCTION: STBC 0x005745b0 _$E230
// FUNCTION: STBC 0x005745c0 _$E229
// FUNCTION: STBC 0x005745d0 _$E234
// FUNCTION: STBC 0x005745e0 _$E233
// FUNCTION: STBC 0x005745f0 _$E240
// FUNCTION: STBC 0x00574600 _$E239
// FUNCTION: STBC 0x00574610 _$E244
// FUNCTION: STBC 0x00574620 _$E243
// FUNCTION: STBC 0x00574630 _$E248
// FUNCTION: STBC 0x00574640 _$E247
// FUNCTION: STBC 0x00574650 _$E252
// FUNCTION: STBC 0x00574660 _$E251
// FUNCTION: STBC 0x00574670 _$E256
// FUNCTION: STBC 0x00574680 _$E255
// FUNCTION: STBC 0x00574690 _$E260
// FUNCTION: STBC 0x005746a0 _$E259
// FUNCTION: STBC 0x005746b0 _$E264
// FUNCTION: STBC 0x005746c0 _$E263
// FUNCTION: STBC 0x005746d0 _$E268
// FUNCTION: STBC 0x005746e0 _$E267
// FUNCTION: STBC 0x005746f0 _$E272
// FUNCTION: STBC 0x00574700 _$E271
// FUNCTION: STBC 0x00574710 _$E276
// FUNCTION: STBC 0x00574720 _$E275
// FUNCTION: STBC 0x00574730 _$E281
// FUNCTION: STBC 0x00574740 _$E280
// FUNCTION: STBC 0x00574750 _$E286
// FUNCTION: STBC 0x00574760 _$E285
// FUNCTION: STBC 0x00574770 _$E290
// FUNCTION: STBC 0x00574780 _$E289
// FUNCTION: STBC 0x00574790 _$E295
// FUNCTION: STBC 0x005747a0 _$E294
// FUNCTION: STBC 0x005747b0 _$E299
// FUNCTION: STBC 0x005747c0 _$E298
// FUNCTION: STBC 0x005747d0 _$E303
// FUNCTION: STBC 0x005747e0 _$E302
// FUNCTION: STBC 0x005747f0 _$E307
// FUNCTION: STBC 0x00574800 _$E306
// FUNCTION: STBC 0x00574810 _$E311
// FUNCTION: STBC 0x00574820 _$E310
// FUNCTION: STBC 0x00574830 _$E316
// FUNCTION: STBC 0x00574840 _$E315
// FUNCTION: STBC 0x00574850 _$E320
// FUNCTION: STBC 0x00574860 _$E319
// FUNCTION: STBC 0x00574870 _$E324
// FUNCTION: STBC 0x00574880 _$E323
// FUNCTION: STBC 0x00574890 _$E328
// FUNCTION: STBC 0x005748a0 _$E327
// FUNCTION: STBC 0x005748b0 _$E334
// FUNCTION: STBC 0x005748c0 _$E333
// FUNCTION: STBC 0x005748d0 _$E339
// FUNCTION: STBC 0x005748e0 _$E338
// FUNCTION: STBC 0x005748f0 _$E344
// FUNCTION: STBC 0x00574900 _$E343
// FUNCTION: STBC 0x00574940 _$E348
// FUNCTION: STBC 0x00574950 _$E347
// FUNCTION: STBC 0x00574960 _$E353
// FUNCTION: STBC 0x00574970 _$E352
// FUNCTION: STBC 0x00574980 _$E357
// FUNCTION: STBC 0x00574990 _$E356
// FUNCTION: STBC 0x005749a0 _$E361
// FUNCTION: STBC 0x005749b0 _$E360
// FUNCTION: STBC 0x005749c0 _$E366
// FUNCTION: STBC 0x005749d0 _$E365
// FUNCTION: STBC 0x005749e0 _$E370
// FUNCTION: STBC 0x005749f0 _$E369
// FUNCTION: STBC 0x00574a00 _$E375
// FUNCTION: STBC 0x00574a10 _$E374
// FUNCTION: STBC 0x00574a20 _$E379
// FUNCTION: STBC 0x00574a30 _$E378
// FUNCTION: STBC 0x00574a40 _$E383
// FUNCTION: STBC 0x00574a50 _$E382
// FUNCTION: STBC 0x00574a60 _$E388
// FUNCTION: STBC 0x00574a70 _$E387
// FUNCTION: STBC 0x00574a80 _$E393
// FUNCTION: STBC 0x00574a90 _$E392
// FUNCTION: STBC 0x00574aa0 _$E397
// FUNCTION: STBC 0x00574ab0 _$E396
// FUNCTION: STBC 0x00574ac0 _$E401
// FUNCTION: STBC 0x00574ad0 _$E400
// FUNCTION: STBC 0x00574ae0 _$E406
// FUNCTION: STBC 0x00574af0 _$E405
// FUNCTION: STBC 0x00574b00 _$E410
// FUNCTION: STBC 0x00574b10 _$E409
// FUNCTION: STBC 0x00574b20 _$E414
// FUNCTION: STBC 0x00574b30 _$E413
// FUNCTION: STBC 0x00574b40 _$E418
// FUNCTION: STBC 0x00574b50 _$E417
// FUNCTION: STBC 0x00574b60 _$E422
// FUNCTION: STBC 0x00574b70 _$E421
// FUNCTION: STBC 0x00574b80 _$E431
// FUNCTION: STBC 0x00574b90 _$E430
// FUNCTION: STBC 0x00574ba0 _$E436
// FUNCTION: STBC 0x00574bb0 _$E435
// FUNCTION: STBC 0x00574bc0 _$E440
// FUNCTION: STBC 0x00574bd0 _$E439
// FUNCTION: STBC 0x00574be0 _$E445
// FUNCTION: STBC 0x00574bf0 _$E444
// FUNCTION: STBC 0x00574c00 _$E450
// FUNCTION: STBC 0x00574c10 _$E449
// FUNCTION: STBC 0x00574cf0 _$E520
// FUNCTION: STBC 0x00574d00 _$E519
// FUNCTION: STBC 0x00574d10 _$E525
// FUNCTION: STBC 0x00574d20 _$E524
// FUNCTION: STBC 0x00574d30 _$E529
// FUNCTION: STBC 0x00574d40 _$E528

// Standard streams, handler tables and other file-scope statics.
// FUNCTION: STBC 0x00574910 _$E587
// FUNCTION: STBC 0x00574930 _$E586
// FUNCTION: STBC 0x00573c10 _$E576
// FUNCTION: STBC 0x00573c20 _$E572
// FUNCTION: STBC 0x00573c30 _$E575
// FUNCTION: STBC 0x00573c40 _$E573

/*
================
PhaserSystem::Cast

The object as a PhaserSystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00573c60
PhaserSystem *PhaserSystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_PHASER_SYSTEM ) ) {
		return (PhaserSystem *)object;
	}
	return NULL;
}

/*
================
PhaserSystem::PhaserSystem
================
*/
// FUNCTION: STBC 0x00573c90
PhaserSystem::PhaserSystem( long id ) : WeaponSystem( id ) {
	powerLevel = 1;
	notifyChanges = true;
}

// DATA: STBC 0x0098c838
TGEventHandlerTable PhaserSystem::classHandlers;

/*
================
PhaserSystem::~PhaserSystem
================
*/
// FUNCTION: STBC 0x00573dd0
// FUNCTION: STBC 0x00573da0 ??_GPhaserSystem@@UAEPAXI@Z
PhaserSystem::~PhaserSystem( void ) {
}

/*
================
PhaserSystem::RegisterHandlerNames

The phaser banks' handlers too.
================
*/
// FUNCTION: STBC 0x00573de0
void PhaserSystem::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhaserSystem::StartFiringHandler, "PhaserSystem::StartFiringHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhaserSystem::StopFiringHandler, "PhaserSystem::StopFiringHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhaserSystem::StopFiringAtTargetHandler, "PhaserSystem::StopFiringAtTargetHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhaserSystem::SetPhaserLevelHandler, "PhaserSystem::SetPhaserLevelHandler" );
	PhaserBank::RegisterHandlerNames();
}

/*
================
PhaserSystem::RegisterHandlers

The phaser banks' handlers too.
================
*/
// FUNCTION: STBC 0x00573e40
void PhaserSystem::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_START_FIRING, "PhaserSystem::StartFiringHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_STOP_FIRING, "PhaserSystem::StopFiringHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_STOP_FIRING_AT_TARGET, "PhaserSystem::StopFiringAtTargetHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_SET_PHASER_LEVEL, "PhaserSystem::SetPhaserLevelHandler" );
	PhaserBank::RegisterHandlers();
}

/*
================
PhaserSystem::StartFiringAtTarget

Starts firing at the target and offset; in a multiplayer game, a system that is
trying to fire tells the others with a StartFiringEvent (ET_START_FIRING_NOTIFY).
================
*/
// FUNCTION: STBC 0x00573ea0
void PhaserSystem::StartFiringAtTarget( ObjectClass *target, NiPoint3 *offset ) {
	WeaponSystem::StartFiringAtTarget( target, offset );
	if ( g_kUtopiaModule.IsMultiplayer() && IsTryingToFire() && notifyChanges ) {
		StartFiringEvent *event = new StartFiringEvent;
		event->SetEventType( ET_START_FIRING_NOTIFY );
		event->SetDestination( this );
		event->SetTarget( target );
		event->SetOffset( offset );
		g_kEventManager.AddEvent( event );
	}
}

/*
================
PhaserSystem::StopFiring

In a multiplayer game, a firing system that was trying to fire tells the others
with ET_STOP_FIRING_NOTIFY; then WeaponSystem stops the weapons.
================
*/
// FUNCTION: STBC 0x00573f30
void PhaserSystem::StopFiring( void ) {
	if ( g_kUtopiaModule.IsMultiplayer() && notifyChanges && IsTryingToFire() ) {
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_STOP_FIRING_NOTIFY );
		event->SetDestination( this );
		g_kEventManager.AddEvent( event );
	}
	WeaponSystem::StopFiring();
}

/*
================
PhaserSystem::Serialize
================
*/
// FUNCTION: STBC 0x00573fb0
bool PhaserSystem::Serialize( TGStream *stream ) {
	if ( !WeaponSystem::Serialize( stream ) ) {
		return false;
	}

	stream->WriteLong( powerLevel );
	return true;
}

/*
================
PhaserSystem::UnSerialize
================
*/
// FUNCTION: STBC 0x00573fe0
bool PhaserSystem::UnSerialize( TGStream *stream ) {
	if ( !WeaponSystem::UnSerialize( stream ) ) {
		return false;
	}

	powerLevel = stream->ReadLong();
	return true;
}

/*
================
PhaserSystem::StopFiringAtTargetNotify

In a multiplayer game, a firing system that was trying to fire tells the
others which target it stopped firing at, with
ET_STOP_FIRING_AT_TARGET_NOTIFY; then WeaponSystem stops the weapons aiming
at it.
================
*/
// FUNCTION: STBC 0x00574010
void PhaserSystem::StopFiringAtTargetNotify( ObjectClass *target ) {
	WeaponSystem::StopFiringAtTarget( target );
	if ( g_kUtopiaModule.IsMultiplayer() && notifyChanges && IsTryingToFire() ) {
		TGObjPtrEvent *event = new TGObjPtrEvent;
		event->SetEventType( ET_STOP_FIRING_AT_TARGET_NOTIFY );
		event->SetDestination( this );
		event->SetObjPtr( target );
		g_kEventManager.AddEvent( event );
	}
}

/*
================
PhaserSystem::StartFiringHandler

Starts firing at the event's target and point; the change is not sent on
while the event is handled.
================
*/
// FUNCTION: STBC 0x005740b0
void PhaserSystem::StartFiringHandler( TGEvent *event ) {
	StartFiringEvent *startEvent = (StartFiringEvent *)event;
	notifyChanges = false;
	NiPoint3 offset = *startEvent->GetOffset();
	StartFiringAtTarget( startEvent->GetTarget(), &offset );
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
PhaserSystem::StopFiringHandler

Stops firing; the change is not sent on while the event is handled.
================
*/
// FUNCTION: STBC 0x00574110
void PhaserSystem::StopFiringHandler( TGEvent *event ) {
	notifyChanges = false;
	StopFiring();
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
PhaserSystem::StopFiringAtTargetHandler

Stops firing at the event's object; the change is not sent on while the
event is handled.
================
*/
// FUNCTION: STBC 0x00574140
void PhaserSystem::StopFiringAtTargetHandler( TGEvent *event ) {
	notifyChanges = false;
	StopFiringAtTargetNotify( (ObjectClass *)( (TGObjPtrEvent *)event )->GetObjPtr() );
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
PhaserSystem::SetPhaserLevelHandler

The event's character is the new power level.
================
*/
// FUNCTION: STBC 0x00574180
void PhaserSystem::SetPhaserLevelHandler( TGEvent *event ) {
	powerLevel = ( (TGCharEvent *)event )->GetChar();
	CallNextHandler( event );
}

/*
================
PhaserSystem::WriteNetState

After WeaponSystem's state, the power level.
================
*/
// FUNCTION: STBC 0x005741a0
void PhaserSystem::WriteNetState( TGStream *stream ) {
	WeaponSystem::WriteNetState( stream );

	stream->WriteChar( (char)powerLevel );
	stream->GetPos();
}

/*
================
PhaserSystem::ReadNetState

Reads what WriteNetState writes.
================
*/
// FUNCTION: STBC 0x005741d0
void PhaserSystem::ReadNetState( TGStream *stream ) {
	WeaponSystem::ReadNetState( stream );

	powerLevel = stream->ReadChar();
	stream->GetPos();
}

/*
================
PhaserSystem::SetPowerLevel

Tells the handlers of the new level, and sets every bank's power setting to
match: level 0 is a low setting, 1 medium and 2 high.
================
*/
// FUNCTION: STBC 0x00574200
void PhaserSystem::SetPowerLevel( int level ) {
	TGCharEvent *event = new TGCharEvent;
	event->SetChar( level );
	event->SetDestination( this );
	event->SetEventType( ET_SET_PHASER_LEVEL );
	g_kEventManager.AddEvent( event );

	for ( int i = 0; i < GetNumChildSubsystems(); i++ ) {
		PhaserBank *bank = PhaserBank::Cast( GetChildSubsystem( i ) );
		if ( bank != NULL ) {
			switch ( level ) {
			case 0:
				bank->SetPowerSetting( EnergyWeapon::EW_LOW );
				break;
			case 1:
				bank->SetPowerSetting( EnergyWeapon::EW_MEDIUM );
				break;
			case 2:
				bank->SetPowerSetting( EnergyWeapon::EW_HIGH );
				break;
			}
		}
	}
	powerLevel = level;
}
