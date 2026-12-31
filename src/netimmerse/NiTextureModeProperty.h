/*
===============================================================================

	NiTextureModeProperty.h

	How a texture is applied, filtered and clamped, packed in NiProperty's
	flags, with two 16-bit level-of-detail values.

	Evidence: the vtable at 0x8896CC (NiProperty's 14 slots, none added;
	Type, 0x430260, returns 5); CreateClone (0x8013D0) allocates 0x1C
	bytes, sets the flags to 0xC2 and the shorts at 0x18 and 0x1A to 0 and
	-75, then copies both shorts; IsEqual (0x8016D0) compares the low byte
	of the flags and both shorts; the viewer strings (0x801710) format
	"m_apply" from bits 0-2, "m_filter" from bits 3-5 and "m_clamp" from
	bits 6-7 with the mode names (the helpers 0x8019D0, 0x801AA0 and
	0x801B70, which NiMultiTextureProperty calls too), then "m_sL" from 0x18
	and "m_sK" from 0x1A; LoadBinary (0x801570) renumbers the apply mode of
	files older than "3.02" and reads the shorts from "3.04" on. The NiRTTI
	is 0x9A2228, named "NiTextureModeProperty".

===============================================================================
*/

#ifndef __NITEXTUREMODEPROPERTY_H__
#define __NITEXTUREMODEPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x430210 ??_GNiTextureModeProperty@@UAEPAXI@Z @game/SpaceCamera
// FUNCTION: STBC 0x430230 ??1NiTextureModeProperty@@UAE@XZ @game/SpaceCamera
class NiTextureModeProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x430200 ?GetRTTI@NiTextureModeProperty@@UBEPBVNiRTTI@@XZ @game/SpaceCamera
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTextureModeProperty );
public:

	/*
	================
	NiTextureModeProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899F34). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x00801540 ??_GLinkRecord@NiTextureModeProperty@@UAEPAXI@Z @netimmerse/NiTextureModeProperty
	// FUNCTION: STBC 0x801560 ??1LinkRecord@NiTextureModeProperty@@UAE@XZ @netimmerse/NiTextureModeProperty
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

	// how the texture combines with the surface colour, as the viewer
	// strings name the values
	enum ApplyMode {
		APPLY_REPLACE,
		APPLY_DECAL,
		APPLY_MODULATE,
		APPLY_MODULATE_VERTEX,
		APPLY_HILIGHT,
		APPLY_HILIGHT2
	};

	enum FilterMode {
		FILTER_NEAREST,
		FILTER_BILERP,
		FILTER_TRILERP,
		FILTER_NEAREST_MIPNEAREST,
		FILTER_NEAREST_MIPLERP,
		FILTER_BILERP_MIPNEAREST
	};

	enum ClampMode {
		CLAMP_S_CLAMP_T,
		CLAMP_S_WRAP_T,
		WRAP_S_CLAMP_T,
		WRAP_S_WRAP_T
	};

							NiTextureModeProperty();

	void					SetApplyMode( ApplyMode mode );
	ApplyMode				GetApplyMode() const;
	void					SetFilterMode( FilterMode mode );
	FilterMode				GetFilterMode() const;
	void					SetClampMode( ClampMode mode );
	ClampMode				GetClampMode() const;
	// l and k, each setter marking its value as set by hand in the flags, as
	// NiMultiTextureProperty::Map's do. Retail calls neither setter; the SDK's
	// STBCExporter.dlu expands both (0x1002E169, 0x1002E19B)
	void					SetL( short l_ );
	short					GetL() const;
	void					SetK( short k_ );
	short					GetK() const;

	// the modes by name, "prefix = APPLY_MODULATE"
	static char *			GetViewerString( const char *prefix, ApplyMode mode );
	static char *			GetViewerString( const char *prefix, FilterMode mode );
	static char *			GetViewerString( const char *prefix, ClampMode mode );

	// the texture mode property of objects without one
	static NiPointer<NiTextureModeProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiTextureModeProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	short					l;				// the PS2 mipmap level selection's L and K ("m_sL", "m_sK"; Gamebryo 1.2.2's NiTexturingProperty.h: "PS2 ONLY: mip-map LOD selection parameters")
	short					k;

	// the fields of the flags
	enum {
		APPLY_MASK			= 0x7,
		APPLY_POS			= 0,
		FILTER_MASK			= 0x7,
		FILTER_POS			= 3,
		CLAMP_MASK			= 0x3,
		CLAMP_POS			= 6,
		MANUAL_L_POS		= 8,		// SetL's and SetK's; nothing in retail reads them (names invented)
		MANUAL_K_POS		= 9
	};
};

NiRegisterStream( NiTextureModeProperty );

/*
================
NiTextureModeProperty::NiTextureModeProperty
================
*/
// FUNCTION: STBC 0x004a3e30 ??0NiTextureModeProperty@@QAE@XZ @game/PlacementObject
inline NiTextureModeProperty::NiTextureModeProperty() {
	SetApplyMode( APPLY_MODULATE );
	SetFilterMode( FILTER_NEAREST );
	SetClampMode( WRAP_S_WRAP_T );
	l = 0;
	k = -75;
}

/*
================
NiTextureModeProperty::GetType
================
*/
inline int NiTextureModeProperty::GetType() {
	return TEXTURE_MODE;
}

/*
================
NiTextureModeProperty::SetApplyMode
================
*/
inline void NiTextureModeProperty::SetApplyMode( ApplyMode mode ) {
	SetField( mode, APPLY_MASK, APPLY_POS );
}

/*
================
NiTextureModeProperty::GetApplyMode
================
*/
inline NiTextureModeProperty::ApplyMode NiTextureModeProperty::GetApplyMode() const {
	return (ApplyMode)GetField( APPLY_MASK, APPLY_POS );
}

/*
================
NiTextureModeProperty::SetFilterMode
================
*/
inline void NiTextureModeProperty::SetFilterMode( FilterMode mode ) {
	SetField( mode, FILTER_MASK, FILTER_POS );
}

/*
================
NiTextureModeProperty::GetFilterMode
================
*/
inline NiTextureModeProperty::FilterMode NiTextureModeProperty::GetFilterMode() const {
	return (FilterMode)GetField( FILTER_MASK, FILTER_POS );
}

/*
================
NiTextureModeProperty::SetClampMode
================
*/
inline void NiTextureModeProperty::SetClampMode( ClampMode mode ) {
	SetField( mode, CLAMP_MASK, CLAMP_POS );
}

/*
================
NiTextureModeProperty::GetClampMode
================
*/
inline NiTextureModeProperty::ClampMode NiTextureModeProperty::GetClampMode() const {
	return (ClampMode)GetField( CLAMP_MASK, CLAMP_POS );
}

/*
================
NiTextureModeProperty::SetL
================
*/
inline void NiTextureModeProperty::SetL( short l_ ) {
	l = l_;
	SetBit( true, MANUAL_L_POS );
}

/*
================
NiTextureModeProperty::GetL
================
*/
inline short NiTextureModeProperty::GetL() const {
	return l;
}

/*
================
NiTextureModeProperty::SetK
================
*/
inline void NiTextureModeProperty::SetK( short k_ ) {
	k = k_;
	SetBit( true, MANUAL_K_POS );
}

/*
================
NiTextureModeProperty::GetK
================
*/
inline short NiTextureModeProperty::GetK() const {
	return k;
}

/*
================
NiTextureModeProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820C30 ?GetDefault@NiTextureModeProperty@@SA?AV?$NiPointer@VNiTextureModeProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiTextureModeProperty> NiTextureModeProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiTextureModeProperty::Type
================
*/
// FUNCTION: STBC 0x430260 ?Type@NiTextureModeProperty@@UAEHXZ @game/SpaceCamera
inline int NiTextureModeProperty::Type() {
	return TEXTURE_MODE;
}

#endif /* !__NITEXTUREMODEPROPERTY_H__ */
