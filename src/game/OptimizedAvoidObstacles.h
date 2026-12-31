/*
===============================================================================

	OptimizedAvoidObstacles.h

	The optimized version of the script preprocessor AvoidObstacles
	(AI.Preprocessors): it looks ahead along the ship's motion for objects
	in the way and, when it finds one, steers the ship around it, skipping
	the contained AI while it does; the impulse engines' power setting is
	raised meanwhile and restored after.

	0x68 bytes: CreateFromScript (0x47F380) and Create (0x480D60) allocate
	that much.

	Evidence: the static initialiser 0x47F1B0 files the script class name
	"AvoidObstacles" with 0x47F380 in PreprocessingAI's list of optimized
	versions, and 0x47F150 files the stream create function 0x480D60 for
	the AI type 7. 0x47F380 calls the constructor 0x47F270 with the
	scripted AI, which it then deletes; the constructor and the stream
	constructor (0x480BE0) store the vtable 0x88BD9C (PreprocessingAI's 23
	slots: the destructor 0x47F310, Serialize 0x480B70, GetAIType
	0x47F2E0, IsAIType 0x47F2F0 and the preprocessing call 0x47F3F0
	are overridden). The class has no name string: it is named after
	OptimizedFireScript and OptimizedSelectTarget, the optimized versions
	the SWIG interface names. The steps of the avoiding take the names
	of the script's methods they port (scripts/AI/Preprocessors.py, class
	AvoidObstacles); the members and the steps the script doesn't have
	are named from what they do (invented).

===============================================================================
*/

#ifndef __OPTIMIZEDAVOIDOBSTACLES_H__
#define __OPTIMIZEDAVOIDOBSTACLES_H__

#include "PreprocessingAI.h"
#include "NiTList.h"
#include "NiPoint3.h"

class NiPoint3;
class ObjectClass;
class TGObject;
class ShipClass;

// The AI type of the class (slot 19).
#define AI_TYPE_AVOID_OBSTACLES		7

// An object the AI steers around, and a time of its own; the stream
// keeps both. The names are invented.
struct AvoidedObstacle {
	long				objectID;	// 0x00
	float				time;		// 0x04
};

/*
================
AvoidanceCandidate

An object near the ship's way, as the steering weighs it (0x20 bytes: AvoidObjects
allocates and fills them): an entry of the script's lpDirectionInfo, whose
tuple ( vPosition, vDirection, vObstacleVelocity, fBlockedDot, fFavorability )
names the members; the port drops the position. The struct's name is
invented.
================
*/
struct AvoidanceCandidate {
	NiPoint3			direction;			// 0x00 the script's vDirection: the unit vector from the ship to the object
	NiPoint3			obstacleVelocity;	// 0x0C the script's vObstacleVelocity: the object's velocity; zero for one that doesn't move
	float				blockedDot;			// 0x18 the script's fBlockedDot: the cosine of the half angle the object blocks, from the ship's radius and the object's and the distance; 0 when they overlap
	float				favorability;		// 0x1C the script's fFavorability: minus a constant over the distance
};

class OptimizedAvoidObstacles : public PreprocessingAI {
public:
	// Takes over the scripted AI's contained AI.
						OptimizedAvoidObstacles( PreprocessingAI *ai );
						OptimizedAvoidObstacles( TGStream *stream, bool *ok );
	virtual				~OptimizedAvoidObstacles( void );

	// ArtificialIntelligence
	virtual bool		Serialize( TGStream *stream );
	// FUNCTION: STBC 0x0047f2e0 ?GetAIType@OptimizedAvoidObstacles@@UAEHXZ @game/OptimizedAvoidObstacles
	virtual int			GetAIType( void ) { return AI_TYPE_AVOID_OBSTACLES; }
	// FUNCTION: STBC 0x0047f2f0 ?IsAIType@OptimizedAvoidObstacles@@UAE_NH@Z @game/OptimizedAvoidObstacles
	virtual bool		IsAIType( int type ) {
		if ( type == AI_TYPE_AVOID_OBSTACLES ) {
			return true;
		}
		return PreprocessingAI::IsAIType( type );
	}

	// PreprocessingAI
	virtual int			CallPreprocessingMethod( double time );

	// The optimized version of the scripted AI, which is deleted (invented
	// name).
	static ArtificialIntelligence *	CreateFromScript( PreprocessingAI *ai );
	// The stream constructor, for CreateFromStream.
	static ArtificialIntelligence *	Create( TGStream *stream );

protected:
	// The steps of the avoiding: the script's methods of the same names,
	// where it has one.
	// Looks for objects in the way of the ship's motion; true when there
	// is one, with the direction to steer and the impulse to use (the
	// script returns the pair, or None).
	bool				TestCourseOverride( ShipClass *ship, NiPoint3 *direction, float *impulse );

	// Drops the noted obstacles that aren't among the found objects when
	// their object is gone or was noted over a second ago, and adds the ones
	// that stay to the found objects (name invented).
	void				KeepNotedObstacles( NiTList<ObjectClass *> *found );

	// Whether the ship, with its personal space, would come near the object
	// within the prediction time: true at once for one already close, else
	// both are stepped and tested with WillCollide, the script's quadratic.
	bool				NeedToAvoid( ShipClass *ship, float personalSpaceRadius, ObjectClass *object );

	// Picks the direction to steer and the impulse to use among the
	// candidates the objects make: the best of the ones away from each object
	// and of the 26 directions of a 3x3x3 cube.
	void				AvoidObjects( ShipClass *ship, NiTList<ObjectClass *> *objects, NiPoint3 *direction, float *impulse );

	// The rating of a direction against the candidates.
	float				CalculateDirectionAppeal( ShipClass *ship, NiPoint3 *direction, NiTList<AvoidanceCandidate *> *candidates );

	// Whether the direction is out of every candidate's cone.
	bool				IsDirectionSafe( const NiPoint3 &direction, NiTList<AvoidanceCandidate *> *candidates );

	// Notes the object as one in the way, with the time (name invented).
	void				NoteObstacle( ObjectClass *object );

	// Whether two spheres, the first of the radius, each moving by the given
	// step from its position, touch within the fraction maxTime of the step:
	// the quadratic of the script's NeedToAvoid (name invented).
	static bool			WillCollide( NiPoint3 *position, NiPoint3 *step, NiPoint3 *otherPosition, NiPoint3 *otherStep, float radius, float maxTime );

	NiTList<AvoidedObstacle *>	obstacles;	// 0x4C owned records
	float				savedPowerPercentage;	// 0x64 the impulse engines' setting before the avoiding; -1 for none
};

#endif /* !__OPTIMIZEDAVOIDOBSTACLES_H__ */
