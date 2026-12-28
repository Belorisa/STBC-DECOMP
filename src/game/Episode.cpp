/*
===============================================================================

	Episode.cpp

===============================================================================
*/

#include <iostream>
#include <stdio.h>
#include <string.h>

#include "Episode.h"
#include "NiMain.h"
#include "CharacterClass.h"
#include "Game.h"
#include "Mission.h"
#include "TGMovieManager.h"
#include "UtopiaModule.h"
#include "TGBufferStream.h"
#include "TGNetwork.h"
#include "TGMessage.h"
#include "MultiplayerGame.h"
#include "PyEmbed.h"
#include "STButton.h"
#include "STMenu.h"
#include "SetManager.h"
#include "STMissionLog.h"
#include "STTopLevelMenu.h"
#include "TacticalControlWindow.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGLocalizationDatabase.h"
#include "TGLocalizationManager.h"
#include "TGString.h"
#include "TGStream.h"
#include "TGStringEvent.h"
#include "TopWindow.h"
#include "UtopiaApp.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00405640 _$E545
// FUNCTION: STBC 0x00405660 _$E544

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00403fd0 _$E32
// FUNCTION: STBC 0x00403fe0 _$E29
// FUNCTION: STBC 0x00403ff0 _$E31
// FUNCTION: STBC 0x00404000 _$E30
// FUNCTION: STBC 0x00404010 _$E38
// FUNCTION: STBC 0x00404020 _$E35
// FUNCTION: STBC 0x00404030 _$E37
// FUNCTION: STBC 0x00404040 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004046f0 _$E80
// FUNCTION: STBC 0x00404700 _$E79
// FUNCTION: STBC 0x00404710 _$E84
// FUNCTION: STBC 0x00404720 _$E83
// FUNCTION: STBC 0x00404dc0 _$E88
// FUNCTION: STBC 0x00404dd0 _$E87
// FUNCTION: STBC 0x00404de0 _$E92
// FUNCTION: STBC 0x00404df0 _$E91
// FUNCTION: STBC 0x00404e00 _$E96
// FUNCTION: STBC 0x00404e10 _$E95
// FUNCTION: STBC 0x00404e20 _$E100
// FUNCTION: STBC 0x00404e30 _$E99
// FUNCTION: STBC 0x00404e40 _$E122
// FUNCTION: STBC 0x00404e50 _$E121
// FUNCTION: STBC 0x00404e60 _$E129
// FUNCTION: STBC 0x00404e70 _$E128
// FUNCTION: STBC 0x00404e80 _$E142
// FUNCTION: STBC 0x00404e90 _$E141
// FUNCTION: STBC 0x00404ea0 _$E147
// FUNCTION: STBC 0x00404eb0 _$E146
// FUNCTION: STBC 0x00404ec0 _$E154
// FUNCTION: STBC 0x00404ed0 _$E153
// FUNCTION: STBC 0x00404ee0 _$E158
// FUNCTION: STBC 0x00404ef0 _$E157
// FUNCTION: STBC 0x00404f00 _$E162
// FUNCTION: STBC 0x00404f10 _$E161
// FUNCTION: STBC 0x00404f20 _$E169
// FUNCTION: STBC 0x00404f30 _$E168
// FUNCTION: STBC 0x00404f40 _$E179
// FUNCTION: STBC 0x00404f50 _$E178
// FUNCTION: STBC 0x00404f60 _$E183
// FUNCTION: STBC 0x00404f70 _$E182
// FUNCTION: STBC 0x00404f80 _$E188
// FUNCTION: STBC 0x00404f90 _$E187
// FUNCTION: STBC 0x00404fa0 _$E200
// FUNCTION: STBC 0x00404fb0 _$E199
// FUNCTION: STBC 0x00404fc0 _$E204
// FUNCTION: STBC 0x00404fd0 _$E203
// FUNCTION: STBC 0x00404fe0 _$E208
// FUNCTION: STBC 0x00404ff0 _$E207
// FUNCTION: STBC 0x00405000 _$E215
// FUNCTION: STBC 0x00405010 _$E214
// FUNCTION: STBC 0x00405020 _$E219
// FUNCTION: STBC 0x00405030 _$E218
// FUNCTION: STBC 0x00405040 _$E225
// FUNCTION: STBC 0x00405050 _$E224
// FUNCTION: STBC 0x00405060 _$E229
// FUNCTION: STBC 0x00405070 _$E228
// FUNCTION: STBC 0x00405080 _$E233
// FUNCTION: STBC 0x00405090 _$E232
// FUNCTION: STBC 0x004050a0 _$E237
// FUNCTION: STBC 0x004050b0 _$E236
// FUNCTION: STBC 0x004050c0 _$E241
// FUNCTION: STBC 0x004050d0 _$E240
// FUNCTION: STBC 0x004050e0 _$E245
// FUNCTION: STBC 0x004050f0 _$E244
// FUNCTION: STBC 0x00405100 _$E249
// FUNCTION: STBC 0x00405110 _$E248
// FUNCTION: STBC 0x00405120 _$E253
// FUNCTION: STBC 0x00405130 _$E252
// FUNCTION: STBC 0x00405140 _$E257
// FUNCTION: STBC 0x00405150 _$E256
// FUNCTION: STBC 0x00405160 _$E261
// FUNCTION: STBC 0x00405170 _$E260
// FUNCTION: STBC 0x00405180 _$E265
// FUNCTION: STBC 0x00405190 _$E264
// FUNCTION: STBC 0x004051a0 _$E270
// FUNCTION: STBC 0x004051b0 _$E269
// FUNCTION: STBC 0x004051c0 _$E274
// FUNCTION: STBC 0x004051d0 _$E273
// FUNCTION: STBC 0x004051e0 _$E279
// FUNCTION: STBC 0x004051f0 _$E278
// FUNCTION: STBC 0x00405200 _$E283
// FUNCTION: STBC 0x00405210 _$E282
// FUNCTION: STBC 0x00405220 _$E287
// FUNCTION: STBC 0x00405230 _$E286
// FUNCTION: STBC 0x00405240 _$E291
// FUNCTION: STBC 0x00405250 _$E290
// FUNCTION: STBC 0x00405260 _$E295
// FUNCTION: STBC 0x00405270 _$E294
// FUNCTION: STBC 0x00405280 _$E300
// FUNCTION: STBC 0x00405290 _$E299
// FUNCTION: STBC 0x004052a0 _$E304
// FUNCTION: STBC 0x004052b0 _$E303
// FUNCTION: STBC 0x004052c0 _$E308
// FUNCTION: STBC 0x004052d0 _$E307
// FUNCTION: STBC 0x004052e0 _$E312
// FUNCTION: STBC 0x004052f0 _$E311
// FUNCTION: STBC 0x00405300 _$E318
// FUNCTION: STBC 0x00405310 _$E317
// FUNCTION: STBC 0x00405320 _$E323
// FUNCTION: STBC 0x00405330 _$E322
// FUNCTION: STBC 0x00405340 _$E328
// FUNCTION: STBC 0x00405350 _$E327
// FUNCTION: STBC 0x00405360 _$E332
// FUNCTION: STBC 0x00405370 _$E331
// FUNCTION: STBC 0x00405380 _$E337
// FUNCTION: STBC 0x00405390 _$E336
// FUNCTION: STBC 0x004053a0 _$E341
// FUNCTION: STBC 0x004053b0 _$E340
// FUNCTION: STBC 0x004053c0 _$E345
// FUNCTION: STBC 0x004053d0 _$E344
// FUNCTION: STBC 0x004053e0 _$E350
// FUNCTION: STBC 0x004053f0 _$E349
// FUNCTION: STBC 0x00405400 _$E354
// FUNCTION: STBC 0x00405410 _$E353
// FUNCTION: STBC 0x00405420 _$E359
// FUNCTION: STBC 0x00405430 _$E358
// FUNCTION: STBC 0x00405440 _$E363
// FUNCTION: STBC 0x00405450 _$E362
// FUNCTION: STBC 0x00405460 _$E367
// FUNCTION: STBC 0x00405470 _$E366
// FUNCTION: STBC 0x00405480 _$E372
// FUNCTION: STBC 0x00405490 _$E371
// FUNCTION: STBC 0x004054a0 _$E377
// FUNCTION: STBC 0x004054b0 _$E376
// FUNCTION: STBC 0x004054c0 _$E381
// FUNCTION: STBC 0x004054d0 _$E380
// FUNCTION: STBC 0x004054e0 _$E385
// FUNCTION: STBC 0x004054f0 _$E384
// FUNCTION: STBC 0x00405500 _$E389
// FUNCTION: STBC 0x00405510 _$E388
// FUNCTION: STBC 0x00405520 _$E393
// FUNCTION: STBC 0x00405530 _$E392
// FUNCTION: STBC 0x00405540 _$E397
// FUNCTION: STBC 0x00405550 _$E396
// FUNCTION: STBC 0x00405560 _$E401
// FUNCTION: STBC 0x00405570 _$E400
// FUNCTION: STBC 0x00405580 _$E405
// FUNCTION: STBC 0x00405590 _$E404
// FUNCTION: STBC 0x00405600 _$E409
// FUNCTION: STBC 0x00405610 _$E408
// FUNCTION: STBC 0x00405620 _$E414
// FUNCTION: STBC 0x00405630 _$E413
// FUNCTION: STBC 0x00405670 _$E418
// FUNCTION: STBC 0x00405680 _$E417
// FUNCTION: STBC 0x00405690 _$E423
// FUNCTION: STBC 0x004056a0 _$E422
// FUNCTION: STBC 0x004056b0 _$E428
// FUNCTION: STBC 0x004056c0 _$E427
// FUNCTION: STBC 0x004057c0 _$E522
// FUNCTION: STBC 0x004057d0 _$E521
// FUNCTION: STBC 0x004057e0 _$E527
// FUNCTION: STBC 0x004057f0 _$E526
// FUNCTION: STBC 0x00405800 _$E531
// FUNCTION: STBC 0x00405810 _$E530

// The standard streams' initialisers and exit-time destructors (<iostream>).

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00404050 _$E537
// FUNCTION: STBC 0x00404060 _$E533
// FUNCTION: STBC 0x00404070 _$E536
// FUNCTION: STBC 0x00404080 _$E534
// DATA: STBC 0x0097e060
TGEventHandlerTable Episode::classHandlers;

/*
================
Episode::Episode
================
*/
// FUNCTION: STBC 0x004040a0
Episode::Episode( char *script ) : ScriptObject( script, ET_FIRST_EPISODE_SCRIPT_EVENT ) {
	currentMission = NULL;
	missionLoadedEvent = NULL;
	toolTipPickTime = 0.0f;
}

/*
================
Episode::GetObjType
================
*/
// FUNCTION: STBC 0x00404100
int Episode::GetObjType( void ) {
	return CT_EPISODE;
}

/*
================
Episode::IsTypeOf
================
*/
// FUNCTION: STBC 0x00404110
bool Episode::IsTypeOf( int type ) {
	if ( type == CT_EPISODE ) {
		return true;
	}
	return ScriptObject::IsTypeOf( type );
}

/*
================
Episode::GetClassName
================
*/
// FUNCTION: STBC 0x00404160
char *Episode::GetClassName( void ) {
	return "Episode";
}

/*
================
Episode::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00404170
char *Episode::GetSwigTypeName( void ) {
	return "_p_Episode";
}

/*
================
Episode::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00404180
char *Episode::GetPythonClassName( void ) {
	return "EpisodePtr";
}

/*
================
Episode::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00404190
TGEventHandlerTable *Episode::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
Episode::OnIdle

Passes the idle time to the mission. Twice a second, with tool tips on,
picks the bridge characters under the middle of the view and gives the
one nearest the line of sight its tool tip; the script drops the tool
tips while that character's status box is hidden.
================
*/
// FUNCTION: STBC 0x004041e0
void Episode::OnIdle( void ) {
	ScriptObject::OnIdle();
	if ( currentMission == NULL ) {
		return;
	}
	currentMission->OnIdle();

	if ( !CharacterClass::AreToolTipsEnabled() ) {
		return;
	}
	if ( toolTipPickTime + 0.5f >= UtopiaApp::GetApp()->GetGameTime() ) {
		return;
	}
	toolTipPickTime = UtopiaApp::GetApp()->GetGameTime();

	SetClass *bridge = g_kSetManager.GetSet( "bridge" );
	if ( bridge == NULL ) {
		return;
	}

	float bestDot = -1.0f;
	bool statusShown = false;
	CharacterClass *nearest = NULL;
	bridge->StartPick( 0.5f, 0.5f, true );
	while ( true ) {
		ObjectClass *picked = bridge->GetPickedObject();
		if ( picked == NULL ) {
			break;
		}
		CharacterClass *character = CharacterClass::Cast( picked );
		if ( character == NULL ) {
			continue;
		}
		float dot = bridge->GetDotProductToObject( character );
		if ( dot > bestDot ) {
			bestDot = dot;
			nearest = character;
			TGPane *statusBox = character->GetStatusBox();
			if ( statusBox != NULL && statusBox->IsVisible() ) {
				statusShown = true;
			} else {
				statusShown = false;
			}
		}
	}

	if ( !statusShown ) {
		PyEmbed::CallFunction( "BridgeHandlers", "DropCharacterToolTips", NULL, NULL, NULL, NULL );
	}
	if ( nearest != NULL && STTopLevelMenu::GetOpenMenu() == NULL && TopWindow::GetTopWindow()->IsMouseInputAllowed() ) {
		nearest->ToolTip();
	}
}

/*
================
Episode::Terminate

Ends the mission and the episode's timers, then the episode.
================
*/
// FUNCTION: STBC 0x00404330
void Episode::Terminate( TGEvent *event ) {
	if ( currentMission != NULL ) {
		currentMission->Terminate( NULL );
		currentMission = NULL;
	}
	if ( STMissionLog::GetMissionLog() != NULL ) {
		STMissionLog::GetMissionLog()->ClearLines();
	}
	PyEmbed::CallFunction( "MissionLib", "DeleteAllEpisodeTimers", NULL, NULL, NULL, NULL );
	ScriptObject::Terminate( event );
}

/*
================
Episode::LoadMission

Starts the mission of the name, as Game::LoadEpisode starts an episode: a
mission of the same name that has loaded only has the event sent, a
different one is terminated with an ET_LOAD_MISSION event, whose handler
loads the named mission once the old one is gone, and one that has not
loaded yet is initialized, after which a client tells the host that it is
ready.
================
*/
// FUNCTION: STBC 0x00404390
void Episode::LoadMission( char *name, TGEvent *doneEvent ) {
	Mission *mission = currentMission;
	if ( mission != NULL ) {
		if ( mission->AreAssetsLoaded() == true ) {
			if ( strcmp( mission->GetScript(), name ) == 0 ) {
				if ( doneEvent != NULL ) {
					g_kEventManager.AddEvent( doneEvent );
				}
				return;
			}
			g_kMovieManager.PlayForcedMovieFrame();
			TGStringEvent *event = new TGStringEvent;
			event->SetDestination( this );
			event->SetEventType( ET_LOAD_MISSION );
			event->SetString( name );
			mission->Terminate( event );
			currentMission = NULL;
			missionLoadedEvent = doneEvent;
			if ( doneEvent != NULL ) {
				doneEvent->IncRefCount();
			}
			return;
		}
		g_kMovieManager.PlayForcedMovieFrame();
		mission->SetAssetsLoaded( true );
		mission->Initialize( missionLoadedEvent );
		g_kMovieManager.PlayForcedMovieFrame();
		if ( missionLoadedEvent != NULL ) {
			missionLoadedEvent->DecRefCount();
			missionLoadedEvent = NULL;
		}
		if ( g_kUtopiaModule.IsMultiplayer() && !g_kUtopiaModule.IsHost() ) {
			TGNetwork *network = g_kUtopiaModule.GetNetwork();
			if ( network != NULL ) {
				TGBufferStream stream;
				char buffer[MAX_MESSAGE_SIZE];
				stream.AttachBuffer( buffer, 0x100 );
				stream.WriteChar( CLIENT_READY_MESSAGE );
				stream.WriteBool( g_kUtopiaModule.IsModemConnection() );
				TGMessage *message = new TGMessage;
				message->SetData( buffer, stream.GetPos() );
				message->SetGuaranteed( true );
				network->SendTGMessage( network->GetHostID(), message, 0 );
			}
		}
		return;
	}

	g_kMovieManager.PlayForcedMovieFrame();
	mission = new Mission( name );
	if ( mission == NULL ) {
		return;
	}
	currentMission = mission;
	if ( missionLoadedEvent == NULL ) {
		missionLoadedEvent = doneEvent;
		if ( doneEvent != NULL ) {
			doneEvent->IncRefCount();
		}
	}
	g_kMovieManager.PlayForcedMovieFrame();
	mission->PreLoadAssets();
	TGStringEvent *event = new TGStringEvent;
	event->SetDestination( this );
	event->SetEventType( ET_LOAD_MISSION );
	event->SetString( name );
	Game::GetCurrentGame()->SetPreLoadDoneEvent( event );
	g_kMovieManager.PlayForcedMovieFrame();
}

/*
================
Episode::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00404730
void Episode::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Episode::LoadMissionHandler, "Episode::LoadMissionHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Episode::ReportGoalInfoHandler, "Episode::ReportGoalInfoHandler" );
}

/*
================
Episode::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00404760
void Episode::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_LOAD_MISSION, "Episode::LoadMissionHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_REPORT_GOAL_INFO, "Episode::ReportGoalInfoHandler" );
}

/*
================
Episode::AddPersistentModule

The mission keeps the module too.
================
*/
// FUNCTION: STBC 0x00404790
void Episode::AddPersistentModule( char *module ) {
	ScriptObject::AddPersistentModule( module );
	if ( currentMission != NULL ) {
		currentMission->AddPersistentModule( module );
	}
}

/*
================
Episode::LoadMissionHandler

Loads the mission the string event names.
================
*/
// FUNCTION: STBC 0x004047b0 ?LoadMissionHandler@Episode@@QAEXPAVTGEvent@@@Z
void Episode::LoadMissionHandler( TGEvent *event ) {
	char *name = static_cast<TGStringEvent *>( event )->GetCString();
	LoadMission( name, NULL );
	delete name;
}

/*
================
Episode::GetNextEventType

A new event type of the current game's episode; 0 without one.
================
*/
// FUNCTION: STBC 0x004047e0
int Episode::GetNextEventType( void ) {
	Game *game = Game::GetCurrentGame();
	if ( game != NULL ) {
		Episode *episode = game->GetCurrentEpisode();
		if ( episode != NULL ) {
			return episode->GetInstanceNextEventType();
		}
	}
	return 0;
}

/*
================
Episode::RegisterGoal

Adds a button for the goal to the Objectives menu of the Commander's
menu, if it has none yet. The button sends the goal report event, with
the name of the goal's audio, to the episode.
================
*/
// FUNCTION: STBC 0x00404800
void Episode::RegisterGoal( char *goal ) {
	if ( goal == NULL ) {
		return;
	}
	TGLocalizationDatabase *menuDatabase = g_kLocalizationManager.Load( "data/TGL/Bridge Menus.tgl", true );
	TacticalControlWindow *window = TacticalControlWindow::GetTacticalControlWindow();
	char *commanderName = menuDatabase->GetString( "Commander" )->GetCString();
	TGString commanderMenuName( commanderName );
	if ( commanderName != NULL ) {
		delete commanderName;
	}
	STTopLevelMenu *commanderMenu = window->FindMenu( &commanderMenuName );
	if ( commanderMenu == NULL ) {
		g_kLocalizationManager.Unload( menuDatabase );
		return;
	}
	STMenu *objectives = commanderMenu->GetSubmenuW( menuDatabase->GetString( "Objectives" ) );
	g_kLocalizationManager.Unload( menuDatabase );
	if ( objectives->GetButtonW( database->GetString( goal ) ) == NULL ) {
		TGStringEvent *event = new TGStringEvent;
		event->SetEventType( ET_REPORT_GOAL_INFO );
		event->SetDestination( this );
		char *audioName = new char[strlen( goal ) + strlen( "Audio" ) + 1];
		strcpy( audioName, goal );
		strcat( audioName, "Audio" );
		event->SetString( audioName );
		delete audioName;
		TGString *goalName = database->GetString( goal );
		objectives->InsertChild( BIGGEST_POSITIVE_INT, new STButton( goalName, event, STBF_FILL_PARENT_WIDTH, 0.0f, 0.0f, NULL, 200 ) );
	}
}

/*
================
Episode::RemoveGoal

Takes the goal's button out of the Objectives menu of the Commander's menu.
================
*/
// FUNCTION: STBC 0x00404a60
void Episode::RemoveGoal( char *goal ) {
	if ( goal == NULL ) {
		return;
	}
	TGLocalizationDatabase *menuDatabase = g_kLocalizationManager.Load( "data/TGL/Bridge Menus.tgl", true );
	TacticalControlWindow *window = TacticalControlWindow::GetTacticalControlWindow();
	char *commanderName = menuDatabase->GetString( "Commander" )->GetCString();
	TGString commanderMenuName( commanderName );
	if ( commanderName != NULL ) {
		delete commanderName;
	}
	STTopLevelMenu *commanderMenu = window->FindMenu( &commanderMenuName );
	if ( commanderMenu == NULL ) {
		g_kLocalizationManager.Unload( menuDatabase );
		return;
	}
	STMenu *objectives = commanderMenu->GetSubmenuW( menuDatabase->GetString( "Objectives" ) );
	g_kLocalizationManager.Unload( menuDatabase );
	objectives->RemoveItemW( database->GetString( goal ) );
}

/*
================
Episode::ReportGoalInfoHandler

The first officer on the bridge speaks the goal line the string event carries.
================
*/
// FUNCTION: STBC 0x00404b60 ?ReportGoalInfoHandler@Episode@@QAEXPAVTGEvent@@@Z
void Episode::ReportGoalInfoHandler( TGEvent *event ) {
	SetClass *bridge = g_kSetManager.GetSet( "bridge" );
	CharacterClass *firstOfficer = CharacterClass::GetObject( bridge, "XO" );
	char *line = static_cast<TGStringEvent *>( event )->GetCString();
	firstOfficer->SpeakLine( GetDatabase(), line, 1, 0, NULL );
	delete line;
}

/*
================
Episode::Serialize
================
*/
// FUNCTION: STBC 0x00404c00
bool Episode::Serialize( TGStream *stream ) {
	char text[256];

	if ( !ScriptObject::Serialize( stream ) ) {
		return false;
	}

	long eventID = GetSavedID( missionLoadedEvent );
	char *className = GetClassName();
	sprintf( text, "Saving %s with init event ID %d\n", className, eventID );
	Log( text );

	stream->WriteID( GetSavedID( missionLoadedEvent ) );
	stream->WriteFloat( toolTipPickTime );
	stream->WriteBool( currentMission != NULL );
	if ( currentMission != NULL && !currentMission->Serialize( stream ) ) {
		return false;
	}
	return true;
}

/*
================
Episode::UnSerialize
================
*/
// FUNCTION: STBC 0x00404cc0
bool Episode::UnSerialize( TGStream *stream ) {
	char text[256];

	if ( !ScriptObject::UnSerialize( stream ) ) {
		return false;
	}

	missionLoadedEvent = (TGEvent *)stream->ReadID();
	toolTipPickTime = stream->ReadFloat();
	char *className = GetClassName();
	long eventID = (long)missionLoadedEvent;
	sprintf( text, "Loaded %s with init event ID %d\n", className, eventID );
	Log( text );

	currentMission = NULL;
	if ( stream->ReadBool() == true ) {
		currentMission = (Mission *)UnSerializeObject( stream, 0 );
	}
	return true;
}

/*
================
Episode::FixUpPointers
================
*/
// FUNCTION: STBC 0x00404d60
bool Episode::FixUpPointers( void ) {
	if ( !ScriptObject::FixUpPointers() ) {
		return false;
	}
	if ( missionLoadedEvent != NULL && TGEvent::GetTGEventPtr( (long)missionLoadedEvent ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
Episode::PostFixUp
================
*/
// FUNCTION: STBC 0x00404d90
void Episode::PostFixUp( void ) {
	ScriptObject::PostFixUp();
	missionLoadedEvent = TGEvent::GetSavedEvent( (long)missionLoadedEvent );
}
