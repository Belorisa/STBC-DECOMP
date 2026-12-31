/*
===============================================================================

	CloakingSubsystem.h

	The cloaking device: the cloak state machine, and the ambient light the
	ship is drawn with while it cloaks.

	0xBC bytes, allocated from the pools (the scalar deleting destructor
	0x55E400 frees through the pool of that size).

	Evidence: the constructor (0x55E2B0) calls PoweredSubsystem's, stores the
	vtable 0x892C04 (35 slots; 34 is new), clears the members, turns the
	device off when it is created locally, and sets PoweredSubsystem's 0xA0
	to 2. GetObjType returns 0x8024, the type Cast checks. The destructor
	releases the reference at 0xA8, which MakeShipCloakable fills with a new
	NiAmbientLight (0x148 bytes, constructor 0x7F3FC0). The SWIG wrappers
	CloakingSubsystem_* read IsCloaked (0xAC) and IsTryingToCloak (0xAD)
	inline, compare the state at 0xB0 for IsCloaking (1, 2) and
	IsDecloaking (4, 5), and read and write the class's cloak time and
	shield delay (0x8E4E1C, 0x8E4E20).

===============================================================================
*/

#ifndef __CLOAKINGSUBSYSTEM_H__
#define __CLOAKINGSUBSYSTEM_H__

#include "PoweredSubsystem.h"
#include "NiAmbientLight.h"
#include "NiPointer.h"

class CloakingSubsystemProperty;
class TGObject;
class NiObject;

// GetObjType's value for a CloakingSubsystem.
#define CT_CLOAKING_SUBSYSTEM		0x8024

// The ship starts or stops trying to cloak (the SWIG constants ET_START_CLOAKING
// and ET_STOP_CLOAKING).
#define ET_START_CLOAKING			0x8000E3
#define ET_STOP_CLOAKING			0x8000E5

// The ship has decloaked (the SWIG constant ET_DECLOAK_COMPLETED; the value follows from the constant table's order).
#define ET_DECLOAK_COMPLETED		0x80007A
// The ship has cloaked, and starts to decloak (the SWIG constants).
#define ET_CLOAK_COMPLETED			0x800078
#define ET_DECLOAK_BEGINNING		0x800079

// The ship starts to cloak (the SWIG constant ET_CLOAK_BEGINNING).
#define ET_CLOAK_BEGINNING			0x800077
// The cloak state while the ship is fully cloaked (invented name).
#define CLOAK_STATE_CLOAKED			3

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class CloakingSubsystem : public PoweredSubsystem {
public:
					CloakingSubsystem( long id = 0 );
	virtual			~CloakingSubsystem( void );

	// TGObject
	// FUNCTION: STBC 0x0055e350 ?GetObjType@CloakingSubsystem@@UAEHXZ @game/CloakingSubsystem
	virtual int		GetObjType( void ) { return CT_CLOAKING_SUBSYSTEM; }
	// FUNCTION: STBC 0x0055e360 ?IsTypeOf@CloakingSubsystem@@UAE_NH@Z @game/CloakingSubsystem
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_CLOAKING_SUBSYSTEM ) {
			return true;
		}
		return PoweredSubsystem::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0055e3c0 ?GetClassNameA@CloakingSubsystem@@UAEPADXZ @game/CloakingSubsystem
	virtual char *	GetClassName( void ) { return "CloakingSubsystem"; }
	// FUNCTION: STBC 0x0055e3d0 ?GetSwigTypeName@CloakingSubsystem@@UAEPADXZ @game/CloakingSubsystem
	virtual char *	GetSwigTypeName( void ) { return "_p_CloakingSubsystem"; }
	// FUNCTION: STBC 0x0055e3e0 ?GetPythonClassName@CloakingSubsystem@@UAEPADXZ @game/CloakingSubsystem
	virtual char *	GetPythonClassName( void ) { return "CloakingSubsystemPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0055e3f0 ?GetClassHandlers@CloakingSubsystem@@UAEPAVTGEventHandlerTable@@XZ @game/CloakingSubsystem
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	SetParentShip( ShipClass *ship );
	virtual void	Update( float deltaTime );
	virtual void	WriteNetState( TGStream *stream );
	virtual void	ReadNetState( TGStream *stream );

	// PoweredSubsystem
	virtual void	TurnOff( void );

	// After a load, puts the cloak back as it was (name invented:
	// ShipClass::Restore calls it).
	virtual void	RestoreCloakState( void );

	static CloakingSubsystem *	Create( void ) { return new CloakingSubsystem; }
	static CloakingSubsystem *	Cast( TGObject * );
	CloakingSubsystemProperty *	GetProperty( void );

	bool			IsCloaked( void ) { return cloaked; }
	bool			IsTryingToCloak( void ) { return tryingToCloak; }
	bool			IsCloaking( void ) { return cloakState == 1 || cloakState == 2; }
	bool			IsDecloaking( void ) { return cloakState == 4 || cloakState == 5; }

	void	StartCloaking( void );
	void	StopCloaking( void );
	void	InstantCloak( void );
	void	InstantDecloak( void );
	// The functions below are named after what they do (names invented).
	bool	StartTransition( bool cloak );			// starts the cloak or the decloak; TurnOff calls it with false after StopCloaking
	void	ApplyCloakFraction( float fraction );		// the fraction of the cloak done; fades the ship and lights it
	void	MakeShipCloakable( void );					// makes the ship's tree cloakable, with the ambient light for the player's ship
	void	UndoShipCloakable( void );					// the undoing of MakeShipCloakable
	void	PrepareFade( NiObject *object );	// gives every triangle shape of the tree what the fade needs
	void	SetFadeAlpha( float fraction, NiObject *object );	// sets every vertex alpha of the tree for the fade
	void	ReapplyCloak( void );					// reapplies the cloak's fade to the ship's tree while a cloak is on or in progress
	void	BeginCloak( void );					// the cloak starts: effects and sound
	void	CompleteCloak( void );					// the cloak is complete: the ship is hidden
	void	BeginDecloak( void );					// the decloak starts: the ship shows again, with a sound
	void	CompleteDecloak( void );					// the decloak is complete: the shields come back after their delay

	static float	GetCloakTime( void ) { return cloakTime; }
	static void		SetCloakTime( float time ) { cloakTime = time; }
	static float	GetShieldDelay( void ) { return shieldDelay; }
	static void		SetShieldDelay( float delay ) { shieldDelay = delay; }

	// Register the class's handler methods by name, and add them to its table.
	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name

	void			StartCloakingHandler( TGEvent *event );
	void			StopCloakingHandler( TGEvent *event );

protected:
	// A light pointer: its destructor (0x55FDB0) is the one the light
	// manager's and the bridge's alert lights' pointers reach.
	NiPointer<NiLight>	ambientLight;	// 0xA8 an ambient light, created on first use by MakeShipCloakable (invented name)
	bool			cloaked;				// 0xAC
	bool			tryingToCloak;			// 0xAD
	int				cloakState;				// 0xB0 1 and 2 while cloaking, 4 and 5 while decloaking (invented name)
	float			cloakTimeElapsed;		// 0xB4 seconds into the cloak: rises while cloaking, falls while decloaking; over cloakTime, the fraction done (name invented)
	bool			unknownB8;				// 0xB8 false while the start and stop handlers change the cloak; only saved otherwise

	static float	cloakTime;				// seconds
	static float	shieldDelay;			// seconds
	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__CLOAKINGSUBSYSTEM_H__ */
