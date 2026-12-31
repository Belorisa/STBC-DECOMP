/*
===============================================================================

	NiStream.h

	Loads and saves NetImmerse object graphs (NIF files). Objects read and
	write their members through the stream's input and output byte streams.

	Evidence: the constructor (0x816C60) and destructor (0x816DA0) give the
	layout; the version check (0x817420) names the format ("is not a NIF
	file", "3.0"). NiStream has no vtable. Members without name evidence keep
	their offsets as names.

===============================================================================
*/

#ifndef __NISTREAM_H__
#define __NISTREAM_H__

#include <assert.h>
#include "NiBinaryStream.h"
#include "NiSystem.h"
#include "NiTArray.h"
#include "NiTStringMap.h"
#include "NiPointer.h"

class NiObject;
class NiImage;

class NiLinkIDItem;

/*
===============================================================================

	Load records: what an object's LoadBinary reads for LinkObject to
	resolve once every object exists, chiefly the link IDs of the objects it
	points to. Each class's creation function allocates the record of its
	own class and hands it to the stream before calling LoadBinary; the
	link ID map keeps it with the object. The class names are DamageTool.exe's:
	each streamable class X nests its own X::LinkRecord, derived from its base
	class's (??_7LinkRecord@NiStream@@6B@, ??0LinkRecord@NiObject@@QAE@XZ,
	??1LinkRecord@NiObjectNET@@UAE@XZ and 60 more).

	Evidence: every record's destructor leaves the vtable 0x88B840 (one
	slot, the scalar deleting destructor 0x4554D0) behind; NiObject::LoadBinary
	(0x7D8820) stores the object's own link ID at 0x04 of whatever record is
	current, the extra-data records included. NiObject's record (vtable
	0x88C578, constructor 0x7A4D00) clears that link ID at construction; the
	extra-data records (NiExtraData.h) do not derive from it: they have the
	next block's link ID there, unset at construction and cleared at
	destruction. The two are members of their own: AnimOnly.exe reads the
	first through 0x409DF0 and the second through 0x411510, two instances of
	NiStreamLoadBinary.

===============================================================================
*/

class NiStream {
public:
	// FUNCTION: STBC 0x004554d0 ??_GLinkRecord@NiStream@@UAEPAXI@Z @game/TGDimmerController
	class LinkRecord {
	public:
		virtual				~LinkRecord() {}
	};

	// creates an object of a registered class and loads its members
	typedef void		( *CreateFunction )( NiStream &stream, NiObject *&object );

	static NiTStringMap<CreateFunction> *	loaders;	// class name to creation function, created on first use

						NiStream();
						~NiStream();

	// reads a NIF file's objects; false, with an error message, when the
	// file cannot be opened or read. A NULL file reads the file named last.
	// (Gamebryo lineage names)
	bool				Load( const char *file );
	// reads the objects from a block of memory
	bool				Load( char *buffer, int size );
	// writes the top-level objects and everything they reach to a file, or
	// to a new block of memory the caller then owns
	bool				Save( const char *file );
	bool				Save( char *&buffer, int &size );

	// Loading a step at a time (DamageTool.exe's names): IncrementalLoad opens the file
	// and reads the header, then each LoadChunk does one step and says which
	// it did: a chunk of the file read into memory (bytes, 0 for a default
	// of 1024), one object created and loaded, or one object linked;
	// LOAD_DONE once nothing is left.
	enum LoadState {
		LOAD_DONE,
		LOAD_READING,
		LOAD_CREATING,
		LOAD_LINKING
	};

	bool				IncrementalLoad( const char *file );
	unsigned int		LoadChunk( unsigned int bytes );	// a LoadState
protected:
	// one object of the memory copy; false once the end marker is read
	bool				IncrementalLoadObject();
	// links one loaded object; false once all are linked
	bool				IncrementalLinkObject();
public:

	// the top-level objects of the file read last (Gamebryo lineage names)
	unsigned int		GetObjectCount() const { return topObjects.GetSize(); }
	NiObject *			GetObjectAt( unsigned int index ) const { return topObjects.GetAt( index ); }

	// strings: a length, then the characters without the terminator
	void				LoadCString( char *&string );
protected:
	// LoadCString without the empty case, a new block even for a zero
	// length; nothing in retail calls it (DamageTool.exe's name)
	void				LoadInitialString( char *&string );
public:
	void				SaveCString( const char *string );

	const char *		GetFileVersion() const { return fileVersion; }
	NiBinaryStream *	GetIstr() const { return istr; }
	LinkRecord *		GetLoadRecord() const { return loadRecord; }
	void				SetLoadRecord( LinkRecord *record_ ) { loadRecord = record_; }
	NiBinaryStream *	GetOstr() const { return ostr; }

	// an object's link ID is its address when it was saved
	void				SaveLinkID( NiObject *object ) { ostr->Write( &object, sizeof( object ) ); }

	// adds a top-level object, once (Gamebryo 1.1.2's name; DamageTool.exe
	// 0x434480 ?InsertObject@NiStream@@QAEXPAVNiObject@@@Z, identical masked)
	void				InsertObject( NiObject *object );
	// drops one (Gamebryo lineage name); IsTopLevelObject below is whether
	// one is a top-level object (0x8170F0; DamageTool.exe's name)
	void				RemoveObject( NiObject *object );
protected:
	bool				IsTopLevelObject( NiObject *object );
public:

	// the link ID map: false when the link ID is already registered. A link
	// ID is held as the pointer it was when the object was saved, and passed
	// as an NiObject pointer (names and types: DamageTool.exe 0x4356E0,
	// 0x435910 and 0x435790)
	bool				InsertHashObject( NiObject *linkID, NiObject *object );
	NiObject *			GetObjectFromLinkID( NiObject *linkID );
	void				ChangeHashObject( NiObject *linkID, NiObject *object );
protected:
	NiObject *			GetLinkObject( unsigned int index );	// DamageTool.exe's name
public:
	// appends an object to the stream order (name invented; AnimOnly.exe
	// 0x409AD0, called by NiObject::LoadBinary and RegisterStreamables)
	void				AddLinkedObject( NiObject *object ) { linkIDs.Add( object ); }
protected:
	void				RemoveAllHashObjects();	// DamageTool.exe's name
public:

	// finds the file at path, trying the directory at fileName and then
	// each directory of the search path; replaces path with the one found
	// and returns true, or false (0x818680; DamageTool.exe's name)
	bool				ResolveFilePath( char *&path );

	// the ';'-separated directories ResolveFilePath searches; the game reads
	// the list to skip setting it again (names: DamageTool.exe's ms_pcEnvPath,
	// protected there, and SetEnvFilePath, 0x436E80)
	static char *		envPath;
	static void			SetEnvFilePath( const char *searchPath_ );

	// the external images kept by file name in the map imagePalette, so that
	// NiImage::LoadBinary shares one image per file (DamageTool.exe's name)
	void				SetImagePalette( NiTStringMap<NiPointer<NiImage> > *map );
	const NiTStringMap<NiPointer<NiImage> > *	GetImagePalette() const;	// DamageTool.exe 0x4360C0
	void				SetImage( char *name, NiImage *image );
	NiImage *			GetImage( char *name );

protected:
	// The link ID map hashes by multiplication (Knuth): the fraction of
	// linkID times the golden ratio, scaled to the bucket count.
	// DamageTool.exe (0x435690) takes the link ID as an NiObject *; retail's
	// LoadStream calls it where that form's cast, one unit dearer, expands it.
	unsigned int		HashFunction( NiObject *linkID );

	static unsigned int	hashTableSize;		// buckets of the link ID map (DamageTool.exe's ms_uiHashTableSize)
	static double		doubleHashTableSize;	// hashTableSize as a double (DamageTool.exe's ms_dHashTableSize)
	static double		hashMultiplier;		// ( sqrt( 5 ) - 1 ) / 2 (DamageTool.exe's ms_dHashMultiplier)

	static unsigned int	defaultChunkSize;	// the bytes a LoadChunk reads by default (DamageTool.exe's ms_uiDefaultChunkSize)
	static unsigned int	nifHeaderSize;	// the header's bytes, line ends included (DamageTool.exe's ms_uiNifHeaderSize)

	// the file format's texts and numbers, in the order of their data in
	// retail (0x979498, 0x89A74C) and in DamageTool.exe, whose symbols name
	// them (ms_pNifHeader, ms_uiNifHeaderCount, ms_pTopLevelObject, ...).
	// Retail reads neither nifHeaderCount and nifVersionNumber, which VC6
	// folds, nor streamOkay.
	static const char *	nifHeader[];			// the header's lines, each saved with a line end
	static char			topLevelObject[];		// the marker before a top-level object
	static char			endOfFile[];			// the marker after the last object
	static char			streamOkay[];			// the texts of the last error
	static char			fileNotLoaded[];
	static char			notNifFile[];
	static char			olderVersion[];
	static char			laterVersion[];
	static char			noCreateFunction[];
	static const unsigned int	nifVersionNumber;	// where the version starts in the format line
	static const char	nifMinVersion[];		// the oldest and the current format version
	static const char	nifMaxVersion[];
	static const unsigned int	nifHeaderCount;
	static char			lastLoadedRTTI[];		// the class name of the object loaded last

	// the unit's start-up object, which measures the header (NiStream.cpp;
	// the class is ours, invented)
	friend class NiStreamStatics;

	// compares each loaded object with the object at its link ID, the
	// address it was saved from (NiObject::IsEqual); LoadStream calls it
	// when debugLoad is set (DamageTool.exe's name)
	bool				DebugLoadSuccessful();

	// the last load error: the version check (0x817420) sets a code (2: not
	// a NIF file, 3: older version, 4: later version) and its message
	// (DamageTool.exe's ms_uiLastError and ms_pLastErrorMessage)
	static unsigned int	lastError;
	static char			lastErrorMessage[256];
public:
	// (Gamebryo 1.1.2's NiStream.inl; AnimOnly.exe 0x41BCF0)
	static void			ResetLastErrorInfo() { lastError = 0; lastErrorMessage[0] = 0; }

protected:
	// the header: the format line ("NetImmerse File Format, Version 3.1")
	// and three copyright lines; false, with an error message, when the
	// format or version is wrong (Gamebryo lineage names)
	bool				LoadHeader();
	void				SaveHeader();
	// the objects in stream order, each after its class name, a top-level
	// object after a "Top Level Object" marker, and an "End Of File" marker
	bool				LoadStream();
	bool				SaveStream();
public:
	// releases the top-level objects and forgets the stream order (Gamebryo
	// lineage name)
	void				RemoveAllObjects();
protected:

	char				fileVersion[5];	// the format version read from the file ("3.05"); empty until then
	bool				creatingObjects;	// LoadChunk creates objects next (name invented)
	bool				linkingObjects;	// LoadChunk links objects next (name invented)
	unsigned int		linkIndex;		// the next object IncrementalLinkObject links (Gamebryo lineage name)
	unsigned int		loadBufferSize;	// the memory copy of the file past its header (names invented)
	unsigned int		loadBufferRead;	// bytes of it read so far
	unsigned int		loadBufferLeft;	// bytes of it still to read
	LoadState			loadState;		// what the last LoadChunk did
	char *				buffer;			// freed by the destructor (AnimOnly.exe 0x41AA8F, NiStream.cpp: m_pBuffer)
	char *				fileName;		// the file loaded or saved last; freed by the destructor (Gamebryo lineage name)
	// the objects being loaded or saved, in stream order, as their link IDs;
	// the same instantiation as topObjects: the constructor keeps the one
	// vtable address in a register for both arrays
	NiTArray<NiObject *>	linkIDs;
	bool				debugLoad;		// LoadStream checks the load with DebugLoadSuccessful (name invented)
	NiBinaryStream *	istr;			// input stream while loading
	NiBinaryStream *	ostr;			// output stream while saving
	NiTArray<NiObject *>	topObjects;	// the top-level objects (referenced; Gamebryo lineage name)
	LinkRecord *		loadRecord;	// the record of the object being loaded
	unsigned int		linkIDCount;	// items in the link ID map
	NiLinkIDItem **		hash;			// heap block of hashTableSize chain heads (AnimOnly.exe 0x4196CC, NiStream.cpp: m_hash)
	bool				ownsImagePalette;	// the stream made imagePalette and deletes it (name invented)
	// the external images by file name (DamageTool.exe's SetImagePalette and
	// GetImagePalette, 0x435FF0 and 0x4360C0, set and return it); deleted by
	// the destructor when ownsImagePalette is set
	NiTStringMap<NiPointer<NiImage> > *	imagePalette;
};

/*
================
NiLinkIDItem

An entry of the stream's link ID map: a loaded object under the link ID it
was saved with, and its load record. The class name is invented.
================
*/
class NiLinkIDItem {
public:
	NiObject *			linkID;
	NiObject *			object;
	NiStream::LinkRecord *	record;
	bool				unknown0C;	// cleared by InsertHashObject
	NiLinkIDItem *		next;		// the next item in the same bucket
};

/*
================
NiImplementRegister

Defines a streamable class's RegisterLoader function, which adds the class's
creation function to the loader registry once, creating the registry on
first use. Every unit that includes the class's header calls it from a
static initializer.

The registry code is part of the macro, not an inline function: VC6 never
inlines a function whose new-expression needs an unwind state, yet every
RegisterLoader in retail creates the registry in its own body. The assert is
the debug build's, in every class's (122 sites of AnimOnly.exe, NiObject's at
0x4096E5).
================
*/
#define NiImplementRegister( classname ) \
	int classname::RegisterLoader() { \
		static bool registered = false; \
		if ( registered ) { \
			return 0; \
		} \
		registered = true; \
		if ( !NiStream::loaders ) { \
			NiStream::loaders = new NiTStringMap<NiStream::CreateFunction>; \
			assert( NiStream::loaders ); \
		} \
		NiStream::loaders->SetAt( #classname, classname::CreateFromStream ); \
		return 1; \
	}


/*
================
NiStreamEndianSwap

Puts one loaded value in the platform's byte order. NIF files are
little-endian, so on this platform it does nothing. The function name is
invented.
================
*/
template <class T> inline void NiStreamEndianSwap( T &value ) {
}

/*
================
NiBinaryStreamLoad

Reads count values of plain data from a binary stream (Gamebryo 1.1.2 and
1.2.2: NiBinaryLoadSave.h, NiBinaryStreamLoad). The empty test of the count
is the lineage header's own (it stands above the assert); it compiles to
nothing, but it makes VC6 form the value's address before it loads the
input stream, as every single-value LoadBinary read in retail does
(NiFloatController::LoadBinary, NiVisController::LoadBinary).
The assert, and NiBinaryStreamSave's, are the SDK's debug NetImmerse 3.1's
(AnimOnly.exe 0x40A190 and 0x40A1D0, NiBinaryLoadSave.h lines 31 and 51).
================
*/
// FUNCTION: STBC 0x803610 ?NiBinaryStreamLoad@@YAXAAVNiBinaryStream@@PAPAVNiImage@@I@Z @netimmerse/NiMultiTextureProperty
// FUNCTION: STBC 0x803630 ?NiBinaryStreamLoad@@YAXAAVNiBinaryStream@@PAFI@Z @netimmerse/NiMultiTextureProperty
// FUNCTION: STBC 0x803650 ?NiBinaryStreamLoad@@YAXAAVNiBinaryStream@@PAEI@Z @netimmerse/NiMultiTextureProperty
// FUNCTION: STBC 0x7B37A0 ?NiBinaryStreamLoad@@YAXAAVNiBinaryStream@@PAII@Z @netimmerse/NiPSysController
// FUNCTION: STBC 0x7B37C0 ?NiBinaryStreamLoad@@YAXAAVNiBinaryStream@@PAMI@Z @netimmerse/NiPSysController
// FUNCTION: STBC 0x7B37E0 ?NiBinaryStreamLoad@@YAXAAVNiBinaryStream@@PAHI@Z @netimmerse/NiPSysController
template <class T> inline void NiBinaryStreamLoad( NiBinaryStream &binstream, T *values, unsigned int count ) {
	// LINEAGE: Gamebryo 1.1.2, NiBinaryLoadSave.h, NiBinaryStreamLoad: `if (uiNumEls == 0) { }` above its assert
	if ( count == 0 ) {
	}
	assert( count > 0 );
	binstream.Read( values, sizeof( T ) * count );
}

/*
================
NiStreamLoadBinary

Reads an array of count values of plain data from the stream's input,
through NiBinaryStreamLoad, as the SDK's debug NetImmerse 3.1 compiles it
(AnimOnly.exe 0x40E730, called by NiRawImageData::LoadBinary at 0x40DDE1).
================
*/
template <class T> inline void NiStreamLoadBinary( NiStream &stream, T *values, unsigned int count ) {
	NiBinaryStreamLoad( *stream.GetIstr(), values, count );
}

/*
================
NiStreamLoadBinary

Reads one value of plain data from the stream's input (Gamebryo 1.1.2 and
1.2.2: NiStream.inl, NiStreamLoadBinary).
================
*/
template <class T> inline void NiStreamLoadBinary( NiStream &stream, T &value ) {
	NiBinaryStreamLoad( *stream.GetIstr(), &value, 1 );
}

/*
================
NiStreamLoadEnum

Reads an enumeration stored as an int (Gamebryo 1.1.2 and 1.2.2:
NiBinaryLoadSave.h, NiBinaryStreamLoadEnum; NiStream.inl,
NiStreamLoadEnum).
================
*/
template <class T> inline void NiBinaryStreamLoadEnum( NiBinaryStream &binstream, T *value ) {
	int dummy;
	binstream.Read( &dummy, sizeof( int ) );
	*value = (T)dummy;
}

template <class T> inline void NiStreamLoadEnum( NiStream &stream, T &value ) {
	NiBinaryStreamLoadEnum( *stream.GetIstr(), &value );
}

/*
================
NiStreamSaveBinary

Writes one value of plain data to the stream's output (Gamebryo 1.1.2 and
1.2.2: NiBinaryLoadSave.h, NiBinaryStreamSave; NiStream.inl,
NiStreamSaveBinary).
================
*/
template <class T> inline void NiBinaryStreamSave( NiBinaryStream &binstream, const T *values, unsigned int count ) {
	assert( count != 0 );
	binstream.Write( values, sizeof( T ) * count );
}

template <class T> inline void NiStreamSaveBinary( NiStream &stream, const T &value ) {
	NiBinaryStreamSave( *stream.GetOstr(), &value, 1 );
}

/*
================
NiStreamSaveEnum

Writes an enumeration as an int (Gamebryo 1.1.2: NiBinaryLoadSave.h,
NiBinaryStreamSaveEnum; NiStream.inl, NiStreamSaveEnum), as the SDK's debug
NetImmerse 3.1 compiles it (AnimOnly.exe 0x40E770 and 0x40E8A0, called by
NiRawImageData::SaveBinary).
================
*/
template <class T> inline void NiBinaryStreamSaveEnum( NiBinaryStream &binstream, const T &value ) {
	binstream.Write( &value, sizeof( int ) );
}

template <class T> inline void NiStreamSaveEnum( NiStream &stream, const T &value ) {
	NiBinaryStreamSaveEnum( *stream.GetOstr(), value );
}

/*
================
NiStreamSaveBinary

Writes an array of count values of plain data to the stream's output
(Gamebryo 1.1.2: NiStream.inl), as the SDK's debug NetImmerse 3.1 compiles
it (AnimOnly.exe 0x433580, called by NiTriShapeData::SaveBinary).
================
*/
template <class T> inline void NiStreamSaveBinary( NiStream &stream, const T *values, unsigned int count ) {
	NiBinaryStreamSave( *stream.GetOstr(), values, count );
}

#endif /* !__NISTREAM_H__ */
