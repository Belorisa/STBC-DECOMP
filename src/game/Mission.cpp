/*
===============================================================================

	Mission.cpp

===============================================================================
*/

#include <iostream>
#include "Mission.h"
#include "Episode.h"
#include "Game.h"
#include "NiMain.h"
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
#include "NiDynamicEffect.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "NiBinaryVoxelData.h"
#include "NiBinaryVoxelExtraData.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00409c40 _$E553
// FUNCTION: STBC 0x00409c60 _$E552

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00407e80 _$E533
// FUNCTION: STBC 0x00407e90 _$E532
// FUNCTION: STBC 0x00407ea0 _$E537
// FUNCTION: STBC 0x00407eb0 _$E536

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00407f40 _$E87
// FUNCTION: STBC 0x00407f50 _$E86
// FUNCTION: STBC 0x00407f60 _$E91
// FUNCTION: STBC 0x00407f70 _$E90
// FUNCTION: STBC 0x00407f80 _$E95
// FUNCTION: STBC 0x00407f90 _$E94
// FUNCTION: STBC 0x00407fa0 _$E99
// FUNCTION: STBC 0x00407fb0 _$E98
// FUNCTION: STBC 0x00407fc0 _$E103
// FUNCTION: STBC 0x00407fd0 _$E102
// FUNCTION: STBC 0x00407fe0 _$E107
// FUNCTION: STBC 0x00407ff0 _$E106
// FUNCTION: STBC 0x00408000 _$E129
// FUNCTION: STBC 0x00408010 _$E128
// FUNCTION: STBC 0x004083f0 _$E136
// FUNCTION: STBC 0x00408400 _$E135
// FUNCTION: STBC 0x00408910 _$E149
// FUNCTION: STBC 0x00408920 _$E148
// FUNCTION: STBC 0x00408be0 _$E154
// FUNCTION: STBC 0x00408bf0 _$E153
// FUNCTION: STBC 0x00409480 _$E161
// FUNCTION: STBC 0x00409490 _$E160
// FUNCTION: STBC 0x004094a0 _$E165
// FUNCTION: STBC 0x004094b0 _$E164
// FUNCTION: STBC 0x004094c0 _$E169
// FUNCTION: STBC 0x004094d0 _$E168
// FUNCTION: STBC 0x004094e0 _$E176
// FUNCTION: STBC 0x004094f0 _$E175
// FUNCTION: STBC 0x00409500 _$E186
// FUNCTION: STBC 0x00409510 _$E185
// FUNCTION: STBC 0x00409520 _$E190
// FUNCTION: STBC 0x00409530 _$E189
// FUNCTION: STBC 0x00409540 _$E195
// FUNCTION: STBC 0x00409550 _$E194
// FUNCTION: STBC 0x00409560 _$E207
// FUNCTION: STBC 0x00409570 _$E206
// FUNCTION: STBC 0x00409580 _$E211
// FUNCTION: STBC 0x00409590 _$E210
// FUNCTION: STBC 0x004095a0 _$E215
// FUNCTION: STBC 0x004095b0 _$E214
// FUNCTION: STBC 0x004095c0 _$E222
// FUNCTION: STBC 0x004095d0 _$E221
// FUNCTION: STBC 0x004095e0 _$E226
// FUNCTION: STBC 0x004095f0 _$E225
// FUNCTION: STBC 0x00409600 _$E232
// FUNCTION: STBC 0x00409610 _$E231
// FUNCTION: STBC 0x00409620 _$E236
// FUNCTION: STBC 0x00409630 _$E235
// FUNCTION: STBC 0x00409640 _$E240
// FUNCTION: STBC 0x00409650 _$E239
// FUNCTION: STBC 0x00409660 _$E244
// FUNCTION: STBC 0x00409670 _$E243
// FUNCTION: STBC 0x00409680 _$E248
// FUNCTION: STBC 0x00409690 _$E247
// FUNCTION: STBC 0x004096a0 _$E252
// FUNCTION: STBC 0x004096b0 _$E251
// FUNCTION: STBC 0x004096c0 _$E256
// FUNCTION: STBC 0x004096d0 _$E255
// FUNCTION: STBC 0x004096e0 _$E260
// FUNCTION: STBC 0x004096f0 _$E259
// FUNCTION: STBC 0x00409700 _$E264
// FUNCTION: STBC 0x00409710 _$E263
// FUNCTION: STBC 0x00409720 _$E268
// FUNCTION: STBC 0x00409730 _$E267
// FUNCTION: STBC 0x00409740 _$E272
// FUNCTION: STBC 0x00409750 _$E271
// FUNCTION: STBC 0x00409760 _$E277
// FUNCTION: STBC 0x00409770 _$E276
// FUNCTION: STBC 0x00409780 _$E281
// FUNCTION: STBC 0x00409790 _$E280
// FUNCTION: STBC 0x004097a0 _$E286
// FUNCTION: STBC 0x004097b0 _$E285
// FUNCTION: STBC 0x004097c0 _$E290
// FUNCTION: STBC 0x004097d0 _$E289
// FUNCTION: STBC 0x004097e0 _$E294
// FUNCTION: STBC 0x004097f0 _$E293
// FUNCTION: STBC 0x00409800 _$E298
// FUNCTION: STBC 0x00409810 _$E297
// FUNCTION: STBC 0x00409820 _$E302
// FUNCTION: STBC 0x00409830 _$E301
// FUNCTION: STBC 0x00409840 _$E307
// FUNCTION: STBC 0x00409850 _$E306
// FUNCTION: STBC 0x00409860 _$E311
// FUNCTION: STBC 0x00409870 _$E310
// FUNCTION: STBC 0x00409880 _$E315
// FUNCTION: STBC 0x00409890 _$E314
// FUNCTION: STBC 0x004098a0 _$E319
// FUNCTION: STBC 0x004098b0 _$E318
// FUNCTION: STBC 0x004098c0 _$E325
// FUNCTION: STBC 0x004098d0 _$E324
// FUNCTION: STBC 0x004098e0 _$E330
// FUNCTION: STBC 0x004098f0 _$E329
// FUNCTION: STBC 0x00409900 _$E335
// FUNCTION: STBC 0x00409910 _$E334
// FUNCTION: STBC 0x00409920 _$E339
// FUNCTION: STBC 0x00409930 _$E338
// FUNCTION: STBC 0x00409940 _$E344
// FUNCTION: STBC 0x00409950 _$E343
// FUNCTION: STBC 0x00409960 _$E348
// FUNCTION: STBC 0x00409970 _$E347
// FUNCTION: STBC 0x00409980 _$E352
// FUNCTION: STBC 0x00409990 _$E351
// FUNCTION: STBC 0x004099a0 _$E357
// FUNCTION: STBC 0x004099b0 _$E356
// FUNCTION: STBC 0x004099c0 _$E361
// FUNCTION: STBC 0x004099d0 _$E360
// FUNCTION: STBC 0x004099e0 _$E366
// FUNCTION: STBC 0x004099f0 _$E365
// FUNCTION: STBC 0x00409a00 _$E370
// FUNCTION: STBC 0x00409a10 _$E369
// FUNCTION: STBC 0x00409a20 _$E374
// FUNCTION: STBC 0x00409a30 _$E373
// FUNCTION: STBC 0x00409a40 _$E379
// FUNCTION: STBC 0x00409a50 _$E378
// FUNCTION: STBC 0x00409a60 _$E384
// FUNCTION: STBC 0x00409a70 _$E383
// FUNCTION: STBC 0x00409a80 _$E388
// FUNCTION: STBC 0x00409a90 _$E387
// FUNCTION: STBC 0x00409aa0 _$E392
// FUNCTION: STBC 0x00409ab0 _$E391
// FUNCTION: STBC 0x00409ac0 _$E396
// FUNCTION: STBC 0x00409ad0 _$E395
// FUNCTION: STBC 0x00409ae0 _$E400
// FUNCTION: STBC 0x00409af0 _$E399
// FUNCTION: STBC 0x00409b00 _$E404
// FUNCTION: STBC 0x00409b10 _$E403
// FUNCTION: STBC 0x00409b20 _$E408
// FUNCTION: STBC 0x00409b30 _$E407
// FUNCTION: STBC 0x00409b40 _$E412
// FUNCTION: STBC 0x00409b50 _$E411
// FUNCTION: STBC 0x00409b60 _$E416
// FUNCTION: STBC 0x00409b70 _$E415
// FUNCTION: STBC 0x00409b80 _$E421
// FUNCTION: STBC 0x00409b90 _$E420
// FUNCTION: STBC 0x00409ba0 _$E425
// FUNCTION: STBC 0x00409bb0 _$E424
// FUNCTION: STBC 0x00409bc0 _$E430
// FUNCTION: STBC 0x00409bd0 _$E429
// FUNCTION: STBC 0x00409c20 _$E435
// FUNCTION: STBC 0x00409c30 _$E434
// FUNCTION: STBC 0x00409c70 _$E520
// FUNCTION: STBC 0x00409c80 _$E519
// FUNCTION: STBC 0x00409c90 _$E525
// FUNCTION: STBC 0x00409ca0 _$E524
// FUNCTION: STBC 0x00409cb0 _$E529
// FUNCTION: STBC 0x00409cc0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00407ec0 _$E32
// FUNCTION: STBC 0x00407ed0 _$E29
// FUNCTION: STBC 0x00407ee0 _$E31
// FUNCTION: STBC 0x00407ef0 _$E30
// FUNCTION: STBC 0x00407f00 _$E38
// FUNCTION: STBC 0x00407f10 _$E35
// FUNCTION: STBC 0x00407f20 _$E37
// FUNCTION: STBC 0x00407f30 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00408020 _$E543
// FUNCTION: STBC 0x00408030 _$E539
// FUNCTION: STBC 0x00408040 _$E542
// FUNCTION: STBC 0x00408050 _$E540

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
			TGObject *ship = TGObject::UnSerializeObject( stream, 0 );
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
	CinematicWindow *cinematicWindow = CinematicWindow::Cast( topWindow->FindMainWindow( MWT_CINEMATIC ) );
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
