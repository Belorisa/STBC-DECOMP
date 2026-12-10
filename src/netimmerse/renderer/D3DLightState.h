/*
===============================================================================

	D3DLightState.h

	The renderer's light manager: it maps scene graph lights to Direct3D
	light indices and keeps the device's lighting render states.

	Evidence: the renderer's creation (0x7C3C35) allocates 0x44 bytes and
	runs the constructor (0x7D11A0), which builds a hash map at 0x00 (vtable
	0x898B0C, 37 buckets) and a pooled list at 0x10 (two items per block),
	takes a reference to the device at 0x28 and resets the lighting render
	states; NiD3DRender's slot 40 hands it the objects that are NiLights
	(NiRTTI 0x9A1BF8); the destructor is 0x7D12A0. The class name is
	DamageTool.exe's (D3DLightState::D3DLightState, 0x4A7AC0, byte-identical
	to 0x7D11A0), and AnimOnly.exe's asserts name the file D3DLightState.cpp.

	The map is keyed by the Direct3D light index each light carries at 0xCC
	and holds the light as SetLight (IDirect3DDevice7 slot 0x48) takes it:
	0x7D1570 allocates a 0x70-byte entry, fills it through 0x7D0F90 and
	passes it to SetLight with the index at 0x6C. The list holds the lights
	enabled on the device (LightEnable, slot 0xB0): 0x7D14B0 disables and
	unlinks them all at the start of each frame.

	This unit instantiates NiTMap<int, D3DLightState::LightObj *> (vtable
	0x898B0C): KeyToHashIndex (0x7D1D50), IsKeysEqual (0x7D1D60), SetValue
	(0x7D1D80), ClearValue (0x7D1DA0) and the scalar deleting destructor
	(0x7D1E50); their annotations belong above the template definitions in
	NiTMap.h.

===============================================================================
*/

#ifndef __D3DLIGHTSTATE_H__
#define __D3DLIGHTSTATE_H__

#include "NiTMap.h"
#include "NiTList.h"
#include "NiD3D7.h"
#include "NiLight.h"

class NiDynamicEffectState;
class NiTextureModeProperty;
class NiVertexColorProperty;

class D3DLightState {
public:
	// a light as the device knows it (DamageTool.exe: D3DLightState::LightObj,
	// whose constructor is 0x4A7880 and Update 0x4A78B0)
	class LightObj {
	public:
								LightObj( const NiLight &light );

		D3DLIGHT7				light;			// the light passed to SetLight
		unsigned int			revID;			// the light's revision when last copied; 0 when the entry is created (Gamebryo 1.2.2: NiDX8LightManager::LightEntry::m_uiRevID)
		unsigned int			index;			// the Direct3D light index

		// copies a light's parameters; true when they changed (Gamebryo 1.1.2:
		// NiDX8LightManager::LightEntry::Update)
		bool					Update( const NiLight &source );

		// Gamebryo 1.2.2 NiDX8LightManager::LightEntry's accessors
		D3DLIGHT7 *				GetD3DLight() { return &light; }
		int						GetIndex() const { return index; }
	};

							D3DLightState( IDirect3DDevice7 *device_ );
							~D3DLightState();

	void					NextFrame();				// at the start of each frame (DamageTool.exe's name)
	void					RemoveLight( const NiLight &light );	// the light is being deleted (DamageTool.exe's name)
protected:
	void					UpdateLights( NiDynamicEffectState *effects );	// sets the device's lights and ambient color
public:
	// sets the lighting render states for an object's properties, and its
	// lights when they or the material sources changed
	void					SetState( NiDynamicEffectState *effects, bool textured, const NiTextureModeProperty *textureMode, const NiVertexColorProperty *vertexColor );

	NiTMap<int, LightObj *>	entries;	// by light index
	NiTList<NiLight *>		lights;			// the lights enabled on the device
	IDirect3DDevice7 *		device;			// referenced at construction
	// lightEffects-useLights: names invented from SetState's and UpdateLights' uses
	NiDynamicEffectState *	lightEffects;	// the effect state whose lights are set (0x7D1950)
	bool					lightsUsed;		// the useLights that went with lightEffects
	unsigned int			applyMode;		// the texture mode property's apply mode
	bool					lighting;		// D3DRENDERSTATE_LIGHTING as set on the device
	bool					GetLighting() const { return lighting; }

	bool					useLights;		// UpdateLights enables the effect state's lights; false while the vertex colors light the object
	unsigned int			materialSource;	// which vertex color the material source states take (0-2)
	D3DCOLOR				ambient;		// D3DRENDERSTATE_AMBIENT as set on the device
};

#endif /* !__D3DLIGHTSTATE_H__ */
