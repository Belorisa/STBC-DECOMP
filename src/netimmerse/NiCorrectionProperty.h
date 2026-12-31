/*
===============================================================================

	NiCorrectionProperty.h

	Gamma correction on or off: bit 0 of NiProperty's flags, set by
	default.

	Evidence: the vtable at 0x8999D4 (NiProperty's 14 slots, none added;
	Type, 0x7F9BD0, returns 1); CreateClone (0x7F9750) allocates 0x18
	bytes, NiProperty's own size, and sets the flags to 1; the viewer
	strings (0x7F9910) name "m_bCorrect", formatted from bit 0. The NiRTTI
	is 0x9A1ED0, named "NiCorrectionProperty".

===============================================================================
*/

#ifndef __NICORRECTIONPROPERTY_H__
#define __NICORRECTIONPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x007f9b90 ??_GNiCorrectionProperty@@UAEPAXI@Z @netimmerse/NiCorrectionProperty
// FUNCTION: STBC 0x7F9BB0 ??1NiCorrectionProperty@@UAE@XZ @netimmerse/NiCorrectionProperty
class NiCorrectionProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x7F9B80 ?GetRTTI@NiCorrectionProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiCorrectionProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiCorrectionProperty );
public:

	/*
	================
	NiCorrectionProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899A0C). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x007f9870 ??_GLinkRecord@NiCorrectionProperty@@UAEPAXI@Z @netimmerse/NiCorrectionProperty
	// FUNCTION: STBC 0x7F9890 ??1LinkRecord@NiCorrectionProperty@@UAE@XZ @netimmerse/NiCorrectionProperty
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

							NiCorrectionProperty();

	void					SetCorrect( bool correct );
	bool					GetCorrect() const;

	// the correction property of objects without one
	static NiPointer<NiCorrectionProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiCorrectionProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	// the fields of the flags
	enum {
		CORRECT_POS			= 0
	};
};

NiRegisterStream( NiCorrectionProperty );

/*
================
NiCorrectionProperty::GetType
================
*/
inline int NiCorrectionProperty::GetType() {
	return CORRECTION;
}

/*
================
NiCorrectionProperty::NiCorrectionProperty
================
*/
inline NiCorrectionProperty::NiCorrectionProperty() {
	SetCorrect( true );
}

/*
================
NiCorrectionProperty::SetCorrect
================
*/
inline void NiCorrectionProperty::SetCorrect( bool correct ) {
	SetBit( correct, CORRECT_POS );
}

/*
================
NiCorrectionProperty::GetCorrect
================
*/
inline bool NiCorrectionProperty::GetCorrect() const {
	return GetBit( CORRECT_POS );
}

/*
================
NiCorrectionProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820B90 ?GetDefault@NiCorrectionProperty@@SA?AV?$NiPointer@VNiCorrectionProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiCorrectionProperty> NiCorrectionProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiCorrectionProperty::Type
================
*/
// FUNCTION: STBC 0x7F9BD0 ?Type@NiCorrectionProperty@@UAEHXZ @netimmerse/NiCorrectionProperty
inline int NiCorrectionProperty::Type() {
	return CORRECTION;
}

#endif /* !__NICORRECTIONPROPERTY_H__ */
