/*
===============================================================================

	NiStencilProperty.h

	The stencil test: enable, function, reference and mask, and the actions
	on stencil failure, depth failure and pass.

	Evidence: the vtable at 0x89A178 (NiProperty's 14 slots, none added;
	Type returns 14); CreateClone (0x807830) allocates 0x34 bytes and
	the constructor sets the bool at 0x18 false, the function at 0x1C to 4,
	the reference at 0x20 to 0, the mask at 0x24 to 0xFFFFFFFF and the
	actions at 0x28, 0x2C and 0x30 to 0, 0 and 3; the renderer indexes its
	Direct3D tables with the function (NEVER .. ALWAYS, 0-7) and the
	actions. The NiRTTI is 0x9A2438, named "NiStencilProperty". The enum
	names follow the Gamebryo lineage, whose defaults (TEST_GREATER,
	ACTION_KEEP, ACTION_INCREMENT) are these.

===============================================================================
*/

#ifndef __NISTENCILPROPERTY_H__
#define __NISTENCILPROPERTY_H__

#include "NiBool.h"
#include "NiProperty.h"
#include "NiStreamMacros.h"

class NiStencilProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x808150 ?GetRTTI@NiStencilProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiStencilProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiStencilProperty );
public:

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual int				Type();
	static int				GetType();

	enum TestFunc {
		TEST_NEVER,
		TEST_LESS,
		TEST_EQUAL,
		TEST_LESSEQUAL,
		TEST_GREATER,
		TEST_NOTEQUAL,
		TEST_GREATEREQUAL,
		TEST_ALWAYS,
		TEST_MAX
	};

	enum Action {
		ACTION_KEEP,
		ACTION_ZERO,
		ACTION_REPLACE,
		ACTION_INCREMENT,
		ACTION_DECREMENT,
		ACTION_INVERT,
		ACTION_MAX
	};

							NiStencilProperty() {
								enable = false;
								function = TEST_GREATER;
								reference = 0;
								mask = 0xFFFFFFFF;
								failAction = ACTION_KEEP;
								zFailAction = ACTION_KEEP;
								passAction = ACTION_INCREMENT;
							}
							// written out: it stores the vptr (0x808190), which the
							// compiler's own destructor would not
	virtual					~NiStencilProperty();

	// accessors (Gamebryo lineage names)
	NiBool					GetStencilOn() const;
	TestFunc				GetStencilFunction() const;
	unsigned int			GetStencilReference() const;
	unsigned int			GetStencilMask() const;
	Action					GetStencilFailAction() const;
	Action					GetStencilPassZFailAction() const;
	Action					GetStencilPassAction() const;

	// the stencil property of objects without one
	static NiPointer<NiStencilProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiStencilProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

	// "prefix = TEST_..." and "prefix = ACTION_..." in a new block
	static char *			GetViewerString( const char *prefix, TestFunc function );
	static char *			GetViewerString( const char *prefix, Action action );

protected:
	NiBool					enable;
	TestFunc				function;
	unsigned int			reference;
	unsigned int			mask;
	Action					failAction;		// the stencil test fails
	Action					zFailAction;	// the stencil test passes, the depth test fails
	Action					passAction;		// both pass
};

NiRegisterStream( NiStencilProperty );

/*
================
NiStencilProperty::GetType
================
*/
inline int NiStencilProperty::GetType() {
	return STENCIL;
}

/*
================
NiStencilProperty::~NiStencilProperty
================
*/
// FUNCTION: STBC 0x808160 ??_GNiStencilProperty@@UAEPAXI@Z @netimmerse/NiStencilProperty
// FUNCTION: STBC 0x808190 ??1NiStencilProperty@@UAE@XZ @netimmerse/NiStencilProperty
inline NiStencilProperty::~NiStencilProperty() {
}

/*
================
NiStencilProperty::GetStencilOn
================
*/
inline NiBool NiStencilProperty::GetStencilOn() const {
	return enable;
}

/*
================
NiStencilProperty::GetStencilFunction
================
*/
inline NiStencilProperty::TestFunc NiStencilProperty::GetStencilFunction() const {
	return function;
}

/*
================
NiStencilProperty::GetStencilReference
================
*/
inline unsigned int NiStencilProperty::GetStencilReference() const {
	return reference;
}

/*
================
NiStencilProperty::GetStencilMask
================
*/
inline unsigned int NiStencilProperty::GetStencilMask() const {
	return mask;
}

/*
================
NiStencilProperty::GetStencilFailAction
================
*/
inline NiStencilProperty::Action NiStencilProperty::GetStencilFailAction() const {
	return failAction;
}

/*
================
NiStencilProperty::GetStencilPassZFailAction
================
*/
inline NiStencilProperty::Action NiStencilProperty::GetStencilPassZFailAction() const {
	return zFailAction;
}

/*
================
NiStencilProperty::GetStencilPassAction
================
*/
inline NiStencilProperty::Action NiStencilProperty::GetStencilPassAction() const {
	return passAction;
}

/*
================
NiStencilProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820DE0 ?GetDefault@NiStencilProperty@@SA?AV?$NiPointer@VNiStencilProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiStencilProperty> NiStencilProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiStencilProperty::Type
================
*/
// FUNCTION: STBC 0x8081A0 ?Type@NiStencilProperty@@UAEHXZ @netimmerse/NiStencilProperty
inline int NiStencilProperty::Type() {
	return STENCIL;
}

#endif /* !__NISTENCILPROPERTY_H__ */
