/*
===============================================================================

	NiTransparentProperty.h

	Colour-key transparency: bit 0 of NiProperty's flags turns it on, and
	the key colour is a packed 32-bit value.

	Evidence: the vtable at 0x89A2C4 (NiProperty's 14 slots, none added;
	Type, 0x80B120, returns 7); CreateClone (0x80ABC0) allocates 0x1C
	bytes, clears the flags and the colour at 0x18 and copies the colour;
	IsEqual (0x80ADB0) compares bit 0 and the colour; the viewer strings
	name "m_bTransparent" and "m_uiColor". The NiRTTI is 0x9A2508, named
	"NiTransparentProperty".

===============================================================================
*/

#ifndef __NITRANSPARENTPROPERTY_H__
#define __NITRANSPARENTPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0080b0e0 ??_GNiTransparentProperty@@UAEPAXI@Z @netimmerse/NiTransparentProperty
// FUNCTION: STBC 0x80B100 ??1NiTransparentProperty@@UAE@XZ @netimmerse/NiTransparentProperty
class NiTransparentProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x80B0D0 ?GetRTTI@NiTransparentProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiTransparentProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTransparentProperty );
public:

	/*
	================
	NiTransparentProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x89A2FC). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x0080ad00 ??_GLinkRecord@NiTransparentProperty@@UAEPAXI@Z @netimmerse/NiTransparentProperty
	// FUNCTION: STBC 0x80AD20 ??1LinkRecord@NiTransparentProperty@@UAE@XZ @netimmerse/NiTransparentProperty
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

							NiTransparentProperty();

	void					SetTransparent( bool transparent );
	bool					GetTransparent() const;
	unsigned int			GetColor() const;

	// the transparent property of objects without one
	static NiPointer<NiTransparentProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiTransparentProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	unsigned int			color;			// the key colour, packed

	// the fields of the flags
	enum {
		TRANSPARENT_POS		= 0
	};
};

NiRegisterStream( NiTransparentProperty );

/*
================
NiTransparentProperty::GetType
================
*/
inline int NiTransparentProperty::GetType() {
	return TRANSPARENCY;
}

/*
================
NiTransparentProperty::NiTransparentProperty
================
*/
inline NiTransparentProperty::NiTransparentProperty() {
	SetTransparent( false );
	color = 0;
}

/*
================
NiTransparentProperty::SetTransparent
================
*/
inline void NiTransparentProperty::SetTransparent( bool transparent ) {
	SetBit( transparent, TRANSPARENT_POS );
}

/*
================
NiTransparentProperty::GetTransparent
================
*/
inline bool NiTransparentProperty::GetTransparent() const {
	return GetBit( TRANSPARENT_POS );
}

/*
================
NiTransparentProperty::GetColor
================
*/
inline unsigned int NiTransparentProperty::GetColor() const {
	return color;
}

/*
================
NiTransparentProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820CB0 ?GetDefault@NiTransparentProperty@@SA?AV?$NiPointer@VNiTransparentProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiTransparentProperty> NiTransparentProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiTransparentProperty::Type
================
*/
// FUNCTION: STBC 0x80B120 ?Type@NiTransparentProperty@@UAEHXZ @netimmerse/NiTransparentProperty
inline int NiTransparentProperty::Type() {
	return TRANSPARENCY;
}

#endif /* !__NITRANSPARENTPROPERTY_H__ */
