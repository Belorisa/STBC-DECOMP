/*
===============================================================================

	ProximityCheck.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ProximityCheck.h"
#include "SetClass.h"
#include "SetManager.h"
#include "ProximityManager.h"
#include "ProximityEvent.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005a65c0 _$E36
// FUNCTION: STBC 0x005a65d0 _$E33
// FUNCTION: STBC 0x005a65e0 _$E35
// FUNCTION: STBC 0x005a65f0 _$E34
// FUNCTION: STBC 0x005a6770 _$E42
// FUNCTION: STBC 0x005a6780 _$E39
// FUNCTION: STBC 0x005a6790 _$E41
// FUNCTION: STBC 0x005a67a0 _$E40

// A static of an included header: its initialiser with a guard byte, and the exit-time registration.
// FUNCTION: STBC 0x005a7250 _$E581
// FUNCTION: STBC 0x005a7270 _$E580

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005a6840 _$E87
// FUNCTION: STBC 0x005a6850 _$E86
// FUNCTION: STBC 0x005a6860 _$E91
// FUNCTION: STBC 0x005a6870 _$E90
// FUNCTION: STBC 0x005a6880 _$E111
// FUNCTION: STBC 0x005a6890 _$E110
// FUNCTION: STBC 0x005a68a0 _$E115
// FUNCTION: STBC 0x005a68b0 _$E114
// FUNCTION: STBC 0x005a68c0 _$E119
// FUNCTION: STBC 0x005a68d0 _$E118
// FUNCTION: STBC 0x005a6920 _$E123
// FUNCTION: STBC 0x005a6930 _$E122
// FUNCTION: STBC 0x005a6940 _$E129
// FUNCTION: STBC 0x005a6950 _$E128
// FUNCTION: STBC 0x005a6960 _$E140
// FUNCTION: STBC 0x005a6970 _$E139
// FUNCTION: STBC 0x005a6980 _$E154
// FUNCTION: STBC 0x005a6990 _$E153
// FUNCTION: STBC 0x005a69a0 _$E159
// FUNCTION: STBC 0x005a69b0 _$E158
// FUNCTION: STBC 0x005a69c0 _$E168
// FUNCTION: STBC 0x005a69d0 _$E167
// FUNCTION: STBC 0x005a69e0 _$E172
// FUNCTION: STBC 0x005a69f0 _$E171
// FUNCTION: STBC 0x005a6a00 _$E179
// FUNCTION: STBC 0x005a6a10 _$E178
// FUNCTION: STBC 0x005a6a20 _$E186
// FUNCTION: STBC 0x005a6a30 _$E185
// FUNCTION: STBC 0x005a6a40 _$E196
// FUNCTION: STBC 0x005a6a50 _$E195
// FUNCTION: STBC 0x005a6a60 _$E200
// FUNCTION: STBC 0x005a6a70 _$E199
// FUNCTION: STBC 0x005a6a80 _$E205
// FUNCTION: STBC 0x005a6a90 _$E204
// FUNCTION: STBC 0x005a6aa0 _$E210
// FUNCTION: STBC 0x005a6ab0 _$E209
// FUNCTION: STBC 0x005a6ac0 _$E219
// FUNCTION: STBC 0x005a6ad0 _$E218
// FUNCTION: STBC 0x005a6ae0 _$E223
// FUNCTION: STBC 0x005a6af0 _$E222
// FUNCTION: STBC 0x005a6b00 _$E230
// FUNCTION: STBC 0x005a6b10 _$E229
// FUNCTION: STBC 0x005a6b20 _$E234
// FUNCTION: STBC 0x005a6b30 _$E233
// FUNCTION: STBC 0x005a6b40 _$E240
// FUNCTION: STBC 0x005a6b50 _$E239
// FUNCTION: STBC 0x005a6b60 _$E244
// FUNCTION: STBC 0x005a6b70 _$E243
// FUNCTION: STBC 0x005a6b80 _$E248
// FUNCTION: STBC 0x005a6b90 _$E247
// FUNCTION: STBC 0x005a6ba0 _$E252
// FUNCTION: STBC 0x005a6bb0 _$E251
// FUNCTION: STBC 0x005a6bc0 _$E256
// FUNCTION: STBC 0x005a6bd0 _$E255
// FUNCTION: STBC 0x005a6be0 _$E260
// FUNCTION: STBC 0x005a6bf0 _$E259
// FUNCTION: STBC 0x005a6c00 _$E264
// FUNCTION: STBC 0x005a6c10 _$E263
// FUNCTION: STBC 0x005a6c20 _$E268
// FUNCTION: STBC 0x005a6c30 _$E267
// FUNCTION: STBC 0x005a6c40 _$E272
// FUNCTION: STBC 0x005a6c50 _$E271
// FUNCTION: STBC 0x005a6c60 _$E276
// FUNCTION: STBC 0x005a6c70 _$E275
// FUNCTION: STBC 0x005a6c80 _$E281
// FUNCTION: STBC 0x005a6c90 _$E280
// FUNCTION: STBC 0x005a6ca0 _$E286
// FUNCTION: STBC 0x005a6cb0 _$E285
// FUNCTION: STBC 0x005a6cc0 _$E290
// FUNCTION: STBC 0x005a6cd0 _$E289
// FUNCTION: STBC 0x005a6ce0 _$E295
// FUNCTION: STBC 0x005a6cf0 _$E294
// FUNCTION: STBC 0x005a6d00 _$E299
// FUNCTION: STBC 0x005a6d10 _$E298
// FUNCTION: STBC 0x005a6d20 _$E303
// FUNCTION: STBC 0x005a6d30 _$E302
// FUNCTION: STBC 0x005a6d40 _$E307
// FUNCTION: STBC 0x005a6d50 _$E306
// FUNCTION: STBC 0x005a6d60 _$E311
// FUNCTION: STBC 0x005a6d70 _$E310
// FUNCTION: STBC 0x005a6d80 _$E316
// FUNCTION: STBC 0x005a6d90 _$E315
// FUNCTION: STBC 0x005a6da0 _$E320
// FUNCTION: STBC 0x005a6db0 _$E319
// FUNCTION: STBC 0x005a6dc0 _$E324
// FUNCTION: STBC 0x005a6dd0 _$E323
// FUNCTION: STBC 0x005a6de0 _$E328
// FUNCTION: STBC 0x005a6df0 _$E327
// FUNCTION: STBC 0x005a6e00 _$E334
// FUNCTION: STBC 0x005a6e10 _$E333
// FUNCTION: STBC 0x005a6e90 _$E339
// FUNCTION: STBC 0x005a6ea0 _$E338
// FUNCTION: STBC 0x005a6eb0 _$E344
// FUNCTION: STBC 0x005a6ec0 _$E343
// FUNCTION: STBC 0x005a6ed0 _$E348
// FUNCTION: STBC 0x005a6ee0 _$E347
// FUNCTION: STBC 0x005a6ef0 _$E353
// FUNCTION: STBC 0x005a6f00 _$E352
// FUNCTION: STBC 0x005a6f10 _$E357
// FUNCTION: STBC 0x005a6f20 _$E356
// FUNCTION: STBC 0x005a6f30 _$E361
// FUNCTION: STBC 0x005a6f40 _$E360
// FUNCTION: STBC 0x005a6f50 _$E366
// FUNCTION: STBC 0x005a6f60 _$E365
// FUNCTION: STBC 0x005a6f70 _$E370
// FUNCTION: STBC 0x005a6f80 _$E369
// FUNCTION: STBC 0x005a6f90 _$E375
// FUNCTION: STBC 0x005a6fa0 _$E374
// FUNCTION: STBC 0x005a6fb0 _$E379
// FUNCTION: STBC 0x005a6fc0 _$E378
// FUNCTION: STBC 0x005a6fd0 _$E383
// FUNCTION: STBC 0x005a6fe0 _$E382
// FUNCTION: STBC 0x005a6ff0 _$E388
// FUNCTION: STBC 0x005a7000 _$E387
// FUNCTION: STBC 0x005a7010 _$E393
// FUNCTION: STBC 0x005a7020 _$E392
// FUNCTION: STBC 0x005a7030 _$E397
// FUNCTION: STBC 0x005a7040 _$E396
// FUNCTION: STBC 0x005a7050 _$E401
// FUNCTION: STBC 0x005a7060 _$E400
// FUNCTION: STBC 0x005a7070 _$E406
// FUNCTION: STBC 0x005a7080 _$E405
// FUNCTION: STBC 0x005a7090 _$E410
// FUNCTION: STBC 0x005a70a0 _$E409
// FUNCTION: STBC 0x005a70b0 _$E414
// FUNCTION: STBC 0x005a70c0 _$E413
// FUNCTION: STBC 0x005a70d0 _$E418
// FUNCTION: STBC 0x005a70e0 _$E417
// FUNCTION: STBC 0x005a70f0 _$E422
// FUNCTION: STBC 0x005a7100 _$E421
// FUNCTION: STBC 0x005a7110 _$E431
// FUNCTION: STBC 0x005a7120 _$E430
// FUNCTION: STBC 0x005a71f0 _$E436
// FUNCTION: STBC 0x005a7200 _$E435
// FUNCTION: STBC 0x005a7210 _$E440
// FUNCTION: STBC 0x005a7220 _$E439
// FUNCTION: STBC 0x005a7230 _$E445
// FUNCTION: STBC 0x005a7240 _$E444
// FUNCTION: STBC 0x005a7280 _$E450
// FUNCTION: STBC 0x005a7290 _$E449
// FUNCTION: STBC 0x005a72a0 _$E520
// FUNCTION: STBC 0x005a72b0 _$E519
// FUNCTION: STBC 0x005a72c0 _$E525
// FUNCTION: STBC 0x005a72d0 _$E524
// FUNCTION: STBC 0x005a72e0 _$E529
// FUNCTION: STBC 0x005a72f0 _$E528

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x005a5160 _$E562
// FUNCTION: STBC 0x005a5170 _$E558
// FUNCTION: STBC 0x005a5180 _$E561
// FUNCTION: STBC 0x005a5190 _$E559
// DATA: STBC 0x0098e518
TGEventHandlerTable ProximityCheck::classHandlers;

/*
================
ProximityCheck::AddToSet

Adds the check to the set's list of its class type, and to those of its
base classes.
================
*/
// FUNCTION: STBC 0x005a51b0
void ProximityCheck::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_PROXIMITY_CHECK );
		ObjectClass::AddToSet( set );
	}
}

/*
================
ProximityCheck::RemoveFromSet
================
*/
// FUNCTION: STBC 0x005a51e0
void ProximityCheck::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_PROXIMITY_CHECK );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
ProximityCheck::GetClassObjects

The set's proximity checks and their number; NULL and 0 when there are
none.
================
*/
// FUNCTION: STBC 0x005a5210
ProximityCheck **ProximityCheck::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (ProximityCheck **)set->objectTable.GetObjects( CT_PROXIMITY_CHECK, count );
	}
	*count = 0;
	return NULL;
}

/*
================
ProximityCheck::GetNumClassObjects

The number of the set's proximity checks.
================
*/
// FUNCTION: STBC 0x005a5240
int ProximityCheck::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_PROXIMITY_CHECK );
	}
	return 0;
}

/*
================
ProximityCheck::GetObjectByID

The proximity check with the given ID in the set, or among every object
when the set is NULL; NULL when it is none or not a ProximityCheck.
================
*/
// FUNCTION: STBC 0x005a5260
ProximityCheck *ProximityCheck::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
			return (ProximityCheck *)object;
		}
		return NULL;
	}
	return (ProximityCheck *)set->GetClassObject( CT_PROXIMITY_CHECK, id );
}

/*
================
ProximityCheck::GetObject

The proximity check of the name in the set, or in any set when the set is
NULL, the last set first.
================
*/
// FUNCTION: STBC 0x005a52d0 ?GetObjectA@ProximityCheck@@SAPAV1@PAVSetClass@@PAD@Z
ProximityCheck *ProximityCheck::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_PROXIMITY_CHECK, name );
		}
		return (ProximityCheck *)object;
	}
	return (ProximityCheck *)set->GetClassObject( CT_PROXIMITY_CHECK, name );
}

/*
================
ProximityCheck::Cast

The object as a ProximityCheck; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005a5330
ProximityCheck *ProximityCheck::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
		return (ProximityCheck *)object;
	}
	return NULL;
}

// The list's initialiser, constructor, exit-time registration and destructor.
// FUNCTION: STBC 0x005a5360 _$E568
// FUNCTION: STBC 0x005a5370 _$E564
// FUNCTION: STBC 0x005a53a0 _$E567
// FUNCTION: STBC 0x005a53b0 _$E565
// DATA: STBC 0x0098e4a0
NiTList<ProximityCheck *> ProximityCheck::checks( 2 );

// DATA: STBC 0x008e5f54
int ProximityCheck::currentFrame = 1;

/*
================
ProximityCheck::ProximityCheck

A check that sends ProximityEvents of the type to the destination (the
triggering object when it is NULL).
================
*/
// FUNCTION: STBC 0x005a5420 ??0ProximityCheck@@QAE@HPAVTGEventHandlerObject@@@Z
ProximityCheck::ProximityCheck( int triggerEventType_, TGEventHandlerObject *triggerDestination_ ) : manager( NULL ),
		triggerEventType( triggerEventType_ ), triggerDestination( triggerDestination_ ), triggerEvent( NULL ),
		radius( 0.0f ), ignoreObjectSize( false ), checkList( 37 ), objectFlags( 37 ), updateFrame( 0 ) {
	SetCollisionFlags( GetCollisionFlags() & ~( CFB_MEMBER_GROUP_1 | CFB_MEMBER_GROUP_2 ) );
	SetCollisionFlags( GetCollisionFlags() & ~CFB_COLLIDES_WITH_GROUP_3 );
	checks.AddTail( this );
}

/*
================
ProximityCheck::ProximityCheck

A check that sends a copy of the event when an object triggers it.
================
*/
// FUNCTION: STBC 0x005a5610 ??0ProximityCheck@@QAE@PAVTGEvent@@@Z
ProximityCheck::ProximityCheck( TGEvent *event ) : manager( NULL ), triggerEventType( 0 ), triggerDestination( NULL ),
		triggerEvent( event ), radius( 0.0f ), ignoreObjectSize( false ), checkList( 37 ), objectFlags( 37 ),
		updateFrame( 0 ) {
	SetCollisionFlags( GetCollisionFlags() & ~( CFB_MEMBER_GROUP_1 | CFB_MEMBER_GROUP_2 ) );
	SetCollisionFlags( GetCollisionFlags() & ~CFB_COLLIDES_WITH_GROUP_3 );
	checks.AddTail( this );
}

/*
================
ProximityCheck::~ProximityCheck

Leaves the list of checks and deletes the event it sends.
================
*/
// FUNCTION: STBC 0x005a5800
ProximityCheck::~ProximityCheck( void ) {
	checks.Remove( this );
	if ( triggerEvent != NULL ) {
		delete triggerEvent;
	}
}

/*
================
ProximityCheck::UpdateChecks

Brings at most maxChecks checks up to the update frame, the ones that
aren't yet; once every check is, starts the next frame (invented name).
================
*/
// FUNCTION: STBC 0x005a59c0
void ProximityCheck::UpdateChecks( int maxChecks ) {
	int updated = 0;
	int upToDate = 0;
	if ( checks.GetSize() == 0 ) {
		return;
	}
	for ( ;; ) {
		NiTListIterator pos = checks.GetHeadPos();
		while ( pos ) {
			if ( updated >= maxChecks ) {
				return;
			}
			ProximityCheck *check = checks.GetNext( pos );
			if ( check->updateFrame != currentFrame ) {
				check->UpdateObjects( currentFrame );
				updated++;
			} else {
				upToDate++;
			}
		}
		if ( updated >= maxChecks || upToDate == 0 ) {
			return;
		}
		if ( upToDate == checks.GetSize() ) {
			currentFrame++;
		}
		upToDate = 0;
	}
}

/*
================
ProximityCheck::UpdateObjects

Checks each object on the list that no check flagged since the last
update, and clears the flags (invented name).
================
*/
// FUNCTION: STBC 0x005a5a30
void ProximityCheck::UpdateObjects( int frame ) {
	updateFrame = frame;
	if ( manager == NULL ) {
		return;
	}
	SetClass *set = manager->set;
	if ( set == NULL ) {
		return;
	}
	NiTMapIterator pos = objectFlags.GetFirstPos();
	while ( pos ) {
		long id;
		bool flagged;
		objectFlags.GetNext( pos, id, flagged );
		if ( !flagged ) {
			ObjectClass *object = ObjectClass::GetObjectByID( set, id );
			if ( object != NULL ) {
				CheckProximity( object );
			}
		}
		objectFlags.SetAt( id, false );
	}
}

// The exit-time destructor of GetWorldBound's bound.
// FUNCTION: STBC 0x005a5c00 _$E571

/*
================
ProximityCheck::GetWorldBound

The sphere of the check's radius around its world position.
================
*/
// FUNCTION: STBC 0x005a5b80
NiBound &ProximityCheck::GetWorldBound( void ) {
	static NiBound bound;
	bound.SetCenterAndRadius( GetWorldLocation(), radius );
	return bound;
}

/*
================
ProximityCheck::AddObjectToCheckList
================
*/
// FUNCTION: STBC 0x005a5c10
void ProximityCheck::AddObjectToCheckList( ObjectClass *object, int triggerType ) {
	AddObjectToCheckListByID( object->GetObjID(), triggerType );
}

/*
================
ProximityCheck::AddObjectToCheckListByID

Checks the object with the trigger type, and notes that it is not yet
flagged.
================
*/
// FUNCTION: STBC 0x005a5c30
void ProximityCheck::AddObjectToCheckListByID( long id, int triggerType ) {
	checkList.SetAt( id, triggerType );
	objectFlags.SetAt( id, false );
}

/*
================
ProximityCheck::AddObjectListToCheckList

Checks each of the count objects with the trigger type.
================
*/
// FUNCTION: STBC 0x005a5d50
void ProximityCheck::AddObjectListToCheckList( ObjectClass **objects, int count, int triggerType ) {
	for ( int i = 0; i < count; i++ ) {
		AddObjectToCheckList( objects[i], triggerType );
	}
}

/*
================
ProximityCheck::AddObjectTypeToCheckList

Checks every object of the class.
================
*/
// FUNCTION: STBC 0x005a5d80
void ProximityCheck::AddObjectTypeToCheckList( int type ) {
	typeCheckList.push_back( std::pair<int, int>( type, 0 ) );
}

/*
================
ProximityCheck::FindTriggerType

An object is on the list by its ID, or by being of a listed type.
================
*/
// FUNCTION: STBC 0x005a5de0
bool ProximityCheck::FindTriggerType( ObjectClass *object, int *triggerType ) {
	int value;
	if ( checkList.GetAt( object->GetObjID(), value ) ) {
		if ( triggerType != NULL ) {
			*triggerType = value;
		}
		return true;
	}
	std::list< std::pair<int, int> >::iterator it;
	for ( it = typeCheckList.begin(); it != typeCheckList.end(); ++it ) {
		if ( object->IsTypeOf( (*it).first ) ) {
			if ( triggerType != NULL ) {
				*triggerType = (*it).second;
			}
			return true;
		}
	}
	return false;
}

/*
================
ProximityCheck::GetTriggerType

The trigger type the object is on the list with; TT_INVALID when it is not.
================
*/
// FUNCTION: STBC 0x005a5e90
int ProximityCheck::GetTriggerType( ObjectClass *object ) {
	int triggerType = TT_INVALID;
	FindTriggerType( object, &triggerType );
	return triggerType;
}

/*
================
ProximityCheck::SetTriggerType

Changes the trigger type of an object that is on the list; an object that
is not is left off.
================
*/
// FUNCTION: STBC 0x005a5eb0
void ProximityCheck::SetTriggerType( ObjectClass *object, int triggerType ) {
	int current;
	if ( checkList.GetAt( object->GetObjID(), current ) ) {
		checkList.SetAt( object->GetObjID(), triggerType );
	}
}

/*
================
ProximityCheck::RemoveObjectFromCheckList
================
*/
// FUNCTION: STBC 0x005a5f80
void ProximityCheck::RemoveObjectFromCheckList( ObjectClass *object ) {
	RemoveObjectFromCheckListByID( object->GetObjID() );
}

/*
================
ProximityCheck::RemoveObjectFromCheckListByID
================
*/
// FUNCTION: STBC 0x005a5f90
void ProximityCheck::RemoveObjectFromCheckListByID( long id ) {
	checkList.RemoveAt( id );
	objectFlags.RemoveAt( id );
}

/*
================
ProximityCheck::RemoveObjectTypeFromCheckList
================
*/
// FUNCTION: STBC 0x005a60c0
void ProximityCheck::RemoveObjectTypeFromCheckList( int type ) {
	typeCheckList.remove( std::pair<int, int>( type, 0 ) );
}

/*
================
ProximityCheck::ClearCheckList

Neither the objects nor the classes are checked any more.
================
*/
// FUNCTION: STBC 0x005a6120
void ProximityCheck::ClearCheckList( void ) {
	checkList.RemoveAll();
	typeCheckList.clear();
}

/*
================
ProximityCheck::CheckProximity

For an object on the check list: notes it as flagged and, by its trigger
type, sends the trigger events when the gap between the two spheres is
negative (TT_INSIDE) or positive (TT_OUTSIDE). The object's own radius counts unless
the check ignores object sizes.
================
*/
// FUNCTION: STBC 0x005a61c0
void ProximityCheck::CheckProximity( ObjectClass *object ) {
	int triggerType;
	if ( FindTriggerType( object, &triggerType ) ) {
		objectFlags.SetAt( object->GetObjID(), true );

		NiPoint3 offset = object->GetWorldLocation() - GetWorldLocation();
		float gap = offset.Length() - GetRadius();
		if ( !ignoreObjectSize ) {
			gap -= object->GetRadius();
		}
		if ( ( gap < 0.0f && triggerType == TT_INSIDE ) || ( gap > 0.0f && triggerType == TT_OUTSIDE ) ) {
			ThrowProximityEvent( object );
		}
	}
}

/*
================
ProximityCheck::RemoveAndDelete

Leaves the manager's set and deletes itself in two stages.
================
*/
// FUNCTION: STBC 0x005a6340
void ProximityCheck::RemoveAndDelete( void ) {
	if ( manager != NULL ) {
		manager->RemoveObject( this );
	}
	TGEvent *event = new TGEvent;
	event->SetEventType( ET_DELETE_OBJECT_PUBLIC );
	event->SetDestination( this );
	g_kEventManager.AddEvent( event );
}

/*
================
ProximityCheck::ThrowProximityEvent

An object triggered the check: sends the check's ProximityEvent, to its
destination or else to the object, and a copy of the check's other event.
================
*/
// FUNCTION: STBC 0x005a63a0
void ProximityCheck::ThrowProximityEvent( ObjectClass *object ) {
	if ( triggerEventType != 0 ) {
		ProximityEvent *event = new ProximityEvent;
		event->SetEventType( triggerEventType );
		event->SetProximityCheck( this );
		if ( triggerDestination != NULL ) {
			event->SetDestination( triggerDestination );
		} else {
			event->SetDestination( object );
		}
		event->SetObject( object );
		g_kEventManager.AddEvent( event );
	}
	if ( triggerEvent != NULL ) {
		g_kEventManager.AddEvent( triggerEvent->Duplicate() );
	}
}

/*
================
ProximityCheck::Serialize

Writes the trigger, the radius, the lists of objects by ID and by type,
each entry after a true and each list ended by a false.
================
*/
// FUNCTION: STBC 0x005a6460
bool ProximityCheck::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( triggerEventType );
	stream->WriteID( GetSavedID( triggerDestination ) );
	stream->WriteID( GetSavedID( triggerEvent ) );
	stream->WriteFloat( radius );
	stream->WriteBool( ignoreObjectSize );
	stream->WriteInt( updateFrame );

	NiTMapIterator pos = checkList.GetFirstPos();
	while ( pos ) {
		long id;
		int triggerType;
		stream->WriteBool( true );
		checkList.GetNext( pos, id, triggerType );
		stream->WriteID( id );
		stream->WriteLong( triggerType );
	}
	stream->WriteBool( false );

	std::list< std::pair<int, int> >::iterator it;
	for ( it = typeCheckList.begin(); it != typeCheckList.end(); ++it ) {
		stream->WriteBool( true );
		stream->WriteLong( (*it).second );
		stream->WriteLong( (*it).first );
	}
	stream->WriteBool( false );
	return true;
}

/*
================
ProximityCheck::UnSerialize

Reads what Serialize wrote; the destination and the event stay IDs
until PostFixUp. An object type read with a trigger type other than 0
fails the read.
================
*/
// FUNCTION: STBC 0x005a6600
bool ProximityCheck::UnSerialize( TGStream *stream ) {
	manager = NULL;
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}
	triggerEventType = stream->ReadLong();
	triggerDestination = (TGEventHandlerObject *)stream->ReadID();
	triggerEvent = (TGEvent *)stream->ReadID();
	radius = stream->ReadFloat();
	ignoreObjectSize = stream->ReadBool();
	updateFrame = stream->ReadInt();

	while ( stream->ReadBool() == true ) {
		long id = stream->ReadID();
		int triggerType = stream->ReadLong();
		checkList.SetAt( id, triggerType );
	}

	while ( stream->ReadBool() == true ) {
		int triggerType = stream->ReadLong();
		int type = stream->ReadLong();
		if ( triggerType != 0 ) {
			return false;
		}
		AddObjectTypeToCheckList( type );
	}
	return true;
}

/*
================
ProximityCheck::FixUpPointers

Whether the destination and the event UnSerialize read as IDs are
loaded.
================
*/
// FUNCTION: STBC 0x005a67b0
bool ProximityCheck::FixUpPointers( void ) {
	if ( !ObjectClass::FixUpPointers() ) {
		return false;
	}
	if ( triggerDestination != NULL && GetTGObjectPtr( (long)triggerDestination ) == NULL ) {
		return false;
	}
	if ( triggerEvent != NULL && TGEvent::GetTGEventPtr( (long)triggerEvent ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
ProximityCheck::PostFixUp

Turns the destination's and the event's IDs back into pointers.
================
*/
// FUNCTION: STBC 0x005a6800
void ProximityCheck::PostFixUp( void ) {
	ObjectClass::PostFixUp();
	triggerDestination = (TGEventHandlerObject *)GetSavedObject( (long)triggerDestination );
	triggerEvent = TGEvent::GetSavedEvent( (long)triggerEvent );
}

// The <list> instance retail kept from this unit (the destructor erases the
// type list's nodes through it).
// FUNCTION: STBC 0x005a68e0 ?erase@?$list@U?$pair@HH@std@@V?$allocator@U?$pair@HH@std@@@2@@std@@QAE?AViterator@12@V312@@Z
