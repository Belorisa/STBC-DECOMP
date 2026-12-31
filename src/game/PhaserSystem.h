/*
===============================================================================

	PhaserSystem.h

	The ship's phaser banks, as one weapon system, and the power level they
	fire at.

	0xF4 bytes: the SWIG wrapper PhaserSystem_Create allocates that much.

	Evidence: the constructor (0x573C90) calls WeaponSystem's, stores the
	vtable 0x893240, sets the power level (0xF0) to 1 and sets the firing
	flag (0xA9). The SWIG wrapper PhaserSystem_GetPowerLevel reads the power
	level inline.

===============================================================================
*/

#ifndef __PHASERSYSTEM_H__
#define __PHASERSYSTEM_H__

#include "WeaponSystem.h"

class TGEvent;
class TGObject;

// The type PhaserSystem::Cast (0x573C60) checks.
#define CT_PHASER_SYSTEM		0x801F

// An event that sets the power level (the App constant).
#define ET_SET_PHASER_LEVEL		0x8000E0

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class PhaserSystem : public WeaponSystem {
public:
					PhaserSystem( long id = 0 );
	virtual			~PhaserSystem( void );

	// TGObject
	// FUNCTION: STBC 0x00573cf0 ?GetObjType@PhaserSystem@@UAEHXZ @game/PhaserSystem
	virtual int		GetObjType( void ) { return CT_PHASER_SYSTEM; }
	// FUNCTION: STBC 0x00573d00 ?IsTypeOf@PhaserSystem@@UAE_NH@Z @game/PhaserSystem
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_PHASER_SYSTEM ) {
			return true;
		}
		return WeaponSystem::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00573d60 ?GetClassNameA@PhaserSystem@@UAEPADXZ @game/PhaserSystem
	virtual char *	GetClassName( void ) { return "PhaserSystem"; }
	// FUNCTION: STBC 0x00573d70 ?GetSwigTypeName@PhaserSystem@@UAEPADXZ @game/PhaserSystem
	virtual char *	GetSwigTypeName( void ) { return "_p_PhaserSystem"; }
	// FUNCTION: STBC 0x00573d80 ?GetPythonClassName@PhaserSystem@@UAEPADXZ @game/PhaserSystem
	virtual char *	GetPythonClassName( void ) { return "PhaserSystemPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00573d90 ?GetClassHandlers@PhaserSystem@@UAEPAVTGEventHandlerTable@@XZ @game/PhaserSystem
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	WriteNetState( TGStream *stream );
	virtual void	ReadNetState( TGStream *stream );

	// WeaponSystem
	virtual void	StartFiringAtTarget( ObjectClass *target, NiPoint3 *offset );
	virtual void	StopFiring( void );

	virtual void	StopFiringAtTargetNotify( ObjectClass *target );	// stops firing at the target and, in multiplayer, sends ET_STOP_FIRING_AT_TARGET_NOTIFY (StopFiringAtTargetHandler passes the event's object; invented name)

	static PhaserSystem *	Create( void ) { return new PhaserSystem; }
	static PhaserSystem *	Cast( TGObject * );
	void	SetPowerLevel( int );
	int				GetPowerLevel( void ) { return powerLevel; }

	// Register the class's handler methods by name, and add them to its table.
	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name
	void			StartFiringHandler( TGEvent *event );
	void			StopFiringHandler( TGEvent *event );
	void			StopFiringAtTargetHandler( TGEvent *event );
	void			SetPhaserLevelHandler( TGEvent *event );

protected:
	int				powerLevel;				// 0xF0

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__PHASERSYSTEM_H__ */
