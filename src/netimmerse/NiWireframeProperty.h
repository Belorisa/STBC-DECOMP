/*
===============================================================================

	NiWireframeProperty.h

	Wireframe or filled rendering: bit 0 of NiProperty's flags.

	Evidence: the vtable at 0x888960 (NiProperty's 14 slots, none added;
	Type returns 8); the creation function (0x810A80) allocates 0x18
	bytes, NiProperty's own size, and clears the flags; IsEqual (0x810B90)
	compares bit 0; the viewer strings name "m_bWireframe". The NiRTTI is
	0x9A27A8, named "NiWireframeProperty".

===============================================================================
*/

#ifndef __NIWIREFRAMEPROPERTY_H__
#define __NIWIREFRAMEPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x004164b0 ??_GNiWireframeProperty@@UAEPAXI@Z @game/SetClass
// FUNCTION: STBC 0x4164D0 ??1NiWireframeProperty@@UAE@XZ @game/SetClass
class NiWireframeProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x4164A0 ?GetRTTI@NiWireframeProperty@@UBEPBVNiRTTI@@XZ @game/SetClass
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiWireframeProperty );
public:

	/*
	================
	NiWireframeProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x89A724). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x00810b20 ??_GLinkRecord@NiWireframeProperty@@UAEPAXI@Z @netimmerse/NiWireframeProperty
	// FUNCTION: STBC 0x810B40 ??1LinkRecord@NiWireframeProperty@@UAE@XZ @netimmerse/NiWireframeProperty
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

													NiWireframeProperty();

	void					SetWireframe( bool wireframe );
	bool					GetWireframe() const;

	// the wireframe property of objects without one
	static NiPointer<NiWireframeProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiWireframeProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	// the fields of the flags
	enum {
		WIREFRAME_POS		= 0
	};
};

NiRegisterStream( NiWireframeProperty );

/*
================
NiWireframeProperty::GetType
================
*/
inline int NiWireframeProperty::GetType() {
	return WIREFRAME;
}

/*
================
NiWireframeProperty::NiWireframeProperty
================
*/
// FUNCTION: STBC 0x46C610 ??0NiWireframeProperty@@QAE@XZ @game/OBBRoot
inline NiWireframeProperty::NiWireframeProperty() {
	SetWireframe( false );
}

/*
================
NiWireframeProperty::SetWireframe
================
*/
inline void NiWireframeProperty::SetWireframe( bool wireframe ) {
	SetBit( wireframe, WIREFRAME_POS );
}

/*
================
NiWireframeProperty::GetWireframe
================
*/
inline bool NiWireframeProperty::GetWireframe() const {
	return GetBit( WIREFRAME_POS );
}

/*
================
NiWireframeProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820CE0 ?GetDefault@NiWireframeProperty@@SA?AV?$NiPointer@VNiWireframeProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiWireframeProperty> NiWireframeProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiWireframeProperty::Type
================
*/
// FUNCTION: STBC 0x416500 ?Type@NiWireframeProperty@@UAEHXZ @game/SetClass
inline int NiWireframeProperty::Type() {
	return WIREFRAME;
}

#endif /* !__NIWIREFRAMEPROPERTY_H__ */
