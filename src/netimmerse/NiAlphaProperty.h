/*
===============================================================================

	NiAlphaProperty.h

	Alpha blending and alpha testing: the blend factors, the test function
	and the test reference, packed in NiProperty's flags.

	Evidence: the vtable at 0x888A08 (NiProperty's 14 slots, none added;
	Type returns 0); the creation function (0x7EC3C0) allocates 0x1C
	bytes; the constructor sets source SRCALPHA in bits 1-4, destination
	INVSRCALPHA in bits 5-8 (flags 0xEC) and clears the test reference, a
	byte at 0x18; IsEqual (0x7EC540) compares bit 0, bits 1-4, bits 5-8,
	bit 9, bits 10-12 and the reference; the viewer strings name
	"m_bAlpha", "m_srcBlend", "m_destBlend" and the eleven ALPHA_ modes.
	The renderer reads the test enable (0x200) and the test function
	(bits 10-12). The NiRTTI is 0x9A1A10, named "NiAlphaProperty".

===============================================================================
*/

#ifndef __NIALPHAPROPERTY_H__
#define __NIALPHAPROPERTY_H__

#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x40DB70 ??_GNiAlphaProperty@@UAEPAXI@Z @game/SetClass
// FUNCTION: STBC 0x40DB90 ??1NiAlphaProperty@@UAE@XZ @game/SetClass
class NiAlphaProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x40DB60 ?GetRTTI@NiAlphaProperty@@UBEPBVNiRTTI@@XZ @game/SetClass
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiAlphaProperty );
public:

	/*
	================
	NiAlphaProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899120). The class name is DamageTool.exe's.

	Evidence: CreateFromStream (0x7EC3C0) clears the three link IDs before it
	stores the vptr, the order a derived class's inline constructor leaves.
	================
	*/
	// FUNCTION: STBC 0x007ec490 ??_GLinkRecord@NiAlphaProperty@@UAEPAXI@Z @netimmerse/NiAlphaProperty
	// FUNCTION: STBC 0x7EC4B0 ??1LinkRecord@NiAlphaProperty@@UAE@XZ @netimmerse/NiAlphaProperty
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

	// the blend factors, as the viewer strings name them
	enum AlphaFunction {
		ALPHA_ONE,
		ALPHA_ZERO,
		ALPHA_SRCCOLOR,
		ALPHA_INVSRCCOLOR,
		ALPHA_DESTCOLOR,
		ALPHA_INVDESTCOLOR,
		ALPHA_SRCALPHA,
		ALPHA_INVSRCALPHA,
		ALPHA_DESTALPHA,
		ALPHA_INVDESTALPHA,
		ALPHA_SRCALPHASAT,
		ALPHA_MAX_MODES
	};

	// the alpha test functions (Gamebryo lineage names), in the order of
	// D3DRenderState's table of D3D comparisons
	enum TestFunction {
		TEST_ALWAYS,
		TEST_LESS,
		TEST_EQUAL,
		TEST_LESSEQUAL,
		TEST_GREATER,
		TEST_NOTEQUAL,
		TEST_GREATEREQUAL,
		TEST_NEVER,
		TEST_MAX_MODES
	};

							// FUNCTION: STBC 0x500970 ??0NiAlphaProperty@@QAE@XZ @game/MapWindow
							NiAlphaProperty() {
								SetAlphaBlending( false );
								SetSrcBlendMode( ALPHA_SRCALPHA );
								SetDestBlendMode( ALPHA_INVSRCALPHA );
								SetAlphaTesting( false );
								SetTestMode( TEST_ALWAYS );
								SetTestRef( 0 );
							}

	void					SetAlphaBlending( bool blend );
	bool					GetAlphaBlending() const;
	void					SetSrcBlendMode( AlphaFunction mode );
	AlphaFunction			GetSrcBlendMode() const;
	void					SetDestBlendMode( AlphaFunction mode );
	AlphaFunction			GetDestBlendMode() const;
	void					SetAlphaTesting( bool test );
	bool					GetAlphaTesting() const;
	// the getter returns the enumeration (AnimOnly.exe 0x42C810)
	void					SetTestMode( TestFunction mode );
	TestFunction			GetTestMode() const;
	// objects drawn with the property skip the alpha sorter (Gamebryo
	// lineage name; NiAlphaAccumulator's RegisterObject tests it)
	void					SetNoSorter( bool noSorter );
	bool					GetNoSorter() const;
	void					SetTestRef( unsigned char ref );
	unsigned char			GetTestRef() const;

	// the alpha property of objects without one
	static NiPointer<NiAlphaProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiAlphaProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

public:
	// "<prefix> = ALPHA_..." in a new string that the caller deletes
	static char *			GetViewerString( const char *prefix, AlphaFunction mode );
protected:

	// the fields of the flags
	enum {
		ALPHA_BLEND_POS		= 0,
		SRC_BLEND_MASK		= 0x000F,
		SRC_BLEND_POS		= 1,
		DEST_BLEND_MASK		= 0x000F,
		DEST_BLEND_POS		= 5,
		TEST_ENABLE_POS		= 9,
		TEST_FUNC_MASK		= 0x0007,
		TEST_FUNC_POS		= 10,
		NO_SORTER_POS		= 13
	};

	unsigned char			testRef;	// the alpha test reference
};

NiRegisterStream( NiAlphaProperty );

/*
================
NiAlphaProperty::GetType
================
*/
inline int NiAlphaProperty::GetType() {
	return ALPHA;
}

/*
================
NiAlphaProperty::SetAlphaBlending
================
*/
inline void NiAlphaProperty::SetAlphaBlending( bool blend ) {
	SetBit( blend, ALPHA_BLEND_POS );
}

/*
================
NiAlphaProperty::GetAlphaBlending
================
*/
inline bool NiAlphaProperty::GetAlphaBlending() const {
	return GetBit( ALPHA_BLEND_POS );
}

/*
================
NiAlphaProperty::SetSrcBlendMode
================
*/
inline void NiAlphaProperty::SetSrcBlendMode( AlphaFunction mode ) {
	SetField( (unsigned short)mode, SRC_BLEND_MASK, SRC_BLEND_POS );
}

/*
================
NiAlphaProperty::GetSrcBlendMode
================
*/
inline NiAlphaProperty::AlphaFunction NiAlphaProperty::GetSrcBlendMode() const {
	return (AlphaFunction)GetField( SRC_BLEND_MASK, SRC_BLEND_POS );
}

/*
================
NiAlphaProperty::SetDestBlendMode
================
*/
inline void NiAlphaProperty::SetDestBlendMode( AlphaFunction mode ) {
	SetField( (unsigned short)mode, DEST_BLEND_MASK, DEST_BLEND_POS );
}

/*
================
NiAlphaProperty::GetDestBlendMode
================
*/
inline NiAlphaProperty::AlphaFunction NiAlphaProperty::GetDestBlendMode() const {
	return (AlphaFunction)GetField( DEST_BLEND_MASK, DEST_BLEND_POS );
}

/*
================
NiAlphaProperty::SetAlphaTesting
================
*/
inline void NiAlphaProperty::SetAlphaTesting( bool test ) {
	SetBit( test, TEST_ENABLE_POS );
}

/*
================
NiAlphaProperty::GetAlphaTesting
================
*/
inline bool NiAlphaProperty::GetAlphaTesting() const {
	return GetBit( TEST_ENABLE_POS );
}

/*
================
NiAlphaProperty::SetTestMode
================
*/
inline void NiAlphaProperty::SetTestMode( TestFunction mode ) {
	SetField( (unsigned short)mode, TEST_FUNC_MASK, TEST_FUNC_POS );
}

/*
================
NiAlphaProperty::GetTestMode
================
*/
inline NiAlphaProperty::TestFunction NiAlphaProperty::GetTestMode() const {
	return (TestFunction)GetField( TEST_FUNC_MASK, TEST_FUNC_POS );
}

/*
================
NiAlphaProperty::SetNoSorter
================
*/
inline void NiAlphaProperty::SetNoSorter( bool noSorter ) {
	SetBit( noSorter, NO_SORTER_POS );
}

/*
================
NiAlphaProperty::GetNoSorter
================
*/
inline bool NiAlphaProperty::GetNoSorter() const {
	return GetBit( NO_SORTER_POS );
}

/*
================
NiAlphaProperty::SetTestRef
================
*/
inline void NiAlphaProperty::SetTestRef( unsigned char ref ) {
	testRef = ref;
}

/*
================
NiAlphaProperty::GetTestRef
================
*/
inline unsigned char NiAlphaProperty::GetTestRef() const {
	return testRef;
}

/*
================
NiAlphaProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820B60 ?GetDefault@NiAlphaProperty@@SA?AV?$NiPointer@VNiAlphaProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiAlphaProperty> NiAlphaProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiAlphaProperty::Type
================
*/
// FUNCTION: STBC 0x40DBA0 ?Type@NiAlphaProperty@@UAEHXZ @game/SetClass
inline int NiAlphaProperty::Type() {
	return ALPHA;
}

#endif /* !__NIALPHAPROPERTY_H__ */
