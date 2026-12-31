/*
===============================================================================

	TractorBeamSystem.h

	The ship's tractor beam projectors, as one weapon system, and what the
	beams do to their target (the mode).

	0x100 bytes: the SWIG wrapper TractorBeamSystem_Create allocates that
	much.

	Evidence: the constructor (0x582080) calls WeaponSystem's, stores the
	vtable 0x893794, sets the mode (0xF4) and PoweredSubsystem's 0xA0 to 1
	and clears the members. The SWIG wrappers TractorBeamSystem_* read and
	write the mode inline.

===============================================================================
*/

#ifndef __TRACTORBEAMSYSTEM_H__
#define __TRACTORBEAMSYSTEM_H__

#include "WeaponSystem.h"

class ImpulseEngineSubsystem;
class TGEvent;
class TGObject;

// The type TractorBeamSystem::Cast (0x582050) checks.
#define CT_TRACTOR_BEAM_SYSTEM		0x8021

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class TractorBeamSystem : public WeaponSystem {
public:
	// The modes (the SWIG constants TractorBeamSystem_TBS_*).
	enum {
		TBS_HOLD,
		TBS_TOW,
		TBS_PULL,
		TBS_PUSH,
		TBS_DOCK_STAGE_1,
		TBS_DOCK_STAGE_2
	};

					TractorBeamSystem( long id = 0 );
	virtual			~TractorBeamSystem( void );

	// TGObject
	// FUNCTION: STBC 0x005820c0 ?GetObjType@TractorBeamSystem@@UAEHXZ @game/TractorBeamSystem
	virtual int		GetObjType( void ) { return CT_TRACTOR_BEAM_SYSTEM; }
	// FUNCTION: STBC 0x005820d0 ?IsTypeOf@TractorBeamSystem@@UAE_NH@Z @game/TractorBeamSystem
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TRACTOR_BEAM_SYSTEM ) {
			return true;
		}
		return WeaponSystem::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x00582130 ?GetClassNameA@TractorBeamSystem@@UAEPADXZ @game/TractorBeamSystem
	virtual char *	GetClassName( void ) { return "TractorBeamSystem"; }
	// FUNCTION: STBC 0x00582140 ?GetSwigTypeName@TractorBeamSystem@@UAEPADXZ @game/TractorBeamSystem
	virtual char *	GetSwigTypeName( void ) { return "_p_TractorBeamSystem"; }
	// FUNCTION: STBC 0x00582150 ?GetPythonClassName@TractorBeamSystem@@UAEPADXZ @game/TractorBeamSystem
	virtual char *	GetPythonClassName( void ) { return "TractorBeamSystemPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00582160 ?GetClassHandlers@TractorBeamSystem@@UAEPAVTGEventHandlerTable@@XZ @game/TractorBeamSystem
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	SetParentShip( ShipClass *ship );
	virtual void	Update( float deltaTime );
	virtual void	WriteNetState( TGStream *stream );
	virtual void	ReadNetState( TGStream *stream );

	// PoweredSubsystem
	virtual float	GetNormalPowerWanted( void );

	// WeaponSystem
	virtual void	StartFiringAtTarget( ObjectClass *target, NiPoint3 *offset );
	virtual void	StopFiring( void );

	virtual void	StopFiringAtTargetNotify( ObjectClass *target );	// stops firing at the target and, in multiplayer, sends ET_STOP_FIRING_AT_TARGET_NOTIFY (StopFiringAtTargetHandler passes the event's object; invented name)

	static TractorBeamSystem *	Create( void ) { return new TractorBeamSystem; }
	static TractorBeamSystem *	Cast( TGObject * );

	// Register the class's handler methods by name, and add them to its table.
	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name
	void			StartFiringHandler( TGEvent *event );
	void			StopFiringHandler( TGEvent *event );
	void			StopFiringAtTargetHandler( TGEvent *event );
	int				GetMode( void ) { return mode; }
	void			SetMode( int mode_ ) { mode = mode_; }
	void			SetImpulseEngineSubsystem( ImpulseEngineSubsystem *engines ) { impulseEngineSubsystem = engines; }	// invented name
	ImpulseEngineSubsystem *	GetImpulseEngineSubsystem( void ) { return impulseEngineSubsystem; }	// invented name
	void			AddLoad( float load ) { totalLoad += load; }	// invented name
	float			GetTotalLoad( void ) { return totalLoad; }	// invented name

	// The sum of the projectors' maximum damage (invented name).
	float	GetProjectorsMaxDamage( void );
	float	GetLoad( void );		// invented name
	// Where the ship launches its shuttles, in the world (0x582300; invented name).
	NiPoint3	GetDockingPoint( void );

protected:
	ImpulseEngineSubsystem *	impulseEngineSubsystem;	// 0xF0 the engines it drags on; ImpulseEngineSubsystem::SetParentShip sets it (invented name)
	int				mode;					// 0xF4 1 at first
	// The load the projectors put on the engines (invented names: GetLoad's
	// share, which the impulse engines take off their power).
	float			maxLoad;				// 0xF8 the projectors' total maximum damage, taken each Update
	float			totalLoad;				// 0xFC the damage the projectors used this Update (AddLoad)

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__TRACTORBEAMSYSTEM_H__ */
