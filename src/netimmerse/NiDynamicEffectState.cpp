// NiDynamicEffectState.cpp -- the lights and texture effects in effect at a geometry object
//
// Gamebryo 1.2.2's file name. Retail keeps it in a unit of its own after
// NiPropertyState's (0x820E20-0x821440): cachedState's initialiser, the
// functions, the locale pair, the <iostream> quads and the registrations.

#include "NiRTLib.h"
#include "NiDynamicEffect.h"
#include "NiDynamicEffectState.h"
#include "NiTextureEffect.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00821390 _$E72
// FUNCTION: STBC 0x008213a0 _$E76
// FUNCTION: STBC 0x008213b0 _$E80
// FUNCTION: STBC 0x008213c0 _$E84
// FUNCTION: STBC 0x008213d0 _$E88
// FUNCTION: STBC 0x008213e0 _$E94
// FUNCTION: STBC 0x008213f0 _$E99
// FUNCTION: STBC 0x00821400 _$E108
// FUNCTION: STBC 0x00821410 _$E122
// FUNCTION: STBC 0x00821420 _$E127
// FUNCTION: STBC 0x00821430 _$E131

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00821310 _$E149
// FUNCTION: STBC 0x00821330 _$E17
// FUNCTION: STBC 0x00821350 _$E15
// FUNCTION: STBC 0x00821360 _$E23
// FUNCTION: STBC 0x00821380 _$E21

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x00820e00 _$E137

// cachedState's exit-time release
// FUNCTION: STBC 0x00820e20 _$E134
// DATA: STBC 0x9A2C98
NiPointer<NiDynamicEffectState> NiDynamicEffectState::cachedState;

// the only dword among the unit's statics that no code of retail's names
// DATA: STBC 0x9A2CA8 ?objects@NiDynamicEffectState@@2IA
unsigned int NiDynamicEffectState::objects;

// A second exit-time release of the cached state: a file-scope object with
// only a destructor (retail registers it at 0x820E60, unguarded, and its exit
// 0x820E70 releases the state and clears the pointer). The class and the
// object are invented names (invented).
class NiDynamicEffectStateShutdown {
public:
	~NiDynamicEffectStateShutdown() { NiDynamicEffectState::cachedState = 0; }
};

// FUNCTION: STBC 0x00820e60 _$E142
// FUNCTION: STBC 0x00820e70 _$E140
static NiDynamicEffectStateShutdown effectStateShutdown;

/*
================
NiDynamicEffectState::~NiDynamicEffectState
================
*/
// FUNCTION: STBC 0x820EA0
NiDynamicEffectState::~NiDynamicEffectState() {
	ListDelete( lights );
	ListDelete( projectedLights );
	ListDelete( projectedShadows );
}

/*
================
NiDynamicEffectState::Copy
================
*/
// FUNCTION: STBC 0x820F00
NiDynamicEffectState *NiDynamicEffectState::Copy() const {
	NiDynamicEffectState *state = new NiDynamicEffectState;
	ListCopy( lights, state->lights );
	ListCopy( projectedLights, state->projectedLights );
	ListCopy( projectedShadows, state->projectedShadows );
	state->environmentMap = environmentMap;
	state->fogMap = fogMap;
	return state;
}

/*
================
NiDynamicEffectState::AddEffect

Files a light in the light list, and a texture effect in the list or
slot of its texture type.
================
*/
// FUNCTION: STBC 0x821020
void NiDynamicEffectState::AddEffect( NiDynamicEffect *effect ) {
	if ( !effect ) {
		return;
	}

	if ( effect->GetEffectType() <= NiDynamicEffect::SPOT_LIGHT ) {
		ListInsertSorted( lights, effect );
		return;
	}
	NiTextureEffect::TextureType type = static_cast<NiTextureEffect *>( effect )->GetTextureType();
	switch ( type ) {
		case NiTextureEffect::PROJECTED_LIGHT:
			ListInsertSorted( projectedLights, effect );
			break;
		case NiTextureEffect::PROJECTED_SHADOW:
			ListInsertSorted( projectedShadows, effect );
			break;
		case NiTextureEffect::ENVIRONMENT_MAP:
			environmentMap = static_cast<NiTextureEffect *>( effect );
			break;
		case NiTextureEffect::FOG_MAP:
			fogMap = static_cast<NiTextureEffect *>( effect );
			break;
	}
}

/*
================
NiDynamicEffectState::RemoveEffect

Takes the effect out of the list or slot AddEffect filed it in.
================
*/
// FUNCTION: STBC 0x8210B0
void NiDynamicEffectState::RemoveEffect( NiDynamicEffect *effect ) {
	if ( !effect ) {
		return;
	}

	if ( effect->GetEffectType() <= NiDynamicEffect::SPOT_LIGHT ) {
		ListRemove( lights, effect );
		return;
	}
	NiTextureEffect::TextureType type = static_cast<NiTextureEffect *>( effect )->GetTextureType();
	switch ( type ) {
		case NiTextureEffect::PROJECTED_LIGHT:
			ListRemove( projectedLights, effect );
			break;
		case NiTextureEffect::PROJECTED_SHADOW:
			ListRemove( projectedShadows, effect );
			break;
		case NiTextureEffect::ENVIRONMENT_MAP:
			if ( effect == environmentMap ) {
				environmentMap = NULL;
			}
			break;
		case NiTextureEffect::FOG_MAP:
			if ( effect == fogMap ) {
				fogMap = NULL;
			}
			break;
	}
}

/*
================
NiDynamicEffectState::Equal

False for NULL.
================
*/
// FUNCTION: STBC 0x821150 ?Equal@NiDynamicEffectState@@QBEEPBV1@@Z
NiBool NiDynamicEffectState::Equal( const NiDynamicEffectState *state ) const {
	if ( !state ) {
		return false;
	}
	if ( environmentMap != state->environmentMap ) {
		return false;
	}
	if ( fogMap != state->fogMap ) {
		return false;
	}
	if ( !ListsEqual( lights, state->lights ) ) {
		return false;
	}
	if ( !ListsEqual( projectedLights, state->projectedLights ) ) {
		return false;
	}
	if ( !ListsEqual( projectedShadows, state->projectedShadows ) ) {
		return false;
	}
	return true;
}

/*
================
NiDynamicEffectState::ListInsertSorted
================
*/
// FUNCTION: STBC 0x821220
void NiDynamicEffectState::ListInsertSorted( ListItem *&list, NiDynamicEffect *effect ) {
	int index = effect->GetIndex();
	if ( !list || index < list->effect->GetIndex() ) {
		ListItem *item = new ListItem;
		item->effect = effect;
		item->next = list;
		list = item;
		return;
	}
	if ( index == list->effect->GetIndex() ) {
		return;
	}

	ListItem *prev = list;
	ListItem *item = list->next;
	assert( list->effect && ( index >= list->effect->GetIndex() ) );
	while ( item && index > item->effect->GetIndex() ) {
		prev = item;
		item = item->next;
	}
	if ( item && index == item->effect->GetIndex() ) {
		return;
	}

	ListItem *newItem = new ListItem;
	newItem->effect = effect;
	newItem->next = item;
	prev->next = newItem;
}

/*
================
NiDynamicEffectState::ListRemove
================
*/
// FUNCTION: STBC 0x8212A0
void NiDynamicEffectState::ListRemove( ListItem *&list, NiDynamicEffect *effect ) {
	int index = effect->GetIndex();
	if ( !list || index < list->effect->GetIndex() ) {
		return;
	}
	if ( index == list->effect->GetIndex() ) {
		ListItem *head = list;	// (name invented)
		list = list->next;
		delete head;
		return;
	}

	ListItem *prev = list;
	ListItem *item = list->next;
	assert( list->effect && ( index >= list->effect->GetIndex() ) );
	while ( item && index > item->effect->GetIndex() ) {
		prev = item;
		item = item->next;
	}
	if ( item && index == item->effect->GetIndex() ) {
		prev->next = item->next;
		delete item;
	}
}
