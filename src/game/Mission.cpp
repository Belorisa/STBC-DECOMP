/*
===============================================================================

	Mission.cpp

===============================================================================
*/

#include "Mission.h"
#include "Episode.h"
#include "Game.h"
#include "ShipClass.h"
#include "TGEventManager.h"
#include "TGStringEvent.h"
#include "TGSoundRegion.h"
#include "SetClass.h"
#include "SetManager.h"
#include "ObjectClass.h"
#include "BridgeSet.h"
#include "CinematicWindow.h"
#include "ImageManagerClass.h"
#include "LensFlare.h"
#include "LODModelManager.h"
#include "MainWindow.h"
#include "MultiplayerGame.h"
#include "ObjectGroup.h"
#include "PyEmbed.h"
#include "ReticleManagerWindow.h"
#include "SensorSubsystem.h"
#include "TGEvent.h"
#include "TGEventHandlerTable.h"
#include "TGMovieManager.h"
#include "TGStream.h"
#include "TopWindow.h"
#include "UtopiaModule.h"
#include "ViewScreenObject.h"
#include "WarpSequence.h"
#include <string.h>
#include <iostream>
#include "NiDynamicEffect.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "NiBinaryVoxelData.h"
#include "NiBinaryVoxelExtraData.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00409c40 _$E538
// FUNCTION: STBC 0x00409c60 _$E537

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00407e80 _$E518
// FUNCTION: STBC 0x00407e90 _$E517
// FUNCTION: STBC 0x00407ea0 _$E522
// FUNCTION: STBC 0x00407eb0 _$E521

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00407f40 _$E71
// FUNCTION: STBC 0x00407f50 _$E70
// FUNCTION: STBC 0x00407f60 _$E191
// FUNCTION: STBC 0x00407f70 _$E190
// FUNCTION: STBC 0x00407f80 _$E75
// FUNCTION: STBC 0x00407f90 _$E74
// FUNCTION: STBC 0x00407fa0 _$E79
// FUNCTION: STBC 0x00407fb0 _$E78
// FUNCTION: STBC 0x00407fc0 _$E83
// FUNCTION: STBC 0x00407fd0 _$E82
// FUNCTION: STBC 0x00407fe0 _$E87
// FUNCTION: STBC 0x00407ff0 _$E86
// FUNCTION: STBC 0x00408000 _$E102
// FUNCTION: STBC 0x00408010 _$E101
// FUNCTION: STBC 0x004083f0 _$E198
// FUNCTION: STBC 0x00408400 _$E197
// FUNCTION: STBC 0x00408910 _$E211
// FUNCTION: STBC 0x00408920 _$E210
// FUNCTION: STBC 0x00408be0 _$E107
// FUNCTION: STBC 0x00408bf0 _$E106
// FUNCTION: STBC 0x00409480 _$E283
// FUNCTION: STBC 0x00409490 _$E282
// FUNCTION: STBC 0x004094a0 _$E111
// FUNCTION: STBC 0x004094b0 _$E110
// FUNCTION: STBC 0x004094c0 _$E287
// FUNCTION: STBC 0x004094d0 _$E286
// FUNCTION: STBC 0x004094e0 _$E294
// FUNCTION: STBC 0x004094f0 _$E293
// FUNCTION: STBC 0x00409500 _$E365
// FUNCTION: STBC 0x00409510 _$E364
// FUNCTION: STBC 0x00409520 _$E369
// FUNCTION: STBC 0x00409530 _$E368
// FUNCTION: STBC 0x00409540 _$E216
// FUNCTION: STBC 0x00409550 _$E215
// FUNCTION: STBC 0x00409560 _$E135
// FUNCTION: STBC 0x00409570 _$E134
// FUNCTION: STBC 0x00409580 _$E139
// FUNCTION: STBC 0x00409590 _$E138
// FUNCTION: STBC 0x004095a0 _$E143
// FUNCTION: STBC 0x004095b0 _$E142
// FUNCTION: STBC 0x004095c0 _$E150
// FUNCTION: STBC 0x004095d0 _$E149
// FUNCTION: STBC 0x004095e0 _$E154
// FUNCTION: STBC 0x004095f0 _$E153
// FUNCTION: STBC 0x00409600 _$E160
// FUNCTION: STBC 0x00409610 _$E159
// FUNCTION: STBC 0x00409620 _$E373
// FUNCTION: STBC 0x00409630 _$E372
// FUNCTION: STBC 0x00409640 _$E377
// FUNCTION: STBC 0x00409650 _$E376
// FUNCTION: STBC 0x00409660 _$E381
// FUNCTION: STBC 0x00409670 _$E380
// FUNCTION: STBC 0x00409680 _$E385
// FUNCTION: STBC 0x00409690 _$E384
// FUNCTION: STBC 0x004096a0 _$E389
// FUNCTION: STBC 0x004096b0 _$E388
// FUNCTION: STBC 0x004096c0 _$E393
// FUNCTION: STBC 0x004096d0 _$E392
// FUNCTION: STBC 0x004096e0 _$E397
// FUNCTION: STBC 0x004096f0 _$E396
// FUNCTION: STBC 0x00409700 _$E401
// FUNCTION: STBC 0x00409710 _$E400
// FUNCTION: STBC 0x00409720 _$E405
// FUNCTION: STBC 0x00409730 _$E404
// FUNCTION: STBC 0x00409740 _$E409
// FUNCTION: STBC 0x00409750 _$E408
// FUNCTION: STBC 0x00409760 _$E221
// FUNCTION: STBC 0x00409770 _$E220
// FUNCTION: STBC 0x00409780 _$E413
// FUNCTION: STBC 0x00409790 _$E412
// FUNCTION: STBC 0x004097a0 _$E226
// FUNCTION: STBC 0x004097b0 _$E225
// FUNCTION: STBC 0x004097c0 _$E417
// FUNCTION: STBC 0x004097d0 _$E416
// FUNCTION: STBC 0x004097e0 _$E421
// FUNCTION: STBC 0x004097f0 _$E420
// FUNCTION: STBC 0x00409800 _$E425
// FUNCTION: STBC 0x00409810 _$E424
// FUNCTION: STBC 0x00409820 _$E429
// FUNCTION: STBC 0x00409830 _$E428
// FUNCTION: STBC 0x00409840 _$E181
// FUNCTION: STBC 0x00409850 _$E180
// FUNCTION: STBC 0x00409860 _$E433
// FUNCTION: STBC 0x00409870 _$E432
// FUNCTION: STBC 0x00409880 _$E437
// FUNCTION: STBC 0x00409890 _$E436
// FUNCTION: STBC 0x004098a0 _$E441
// FUNCTION: STBC 0x004098b0 _$E440
// FUNCTION: STBC 0x004098c0 _$E232
// FUNCTION: STBC 0x004098d0 _$E231
// FUNCTION: STBC 0x004098e0 _$E237
// FUNCTION: STBC 0x004098f0 _$E236
// FUNCTION: STBC 0x00409900 _$E247
// FUNCTION: STBC 0x00409910 _$E246
// FUNCTION: STBC 0x00409920 _$E445
// FUNCTION: STBC 0x00409930 _$E444
// FUNCTION: STBC 0x00409940 _$E252
// FUNCTION: STBC 0x00409950 _$E251
// FUNCTION: STBC 0x00409960 _$E449
// FUNCTION: STBC 0x00409970 _$E448
// FUNCTION: STBC 0x00409980 _$E453
// FUNCTION: STBC 0x00409990 _$E452
// FUNCTION: STBC 0x004099a0 _$E257
// FUNCTION: STBC 0x004099b0 _$E256
// FUNCTION: STBC 0x004099c0 _$E457
// FUNCTION: STBC 0x004099d0 _$E456
// FUNCTION: STBC 0x004099e0 _$E242
// FUNCTION: STBC 0x004099f0 _$E241
// FUNCTION: STBC 0x00409a00 _$E461
// FUNCTION: STBC 0x00409a10 _$E460
// FUNCTION: STBC 0x00409a20 _$E465
// FUNCTION: STBC 0x00409a30 _$E464
// FUNCTION: STBC 0x00409a40 _$E262
// FUNCTION: STBC 0x00409a50 _$E261
// FUNCTION: STBC 0x00409a60 _$E267
// FUNCTION: STBC 0x00409a70 _$E266
// FUNCTION: STBC 0x00409a80 _$E469
// FUNCTION: STBC 0x00409a90 _$E468
// FUNCTION: STBC 0x00409aa0 _$E473
// FUNCTION: STBC 0x00409ab0 _$E472
// FUNCTION: STBC 0x00409ac0 _$E477
// FUNCTION: STBC 0x00409ad0 _$E476
// FUNCTION: STBC 0x00409ae0 _$E481
// FUNCTION: STBC 0x00409af0 _$E480
// FUNCTION: STBC 0x00409b00 _$E485
// FUNCTION: STBC 0x00409b10 _$E484
// FUNCTION: STBC 0x00409b20 _$E489
// FUNCTION: STBC 0x00409b30 _$E488
// FUNCTION: STBC 0x00409b40 _$E493
// FUNCTION: STBC 0x00409b50 _$E492
// FUNCTION: STBC 0x00409b60 _$E497
// FUNCTION: STBC 0x00409b70 _$E496
// FUNCTION: STBC 0x00409b80 _$E272
// FUNCTION: STBC 0x00409b90 _$E271
// FUNCTION: STBC 0x00409ba0 _$E501
// FUNCTION: STBC 0x00409bb0 _$E500
// FUNCTION: STBC 0x00409bc0 _$E176
// FUNCTION: STBC 0x00409bd0 _$E175
// FUNCTION: STBC 0x00409c20 _$E277
// FUNCTION: STBC 0x00409c30 _$E276
// FUNCTION: STBC 0x00409c70 _$E505
// FUNCTION: STBC 0x00409c80 _$E504
// FUNCTION: STBC 0x00409c90 _$E510
// FUNCTION: STBC 0x00409ca0 _$E509
// FUNCTION: STBC 0x00409cb0 _$E514
// FUNCTION: STBC 0x00409cc0 _$E513

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00407ec0 _$E349
// FUNCTION: STBC 0x00407ed0 _$E346
// FUNCTION: STBC 0x00407ee0 _$E348
// FUNCTION: STBC 0x00407ef0 _$E347
// FUNCTION: STBC 0x00407f00 _$E355
// FUNCTION: STBC 0x00407f10 _$E352
// FUNCTION: STBC 0x00407f20 _$E354
// FUNCTION: STBC 0x00407f30 _$E353

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00408020 _$E528
// FUNCTION: STBC 0x00408030 _$E524
// FUNCTION: STBC 0x00408040 _$E527
// FUNCTION: STBC 0x00408050 _$E525

// The standard streams' initialisers and exit-time destructors (<iostream>).

// DATA: STBC 0x0097e328
TGEventHandlerTable Mission::classHandlers;

/*
================
Mission::Mission

The groups are Python instances the mission owns.
================
*/
// FUNCTION: STBC 0x00408070
Mission::Mission( char *script ) : ScriptObject( script, ET_FIRST_MISSION_SCRIPT_EVENT ), precreatedShips( 2 ) {
	friendlyGroup = ( new ObjectGroup )->GetPythonInstance();
	PyObject_SetAttrString( friendlyGroup, "thisown", PyInt_FromLong( 1 ) );
	enemyGroup = ( new ObjectGroup )->GetPythonInstance();
	PyObject_SetAttrString( enemyGroup, "thisown", PyInt_FromLong( 1 ) );
	neutralGroup = ( new ObjectGroup )->GetPythonInstance();
	// BUG: marks the enemy group a second time, not the neutral group
	PyObject_SetAttrString( enemyGroup, "thisown", PyInt_FromLong( 1 ) );
	tractorGroup = ( new ObjectGroup )->GetPythonInstance();
	PyObject_SetAttrString( tractorGroup, "thisown", PyInt_FromLong( 1 ) );
	ReticleManagerWindow::GetReticleManagerWindow()->UpdateVisibility();
}

/*
================
Mission::GetObjType
================
*/
// FUNCTION: STBC 0x00408230
int Mission::GetObjType( void ) {
	return CT_MISSION;
}

/*
================
Mission::IsTypeOf
================
*/
// FUNCTION: STBC 0x00408240
bool Mission::IsTypeOf( int type ) {
	if ( type == CT_MISSION ) {
		return true;
	}
	return ScriptObject::IsTypeOf( type );
}

/*
================
Mission::GetClassName
================
*/
// FUNCTION: STBC 0x00408290
char *Mission::GetClassName( void ) {
	return "Mission";
}

/*
================
Mission::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x004082a0
char *Mission::GetSwigTypeName( void ) {
	return "_p_Mission";
}

/*
================
Mission::GetPythonClassName
================
*/
// FUNCTION: STBC 0x004082b0
char *Mission::GetPythonClassName( void ) {
	return "MissionPtr";
}

/*
================
Mission::GetClassHandlers
================
*/
// FUNCTION: STBC 0x004082c0
TGEventHandlerTable *Mission::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
Mission::~Mission

Gives up the groups; the precreated ships list frees its blocks.
================
*/
Mission::~Mission( void ) {
	Py_DECREF( friendlyGroup );
	Py_DECREF( enemyGroup );
	Py_DECREF( neutralGroup );
	Py_DECREF( tractorGroup );
}

/*
================
Mission::AddPrecreatedShip

Lists the ship's name once for each copy asked for.
================
*/
// FUNCTION: STBC 0x00408410
bool Mission::AddPrecreatedShip( char *name, int count ) {
	if ( name == NULL ) {
		return false;
	}
	while ( --count >= 0 ) {
		precreatedShips.AddTail( new PrecreatedShip( name ) );
	}
	return true;
}

/*
================
Mission::GetPrecreatedShip

Takes the first listed entry of the name that has a ship out of the list
and returns the ship.
================
*/
// FUNCTION: STBC 0x004085b0
ShipClass *Mission::GetPrecreatedShip( char *name ) {
	if ( name != NULL ) {
		NiTListIterator pos = precreatedShips.GetHeadPos();
		while ( pos != NULL ) {
			NiTListIterator entryPos = pos;
			PrecreatedShip *entry = precreatedShips.GetNext( pos );
			if ( strcmp( name, entry->name ) == 0 ) {
				TGObject *object = TGObject::GetTGObjectPtr( entry->id );
				if ( object != NULL ) {
					precreatedShips.RemovePos( entryPos );
					if ( entry != NULL ) {
						delete entry->name;
						delete entry;
					}
					if ( object->IsTypeOf( CT_SHIP ) ) {
						return static_cast<ShipClass *>( object );
					}
				}
			}
		}
	}
	return NULL;
}

/*
================
Mission::RegisterHandlerNames

Files the names of the mission's four handlers.
================
*/
// FUNCTION: STBC 0x00408720
void Mission::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Mission::PlayerDied, "Mission::PlayerDied" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Mission::PlayerChanged, "Mission::PlayerChanged" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Mission::PlayerEnteredSet, "Mission::PlayerEnteredSet" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Mission::PlayerExitedSet, "Mission::PlayerExitedSet" );
}

/*
================
Mission::RegisterHandlers

The class adds no handlers of its own.
================
*/
// FUNCTION: STBC 0x00408780
void Mission::RegisterHandlers( void ) {
}

/*
================
Mission::Initialize

Creates the precreated ships and runs the script's Initialize. In a
single-player game the bridge's view screen shows the player's camera
unless it already shows one. The handlers follow the player's ship, the
game hears that the mission has loaded, and the player's ship is
adjusted to the difficulty. A movie frame is played between the steps
that take long.
================
*/
// FUNCTION: STBC 0x00408790
void Mission::Initialize( TGEvent *event ) {
	CreatePrecreatedShips();
	g_kMovieManager.PlayForcedMovieFrame();
	ScriptObject::Initialize( event );
	g_kMovieManager.PlayForcedMovieFrame();

	Game *game = Game::GetCurrentGame();
	if ( !g_kUtopiaModule.IsMultiplayer() ) {
		BridgeSet *bridgeSet = BridgeSet::Cast( g_kSetManager.GetSet( "bridge" ) );
		if ( bridgeSet != NULL ) {
			ViewScreenObject *viewScreen = bridgeSet->GetViewScreen();
			if ( viewScreen != NULL && viewScreen->GetRemoteCam() == NULL ) {
				viewScreen->SetRemoteCam( game->GetPlayerCamera() );
				viewScreen->SetIsOn( true );
			}
		}
	}
	if ( game != NULL ) {
		AddPlayerDiedHandler();
		AddPlayerSetHandlers();
		g_kEventManager.AddBroadcastMethodHandler( ET_SET_PLAYER, this, "Mission::PlayerChanged", game );
		game->MissionLoaded();
	}
	g_kMovieManager.PlayForcedMovieFrame();
	if ( event != NULL ) {
		CallNextHandler( event );
	}
	g_kLODModelManager.Purge();

	ShipClass *player = Game::GetCurrentPlayer();
	g_kMovieManager.PlayForcedMovieFrame();
	if ( player != NULL && !g_kUtopiaModule.IsMultiplayer() ) {
		PyObject *ship = player->GetPythonInstance();
		PyObject *hardpointFileName = Py_BuildValue( "s", Game::GetPlayerHardpointFileName() );
		// BUG: the format asks for a C string, but the Python string object is passed
		PyEmbed::CallFunction( "loadspacehelper", "AdjustShipForDifficulty", NULL, NULL, "Os", ship, hardpointFileName );
		Py_DECREF( ship );
		Py_DECREF( hardpointFileName );
	}
	g_kMovieManager.PlayForcedMovieFrame();
}

/*
================
Mission::Terminate

Ends the mission: deletes every set but the bridge, the warp set and the
player's set (the bridge stays the rendered set, its view screen off),
then the mission's ships, lens flares, images and timers, what the
sensors identified, and resets the difficulty multipliers.
================
*/
// FUNCTION: STBC 0x00408930
void Mission::Terminate( TGEvent *event ) {
	ScriptObject::Terminate( event );

	BridgeSet *bridge = (BridgeSet *)g_kSetManager.GetSet( "bridge" );
	if ( bridge != NULL ) {
		ViewScreenObject *viewScreen = bridge->GetViewScreen();
		viewScreen->SetRemoteCam( NULL );
		viewScreen->SetIsOn( false );
	}
	g_kSetManager.RemoveSet( "bridge" );

	SetClass *warpSet = g_kSetManager.GetSet( "warp" );
	SetClass *playerSet = NULL;
	g_kSetManager.RemoveSet( "warp" );

	ShipClass *player = Game::GetCurrentPlayer();
	if ( player != NULL ) {
		playerSet = player->GetContainingSet();
		if ( playerSet != NULL && playerSet != warpSet ) {
			g_kSetManager.RemoveSet( playerSet->GetName() );
		} else {
			playerSet = NULL;
		}
	}

	g_kSetManager.DeleteAllSets();
	g_kSetManager.ClearRenderedSet();

	if ( bridge != NULL ) {
		g_kSetManager.AddSet( bridge, "bridge" );
		g_kSetManager.MakeRenderedSet( bridge );
	}
	if ( warpSet != NULL ) {
		g_kSetManager.AddSet( warpSet, "warp" );
	}
	if ( playerSet != NULL ) {
		g_kSetManager.AddSet( playerSet, playerSet->GetName() );
	}

	DeletePrecreatedShips();
	LensFlare::DeleteAll();
	g_kImageManager.PurgeImages();
	PyEmbed::CallFunction( "MissionLib", "DeleteAllMissionTimers", NULL, NULL, NULL, NULL );
	SensorSubsystem::GetSensorData().ClearIdentified();
	Game::ResetDifficultyMultipliers();
}

/*
================
Mission::CreatePrecreatedShips

Has the loadspacehelper script create each listed ship that has none yet,
and records its ID.
================
*/
// FUNCTION: STBC 0x00408ae0
bool Mission::CreatePrecreatedShips( void ) {
	NiTListIterator pos = precreatedShips.GetHeadPos();
	while ( pos != NULL ) {
		PrecreatedShip *entry = precreatedShips.GetNext( pos );
		if ( entry->id == 0 ) {
			PyObject *ship = NULL;
			Py_INCREF( Py_None );
			int result = PyEmbed::CallFunction( "loadspacehelper", "CreateShip", "O", &ship, "sOssii", entry->name, Py_None, 0, 0, 0, 0 );
			Py_DECREF( Py_None );
			if ( result == -1 ) {
				PyErr_Print();
			} else {
				if ( ship == NULL ) {
					continue;
				}
				if ( ship != Py_None ) {
					ShipClass *object = NULL;
					PyEmbed::GetTypedObjectPointer( ship, (void **)&object, "ShipClass" );
					if ( object != NULL ) {
						entry->id = object->GetObjID();
					}
				}
			}
			Py_XDECREF( ship );
		}
	}
	return true;
}

/*
================
Mission::DeletePrecreatedShips

Takes every listed ship out of the list, and has the ones that were made
deleted.
================
*/
// FUNCTION: STBC 0x00408c00
void Mission::DeletePrecreatedShips( void ) {
	while ( !precreatedShips.IsEmpty() ) {
		TGEvent *event = NULL;
		PrecreatedShip *entry = precreatedShips.RemoveHead();
		TGObject *object = TGObject::GetTGObjectPtr( entry->id );
		if ( object != NULL && object->IsTypeOf( CT_SHIP ) ) {
			event = new TGEvent;
			event->SetEventType( ET_DELETE_OBJECT_PUBLIC );
			event->SetDestination( static_cast<ShipClass *>( object ) );
			g_kEventManager.AddEvent( event );
		}
		if ( entry != NULL ) {
			delete entry->name;
			delete entry;
		}
	}
}

/*
================
Mission::GetNextEventType

A new event type of the current episode's mission; 0 without one.
================
*/
// FUNCTION: STBC 0x00408cd0
int Mission::GetNextEventType( void ) {
	Game *game = Game::GetCurrentGame();
	if ( game != NULL ) {
		Episode *episode = game->GetCurrentEpisode();
		if ( episode != NULL ) {
			Mission *mission = episode->GetCurrentMission();
			if ( mission != NULL ) {
				return mission->GetInstanceNextEventType();
			}
		}
	}
	return 0;
}

/*
================
Mission::Serialize

The groups, then the precreated ships with the ones already made.
================
*/
// FUNCTION: STBC 0x00408d00
bool Mission::Serialize( TGStream *stream ) {
	if ( !ScriptObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteBool( friendlyGroup != NULL );
	if ( friendlyGroup != NULL && !PyEmbed::SerializePython( friendlyGroup, stream, 0 ) ) {
		return false;
	}
	stream->WriteBool( enemyGroup != NULL );
	if ( enemyGroup != NULL && !PyEmbed::SerializePython( enemyGroup, stream, 0 ) ) {
		return false;
	}
	stream->WriteBool( neutralGroup != NULL );
	if ( neutralGroup != NULL && !PyEmbed::SerializePython( neutralGroup, stream, 0 ) ) {
		return false;
	}
	stream->WriteBool( tractorGroup != NULL );
	if ( tractorGroup != NULL && !PyEmbed::SerializePython( tractorGroup, stream, 0 ) ) {
		return false;
	}
	stream->WriteInt( precreatedShips.GetSize() );
	NiTListIterator pos = precreatedShips.GetHeadPos();
	while ( pos != NULL ) {
		PrecreatedShip *entry = precreatedShips.GetNext( pos );
		stream->WriteAllocatedString( entry->name );
		stream->WriteID( entry->id );
		if ( entry->id != 0 ) {
			TGObject *ship = TGObject::GetTGObjectPtr( entry->id );
			if ( ship != NULL ) {
				stream->WriteBool( true );
				ship->Serialize( stream );
			} else {
				stream->WriteBool( false );
			}
		}
	}
	return true;
}

/*
================
Mission::UnSerialize

Loads the mission's Python groups (friendly, enemy, neutral and tractor)
and the precreated ships, as Serialize saved them.
================
*/
// FUNCTION: STBC 0x00408e40
bool Mission::UnSerialize( TGStream *stream ) {
	if ( !ScriptObject::UnSerialize( stream ) ) {
		return false;
	}
	friendlyGroup = NULL;
	if ( stream->ReadBool() == true ) {
		friendlyGroup = PyEmbed::UnserializePython( stream, 0 );
		if ( friendlyGroup == NULL ) {
			return false;
		}
	}
	enemyGroup = NULL;
	if ( stream->ReadBool() == true ) {
		enemyGroup = PyEmbed::UnserializePython( stream, 0 );
		if ( enemyGroup == NULL ) {
			return false;
		}
	}
	neutralGroup = NULL;
	if ( stream->ReadBool() == true ) {
		neutralGroup = PyEmbed::UnserializePython( stream, 0 );
		if ( neutralGroup == NULL ) {
			return false;
		}
	}
	tractorGroup = NULL;
	if ( stream->ReadBool() == true ) {
		tractorGroup = PyEmbed::UnserializePython( stream, 0 );
		if ( tractorGroup == NULL ) {
			return false;
		}
	}
	for ( int i = stream->ReadInt() - 1; i >= 0; i-- ) {
		PrecreatedShip *entry = new PrecreatedShip;
		entry->name = stream->ReadAllocatedString( -1 );
		entry->id = stream->ReadID();
		precreatedShips.AddTail( entry );
		if ( stream->ReadBool() ) {
			TGObject *ship = TGObject::LoadObject( stream, 0 );
			if ( ship == NULL || !ship->IsTypeOf( CT_SHIP ) ) {
				return false;
			}
		}
	}
	return true;
}

/*
================
Mission::FixUpPointers

After a load: the script object's fix-up.
================
*/
// FUNCTION: STBC 0x00409060
bool Mission::FixUpPointers( void ) {
	return ScriptObject::FixUpPointers() ? true : false;
}

/*
================
Mission::PostFixUp
================
*/
// FUNCTION: STBC 0x00409070
void Mission::PostFixUp( void ) {
	ScriptObject::PostFixUp();
}

/*
================
Mission::AddPlayerSetHandlers

Has the player's ship's set changes reach PlayerEnteredSet and
PlayerExitedSet (invented name).
================
*/
// FUNCTION: STBC 0x00409080
void Mission::AddPlayerSetHandlers( void ) {
	Game *game = Game::GetCurrentGame();
	if ( game != NULL ) {
		ShipClass *player = game->GetPlayer();
		if ( player != NULL ) {
			g_kEventManager.AddBroadcastMethodHandler( ET_ENTERED_SET, this, "Mission::PlayerEnteredSet", player );
			g_kEventManager.AddBroadcastMethodHandler( ET_EXITED_SET, this, "Mission::PlayerExitedSet", player );
		}
	}
}

/*
================
Mission::PlayerEnteredSet

The sound region named like the set the event's destination entered is filtered
with FT_MUFFLE while the set being drawn is the bridge and FT_NONE otherwise.
================
*/
// FUNCTION: STBC 0x004090d0
void Mission::PlayerEnteredSet( TGEvent *event ) {
	ObjectClass *object = ObjectClass::Cast( event->GetDestination() );
	if ( object != NULL ) {
		char *setName = object->GetContainingSet()->GetName();
		TGSoundRegion *region = TGSoundRegion::GetRegion( setName );
		if ( region != NULL ) {
			SetClass *rendered = g_kSetManager.GetRenderedSet();
			if ( rendered != NULL && strcmp( rendered->GetName(), "bridge" ) == 0 ) {
				region->SetFilter( FT_MUFFLE );
			} else {
				region->SetFilter( FT_NONE );
			}
		}
	}
	CallNextHandler( event );
}

/*
================
Mission::PlayerExitedSet

The sound region of the set named by the event is muted (FT_MUTE) unless it
is the set being drawn.
================
*/
// FUNCTION: STBC 0x00409170
void Mission::PlayerExitedSet( TGEvent *event ) {
	char *setName = ( (TGStringEvent *)event )->GetCString();
	SetClass *rendered = g_kSetManager.GetRenderedSet();
	if ( rendered == NULL || strcmp( rendered->GetName(), setName ) != 0 ) {
		TGSoundRegion *region = TGSoundRegion::GetRegion( setName );
		if ( region != NULL ) {
			region->SetFilter( FT_MUTE );
		}
	}
	delete [] setName;
	CallNextHandler( event );
}

/*
================
Mission::AddPlayerDiedHandler

Has the player's ship's explosion reach PlayerDied; a single-player
game only (invented name).
================
*/
// FUNCTION: STBC 0x004091f0
void Mission::AddPlayerDiedHandler( void ) {
	if ( !g_kUtopiaModule.IsMultiplayer() && Game::GetCurrentGame() != NULL && Game::GetCurrentGame()->GetPlayer() != NULL ) {
		g_kEventManager.AddBroadcastMethodHandler( ET_OBJECT_EXPLODING, this, "Mission::PlayerDied", Game::GetCurrentGame()->GetPlayer() );
	}
}

/*
================
Mission::PlayerDied

When it is the player's ship that exploded, the camera drops to watch
it and the bridge sounds are filtered.
================
*/
// FUNCTION: STBC 0x00409230
void Mission::PlayerDied( TGEvent *event ) {
	if ( Game::GetCurrentGame() != NULL && Game::GetCurrentGame()->GetPlayer() == event->GetDestination() ) {
		WatchPlayerDie();
		FilterBridgeSounds();
	}
	CallNextHandler( event );
}

/*
================
Mission::PlayerChanged

The handlers follow the new player's ship.
================
*/
// FUNCTION: STBC 0x00409270
void Mission::PlayerChanged( TGEvent *event ) {
	AddPlayerDiedHandler();
	AddPlayerSetHandlers();
	CallNextHandler( event );
}

/*
================
Mission::WatchPlayerDie

Takes the cinematic window's view of the player's ship, with the camera
script's DropAndWatch, and hides the subtitle window (invented name).
================
*/
// FUNCTION: STBC 0x00409290
void Mission::WatchPlayerDie( void ) {
	TopWindow *topWindow = TopWindow::GetTopWindow();
	MainWindow *focus = (MainWindow *)topWindow->GetFocus();
	CinematicWindow *cinematicWindow = (CinematicWindow *)topWindow->FindMainWindow( MWT_CINEMATIC );
	cinematicWindow->SetInteractive( false );
	if ( focus != cinematicWindow ) {
		topWindow->ToggleCinematicWindow();
	}
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player != NULL ) {
		PyEmbed::CallFunction( "Camera", "DropAndWatch", "", NULL, "(s)", player->GetName() );
		PyErr_Print();
	}
	MainWindow *subtitleWindow = topWindow->FindMainWindow( MWT_SUBTITLE );
	if ( subtitleWindow != NULL ) {
		subtitleWindow->SetNotVisible( true );
	}
}

/*
================
Mission::FilterBridgeSounds

Mutes the bridge's sound region (FT_MUTE; invented name).
================
*/
// FUNCTION: STBC 0x00409320
void Mission::FilterBridgeSounds( void ) {
	TGSoundRegion *region = TGSoundRegion::GetRegion( "bridge" );
	if ( region != NULL ) {
		region->SetFilter( FT_MUTE );
	}
}

/*
================
Mission.GetFriendlyGroup

The Python method: the mission's ObjectGroup of the player's friends, with a new
reference; NULL when the argument is not a Mission.
================
*/
// FUNCTION: STBC 0x00409340
PyObject *Mission_GetFriendlyGroup( PyObject *self, PyObject *args ) {
	PyObject *result = NULL;

	PyObject *instance = PyTuple_GetItem( args, 0 );
	if ( instance != NULL ) {
		Mission *mission = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&mission, "Mission" );
		if ( mission != NULL ) {
			result = mission->GetFriendlyGroup();
			Py_XINCREF( result );
		}
	}
	return result;
}

/*
================
Mission.GetEnemyGroup

The Python method: the mission's ObjectGroup of the player's enemies, with a new
reference; NULL when the argument is not a Mission.
================
*/
// FUNCTION: STBC 0x00409390
PyObject *Mission_GetEnemyGroup( PyObject *self, PyObject *args ) {
	PyObject *result = NULL;

	PyObject *instance = PyTuple_GetItem( args, 0 );
	if ( instance != NULL ) {
		Mission *mission = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&mission, "Mission" );
		if ( mission != NULL ) {
			result = mission->GetEnemyGroup();
			Py_XINCREF( result );
		}
	}
	return result;
}

/*
================
Mission.GetNeutralGroup

The Python method: the mission's ObjectGroup of the neutral objects, with a new
reference; NULL when the argument is not a Mission.
================
*/
// FUNCTION: STBC 0x004093e0
PyObject *Mission_GetNeutralGroup( PyObject *self, PyObject *args ) {
	PyObject *result = NULL;

	PyObject *instance = PyTuple_GetItem( args, 0 );
	if ( instance != NULL ) {
		Mission *mission = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&mission, "Mission" );
		if ( mission != NULL ) {
			result = mission->GetNeutralGroup();
			Py_XINCREF( result );
		}
	}
	return result;
}

/*
================
Mission.GetTractorGroup

The Python method: the mission's ObjectGroup of the ships the tractor beams hold, with a new
reference; NULL when the argument is not a Mission.
================
*/
// FUNCTION: STBC 0x00409430
PyObject *Mission_GetTractorGroup( PyObject *self, PyObject *args ) {
	PyObject *result = NULL;

	PyObject *instance = PyTuple_GetItem( args, 0 );
	if ( instance != NULL ) {
		Mission *mission = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&mission, "Mission" );
		if ( mission != NULL ) {
			result = mission->GetTractorGroup();
			Py_XINCREF( result );
		}
	}
	return result;
}
