/*
===============================================================================

	GameSpy.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>
#include <string.h>

#include "GameSpy.h"
#include "ServerListEvent.h"
#include "TopWindow.h"
#include "MainWindow.h"
#include "MultiplayerWindow.h"
#include "MultiplayerGame.h"
#include "Game.h"
#include "UtopiaModule.h"
#include "VarManagerClass.h"
#include "PyEmbed.h"
// Last: the SDK's own header.
#include "gqueryreporting.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0069ceb0 _$E36
// FUNCTION: STBC 0x0069cec0 _$E33
// FUNCTION: STBC 0x0069ced0 _$E35
// FUNCTION: STBC 0x0069cee0 _$E34
// FUNCTION: STBC 0x0069cef0 _$E42
// FUNCTION: STBC 0x0069cf00 _$E39
// FUNCTION: STBC 0x0069cf10 _$E41
// FUNCTION: STBC 0x0069cf20 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0069d760 _$E87
// FUNCTION: STBC 0x0069d770 _$E86
// FUNCTION: STBC 0x0069d780 _$E91
// FUNCTION: STBC 0x0069d790 _$E90
// FUNCTION: STBC 0x0069d7a0 _$E111
// FUNCTION: STBC 0x0069d7b0 _$E110
// FUNCTION: STBC 0x0069d7c0 _$E115
// FUNCTION: STBC 0x0069d7d0 _$E114
// FUNCTION: STBC 0x0069d7e0 _$E119
// FUNCTION: STBC 0x0069d7f0 _$E118
// FUNCTION: STBC 0x0069d800 _$E123
// FUNCTION: STBC 0x0069d810 _$E122
// FUNCTION: STBC 0x0069d820 _$E129
// FUNCTION: STBC 0x0069d830 _$E128
// FUNCTION: STBC 0x0069d840 _$E140
// FUNCTION: STBC 0x0069d850 _$E139
// FUNCTION: STBC 0x0069d860 _$E154
// FUNCTION: STBC 0x0069d870 _$E153
// FUNCTION: STBC 0x0069d880 _$E159
// FUNCTION: STBC 0x0069d890 _$E158
// FUNCTION: STBC 0x0069d8a0 _$E168
// FUNCTION: STBC 0x0069d8b0 _$E167
// FUNCTION: STBC 0x0069d8c0 _$E172
// FUNCTION: STBC 0x0069d8d0 _$E171
// FUNCTION: STBC 0x0069d8e0 _$E179
// FUNCTION: STBC 0x0069d8f0 _$E178
// FUNCTION: STBC 0x0069d900 _$E186
// FUNCTION: STBC 0x0069d910 _$E185
// FUNCTION: STBC 0x0069d920 _$E196
// FUNCTION: STBC 0x0069d930 _$E195
// FUNCTION: STBC 0x0069d940 _$E200
// FUNCTION: STBC 0x0069d950 _$E199
// FUNCTION: STBC 0x0069d960 _$E205
// FUNCTION: STBC 0x0069d970 _$E204
// FUNCTION: STBC 0x0069d980 _$E210
// FUNCTION: STBC 0x0069d990 _$E209
// FUNCTION: STBC 0x0069d9a0 _$E219
// FUNCTION: STBC 0x0069d9b0 _$E218
// FUNCTION: STBC 0x0069d9c0 _$E223
// FUNCTION: STBC 0x0069d9d0 _$E222
// FUNCTION: STBC 0x0069d9e0 _$E230
// FUNCTION: STBC 0x0069d9f0 _$E229
// FUNCTION: STBC 0x0069da00 _$E234
// FUNCTION: STBC 0x0069da10 _$E233
// FUNCTION: STBC 0x0069da20 _$E240
// FUNCTION: STBC 0x0069da30 _$E239
// FUNCTION: STBC 0x0069da40 _$E244
// FUNCTION: STBC 0x0069da50 _$E243
// FUNCTION: STBC 0x0069da60 _$E248
// FUNCTION: STBC 0x0069da70 _$E247
// FUNCTION: STBC 0x0069da80 _$E252
// FUNCTION: STBC 0x0069da90 _$E251
// FUNCTION: STBC 0x0069daa0 _$E256
// FUNCTION: STBC 0x0069dab0 _$E255
// FUNCTION: STBC 0x0069dac0 _$E260
// FUNCTION: STBC 0x0069dad0 _$E259
// FUNCTION: STBC 0x0069dae0 _$E264
// FUNCTION: STBC 0x0069daf0 _$E263
// FUNCTION: STBC 0x0069db00 _$E268
// FUNCTION: STBC 0x0069db10 _$E267
// FUNCTION: STBC 0x0069db20 _$E272
// FUNCTION: STBC 0x0069db30 _$E271
// FUNCTION: STBC 0x0069db40 _$E276
// FUNCTION: STBC 0x0069db50 _$E275
// FUNCTION: STBC 0x0069db60 _$E281
// FUNCTION: STBC 0x0069db70 _$E280
// FUNCTION: STBC 0x0069db80 _$E286
// FUNCTION: STBC 0x0069db90 _$E285
// FUNCTION: STBC 0x0069dba0 _$E290
// FUNCTION: STBC 0x0069dbb0 _$E289
// FUNCTION: STBC 0x0069dbc0 _$E295
// FUNCTION: STBC 0x0069dbd0 _$E294
// FUNCTION: STBC 0x0069dbe0 _$E299
// FUNCTION: STBC 0x0069dbf0 _$E298
// FUNCTION: STBC 0x0069dc00 _$E303
// FUNCTION: STBC 0x0069dc10 _$E302
// FUNCTION: STBC 0x0069dc20 _$E307
// FUNCTION: STBC 0x0069dc30 _$E306
// FUNCTION: STBC 0x0069dc40 _$E311
// FUNCTION: STBC 0x0069dc50 _$E310
// FUNCTION: STBC 0x0069dc60 _$E316
// FUNCTION: STBC 0x0069dc70 _$E315
// FUNCTION: STBC 0x0069dc80 _$E320
// FUNCTION: STBC 0x0069dc90 _$E319
// FUNCTION: STBC 0x0069dca0 _$E324
// FUNCTION: STBC 0x0069dcb0 _$E323
// FUNCTION: STBC 0x0069dcc0 _$E328
// FUNCTION: STBC 0x0069dcd0 _$E327
// FUNCTION: STBC 0x0069dce0 _$E334
// FUNCTION: STBC 0x0069dcf0 _$E333
// FUNCTION: STBC 0x0069dd00 _$E339
// FUNCTION: STBC 0x0069dd10 _$E338
// FUNCTION: STBC 0x0069dd20 _$E344
// FUNCTION: STBC 0x0069dd30 _$E343
// FUNCTION: STBC 0x0069dd40 _$E348
// FUNCTION: STBC 0x0069dd50 _$E347
// FUNCTION: STBC 0x0069dd60 _$E353
// FUNCTION: STBC 0x0069dd70 _$E352
// FUNCTION: STBC 0x0069dd80 _$E357
// FUNCTION: STBC 0x0069dd90 _$E356
// FUNCTION: STBC 0x0069dda0 _$E361
// FUNCTION: STBC 0x0069ddb0 _$E360
// FUNCTION: STBC 0x0069ddf0 _$E366
// FUNCTION: STBC 0x0069de00 _$E365
// FUNCTION: STBC 0x0069de10 _$E370
// FUNCTION: STBC 0x0069de20 _$E369
// FUNCTION: STBC 0x0069de30 _$E375
// FUNCTION: STBC 0x0069de40 _$E374
// FUNCTION: STBC 0x0069de50 _$E379
// FUNCTION: STBC 0x0069de60 _$E378
// FUNCTION: STBC 0x0069de70 _$E383
// FUNCTION: STBC 0x0069de80 _$E382
// FUNCTION: STBC 0x0069de90 _$E388
// FUNCTION: STBC 0x0069dea0 _$E387
// FUNCTION: STBC 0x0069deb0 _$E393
// FUNCTION: STBC 0x0069dec0 _$E392
// FUNCTION: STBC 0x0069ded0 _$E397
// FUNCTION: STBC 0x0069dee0 _$E396
// FUNCTION: STBC 0x0069def0 _$E401
// FUNCTION: STBC 0x0069df00 _$E400
// FUNCTION: STBC 0x0069df10 _$E406
// FUNCTION: STBC 0x0069df20 _$E405
// FUNCTION: STBC 0x0069df30 _$E410
// FUNCTION: STBC 0x0069df40 _$E409
// FUNCTION: STBC 0x0069df50 _$E414
// FUNCTION: STBC 0x0069df60 _$E413
// FUNCTION: STBC 0x0069df70 _$E418
// FUNCTION: STBC 0x0069df80 _$E417
// FUNCTION: STBC 0x0069df90 _$E422
// FUNCTION: STBC 0x0069dfa0 _$E421
// FUNCTION: STBC 0x0069dfb0 _$E431
// FUNCTION: STBC 0x0069dfc0 _$E430
// FUNCTION: STBC 0x0069dfd0 _$E436
// FUNCTION: STBC 0x0069dfe0 _$E435
// FUNCTION: STBC 0x0069dff0 _$E440
// FUNCTION: STBC 0x0069e000 _$E439
// FUNCTION: STBC 0x0069e010 _$E445
// FUNCTION: STBC 0x0069e020 _$E444
// FUNCTION: STBC 0x0069e030 _$E450
// FUNCTION: STBC 0x0069e040 _$E449
// FUNCTION: STBC 0x0069e050 _$E520
// FUNCTION: STBC 0x0069e060 _$E519
// FUNCTION: STBC 0x0069e070 _$E525
// FUNCTION: STBC 0x0069e080 _$E524
// FUNCTION: STBC 0x0069e090 _$E529
// FUNCTION: STBC 0x0069e0a0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0069ddc0 _$E595
// FUNCTION: STBC 0x0069dde0 _$E594

/*
================
GameSpy::GameSpy

Starts in the "settings" mode and listens for the network's GameSpy messages.
================
*/
// FUNCTION: STBC 0x0069bfa0
GameSpy::GameSpy( long id ) : TGEventHandlerObject( id ) {
	listIdle = true;
	started = false;
	hosting = true;
	lastUpdateTime = 0;
	local = false;
	sortAscending = false;
	database = g_kLocalizationManager.Load( "data/TGL/Multiplayer.tgl", true );
	strcpy( gameMode, "settings" );
	queryReporting = NULL;
	serverList = NULL;
	g_kEventManager.AddBroadcastMethodHandler( ET_NETWORK_GAMESPY_MESSAGE, this, "GameSpy :: ProcessQueryHandler", ANY_TARGET );
}

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x0069bf50 _$E584
// FUNCTION: STBC 0x0069bf60 _$E580
// FUNCTION: STBC 0x0069bf70 _$E583
// FUNCTION: STBC 0x0069bf80 _$E581
// DATA: STBC 0x00994688
TGEventHandlerTable GameSpy::classHandlers;

/*
================
GameSpy::~GameSpy

Tells the master server a hosted game is going away, or frees the server
list.
================
*/
// FUNCTION: STBC 0x0069c140
GameSpy::~GameSpy( void ) {
	if ( database != NULL ) {
		g_kLocalizationManager.Unload( database );
		database = NULL;
	}
	g_kEventManager.RemoveAllBroadcastHandlersForObject( this );
	if ( hosting && queryReporting != NULL ) {
		strcpy( gameMode, "exiting" );
		qr_send_statechanged( queryReporting );
		qr_shutdown( queryReporting );
	} else if ( serverList != NULL ) {
		ServerListFree( serverList );
		serverList = NULL;
	}
}

/*
================
GameSpy::InitQueryReporting

Reports the hosted game on the network's own socket; the network passes
the queries that arrive on it as ET_NETWORK_GAMESPY_MESSAGE events.
================
*/
// FUNCTION: STBC 0x0069c240
bool GameSpy::InitQueryReporting( bool local ) {
	if ( started == true ) {
		return false;
	}
	TGNetwork *network = g_kUtopiaModule.GetNetwork();
	if ( network == NULL ) {
		return false;
	}

	// The game's secret key, built here so that it isn't one string in the binary.
	char secretKey[9];
	secretKey[0] = 'N';
	secretKey[1] = 'm';
	secretKey[2] = '3';
	secretKey[3] = 'a';
	secretKey[4] = 'Z';
	secretKey[5] = '9';
	secretKey[6] = '\0';
	if ( qr_init_socket( &queryReporting, ( (TGWinsockNetwork *)network )->GetSocket(), GAMESPY_GAME_NAME, secretKey,
			OnBasicQuery, OnInfoQuery, OnRulesQuery, OnPlayersQuery, this ) != E_GOA_NOERROR ) {
		return false;
	}
	strcpy( gameMode, "openplaying" );
	started = true;
	hosting = true;
	this->local = local;
	return true;
}

/*
================
GameSpy::OnBasicQuery

The query reporting's callbacks pass the queries to the GameSpy.
================
*/
// FUNCTION: STBC 0x0069c320
void GameSpy::OnBasicQuery( char *outbuf, int maxlen, void *userdata ) {
	( (GameSpy *)userdata )->BasicCallback( outbuf, maxlen );
}

// FUNCTION: STBC 0x0069c340
void GameSpy::OnInfoQuery( char *outbuf, int maxlen, void *userdata ) {
	( (GameSpy *)userdata )->InfoCallback( outbuf, maxlen );
}

// FUNCTION: STBC 0x0069c360
void GameSpy::OnRulesQuery( char *outbuf, int maxlen, void *userdata ) {
	( (GameSpy *)userdata )->RulesCallback( outbuf, maxlen );
}

// FUNCTION: STBC 0x0069c380
void GameSpy::OnPlayersQuery( char *outbuf, int maxlen, void *userdata ) {
	( (GameSpy *)userdata )->PlayersCallback( outbuf, maxlen );
}

/*
================
GameSpy::CreateServerList

A server list of up to 10 concurrent queries; false when the reporting or
a list runs already.
================
*/
// FUNCTION: STBC 0x0069c3a0
bool GameSpy::CreateServerList( void ) {
	if ( started == true ) {
		return false;
	}

	// The game's secret key, built here so that it isn't one string in the binary.
	char secretKey[9];
	secretKey[0] = 'N';
	secretKey[1] = 'm';
	secretKey[2] = '3';
	secretKey[3] = 'a';
	secretKey[4] = 'Z';
	secretKey[5] = '9';
	secretKey[6] = '\0';
	serverList = ServerListNew( GAMESPY_GAME_NAME, GAMESPY_GAME_NAME, secretKey, 10, OnServerList, 1, this );
	started = true;
	hosting = false;
	return true;
}

/*
================
GameSpy::OnServerList

The server list's callback passes what the list does to the GameSpy.
================
*/
// FUNCTION: STBC 0x0069c420
void GameSpy::OnServerList( GServerList serverList, int msg, void *instance, void *param1, void *param2 ) {
	( (GameSpy *)instance )->ServerListCallBack( serverList, msg, param1, param2 );
}

/*
================
GameSpy::Update

A host answers the waiting queries (and sends the heartbeats unless the
game is local); a client lets its server list work at most every 0.02
seconds while an update runs (name invented).
================
*/
// FUNCTION: STBC 0x0069c440
void GameSpy::Update( float time ) {
	if ( !started ) {
		return;
	}
	if ( hosting ) {
		if ( local ) {
			qr_process_queries_no_heartbeat( queryReporting );
		} else {
			qr_process_queries( queryReporting );
		}
	} else if ( time - lastUpdateTime > 0.02 && !listIdle ) {
		ServerListThink( serverList );
	}
	lastUpdateTime = time;
}

/*
================
GameSpy::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0069c4e0
void GameSpy::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&GameSpy::SetGameModeHandler, "GameSpy :: SetGameModeHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&GameSpy::ProcessQueryHandler, "GameSpy :: ProcessQueryHandler" );
}

/*
================
GameSpy::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0069c510
void GameSpy::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_SET_GAME_MODE, "GameSpy :: SetGameModeHandler" );
}

/*
================
GameSpy::Serialize
================
*/
// FUNCTION: STBC 0x0069c530
bool GameSpy::Serialize( TGStream *stream ) {
	return true;
}

/*
================
GameSpy::UnSerialize
================
*/
// FUNCTION: STBC 0x0069c540
bool GameSpy::UnSerialize( TGStream *stream ) {
	return true;
}

/*
================
GameSpy::BasicCallback

The basic query: the game's name, its version and the location.
================
*/
// FUNCTION: STBC 0x0069c550
void GameSpy::BasicCallback( char *outbuf, int maxlen ) {
	sprintf( outbuf, "\\gamename\\%s\\gamever\\%s\\location\\%d", GAMESPY_GAME_NAME, UtopiaModule::GetGameVersion(), 1 );
}

/*
================
GameSpy::InfoCallback

The info query: the game's name (marked with '*' when it has a password),
the mission script and its short name, the players and the game mode.
================
*/
// FUNCTION: STBC 0x0069c580
void GameSpy::InfoCallback( char *outbuf, int maxlen ) {
	MainWindow *window = TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
	TGNetwork *network = g_kUtopiaModule.GetNetwork();
	MultiplayerGame *game = MultiplayerGame::Cast( Game::GetCurrentGame() );
	if ( window == NULL || network == NULL || game == NULL ) {
		return;
	}

	int password = 0;
	if ( g_kUtopiaModule.GetNetwork() != NULL ) {
		TGString *networkPassword = g_kUtopiaModule.GetNetwork()->GetPassword();
		if ( networkPassword != NULL && networkPassword->GetLength() > 0 ) {
			password = 1;
		}
	}

	char keyValue[200];
	TGString gameName;
	( (MultiplayerWindow *)window )->GetGameName( &gameName );
	char *name = gameName.GetCString();
	if ( password ) {
		sprintf( keyValue, "\\hostname\\*%s", name );
	} else {
		sprintf( keyValue, "\\hostname\\%s", name );
	}
	strcat( outbuf, keyValue );
	delete name;

	sprintf( keyValue, "\\missionscript\\%s", g_kVarManager.GetStringVariable( "Multiplayer", "Mission" ) );
	strcat( outbuf, keyValue );

	char module[1024];
	PyObject *shortName;
	sprintf( module, "%sName", g_kVarManager.GetStringVariable( "Multiplayer", "Mission" ) );
	if ( PyEmbed::CallFunction( module, "GetMissionShortName", "O", &shortName, "()" ) == -1 ) {
		PyErr_Print();
		sprintf( keyValue, "\\mapname\\%s", g_kVarManager.GetStringVariable( "Multiplayer", "Mission" ) );
	} else {
		// BUG: the short name's reference is never released
		char *mapName = ( (TGString *)PyEmbed::GetObjectPointer( shortName ) )->GetCString();
		sprintf( keyValue, "\\mapname\\%s", mapName );
		delete mapName;
	}
	strcat( outbuf, keyValue );

	sprintf( keyValue, "\\numplayers\\%d", game->GetNumberPlayersInGame() );
	strcat( outbuf, keyValue );

	int playerLimit = 16;
	PyEmbed::GetValue( "Multiplayer.MissionMenusShared", "g_iPlayerLimit", "i", &playerLimit );
	PyErr_Clear();
	sprintf( keyValue, "\\maxplayers\\%d", playerLimit );
	strcat( outbuf, keyValue );

	sprintf( keyValue, "\\gamemode\\%s", gameMode );
	strcat( outbuf, keyValue );
}

/*
================
GameSpy::RulesCallback

The rules query: the time and frag limits (a score limit is sent as the
frag limit times 10000, -2 without one), the species system and whether
the game has a password.
================
*/
// FUNCTION: STBC 0x0069c8e0
void GameSpy::RulesCallback( char *outbuf, int maxlen ) {
	int timeLimit = -1;
	PyEmbed::GetValue( "Multiplayer.MissionMenusShared", "g_iTimeLimit", "i", &timeLimit );
	PyErr_Clear();
	int fragLimit = -1;
	PyEmbed::GetValue( "Multiplayer.MissionMenusShared", "g_iFragLimit", "i", &fragLimit );
	PyErr_Clear();
	int useScoreLimit = 0;
	PyEmbed::GetValue( "Multiplayer.MissionMenusShared", "g_iUseScoreLimit", "i", &useScoreLimit );
	PyErr_Clear();
	if ( useScoreLimit ) {
		if ( fragLimit >= 0 ) {
			fragLimit *= 10000;
		} else {
			fragLimit = -2;
		}
	}
	int system = 0;
	PyEmbed::GetValue( "Multiplayer.MissionMenusShared", "g_iSystem", "i", &system );
	PyErr_Clear();

	char *script = NULL;
	PyObject *result = NULL;
	if ( PyEmbed::CallFunction( "Multiplayer.SpeciesToSystem", "GetScriptFromSpecies", "O", &result, "(i)", system ) != -1 ) {
		script = PyString_AsString( result );
	}
	PyErr_Clear();

	int password = 0;
	TGNetwork *network = g_kUtopiaModule.GetNetwork();
	if ( network != NULL ) {
		TGString *networkPassword = network->GetPassword();
		if ( networkPassword != NULL && networkPassword->GetLength() > 0 ) {
			password = 1;
		}
	}
	sprintf( outbuf, "\\timelimit\\%d\\fraglimit\\%d\\system\\%s\\password\\%d", timeLimit, fragLimit, script, password );
	Py_XDECREF( result );
}

/*
================
GameSpy::PlayersCallback

The players query: the name of each player in the game; a dedicated
server sends "Dedicated Server" for its own player.
================
*/
// FUNCTION: STBC 0x0069ca60
void GameSpy::PlayersCallback( char *outbuf, int maxlen ) {
	MultiplayerGame *game = MultiplayerGame::Cast( Game::GetCurrentGame() );
	TGNetwork *network = g_kUtopiaModule.GetNetwork();
	if ( game == NULL || network == NULL ) {
		return;
	}
	TGPlayerList *playerList = network->GetPlayerList();
	if ( playerList == NULL ) {
		return;
	}

	char keyValue[160];
	int numPlayers = playerList->GetNumPlayers();
	int playerIndex = 0;
	for ( int i = 0; i < numPlayers; i++ ) {
		TGNetPlayer *player = network->GetPlayerList()->GetPlayerAtIndex( i );
		if ( player == NULL ) {
			continue;
		}
		if ( game->IsPlayerInGame( player->GetNetID() ) ) {
			if ( player->GetNetID() == network->GetLocalID() ) {
				if ( g_kUtopiaModule.IsHost() && g_kUtopiaModule.IsClient() ) {
					if ( player->GetName() != NULL ) {
						char *cName = player->GetName()->GetCString();
						sprintf( keyValue, "\\player_%d\\%s", playerIndex, cName );
						delete cName;
						strcat( outbuf, keyValue );
						playerIndex++;
					}
				} else {
					// BUG: the database is never unloaded
					TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Multiplayer.tgl", true );
					if ( database != NULL ) {
						TGString *dedicated = database->GetString( "Dedicated Server" );
						if ( dedicated != NULL ) {
							char *cName = dedicated->GetCString();
							sprintf( keyValue, "\\player_%d\\%s", playerIndex, cName );
							delete cName;
							strcat( outbuf, keyValue );
							playerIndex++;
						}
					}
				}
			} else {
				if ( player->GetName() != NULL ) {
					char *cName = player->GetName()->GetCString();
					sprintf( keyValue, "\\player_%d\\%s", playerIndex, cName );
					delete cName;
					strcat( outbuf, keyValue );
					playerIndex++;
				}
			}
		} else if ( player->GetNetID() == network->GetLocalID() && g_kUtopiaModule.IsHost() && !g_kUtopiaModule.IsClient() ) {
			// BUG: the database is never unloaded
			TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Multiplayer.tgl", true );
			if ( database != NULL ) {
				TGString *dedicated = database->GetString( "Dedicated Server" );
				if ( dedicated != NULL ) {
					char *cName = dedicated->GetCString();
					sprintf( keyValue, "\\player_%d\\%s", playerIndex, cName );
					delete cName;
					strcat( outbuf, keyValue );
					playerIndex++;
				}
			}
		}
	}
}

/*
================
GameSpy::SetGameModeHandler

Sets the mode the queries report from the event's string.
================
*/
// FUNCTION: STBC 0x0069cc40
void GameSpy::SetGameModeHandler( TGEvent *event ) {
	if ( event->IsTypeOf( CT_TG_STRING_EVENT ) ) {
		char *mode = ( (TGStringEvent *)event )->GetCString();
		strcpy( gameMode, mode );
		delete mode;
	}
}

/*
================
GameSpy::SetGameMode

Sets the mode the queries report.
================
*/
// FUNCTION: STBC 0x0069cca0
void GameSpy::SetGameMode( char *mode ) {
	strcpy( gameMode, mode );
}

/*
================
GameSpy::RefreshServerList

Asks the master server (or the LAN's ports 22101-22201) for the servers;
when that fails the multiplayer window gets the end of the refresh and
"Failed GameSpy Connection", and the list stops.
================
*/
// FUNCTION: STBC 0x0069ccd0
void GameSpy::RefreshServerList( bool lan ) {
	CreateServerList();
	ServerListClear( serverList );
	GError error;
	if ( lan ) {
		error = ServerListLANUpdate( serverList, true, GAMESPY_LAN_FIRST_PORT, GAMESPY_LAN_LAST_PORT, 1 );
	} else {
		error = ServerListUpdate( serverList, true );
	}
	if ( error != GE_NOERROR ) {
		MainWindow *window = TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
		if ( window != NULL ) {
			TGEvent *done = new TGEvent;
			done->SetEventType( ET_REFRESH_SERVER_LIST_DONE );
			done->SetDestination( window );
			g_kEventManager.AddEvent( done );

			TGString *failed = database->GetString( "Failed GameSpy Connection" );
			if ( failed != NULL ) {
				TGStringEvent *state = new TGStringEvent;
				state->SetEventType( ET_SERVER_LIST_STATE );
				state->SetDestination( window );
				TGString text = *failed;
				state->SetString( text );
				g_kEventManager.AddEvent( state );
			}
		}
		ServerListHalt( serverList );
	} else {
		listIdle = false;
	}
}

/*
================
GameSpy::ServerListCallBack

A server answered (LIST_PROGRESS: the server and the percentage done go to
the multiplayer window with the list's state), or the list's state changed.
================
*/
// FUNCTION: STBC 0x0069cf30
void GameSpy::ServerListCallBack( GServerList serverList, int msg, void *param1, void *param2 ) {
	MainWindow *window = TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
	if ( window == NULL ) {
		return;
	}

	TGString *text;
	if ( msg == LIST_PROGRESS ) {
		ServerListEvent *entry = new ServerListEvent;
		entry->SetEventType( ET_SERVER_ENTRY_EVENT );
		entry->SetDestination( window );
		entry->SetServer( (GServer)param1 );
		g_kEventManager.AddEvent( entry );

		switch ( ServerListState( serverList ) ) {
			case sl_idle:
				text = database->GetString( "Done Updating List" );
				break;
			case sl_listxfer:
				text = database->GetString( "Getting List" );
				break;
			case sl_lanlist:
				text = database->GetString( "Searching LAN" );
				break;
			case sl_querying:
				text = database->GetString( "Querying Servers" );
				break;
			default:
				return;
		}
		if ( text == NULL ) {
			return;
		}

		TGIntEvent *percentage = new TGIntEvent;
		percentage->SetEventType( ET_SERVER_LIST_PERCENTAGE );
		percentage->SetDestination( window );
		percentage->SetInt( (int)param2 );
		g_kEventManager.AddEvent( percentage );

		TGStringEvent *state = new TGStringEvent;
		state->SetEventType( ET_SERVER_LIST_STATE );
		state->SetDestination( window );
		state->SetString( text->GetCString() );	// BUG: the narrowed copy is never freed
		g_kEventManager.AddEvent( state );
		return;
	}

	switch ( ServerListState( serverList ) ) {
		case sl_idle: {
			text = database->GetString( "Done Updating List" );
			listIdle = true;

			TGEvent *done = new TGEvent;
			done->SetEventType( ET_REFRESH_SERVER_LIST_DONE );
			done->SetDestination( window );
			g_kEventManager.AddEvent( done );

			TGIntEvent *percentage = new TGIntEvent;
			percentage->SetEventType( ET_SERVER_LIST_PERCENTAGE );
			percentage->SetDestination( window );
			percentage->SetInt( 100 );
			g_kEventManager.AddEvent( percentage );
			break;
		}
		case sl_listxfer:
			text = database->GetString( "Getting List" );
			break;
		case sl_lanlist:
			text = database->GetString( "Searching LAN" );
			break;
		case sl_querying:
			text = database->GetString( "Querying Servers" );
			break;
		default:
			return;
	}
	if ( text != NULL ) {
		TGStringEvent *state = new TGStringEvent;
		state->SetEventType( ET_SERVER_LIST_STATE );
		state->SetDestination( window );
		TGString message = *text;
		state->SetString( message );
		g_kEventManager.AddEvent( state );
	}
}

/*
================
GameSpy::SendServerPlayers

Sends the multiplayer window the names of a server's players.
================
*/
// FUNCTION: STBC 0x0069d2e0
void GameSpy::SendServerPlayers( GServer server ) {
	if ( serverList == NULL || server == NULL ) {
		return;
	}
	MainWindow *window = TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
	if ( window == NULL ) {
		return;
	}

	int numPlayers = ServerGetIntValue( server, "numplayers", 0 );
	for ( int i = 0; i < numPlayers + 1; i++ ) {
		char *name = ServerGetPlayerStringValue( server, i, "player", UNKNOWN_SERVER_VALUE );
		if ( strcmp( name, UNKNOWN_SERVER_VALUE ) != 0 ) {
			TGStringEvent *event = new TGStringEvent;
			event->SetEventType( ET_SERVER_PLAYER_EVENT );
			event->SetDestination( window );
			event->SetString( name );
			g_kEventManager.AddEvent( event );
		}
	}
}

/*
================
GameSpy::GetServerInfo

A server's time and frag limits (-1 when it doesn't say), its system and
its mission script ("Unknown").
================
*/
// FUNCTION: STBC 0x0069d3f0
bool GameSpy::GetServerInfo( GServer server, int *timeLimit, int *fragLimit, char *system, int systemLength, char *mission, int missionLength ) {
	*timeLimit = ServerGetIntValue( server, "timelimit", -1 );
	*fragLimit = ServerGetIntValue( server, "fraglimit", -1 );
	char *value = ServerGetStringValue( server, "system", "Unknown" );
	strncpy( system, value, systemLength );
	system[systemLength] = '\0';
	value = ServerGetStringValue( server, "missionscript", "Unknown" );
	strncpy( mission, value, missionLength );
	mission[missionLength] = '\0';
	return true;
}

/*
================
GameSpy::StopServerList

Halts and frees the server list, and tells the multiplayer window.
================
*/
// FUNCTION: STBC 0x0069d470
void GameSpy::StopServerList( void ) {
	if ( serverList != NULL ) {
		ServerListHalt( serverList );
		ServerListFree( serverList );
		serverList = NULL;
		started = false;
	}

	MainWindow *window = TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
	if ( window == NULL ) {
		return;
	}
	TGString *text = database->GetString( "Done Updating List" );

	TGEvent *done = new TGEvent;
	done->SetEventType( ET_REFRESH_SERVER_LIST_DONE );
	done->SetDestination( window );
	g_kEventManager.AddEvent( done );

	if ( text != NULL ) {
		TGStringEvent *state = new TGStringEvent;
		state->SetEventType( ET_SERVER_LIST_STATE );
		state->SetDestination( window );
		TGString message = *text;
		state->SetString( message );
		g_kEventManager.AddEvent( state );
	}
}

/*
================
GameSpy::SortServerList

Sorts the list by key, the other way from last time, and sends the
multiplayer window the servers again.
================
*/
// FUNCTION: STBC 0x0069d600
void GameSpy::SortServerList( char *key, bool isString ) {
	if ( serverList == NULL ) {
		return;
	}
	MainWindow *window = TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
	if ( window == NULL ) {
		return;
	}

	sortAscending = !sortAscending;
	if ( isString ) {
		ServerListSort( serverList, sortAscending, key, cm_stricase );
	} else {
		ServerListSort( serverList, sortAscending, key, cm_int );
	}
	for ( int i = 0; i < ServerListCount( serverList ); i++ ) {
		GServer server = ServerListGetServer( serverList, i );
		if ( ServerGetStringValue( server, "hostname", NULL ) != NULL ) {
			ServerListEvent *entry = new ServerListEvent;
			entry->SetEventType( ET_SERVER_ENTRY_EVENT );
			entry->SetDestination( window );
			entry->SetServer( ServerListGetServer( serverList, i ) );
			g_kEventManager.AddEvent( entry );
		}
	}
}

/*
================
GameSpy::ProcessQueryHandler

The network's GameSpy messages: a query to the hosted game, answered by
the query reporting.
================
*/
// FUNCTION: STBC 0x0069d720
void GameSpy::ProcessQueryHandler( TGEvent *event ) {
	if ( event->IsTypeOf( CT_GAMESPY_EVENT ) && queryReporting != NULL ) {
		TGGameSpyEvent *query = (TGGameSpyEvent *)event;
		qr_parse_query( queryReporting, query->GetText(), (struct sockaddr *)query->GetAddress() );
	}
}
