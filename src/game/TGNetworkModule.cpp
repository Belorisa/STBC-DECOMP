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
// FUNCTION: STBC 0x006b2ad0 _$E446
// FUNCTION: STBC 0x006b2af0 _$E445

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
// FUNCTION: STBC 0x006b29d0 _$E85
// FUNCTION: STBC 0x006b29e0 _$E84
// FUNCTION: STBC 0x006b29f0 _$E89
// FUNCTION: STBC 0x006b2a00 _$E88
// FUNCTION: STBC 0x006b2a10 _$E93
// FUNCTION: STBC 0x006b2a20 _$E92
// FUNCTION: STBC 0x006b2a30 _$E97
// FUNCTION: STBC 0x006b2a40 _$E96
// FUNCTION: STBC 0x006b2a50 _$E101
// FUNCTION: STBC 0x006b2a60 _$E100
// FUNCTION: STBC 0x006b2a70 _$E105
// FUNCTION: STBC 0x006b2a80 _$E104
// FUNCTION: STBC 0x006b2a90 _$E127
// FUNCTION: STBC 0x006b2aa0 _$E126
// FUNCTION: STBC 0x006b2ab0 _$E134
// FUNCTION: STBC 0x006b2ac0 _$E133
// FUNCTION: STBC 0x006b2b00 _$E147
// FUNCTION: STBC 0x006b2b10 _$E146
// FUNCTION: STBC 0x006b2b20 _$E152
// FUNCTION: STBC 0x006b2b30 _$E151
// FUNCTION: STBC 0x006b2b40 _$E159
// FUNCTION: STBC 0x006b2b50 _$E158
// FUNCTION: STBC 0x006b2b60 _$E163
// FUNCTION: STBC 0x006b2b70 _$E162
// FUNCTION: STBC 0x006b2b80 _$E167
// FUNCTION: STBC 0x006b2b90 _$E166
// FUNCTION: STBC 0x006b2ba0 _$E174
// FUNCTION: STBC 0x006b2bb0 _$E173
// FUNCTION: STBC 0x006b2bc0 _$E184
// FUNCTION: STBC 0x006b2bd0 _$E183
// FUNCTION: STBC 0x006b2be0 _$E188
// FUNCTION: STBC 0x006b2bf0 _$E187
// FUNCTION: STBC 0x006b2c00 _$E193
// FUNCTION: STBC 0x006b2c10 _$E192
// FUNCTION: STBC 0x006b2c20 _$E205
// FUNCTION: STBC 0x006b2c30 _$E204
// FUNCTION: STBC 0x006b2c40 _$E209
// FUNCTION: STBC 0x006b2c50 _$E208
// FUNCTION: STBC 0x006b2c60 _$E213
// FUNCTION: STBC 0x006b2c70 _$E212
// FUNCTION: STBC 0x006b2c80 _$E220
// FUNCTION: STBC 0x006b2c90 _$E219
// FUNCTION: STBC 0x006b2ca0 _$E224
// FUNCTION: STBC 0x006b2cb0 _$E223
// FUNCTION: STBC 0x006b2cc0 _$E230
// FUNCTION: STBC 0x006b2cd0 _$E229
// FUNCTION: STBC 0x006b2ce0 _$E234
// FUNCTION: STBC 0x006b2cf0 _$E233
// FUNCTION: STBC 0x006b2d00 _$E238
// FUNCTION: STBC 0x006b2d10 _$E237
// FUNCTION: STBC 0x006b2d20 _$E242
// FUNCTION: STBC 0x006b2d30 _$E241
// FUNCTION: STBC 0x006b2d40 _$E246
// FUNCTION: STBC 0x006b2d50 _$E245
// FUNCTION: STBC 0x006b2d60 _$E250
// FUNCTION: STBC 0x006b2d70 _$E249
// FUNCTION: STBC 0x006b2d80 _$E254
// FUNCTION: STBC 0x006b2d90 _$E253
// FUNCTION: STBC 0x006b2da0 _$E258
// FUNCTION: STBC 0x006b2db0 _$E257
// FUNCTION: STBC 0x006b2dc0 _$E262
// FUNCTION: STBC 0x006b2dd0 _$E261
// FUNCTION: STBC 0x006b2de0 _$E266
// FUNCTION: STBC 0x006b2df0 _$E265
// FUNCTION: STBC 0x006b2e00 _$E270
// FUNCTION: STBC 0x006b2e10 _$E269
// FUNCTION: STBC 0x006b2e20 _$E275
// FUNCTION: STBC 0x006b2e30 _$E274
// FUNCTION: STBC 0x006b2e40 _$E279
// FUNCTION: STBC 0x006b2e50 _$E278
// FUNCTION: STBC 0x006b2e60 _$E284
// FUNCTION: STBC 0x006b2e70 _$E283
// FUNCTION: STBC 0x006b2e80 _$E288
// FUNCTION: STBC 0x006b2e90 _$E287
// FUNCTION: STBC 0x006b2ea0 _$E292
// FUNCTION: STBC 0x006b2eb0 _$E291
// FUNCTION: STBC 0x006b2ec0 _$E296
// FUNCTION: STBC 0x006b2ed0 _$E295
// FUNCTION: STBC 0x006b2ee0 _$E300
// FUNCTION: STBC 0x006b2ef0 _$E299
// FUNCTION: STBC 0x006b2f00 _$E305
// FUNCTION: STBC 0x006b2f10 _$E304
// FUNCTION: STBC 0x006b2f20 _$E309
// FUNCTION: STBC 0x006b2f30 _$E308
// FUNCTION: STBC 0x006b2f40 _$E313
// FUNCTION: STBC 0x006b2f50 _$E312
// FUNCTION: STBC 0x006b2f60 _$E317
// FUNCTION: STBC 0x006b2f70 _$E316
// FUNCTION: STBC 0x006b2f80 _$E323
// FUNCTION: STBC 0x006b2f90 _$E322
// FUNCTION: STBC 0x006b2fa0 _$E328
// FUNCTION: STBC 0x006b2fb0 _$E327
// FUNCTION: STBC 0x006b2fc0 _$E333
// FUNCTION: STBC 0x006b2fd0 _$E332
// FUNCTION: STBC 0x006b2fe0 _$E337
// FUNCTION: STBC 0x006b2ff0 _$E336
// FUNCTION: STBC 0x006b3000 _$E342
// FUNCTION: STBC 0x006b3010 _$E341
// FUNCTION: STBC 0x006b3020 _$E346
// FUNCTION: STBC 0x006b3030 _$E345
// FUNCTION: STBC 0x006b3040 _$E350
// FUNCTION: STBC 0x006b3050 _$E349
// FUNCTION: STBC 0x006b3060 _$E355
// FUNCTION: STBC 0x006b3070 _$E354
// FUNCTION: STBC 0x006b3080 _$E359
// FUNCTION: STBC 0x006b3090 _$E358
// FUNCTION: STBC 0x006b30a0 _$E364
// FUNCTION: STBC 0x006b30b0 _$E363
// FUNCTION: STBC 0x006b30c0 _$E368
// FUNCTION: STBC 0x006b30d0 _$E367
// FUNCTION: STBC 0x006b30e0 _$E372
// FUNCTION: STBC 0x006b30f0 _$E371
// FUNCTION: STBC 0x006b3100 _$E377
// FUNCTION: STBC 0x006b3110 _$E376
// FUNCTION: STBC 0x006b3120 _$E382
// FUNCTION: STBC 0x006b3130 _$E381
// FUNCTION: STBC 0x006b3140 _$E386
// FUNCTION: STBC 0x006b3150 _$E385
// FUNCTION: STBC 0x006b3160 _$E390
// FUNCTION: STBC 0x006b3170 _$E389
// FUNCTION: STBC 0x006b3180 _$E394
// FUNCTION: STBC 0x006b3190 _$E393
// FUNCTION: STBC 0x006b31a0 _$E398
// FUNCTION: STBC 0x006b31b0 _$E397
// FUNCTION: STBC 0x006b31c0 _$E402
// FUNCTION: STBC 0x006b31d0 _$E401
// FUNCTION: STBC 0x006b31e0 _$E406
// FUNCTION: STBC 0x006b31f0 _$E405
// FUNCTION: STBC 0x006b3200 _$E410
// FUNCTION: STBC 0x006b3210 _$E409
// FUNCTION: STBC 0x006b3220 _$E414
// FUNCTION: STBC 0x006b3230 _$E413
// FUNCTION: STBC 0x006b3240 _$E419
// FUNCTION: STBC 0x006b3250 _$E418
// FUNCTION: STBC 0x006b3260 _$E423
// FUNCTION: STBC 0x006b3270 _$E422
// FUNCTION: STBC 0x006b3280 _$E428
// FUNCTION: STBC 0x006b3290 _$E427
// FUNCTION: STBC 0x006b32a0 _$E433
// FUNCTION: STBC 0x006b32b0 _$E432

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006b2520 _$E438
// FUNCTION: STBC 0x006b2530 _$E435
// FUNCTION: STBC 0x006b2540 _$E437
// FUNCTION: STBC 0x006b2550 _$E436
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
