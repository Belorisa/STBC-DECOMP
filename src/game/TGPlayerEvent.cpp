/*
===============================================================================

	TGPlayerEvent.cpp

===============================================================================
*/

#include <iostream>
#include "TGPlayerEvent.h"
#include "TGStream.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bb8e0 _$E55
// FUNCTION: STBC 0x006bb900 _$E54

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bb910 _$E32
// FUNCTION: STBC 0x006bb920 _$E29
// FUNCTION: STBC 0x006bb930 _$E31
// FUNCTION: STBC 0x006bb940 _$E30
// FUNCTION: STBC 0x006bb950 _$E38
// FUNCTION: STBC 0x006bb960 _$E35
// FUNCTION: STBC 0x006bb970 _$E37
// FUNCTION: STBC 0x006bb980 _$E36

/*
================
TGPlayerEvent::TGPlayerEvent
================
*/
// FUNCTION: STBC 0x006bb840 ??0TGPlayerEvent@@QAE@XZ
TGPlayerEvent::TGPlayerEvent( void ) {
	playerID = 0;
}

/*
================
TGPlayerEvent::~TGPlayerEvent
================
*/
// FUNCTION: STBC 0x006bb860 ??1TGPlayerEvent@@UAE@XZ
TGPlayerEvent::~TGPlayerEvent( void ) {
}

/*
================
TGPlayerEvent::Copy
================
*/
// FUNCTION: STBC 0x006bb870
bool TGPlayerEvent::Copy( TGEvent *event ) {
	bool copied = TGEvent::Copy( event );
	if ( copied == true ) {
		playerID = ( (TGPlayerEvent *)event )->playerID;
	}
	return copied;
}

/*
================
TGPlayerEvent::WriteToNetStream

The ID goes as one byte.
================
*/
// FUNCTION: STBC 0x006bb890
bool TGPlayerEvent::WriteToNetStream( TGStream *stream ) {
	TGEvent::WriteToNetStream( stream );
	stream->WriteChar( (char)playerID );
	return true;
}

/*
================
TGPlayerEvent::ReadFromNetStream
================
*/
// FUNCTION: STBC 0x006bb8b0
bool TGPlayerEvent::ReadFromNetStream( TGStream *stream ) {
	TGEvent::ReadFromNetStream( stream );
	playerID = stream->ReadChar();
	return true;
}
