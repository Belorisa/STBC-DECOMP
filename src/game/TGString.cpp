/*
===============================================================================

	TGString.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGString.h"
#include "PyEmbed.h"
#include "NiMain.h"
#include "TGStream.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006f5c50 _$E469
// FUNCTION: STBC 0x006f5c70 _$E468

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006f3550 _$E36
// FUNCTION: STBC 0x006f3560 _$E33
// FUNCTION: STBC 0x006f3570 _$E35
// FUNCTION: STBC 0x006f3580 _$E34
// FUNCTION: STBC 0x006f3590 _$E42
// FUNCTION: STBC 0x006f35a0 _$E39
// FUNCTION: STBC 0x006f35b0 _$E41
// FUNCTION: STBC 0x006f35c0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006f35d0 _$E96
// FUNCTION: STBC 0x006f35e0 _$E95
// FUNCTION: STBC 0x006f35f0 _$E100
// FUNCTION: STBC 0x006f3600 _$E99
// FUNCTION: STBC 0x006f3610 _$E120
// FUNCTION: STBC 0x006f3620 _$E119
// FUNCTION: STBC 0x006f3630 _$E124
// FUNCTION: STBC 0x006f3640 _$E123
// FUNCTION: STBC 0x006f3650 _$E128
// FUNCTION: STBC 0x006f3660 _$E127
// FUNCTION: STBC 0x006f3670 _$E132
// FUNCTION: STBC 0x006f3680 _$E131
// FUNCTION: STBC 0x006f3690 _$E138
// FUNCTION: STBC 0x006f36a0 _$E137
// FUNCTION: STBC 0x006f36b0 _$E149
// FUNCTION: STBC 0x006f36c0 _$E148
// FUNCTION: STBC 0x006f36d0 _$E163
// FUNCTION: STBC 0x006f36e0 _$E162
// FUNCTION: STBC 0x006f36f0 _$E168
// FUNCTION: STBC 0x006f3700 _$E167
// FUNCTION: STBC 0x006f3710 _$E177
// FUNCTION: STBC 0x006f3720 _$E176
// FUNCTION: STBC 0x006f3730 _$E181
// FUNCTION: STBC 0x006f3740 _$E180
// FUNCTION: STBC 0x006f3750 _$E188
// FUNCTION: STBC 0x006f3760 _$E187
// FUNCTION: STBC 0x006f3770 _$E195
// FUNCTION: STBC 0x006f3780 _$E194
// FUNCTION: STBC 0x006f3790 _$E205
// FUNCTION: STBC 0x006f37a0 _$E204
// FUNCTION: STBC 0x006f37b0 _$E209
// FUNCTION: STBC 0x006f37c0 _$E208
// FUNCTION: STBC 0x006f37d0 _$E214
// FUNCTION: STBC 0x006f37e0 _$E213
// FUNCTION: STBC 0x006f37f0 _$E219
// FUNCTION: STBC 0x006f3800 _$E218
// FUNCTION: STBC 0x006f3810 _$E228
// FUNCTION: STBC 0x006f3820 _$E227
// FUNCTION: STBC 0x006f3830 _$E232
// FUNCTION: STBC 0x006f3840 _$E231
// FUNCTION: STBC 0x006f3850 _$E239
// FUNCTION: STBC 0x006f3860 _$E238
// FUNCTION: STBC 0x006f3870 _$E243
// FUNCTION: STBC 0x006f3880 _$E242
// FUNCTION: STBC 0x006f3890 _$E249
// FUNCTION: STBC 0x006f38a0 _$E248
// FUNCTION: STBC 0x006f38b0 _$E253
// FUNCTION: STBC 0x006f38c0 _$E252
// FUNCTION: STBC 0x006f38d0 _$E257
// FUNCTION: STBC 0x006f38e0 _$E256
// FUNCTION: STBC 0x006f38f0 _$E261
// FUNCTION: STBC 0x006f3900 _$E260
// FUNCTION: STBC 0x006f3910 _$E265
// FUNCTION: STBC 0x006f3920 _$E264
// FUNCTION: STBC 0x006f3930 _$E269
// FUNCTION: STBC 0x006f3940 _$E268
// FUNCTION: STBC 0x006f3950 _$E273
// FUNCTION: STBC 0x006f3960 _$E272
// FUNCTION: STBC 0x006f3970 _$E277
// FUNCTION: STBC 0x006f3980 _$E276
// FUNCTION: STBC 0x006f3990 _$E281
// FUNCTION: STBC 0x006f39a0 _$E280
// FUNCTION: STBC 0x006f39b0 _$E285
// FUNCTION: STBC 0x006f39c0 _$E284
// FUNCTION: STBC 0x006f39d0 _$E290
// FUNCTION: STBC 0x006f39e0 _$E289
// FUNCTION: STBC 0x006f39f0 _$E295
// FUNCTION: STBC 0x006f3a00 _$E294
// FUNCTION: STBC 0x006f3a10 _$E299
// FUNCTION: STBC 0x006f3a20 _$E298
// FUNCTION: STBC 0x006f3a30 _$E304
// FUNCTION: STBC 0x006f3a40 _$E303
// FUNCTION: STBC 0x006f3a50 _$E308
// FUNCTION: STBC 0x006f3a60 _$E307
// FUNCTION: STBC 0x006f3a70 _$E312
// FUNCTION: STBC 0x006f3a80 _$E311
// FUNCTION: STBC 0x006f3a90 _$E316
// FUNCTION: STBC 0x006f3aa0 _$E315
// FUNCTION: STBC 0x006f3ab0 _$E320
// FUNCTION: STBC 0x006f3ac0 _$E319
// FUNCTION: STBC 0x006f3ad0 _$E325
// FUNCTION: STBC 0x006f3ae0 _$E324
// FUNCTION: STBC 0x006f3af0 _$E329
// FUNCTION: STBC 0x006f3b00 _$E328
// FUNCTION: STBC 0x006f3b10 _$E333
// FUNCTION: STBC 0x006f3b20 _$E332
// FUNCTION: STBC 0x006f3b30 _$E337
// FUNCTION: STBC 0x006f3b40 _$E336
// FUNCTION: STBC 0x006f3b50 _$E343
// FUNCTION: STBC 0x006f3b60 _$E342
// FUNCTION: STBC 0x006f3b70 _$E348
// FUNCTION: STBC 0x006f3b80 _$E347
// FUNCTION: STBC 0x006f3b90 _$E353
// FUNCTION: STBC 0x006f3ba0 _$E352
// FUNCTION: STBC 0x006f3bb0 _$E357
// FUNCTION: STBC 0x006f3bc0 _$E356
// FUNCTION: STBC 0x006f3bd0 _$E362
// FUNCTION: STBC 0x006f3be0 _$E361
// FUNCTION: STBC 0x006f3bf0 _$E366
// FUNCTION: STBC 0x006f3c00 _$E365
// FUNCTION: STBC 0x006f3c10 _$E370
// FUNCTION: STBC 0x006f3c20 _$E369
// FUNCTION: STBC 0x006f3c30 _$E375
// FUNCTION: STBC 0x006f3c40 _$E374
// FUNCTION: STBC 0x006f3c50 _$E379
// FUNCTION: STBC 0x006f3c60 _$E378
// FUNCTION: STBC 0x006f3c70 _$E384
// FUNCTION: STBC 0x006f3c80 _$E383
// FUNCTION: STBC 0x006f3c90 _$E388
// FUNCTION: STBC 0x006f3ca0 _$E387
// FUNCTION: STBC 0x006f3cb0 _$E392
// FUNCTION: STBC 0x006f3cc0 _$E391
// FUNCTION: STBC 0x006f3cd0 _$E397
// FUNCTION: STBC 0x006f3ce0 _$E396
// FUNCTION: STBC 0x006f3cf0 _$E402
// FUNCTION: STBC 0x006f3d00 _$E401
// FUNCTION: STBC 0x006f3d10 _$E406
// FUNCTION: STBC 0x006f3d20 _$E405
// FUNCTION: STBC 0x006f3d30 _$E410
// FUNCTION: STBC 0x006f3d40 _$E409
// FUNCTION: STBC 0x006f3d50 _$E415
// FUNCTION: STBC 0x006f3d60 _$E414
// FUNCTION: STBC 0x006f3d70 _$E419
// FUNCTION: STBC 0x006f3d80 _$E418
// FUNCTION: STBC 0x006f3d90 _$E423
// FUNCTION: STBC 0x006f3da0 _$E422
// FUNCTION: STBC 0x006f3db0 _$E427
// FUNCTION: STBC 0x006f3dc0 _$E426
// FUNCTION: STBC 0x006f3dd0 _$E431
// FUNCTION: STBC 0x006f3de0 _$E430
// FUNCTION: STBC 0x006f3df0 _$E440
// FUNCTION: STBC 0x006f3e00 _$E439
// FUNCTION: STBC 0x006f3e10 _$E445
// FUNCTION: STBC 0x006f3e20 _$E444
// FUNCTION: STBC 0x006f3e30 _$E449
// FUNCTION: STBC 0x006f3e40 _$E448
// FUNCTION: STBC 0x006f3e50 _$E454
// FUNCTION: STBC 0x006f3e60 _$E453
// FUNCTION: STBC 0x006f3e70 _$E459
// FUNCTION: STBC 0x006f3e80 _$E458

/*
================
TGString::TGString
================
*/
// FUNCTION: STBC 0x006f3e90
TGString::TGString( char *string ) {
	SetString( string );
}

/*
================
TGString::~TGString
================
*/
// FUNCTION: STBC 0x006f3ef0
TGString::~TGString( void ) {
}

/*
================
TGString::Serialize

The length, then the characters.
================
*/
// FUNCTION: STBC 0x006f3f30
bool TGString::Serialize( TGStream *stream ) {
	int length = GetLength();
	stream->WriteInt( length );
	for ( int i = 0; i < length; i++ ) {
		stream->WriteWChar( (*this)[i] );
	}
	return true;
}

/*
================
TGString::UnSerialize

The length, then the characters (what Serialize writes).
================
*/
// FUNCTION: STBC 0x006f4000
bool TGString::UnSerialize( TGStream *stream ) {
	int length = stream->ReadInt();
	resize( length );
	for ( int i = 0; i < length; i++ ) {
		(*this)[i] = stream->ReadWChar();
	}
	return true;
}

/*
================
TGString::FindC

The position of string at or after start, or -1.
================
*/
// FUNCTION: STBC 0x006f41e0
int TGString::FindC( char *string, int start, bool caseSensitive ) {
	TGString wide( "" );
	wide.AssignC( string );
	// BUG: caseSensitive is dropped; the search always ignores case.
	return Find( &wide, start );
}

/*
================
TGString::Find

The position of string at or after start, or -1. Unlike Compare's flag,
this one asks for a case-sensitive search.
================
*/
// FUNCTION: STBC 0x006f4260
int TGString::Find( TGString *string, int start, bool caseSensitive ) {
	if ( start >= 0 ) {
		if ( caseSensitive ) {
			const unsigned short *found = wcsstr( c_str() + start, string->c_str() );
			if ( found != NULL ) {
				return found - c_str();
			}
		} else {
			TGString lowerString = *string;
			lowerString.ToLower();
			TGString lowerThis( "" );
			lowerThis.Assign( this );
			lowerThis.ToLower();
			const unsigned short *found = wcsstr( lowerThis.c_str() + start, lowerString.c_str() );
			if ( found != NULL ) {
				return found - lowerThis.c_str();
			}
		}
	}
	return -1;
}

/*
================
TGString::CompareC
================
*/
// FUNCTION: STBC 0x006f43e0
int TGString::CompareC( char *string, bool ignoreCase ) {
	TGString wide( "" );
	wide.AssignC( string );
	// BUG: ignoreCase is dropped; the comparison is always case sensitive.
	return Compare( &wide );
}

/*
================
TGString::Compare
================
*/
// FUNCTION: STBC 0x006f4450
int TGString::Compare( TGString *string, bool ignoreCase ) {
	if ( !ignoreCase ) {
		return wcscmp( c_str(), string->c_str() );
	}
	return _wcsicmp( c_str(), string->c_str() );
}

/*
================
TGString::ToLower

Lowers the case of the ASCII letters. Invented name, from the behaviour:
no string names it.
================
*/
// FUNCTION: STBC 0x006f44b0
void TGString::ToLower( void ) {
	for ( int i = 0; i < GetLength(); i++ ) {
		unsigned short c = ( *this )[i];
		if ( !( c & 0xFF00 ) && c >= 'A' && c <= 'Z' ) {
			( *this )[i] = c + ( 'a' - 'A' );
		}
	}
}

/*
================
TGString::ToUpper

Raises the case of the ASCII letters. Invented name, from the behaviour:
no string names it.
================
*/
// FUNCTION: STBC 0x006f4610
void TGString::ToUpper( void ) {
	for ( int i = 0; i < GetLength(); i++ ) {
		unsigned short c = ( *this )[i];
		if ( !( c & 0xFF00 ) && c >= 'a' && c <= 'z' ) {
			( *this )[i] = c - ( 'a' - 'A' );
		}
	}
}

/*
================
TGString::DebugPrint

Narrows the string into a buffer it frees again: what used the buffer
is compiled out of this build. The name is SWON's: Tesla_pt.exe 0xD0282E
(TGString.cpp) narrows the same way, traces the buffer and frees it, and
reports "TGString::DebugPrint: Error allocating memory, pStr == NULL".
================
*/
// FUNCTION: STBC 0x006f4770
void TGString::DebugPrint( void ) const {
	char *narrow = new char[length() + 1];
	if ( narrow != NULL ) {
		unsigned int i;
		for ( i = 0; i < length(); i++ ) {
			narrow[i] = (char)( *this )[i];
		}
		narrow[i] = '\0';
		delete [] narrow;
	}
}

/*
================
TGString::SetString

Widens a C string.
================
*/
// FUNCTION: STBC 0x006f47c0
void TGString::SetString( char *string ) {
	int length = 0;
	if ( string != NULL ) {
		length = strlen( string );
	}
	resize( length );
	for ( int i = 0; i < length; i++ ) {
		( *this )[i] = (unsigned char)string[i];
	}
}

/*
================
TGString::AppendString
Appends string.
================
*/
// FUNCTION: STBC 0x006f4970
void TGString::AppendString( const TGString *string ) {
	append( *string );
}

/*
================
TGString::AppendC
Appends a C string.
================
*/
// FUNCTION: STBC 0x006f4a40
void TGString::AppendC( char *string ) {
	TGString wide( "" );
	wide.AssignC( string );
	append( wide );
}

/*
================
TGString::AppendW
Appends a wide string.
================
*/
// FUNCTION: STBC 0x006f4b50
void TGString::AppendW( unsigned short *string ) {
	append( string );
}

/*
================
TGString::GetChar
The character at index.
================
*/
// FUNCTION: STBC 0x006f4c20
unsigned short TGString::GetChar( int index ) {
	return ( *this )[index];
}

/*
================
TGString::AssignC

Sets the string from a C string, keeping it when string is NULL. Invented
name, from the behaviour and the class's C suffix for C-string arguments
(FindC, CompareC).
================
*/
// FUNCTION: STBC 0x006f4cc0
void TGString::AssignC( char *string ) {
	if ( string != NULL ) {
		SetString( string );
	}
}

/*
================
TGString::AssignW
================
*/
// FUNCTION: STBC 0x006f4ce0
void TGString::AssignW( unsigned short *string ) {
	if ( string != NULL ) {
		assign( string );
	}
}

/*
================
TGString::Assign
================
*/
// FUNCTION: STBC 0x006f4d90
void TGString::Assign( TGString *string ) {
	if ( string != NULL ) {
		assign( *string );
	}
}

/*
================
TGString::operator=
================
*/
// FUNCTION: STBC 0x006f4ee0 ??4TGString@@QAEXABV0@@Z
void TGString::operator=( const TGString &string ) {
	assign( string );
}

/*
================
TGString::InsertC
Inserts a C string at position.
================
*/
// FUNCTION: STBC 0x006f5020
void TGString::InsertC( int position, char *string ) {
	TGString wide( "" );
	wide.AssignC( string );
	insert( position, wide );
}

/*
================
TGString::Insert
Inserts string at position.
================
*/
// FUNCTION: STBC 0x006f5160
void TGString::Insert( int position, TGString *string ) {
	insert( position, *string );
}

/*
================
TGString::InsertString
The same as Insert.
================
*/
// FUNCTION: STBC 0x006f5260
void TGString::InsertString( int position, TGString *string ) {
	insert( position, *string );
}

/*
================
TGString::InsertW
Inserts a wide string at position.
================
*/
// FUNCTION: STBC 0x006f5360
void TGString::InsertW( int position, unsigned short *string ) {
	insert( position, string );
}

/*
================
TGString::InsertCharC
Inserts a character at position.
================
*/
// FUNCTION: STBC 0x006f54a0
void TGString::InsertCharC( int position, char c ) {
	InsertChar( position, c );
}

/*
================
TGString::InsertChar
Inserts a wide character at position.
================
*/
// FUNCTION: STBC 0x006f54c0
void TGString::InsertChar( int position, unsigned short c ) {
	insert( position, 1, c );
}

/*
================
TGString::Remove
Removes count characters at position.
================
*/
// FUNCTION: STBC 0x006f55c0
void TGString::Remove( int position, int count ) {
	erase( position, count );
}

/*
================
TGString::GetCString

The string narrowed to a new C string, which the caller deletes. A character
that does not fit in a char becomes 1.
================
*/
// FUNCTION: STBC 0x006f56f0
char *TGString::GetCString( void ) const {
	int length = this->length();
	char *narrow = new char[length + 1];
	for ( int i = 0; i < length; i++ ) {
		unsigned short c = (*this)[i];
		if ( c > 0xFF ) {
			c = 1;
		}
		narrow[i] = (char)c;
	}
	narrow[length] = '\0';
	return narrow;
}

/*
================
operator<<

Writes the string narrowed to chars. Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x006f5740 ??6@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@std@@AAV01@ABVTGString@@@Z
std::ostream &operator<<( std::ostream &stream, const TGString &string ) {
	char *narrow = string.GetCString();
	stream << narrow;
	delete [] narrow;
	return stream;
}

/*
================
TGString_GetCString

The Python method TGString.GetCString (added to App's shadow class by the
objects module). The string's narrowed copy is deleted even when it is
NULL.
================
*/
// FUNCTION: STBC 0x006f5770
PyObject *TGString_GetCString( PyObject *self, PyObject *args ) {
	PyObject *result = NULL;

	PyObject *instance = PyTuple_GetItem( args, 0 );
	if ( instance != NULL ) {
		TGString *string = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&string, "TGString" );
		if ( string != NULL ) {
			char *narrow = string->GetCString();
			if ( narrow != NULL ) {
				result = PyString_FromString( narrow );
			} else {
				result = PyString_FromString( "" );
			}
			Py_INCREF( result );	// BUG: the new string already holds the caller's reference; this one leaks
			delete [] narrow;
		}
	}
	return result;
}
