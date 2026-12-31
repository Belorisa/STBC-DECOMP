/*
===============================================================================

	ChatObjectClass.cpp

	The chat connection the multiplayer menus use.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ChatObjectClass.h"
#include <string.h>
#include "TopWindow.h"
#include "ConsoleWindow.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00461810 _$E36
// FUNCTION: STBC 0x00461820 _$E33
// FUNCTION: STBC 0x00461830 _$E35
// FUNCTION: STBC 0x00461840 _$E34
// FUNCTION: STBC 0x00461850 _$E42
// FUNCTION: STBC 0x00461860 _$E39
// FUNCTION: STBC 0x00461870 _$E41
// FUNCTION: STBC 0x00461880 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00461890 _$E87
// FUNCTION: STBC 0x004618a0 _$E86
// FUNCTION: STBC 0x004618b0 _$E91
// FUNCTION: STBC 0x004618c0 _$E90
// FUNCTION: STBC 0x004618d0 _$E111
// FUNCTION: STBC 0x004618e0 _$E110
// FUNCTION: STBC 0x004618f0 _$E115
// FUNCTION: STBC 0x00461900 _$E114
// FUNCTION: STBC 0x00461910 _$E119
// FUNCTION: STBC 0x00461920 _$E118
// FUNCTION: STBC 0x00461930 _$E123
// FUNCTION: STBC 0x00461940 _$E122
// FUNCTION: STBC 0x00461950 _$E129
// FUNCTION: STBC 0x00461960 _$E128
// FUNCTION: STBC 0x00461970 _$E140
// FUNCTION: STBC 0x00461980 _$E139
// FUNCTION: STBC 0x00461990 _$E154
// FUNCTION: STBC 0x004619a0 _$E153
// FUNCTION: STBC 0x004619b0 _$E159
// FUNCTION: STBC 0x004619c0 _$E158
// FUNCTION: STBC 0x004619d0 _$E168
// FUNCTION: STBC 0x004619e0 _$E167
// FUNCTION: STBC 0x004619f0 _$E172
// FUNCTION: STBC 0x00461a00 _$E171
// FUNCTION: STBC 0x00461a10 _$E179
// FUNCTION: STBC 0x00461a20 _$E178
// FUNCTION: STBC 0x00461a30 _$E186
// FUNCTION: STBC 0x00461a40 _$E185
// FUNCTION: STBC 0x00461a50 _$E196
// FUNCTION: STBC 0x00461a60 _$E195
// FUNCTION: STBC 0x00461a70 _$E200
// FUNCTION: STBC 0x00461a80 _$E199
// FUNCTION: STBC 0x00461a90 _$E205
// FUNCTION: STBC 0x00461aa0 _$E204
// FUNCTION: STBC 0x00461ab0 _$E210
// FUNCTION: STBC 0x00461ac0 _$E209
// FUNCTION: STBC 0x00461ad0 _$E219
// FUNCTION: STBC 0x00461ae0 _$E218
// FUNCTION: STBC 0x00461af0 _$E223
// FUNCTION: STBC 0x00461b00 _$E222
// FUNCTION: STBC 0x00461b10 _$E230
// FUNCTION: STBC 0x00461b20 _$E229
// FUNCTION: STBC 0x00461b30 _$E234
// FUNCTION: STBC 0x00461b40 _$E233
// FUNCTION: STBC 0x00461b50 _$E240
// FUNCTION: STBC 0x00461b60 _$E239
// FUNCTION: STBC 0x00461b70 _$E244
// FUNCTION: STBC 0x00461b80 _$E243
// FUNCTION: STBC 0x00461b90 _$E248
// FUNCTION: STBC 0x00461ba0 _$E247
// FUNCTION: STBC 0x00461bb0 _$E252
// FUNCTION: STBC 0x00461bc0 _$E251
// FUNCTION: STBC 0x00461bd0 _$E256
// FUNCTION: STBC 0x00461be0 _$E255
// FUNCTION: STBC 0x00461bf0 _$E260
// FUNCTION: STBC 0x00461c00 _$E259
// FUNCTION: STBC 0x00461c10 _$E264
// FUNCTION: STBC 0x00461c20 _$E263
// FUNCTION: STBC 0x00461c30 _$E268
// FUNCTION: STBC 0x00461c40 _$E267
// FUNCTION: STBC 0x00461c50 _$E272
// FUNCTION: STBC 0x00461c60 _$E271
// FUNCTION: STBC 0x00461c70 _$E276
// FUNCTION: STBC 0x00461c80 _$E275
// FUNCTION: STBC 0x00461c90 _$E281
// FUNCTION: STBC 0x00461ca0 _$E280
// FUNCTION: STBC 0x00461cb0 _$E286
// FUNCTION: STBC 0x00461cc0 _$E285
// FUNCTION: STBC 0x00461d00 _$E290
// FUNCTION: STBC 0x00461d10 _$E289
// FUNCTION: STBC 0x00461d20 _$E295
// FUNCTION: STBC 0x00461d30 _$E294
// FUNCTION: STBC 0x00461d40 _$E299
// FUNCTION: STBC 0x00461d50 _$E298
// FUNCTION: STBC 0x00461d60 _$E303
// FUNCTION: STBC 0x00461d70 _$E302
// FUNCTION: STBC 0x00461d80 _$E307
// FUNCTION: STBC 0x00461d90 _$E306
// FUNCTION: STBC 0x00461da0 _$E311
// FUNCTION: STBC 0x00461db0 _$E310
// FUNCTION: STBC 0x00461dc0 _$E316
// FUNCTION: STBC 0x00461dd0 _$E315
// FUNCTION: STBC 0x00461de0 _$E320
// FUNCTION: STBC 0x00461df0 _$E319
// FUNCTION: STBC 0x00461e00 _$E324
// FUNCTION: STBC 0x00461e10 _$E323
// FUNCTION: STBC 0x00461e20 _$E328
// FUNCTION: STBC 0x00461e30 _$E327
// FUNCTION: STBC 0x00461e40 _$E334
// FUNCTION: STBC 0x00461e50 _$E333
// FUNCTION: STBC 0x00461e60 _$E339
// FUNCTION: STBC 0x00461e70 _$E338
// FUNCTION: STBC 0x00461e80 _$E344
// FUNCTION: STBC 0x00461e90 _$E343
// FUNCTION: STBC 0x00461ea0 _$E348
// FUNCTION: STBC 0x00461eb0 _$E347
// FUNCTION: STBC 0x00461ec0 _$E353
// FUNCTION: STBC 0x00461ed0 _$E352
// FUNCTION: STBC 0x00461ee0 _$E357
// FUNCTION: STBC 0x00461ef0 _$E356
// FUNCTION: STBC 0x00461f00 _$E361
// FUNCTION: STBC 0x00461f10 _$E360
// FUNCTION: STBC 0x00461f20 _$E366
// FUNCTION: STBC 0x00461f30 _$E365
// FUNCTION: STBC 0x00461f40 _$E370
// FUNCTION: STBC 0x00461f50 _$E369
// FUNCTION: STBC 0x00461f60 _$E375
// FUNCTION: STBC 0x00461f70 _$E374
// FUNCTION: STBC 0x00461f80 _$E379
// FUNCTION: STBC 0x00461f90 _$E378
// FUNCTION: STBC 0x00461fa0 _$E383
// FUNCTION: STBC 0x00461fb0 _$E382
// FUNCTION: STBC 0x00461fc0 _$E388
// FUNCTION: STBC 0x00461fd0 _$E387
// FUNCTION: STBC 0x00461fe0 _$E393
// FUNCTION: STBC 0x00461ff0 _$E392
// FUNCTION: STBC 0x00462000 _$E397
// FUNCTION: STBC 0x00462010 _$E396
// FUNCTION: STBC 0x00462020 _$E401
// FUNCTION: STBC 0x00462030 _$E400
// FUNCTION: STBC 0x00462040 _$E406
// FUNCTION: STBC 0x00462050 _$E405
// FUNCTION: STBC 0x00462060 _$E410
// FUNCTION: STBC 0x00462070 _$E409
// FUNCTION: STBC 0x00462080 _$E414
// FUNCTION: STBC 0x00462090 _$E413
// FUNCTION: STBC 0x004620a0 _$E418
// FUNCTION: STBC 0x004620b0 _$E417
// FUNCTION: STBC 0x004620c0 _$E422
// FUNCTION: STBC 0x004620d0 _$E421
// FUNCTION: STBC 0x004620e0 _$E431
// FUNCTION: STBC 0x004620f0 _$E430
// FUNCTION: STBC 0x00462100 _$E436
// FUNCTION: STBC 0x00462110 _$E435
// FUNCTION: STBC 0x00462120 _$E440
// FUNCTION: STBC 0x00462130 _$E439
// FUNCTION: STBC 0x00462140 _$E445
// FUNCTION: STBC 0x00462150 _$E444
// FUNCTION: STBC 0x00462160 _$E450
// FUNCTION: STBC 0x00462170 _$E449
// FUNCTION: STBC 0x00462180 _$E520
// FUNCTION: STBC 0x00462190 _$E519
// FUNCTION: STBC 0x004621a0 _$E525
// FUNCTION: STBC 0x004621b0 _$E524
// FUNCTION: STBC 0x004621c0 _$E529
// FUNCTION: STBC 0x004621d0 _$E528

// The locale id's guard (std::ctype<unsigned short>::id) and its exit-time
// registration, after the unit's NetImmerse registrations.
// FUNCTION: STBC 0x00461cd0 _$E563
// FUNCTION: STBC 0x00461cf0 _$E562

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x004611d0 _$E552
// FUNCTION: STBC 0x004611e0 _$E548
// FUNCTION: STBC 0x004611f0 _$E551
// FUNCTION: STBC 0x00461200 _$E549
// DATA: STBC 0x00981138
TGEventHandlerTable ChatObjectClass::classHandlers;

/*
================
ChatObjectClass::ChatObjectClass

Opens a network connection to the address and adds the chat's handlers for
its events.
================
*/
// FUNCTION: STBC 0x00461220
ChatObjectClass::ChatObjectClass( char *address ) : TGEventHandlerObject( 0 ) {
	network = new TGWinsockNetwork;
	if ( network != NULL ) {
		network->Connect( address, NULL );
	}
	g_kEventManager.AddBroadcastMethodHandler( ET_NETWORK_MESSAGE_EVENT, this, "ChatObjectClass :: ReceiveMessageHandler", network );
	g_kEventManager.AddBroadcastMethodHandler( ET_NETWORK_CONNECT_EVENT, this, "ChatObjectClass :: ConnectHandler", network );
	g_kEventManager.AddBroadcastMethodHandler( ET_NETWORK_DISCONNECT_EVENT, this, "ChatObjectClass :: DisconnectHandler", network );
	awaitingConnect = true;
}

/*
================
ChatObjectClass::~ChatObjectClass

Closes the connection and has the network delete itself.
================
*/
// FUNCTION: STBC 0x00461310
ChatObjectClass::~ChatObjectClass( void ) {
	if ( network != NULL ) {
		network->Disconnect();
		ConsoleWindow *consoleWindow = (ConsoleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_CONSOLE );
		if ( consoleWindow != NULL ) {
			TGConsole *console = consoleWindow->GetConsole();
			if ( console != NULL ) {
				console->AddConsoleString( "Network connection closed." );
			}
		}
		TGEvent *deleteEvent = new TGEvent;
		deleteEvent->SetEventType( ET_DELETE_OBJECT_PUBLIC );
		deleteEvent->SetDestination( network );
		g_kEventManager.AddEvent( deleteEvent );
		network = NULL;
	}
}

/*
================
ChatObjectClass::Create
================
*/
// FUNCTION: STBC 0x004613f0
ChatObjectClass *ChatObjectClass::Create( char *address ) {
	return new ChatObjectClass( address );
}

/*
================
ChatObjectClass::Disconnect
================
*/
// FUNCTION: STBC 0x00461420
void ChatObjectClass::Disconnect( void ) {
	if ( network != NULL ) {
		network->Disconnect();
	}
}

/*
================
ChatObjectClass::IsChatObjectReady
================
*/
// FUNCTION: STBC 0x00461430
bool ChatObjectClass::IsChatObjectReady( void ) {
	if ( network != NULL ) {
		return network->GetConnectStatus() == TGNETWORK_CONNECTED ? true : false;
	}
	return false;
}

/*
================
ChatObjectClass::GetLocalIPAddress

Prints the network's local address on the console window, when there is
one.
================
*/
// FUNCTION: STBC 0x00461450
void ChatObjectClass::GetLocalIPAddress( void ) {
	if ( network != NULL ) {
		char *address = network->GetLocalIPAddress();
		ConsoleWindow *consoleWindow = (ConsoleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_CONSOLE );
		if ( consoleWindow != NULL ) {
			TGConsole *console = consoleWindow->GetConsole();
			if ( console != NULL ) {
				console->AddConsoleString( address );
			}
		}
	}
}

/*
================
ChatObjectClass::SendChatMessage

Sends the text, with its terminating zero, as a message; true when the
network took it.
================
*/
// FUNCTION: STBC 0x00461490
bool ChatObjectClass::SendChatMessage( char *text ) {
	if ( IsChatObjectReady() ) {
		TGMessage *message = new TGMessage;
		message->SetData( text, strlen( text ) + 1 );
		return network->SendTGMessage( 0, message, 0 ) == 0;
	}
	return false;
}

/*
================
ChatObjectClass::RegisterHandlerNames

The chat's handler methods by their class-qualified names: the received
message, and the opening and closing of the connection.
================
*/
// FUNCTION: STBC 0x00461500
void ChatObjectClass::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ChatObjectClass::ReceiveMessageHandler, "ChatObjectClass :: ReceiveMessageHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ChatObjectClass::ConnectHandler, "ChatObjectClass :: ConnectHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ChatObjectClass::DisconnectHandler, "ChatObjectClass :: DisconnectHandler" );
}

/*
================
ChatObjectClass::RegisterHandlers

Nothing goes in the class's table: the handlers are added for each instance.
================
*/
// FUNCTION: STBC 0x00461540
void ChatObjectClass::RegisterHandlers( void ) {}

/*
================
ChatObjectClass::ReceiveMessageHandler

A chat message came for this chat's network: the console window shows it as
"<player name>: <text>".
================
*/
// FUNCTION: STBC 0x00461550
void ChatObjectClass::ReceiveMessageHandler( TGMessageEvent *event ) {
	if ( event->GetDestination() == network && IsChatObjectReady() ) {
		TGMessage *message = event->GetMessage();
		if ( message->GetType() == TGMESSAGE_TYPE ) {
			int length;
			char *data = message->GetData( &length );
			// BUG: no NULL test: a message from an unknown player reads the name of a NULL player
			char *name = network->GetPlayerList()->GetPlayer( message->GetFromID() )->GetName()->GetCString();
			int size = strlen( name != NULL ? name : "Unknown" );
			if ( data != NULL ) {
				size += length;
			}
			char *line = new char[ size + 3 ];
			line[0] = '\0';
			if ( name != NULL ) {
				strcpy( line, name );
				delete name;
			} else {
				strcpy( line, "Unknown" );
			}
			strcat( line, ": " );
			if ( data != NULL ) {
				strcat( line, data );
			}
			ConsoleWindow *consoleWindow = (ConsoleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_CONSOLE );
			if ( consoleWindow != NULL ) {
				TGConsole *console = consoleWindow->GetConsole();
				if ( console != NULL ) {
					console->AddConsoleString( line );
				}
			}
		}
	}
}

/*
================
ChatObjectClass::ConnectHandler

The connection came up for this chat: the local player joins under the name
"host" or "client", and the console window says so. Only while the flag of
the closing connection is still set, and once per connection.
================
*/
// FUNCTION: STBC 0x004616f0
void ChatObjectClass::ConnectHandler( TGEvent *event ) {
	if ( event->GetDestination() == network && awaitingConnect ) {
		TGString name;
		if ( network->IsHost() ) {
			name.AssignC( "host" );
		} else {
			name.AssignC( "client" );
		}
		network->CreateLocalPlayer( &name );
		awaitingConnect = false;
		ConsoleWindow *consoleWindow = (ConsoleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_CONSOLE );
		if ( consoleWindow != NULL ) {
			TGConsole *console = consoleWindow->GetConsole();
			if ( console != NULL ) {
				console->AddConsoleString( "Network connection completed." );
			}
		}
	}
}

/*
================
ChatObjectClass::DisconnectHandler

The connection closed: the console window says so, and the network the chat
goes over is dropped.
================
*/
// FUNCTION: STBC 0x004617c0
void ChatObjectClass::DisconnectHandler( TGEvent *event ) {
	awaitingConnect = true;
	ConsoleWindow *consoleWindow = (ConsoleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_CONSOLE );
	if ( consoleWindow != NULL ) {
		TGConsole *console = consoleWindow->GetConsole();
		if ( console != NULL ) {
			console->AddConsoleString( "Network connection closed." );
		}
	}
	if ( network != NULL ) {
		delete network;
		network = NULL;
	}
}
