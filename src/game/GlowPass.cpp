/*
===============================================================================

	GlowPass.cpp

===============================================================================
*/

#include <iostream>
#include "GlowPass.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004e1a70 _$E68
// FUNCTION: STBC 0x004e1a80 _$E67
// FUNCTION: STBC 0x004e1a90 _$E72
// FUNCTION: STBC 0x004e1aa0 _$E71
// FUNCTION: STBC 0x004e1ab0 _$E76
// FUNCTION: STBC 0x004e1ac0 _$E75
// FUNCTION: STBC 0x004e1ad0 _$E80
// FUNCTION: STBC 0x004e1ae0 _$E79
// FUNCTION: STBC 0x004e1af0 _$E84
// FUNCTION: STBC 0x004e1b00 _$E83

// The guard of std::ctype<unsigned short>::id and its exit-time thunk (<iostream>).
// FUNCTION: STBC 0x004e19c0 _$E98
// FUNCTION: STBC 0x004e19e0 _$E97

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004e19f0 _$E32
// FUNCTION: STBC 0x004e1a00 _$E29
// FUNCTION: STBC 0x004e1a10 _$E31
// FUNCTION: STBC 0x004e1a20 _$E30
// FUNCTION: STBC 0x004e1a30 _$E38
// FUNCTION: STBC 0x004e1a40 _$E35
// FUNCTION: STBC 0x004e1a50 _$E37
// FUNCTION: STBC 0x004e1a60 _$E36

/*
================
GlowPass::CreateClone
================
*/
// FUNCTION: STBC 0x004e18e0
NiObject *GlowPass::CreateClone() {
	GlowPass *clone = new GlowPass;
	CopyMembers( clone );
	return clone;
}

/*
================
GlowPass::CopyMembers
================
*/
// FUNCTION: STBC 0x004e1970
void GlowPass::CopyMembers( GlowPass *dest ) {
	NiExtraData::CopyMembers( dest );
	dest->skipGlow = skipGlow;
	if ( !properties.IsEmpty() ) {
		NiPropertyList *node = &properties;
		do {
			dest->properties.AddHead( node->GetItem() );
			node = node->next;
		} while ( node != NULL );
	}
}

// The RTTI's dynamic initialiser, its construction, the registration of its
// destructor and the guarded destructor.
// FUNCTION: STBC 0x004e1880 _$E91
// FUNCTION: STBC 0x004e1890 _$E87
// FUNCTION: STBC 0x004e18b0 _$E90
// FUNCTION: STBC 0x004e18c0 _$E88
// DATA: STBC 0x009861b0
const NiRTTI GlowPass::rtti( "GlowPass", &NiExtraData::rtti );
