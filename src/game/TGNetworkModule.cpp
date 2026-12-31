/*
===============================================================================

	TGNetworkModule.cpp

===============================================================================
*/

#include <iostream>
#include "TGEventHandlerTable.h"
#include "TGGameSpyEvent.h"
// The class's body: this unit's copy of ~TGLinkedList<TGMessage> (0x6B3400, between
// TGNetwork's constructor 0x6B3300 and ~TGPlayerList 0x6B3450) calls TGMessage's destructor.
#include "TGMessage.h"
#include "TGMessageEvent.h"
#include "TGNetwork.h"
#include "TGNetworkModule.h"
#include "TGObject.h"
#include "TGPlayerEvent.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006b2ad0 _$E471
// FUNCTION: STBC 0x006b2af0 _$E470

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006b2950 _$E36
// FUNCTION: STBC 0x006b2960 _$E33
// FUNCTION: STBC 0x006b2970 _$E35
// FUNCTION: STBC 0x006b2980 _$E34
// FUNCTION: STBC 0x006b2990 _$E42
// FUNCTION: STBC 0x006b29a0 _$E39
// FUNCTION: STBC 0x006b29b0 _$E41
// FUNCTION: STBC 0x006b29c0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006b29d0 _$E93
// FUNCTION: STBC 0x006b29e0 _$E92
// FUNCTION: STBC 0x006b29f0 _$E97
// FUNCTION: STBC 0x006b2a00 _$E96
// FUNCTION: STBC 0x006b2a10 _$E117
// FUNCTION: STBC 0x006b2a20 _$E116
// FUNCTION: STBC 0x006b2a30 _$E121
// FUNCTION: STBC 0x006b2a40 _$E120
// FUNCTION: STBC 0x006b2a50 _$E125
// FUNCTION: STBC 0x006b2a60 _$E124
// FUNCTION: STBC 0x006b2a70 _$E129
// FUNCTION: STBC 0x006b2a80 _$E128
// FUNCTION: STBC 0x006b2a90 _$E135
// FUNCTION: STBC 0x006b2aa0 _$E134
// FUNCTION: STBC 0x006b2ab0 _$E146
// FUNCTION: STBC 0x006b2ac0 _$E145
// FUNCTION: STBC 0x006b2b00 _$E160
// FUNCTION: STBC 0x006b2b10 _$E159
// FUNCTION: STBC 0x006b2b20 _$E165
// FUNCTION: STBC 0x006b2b30 _$E164
// FUNCTION: STBC 0x006b2b40 _$E174
// FUNCTION: STBC 0x006b2b50 _$E173
// FUNCTION: STBC 0x006b2b60 _$E178
// FUNCTION: STBC 0x006b2b70 _$E177
// FUNCTION: STBC 0x006b2b80 _$E185
// FUNCTION: STBC 0x006b2b90 _$E184
// FUNCTION: STBC 0x006b2ba0 _$E192
// FUNCTION: STBC 0x006b2bb0 _$E191
// FUNCTION: STBC 0x006b2bc0 _$E202
// FUNCTION: STBC 0x006b2bd0 _$E201
// FUNCTION: STBC 0x006b2be0 _$E206
// FUNCTION: STBC 0x006b2bf0 _$E205
// FUNCTION: STBC 0x006b2c00 _$E211
// FUNCTION: STBC 0x006b2c10 _$E210
// FUNCTION: STBC 0x006b2c20 _$E216
// FUNCTION: STBC 0x006b2c30 _$E215
// FUNCTION: STBC 0x006b2c40 _$E225
// FUNCTION: STBC 0x006b2c50 _$E224
// FUNCTION: STBC 0x006b2c60 _$E229
// FUNCTION: STBC 0x006b2c70 _$E228
// FUNCTION: STBC 0x006b2c80 _$E236
// FUNCTION: STBC 0x006b2c90 _$E235
// FUNCTION: STBC 0x006b2ca0 _$E240
// FUNCTION: STBC 0x006b2cb0 _$E239
// FUNCTION: STBC 0x006b2cc0 _$E246
// FUNCTION: STBC 0x006b2cd0 _$E245
// FUNCTION: STBC 0x006b2ce0 _$E250
// FUNCTION: STBC 0x006b2cf0 _$E249
// FUNCTION: STBC 0x006b2d00 _$E254
// FUNCTION: STBC 0x006b2d10 _$E253
// FUNCTION: STBC 0x006b2d20 _$E258
// FUNCTION: STBC 0x006b2d30 _$E257
// FUNCTION: STBC 0x006b2d40 _$E262
// FUNCTION: STBC 0x006b2d50 _$E261
// FUNCTION: STBC 0x006b2d60 _$E266
// FUNCTION: STBC 0x006b2d70 _$E265
// FUNCTION: STBC 0x006b2d80 _$E270
// FUNCTION: STBC 0x006b2d90 _$E269
// FUNCTION: STBC 0x006b2da0 _$E274
// FUNCTION: STBC 0x006b2db0 _$E273
// FUNCTION: STBC 0x006b2dc0 _$E278
// FUNCTION: STBC 0x006b2dd0 _$E277
// FUNCTION: STBC 0x006b2de0 _$E282
// FUNCTION: STBC 0x006b2df0 _$E281
// FUNCTION: STBC 0x006b2e00 _$E287
// FUNCTION: STBC 0x006b2e10 _$E286
// FUNCTION: STBC 0x006b2e20 _$E292
// FUNCTION: STBC 0x006b2e30 _$E291
// FUNCTION: STBC 0x006b2e40 _$E296
// FUNCTION: STBC 0x006b2e50 _$E295
// FUNCTION: STBC 0x006b2e60 _$E301
// FUNCTION: STBC 0x006b2e70 _$E300
// FUNCTION: STBC 0x006b2e80 _$E305
// FUNCTION: STBC 0x006b2e90 _$E304
// FUNCTION: STBC 0x006b2ea0 _$E309
// FUNCTION: STBC 0x006b2eb0 _$E308
// FUNCTION: STBC 0x006b2ec0 _$E313
// FUNCTION: STBC 0x006b2ed0 _$E312
// FUNCTION: STBC 0x006b2ee0 _$E317
// FUNCTION: STBC 0x006b2ef0 _$E316
// FUNCTION: STBC 0x006b2f00 _$E322
// FUNCTION: STBC 0x006b2f10 _$E321
// FUNCTION: STBC 0x006b2f20 _$E326
// FUNCTION: STBC 0x006b2f30 _$E325
// FUNCTION: STBC 0x006b2f40 _$E330
// FUNCTION: STBC 0x006b2f50 _$E329
// FUNCTION: STBC 0x006b2f60 _$E334
// FUNCTION: STBC 0x006b2f70 _$E333
// FUNCTION: STBC 0x006b2f80 _$E340
// FUNCTION: STBC 0x006b2f90 _$E339
// FUNCTION: STBC 0x006b2fa0 _$E345
// FUNCTION: STBC 0x006b2fb0 _$E344
// FUNCTION: STBC 0x006b2fc0 _$E350
// FUNCTION: STBC 0x006b2fd0 _$E349
// FUNCTION: STBC 0x006b2fe0 _$E354
// FUNCTION: STBC 0x006b2ff0 _$E353
// FUNCTION: STBC 0x006b3000 _$E359
// FUNCTION: STBC 0x006b3010 _$E358
// FUNCTION: STBC 0x006b3020 _$E363
// FUNCTION: STBC 0x006b3030 _$E362
// FUNCTION: STBC 0x006b3040 _$E367
// FUNCTION: STBC 0x006b3050 _$E366
// FUNCTION: STBC 0x006b3060 _$E372
// FUNCTION: STBC 0x006b3070 _$E371
// FUNCTION: STBC 0x006b3080 _$E376
// FUNCTION: STBC 0x006b3090 _$E375
// FUNCTION: STBC 0x006b30a0 _$E381
// FUNCTION: STBC 0x006b30b0 _$E380
// FUNCTION: STBC 0x006b30c0 _$E385
// FUNCTION: STBC 0x006b30d0 _$E384
// FUNCTION: STBC 0x006b30e0 _$E389
// FUNCTION: STBC 0x006b30f0 _$E388
// FUNCTION: STBC 0x006b3100 _$E394
// FUNCTION: STBC 0x006b3110 _$E393
// FUNCTION: STBC 0x006b3120 _$E399
// FUNCTION: STBC 0x006b3130 _$E398
// FUNCTION: STBC 0x006b3140 _$E403
// FUNCTION: STBC 0x006b3150 _$E402
// FUNCTION: STBC 0x006b3160 _$E407
// FUNCTION: STBC 0x006b3170 _$E406
// FUNCTION: STBC 0x006b3180 _$E412
// FUNCTION: STBC 0x006b3190 _$E411
// FUNCTION: STBC 0x006b31a0 _$E416
// FUNCTION: STBC 0x006b31b0 _$E415
// FUNCTION: STBC 0x006b31c0 _$E420
// FUNCTION: STBC 0x006b31d0 _$E419
// FUNCTION: STBC 0x006b31e0 _$E424
// FUNCTION: STBC 0x006b31f0 _$E423
// FUNCTION: STBC 0x006b3200 _$E428
// FUNCTION: STBC 0x006b3210 _$E427
// FUNCTION: STBC 0x006b3220 _$E437
// FUNCTION: STBC 0x006b3230 _$E436
// FUNCTION: STBC 0x006b3240 _$E442
// FUNCTION: STBC 0x006b3250 _$E441
// FUNCTION: STBC 0x006b3260 _$E446
// FUNCTION: STBC 0x006b3270 _$E445
// FUNCTION: STBC 0x006b3280 _$E451
// FUNCTION: STBC 0x006b3290 _$E450
// FUNCTION: STBC 0x006b32a0 _$E456
// FUNCTION: STBC 0x006b32b0 _$E455

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006b2520 _$E461
// FUNCTION: STBC 0x006b2530 _$E458
// FUNCTION: STBC 0x006b2540 _$E460
// FUNCTION: STBC 0x006b2550 _$E459
// DATA: STBC 0x00995d68
TGNetworkModule g_kTGNetworkModule;		// g_k and the class's name, which fits retail's .bss order

/*
================
TGNetworkModule::TGNetworkModule
================
*/
// FUNCTION: STBC 0x006b2570
TGNetworkModule::TGNetworkModule( void ) : TGModule( 0x80000000 ) {
}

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
