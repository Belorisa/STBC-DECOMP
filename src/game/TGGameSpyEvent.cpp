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
// FUNCTION: STBC 0x006c1910 _$E36
// FUNCTION: STBC 0x006c1920 _$E33
// FUNCTION: STBC 0x006c1930 _$E35
// FUNCTION: STBC 0x006c1940 _$E34
// FUNCTION: STBC 0x006c1950 _$E42
// FUNCTION: STBC 0x006c1960 _$E39
// FUNCTION: STBC 0x006c1970 _$E41
// FUNCTION: STBC 0x006c1980 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006c1990 _$E84
// FUNCTION: STBC 0x006c19a0 _$E83
// FUNCTION: STBC 0x006c19b0 _$E88
// FUNCTION: STBC 0x006c19c0 _$E87
// FUNCTION: STBC 0x006c19d0 _$E108
// FUNCTION: STBC 0x006c19e0 _$E107
// FUNCTION: STBC 0x006c19f0 _$E112
// FUNCTION: STBC 0x006c1a00 _$E111
// FUNCTION: STBC 0x006c1a10 _$E116
// FUNCTION: STBC 0x006c1a20 _$E115
// FUNCTION: STBC 0x006c1a30 _$E120
// FUNCTION: STBC 0x006c1a40 _$E119
// FUNCTION: STBC 0x006c1a50 _$E126
// FUNCTION: STBC 0x006c1a60 _$E125
// FUNCTION: STBC 0x006c1aa0 _$E137
// FUNCTION: STBC 0x006c1ab0 _$E136
// FUNCTION: STBC 0x006c1ac0 _$E151
// FUNCTION: STBC 0x006c1ad0 _$E150
// FUNCTION: STBC 0x006c1ae0 _$E156
// FUNCTION: STBC 0x006c1af0 _$E155
// FUNCTION: STBC 0x006c1b00 _$E165
// FUNCTION: STBC 0x006c1b10 _$E164
// FUNCTION: STBC 0x006c1b20 _$E169
// FUNCTION: STBC 0x006c1b30 _$E168
// FUNCTION: STBC 0x006c1b40 _$E176
// FUNCTION: STBC 0x006c1b50 _$E175
// FUNCTION: STBC 0x006c1b60 _$E183
// FUNCTION: STBC 0x006c1b70 _$E182
// FUNCTION: STBC 0x006c1b80 _$E193
// FUNCTION: STBC 0x006c1b90 _$E192
// FUNCTION: STBC 0x006c1ba0 _$E197
// FUNCTION: STBC 0x006c1bb0 _$E196
// FUNCTION: STBC 0x006c1bc0 _$E202
// FUNCTION: STBC 0x006c1bd0 _$E201
// FUNCTION: STBC 0x006c1be0 _$E207
// FUNCTION: STBC 0x006c1bf0 _$E206
// FUNCTION: STBC 0x006c1c00 _$E216
// FUNCTION: STBC 0x006c1c10 _$E215
// FUNCTION: STBC 0x006c1c20 _$E220
// FUNCTION: STBC 0x006c1c30 _$E219
// FUNCTION: STBC 0x006c1c40 _$E227
// FUNCTION: STBC 0x006c1c50 _$E226
// FUNCTION: STBC 0x006c1c60 _$E231
// FUNCTION: STBC 0x006c1c70 _$E230
// FUNCTION: STBC 0x006c1c80 _$E237
// FUNCTION: STBC 0x006c1c90 _$E236
// FUNCTION: STBC 0x006c1ca0 _$E241
// FUNCTION: STBC 0x006c1cb0 _$E240
// FUNCTION: STBC 0x006c1cc0 _$E245
// FUNCTION: STBC 0x006c1cd0 _$E244
// FUNCTION: STBC 0x006c1ce0 _$E249
// FUNCTION: STBC 0x006c1cf0 _$E248
// FUNCTION: STBC 0x006c1d00 _$E253
// FUNCTION: STBC 0x006c1d10 _$E252
// FUNCTION: STBC 0x006c1d20 _$E257
// FUNCTION: STBC 0x006c1d30 _$E256
// FUNCTION: STBC 0x006c1d40 _$E261
// FUNCTION: STBC 0x006c1d50 _$E260
// FUNCTION: STBC 0x006c1d60 _$E265
// FUNCTION: STBC 0x006c1d70 _$E264
// FUNCTION: STBC 0x006c1d80 _$E269
// FUNCTION: STBC 0x006c1d90 _$E268
// FUNCTION: STBC 0x006c1da0 _$E273
// FUNCTION: STBC 0x006c1db0 _$E272
// FUNCTION: STBC 0x006c1dc0 _$E278
// FUNCTION: STBC 0x006c1dd0 _$E277
// FUNCTION: STBC 0x006c1de0 _$E283
// FUNCTION: STBC 0x006c1df0 _$E282
// FUNCTION: STBC 0x006c1e00 _$E287
// FUNCTION: STBC 0x006c1e10 _$E286
// FUNCTION: STBC 0x006c1e20 _$E292
// FUNCTION: STBC 0x006c1e30 _$E291
// FUNCTION: STBC 0x006c1e40 _$E296
// FUNCTION: STBC 0x006c1e50 _$E295
// FUNCTION: STBC 0x006c1e60 _$E300
// FUNCTION: STBC 0x006c1e70 _$E299
// FUNCTION: STBC 0x006c1e80 _$E304
// FUNCTION: STBC 0x006c1e90 _$E303
// FUNCTION: STBC 0x006c1ea0 _$E308
// FUNCTION: STBC 0x006c1eb0 _$E307
// FUNCTION: STBC 0x006c1ec0 _$E313
// FUNCTION: STBC 0x006c1ed0 _$E312
// FUNCTION: STBC 0x006c1ee0 _$E317
// FUNCTION: STBC 0x006c1ef0 _$E316
// FUNCTION: STBC 0x006c1f00 _$E321
// FUNCTION: STBC 0x006c1f10 _$E320
// FUNCTION: STBC 0x006c1f20 _$E325
// FUNCTION: STBC 0x006c1f30 _$E324
// FUNCTION: STBC 0x006c1f40 _$E331
// FUNCTION: STBC 0x006c1f50 _$E330
// FUNCTION: STBC 0x006c1f60 _$E336
// FUNCTION: STBC 0x006c1f70 _$E335
// FUNCTION: STBC 0x006c1f80 _$E341
// FUNCTION: STBC 0x006c1f90 _$E340
// FUNCTION: STBC 0x006c1fa0 _$E345
// FUNCTION: STBC 0x006c1fb0 _$E344
// FUNCTION: STBC 0x006c1fc0 _$E350
// FUNCTION: STBC 0x006c1fd0 _$E349
// FUNCTION: STBC 0x006c1fe0 _$E354
// FUNCTION: STBC 0x006c1ff0 _$E353
// FUNCTION: STBC 0x006c2000 _$E358
// FUNCTION: STBC 0x006c2010 _$E357
// FUNCTION: STBC 0x006c2020 _$E363
// FUNCTION: STBC 0x006c2030 _$E362
// FUNCTION: STBC 0x006c2040 _$E367
// FUNCTION: STBC 0x006c2050 _$E366
// FUNCTION: STBC 0x006c2060 _$E372
// FUNCTION: STBC 0x006c2070 _$E371
// FUNCTION: STBC 0x006c2080 _$E376
// FUNCTION: STBC 0x006c2090 _$E375
// FUNCTION: STBC 0x006c20a0 _$E380
// FUNCTION: STBC 0x006c20b0 _$E379
// FUNCTION: STBC 0x006c20c0 _$E385
// FUNCTION: STBC 0x006c20d0 _$E384
// FUNCTION: STBC 0x006c20e0 _$E390
// FUNCTION: STBC 0x006c20f0 _$E389
// FUNCTION: STBC 0x006c2100 _$E394
// FUNCTION: STBC 0x006c2110 _$E393
// FUNCTION: STBC 0x006c2120 _$E398
// FUNCTION: STBC 0x006c2130 _$E397
// FUNCTION: STBC 0x006c2140 _$E403
// FUNCTION: STBC 0x006c2150 _$E402
// FUNCTION: STBC 0x006c2160 _$E407
// FUNCTION: STBC 0x006c2170 _$E406
// FUNCTION: STBC 0x006c2180 _$E411
// FUNCTION: STBC 0x006c2190 _$E410
// FUNCTION: STBC 0x006c21a0 _$E415
// FUNCTION: STBC 0x006c21b0 _$E414
// FUNCTION: STBC 0x006c21c0 _$E419
// FUNCTION: STBC 0x006c21d0 _$E418
// FUNCTION: STBC 0x006c21e0 _$E428
// FUNCTION: STBC 0x006c21f0 _$E427
// FUNCTION: STBC 0x006c2200 _$E433
// FUNCTION: STBC 0x006c2210 _$E432
// FUNCTION: STBC 0x006c2220 _$E437
// FUNCTION: STBC 0x006c2230 _$E436
// FUNCTION: STBC 0x006c2240 _$E442
// FUNCTION: STBC 0x006c2250 _$E441
// FUNCTION: STBC 0x006c2260 _$E447
// FUNCTION: STBC 0x006c2270 _$E446

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c1a70 _$E457
// FUNCTION: STBC 0x006c1a90 _$E456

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
