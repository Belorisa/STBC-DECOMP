/*
===============================================================================

	SayLineEvent.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "SayLineEvent.h"
#include "CharacterClass.h"
#include "TGStream.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00675bb0 _$E467
// FUNCTION: STBC 0x00675bd0 _$E466

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00675870 _$E68
// FUNCTION: STBC 0x00675880 _$E67
// FUNCTION: STBC 0x00675890 _$E72
// FUNCTION: STBC 0x006758a0 _$E71
// FUNCTION: STBC 0x006758b0 _$E76
// FUNCTION: STBC 0x006758c0 _$E75
// FUNCTION: STBC 0x006758d0 _$E80
// FUNCTION: STBC 0x006758e0 _$E79
// FUNCTION: STBC 0x006758f0 _$E84
// FUNCTION: STBC 0x00675900 _$E83
// FUNCTION: STBC 0x00675910 _$E88
// FUNCTION: STBC 0x00675920 _$E87
// FUNCTION: STBC 0x00675930 _$E110
// FUNCTION: STBC 0x00675940 _$E109
// FUNCTION: STBC 0x00675950 _$E117
// FUNCTION: STBC 0x00675960 _$E116
// FUNCTION: STBC 0x00675970 _$E130
// FUNCTION: STBC 0x00675980 _$E129
// FUNCTION: STBC 0x00675990 _$E135
// FUNCTION: STBC 0x006759a0 _$E134
// FUNCTION: STBC 0x006759b0 _$E142
// FUNCTION: STBC 0x006759c0 _$E141
// FUNCTION: STBC 0x006759d0 _$E146
// FUNCTION: STBC 0x006759e0 _$E145
// FUNCTION: STBC 0x006759f0 _$E150
// FUNCTION: STBC 0x00675a00 _$E149
// FUNCTION: STBC 0x00675a10 _$E157
// FUNCTION: STBC 0x00675a20 _$E156
// FUNCTION: STBC 0x00675a30 _$E167
// FUNCTION: STBC 0x00675a40 _$E166
// FUNCTION: STBC 0x00675a50 _$E171
// FUNCTION: STBC 0x00675a60 _$E170
// FUNCTION: STBC 0x00675a70 _$E176
// FUNCTION: STBC 0x00675a80 _$E175
// FUNCTION: STBC 0x00675a90 _$E188
// FUNCTION: STBC 0x00675aa0 _$E187
// FUNCTION: STBC 0x00675ab0 _$E192
// FUNCTION: STBC 0x00675ac0 _$E191
// FUNCTION: STBC 0x00675ad0 _$E196
// FUNCTION: STBC 0x00675ae0 _$E195
// FUNCTION: STBC 0x00675af0 _$E203
// FUNCTION: STBC 0x00675b00 _$E202
// FUNCTION: STBC 0x00675b10 _$E207
// FUNCTION: STBC 0x00675b20 _$E206
// FUNCTION: STBC 0x00675b30 _$E213
// FUNCTION: STBC 0x00675b40 _$E212
// FUNCTION: STBC 0x00675b50 _$E217
// FUNCTION: STBC 0x00675b60 _$E216
// FUNCTION: STBC 0x00675b70 _$E221
// FUNCTION: STBC 0x00675b80 _$E220
// FUNCTION: STBC 0x00675b90 _$E225
// FUNCTION: STBC 0x00675ba0 _$E224
// FUNCTION: STBC 0x00675be0 _$E229
// FUNCTION: STBC 0x00675bf0 _$E228
// FUNCTION: STBC 0x00675c00 _$E233
// FUNCTION: STBC 0x00675c10 _$E232
// FUNCTION: STBC 0x00675c20 _$E237
// FUNCTION: STBC 0x00675c30 _$E236
// FUNCTION: STBC 0x00675c40 _$E241
// FUNCTION: STBC 0x00675c50 _$E240
// FUNCTION: STBC 0x00675c60 _$E245
// FUNCTION: STBC 0x00675c70 _$E244
// FUNCTION: STBC 0x00675c80 _$E249
// FUNCTION: STBC 0x00675c90 _$E248
// FUNCTION: STBC 0x00675ca0 _$E253
// FUNCTION: STBC 0x00675cb0 _$E252
// FUNCTION: STBC 0x00675cc0 _$E258
// FUNCTION: STBC 0x00675cd0 _$E257
// FUNCTION: STBC 0x00675ce0 _$E262
// FUNCTION: STBC 0x00675cf0 _$E261
// FUNCTION: STBC 0x00675d00 _$E267
// FUNCTION: STBC 0x00675d10 _$E266
// FUNCTION: STBC 0x00675d20 _$E271
// FUNCTION: STBC 0x00675d30 _$E270
// FUNCTION: STBC 0x00675d40 _$E275
// FUNCTION: STBC 0x00675d50 _$E274
// FUNCTION: STBC 0x00675d60 _$E279
// FUNCTION: STBC 0x00675d70 _$E278
// FUNCTION: STBC 0x00675d80 _$E283
// FUNCTION: STBC 0x00675d90 _$E282
// FUNCTION: STBC 0x00675da0 _$E288
// FUNCTION: STBC 0x00675db0 _$E287
// FUNCTION: STBC 0x00675dc0 _$E292
// FUNCTION: STBC 0x00675dd0 _$E291
// FUNCTION: STBC 0x00675de0 _$E296
// FUNCTION: STBC 0x00675df0 _$E295
// FUNCTION: STBC 0x00675e00 _$E300
// FUNCTION: STBC 0x00675e10 _$E299
// FUNCTION: STBC 0x00675e20 _$E306
// FUNCTION: STBC 0x00675e30 _$E305
// FUNCTION: STBC 0x00675e40 _$E311
// FUNCTION: STBC 0x00675e50 _$E310
// FUNCTION: STBC 0x00675e60 _$E316
// FUNCTION: STBC 0x00675e70 _$E315
// FUNCTION: STBC 0x00675e80 _$E320
// FUNCTION: STBC 0x00675e90 _$E319
// FUNCTION: STBC 0x00675ea0 _$E325
// FUNCTION: STBC 0x00675eb0 _$E324
// FUNCTION: STBC 0x00675ec0 _$E329
// FUNCTION: STBC 0x00675ed0 _$E328
// FUNCTION: STBC 0x00675ee0 _$E333
// FUNCTION: STBC 0x00675ef0 _$E332
// FUNCTION: STBC 0x00675f00 _$E338
// FUNCTION: STBC 0x00675f10 _$E337
// FUNCTION: STBC 0x00675f20 _$E342
// FUNCTION: STBC 0x00675f30 _$E341
// FUNCTION: STBC 0x00675f40 _$E347
// FUNCTION: STBC 0x00675f50 _$E346
// FUNCTION: STBC 0x00675f60 _$E351
// FUNCTION: STBC 0x00675f70 _$E350
// FUNCTION: STBC 0x00675f80 _$E355
// FUNCTION: STBC 0x00675f90 _$E354
// FUNCTION: STBC 0x00675fa0 _$E360
// FUNCTION: STBC 0x00675fb0 _$E359
// FUNCTION: STBC 0x00675fc0 _$E365
// FUNCTION: STBC 0x00675fd0 _$E364
// FUNCTION: STBC 0x00675fe0 _$E369
// FUNCTION: STBC 0x00675ff0 _$E368
// FUNCTION: STBC 0x00676000 _$E373
// FUNCTION: STBC 0x00676010 _$E372
// FUNCTION: STBC 0x00676020 _$E377
// FUNCTION: STBC 0x00676030 _$E376
// FUNCTION: STBC 0x00676040 _$E381
// FUNCTION: STBC 0x00676050 _$E380
// FUNCTION: STBC 0x00676060 _$E385
// FUNCTION: STBC 0x00676070 _$E384
// FUNCTION: STBC 0x00676080 _$E389
// FUNCTION: STBC 0x00676090 _$E388
// FUNCTION: STBC 0x006760a0 _$E393
// FUNCTION: STBC 0x006760b0 _$E392
// FUNCTION: STBC 0x006760c0 _$E397
// FUNCTION: STBC 0x006760d0 _$E396
// FUNCTION: STBC 0x006760e0 _$E402
// FUNCTION: STBC 0x006760f0 _$E401
// FUNCTION: STBC 0x00676100 _$E406
// FUNCTION: STBC 0x00676110 _$E405
// FUNCTION: STBC 0x00676120 _$E411
// FUNCTION: STBC 0x00676130 _$E410
// FUNCTION: STBC 0x00676140 _$E416
// FUNCTION: STBC 0x00676150 _$E415
// FUNCTION: STBC 0x00676160 _$E420
// FUNCTION: STBC 0x00676170 _$E419
// FUNCTION: STBC 0x00676180 _$E425
// FUNCTION: STBC 0x00676190 _$E424
// FUNCTION: STBC 0x006761a0 _$E429
// FUNCTION: STBC 0x006761b0 _$E428

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006757f0 _$E32
// FUNCTION: STBC 0x00675800 _$E29
// FUNCTION: STBC 0x00675810 _$E31
// FUNCTION: STBC 0x00675820 _$E30
// FUNCTION: STBC 0x00675830 _$E38
// FUNCTION: STBC 0x00675840 _$E35
// FUNCTION: STBC 0x00675850 _$E37
// FUNCTION: STBC 0x00675860 _$E36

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
SayLineEvent::GetObjType
================
*/
// FUNCTION: STBC 0x00675580
int SayLineEvent::GetObjType( void ) {
	return CT_SAY_LINE_EVENT;
}

/*
================
SayLineEvent::IsTypeOf
================
*/
// FUNCTION: STBC 0x00675590
bool SayLineEvent::IsTypeOf( int type ) {
	if ( type == CT_SAY_LINE_EVENT ) {
		return true;
	}
	return TGEvent::IsTypeOf( type );
}

/*
================
SayLineEvent::GetClassName
================
*/
// FUNCTION: STBC 0x006755c0
char *SayLineEvent::GetClassName( void ) {
	return "SayLineEvent";
}

/*
================
SayLineEvent::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x006755d0
char *SayLineEvent::GetSwigTypeName( void ) {
	return "_p_SayLineEvent";
}

/*
================
SayLineEvent::GetPythonClassName
================
*/
// FUNCTION: STBC 0x006755e0
char *SayLineEvent::GetPythonClassName( void ) {
	return "SayLineEventPtr";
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
