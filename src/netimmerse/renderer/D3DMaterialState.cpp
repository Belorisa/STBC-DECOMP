// D3DMaterialState.cpp -- the render state manager's material cache

#include "NiRTLib.h"
#include "D3DMaterialState.h"
#include "NiMaterialProperty.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007d83b0 _$E89
// FUNCTION: STBC 0x007d83d0 _$E17
// FUNCTION: STBC 0x007d83f0 _$E15
// FUNCTION: STBC 0x007d8400 _$E23
// FUNCTION: STBC 0x007d8420 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007d8430 _$E60
// FUNCTION: STBC 0x007d8440 _$E64
// FUNCTION: STBC 0x007d8450 _$E68
// FUNCTION: STBC 0x007d8460 _$E72
// FUNCTION: STBC 0x007d8470 _$E76
// FUNCTION: STBC 0x007d8480 _$E82

/*
================
D3DMaterialState::MaterialObj::MaterialObj

DamageTool.exe keeps it at the same place, 0x4AE640; SetCurrentMaterial
expands it.
================
*/
// FUNCTION: STBC 0x7D7D20
D3DMaterialState::MaterialObj::MaterialObj( const NiMaterialProperty &property ) {
	revision = 0;
	Update( property );
}

/*
================
D3DMaterialState::MaterialObj::Update

Every color takes the property's alpha.
================
*/
// FUNCTION: STBC 0x7D7D40
bool D3DMaterialState::MaterialObj::Update( const NiMaterialProperty &property ) {
	unsigned int revisionID = property.GetRevisionID();	// (name invented)
	if ( revision != revisionID ) {
		revision = revisionID;

		const NiColor &emissive = property.GetEmittance();
		const NiColor &ambient = property.GetAmbientColor();
		const NiColor &diffuse = property.GetDiffuseColor();
		const NiColor &specular = property.GetSpecularColor();
		float alpha = property.GetAlpha();

		material.dcvEmissive.r = emissive.r;
		material.dcvEmissive.g = emissive.g;
		material.dcvEmissive.b = emissive.b;
		material.dcvEmissive.a = alpha;

		material.dcvAmbient.r = ambient.r;
		material.dcvAmbient.g = ambient.g;
		material.dcvAmbient.b = ambient.b;
		material.dcvAmbient.a = alpha;

		material.dcvDiffuse.r = diffuse.r;
		material.dcvDiffuse.g = diffuse.g;
		material.dcvDiffuse.b = diffuse.b;
		material.dcvDiffuse.a = alpha;

		material.dcvSpecular.r = specular.r;
		material.dcvSpecular.g = specular.g;
		material.dcvSpecular.b = specular.b;
		material.dcvSpecular.a = alpha;

		material.dvPower = property.GetShineness();
		return true;
	}
	return false;
}

/*
================
D3DMaterialState::D3DMaterialState

Starts with the default material property's entry current.
================
*/
// FUNCTION: STBC 0x7D7DC0
// PARKED: two frame slots exchanged: moved by <windows.h> in NiSystem.h, which the engine's containers read; source unchanged since it was exact
D3DMaterialState::D3DMaterialState() {
	current = 0;
	SetCurrentMaterial( *NiMaterialProperty::GetDefault() );
	changed = true;
}

/*
================
D3DMaterialState::~D3DMaterialState

Frees every material entry.
================
*/
// FUNCTION: STBC 0x7D7F80
D3DMaterialState::~D3DMaterialState() {
	while ( entries.GetCount() ) {
		NiTMapIterator pos = entries.GetFirstPos();
		int key;
		MaterialObj *entry;
		entries.GetNext( pos, key, entry );
		entries.RemoveAt( key );
		delete entry;
	}
}

/*
================
D3DMaterialState::GetCurrentMaterial

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x7D8120
D3DMATERIAL7 *D3DMaterialState::GetCurrentMaterial() {
	return current->GetMaterial();
}

/*
================
D3DMaterialState::SetCurrentMaterial

Finds or makes the property's entry, by its key, and brings it up to date.
================
*/
// FUNCTION: STBC 0x7D8130
void D3DMaterialState::SetCurrentMaterial( const NiMaterialProperty &property ) {
	D3DMaterialState::MaterialObj *entry = NULL;
	if ( !entries.GetAt( property.GetIndex(), entry ) ) {
		entry = new D3DMaterialState::MaterialObj( property );
		entries.SetAt( property.GetIndex(), entry );
	}
	assert( entry );
	if ( entry->Update( property ) ) {
		changed = true;
	}
	if ( entry != current ) {
		changed = true;
		current = entry;
	}
}

/*
================
D3DMaterialState::UpdateToDevice
================
*/
// FUNCTION: STBC 0x7D8240
void D3DMaterialState::UpdateToDevice( IDirect3DDevice7 *device ) {
	if ( changed ) {
		assert( current );
		changed = false;
		device->SetMaterial( current->GetMaterial() );
	}
}
