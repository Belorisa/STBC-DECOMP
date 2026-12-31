/*
===============================================================================

	NiSpecularProperty.h

	Specular lighting on or off: bit 0 of NiProperty's flags.

	Evidence: the vtable at 0x8949E4 (NiProperty's 14 slots, none added;
	Type returns 12); the creation function (0x806720) allocates 0x18
	bytes, NiProperty's own size, and clears the flags; IsEqual (0x806830)
	compares bit 0; the viewer strings name "m_bSpec". The NiRTTI is
	0x9A23B0, named "NiSpecularProperty".

===============================================================================
*/

#ifndef __NISPECULARPROPERTY_H__
#define __NISPECULARPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0066ef60 ??_GNiSpecularProperty@@UAEPAXI@Z @game/CharacterClass
// FUNCTION: STBC 0x66EF80 ??1NiSpecularProperty@@UAE@XZ @game/CharacterClass
class NiSpecularProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x66EF50 ?GetRTTI@NiSpecularProperty@@UBEPBVNiRTTI@@XZ @game/CharacterClass
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiSpecularProperty );
public:

	/*
	================
	NiSpecularProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x89A0D0). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x008067c0 ??_GLinkRecord@NiSpecularProperty@@UAEPAXI@Z @netimmerse/NiSpecularProperty
	// FUNCTION: STBC 0x8067E0 ??1LinkRecord@NiSpecularProperty@@UAE@XZ @netimmerse/NiSpecularProperty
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

							NiSpecularProperty();

	void					SetSpecular( bool specular );
	bool					GetSpecular() const;

	// the specular property of objects without one
	static NiPointer<NiSpecularProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiSpecularProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	// the fields of the flags
	enum {
		SPECULAR_POS		= 0
	};
};

NiRegisterStream( NiSpecularProperty );

/*
================
NiSpecularProperty::GetType
================
*/
inline int NiSpecularProperty::GetType() {
	return SPECULAR;
}

/*
================
NiSpecularProperty::NiSpecularProperty
================
*/
inline NiSpecularProperty::NiSpecularProperty() {
	SetSpecular( false );
}

/*
================
NiSpecularProperty::SetSpecular
================
*/
inline void NiSpecularProperty::SetSpecular( bool specular ) {
	SetBit( specular, SPECULAR_POS );
}

/*
================
NiSpecularProperty::GetSpecular
================
*/
inline bool NiSpecularProperty::GetSpecular() const {
	return GetBit( SPECULAR_POS );
}

/*
================
NiSpecularProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820DA0 ?GetDefault@NiSpecularProperty@@SA?AV?$NiPointer@VNiSpecularProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiSpecularProperty> NiSpecularProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiSpecularProperty::Type
================
*/
// FUNCTION: STBC 0x66EFB0 ?Type@NiSpecularProperty@@UAEHXZ @game/CharacterClass
inline int NiSpecularProperty::Type() {
	return SPECULAR;
}

#endif /* !__NISPECULARPROPERTY_H__ */
