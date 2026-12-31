/*
===============================================================================

	NiZBufferProperty.h

	The depth buffer: the depth test (bit 0 of NiProperty's flags) and depth
	writes (bit 1), both off by default.

	Evidence: the vtable at 0x888A40 (NiProperty's 14 slots, none added;
	Type returns 9); the creation function (0x8111A0) allocates 0x18
	bytes, NiProperty's own size, and clears the flags; IsEqual (0x8112B0)
	compares bits 0 and 1; the viewer strings name "m_bZTest" and
	"m_bZWrite". The NiRTTI is
	0x9A27E8, named "NiZBufferProperty".

===============================================================================
*/

#ifndef __NIZBUFFERPROPERTY_H__
#define __NIZBUFFERPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x416520 ??_GNiZBufferProperty@@UAEPAXI@Z @game/SetClass
// FUNCTION: STBC 0x416540 ??1NiZBufferProperty@@UAE@XZ @game/SetClass
class NiZBufferProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x416510 ?GetRTTI@NiZBufferProperty@@UBEPBVNiRTTI@@XZ @game/SetClass
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiZBufferProperty );
public:

	/*
	================
	NiZBufferProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x89A728). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x00811240 ??_GLinkRecord@NiZBufferProperty@@UAEPAXI@Z @netimmerse/NiZBufferProperty
	// FUNCTION: STBC 0x811260 ??1LinkRecord@NiZBufferProperty@@UAE@XZ @netimmerse/NiZBufferProperty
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

							NiZBufferProperty() {
								SetZBufferTest( false );
								SetZBufferWrite( false );
							}

	void					SetZBufferTest( bool test );
	bool					GetZBufferTest() const;
	void					SetZBufferWrite( bool write );
	bool					GetZBufferWrite() const;

	// the zbuffer property of objects without one
	static NiPointer<NiZBufferProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiZBufferProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	// the fields of the flags
	enum {
		ZBUFFER_TEST_POS	= 0,
		ZBUFFER_WRITE_POS	= 1
	};
};

NiRegisterStream( NiZBufferProperty );

/*
================
NiZBufferProperty::GetType
================
*/
inline int NiZBufferProperty::GetType() {
	return ZBUFFER;
}

/*
================
NiZBufferProperty::SetZBufferTest
================
*/
inline void NiZBufferProperty::SetZBufferTest( bool test ) {
	SetBit( test, ZBUFFER_TEST_POS );
}

/*
================
NiZBufferProperty::GetZBufferTest
================
*/
inline bool NiZBufferProperty::GetZBufferTest() const {
	return GetBit( ZBUFFER_TEST_POS );
}

/*
================
NiZBufferProperty::SetZBufferWrite
================
*/
inline void NiZBufferProperty::SetZBufferWrite( bool write ) {
	SetBit( write, ZBUFFER_WRITE_POS );
}

/*
================
NiZBufferProperty::GetZBufferWrite
================
*/
inline bool NiZBufferProperty::GetZBufferWrite() const {
	return GetBit( ZBUFFER_WRITE_POS );
}

/*
================
NiZBufferProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820D10 ?GetDefault@NiZBufferProperty@@SA?AV?$NiPointer@VNiZBufferProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiZBufferProperty> NiZBufferProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiZBufferProperty::Type
================
*/
// FUNCTION: STBC 0x416570 ?Type@NiZBufferProperty@@UAEHXZ @game/SetClass
inline int NiZBufferProperty::Type() {
	return ZBUFFER;
}

#endif /* !__NIZBUFFERPROPERTY_H__ */
