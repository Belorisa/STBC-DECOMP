/*
===============================================================================

	TGString.h

	The game's string: a wide (16-bit) standard string with conversions from
	and to C strings. It is std::wstring itself, not a wrapper around one:
	the SWIG wrapper TGString_GetLength reads the string's length at offset 8
	(basic_string's _Len), and every method works on this directly with the
	VC6 basic_string<unsigned short> code inlined. 16 bytes.

	Only SetString, CompareC, Compare, Find, FindC, GetLength and Append are
	named by the SWIG wrappers, and DebugPrint by SWON's build
	(Tesla_pt.exe); the other names are invented.

===============================================================================
*/

#ifndef __TGSTRING_H__
#define __TGSTRING_H__

#include <string>

#include "Python.h"

class TGStream;

// The implicit copy constructor: retail keeps the SWIG wrapper unit's copy.
// FUNCTION: STBC 0x006016c0 ??0TGString@@QAE@ABV0@@Z @game/AppWrap
class TGString : public std::wstring {
public:
	// the default constructor closure an array's constructor iterator takes
	// FUNCTION: STBC 0x0053b830 ??_FTGString@@QAEXXZ @game/STToggle
					TGString( char *string = "" );
					~TGString( void );

	int				GetLength( void ) { return length(); }

	int				FindC( char *string, int start = 0, bool caseSensitive = false );
	int				Find( TGString *string, int start = 0, bool caseSensitive = false );
	int				CompareC( char *string, bool ignoreCase = false );
	int				Compare( TGString *string, bool ignoreCase = false );
	TGString		Append( TGString *string );
	void			ToLower( void );
	void			ToUpper( void );
	void			DebugPrint( void ) const;
	void			SetString( char *string );
	// The in-place edits (names invented, from what each does, with the
	// class's C suffix for a C-string argument and a W suffix for a wide
	// one, as the SWIG wrappers SetStringW and SetIgnoreStringW of
	// TGParagraph have).
	void			AppendString( const TGString *string );
	void			AppendC( char *string );
	void			AppendW( unsigned short *string );
	unsigned short	GetChar( int index );
	void			AssignC( char *string );
	void			AssignW( unsigned short *string );
	void			Assign( TGString *string );
	// Out of line, and returning nothing: NiTMap<int, TGString>::SetValue
	// (0x6E7910) assigns a value through it.
	void			operator=( const TGString &string );
	void			InsertC( int position, char *string );
	void			Insert( int position, TGString *string );
	void			InsertString( int position, TGString *string );	// the same as Insert; nothing calls it (name invented, after AppendString)
	void			InsertW( int position, unsigned short *string );
	void			InsertCharC( int position, char c );
	void			InsertChar( int position, unsigned short c );
	void			Remove( int position, int count );
	// A new pool block holding the string narrowed to chars (name invented:
	// the Python method TGString.GetCString returns it as a Python string).
	char *			GetCString( void ) const;

	// The length, then the characters.
	bool			Serialize( TGStream *stream );		// invented name
	bool			UnSerialize( TGStream *stream );		// invented name
};

/*
================
operator+

The two strings joined. Out of line in retail (0x416A60, emitted by a unit
far from TGString's): it appends with AppendString and destroys its copy
with ~TGString, which the template operator+ of <string> would inline.
================
*/
// FUNCTION: STBC 0x00416a60 ??H@YA?AVTGString@@ABV0@0@Z @game/SetClass
inline TGString operator+( const TGString &left, const TGString &right ) {
	TGString result( left );
	result.AppendString( &right );
	return result;
}

/*
================
TGString::Append

The string with string appended; this one is unchanged.
================
*/
// FUNCTION: STBC 0x005c2270 @game/AppWrap
inline TGString TGString::Append( TGString *string ) {
	return *this + *string;
}

// Writes the string narrowed to chars (0x6F5740, whose only call is the C
// string's operator<<); nothing in retail calls it.
std::ostream &	operator<<( std::ostream &stream, const TGString &string );

// The Python method TGString.GetCString: the string as a Python string
// ("" when it narrows to nothing); NULL when the argument is not a TGString.
PyObject *		TGString_GetCString( PyObject *self, PyObject *args );

#endif /* !__TGSTRING_H__ */
