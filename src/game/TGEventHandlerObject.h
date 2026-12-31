/*
===============================================================================

	TGEventHandlerObject.h

	An attribute object that receives events: ProcessEvent hands an event to
	the handlers registered for its type, first the object's own (created on
	first use) and then those of its class.

	0x14 bytes. Evidence: the constructor (0x6D8F90) calls
	TGTemplatedAttrObject's, stores the vtable 0x896044 (21 slots) and clears
	the handler table at 0x10; GetObjType returns 0x102, the type
	TGEventHandlerObject::Cast checks. Slot 20 is ProcessEvent (the SWIG
	wrapper TGEventHandlerObject_ProcessEvent); slot 19 returns the class's
	static handler table (0x998558), which the tables of the object's own
	handlers take as their parent. DeleteMeStage1 and DeleteMeStage2 are
	named by the strings they are registered under. The SWIG variables
	ANY_TARGET and INVALID_DESTINATION are defined in this unit, and so is
	the array of the class tables (0x998728, built by the dynamic
	initialiser 0x6D9F90 with one element growing by one): each module, as
	it registers its classes, gives every class table its parent's table
	and appends it to the array.

===============================================================================
*/

#ifndef __TGEVENTHANDLEROBJECT_H__
#define __TGEVENTHANDLEROBJECT_H__

#include "TGTemplatedAttrObject.h"
#include "NiTArray.h"

class TGEvent;
class TGObject;
class TGHandler;
class TGEventHandlerTable;

// GetObjType's value for a TGEventHandlerObject.
#define CT_TGEVENTHANDLEROBJECT	0x102

// The event types of the two stages of deleting an event handler: the
// first posts the second, whose handler deletes the object (the App
// module's SWIG constants of these names).
#define ET_DELETE_OBJECT_PUBLIC		1
#define ET_DELETE_OBJECT_PRIVATE	2

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x006d9030 ??_GTGEventHandlerObject@@UAEPAXI@Z @game/TGEventHandlerObject
class TGEventHandlerObject : public TGTemplatedAttrObject {
public:
					TGEventHandlerObject( long id = 0 );
	virtual			~TGEventHandlerObject( void );

	// TGObject
	// FUNCTION: STBC 0x006d8fb0 ?GetObjType@TGEventHandlerObject@@UAEHXZ @game/TGEventHandlerObject
	virtual int		GetObjType( void ) { return CT_TGEVENTHANDLEROBJECT; }
	// FUNCTION: STBC 0x006d8fc0 ?IsTypeOf@TGEventHandlerObject@@UAE_NH@Z @game/TGEventHandlerObject
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TGEVENTHANDLEROBJECT ) {
			return true;
		}
		return TGTemplatedAttrObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x006d8ff0 ?GetClassNameA@TGEventHandlerObject@@UAEPADXZ @game/TGEventHandlerObject
	virtual char *	GetClassName( void ) { return "TGEventHandlerObject"; }
	// FUNCTION: STBC 0x006d9000 ?GetSwigTypeName@TGEventHandlerObject@@UAEPADXZ @game/TGEventHandlerObject
	virtual char *	GetSwigTypeName( void ) { return "_p_TGEventHandlerObject"; }
	// FUNCTION: STBC 0x006d9010 ?GetPythonClassName@TGEventHandlerObject@@UAEPADXZ @game/TGEventHandlerObject
	virtual char *	GetPythonClassName( void ) { return "TGEventHandlerObjectPtr"; }

	// The handlers of the class; every handler class returns its own static table.
	// FUNCTION: STBC 0x006d9020 ?GetClassHandlers@TGEventHandlerObject@@UAEPAVTGEventHandlerTable@@XZ @game/TGEventHandlerObject
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }		// invented name
	virtual bool	ProcessEvent( TGEvent *event );

	static TGEventHandlerObject *	Cast( TGObject *object );
	bool			CallNextHandler( TGEvent *event );

	// Handlers of this object alone: registered C++ ones and Python ones,
	// called as functions or as methods.
	bool			AddFuncHandlerForInstance( int eventType, char *function );		// invented name
	bool			AddMethodHandlerForInstance( int eventType, char *method );		// invented name
	bool			AddPythonFuncHandlerForInstance( int eventType, char *function );
	bool			AddPythonMethodHandlerForInstance( int eventType, char *method );
	bool			RemoveHandlerForInstance( int eventType, char *function );
	bool			RemoveAllInstanceHandlers( void );

	// Handlers of a class, in the class's static table.
	static bool		AddFuncHandlerForClass( TGEventHandlerTable *table, int eventType, char *function );		// invented name
	static bool		AddMethodHandlerForClass( TGEventHandlerTable *table, int eventType, char *method );		// invented name
	static bool		AddPythonFuncHandlerForClass( TGEventHandlerTable *table, int eventType, char *function );	// invented name
	static bool		AddPythonMethodHandlerForClass( TGEventHandlerTable *table, int eventType, char *method );	// invented name
	static bool		RemoveHandlerForClass( TGEventHandlerTable *table, int eventType, char *function );			// invented name

	// Register the class's handler methods by name, and add them to its table.
	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name

	void			DeleteMeStage1( TGEvent *event );
	void			DeleteMeStage2( TGEvent *event );

	// The array of the class tables, which the modules append to as they
	// register their classes and TGEventManager::RemoveAllClassHandlers
	// empties (invented name).
	static NiTArray<TGEventHandlerTable *>	classTables;

	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

protected:
	bool			CreateFirstInstanceHandlerTableIfNeeded( void );	// SWON's name (Tesla_pt.exe 0xD36841's allocation error)
	TGHandler *		FindHandlers( int eventType, TGEventHandlerTable **owner );		// invented name

	TGEventHandlerTable *	handlers;		// 0x10 the object's own handlers; NULL until the first is added

	static TGEventHandlerTable	classHandlers;		// invented name
};

// A registered handler method (see TGHandlerFunction).
typedef void ( TGEventHandlerObject::*TGHandlerMethod )( TGEvent *event );	// invented name

// A handler target that matches every object.
extern TGEventHandlerObject *	ANY_TARGET;

#endif /* !__TGEVENTHANDLEROBJECT_H__ */
