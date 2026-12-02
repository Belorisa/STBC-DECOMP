/*
===============================================================================

	BezierCurve.cpp

	A curve through a list of control points (see BezierCurve.h).

===============================================================================
*/

#include <iostream>
#include <math.h>
#include <new>

#include <mbstring.h>
#include <string.h>
#include <windows.h>

#include "BezierCurve.h"
#include "DiscCheck.h"
#include "TGStream.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00461120 _$E53
// FUNCTION: STBC 0x00461140 _$E52

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00461150 _$E32
// FUNCTION: STBC 0x00461160 _$E29
// FUNCTION: STBC 0x00461170 _$E31
// FUNCTION: STBC 0x00461180 _$E30
// FUNCTION: STBC 0x00461190 _$E38
// FUNCTION: STBC 0x004611a0 _$E35
// FUNCTION: STBC 0x004611b0 _$E37
// FUNCTION: STBC 0x004611c0 _$E36

// The disc data's key repeats every 400 bytes.
#define DISC_DATA_KEY_SIZE	400

/*
================
DecodeDiscData
================
*/
// FUNCTION: STBC 0x00460420
void DecodeDiscData( unsigned char *buffer, unsigned int size ) {
	unsigned char *key = GetDiscDataKey();
	for ( unsigned int i = 0; i < size; i++ ) {
		buffer[i] ^= key[i % DISC_DATA_KEY_SIZE];
	}
}

/*
================
ReadDriveContents

Opens the MCI cdaudio device of the drive and reads the disc's tracks. The
error codes, here and in ReadDiscTracks, look like the original's source
line numbers.
================
*/
// FUNCTION: STBC 0x00460460
int ReadDriveContents( DiscContents *contents, char drive ) {
	MCI_OPEN_PARMS open;
	char element[16];

	memset( &open, 0, sizeof( open ) );
	open.lpstrDeviceType = (LPCSTR)MCI_DEVTYPE_CD_AUDIO;
	open.lpstrAlias = NULL;		// BUG: redundant: the memset cleared it
	element[0] = drive;
	element[1] = ':';
	element[2] = '\0';
	open.lpstrElementName = element;
	// BUG: redundant: the memset cleared both
	open.dwCallback = 0;
	open.wDeviceID = 0;
	if ( mciSendCommand( 0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_TYPE_ID | MCI_OPEN_ELEMENT | MCI_OPEN_SHAREABLE | MCI_WAIT,
						 (DWORD)&open ) != 0 ) {
		return 0xFA;
	}

	int result = ReadDiscTracks( contents, open.wDeviceID );
	mciSendCommand( open.wDeviceID, MCI_CLOSE, 0, 0 );
	return result;
}

/*
================
ReadDiscTracks

The tracks' lengths in milliseconds, a failed track's as 0; then the whole
disc's length must lie between 74.5 and 80.5 minutes.
================
*/
// FUNCTION: STBC 0x00460500
int ReadDiscTracks( DiscContents *contents, MCIDEVICEID device ) {
	MCI_SET_PARMS set;
	memset( &set, 0, sizeof( set ) );
	set.dwTimeFormat = MCI_FORMAT_MILLISECONDS;
	if ( mciSendCommand( device, MCI_SET, MCI_SET_TIME_FORMAT, (DWORD)&set ) != 0 ) {
		return 0x97;
	}

	MCI_STATUS_PARMS status;
	memset( &status, 0, sizeof( status ) );
	status.dwItem = MCI_STATUS_NUMBER_OF_TRACKS;
	if ( mciSendCommand( device, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&status ) != 0 ) {
		return 0xA1;
	}

	contents->count = status.dwReturn;
	if ( contents->count > 128 ) {
		return 0xA7;
	}

	for ( unsigned int track = 1; track <= contents->count; track++ ) {
		memset( &status, 0, sizeof( status ) );
		status.dwItem = MCI_STATUS_LENGTH;
		status.dwTrack = track;
		contents->table[track - 1] = mciSendCommand( device, MCI_STATUS, MCI_STATUS_ITEM | MCI_TRACK, (DWORD)&status ) == 0
									 ? status.dwReturn : 0;
	}

	status.dwItem = MCI_STATUS_LENGTH;
	if ( mciSendCommand( device, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)&status ) != 0 ) {
		return 0xC0;
	}
	int length = status.dwReturn;
	if ( length < 4470000 ) {
		return 0xCC;
	}
	return length > 4830000 ? 0xD0 : 0;
}

/*
================
ReadDiscData
================
*/
// FUNCTION: STBC 0x00460660
DiscData *ReadDiscData( DiscData *data, const char *fileName ) {
	char path[MAX_PATH];
	if ( _mbschr( (const unsigned char *)fileName, ':' ) == NULL && strncmp( fileName, "\\\\", 2 ) != 0 ) {
		GetModuleFileName( NULL, path, MAX_PATH );
		*_mbsrchr( (unsigned char *)path, '\\' ) = '\0';
		strcat( path, "\\" );
		strcat( path, fileName );
	} else {
		strcpy( path, fileName );
	}

	HANDLE file = CreateFile( path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL );
	if ( file != INVALID_HANDLE_VALUE ) {
		DWORD size = GetFileSize( file, NULL );
		if ( size < 4 || ( size & 3 ) != 0 ) {
			CloseHandle( file );
		} else {
			DWORD read;
			ReadFile( file, data, size, &read, NULL );
			CloseHandle( file );
			if ( read >= size ) {
				data->contents.count = size / sizeof( unsigned int );
				DecodeDiscData( (unsigned char *)data->contents.table, size - sizeof( unsigned int ) );
				return data;
			}
		}
	}
	return NULL;
}

/*
================
GetDiscDataVersion
================
*/
// FUNCTION: STBC 0x004607d0
char *GetDiscDataVersion( DiscData *data ) {
	char *version = data->tagged.version;
	if ( version[0] != 'V' || version[3] != '.' ) {
		return NULL;
	}
	return version;
}

/*
================
CheckDisc
================
*/
// FUNCTION: STBC 0x004607f0
// PATCHED: retail's 0x460867 is xor eax, eax where the 1.0 CD's stbc.exe shows the original's sbb al, al (neg; sbb al, al; and eax, 3: the char-typed return 3): the patch throws FindDiscWithContents' result away, so the check returns 0 whenever "texture.dat" reads
char CheckDisc( char *version ) {
	DiscData data;
	if ( version != NULL ) {
		*version = '\0';
	}
	if ( ReadDiscData( &data, "texture.dat" ) == NULL ) {
		return 2;
	}
	char *tag = GetDiscDataVersion( &data );
	if ( tag != NULL ) {
		if ( version != NULL ) {
			strncpy( version, tag, 30 );
		}
		// the table follows the tag: its count leaves out the tag's 8 dwords
		data.tagged.contents.count = data.tagged.count - 8;
		if ( FindDiscWithContents( &data.tagged.contents ) != 0 ) {
			return 3;
		}
		return 0;
	}
	if ( FindDiscWithContents( &data.contents ) != 0 ) {
		return 3;
	}
	return 0;
}

/*
================
FindDiscWithContents

Closes the Windows CD Player, which holds the drives it plays, then reads
the table of contents of every CD-ROM drive and compares it with contents,
leaving out the first track's position: 0 when a drive holds the disc, else
an error code.
================
*/
// FUNCTION: STBC 0x00460880
// PATCHED: retail's bytes are test; nop; nop; mov eax, 0; return: the patch nopped the jne over the NULL check's return and wrote 0 over its error code 0x115, so the check always passes; the 1.0 CD's stbc.exe shows the original, which the body below is
int FindDiscWithContents( DiscContents *contents ) {
	if ( contents == NULL ) {
		return 0x115;
	}

	int tries = 0;
	HWND player = FindWindow( "SJE_CdPlayerClass", NULL );
	while ( player != NULL && tries < 100 ) {
		SendMessage( player, WM_CLOSE, 0, 0 );
		tries++;
		player = FindWindow( "SJE_CdPlayerClass", NULL );
	}

	char root[MAX_PATH];
	DiscContents disc;
	for ( int drive = 0; drive < 26; drive++ ) {
		root[0] = 'A' + drive;
		root[1] = ':';
		root[2] = '\\';
		root[3] = '\0';
		if ( GetDriveType( root ) != DRIVE_CDROM || ReadDriveContents( &disc, root[0] ) != 0 ) {
			continue;
		}
		int count = disc.count;
		if ( count != contents->count ) {
			continue;
		}
		int i;
		for ( i = 2; i < count; i++ ) {
			if ( disc.table[i - 1] != contents->table[i - 1] ) {
				break;
			}
		}
		if ( i == count ) {
			return 0;
		}
	}
	return 0x150;
}

// The user's "NoDriveTypeAutoRun" policy as DisableAutoRun found it; 0 until
// then (invented name).
// DATA: STBC 0x009810b4
static DWORD savedAutoRun;

/*
================
DisableAutoRun

Turns off AutoRun for every drive type in the user's Explorer policies,
keeping the setting it replaces for RestoreAutoRun; left alone when the
setting can't be read. Nothing in retail calls it (invented name).
================
*/
// FUNCTION: STBC 0x00460990
void DisableAutoRun( void ) {
	HKEY key = NULL;
	if ( RegOpenKeyEx( HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer", 0,
					   KEY_ALL_ACCESS, &key ) != ERROR_SUCCESS ) {
		return;
	}
	if ( savedAutoRun == 0 ) {
		DWORD size = sizeof( savedAutoRun );
		if ( RegQueryValueEx( key, "NoDriveTypeAutoRun", NULL, NULL, (LPBYTE)&savedAutoRun, &size ) != ERROR_SUCCESS ) {
			goto done;
		}
	}
	{	// its own scope: the goto may not jump past the initialised value
		DWORD noAutoRun = 0xFF;
		RegSetValueEx( key, "NoDriveTypeAutoRun", 0, REG_BINARY, (LPBYTE)&noAutoRun, sizeof( noAutoRun ) );
	}
done:
	RegFlushKey( key );
	RegCloseKey( key );
}

/*
================
RestoreAutoRun

Writes back the AutoRun setting DisableAutoRun replaced. Nothing in retail
calls it (invented name).
================
*/
// FUNCTION: STBC 0x00460a30
void RestoreAutoRun( void ) {
	HKEY key = NULL;
	if ( savedAutoRun == 0 ) {
		return;
	}
	if ( RegOpenKeyEx( HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer", 0,
					   KEY_ALL_ACCESS, &key ) != ERROR_SUCCESS ) {
		return;
	}
	RegSetValueEx( key, "NoDriveTypeAutoRun", 0, REG_BINARY, (LPBYTE)&savedAutoRun, sizeof( savedAutoRun ) );
	RegFlushKey( key );
	RegCloseKey( key );
}

/*
================
BezierCurve::BezierCurve

A curve of count_ points, left unset.
================
*/
// FUNCTION: STBC 0x00460aa0 ??0BezierCurve@@QAE@H@Z
BezierCurve::BezierCurve( int count_ ) : count( count_ ) {
	points = new NiPoint3[count];
	// BUG: coefficients is never allocated here, and ComputeCoefficients
	// writes through it
	ComputeCoefficients();
}

/*
================
BezierCurve::BezierCurve

A curve through a copy of count_ points.
================
*/
// FUNCTION: STBC 0x00460b30 ??0BezierCurve@@QAE@HPAVNiPoint3@@@Z
BezierCurve::BezierCurve( int count_, NiPoint3 *points_ ) : count( 0 ) {
	SetPoints( count_, points_ );
}

/*
================
BezierCurve::BezierCurve
================
*/
// FUNCTION: STBC 0x00460b90 ??0BezierCurve@@QAE@ABV0@@Z
BezierCurve::BezierCurve( const BezierCurve &curve ) {
	count = 0;
	SetPoints( curve.count, curve.points );
}

/*
================
BezierCurve::BezierCurve
================
*/
// FUNCTION: STBC 0x00460bf0 ??0BezierCurve@@QAE@XZ
BezierCurve::BezierCurve() {
	count = 0;
	points = NULL;
	coefficients = NULL;
}

/*
================
BezierCurve::~BezierCurve
================
*/
// FUNCTION: STBC 0x00460c10
BezierCurve::~BezierCurve() {
	delete [] points;
	delete [] coefficients;
}

/*
================
BezierCurve::SetPoint
================
*/
// FUNCTION: STBC 0x00460c40
void BezierCurve::SetPoint( int index, const NiPoint3 &point ) {
	points[index] = point;
}

/*
================
BezierCurve::SetPoints
================
*/
// FUNCTION: STBC 0x00460c70
void BezierCurve::SetPoints( int count_, NiPoint3 *points_ ) {
	if ( count != 0 ) {
		delete [] points;
		points = NULL;
		delete [] coefficients;
		coefficients = NULL;
	}

	count = count_;
	points = new NiPoint3[count];
	coefficients = new float[count];

	for ( int i = 0; i < count; i++ ) {
		points[i] = points_[i];
	}

	ComputeCoefficients();
}

/*
================
BezierCurve::ComputeCoefficients

C(count-1,i) for each point i: the product of count-1 down to i+1, divided
by the product of count-1-i down to 2.
================
*/
// FUNCTION: STBC 0x00460d20
void BezierCurve::ComputeCoefficients() {
	for ( int i = 0; i < count; i++ ) {
		coefficients[i] = 1.0f;

		int j;
		for ( j = count - 1; j > i; j-- ) {
			coefficients[i] *= j;
		}
		for ( j = count - i - 1; j >= 2; j-- ) {
			coefficients[i] /= j;
		}
	}
}

/*
================
BezierCurve::Evaluate
================
*/
// FUNCTION: STBC 0x00460d90
NiPoint3 BezierCurve::Evaluate( float t ) {
	NiPoint3 result( 0.0f, 0.0f, 0.0f );

	for ( int i = 0; i < count; i++ ) {
		float oneMinusT = 1.0f - t;
		float weight = coefficients[i] * (float)pow( t, i ) * (float)pow( oneMinusT, count - 1 - i );
		result += points[i] * weight;
	}

	return result;
}

/*
================
BezierCurve::EvaluateDerivative
================
*/
// FUNCTION: STBC 0x00460e80
NiPoint3 BezierCurve::EvaluateDerivative( float t ) {
	NiPoint3 result( 0.0f, 0.0f, 0.0f );

	for ( int i = 0; i < count; i++ ) {
		float rising = 0.0f;
		float falling = 0.0f;

		if ( i - 1 >= 0 ) {
			rising = i * pow( t, i - 1 ) * pow( 1.0 - t, count - 1 - i );
		}
		if ( count - 1 - i - 1 >= 0 ) {
			falling = ( count - 1 - i ) * pow( t, i ) * pow( 1.0 - t, count - 1 - i - 1 );
		}

		result += points[i] * ( coefficients[i] * ( rising - falling ) );
	}

	return result;
}

/*
================
BezierCurve::GetPoints
================
*/
// FUNCTION: STBC 0x00460fc0
NiPoint3 *BezierCurve::GetPoints() {
	return points;
}

/*
================
BezierCurve::Serialize
================
*/
// FUNCTION: STBC 0x00460fd0
bool BezierCurve::Serialize( TGStream *stream ) {
	stream->WriteLong( count );

	for ( int i = 0; i < count; i++ ) {
		stream->WriteFloat( coefficients[i] );
		stream->WriteFloat( points[i].x );
		stream->WriteFloat( points[i].y );
		stream->WriteFloat( points[i].z );
	}

	return true;
}

/*
================
BezierCurve::UnSerialize
================
*/
// FUNCTION: STBC 0x00461050
bool BezierCurve::UnSerialize( TGStream *stream ) {
	count = stream->ReadLong();
	points = new NiPoint3[count];
	coefficients = new float[count];

	for ( int i = 0; i < count; i++ ) {
		coefficients[i] = stream->ReadFloat();
		points[i].x = stream->ReadFloat();
		points[i].y = stream->ReadFloat();
		points[i].z = stream->ReadFloat();
	}

	return true;
}
