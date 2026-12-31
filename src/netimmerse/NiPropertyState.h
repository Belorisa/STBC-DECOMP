/*
===============================================================================

	NiPropertyState.h

	The rendering properties in effect at a geometry object, one per
	property type, gathered on the way down the scene graph. Shared through
	reference counting; there is no vtable.

	Evidence: the constructor (0x820460) builds 15 smart pointers at 0x04
	(vector constructor, NiPointer<NiProperty>'s destructor 0x416EC0), calls
	Reset (0x8205B0), clears the count at 0x00 and counts the new state in
	the static at 0x9A2C70; NiAVObject::UpdateProperties (0x7DC690)
	allocates 0x40 bytes for one; the releases call the destructor
	(0x820590) and free the block when the count at 0x00 reaches zero.
	Reset stores each property class's default in its type's slot. The
	class name follows the Gamebryo lineage (NiPropertyState), which keeps
	this layout.

===============================================================================
*/

#ifndef __NIPROPERTYSTATE_H__
#define __NIPROPERTYSTATE_H__

#include "NiPointer.h"
#include "NiProperty.h"

// Gamebryo 1.1.2's NiPropertyState.h declares the property classes and
// includes none of them. Retail's registration runs agree: units that include
// this header without NiMain.h register only the property classes they
// include for themselves.
class NiAlphaProperty;
class NiCorrectionProperty;
class NiDitherProperty;
class NiFogProperty;
class NiMaterialProperty;
class NiMultiTextureProperty;
class NiShadeProperty;
class NiSpecularProperty;
class NiStencilProperty;
class NiTextureProperty;
class NiTextureModeProperty;
class NiTransparentProperty;
class NiVertexColorProperty;
class NiWireframeProperty;
class NiZBufferProperty;

// FUNCTION: STBC 0x004e15d0 ??_GNiPropertyState@@QAEPAXI@Z @game/Glow
class NiPropertyState {
public:
							NiPropertyState();
							NiPropertyState( const NiPropertyState &state );
							~NiPropertyState();

	NiPropertyState &		operator=( const NiPropertyState &state );

	void					IncRefCount() { refCount++; }
	int						DecRefCount();

	// every slot to its property class's default
	void					Reset();

	// the property of each type, indexed by NiProperty::Type
	NiPointer<NiProperty> &	operator[]( int type ) { return properties[type]; }
	// puts the property into the slot of its type (Gamebryo lineage name)
	void					SetProperty( NiProperty *property ) {
		// RULE-EXCEPTION: R35, Gamebryo 1.1.2's NIPROPERTYSTATE.INL text: the
		// early return has no braces; braced, it costs two more tuples and
		// NiFrameRate::Update keeps the texture mode's release out of line
		if ( !property )
			return;

		properties[property->Type()] = property;
	}
	void					GetProperties( NiProperty ** const properties_ );

	// the property of each type (Gamebryo lineage names)
	NiAlphaProperty *	GetAlpha() const { return (NiAlphaProperty *)(NiProperty *)properties[NiProperty::ALPHA]; }
	NiCorrectionProperty *	GetCorrection() const { return (NiCorrectionProperty *)(NiProperty *)properties[NiProperty::CORRECTION]; }
	NiDitherProperty *	GetDither() const { return (NiDitherProperty *)(NiProperty *)properties[NiProperty::DITHER]; }
	NiFogProperty *	GetFog() const { return (NiFogProperty *)(NiProperty *)properties[NiProperty::FOG]; }
	NiMultiTextureProperty *	GetMultiTexture() const { return (NiMultiTextureProperty *)(NiProperty *)properties[NiProperty::MULTI_TEXTURE]; }
	NiShadeProperty *	GetShade() const { return (NiShadeProperty *)(NiProperty *)properties[NiProperty::SHADE]; }
	NiSpecularProperty *	GetSpecular() const { return (NiSpecularProperty *)(NiProperty *)properties[NiProperty::SPECULAR]; }
	NiStencilProperty *	GetStencil() const { return (NiStencilProperty *)(NiProperty *)properties[NiProperty::STENCIL]; }
	NiTextureModeProperty *	GetTextureMode() const { return (NiTextureModeProperty *)(NiProperty *)properties[NiProperty::TEXTURE_MODE]; }
	NiTextureProperty *	GetTexture() const { return (NiTextureProperty *)(NiProperty *)properties[NiProperty::TEXTURE]; }
	NiTransparentProperty *	GetTransparent() const { return (NiTransparentProperty *)(NiProperty *)properties[NiProperty::TRANSPARENCY]; }
	NiVertexColorProperty *	GetVertexColor() const { return (NiVertexColorProperty *)(NiProperty *)properties[NiProperty::VERTEX_COLOR]; }
	NiWireframeProperty *	GetWireframe() const { return (NiWireframeProperty *)(NiProperty *)properties[NiProperty::WIREFRAME]; }
	NiZBufferProperty *	GetZBuffer() const { return (NiZBufferProperty *)(NiProperty *)properties[NiProperty::ZBUFFER]; }

	// the material; a change to it since the last call (flag bit 0) is
	// consumed and counted in its revision (DamageTool.exe's name)
	NiMaterialProperty *	GetMaterial() const;

	// exchanges each property of the list with the slot of its type
	// (Gamebryo lineage: NIPROPERTYSTATE.INL)
	void					SwapProperties( NiPropertyList &list );


protected:
	int						refCount;
	NiPointer<NiProperty>	properties[NiProperty::MAX_TYPES];

	static unsigned int		objects;		// live NiPropertyStates (DamageTool.exe's ms_uiObjects)
};

/*
================
NiPropertyState::DecRefCount

Releases a reference; the last one deletes the state.
================
*/
// FUNCTION: STBC 0x004e15a0 ?DecRefCount@NiPropertyState@@QAEHXZ @game/Glow
inline int NiPropertyState::DecRefCount() {
	int count = --refCount;
	if ( count == 0 ) {
		delete this;
	}
	return count;
}

/*
================
NiPropertyState::SwapProperties

Puts each property of the list into the slot of its type and the slot's
old property into the list in its place. Gamebryo 1.1.2 writes it in
NIPROPERTYSTATE.INL over its NiTList; BC's list is the older chain of
nodes, each holding one property.
================
*/
inline void NiPropertyState::SwapProperties( NiPropertyList &list ) {
	if ( list.IsEmpty() ) {
		return;
	}

	// a while over the position, as the lineage's loop over kPos
	NiPropertyList *node = &list;
	while ( node ) {
		NiPointer<NiProperty> property = node->GetItem();
		int type = property->Type();

		// swap in the new property and keep the old one
		node->SetItem( properties[type] );
		properties[type] = property;
		node = node->next;
	}
}

#endif /* !__NIPROPERTYSTATE_H__ */
