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
// FUNCTION: STBC 0x006c1990 _$E77
// FUNCTION: STBC 0x006c19a0 _$E76
// FUNCTION: STBC 0x006c19b0 _$E81
// FUNCTION: STBC 0x006c19c0 _$E80
// FUNCTION: STBC 0x006c19d0 _$E85
// FUNCTION: STBC 0x006c19e0 _$E84
// FUNCTION: STBC 0x006c19f0 _$E89
// FUNCTION: STBC 0x006c1a00 _$E88
// FUNCTION: STBC 0x006c1a10 _$E93
// FUNCTION: STBC 0x006c1a20 _$E92
// FUNCTION: STBC 0x006c1a30 _$E97
// FUNCTION: STBC 0x006c1a40 _$E96
// FUNCTION: STBC 0x006c1a50 _$E119
// FUNCTION: STBC 0x006c1a60 _$E118
// FUNCTION: STBC 0x006c1aa0 _$E126
// FUNCTION: STBC 0x006c1ab0 _$E125
// FUNCTION: STBC 0x006c1ac0 _$E139
// FUNCTION: STBC 0x006c1ad0 _$E138
// FUNCTION: STBC 0x006c1ae0 _$E144
// FUNCTION: STBC 0x006c1af0 _$E143
// FUNCTION: STBC 0x006c1b00 _$E151
// FUNCTION: STBC 0x006c1b10 _$E150
// FUNCTION: STBC 0x006c1b20 _$E155
// FUNCTION: STBC 0x006c1b30 _$E154
// FUNCTION: STBC 0x006c1b40 _$E159
// FUNCTION: STBC 0x006c1b50 _$E158
// FUNCTION: STBC 0x006c1b60 _$E166
// FUNCTION: STBC 0x006c1b70 _$E165
// FUNCTION: STBC 0x006c1b80 _$E176
// FUNCTION: STBC 0x006c1b90 _$E175
// FUNCTION: STBC 0x006c1ba0 _$E180
// FUNCTION: STBC 0x006c1bb0 _$E179
// FUNCTION: STBC 0x006c1bc0 _$E185
// FUNCTION: STBC 0x006c1bd0 _$E184
// FUNCTION: STBC 0x006c1be0 _$E197
// FUNCTION: STBC 0x006c1bf0 _$E196
// FUNCTION: STBC 0x006c1c00 _$E201
// FUNCTION: STBC 0x006c1c10 _$E200
// FUNCTION: STBC 0x006c1c20 _$E205
// FUNCTION: STBC 0x006c1c30 _$E204
// FUNCTION: STBC 0x006c1c40 _$E212
// FUNCTION: STBC 0x006c1c50 _$E211
// FUNCTION: STBC 0x006c1c60 _$E216
// FUNCTION: STBC 0x006c1c70 _$E215
// FUNCTION: STBC 0x006c1c80 _$E222
// FUNCTION: STBC 0x006c1c90 _$E221
// FUNCTION: STBC 0x006c1ca0 _$E226
// FUNCTION: STBC 0x006c1cb0 _$E225
// FUNCTION: STBC 0x006c1cc0 _$E230
// FUNCTION: STBC 0x006c1cd0 _$E229
// FUNCTION: STBC 0x006c1ce0 _$E234
// FUNCTION: STBC 0x006c1cf0 _$E233
// FUNCTION: STBC 0x006c1d00 _$E238
// FUNCTION: STBC 0x006c1d10 _$E237
// FUNCTION: STBC 0x006c1d20 _$E242
// FUNCTION: STBC 0x006c1d30 _$E241
// FUNCTION: STBC 0x006c1d40 _$E246
// FUNCTION: STBC 0x006c1d50 _$E245
// FUNCTION: STBC 0x006c1d60 _$E250
// FUNCTION: STBC 0x006c1d70 _$E249
// FUNCTION: STBC 0x006c1d80 _$E254
// FUNCTION: STBC 0x006c1d90 _$E253
// FUNCTION: STBC 0x006c1da0 _$E258
// FUNCTION: STBC 0x006c1db0 _$E257
// FUNCTION: STBC 0x006c1dc0 _$E262
// FUNCTION: STBC 0x006c1dd0 _$E261
// FUNCTION: STBC 0x006c1de0 _$E267
// FUNCTION: STBC 0x006c1df0 _$E266
// FUNCTION: STBC 0x006c1e00 _$E271
// FUNCTION: STBC 0x006c1e10 _$E270
// FUNCTION: STBC 0x006c1e20 _$E276
// FUNCTION: STBC 0x006c1e30 _$E275
// FUNCTION: STBC 0x006c1e40 _$E280
// FUNCTION: STBC 0x006c1e50 _$E279
// FUNCTION: STBC 0x006c1e60 _$E284
// FUNCTION: STBC 0x006c1e70 _$E283
// FUNCTION: STBC 0x006c1e80 _$E288
// FUNCTION: STBC 0x006c1e90 _$E287
// FUNCTION: STBC 0x006c1ea0 _$E292
// FUNCTION: STBC 0x006c1eb0 _$E291
// FUNCTION: STBC 0x006c1ec0 _$E297
// FUNCTION: STBC 0x006c1ed0 _$E296
// FUNCTION: STBC 0x006c1ee0 _$E301
// FUNCTION: STBC 0x006c1ef0 _$E300
// FUNCTION: STBC 0x006c1f00 _$E305
// FUNCTION: STBC 0x006c1f10 _$E304
// FUNCTION: STBC 0x006c1f20 _$E309
// FUNCTION: STBC 0x006c1f30 _$E308
// FUNCTION: STBC 0x006c1f40 _$E315
// FUNCTION: STBC 0x006c1f50 _$E314
// FUNCTION: STBC 0x006c1f60 _$E320
// FUNCTION: STBC 0x006c1f70 _$E319
// FUNCTION: STBC 0x006c1f80 _$E325
// FUNCTION: STBC 0x006c1f90 _$E324
// FUNCTION: STBC 0x006c1fa0 _$E329
// FUNCTION: STBC 0x006c1fb0 _$E328
// FUNCTION: STBC 0x006c1fc0 _$E334
// FUNCTION: STBC 0x006c1fd0 _$E333
// FUNCTION: STBC 0x006c1fe0 _$E338
// FUNCTION: STBC 0x006c1ff0 _$E337
// FUNCTION: STBC 0x006c2000 _$E342
// FUNCTION: STBC 0x006c2010 _$E341
// FUNCTION: STBC 0x006c2020 _$E347
// FUNCTION: STBC 0x006c2030 _$E346
// FUNCTION: STBC 0x006c2040 _$E351
// FUNCTION: STBC 0x006c2050 _$E350
// FUNCTION: STBC 0x006c2060 _$E356
// FUNCTION: STBC 0x006c2070 _$E355
// FUNCTION: STBC 0x006c2080 _$E360
// FUNCTION: STBC 0x006c2090 _$E359
// FUNCTION: STBC 0x006c20a0 _$E364
// FUNCTION: STBC 0x006c20b0 _$E363
// FUNCTION: STBC 0x006c20c0 _$E369
// FUNCTION: STBC 0x006c20d0 _$E368
// FUNCTION: STBC 0x006c20e0 _$E374
// FUNCTION: STBC 0x006c20f0 _$E373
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
// FUNCTION: STBC 0x006c2200 _$E411
// FUNCTION: STBC 0x006c2210 _$E410
// FUNCTION: STBC 0x006c2220 _$E415
// FUNCTION: STBC 0x006c2230 _$E414
// FUNCTION: STBC 0x006c2240 _$E420
// FUNCTION: STBC 0x006c2250 _$E419
// FUNCTION: STBC 0x006c2260 _$E425
// FUNCTION: STBC 0x006c2270 _$E424

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c1a70 _$E433
// FUNCTION: STBC 0x006c1a90 _$E432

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
