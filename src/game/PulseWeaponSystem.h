/*
===============================================================================

	PulseWeaponSystem.h

	The ship's pulse weapons, as one weapon system.

	0xF0 bytes, WeaponSystem's size: the SWIG wrapper PulseWeaponSystem_Create
	allocates that much.

	Evidence: the constructor (0x5773B0) calls WeaponSystem's and stores the
	vtable 0x8933B0; it adds no members.

===============================================================================
*/

#ifndef __PULSEWEAPONSYSTEM_H__
#define __PULSEWEAPONSYSTEM_H__

#include "WeaponSystem.h"

class TGObject;

// The type PulseWeaponSystem::Cast (0x577380) checks.
#define CT_PULSE_WEAPON_SYSTEM		0x8020

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class PulseWeaponSystem : public WeaponSystem {
public:
					PulseWeaponSystem( long id = 0 );
	virtual			~PulseWeaponSystem( void );

	// TGObject
	// FUNCTION: STBC 0x005773d0 ?GetObjType@PulseWeaponSystem@@UAEHXZ @game/PulseWeaponSystem
	virtual int		GetObjType( void ) { return CT_PULSE_WEAPON_SYSTEM; }
	// FUNCTION: STBC 0x005773e0 ?IsTypeOf@PulseWeaponSystem@@UAE_NH@Z @game/PulseWeaponSystem
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_PULSE_WEAPON_SYSTEM ) {
			return true;
		}
		return WeaponSystem::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x00577440 ?GetClassNameA@PulseWeaponSystem@@UAEPADXZ @game/PulseWeaponSystem
	virtual char *	GetClassName( void ) { return "PulseWeaponSystem"; }
	// FUNCTION: STBC 0x00577450 ?GetSwigTypeName@PulseWeaponSystem@@UAEPADXZ @game/PulseWeaponSystem
	virtual char *	GetSwigTypeName( void ) { return "_p_PulseWeaponSystem"; }
	// FUNCTION: STBC 0x00577460 ?GetPythonClassName@PulseWeaponSystem@@UAEPADXZ @game/PulseWeaponSystem
	virtual char *	GetPythonClassName( void ) { return "PulseWeaponSystemPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00577470 ?GetClassHandlers@PulseWeaponSystem@@UAEPAVTGEventHandlerTable@@XZ @game/PulseWeaponSystem
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	ReadNetState( TGStream *stream );

	static PulseWeaponSystem *	Create( void ) { return new PulseWeaponSystem; }
	static PulseWeaponSystem *	Cast( TGObject * );

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__PULSEWEAPONSYSTEM_H__ */
