/*
===============================================================================

	HullClass.h

	The ship's hull: a subsystem with no behaviour of its own beyond its
	type, its names and its handler table.

	0x88 bytes, ShipSubsystem's size: the scalar deleting destructor
	(0x560530) frees through the pool of that size.

	Evidence: the constructor (0x560470) calls ShipSubsystem's and stores
	the vtable 0x892C98 (ShipSubsystem's 30 slots; only the destructor,
	GetObjType, IsTypeOf, the class names and GetClassHandlers are
	overridden). GetObjType returns 0x8027, the type HullClass::Cast checks.

===============================================================================
*/

#ifndef __HULLCLASS_H__
#define __HULLCLASS_H__

#include "ShipSubsystem.h"

class TGObject;

// GetObjType's value for a HullClass.
#define CT_HULL_SUBSYSTEM			0x8027

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class HullClass : public ShipSubsystem {
public:
					HullClass( long id = 0 );
	virtual			~HullClass( void );

	// The SWIG wrapper HullClass_Create expands it.
	static HullClass *	Create( void ) { return new HullClass; }

	// TGObject
	// FUNCTION: STBC 0x00560490 ?GetObjType@HullClass@@UAEHXZ @game/HullClass
	virtual int		GetObjType( void ) { return CT_HULL_SUBSYSTEM; }
	// FUNCTION: STBC 0x005604a0 ?IsTypeOf@HullClass@@UAE_NH@Z @game/HullClass
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_HULL_SUBSYSTEM ) {
			return true;
		}
		return ShipSubsystem::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x005604f0 ?GetClassNameA@HullClass@@UAEPADXZ @game/HullClass
	virtual char *	GetClassName( void ) { return "HullClass"; }
	// FUNCTION: STBC 0x00560500 ?GetSwigTypeName@HullClass@@UAEPADXZ @game/HullClass
	virtual char *	GetSwigTypeName( void ) { return "_p_HullClass"; }
	// FUNCTION: STBC 0x00560510 ?GetPythonClassName@HullClass@@UAEPADXZ @game/HullClass
	virtual char *	GetPythonClassName( void ) { return "HullClassPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00560520 ?GetClassHandlers@HullClass@@UAEPAVTGEventHandlerTable@@XZ @game/HullClass
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	static HullClass *	Cast( TGObject * );

protected:
	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__HULLCLASS_H__ */
