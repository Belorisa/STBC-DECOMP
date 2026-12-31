/*
===============================================================================

	TGPlayerList.cpp

===============================================================================
*/

#include <iostream>

#include "TGPlayerList.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bbc30 _$E36
// FUNCTION: STBC 0x006bbc40 _$E33
// FUNCTION: STBC 0x006bbc50 _$E35
// FUNCTION: STBC 0x006bbc60 _$E34
// FUNCTION: STBC 0x006bbc70 _$E42
// FUNCTION: STBC 0x006bbc80 _$E39
// FUNCTION: STBC 0x006bbc90 _$E41
// FUNCTION: STBC 0x006bbca0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bbcb0 _$E76
// FUNCTION: STBC 0x006bbcc0 _$E75
// FUNCTION: STBC 0x006bbcd0 _$E80
// FUNCTION: STBC 0x006bbce0 _$E79
// FUNCTION: STBC 0x006bbcf0 _$E100
// FUNCTION: STBC 0x006bbd00 _$E99
// FUNCTION: STBC 0x006bbd10 _$E104
// FUNCTION: STBC 0x006bbd20 _$E103
// FUNCTION: STBC 0x006bbd30 _$E108
// FUNCTION: STBC 0x006bbd40 _$E107
// FUNCTION: STBC 0x006bbd50 _$E112
// FUNCTION: STBC 0x006bbd60 _$E111
// FUNCTION: STBC 0x006bbd70 _$E118
// FUNCTION: STBC 0x006bbd80 _$E117
// FUNCTION: STBC 0x006bbdc0 _$E129
// FUNCTION: STBC 0x006bbdd0 _$E128
// FUNCTION: STBC 0x006bbde0 _$E143
// FUNCTION: STBC 0x006bbdf0 _$E142
// FUNCTION: STBC 0x006bbe00 _$E148
// FUNCTION: STBC 0x006bbe10 _$E147
// FUNCTION: STBC 0x006bbe20 _$E157
// FUNCTION: STBC 0x006bbe30 _$E156
// FUNCTION: STBC 0x006bbe40 _$E161
// FUNCTION: STBC 0x006bbe50 _$E160
// FUNCTION: STBC 0x006bbe60 _$E168
// FUNCTION: STBC 0x006bbe70 _$E167
// FUNCTION: STBC 0x006bbe80 _$E175
// FUNCTION: STBC 0x006bbe90 _$E174
// FUNCTION: STBC 0x006bbea0 _$E185
// FUNCTION: STBC 0x006bbeb0 _$E184
// FUNCTION: STBC 0x006bbec0 _$E189
// FUNCTION: STBC 0x006bbed0 _$E188
// FUNCTION: STBC 0x006bbee0 _$E194
// FUNCTION: STBC 0x006bbef0 _$E193
// FUNCTION: STBC 0x006bbf00 _$E199
// FUNCTION: STBC 0x006bbf10 _$E198
// FUNCTION: STBC 0x006bbf20 _$E208
// FUNCTION: STBC 0x006bbf30 _$E207
// FUNCTION: STBC 0x006bbf40 _$E212
// FUNCTION: STBC 0x006bbf50 _$E211
// FUNCTION: STBC 0x006bbf60 _$E219
// FUNCTION: STBC 0x006bbf70 _$E218
// FUNCTION: STBC 0x006bbf80 _$E223
// FUNCTION: STBC 0x006bbf90 _$E222
// FUNCTION: STBC 0x006bbfa0 _$E229
// FUNCTION: STBC 0x006bbfb0 _$E228
// FUNCTION: STBC 0x006bbfc0 _$E233
// FUNCTION: STBC 0x006bbfd0 _$E232
// FUNCTION: STBC 0x006bbfe0 _$E237
// FUNCTION: STBC 0x006bbff0 _$E236
// FUNCTION: STBC 0x006bc000 _$E241
// FUNCTION: STBC 0x006bc010 _$E240
// FUNCTION: STBC 0x006bc020 _$E245
// FUNCTION: STBC 0x006bc030 _$E244
// FUNCTION: STBC 0x006bc040 _$E249
// FUNCTION: STBC 0x006bc050 _$E248
// FUNCTION: STBC 0x006bc060 _$E253
// FUNCTION: STBC 0x006bc070 _$E252
// FUNCTION: STBC 0x006bc080 _$E257
// FUNCTION: STBC 0x006bc090 _$E256
// FUNCTION: STBC 0x006bc0a0 _$E261
// FUNCTION: STBC 0x006bc0b0 _$E260
// FUNCTION: STBC 0x006bc0c0 _$E265
// FUNCTION: STBC 0x006bc0d0 _$E264
// FUNCTION: STBC 0x006bc0e0 _$E270
// FUNCTION: STBC 0x006bc0f0 _$E269
// FUNCTION: STBC 0x006bc100 _$E275
// FUNCTION: STBC 0x006bc110 _$E274
// FUNCTION: STBC 0x006bc120 _$E279
// FUNCTION: STBC 0x006bc130 _$E278
// FUNCTION: STBC 0x006bc140 _$E284
// FUNCTION: STBC 0x006bc150 _$E283
// FUNCTION: STBC 0x006bc160 _$E288
// FUNCTION: STBC 0x006bc170 _$E287
// FUNCTION: STBC 0x006bc180 _$E292
// FUNCTION: STBC 0x006bc190 _$E291
// FUNCTION: STBC 0x006bc1a0 _$E296
// FUNCTION: STBC 0x006bc1b0 _$E295
// FUNCTION: STBC 0x006bc1c0 _$E300
// FUNCTION: STBC 0x006bc1d0 _$E299
// FUNCTION: STBC 0x006bc1e0 _$E305
// FUNCTION: STBC 0x006bc1f0 _$E304
// FUNCTION: STBC 0x006bc200 _$E309
// FUNCTION: STBC 0x006bc210 _$E308
// FUNCTION: STBC 0x006bc220 _$E313
// FUNCTION: STBC 0x006bc230 _$E312
// FUNCTION: STBC 0x006bc240 _$E317
// FUNCTION: STBC 0x006bc250 _$E316
// FUNCTION: STBC 0x006bc260 _$E323
// FUNCTION: STBC 0x006bc270 _$E322
// FUNCTION: STBC 0x006bc280 _$E328
// FUNCTION: STBC 0x006bc290 _$E327
// FUNCTION: STBC 0x006bc2a0 _$E333
// FUNCTION: STBC 0x006bc2b0 _$E332
// FUNCTION: STBC 0x006bc2c0 _$E337
// FUNCTION: STBC 0x006bc2d0 _$E336
// FUNCTION: STBC 0x006bc2e0 _$E342
// FUNCTION: STBC 0x006bc2f0 _$E341
// FUNCTION: STBC 0x006bc300 _$E346
// FUNCTION: STBC 0x006bc310 _$E345
// FUNCTION: STBC 0x006bc320 _$E350
// FUNCTION: STBC 0x006bc330 _$E349
// FUNCTION: STBC 0x006bc340 _$E355
// FUNCTION: STBC 0x006bc350 _$E354
// FUNCTION: STBC 0x006bc360 _$E359
// FUNCTION: STBC 0x006bc370 _$E358
// FUNCTION: STBC 0x006bc380 _$E364
// FUNCTION: STBC 0x006bc390 _$E363
// FUNCTION: STBC 0x006bc3a0 _$E368
// FUNCTION: STBC 0x006bc3b0 _$E367
// FUNCTION: STBC 0x006bc3c0 _$E372
// FUNCTION: STBC 0x006bc3d0 _$E371
// FUNCTION: STBC 0x006bc3e0 _$E377
// FUNCTION: STBC 0x006bc3f0 _$E376
// FUNCTION: STBC 0x006bc400 _$E382
// FUNCTION: STBC 0x006bc410 _$E381
// FUNCTION: STBC 0x006bc420 _$E386
// FUNCTION: STBC 0x006bc430 _$E385
// FUNCTION: STBC 0x006bc440 _$E390
// FUNCTION: STBC 0x006bc450 _$E389
// FUNCTION: STBC 0x006bc460 _$E395
// FUNCTION: STBC 0x006bc470 _$E394
// FUNCTION: STBC 0x006bc480 _$E399
// FUNCTION: STBC 0x006bc490 _$E398
// FUNCTION: STBC 0x006bc4a0 _$E403
// FUNCTION: STBC 0x006bc4b0 _$E402
// FUNCTION: STBC 0x006bc4c0 _$E407
// FUNCTION: STBC 0x006bc4d0 _$E406
// FUNCTION: STBC 0x006bc4e0 _$E411
// FUNCTION: STBC 0x006bc4f0 _$E410
// FUNCTION: STBC 0x006bc500 _$E420
// FUNCTION: STBC 0x006bc510 _$E419
// FUNCTION: STBC 0x006bc520 _$E425
// FUNCTION: STBC 0x006bc530 _$E424
// FUNCTION: STBC 0x006bc540 _$E429
// FUNCTION: STBC 0x006bc550 _$E428
// FUNCTION: STBC 0x006bc560 _$E434
// FUNCTION: STBC 0x006bc570 _$E433
// FUNCTION: STBC 0x006bc580 _$E439
// FUNCTION: STBC 0x006bc590 _$E438

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bbd90 _$E449
// FUNCTION: STBC 0x006bbdb0 _$E448

/*
================
TGPlayerList::TGPlayerList
================
*/
// FUNCTION: STBC 0x006bb990
TGPlayerList::TGPlayerList( void ) {
}

/*
================
TGPlayerList::GetPlayerAtIndex

NULL past the end.
================
*/
// FUNCTION: STBC 0x006bb9b0 ?GetPlayerAtIndex@TGPlayerList@@QAEPAVTGNetPlayer@@H@Z
TGNetPlayer *TGPlayerList::GetPlayerAtIndex( int index ) {
	if ( index < players.GetCount() ) {
		return players.GetItems()[index];
	}
	return NULL;
}

/*
================
TGPlayerList::GetPlayerFromAddress

The first player with the address; NULL when there is none.
================
*/
// FUNCTION: STBC 0x006bb9d0 ?GetPlayerFromAddress@TGPlayerList@@QAEPAVTGNetPlayer@@H@Z
TGNetPlayer *TGPlayerList::GetPlayerFromAddress( int address ) {
	int count = players.GetCount();
	TGNetPlayer **items = players.GetItems();
	for ( int i = 0; i < count; i++ ) {
		if ( items[i]->address == address ) {
			return items[i];
		}
	}
	return NULL;
}

/*
================
TGPlayerList::ChangePlayerNetID

Gives the player of the address a new net ID and puts it in its new place in
the array.
================
*/
// FUNCTION: STBC 0x006bba10 ?ChangePlayerNetID@TGPlayerList@@QAE_NHH@Z
bool TGPlayerList::ChangePlayerNetID( int address, int netID ) {
	TGNetPlayer *player = GetPlayerFromAddress( address );
	if ( player != NULL ) {
		// BUG: the index is not tested; a missing net ID would remove element -1
		players.RemoveAt( players.Find( player->netID ) );
		player->netID = netID;
		players.Insert( player );
		return true;
	}
	return false;
}

/*
================
TGPlayerList::DeletePlayerByAddress

Deletes the player of the address.
================
*/
// FUNCTION: STBC 0x006bbb80 ?DeletePlayerByAddress@TGPlayerList@@QAEXH@Z
void TGPlayerList::DeletePlayerByAddress( int address ) {
	TGNetPlayer *player = GetPlayerFromAddress( address );
	if ( player != NULL ) {
		// BUG: the index is not tested; a missing net ID would delete element -1
		DeletePlayerAtIndex( players.Find( player->netID ) );
	}
}
