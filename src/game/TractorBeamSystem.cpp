/*
===============================================================================

	TractorBeamSystem.cpp

===============================================================================
*/

#include <iostream>
#include "TractorBeamSystem.h"
#include "TGEventManager.h"
#include "TGObjPtrEvent.h"
#include "NiMain.h"
#include "TractorBeamProjector.h"
#include "ImpulseEngineSubsystem.h"
#include "ShipClass.h"
#include "TGEventHandlerTable.h"
#include "TGStream.h"
#include "StartFiringEvent.h"
#include "UtopiaModule.h"
#include "ObjectEmitterProperty.h"
#include "TGModelPropertyInstance.h"
#include "TGModelPropertyList.h"
#include "TGModelPropertySet.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "TGModelUtils.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00583100 _$E504
// FUNCTION: STBC 0x00583120 _$E503

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00581f40 _$E32
// FUNCTION: STBC 0x00581f50 _$E29
// FUNCTION: STBC 0x00581f60 _$E31
// FUNCTION: STBC 0x00581f70 _$E30
// FUNCTION: STBC 0x00581f80 _$E38
// FUNCTION: STBC 0x00581f90 _$E35
// FUNCTION: STBC 0x00581fa0 _$E37
// FUNCTION: STBC 0x00581fb0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00581fc0 _$E98
// FUNCTION: STBC 0x00581fd0 _$E97
// FUNCTION: STBC 0x00581fe0 _$E102
// FUNCTION: STBC 0x00581ff0 _$E101
// FUNCTION: STBC 0x005828a0 _$E106
// FUNCTION: STBC 0x005828b0 _$E105
// FUNCTION: STBC 0x005828c0 _$E110
// FUNCTION: STBC 0x005828d0 _$E109
// FUNCTION: STBC 0x005828e0 _$E114
// FUNCTION: STBC 0x005828f0 _$E113
// FUNCTION: STBC 0x00582900 _$E118
// FUNCTION: STBC 0x00582910 _$E117
// FUNCTION: STBC 0x00582920 _$E135
// FUNCTION: STBC 0x00582930 _$E134
// FUNCTION: STBC 0x00582940 _$E142
// FUNCTION: STBC 0x00582950 _$E141
// FUNCTION: STBC 0x00582960 _$E155
// FUNCTION: STBC 0x00582970 _$E154
// FUNCTION: STBC 0x00582980 _$E160
// FUNCTION: STBC 0x00582990 _$E159
// FUNCTION: STBC 0x005829a0 _$E167
// FUNCTION: STBC 0x005829b0 _$E166
// FUNCTION: STBC 0x005829c0 _$E171
// FUNCTION: STBC 0x005829d0 _$E170
// FUNCTION: STBC 0x005829e0 _$E175
// FUNCTION: STBC 0x005829f0 _$E174
// FUNCTION: STBC 0x00582a00 _$E182
// FUNCTION: STBC 0x00582a10 _$E181
// FUNCTION: STBC 0x00582a20 _$E192
// FUNCTION: STBC 0x00582a30 _$E191
// FUNCTION: STBC 0x00582a40 _$E196
// FUNCTION: STBC 0x00582a50 _$E195
// FUNCTION: STBC 0x00582a60 _$E201
// FUNCTION: STBC 0x00582a70 _$E200
// FUNCTION: STBC 0x00582a80 _$E213
// FUNCTION: STBC 0x00582a90 _$E212
// FUNCTION: STBC 0x00582aa0 _$E217
// FUNCTION: STBC 0x00582ab0 _$E216
// FUNCTION: STBC 0x00582ac0 _$E221
// FUNCTION: STBC 0x00582ad0 _$E220
// FUNCTION: STBC 0x00582ae0 _$E228
// FUNCTION: STBC 0x00582af0 _$E227
// FUNCTION: STBC 0x00582b00 _$E232
// FUNCTION: STBC 0x00582b10 _$E231
// FUNCTION: STBC 0x00582b20 _$E238
// FUNCTION: STBC 0x00582b30 _$E237
// FUNCTION: STBC 0x00582b40 _$E242
// FUNCTION: STBC 0x00582b50 _$E241
// FUNCTION: STBC 0x00582b60 _$E246
// FUNCTION: STBC 0x00582b70 _$E245
// FUNCTION: STBC 0x00582b80 _$E250
// FUNCTION: STBC 0x00582b90 _$E249
// FUNCTION: STBC 0x00582ba0 _$E254
// FUNCTION: STBC 0x00582bb0 _$E253
// FUNCTION: STBC 0x00582bc0 _$E258
// FUNCTION: STBC 0x00582bd0 _$E257
// FUNCTION: STBC 0x00582be0 _$E262
// FUNCTION: STBC 0x00582bf0 _$E261
// FUNCTION: STBC 0x00582c00 _$E266
// FUNCTION: STBC 0x00582c10 _$E265
// FUNCTION: STBC 0x00582c20 _$E270
// FUNCTION: STBC 0x00582c30 _$E269
// FUNCTION: STBC 0x00582c40 _$E274
// FUNCTION: STBC 0x00582c50 _$E273
// FUNCTION: STBC 0x00582c60 _$E278
// FUNCTION: STBC 0x00582c70 _$E277
// FUNCTION: STBC 0x00582c80 _$E283
// FUNCTION: STBC 0x00582c90 _$E282
// FUNCTION: STBC 0x00582ca0 _$E287
// FUNCTION: STBC 0x00582cb0 _$E286
// FUNCTION: STBC 0x00582cc0 _$E292
// FUNCTION: STBC 0x00582cd0 _$E291
// FUNCTION: STBC 0x00582ce0 _$E296
// FUNCTION: STBC 0x00582cf0 _$E295
// FUNCTION: STBC 0x00582d00 _$E300
// FUNCTION: STBC 0x00582d10 _$E299
// FUNCTION: STBC 0x00582d20 _$E304
// FUNCTION: STBC 0x00582d30 _$E303
// FUNCTION: STBC 0x00582d40 _$E308
// FUNCTION: STBC 0x00582d50 _$E307
// FUNCTION: STBC 0x00582d60 _$E313
// FUNCTION: STBC 0x00582d70 _$E312
// FUNCTION: STBC 0x00582d80 _$E317
// FUNCTION: STBC 0x00582d90 _$E316
// FUNCTION: STBC 0x00582da0 _$E321
// FUNCTION: STBC 0x00582db0 _$E320
// FUNCTION: STBC 0x00582dc0 _$E325
// FUNCTION: STBC 0x00582dd0 _$E324
// FUNCTION: STBC 0x00582de0 _$E331
// FUNCTION: STBC 0x00582df0 _$E330
// FUNCTION: STBC 0x00582e00 _$E336
// FUNCTION: STBC 0x00582e10 _$E335
// FUNCTION: STBC 0x00582e20 _$E341
// FUNCTION: STBC 0x00582e30 _$E340
// FUNCTION: STBC 0x00582e40 _$E345
// FUNCTION: STBC 0x00582e50 _$E344
// FUNCTION: STBC 0x00582e60 _$E350
// FUNCTION: STBC 0x00582e70 _$E349
// FUNCTION: STBC 0x00582e80 _$E354
// FUNCTION: STBC 0x00582e90 _$E353
// FUNCTION: STBC 0x00582ea0 _$E358
// FUNCTION: STBC 0x00582eb0 _$E357
// FUNCTION: STBC 0x00582ec0 _$E363
// FUNCTION: STBC 0x00582ed0 _$E362
// FUNCTION: STBC 0x00582ee0 _$E367
// FUNCTION: STBC 0x00582ef0 _$E366
// FUNCTION: STBC 0x00582f00 _$E372
// FUNCTION: STBC 0x00582f10 _$E371
// FUNCTION: STBC 0x00582f20 _$E376
// FUNCTION: STBC 0x00582f30 _$E375
// FUNCTION: STBC 0x00582f40 _$E380
// FUNCTION: STBC 0x00582f50 _$E379
// FUNCTION: STBC 0x00582f60 _$E385
// FUNCTION: STBC 0x00582f70 _$E384
// FUNCTION: STBC 0x00582f80 _$E390
// FUNCTION: STBC 0x00582f90 _$E389
// FUNCTION: STBC 0x00582fa0 _$E394
// FUNCTION: STBC 0x00582fb0 _$E393
// FUNCTION: STBC 0x00582fc0 _$E398
// FUNCTION: STBC 0x00582fd0 _$E397
// FUNCTION: STBC 0x00582fe0 _$E402
// FUNCTION: STBC 0x00582ff0 _$E401
// FUNCTION: STBC 0x00583000 _$E406
// FUNCTION: STBC 0x00583010 _$E405
// FUNCTION: STBC 0x00583020 _$E410
// FUNCTION: STBC 0x00583030 _$E409
// FUNCTION: STBC 0x00583040 _$E414
// FUNCTION: STBC 0x00583050 _$E413
// FUNCTION: STBC 0x00583060 _$E418
// FUNCTION: STBC 0x00583070 _$E417
// FUNCTION: STBC 0x00583080 _$E422
// FUNCTION: STBC 0x00583090 _$E421
// FUNCTION: STBC 0x005830a0 _$E427
// FUNCTION: STBC 0x005830b0 _$E426
// FUNCTION: STBC 0x005830c0 _$E431
// FUNCTION: STBC 0x005830d0 _$E430
// FUNCTION: STBC 0x005830e0 _$E436
// FUNCTION: STBC 0x005830f0 _$E435
// FUNCTION: STBC 0x00583130 _$E441
// FUNCTION: STBC 0x00583140 _$E440
// FUNCTION: STBC 0x00583150 _$E479
// FUNCTION: STBC 0x00583160 _$E478
// FUNCTION: STBC 0x00583170 _$E484
// FUNCTION: STBC 0x00583180 _$E483
// FUNCTION: STBC 0x00583190 _$E488
// FUNCTION: STBC 0x005831a0 _$E487

/*
================
TractorBeamSystem::Cast

The object as a TractorBeamSystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00582050
TractorBeamSystem *TractorBeamSystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_TRACTOR_BEAM_SYSTEM ) ) {
		return (TractorBeamSystem *)object;
	}
	return NULL;
}

/*
================
TractorBeamSystem::TractorBeamSystem
================
*/
// FUNCTION: STBC 0x00582080
TractorBeamSystem::TractorBeamSystem( long id ) : WeaponSystem( id ) {
	impulseEngineSubsystem = NULL;
	mode = 1;
	maxLoad = 0.0f;
	totalLoad = 0.0f;
	powerMode = POWER_MODE_STEAL;
}

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00582000 _$E494
// FUNCTION: STBC 0x00582010 _$E490
// FUNCTION: STBC 0x00582020 _$E493
// FUNCTION: STBC 0x00582030 _$E491
// DATA: STBC 0x0098d098
TGEventHandlerTable TractorBeamSystem::classHandlers;

/*
================
TractorBeamSystem::GetObjType
================
*/
// FUNCTION: STBC 0x005820c0
int TractorBeamSystem::GetObjType( void ) {
	return CT_TRACTOR_BEAM_SYSTEM;
}

/*
================
TractorBeamSystem::GetClassName
================
*/
// FUNCTION: STBC 0x00582130
char *TractorBeamSystem::GetClassName( void ) {
	return "TractorBeamSystem";
}

/*
================
TractorBeamSystem::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00582140
char *TractorBeamSystem::GetSwigTypeName( void ) {
	return "_p_TractorBeamSystem";
}

/*
================
TractorBeamSystem::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00582150
char *TractorBeamSystem::GetPythonClassName( void ) {
	return "TractorBeamSystemPtr";
}

/*
================
TractorBeamSystem::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00582160
TGEventHandlerTable *TractorBeamSystem::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
TractorBeamSystem::~TractorBeamSystem
================
*/
// FUNCTION: STBC 0x005821a0
// FUNCTION: STBC 0x00582170 ??_GTractorBeamSystem@@UAEPAXI@Z
TractorBeamSystem::~TractorBeamSystem( void ) {
}

/*
================
TractorBeamSystem::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x005821b0
void TractorBeamSystem::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TractorBeamSystem::StartFiringHandler, "TractorBeamSystem::StartFiringHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TractorBeamSystem::StopFiringHandler, "TractorBeamSystem::StopFiringHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TractorBeamSystem::StopFiringAtTargetHandler, "TractorBeamSystem::StopFiringAtTargetHandler" );
}

/*
================
TractorBeamSystem::RegisterHandlers
================
*/
// FUNCTION: STBC 0x005821f0
void TractorBeamSystem::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_START_FIRING, "TractorBeamSystem::StartFiringHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_STOP_FIRING, "TractorBeamSystem::StopFiringHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_STOP_FIRING_AT_TARGET, "TractorBeamSystem::StopFiringAtTargetHandler" );
}

/*
================
TractorBeamSystem::SetParentShip

The tractor beam drags on the ship's impulse engines.
================
*/
// FUNCTION: STBC 0x00582230
void TractorBeamSystem::SetParentShip( ShipClass *ship ) {
	PoweredSubsystem::SetParentShip( ship );

	ImpulseEngineSubsystem *engines = ship->GetImpulseEngineSubsystem();
	if ( engines != NULL ) {
		impulseEngineSubsystem = engines;
		engines->SetTractorBeamSystem( this );
	}
}

/*
================
TractorBeamSystem::GetNormalPowerWanted

The beam draws power only while it fires.
================
*/
// FUNCTION: STBC 0x00582260
float TractorBeamSystem::GetNormalPowerWanted( void ) {
	// MATCH-PENDING: R17, named local only to stop VC6's tail jmp (retail call; ret); no fld/fstp copy shows it; the original spelling is open
	if ( IsFiring() == true ) {
		float power = PoweredSubsystem::GetNormalPowerWanted();
		return power;
	}
	return 0.0f;
}

/*
================
TractorBeamSystem::GetProjectorsMaxDamage

The sum of the maximum damage of the system's projectors (invented name).
================
*/
// FUNCTION: STBC 0x00582280
float TractorBeamSystem::GetProjectorsMaxDamage( void ) {
	float total = 0.0f;
	for ( int i = 0; i < GetNumChildSubsystems(); i++ ) {
		TractorBeamProjector *projector = TractorBeamProjector::Cast( GetChildSubsystem( i ) );
		if ( projector != NULL ) {
			total += projector->GetMaxDamage();
		}
	}
	return total;
}

/*
================
TractorBeamSystem::GetLoad

The share of the projectors' maximum damage in use (totalLoad over
maxLoad); none without projectors (invented name). The impulse
engines lose that share of their performance.
================
*/
// FUNCTION: STBC 0x005822d0
float TractorBeamSystem::GetLoad( void ) {
	if ( maxLoad <= 0.0f ) {
		return 0.0f;
	}
	return totalLoad / maxLoad;
}

/*
================
TractorBeamSystem::GetDockingPoint

Where in the world the ship launches its shuttles: its first shuttle
emitter's position through the ship's world transform; the origin when it has
none (invented name; DockTarget pulls the target there).
================
*/
// FUNCTION: STBC 0x00582300
NiPoint3 TractorBeamSystem::GetDockingPoint( void ) {
	ShipClass *ship = GetParentShip();
	TGModelPropertyList *list = ship->GetPropertySet()->GetPropertiesByType( CT_OBJECT_EMITTER_PROPERTY );
	NiPoint3 point = NiPoint3::ZERO;
	NiTListIterator pos = list->GetHeadPos();
	while ( pos ) {
		ObjectEmitterProperty *emitter = ObjectEmitterProperty::Cast( list->GetNext( pos )->GetProperty() );
		if ( emitter->GetEmittedObjectType() == ObjectEmitterProperty::OEP_SHUTTLE ) {
			point = emitter->GetPosition();
			point = TGModelUtils::LocalToWorldPoint( ship->GetNode(), point );
			break;
		}
	}
	delete list;
	return point;
}

/*
================
TractorBeamSystem::Update

Takes the projectors' total maximum damage afresh each update.
================
*/
// FUNCTION: STBC 0x00582460
void TractorBeamSystem::Update( float deltaTime ) {
	WeaponSystem::Update( deltaTime );
	maxLoad = GetProjectorsMaxDamage();
	totalLoad = 0.0f;
}

/*
================
TractorBeamSystem::StartFiringAtTarget

Starts firing at the target and offset; in a multiplayer game, a system that is
trying to fire tells the others with a StartFiringEvent (ET_START_FIRING_NOTIFY).
================
*/
// FUNCTION: STBC 0x00582490
void TractorBeamSystem::StartFiringAtTarget( ObjectClass *target, NiPoint3 *offset ) {
	WeaponSystem::StartFiringAtTarget( target, offset );
	if ( g_kUtopiaModule.IsMultiplayer() && IsTryingToFire() == true && notifyChanges ) {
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
TractorBeamSystem::StopFiring

In a multiplayer game, a firing system that was trying to fire tells the others
with ET_STOP_FIRING_NOTIFY; then WeaponSystem stops the weapons and the beam
goes back to its first mode.
================
*/
// FUNCTION: STBC 0x00582520
void TractorBeamSystem::StopFiring( void ) {
	if ( g_kUtopiaModule.IsMultiplayer() && notifyChanges && IsTryingToFire() ) {
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_STOP_FIRING_NOTIFY );
		event->SetDestination( this );
		g_kEventManager.AddEvent( event );
	}
	WeaponSystem::StopFiring();
	mode = 1;
}

/*
================
TractorBeamSystem::StopFiringAtTargetNotify

In a multiplayer game, a firing system that was trying to fire tells the
others which target it stopped firing at, with
ET_STOP_FIRING_AT_TARGET_NOTIFY; then WeaponSystem stops the weapons aiming
at it.
================
*/
// FUNCTION: STBC 0x005825a0
void TractorBeamSystem::StopFiringAtTargetNotify( ObjectClass *target ) {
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
TractorBeamSystem::StartFiringHandler

Starts firing at the event's target and point; the change is not sent on
while the event is handled.
================
*/
// FUNCTION: STBC 0x00582640
void TractorBeamSystem::StartFiringHandler( TGEvent *event ) {
	StartFiringEvent *startEvent = (StartFiringEvent *)event;
	notifyChanges = false;
	NiPoint3 offset = *startEvent->GetOffset();
	StartFiringAtTarget( startEvent->GetTarget(), &offset );
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
TractorBeamSystem::StopFiringHandler

Stops firing; the change is not sent on while the event is handled.
================
*/
// FUNCTION: STBC 0x005826a0
void TractorBeamSystem::StopFiringHandler( TGEvent *event ) {
	notifyChanges = false;
	StopFiring();
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
TractorBeamSystem::StopFiringAtTargetHandler

Stops firing at the event's object; the change is not sent on while the
event is handled.
================
*/
// FUNCTION: STBC 0x005826d0
void TractorBeamSystem::StopFiringAtTargetHandler( TGEvent *event ) {
	notifyChanges = false;
	StopFiringAtTargetNotify( (ObjectClass *)( (TGObjPtrEvent *)event )->GetObjPtr() );
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
TractorBeamSystem::Serialize

The impulse engines by ID, 0 without them, then the mode.
================
*/
// FUNCTION: STBC 0x00582710
bool TractorBeamSystem::Serialize( TGStream *stream ) {
	if ( !WeaponSystem::Serialize( stream ) ) {
		return false;
	}

	stream->WriteID( impulseEngineSubsystem ? impulseEngineSubsystem->GetObjID() : 0 );
	stream->WriteLong( mode );
	stream->WriteFloat( maxLoad );
	stream->WriteFloat( totalLoad );
	return true;
}

/*
================
TractorBeamSystem::UnSerialize

Reads what Serialize writes; the impulse engines stay an ID until
PostFixUp.
================
*/
// FUNCTION: STBC 0x00582780
bool TractorBeamSystem::UnSerialize( TGStream *stream ) {
	if ( !WeaponSystem::UnSerialize( stream ) ) {
		return false;
	}

	impulseEngineSubsystem = (ImpulseEngineSubsystem *)stream->ReadID();
	mode = stream->ReadLong();
	maxLoad = stream->ReadFloat();
	totalLoad = stream->ReadFloat();
	return true;
}

/*
================
TractorBeamSystem::FixUpPointers

Fails when the impulse engines it was saved with have not been loaded.
================
*/
// FUNCTION: STBC 0x005827e0
bool TractorBeamSystem::FixUpPointers( void ) {
	if ( !WeaponSystem::FixUpPointers() ) {
		return false;
	}
	if ( impulseEngineSubsystem != NULL && GetTGObjectPtr( (long)impulseEngineSubsystem ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TractorBeamSystem::PostFixUp

Turns the impulse engines' ID back into the object.
================
*/
// FUNCTION: STBC 0x00582810
void TractorBeamSystem::PostFixUp( void ) {
	WeaponSystem::PostFixUp();
	impulseEngineSubsystem = (ImpulseEngineSubsystem *)GetSavedObject( (long)impulseEngineSubsystem );
}

/*
================
TractorBeamSystem::WriteNetState

After WeaponSystem's state, the mode.
================
*/
// FUNCTION: STBC 0x00582840
void TractorBeamSystem::WriteNetState( TGStream *stream ) {
	WeaponSystem::WriteNetState( stream );

	stream->WriteChar( (char)mode );
	stream->GetPos();
}

/*
================
TractorBeamSystem::ReadNetState

Reads what WriteNetState writes.
================
*/
// FUNCTION: STBC 0x00582870
void TractorBeamSystem::ReadNetState( TGStream *stream ) {
	WeaponSystem::ReadNetState( stream );

	mode = stream->ReadChar();
	stream->GetPos();
}
