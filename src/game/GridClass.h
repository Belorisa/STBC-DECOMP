/*
===============================================================================

	GridClass.h

	The members of GridClass that the SWIG wrappers GridClass_* call. Only what the
	wrappers prove is declared: no data members and no virtual functions yet.

===============================================================================
*/

#ifndef __GRIDCLASS_H__
#define __GRIDCLASS_H__

#include "ObjectClass.h"

#include "TGPoint3.h"
class SetClass;
class NiLines;

// GetObjType's value for a GridClass (the type the set's class lookups check).
#define CT_GRID		0x80E2

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// Evidence: Create (0x498F80) allocates 0x70 bytes from the pool and calls
// the constructor 0x498E20, which stores the vtable 0x88C304 (ObjectClass's
// 67 slots) after ObjectClass's constructor; the deleting destructor
// 0x498F40 frees through the pool of that size.
// FUNCTION: STBC 0x00498f40 ??_GGridClass@@UAEPAXI@Z @game/GridClass
class GridClass : public ObjectClass {
public:
					GridClass( long id = 0 );
	virtual			~GridClass( void );

	// TGObject
	// FUNCTION: STBC 0x00498e90 ?GetObjType@GridClass@@UAEHXZ @game/GridClass
	virtual int		GetObjType( void ) { return CT_GRID; }
	// FUNCTION: STBC 0x00498ea0 ?IsTypeOf@GridClass@@UAE_NH@Z @game/GridClass
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_GRID ) {
			return true;
		}
		return ObjectClass::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00498f00 ?GetClassNameA@GridClass@@UAEPADXZ @game/GridClass
	virtual char *	GetClassName( void ) { return "GridClass"; }
	// FUNCTION: STBC 0x00498f10 ?GetSwigTypeName@GridClass@@UAEPADXZ @game/GridClass
	virtual char *	GetSwigTypeName( void ) { return "_p_GridClass"; }
	// FUNCTION: STBC 0x00498f20 ?GetPythonClassName@GridClass@@UAEPADXZ @game/GridClass
	virtual char *	GetPythonClassName( void ) { return "GridClassPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00498f30 ?GetClassHandlers@GridClass@@UAEPAVTGEventHandlerTable@@XZ @game/GridClass
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// BaseObjectClass
	virtual void	Update( float time );
	virtual void	AddToSet( SetClass *set );
	virtual void	RemoveFromSet( SetClass *set );

	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }
	int	GetStep( void ) { return step; }
	int	GetLineLength( void ) { return lineLength; }
	void	SetStep( int step_ ) { step = step_; }
	void	SetLineLength( int lineLength_ ) { lineLength = lineLength_; }
	static GridClass *	Create( void );
	void	UpdatePosition( NiPoint3 * );
	static GridClass *	GetObject( SetClass *, char * );
	static int	GetNumClassObjects( SetClass * );
	// the grid with the ID in the set, or in any set when the set is NULL
	// (invented name, as its family's SWIG-named AsteroidField::GetObjectByID)
	static GridClass *	GetObjectByID( SetClass *, long id );
	// the set's grids and their number (invented name, as
	// Backdrop::GetClassObjects)
	static GridClass **	GetClassObjects( SetClass *set, int *count );
	// Where the ray from the origin along the direction meets the grid's plane
	// (its rotation's third column is the normal); the placement editor drops
	// waypoints there (0x499590; name invented: the scripts' overload below
	// takes TGPoint3s, so this one can't share its name without a cast there)
	NiPoint3	GetPlaneIntersection( NiPoint3 origin, NiPoint3 direction );
	// The same for the scripts (the SWIG wrapper GridClass_GetIntersectionPoint).
	// FUNCTION: STBC 0x006390a0 ?GetIntersectionPoint@GridClass@@QAE?AVTGPoint3@@V2@0@Z @game/AppWrap
	TGPoint3	GetIntersectionPoint( TGPoint3 origin, TGPoint3 direction ) { return GetPlaneIntersection( origin, direction ); }
protected:
	// Builds the grid's lines: 125 pairs of lines lineLength long, step
	// apart along both axes, white and untextured, as the object's model
	// (Create and UnSerialize call it; 0x498FD0; name invented, after
	// GetLines).
	void			CreateLines( void );
	// the object's model as NiLines, or NULL (0x4993C0; invented name)
	NiLines *		GetLines( void );

	int				lineLength;				// 0x68 (GridClass_SetLineLength)
	int				step;					// 0x6C (GridClass_SetStep)
	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__GRIDCLASS_H__ */
