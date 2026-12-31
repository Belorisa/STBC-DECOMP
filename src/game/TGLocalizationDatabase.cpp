/*
===============================================================================

	TGLocalizationDatabase.cpp

===============================================================================
*/

#include <iostream>
#include <stdio.h>
#include <string.h>

#include "TGLocalizationDatabase.h"
#include "TGHandler.h"
#include "TGLocalizationManager.h"
#include "PyEmbed.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006d0890 _$E36
// FUNCTION: STBC 0x006d08a0 _$E33
// FUNCTION: STBC 0x006d08b0 _$E35
// FUNCTION: STBC 0x006d08c0 _$E34
// FUNCTION: STBC 0x006d08d0 _$E42
// FUNCTION: STBC 0x006d08e0 _$E39
// FUNCTION: STBC 0x006d08f0 _$E41
// FUNCTION: STBC 0x006d0900 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006d0910 _$E105
// FUNCTION: STBC 0x006d0920 _$E104
// FUNCTION: STBC 0x006d0930 _$E109
// FUNCTION: STBC 0x006d0940 _$E108
// FUNCTION: STBC 0x006d0950 _$E129
// FUNCTION: STBC 0x006d0960 _$E128
// FUNCTION: STBC 0x006d0970 _$E133
// FUNCTION: STBC 0x006d0980 _$E132
// FUNCTION: STBC 0x006d0990 _$E137
// FUNCTION: STBC 0x006d09a0 _$E136
// FUNCTION: STBC 0x006d09b0 _$E141
// FUNCTION: STBC 0x006d09c0 _$E140
// FUNCTION: STBC 0x006d09d0 _$E147
// FUNCTION: STBC 0x006d09e0 _$E146
// FUNCTION: STBC 0x006d09f0 _$E158
// FUNCTION: STBC 0x006d0a00 _$E157
// FUNCTION: STBC 0x006d0a10 _$E172
// FUNCTION: STBC 0x006d0a20 _$E171
// FUNCTION: STBC 0x006d0a30 _$E177
// FUNCTION: STBC 0x006d0a40 _$E176
// FUNCTION: STBC 0x006d0a50 _$E186
// FUNCTION: STBC 0x006d0a60 _$E185
// FUNCTION: STBC 0x006d0a70 _$E190
// FUNCTION: STBC 0x006d0a80 _$E189
// FUNCTION: STBC 0x006d0a90 _$E197
// FUNCTION: STBC 0x006d0aa0 _$E196
// FUNCTION: STBC 0x006d0ab0 _$E204
// FUNCTION: STBC 0x006d0ac0 _$E203
// FUNCTION: STBC 0x006d0ad0 _$E214
// FUNCTION: STBC 0x006d0ae0 _$E213
// FUNCTION: STBC 0x006d0af0 _$E218
// FUNCTION: STBC 0x006d0b00 _$E217
// FUNCTION: STBC 0x006d0b10 _$E223
// FUNCTION: STBC 0x006d0b20 _$E222
// FUNCTION: STBC 0x006d0b30 _$E228
// FUNCTION: STBC 0x006d0b40 _$E227
// FUNCTION: STBC 0x006d0b50 _$E237
// FUNCTION: STBC 0x006d0b60 _$E236
// FUNCTION: STBC 0x006d0b70 _$E241
// FUNCTION: STBC 0x006d0b80 _$E240
// FUNCTION: STBC 0x006d0b90 _$E248
// FUNCTION: STBC 0x006d0ba0 _$E247
// FUNCTION: STBC 0x006d0bb0 _$E252
// FUNCTION: STBC 0x006d0bc0 _$E251
// FUNCTION: STBC 0x006d0bd0 _$E258
// FUNCTION: STBC 0x006d0be0 _$E257
// FUNCTION: STBC 0x006d0bf0 _$E262
// FUNCTION: STBC 0x006d0c00 _$E261
// FUNCTION: STBC 0x006d0c10 _$E266
// FUNCTION: STBC 0x006d0c20 _$E265
// FUNCTION: STBC 0x006d0c30 _$E270
// FUNCTION: STBC 0x006d0c40 _$E269
// FUNCTION: STBC 0x006d0c50 _$E274
// FUNCTION: STBC 0x006d0c60 _$E273
// FUNCTION: STBC 0x006d0c70 _$E278
// FUNCTION: STBC 0x006d0c80 _$E277
// FUNCTION: STBC 0x006d0c90 _$E282
// FUNCTION: STBC 0x006d0ca0 _$E281
// FUNCTION: STBC 0x006d0cb0 _$E286
// FUNCTION: STBC 0x006d0cc0 _$E285
// FUNCTION: STBC 0x006d0cd0 _$E290
// FUNCTION: STBC 0x006d0ce0 _$E289
// FUNCTION: STBC 0x006d0cf0 _$E294
// FUNCTION: STBC 0x006d0d00 _$E293
// FUNCTION: STBC 0x006d0d10 _$E299
// FUNCTION: STBC 0x006d0d20 _$E298
// FUNCTION: STBC 0x006d0d30 _$E304
// FUNCTION: STBC 0x006d0d40 _$E303
// FUNCTION: STBC 0x006d0d50 _$E308
// FUNCTION: STBC 0x006d0d60 _$E307
// FUNCTION: STBC 0x006d0d70 _$E313
// FUNCTION: STBC 0x006d0d80 _$E312
// FUNCTION: STBC 0x006d0d90 _$E317
// FUNCTION: STBC 0x006d0da0 _$E316
// FUNCTION: STBC 0x006d0db0 _$E321
// FUNCTION: STBC 0x006d0dc0 _$E320
// FUNCTION: STBC 0x006d0dd0 _$E325
// FUNCTION: STBC 0x006d0de0 _$E324
// FUNCTION: STBC 0x006d0df0 _$E329
// FUNCTION: STBC 0x006d0e00 _$E328
// FUNCTION: STBC 0x006d0e10 _$E334
// FUNCTION: STBC 0x006d0e20 _$E333
// FUNCTION: STBC 0x006d0e30 _$E338
// FUNCTION: STBC 0x006d0e40 _$E337
// FUNCTION: STBC 0x006d0e50 _$E342
// FUNCTION: STBC 0x006d0e60 _$E341
// FUNCTION: STBC 0x006d0e70 _$E346
// FUNCTION: STBC 0x006d0e80 _$E345
// FUNCTION: STBC 0x006d0e90 _$E352
// FUNCTION: STBC 0x006d0ea0 _$E351
// FUNCTION: STBC 0x006d0eb0 _$E357
// FUNCTION: STBC 0x006d0ec0 _$E356
// FUNCTION: STBC 0x006d0ed0 _$E362
// FUNCTION: STBC 0x006d0ee0 _$E361
// FUNCTION: STBC 0x006d0ef0 _$E366
// FUNCTION: STBC 0x006d0f00 _$E365
// FUNCTION: STBC 0x006d0f10 _$E371
// FUNCTION: STBC 0x006d0f20 _$E370
// FUNCTION: STBC 0x006d0f30 _$E375
// FUNCTION: STBC 0x006d0f40 _$E374
// FUNCTION: STBC 0x006d0f50 _$E379
// FUNCTION: STBC 0x006d0f60 _$E378
// FUNCTION: STBC 0x006d0f70 _$E384
// FUNCTION: STBC 0x006d0f80 _$E383
// FUNCTION: STBC 0x006d0f90 _$E388
// FUNCTION: STBC 0x006d0fa0 _$E387
// FUNCTION: STBC 0x006d0fb0 _$E393
// FUNCTION: STBC 0x006d0fc0 _$E392
// FUNCTION: STBC 0x006d0fd0 _$E397
// FUNCTION: STBC 0x006d0fe0 _$E396
// FUNCTION: STBC 0x006d0ff0 _$E401
// FUNCTION: STBC 0x006d1000 _$E400
// FUNCTION: STBC 0x006d1010 _$E406
// FUNCTION: STBC 0x006d1020 _$E405
// FUNCTION: STBC 0x006d1030 _$E411
// FUNCTION: STBC 0x006d1040 _$E410
// FUNCTION: STBC 0x006d1050 _$E415
// FUNCTION: STBC 0x006d1060 _$E414
// FUNCTION: STBC 0x006d1070 _$E419
// FUNCTION: STBC 0x006d1080 _$E418
// FUNCTION: STBC 0x006d1090 _$E424
// FUNCTION: STBC 0x006d10a0 _$E423
// FUNCTION: STBC 0x006d10b0 _$E428
// FUNCTION: STBC 0x006d10c0 _$E427
// FUNCTION: STBC 0x006d10d0 _$E432
// FUNCTION: STBC 0x006d10e0 _$E431
// FUNCTION: STBC 0x006d10f0 _$E436
// FUNCTION: STBC 0x006d1100 _$E435
// FUNCTION: STBC 0x006d1110 _$E440
// FUNCTION: STBC 0x006d1120 _$E439
// FUNCTION: STBC 0x006d1130 _$E449
// FUNCTION: STBC 0x006d1140 _$E448
// FUNCTION: STBC 0x006d1150 _$E454
// FUNCTION: STBC 0x006d1160 _$E453
// FUNCTION: STBC 0x006d1170 _$E458
// FUNCTION: STBC 0x006d1180 _$E457
// FUNCTION: STBC 0x006d1190 _$E463
// FUNCTION: STBC 0x006d11a0 _$E462
// FUNCTION: STBC 0x006d11b0 _$E468
// FUNCTION: STBC 0x006d11c0 _$E467

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006d1f90 _$E479
// FUNCTION: STBC 0x006d1fb0 _$E478

/*
================
TGLocalizationDatabase::Create

The database of the file: the registered one when it is loaded already,
else a new one loaded from the file and registered, with "???" for a
missing string; NULL when the file does not load.
================
*/
// FUNCTION: STBC 0x006d11d0
TGLocalizationDatabase *TGLocalizationDatabase::Create( char *fileName, bool addUser ) {
	TGLocalizationDatabase *database = g_kLocalizationManager.GetIfRegistered( fileName, addUser );
	if ( database != NULL ) {
		return database;
	}
	database = new TGLocalizationDatabase;
	if ( database == NULL ) {
		return NULL;
	}
	if ( database->Load( fileName ) ) {
		g_kLocalizationManager.RegisterDatabase( database );
		database->missingString.SetString( "???" );
	} else {
		delete database;
		database = NULL;
	}
	return database;
}

/*
================
TGLocalizationDatabase::~TGLocalizationDatabase
================
*/
// FUNCTION: STBC 0x006d12c0
TGLocalizationDatabase::~TGLocalizationDatabase( void ) {
	if ( name != NULL ) {
		delete name;
	}
	if ( entries != NULL ) {
		delete[] entries;
	}
	if ( fileNameBlock != NULL ) {
		delete fileNameBlock;
	}
}

/*
================
TGLocalizationDatabase::WriteSample

Writes a sample localization file of five strings: the header, the entries
(each the offsets of its key, its text in characters and its file name), then
the blocks of keys ("ID1" to "ID5"), texts ("STRING1" to "STRING5", wide) and
file names ("FILE1" to "FILE5").
================
*/
// FUNCTION: STBC 0x006d13c0 ?WriteSample@TGLocalizationDatabase@@SAXPAD@Z
void TGLocalizationDatabase::WriteSample( char *fileName ) {
	FILE *file = fopen( fileName, "wb" );

	// The header's names are the TGL exporter's (tgl.dot, TGLBuilder.OutputPackage:
	// MAGIC_NUMBER, MAJOR_VER_NUM, MINOR_VER_NUM).
	int magic = 0x1701;
	fwrite( &magic, 4, 1, file );
	int majorVersion = 1;
	fwrite( &majorVersion, 4, 1, file );
	int minorVersion = 0;
	fwrite( &minorVersion, 4, 1, file );
	int count = 5;
	fwrite( &count, 4, 1, file );

	int *entries = new int[count * 3];
	entries[0] = 0;
	entries[1] = 0;
	entries[2] = 0;
	entries[3] = 4;
	entries[4] = 8;
	entries[5] = 6;
	entries[6] = 8;
	entries[7] = 16;
	entries[8] = 12;
	entries[9] = 12;
	entries[10] = 24;
	entries[11] = 18;
	entries[12] = 16;
	entries[13] = 32;
	entries[14] = 24;
	for ( unsigned int i = 0; i < (unsigned int)count; i++ ) {
		fwrite( &entries[i * 3], 4, 1, file );
		fwrite( &entries[i * 3 + 1], 4, 1, file );
		fwrite( &entries[i * 3 + 2], 4, 1, file );
	}

	int keySize = 20;
	fwrite( &keySize, 4, 1, file );
	char keys[20] = { 'I', 'D', '1', 0, 'I', 'D', '2', 0, 'I', 'D', '3', 0, 'I', 'D', '4', 0, 'I', 'D', '5', 0 };
	fwrite( keys, keySize, 1, file );

	int textSize = 40;
	fwrite( &textSize, 4, 1, file );
	unsigned short texts[40] = { 'S', 'T', 'R', 'I', 'N', 'G', '1', 0, 'S', 'T', 'R', 'I', 'N', 'G', '2', 0,
		'S', 'T', 'R', 'I', 'N', 'G', '3', 0, 'S', 'T', 'R', 'I', 'N', 'G', '4', 0, 'S', 'T', 'R', 'I', 'N', 'G', '5', 0 };
	fwrite( texts, textSize * 2, 1, file );

	int fileNameSize = 30;
	fwrite( &fileNameSize, 4, 1, file );
	char fileNames[30] = { 'F', 'I', 'L', 'E', '1', 0, 'F', 'I', 'L', 'E', '2', 0, 'F', 'I', 'L', 'E', '3', 0,
		'F', 'I', 'L', 'E', '4', 0, 'F', 'I', 'L', 'E', '5', 0 };
	fwrite( fileNames, fileNameSize, 1, file );
	fclose( file );
}

/*
================
TGLocalizationDatabase::Load

Reads the localization file (the format WriteSample writes).
================
*/
// FUNCTION: STBC 0x006d17e0
bool TGLocalizationDatabase::Load( char *fileName ) {
	FILE *file = fopen( fileName, "rb" );
	if ( file == NULL ) {
		return false;
	}
	if ( !ReadHeader( file, fileName ) ) {
		return false;
	}
	TGLStringOffsets *offsetArray = NULL;
	char *idBlock = NULL;
	unsigned short *stringBlock = NULL;
	if ( !LoadBuffers( file, fileName, &offsetArray, &idBlock, &stringBlock ) ) {
		return false;
	}
	fclose( file );
	bool result = BuildEntries( file, fileName, offsetArray, idBlock, stringBlock );
	delete[] idBlock;
	delete[] stringBlock;
	delete[] offsetArray;
	return result;
}

/*
================
TGLocalizationDatabase::ReadHeader

Keeps a copy of the file name and reads the header: the magic 0x1701, the
words 1 and 0, and a nonzero string count. Closes the file when it is not a
localization file.
================
*/
// FUNCTION: STBC 0x006d18b0
bool TGLocalizationDatabase::ReadHeader( FILE *file, char *fileName ) {
	name = new char[strlen( fileName ) + 1];
	strcpy( name, fileName );
	int magic;
	if ( fread( &magic, 1, 4, file ) == 4 && magic == 0x1701 &&
			fread( &majorVersion, 4, 1, file ) == 1 && majorVersion == 1 &&
			fread( &minorVersion, 4, 1, file ) == 1 && minorVersion == 0 &&
			fread( &entryCount, 4, 1, file ) == 1 && entryCount != 0 ) {
		return true;
	}
	fclose( file );
	return false;
}

/*
================
TGLocalizationDatabase::LoadBuffers

Makes the entries and reads the entry table (three offsets per string), then
the blocks of keys, of wide texts and of file names, each after its size.
The file-name block is the database's own; the others are the caller's to
free.
================
*/
// FUNCTION: STBC 0x006d1980
bool TGLocalizationDatabase::LoadBuffers( FILE *file, char *fileName, TGLStringOffsets **offsetArray, char **idBlock, unsigned short **stringBlock ) {
	entries = new TGLString[entryCount];
	*offsetArray = new TGLStringOffsets[entryCount];
	if ( fread( *offsetArray, sizeof( TGLStringOffsets ), entryCount, file ) != (unsigned int)entryCount ) {
		// BUG: the failure is not returned: the reads go on with the file closed and the blocks freed
		FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	unsigned int sizeOfIDBlock;
	if ( fread( &sizeOfIDBlock, 4, 1, file ) != 1 ) {
		return FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	*idBlock = new char[sizeOfIDBlock];
	if ( fread( *idBlock, sizeOfIDBlock, 1, file ) != 1 ) {
		return FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	int sizeOfStringBlock;
	if ( fread( &sizeOfStringBlock, 4, 1, file ) != 1 ) {
		return FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	*stringBlock = new unsigned short[sizeOfStringBlock];
	if ( fread( *stringBlock, sizeOfStringBlock * 2, 1, file ) != 1 ) {
		return FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	unsigned int sizeOfFilenameBlock;
	if ( fread( &sizeOfFilenameBlock, 4, 1, file ) != 1 ) {
		return FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	fileNameBlock = new char[sizeOfFilenameBlock];
	if ( fread( fileNameBlock, sizeOfFilenameBlock, 1, file ) != 1 ) {
		return FailLoad( file, fileName, offsetArray, idBlock, stringBlock );
	}
	return true;
}

/*
================
TGLocalizationDatabase::FailLoad

Frees the caller's blocks, clears its pointers and closes the file.
================
*/
// FUNCTION: STBC 0x006d1bb0
bool TGLocalizationDatabase::FailLoad( FILE *file, char *fileName, TGLStringOffsets **offsetArray, char **idBlock, unsigned short **stringBlock ) {
	if ( *offsetArray != NULL ) {
		delete[] *offsetArray;
	}
	if ( *idBlock != NULL ) {
		delete[] *idBlock;
	}
	if ( *stringBlock != NULL ) {
		delete stringBlock;	// BUG: frees the caller's pointer variable, not the text block
	}
	*idBlock = NULL;
	*offsetArray = NULL;
	*stringBlock = NULL;
	fclose( file );
	return false;
}

/*
================
TGLocalizationDatabase::BuildEntries

Fills the entries from the table, kept sorted by key hash: an entry whose
hash is above the last one's is appended, any other is inserted at its
place. Fails on two keys of one hash.

The later TG build's loader (Tesla_pt.exe 0xD18057) indexes the table by record
and fills each entry through three setters in this order, as retail does at
0x6D1C36-0x6D1C64, 0x6D1CAC-0x6D1CDC and 0x6D1D53-0x6D1D87.
================
*/
// FUNCTION: STBC 0x006d1c20
bool TGLocalizationDatabase::BuildEntries( FILE *file, char *fileName, TGLStringOffsets *offsetArray, char *idBlock, unsigned short *stringBlock ) {
	entries[0].SetStringHash( TGHashString( idBlock + offsetArray[0].key ) );
	entries[0].SetStringData( stringBlock + offsetArray[0].text );
	entries[0].SetMediaFileName( fileNameBlock + offsetArray[0].fileName );
	for ( unsigned int i = 1; i < (unsigned int)entryCount; i++ ) {
		unsigned int lastHash = entries[i - 1].stringHash;
		if ( (unsigned int)TGHashString( idBlock + offsetArray[i].key ) > lastHash ) {
			entries[i].SetStringHash( TGHashString( idBlock + offsetArray[i].key ) );
			entries[i].SetStringData( stringBlock + offsetArray[i].text );
			entries[i].SetMediaFileName( fileNameBlock + offsetArray[i].fileName );
		} else {
			unsigned int index = FindInsertIndex( TGHashString( idBlock + offsetArray[i].key ), i );
			unsigned int foundHash = entries[index].stringHash;
			if ( (unsigned int)TGHashString( idBlock + offsetArray[i].key ) == foundHash ) {
				return false;
			}
			memmove( &entries[index + 1], &entries[index], ( i - index ) * sizeof( TGLString ) );
			entries[index].SetStringHash( TGHashString( idBlock + offsetArray[i].key ) );
			entries[index].SetStringData( stringBlock + offsetArray[i].text );
			entries[index].SetMediaFileName( fileNameBlock + offsetArray[i].fileName );
		}
	}
	return true;
}

/*
================
TGLocalizationDatabase::FindInsertIndex

Where among the first count entries (sorted by hash) an entry of the hash
goes: a binary search down to two neighbours, the upper one.
================
*/
// FUNCTION: STBC 0x006d1dd0
unsigned int TGLocalizationDatabase::FindInsertIndex( unsigned int keyHash, unsigned int count ) {
	unsigned int low = 0;
	unsigned int high = count - 1;
	do {
		unsigned int middle = ( high + low ) >> 1;
		if ( keyHash > entries[middle].stringHash ) {
			low = middle;
		} else {
			high = middle;
		}
	} while ( high - low > 1 );
	return high;
}

/*
================
TGLocalizationDatabase::GetString

The string of the key; the database's empty string for a missing key.
================
*/
// FUNCTION: STBC 0x006d1e10 ?GetString@TGLocalizationDatabase@@QAEPAVTGString@@PAD@Z
TGString *TGLocalizationDatabase::GetString( char *key ) {
	if ( key == NULL ) {
		return &missingString;
	}
	int index = FindString( key );
	if ( index == -1 ) {
		return &missingString;
	}
	return &entries[index].stringData;
}

/*
================
TGLocalizationDatabase::HasString
================
*/
// FUNCTION: STBC 0x006d1e50 ?HasString@TGLocalizationDatabase@@QAE_NPAD@Z
bool TGLocalizationDatabase::HasString( char *key ) {
	return FindString( key ) != -1 ? true : false;
}

/*
================
TGLocalizationDatabase::GetFilename

The file the key's string was read from; NULL for a missing key.
================
*/
// FUNCTION: STBC 0x006d1e70 ?GetFilename@TGLocalizationDatabase@@QAEPADPAD@Z
char *TGLocalizationDatabase::GetFilename( char *key ) {
	int index = FindString( key );
	if ( index == -1 ) {
		return NULL;
	}
	return entries[index].mediaFileName;
}

/*
================
TGLocalizationDatabase::FindString

Binary search of the entries by the hash of the key.
================
*/
// FUNCTION: STBC 0x006d1ea0
int TGLocalizationDatabase::FindString( char *key ) {
	unsigned int hash = TGHashString( key );
	unsigned int low = 0;
	unsigned int high = entryCount - 1;
	while ( high >= low && high != (unsigned int)-1 ) {
		unsigned int middle = ( high + low ) >> 1;
		unsigned int entryHash = entries[middle].stringHash;
		if ( hash == entryHash ) {
			return middle;
		}
		if ( hash < entryHash ) {
			high = middle - 1;
		} else {
			low = middle + 1;
		}
	}
	return -1;
}

/*
================
TGLocDBWrapperSerialize
================
*/
// FUNCTION: STBC 0x006d1ef0
bool TGLocDBWrapperSerialize( PyObject *instance, PyObject **state ) {
	TGLocalizationDatabase *database = NULL;
	PyEmbed::GetTypedObjectPointer( instance, (void **)&database, "TGLocalizationDatabase" );
	if ( database == NULL ) {
		return false;
	}
	*state = PyString_FromString( database->GetName() );
	return true;
}

/*
================
TGLocDBWrapperUnserialize
================
*/
// FUNCTION: STBC 0x006d1f40
bool TGLocDBWrapperUnserialize( PyObject *instance, PyObject *state ) {
	TGLocalizationDatabase *database = g_kLocalizationManager.Load( PyString_AsString( state ), false );
	if ( database == NULL ) {
		return false;
	}
	PyObject_SetAttrString( instance, "this", PyEmbed::NewPointerString( (unsigned int)database, "TGLocalizationDatabase" ) );
	return true;
}
