/*
===============================================================================

	NiVertexColorProperty.h

	How vertex colours feed the lighting: the source mode and the lighting
	mode.

	Evidence: the vtable at 0x889694 (NiProperty's 14 slots, none added;
	Type returns 11); CreateClone (0x80F980) allocates 0x20 bytes and
	the constructor sets the source mode at 0x18 to 0 and the lighting mode
	at 0x1C to 1; the renderer reads both. The NiRTTI is 0x9A2758, named
	"NiVertexColorProperty". The enum names follow the Gamebryo lineage,
	whose defaults (SOURCE_IGNORE, LIGHTING_E_A_D) are these; the viewer
	strings name "m_eSource", "m_eLighting" and every mode.

===============================================================================
*/

#ifndef __NIVERTEXCOLORPROPERTY_H__
#define __NIVERTEXCOLORPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x430530 ??_GNiVertexColorProperty@@UAEPAXI@Z @game/SpaceCamera
// FUNCTION: STBC 0x430550 ??1NiVertexColorProperty@@UAE@XZ @game/SpaceCamera
class NiVertexColorProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x430520 ?GetRTTI@NiVertexColorProperty@@UBEPBVNiRTTI@@XZ @game/SpaceCamera
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiVertexColorProperty );
public:

	/*
	================
	NiVertexColorProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x89A6EC). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x0080fad0 ??_GLinkRecord@NiVertexColorProperty@@UAEPAXI@Z @netimmerse/NiVertexColorProperty
	// FUNCTION: STBC 0x80FAF0 ??1LinkRecord@NiVertexColorProperty@@UAE@XZ @netimmerse/NiVertexColorProperty
	class LinkRecord : public NiObjectNET::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual int				Type();
	static int				GetType();

	enum SourceVertexMode {
		SOURCE_IGNORE,
		SOURCE_EMISSIVE,
		SOURCE_AMB_DIFF,
		SOURCE_NUM_MODES
	};

	enum LightingMode {
		LIGHTING_E,
		LIGHTING_E_A_D,
		LIGHTING_NUM_MODES
	};

							NiVertexColorProperty();

	// accessors (Gamebryo lineage names)
	SourceVertexMode		GetSourceMode() const;
	LightingMode			GetLightingMode() const;
	void					SetSourceMode( SourceVertexMode mode );
	void					SetLightingMode( LightingMode mode );

	// the vertexcolor property of objects without one
	static NiPointer<NiVertexColorProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiVertexColorProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

public:
	// "prefix = MODE" in a new block
	static char *			GetViewerString( const char *prefix, SourceVertexMode mode );
	static char *			GetViewerString( const char *prefix, LightingMode mode );
protected:

	SourceVertexMode		source;
	LightingMode			lighting;
};

NiRegisterStream( NiVertexColorProperty );

/*
================
NiVertexColorProperty::NiVertexColorProperty
================
*/
// FUNCTION: STBC 0x46C680 ??0NiVertexColorProperty@@QAE@XZ @game/OBBRoot
inline NiVertexColorProperty::NiVertexColorProperty() {
	source = SOURCE_IGNORE;
	lighting = LIGHTING_E_A_D;
}

/*
================
NiVertexColorProperty::GetType
================
*/
inline int NiVertexColorProperty::GetType() {
	return VERTEX_COLOR;
}

/*
================
NiVertexColorProperty::GetSourceMode
================
*/
inline NiVertexColorProperty::SourceVertexMode NiVertexColorProperty::GetSourceMode() const {
	return source;
}

/*
================
NiVertexColorProperty::GetLightingMode
================
*/
inline NiVertexColorProperty::LightingMode NiVertexColorProperty::GetLightingMode() const {
	return lighting;
}

/*
================
NiVertexColorProperty::SetSourceMode
================
*/
inline void NiVertexColorProperty::SetSourceMode( SourceVertexMode mode ) {
	source = mode;
}

/*
================
NiVertexColorProperty::SetLightingMode
================
*/
inline void NiVertexColorProperty::SetLightingMode( LightingMode mode ) {
	lighting = mode;
}

/*
================
NiVertexColorProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820D70 ?GetDefault@NiVertexColorProperty@@SA?AV?$NiPointer@VNiVertexColorProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiVertexColorProperty> NiVertexColorProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiVertexColorProperty::Type
================
*/
// FUNCTION: STBC 0x430580 ?Type@NiVertexColorProperty@@UAEHXZ @game/SpaceCamera
inline int NiVertexColorProperty::Type() {
	return VERTEX_COLOR;
}

#endif /* !__NIVERTEXCOLORPROPERTY_H__ */
