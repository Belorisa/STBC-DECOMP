/*
===============================================================================

	OptimizedTorpsReady.cpp

===============================================================================
*/

#include <iostream>
#include "OptimizedTorpsReady.h"
#include "ConditionScript.h"
#include "PyEmbed.h"
#include "NiMain.h"
#include "ShipClass.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGPoint3.h"
#include "TGStream.h"
#include "TorpedoSystem.h"
#include "TorpedoTube.h"
#include "NiAccumulator.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0048caf0 _$E522
// FUNCTION: STBC 0x0048cb10 _$E521

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0048b4f0 _$E32
// FUNCTION: STBC 0x0048b500 _$E29
// FUNCTION: STBC 0x0048b510 _$E31
// FUNCTION: STBC 0x0048b520 _$E30
// FUNCTION: STBC 0x0048b530 _$E38
// FUNCTION: STBC 0x0048b540 _$E35
// FUNCTION: STBC 0x0048b550 _$E37
// FUNCTION: STBC 0x0048b560 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0048b570 _$E101
// FUNCTION: STBC 0x0048b580 _$E100
// FUNCTION: STBC 0x0048b590 _$E105
// FUNCTION: STBC 0x0048b5a0 _$E104
// FUNCTION: STBC 0x0048c2b0 _$E109
// FUNCTION: STBC 0x0048c2c0 _$E108
// FUNCTION: STBC 0x0048c2d0 _$E113
// FUNCTION: STBC 0x0048c2e0 _$E112
// FUNCTION: STBC 0x0048c2f0 _$E117
// FUNCTION: STBC 0x0048c300 _$E116
// FUNCTION: STBC 0x0048c310 _$E121
// FUNCTION: STBC 0x0048c320 _$E120
// FUNCTION: STBC 0x0048c330 _$E143
// FUNCTION: STBC 0x0048c340 _$E142
// FUNCTION: STBC 0x0048c350 _$E150
// FUNCTION: STBC 0x0048c360 _$E149
// FUNCTION: STBC 0x0048c370 _$E163
// FUNCTION: STBC 0x0048c380 _$E162
// FUNCTION: STBC 0x0048c390 _$E168
// FUNCTION: STBC 0x0048c3a0 _$E167
// FUNCTION: STBC 0x0048c3b0 _$E175
// FUNCTION: STBC 0x0048c3c0 _$E174
// FUNCTION: STBC 0x0048c3d0 _$E179
// FUNCTION: STBC 0x0048c3e0 _$E178
// FUNCTION: STBC 0x0048c3f0 _$E183
// FUNCTION: STBC 0x0048c400 _$E182
// FUNCTION: STBC 0x0048c410 _$E190
// FUNCTION: STBC 0x0048c420 _$E189
// FUNCTION: STBC 0x0048c430 _$E200
// FUNCTION: STBC 0x0048c440 _$E199
// FUNCTION: STBC 0x0048c450 _$E204
// FUNCTION: STBC 0x0048c460 _$E203
// FUNCTION: STBC 0x0048c470 _$E209
// FUNCTION: STBC 0x0048c480 _$E208
// FUNCTION: STBC 0x0048c490 _$E221
// FUNCTION: STBC 0x0048c4a0 _$E220
// FUNCTION: STBC 0x0048c4b0 _$E225
// FUNCTION: STBC 0x0048c4c0 _$E224
// FUNCTION: STBC 0x0048c4d0 _$E229
// FUNCTION: STBC 0x0048c4e0 _$E228
// FUNCTION: STBC 0x0048c4f0 _$E236
// FUNCTION: STBC 0x0048c500 _$E235
// FUNCTION: STBC 0x0048c510 _$E240
// FUNCTION: STBC 0x0048c520 _$E239
// FUNCTION: STBC 0x0048c530 _$E246
// FUNCTION: STBC 0x0048c540 _$E245
// FUNCTION: STBC 0x0048c550 _$E250
// FUNCTION: STBC 0x0048c560 _$E249
// FUNCTION: STBC 0x0048c570 _$E254
// FUNCTION: STBC 0x0048c580 _$E253
// FUNCTION: STBC 0x0048c590 _$E258
// FUNCTION: STBC 0x0048c5a0 _$E257
// FUNCTION: STBC 0x0048c5b0 _$E262
// FUNCTION: STBC 0x0048c5c0 _$E261
// FUNCTION: STBC 0x0048c5d0 _$E266
// FUNCTION: STBC 0x0048c5e0 _$E265
// FUNCTION: STBC 0x0048c5f0 _$E270
// FUNCTION: STBC 0x0048c600 _$E269
// FUNCTION: STBC 0x0048c610 _$E274
// FUNCTION: STBC 0x0048c620 _$E273
// FUNCTION: STBC 0x0048c630 _$E278
// FUNCTION: STBC 0x0048c640 _$E277
// FUNCTION: STBC 0x0048c650 _$E282
// FUNCTION: STBC 0x0048c660 _$E281
// FUNCTION: STBC 0x0048c670 _$E286
// FUNCTION: STBC 0x0048c680 _$E285
// FUNCTION: STBC 0x0048c690 _$E291
// FUNCTION: STBC 0x0048c6a0 _$E290
// FUNCTION: STBC 0x0048c6b0 _$E295
// FUNCTION: STBC 0x0048c6c0 _$E294
// FUNCTION: STBC 0x0048c6d0 _$E300
// FUNCTION: STBC 0x0048c6e0 _$E299
// FUNCTION: STBC 0x0048c6f0 _$E304
// FUNCTION: STBC 0x0048c700 _$E303
// FUNCTION: STBC 0x0048c710 _$E308
// FUNCTION: STBC 0x0048c720 _$E307
// FUNCTION: STBC 0x0048c730 _$E312
// FUNCTION: STBC 0x0048c740 _$E311
// FUNCTION: STBC 0x0048c750 _$E316
// FUNCTION: STBC 0x0048c760 _$E315
// FUNCTION: STBC 0x0048c770 _$E321
// FUNCTION: STBC 0x0048c780 _$E320
// FUNCTION: STBC 0x0048c790 _$E325
// FUNCTION: STBC 0x0048c7a0 _$E324
// FUNCTION: STBC 0x0048c7b0 _$E329
// FUNCTION: STBC 0x0048c7c0 _$E328
// FUNCTION: STBC 0x0048c7d0 _$E333
// FUNCTION: STBC 0x0048c7e0 _$E332
// FUNCTION: STBC 0x0048c7f0 _$E339
// FUNCTION: STBC 0x0048c800 _$E338
// FUNCTION: STBC 0x0048c810 _$E344
// FUNCTION: STBC 0x0048c820 _$E343
// FUNCTION: STBC 0x0048c830 _$E349
// FUNCTION: STBC 0x0048c840 _$E348
// FUNCTION: STBC 0x0048c850 _$E353
// FUNCTION: STBC 0x0048c860 _$E352
// FUNCTION: STBC 0x0048c870 _$E358
// FUNCTION: STBC 0x0048c880 _$E357
// FUNCTION: STBC 0x0048c890 _$E362
// FUNCTION: STBC 0x0048c8a0 _$E361
// FUNCTION: STBC 0x0048c8b0 _$E366
// FUNCTION: STBC 0x0048c8c0 _$E365
// FUNCTION: STBC 0x0048c8d0 _$E371
// FUNCTION: STBC 0x0048c8e0 _$E370
// FUNCTION: STBC 0x0048c8f0 _$E375
// FUNCTION: STBC 0x0048c900 _$E374
// FUNCTION: STBC 0x0048c910 _$E380
// FUNCTION: STBC 0x0048c920 _$E379
// FUNCTION: STBC 0x0048c930 _$E384
// FUNCTION: STBC 0x0048c940 _$E383
// FUNCTION: STBC 0x0048c950 _$E388
// FUNCTION: STBC 0x0048c960 _$E387
// FUNCTION: STBC 0x0048c970 _$E393
// FUNCTION: STBC 0x0048c980 _$E392
// FUNCTION: STBC 0x0048c990 _$E398
// FUNCTION: STBC 0x0048c9a0 _$E397
// FUNCTION: STBC 0x0048c9b0 _$E402
// FUNCTION: STBC 0x0048c9c0 _$E401
// FUNCTION: STBC 0x0048c9d0 _$E406
// FUNCTION: STBC 0x0048c9e0 _$E405
// FUNCTION: STBC 0x0048c9f0 _$E410
// FUNCTION: STBC 0x0048ca00 _$E409
// FUNCTION: STBC 0x0048ca10 _$E414
// FUNCTION: STBC 0x0048ca20 _$E413
// FUNCTION: STBC 0x0048ca30 _$E418
// FUNCTION: STBC 0x0048ca40 _$E417
// FUNCTION: STBC 0x0048ca50 _$E422
// FUNCTION: STBC 0x0048ca60 _$E421
// FUNCTION: STBC 0x0048ca70 _$E426
// FUNCTION: STBC 0x0048ca80 _$E425
// FUNCTION: STBC 0x0048ca90 _$E430
// FUNCTION: STBC 0x0048caa0 _$E429
// FUNCTION: STBC 0x0048cab0 _$E435
// FUNCTION: STBC 0x0048cac0 _$E434
// FUNCTION: STBC 0x0048cad0 _$E439
// FUNCTION: STBC 0x0048cae0 _$E438
// FUNCTION: STBC 0x0048cb20 _$E444
// FUNCTION: STBC 0x0048cb30 _$E443
// FUNCTION: STBC 0x0048cb40 _$E449
// FUNCTION: STBC 0x0048cb50 _$E448
// FUNCTION: STBC 0x0048cb60 _$E489
// FUNCTION: STBC 0x0048cb70 _$E488
// FUNCTION: STBC 0x0048cb80 _$E494
// FUNCTION: STBC 0x0048cb90 _$E493
// FUNCTION: STBC 0x0048cba0 _$E498
// FUNCTION: STBC 0x0048cbb0 _$E497

// The least cosine between a tube's direction and the watched direction
// (name invented).
#define FACING_COSINE	0.66f

// FUNCTION: STBC 0x0048b5b0 _$E501
// FUNCTION: STBC 0x0048b5c0 _$E500
static ConditionScriptCreatorRegistration torpsReadyCreator( "Conditions.ConditionTorpsReady", "ConditionTorpsReady", OptimizedTorpsReady::Create );

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0048b710 _$E507
// FUNCTION: STBC 0x0048b720 _$E503
// FUNCTION: STBC 0x0048b730 _$E506
// FUNCTION: STBC 0x0048b740 _$E504
// DATA: STBC 0x00982828
TGEventHandlerTable OTREventHandler::classHandlers;

/*
================
OTREventHandler::Serialize

The condition is written as its ID.
================
*/
// FUNCTION: STBC 0x0048b760
bool OTREventHandler::Serialize( TGStream *stream ) {
	if ( !TGEventHandlerObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( condition->GetObjID() );
	return true;
}

/*
================
OTREventHandler::UnSerialize

The condition's ID waits in the pointer until PostFixUp.
================
*/
// FUNCTION: STBC 0x0048b790
bool OTREventHandler::UnSerialize( TGStream *stream ) {
	if ( !TGEventHandlerObject::UnSerialize( stream ) ) {
		return false;
	}
	condition = (OptimizedTorpsReady *)stream->ReadID();
	return true;
}

/*
================
OTREventHandler::FixUpPointers

After a load: false while the condition is not loaded yet.
================
*/
// FUNCTION: STBC 0x0048b7c0
bool OTREventHandler::FixUpPointers( void ) {
	return TGObject::GetTGObjectPtr( (long)condition ) != NULL ? true : false;
}

/*
================
OTREventHandler::PostFixUp

After a load: the condition's saved ID becomes the condition.
================
*/
// FUNCTION: STBC 0x0048b7e0
void OTREventHandler::PostFixUp( void ) {
	condition = (OptimizedTorpsReady *)TGObject::GetTGObjectPtr( (long)condition );
}

// The module's construction and exit-time destruction.
// FUNCTION: STBC 0x0048b800 _$E512
// FUNCTION: STBC 0x0048b810 _$E509
// FUNCTION: STBC 0x0048bc60 _$E511
// FUNCTION: STBC 0x0048bc70 _$E510
// DATA: STBC 0x00982798
OTREventHandlerModule otrEventHandlerModule;		// invented name

/*
================
OTREventHandlerModule::Initialize

The startup: the creators, the handler table and the handler names.
================
*/
// FUNCTION: STBC 0x0048b840
void OTREventHandlerModule::Initialize( void ) {
	TGObject::RegisterCreator( CT_OPT_TORPS_READY, CreateOptimizedTorpsReady );
	TGObject::RegisterCreator( CT_OPT_TR_EVENT_HANDLER, CreateOTREventHandler );
	OTREventHandler::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
	TGEventHandlerObject::classTables.Add( OTREventHandler::GetClassTable() );

	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OTREventHandler::SystemDisabled, "OTREventHandler::SystemDisabled" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OTREventHandler::SystemEnabled, "OTREventHandler::SystemEnabled" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OTREventHandler::TorpReloaded, "OTREventHandler::TorpReloaded" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OTREventHandler::TorpFired, "OTREventHandler::TorpFired" );
}

/*
================
OTREventHandlerModule::CreateOptimizedTorpsReady
================
*/
// FUNCTION: STBC 0x0048b9f0
TGObject *OTREventHandlerModule::CreateOptimizedTorpsReady( long id ) {
	return new OptimizedTorpsReady( id );
}

/*
================
OptimizedTorpsReady::GetPythonInstance
================
*/
// FUNCTION: STBC 0x0048bab0
PyObject *OptimizedTorpsReady::GetPythonInstance( void ) {
	return PyEmbed::NewShadowInstance( this, "TGCondition" );
}

/*
================
OTREventHandlerModule::CreateOTREventHandler
================
*/
// FUNCTION: STBC 0x0048baf0
TGObject *OTREventHandlerModule::CreateOTREventHandler( long id ) {
	return new OTREventHandler( id );
}

/*
================
OTREventHandler::SystemDisabled

The four handlers pass the event on to the condition.
================
*/
// FUNCTION: STBC 0x0048bbd0
void OTREventHandler::SystemDisabled( TGEvent *event ) {
	condition->ShipSystemDisabled( event );
}

/*
================
OTREventHandler::SystemEnabled
================
*/
// FUNCTION: STBC 0x0048bbe0
void OTREventHandler::SystemEnabled( TGEvent *event ) {
	condition->ShipSystemEnabled( event );
}

/*
================
OTREventHandler::TorpReloaded
================
*/
// FUNCTION: STBC 0x0048bbf0
void OTREventHandler::TorpReloaded( TGEvent *event ) {
	condition->TorpReloaded( event );
}

/*
================
OTREventHandler::TorpFired
================
*/
// FUNCTION: STBC 0x0048bc00
void OTREventHandler::TorpFired( TGEvent *event ) {
	condition->TorpFired( event );
}

/*
================
OTREventHandlerModule::Terminate

Nothing to do at the shutdown.
================
*/
// FUNCTION: STBC 0x0048bc50
void OTREventHandlerModule::Terminate( void ) {
}

/*
================
OptimizedTorpsReady::OptimizedTorpsReady

True while a torpedo tube of the named ship that faces the direction is
ready; the event handler watches the tubes.
================
*/
// FUNCTION: STBC 0x0048bc90 ??0OptimizedTorpsReady@@QAE@PADABVNiPoint3@@@Z
OptimizedTorpsReady::OptimizedTorpsReady( char *shipName, const NiPoint3 &direction ) {
	eventHandler = new OTREventHandler( this );
	cachedTubes = NULL;
	numCachedTubes = 0;
	ShipClass *ship = ShipClass::GetObject( NULL, shipName );
	if ( ship != NULL ) {
		SetupEventHandlers( ship, direction );
		SetStateFromTorpCount();
	}
}

/*
================
OptimizedTorpsReady::~OptimizedTorpsReady
================
*/
// FUNCTION: STBC 0x0048bd50
// FUNCTION: STBC 0x0048bac0 ??_GOptimizedTorpsReady@@UAEPAXI@Z
OptimizedTorpsReady::~OptimizedTorpsReady( void ) {
	delete eventHandler;
	delete [] cachedTubes;
}

/*
================
OptimizedTorpsReady::Create

NULL when the arguments are wrong.
================
*/
// FUNCTION: STBC 0x0048bdc0
TGObject *OptimizedTorpsReady::Create( PyObject *args ) {
	if ( !PyTuple_Check( args ) || PyTuple_Size( args ) < 3 || !PyString_Check( PyTuple_GetItem( args, 2 ) ) ) {
		return NULL;
	}
	char *shipName = PyString_AsString( PyTuple_GetItem( args, 2 ) );
	NiPoint3 direction = NiPoint3::ZERO;
	if ( PyTuple_Size( args ) >= 4 ) {
		TGPoint3 *point = NULL;
		PyEmbed::GetTypedObjectPointer( PyTuple_GetItem( args, 3 ), (void **)&point, "TGPoint3" );
		if ( point == NULL ) {
			return NULL;
		}
		direction = *point;
	}
	return new OptimizedTorpsReady( shipName, direction );
}

/*
================
OptimizedTorpsReady::SetupEventHandlers

The script's SetupEventHandlers for a ship that exists: the system handlers,
then the facing tubes' handlers (its AddHandlersToTube), counted and then
cached (its GetTorpedoTubes, by the tubes' IDs).
================
*/
// FUNCTION: STBC 0x0048bec0
void OptimizedTorpsReady::SetupEventHandlers( ShipClass *ship, const NiPoint3 &direction ) {
	TorpedoSystem *torpedoes = ship->GetTorpedoSystem();
	if ( torpedoes == NULL ) {
		return;
	}
	g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DISABLED, eventHandler, "OTREventHandler::SystemDisabled", ship );
	g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_OPERATIONAL, eventHandler, "OTREventHandler::SystemEnabled", ship );

	numCachedTubes = 0;
	int i;
	for ( i = 0; i < torpedoes->GetNumChildSubsystems(); i++ ) {
		TorpedoTube *tube = (TorpedoTube *)torpedoes->GetChildSubsystem( i );
		if ( tube->GetDirection().Dot( direction ) > FACING_COSINE ) {
			g_kEventManager.AddBroadcastMethodHandler( ET_TORPEDO_RELOAD, eventHandler, "OTREventHandler::TorpReloaded", tube );
			g_kEventManager.AddBroadcastMethodHandler( ET_TORPEDO_FIRED, eventHandler, "OTREventHandler::TorpFired", tube );
			numCachedTubes++;
		}
	}
	if ( numCachedTubes == 0 ) {
		return;
	}
	cachedTubes = new long[numCachedTubes];
	int next = 0;
	for ( i = 0; i < torpedoes->GetNumChildSubsystems(); i++ ) {
		TorpedoTube *tube = (TorpedoTube *)torpedoes->GetChildSubsystem( i );
		if ( tube->GetDirection().Dot( direction ) > FACING_COSINE ) {
			cachedTubes[next++] = tube->GetObjID();
		}
	}
}

/*
================
OptimizedTorpsReady::SetStateFromTorpCount

True when a watched tube has a torpedo ready; a disabled torpedo system
makes it false (the script's SetStateFromTorpCount).
================
*/
// FUNCTION: STBC 0x0048c050
void OptimizedTorpsReady::SetStateFromTorpCount( void ) {
	bool ready = false;
	for ( int i = 0; i < numCachedTubes; i++ ) {
		TorpedoTube *tube = (TorpedoTube *)TGObject::GetTGObjectPtr( cachedTubes[i] );
		if ( tube != NULL ) {
			if ( tube->GetParentSubsystem()->IsDisabled() ) {
				break;
			}
			if ( !tube->IsDisabled() && tube->GetNumReady() != 0 ) {
				ready = true;
				break;
			}
		}
	}
	SetStatus( ready );
}

/*
================
OptimizedTorpsReady::Serialize

Saves the event handler and the cached tubes by ID.
================
*/
// FUNCTION: STBC 0x0048c0d0
bool OptimizedTorpsReady::Serialize( TGStream *stream ) {
	if ( !TGCondition::Serialize( stream ) ) {
		return false;
	}
	eventHandler->Serialize( stream );
	stream->WriteInt( numCachedTubes );
	for ( int i = 0; i < numCachedTubes; i++ ) {
		stream->WriteID( cachedTubes[i] );
	}
	return true;
}

/*
================
OptimizedTorpsReady::UnSerialize

Loads what Serialize saved.
================
*/
// FUNCTION: STBC 0x0048c130
bool OptimizedTorpsReady::UnSerialize( TGStream *stream ) {
	if ( !TGCondition::UnSerialize( stream ) ) {
		return false;
	}
	eventHandler = (OTREventHandler *)TGObject::UnSerializeObject( stream, 0 );
	if ( eventHandler == NULL ) {
		return false;
	}
	numCachedTubes = stream->ReadInt();
	if ( numCachedTubes < 0 ) {
		return false;
	}
	cachedTubes = new long[numCachedTubes];
	for ( int i = 0; i < numCachedTubes; i++ ) {
		cachedTubes[i] = stream->ReadID();
	}
	return true;
}

/*
================
OptimizedTorpsReady::ShipSystemDisabled

The torpedo system going down makes the condition false (the script's
ShipSystemDisabled and TorpSystemDisabled); a tube going down calls for a new
look (its TorpTubeDisabled).
================
*/
// FUNCTION: STBC 0x0048c1c0
void OptimizedTorpsReady::ShipSystemDisabled( TGEvent *event ) {
	ShipClass *ship = (ShipClass *)event->GetDestination();
	if ( ship->GetTorpedoSystem() != NULL && ship->GetTorpedoSystem() == event->GetSource() ) {
		SetStatus( false );
	} else if ( TorpedoTube::Cast( event->GetSource() ) != NULL ) {
		SetStateFromTorpCount();
	}
}

/*
================
OptimizedTorpsReady::ShipSystemEnabled

The torpedo system or a tube coming back calls for a new look (the script's
ShipSystemEnabled, TorpSystemEnabled and TorpTubeEnabled).
================
*/
// FUNCTION: STBC 0x0048c210
void OptimizedTorpsReady::ShipSystemEnabled( TGEvent *event ) {
	TorpedoSystem *torpedoes = ( (ShipClass *)event->GetDestination() )->GetTorpedoSystem();
	if ( ( torpedoes != NULL && torpedoes == event->GetSource() ) || TorpedoTube::Cast( event->GetSource() ) != NULL ) {
		SetStateFromTorpCount();
	}
}

/*
================
OptimizedTorpsReady::TorpReloaded

A tube reloaded: true when it and its system are working.
================
*/
// FUNCTION: STBC 0x0048c250
void OptimizedTorpsReady::TorpReloaded( TGEvent *event ) {
	TorpedoTube *tube = (TorpedoTube *)event->GetDestination();
	if ( !tube->IsDisabled() && !tube->GetParentSubsystem()->IsDisabled() && tube->GetNumReady() != 0 ) {
		SetStatus( true );
	}
}

/*
================
OptimizedTorpsReady::TorpFired

A tube fired its last ready torpedo: the state is counted again.
================
*/
// FUNCTION: STBC 0x0048c290
void OptimizedTorpsReady::TorpFired( TGEvent *event ) {
	if ( ( (TorpedoTube *)event->GetDestination() )->GetNumReady() == 0 ) {
		SetStateFromTorpCount();
	}
}
