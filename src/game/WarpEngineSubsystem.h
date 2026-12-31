/*
===============================================================================

	WarpEngineSubsystem.h

	The ship's warp engines: the warp state, the warp sequence that plays
	the warp, and where the ship leaves warp.

	0xD4 bytes, allocated from the pools (the scalar deleting destructor
	0x56DFA0 frees through the pool of that size).

	Evidence: the constructor (0x56DE70) calls PoweredSubsystem's, stores the
	vtable 0x893040 (34 slots, none new) and clears the members. GetObjType
	returns 0x8025, the type Cast checks. The SWIG wrappers
	WarpEngineSubsystem_* read and write the warp state (0xB4) and the
	placement (0xBC) inline, copy the exit point into 0xC0, look the warp
	sequence up by the ID at 0xAC, and read and write the class's warp effect
	time and warp speed (0x8E5328, 0x8E532C). The destructor clears the AI
	whose ID 0xCC holds, as ShipClass::ClearAI (0x5AE600) does through it.

===============================================================================
*/

#ifndef __WARPENGINESUBSYSTEM_H__
#define __WARPENGINESUBSYSTEM_H__

#include "PoweredSubsystem.h"
#include "WarpEngineProperty.h"
#include "TGAction.h"
#include "TGMatrix3.h"

class ArtificialIntelligence;
class PlacementObject;
class TGObject;

// GetObjType's value for a WarpEngineSubsystem.
#define CT_WARP_ENGINE_SUBSYSTEM	0x8025

// The ship's warp sequence is set (the SWIG constant ET_SET_WARP_SEQUENCE).
#define ET_SET_WARP_SEQUENCE		0x8000EE

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class WarpEngineSubsystem : public PoweredSubsystem {
public:
	// The warp states (the shadow class's constants).
	enum warpState_t {
		WES_NOT_WARPING,
		WES_WARP_INITIATED,
		WES_WARP_BEGINNING,
		WES_WARP_ENDING,
		WES_WARPING,
		WES_DEWARP_INITIATED,
		WES_DEWARP_BEGINNING,
		WES_DEWARP_ENDING
	};

					WarpEngineSubsystem( long id = 0 );
	virtual			~WarpEngineSubsystem( void );

	// TGObject
	// FUNCTION: STBC 0x0056def0 ?GetObjType@WarpEngineSubsystem@@UAEHXZ @game/WarpEngineSubsystem
	virtual int		GetObjType( void ) { return CT_WARP_ENGINE_SUBSYSTEM; }
	// FUNCTION: STBC 0x0056df00 ?IsTypeOf@WarpEngineSubsystem@@UAE_NH@Z @game/WarpEngineSubsystem
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_WARP_ENGINE_SUBSYSTEM ) {
			return true;
		}
		return PoweredSubsystem::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x0056df60 ?GetClassNameA@WarpEngineSubsystem@@UAEPADXZ @game/WarpEngineSubsystem
	virtual char *	GetClassName( void ) { return "WarpEngineSubsystem"; }
	// FUNCTION: STBC 0x0056df70 ?GetSwigTypeName@WarpEngineSubsystem@@UAEPADXZ @game/WarpEngineSubsystem
	virtual char *	GetSwigTypeName( void ) { return "_p_WarpEngineSubsystem"; }
	// FUNCTION: STBC 0x0056df80 ?GetPythonClassName@WarpEngineSubsystem@@UAEPADXZ @game/WarpEngineSubsystem
	virtual char *	GetPythonClassName( void ) { return "WarpEngineSubsystemPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0056df90 ?GetClassHandlers@WarpEngineSubsystem@@UAEPAVTGEventHandlerTable@@XZ @game/WarpEngineSubsystem
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ShipSubsystem
	virtual void	Update( float deltaTime );

	static WarpEngineSubsystem *	Create( void ) { return new WarpEngineSubsystem; }
	static WarpEngineSubsystem *	Cast( TGObject * );

	WarpEngineProperty *	GetProperty( void ) { return (WarpEngineProperty *)property; }
	int				GetWarpState( void ) { return warpState; }
	void			SetWarpState( int state ) { warpState = state; }
	void			SetShipInvincible( bool invincible ) { shipInvincible = invincible; }	// invented name
	PlacementObject *	GetPlacement( void ) { return placement; }
	void			SetPlacement( PlacementObject *placement_ ) { placement = placement_; }
	void			SetExitPoint( TGPoint3 *point ) { exitPoint = *point; }
	TGAction *		GetWarpSequence( void ) { return TGAction::Cast( TGObject::GetTGObjectPtr( warpSequenceID ) ); }

	TGPoint3		GetWarpExitLocation( void );
	TGMatrix3		GetWarpExitRotation( void );
	bool	Warp( void );
	void	TransitionToState( int );

	static float	GetWarpEffectTime( void ) { return warpEffectTime; }
	static void		SetWarpEffectTime( float time ) { warpEffectTime = time; }
	static float	GetWarpSpeed( void ) { return warpSpeed; }
	static void		SetWarpSpeed( float speed ) { warpSpeed = speed; }

	// Clears the AI the engines set on the ship, as ShipClass::ClearAI does (invented name).
	void	ClearAI( bool deleteAI = true, ArtificialIntelligence *ai = NULL );
	// While a warp is under way, keeps the AI to set on the ship afterwards;
	// otherwise sets it on the ship at once (invented name).
	void	SetAI( ArtificialIntelligence *ai, bool keepOldAI, bool unknown2 );

	// Register the class's handler methods by name, and add them to its table.
	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name

	void			SetWarpSequence( TGEvent *event );

protected:
	bool			shipInvincible;			// 0xA8 ShipClass::SetInvincible (0x5AE090) copies the ship's flag here while a warp is under way (invented name)
	long			warpSequenceID;			// 0xAC the ID of the warp sequence (invented name)
	float			stateTimeLeft;			// 0xB0 the time left of the warp effect's current state (invented name)
	int				warpState;				// 0xB4
	int				stretchSteps;			// 0xB8 the steps the model is stretched along its flight, up to 6 (invented name)
	PlacementObject *	placement;			// 0xBC
	NiPoint3		exitPoint;				// 0xC0
	long			aiID;					// 0xCC the ID of the AI the engines set (invented name)
	bool			pendingKeepOldAI;		// 0xD0 SetAI's keepOldAI for the AI kept until the warp ends (invented name)
	bool			unknownD1;				// 0xD1 set with the AI: SetAI's third argument, unnamed in ShipClass::SetAI too

	static float	warpEffectTime;			// seconds
	static float	warpSpeed;
	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__WARPENGINESUBSYSTEM_H__ */
