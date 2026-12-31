/*
===============================================================================

	TGAttrObject.h

	An object with named numeric attributes: floats keyed by an AttrType,
	kept in a TGAttrTable created on the first SetAttrValue. The Int
	accessors store an int's bits in the float.

	0x0C bytes. Evidence: the constructor (0x6F31A0) calls TGObject's and
	stores the vtable 0x8962F4 (19 slots); GetObjType returns 3. The
	attribute method names are those of the TGAttrObject_* wrappers, which
	call slots 12-18.

===============================================================================
*/

#ifndef __TGATTROBJECT_H__
#define __TGATTROBJECT_H__

#include "TGObject.h"
#include "TGAttrTable.h"

// GetObjType's value for a TGAttrObject.
#define TGATTROBJECT_TYPE		3

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x006f3240 ??_GTGAttrObject@@UAEPAXI@Z @game/TGAttrObject
class TGAttrObject : public TGObject {
public:
					TGAttrObject( long id = 0 );
	virtual			~TGAttrObject( void );

	// TGObject
	// FUNCTION: STBC 0x006f31c0 ?GetObjType@TGAttrObject@@UAEHXZ @game/TGAttrObject
	virtual int		GetObjType( void ) { return TGATTROBJECT_TYPE; }
	// TGTemplatedAttrObject inlines it into its own.
	// FUNCTION: STBC 0x006f31d0 ?IsTypeOf@TGAttrObject@@UAE_NH@Z @game/TGAttrObject
	virtual bool	IsTypeOf( int type ) {
		if ( type == TGATTROBJECT_TYPE ) {
			return true;
		}
		return TGObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x006f31f0 ?GetClassNameA@TGAttrObject@@UAEPADXZ @game/TGAttrObject
	virtual char *	GetClassName( void ) { return "TGAttrObject"; }
	// FUNCTION: STBC 0x006f3200 ?GetSwigTypeName@TGAttrObject@@UAEPADXZ @game/TGAttrObject
	virtual char *	GetSwigTypeName( void ) { return "_p_TGAttrObject"; }
	// FUNCTION: STBC 0x006f3210 ?GetPythonClassName@TGAttrObject@@UAEPADXZ @game/TGAttrObject
	virtual char *	GetPythonClassName( void ) { return "TGAttrObjectPtr"; }
	// An attribute object holds no pointers to fix up.
	// FUNCTION: STBC 0x006f3220 ?FixUpPointers@TGAttrObject@@UAE_NXZ @game/TGAttrObject
	virtual bool	FixUpPointers( void ) { return true; }
	// FUNCTION: STBC 0x006f3230 ?PostFixUp@TGAttrObject@@UAEXXZ @game/TGAttrObject
	virtual void	PostFixUp( void ) {}

	virtual bool	LookupAttrValue( AttrType type, float *value );
	virtual float	GetAttrValue( AttrType type );
	virtual bool	SetAttrValue( AttrType type, float value );
	virtual bool	RemoveAttr( AttrType type );
	virtual bool	LookupAttrInt( AttrType type, int *value );
	virtual int		GetAttrInt( AttrType type );
	virtual bool	SetAttrInt( AttrType type, int value );

protected:
	TGAttrTable *	attributes;				// 0x08 NULL until the first SetAttrValue or UnSerialize
};

#endif /* !__TGATTROBJECT_H__ */
