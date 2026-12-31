/*
===============================================================================

	Weapon.h

	A single weapon (a phaser bank, a torpedo tube, ...): a child of its
	weapon system. It knows whether it is firing and the target it fires at.

	0xA0 bytes: TorpedoTube's constructor (0x57C4B0) places its first member
	there.

	Evidence: the constructor (0x583280) calls ShipSubsystem's, stores the
	vtable 0x893834 (36 slots; 30 to 35 are new), copies NiPoint3::ZERO into
	0x90 and sets 0x9C to a random value. The SWIG wrappers Weapon_* read
	and write the firing flag (0x88) and read the target's ID (0x8C) inline,
	multiply the parent's and the weapon's condition percentages, and call
	slots 30 (StopFiring), 31 (Fire), 32 (FireDumb), 33 (CanFire), 34
	(CalculateRoughDirection) and 35 (CalculateWeaponAppeal). GetObjType
	returns 0x802A, the type Cast checks.

===============================================================================
*/

#ifndef __WEAPON_H__
#define __WEAPON_H__

#include "ShipSubsystem.h"
#include "TGPoint3.h"
#include "WeaponSystemTarget.h"

class TGObject;
class WeaponProperty;

// GetObjType's value for a Weapon.
#define CT_WEAPON			0x802A

// A weapon fired (the SWIG constant ET_WEAPON_FIRED).
#define ET_WEAPON_FIRED			0x80007C

// A weapon couldn't fire at its target (the SWIG constant ET_CANT_FIRE).
#define ET_CANT_FIRE			0x800037

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class Weapon : public ShipSubsystem {
public:
					Weapon( long id = 0 );
	virtual			~Weapon( void );

	// TGObject
	// FUNCTION: STBC 0x005832f0 ?GetObjType@Weapon@@UAEHXZ @game/Weapon
	virtual int		GetObjType( void ) { return CT_WEAPON; }
	// FUNCTION: STBC 0x00583300 ?IsTypeOf@Weapon@@UAE_NH@Z @game/Weapon
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_WEAPON ) {
			return true;
		}
		return ShipSubsystem::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00583350 ?GetClassNameA@Weapon@@UAEPADXZ @game/Weapon
	virtual char *	GetClassName( void ) { return "Weapon"; }
	// FUNCTION: STBC 0x00583360 ?GetSwigTypeName@Weapon@@UAEPADXZ @game/Weapon
	virtual char *	GetSwigTypeName( void ) { return "_p_Weapon"; }
	// FUNCTION: STBC 0x00583370 ?GetPythonClassName@Weapon@@UAEPADXZ @game/Weapon
	virtual char *	GetPythonClassName( void ) { return "WeaponPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00583380 ?GetClassHandlers@Weapon@@UAEPAVTGEventHandlerTable@@XZ @game/Weapon
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	Update( float deltaTime );

	virtual void	StopFiring( void );
	virtual bool	Fire( float, bool );
	virtual bool	FireDumb( float, bool );
	virtual bool	CanFire( void );
	virtual TGPoint3	CalculateRoughDirection( void );
	// A plain weapon has no appeal.
	// FUNCTION: STBC 0x00583390 ?CalculateWeaponAppeal@Weapon@@UAEMXZ @game/Weapon
	virtual float	CalculateWeaponAppeal( void ) { return 0.0f; }

	static Weapon *	Cast( TGObject * );
	WeaponProperty *	GetProperty( void );
	bool	IsMemberOfGroup( int );
	float	GetDamageRadiusFactor( void );
	bool	IsDumbFire( void );

	bool			IsFiring( void ) { return firing; }
	void			SetFiring( bool firing_ ) { firing = firing_; }
	float			GetOverallConditionPercentage( void ) { return GetConditionPercentage() * GetParentSubsystem()->GetConditionPercentage(); }
	float			GetTimeSinceFiringCheck( void ) { return timeSinceFiringCheck; }	// invented name
	void			SetTimeSinceFiringCheck( float time ) { timeSinceFiringCheck = time; }	// invented name
	int				GetTargetID( void ) { return target.targetID; }
	void			SetTarget( long targetID, const NiPoint3 &offset ) { target.targetID = targetID; target.offset = offset; }	// invented name
	void			SetTarget( WeaponSystemTarget newTarget );	// invented name

	friend class WeaponSystem;

protected:
	bool			firing;					// 0x88
	WeaponSystemTarget	target;				// 0x8C the target and the point aimed at (invented name)
	float			timeSinceFiringCheck;	// 0x9C time since the last firing check, random in [0, FIRING_INTERVAL) at first (name invented)

	static TGEventHandlerTable	classHandlers;		// invented name

public:
	// A weapon's firing is checked once this much time has accumulated (invented name).
	static const float	FIRING_INTERVAL;
};

/*
================
Weapon::Fire

A plain weapon cannot fire.
================
*/
// FUNCTION: STBC 0x0056f9f0 @game/EnergyWeapon
inline bool Weapon::Fire( float, bool ) {
	return false;
}

/*
================
Weapon::FireDumb
================
*/
// FUNCTION: STBC 0x0056fa00 @game/EnergyWeapon
inline bool Weapon::FireDumb( float, bool ) {
	return false;
}

/*
================
Weapon::CanFire
================
*/
// FUNCTION: STBC 0x0056fa10 @game/EnergyWeapon
inline bool Weapon::CanFire( void ) {
	return false;
}

/*
================
Weapon::CalculateRoughDirection

A plain weapon points nowhere.
================
*/
// FUNCTION: STBC 0x0056fa20 @game/EnergyWeapon
inline TGPoint3 Weapon::CalculateRoughDirection( void ) {
	return TGPoint3::ZERO;
}

/*
================
Weapon::SetTarget
================
*/
// FUNCTION: STBC 0x00584f70 ?SetTarget@Weapon@@QAEXUWeaponSystemTarget@@@Z @game/WeaponSystem
inline void Weapon::SetTarget( WeaponSystemTarget newTarget ) {
	target = newTarget;
}

#endif /* !__WEAPON_H__ */