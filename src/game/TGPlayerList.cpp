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
// FUNCTION: STBC 0x006bbcb0 _$E69
// FUNCTION: STBC 0x006bbcc0 _$E68
// FUNCTION: STBC 0x006bbcd0 _$E73
// FUNCTION: STBC 0x006bbce0 _$E72
// FUNCTION: STBC 0x006bbcf0 _$E77
// FUNCTION: STBC 0x006bbd00 _$E76
// FUNCTION: STBC 0x006bbd10 _$E81
// FUNCTION: STBC 0x006bbd20 _$E80
// FUNCTION: STBC 0x006bbd30 _$E85
// FUNCTION: STBC 0x006bbd40 _$E84
// FUNCTION: STBC 0x006bbd50 _$E89
// FUNCTION: STBC 0x006bbd60 _$E88
// FUNCTION: STBC 0x006bbd70 _$E111
// FUNCTION: STBC 0x006bbd80 _$E110
// FUNCTION: STBC 0x006bbdc0 _$E118
// FUNCTION: STBC 0x006bbdd0 _$E117
// FUNCTION: STBC 0x006bbde0 _$E131
// FUNCTION: STBC 0x006bbdf0 _$E130
// FUNCTION: STBC 0x006bbe00 _$E136
// FUNCTION: STBC 0x006bbe10 _$E135
// FUNCTION: STBC 0x006bbe20 _$E143
// FUNCTION: STBC 0x006bbe30 _$E142
// FUNCTION: STBC 0x006bbe40 _$E147
// FUNCTION: STBC 0x006bbe50 _$E146
// FUNCTION: STBC 0x006bbe60 _$E151
// FUNCTION: STBC 0x006bbe70 _$E150
// FUNCTION: STBC 0x006bbe80 _$E158
// FUNCTION: STBC 0x006bbe90 _$E157
// FUNCTION: STBC 0x006bbea0 _$E168
// FUNCTION: STBC 0x006bbeb0 _$E167
// FUNCTION: STBC 0x006bbec0 _$E172
// FUNCTION: STBC 0x006bbed0 _$E171
// FUNCTION: STBC 0x006bbee0 _$E177
// FUNCTION: STBC 0x006bbef0 _$E176
// FUNCTION: STBC 0x006bbf00 _$E189
// FUNCTION: STBC 0x006bbf10 _$E188
// FUNCTION: STBC 0x006bbf20 _$E193
// FUNCTION: STBC 0x006bbf30 _$E192
// FUNCTION: STBC 0x006bbf40 _$E197
// FUNCTION: STBC 0x006bbf50 _$E196
// FUNCTION: STBC 0x006bbf60 _$E204
// FUNCTION: STBC 0x006bbf70 _$E203
// FUNCTION: STBC 0x006bbf80 _$E208
// FUNCTION: STBC 0x006bbf90 _$E207
// FUNCTION: STBC 0x006bbfa0 _$E214
// FUNCTION: STBC 0x006bbfb0 _$E213
// FUNCTION: STBC 0x006bbfc0 _$E218
// FUNCTION: STBC 0x006bbfd0 _$E217
// FUNCTION: STBC 0x006bbfe0 _$E222
// FUNCTION: STBC 0x006bbff0 _$E221
// FUNCTION: STBC 0x006bc000 _$E226
// FUNCTION: STBC 0x006bc010 _$E225
// FUNCTION: STBC 0x006bc020 _$E230
// FUNCTION: STBC 0x006bc030 _$E229
// FUNCTION: STBC 0x006bc040 _$E234
// FUNCTION: STBC 0x006bc050 _$E233
// FUNCTION: STBC 0x006bc060 _$E238
// FUNCTION: STBC 0x006bc070 _$E237
// FUNCTION: STBC 0x006bc080 _$E242
// FUNCTION: STBC 0x006bc090 _$E241
// FUNCTION: STBC 0x006bc0a0 _$E246
// FUNCTION: STBC 0x006bc0b0 _$E245
// FUNCTION: STBC 0x006bc0c0 _$E250
// FUNCTION: STBC 0x006bc0d0 _$E249
// FUNCTION: STBC 0x006bc0e0 _$E254
// FUNCTION: STBC 0x006bc0f0 _$E253
// FUNCTION: STBC 0x006bc100 _$E259
// FUNCTION: STBC 0x006bc110 _$E258
// FUNCTION: STBC 0x006bc120 _$E263
// FUNCTION: STBC 0x006bc130 _$E262
// FUNCTION: STBC 0x006bc140 _$E268
// FUNCTION: STBC 0x006bc150 _$E267
// FUNCTION: STBC 0x006bc160 _$E272
// FUNCTION: STBC 0x006bc170 _$E271
// FUNCTION: STBC 0x006bc180 _$E276
// FUNCTION: STBC 0x006bc190 _$E275
// FUNCTION: STBC 0x006bc1a0 _$E280
// FUNCTION: STBC 0x006bc1b0 _$E279
// FUNCTION: STBC 0x006bc1c0 _$E284
// FUNCTION: STBC 0x006bc1d0 _$E283
// FUNCTION: STBC 0x006bc1e0 _$E289
// FUNCTION: STBC 0x006bc1f0 _$E288
// FUNCTION: STBC 0x006bc200 _$E293
// FUNCTION: STBC 0x006bc210 _$E292
// FUNCTION: STBC 0x006bc220 _$E297
// FUNCTION: STBC 0x006bc230 _$E296
// FUNCTION: STBC 0x006bc240 _$E301
// FUNCTION: STBC 0x006bc250 _$E300
// FUNCTION: STBC 0x006bc260 _$E307
// FUNCTION: STBC 0x006bc270 _$E306
// FUNCTION: STBC 0x006bc280 _$E312
// FUNCTION: STBC 0x006bc290 _$E311
// FUNCTION: STBC 0x006bc2a0 _$E317
// FUNCTION: STBC 0x006bc2b0 _$E316
// FUNCTION: STBC 0x006bc2c0 _$E321
// FUNCTION: STBC 0x006bc2d0 _$E320
// FUNCTION: STBC 0x006bc2e0 _$E326
// FUNCTION: STBC 0x006bc2f0 _$E325
// FUNCTION: STBC 0x006bc300 _$E330
// FUNCTION: STBC 0x006bc310 _$E329
// FUNCTION: STBC 0x006bc320 _$E334
// FUNCTION: STBC 0x006bc330 _$E333
// FUNCTION: STBC 0x006bc340 _$E339
// FUNCTION: STBC 0x006bc350 _$E338
// FUNCTION: STBC 0x006bc360 _$E343
// FUNCTION: STBC 0x006bc370 _$E342
// FUNCTION: STBC 0x006bc380 _$E348
// FUNCTION: STBC 0x006bc390 _$E347
// FUNCTION: STBC 0x006bc3a0 _$E352
// FUNCTION: STBC 0x006bc3b0 _$E351
// FUNCTION: STBC 0x006bc3c0 _$E356
// FUNCTION: STBC 0x006bc3d0 _$E355
// FUNCTION: STBC 0x006bc3e0 _$E361
// FUNCTION: STBC 0x006bc3f0 _$E360
// FUNCTION: STBC 0x006bc400 _$E366
// FUNCTION: STBC 0x006bc410 _$E365
// FUNCTION: STBC 0x006bc420 _$E370
// FUNCTION: STBC 0x006bc430 _$E369
// FUNCTION: STBC 0x006bc440 _$E374
// FUNCTION: STBC 0x006bc450 _$E373
// FUNCTION: STBC 0x006bc460 _$E378
// FUNCTION: STBC 0x006bc470 _$E377
// FUNCTION: STBC 0x006bc480 _$E382
// FUNCTION: STBC 0x006bc490 _$E381
// FUNCTION: STBC 0x006bc4a0 _$E386
// FUNCTION: STBC 0x006bc4b0 _$E385
// FUNCTION: STBC 0x006bc4c0 _$E390
// FUNCTION: STBC 0x006bc4d0 _$E389
// FUNCTION: STBC 0x006bc4e0 _$E394
// FUNCTION: STBC 0x006bc4f0 _$E393
// FUNCTION: STBC 0x006bc500 _$E398
// FUNCTION: STBC 0x006bc510 _$E397
// FUNCTION: STBC 0x006bc520 _$E403
// FUNCTION: STBC 0x006bc530 _$E402
// FUNCTION: STBC 0x006bc540 _$E407
// FUNCTION: STBC 0x006bc550 _$E406
// FUNCTION: STBC 0x006bc560 _$E412
// FUNCTION: STBC 0x006bc570 _$E411
// FUNCTION: STBC 0x006bc580 _$E417
// FUNCTION: STBC 0x006bc590 _$E416

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bbd90 _$E425
// FUNCTION: STBC 0x006bbdb0 _$E424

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
		DeletePlayerAtIndex( players.Find( player->netID ) );
	}
}
