/*
===============================================================================

	TGPlayerList.cpp

===============================================================================
*/

#include <iostream>

#include "TGPlayerList.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bbc30 _$E32
// FUNCTION: STBC 0x006bbc40 _$E29
// FUNCTION: STBC 0x006bbc50 _$E31
// FUNCTION: STBC 0x006bbc60 _$E30
// FUNCTION: STBC 0x006bbc70 _$E38
// FUNCTION: STBC 0x006bbc80 _$E35
// FUNCTION: STBC 0x006bbc90 _$E37
// FUNCTION: STBC 0x006bbca0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bbcb0 _$E53
// FUNCTION: STBC 0x006bbcc0 _$E52
// FUNCTION: STBC 0x006bbcd0 _$E57
// FUNCTION: STBC 0x006bbce0 _$E56
// FUNCTION: STBC 0x006bbcf0 _$E61
// FUNCTION: STBC 0x006bbd00 _$E60
// FUNCTION: STBC 0x006bbd10 _$E65
// FUNCTION: STBC 0x006bbd20 _$E64
// FUNCTION: STBC 0x006bbd30 _$E69
// FUNCTION: STBC 0x006bbd40 _$E68
// FUNCTION: STBC 0x006bbd50 _$E73
// FUNCTION: STBC 0x006bbd60 _$E72
// FUNCTION: STBC 0x006bbd70 _$E95
// FUNCTION: STBC 0x006bbd80 _$E94
// FUNCTION: STBC 0x006bbdc0 _$E102
// FUNCTION: STBC 0x006bbdd0 _$E101
// FUNCTION: STBC 0x006bbde0 _$E115
// FUNCTION: STBC 0x006bbdf0 _$E114
// FUNCTION: STBC 0x006bbe00 _$E120
// FUNCTION: STBC 0x006bbe10 _$E119
// FUNCTION: STBC 0x006bbe20 _$E207
// FUNCTION: STBC 0x006bbe30 _$E206
// FUNCTION: STBC 0x006bbe40 _$E211
// FUNCTION: STBC 0x006bbe50 _$E210
// FUNCTION: STBC 0x006bbe60 _$E215
// FUNCTION: STBC 0x006bbe70 _$E214
// FUNCTION: STBC 0x006bbe80 _$E222
// FUNCTION: STBC 0x006bbe90 _$E221
// FUNCTION: STBC 0x006bbea0 _$E244
// FUNCTION: STBC 0x006bbeb0 _$E243
// FUNCTION: STBC 0x006bbec0 _$E248
// FUNCTION: STBC 0x006bbed0 _$E247
// FUNCTION: STBC 0x006bbee0 _$E125
// FUNCTION: STBC 0x006bbef0 _$E124
// FUNCTION: STBC 0x006bbf00 _$E233
// FUNCTION: STBC 0x006bbf10 _$E232
// FUNCTION: STBC 0x006bbf20 _$E237
// FUNCTION: STBC 0x006bbf30 _$E236
// FUNCTION: STBC 0x006bbf40 _$E260
// FUNCTION: STBC 0x006bbf50 _$E259
// FUNCTION: STBC 0x006bbf60 _$E267
// FUNCTION: STBC 0x006bbf70 _$E266
// FUNCTION: STBC 0x006bbf80 _$E307
// FUNCTION: STBC 0x006bbf90 _$E306
// FUNCTION: STBC 0x006bbfa0 _$E313
// FUNCTION: STBC 0x006bbfb0 _$E312
// FUNCTION: STBC 0x006bbfc0 _$E252
// FUNCTION: STBC 0x006bbfd0 _$E251
// FUNCTION: STBC 0x006bbfe0 _$E256
// FUNCTION: STBC 0x006bbff0 _$E255
// FUNCTION: STBC 0x006bc000 _$E271
// FUNCTION: STBC 0x006bc010 _$E270
// FUNCTION: STBC 0x006bc020 _$E275
// FUNCTION: STBC 0x006bc030 _$E274
// FUNCTION: STBC 0x006bc040 _$E279
// FUNCTION: STBC 0x006bc050 _$E278
// FUNCTION: STBC 0x006bc060 _$E283
// FUNCTION: STBC 0x006bc070 _$E282
// FUNCTION: STBC 0x006bc080 _$E287
// FUNCTION: STBC 0x006bc090 _$E286
// FUNCTION: STBC 0x006bc0a0 _$E291
// FUNCTION: STBC 0x006bc0b0 _$E290
// FUNCTION: STBC 0x006bc0c0 _$E295
// FUNCTION: STBC 0x006bc0d0 _$E294
// FUNCTION: STBC 0x006bc0e0 _$E299
// FUNCTION: STBC 0x006bc0f0 _$E298
// FUNCTION: STBC 0x006bc100 _$E130
// FUNCTION: STBC 0x006bc110 _$E129
// FUNCTION: STBC 0x006bc120 _$E303
// FUNCTION: STBC 0x006bc130 _$E302
// FUNCTION: STBC 0x006bc140 _$E135
// FUNCTION: STBC 0x006bc150 _$E134
// FUNCTION: STBC 0x006bc160 _$E317
// FUNCTION: STBC 0x006bc170 _$E316
// FUNCTION: STBC 0x006bc180 _$E321
// FUNCTION: STBC 0x006bc190 _$E320
// FUNCTION: STBC 0x006bc1a0 _$E325
// FUNCTION: STBC 0x006bc1b0 _$E324
// FUNCTION: STBC 0x006bc1c0 _$E329
// FUNCTION: STBC 0x006bc1d0 _$E328
// FUNCTION: STBC 0x006bc1e0 _$E144
// FUNCTION: STBC 0x006bc1f0 _$E143
// FUNCTION: STBC 0x006bc200 _$E333
// FUNCTION: STBC 0x006bc210 _$E332
// FUNCTION: STBC 0x006bc220 _$E337
// FUNCTION: STBC 0x006bc230 _$E336
// FUNCTION: STBC 0x006bc240 _$E341
// FUNCTION: STBC 0x006bc250 _$E340
// FUNCTION: STBC 0x006bc260 _$E150
// FUNCTION: STBC 0x006bc270 _$E149
// FUNCTION: STBC 0x006bc280 _$E155
// FUNCTION: STBC 0x006bc290 _$E154
// FUNCTION: STBC 0x006bc2a0 _$E165
// FUNCTION: STBC 0x006bc2b0 _$E164
// FUNCTION: STBC 0x006bc2c0 _$E345
// FUNCTION: STBC 0x006bc2d0 _$E344
// FUNCTION: STBC 0x006bc2e0 _$E170
// FUNCTION: STBC 0x006bc2f0 _$E169
// FUNCTION: STBC 0x006bc300 _$E349
// FUNCTION: STBC 0x006bc310 _$E348
// FUNCTION: STBC 0x006bc320 _$E353
// FUNCTION: STBC 0x006bc330 _$E352
// FUNCTION: STBC 0x006bc340 _$E175
// FUNCTION: STBC 0x006bc350 _$E174
// FUNCTION: STBC 0x006bc360 _$E357
// FUNCTION: STBC 0x006bc370 _$E356
// FUNCTION: STBC 0x006bc380 _$E160
// FUNCTION: STBC 0x006bc390 _$E159
// FUNCTION: STBC 0x006bc3a0 _$E361
// FUNCTION: STBC 0x006bc3b0 _$E360
// FUNCTION: STBC 0x006bc3c0 _$E365
// FUNCTION: STBC 0x006bc3d0 _$E364
// FUNCTION: STBC 0x006bc3e0 _$E180
// FUNCTION: STBC 0x006bc3f0 _$E179
// FUNCTION: STBC 0x006bc400 _$E185
// FUNCTION: STBC 0x006bc410 _$E184
// FUNCTION: STBC 0x006bc420 _$E369
// FUNCTION: STBC 0x006bc430 _$E368
// FUNCTION: STBC 0x006bc440 _$E373
// FUNCTION: STBC 0x006bc450 _$E372
// FUNCTION: STBC 0x006bc460 _$E377
// FUNCTION: STBC 0x006bc470 _$E376
// FUNCTION: STBC 0x006bc480 _$E381
// FUNCTION: STBC 0x006bc490 _$E380
// FUNCTION: STBC 0x006bc4a0 _$E385
// FUNCTION: STBC 0x006bc4b0 _$E384
// FUNCTION: STBC 0x006bc4c0 _$E389
// FUNCTION: STBC 0x006bc4d0 _$E388
// FUNCTION: STBC 0x006bc4e0 _$E393
// FUNCTION: STBC 0x006bc4f0 _$E392
// FUNCTION: STBC 0x006bc500 _$E397
// FUNCTION: STBC 0x006bc510 _$E396
// FUNCTION: STBC 0x006bc520 _$E190
// FUNCTION: STBC 0x006bc530 _$E189
// FUNCTION: STBC 0x006bc540 _$E401
// FUNCTION: STBC 0x006bc550 _$E400
// FUNCTION: STBC 0x006bc560 _$E195
// FUNCTION: STBC 0x006bc570 _$E194
// FUNCTION: STBC 0x006bc580 _$E200
// FUNCTION: STBC 0x006bc590 _$E199

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bbd90 _$E409
// FUNCTION: STBC 0x006bbdb0 _$E408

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
		return players.GetAt( index );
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
		players.DeleteAt( players.Find( player->netID ) );
	}
}
