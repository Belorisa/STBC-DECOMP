/*
===============================================================================

	BridgeSet.h

	The set of a bridge: a SetClass with the view screen (0x13C) and the
	name of the bridge configuration (0x140).

	Evidence: the constructor 0x665CC0 stores the vtable 0x894830, which
	overrides SetClass's type slots (0x665D00, 0x665D10), stream pair
	(0x665F80, 0x665FF0), fix-ups (0x666060, 0x666090), class names
	(0x665D60 to 0x665D80), handler table (0x665D90) and slot 26 (0x665F20).

===============================================================================
*/

#ifndef __BRIDGESET_H__
#define __BRIDGESET_H__

#include "SetClass.h"

class ViewScreenObject;

// GetObjType's value for a BridgeSet (the type its Cast checks).
#define CT_BRIDGE_SET		0x80D2

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x00665da0 ??_GBridgeSet@@UAEPAXI@Z @game/BridgeSet
class BridgeSet : public SetClass {
public:
	virtual			~BridgeSet( void );

	// TGObject
	// FUNCTION: STBC 0x00665d00 ?GetObjType@BridgeSet@@UAEHXZ @game/BridgeSet
	virtual int		GetObjType( void ) { return CT_BRIDGE_SET; }
	// FUNCTION: STBC 0x00665d10 ?IsTypeOf@BridgeSet@@UAE_NH@Z @game/BridgeSet
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_BRIDGE_SET ) {
			return true;
		}
		return SetClass::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x00665d60 ?GetClassNameA@BridgeSet@@UAEPADXZ @game/BridgeSet
	virtual char *	GetClassName( void ) { return "BridgeSet"; }
	// FUNCTION: STBC 0x00665d70 ?GetSwigTypeName@BridgeSet@@UAEPADXZ @game/BridgeSet
	virtual char *	GetSwigTypeName( void ) { return "_p_BridgeSet"; }
	// FUNCTION: STBC 0x00665d80 ?GetPythonClassName@BridgeSet@@UAEPADXZ @game/BridgeSet
	virtual char *	GetPythonClassName( void ) { return "BridgeSetPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00665d90 ?GetClassHandlers@BridgeSet@@UAEPAVTGEventHandlerTable@@XZ @game/BridgeSet
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// SetClass
	virtual void	RenderActiveCamera( void );		// renders the set through its active camera, the view screen's way

	static BridgeSet *	Cast( SetClass * );
	void	SetViewScreen( ViewScreenObject *, char * );
	void	SetConfig( char * );
	bool	IsSameConfig( char * );

	ViewScreenObject *	GetViewScreen( void ) { return viewScreen; }
	char *			GetConfig( void ) { return config; }

protected:
	ViewScreenObject *	viewScreen;		// 0x13C
	char *			config;				// 0x140

	static TGEventHandlerTable	classHandlers;		// invented name

	// Declared for the SWIG wrappers that call them.
public:
					BridgeSet( long id = 0 );
	static BridgeSet *	Create( void ) { return new BridgeSet; }	// the SWIG wrapper BridgeSet_Create expands it
};

#endif /* !__BRIDGESET_H__ */
