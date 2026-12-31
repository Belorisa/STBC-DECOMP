/*
===============================================================================

	NiTextureEffect.h

	A dynamic effect that projects a texture onto the objects it affects:
	a projected light or shadow, an environment map or a fog map.

	Evidence: the NiRTTI is 0x9A2498 (GetRTTI, 0x809C90); the vtable at
	0x89A1E4 has NiDynamicEffect's 40 slots and adds none (the load
	record's ??_G follows at slot 40's place); slot 39 (0x809CD0) returns
	TEXTURE_EFFECT. The constructor (0x808BB0) copies the identity into
	both projection matrices, clears both translations and the image,
	builds both planes from NiPoint3::UNIT_X and 0, then sets the clamp
	mode to 3 and the second short to -75; the destructor (0x808CB0) tells
	the renderers the effect is going. UpdateWorldData (0x808F00) follows
	NiAVObject's with 0x808D30, which builds the world projection and
	plane from the model ones. The member names and the order follow the
	Gamebryo lineage (m_kModelProjMat, m_kModelProjTrans, m_kWorldProjMat,
	m_kWorldProjTrans, m_spTexture, m_eFilter, m_eClamp, m_eTextureType,
	m_eCoordMode, m_bPlaneEnable, m_kModelPlane, m_kWorldPlane, m_sPS2L,
	m_sPS2K); the renderer's texture pipeline tests the coordinate mode
	against 1 and reads the plane switch.

===============================================================================
*/

#ifndef __NITEXTUREEFFECT_H__
#define __NITEXTUREEFFECT_H__

// Retail registers it before NiTextureModeProperty (0x8D7B40, 0x8D7B44);
// Gamebryo 1.1.2's header reads its NiTexture.h first too.
#include "renderer/NiImage.h"
#include "NiDynamicEffect.h"
#include "NiDynamicEffectState.h"
#include "NiMatrix3.h"
#include "NiPlane.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiTextureModeProperty.h"
#include "NiStreamMacros.h"

class NiTextureEffect : public NiDynamicEffect {
public:
	// FUNCTION: STBC 0x809C90 ?GetRTTI@NiTextureEffect@@UBEPBVNiRTTI@@XZ @netimmerse/NiTextureEffect
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTextureEffect );
public:

	/*
	================
	NiTextureEffect::LinkRecord

	The image's link ID, read by LoadBinary (0x809270) and resolved by
	LinkObject (0x809430). CreateFromStream (0x809120) allocates 0x44 bytes and
	stores the vptr 0x89A284 last. The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x809220 ??_GLinkRecord@NiTextureEffect@@UAEPAXI@Z @netimmerse/NiTextureEffect
	// FUNCTION: STBC 0x809240 ??1LinkRecord@NiTextureEffect@@UAE@XZ @netimmerse/NiTextureEffect
	class LinkRecord : public NiDynamicEffect::LinkRecord {
	public:
		NiImage *				imageLinkID;
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiTextureEffect();

protected:
	virtual void			UpdateWorldData();
public:

	virtual EffectType		GetEffectType() const;

							NiTextureEffect();

	// the kinds of projection, named by GetViewerStrings
	enum TextureType {
		PROJECTED_LIGHT,
		PROJECTED_SHADOW,
		ENVIRONMENT_MAP,
		FOG_MAP
	};

	// coordinate modes, named by GetViewerStrings: UpdateProjection builds
	// a fixed projection from the world rotation for a sphere map; the
	// pipeline tests the mode against WORLD_PERSPECTIVE
	enum CoordGenType {
		WORLD_PARALLEL,
		WORLD_PERSPECTIVE,
		SPHERE_MAP
	};

	NiImage *				GetEffectTexture() const { return image; }
	NiTextureModeProperty::FilterMode	GetTextureFilter() const { return filter; }
	NiTextureModeProperty::ClampMode	GetTextureClamp() const { return clamp; }
	TextureType				GetTextureType() const { return textureType; }
	CoordGenType			GetTextureCoordGen() const { return coordMode; }
	bool					GetClippingPlaneEnable() const { return planeEnabled; }
	const NiMatrix3 &		GetWorldProjectionMatrix() const { return worldProjection; }
	const NiPoint3 &		GetWorldProjectionTranslation() const { return worldProjectionTranslate; }
	const NiPlane &			GetWorldClippingPlane() const { return worldPlane; }

	// the setters (Gamebryo lineage names). Retail has no caller; the SDK's
	// STBCExporter.dlu expands each of them (0x10027506 to 0x100275BC,
	// 0x1002C6E6 to 0x1002C73D)
	void					SetModelProjectionMatrix( const NiMatrix3 &projection );
	void					SetModelProjectionTranslation( const NiPoint3 &translate );
	void					SetEffectTexture( NiImage *image_ );
	void					SetTextureFilter( NiTextureModeProperty::FilterMode mode );
	void					SetTextureClamp( NiTextureModeProperty::ClampMode mode );
	void					SetTextureType( TextureType type );
	void					SetTextureCoordGen( CoordGenType mode );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the modes by name, for GetViewerStrings
	static char *			GetViewerString( const char *prefix, TextureType type );
	static char *			GetViewerString( const char *prefix, CoordGenType mode );

protected:
	// the world projection and plane from the model ones and the world
	// transform (Gamebryo lineage name)
	void					UpdateProjection();

	NiMatrix3				modelProjection;
	NiPoint3				modelProjectionTranslate;
	NiMatrix3				worldProjection;
	NiPoint3				worldProjectionTranslate;
	NiPointer<NiImage>		image;
	NiTextureModeProperty::FilterMode	filter;
	NiTextureModeProperty::ClampMode	clamp;		// WRAP_S_WRAP_T after construction
	TextureType				textureType;
	CoordGenType			coordMode;
	unsigned char			planeEnabled;	// a bool in meaning; the viewer strings format it as a number
	NiPlane					modelPlane;
	NiPlane					worldPlane;
	short					l;			// as NiTextureModeProperty's
	short					k;			// -75 after construction
	// two flags streamed after l and k from "3.04" on; nothing else reads
	// them (Gamebryo 1.2.2: NiTextureEffect::LoadBinary reads them from older
	// files into a discarded NiBool abManual[2])
	NiBool					manual[2];
};

NiRegisterStream( NiTextureEffect );

/*
================
NiTextureEffect::GetEffectType
================
*/
// FUNCTION: STBC 0x809CD0 ?GetEffectType@NiTextureEffect@@UBE?AW4EffectType@NiDynamicEffect@@XZ @netimmerse/NiTextureEffect
inline NiDynamicEffect::EffectType NiTextureEffect::GetEffectType() const {
	return TEXTURE_EFFECT;
}

/*
================
NiTextureEffect::SetModelProjectionMatrix
================
*/
inline void NiTextureEffect::SetModelProjectionMatrix( const NiMatrix3 &projection ) {
	modelProjection = projection;
}

/*
================
NiTextureEffect::SetModelProjectionTranslation
================
*/
inline void NiTextureEffect::SetModelProjectionTranslation( const NiPoint3 &translate ) {
	modelProjectionTranslate = translate;
}

/*
================
NiTextureEffect::SetEffectTexture
================
*/
inline void NiTextureEffect::SetEffectTexture( NiImage *image_ ) {
	image = image_;
}

/*
================
NiTextureEffect::SetTextureFilter
================
*/
inline void NiTextureEffect::SetTextureFilter( NiTextureModeProperty::FilterMode mode ) {
	filter = mode;
}

/*
================
NiTextureEffect::SetTextureClamp
================
*/
inline void NiTextureEffect::SetTextureClamp( NiTextureModeProperty::ClampMode mode ) {
	clamp = mode;
}

/*
================
NiTextureEffect::SetTextureType
================
*/
inline void NiTextureEffect::SetTextureType( TextureType type ) {
	textureType = type;
}

/*
================
NiTextureEffect::SetTextureCoordGen

The mode decides how the world projection is built.
================
*/
inline void NiTextureEffect::SetTextureCoordGen( CoordGenType mode ) {
	coordMode = mode;
	UpdateProjection();
}

/*
================
NiDynamicEffectState::GetNextProjLight

Returns the projected light at pos and advances pos; NULL at the end. The
list holds texture effects only: AddEffect files them by texture type.
================
*/
inline NiTextureEffect *NiDynamicEffectState::GetNextProjLight( ListItem *&pos ) const {
	if ( !pos ) {
		return 0;
	}
	NiTextureEffect *light = static_cast<NiTextureEffect *>( pos->effect );
	pos = pos->next;
	return light;
}

/*
================
NiDynamicEffectState::GetNextProjShadow

Returns the projected shadow at pos and advances pos; NULL at the end.
================
*/
inline NiTextureEffect *NiDynamicEffectState::GetNextProjShadow( ListItem *&pos ) const {
	if ( !pos ) {
		return 0;
	}
	NiTextureEffect *shadow = static_cast<NiTextureEffect *>( pos->effect );
	pos = pos->next;
	return shadow;
}

#endif /* !__NITEXTUREEFFECT_H__ */
