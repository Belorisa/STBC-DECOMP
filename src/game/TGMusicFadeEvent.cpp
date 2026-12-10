/*
===============================================================================

	TGMusicFadeEvent.cpp

===============================================================================
*/

#include <iostream>
#include "TGMusicFadeEvent.h"
#include "TGStream.h"

#include <string.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00715ed0 _$E32
// FUNCTION: STBC 0x00715ee0 _$E29
// FUNCTION: STBC 0x00715ef0 _$E31
// FUNCTION: STBC 0x00715f00 _$E30
// FUNCTION: STBC 0x00715f10 _$E38
// FUNCTION: STBC 0x00715f20 _$E35
// FUNCTION: STBC 0x00715f30 _$E37
// FUNCTION: STBC 0x00715f40 _$E36

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00715f50 _$E55
// FUNCTION: STBC 0x00715f70 _$E54

/*
================
TGMusicFadeEvent::Copy

Copies the event's state, and a copy of the piece's name.
================
*/
// FUNCTION: STBC 0x00715d40
bool TGMusicFadeEvent::Copy( TGEvent *event ) {
	if ( TGEvent::Copy( event ) && event->IsTypeOf( CT_MUSIC_FADE_EVENT ) ) {
		TGMusicFadeEvent *other = (TGMusicFadeEvent *)event;
		if ( musicName != NULL ) {
			delete musicName;
			musicName = NULL;
		}
		if ( other->musicName != NULL ) {
			musicName = new char[strlen( other->musicName ) + 1];
			strcpy( musicName, other->musicName );
		}
		fromVolume = other->fromVolume;
		toVolume = other->toVolume;
		fadeTime = other->fadeTime;
		startPosition = other->startPosition;
		looping = other->looping;
		return true;
	}
	return false;
}

/*
================
TGMusicFadeEvent::Serialize
================
*/
// FUNCTION: STBC 0x00715df0
bool TGMusicFadeEvent::Serialize( TGStream *stream ) {
	if ( !TGEvent::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( musicName );
	stream->WriteFloat( fromVolume );
	stream->WriteFloat( toVolume );
	stream->WriteFloat( fadeTime );
	stream->WriteFloat( startPosition );
	stream->WriteBool( looping );
	return true;
}

/*
================
TGMusicFadeEvent::UnSerialize
================
*/
// FUNCTION: STBC 0x00715e50
bool TGMusicFadeEvent::UnSerialize( TGStream *stream ) {
	if ( !TGEvent::UnSerialize( stream ) ) {
		return false;
	}
	musicName = stream->ReadAllocatedString( -1 );
	fromVolume = stream->ReadFloat();
	toVolume = stream->ReadFloat();
	fadeTime = stream->ReadFloat();
	startPosition = stream->ReadFloat();
	looping = stream->ReadBool();
	return true;
}

/*
================
TGMusicFadeEvent::WriteToNetStream

The event isn't sent over the network.
================
*/
// FUNCTION: STBC 0x00715eb0
bool TGMusicFadeEvent::WriteToNetStream( TGStream *stream ) {
	return false;
}

/*
================
TGMusicFadeEvent::ReadFromNetStream

The event isn't sent over the network.
================
*/
// FUNCTION: STBC 0x00715ec0
bool TGMusicFadeEvent::ReadFromNetStream( TGStream *stream ) {
	return false;
}
