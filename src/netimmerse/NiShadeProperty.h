/*
===============================================================================

	NiShadeProperty.h

	Smooth (Gouraud) or flat shading: bit 0 of NiProperty's flags, set by
	default.

	Evidence: the vtable at 0x899F80 (NiProperty's 14 slots, none added;
	Type returns 4); the creation function (0x804400) allocates 0x18
	bytes, NiProperty's own size, and sets the flags to 1; IsEqual (0x804510)
	compares bit 0; the viewer strings name "m_bSmooth". The NiRTTI is
	0x9A22F0, named "NiShadeProperty".

===============================================================================
*/

#ifndef __NISHADEPROPERTY_H__
#define __NISHADEPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x008047c0 ??_GNiShadeProperty@@UAEPAXI@Z @netimmerse/NiShadeProperty
// FUNCTION: STBC 0x8047E0 ??1NiShadeProperty@@UAE@XZ @netimmerse/NiShadeProperty
class NiShadeProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x8047B0 ?GetRTTI@NiShadeProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiShadeProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiShadeProperty );
public:

	/*
	================
	NiShadeProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899FB8). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x008044a0 ??_GLinkRecord@NiShadeProperty@@UAEPAXI@Z @netimmerse/NiShadeProperty
	// FUNCTION: STBC 0x8044C0 ??1LinkRecord@NiShadeProperty@@UAE@XZ @netimmerse/NiShadeProperty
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

							NiShadeProperty();

	void					SetSmooth( bool smooth );
	bool					GetSmooth() const;

	// the shade property of objects without one
	static NiPointer<NiShadeProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiShadeProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	// the fields of the flags
	enum {
		SMOOTH_POS			= 0
	};
};

NiRegisterStream( NiShadeProperty );

/*
================
NiShadeProperty::GetType
================
*/
inline int NiShadeProperty::GetType() {
	return SHADE;
}

/*
================
NiShadeProperty::NiShadeProperty
================
*/
inline NiShadeProperty::NiShadeProperty() {
	SetSmooth( true );
}

/*
================
NiShadeProperty::SetSmooth
================
*/
inline void NiShadeProperty::SetSmooth( bool smooth ) {
	SetBit( smooth, SMOOTH_POS );
}

/*
================
NiShadeProperty::GetSmooth
================
*/
inline bool NiShadeProperty::GetSmooth() const {
	return GetBit( SMOOTH_POS );
}

/*
================
NiShadeProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820C00 ?GetDefault@NiShadeProperty@@SA?AV?$NiPointer@VNiShadeProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiShadeProperty> NiShadeProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiShadeProperty::Type
================
*/
// FUNCTION: STBC 0x804800 ?Type@NiShadeProperty@@UAEHXZ @netimmerse/NiShadeProperty
inline int NiShadeProperty::Type() {
	return SHADE;
}

#endif /* !__NISHADEPROPERTY_H__ */
