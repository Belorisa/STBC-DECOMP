/*
===============================================================================

	RepairSubsystem.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "RepairSubsystem.h"
#include "EngRepairPane.h"
#include "Game.h"
#include "RepairSubsystemProperty.h"
#include "ShipClass.h"
#include "UtopiaModule.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00564f40 _$E36
// FUNCTION: STBC 0x00564f50 _$E33
// FUNCTION: STBC 0x00564f60 _$E35
// FUNCTION: STBC 0x00564f70 _$E34
// FUNCTION: STBC 0x00564f80 _$E42
// FUNCTION: STBC 0x00564f90 _$E39
// FUNCTION: STBC 0x00564fa0 _$E41
// FUNCTION: STBC 0x00564fb0 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00565010 _$E578
// FUNCTION: STBC 0x00565020 _$E574
// FUNCTION: STBC 0x00565030 _$E577
// FUNCTION: STBC 0x00565040 _$E575

// The guard of std::ctype<unsigned short>::id and its exit-time thunk (<iostream>).
// FUNCTION: STBC 0x00566aa0 _$E591
// FUNCTION: STBC 0x00566ac0 _$E590

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00564fc0 _$E87
// FUNCTION: STBC 0x00564fd0 _$E86
// FUNCTION: STBC 0x00564ff0 _$E91
// FUNCTION: STBC 0x00565000 _$E90
// FUNCTION: STBC 0x00566140 _$E111
// FUNCTION: STBC 0x00566150 _$E110
// FUNCTION: STBC 0x00566160 _$E115
// FUNCTION: STBC 0x00566170 _$E114
// FUNCTION: STBC 0x00566180 _$E119
// FUNCTION: STBC 0x00566190 _$E118
// FUNCTION: STBC 0x005661a0 _$E123
// FUNCTION: STBC 0x005661b0 _$E122
// FUNCTION: STBC 0x005661c0 _$E129
// FUNCTION: STBC 0x005661d0 _$E128
// FUNCTION: STBC 0x005661e0 _$E140
// FUNCTION: STBC 0x005661f0 _$E139
// FUNCTION: STBC 0x00566200 _$E154
// FUNCTION: STBC 0x00566210 _$E153
// FUNCTION: STBC 0x00566220 _$E159
// FUNCTION: STBC 0x00566230 _$E158
// FUNCTION: STBC 0x00566240 _$E168
// FUNCTION: STBC 0x00566250 _$E167
// FUNCTION: STBC 0x00566260 _$E172
// FUNCTION: STBC 0x00566270 _$E171
// FUNCTION: STBC 0x00566280 _$E179
// FUNCTION: STBC 0x00566290 _$E178
// FUNCTION: STBC 0x005662a0 _$E186
// FUNCTION: STBC 0x005662b0 _$E185
// FUNCTION: STBC 0x005662c0 _$E196
// FUNCTION: STBC 0x005662d0 _$E195
// FUNCTION: STBC 0x005662e0 _$E200
// FUNCTION: STBC 0x005662f0 _$E199
// FUNCTION: STBC 0x00566300 _$E205
// FUNCTION: STBC 0x00566310 _$E204
// FUNCTION: STBC 0x00566320 _$E210
// FUNCTION: STBC 0x00566330 _$E209
// FUNCTION: STBC 0x00566340 _$E219
// FUNCTION: STBC 0x00566350 _$E218
// FUNCTION: STBC 0x00566360 _$E223
// FUNCTION: STBC 0x00566370 _$E222
// FUNCTION: STBC 0x00566380 _$E230
// FUNCTION: STBC 0x00566390 _$E229
// FUNCTION: STBC 0x005663a0 _$E234
// FUNCTION: STBC 0x005663b0 _$E233
// FUNCTION: STBC 0x005663c0 _$E240
// FUNCTION: STBC 0x005663d0 _$E239
// FUNCTION: STBC 0x005663e0 _$E244
// FUNCTION: STBC 0x005663f0 _$E243
// FUNCTION: STBC 0x00566400 _$E248
// FUNCTION: STBC 0x00566410 _$E247
// FUNCTION: STBC 0x00566420 _$E252
// FUNCTION: STBC 0x00566430 _$E251
// FUNCTION: STBC 0x00566440 _$E256
// FUNCTION: STBC 0x00566450 _$E255
// FUNCTION: STBC 0x00566460 _$E260
// FUNCTION: STBC 0x00566470 _$E259
// FUNCTION: STBC 0x00566480 _$E264
// FUNCTION: STBC 0x00566490 _$E263
// FUNCTION: STBC 0x005664a0 _$E268
// FUNCTION: STBC 0x005664b0 _$E267
// FUNCTION: STBC 0x005664c0 _$E272
// FUNCTION: STBC 0x005664d0 _$E271
// FUNCTION: STBC 0x005664e0 _$E276
// FUNCTION: STBC 0x005664f0 _$E275
// FUNCTION: STBC 0x00566500 _$E281
// FUNCTION: STBC 0x00566510 _$E280
// FUNCTION: STBC 0x00566520 _$E286
// FUNCTION: STBC 0x00566530 _$E285
// FUNCTION: STBC 0x00566540 _$E290
// FUNCTION: STBC 0x00566550 _$E289
// FUNCTION: STBC 0x00566560 _$E295
// FUNCTION: STBC 0x00566570 _$E294
// FUNCTION: STBC 0x00566580 _$E299
// FUNCTION: STBC 0x00566590 _$E298
// FUNCTION: STBC 0x005665a0 _$E303
// FUNCTION: STBC 0x005665b0 _$E302
// FUNCTION: STBC 0x005665c0 _$E307
// FUNCTION: STBC 0x005665d0 _$E306
// FUNCTION: STBC 0x005665e0 _$E311
// FUNCTION: STBC 0x005665f0 _$E310
// FUNCTION: STBC 0x00566600 _$E316
// FUNCTION: STBC 0x00566610 _$E315
// FUNCTION: STBC 0x00566620 _$E320
// FUNCTION: STBC 0x00566630 _$E319
// FUNCTION: STBC 0x00566640 _$E324
// FUNCTION: STBC 0x00566650 _$E323
// FUNCTION: STBC 0x00566660 _$E328
// FUNCTION: STBC 0x00566670 _$E327
// FUNCTION: STBC 0x00566680 _$E334
// FUNCTION: STBC 0x00566690 _$E333
// FUNCTION: STBC 0x005666a0 _$E339
// FUNCTION: STBC 0x005666b0 _$E338
// FUNCTION: STBC 0x005666c0 _$E344
// FUNCTION: STBC 0x005666d0 _$E343
// FUNCTION: STBC 0x005667c0 _$E348
// FUNCTION: STBC 0x005667d0 _$E347
// FUNCTION: STBC 0x005667e0 _$E353
// FUNCTION: STBC 0x005667f0 _$E352
// FUNCTION: STBC 0x00566800 _$E357
// FUNCTION: STBC 0x00566810 _$E356
// FUNCTION: STBC 0x00566820 _$E361
// FUNCTION: STBC 0x00566830 _$E360
// FUNCTION: STBC 0x00566840 _$E366
// FUNCTION: STBC 0x00566850 _$E365
// FUNCTION: STBC 0x00566860 _$E370
// FUNCTION: STBC 0x00566870 _$E369
// FUNCTION: STBC 0x00566880 _$E375
// FUNCTION: STBC 0x00566890 _$E374
// FUNCTION: STBC 0x005668a0 _$E379
// FUNCTION: STBC 0x005668b0 _$E378
// FUNCTION: STBC 0x005668c0 _$E383
// FUNCTION: STBC 0x005668d0 _$E382
// FUNCTION: STBC 0x005668e0 _$E388
// FUNCTION: STBC 0x005668f0 _$E387
// FUNCTION: STBC 0x00566900 _$E393
// FUNCTION: STBC 0x00566910 _$E392
// FUNCTION: STBC 0x00566920 _$E397
// FUNCTION: STBC 0x00566930 _$E396
// FUNCTION: STBC 0x00566940 _$E401
// FUNCTION: STBC 0x00566950 _$E400
// FUNCTION: STBC 0x00566960 _$E406
// FUNCTION: STBC 0x00566970 _$E405
// FUNCTION: STBC 0x00566980 _$E410
// FUNCTION: STBC 0x00566990 _$E409
// FUNCTION: STBC 0x005669a0 _$E414
// FUNCTION: STBC 0x005669b0 _$E413
// FUNCTION: STBC 0x005669c0 _$E418
// FUNCTION: STBC 0x005669d0 _$E417
// FUNCTION: STBC 0x005669e0 _$E422
// FUNCTION: STBC 0x005669f0 _$E421
// FUNCTION: STBC 0x00566a00 _$E431
// FUNCTION: STBC 0x00566a10 _$E430
// FUNCTION: STBC 0x00566a20 _$E436
// FUNCTION: STBC 0x00566a30 _$E435
// FUNCTION: STBC 0x00566a40 _$E440
// FUNCTION: STBC 0x00566a50 _$E439
// FUNCTION: STBC 0x00566a60 _$E445
// FUNCTION: STBC 0x00566a70 _$E444
// FUNCTION: STBC 0x00566a80 _$E450
// FUNCTION: STBC 0x00566a90 _$E449
// FUNCTION: STBC 0x00566b20 _$E520
// FUNCTION: STBC 0x00566b30 _$E519
// FUNCTION: STBC 0x00566b40 _$E525
// FUNCTION: STBC 0x00566b50 _$E524
// FUNCTION: STBC 0x00566b60 _$E529
// FUNCTION: STBC 0x00566b70 _$E528

/*
================
RepairSubsystem::GetProperty
================
*/
// FUNCTION: STBC 0x00564fe0
RepairSubsystemProperty *RepairSubsystem::GetProperty( void ) {
	return (RepairSubsystemProperty *)property;
}

/*
================
RepairSubsystem::Cast

The object as a RepairSubsystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00565060
RepairSubsystem *RepairSubsystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_REPAIR_SUBSYSTEM ) ) {
		return (RepairSubsystem *)object;
	}
	return NULL;
}

/*
================
RepairSubsystem::RepairSubsystem
================
*/
// FUNCTION: STBC 0x00565090
RepairSubsystem::RepairSubsystem( long id ) : PoweredSubsystem( id ), repairList( 2 ) {
}

// DATA: STBC 0x0098beb0
TGEventHandlerTable RepairSubsystem::classHandlers;

/*
================
RepairSubsystem::~RepairSubsystem
================
*/
// FUNCTION: STBC 0x005651c0
// FUNCTION: STBC 0x00565190 ??_GRepairSubsystem@@UAEPAXI@Z
RepairSubsystem::~RepairSubsystem( void ) {
}

/*
================
RepairSubsystem::SetParentShip

Listens for the ship's subsystems being damaged, repaired and rebuilt.
================
*/
// FUNCTION: STBC 0x00565220
void RepairSubsystem::SetParentShip( ShipClass *ship ) {
	PoweredSubsystem::SetParentShip( ship );

	g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DAMAGED, this, "RepairSubsystem::HandleHitEvent", ship );
	g_kEventManager.AddBroadcastMethodHandler( ET_REPAIR_COMPLETED, this, "RepairSubsystem::HandleRepairCompleted", ship );
	g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_REBUILT, this, "RepairSubsystem::HandleSubsystemRebuilt", ship );
	g_kEventManager.AddBroadcastMethodHandler( ET_REPAIR_CANNOT_BE_COMPLETED, this, "RepairSubsystem::HandleRepairCannotBeCompleted", ship );
}

/*
================
RepairSubsystem::Update

While the subsystem is on (and, in multiplayer, on the host), the repair
points of the frame are shared among the first subsystems on the list, as
many as there are repair teams; a repaired subsystem posts that its repair
is complete. A destroyed one on the list, repaired or waiting, posts that
its repair cannot be completed. The player's engineering pane is updated.
================
*/
// FUNCTION: STBC 0x005652a0
void RepairSubsystem::Update( float deltaTime ) {
	PoweredSubsystem::Update( deltaTime );
	if ( !IsOn() ) {
		return;
	}
	if ( g_kUtopiaModule.IsMultiplayer() == false || ( g_kUtopiaModule.IsMultiplayer() == true && g_kUtopiaModule.IsHost() ) ) {
		float repairPoints = GetProperty()->GetMaxRepairPoints() * GetConditionPercentage() * deltaTime;
		NiTListIterator pos = repairList.GetHeadPos();
		int i = 0;
		int numTeams = GetProperty()->GetNumRepairTeams();
		int count = repairList.GetSize();
		while ( pos != NULL && i < numTeams ) {
			ShipSubsystem *subsystem = repairList.GetNext( pos );
			if ( subsystem->GetCondition() <= 0.0f ) {
				TGObjPtrEvent *event = new TGObjPtrEvent;
				event->SetSource( this );
				event->SetDestination( GetParentShip() );
				event->SetObjPtr( subsystem );
				event->SetEventType( ET_REPAIR_CANNOT_BE_COMPLETED );
				g_kEventManager.AddEvent( event );
			} else {
				subsystem->Repair( repairPoints / ( count < numTeams ? count : numTeams ) );
				float condition = subsystem->GetCondition();
				if ( condition / subsystem->GetMaxCondition() >= 1.0f ) {
					TGObjPtrEvent *event = new TGObjPtrEvent;
					event->SetSource( this );
					event->SetDestination( GetParentShip() );
					event->SetObjPtr( subsystem );
					event->SetEventType( ET_REPAIR_COMPLETED );
					g_kEventManager.AddEvent( event );
				}
				i++;
			}
		}
		while ( pos != NULL ) {
			ShipSubsystem *subsystem = repairList.GetNext( pos );
			if ( subsystem->GetCondition() <= 0.0f ) {
				TGObjPtrEvent *event = new TGObjPtrEvent;
				event->SetSource( this );
				event->SetDestination( GetParentShip() );
				event->SetObjPtr( subsystem );
				event->SetEventType( ET_REPAIR_CANNOT_BE_COMPLETED );
				g_kEventManager.AddEvent( event );
			}
		}
	}
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player != NULL && player == GetParentShip() && EngRepairPane::GetRepairPane() != NULL ) {
		EngRepairPane::GetRepairPane()->UpdateAreas();
	}
}

/*
================
RepairSubsystem::AddSubsystem

A subsystem that is not on the repair list yet joins it when it has any
condition left; a destroyed one goes to the player's repair pane as a
destroyed system instead. False when it was on the list already.
================
*/
// FUNCTION: STBC 0x00565520
bool RepairSubsystem::AddSubsystem( ShipSubsystem *subsystem ) {
	if ( repairList.FindPos( subsystem ) ) {
		return false;
	}
	if ( subsystem->GetCondition() <= 0.0f ) {
		ShipClass *player = Game::GetCurrentPlayer();
		if ( player == subsystem->GetParentShip() && EngRepairPane::GetRepairPane() != NULL ) {
			EngRepairPane::GetRepairPane()->RemoveSubsystem( subsystem );
			EngRepairPane::GetRepairPane()->AddDestroyedSubsystem( subsystem );
		}
	} else {
		repairList.AddTail( subsystem );
	}
	return true;
}

/*
================
RepairSubsystem::IncreasePriority

Moves the subsystem one place towards the front of the repair list and
updates the repair pane; nothing when it is already first. Nothing calls it.
================
*/
// FUNCTION: STBC 0x00565600
void RepairSubsystem::IncreasePriority( ShipSubsystem *subsystem ) {
	NiTListIterator pos = repairList.FindPos( subsystem );
	if ( pos != NULL ) {
		if ( pos == repairList.GetHeadPos() ) {
			return;
		}
		NiTListIterator prev = repairList.GetPrevPos( pos );
		repairList.RemovePos( pos );
		repairList.InsertBefore( prev, subsystem );
	}
	UpdateRepairPane();
}

/*
================
RepairSubsystem::DecreasePriority

Moves the subsystem one place towards the end of the repair list and
updates the repair pane; nothing when it is already last. Nothing calls it.
================
*/
// FUNCTION: STBC 0x00565750
void RepairSubsystem::DecreasePriority( ShipSubsystem *subsystem ) {
	NiTListIterator pos = repairList.FindPos( subsystem );
	if ( pos != NULL ) {
		if ( pos == repairList.GetTailPos() ) {
			return;
		}
		NiTListIterator next = repairList.GetNextPos( pos );
		repairList.RemovePos( pos );
		repairList.InsertAfter( next, subsystem );
	}
	UpdateRepairPane();
}

/*
================
RepairSubsystem::IsBeingRepaired

Whether the subsystem is one of the first subsystems on the repair list,
as many as there are repair teams.
================
*/
// FUNCTION: STBC 0x00565890
bool RepairSubsystem::IsBeingRepaired( ShipSubsystem *subsystem ) {
	NiTListIterator pos = repairList.GetHeadPos();
	int numTeams = GetProperty()->GetNumRepairTeams();
	for ( int i = 0; i < numTeams; i++ ) {
		if ( repairList.GetNext( pos ) == subsystem ) {
			return true;
		}
	}
	return false;
}

/*
================
RepairSubsystem::HandleHitEvent

A subsystem that was damaged joins the repair list.
================
*/
// FUNCTION: STBC 0x005658d0
void RepairSubsystem::HandleHitEvent( TGEvent *event ) {
	ShipSubsystem *subsystem = (ShipSubsystem *)( (TGObjPtrEvent *)event )->GetObjPtr();
	if ( subsystem != NULL ) {
		AddToRepairList( subsystem, true );
	}
	CallNextHandler( event );
}

/*
================
RepairSubsystem::AddToRepairList

On the host of a multiplayer game, the clients are told about the
subsystem. (The second argument is not used.)
================
*/
// FUNCTION: STBC 0x00565900
void RepairSubsystem::AddToRepairList( ShipSubsystem *subsystem, bool ) {
	if ( AddSubsystem( subsystem ) && g_kUtopiaModule.IsMultiplayer() && g_kUtopiaModule.IsHost() ) {
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_ADD_TO_REPAIR_LIST );
		event->SetDestination( this );
		event->SetSource( subsystem );
		g_kEventManager.AddEvent( event );
	}
}

/*
================
RepairSubsystem::HandleRepairCompleted

The repaired subsystem leaves the repair list, and the player's repair
pane drops it.
================
*/
// FUNCTION: STBC 0x00565980
void RepairSubsystem::HandleRepairCompleted( TGEvent *event ) {
	ShipSubsystem *subsystem = (ShipSubsystem *)( (TGObjPtrEvent *)event )->GetObjPtr();
	ShipClass *player = Game::GetCurrentPlayer();
	if ( subsystem != NULL ) {
		repairList.Remove( subsystem );
		if ( player == subsystem->GetParentShip() && EngRepairPane::GetRepairPane() != NULL ) {
			EngRepairPane::GetRepairPane()->RemoveSubsystem( subsystem );
		}
	}
	CallNextHandler( event );
}

/*
================
RepairSubsystem::HandleSubsystemRebuilt

A rebuilt subsystem leaves the repair pane, and joins the repair list
again while it is not at its full condition.
================
*/
// FUNCTION: STBC 0x00565a10
void RepairSubsystem::HandleSubsystemRebuilt( TGEvent *event ) {
	ShipSubsystem *subsystem = ShipSubsystem::Cast( event->GetSource() );
	ShipClass *player = Game::GetCurrentPlayer();
	if ( subsystem != NULL && player != NULL ) {
		// BUG: the pane is used without the NULL test the other handlers make.
		EngRepairPane::GetRepairPane()->RemoveSubsystem( subsystem );
		float condition = subsystem->GetCondition();
		if ( condition < subsystem->GetMaxCondition() ) {
			AddToRepairList( subsystem, false );
		}
	}
	CallNextHandler( event );
}

/*
================
RepairSubsystem::HandleRepairCannotBeCompleted

The subsystem leaves the repair list, and the player's repair pane moves
it to the destroyed systems.
================
*/
// FUNCTION: STBC 0x00565a80
void RepairSubsystem::HandleRepairCannotBeCompleted( TGEvent *event ) {
	ShipSubsystem *subsystem = (ShipSubsystem *)( (TGObjPtrEvent *)event )->GetObjPtr();
	ShipClass *player = Game::GetCurrentPlayer();
	if ( subsystem != NULL ) {
		repairList.Remove( subsystem );
		if ( player == subsystem->GetParentShip() && EngRepairPane::GetRepairPane() != NULL ) {
			EngRepairPane::GetRepairPane()->RemoveSubsystem( subsystem );
			EngRepairPane::GetRepairPane()->AddDestroyedSubsystem( subsystem );
		}
	}
	CallNextHandler( event );
}

/*
================
RepairSubsystem::HandleAddToRepairList

On a client, the event's source joins the repair list; the host adds it
itself.
================
*/
// FUNCTION: STBC 0x00565b30
void RepairSubsystem::HandleAddToRepairList( TGEvent *event ) {
	if ( !g_kUtopiaModule.IsHost() ) {
		AddToRepairList( (ShipSubsystem *)event->GetSource(), false );
	}
}

/*
================
RepairSubsystem::HandleIncreasePriorityEvent

A subsystem on the repair list moves to its end when a team is on it and to
its front otherwise; the repair pane is updated either way.
================
*/
// FUNCTION: STBC 0x00565b50
void RepairSubsystem::HandleIncreasePriorityEvent( TGEvent *event ) {
	ShipSubsystem *subsystem = (ShipSubsystem *)( (TGObjPtrEvent *)event )->GetObjPtr();
	if ( subsystem != NULL ) {
		NiTListIterator pos = repairList.FindPos( subsystem );
		if ( pos != NULL ) {
			bool beingRepaired = IsBeingRepaired( subsystem );
			repairList.RemovePos( pos );
			if ( beingRepaired == true ) {
				repairList.AddTail( subsystem );
			} else {
				repairList.AddHead( subsystem );
			}
		}
		UpdateRepairPane();
	}
	CallNextHandler( event );
}

/*
================
RepairSubsystem::HandleSetPlayer

The player changed: the repair pane shows the new player's repair
subsystem.
================
*/
// FUNCTION: STBC 0x00565cd0
void RepairSubsystem::HandleSetPlayer( TGEventHandlerObject *object, TGEvent *event ) {
	EngRepairPane *pane = EngRepairPane::GetRepairPane();
	ShipClass *player = Game::GetCurrentPlayer();
	if ( pane != NULL && player != ShipClass::Cast( event->GetSource() ) ) {
		pane->ClearAreas();
		if ( player != NULL ) {
			RepairSubsystem *repair = player->GetRepairSubsystem();
			pane->SetRepairSubsystem( repair );
			pane->SetNumRepairTeams( repair->GetProperty()->GetNumRepairTeams() );
		}
	}
}

/*
================
RepairSubsystem::UpdateRepairPane

Updates the repair pane's areas, when there is a pane.
================
*/
// FUNCTION: STBC 0x00565d30
void RepairSubsystem::UpdateRepairPane( void ) {
	if ( EngRepairPane::GetRepairPane() != NULL ) {
		EngRepairPane::GetRepairPane()->UpdateAreas();
	}
}

/*
================
RepairSubsystem::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00565d40
void RepairSubsystem::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RepairSubsystem::HandleHitEvent, "RepairSubsystem::HandleHitEvent" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RepairSubsystem::HandleRepairCompleted, "RepairSubsystem::HandleRepairCompleted" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RepairSubsystem::HandleSubsystemRebuilt, "RepairSubsystem::HandleSubsystemRebuilt" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RepairSubsystem::HandleRepairCannotBeCompleted, "RepairSubsystem::HandleRepairCannotBeCompleted" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RepairSubsystem::HandleIncreasePriorityEvent, "RepairSubsystem::HandleIncreasePriorityEvent" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RepairSubsystem::HandleAddToRepairList, "RepairSubsystem::HandleAddToRepairList" );
	g_kEventManager.RegisterHandlerFunction( RepairSubsystem::HandleSetPlayer, "RepairSubsystem::HandleSetPlayer" );
}

/*
================
RepairSubsystem::RegisterHandlers

Besides the class's own handlers, every change of player reaches
HandleSetPlayer.
================
*/
// FUNCTION: STBC 0x00565dd0
void RepairSubsystem::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_REPAIR_INCREASE_PRIORITY, "RepairSubsystem::HandleIncreasePriorityEvent" );
	AddMethodHandlerForClass( &classHandlers, ET_ADD_TO_REPAIR_LIST, "RepairSubsystem::HandleAddToRepairList" );
	g_kEventManager.AddBroadcastFuncHandler( ET_SET_PLAYER, NULL, "RepairSubsystem::HandleSetPlayer" );
}

/*
================
RepairSubsystem::Serialize

The repair list: its length, then each subsystem's ID.
================
*/
// FUNCTION: STBC 0x00565e20
bool RepairSubsystem::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystem::Serialize( stream ) ) {
		return false;
	}

	stream->WriteLong( repairList.GetSize() );
	NiTListIterator pos = repairList.GetHeadPos();
	while ( pos ) {
		ShipSubsystem *subsystem = repairList.GetNext( pos );
		stream->WriteID( subsystem ? subsystem->GetObjID() : 0 );
	}
	return true;
}

/*
================
RepairSubsystem::UnSerialize

Reads what Serialize writes; the subsystems stay IDs until
PostFixUp.
================
*/
// FUNCTION: STBC 0x00565e80
bool RepairSubsystem::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystem::UnSerialize( stream ) ) {
		return false;
	}

	int count = stream->ReadLong();
	for ( int i = 0; i < count; i++ ) {
		repairList.AddTail( (ShipSubsystem *)stream->ReadID() );
	}
	return true;
}

/*
================
RepairSubsystem::FixUpPointers

Fails when a subsystem on the repair list has not been loaded.
================
*/
// FUNCTION: STBC 0x00565f10
bool RepairSubsystem::FixUpPointers( void ) {
	if ( !PoweredSubsystem::FixUpPointers() ) {
		return false;
	}

	NiTListIterator pos = repairList.GetHeadPos();
	while ( pos != NULL ) {
		ShipSubsystem *subsystem = repairList.GetNext( pos );
		if ( subsystem != NULL && GetTGObjectPtr( (long)subsystem ) == NULL ) {
			return false;
		}
	}
	return true;
}

/*
================
RepairSubsystem::PostFixUp

Turns the IDs on the repair list back into subsystems, keeping the order.
================
*/
// FUNCTION: STBC 0x00565f50
void RepairSubsystem::PostFixUp( void ) {
	ShipSubsystem::PostFixUp();
	NiTList<ShipSubsystem *> subsystems( 2 );
	NiTListIterator pos = repairList.GetHeadPos();
	while ( pos != NULL ) {
		long id = (long)repairList.GetNext( pos );
		subsystems.AddTail( id != 0 ? (ShipSubsystem *)GetTGObjectPtr( id ) : NULL );
	}
	repairList.RemoveAll();
	pos = subsystems.GetHeadPos();
	while ( pos != NULL ) {
		repairList.AddTail( subsystems.GetNext( pos ) );
	}
}
