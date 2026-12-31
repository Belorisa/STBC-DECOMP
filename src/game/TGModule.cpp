/*
===============================================================================

	TGModule.cpp

===============================================================================
*/

#include <iostream>
#include <stddef.h>

#include "TGModule.h"
#include "NiAccumulator.h"
#include "renderer/NiImage.h"
#include "NiAVObject.h"
#include "NiDynamicEffect.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiProperty.h"
#include "NiRawImageData.h"
#include "renderer/NiRender.h"
#include "NiTimeController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0071e4e0 _$E165
// FUNCTION: STBC 0x0071e500 _$E164

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0071e590 _$E36
// FUNCTION: STBC 0x0071e5a0 _$E33
// FUNCTION: STBC 0x0071e5b0 _$E35
// FUNCTION: STBC 0x0071e5c0 _$E34
// FUNCTION: STBC 0x0071e5d0 _$E42
// FUNCTION: STBC 0x0071e5e0 _$E39
// FUNCTION: STBC 0x0071e5f0 _$E41
// FUNCTION: STBC 0x0071e600 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0071e610 _$E77
// FUNCTION: STBC 0x0071e620 _$E76
// FUNCTION: STBC 0x0071e630 _$E81
// FUNCTION: STBC 0x0071e640 _$E80
// FUNCTION: STBC 0x0071e650 _$E88
// FUNCTION: STBC 0x0071e660 _$E87
// FUNCTION: STBC 0x0071e670 _$E102
// FUNCTION: STBC 0x0071e680 _$E101
// FUNCTION: STBC 0x0071e690 _$E122
// FUNCTION: STBC 0x0071e6a0 _$E121
// FUNCTION: STBC 0x0071e6b0 _$E126
// FUNCTION: STBC 0x0071e6c0 _$E125
// FUNCTION: STBC 0x0071e6d0 _$E130
// FUNCTION: STBC 0x0071e6e0 _$E129
// FUNCTION: STBC 0x0071e6f0 _$E134
// FUNCTION: STBC 0x0071e700 _$E133
// FUNCTION: STBC 0x0071e710 _$E140
// FUNCTION: STBC 0x0071e720 _$E139
// FUNCTION: STBC 0x0071e730 _$E145
// FUNCTION: STBC 0x0071e740 _$E144
// FUNCTION: STBC 0x0071e750 _$E158
// FUNCTION: STBC 0x0071e760 _$E157

// DATA: STBC 0x0099c8a4
TGModule *TGModule::first;

// DATA: STBC 0x0099c8a8
TGModule *TGModule::last;

/*
================
TGModule::TGModule

Links the new module in by its priority.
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

Links the module in before the first one of a lower priority; a module
already linked is left alone.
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

Unlinks the module, if it is in the list.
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

Calls the slot on every module, from the highest priority down.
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

Calls the slot on every module, from the lowest priority up.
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

At startup, highest priority first.
================
*/
// FUNCTION: STBC 0x0071e3f0
void TGModule::CallInitialize( void ) {
	ForEach( &TGModule::Initialize );
}

/*
================
TGModule::CallTerminate

At the shutdown, lowest priority first.
================
*/
// FUNCTION: STBC 0x0071e400
void TGModule::CallTerminate( void ) {
	ForEachReverse( &TGModule::Terminate );
}

/*
================
TGModule::CallLoad

At each game load, highest priority first.
================
*/
// FUNCTION: STBC 0x0071e410
void TGModule::CallLoad( void ) {
	ForEach( &TGModule::Load );
}

/*
================
TGModule::CallUpdate

Each frame, highest priority first.
================
*/
// FUNCTION: STBC 0x0071e420
void TGModule::CallUpdate( void ) {
	ForEach( &TGModule::Update );
}

/*
================
TGModule::CallPreUnloadAndUnload

At each game unload: every module's PreUnload, then every Unload,
lowest priority first.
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

ForEach for the slots that take an argument.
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

ForEachReverse for the slots that take an argument.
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

Before the display mode changes, lowest priority first.
================
*/
// FUNCTION: STBC 0x0071e4b0
void TGModule::CallReleaseRenderer( void ) {
	ForEachReverse( &TGModule::ReleaseRenderer );
}

/*
================
TGModule::CallAttachRenderer

After the display mode changed, with the new renderer, lowest priority
first.
================
*/
// FUNCTION: STBC 0x0071e4c0
void TGModule::CallAttachRenderer( int argument ) {
	ForEachReverseWithArgument( &TGModule::AttachRenderer, argument );
}
