/*
===============================================================================

	PhysicsObjectClass.h

	An object of a set that moves: it has a velocity, an acceleration and
	an angular motion, takes forces, and can be driven by an AI.

	0x108 bytes, allocated from the pools (the scalar deleting destructor
	0x59FF20 frees through the pool of that size).

	Evidence: the constructors (0x59FD60 by ID, 0x59FF50 from a NetImmerse
	object) call ObjectClass's, construct the 37-bucket maps at 0x68
	(vtable 0x89427C) and 0xF4 (vtable 0x894268), store the vtable
	0x894128 (80 slots; 67-79 are new) and call InitObject (0x5A0040). The
	destructor (0x5A0200) deletes the values of the map at 0x68. GetObjType
	returns 0x8006, the type Cast checks. The handler names are strings
	(0x8E5E84-0x8E5ED8). The SWIG wrappers name slots 75
	(TurnTowardOrientation), 76 (SetAcceleration), 77 (SetAI) and 78
	(ClearAI) through
	the calls they make. Slot 75 is an inline that returns 0.0f (kept at
	0x5910D0), slot 76 an inline that stores the point at 0xA8 (kept at
	0x578500);
	slots 24 and 49 only call ObjectClass's. InitObject sets the members
	from 0xA8 on; the SWIG wrappers name the ones they read or write
	(GetAcceleration 0xA8, GetAngularAcceleration 0xB4, GetAngularVelocity
	the axis 0xCC times the speed 0xE0, GetMass 0xD8, GetRotationalInertia
	0xDC, GetAngularDirectionType 0xE8, Get/SetNetType 0xEC,
	SetUsePhysics 0xF0, SetDoNetUpdate 0xF1, IsStatic 0x104; SetStatic also
	clears 0x105). The key and value types of the two maps are open (both
	hash their 4-byte key by value; the destructor deletes the values of
	the map at 0x68, objects with the non-virtual destructor 0x6A8CE0).

===============================================================================
*/

#ifndef __PHYSICSOBJECTCLASS_H__
#define __PHYSICSOBJECTCLASS_H__

#include "ObjectClass.h"
#include "NiTMap.h"
#include "TGPoint3.h"

class ArtificialIntelligence;
class MultiplayerPlayer;
class Force;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class SetClass;
class TGEvent;
class TGMessage;
class TGObject;
class TGPoint3;
class PlayerUpdateRecord;

// GetObjType's value for a PhysicsObjectClass.
#define CT_PHYSICS_OBJECT		0x8006

// Event types, as the SWIG constants of the App module give them.
#define ET_AI_FINISHED_BUILDING		0x800024
#define ET_OBJECT_DESTROYED			0x80004F
#define ET_OBJECT_CREATED			0x8000C8
#define ET_OBJECT_CREATED_NOTIFY	0x8000C9

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class PhysicsObjectClass : public ObjectClass {
public:
	// TGObject
	// FUNCTION: STBC 0x0059fe50 ?GetObjType@PhysicsObjectClass@@UAEHXZ @game/PhysicsObjectClass
	virtual int		GetObjType( void ) { return CT_PHYSICS_OBJECT; }
	// FUNCTION: STBC 0x0059fe60 ?IsTypeOf@PhysicsObjectClass@@UAE_NH@Z @game/PhysicsObjectClass
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_PHYSICS_OBJECT ) {
			return true;
		}
		return ObjectClass::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0059fec0 ?GetClassNameA@PhysicsObjectClass@@UAEPADXZ @game/PhysicsObjectClass
	virtual char *	GetClassName( void ) { return "PhysicsObjectClass"; }
	// FUNCTION: STBC 0x0059fed0 ?GetSwigTypeName@PhysicsObjectClass@@UAEPADXZ @game/PhysicsObjectClass
	virtual char *	GetSwigTypeName( void ) { return "_p_PhysicsObjectClass"; }
	// FUNCTION: STBC 0x0059fee0 ?GetPythonClassName@PhysicsObjectClass@@UAEPADXZ @game/PhysicsObjectClass
	virtual char *	GetPythonClassName( void ) { return "PhysicsObjectClassPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0059fef0 ?GetClassHandlers@PhysicsObjectClass@@UAEPAVTGEventHandlerTable@@XZ @game/PhysicsObjectClass
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// BaseObjectClass
	virtual void	Update( float time );
	virtual void	SetContainingSet( SetClass *set );
	virtual void	AddToSet( SetClass *set );
	virtual void	RemoveFromSet( SetClass *set );
	virtual void	UpdateNode( float time );

	// The parameter types of slots 67-73 and 79 are unproven: only their
	// counts are known, from ret N. Slots 68-72 return the stream position
	// they end on (Torpedo's slot 72 returns 0, its slot 70 0 on failure).
	// Slots 67-73 and 79: names invented, after what they write and read
	// (CreateFromNetBuffer reads what WriteToNetBuffer writes).
	virtual int		WriteToNetBuffer( char *buffer, int size );	// writes slots 68 and 69 into the buffer; returns the length (name invented)
	virtual int		WriteNetHeader( TGStream *stream );	// writes the type, the ID and the net type to a network message (name invented)
	virtual int		WriteNetState( TGStream *stream );	// writes the object's state to a network message (name invented)
	virtual int		ReadNetHeader( TGStream *stream );	// reads the net type from a network message (name invented)
	virtual int		ReadNetState( TGStream *stream );	// reads the state WriteNetState writes (name invented)
	virtual TGMessage *	CreateUpdateMessage( MultiplayerPlayer *player );	// the object's state update for the player's place (MultiplayerGame::SendShipUpdates); NULL for none (name invented)
	virtual void	ReadUpdateMessage( TGMessage *message );	// reads a state update CreateUpdateMessage made (MultiplayerGame::ReceiveShipUpdateMessage) (name invented)
	virtual void	SetupModel( char *modelName );	// clones the model by name and shows it
	// FUNCTION: STBC 0x005910d0 ?TurnTowardOrientation@PhysicsObjectClass@@UAEMPAVTGPoint3@@0@Z @game/DamageableObject
	virtual float	TurnTowardOrientation( TGPoint3 *forward, TGPoint3 *up ) { return 0.0f; }	// parameter names invented
	// FUNCTION: STBC 0x00578500 ?SetAcceleration@PhysicsObjectClass@@UAEXABVNiPoint3@@@Z @game/Torpedo
	virtual void	SetAcceleration( const NiPoint3 &acceleration_ ) { acceleration = acceleration_; }
	// keepOldAI: an AI the object has stays until the new one finishes
	// building (name invented); unknown2's meaning is open (false calls an
	// AIManager member that is empty in the release build).
	virtual int		SetAI( ArtificialIntelligence *ai, bool keepOldAI = true, bool unknown2 = true );
	// deleteAI: Bridge/HelmMenuHandlers.py passes 0, which, its comment says,
	// "tells the game not to delete the old AI" (AIManager::RemoveAI's).
	virtual void	ClearAI( bool deleteAI = true, ArtificialIntelligence *ai = NULL );
	virtual bool	IsUpdateDue( MultiplayerPlayer *player );	// whether the object's state update goes to the player now; throttles by player count, connection and distance (name invented)

					PhysicsObjectClass( long id = 0 );
					PhysicsObjectClass( NiAVObject *object );
	virtual			~PhysicsObjectClass( void );

	static PhysicsObjectClass *	Cast( TGObject * );
	static PhysicsObjectClass *	ConstCast( TGObject * );
	static PhysicsObjectClass *	Create( NiAVObject * );
	void	ApplyForce( Force * );
	// Takes an NiPoint3: UnSerialize (0x5A1AF0) passes a local without a
	// destructor (no EH state), which a TGPoint3 would need.
	void	SetVelocity( const NiPoint3 * );
	void	SetAngularVelocity( const NiPoint3 *, int );
	void	SetAngularAcceleration( const NiPoint3 * );
	void	SetAngularAccelerationLinear( NiPoint3 *, NiPoint3 *, float );
	void	SetAngularDirectionType( int );
	static PhysicsObjectClass *	GetObject( SetClass *, char * );
	static PhysicsObjectClass *	GetObjectByID( SetClass *set, long id );
	static PhysicsObjectClass **	GetClassObjects( SetClass *set, int *count );		// invented name
	static int	GetNumClassObjects( SetClass *set );
	// The object a network message describes; NULL when its ID is taken (invented name).
	static PhysicsObjectClass *	CreateFromNetBuffer( char *buffer, int size );
	ArtificialIntelligence *	GetAI( void );
	bool	HasBuildingAIs( void );

	void			SetStatic( bool isStatic_ ) { isStatic = isStatic_; unknown105 = false; }
	bool			IsStatic( void ) { return isStatic; }
	float			GetMass( void ) { return mass; }
	void			SetMass( float mass_ ) { mass = mass_; }
	float			GetRotationalInertia( void ) { return rotationalInertia; }
	void			SetRotationalInertia( float inertia ) { rotationalInertia = inertia; }
	const NiPoint3 &	GetVelocity( void );		// the node's velocity; zero without a node
	const TGPoint3 &	GetVelocityTG( void ) { return static_cast<const TGPoint3 &>( GetVelocity() ); }
	const NiPoint3 &	GetAcceleration( void ) { return acceleration; }
	const NiPoint3 &	GetAngularAcceleration( void ) { return angularAcceleration; }
	// FUNCTION: STBC 0x00579a30 ?GetAngularVelocity@PhysicsObjectClass@@QAE?AVNiPoint3@@XZ @game/Torpedo
	NiPoint3		GetAngularVelocity( void ) { return angularAxis * angularSpeed; }
	// Where a body starting at a position moves in a time under a constant velocity and acceleration (invented name).
	NiPoint3		PredictPosition( const NiPoint3 &position, const NiPoint3 &velocity, const NiPoint3 &acceleration_, float time );
	// PredictPosition for the scripts (the SWIG wrapper PhysicsObjectClass_GetPredictedPosition, 0x607CC0).
	TGPoint3		GetPredictedPosition( const NiPoint3 *position, const NiPoint3 *velocity, const NiPoint3 *acceleration, float time );
	// Copies the motion state out: the node's translation, the velocity, the acceleration, the angular axis and
	// speed, the angular acceleration, its end and duration, and the rotation (name invented; the order
	// is the memory order of the members it reads).
	void			GetMotionState( NiPoint3 *position, NiPoint3 *velocity, NiPoint3 *acceleration, NiPoint3 *angularAxis, float *angularSpeed, NiPoint3 *angularAcceleration, NiPoint3 *angularAccelerationEnd, float *angularAccelerationDuration, NiMatrix3 *rotation );
	// Advances such a state by a time (OptimizedAvoidObstacles steps the ships it looks ahead with it): the
	// position and velocity by PredictPosition's rule, then the angular members through AdvanceRotation and
	// AdvanceAngularVelocity (name invented).
	void			AdvanceMotionState( float time, NiPoint3 *position, NiPoint3 *velocity, NiPoint3 *acceleration, NiPoint3 *angularAxis, float *angularSpeed, NiPoint3 *angularAcceleration, NiPoint3 *angularAccelerationEnd, float *angularAccelerationDuration, NiMatrix3 *rotation );
	// The rotation after a time (OptimizedFireScript, 0x484C8B, turns a subsystem's offset by it); the
	// SWIG wrapper PhysicsObjectClass_GetPredictedRotationTG returns it as a TGMatrix3.
	NiMatrix3		GetPredictedRotation( float time );
	// FUNCTION: STBC 0x00607e90 ?GetPredictedRotationTG@PhysicsObjectClass@@QAE?AVTGMatrix3@@M@Z @game/AppWrap
	TGMatrix3		GetPredictedRotationTG( float time ) { return GetPredictedRotation( time ); }
	// The angular velocity part of the step: the angular acceleration over the time left of its duration,
	// blended from start toward end (both written to; called by AdvanceRotation and AdvanceAngularVelocity;
	// name invented).
	void			InterpolateAngularAcceleration( NiPoint3 *startOut, NiPoint3 *blended, float time, float *duration, NiPoint3 *start, NiPoint3 *end );
	// Turns the rotation by the step's angular motion: about the world axes for angular direction type 0,
	// about the object's own axes for type 1 (name invented).
	void			AdvanceRotation( float time, NiPoint3 *angularAxis_, float *angularSpeed_, NiPoint3 *angularAcceleration_, NiPoint3 *angularAccelerationEnd_, float *angularAccelerationDuration_, NiMatrix3 *rotation );
	// Turns the angular velocity (axis and speed) by the step's angular acceleration, then counts the
	// acceleration's duration down, clearing both accelerations once it is spent (name invented).
	void			AdvanceAngularVelocity( float time, NiPoint3 *angularAxis_, float *angularSpeed_, NiPoint3 *angularAcceleration_, NiPoint3 *angularAccelerationEnd_, float *angularAccelerationDuration_ );
	const TGPoint3 &	GetAccelerationTG( void ) { return static_cast<const TGPoint3 &>( acceleration ); }
	const TGPoint3 &	GetAngularAccelerationTG( void ) { return static_cast<const TGPoint3 &>( angularAcceleration ); }
	NiPoint3		GetAngularVelocityTG( void ) { return GetAngularVelocity(); }
	int				GetAngularDirectionType( void ) { return angularDirectionType; }
	void			SetNetType( int netType_ ) { netType = netType_; }
	int				GetNetType( void ) { return netType; }
	void			SetDoNetUpdate( bool doNetUpdate_ ) { doNetUpdate = doNetUpdate_; }
	bool			IsDoingNetUpdate( void ) { return doNetUpdate; }
	void			SetUsePhysics( bool usePhysics_ ) { usePhysics = usePhysics_; }
	bool			IsUsingPhysics( void ) { return usePhysics; }

	// Register the class's handler methods by name, and add them to its table.
	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name

	void			DeleteMeStage1( TGEvent *event );
	void			ObjectDestroyedHandler( TGEvent *event );
	void			AIFinishedBuilding( TGEvent *event );

protected:
	void			InitObject( long id );		// invented name

	// The players' records of the state updates sent to them, by player ID
	// (IsUpdateDue, CreateUpdateMessage); owns its values; the key type is
	// unproven (name invented).
	NiTMap<unsigned int, PlayerUpdateRecord *>	updateRecords;	// 0x68
	// The receiving side of the state updates (ReadUpdateMessage): the
	// message times of the last part of each kind read, and the positions
	// the network AI is given. Names invented.
	float			lastPositionTime;		// 0x78 the last position read, whole or an offset
	float			lastForwardTime;		// 0x7C the last forward axis read
	float			lastUpTime;				// 0x80 the last up axis read
	float			lastSpeedTime;			// 0x84 the last speed read
	float			lastWholePositionTime;	// 0x88 the last whole position read
	float			lastExtrapolationTime;	// 0x8C the last time the position was extrapolated, none read for a second
	NiPoint3		netBasePosition;		// 0x90 the last whole (or extrapolated) position, the one the offsets read move; ReadNetState sets it
	NiPoint3		netPosition;			// 0x9C the base moved by the offsets read since; ReadNetState sets it
	NiPoint3		acceleration;		// 0xA8
	NiPoint3		angularAcceleration;	// 0xB4
	NiPoint3		angularAccelerationEnd;	// 0xC0 what the angular acceleration changes to, linearly, over angularAccelerationDuration (SetAngularAccelerationLinear; name invented)
	NiPoint3		angularAxis;		// 0xCC the axis of the angular velocity (invented name)
	float			mass;				// 0xD8 1 at first
	float			rotationalInertia;	// 0xDC 1 at first
	float			angularSpeed;		// 0xE0 the speed about angularAxis (invented name)
	float			angularAccelerationDuration;	// 0xE4 the time left of that change; 0 for a constant angular acceleration (name invented)
	int				angularDirectionType;	// 0xE8
	int				netType;			// 0xEC
	bool			usePhysics;			// 0xF0 true at first
	bool			doNetUpdate;		// 0xF1 true at first
	// The AIs SetAI keeps until the new ones finish building: the old AI's
	// ID by the new AI's, until AIFinishedBuilding removes the old one (name
	// invented). The key and value types are unproven; it is another
	// instantiation than the map at 0x68 (vtable 0x894268).
	NiTMap<long, long>	replacedAIs;		// 0xF4
	bool			isStatic;			// 0x104
	bool			unknown105;			// 0x105 cleared by SetStatic; nothing reads it

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__PHYSICSOBJECTCLASS_H__ */
