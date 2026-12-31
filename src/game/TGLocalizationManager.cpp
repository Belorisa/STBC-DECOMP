/*
===============================================================================

	TGLocalizationManager.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGLocalizationManager.h"
#include "TGLocalizationDatabase.h"
#include "TGStream.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006d0860 _$E454
// FUNCTION: STBC 0x006d0880 _$E453

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006cf9d0 _$E36
// FUNCTION: STBC 0x006cf9e0 _$E33
// FUNCTION: STBC 0x006cf9f0 _$E35
// FUNCTION: STBC 0x006cfa00 _$E34
// FUNCTION: STBC 0x006cfa10 _$E42
// FUNCTION: STBC 0x006cfa20 _$E39
// FUNCTION: STBC 0x006cfa30 _$E41
// FUNCTION: STBC 0x006cfa40 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006cfa50 _$E76
// FUNCTION: STBC 0x006cfa60 _$E75
// FUNCTION: STBC 0x006cfa70 _$E80
// FUNCTION: STBC 0x006cfa80 _$E79
// FUNCTION: STBC 0x006cfa90 _$E100
// FUNCTION: STBC 0x006cfaa0 _$E99
// FUNCTION: STBC 0x006cfab0 _$E104
// FUNCTION: STBC 0x006cfac0 _$E103
// FUNCTION: STBC 0x006cfad0 _$E108
// FUNCTION: STBC 0x006cfae0 _$E107
// FUNCTION: STBC 0x006cfaf0 _$E112
// FUNCTION: STBC 0x006cfb00 _$E111
// FUNCTION: STBC 0x006cfb10 _$E118
// FUNCTION: STBC 0x006cfb20 _$E117
// FUNCTION: STBC 0x006cfb30 _$E129
// FUNCTION: STBC 0x006cfb40 _$E128
// FUNCTION: STBC 0x006cfb50 _$E143
// FUNCTION: STBC 0x006cfb60 _$E142
// FUNCTION: STBC 0x006cfb70 _$E148
// FUNCTION: STBC 0x006cfb80 _$E147
// FUNCTION: STBC 0x006cfb90 _$E157
// FUNCTION: STBC 0x006cfba0 _$E156
// FUNCTION: STBC 0x006cfbb0 _$E161
// FUNCTION: STBC 0x006cfbc0 _$E160
// FUNCTION: STBC 0x006cfbd0 _$E168
// FUNCTION: STBC 0x006cfbe0 _$E167
// FUNCTION: STBC 0x006cfbf0 _$E175
// FUNCTION: STBC 0x006cfc00 _$E174
// FUNCTION: STBC 0x006cfc10 _$E185
// FUNCTION: STBC 0x006cfc20 _$E184
// FUNCTION: STBC 0x006cfc30 _$E189
// FUNCTION: STBC 0x006cfc40 _$E188
// FUNCTION: STBC 0x006cfc50 _$E194
// FUNCTION: STBC 0x006cfc60 _$E193
// FUNCTION: STBC 0x006cfc70 _$E199
// FUNCTION: STBC 0x006cfc80 _$E198
// FUNCTION: STBC 0x006cfc90 _$E208
// FUNCTION: STBC 0x006cfca0 _$E207
// FUNCTION: STBC 0x006cfcb0 _$E212
// FUNCTION: STBC 0x006cfcc0 _$E211
// FUNCTION: STBC 0x006cfcd0 _$E219
// FUNCTION: STBC 0x006cfce0 _$E218
// FUNCTION: STBC 0x006cfcf0 _$E223
// FUNCTION: STBC 0x006cfd00 _$E222
// FUNCTION: STBC 0x006cfd10 _$E229
// FUNCTION: STBC 0x006cfd20 _$E228
// FUNCTION: STBC 0x006cfd30 _$E233
// FUNCTION: STBC 0x006cfd40 _$E232
// FUNCTION: STBC 0x006cfd50 _$E237
// FUNCTION: STBC 0x006cfd60 _$E236
// FUNCTION: STBC 0x006cfd70 _$E241
// FUNCTION: STBC 0x006cfd80 _$E240
// FUNCTION: STBC 0x006cfd90 _$E245
// FUNCTION: STBC 0x006cfda0 _$E244
// FUNCTION: STBC 0x006cfdb0 _$E249
// FUNCTION: STBC 0x006cfdc0 _$E248
// FUNCTION: STBC 0x006cfdd0 _$E253
// FUNCTION: STBC 0x006cfde0 _$E252
// FUNCTION: STBC 0x006cfdf0 _$E257
// FUNCTION: STBC 0x006cfe00 _$E256
// FUNCTION: STBC 0x006cfe10 _$E261
// FUNCTION: STBC 0x006cfe20 _$E260
// FUNCTION: STBC 0x006cfe30 _$E265
// FUNCTION: STBC 0x006cfe40 _$E264
// FUNCTION: STBC 0x006cfe50 _$E270
// FUNCTION: STBC 0x006cfe60 _$E269
// FUNCTION: STBC 0x006cfe70 _$E275
// FUNCTION: STBC 0x006cfe80 _$E274
// FUNCTION: STBC 0x006cfe90 _$E279
// FUNCTION: STBC 0x006cfea0 _$E278
// FUNCTION: STBC 0x006cfeb0 _$E284
// FUNCTION: STBC 0x006cfec0 _$E283
// FUNCTION: STBC 0x006cfed0 _$E288
// FUNCTION: STBC 0x006cfee0 _$E287
// FUNCTION: STBC 0x006cfef0 _$E292
// FUNCTION: STBC 0x006cff00 _$E291
// FUNCTION: STBC 0x006cff10 _$E296
// FUNCTION: STBC 0x006cff20 _$E295
// FUNCTION: STBC 0x006cff30 _$E300
// FUNCTION: STBC 0x006cff40 _$E299
// FUNCTION: STBC 0x006cff50 _$E305
// FUNCTION: STBC 0x006cff60 _$E304
// FUNCTION: STBC 0x006cff70 _$E309
// FUNCTION: STBC 0x006cff80 _$E308
// FUNCTION: STBC 0x006cff90 _$E313
// FUNCTION: STBC 0x006cffa0 _$E312
// FUNCTION: STBC 0x006cffb0 _$E317
// FUNCTION: STBC 0x006cffc0 _$E316
// FUNCTION: STBC 0x006cffd0 _$E323
// FUNCTION: STBC 0x006cffe0 _$E322
// FUNCTION: STBC 0x006cfff0 _$E328
// FUNCTION: STBC 0x006d0000 _$E327
// FUNCTION: STBC 0x006d0010 _$E333
// FUNCTION: STBC 0x006d0020 _$E332
// FUNCTION: STBC 0x006d0030 _$E337
// FUNCTION: STBC 0x006d0040 _$E336
// FUNCTION: STBC 0x006d0050 _$E342
// FUNCTION: STBC 0x006d0060 _$E341
// FUNCTION: STBC 0x006d0070 _$E346
// FUNCTION: STBC 0x006d0080 _$E345
// FUNCTION: STBC 0x006d0090 _$E350
// FUNCTION: STBC 0x006d00a0 _$E349
// FUNCTION: STBC 0x006d00b0 _$E355
// FUNCTION: STBC 0x006d00c0 _$E354
// FUNCTION: STBC 0x006d00d0 _$E359
// FUNCTION: STBC 0x006d00e0 _$E358
// FUNCTION: STBC 0x006d00f0 _$E364
// FUNCTION: STBC 0x006d0100 _$E363
// FUNCTION: STBC 0x006d0110 _$E368
// FUNCTION: STBC 0x006d0120 _$E367
// FUNCTION: STBC 0x006d0130 _$E372
// FUNCTION: STBC 0x006d0140 _$E371
// FUNCTION: STBC 0x006d0150 _$E377
// FUNCTION: STBC 0x006d0160 _$E376
// FUNCTION: STBC 0x006d0170 _$E382
// FUNCTION: STBC 0x006d0180 _$E381
// FUNCTION: STBC 0x006d0190 _$E386
// FUNCTION: STBC 0x006d01a0 _$E385
// FUNCTION: STBC 0x006d01b0 _$E390
// FUNCTION: STBC 0x006d01c0 _$E389
// FUNCTION: STBC 0x006d01d0 _$E395
// FUNCTION: STBC 0x006d01e0 _$E394
// FUNCTION: STBC 0x006d01f0 _$E399
// FUNCTION: STBC 0x006d0200 _$E398
// FUNCTION: STBC 0x006d0210 _$E403
// FUNCTION: STBC 0x006d0220 _$E402
// FUNCTION: STBC 0x006d0230 _$E407
// FUNCTION: STBC 0x006d0240 _$E406
// FUNCTION: STBC 0x006d0250 _$E411
// FUNCTION: STBC 0x006d0260 _$E410
// FUNCTION: STBC 0x006d0270 _$E420
// FUNCTION: STBC 0x006d0280 _$E419
// FUNCTION: STBC 0x006d0290 _$E425
// FUNCTION: STBC 0x006d02a0 _$E424
// FUNCTION: STBC 0x006d02b0 _$E429
// FUNCTION: STBC 0x006d02c0 _$E428
// FUNCTION: STBC 0x006d02d0 _$E434
// FUNCTION: STBC 0x006d02e0 _$E433
// FUNCTION: STBC 0x006d02f0 _$E439
// FUNCTION: STBC 0x006d0300 _$E438

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006d0310 _$E444
// FUNCTION: STBC 0x006d0320 _$E441
// FUNCTION: STBC 0x006d0330 _$E443
// FUNCTION: STBC 0x006d0340 _$E442
// DATA: STBC 0x00997fd8
TGLocalizationManager g_kLocalizationManager;

/*
================
TGLocalizationManager::TGLocalizationManager
================
*/
// FUNCTION: STBC 0x006d03a0
TGLocalizationManager::TGLocalizationManager( void ) : databases( 2 ) {
}

/*
================
TGLocalizationManager::Load

Reads the database of the file; the manager registers it itself.
================
*/
// FUNCTION: STBC 0x006d03d0 ?Load@TGLocalizationManager@@QAEPAVTGLocalizationDatabase@@PAD_N@Z
TGLocalizationDatabase *TGLocalizationManager::Load( char *file, bool addUser ) {
	return TGLocalizationDatabase::Create( file, addUser );
}

/*
================
TGLocalizationManager::GetIfRegistered

The database loaded from the file, or NULL; with addUser, the caller becomes
one of its users.
================
*/
// FUNCTION: STBC 0x006d03f0 ?GetIfRegistered@TGLocalizationManager@@QAEPAVTGLocalizationDatabase@@PAD_N@Z
TGLocalizationDatabase *TGLocalizationManager::GetIfRegistered( char *file, bool addUser ) {
	NiTListIterator pos = databases.GetHeadPos();
	while ( pos != NULL ) {
		TGLocalizationEntry *entry = databases.GetNext( pos );
		if ( strcmp( entry->database->GetName(), file ) == 0 ) {
			if ( addUser ) {
				entry->users++;
			}
			return entry->database;
		}
	}
	return NULL;
}

/*
================
TGLocalizationManager::RegisterDatabase

Adds the database, with one user.
================
*/
// FUNCTION: STBC 0x006d0470 ?RegisterDatabase@TGLocalizationManager@@QAEXPAVTGLocalizationDatabase@@@Z
void TGLocalizationManager::RegisterDatabase( TGLocalizationDatabase *database ) {
	database->registered = true;
	TGLocalizationEntry *entry = new TGLocalizationEntry;
	entry->database = database;
	entry->users = 1;
	databases.AddTail( entry );
}

/*
================
TGLocalizationManager::Unload

Takes a user from the database.
================
*/
// FUNCTION: STBC 0x006d04f0 ?Unload@TGLocalizationManager@@QAEXPAVTGLocalizationDatabase@@@Z
void TGLocalizationManager::Unload( TGLocalizationDatabase *database ) {
	NiTListIterator pos = databases.GetHeadPos();
	while ( pos != NULL ) {
		TGLocalizationEntry *entry = databases.GetNext( pos );
		if ( entry->database == database ) {
			entry->users--;
			return;
		}
	}
}

/*
================
TGLocalizationManager::DeleteAll

Leaves every database without users.
================
*/
// FUNCTION: STBC 0x006d0520 ?DeleteAll@TGLocalizationManager@@QAEXXZ
void TGLocalizationManager::DeleteAll( void ) {
	NiTListIterator pos = databases.GetHeadPos();
	while ( pos != NULL ) {
		TGLocalizationEntry *entry = databases.GetNext( pos );
		if ( entry->users > 0 ) {
			entry->users = 0;
		}
	}
}

/*
================
TGLocalizationManager::Purge

Deletes the databases that have no users.
================
*/
// FUNCTION: STBC 0x006d0550 ?Purge@TGLocalizationManager@@QAEXXZ
void TGLocalizationManager::Purge( void ) {
	NiTListIterator pos = databases.GetHeadPos();
	while ( pos != NULL ) {
		TGLocalizationEntry *entry = databases.GetNext( pos );
		if ( entry->users == 0 ) {
			if ( entry->database != NULL ) {
				delete entry->database;
			}
			delete entry;
			databases.Remove( entry );
		}
	}
}

/*
================
TGLocalizationManager::Serialize

Writes the number of databases, then the file name and the user count of each.
================
*/
// FUNCTION: STBC 0x006d0670 ?Serialize@TGLocalizationManager@@UAE_NPAVTGStream@@@Z
bool TGLocalizationManager::Serialize( TGStream *stream ) {
	stream->WriteLong( databases.GetSize() );
	NiTListIterator pos = databases.GetHeadPos();
	while ( pos != NULL ) {
		TGLocalizationEntry *entry = databases.GetNext( pos );
		if ( entry != NULL ) {
			stream->WriteAllocatedString( entry->database->GetName() );
			stream->WriteLong( entry->users );
		} else {
			stream->WriteAllocatedString( NULL );
		}
	}
	return true;
}

/*
================
TGLocalizationManager::UnSerialize

Loads each database the stream names and restores its user count.
================
*/
// FUNCTION: STBC 0x006d06d0 ?UnSerialize@TGLocalizationManager@@UAE_NPAVTGStream@@@Z
bool TGLocalizationManager::UnSerialize( TGStream *stream ) {
	int count = stream->ReadLong();
	while ( count > 0 ) {
		char *file = stream->ReadAllocatedString( -1 );
		if ( file != NULL ) {
			unsigned int users = stream->ReadLong();
			TGLocalizationDatabase *database = Load( file, true );
			NiTListIterator pos = databases.GetHeadPos();
			while ( pos != NULL ) {
				TGLocalizationEntry *entry = databases.GetNext( pos );
				if ( entry->database == database ) {
					entry->users = users;
					break;
				}
			}
		}
		count--;
	}
	return true;
}

/*
================
TGLocalizationManager::ForgetAll

Forgets the databases without deleting them.
================
*/
// FUNCTION: STBC 0x006d0750
void TGLocalizationManager::ForgetAll( void ) {
	databases.RemoveAll();
}
