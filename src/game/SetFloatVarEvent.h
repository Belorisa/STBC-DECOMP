/*
===============================================================================

	SetFloatVarEvent.h

	An event that carries a float variable's scope, name and value.

	0x34 bytes. Evidence: the class strings "SetFloatVarEvent",
	"_p_SetFloatVarEvent" and "SetFloatVarEventPtr"; the constructor
	(0x448D60) calls TGEvent's, stores the vtable 0x88B61C (15 slots: the
	destructor, GetObjType, IsTypeOf, the class strings and Copy
	overridden) and clears 0x28-0x30; GetObjType returns 0x8121; the
	destructor (0x448D90) frees both strings; the SWIG wrappers
	SetFloatVarEvent_* name the accessors.

===============================================================================
*/

#ifndef __SETFLOATVAREVENT_H__
#define __SETFLOATVAREVENT_H__

#include "TGEvent.h"

// GetObjType's value for a SetFloatVarEvent.
#define CT_SET_FLOAT_VAR_EVENT	0x8121

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x00448d30 ??_GSetFloatVarEvent@@UAEPAXI@Z @game/SetFloatVarEvent
class SetFloatVarEvent : public TGEvent {
public:
					SetFloatVarEvent( void );
					SetFloatVarEvent( long id );	// the loader's: the stream fills the members
	virtual			~SetFloatVarEvent( void );

	// TGObject
	// FUNCTION: STBC 0x00448cc0 ?GetObjType@SetFloatVarEvent@@UAEHXZ @game/SetFloatVarEvent
	virtual int		GetObjType( void ) { return CT_SET_FLOAT_VAR_EVENT; }
	// FUNCTION: STBC 0x00448cd0 ?IsTypeOf@SetFloatVarEvent@@UAE_NH@Z @game/SetFloatVarEvent
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SET_FLOAT_VAR_EVENT ) {
			return true;
		}
		return TGEvent::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x00448d00 ?GetClassNameA@SetFloatVarEvent@@UAEPADXZ @game/SetFloatVarEvent
	virtual char *	GetClassName( void ) { return "SetFloatVarEvent"; }
	// FUNCTION: STBC 0x00448d10 ?GetSwigTypeName@SetFloatVarEvent@@UAEPADXZ @game/SetFloatVarEvent
	virtual char *	GetSwigTypeName( void ) { return "_p_SetFloatVarEvent"; }
	// FUNCTION: STBC 0x00448d20 ?GetPythonClassName@SetFloatVarEvent@@UAEPADXZ @game/SetFloatVarEvent
	virtual char *	GetPythonClassName( void ) { return "SetFloatVarEventPtr"; }

	// TGEvent
	virtual bool	Copy( TGEvent *event );

	char *	GetName( void ) { return name; }
	char *	GetScope( void ) { return scope; }
	float	GetValue( void ) { return value; }
	void	SetValue( float value_ ) { value = value_; }

	static SetFloatVarEvent *	Create( void ) { return new SetFloatVarEvent; }	// the SWIG wrapper SetFloatVarEvent_Create expands it

	void	SetScope( char * );
	void	SetName( char * );

protected:
	char *			scope;			// 0x28 owned; SetScope's text (invented name)
	char *			name;			// 0x2C owned; SetName's text (invented name)
	float			value;			// 0x30 SetFloatVarEvent_GetValue reads it
};

#endif /* !__SETFLOATVAREVENT_H__ */
