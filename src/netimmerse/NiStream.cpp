// NiStream.cpp -- loading and saving NetImmerse object graphs

#include "NiRTLib.h"
#include <math.h>

#include "NiStream.h"
#include "NiObject.h"
#include "renderer/NiImage.h"
#include "NiFile.h"
#include "NiFilename.h"
#include "NiMemStream.h"
#include "NiSystem.h"
#include <stdio.h>
#include <string.h>

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00818de0 _$E56
// FUNCTION: STBC 0x00818f00 _$E63
// FUNCTION: STBC 0x00818f10 _$E77

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00818ee0 _$E92
// FUNCTION: STBC 0x00818d00 _$E17
// FUNCTION: STBC 0x00818d20 _$E15
// FUNCTION: STBC 0x00818d30 _$E23
// FUNCTION: STBC 0x00818d50 _$E21

// DATA: STBC 0x9A2B98 ?loaders@NiStream@@2PAV?$NiTStringMap@P6AXAAVNiStream@@AAPAVNiObject@@@Z@@A
NiTStringMap<NiStream::CreateFunction> *NiStream::loaders;
// DATA: STBC 0x9A2B9C ?envPath@NiStream@@2PADA
char *NiStream::envPath;

// DATA: STBC 0x979498
const char *NiStream::nifHeader[] = {
	"NetImmerse File Format, Version 3.1",
	"Numerical Design Limited, Chapel Hill, NC 27514",
	"Copyright (c) 1996-2000",
	"All Rights Reserved"
};

// DATA: STBC 0x9794A8
unsigned int NiStream::hashTableSize = 32768;

// DATA: STBC 0x9794AC
char NiStream::topLevelObject[] = "Top Level Object";
// DATA: STBC 0x9794C0
char NiStream::endOfFile[] = "End Of File";

// DATA: STBC 0x9794CC
unsigned int NiStream::defaultChunkSize = 1024;

// DATA: STBC 0x9794D0
char NiStream::streamOkay[] = "stream okay";
// DATA: STBC 0x9794DC
char NiStream::fileNotLoaded[] = "cannot load file";
// DATA: STBC 0x9794F0
char NiStream::notNifFile[] = "is not a NIF file";
// DATA: STBC 0x979504
char NiStream::olderVersion[] = "is older version, expecting";
// DATA: STBC 0x979520
char NiStream::laterVersion[] = "is later version, expecting";
// DATA: STBC 0x97953C
char NiStream::noCreateFunction[] = "cannot find create function";

// DATA: STBC 0x89A74C
const unsigned int NiStream::nifVersionNumber = 32;
// DATA: STBC 0x89A750
const char NiStream::nifMinVersion[] = "3.0";
// DATA: STBC 0x89A754
const char NiStream::nifMaxVersion[] = "3.1";
// DATA: STBC 0x89A758
const unsigned int NiStream::nifHeaderCount = 4;

// The two hash constants are one declaration: retail initialises both in one
// function (0x816BB0), which VC6 emits per declaration.
// FUNCTION: STBC 0x00816bb0 _$E80
// DATA: STBC 0x9A2A80
double NiStream::doubleHashTableSize = NiStream::hashTableSize,
// DATA: STBC 0x9A2978
	NiStream::hashMultiplier = ( sqrt( 5.0 ) - 1.0 ) * 0.5;

// DATA: STBC 0x9A2980
char NiStream::lastLoadedRTTI[256];

// DATA: STBC 0x9A2A8C
unsigned int NiStream::lastError;
// DATA: STBC 0x9A2A94
char NiStream::lastErrorMessage[256];

// the unit's static initializer (0x816BF0) sums the header lines into it
// DATA: STBC 0x9A2B94
unsigned int NiStream::nifHeaderSize;

// The unit's start-up and shut-down: an object at file scope (its exit
// destructor has no guard) whose constructor measures the header and clears
// the error, and whose destructor frees the loader map and the search path.
// The class and the object are ours (invented).
class NiStreamStatics {
public:
	NiStreamStatics() {
		NiStream::nifHeaderSize = 0;
		for ( unsigned int i = 0; i < NiStream::nifHeaderCount; i++ ) {
			NiStream::nifHeaderSize += strlen( NiStream::nifHeader[i] ) + 1;
		}
		NiStream::ResetLastErrorInfo();
	}
	~NiStreamStatics() {
		delete NiStream::loaders;
		delete [] NiStream::envPath;
	}
};

// FUNCTION: STBC 0x00816bf0 _$E85
// FUNCTION: STBC 0x00816c40 _$E83
static NiStreamStatics streamStatics;

// the size of the files' read and write buffers
#define FILE_BUFFER_SIZE	10240

/*
================
NiStream::NiStream

An empty stream: no streams attached, an empty link ID map, and its own
map imagePalette. Clears the last load error.
================
*/
// FUNCTION: STBC 0x816C60
NiStream::NiStream() : linkIDs( 1024, 1024 ) {
	istr = 0;
	ostr = 0;
	fileVersion[0] = 0;
	creatingObjects = false;
	linkingObjects = false;
	loadBufferSize = 0;
	loadBufferRead = 0;
	loadBufferLeft = 0;
	loadState = LOAD_DONE;
	buffer = 0;
	hash = new NiLinkIDItem *[hashTableSize];
	assert( hash );
	memset( hash, 0, hashTableSize * sizeof( NiLinkIDItem * ) );
	linkIDCount = 0;
	debugLoad = false;
	fileName = 0;
	ownsImagePalette = true;
	imagePalette = new NiTStringMap<NiPointer<NiImage> >;
	loadRecord = 0;
	ResetLastErrorInfo();
}

/*
================
NiStream::~NiStream

Deletes the attached streams, releases the top-level objects and empties
the link ID map.
================
*/
// FUNCTION: STBC 0x816DA0
NiStream::~NiStream() {
	delete istr;
	delete ostr;
	RemoveAllObjects();
	RemoveAllHashObjects();
	delete [] hash;
	delete [] buffer;
	delete [] fileName;
	if ( ownsImagePalette ) {
		delete imagePalette;
	}
}

/*
================
NiStream::InsertObject

Adds a top-level object once, keeping a reference to it; NULL is
skipped.
================
*/
// FUNCTION: STBC 0x816F10 ?InsertObject@NiStream@@QAEXPAVNiObject@@@Z
// RULE-EXCEPTION: R35, the one-statement test has no braces: its two units are what LoadStream (0x8176B0) needs to expand HashFunction
void NiStream::InsertObject( NiObject *object ) {
	if ( object ) {
		unsigned int i;
		for ( i = 0; i < topObjects.GetSize(); i++ ) {
			if ( object == topObjects.GetAt( i ) )
				break;
		}
		if ( i == topObjects.GetSize() ) {
			object->IncRefCount();
			topObjects.Add( object );
		}
	}
}

/*
================
NiStream::RemoveObject

Drops a top-level object and its reference (Gamebryo 1.2.2:
NiStream::RemoveObject).
================
*/
// FUNCTION: STBC 0x817000
void NiStream::RemoveObject( NiObject *object ) {
	for ( unsigned int i = 0; i < topObjects.GetSize(); i++ ) {
		if ( object == topObjects.GetAt( i ) ) {
			topObjects.RemoveAt( i );
			object->DecRefCount();
			return;
		}
	}
}

/*
================
NiStream::RemoveAllObjects
================
*/
// FUNCTION: STBC 0x817070
// RULE-EXCEPTION: R35, the one-statement test has no braces: its two units are what LoadStream (0x8176B0) needs to expand HashFunction
void NiStream::RemoveAllObjects() {
	for ( unsigned int i = 0; i < topObjects.GetSize(); i++ ) {
		NiObject *object = topObjects.GetAt( i );
		if ( object )
			object->DecRefCount();
	}
	topObjects.RemoveAll();
	linkIDs.RemoveAll();
	linkIndex = 0;
}

/*
================
NiStream::IsTopLevelObject

Whether the object is one of the top-level objects.
================
*/
// FUNCTION: STBC 0x8170F0
bool NiStream::IsTopLevelObject( NiObject *object ) {
	for ( unsigned int i = 0; i < topObjects.GetSize(); i++ ) {
		if ( object == topObjects.GetAt( i ) ) {
			return true;
		}
	}
	return false;
}

/*
================
NiStream::HashFunction
================
*/
// FUNCTION: STBC 0x817120
unsigned int NiStream::HashFunction( NiObject *linkID ) {
	double fraction = fmod( (unsigned int)linkID * hashMultiplier, 1.0 );
	return (unsigned int)floor( doubleHashTableSize * fraction );
}

/*
================
NiStream::InsertHashObject

Enters an object under its link ID, with the current load record; false
when the link ID is already in the map.
================
*/
// FUNCTION: STBC 0x817170 ?InsertHashObject@NiStream@@QAE_NPAVNiObject@@0@Z
bool NiStream::InsertHashObject( NiObject *linkID, NiObject *object ) {
	assert( object );
	unsigned int index = HashFunction( linkID );
	NiLinkIDItem *item = hash[index];
	while ( item ) {
		if ( linkID == item->linkID ) {
			return false;
		}
		item = item->next;
	}

	item = new NiLinkIDItem;
	assert( item );
	item->linkID = linkID;
	item->object = object;
	item->record = loadRecord;
	item->unknown0C = false;
	item->next = hash[index];
	hash[index] = item;
	linkIDCount++;
	return true;
}

/*
================
NiStream::ChangeHashObject

Replaces the object entered under linkID, which must be in the map.
================
*/
// FUNCTION: STBC 0x817220
void NiStream::ChangeHashObject( NiObject *linkID, NiObject *object ) {
	assert( object );
	// (uiIndex: name invented; fits the /Od frame order; pItem is the debug copy's assert text)
	unsigned int uiIndex = HashFunction( linkID );
	NiLinkIDItem *pItem = hash[uiIndex];
	assert( pItem );
	while ( linkID != pItem->linkID ) {
		pItem = pItem->next;
		assert( pItem );
	}
	pItem->object = object;
}

/*
================
NiStream::RemoveAllHashObjects

Empties the link ID map, deleting the items' load records.
================
*/
// FUNCTION: STBC 0x8172A0
void NiStream::RemoveAllHashObjects() {
	for ( unsigned int i = 0; i < hashTableSize; i++ ) {
		while ( hash[i] ) {
			NiLinkIDItem *next = hash[i]->next;
			delete hash[i]->record;
			delete hash[i];
			hash[i] = next;
		}
	}
	linkIDCount = 0;
}

/*
================
NiStream::GetLinkObject

The object at index in the stream order, found through its link ID; makes
its load record current. The object must be in the map (the debug copy's
assert( pItem ), AnimOnly.exe 0x419DCB, NiStream.cpp).
================
*/
// FUNCTION: STBC 0x817320
NiObject *NiStream::GetLinkObject( unsigned int index ) {
	NiObject *linkID = linkIDs.GetAt( index );
	unsigned int hashIndex = HashFunction( linkID );
	NiLinkIDItem *item = hash[hashIndex];
	while ( item && item->linkID != linkID ) {
		item = item->next;
	}
	assert( item );
	loadRecord = item->record;
	return item->object;
}

/*
================
NiStream::GetObjectFromLinkID

The loaded object saved under linkID; NULL when there is none.
================
*/
// FUNCTION: STBC 0x8173A0
NiObject *NiStream::GetObjectFromLinkID( NiObject *linkID ) {
	unsigned int index = HashFunction( linkID );
	NiLinkIDItem *item = hash[index];
	while ( item ) {
		if ( linkID == item->linkID ) {
			return item->object;
		}
		item = item->next;
	}
	return 0;
}

/*
================
NiStream::LoadHeader

The format line must match up to the version, and the version must lie
between the oldest and the current one; a version of three characters
gets a "0" (3.1 reads as 3.10). The copyright lines are only measured.
================
*/
// FUNCTION: STBC 0x817420
bool NiStream::LoadHeader() {
	const unsigned int LINE_SIZE = 128;	// (name invented; fits the /Od frame order)
	char lineBuffer[LINE_SIZE];	// (name invented; fits the /Od frame order)
	unsigned int i;
	istr->GetLine( lineBuffer, LINE_SIZE );
	if ( strcmp( lineBuffer, nifHeader[0] ) != 0 ) {
		unsigned int length = strlen( nifHeader[0] );
		for ( i = 0; i < length; i++ ) {
			if ( lineBuffer[i] != nifHeader[0][i] ) {
				break;
			}
		}
		if ( i < nifVersionNumber ) {
			lastError = 2;
			strcpy( lastErrorMessage, notNifFile );
			return false;
		}

		strcpy( fileVersion, &lineBuffer[nifVersionNumber] );
		if ( strlen( fileVersion ) == 3 ) {
			strcat( fileVersion, "0" );
		}
		// BUG: the "expecting" part of both messages starts where the format lines first differ, not at the version
		if ( strcmp( nifMinVersion, fileVersion ) > 0 ) {
			lastError = 3;
			sprintf( lastErrorMessage, "%s %s %s", fileVersion, olderVersion, &nifHeader[0][i] );
			return false;
		}
		if ( strcmp( fileVersion, nifMaxVersion ) > 0 ) {
			lastError = 4;
			sprintf( lastErrorMessage, "%s %s %s", fileVersion, laterVersion, &nifHeader[0][i] );
			return false;
		}
	} else {
		strcpy( fileVersion, nifMaxVersion );
	}

	for ( i = 1; i < nifHeaderCount; i++ ) {
		istr->GetLine( lineBuffer, LINE_SIZE );
		if ( strlen( lineBuffer ) != strlen( nifHeader[i] ) ) {
			lastError = 2;
			strcpy( lastErrorMessage, notNifFile );
			return false;
		}
	}
	return true;
}

/*
================
NiStream::LoadStream

Creates each object through its class's creation function, which loads
it; then links every object and lets each finish. A class without a
creation function stops the load with hints on the debug output.
Statements and asserts as the debug copy has them (AnimOnly.exe 0x41A10E,
NiStream.cpp: assert( bFound ), assert( bSuccessful )).
================
*/
// FUNCTION: STBC 0x8176B0
bool NiStream::LoadStream() {
	if ( !LoadHeader() ) {
		return false;
	}

	RemoveAllObjects();

	NiObject *object;
	while ( true ) {
		char *name;
		LoadInitialString( name );
		if ( strcmp( name, endOfFile ) == 0 ) {
			delete [] name;
			break;
		}

		bool topLevel = strcmp( name, topLevelObject ) == 0;
		if ( topLevel ) {
			delete [] name;
			LoadInitialString( name );
		}
		strcpy( lastLoadedRTTI, name );

		CreateFunction create;
		bool found = loaders->GetAt( name, create );
		if ( !found ) {
			char message[256];
			sprintf( message, "\nNiStream: Unable to find loader for class %s.\n", name );
			NiOutputDebugString( message );
			NiOutputDebugString( "* Make sure you are linking in the library " );
			NiOutputDebugString( "that contains this class.\n" );
			NiOutputDebugString( "* Make sure one of your source files " );
			NiOutputDebugString( "includes the top level header file for " );
			NiOutputDebugString( "that library\n\n" );
			lastError = 5;
			sprintf( lastErrorMessage, "%s %s", noCreateFunction, name );
			delete [] name;
			return false;
		}
		assert( found );
		delete [] name;

		object = 0;
		create( *this, object );
		if ( topLevel ) {
			InsertObject( object );
		}
	}

	unsigned int i;
	for ( i = 0; i < linkIDs.GetSize(); i++ ) {
		object = GetLinkObject( i );
		object->LinkObject( *this );
	}
	for ( i = 0; i < linkIDs.GetSize(); i++ ) {
		object = GetLinkObject( i );
		object->PostLinkObject();
	}
	if ( debugLoad ) {
		bool successful = DebugLoadSuccessful();
		assert( successful );
	}
	RemoveAllHashObjects();
	loadRecord = 0;
	return true;
}

/*
================
NiStream::Load
================
*/
// FUNCTION: STBC 0x817A40 ?Load@NiStream@@QAE_NPBD@Z
bool NiStream::Load( const char *file ) {
	if ( file ) {
		delete [] fileName;
		fileName = new char[strlen( file ) + 1];
		strcpy( fileName, file );
		NiStandardizeFilePath( fileName );
	}

	istr = new NiFile( fileName, NiFile::READ_ONLY, FILE_BUFFER_SIZE );
	if ( !istr ) {
		lastError = 1;
		sprintf( lastErrorMessage, "%s %s", file, fileNotLoaded );
		return false;
	}
	if ( !*istr ) {
		delete istr;
		istr = 0;
		lastError = 1;
		sprintf( lastErrorMessage, "%s %s", file, fileNotLoaded );
		return false;
	}
	bool result = LoadStream();
	delete istr;
	istr = 0;
	return result;
}

/*
================
NiStream::Load
================
*/
// FUNCTION: STBC 0x817B60 ?Load@NiStream@@QAE_NPADH@Z
bool NiStream::Load( char *buffer, int size ) {
	istr = new NiMemStream( buffer, size );
	if ( !istr ) {
		return false;
	}
	bool result = LoadStream();
	delete istr;
	istr = 0;
	return result;
}

/*
================
NiStream::SaveHeader
================
*/
// FUNCTION: STBC 0x817C00
void NiStream::SaveHeader() {
	assert( ostr );
	for ( unsigned int i = 0; i < nifHeaderCount; i++ ) {
		ostr->PutS( nifHeader[i] );
		ostr->PutS( "\n" );
	}
}

/*
================
NiStream::SaveStream

The top-level objects register what they reach in the stream order; each
object is then saved after its class name.
================
*/
// FUNCTION: STBC 0x817C30
bool NiStream::SaveStream() {
	SaveHeader();
	linkIDs.RemoveAll();

	unsigned int i;
	NiObject *object;
	for ( i = 0; i < topObjects.GetSize(); i++ ) {
		object = topObjects.GetAt( i );
		if ( object ) {
			object->RegisterStreamables( *this );
		}
	}

	for ( i = 0; i < linkIDs.GetSize(); i++ ) {
		object = linkIDs.GetAt( i );
		if ( IsTopLevelObject( object ) ) {
			SaveCString( topLevelObject );
		}
		object->SaveBinary( *this );
	}
	SaveCString( endOfFile );

	RemoveAllHashObjects();
	return true;
}

/*
================
NiStream::Save
================
*/
// FUNCTION: STBC 0x817DD0 ?Save@NiStream@@QAE_NPBD@Z
bool NiStream::Save( const char *file ) {
	if ( file ) {
		delete [] fileName;
		fileName = new char[strlen( file ) + 1];
		strcpy( fileName, file );
		NiStandardizeFilePath( fileName );
	}

	ostr = new NiFile( fileName, NiFile::WRITE_ONLY, FILE_BUFFER_SIZE );
	if ( !ostr ) {
		return false;
	}
	if ( !*ostr ) {
		delete ostr;
		ostr = 0;
		return false;
	}
	bool result = SaveStream();
	delete ostr;
	ostr = 0;
	return result;
}

/*
================
NiStream::Save

The caller frees the block.
================
*/
// FUNCTION: STBC 0x817ED0 ?Save@NiStream@@QAE_NAAPADAAH@Z
bool NiStream::Save( char *&buffer, int &size ) {
	NiMemStream *memStream = new NiMemStream;
	ostr = memStream;
	if ( !ostr ) {
		return false;
	}
	bool bSuccessful = SaveStream();	// the name of LoadStream's asserted result (NiStream.cpp); fits the /Od frame order
	size = memStream->GetSize();
	buffer = (char *)memStream->Str();
	delete ostr;
	ostr = 0;
	return bSuccessful;
}

/*
================
NiStream::IncrementalLoad

Opens the file, reads its header and sets up the memory copy of the rest
for LoadChunk to fill.
================
*/
// FUNCTION: STBC 0x817F80
bool NiStream::IncrementalLoad( const char *file ) {
	if ( !file ) {
		return false;
	}
	delete [] fileName;
	fileName = new char[strlen( file ) + 1];
	strcpy( fileName, file );
	NiStandardizeFilePath( fileName );

	unsigned int fileSize = NiGetFileSize( fileName );
	if ( !fileSize ) {
		return false;
	}

	istr = new NiFile( fileName, NiFile::READ_ONLY, FILE_BUFFER_SIZE );
	if ( !istr ) {
		return false;
	}
	if ( !*istr ) {
		delete istr;
		istr = 0;
		return false;
	}
	if ( !LoadHeader() ) {
		delete istr;
		istr = 0;
		return false;
	}

	RemoveAllObjects();
	loadRecord = 0;

	loadBufferSize = fileSize - nifHeaderSize;
	if ( fileVersion[3] == '0' ) {
		loadBufferSize++;
	}
	buffer = new char[loadBufferSize];
	assert( buffer );
	loadBufferLeft = loadBufferSize;
	loadBufferRead = 0;
	creatingObjects = false;
	linkingObjects = false;
	return true;
}

/*
================
NiStream::IncrementalLoadObject

As LoadStream's loop, for one object.

The class names are read through LoadInitialString, as the SDK's debug
NetImmerse 3.1 reads them here and in LoadStream (AnimOnly.exe 0x41AD44,
0x41A10E).
================
*/
// FUNCTION: STBC 0x818150
bool NiStream::IncrementalLoadObject() {
	if ( creatingObjects ) {
		char *pName;	// (name invented; fits the /Od frame order)
		LoadInitialString( pName );
		if ( strcmp( pName, endOfFile ) == 0 ) {
			delete [] pName;
			creatingObjects = false;
			linkingObjects = true;
			linkIndex = 0;
			return creatingObjects;
		}

		bool bTopLevel = strcmp( pName, topLevelObject ) == 0;	// (name invented; fits the /Od frame order)
		if ( bTopLevel ) {
			delete [] pName;
			LoadInitialString( pName );
		}
		strcpy( lastLoadedRTTI, pName );

		CreateFunction create;
		bool bFound = loaders->GetAt( pName, create );
		assert( bFound );
		delete [] pName;

		NiObject *object = 0;
		// BUG: in the release build a class without a creation function isn't caught, and create is garbage
		create( *this, object );
		if ( bTopLevel ) {
			InsertObject( object );
		}
	}
	return creatingObjects;
}

/*
================
NiStream::IncrementalLinkObject

After the last object, lets every object finish, empties the link ID map
and closes the memory copy.
================
*/
// FUNCTION: STBC 0x8183D0
bool NiStream::IncrementalLinkObject() {
	if ( linkingObjects ) {
		NiObject *object = GetLinkObject( linkIndex );
		object->LinkObject( *this );
		linkIndex++;
		if ( linkIndex >= linkIDs.GetSize() ) {
			for ( unsigned int i = 0; i < linkIDs.GetSize(); i++ ) {
				object = GetLinkObject( i );
				object->PostLinkObject();
			}
			linkingObjects = false;
			RemoveAllHashObjects();
			delete istr;
			istr = 0;
		}
	}
	return linkingObjects;
}

/*
================
NiStream::LoadChunk

Reading the file ends by putting the memory copy behind the input stream.
================
*/
// FUNCTION: STBC 0x818560
unsigned int NiStream::LoadChunk( unsigned int bytes ) {
	if ( loadBufferLeft > 0 ) {
		if ( !bytes ) {
			bytes = defaultChunkSize;
		}
		if ( bytes > loadBufferLeft ) {
			bytes = loadBufferLeft;
		}
		unsigned int bytesRead = istr->Read( buffer + loadBufferRead, bytes );
		assert( bytesRead == bytes );
		loadBufferRead += bytes;
		loadBufferLeft -= bytes;
		if ( !loadBufferLeft ) {
			// the file is closed as everywhere else, then the copy opened
			delete istr;
			istr = 0;
			istr = new NiMemStream( buffer, loadBufferSize );
			assert( istr );
			creatingObjects = true;
		}
		loadState = LOAD_READING;
		return LOAD_READING;
	} else if ( creatingObjects ) {
		IncrementalLoadObject();
		loadState = LOAD_CREATING;
		return LOAD_CREATING;
	} else if ( linkingObjects ) {
		IncrementalLinkObject();
		if ( !linkingObjects ) {
			delete [] buffer;
			buffer = 0;
			loadBufferSize = 0;
		}
		loadState = LOAD_LINKING;
		return LOAD_LINKING;
	} else {
		loadState = LOAD_DONE;
		return LOAD_DONE;
	}
}

/*
================
NiStream::ResolveFilePath

Looks for the file at path: as given, then in the current directory (the
path without its drive and directory), then in the directory of the file
the stream works on (fileName), then in each directory of the search
path. On success path is replaced by a new copy of the path found.
================
*/
// FUNCTION: STBC 0x818680
bool NiStream::ResolveFilePath( char *&path ) {
	bool found = false;
	char *streamDir = new char[NiFilename::GetMaxPathLen()];
	char *fullPath = new char[NiFilename::GetMaxPathLen()];

	streamDir[0] = 0;
	if ( fileName ) {
		NiFilename streamFilename( fileName );
		streamFilename.SetFilename( "" );
		streamFilename.SetExt( "" );
		streamFilename.GetFullPath( streamDir );
	}
	NiStandardizeFilePath( streamDir );

	NiFilename filename( path );
	filename.GetFullPath( fullPath );
	NiStandardizeFilePath( fullPath );
	if ( NiAccess( fullPath, 0 ) == 0 ) {
		found = true;
	}
	if ( !found ) {
		filename.SetDrive( "" );
		filename.SetDir( "" );
		filename.GetFullPath( fullPath );
		if ( NiAccess( fullPath, 0 ) == 0 ) {
			found = true;
		}
	}
	if ( !found ) {
		filename.SetDir( streamDir );
		filename.GetFullPath( fullPath );
		if ( NiAccess( fullPath, 0 ) == 0 ) {
			found = true;
		}
	}
	if ( !found && envPath ) {
		// the entries are cut out in place, and the separators put back
		char *dir = envPath;
		bool last = false;
		do {
			char *separator = strchr( dir, ';' );
			if ( separator ) {
				*separator = 0;
			} else {
				last = true;
			}
			filename.SetDir( dir );
			filename.GetFullPath( fullPath );
			if ( NiAccess( fullPath, 0 ) == 0 ) {
				found = true;
				last = true;
			}
			if ( separator ) {
				*separator = ';';
				dir = separator + 1;
			}
		} while ( !last );
	}

	if ( found ) {
		delete [] path;
		path = new char[strlen( fullPath ) + 1];
		strcpy( path, fullPath );
	} else {
		assert( found );
	}
	delete [] fullPath;
	delete [] streamDir;
	return found;
}

/*
================
NiStream::SetEnvFilePath

An empty or NULL list clears the search path.
================
*/
// FUNCTION: STBC 0x818990
void NiStream::SetEnvFilePath( const char *searchPath_ ) {
	delete [] envPath;
	envPath = 0;
	if ( searchPath_ && strlen( searchPath_ ) > 0 ) {
		envPath = new char[strlen( searchPath_ ) + 1];
		strcpy( envPath, searchPath_ );
	}
}

/*
================
NiStream::LoadCString

Reads a string saved by SaveCString into a new block; NULL for an empty
or missing string.
================
*/
// FUNCTION: STBC 0x818A00
void NiStream::LoadCString( char *&string ) {
	assert( istr && string == 0 );
	int length;
	NiStreamLoadBinary( *this, length );
	if ( length > 0 ) {
		string = new char[length + 1];
		assert( string );
		istr->Read( string, length );
		string[length] = 0;
	} else {
		string = 0;
	}
}

/*
================
NiStream::LoadInitialString

Reads a string saved by SaveCString into a new block, which an empty string
gets too.
================
*/
// FUNCTION: STBC 0x818A60
void NiStream::LoadInitialString( char *&string ) {
	assert( istr );
	int length;
	NiStreamLoadBinary( *this, length );
	assert( length > 0 );
	string = new char[length + 1];
	assert( string );
	istr->Read( string, length );
	string[length] = 0;
	assert( ( string[0] == 'N' && string[1] == 'i' ) || ( strcmp( string, topLevelObject ) == 0 )
			|| ( strcmp( string, endOfFile ) == 0 ) );
}

/*
================
NiStream::SaveCString

The length, then the characters without the terminator; NULL saves as the
empty string.
================
*/
// FUNCTION: STBC 0x818AB0
void NiStream::SaveCString( const char *string ) {
	assert( ostr );
	int length = string ? strlen( string ) : 0;
	NiStreamSaveBinary( *this, length );
	if ( length > 0 ) {
		ostr->Write( string, length );
	}
}

/*
================
NiStream::SetImagePalette

Gives the stream the map of shared images to use (the stream no longer owns
its map), or with NULL goes back to a map of its own, created anew.
================
*/
// FUNCTION: STBC 0x818B00
void NiStream::SetImagePalette( NiTStringMap<NiPointer<NiImage> > *map ) {
	if ( imagePalette == map ) {
		return;
	}

	if ( map ) {
		if ( ownsImagePalette ) {
			delete imagePalette;
		}
		ownsImagePalette = false;
		imagePalette = map;
	} else if ( !ownsImagePalette ) {
		ownsImagePalette = true;
		imagePalette = new NiTStringMap<NiPointer<NiImage> >;
	}
}

/*
================
NiStream::GetImagePalette

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x818BD0
const NiTStringMap<NiPointer<NiImage> > *NiStream::GetImagePalette() const {
	return imagePalette;
}

/*
================
NiStream::SetImage

The map keeps a reference to the image.
================
*/
// FUNCTION: STBC 0x818BE0
void NiStream::SetImage( char *name, NiImage *image ) {
	imagePalette->SetAt( name, image );
}

/*
================
NiStream::GetImage

NULL when no image is kept under the name.
================
*/
// FUNCTION: STBC 0x818C10
NiImage *NiStream::GetImage( char *name ) {
	NiPointer<NiImage> image;
	if ( imagePalette->GetAt( name, image ) ) {
		return image;
	}
	return 0;
}

/*
================
NiStream::DebugLoadSuccessful

False at the first object that differs from its original.
================
*/
// FUNCTION: STBC 0x818CB0
bool NiStream::DebugLoadSuccessful() {
	for ( unsigned int i = 0; i < hashTableSize; i++ ) {
		NiLinkIDItem *item = hash[i];
		while ( item ) {
			if ( !item->linkID->IsEqual( item->object ) ) {
				return false;
			}
			item = item->next;
		}
	}
	return true;
}
