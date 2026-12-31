/*
===============================================================================

	TGNodeAnimation.cpp

===============================================================================
*/

#include <iostream>
#include <new>
#include <string.h>

#include "TGNodeAnimation.h"

// The locale-id pair and the standard streams' initialisers and exit-time
// destructors (<iostream>): retail lays them out after the unit's code.
// FUNCTION: STBC 0x006ccce0 _$E131
// FUNCTION: STBC 0x006ccd00 _$E130
// FUNCTION: STBC 0x006ccd10 _$E36
// FUNCTION: STBC 0x006ccd20 _$E33
// FUNCTION: STBC 0x006ccd30 _$E35
// FUNCTION: STBC 0x006ccd40 _$E34
// FUNCTION: STBC 0x006ccd50 _$E42
// FUNCTION: STBC 0x006ccd60 _$E39
// FUNCTION: STBC 0x006ccd70 _$E41
// FUNCTION: STBC 0x006ccd80 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ccd90 _$E82
// FUNCTION: STBC 0x006ccda0 _$E81
// FUNCTION: STBC 0x006ccdb0 _$E93
// FUNCTION: STBC 0x006ccdc0 _$E92
// FUNCTION: STBC 0x006ccdd0 _$E107
// FUNCTION: STBC 0x006ccde0 _$E106
// FUNCTION: STBC 0x006ccdf0 _$E116
// FUNCTION: STBC 0x006cce00 _$E115
// FUNCTION: STBC 0x006cce10 _$E120
// FUNCTION: STBC 0x006cce20 _$E119
// FUNCTION: STBC 0x006cce30 _$E124
// FUNCTION: STBC 0x006cce40 _$E123

/*
================
TGNodeAnimation::TGNodeAnimation

No name and no keys; the identity transform.
================
*/
// FUNCTION: STBC 0x006cca00 ??0TGNodeAnimation@@QAE@XZ
TGNodeAnimation::TGNodeAnimation( void ) {
	name = NULL;
	keyframeData = NULL;	// BUG: redundant: the members start NULL
	visData = NULL;			// BUG: redundant: the members start NULL
	scale = 1.0f;
	rotate = NiMatrix3::IDENTITY;
	translate = NiPoint3::ZERO;
	appCulled = true;
}

/*
================
TGNodeAnimation::TGNodeAnimation

Copies the name and shares the keyframe keys; the visibility keys and the
transform are not copied. Nothing calls it.
================
*/
// FUNCTION: STBC 0x006ccac0 ??0TGNodeAnimation@@QAE@ABV0@@Z
TGNodeAnimation::TGNodeAnimation( const TGNodeAnimation &other ) {
	if ( name != NULL ) {	// BUG: name is not set yet
		delete name;
		name = NULL;
	}
	keyframeData = other.keyframeData;
	if ( other.name != NULL ) {
		name = new char[strlen( other.name ) + 1];
		strcpy( name, other.name );
	}
}

/*
================
TGNodeAnimation::~TGNodeAnimation
================
*/
// FUNCTION: STBC 0x006ccba0 ??1TGNodeAnimation@@QAE@XZ
TGNodeAnimation::~TGNodeAnimation( void ) {
	if ( name != NULL ) {
		delete name;
	}
	keyframeData = NULL;
}

/*
================
TGNodeAnimation::SetName
================
*/
// FUNCTION: STBC 0x006ccc60 ?SetName@TGNodeAnimation@@QAEXPBD@Z
void TGNodeAnimation::SetName( const char *name_ ) {
	if ( name != NULL ) {
		delete name;
		name = NULL;
	}
	if ( name_ != NULL ) {
		name = new char[strlen( name_ ) + 1];
		strcpy( name, name_ );
	}
}
