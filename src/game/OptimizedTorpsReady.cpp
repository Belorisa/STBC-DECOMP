/*
===============================================================================

	OptimizedTorpsReady.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "OptimizedTorpsReady.h"
#include "ConditionScript.h"
#include "PyEmbed.h"
#include "ShipClass.h"
#include "TorpedoSystem.h"
#include "TorpedoTube.h"
#include "NiAccumulator.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0048caf0 _$E615
// FUNCTION: STBC 0x0048cb10 _$E614

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0048b4f0 _$E36
// FUNCTION: STBC 0x0048b500 _$E33
// FUNCTION: STBC 0x0048b510 _$E35
// FUNCTION: STBC 0x0048b520 _$E34
// FUNCTION: STBC 0x0048b530 _$E42
// FUNCTION: STBC 0x0048b540 _$E39
// FUNCTION: STBC 0x0048b550 _$E41
// FUNCTION: STBC 0x0048b560 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0048b570 _$E87
// FUNCTION: STBC 0x0048b580 _$E86
// FUNCTION: STBC 0x0048b590 _$E91
// FUNCTION: STBC 0x0048b5a0 _$E90
// FUNCTION: STBC 0x0048c2b0 _$E111
// FUNCTION: STBC 0x0048c2c0 _$E110
// FUNCTION: STBC 0x0048c2d0 _$E115
// FUNCTION: STBC 0x0048c2e0 _$E114
// FUNCTION: STBC 0x0048c2f0 _$E119
// FUNCTION: STBC 0x0048c300 _$E118
// FUNCTION: STBC 0x0048c310 _$E123
// FUNCTION: STBC 0x0048c320 _$E122
// FUNCTION: STBC 0x0048c330 _$E129
// FUNCTION: STBC 0x0048c340 _$E128
// FUNCTION: STBC 0x0048c350 _$E140
// FUNCTION: STBC 0x0048c360 _$E139
// FUNCTION: STBC 0x0048c370 _$E154
// FUNCTION: STBC 0x0048c380 _$E153
// FUNCTION: STBC 0x0048c390 _$E159
// FUNCTION: STBC 0x0048c3a0 _$E158
// FUNCTION: STBC 0x0048c3b0 _$E168
// FUNCTION: STBC 0x0048c3c0 _$E167
// FUNCTION: STBC 0x0048c3d0 _$E172
// FUNCTION: STBC 0x0048c3e0 _$E171
// FUNCTION: STBC 0x0048c3f0 _$E179
// FUNCTION: STBC 0x0048c400 _$E178
// FUNCTION: STBC 0x0048c410 _$E186
// FUNCTION: STBC 0x0048c420 _$E185
// FUNCTION: STBC 0x0048c430 _$E196
// FUNCTION: STBC 0x0048c440 _$E195
// FUNCTION: STBC 0x0048c450 _$E200
// FUNCTION: STBC 0x0048c460 _$E199
// FUNCTION: STBC 0x0048c470 _$E205
// FUNCTION: STBC 0x0048c480 _$E204
// FUNCTION: STBC 0x0048c490 _$E210
// FUNCTION: STBC 0x0048c4a0 _$E209
// FUNCTION: STBC 0x0048c4b0 _$E219
// FUNCTION: STBC 0x0048c4c0 _$E218
// FUNCTION: STBC 0x0048c4d0 _$E223
// FUNCTION: STBC 0x0048c4e0 _$E222
// FUNCTION: STBC 0x0048c4f0 _$E230
// FUNCTION: STBC 0x0048c500 _$E229
// FUNCTION: STBC 0x0048c510 _$E234
// FUNCTION: STBC 0x0048c520 _$E233
// FUNCTION: STBC 0x0048c530 _$E240
// FUNCTION: STBC 0x0048c540 _$E239
// FUNCTION: STBC 0x0048c550 _$E244
// FUNCTION: STBC 0x0048c560 _$E243
// FUNCTION: STBC 0x0048c570 _$E248
// FUNCTION: STBC 0x0048c580 _$E247
// FUNCTION: STBC 0x0048c590 _$E252
// FUNCTION: STBC 0x0048c5a0 _$E251
// FUNCTION: STBC 0x0048c5b0 _$E256
// FUNCTION: STBC 0x0048c5c0 _$E255
// FUNCTION: STBC 0x0048c5d0 _$E260
// FUNCTION: STBC 0x0048c5e0 _$E259
// FUNCTION: STBC 0x0048c5f0 _$E264
// FUNCTION: STBC 0x0048c600 _$E263
// FUNCTION: STBC 0x0048c610 _$E268
// FUNCTION: STBC 0x0048c620 _$E267
// FUNCTION: STBC 0x0048c630 _$E272
// FUNCTION: STBC 0x0048c640 _$E271
// FUNCTION: STBC 0x0048c650 _$E276
// FUNCTION: STBC 0x0048c660 _$E275
// FUNCTION: STBC 0x0048c670 _$E281
// FUNCTION: STBC 0x0048c680 _$E280
// FUNCTION: STBC 0x0048c690 _$E286
// FUNCTION: STBC 0x0048c6a0 _$E285
// FUNCTION: STBC 0x0048c6b0 _$E290
// FUNCTION: STBC 0x0048c6c0 _$E289
// FUNCTION: STBC 0x0048c6d0 _$E295
// FUNCTION: STBC 0x0048c6e0 _$E294
// FUNCTION: STBC 0x0048c6f0 _$E299
// FUNCTION: STBC 0x0048c700 _$E298
// FUNCTION: STBC 0x0048c710 _$E303
// FUNCTION: STBC 0x0048c720 _$E302
// FUNCTION: STBC 0x0048c730 _$E307
// FUNCTION: STBC 0x0048c740 _$E306
// FUNCTION: STBC 0x0048c750 _$E311
// FUNCTION: STBC 0x0048c760 _$E310
// FUNCTION: STBC 0x0048c770 _$E316
// FUNCTION: STBC 0x0048c780 _$E315
// FUNCTION: STBC 0x0048c790 _$E320
// FUNCTION: STBC 0x0048c7a0 _$E319
// FUNCTION: STBC 0x0048c7b0 _$E324
// FUNCTION: STBC 0x0048c7c0 _$E323
// FUNCTION: STBC 0x0048c7d0 _$E328
// FUNCTION: STBC 0x0048c7e0 _$E327
// FUNCTION: STBC 0x0048c7f0 _$E334
// FUNCTION: STBC 0x0048c800 _$E333
// FUNCTION: STBC 0x0048c810 _$E339
// FUNCTION: STBC 0x0048c820 _$E338
// FUNCTION: STBC 0x0048c830 _$E344
// FUNCTION: STBC 0x0048c840 _$E343
// FUNCTION: STBC 0x0048c850 _$E348
// FUNCTION: STBC 0x0048c860 _$E347
// FUNCTION: STBC 0x0048c870 _$E353
// FUNCTION: STBC 0x0048c880 _$E352
// FUNCTION: STBC 0x0048c890 _$E357
// FUNCTION: STBC 0x0048c8a0 _$E356
// FUNCTION: STBC 0x0048c8b0 _$E361
// FUNCTION: STBC 0x0048c8c0 _$E360
// FUNCTION: STBC 0x0048c8d0 _$E366
// FUNCTION: STBC 0x0048c8e0 _$E365
// FUNCTION: STBC 0x0048c8f0 _$E370
// FUNCTION: STBC 0x0048c900 _$E369
// FUNCTION: STBC 0x0048c910 _$E375
// FUNCTION: STBC 0x0048c920 _$E374
// FUNCTION: STBC 0x0048c930 _$E379
// FUNCTION: STBC 0x0048c940 _$E378
// FUNCTION: STBC 0x0048c950 _$E383
// FUNCTION: STBC 0x0048c960 _$E382
// FUNCTION: STBC 0x0048c970 _$E388
// FUNCTION: STBC 0x0048c980 _$E387
// FUNCTION: STBC 0x0048c990 _$E393
// FUNCTION: STBC 0x0048c9a0 _$E392
// FUNCTION: STBC 0x0048c9b0 _$E397
// FUNCTION: STBC 0x0048c9c0 _$E396
// FUNCTION: STBC 0x0048c9d0 _$E401
// FUNCTION: STBC 0x0048c9e0 _$E400
// FUNCTION: STBC 0x0048c9f0 _$E406
// FUNCTION: STBC 0x0048ca00 _$E405
// FUNCTION: STBC 0x0048ca10 _$E410
// FUNCTION: STBC 0x0048ca20 _$E409
// FUNCTION: STBC 0x0048ca30 _$E414
// FUNCTION: STBC 0x0048ca40 _$E413
// FUNCTION: STBC 0x0048ca50 _$E418
// FUNCTION: STBC 0x0048ca60 _$E417
// FUNCTION: STBC 0x0048ca70 _$E422
// FUNCTION: STBC 0x0048ca80 _$E421
// FUNCTION: STBC 0x0048ca90 _$E431
// FUNCTION: STBC 0x0048caa0 _$E430
// FUNCTION: STBC 0x0048cab0 _$E436
// FUNCTION: STBC 0x0048cac0 _$E435
// FUNCTION: STBC 0x0048cad0 _$E440
// FUNCTION: STBC 0x0048cae0 _$E439
// FUNCTION: STBC 0x0048cb20 _$E445
// FUNCTION: STBC 0x0048cb30 _$E444
// FUNCTION: STBC 0x0048cb40 _$E450
// FUNCTION: STBC 0x0048cb50 _$E449
// FUNCTION: STBC 0x0048cb60 _$E520
// FUNCTION: STBC 0x0048cb70 _$E519
// FUNCTION: STBC 0x0048cb80 _$E525
// FUNCTION: STBC 0x0048cb90 _$E524
// FUNCTION: STBC 0x0048cba0 _$E529
// FUNCTION: STBC 0x0048cbb0 _$E528

// The least cosine between a tube's direction and the watched direction
// (name invented).
#define FACING_COSINE	0.66f

// FUNCTION: STBC 0x0048b5b0 _$E591
// FUNCTION: STBC 0x0048b5c0 _$E590
static ConditionScriptCreatorRegistration torpsReadyCreator( "Conditions.ConditionTorpsReady", "ConditionTorpsReady", OptimizedTorpsReady::Create );

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0048b710 _$E597
// FUNCTION: STBC 0x0048b720 _$E593
// FUNCTION: STBC 0x0048b730 _$E596
// FUNCTION: STBC 0x0048b740 _$E594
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
// FUNCTION: STBC 0x0048b800 _$E602
// FUNCTION: STBC 0x0048b810 _$E599
// FUNCTION: STBC 0x0048bc60 _$E601
// FUNCTION: STBC 0x0048bc70 _$E600
// DATA: STBC 0x00982798
OTREventHandlerModule otrEventHandlerModule;		// invented name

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
