/*
===============================================================================

	TGDirectory.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>
#include <windows.h>

#include "TGDirectory.h"
#include "TGSystemWrapperClass.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0071f970 _$E36
// FUNCTION: STBC 0x0071f980 _$E33
// FUNCTION: STBC 0x0071f990 _$E35
// FUNCTION: STBC 0x0071f9a0 _$E34
// FUNCTION: STBC 0x0071f9b0 _$E42
// FUNCTION: STBC 0x0071f9c0 _$E39
// FUNCTION: STBC 0x0071f9d0 _$E41
// FUNCTION: STBC 0x0071f9e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0071f9f0 _$E75
// FUNCTION: STBC 0x0071fa00 _$E74
// FUNCTION: STBC 0x0071fa10 _$E79
// FUNCTION: STBC 0x0071fa20 _$E78
// FUNCTION: STBC 0x0071fa30 _$E99
// FUNCTION: STBC 0x0071fa40 _$E98
// FUNCTION: STBC 0x0071fa50 _$E103
// FUNCTION: STBC 0x0071fa60 _$E102
// FUNCTION: STBC 0x0071fa70 _$E107
// FUNCTION: STBC 0x0071fa80 _$E106
// FUNCTION: STBC 0x0071fac0 _$E111
// FUNCTION: STBC 0x0071fad0 _$E110
// FUNCTION: STBC 0x0071fae0 _$E117
// FUNCTION: STBC 0x0071faf0 _$E116
// FUNCTION: STBC 0x0071fb00 _$E128
// FUNCTION: STBC 0x0071fb10 _$E127
// FUNCTION: STBC 0x0071fb20 _$E142
// FUNCTION: STBC 0x0071fb30 _$E141
// FUNCTION: STBC 0x0071fb40 _$E147
// FUNCTION: STBC 0x0071fb50 _$E146
// FUNCTION: STBC 0x0071fb60 _$E156
// FUNCTION: STBC 0x0071fb70 _$E155
// FUNCTION: STBC 0x0071fb80 _$E160
// FUNCTION: STBC 0x0071fb90 _$E159
// FUNCTION: STBC 0x0071fba0 _$E167
// FUNCTION: STBC 0x0071fbb0 _$E166
// FUNCTION: STBC 0x0071fbc0 _$E174
// FUNCTION: STBC 0x0071fbd0 _$E173
// FUNCTION: STBC 0x0071fbe0 _$E184
// FUNCTION: STBC 0x0071fbf0 _$E183
// FUNCTION: STBC 0x0071fc00 _$E188
// FUNCTION: STBC 0x0071fc10 _$E187
// FUNCTION: STBC 0x0071fc20 _$E193
// FUNCTION: STBC 0x0071fc30 _$E192
// FUNCTION: STBC 0x0071fc40 _$E198
// FUNCTION: STBC 0x0071fc50 _$E197
// FUNCTION: STBC 0x0071fc60 _$E207
// FUNCTION: STBC 0x0071fc70 _$E206
// FUNCTION: STBC 0x0071fc80 _$E211
// FUNCTION: STBC 0x0071fc90 _$E210
// FUNCTION: STBC 0x0071fca0 _$E218
// FUNCTION: STBC 0x0071fcb0 _$E217
// FUNCTION: STBC 0x0071fcc0 _$E222
// FUNCTION: STBC 0x0071fcd0 _$E221
// FUNCTION: STBC 0x0071fce0 _$E228
// FUNCTION: STBC 0x0071fcf0 _$E227
// FUNCTION: STBC 0x0071fd00 _$E232
// FUNCTION: STBC 0x0071fd10 _$E231
// FUNCTION: STBC 0x0071fd20 _$E236
// FUNCTION: STBC 0x0071fd30 _$E235
// FUNCTION: STBC 0x0071fd40 _$E240
// FUNCTION: STBC 0x0071fd50 _$E239
// FUNCTION: STBC 0x0071fd60 _$E244
// FUNCTION: STBC 0x0071fd70 _$E243
// FUNCTION: STBC 0x0071fd80 _$E248
// FUNCTION: STBC 0x0071fd90 _$E247
// FUNCTION: STBC 0x0071fda0 _$E252
// FUNCTION: STBC 0x0071fdb0 _$E251
// FUNCTION: STBC 0x0071fdc0 _$E256
// FUNCTION: STBC 0x0071fdd0 _$E255
// FUNCTION: STBC 0x0071fde0 _$E260
// FUNCTION: STBC 0x0071fdf0 _$E259
// FUNCTION: STBC 0x0071fe00 _$E264
// FUNCTION: STBC 0x0071fe10 _$E263
// FUNCTION: STBC 0x0071fe20 _$E269
// FUNCTION: STBC 0x0071fe30 _$E268
// FUNCTION: STBC 0x0071fe40 _$E274
// FUNCTION: STBC 0x0071fe50 _$E273
// FUNCTION: STBC 0x0071fe60 _$E278
// FUNCTION: STBC 0x0071fe70 _$E277
// FUNCTION: STBC 0x0071fe80 _$E283
// FUNCTION: STBC 0x0071fe90 _$E282
// FUNCTION: STBC 0x0071fea0 _$E287
// FUNCTION: STBC 0x0071feb0 _$E286
// FUNCTION: STBC 0x0071fec0 _$E291
// FUNCTION: STBC 0x0071fed0 _$E290
// FUNCTION: STBC 0x0071fee0 _$E295
// FUNCTION: STBC 0x0071fef0 _$E294
// FUNCTION: STBC 0x0071ff00 _$E299
// FUNCTION: STBC 0x0071ff10 _$E298
// FUNCTION: STBC 0x0071ff20 _$E304
// FUNCTION: STBC 0x0071ff30 _$E303
// FUNCTION: STBC 0x0071ff40 _$E308
// FUNCTION: STBC 0x0071ff50 _$E307
// FUNCTION: STBC 0x0071ff60 _$E312
// FUNCTION: STBC 0x0071ff70 _$E311
// FUNCTION: STBC 0x0071ff80 _$E316
// FUNCTION: STBC 0x0071ff90 _$E315
// FUNCTION: STBC 0x0071ffa0 _$E322
// FUNCTION: STBC 0x0071ffb0 _$E321
// FUNCTION: STBC 0x0071ffc0 _$E327
// FUNCTION: STBC 0x0071ffd0 _$E326
// FUNCTION: STBC 0x0071ffe0 _$E332
// FUNCTION: STBC 0x0071fff0 _$E331
// FUNCTION: STBC 0x00720000 _$E336
// FUNCTION: STBC 0x00720010 _$E335
// FUNCTION: STBC 0x00720020 _$E341
// FUNCTION: STBC 0x00720030 _$E340
// FUNCTION: STBC 0x00720040 _$E345
// FUNCTION: STBC 0x00720050 _$E344
// FUNCTION: STBC 0x00720060 _$E349
// FUNCTION: STBC 0x00720070 _$E348
// FUNCTION: STBC 0x00720080 _$E354
// FUNCTION: STBC 0x00720090 _$E353
// FUNCTION: STBC 0x007200a0 _$E358
// FUNCTION: STBC 0x007200b0 _$E357
// FUNCTION: STBC 0x007200c0 _$E363
// FUNCTION: STBC 0x007200d0 _$E362
// FUNCTION: STBC 0x007200e0 _$E367
// FUNCTION: STBC 0x007200f0 _$E366
// FUNCTION: STBC 0x00720100 _$E371
// FUNCTION: STBC 0x00720110 _$E370
// FUNCTION: STBC 0x00720120 _$E376
// FUNCTION: STBC 0x00720130 _$E375
// FUNCTION: STBC 0x00720140 _$E381
// FUNCTION: STBC 0x00720150 _$E380
// FUNCTION: STBC 0x00720160 _$E385
// FUNCTION: STBC 0x00720170 _$E384
// FUNCTION: STBC 0x00720180 _$E389
// FUNCTION: STBC 0x00720190 _$E388
// FUNCTION: STBC 0x007201a0 _$E394
// FUNCTION: STBC 0x007201b0 _$E393
// FUNCTION: STBC 0x007201c0 _$E398
// FUNCTION: STBC 0x007201d0 _$E397
// FUNCTION: STBC 0x007201e0 _$E402
// FUNCTION: STBC 0x007201f0 _$E401
// FUNCTION: STBC 0x00720200 _$E406
// FUNCTION: STBC 0x00720210 _$E405
// FUNCTION: STBC 0x00720220 _$E410
// FUNCTION: STBC 0x00720230 _$E409
// FUNCTION: STBC 0x00720240 _$E419
// FUNCTION: STBC 0x00720250 _$E418
// FUNCTION: STBC 0x00720260 _$E424
// FUNCTION: STBC 0x00720270 _$E423
// FUNCTION: STBC 0x00720280 _$E428
// FUNCTION: STBC 0x00720290 _$E427
// FUNCTION: STBC 0x007202a0 _$E433
// FUNCTION: STBC 0x007202b0 _$E432
// FUNCTION: STBC 0x007202c0 _$E438
// FUNCTION: STBC 0x007202d0 _$E437

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0071fa90 _$E448
// FUNCTION: STBC 0x0071fab0 _$E447

/*
================
TGDirectory::~TGDirectory

Frees the files, the following siblings and the subdirectories.
================
*/
// FUNCTION: STBC 0x0071eed0
TGDirectory::~TGDirectory( void ) {
	ClearFiles();
	if ( next ) {
		delete next;
	}
	if ( subdirectories ) {
		delete subdirectories;
	}
	if ( name ) {
		delete [] name;
	}
	if ( path ) {
		delete [] path;
	}
}

/*
================
TGDirectory::SetName
================
*/
// FUNCTION: STBC 0x0071ef30
void TGDirectory::SetName( char *name_ ) {
	if ( name ) {
		delete [] name;
		name = NULL;
	}
	int length = strlen( name_ );
	if ( length > 0 ) {
		name = new char[length + 1];
		strcpy( name, name_ );
	}
}

/*
================
TGDirectory::SetPath
================
*/
// FUNCTION: STBC 0x0071efa0
void TGDirectory::SetPath( char *path_ ) {
	if ( path ) {
		delete [] path;
		path = NULL;
	}
	int length = strlen( path_ );
	if ( length > 0 ) {
		path = new char[length + 1];
		strcpy( path, path_ );
	}
}

/*
================
TGDirectory::ClearFiles
================
*/
// FUNCTION: STBC 0x0071f010
void TGDirectory::ClearFiles( void ) {
	TGDirectoryFile *file = files;
	while ( file ) {
		TGDirectoryFile *following = file->next;
		delete file;
		file = following;
	}
	files = NULL;
	numFiles = 0;
}

/*
================
TGDirectory::AddFile

Inserts the file in name order.
================
*/
// FUNCTION: STBC 0x0071f050
void TGDirectory::AddFile( TGDirectoryFile *file ) {
	TGDirectoryFile *previous = files;
	if ( previous == NULL ) {
		files = file;
		numFiles = 1;
		return;
	}
	// BUG: compares the first file with itself, so a file is never put
	// first; the dead branch would also link the first file to itself
	if ( strcmp( previous->name, previous->name ) < 0 ) {
		previous->next = previous;
		files = file;
		numFiles++;
		return;
	}
	while ( previous->next ) {
		if ( strcmp( file->name, previous->next->name ) < 0 ) {
			file->next = previous->next;
			previous->next = file;
			numFiles++;
			return;
		}
		previous = previous->next;
	}
	previous->next = file;
	numFiles++;
}

/*
================
TGDirectory::AddSubdirectory

Inserts the subdirectory in name order.
================
*/
// FUNCTION: STBC 0x0071f140
void TGDirectory::AddSubdirectory( TGDirectory *directory ) {
	TGDirectory *previous = subdirectories;
	if ( previous == NULL ) {
		subdirectories = directory;
		numSubdirectories = 1;
		return;
	}
	// BUG: as AddFile, compares the first subdirectory with itself
	if ( strcmp( previous->name, previous->name ) < 0 ) {
		previous->next = previous;
		subdirectories = directory;
		numSubdirectories++;
		return;
	}
	while ( previous->next ) {
		if ( strcmp( directory->name, previous->next->name ) < 0 ) {
			directory->next = previous->next;
			previous->next = directory;
			numSubdirectories++;
			return;
		}
		previous = previous->next;
	}
	previous->next = directory;
	numSubdirectories++;
}

/*
================
TGDirectory::Exists
================
*/
// FUNCTION: STBC 0x0071f230
bool TGDirectory::Exists( char *path ) {
	// MATCH-PENDING: R17, retail keeps 0x280 bytes for the find data, exactly two records, here and in Scan;
	// the array is a guess at the real type, which is unknown
	WIN32_FIND_DATA data[2];
	HANDLE handle = FindFirstFile( path, data );
	if ( handle == INVALID_HANDLE_VALUE ) {
		return false;
	}
	FindClose( handle );
	return true;
}

/*
================
TGDirectory::Read

Replaces the listing with the directory's.
================
*/
// FUNCTION: STBC 0x0071f270
bool TGDirectory::Read( char *path_, char *filter, bool recurse ) {
	char directory[MAX_PATH];
	strcpy( directory, path_ );
	FixPath( directory );
	ClearFiles();
	if ( next ) {
		delete next;
		next = NULL;
	}
	if ( subdirectories ) {
		delete subdirectories;
		subdirectories = NULL;
	}
	bool result = Scan( directory, filter, recurse );
	SetName( directory );
	SetPath( directory );
	return result;
}

/*
================
TGDirectory::Scan

Lists the files of path matching filter and, with recurse, its
subdirectories, each scanned in turn. When no subdirectory matches the
filter, the subdirectories are listed again without it.
================
*/
// FUNCTION: STBC 0x0071f340
bool TGDirectory::Scan( char *path_, char *filter, bool recurse ) {
	bool first = true;
	bool result = true;
	char pattern[MAX_PATH];
	// MATCH-PENDING: R17, retail keeps 0x280 bytes for the find data, exactly two records, here and in Exists;
	// the array is a guess at the real type, which is unknown
	WIN32_FIND_DATA data[2];
	HANDLE handle;
	char subPath[MAX_PATH];
	char workingDirectory[MAX_PATH];

	if ( path_ == NULL ) {
		return false;
	}
	FixPath( path_ );
	MakePattern( pattern, path_, filter );
	g_kSystemWrapper.GetWorkingDirectory( workingDirectory, MAX_PATH );

	for ( ;; ) {
		if ( first ) {
			first = false;
			handle = FindFirstFile( pattern, data );
			if ( handle == INVALID_HANDLE_VALUE ) {
				result = false;
				goto subdirectories;
			}
			SetPath( path_ );
		} else if ( !FindNextFile( handle, data ) ) {
			break;
		}
		if ( data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) {
			if ( recurse == true && strcmp( data->cFileName, "." ) != 0 && strcmp( data->cFileName, ".." ) != 0 ) {
				TGDirectory *subdirectory = new TGDirectory;
				subdirectory->SetName( data->cFileName );
				strcpy( subPath, path_ );
				strcat( subPath, "/" );
				strcat( subPath, data->cFileName );
				// BUG: sets this directory's path, not the subdirectory's;
				// Read sets it back at the end
				SetPath( subPath );
				AddSubdirectory( subdirectory );
			}
		} else {
			TGDirectoryFile *file = new TGDirectoryFile;
			if ( file == NULL ) {
				break;
			}
			file->name = new char[strlen( data->cFileName ) + 2];
			if ( file->name == NULL ) {
				delete file;
				break;
			}
			strcpy( file->name, data->cFileName );
			AddFile( file );
		}
	}
	FindClose( handle );

subdirectories:
	if ( recurse == true ) {
		if ( filter != NULL && subdirectories == NULL ) {
			MakePattern( pattern, path_, NULL );
			first = true;
			for ( ;; ) {
				if ( first ) {
					first = false;
					handle = FindFirstFile( pattern, data );
					if ( handle == INVALID_HANDLE_VALUE ) {
						break;
					}
				} else if ( !FindNextFile( handle, data ) ) {
					break;
				}
				if ( ( data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) && strcmp( data->cFileName, "." ) != 0 &&
						strcmp( data->cFileName, ".." ) != 0 ) {
					TGDirectory *subdirectory = new TGDirectory;
					subdirectory->SetName( data->cFileName );
					AddSubdirectory( subdirectory );
				}
			}
			// BUG: also closes the invalid handle of a failed FindFirstFile
			FindClose( handle );
		}
		for ( TGDirectory *subdirectory = subdirectories; subdirectory; subdirectory = subdirectory->next ) {
			strcpy( pattern, path_ );
			strcat( pattern, "/" );
			strcat( pattern, subdirectory->name );
			result &= subdirectory->Scan( pattern, filter, recurse );
		}
	}
	g_kSystemWrapper.SetWorkingDirectory( workingDirectory );
	return result;
}

/*
================
TGDirectory::FixPath
================
*/
// FUNCTION: STBC 0x0071f890
void TGDirectory::FixPath( char *path_ ) {
	int length = strlen( path_ );
	for ( int i = 0; i < length; i++ ) {
		if ( path_[i] == '\\' ) {
			path_[i] = '/';
		}
	}
	if ( path_[length - 1] == '\n' || path_[length - 1] == '\r' ) {
		path_[length - 1] = '\0';
		length--;
	}
	if ( path_[length - 1] == '/' ) {
		path_[length - 1] = '\0';
	}
}

/*
================
TGDirectory::MakePattern
================
*/
// FUNCTION: STBC 0x0071f8e0
void TGDirectory::MakePattern( char *pattern, char *directory, char *filter ) {
	strcpy( pattern, directory );
	strcat( pattern, "/" );
	strcat( pattern, filter ? filter : "*" );
}
