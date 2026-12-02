/*
===============================================================================

	TGModule.cpp

===============================================================================
*/

#include <iostream>
#include <stddef.h>

#include "TGModule.h"
#include "NiAVObject.h"
#include "NiAccumulator.h"
#include "NiDynamicEffect.h"
#include "NiExtraData.h"
#include "renderer/NiImage.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiProperty.h"
#include "NiRawImageData.h"
#include "renderer/NiRender.h"
#include "NiTimeController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0071e4e0 _$E215
// FUNCTION: STBC 0x0071e500 _$E214

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0071e590 _$E32
// FUNCTION: STBC 0x0071e5a0 _$E29
// FUNCTION: STBC 0x0071e5b0 _$E31
// FUNCTION: STBC 0x0071e5c0 _$E30
// FUNCTION: STBC 0x0071e5d0 _$E38
// FUNCTION: STBC 0x0071e5e0 _$E35
// FUNCTION: STBC 0x0071e5f0 _$E37
// FUNCTION: STBC 0x0071e600 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0071e610 _$E54
// FUNCTION: STBC 0x0071e620 _$E53
// FUNCTION: STBC 0x0071e630 _$E96
// FUNCTION: STBC 0x0071e640 _$E95
// FUNCTION: STBC 0x0071e650 _$E108
// FUNCTION: STBC 0x0071e660 _$E107
// FUNCTION: STBC 0x0071e670 _$E121
// FUNCTION: STBC 0x0071e680 _$E120
// FUNCTION: STBC 0x0071e690 _$E58
// FUNCTION: STBC 0x0071e6a0 _$E57
// FUNCTION: STBC 0x0071e6b0 _$E62
// FUNCTION: STBC 0x0071e6c0 _$E61
// FUNCTION: STBC 0x0071e6d0 _$E66
// FUNCTION: STBC 0x0071e6e0 _$E65
// FUNCTION: STBC 0x0071e6f0 _$E70
// FUNCTION: STBC 0x0071e700 _$E69
// FUNCTION: STBC 0x0071e710 _$E92
// FUNCTION: STBC 0x0071e720 _$E91
// FUNCTION: STBC 0x0071e730 _$E101
// FUNCTION: STBC 0x0071e740 _$E100
// FUNCTION: STBC 0x0071e750 _$E208
// FUNCTION: STBC 0x0071e760 _$E207

// DATA: STBC 0x0099c8a4
TGModule *TGModule::first;

// DATA: STBC 0x0099c8a8
TGModule *TGModule::last;

/*
================
TGModule::TGModule
================
*/
// FUNCTION: STBC 0x0071e2b0
TGModule::TGModule( unsigned int priority_ ) {
	next = NULL;
	prev = NULL;
	priority = priority_;
	AddModule( this );
}

/*
================
TGModule::~TGModule
================
*/
// FUNCTION: STBC 0x0071e2e0
TGModule::~TGModule( void ) {
	RemoveModule( this );
}

/*
================
TGModule::AddModule
================
*/
// FUNCTION: STBC 0x0071e2f0
void TGModule::AddModule( TGModule *module ) {
	TGModule *after = first;
	TGModule *before = last;
	if ( module == NULL || module->next != NULL || module->prev != NULL ) {
		return;
	}
	for ( ; after != NULL; after = after->next ) {
		if ( module->priority > after->priority ) {
			break;
		}
	}
	if ( after != NULL ) {
		before = after->prev;
	}
	module->next = after;
	if ( after == NULL ) {
		last = module;
	} else {
		after->prev = module;
	}
	module->prev = before;
	if ( before == NULL ) {
		first = module;
	} else {
		before->next = module;
	}
}

/*
================
TGModule::RemoveModule
================
*/
// FUNCTION: STBC 0x0071e360
void TGModule::RemoveModule( TGModule *module ) {
	TGModule *found = first;
	if ( module == NULL ) {
		return;
	}
	for ( ; found != NULL; found = found->next ) {
		if ( found == module ) {
			break;
		}
	}
	if ( found == NULL ) {
		return;
	}
	if ( found->prev != NULL ) {
		found->prev->next = found->next;
	} else {
		first = found->next;
	}
	if ( found->next != NULL ) {
		found->next->prev = found->prev;
	} else {
		last = found->prev;
	}
}

/*
================
TGModule::ForEach
================
*/
// FUNCTION: STBC 0x0071e3b0
void TGModule::ForEach( moduleFunction_t function ) {
	for ( TGModule *module = first; module != NULL; module = module->next ) {
		( module->*function )();
	}
}

/*
================
TGModule::ForEachReverse
================
*/
// FUNCTION: STBC 0x0071e3d0
void TGModule::ForEachReverse( moduleFunction_t function ) {
	for ( TGModule *module = last; module != NULL; module = module->prev ) {
		( module->*function )();
	}
}

/*
================
TGModule::CallInitialize
================
*/
// FUNCTION: STBC 0x0071e3f0
void TGModule::CallInitialize( void ) {
	ForEach( &TGModule::Initialize );
}

/*
================
TGModule::CallTerminate
================
*/
// FUNCTION: STBC 0x0071e400
void TGModule::CallTerminate( void ) {
	ForEachReverse( &TGModule::Terminate );
}

/*
================
TGModule::CallLoad
================
*/
// FUNCTION: STBC 0x0071e410
void TGModule::CallLoad( void ) {
	ForEach( &TGModule::Load );
}

/*
================
TGModule::CallUpdate
================
*/
// FUNCTION: STBC 0x0071e420
void TGModule::CallUpdate( void ) {
	ForEach( &TGModule::Update );
}

/*
================
TGModule::CallPreUnloadAndUnload
================
*/
// FUNCTION: STBC 0x0071e430
void TGModule::CallPreUnloadAndUnload( void ) {
	ForEachReverse( &TGModule::PreUnload );
	ForEachReverse( &TGModule::Unload );
}

/*
================
TGModule::ForEachWithArgument
================
*/
// FUNCTION: STBC 0x0071e450
void TGModule::ForEachWithArgument( moduleFunctionWithArgument_t function, int argument ) {
	for ( TGModule *module = first; module != NULL; module = module->next ) {
		( module->*function )( argument );
	}
}

/*
================
TGModule::ForEachReverseWithArgument
================
*/
// FUNCTION: STBC 0x0071e480
void TGModule::ForEachReverseWithArgument( moduleFunctionWithArgument_t function, int argument ) {
	for ( TGModule *module = last; module != NULL; module = module->prev ) {
		( module->*function )( argument );
	}
}

/*
================
TGModule::CallReleaseRenderer
================
*/
// FUNCTION: STBC 0x0071e4b0
void TGModule::CallReleaseRenderer( void ) {
	ForEachReverse( &TGModule::ReleaseRenderer );
}

/*
================
TGModule::CallAttachRenderer
================
*/
// FUNCTION: STBC 0x0071e4c0
void TGModule::CallAttachRenderer( int argument ) {
	ForEachReverseWithArgument( &TGModule::AttachRenderer, argument );
}
