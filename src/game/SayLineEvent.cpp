/*
===============================================================================

	SayLineEvent.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "SayLineEvent.h"
#include "CharacterClass.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00675bb0 _$E563
// FUNCTION: STBC 0x00675bd0 _$E562

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00675870 _$E87
// FUNCTION: STBC 0x00675880 _$E86
// FUNCTION: STBC 0x00675890 _$E91
// FUNCTION: STBC 0x006758a0 _$E90
// FUNCTION: STBC 0x006758b0 _$E111
// FUNCTION: STBC 0x006758c0 _$E110
// FUNCTION: STBC 0x006758d0 _$E115
// FUNCTION: STBC 0x006758e0 _$E114
// FUNCTION: STBC 0x006758f0 _$E119
// FUNCTION: STBC 0x00675900 _$E118
// FUNCTION: STBC 0x00675910 _$E123
// FUNCTION: STBC 0x00675920 _$E122
// FUNCTION: STBC 0x00675930 _$E129
// FUNCTION: STBC 0x00675940 _$E128
// FUNCTION: STBC 0x00675950 _$E140
// FUNCTION: STBC 0x00675960 _$E139
// FUNCTION: STBC 0x00675970 _$E154
// FUNCTION: STBC 0x00675980 _$E153
// FUNCTION: STBC 0x00675990 _$E159
// FUNCTION: STBC 0x006759a0 _$E158
// FUNCTION: STBC 0x006759b0 _$E168
// FUNCTION: STBC 0x006759c0 _$E167
// FUNCTION: STBC 0x006759d0 _$E172
// FUNCTION: STBC 0x006759e0 _$E171
// FUNCTION: STBC 0x006759f0 _$E179
// FUNCTION: STBC 0x00675a00 _$E178
// FUNCTION: STBC 0x00675a10 _$E186
// FUNCTION: STBC 0x00675a20 _$E185
// FUNCTION: STBC 0x00675a30 _$E196
// FUNCTION: STBC 0x00675a40 _$E195
// FUNCTION: STBC 0x00675a50 _$E200
// FUNCTION: STBC 0x00675a60 _$E199
// FUNCTION: STBC 0x00675a70 _$E205
// FUNCTION: STBC 0x00675a80 _$E204
// FUNCTION: STBC 0x00675a90 _$E210
// FUNCTION: STBC 0x00675aa0 _$E209
// FUNCTION: STBC 0x00675ab0 _$E219
// FUNCTION: STBC 0x00675ac0 _$E218
// FUNCTION: STBC 0x00675ad0 _$E223
// FUNCTION: STBC 0x00675ae0 _$E222
// FUNCTION: STBC 0x00675af0 _$E230
// FUNCTION: STBC 0x00675b00 _$E229
// FUNCTION: STBC 0x00675b10 _$E234
// FUNCTION: STBC 0x00675b20 _$E233
// FUNCTION: STBC 0x00675b30 _$E240
// FUNCTION: STBC 0x00675b40 _$E239
// FUNCTION: STBC 0x00675b50 _$E244
// FUNCTION: STBC 0x00675b60 _$E243
// FUNCTION: STBC 0x00675b70 _$E248
// FUNCTION: STBC 0x00675b80 _$E247
// FUNCTION: STBC 0x00675b90 _$E252
// FUNCTION: STBC 0x00675ba0 _$E251
// FUNCTION: STBC 0x00675be0 _$E256
// FUNCTION: STBC 0x00675bf0 _$E255
// FUNCTION: STBC 0x00675c00 _$E260
// FUNCTION: STBC 0x00675c10 _$E259
// FUNCTION: STBC 0x00675c20 _$E264
// FUNCTION: STBC 0x00675c30 _$E263
// FUNCTION: STBC 0x00675c40 _$E268
// FUNCTION: STBC 0x00675c50 _$E267
// FUNCTION: STBC 0x00675c60 _$E272
// FUNCTION: STBC 0x00675c70 _$E271
// FUNCTION: STBC 0x00675c80 _$E276
// FUNCTION: STBC 0x00675c90 _$E275
// FUNCTION: STBC 0x00675ca0 _$E281
// FUNCTION: STBC 0x00675cb0 _$E280
// FUNCTION: STBC 0x00675cc0 _$E286
// FUNCTION: STBC 0x00675cd0 _$E285
// FUNCTION: STBC 0x00675ce0 _$E290
// FUNCTION: STBC 0x00675cf0 _$E289
// FUNCTION: STBC 0x00675d00 _$E295
// FUNCTION: STBC 0x00675d10 _$E294
// FUNCTION: STBC 0x00675d20 _$E299
// FUNCTION: STBC 0x00675d30 _$E298
// FUNCTION: STBC 0x00675d40 _$E303
// FUNCTION: STBC 0x00675d50 _$E302
// FUNCTION: STBC 0x00675d60 _$E307
// FUNCTION: STBC 0x00675d70 _$E306
// FUNCTION: STBC 0x00675d80 _$E311
// FUNCTION: STBC 0x00675d90 _$E310
// FUNCTION: STBC 0x00675da0 _$E316
// FUNCTION: STBC 0x00675db0 _$E315
// FUNCTION: STBC 0x00675dc0 _$E320
// FUNCTION: STBC 0x00675dd0 _$E319
// FUNCTION: STBC 0x00675de0 _$E324
// FUNCTION: STBC 0x00675df0 _$E323
// FUNCTION: STBC 0x00675e00 _$E328
// FUNCTION: STBC 0x00675e10 _$E327
// FUNCTION: STBC 0x00675e20 _$E334
// FUNCTION: STBC 0x00675e30 _$E333
// FUNCTION: STBC 0x00675e40 _$E339
// FUNCTION: STBC 0x00675e50 _$E338
// FUNCTION: STBC 0x00675e60 _$E344
// FUNCTION: STBC 0x00675e70 _$E343
// FUNCTION: STBC 0x00675e80 _$E348
// FUNCTION: STBC 0x00675e90 _$E347
// FUNCTION: STBC 0x00675ea0 _$E353
// FUNCTION: STBC 0x00675eb0 _$E352
// FUNCTION: STBC 0x00675ec0 _$E357
// FUNCTION: STBC 0x00675ed0 _$E356
// FUNCTION: STBC 0x00675ee0 _$E361
// FUNCTION: STBC 0x00675ef0 _$E360
// FUNCTION: STBC 0x00675f00 _$E366
// FUNCTION: STBC 0x00675f10 _$E365
// FUNCTION: STBC 0x00675f20 _$E370
// FUNCTION: STBC 0x00675f30 _$E369
// FUNCTION: STBC 0x00675f40 _$E375
// FUNCTION: STBC 0x00675f50 _$E374
// FUNCTION: STBC 0x00675f60 _$E379
// FUNCTION: STBC 0x00675f70 _$E378
// FUNCTION: STBC 0x00675f80 _$E383
// FUNCTION: STBC 0x00675f90 _$E382
// FUNCTION: STBC 0x00675fa0 _$E388
// FUNCTION: STBC 0x00675fb0 _$E387
// FUNCTION: STBC 0x00675fc0 _$E393
// FUNCTION: STBC 0x00675fd0 _$E392
// FUNCTION: STBC 0x00675fe0 _$E397
// FUNCTION: STBC 0x00675ff0 _$E396
// FUNCTION: STBC 0x00676000 _$E401
// FUNCTION: STBC 0x00676010 _$E400
// FUNCTION: STBC 0x00676020 _$E406
// FUNCTION: STBC 0x00676030 _$E405
// FUNCTION: STBC 0x00676040 _$E410
// FUNCTION: STBC 0x00676050 _$E409
// FUNCTION: STBC 0x00676060 _$E414
// FUNCTION: STBC 0x00676070 _$E413
// FUNCTION: STBC 0x00676080 _$E418
// FUNCTION: STBC 0x00676090 _$E417
// FUNCTION: STBC 0x006760a0 _$E422
// FUNCTION: STBC 0x006760b0 _$E421
// FUNCTION: STBC 0x006760c0 _$E431
// FUNCTION: STBC 0x006760d0 _$E430
// FUNCTION: STBC 0x006760e0 _$E436
// FUNCTION: STBC 0x006760f0 _$E435
// FUNCTION: STBC 0x00676100 _$E440
// FUNCTION: STBC 0x00676110 _$E439
// FUNCTION: STBC 0x00676120 _$E445
// FUNCTION: STBC 0x00676130 _$E444
// FUNCTION: STBC 0x00676140 _$E450
// FUNCTION: STBC 0x00676150 _$E449
// FUNCTION: STBC 0x00676160 _$E520
// FUNCTION: STBC 0x00676170 _$E519
// FUNCTION: STBC 0x00676180 _$E525
// FUNCTION: STBC 0x00676190 _$E524
// FUNCTION: STBC 0x006761a0 _$E529
// FUNCTION: STBC 0x006761b0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006757f0 _$E36
// FUNCTION: STBC 0x00675800 _$E33
// FUNCTION: STBC 0x00675810 _$E35
// FUNCTION: STBC 0x00675820 _$E34
// FUNCTION: STBC 0x00675830 _$E42
// FUNCTION: STBC 0x00675840 _$E39
// FUNCTION: STBC 0x00675850 _$E41
// FUNCTION: STBC 0x00675860 _$E40

// The guard of std::ctype<unsigned short>::id and its exit-time thunk (<iostream>).

/*
================
SayLineEvent::SayLineEvent
================
*/
// FUNCTION: STBC 0x00675550 ??0SayLineEvent@@QAE@J@Z
SayLineEvent::SayLineEvent( long id ) : TGEvent( id ) {
	unknown2C = 0;
	line = NULL;
}

/*
================
SayLineEvent::SayLineEvent
================
*/
// FUNCTION: STBC 0x00675620 ??0SayLineEvent@@QAE@XZ
SayLineEvent::SayLineEvent( void ) : TGEvent( 0 ) {
	unknown2C = 0;
	line = NULL;
}

/*
================
SayLineEvent::~SayLineEvent
================
*/
// FUNCTION: STBC 0x00675640
SayLineEvent::~SayLineEvent( void ) {
	if ( line != NULL ) {
		delete [] line;
		line = NULL;
	}
}

/*
================
SayLineEvent::Copy

Copies the line and the flag at 0x2C from the other event.
================
*/
// FUNCTION: STBC 0x00675670
bool SayLineEvent::Copy( TGEvent *event ) {
	TGEvent::Copy( event );
	unknown2C = ( (SayLineEvent *)event )->unknown2C;
	SetLine( ( (SayLineEvent *)event )->line );
	return true;
}

/*
================
SayLineEvent::SetLine

Keeps a copy of the line's name.
================
*/
// FUNCTION: STBC 0x006756a0
void SayLineEvent::SetLine( char *line_ ) {
	if ( line != NULL ) {
		delete [] line;
		line = NULL;
	}
	if ( line_ != NULL ) {
		line = new char[strlen( line_ ) + 1];
		strcpy( line, line_ );
	}
}

/*
================
SayLineEvent::Serialize

The length and the bytes of the line's name, then the flag.
================
*/
// FUNCTION: STBC 0x00675710
bool SayLineEvent::Serialize( TGStream *stream ) {
	if ( !TGEvent::Serialize( stream ) ) {
		return false;
	}

	if ( line != NULL ) {
		stream->WriteLong( strlen( line ) );
		stream->Write( line, strlen( line ) + 1 );
	} else {
		stream->WriteLong( 0 );
	}
	stream->WriteChar( unknown2C );
	return true;
}

/*
================
SayLineEvent::UnSerialize

Reads what Serialize wrote.
================
*/
// FUNCTION: STBC 0x00675790
bool SayLineEvent::UnSerialize( TGStream *stream ) {
	if ( !TGEvent::UnSerialize( stream ) ) {
		return false;
	}

	line = NULL;
	unknown2C = 0;
	int length = stream->ReadLong();
	if ( length != 0 ) {
		line = new char[length + 1];
		stream->Read( line, length + 1 );
	}
	if ( stream->ReadChar() ) {
		unknown2C = 1;
	}
	return true;
}
