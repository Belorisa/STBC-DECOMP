/*
===============================================================================

	TGCondition.h

	Something that is true or false, watched by condition handlers: when
	the status changes, every handler's ConditionChanged is called. A
	condition belongs to its handlers: removing the last one deletes it.

	0x18 bytes, allocated from the pools.

	Evidence: the constructor (0x701020) calls TGObject's, stores the
	vtable 0x89677C (15 slots: TGObject's 12 and 3 of its own), clears
	the status, sets the active flag and makes room for one handler; the
	destructor (0x701120) frees the handler array. GetObjType returns 0x705,
	the type TGCondition::Cast (0x700FF0) checks. The SWIG wrappers
	TGCondition_* call slots 12 to 14 (SetStatus, SetActive, SetInactive),
	AddHandler (0x701180) and RemoveHandler (0x7011F0), and read GetStatus
	(0x08) and IsActive (0x09) inline. The class strings are "TGCondition",
	"_p_TGCondition" and "TGConditionPtr".

===============================================================================
*/

#ifndef __TGCONDITION_H__
#define __TGCONDITION_H__

#include "TGObject.h"

class TGConditionHandler;

// GetObjType's value for a TGCondition.
#define CT_TG_CONDITION		0x705

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class TGCondition : public TGObject {
public:
					TGCondition( long id = 0 );
	virtual			~TGCondition( void );

	// TGObject
	// FUNCTION: STBC 0x00701090 ?GetObjType@TGCondition@@UAEHXZ @game/TGCondition
	virtual int		GetObjType( void ) { return CT_TG_CONDITION; }
	// Derived classes inline it into their own IsTypeOf (ConditionScript's,
	// 0x442010).
	// FUNCTION: STBC 0x007010a0 ?IsTypeOf@TGCondition@@UAE_NH@Z @game/TGCondition
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TG_CONDITION ) {
			return true;
		}
		return TGObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00442f90 ?FixUpPointers@TGCondition@@UAE_NXZ @game/UtopiaModule
	virtual bool	FixUpPointers( void ) { return true; }
	// FUNCTION: STBC 0x00442fa0 ?PostFixUp@TGCondition@@UAEXXZ @game/UtopiaModule
	virtual void	PostFixUp( void ) {}
	// FUNCTION: STBC 0x007010c0 ?GetClassNameA@TGCondition@@UAEPADXZ @game/TGCondition
	virtual char *	GetClassName( void ) { return "TGCondition"; }
	// FUNCTION: STBC 0x007010d0 ?GetSwigTypeName@TGCondition@@UAEPADXZ @game/TGCondition
	virtual char *	GetSwigTypeName( void ) { return "_p_TGCondition"; }
	// FUNCTION: STBC 0x007010e0 ?GetPythonClassName@TGCondition@@UAEPADXZ @game/TGCondition
	virtual char *	GetPythonClassName( void ) { return "TGConditionPtr"; }

	// Tells every handler when the status changes.
	virtual void	SetStatus( bool status_ );
	// FUNCTION: STBC 0x48CBC0 ?SetActive@TGCondition@@UAEXXZ @game/OptimizedTorpsReady
	virtual void	SetActive( void ) { active = true; }
	// FUNCTION: STBC 0x48CBD0 ?SetInactive@TGCondition@@UAEXXZ @game/OptimizedTorpsReady
	virtual void	SetInactive( void ) { active = false; }

	static TGCondition *	Cast( TGObject * );
	void			AddHandler( TGConditionHandler *handler );
	// Deletes the condition when no handler is left.
	void			RemoveHandler( TGConditionHandler *handler );
	bool			GetStatus( void ) { return status; }
	bool			IsActive( void ) { return active; }

	// Saved games: every live condition, after the count; false when one
	// of them failed (invented names).
	static bool		SaveConditions( TGStream *stream );
	static bool		LoadConditions( TGStream *stream );

protected:
	bool			status;					// 0x08 (GetStatus)
	bool			active;					// 0x09 (IsActive)
	int				numHandlers;			// 0x0C
	int				maxHandlers;			// 0x10 the array's size; doubles when full
	TGConditionHandler **	handlers;		// 0x14 not owned; the handlers own the condition

	static const int	INITIAL_HANDLERS;	// the array's first size; retail keeps it at 0x896778, unread (invented name)
};

#endif /* !__TGCONDITION_H__ */
