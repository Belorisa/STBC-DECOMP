/*
===============================================================================

	PhysicsObjectClass.cpp

===============================================================================
*/

#include <iostream>
#include "PhysicsObjectClass.h"
#include "Force.h"
#include "AIManager.h"
#include "ArtificialIntelligence.h"
#include "SetClass.h"
#include "SetManager.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGEvent.h"
#include "TGIntEvent.h"
#include "TGMatrix3.h"
#include "TGBufferStream.h"
#include "TGModelManager.h"
#include "TGAnimNode.h"
#include "NiNode.h"
#include "NiQuaternion.h"
#include "NiMatrix3.h"
#include <string.h>
#include "TGStream.h"
#include "UtopiaModule.h"
#include "PlayerUpdateRecord.h"
#include "Game.h"
#include "MainWindow.h"
#include "MultiplayerGame.h"
#include "MultiplayerPlayer.h"
#include "MultiplayerWindow.h"
#include "ShipClass.h"
#include "TopWindow.h"
#include "TGMessage.h"
#include "NetworkAI.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x005a3a70 _$E499
// FUNCTION: STBC 0x005a3a90 _$E498

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0059fa80 _$E32
// FUNCTION: STBC 0x0059fa90 _$E29
// FUNCTION: STBC 0x0059faa0 _$E31
// FUNCTION: STBC 0x0059fab0 _$E30
// FUNCTION: STBC 0x0059fac0 _$E38
// FUNCTION: STBC 0x0059fad0 _$E35
// FUNCTION: STBC 0x0059fae0 _$E37
// FUNCTION: STBC 0x0059faf0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0059fb00 _$E73
// FUNCTION: STBC 0x0059fb10 _$E72
// FUNCTION: STBC 0x0059fb20 _$E152
// FUNCTION: STBC 0x0059fb30 _$E151
// FUNCTION: STBC 0x0059fb40 _$E77
// FUNCTION: STBC 0x0059fb50 _$E76
// FUNCTION: STBC 0x0059ff00 _$E81
// FUNCTION: STBC 0x0059ff10 _$E80
// FUNCTION: STBC 0x005a0430 _$E85
// FUNCTION: STBC 0x005a0440 _$E84
// FUNCTION: STBC 0x005a0770 _$E89
// FUNCTION: STBC 0x005a0780 _$E88
// FUNCTION: STBC 0x005a1130 _$E104
// FUNCTION: STBC 0x005a1140 _$E103
// FUNCTION: STBC 0x005a2bd0 _$E159
// FUNCTION: STBC 0x005a2be0 _$E158
// FUNCTION: STBC 0x005a3010 _$E172
// FUNCTION: STBC 0x005a3020 _$E171
// FUNCTION: STBC 0x005a3030 _$E109
// FUNCTION: STBC 0x005a3040 _$E108
// FUNCTION: STBC 0x005a3050 _$E245
// FUNCTION: STBC 0x005a3060 _$E244
// FUNCTION: STBC 0x005a3070 _$E113
// FUNCTION: STBC 0x005a3080 _$E112
// FUNCTION: STBC 0x005a3090 _$E249
// FUNCTION: STBC 0x005a30a0 _$E248
// FUNCTION: STBC 0x005a30b0 _$E256
// FUNCTION: STBC 0x005a30c0 _$E255
// FUNCTION: STBC 0x005a30d0 _$E334
// FUNCTION: STBC 0x005a30e0 _$E333
// FUNCTION: STBC 0x005a30f0 _$E338
// FUNCTION: STBC 0x005a3100 _$E337
// FUNCTION: STBC 0x005a3110 _$E177
// FUNCTION: STBC 0x005a3120 _$E176
// FUNCTION: STBC 0x005a3130 _$E291
// FUNCTION: STBC 0x005a3140 _$E290
// FUNCTION: STBC 0x005a3150 _$E295
// FUNCTION: STBC 0x005a3160 _$E294
// FUNCTION: STBC 0x005a3170 _$E299
// FUNCTION: STBC 0x005a3180 _$E298
// FUNCTION: STBC 0x005a3190 _$E306
// FUNCTION: STBC 0x005a31a0 _$E305
// FUNCTION: STBC 0x005a31b0 _$E310
// FUNCTION: STBC 0x005a31c0 _$E309
// FUNCTION: STBC 0x005a31d0 _$E316
// FUNCTION: STBC 0x005a31e0 _$E315
// FUNCTION: STBC 0x005a31f0 _$E342
// FUNCTION: STBC 0x005a3200 _$E341
// FUNCTION: STBC 0x005a3210 _$E346
// FUNCTION: STBC 0x005a3220 _$E345
// FUNCTION: STBC 0x005a3230 _$E350
// FUNCTION: STBC 0x005a3240 _$E349
// FUNCTION: STBC 0x005a3250 _$E354
// FUNCTION: STBC 0x005a3260 _$E353
// FUNCTION: STBC 0x005a3270 _$E358
// FUNCTION: STBC 0x005a3280 _$E357
// FUNCTION: STBC 0x005a3290 _$E362
// FUNCTION: STBC 0x005a32a0 _$E361
// FUNCTION: STBC 0x005a32b0 _$E366
// FUNCTION: STBC 0x005a32c0 _$E365
// FUNCTION: STBC 0x005a32d0 _$E370
// FUNCTION: STBC 0x005a32e0 _$E369
// FUNCTION: STBC 0x005a32f0 _$E374
// FUNCTION: STBC 0x005a3300 _$E373
// FUNCTION: STBC 0x005a3310 _$E378
// FUNCTION: STBC 0x005a3320 _$E377
// FUNCTION: STBC 0x005a3330 _$E182
// FUNCTION: STBC 0x005a3340 _$E181
// FUNCTION: STBC 0x005a3350 _$E382
// FUNCTION: STBC 0x005a3360 _$E381
// FUNCTION: STBC 0x005a3370 _$E187
// FUNCTION: STBC 0x005a3380 _$E186
// FUNCTION: STBC 0x005a3390 _$E386
// FUNCTION: STBC 0x005a33a0 _$E385
// FUNCTION: STBC 0x005a33b0 _$E390
// FUNCTION: STBC 0x005a33c0 _$E389
// FUNCTION: STBC 0x005a33d0 _$E394
// FUNCTION: STBC 0x005a33e0 _$E393
// FUNCTION: STBC 0x005a33f0 _$E398
// FUNCTION: STBC 0x005a3400 _$E397
// FUNCTION: STBC 0x005a3410 _$E135
// FUNCTION: STBC 0x005a3420 _$E134
// FUNCTION: STBC 0x005a3430 _$E402
// FUNCTION: STBC 0x005a3440 _$E401
// FUNCTION: STBC 0x005a3450 _$E406
// FUNCTION: STBC 0x005a3460 _$E405
// FUNCTION: STBC 0x005a3470 _$E410
// FUNCTION: STBC 0x005a3480 _$E409
// FUNCTION: STBC 0x005a3490 _$E193
// FUNCTION: STBC 0x005a34a0 _$E192
// FUNCTION: STBC 0x005a34b0 _$E198
// FUNCTION: STBC 0x005a34c0 _$E197
// FUNCTION: STBC 0x005a34d0 _$E208
// FUNCTION: STBC 0x005a34e0 _$E207
// FUNCTION: STBC 0x005a34f0 _$E414
// FUNCTION: STBC 0x005a3500 _$E413
// FUNCTION: STBC 0x005a3510 _$E213
// FUNCTION: STBC 0x005a3520 _$E212
// FUNCTION: STBC 0x005a3530 _$E418
// FUNCTION: STBC 0x005a3540 _$E417
// FUNCTION: STBC 0x005a3550 _$E422
// FUNCTION: STBC 0x005a3560 _$E421
// FUNCTION: STBC 0x005a3570 _$E218
// FUNCTION: STBC 0x005a3580 _$E217
// FUNCTION: STBC 0x005a3590 _$E426
// FUNCTION: STBC 0x005a35a0 _$E425
// FUNCTION: STBC 0x005a35b0 _$E203
// FUNCTION: STBC 0x005a35c0 _$E202
// FUNCTION: STBC 0x005a35d0 _$E430
// FUNCTION: STBC 0x005a35e0 _$E429
// FUNCTION: STBC 0x005a35f0 _$E434
// FUNCTION: STBC 0x005a3600 _$E433
// FUNCTION: STBC 0x005a3610 _$E223
// FUNCTION: STBC 0x005a3620 _$E222
// FUNCTION: STBC 0x005a3630 _$E228
// FUNCTION: STBC 0x005a3640 _$E227
// FUNCTION: STBC 0x005a3650 _$E438
// FUNCTION: STBC 0x005a3660 _$E437
// FUNCTION: STBC 0x005a3670 _$E442
// FUNCTION: STBC 0x005a3680 _$E441
// FUNCTION: STBC 0x005a3690 _$E446
// FUNCTION: STBC 0x005a36a0 _$E445
// FUNCTION: STBC 0x005a36b0 _$E450
// FUNCTION: STBC 0x005a36c0 _$E449
// FUNCTION: STBC 0x005a36d0 _$E454
// FUNCTION: STBC 0x005a36e0 _$E453
// FUNCTION: STBC 0x005a3760 _$E458
// FUNCTION: STBC 0x005a3770 _$E457
// FUNCTION: STBC 0x005a37e0 _$E462
// FUNCTION: STBC 0x005a37f0 _$E461
// FUNCTION: STBC 0x005a3870 _$E466
// FUNCTION: STBC 0x005a3880 _$E465
// FUNCTION: STBC 0x005a3890 _$E233
// FUNCTION: STBC 0x005a38a0 _$E232
// FUNCTION: STBC 0x005a3910 _$E470
// FUNCTION: STBC 0x005a3920 _$E469
// FUNCTION: STBC 0x005a3930 _$E126
// FUNCTION: STBC 0x005a3940 _$E125
// FUNCTION: STBC 0x005a3950 _$E238
// FUNCTION: STBC 0x005a3960 _$E237
// FUNCTION: STBC 0x005a3aa0 _$E474
// FUNCTION: STBC 0x005a3ab0 _$E473
// FUNCTION: STBC 0x005a3ac0 _$E479
// FUNCTION: STBC 0x005a3ad0 _$E478
// FUNCTION: STBC 0x005a3ae0 _$E483
// FUNCTION: STBC 0x005a3af0 _$E482

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0059fb60 _$E489
// FUNCTION: STBC 0x0059fb70 _$E485
// FUNCTION: STBC 0x0059fb80 _$E488
// FUNCTION: STBC 0x0059fb90 _$E486
// DATA: STBC 0x0098e250
TGEventHandlerTable PhysicsObjectClass::classHandlers;

/*
================
PhysicsObjectClass::GetPredictedPosition
================
*/
// FUNCTION: STBC 0x0047f990
TGPoint3 PhysicsObjectClass::GetPredictedPosition( const NiPoint3 *position, const NiPoint3 *velocity, const NiPoint3 *acceleration, float time ) {
	return PredictPosition( NiPoint3( *position ), NiPoint3( *velocity ), NiPoint3( *acceleration ), time );
}

/*
================
PhysicsObjectClass::AddToSet

Adds the object to the set's list of its class type, and to those of its
base classes.
================
*/
// FUNCTION: STBC 0x0059fbb0
void PhysicsObjectClass::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_PHYSICS_OBJECT );
		ObjectClass::AddToSet( set );
	}
}

/*
================
PhysicsObjectClass::RemoveFromSet
================
*/
// FUNCTION: STBC 0x0059fbe0
void PhysicsObjectClass::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_PHYSICS_OBJECT );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
PhysicsObjectClass::GetClassObjects

The set's objects of the class and their number; NULL and 0 when there
are none.
================
*/
// FUNCTION: STBC 0x0059fc10
PhysicsObjectClass **PhysicsObjectClass::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (PhysicsObjectClass **)set->objectTable.GetObjects( CT_PHYSICS_OBJECT, count );
	}
	*count = 0;
	return NULL;
}

/*
================
PhysicsObjectClass::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x0059fc40
int PhysicsObjectClass::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_PHYSICS_OBJECT );
	}
	return 0;
}

/*
================
PhysicsObjectClass::GetObjectByID

The object with the given ID in the set, or among every object when the
set is NULL; NULL when it is none or not a PhysicsObjectClass.
================
*/
// FUNCTION: STBC 0x0059fc60
PhysicsObjectClass *PhysicsObjectClass::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_PHYSICS_OBJECT ) ) {
			return (PhysicsObjectClass *)object;
		}
		return NULL;
	}
	return (PhysicsObjectClass *)set->GetClassObject( CT_PHYSICS_OBJECT, id );
}

/*
================
PhysicsObjectClass::GetObject

The object with the given name in the set, or in the first set that has
one, searching from the last set, when the set is NULL.
================
*/
// FUNCTION: STBC 0x0059fcd0
PhysicsObjectClass *PhysicsObjectClass::GetObject( SetClass *set, char *name_ ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_PHYSICS_OBJECT, name_ );
		}
		return (PhysicsObjectClass *)object;
	}
	return (PhysicsObjectClass *)set->GetClassObject( CT_PHYSICS_OBJECT, name_ );
}

/*
================
PhysicsObjectClass::Cast

The object as a PhysicsObjectClass; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0059fd30
PhysicsObjectClass *PhysicsObjectClass::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_PHYSICS_OBJECT ) ) {
		return (PhysicsObjectClass *)object;
	}
	return NULL;
}

/*
================
PhysicsObjectClass::PhysicsObjectClass
================
*/
// FUNCTION: STBC 0x0059fd60 ??0PhysicsObjectClass@@QAE@J@Z
PhysicsObjectClass::PhysicsObjectClass( long id ) : ObjectClass( id ) {
	InitObject( id );
}

/*
================
PhysicsObjectClass::GetObjType
================
*/
// FUNCTION: STBC 0x0059fe50
int PhysicsObjectClass::GetObjType( void ) {
	return CT_PHYSICS_OBJECT;
}

/*
================
PhysicsObjectClass::GetClassName
================
*/
// FUNCTION: STBC 0x0059fec0
char *PhysicsObjectClass::GetClassName( void ) {
	return "PhysicsObjectClass";
}

/*
================
PhysicsObjectClass::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x0059fed0
char *PhysicsObjectClass::GetSwigTypeName( void ) {
	return "_p_PhysicsObjectClass";
}

/*
================
PhysicsObjectClass::GetPythonClassName
================
*/
// FUNCTION: STBC 0x0059fee0
char *PhysicsObjectClass::GetPythonClassName( void ) {
	return "PhysicsObjectClassPtr";
}

/*
================
PhysicsObjectClass::GetClassHandlers
================
*/
// FUNCTION: STBC 0x0059fef0
TGEventHandlerTable *PhysicsObjectClass::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
PhysicsObjectClass::PhysicsObjectClass

An object showing a NetImmerse object; it takes a new ID.
================
*/
// FUNCTION: STBC 0x0059ff50 ??0PhysicsObjectClass@@QAE@PAVNiAVObject@@@Z
PhysicsObjectClass::PhysicsObjectClass( NiAVObject *object ) : ObjectClass( object ) {
	InitObject( 0 );
}

/*
================
PhysicsObjectClass::InitObject

What both constructors share: at rest, with unit mass and inertia. In
multiplayer, an object created without an ID takes the next client ID,
unless the module says to ignore it; any other object's ID becomes the
module's next unused one. A new object announces itself, and in
multiplayer it also posts the notification.
================
*/
// FUNCTION: STBC 0x005a0040
void PhysicsObjectClass::InitObject( long id ) {
	isStatic = false;
	acceleration = NiPoint3::ZERO;
	mass = 1.0f;
	rotationalInertia = 1.0f;
	angularAxis.x = 1.0f;
	angularAxis.y = 0.0f;
	angularAxis.z = 0.0f;
	angularSpeed = 0.0f;
	angularDirectionType = 0;
	angularAcceleration = NiPoint3::ZERO;
	angularAccelerationEnd = NiPoint3::ZERO;
	angularAccelerationDuration = 0;
	netType = 0;
	usePhysics = true;
	doNetUpdate = true;

	if ( g_kUtopiaModule.IsMultiplayer() && id == 0 ) {
		if ( !g_kUtopiaModule.IsIgnoreClientIDForObjectCreation() ) {
			SetObjID( g_kUtopiaModule.GetUnusedClientID() );
			g_kUtopiaModule.IncrementClientID();
		}
	} else {
		g_kUtopiaModule.SetUnusedClientID( id );
		g_kUtopiaModule.IncrementClientID();
	}

	if ( id == 0 ) {
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_OBJECT_CREATED );
		event->SetDestination( this );
		g_kEventManager.AddEvent( event );
	}
	if ( g_kUtopiaModule.IsMultiplayer() ) {
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_OBJECT_CREATED_NOTIFY );
		event->SetDestination( this );
		g_kEventManager.AddEvent( event );
	}

	lastPositionTime = 0;
	lastForwardTime = 0;
	lastUpTime = 0;
	lastSpeedTime = 0;
	lastWholePositionTime = 0;
	lastExtrapolationTime = 0;
}

/*
================
PhysicsObjectClass::~PhysicsObjectClass

Deletes the update records (the values of updateRecords).
================
*/
// FUNCTION: STBC 0x005a0200
// FUNCTION: STBC 0x0059ff20 ??_GPhysicsObjectClass@@UAEPAXI@Z
PhysicsObjectClass::~PhysicsObjectClass( void ) {
	NiTMapIterator pos = updateRecords.GetFirstPos();
	while ( pos != NULL ) {
		unsigned int key;
		PlayerUpdateRecord *value;
		updateRecords.GetNext( pos, key, value );
		delete value;
	}
}

/*
================
PhysicsObjectClass::SetupModel

Shows a clone of the named model under the object's node.
================
*/
// FUNCTION: STBC 0x005a03a0
void PhysicsObjectClass::SetupModel( char *modelName ) {
	if ( modelName != NULL ) {
		NiPointer<TGAnimNode> model = g_kModelManager.CloneModel( modelName );
		if ( model != NULL ) {
			node->AttachChild( model, false );
			SetNiObject( model );
		}
	}
}

/*
================
PhysicsObjectClass::ConstCast

The object as a PhysicsObjectClass; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005a0450
PhysicsObjectClass *PhysicsObjectClass::ConstCast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_PHYSICS_OBJECT ) ) {
		return (PhysicsObjectClass *)object;
	}
	return NULL;
}

/*
================
PhysicsObjectClass::Create

A physics object showing the NetImmerse object.
================
*/
// FUNCTION: STBC 0x005a0480
PhysicsObjectClass *PhysicsObjectClass::Create( NiAVObject *object ) {
	return new PhysicsObjectClass( object );
}

/*
================
PhysicsObjectClass::SetVelocity

Sets the node's velocity; nothing without a node.
================
*/
// FUNCTION: STBC 0x005a04c0
void PhysicsObjectClass::SetVelocity( const NiPoint3 *velocity ) {
	if ( node != NULL ) {
		node->SetVelocity( *velocity );
	}
}

/*
================
PhysicsObjectClass::SetAngularVelocity

Splits the velocity into its axis and speed; the direction type says
whether the axis is in the world's frame or the object's.
================
*/
// FUNCTION: STBC 0x005a04f0
void PhysicsObjectClass::SetAngularVelocity( const NiPoint3 *velocity, int directionType ) {
	SetAngularDirectionType( directionType );
	angularSpeed = velocity->Length();
	if ( angularSpeed != 0.0f ) {
		angularAxis = *velocity / angularSpeed;
	} else {
		angularAxis = NiPoint3::ZERO;
	}
}

/*
================
PhysicsObjectClass::GetVelocity

The node's velocity; zero without a node.
================
*/
// FUNCTION: STBC 0x005a05a0
const NiPoint3 &PhysicsObjectClass::GetVelocity( void ) {
	if ( node != NULL ) {
		return node->GetVelocity();
	}
	return NiPoint3::ZERO;
}

/*
================
PhysicsObjectClass::Update

Moves the object by the time since its last update (a thousandth of a
second at least, a second at most) and writes the result to its node; a
static object is held still instead.
================
*/
// FUNCTION: STBC 0x005a05c0
void PhysicsObjectClass::Update( float time ) {
	if ( !isStatic ) {
		float elapsed;
		if ( lastUpdateTime < 0.0f ) {
			elapsed = 0.001f;
		} else {
			float delta = time - lastUpdateTime;
			if ( delta < 0.001f ) {
				delta = 0.001f;
			}
			elapsed = delta;
			if ( elapsed > 1.0f ) {
				elapsed = 1.0f;
			}
		}

		NiMatrix3 rotation = GetRotation();
		NiPoint3 position = GetTranslate();
		NiPoint3 velocity = GetVelocity();
		AdvanceMotionState( elapsed, &position, &velocity, &acceleration, &angularAxis, &angularSpeed, &angularAcceleration, &angularAccelerationEnd, &angularAccelerationDuration, &rotation );
		SetVelocity( &velocity );
		node->SetRotate( rotation );
		node->SetTranslate( position );
	} else {
		SetVelocity( &NiPoint3::ZERO );
		SetAcceleration( NiPoint3::ZERO );
		SetAngularVelocity( &NiPoint3::ZERO, 1 );
		SetAngularAcceleration( &NiPoint3::ZERO );
	}
	ObjectClass::Update( time );
}

/*
================
PhysicsObjectClass::UpdateNode
================
*/
// FUNCTION: STBC 0x005a0750
void PhysicsObjectClass::UpdateNode( float time ) {
	ObjectClass::UpdateNode( time );
}

/*
================
PhysicsObjectClass::SetContainingSet
================
*/
// FUNCTION: STBC 0x005a0760
void PhysicsObjectClass::SetContainingSet( SetClass *set ) {
	ObjectClass::SetContainingSet( set );
}

/*
================
PhysicsObjectClass::ApplyForce

The force, moved to act at the object's location, changes the velocity by
its push over the mass and the angular velocity by its torque over the
rotational inertia.
================
*/
// FUNCTION: STBC 0x005a0790
void PhysicsObjectClass::ApplyForce( Force *force ) {
	Force applied( *force );
	applied.MoveTo( GetWorldLocation() );
	// one vector carries the new velocity, then the new angular velocity:
	// retail keeps both in one frame slot, which two named locals never share
	NiPoint3 change = applied.GetForce() / mass + GetVelocity();
	SetVelocity( &change );
	change = applied.GetTorque();
	change /= -rotationalInertia;
	SetAngularDirectionType( 1 );
	change = change + angularSpeed * angularAxis;
	SetAngularVelocity( &change, 1 );
}

/*
================
PhysicsObjectClass::GetMotionState
================
*/
// FUNCTION: STBC 0x005a08f0
void PhysicsObjectClass::GetMotionState( NiPoint3 *position, NiPoint3 *velocity, NiPoint3 *acceleration_, NiPoint3 *angularAxis_, float *angularSpeed_, NiPoint3 *angularAcceleration_, NiPoint3 *angularAccelerationEnd_, float *angularAccelerationDuration_, NiMatrix3 *rotation ) {
	*position = node->GetTranslate();
	*velocity = GetVelocity();
	*acceleration_ = acceleration;
	*angularAxis_ = angularAxis;
	*angularSpeed_ = angularSpeed;
	*angularAcceleration_ = angularAcceleration;
	*angularAccelerationEnd_ = angularAccelerationEnd;
	*angularAccelerationDuration_ = angularAccelerationDuration;
	*rotation = GetRotation();
}

/*
================
PhysicsObjectClass::AdvanceMotionState

The angular step is split at the end of the angular acceleration's
duration when it falls inside the time.
================
*/
// FUNCTION: STBC 0x005a09d0
void PhysicsObjectClass::AdvanceMotionState( float time, NiPoint3 *position, NiPoint3 *velocity, NiPoint3 *acceleration_, NiPoint3 *angularAxis_, float *angularSpeed_, NiPoint3 *angularAcceleration_, NiPoint3 *angularAccelerationEnd_, float *angularAccelerationDuration_, NiMatrix3 *rotation ) {
	*position = PredictPosition( *position, *velocity, *acceleration_, time );
	NiPoint3 change = time * *acceleration_;
	velocity->x = change.x + velocity->x;
	velocity->y = change.y + velocity->y;
	velocity->z = change.z + velocity->z;
	if ( *angularAccelerationDuration_ > 0.0f && *angularAccelerationDuration_ < time ) {
		float first = *angularAccelerationDuration_;
		AdvanceRotation( first, angularAxis_, angularSpeed_, angularAcceleration_, angularAccelerationEnd_, angularAccelerationDuration_, rotation );
		AdvanceAngularVelocity( first, angularAxis_, angularSpeed_, angularAcceleration_, angularAccelerationEnd_, angularAccelerationDuration_ );
		AdvanceRotation( time - first, angularAxis_, angularSpeed_, angularAcceleration_, angularAccelerationEnd_, angularAccelerationDuration_, rotation );
		AdvanceAngularVelocity( time - first, angularAxis_, angularSpeed_, angularAcceleration_, angularAccelerationEnd_, angularAccelerationDuration_ );
	} else {
		AdvanceRotation( time, angularAxis_, angularSpeed_, angularAcceleration_, angularAccelerationEnd_, angularAccelerationDuration_, rotation );
		AdvanceAngularVelocity( time, angularAxis_, angularSpeed_, angularAcceleration_, angularAccelerationEnd_, angularAccelerationDuration_ );
	}
}

/*
================
PhysicsObjectClass::PredictPosition

The position after time seconds of uniform acceleration:
position + velocity * time + acceleration * time^2 / 2. Uses none of the
object's own state.
================
*/
// FUNCTION: STBC 0x005a0b50
NiPoint3 PhysicsObjectClass::PredictPosition( const NiPoint3 &position, const NiPoint3 &velocity, const NiPoint3 &acceleration_, float time ) {
	return acceleration_ * 0.5f * time * time + time * velocity + position;
}

/*
================
PhysicsObjectClass::GetPredictedRotation

The rotation the angular motion turns the object to in the time, the
object left as it is.
================
*/
// FUNCTION: STBC 0x005a0c20
NiMatrix3 PhysicsObjectClass::GetPredictedRotation( float time ) {
	NiPoint3 axis = angularAxis;
	float speed = angularSpeed;
	NiPoint3 accel = angularAcceleration;
	NiPoint3 accelEnd = angularAccelerationEnd;
	float duration = angularAccelerationDuration;
	NiMatrix3 rotation = GetRotation();
	if ( duration > 0.0f && duration < time ) {
		float first = duration;
		AdvanceRotation( duration, &axis, &speed, &accel, &accelEnd, &duration, &rotation );
		duration = 0.0f;
		AdvanceRotation( time - first, &axis, &speed, &accel, &accelEnd, &duration, &rotation );
	} else {
		AdvanceRotation( time, &axis, &speed, &accel, &accelEnd, &duration, &rotation );
	}
	return rotation;
}

// The third-order term's factor of the angular step.
static const float ONE_SIXTH = 1.0f / 6.0f;

/*
================
PhysicsObjectClass::AdvanceRotation
================
*/
// FUNCTION: STBC 0x005a0d80
// PARKED: operand order: retail loads the time and divides it into 1.0 (fdivr); this build loads 1.0 first; / time, * ( 1.0f / time ) and ( 1.0f / time ) * ( ... ) compile alike
void PhysicsObjectClass::AdvanceRotation( float time, NiPoint3 *angularAxis_, float *angularSpeed_, NiPoint3 *angularAcceleration_, NiPoint3 *angularAccelerationEnd_, float *angularAccelerationDuration_, NiMatrix3 *rotation ) {
	NiPoint3 velocity = *angularSpeed_ * *angularAxis_;
	NiPoint3 start, end;
	InterpolateAngularAcceleration( &start, &end, time, angularAccelerationDuration_, angularAcceleration_, angularAccelerationEnd_ );
	NiPoint3 half = start * 0.5f;
	NiPoint3 change = ( end - start ) / time;
	NiPoint3 turn = ( ( change * ONE_SIXTH * time + half ) * time + velocity ) * time;
	float angle = turn.Length();
	if ( angle != 0.0f ) {
		turn *= 1.0f / angle;
		NiMatrix3 step;
		step.MakeRotation( angle, turn );
		switch ( angularDirectionType ) {
			case 0:
				*rotation = *rotation * step;
				break;
			case 1: {
				TGMatrix3 local( step );
				*rotation = *rotation * ( GetWorldRotation().Inverse() * local * GetWorldRotation() );
				break;
			}
		}
	}
}

/*
================
PhysicsObjectClass::InterpolateAngularAcceleration

The first point is start; the second is the blend of start and end that the
time reaches through the duration, or start when the duration is spent.
================
*/
// FUNCTION: STBC 0x005a1150
void PhysicsObjectClass::InterpolateAngularAcceleration( NiPoint3 *startOut, NiPoint3 *blended, float time, float *duration, NiPoint3 *start, NiPoint3 *end ) {
	*startOut = *start;
	if ( *duration > 0.0f ) {
		float remaining = *duration - time;
		*blended = ( time * *end + remaining * *start ) / *duration;
	} else {
		*duration = 0.0f;
		*blended = *startOut;
	}
}

// Below this the angular acceleration's duration counts as spent.
static const double DURATION_EPSILON = 1e-16;

/*
================
PhysicsObjectClass::AdvanceAngularVelocity
================
*/
// FUNCTION: STBC 0x005a1240
// PARKED: schedule: in the out-of-line NiPoint3 constructor call of ( ... ) * time, retail multiplies the x argument after the lea of the temporary, this build before the push; the operand orders of both products change the inline set (94.0) or the tail
void PhysicsObjectClass::AdvanceAngularVelocity( float time, NiPoint3 *angularAxis_, float *angularSpeed_, NiPoint3 *angularAcceleration_, NiPoint3 *angularAccelerationEnd_, float *angularAccelerationDuration_ ) {
	NiPoint3 velocity = *angularSpeed_ * *angularAxis_;
	NiPoint3 start, end;
	InterpolateAngularAcceleration( &start, &end, time, angularAccelerationDuration_, angularAcceleration_, angularAccelerationEnd_ );
	NiPoint3 slope = ( end - start ) / ( time + time );
	NiPoint3 turned = ( slope * time + start ) * time + velocity;
	float speed = turned.Length();
	*angularSpeed_ = speed;
	if ( speed != 0.0f ) {
		turned *= 1.0f / speed;
	} else {
		turned = NiPoint3::ZERO;
	}
	*angularAxis_ = turned;
	*angularAcceleration_ = end;
	*angularAccelerationDuration_ -= time;
	if ( *angularAccelerationDuration_ < DURATION_EPSILON ) {
		*angularAcceleration_ = *angularAccelerationEnd_ = NiPoint3::ZERO;
		*angularAccelerationDuration_ = 0.0f;
	}
}

/*
================
PhysicsObjectClass::SetAngularAcceleration
================
*/
// FUNCTION: STBC 0x005a1430
void PhysicsObjectClass::SetAngularAcceleration( const NiPoint3 *acceleration_ ) {
	angularAcceleration = angularAccelerationEnd = *acceleration_;
	angularAccelerationDuration = 0.0f;
}

/*
================
PhysicsObjectClass::SetAngularAccelerationLinear
================
*/
// FUNCTION: STBC 0x005a1480
void PhysicsObjectClass::SetAngularAccelerationLinear( NiPoint3 *acceleration_, NiPoint3 *angularAccelerationEnd_, float angularAccelerationDuration_ ) {
	angularAcceleration = *acceleration_;
	angularAccelerationEnd = *angularAccelerationEnd_;
	angularAccelerationDuration = angularAccelerationDuration_;
}

/*
================
PhysicsObjectClass::SetAngularDirectionType

Carries the angular velocity's axis into the new frame.
================
*/
// FUNCTION: STBC 0x005a14d0
void PhysicsObjectClass::SetAngularDirectionType( int directionType ) {
	if ( angularDirectionType != directionType ) {
		if ( angularDirectionType == 0 ) {
			angularAxis = angularAxis * NiMatrix3( GetWorldRotation().Inverse() );
		} else {
			angularAxis = angularAxis * NiMatrix3( GetWorldRotation() );
		}
	}
	angularDirectionType = directionType;
}

/*
================
PhysicsObjectClass::SetAI

Gives the object the AI and returns the AI's ID; no AI clears the
object's AIs. AIs still building are dropped first. With keepOldAI an AI
the object already has is kept, recorded under the new AI's ID until
that one finishes building; otherwise it is cleared.
================
*/
// FUNCTION: STBC 0x005a15a0
int PhysicsObjectClass::SetAI( ArtificialIntelligence *ai, bool keepOldAI, bool unknown2 ) {
	if ( ai == NULL ) {
		ClearAI( true, NULL );
		return 0;
	}

	aiManager.RemoveBuildingAIs( this );
	ArtificialIntelligence *oldAI = GetAI();
	bool keepingOldAI = false;
	if ( oldAI != NULL ) {
		if ( !keepOldAI ) {
			ClearAI( true, NULL );
		} else {
			keepingOldAI = true;
		}
	}

	long aiID = aiManager.AddAI( ai, false );
	if ( keepingOldAI ) {
		replacedAIs.SetAt( aiID, oldAI->GetID() );
	}
	if ( !unknown2 ) {
		aiManager.Unknown472A00( ai );
	}
	return aiID;
}

/*
================
PhysicsObjectClass::ClearAI

Removes the AI when it drives this object; without one, removes all the
object's AIs.
================
*/
// FUNCTION: STBC 0x005a16b0
void PhysicsObjectClass::ClearAI( bool deleteAI, ArtificialIntelligence *ai ) {
	if ( ai != NULL ) {
		if ( ai->GetObject() == this ) {
			aiManager.RemoveAI( ai, deleteAI );
		}
		return;
	}

	aiManager.RemoveBuildingAIs( this );
	for ( ai = aiManager.GetAI( this ); ai != NULL; ai = aiManager.GetAI( this ) ) {
		aiManager.RemoveAI( ai, deleteAI );
	}
}

/*
================
PhysicsObjectClass::GetAI
================
*/
// FUNCTION: STBC 0x005a1720
ArtificialIntelligence *PhysicsObjectClass::GetAI( void ) {
	return aiManager.GetAI( this );
}

/*
================
PhysicsObjectClass::HasBuildingAIs
================
*/
// FUNCTION: STBC 0x005a1730
bool PhysicsObjectClass::HasBuildingAIs( void ) {
	return aiManager.HasBuildingAIs( this );
}

/*
================
PhysicsObjectClass::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x005a1740
void PhysicsObjectClass::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhysicsObjectClass::DeleteMeStage1, "PhysicsObjectClass::DeleteMeStage1" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhysicsObjectClass::ObjectDestroyedHandler, "PhysicsObjectClass::ObjectDestroyedHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PhysicsObjectClass::AIFinishedBuilding, "PhysicsObjectClass::AIFinishedBuilding" );
}

/*
================
PhysicsObjectClass::RegisterHandlers
================
*/
// FUNCTION: STBC 0x005a1780
void PhysicsObjectClass::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_DELETE_OBJECT_PUBLIC, "PhysicsObjectClass::DeleteMeStage1" );
	AddMethodHandlerForClass( &classHandlers, ET_OBJECT_DESTROYED, "PhysicsObjectClass::ObjectDestroyedHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_AI_FINISHED_BUILDING, "PhysicsObjectClass::AIFinishedBuilding" );
}

/*
================
PhysicsObjectClass::DeleteMeStage1
================
*/
// FUNCTION: STBC 0x005a17c0
void PhysicsObjectClass::DeleteMeStage1( TGEvent *event ) {
	ClearAI( true, NULL );
	CallNextHandler( event );
}

/*
================
PhysicsObjectClass::ObjectDestroyedHandler
================
*/
// FUNCTION: STBC 0x005a17e0
void PhysicsObjectClass::ObjectDestroyedHandler( TGEvent *event ) {
	ClearAI( true, NULL );
	CallNextHandler( event );
}

/*
================
PhysicsObjectClass::AIFinishedBuilding

The AI the event names has finished building; the AI it replaced is
removed and deleted, and the replacement is no longer remembered.
================
*/
// FUNCTION: STBC 0x005a1800
void PhysicsObjectClass::AIFinishedBuilding( TGEvent *event ) {
	long replacedID;
	if ( replacedAIs.GetAt( ( (TGIntEvent *)event )->GetInt(), replacedID ) ) {
		ArtificialIntelligence *replacedAI = ArtificialIntelligence::GetAIByID( replacedID );
		if ( replacedAI != NULL ) {
			aiManager.RemoveAI( replacedAI, true );
		}
		replacedAIs.RemoveAt( ( (TGIntEvent *)event )->GetInt() );
	}
}

/*
================
PhysicsObjectClass::Serialize

Writes ObjectClass's state, then whether the object is static, its
velocity, its motion state and replacedAIs (the count, then each key
and value).
================
*/
// FUNCTION: STBC 0x005a18f0
bool PhysicsObjectClass::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}

	stream->WriteBool( isStatic );
	NiPoint3 velocity = GetVelocity();
	stream->WriteFloat( velocity.x );
	stream->WriteFloat( velocity.y );
	stream->WriteFloat( velocity.z );
	stream->WriteFloat( acceleration.x );
	stream->WriteFloat( acceleration.y );
	stream->WriteFloat( acceleration.z );
	stream->WriteFloat( angularAcceleration.x );
	stream->WriteFloat( angularAcceleration.y );
	stream->WriteFloat( angularAcceleration.z );
	stream->WriteFloat( angularAccelerationEnd.x );
	stream->WriteFloat( angularAccelerationEnd.y );
	stream->WriteFloat( angularAccelerationEnd.z );
	stream->WriteFloat( angularAxis.x );
	stream->WriteFloat( angularAxis.y );
	stream->WriteFloat( angularAxis.z );
	stream->WriteFloat( mass );
	stream->WriteFloat( rotationalInertia );
	stream->WriteFloat( angularSpeed );
	stream->WriteFloat( angularAccelerationDuration );
	stream->WriteLong( angularDirectionType );

	stream->WriteInt( replacedAIs.GetCount() );
	NiTMapIterator pos = replacedAIs.GetFirstPos();
	while ( pos ) {
		long key;
		long value;
		replacedAIs.GetNext( pos, key, value );
		stream->WriteLong( key );
		stream->WriteLong( value );
	}
	return true;
}

/*
================
PhysicsObjectClass::UnSerialize

Reads what Serialize wrote.
================
*/
// FUNCTION: STBC 0x005a1af0
bool PhysicsObjectClass::UnSerialize( TGStream *stream ) {
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}

	isStatic = stream->ReadBool();
	NiPoint3 velocity;
	velocity.x = stream->ReadFloat();
	velocity.y = stream->ReadFloat();
	velocity.z = stream->ReadFloat();
	SetVelocity( &velocity );
	acceleration.x = stream->ReadFloat();
	acceleration.y = stream->ReadFloat();
	acceleration.z = stream->ReadFloat();
	angularAcceleration.x = stream->ReadFloat();
	angularAcceleration.y = stream->ReadFloat();
	angularAcceleration.z = stream->ReadFloat();
	angularAccelerationEnd.x = stream->ReadFloat();
	angularAccelerationEnd.y = stream->ReadFloat();
	angularAccelerationEnd.z = stream->ReadFloat();
	angularAxis.x = stream->ReadFloat();
	angularAxis.y = stream->ReadFloat();
	angularAxis.z = stream->ReadFloat();
	mass = stream->ReadFloat();
	rotationalInertia = stream->ReadFloat();
	angularSpeed = stream->ReadFloat();
	angularAccelerationDuration = stream->ReadFloat();
	angularDirectionType = stream->ReadLong();

	int count = stream->ReadInt();
	for ( int i = count - 1; i >= 0; i-- ) {
		long key = stream->ReadLong();
		long value = stream->ReadLong();
		replacedAIs.SetAt( key, value );
	}
	return true;
}

/*
================
PhysicsObjectClass::WriteToNetBuffer

Writes the object's network header and state into the buffer and returns
how many bytes they took.
================
*/
// FUNCTION: STBC 0x005a1cf0
int PhysicsObjectClass::WriteToNetBuffer( char *buffer, int size ) {
	TGBufferStream stream;
	stream.AttachBuffer( buffer, size );
	WriteNetHeader( &stream );
	WriteNetState( &stream );
	return stream.GetPos();
}

/*
================
PhysicsObjectClass::WriteNetHeader

The object's type, ID and net type, ahead of its state in a network
message.
================
*/
// FUNCTION: STBC 0x005a1d80
int PhysicsObjectClass::WriteNetHeader( TGStream *stream ) {
	stream->WriteLong( GetObjType() );
	stream->WriteLong( GetObjID() );
	stream->WriteChar( GetNetType() );
	return stream->GetPos();
}

/*
================
PhysicsObjectClass::WriteNetState

The object's state in a network message: the position, the orientation as
a quaternion, the velocity, then the lengths and the characters of the
object's name and of its set's name. Returns the stream position.
================
*/
// FUNCTION: STBC 0x005a1dc0
int PhysicsObjectClass::WriteNetState( TGStream *stream ) {
	NiPoint3 position = GetTranslate();
	NiMatrix3 rotation;
	rotation = GetRotation();
	NiQuaternion orientation;
	orientation.FromRotation( rotation );
	NiPoint3 velocity = GetVelocity();

	stream->WriteFloat( position.x );
	stream->WriteFloat( position.y );
	stream->WriteFloat( position.z );
	stream->WriteFloat( orientation.w );
	stream->WriteFloat( orientation.GetX() );
	stream->WriteFloat( orientation.GetY() );
	stream->WriteFloat( orientation.GetZ() );
	stream->WriteVector( velocity.x, velocity.y, velocity.z, false );

	char *objectName = GetName();
	if ( objectName == NULL ) {
		stream->WriteChar( 0 );
	} else {
		int length = strlen( objectName );
		stream->WriteChar( length );
		stream->Write( objectName, length );
	}
	if ( GetContainingSet() == NULL ) {
		stream->WriteChar( 0 );
	} else {
		char *setName = GetContainingSet()->GetName();
		if ( setName == NULL ) {
			stream->WriteChar( 0 );
		} else {
			int length = strlen( setName );
			stream->WriteChar( length );
			stream->Write( setName, length );
		}
	}
	return stream->GetPos();
}

/*
================
PhysicsObjectClass::CreateFromNetBuffer

Makes the object a network message describes (WriteToNetBuffer wrote it):
the type and ID, then ReadNetHeader and ReadNetState read the rest. NULL when an object
of that ID exists already (invented name).
================
*/
// FUNCTION: STBC 0x005a1f50
PhysicsObjectClass *PhysicsObjectClass::CreateFromNetBuffer( char *buffer, int size ) {
	TGBufferStream stream;
	stream.AttachBuffer( buffer, size );
	int type = stream.ReadLong();
	long id = stream.ReadLong();
	if ( BaseObjectClass::GetObjectByID( NULL, id ) != NULL ) {
		return NULL;
	}
	PhysicsObjectClass *object = (PhysicsObjectClass *)TGObject::CreateObject( type, id );
	object->ReadNetHeader( &stream );
	object->ReadNetState( &stream );
	return object;
}

/*
================
PhysicsObjectClass::ReadNetHeader

Reads the net type from a network message; returns the stream position.
================
*/
// FUNCTION: STBC 0x005a2030
int PhysicsObjectClass::ReadNetHeader( TGStream *stream ) {
	netType = stream->ReadChar();
	return stream->GetPos();
}

/*
================
PhysicsObjectClass::ReadNetState

Reads the state WriteNetState wrote, and files the object in its set under
its name. An object of that name already in the set is renamed first.
Returns the stream position.
================
*/
// FUNCTION: STBC 0x005a2060
// PARKED: one instruction apart; retail delays the store of the last quaternion component until after the call arguments are set up
int PhysicsObjectClass::ReadNetState( TGStream *stream ) {
	NiPoint3 position;
	NiQuaternion orientation;
	NiMatrix3 rotation;
	NiPoint3 velocity;
	char objectName[256];
	char setName[256];
	char uniqueName[256];

	position.x = stream->ReadFloat();
	position.y = stream->ReadFloat();
	position.z = stream->ReadFloat();
	orientation.w = stream->ReadFloat();
	orientation.x = stream->ReadFloat();
	orientation.y = stream->ReadFloat();
	orientation.z = stream->ReadFloat();
	orientation.ToRotation( rotation );
	stream->ReadVector( &velocity.x, &velocity.y, &velocity.z, false );

	SetTranslate( &position );
	netBasePosition = position;
	netPosition = position;
	SetMatrixRotation( rotation );
	SetVelocity( &velocity );
	UpdateNodeOnly();

	int nameLength = stream->ReadChar();
	if ( nameLength != 0 ) {
		stream->Read( objectName, nameLength );
		objectName[nameLength] = '\0';
	}
	int setNameLength = stream->ReadChar();
	if ( setNameLength != 0 ) {
		stream->Read( setName, setNameLength );
		setName[setNameLength] = '\0';
		SetClass *set = g_kSetManager.GetSet( setName );
		if ( set != NULL ) {
			if ( nameLength != 0 ) {
				ObjectClass *existing = set->GetObject( objectName );
				if ( existing != NULL ) {
					int suffix = 1;
					while ( true ) {
						sprintf( uniqueName, "%s - D%d", objectName, suffix );
						if ( set->GetObject( uniqueName ) == NULL ) {
							break;
						}
						suffix++;
					}
					existing->SetName( uniqueName );
				}
				set->AddObjectToSet( this, objectName );
			} else {
				set->AddObjectToSet( this, NULL );
			}
		}
	}
	return stream->GetPos();
}

/*
================
PhysicsObjectClass::IsUpdateDue

Whether an update of the object's state is due for the player: the
player's record (made on first use) keeps the game time of the last one.
The interval grows with the number of players over modem connections, and
farther objects (unless the player's ship targets this one or is it) wait
longer; the record's time is snapped to the interval.
================
*/
// FUNCTION: STBC 0x005a22a0
// PARKED: x87 and registers: retail compares the elapsed time through fld interval/fxch/fcompp where this build uses fcomp, and picks eax/edx the other way round at two loads
bool PhysicsObjectClass::IsUpdateDue( MultiplayerPlayer *player ) {
	if ( GetNetType() == 0 ) {
		return false;
	}

	PlayerUpdateRecord *record;
	if ( !updateRecords.GetAt( player->playerID, record ) ) {
		record = new PlayerUpdateRecord;
		updateRecords.SetAt( player->playerID, record );
	}

	float now = g_kUtopiaModule.GetGameTime();
	float interval = 0.1f;
	bool crowded = false;
	MultiplayerWindow *window = (MultiplayerWindow *)TopWindow::topWindow->FindMainWindow( MWT_MULTIPLAYER );
	MultiplayerGame *game = (MultiplayerGame *)Game::GetCurrentGame();
	if ( game != NULL ) {
		int count = game->GetNumberPlayersInGame();
		if ( g_kUtopiaModule.IsHost() ) {
			if ( g_kUtopiaModule.IsModemConnection() ) {
				if ( !g_kUtopiaModule.IsClient() ) {
					if ( count <= 1 ) {
						interval = 0.1f;
					} else {
						interval = count <= 2 ? 0.167f : 0.5f;
						crowded = true;
					}
				} else {
					if ( count <= 2 ) {
						interval = 0.1f;
					} else {
						interval = count <= 3 ? 0.167f : 0.5f;
						crowded = true;
					}
				}
			} else if ( player->usingModem ) {
				interval = count <= 4 ? 0.1f : 0.125f;
			}
		} else if ( window->IsHostUsingModem() ) {
			if ( count <= 2 ) {
				interval = 0.1f;
			} else if ( count <= 3 ) {
				interval = 0.167f;
			} else {
				interval = 0.25f;
			}
		} else if ( g_kUtopiaModule.IsModemConnection() ) {
			interval = count <= 4 ? 0.1f : 0.125f;
		}
	}

	float elapsed = now - record->lastUpdateTime;
	if ( elapsed < interval ) {
		return false;
	}

	float limit;
	ShipClass *ship = ShipClass::GetObjectByID( NULL, player->shipID );
	if ( ship == NULL ) {
		limit = 1.0f;
	} else if ( ship->GetTarget() == this ) {
		limit = interval;
	} else if ( ship == this ) {
		limit = interval;
	} else {
		if ( ship->GetContainingSet() != GetContainingSet() ) {
			return false;
		}
		NiPoint3 shipLocation = ship->GetWorldLocation();
		NiPoint3 location = GetWorldLocation();
		NiPoint3 offset = shipLocation - location;
		float distance = offset.Length();
		if ( !window->IsHostUsingModem() && !( g_kUtopiaModule.IsHost() && g_kUtopiaModule.IsModemConnection() ) ) {
			if ( distance < 170.0f ) {
				limit = interval;
			} else if ( distance < 228.0f ) {
				limit = interval * 2.0f;
			} else if ( distance < 343.0f ) {
				limit = interval * 5.0f;
			} else {
				limit = 1.0f;
			}
		} else {
			if ( distance < 114.0f ) {
				limit = interval;
			} else if ( distance < 170.0f ) {
				limit = interval * 2.0f;
			} else {
				limit = 1.0f;
			}
		}
		if ( crowded ) {
			limit *= 1.33333f;
			if ( limit > 1.0f ) {
				limit = 1.0f;
			}
		}
	}
	if ( elapsed < limit ) {
		return false;
	}

	float rate = 1.0f / interval;
	record->lastUpdateTime = (int)( rate * now ) / rate;
	return true;
}
/*
================
PhysicsObjectClass::CreateUpdateMessage

The object's state update for the player, when one is due (IsUpdateDue):
a SHIP_UPDATE_MESSAGE with the ID, the game time and a byte of flags, then
the parts that changed since the player's record last saw them. Every
second the position goes whole (flag 1); otherwise its offset from the
last whole one goes packed (flag 2). Then the packed forward and up axes
(4, 8) and the packed speed (0x10); the host's updates set 0x20. Every
second all of them go. NULL when nothing changed.
================
*/
// FUNCTION: STBC 0x005a26c0
// DRAFT: retail copies the game time through the FPU (fld/fstp) where ours uses integer moves (an EH function: x87.md, "In a function with an EH frame"), and a scratch register pick follows it
TGMessage *PhysicsObjectClass::CreateUpdateMessage( MultiplayerPlayer *player ) {
	if ( !IsUpdateDue( player ) ) {
		return NULL;
	}
	PlayerUpdateRecord *record;
	if ( !updateRecords.GetAt( player->playerID, record ) ) {
		return NULL;
	}

	float now = g_kUtopiaModule.GetGameTime();
	TGBufferStream stream;
	unsigned char flags = 0;
	bool everything = false;
	bool positionDue = false;
	bool notHost = false;
	if ( now - record->lastFullUpdateTime > 1.0f ) {
		everything = true;
	}
	if ( now - record->positionSentTime > 1.0f ) {
		positionDue = true;
		record->positionSentTime = now;
	}
	if ( !g_kUtopiaModule.IsHost() ) {
		notHost = true;
	}

	NiPoint3 position = GetWorldLocation();
	NiPoint3 forward;
	forward = GetWorldForward();
	NiPoint3 up;
	up = GetWorldUp();
	float speed = GetVelocity().Length();

	// the position last sent whole
	float lastX = record->sentPositionX;
	float lastY = record->sentPositionY;
	float lastZ = record->sentPositionZ;
	NiPoint3 offset( position.x - lastX, position.y - lastY, position.z - lastZ );
	char offsetX, offsetY, offsetZ;
	unsigned short offsetLength;
	stream.CompressVectorPackedLength( offset.x, offset.y, offset.z, &offsetX, &offsetY, &offsetZ, &offsetLength );
	char forwardX, forwardY, forwardZ;
	stream.CompressUnitVector( forward.x, forward.y, forward.z, &forwardX, &forwardY, &forwardZ );
	char upX, upY, upZ;
	stream.CompressUnitVector( up.x, up.y, up.z, &upX, &upY, &upZ );

	if ( positionDue ) {
		flags = 1;
		record->sentPositionX = position.x;
		record->sentPositionY = position.y;
		record->sentPositionZ = position.z;
		record->sentOffsetX = 0;
		record->sentOffsetY = 0;
		record->sentOffsetZ = 0;
		record->sentOffsetLength = 0.0f;
	} else if ( offsetX != record->sentOffsetX || offsetY != record->sentOffsetY || offsetZ != record->sentOffsetZ ||
				offsetLength != record->sentOffsetLength || everything ) {
		record->sentOffsetX = offsetX;
		record->sentOffsetY = offsetY;
		record->sentOffsetZ = offsetZ;
		flags = 2;
		record->sentOffsetLength = offsetLength;
	}
	if ( forwardX != record->sentForwardX || forwardY != record->sentForwardY || forwardZ != record->sentForwardZ || everything ) {
		flags |= 4;
	}
	if ( upX != record->sentUpX || upY != record->sentUpY || upZ != record->sentUpZ || everything ) {
		flags |= 8;
	}
	if ( speed != record->sentSpeed || everything ) {
		flags |= 0x10;
	}
	if ( !notHost ) {
		flags |= 0x20;
	}
	if ( flags == 0 ) {
		return NULL;
	}
	if ( everything || ( ( flags & 4 ) && ( flags & 8 ) && ( flags & 0x10 ) && ( flags & 3 ) ) ) {
		record->lastFullUpdateTime = now;
	}

	char buffer[1024];
	stream.AttachBuffer( buffer, sizeof( buffer ) );
	stream.WriteChar( SHIP_UPDATE_MESSAGE );
	stream.WriteLong( GetObjID() );
	stream.WriteFloat( now );
	stream.WriteChar( flags );
	if ( flags & 1 ) {
		stream.WriteFloat( position.x );
		stream.WriteFloat( position.y );
		stream.WriteFloat( position.z );
	}
	if ( flags & 2 ) {
		stream.WriteVector( offset.x, offset.y, offset.z, true );
	}
	if ( flags & 4 ) {
		stream.WriteUnitVector( forward.x, forward.y, forward.z );
	}
	if ( flags & 8 ) {
		stream.WriteUnitVector( up.x, up.y, up.z );
	}
	if ( flags & 0x10 ) {
		stream.WriteShort( PackLength( speed / 100.0f ) );
	}

	TGMessage *message = new TGMessage;
	message->SetData( buffer, stream.GetPos() );
	message->SetGuaranteed( false );
	return message;
}

/*
================
PhysicsObjectClass::ReadUpdateMessage

Reads a state update CreateUpdateMessage made into the object's NetworkAI; each
part only when it is newer than the last of its kind. A whole position
restarts the dead reckoning from it; a packed offset moves it on. Without
a position for a second, the position is extrapolated from the velocity
and the acceleration.
================
*/
// FUNCTION: STBC 0x005a2bf0
// PARKED: schedule: the PredictPosition time argument's fstp [esp] ranks 0x44000 in ours (height 26 + the float-store bonus) and goes before the accel copy; retail's order needs 0x34000, the same store without the bonus
void PhysicsObjectClass::ReadUpdateMessage( TGMessage *message ) {
	NetworkAI *ai = NetworkAI::Cast( GetAI() );
	if ( ai == NULL ) {
		return;
	}
	int length;
	char *data = message->GetData( &length );
	TGBufferStream stream;
	stream.AttachBuffer( data, length );
	stream.ReadChar();
	stream.ReadLong();
	float time = stream.ReadFloat();
	unsigned char flags = stream.ReadChar();

	float x, y, z;
	if ( flags & 1 ) {
		x = stream.ReadFloat();
		y = stream.ReadFloat();
		z = stream.ReadFloat();
		if ( time > lastWholePositionTime ) {
			netBasePosition.x = x;
			netBasePosition.y = y;
			netBasePosition.z = z;
			ai->position = netBasePosition;
			ai->stateTime = time;
			lastWholePositionTime = time;
			lastPositionTime = time;
			lastExtrapolationTime = 0.0f;
			netPosition.x = x;
			netPosition.y = y;
			netPosition.z = z;
		}
	}
	if ( time - lastWholePositionTime > 1.0f && time - lastExtrapolationTime > 1.0f && lastPositionTime > 0.0f ) {
		NiPoint3 velocity = GetVelocity();
		NiPoint3 accel = acceleration;
		netBasePosition = PredictPosition( netPosition, velocity, accel, time - lastPositionTime );
		netPosition = netBasePosition;
		lastExtrapolationTime = time;
	}
	if ( flags & 2 ) {
		stream.ReadVector( &x, &y, &z, true );
		if ( time > lastPositionTime ) {
			netPosition.x = x + netPosition.x;
			netPosition.y = y + netPosition.y;
			netPosition.z = z + netPosition.z;
			NiPoint3 position = netBasePosition;
			position.x += x;
			position.y += y;
			position.z += z;
			ai->position = position;
			ai->stateTime = time;
			lastPositionTime = time;
		}
	}
	if ( flags & 4 ) {
		stream.ReadUnitVector( &x, &y, &z );
		if ( time > lastForwardTime ) {
			ai->direction = NiPoint3( x, y, z );
			lastForwardTime = time;
		}
	}
	if ( flags & 8 ) {
		stream.ReadUnitVector( &x, &y, &z );
		if ( time > lastUpTime ) {
			ai->up = NiPoint3( x, y, z );
			lastUpTime = time;
		}
	}
	if ( flags & 0x10 ) {
		float speed = UnpackLength( stream.ReadShort() ) * 100.0f;
		if ( time > lastSpeedTime ) {
			ai->speed = speed;
			lastSpeedTime = time;
		}
	}
}

