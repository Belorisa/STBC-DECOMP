/*
===============================================================================

	TGAnimPosition.cpp

===============================================================================
*/

#include <iostream>
#include <windows.h>
#include <string.h>

#include "TGAnimPosition.h"
#include "TGAnimationManagerClass.h"
#include "TGPointerMap.h"
#include "TGStream.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x007045b0 _$E36
// FUNCTION: STBC 0x007045c0 _$E33
// FUNCTION: STBC 0x007045d0 _$E35
// FUNCTION: STBC 0x007045e0 _$E34
// FUNCTION: STBC 0x007045f0 _$E42
// FUNCTION: STBC 0x00704600 _$E39
// FUNCTION: STBC 0x00704610 _$E41
// FUNCTION: STBC 0x00704620 _$E40

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).

// FUNCTION: STBC 0x00704a20 _$E138
// FUNCTION: STBC 0x00704a40 _$E137

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00704630 _$E98
// FUNCTION: STBC 0x00704640 _$E97
// FUNCTION: STBC 0x00704650 _$E102
// FUNCTION: STBC 0x00704660 _$E101
// FUNCTION: STBC 0x00704670 _$E106
// FUNCTION: STBC 0x00704680 _$E105
// FUNCTION: STBC 0x00704690 _$E110
// FUNCTION: STBC 0x007046a0 _$E109
// FUNCTION: STBC 0x007046b0 _$E114
// FUNCTION: STBC 0x007046c0 _$E113
// FUNCTION: STBC 0x007046d0 _$E120
// FUNCTION: STBC 0x007046e0 _$E119
// FUNCTION: STBC 0x00704710 _$E129
// FUNCTION: STBC 0x00704720 _$E128

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x007046f0 _$E125
// FUNCTION: STBC 0x00704700 _$E124

/*
================
TGAnimPosition::TGAnimPosition
================
*/
// FUNCTION: STBC 0x00704730
TGAnimPosition::TGAnimPosition( TGAnimNode *node_, char *animation_ ) {
	node = node_;
	animation = NULL;
	if ( animation_ != NULL ) {
		animation = new char[strlen( animation_ ) + 1];
		strcpy( animation, animation_ );
	}
}

/*
================
TGAnimPosition::~TGAnimPosition
================
*/
// FUNCTION: STBC 0x007047f0
TGAnimPosition::~TGAnimPosition( void ) {
	if ( animation != NULL ) {
		delete [] animation;
	}
}

/*
================
TGAnimPosition::Play

An animation that is not loaded leaves the node as it is.
================
*/
// FUNCTION: STBC 0x00704870
void TGAnimPosition::Play( void ) {
	if ( g_kAnimationManager.IsLoaded( animation ) ) {
		node->UseAnimationPosition( animation );
	}
	Completed();
}

/*
================
TGAnimPosition::Serialize
================
*/
// FUNCTION: STBC 0x007048a0
bool TGAnimPosition::Serialize( TGStream *stream ) {
	if ( !TGAction::Serialize( stream ) ) {
		return false;
	}
	stream->WritePointer( (long)(TGAnimNode *)node );
	stream->WriteAllocatedString( animation );
	return true;
}

/*
================
TGAnimPosition::UnSerialize
================
*/
// FUNCTION: STBC 0x007048e0
bool TGAnimPosition::UnSerialize( TGStream *stream ) {
	if ( !TGAction::UnSerialize( stream ) ) {
		return false;
	}
	savedNode = stream->ReadPointer();
	animation = stream->ReadAllocatedString( -1 );
	return true;
}

/*
================
TGAnimPosition::FixUpPointers

Fails while the saved node has not been loaded.
================
*/
// FUNCTION: STBC 0x00704920
bool TGAnimPosition::FixUpPointers( void ) {
	if ( !TGAction::FixUpPointers() ) {
		return false;
	}
	if ( savedNode != 0 && g_kTGPointerMap.Find( savedNode ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TGAnimPosition::PostFixUp
================
*/
// FUNCTION: STBC 0x00704990
void TGAnimPosition::PostFixUp( void ) {
	TGAction::PostFixUp();
	node = (TGAnimNode *)g_kTGPointerMap.Find( savedNode );
}

/*
================
TGAnimPosition::PlaysOn
================
*/
// FUNCTION: STBC 0x00704a10
bool TGAnimPosition::PlaysOn( TGAnimNode *node_ ) {
	return node_ == node ? true : false;
}
