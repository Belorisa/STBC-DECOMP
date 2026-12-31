/*
===============================================================================

	TGLocalizationDatabase.h

	The strings of a localization file, found by name. Evidence: the SWIG
	wrappers TGLocalizationDatabase_* name the members; Create (0x6D11D0)
	allocates 0x2C bytes and constructs one in place.

	Layout (from Create's constructor and the lookups): the file name at
	0x04, an array of entries at 0x14 with its count at 0x18, and the
	string that stands for a missing one at 0x1C. The entry and member
	names other than those of the SWIG wrappers are invented.

===============================================================================
*/

#ifndef __TGLOCALIZATIONDATABASE_H__
#define __TGLOCALIZATIONDATABASE_H__

#include <stdio.h>
#include "TGString.h"

// A string of the database with the name it is found by and the file it
// came from. The name is the TGL exporter's for the same record (tgl.dot's
// class module TGLString); no string of the game names the struct. Its
// implicit constructor and destructor are the ones the loader's array new
// hands the CRT. The field names are the TGL
// exporter's (tgl.dot, TGLString's StringHash, StringData and MediaFileName;
// the third block of the file is its "media file name block").
// FUNCTION: STBC 0x006d1b90 ??0TGLString@@QAE@XZ @game/TGLocalizationDatabase
// FUNCTION: STBC 0x006d13b0 ??1TGLString@@QAE@XZ @game/TGLocalizationDatabase
// FUNCTION: STBC 0x006d1350 ??_ETGLString@@QAEPAXI@Z @game/TGLocalizationDatabase
struct TGLString {
	// The loader's setters: the later TG build (SWON's Tesla_pt.exe) has the
	// three out of line, 0xD19F50, 0xD19FA0 and 0xD1A050, called by its loader
	// 0xD18057. Names after the fields (invented).
	void		SetStringHash( unsigned int stringHash_ ) { stringHash = stringHash_; }
	void		SetStringData( unsigned short *text ) { stringData.AssignW( text ); }
	void		SetMediaFileName( char *fileName ) { mediaFileName = fileName; }

	unsigned int	stringHash;		// 0x00 TGHashString of the name; the entries are sorted by it
	TGString	stringData;		// 0x04
	char *		mediaFileName;	// 0x14 what GetFilename returns
};

// A record of the file's entry table: where the string's key, text and file
// name start in their blocks. The later TG build indexes the table by record
// (Tesla_pt.exe, 0xD18057, with a fourth word); the names are invented.
struct TGLStringOffsets {
	int		key;		// 0x00 in characters
	int		text;		// 0x04 in wide characters
	int		fileName;	// 0x08 in characters
};

class TGLocalizationDatabase {
public:
	// Create's empty database, built in place (invented spelling).
					TGLocalizationDatabase( void ) : missingString( "" ) { name = NULL; entries = NULL; fileNameBlock = NULL; registered = false; }
	~TGLocalizationDatabase( void );

	static TGLocalizationDatabase *	Create( char *, bool );
	TGString *	GetString( char * );
	bool	HasString( char * );
	char *	GetFilename( char * );
	static void	WriteSample( char * );

	char *	GetName( void ) { return name; }		// invented name

protected:
	friend class TGLocalizationManager;

	// The index of the entry with the key; -1 when there is none.
	int		FindString( char *key );

	// The loader (invented names): Load opens the file and runs the steps;
	// ReadHeader checks the header and keeps the file name; LoadBuffers reads
	// the entry table and the key, text and file-name blocks; BuildEntries
	// fills the entries sorted by key hash, placing each with
	// FindInsertIndex; FailLoad frees the blocks and closes the file.
	// LoadBuffers is not invented: the later TG build's reader of the blocks (Tesla_pt.exe
	// 0xD17728) reports each failure as "TGLocalizationDatabase::LoadBuffers(): Error
	// loading file %s" (0xD17E21), and its loader holds the blocks in pOffsetArray,
	// pcIDBlock and pwStringBlock (0xD16C4A).
	bool	Load( char *fileName );
	bool	ReadHeader( FILE *file, char *fileName );
	bool	LoadBuffers( FILE *file, char *fileName, TGLStringOffsets **offsetArray, char **idBlock, unsigned short **stringBlock );
	bool	FailLoad( FILE *file, char *fileName, TGLStringOffsets **offsetArray, char **idBlock, unsigned short **stringBlock );
	bool	BuildEntries( FILE *file, char *fileName, TGLStringOffsets *offsetArray, char *idBlock, unsigned short *stringBlock );
	unsigned int	FindInsertIndex( unsigned int keyHash, unsigned int count );

	bool				registered;		// 0x00 set by the manager's RegisterDatabase (invented name)
	char *				name;			// 0x04 the file the database was loaded from: the manager's lookup by name (0x6D03F0) compares it (invented name)
	// the file's version (SWON's TGLocalizationDatabase::Load, Tesla_pt.exe:
	// "wrong version number (must be 1.0)", "unsupported major/minor version")
	int					majorVersion;		// 0x08 the file's second header word, 1 (ReadHeader rejects others)
	int					minorVersion;		// 0x0C the file's third header word, 0 (ReadHeader rejects others)
	int					entryCount;		// 0x10
	TGLString *			entries;		// 0x14
	char *				fileNameBlock;		// 0x18 the block of file names the entries point into; freed by the destructor (name invented)
	TGString			missingString;	// 0x1C what GetString returns for an unknown key
};

// The save's handlers for the shadow instances: the state is the database's
// file name, which the load hands the manager again (the SWIG wrappers name
// them).
bool	TGLocDBWrapperSerialize( struct _object *instance, struct _object **state );
bool	TGLocDBWrapperUnserialize( struct _object *instance, struct _object *state );

#endif /* !__TGLOCALIZATIONDATABASE_H__ */
