/*
===============================================================================

	EnergyWeapon.h

	A weapon that fires from a charge (a phaser bank, a tractor beam
	projector): the charge level, the power setting and the watcher on the
	charge.

	Evidence: the constructor (0x56F950) calls Weapon's, builds the charge
	watcher at 0xB0 (pointed at 0xBC), stores the vtable 0x8930D8 (37 slots;
	36 is new) and sets the members. The SWIG wrappers EnergyWeapon_* read
	and write the charge level (0xA0) and read the power setting (0xAC)
	inline, return the watcher, and call slots 35 (CalculateWeaponAppeal)
	and 36 (SetPowerSetting). GetFireStartSound and GetFireLoopSound build
	the fire sound's name with "Start" and "Loop" into 0xC0 and 0xC4, which
	the destructor frees. 0xA4 and 0xA8 start as the sound code's value
	at 0x896A9C.

===============================================================================
*/

#ifndef __ENERGYWEAPON_H__
#define __ENERGYWEAPON_H__

#include "Weapon.h"
#include "FloatRangeWatcher.h"

class EnergyWeaponProperty;
class TGObject;

// GetObjType's value for an EnergyWeapon.
#define CT_ENERGY_WEAPON		0x802B

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class EnergyWeapon : public Weapon {
public:
	// The SWIG constants EnergyWeapon_EW_*: the power settings.
	enum powerSetting_t {
		EW_LOW,
		EW_MEDIUM,
		EW_HIGH
	};

					EnergyWeapon( long id = 0 );
	virtual			~EnergyWeapon( void );

	// TGObject
	// FUNCTION: STBC 0x0056fa50 ?GetObjType@EnergyWeapon@@UAEHXZ @game/EnergyWeapon
	virtual int		GetObjType( void ) { return CT_ENERGY_WEAPON; }
	// FUNCTION: STBC 0x0056fa60 ?IsTypeOf@EnergyWeapon@@UAE_NH@Z @game/EnergyWeapon
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_ENERGY_WEAPON ) {
			return true;
		}
		return Weapon::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x0056fac0 ?GetClassNameA@EnergyWeapon@@UAEPADXZ @game/EnergyWeapon
	virtual char *	GetClassName( void ) { return "EnergyWeapon"; }
	// FUNCTION: STBC 0x0056fad0 ?GetSwigTypeName@EnergyWeapon@@UAEPADXZ @game/EnergyWeapon
	virtual char *	GetSwigTypeName( void ) { return "_p_EnergyWeapon"; }
	// FUNCTION: STBC 0x0056fae0 ?GetPythonClassName@EnergyWeapon@@UAEPADXZ @game/EnergyWeapon
	virtual char *	GetPythonClassName( void ) { return "EnergyWeaponPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0056faf0 ?GetClassHandlers@EnergyWeapon@@UAEPAVTGEventHandlerTable@@XZ @game/EnergyWeapon
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	SetProperty( SubsystemProperty *property_ );
	virtual void	Update( float deltaTime );

	// FUNCTION: STBC 0x0056fb00 ?SetPowerSetting@EnergyWeapon@@UAEXH@Z @game/EnergyWeapon
	virtual void	SetPowerSetting( int powerSetting_ ) { powerSetting = powerSetting_; }

	// Weapon
	// The charge percentage, while the weapon can fire.
	// FUNCTION: STBC 0x0056fb10 ?CalculateWeaponAppeal@EnergyWeapon@@UAEMXZ @game/EnergyWeapon
	virtual float	CalculateWeaponAppeal( void ) {
		if ( CanFire() ) {
			return GetChargePercentage();
		}
		return 0.0f;
	}

	static EnergyWeapon *	Cast( TGObject * );
	EnergyWeaponProperty *	GetProperty( void );
	float	GetRechargeRate( void );
	float	GetNormalDischargeRate( void );
	float	GetMaxCharge( void );
	float	GetMinFiringCharge( void );
	char *	GetFireSound( void );
	char *	GetFireStartSound( void );
	char *	GetFireLoopSound( void );
	float	GetMaxDamage( void );
	float	GetMaxDamageDistance( void );
	float	GetChargePercentage( void );
	void	UpdateCharge( float, float );

	int				GetPowerSetting( void ) { return powerSetting; }
	FloatRangeWatcher *	GetChargeWatcher( void ) { return &chargeWatcher; }
	// The named local is (invented): TractorBeamProjector::CanReach copies
	// the charge through fld/fstp, which needs a second copy level here.
	float			GetChargeLevel( void ) { float level = chargeLevel; return level; }
	void			SetChargeLevel( float chargeLevel_ ) { chargeLevel = chargeLevel_; }

protected:
	float			chargeLevel;			// 0xA0
	// The playing IDs of the firing sounds, which stopping stops (names
	// invented): PhaserBank's fire start and fire loop sounds, the tractor
	// beam's one fire sound in the first; PSID_INVALID at first and when none.
	int				fireSoundID;			// 0xA4
	int				fireLoopSoundID;		// 0xA8
	int				powerSetting;			// 0xAC 1 at first
	FloatRangeWatcher	chargeWatcher;		// 0xB0 watches chargePercentage
	float			chargePercentage;		// 0xBC chargeLevel over the max charge, the charge watcher's variable (invented name)
	char *			fireStartSound;			// 0xC0 the fire sound's name with "Start", built on demand (invented name)
	char *			fireLoopSound;			// 0xC4 the fire sound's name with "Loop", built on demand (invented name)

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__ENERGYWEAPON_H__ */
