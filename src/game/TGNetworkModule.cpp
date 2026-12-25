/*
===============================================================================

	TGNetworkModule.cpp

===============================================================================
*/

#include <iostream>
#include "TGEventHandlerTable.h"
#include "TGGameSpyEvent.h"
#include "TGMessageEvent.h"
#include "TGNetwork.h"
#include "TGNetworkModule.h"
#include "TGObject.h"
#include "TGPlayerEvent.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006b2ad0 _$E430
// FUNCTION: STBC 0x006b2af0 _$E429

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006b2950 _$E32
// FUNCTION: STBC 0x006b2960 _$E29
// FUNCTION: STBC 0x006b2970 _$E31
// FUNCTION: STBC 0x006b2980 _$E30
// FUNCTION: STBC 0x006b2990 _$E38
// FUNCTION: STBC 0x006b29a0 _$E35
// FUNCTION: STBC 0x006b29b0 _$E37
// FUNCTION: STBC 0x006b29c0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006b29d0 _$E69
// FUNCTION: STBC 0x006b29e0 _$E68
// FUNCTION: STBC 0x006b29f0 _$E73
// FUNCTION: STBC 0x006b2a00 _$E72
// FUNCTION: STBC 0x006b2a10 _$E77
// FUNCTION: STBC 0x006b2a20 _$E76
// FUNCTION: STBC 0x006b2a30 _$E81
// FUNCTION: STBC 0x006b2a40 _$E80
// FUNCTION: STBC 0x006b2a50 _$E85
// FUNCTION: STBC 0x006b2a60 _$E84
// FUNCTION: STBC 0x006b2a70 _$E89
// FUNCTION: STBC 0x006b2a80 _$E88
// FUNCTION: STBC 0x006b2a90 _$E111
// FUNCTION: STBC 0x006b2aa0 _$E110
// FUNCTION: STBC 0x006b2ab0 _$E118
// FUNCTION: STBC 0x006b2ac0 _$E117
// FUNCTION: STBC 0x006b2b00 _$E131
// FUNCTION: STBC 0x006b2b10 _$E130
// FUNCTION: STBC 0x006b2b20 _$E136
// FUNCTION: STBC 0x006b2b30 _$E135
// FUNCTION: STBC 0x006b2b40 _$E223
// FUNCTION: STBC 0x006b2b50 _$E222
// FUNCTION: STBC 0x006b2b60 _$E227
// FUNCTION: STBC 0x006b2b70 _$E226
// FUNCTION: STBC 0x006b2b80 _$E231
// FUNCTION: STBC 0x006b2b90 _$E230
// FUNCTION: STBC 0x006b2ba0 _$E238
// FUNCTION: STBC 0x006b2bb0 _$E237
// FUNCTION: STBC 0x006b2bc0 _$E260
// FUNCTION: STBC 0x006b2bd0 _$E259
// FUNCTION: STBC 0x006b2be0 _$E264
// FUNCTION: STBC 0x006b2bf0 _$E263
// FUNCTION: STBC 0x006b2c00 _$E141
// FUNCTION: STBC 0x006b2c10 _$E140
// FUNCTION: STBC 0x006b2c20 _$E249
// FUNCTION: STBC 0x006b2c30 _$E248
// FUNCTION: STBC 0x006b2c40 _$E253
// FUNCTION: STBC 0x006b2c50 _$E252
// FUNCTION: STBC 0x006b2c60 _$E276
// FUNCTION: STBC 0x006b2c70 _$E275
// FUNCTION: STBC 0x006b2c80 _$E283
// FUNCTION: STBC 0x006b2c90 _$E282
// FUNCTION: STBC 0x006b2ca0 _$E323
// FUNCTION: STBC 0x006b2cb0 _$E322
// FUNCTION: STBC 0x006b2cc0 _$E329
// FUNCTION: STBC 0x006b2cd0 _$E328
// FUNCTION: STBC 0x006b2ce0 _$E268
// FUNCTION: STBC 0x006b2cf0 _$E267
// FUNCTION: STBC 0x006b2d00 _$E272
// FUNCTION: STBC 0x006b2d10 _$E271
// FUNCTION: STBC 0x006b2d20 _$E287
// FUNCTION: STBC 0x006b2d30 _$E286
// FUNCTION: STBC 0x006b2d40 _$E291
// FUNCTION: STBC 0x006b2d50 _$E290
// FUNCTION: STBC 0x006b2d60 _$E295
// FUNCTION: STBC 0x006b2d70 _$E294
// FUNCTION: STBC 0x006b2d80 _$E299
// FUNCTION: STBC 0x006b2d90 _$E298
// FUNCTION: STBC 0x006b2da0 _$E303
// FUNCTION: STBC 0x006b2db0 _$E302
// FUNCTION: STBC 0x006b2dc0 _$E307
// FUNCTION: STBC 0x006b2dd0 _$E306
// FUNCTION: STBC 0x006b2de0 _$E311
// FUNCTION: STBC 0x006b2df0 _$E310
// FUNCTION: STBC 0x006b2e00 _$E315
// FUNCTION: STBC 0x006b2e10 _$E314
// FUNCTION: STBC 0x006b2e20 _$E146
// FUNCTION: STBC 0x006b2e30 _$E145
// FUNCTION: STBC 0x006b2e40 _$E319
// FUNCTION: STBC 0x006b2e50 _$E318
// FUNCTION: STBC 0x006b2e60 _$E151
// FUNCTION: STBC 0x006b2e70 _$E150
// FUNCTION: STBC 0x006b2e80 _$E333
// FUNCTION: STBC 0x006b2e90 _$E332
// FUNCTION: STBC 0x006b2ea0 _$E337
// FUNCTION: STBC 0x006b2eb0 _$E336
// FUNCTION: STBC 0x006b2ec0 _$E341
// FUNCTION: STBC 0x006b2ed0 _$E340
// FUNCTION: STBC 0x006b2ee0 _$E345
// FUNCTION: STBC 0x006b2ef0 _$E344
// FUNCTION: STBC 0x006b2f00 _$E160
// FUNCTION: STBC 0x006b2f10 _$E159
// FUNCTION: STBC 0x006b2f20 _$E349
// FUNCTION: STBC 0x006b2f30 _$E348
// FUNCTION: STBC 0x006b2f40 _$E353
// FUNCTION: STBC 0x006b2f50 _$E352
// FUNCTION: STBC 0x006b2f60 _$E357
// FUNCTION: STBC 0x006b2f70 _$E356
// FUNCTION: STBC 0x006b2f80 _$E166
// FUNCTION: STBC 0x006b2f90 _$E165
// FUNCTION: STBC 0x006b2fa0 _$E171
// FUNCTION: STBC 0x006b2fb0 _$E170
// FUNCTION: STBC 0x006b2fc0 _$E181
// FUNCTION: STBC 0x006b2fd0 _$E180
// FUNCTION: STBC 0x006b2fe0 _$E361
// FUNCTION: STBC 0x006b2ff0 _$E360
// FUNCTION: STBC 0x006b3000 _$E186
// FUNCTION: STBC 0x006b3010 _$E185
// FUNCTION: STBC 0x006b3020 _$E365
// FUNCTION: STBC 0x006b3030 _$E364
// FUNCTION: STBC 0x006b3040 _$E369
// FUNCTION: STBC 0x006b3050 _$E368
// FUNCTION: STBC 0x006b3060 _$E191
// FUNCTION: STBC 0x006b3070 _$E190
// FUNCTION: STBC 0x006b3080 _$E373
// FUNCTION: STBC 0x006b3090 _$E372
// FUNCTION: STBC 0x006b30a0 _$E176
// FUNCTION: STBC 0x006b30b0 _$E175
// FUNCTION: STBC 0x006b30c0 _$E377
// FUNCTION: STBC 0x006b30d0 _$E376
// FUNCTION: STBC 0x006b30e0 _$E381
// FUNCTION: STBC 0x006b30f0 _$E380
// FUNCTION: STBC 0x006b3100 _$E196
// FUNCTION: STBC 0x006b3110 _$E195
// FUNCTION: STBC 0x006b3120 _$E201
// FUNCTION: STBC 0x006b3130 _$E200
// FUNCTION: STBC 0x006b3140 _$E385
// FUNCTION: STBC 0x006b3150 _$E384
// FUNCTION: STBC 0x006b3160 _$E389
// FUNCTION: STBC 0x006b3170 _$E388
// FUNCTION: STBC 0x006b3180 _$E393
// FUNCTION: STBC 0x006b3190 _$E392
// FUNCTION: STBC 0x006b31a0 _$E397
// FUNCTION: STBC 0x006b31b0 _$E396
// FUNCTION: STBC 0x006b31c0 _$E401
// FUNCTION: STBC 0x006b31d0 _$E400
// FUNCTION: STBC 0x006b31e0 _$E405
// FUNCTION: STBC 0x006b31f0 _$E404
// FUNCTION: STBC 0x006b3200 _$E409
// FUNCTION: STBC 0x006b3210 _$E408
// FUNCTION: STBC 0x006b3220 _$E413
// FUNCTION: STBC 0x006b3230 _$E412
// FUNCTION: STBC 0x006b3240 _$E206
// FUNCTION: STBC 0x006b3250 _$E205
// FUNCTION: STBC 0x006b3260 _$E417
// FUNCTION: STBC 0x006b3270 _$E416
// FUNCTION: STBC 0x006b3280 _$E211
// FUNCTION: STBC 0x006b3290 _$E210
// FUNCTION: STBC 0x006b32a0 _$E216
// FUNCTION: STBC 0x006b32b0 _$E215

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006b2520 _$E422
// FUNCTION: STBC 0x006b2530 _$E419
// FUNCTION: STBC 0x006b2540 _$E421
// FUNCTION: STBC 0x006b2550 _$E420
// DATA: STBC 0x00995d68
TGNetworkModule networkModule;		// invented name

/*
================
TGNetworkModule::Initialize

The startup: the classes and the handler names.
================
*/
// FUNCTION: STBC 0x006b2590
void TGNetworkModule::Initialize( void ) {
	RegisterClasses();
	RegisterHandlerNames();
}

/*
================
TGNetworkModule::Load

At each game load: the network's handlers.
================
*/
// FUNCTION: STBC 0x006b25b0
void TGNetworkModule::Load( void ) {
	RegisterHandlers();
}

/*
================
TGNetworkModule::Unload

The list of networks lets them go; the networks themselves are not
deleted.
================
*/
// FUNCTION: STBC 0x006b25c0
void TGNetworkModule::Unload( void ) {
	TGNetwork::GetTGNetworkList()->RemoveAll();
}

/*
================
TGNetworkModule::Terminate

Nothing to do at the shutdown.
================
*/
// FUNCTION: STBC 0x006b2610
void TGNetworkModule::Terminate( void ) {
}

/*
================
TGNetworkModule::Update

Each frame every network sends, receives and hands out its messages.
================
*/
// FUNCTION: STBC 0x006b2620
void TGNetworkModule::Update( void ) {
	TGNetworkListType *networks = TGNetwork::GetTGNetworkList();
	for ( TGNetwork *network = networks->GetFirst(); network != NULL; network = networks->GetNext() ) {
		network->Update();
	}
}

/*
================
TGNetworkModule::RegisterClasses

Each class's creator; the network's handler table takes
TGEventHandlerObject's as its parent and joins the array of the class
tables.
================
*/
// FUNCTION: STBC 0x006b2670
void TGNetworkModule::RegisterClasses( void ) {
	TGObject::RegisterCreator( CT_NETWORK, CreateTGNetwork );
	TGNetwork::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
	TGEventHandlerObject::classTables.Add( TGNetwork::GetClassTable() );

	TGObject::RegisterCreator( CT_MESSAGE_EVENT, CreateTGMessageEvent );
	TGObject::RegisterCreator( CT_PLAYER_EVENT, CreateTGPlayerEvent );
	TGObject::RegisterCreator( CT_GAMESPY_EVENT, CreateTGGameSpyEvent );
}

/*
================
TGNetworkModule::RegisterHandlerNames

Files the names of the network's handlers.
================
*/
// FUNCTION: STBC 0x006b2930
void TGNetworkModule::RegisterHandlerNames( void ) {
	TGNetwork::RegisterHandlers();
}

/*
================
TGNetworkModule::RegisterHandlers

Adds the network's handlers to its class table.
================
*/
// FUNCTION: STBC 0x006b2940
void TGNetworkModule::RegisterHandlers( void ) {
	TGNetwork::AddClassHandlers();
}

/*
================
TGNetworkModule::CreateTGNetwork
================
*/
// FUNCTION: STBC 0x006b32c0
TGObject *TGNetworkModule::CreateTGNetwork( long id ) {
	return new TGNetwork( id );
}

/*
================
TGNetworkModule::CreateTGMessageEvent
================
*/
// FUNCTION: STBC 0x006b35c0
TGObject *TGNetworkModule::CreateTGMessageEvent( long id ) {
	return new TGMessageEvent( id );
}

/*
================
TGNetworkModule::CreateTGPlayerEvent
================
*/
// FUNCTION: STBC 0x006b36b0
TGObject *TGNetworkModule::CreateTGPlayerEvent( long id ) {
	return new TGPlayerEvent( id );
}

/*
================
TGNetworkModule::CreateTGGameSpyEvent
================
*/
// FUNCTION: STBC 0x006b37a0
TGObject *TGNetworkModule::CreateTGGameSpyEvent( long id ) {
	return new TGGameSpyEvent( id );
}
