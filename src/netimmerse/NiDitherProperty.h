/*
===============================================================================

	NiDitherProperty.h

	Dithering on or off: bit 0 of NiProperty's flags.

	Evidence: the vtable at 0x8889D0 (NiProperty's 14 slots, none added;
	Type returns 10); the creation function (0x7FA760) allocates 0x18
	bytes, NiProperty's own size, and clears the flags; IsEqual (0x7FA870)
	compares bit 0; the viewer strings name "m_bDither". The NiRTTI is
	0x9A1F70, named "NiDitherProperty".

===============================================================================
*/

#ifndef __NIDITHERPROPERTY_H__
#define __NIDITHERPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x004126d0 ??_GNiDitherProperty@@UAEPAXI@Z @game/SetClass
// FUNCTION: STBC 0x4126F0 ??1NiDitherProperty@@UAE@XZ @game/SetClass
class NiDitherProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x4126C0 ?GetRTTI@NiDitherProperty@@UBEPBVNiRTTI@@XZ @game/SetClass
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiDitherProperty );
public:

	/*
	================
	NiDitherProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899AB4). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x007fa800 ??_GLinkRecord@NiDitherProperty@@UAEPAXI@Z @netimmerse/NiDitherProperty
	// FUNCTION: STBC 0x7FA820 ??1LinkRecord@NiDitherProperty@@UAE@XZ @netimmerse/NiDitherProperty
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

							NiDitherProperty();

	void					SetDithering( bool dither );
	bool					GetDithering() const;

	// the dither property of objects without one
	static NiPointer<NiDitherProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiDitherProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	// the fields of the flags
	enum {
		DITHER_POS			= 0
	};
};

NiRegisterStream( NiDitherProperty );

/*
================
NiDitherProperty::GetType
================
*/
inline int NiDitherProperty::GetType() {
	return DITHER;
}

/*
================
NiDitherProperty::NiDitherProperty
================
*/
inline NiDitherProperty::NiDitherProperty() {
	SetDithering( false );
}

/*
================
NiDitherProperty::SetDithering
================
*/
inline void NiDitherProperty::SetDithering( bool dither ) {
	SetBit( dither, DITHER_POS );
}

/*
================
NiDitherProperty::GetDithering
================
*/
inline bool NiDitherProperty::GetDithering() const {
	return GetBit( DITHER_POS );
}

/*
================
NiDitherProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820D40 ?GetDefault@NiDitherProperty@@SA?AV?$NiPointer@VNiDitherProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiDitherProperty> NiDitherProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiDitherProperty::Type
================
*/
// FUNCTION: STBC 0x412720 ?Type@NiDitherProperty@@UAEHXZ @game/SetClass
inline int NiDitherProperty::Type() {
	return DITHER;
}

#endif /* !__NIDITHERPROPERTY_H__ */
