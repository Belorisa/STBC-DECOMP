/*
===============================================================================

	TGGameSpyEvent.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>
#include <winsock.h>

#include "TGGameSpyEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006c1910 _$E32
// FUNCTION: STBC 0x006c1920 _$E29
// FUNCTION: STBC 0x006c1930 _$E31
// FUNCTION: STBC 0x006c1940 _$E30
// FUNCTION: STBC 0x006c1950 _$E38
// FUNCTION: STBC 0x006c1960 _$E35
// FUNCTION: STBC 0x006c1970 _$E37
// FUNCTION: STBC 0x006c1980 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006c1990 _$E62
// FUNCTION: STBC 0x006c19a0 _$E61
// FUNCTION: STBC 0x006c19b0 _$E66
// FUNCTION: STBC 0x006c19c0 _$E65
// FUNCTION: STBC 0x006c19d0 _$E70
// FUNCTION: STBC 0x006c19e0 _$E69
// FUNCTION: STBC 0x006c19f0 _$E74
// FUNCTION: STBC 0x006c1a00 _$E73
// FUNCTION: STBC 0x006c1a10 _$E78
// FUNCTION: STBC 0x006c1a20 _$E77
// FUNCTION: STBC 0x006c1a30 _$E82
// FUNCTION: STBC 0x006c1a40 _$E81
// FUNCTION: STBC 0x006c1a50 _$E104
// FUNCTION: STBC 0x006c1a60 _$E103
// FUNCTION: STBC 0x006c1aa0 _$E111
// FUNCTION: STBC 0x006c1ab0 _$E110
// FUNCTION: STBC 0x006c1ac0 _$E124
// FUNCTION: STBC 0x006c1ad0 _$E123
// FUNCTION: STBC 0x006c1ae0 _$E129
// FUNCTION: STBC 0x006c1af0 _$E128
// FUNCTION: STBC 0x006c1b00 _$E216
// FUNCTION: STBC 0x006c1b10 _$E215
// FUNCTION: STBC 0x006c1b20 _$E220
// FUNCTION: STBC 0x006c1b30 _$E219
// FUNCTION: STBC 0x006c1b40 _$E224
// FUNCTION: STBC 0x006c1b50 _$E223
// FUNCTION: STBC 0x006c1b60 _$E231
// FUNCTION: STBC 0x006c1b70 _$E230
// FUNCTION: STBC 0x006c1b80 _$E253
// FUNCTION: STBC 0x006c1b90 _$E252
// FUNCTION: STBC 0x006c1ba0 _$E257
// FUNCTION: STBC 0x006c1bb0 _$E256
// FUNCTION: STBC 0x006c1bc0 _$E134
// FUNCTION: STBC 0x006c1bd0 _$E133
// FUNCTION: STBC 0x006c1be0 _$E242
// FUNCTION: STBC 0x006c1bf0 _$E241
// FUNCTION: STBC 0x006c1c00 _$E246
// FUNCTION: STBC 0x006c1c10 _$E245
// FUNCTION: STBC 0x006c1c20 _$E269
// FUNCTION: STBC 0x006c1c30 _$E268
// FUNCTION: STBC 0x006c1c40 _$E276
// FUNCTION: STBC 0x006c1c50 _$E275
// FUNCTION: STBC 0x006c1c60 _$E316
// FUNCTION: STBC 0x006c1c70 _$E315
// FUNCTION: STBC 0x006c1c80 _$E322
// FUNCTION: STBC 0x006c1c90 _$E321
// FUNCTION: STBC 0x006c1ca0 _$E261
// FUNCTION: STBC 0x006c1cb0 _$E260
// FUNCTION: STBC 0x006c1cc0 _$E265
// FUNCTION: STBC 0x006c1cd0 _$E264
// FUNCTION: STBC 0x006c1ce0 _$E280
// FUNCTION: STBC 0x006c1cf0 _$E279
// FUNCTION: STBC 0x006c1d00 _$E284
// FUNCTION: STBC 0x006c1d10 _$E283
// FUNCTION: STBC 0x006c1d20 _$E288
// FUNCTION: STBC 0x006c1d30 _$E287
// FUNCTION: STBC 0x006c1d40 _$E292
// FUNCTION: STBC 0x006c1d50 _$E291
// FUNCTION: STBC 0x006c1d60 _$E296
// FUNCTION: STBC 0x006c1d70 _$E295
// FUNCTION: STBC 0x006c1d80 _$E300
// FUNCTION: STBC 0x006c1d90 _$E299
// FUNCTION: STBC 0x006c1da0 _$E304
// FUNCTION: STBC 0x006c1db0 _$E303
// FUNCTION: STBC 0x006c1dc0 _$E308
// FUNCTION: STBC 0x006c1dd0 _$E307
// FUNCTION: STBC 0x006c1de0 _$E139
// FUNCTION: STBC 0x006c1df0 _$E138
// FUNCTION: STBC 0x006c1e00 _$E312
// FUNCTION: STBC 0x006c1e10 _$E311
// FUNCTION: STBC 0x006c1e20 _$E144
// FUNCTION: STBC 0x006c1e30 _$E143
// FUNCTION: STBC 0x006c1e40 _$E326
// FUNCTION: STBC 0x006c1e50 _$E325
// FUNCTION: STBC 0x006c1e60 _$E330
// FUNCTION: STBC 0x006c1e70 _$E329
// FUNCTION: STBC 0x006c1e80 _$E334
// FUNCTION: STBC 0x006c1e90 _$E333
// FUNCTION: STBC 0x006c1ea0 _$E338
// FUNCTION: STBC 0x006c1eb0 _$E337
// FUNCTION: STBC 0x006c1ec0 _$E153
// FUNCTION: STBC 0x006c1ed0 _$E152
// FUNCTION: STBC 0x006c1ee0 _$E342
// FUNCTION: STBC 0x006c1ef0 _$E341
// FUNCTION: STBC 0x006c1f00 _$E346
// FUNCTION: STBC 0x006c1f10 _$E345
// FUNCTION: STBC 0x006c1f20 _$E350
// FUNCTION: STBC 0x006c1f30 _$E349
// FUNCTION: STBC 0x006c1f40 _$E159
// FUNCTION: STBC 0x006c1f50 _$E158
// FUNCTION: STBC 0x006c1f60 _$E164
// FUNCTION: STBC 0x006c1f70 _$E163
// FUNCTION: STBC 0x006c1f80 _$E174
// FUNCTION: STBC 0x006c1f90 _$E173
// FUNCTION: STBC 0x006c1fa0 _$E354
// FUNCTION: STBC 0x006c1fb0 _$E353
// FUNCTION: STBC 0x006c1fc0 _$E179
// FUNCTION: STBC 0x006c1fd0 _$E178
// FUNCTION: STBC 0x006c1fe0 _$E358
// FUNCTION: STBC 0x006c1ff0 _$E357
// FUNCTION: STBC 0x006c2000 _$E362
// FUNCTION: STBC 0x006c2010 _$E361
// FUNCTION: STBC 0x006c2020 _$E184
// FUNCTION: STBC 0x006c2030 _$E183
// FUNCTION: STBC 0x006c2040 _$E366
// FUNCTION: STBC 0x006c2050 _$E365
// FUNCTION: STBC 0x006c2060 _$E169
// FUNCTION: STBC 0x006c2070 _$E168
// FUNCTION: STBC 0x006c2080 _$E370
// FUNCTION: STBC 0x006c2090 _$E369
// FUNCTION: STBC 0x006c20a0 _$E374
// FUNCTION: STBC 0x006c20b0 _$E373
// FUNCTION: STBC 0x006c20c0 _$E189
// FUNCTION: STBC 0x006c20d0 _$E188
// FUNCTION: STBC 0x006c20e0 _$E194
// FUNCTION: STBC 0x006c20f0 _$E193
// FUNCTION: STBC 0x006c2100 _$E378
// FUNCTION: STBC 0x006c2110 _$E377
// FUNCTION: STBC 0x006c2120 _$E382
// FUNCTION: STBC 0x006c2130 _$E381
// FUNCTION: STBC 0x006c2140 _$E386
// FUNCTION: STBC 0x006c2150 _$E385
// FUNCTION: STBC 0x006c2160 _$E390
// FUNCTION: STBC 0x006c2170 _$E389
// FUNCTION: STBC 0x006c2180 _$E394
// FUNCTION: STBC 0x006c2190 _$E393
// FUNCTION: STBC 0x006c21a0 _$E398
// FUNCTION: STBC 0x006c21b0 _$E397
// FUNCTION: STBC 0x006c21c0 _$E402
// FUNCTION: STBC 0x006c21d0 _$E401
// FUNCTION: STBC 0x006c21e0 _$E406
// FUNCTION: STBC 0x006c21f0 _$E405
// FUNCTION: STBC 0x006c2200 _$E199
// FUNCTION: STBC 0x006c2210 _$E198
// FUNCTION: STBC 0x006c2220 _$E410
// FUNCTION: STBC 0x006c2230 _$E409
// FUNCTION: STBC 0x006c2240 _$E204
// FUNCTION: STBC 0x006c2250 _$E203
// FUNCTION: STBC 0x006c2260 _$E209
// FUNCTION: STBC 0x006c2270 _$E208

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c1a70 _$E418
// FUNCTION: STBC 0x006c1a90 _$E417

/*
================
TGGameSpyEvent::TGGameSpyEvent
================
*/
// FUNCTION: STBC 0x006c1760 ??0TGGameSpyEvent@@QAE@XZ
TGGameSpyEvent::TGGameSpyEvent( void ) {
	address = NULL;
	text = NULL;
}

/*
================
TGGameSpyEvent::~TGGameSpyEvent
================
*/
// FUNCTION: STBC 0x006c1790 ??1TGGameSpyEvent@@UAE@XZ
TGGameSpyEvent::~TGGameSpyEvent( void ) {
	if ( text != NULL ) {
		delete [] text;
	}
	if ( address != NULL ) {
		delete address;
	}
}

/*
================
TGGameSpyEvent::Copy

The copy gets its own address and text.
================
*/
// FUNCTION: STBC 0x006c17d0
bool TGGameSpyEvent::Copy( TGEvent *event ) {
	bool copied = TGEvent::Copy( event );
	if ( copied == true ) {
		TGGameSpyEvent *other = (TGGameSpyEvent *)event;
		address = new sockaddr_in;
		*address = *other->address;
		SetText( other->text );
	}
	return copied;
}

/*
================
TGGameSpyEvent::SetAddress
================
*/
// FUNCTION: STBC 0x006c1820
void TGGameSpyEvent::SetAddress( sockaddr_in *address_ ) {
	if ( address != NULL ) {
		delete address;
		address = NULL;
	}
	address = address_;
}

/*
================
TGGameSpyEvent::SetText
================
*/
// FUNCTION: STBC 0x006c1850
void TGGameSpyEvent::SetText( char *text_ ) {
	if ( text != NULL ) {
		delete [] text;
		text = NULL;
	}
	if ( text_ != NULL ) {
		text = new char[strlen( text_ ) + 1];
		strcpy( text, text_ );
	}
}

/*
================
TGGameSpyEvent::WriteToNetStream

Only the text goes: the address stays behind.
================
*/
// FUNCTION: STBC 0x006c18c0
bool TGGameSpyEvent::WriteToNetStream( TGStream *stream ) {
	TGEvent::WriteToNetStream( stream );
	stream->WriteAllocatedString( text );
	return true;
}

/*
================
TGGameSpyEvent::ReadFromNetStream

The old text and address are not deleted.
================
*/
// FUNCTION: STBC 0x006c18e0
bool TGGameSpyEvent::ReadFromNetStream( TGStream *stream ) {
	TGEvent::ReadFromNetStream( stream );
	text = stream->ReadAllocatedString( -1 );
	address = NULL;
	return true;
}
