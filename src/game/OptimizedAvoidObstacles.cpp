/*
===============================================================================

	OptimizedAvoidObstacles.cpp

===============================================================================
*/

#include <iostream>
#include <math.h>

#include "OptimizedAvoidObstacles.h"
#include "NiPoint3.h"
#include "AsteroidField.h"
#include "ImpulseEngineSubsystem.h"
#include "Nebula.h"
#include "NiMath.h"
#include "NiMatrix3.h"
#include "ObjectClass.h"
#include "Planet.h"
#include "PhysicsObjectClass.h"
#include "ProximityCheck.h"
#include "ProximityManager.h"
#include "SetClass.h"
#include "ShipClass.h"
#include "Torpedo.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004817c0 _$E516
// FUNCTION: STBC 0x004817e0 _$E515

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0047f080 _$E32
// FUNCTION: STBC 0x0047f090 _$E29
// FUNCTION: STBC 0x0047f0a0 _$E31
// FUNCTION: STBC 0x0047f0b0 _$E30
// FUNCTION: STBC 0x0047f0c0 _$E38
// FUNCTION: STBC 0x0047f0d0 _$E35
// FUNCTION: STBC 0x0047f0e0 _$E37
// FUNCTION: STBC 0x0047f0f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0047f100 _$E97
// FUNCTION: STBC 0x0047f110 _$E96
// FUNCTION: STBC 0x0047f120 _$E229
// FUNCTION: STBC 0x0047f130 _$E228
// FUNCTION: STBC 0x0047f5d0 _$E101
// FUNCTION: STBC 0x0047f5e0 _$E100
// FUNCTION: STBC 0x0047fa20 _$E105
// FUNCTION: STBC 0x0047fa30 _$E104
// FUNCTION: STBC 0x004800d0 _$E109
// FUNCTION: STBC 0x004800e0 _$E108
// FUNCTION: STBC 0x004806d0 _$E113
// FUNCTION: STBC 0x004806e0 _$E112
// FUNCTION: STBC 0x00480b00 _$E128
// FUNCTION: STBC 0x00480b10 _$E127
// FUNCTION: STBC 0x00480de0 _$E236
// FUNCTION: STBC 0x00480df0 _$E235
// FUNCTION: STBC 0x00480e00 _$E249
// FUNCTION: STBC 0x00480e10 _$E248
// FUNCTION: STBC 0x00480e20 _$E133
// FUNCTION: STBC 0x00480e30 _$E132
// FUNCTION: STBC 0x00480e40 _$E321
// FUNCTION: STBC 0x00480e50 _$E320
// FUNCTION: STBC 0x00480e60 _$E137
// FUNCTION: STBC 0x00480e70 _$E136
// FUNCTION: STBC 0x00480e80 _$E325
// FUNCTION: STBC 0x00480e90 _$E324
// FUNCTION: STBC 0x00480ea0 _$E332
// FUNCTION: STBC 0x00480eb0 _$E331
// FUNCTION: STBC 0x00480ec0 _$E351
// FUNCTION: STBC 0x00480ed0 _$E350
// FUNCTION: STBC 0x00480ee0 _$E355
// FUNCTION: STBC 0x00480ef0 _$E354
// FUNCTION: STBC 0x00480f00 _$E254
// FUNCTION: STBC 0x00480f10 _$E253
// FUNCTION: STBC 0x00480f20 _$E191
// FUNCTION: STBC 0x00480f30 _$E190
// FUNCTION: STBC 0x00480f40 _$E195
// FUNCTION: STBC 0x00480f50 _$E194
// FUNCTION: STBC 0x00480f60 _$E199
// FUNCTION: STBC 0x00480f70 _$E198
// FUNCTION: STBC 0x00480f80 _$E206
// FUNCTION: STBC 0x00480f90 _$E205
// FUNCTION: STBC 0x00480fa0 _$E210
// FUNCTION: STBC 0x00480fb0 _$E209
// FUNCTION: STBC 0x00480fc0 _$E216
// FUNCTION: STBC 0x00480fd0 _$E215
// FUNCTION: STBC 0x00480fe0 _$E359
// FUNCTION: STBC 0x00480ff0 _$E358
// FUNCTION: STBC 0x00481000 _$E363
// FUNCTION: STBC 0x00481010 _$E362
// FUNCTION: STBC 0x00481020 _$E367
// FUNCTION: STBC 0x00481030 _$E366
// FUNCTION: STBC 0x00481040 _$E371
// FUNCTION: STBC 0x00481050 _$E370
// FUNCTION: STBC 0x00481060 _$E375
// FUNCTION: STBC 0x00481070 _$E374
// FUNCTION: STBC 0x00481080 _$E379
// FUNCTION: STBC 0x00481090 _$E378
// FUNCTION: STBC 0x004810a0 _$E383
// FUNCTION: STBC 0x004810b0 _$E382
// FUNCTION: STBC 0x004810c0 _$E387
// FUNCTION: STBC 0x004810d0 _$E386
// FUNCTION: STBC 0x004810e0 _$E391
// FUNCTION: STBC 0x004810f0 _$E390
// FUNCTION: STBC 0x00481100 _$E395
// FUNCTION: STBC 0x00481110 _$E394
// FUNCTION: STBC 0x00481120 _$E259
// FUNCTION: STBC 0x00481130 _$E258
// FUNCTION: STBC 0x00481140 _$E399
// FUNCTION: STBC 0x00481150 _$E398
// FUNCTION: STBC 0x00481160 _$E264
// FUNCTION: STBC 0x00481170 _$E263
// FUNCTION: STBC 0x00481180 _$E403
// FUNCTION: STBC 0x00481190 _$E402
// FUNCTION: STBC 0x004811a0 _$E407
// FUNCTION: STBC 0x004811b0 _$E406
// FUNCTION: STBC 0x004811c0 _$E411
// FUNCTION: STBC 0x004811d0 _$E410
// FUNCTION: STBC 0x004811e0 _$E415
// FUNCTION: STBC 0x004811f0 _$E414
// FUNCTION: STBC 0x00481200 _$E171
// FUNCTION: STBC 0x00481210 _$E170
// FUNCTION: STBC 0x00481220 _$E419
// FUNCTION: STBC 0x00481230 _$E418
// FUNCTION: STBC 0x00481240 _$E423
// FUNCTION: STBC 0x00481250 _$E422
// FUNCTION: STBC 0x00481260 _$E427
// FUNCTION: STBC 0x00481270 _$E426
// FUNCTION: STBC 0x00481280 _$E270
// FUNCTION: STBC 0x00481290 _$E269
// FUNCTION: STBC 0x004812a0 _$E275
// FUNCTION: STBC 0x004812b0 _$E274
// FUNCTION: STBC 0x004812c0 _$E285
// FUNCTION: STBC 0x004812d0 _$E284
// FUNCTION: STBC 0x004812e0 _$E431
// FUNCTION: STBC 0x004812f0 _$E430
// FUNCTION: STBC 0x00481300 _$E290
// FUNCTION: STBC 0x00481310 _$E289
// FUNCTION: STBC 0x00481320 _$E435
// FUNCTION: STBC 0x00481330 _$E434
// FUNCTION: STBC 0x00481340 _$E439
// FUNCTION: STBC 0x00481350 _$E438
// FUNCTION: STBC 0x00481360 _$E295
// FUNCTION: STBC 0x00481370 _$E294
// FUNCTION: STBC 0x00481380 _$E443
// FUNCTION: STBC 0x00481390 _$E442
// FUNCTION: STBC 0x004813a0 _$E280
// FUNCTION: STBC 0x004813b0 _$E279
// FUNCTION: STBC 0x00481400 _$E447
// FUNCTION: STBC 0x00481410 _$E446
// FUNCTION: STBC 0x00481420 _$E451
// FUNCTION: STBC 0x00481430 _$E450
// FUNCTION: STBC 0x00481440 _$E300
// FUNCTION: STBC 0x00481450 _$E299
// FUNCTION: STBC 0x00481460 _$E305
// FUNCTION: STBC 0x00481470 _$E304
// FUNCTION: STBC 0x004814c0 _$E455
// FUNCTION: STBC 0x004814d0 _$E454
// FUNCTION: STBC 0x004814e0 _$E459
// FUNCTION: STBC 0x004814f0 _$E458
// FUNCTION: STBC 0x00481500 _$E463
// FUNCTION: STBC 0x00481510 _$E462
// FUNCTION: STBC 0x00481520 _$E467
// FUNCTION: STBC 0x00481530 _$E466
// FUNCTION: STBC 0x00481540 _$E471
// FUNCTION: STBC 0x00481550 _$E470
// FUNCTION: STBC 0x00481560 _$E475
// FUNCTION: STBC 0x00481570 _$E474
// FUNCTION: STBC 0x00481580 _$E479
// FUNCTION: STBC 0x00481590 _$E478
// FUNCTION: STBC 0x004815a0 _$E483
// FUNCTION: STBC 0x004815b0 _$E482
// FUNCTION: STBC 0x004815c0 _$E310
// FUNCTION: STBC 0x004815d0 _$E309
// FUNCTION: STBC 0x004815e0 _$E487
// FUNCTION: STBC 0x004815f0 _$E486
// FUNCTION: STBC 0x00481600 _$E166
// FUNCTION: STBC 0x00481610 _$E165
// FUNCTION: STBC 0x00481620 _$E315
// FUNCTION: STBC 0x00481630 _$E314
// FUNCTION: STBC 0x00481820 _$E491
// FUNCTION: STBC 0x00481830 _$E490
// FUNCTION: STBC 0x00481840 _$E496
// FUNCTION: STBC 0x00481850 _$E495
// FUNCTION: STBC 0x00481860 _$E500
// FUNCTION: STBC 0x00481870 _$E499

// The seconds between two looks while the ship steers around an object,
// and while the way is clear: the script's fMinimumUpdateDelay and
// fMaximumUpdateDelay (0.0 and 0.25 there).
static const float MINIMUM_UPDATE_DELAY = 0.0f;
static const float MAXIMUM_UPDATE_DELAY = 0.0f;

// How far ahead the ship's motion is predicted, in seconds (the script's
// fPredictionTime, 15.0 there), and the step the object tests advance by
// (name invented).
static const float PREDICTION_TIME = 10.0f;
static const float LOOK_AHEAD_STEP = 0.5f;

// The personal space radius, in ship radii: for a ship slower than the first
// speed, and for one faster than the second, with the blend between them
// (invented names; the script's fPersonalSpace is the slow value alone).
static const float SLOW_RADIUS_SCALE = 2.5f;
static const float FAST_RADIUS_SCALE = 4.0f;
static const float SLOW_SPEED = 0.1f;
static const float FAST_SPEED = 2.0f;

// The radius around the predicted position searched for objects is never
// smaller than this (the script's fMinimumRadius).
static const float MINIMUM_RADIUS = 225.0f;

// What a candidate's favorability is minus over its distance (name invented;
// the script divides fMinimumRadius here).
static const float FAVORABILITY_SCALE = 50.0f;

// Objects larger than the first radius are taken for the smaller of
// the scale of it and the radius plus the extra (invented names).
static const float MARGIN_RADIUS_THRESHOLD = 25.0f;
static const float MARGIN_EXTRA = 125.0f;
static const float MARGIN_SCALE = 1.25f;

// How long a noted obstacle is kept without a new sighting, in seconds
// (invented name).
static const float OBSTACLE_MEMORY = 1.0f;

// The impulse engines' power setting while the ship steers around an
// object (invented name).
static const float AVOIDING_POWER_PERCENTAGE = 1.25f;

// savedPowerPercentage when no setting is saved (invented name).
#define NO_POWER_PERCENTAGE		-1.0f

// FUNCTION: STBC 0x0047f140 _$E503
// FUNCTION: STBC 0x0047f150 _$E502
static AICreateFunctionRegistration avoidObstaclesRegistration( AI_TYPE_AVOID_OBSTACLES, OptimizedAvoidObstacles::Create );

// FUNCTION: STBC 0x0047f1a0 _$E506
// FUNCTION: STBC 0x0047f1b0 _$E505
static OptimizedVersionRegistration avoidObstaclesVersion( "AvoidObstacles", OptimizedAvoidObstacles::CreateFromScript );

/*
================
OptimizedAvoidObstacles::OptimizedAvoidObstacles
================
*/
// FUNCTION: STBC 0x0047f270 ??0OptimizedAvoidObstacles@@QAE@PAVPreprocessingAI@@@Z
OptimizedAvoidObstacles::OptimizedAvoidObstacles( PreprocessingAI *ai ) : PreprocessingAI( ai->GetObject(), ai->name ),
	obstacles( 2 ) {
	containedAI = ai->containedAI;
	ai->containedAI = NULL;
	containedAI->SetParentID( GetID() );
	SetInterruptable(ai->interruptable);
	savedPowerPercentage = NO_POWER_PERCENTAGE;
}

/*
================
OptimizedAvoidObstacles::GetAIType
================
*/
// FUNCTION: STBC 0x0047f2e0
int OptimizedAvoidObstacles::GetAIType( void ) {
	return AI_TYPE_AVOID_OBSTACLES;
}

/*
================
OptimizedAvoidObstacles::IsAIType
================
*/
// FUNCTION: STBC 0x0047f2f0
bool OptimizedAvoidObstacles::IsAIType( int type ) {
	if ( type == AI_TYPE_AVOID_OBSTACLES ) {
		return true;
	}
	return PreprocessingAI::IsAIType( type );
}

/*
================
OptimizedAvoidObstacles::~OptimizedAvoidObstacles
================
*/
// FUNCTION: STBC 0x0047f330
// FUNCTION: STBC 0x0047f310 ??_GOptimizedAvoidObstacles@@UAEPAXI@Z
OptimizedAvoidObstacles::~OptimizedAvoidObstacles( void ) {
}

/*
================
OptimizedAvoidObstacles::CreateFromScript
================
*/
// FUNCTION: STBC 0x0047f380
ArtificialIntelligence *OptimizedAvoidObstacles::CreateFromScript( PreprocessingAI *ai ) {
	ArtificialIntelligence *optimized = new OptimizedAvoidObstacles( ai );
	delete ai;
	return optimized;
}

/*
================
OptimizedAvoidObstacles::CallPreprocessingMethod

While an object is in the way the ship turns away from it at the
impulse found and the contained AI is skipped; the player's own ship
keeps its power setting.
================
*/
// FUNCTION: STBC 0x0047f3f0
int OptimizedAvoidObstacles::CallPreprocessingMethod( double time ) {
	if ( !forceUpdate && g_kUtopiaModule.GetGameTime() < nextUpdateTime ) {
		return preprocessStatus;
	}
	ForceStatusChange(PS_NORMAL);
	float now = g_kUtopiaModule.GetGameTime();
	nextUpdateTime = now + MAXIMUM_UPDATE_DELAY;

	ShipClass *ship = GetShip();
	if ( ship == NULL ) {
		return PS_DONE;
	}
	if ( ship->IsDoingInSystemWarp() ) {
		return PS_NORMAL;
	}
	ImpulseEngineSubsystem *impulseEngines = ship->GetImpulseEngineSubsystem();
	if ( impulseEngines == NULL || impulseEngines->IsDisabled() ) {
		return PS_NORMAL;
	}

	NiPoint3 direction;
	float impulse;
	if ( TestCourseOverride( ship, &direction, &impulse ) ) {
		ForceStatusChange(PS_SKIP_ACTIVE);
		ship->TurnTowardDirection( direction );
		ship->SetImpulse( impulse, TGPoint3::GetModelForward(), 0 );
		if ( !ship->IsPlayerShip() ) {
			if ( savedPowerPercentage == NO_POWER_PERCENTAGE ) {
				savedPowerPercentage = impulseEngines->GetPowerPercentageWanted();
			}
			impulseEngines->SetPowerPercentageWanted( AVOIDING_POWER_PERCENTAGE );
		}
		nextUpdateTime = g_kUtopiaModule.GetGameTime() + MINIMUM_UPDATE_DELAY;
	} else if ( savedPowerPercentage != NO_POWER_PERCENTAGE ) {
		impulseEngines->SetPowerPercentageWanted( savedPowerPercentage );
		savedPowerPercentage = NO_POWER_PERCENTAGE;
	}
	return preprocessStatus;
}

/*
================
OptimizedAvoidObstacles::TestCourseOverride

Looks along the ship's predicted motion for objects in the way; true when
there is one, with the direction to steer and the impulse to use. The port of
the script's TestCourseOverride, with the personal space blended by speed and
the obstacles kept for a while (NoteObstacle, KeepNotedObstacles).
================
*/
// FUNCTION: STBC 0x0047f5f0
// DRAFT: the found list is made after the first GetNextObject, as retail constructs it (its stores and EH state 0 follow the call at 0x47F81C; the proximity test's return destroys nothing); retail calls AddTail's AllocNode (0x417B30) out of line, which this build expands: share 142 against cost 131, one more inline site after AddTail or 48 units more spent before it (c2trace), not found
bool OptimizedAvoidObstacles::TestCourseOverride( ShipClass *ship, NiPoint3 *direction, float *impulse ) {
	SetClass *set = ship->GetContainingSet();
	if ( set == NULL ) {
		return false;
	}

	const NiPoint3 &velocity = ship->GetVelocity();
	NiPoint3 predicted = ship->GetPredictedPosition( &ship->GetWorldLocation(), &velocity, &ship->GetAcceleration(), PREDICTION_TIME );
	float distance = NiPoint3::VectorLength( predicted - ship->GetWorldLocation() );

	float personalSpaceRadius = ship->GetRadius() * SLOW_RADIUS_SCALE;
	float speed = ship->GetVelocity().Length();
	if ( speed >= SLOW_SPEED ) {
		if ( speed > FAST_SPEED ) {
			personalSpaceRadius = ship->GetRadius() * FAST_RADIUS_SCALE;
		} else {
			float t = ( speed - SLOW_SPEED ) / ( FAST_SPEED - SLOW_SPEED );
			personalSpaceRadius = ( ( 1.0f - t ) * SLOW_RADIUS_SCALE + FAST_RADIUS_SCALE * t ) * ship->GetRadius();
		}
	}
	float checkRadius = personalSpaceRadius + distance;
	if ( checkRadius < MINIMUM_RADIUS ) {
		checkRadius = MINIMUM_RADIUS;
	}

	ProximityManager *proximity = set->GetProximityManager();
	if ( proximity == NULL ) {
		return false;
	}

	ProximityManager::ObjectIterator *iterator = proximity->GetNearObjects( predicted, checkRadius, false );
	ObjectClass *object = proximity->GetNextObject( iterator );
	// the list is made here, after the first GetNextObject: retail constructs
	// it after that call (its exception state 0 starts at 0x47F81C), and the
	// returns above destroy nothing
	NiTList<ObjectClass *> found( 2 );
	while ( object != NULL ) {
		if ( object != ship && NeedToAvoid( ship, personalSpaceRadius, object ) ) {
			found.AddTail( object );
			NoteObstacle( object );
		}
		object = proximity->GetNextObject( iterator );
	}
	proximity->EndObjectIteration( iterator );

	KeepNotedObstacles( &found );
	if ( found.GetSize() == 0 ) {
		return false;
	}
	AvoidObjects( ship, &found, direction, impulse );
	return true;
}

/*
================
OptimizedAvoidObstacles::NoteObstacle

An object already noted gets the current time again; a new one is added.
================
*/
// FUNCTION: STBC 0x0047fa40
void OptimizedAvoidObstacles::NoteObstacle( TGObject *object ) {
	NiTListIterator pos = obstacles.GetHeadPos();
	while ( pos != NULL ) {
		AvoidedObstacle *obstacle = obstacles.GetNext( pos );
		if ( obstacle->objectID == object->GetObjID() ) {
			obstacle->time = g_kUtopiaModule.GetGameTime();
			return;
		}
	}
	AvoidedObstacle *obstacle = new AvoidedObstacle;
	obstacle->objectID = object->GetObjID();
	obstacle->time = g_kUtopiaModule.GetGameTime();
	obstacles.AddTail( obstacle );
}

/*
================
OptimizedAvoidObstacles::KeepNotedObstacles
================
*/
// FUNCTION: STBC 0x0047fb00
void OptimizedAvoidObstacles::KeepNotedObstacles( NiTList<ObjectClass *> *found ) {
	NiTListIterator pos = obstacles.GetHeadPos();
	while ( pos != NULL ) {
		NiTListIterator current = pos;
		AvoidedObstacle *obstacle = obstacles.GetNext( pos );

		bool isFound = false;
		NiTListIterator foundPos = found->GetHeadPos();
		while ( foundPos != NULL ) {
			ObjectClass *object = found->GetNext( foundPos );
			if ( object->GetObjID() == obstacle->objectID ) {
				isFound = true;
				break;
			}
		}
		if ( isFound ) {
			continue;
		}

		ObjectClass *object = ObjectClass::GetObjectByID( NULL, obstacle->objectID );
		if ( object == NULL || g_kUtopiaModule.GetGameTime() - obstacle->time > OBSTACLE_MEMORY ) {
			obstacles.RemovePos( current );
			delete obstacle;
		} else {
			found->AddTail( object );
		}
	}
}

/*
================
OptimizedAvoidObstacles::NeedToAvoid

The port of the script's NeedToAvoid: the types not avoided, then an object
already within the personal space, then a collision within the prediction
time, stepped here and solved by WillCollide.
================
*/
// FUNCTION: STBC 0x0047fca0
bool OptimizedAvoidObstacles::NeedToAvoid( ShipClass *ship, float personalSpaceRadius, ObjectClass *object ) {
	ShipClass *otherShip = ShipClass::Cast( object );
	if ( otherShip != NULL && otherShip->IsCloaked() ) {
		return false;
	}

	// 0x800A is the type of an object class not identified yet.
	int ignoredTypes[5] = { CT_PROXIMITY_CHECK, 0x800A, CT_TORPEDO, CT_ASTEROID_FIELD, CT_NEBULA };
	for ( unsigned int i = 0; i < 5; i++ ) {
		if ( object->IsTypeOf( ignoredTypes[i] ) ) {
			return false;
		}
	}

	float margin = object->GetRadius();
	if ( margin > MARGIN_RADIUS_THRESHOLD ) {
		float scaled = MARGIN_SCALE * margin;
		float extended = margin + MARGIN_EXTRA;
		margin = ( scaled > extended ) ? extended : scaled;
	}

	float distance = NiPoint3::VectorLength( ship->GetWorldLocation() - object->GetWorldLocation() );
	if ( distance < margin + personalSpaceRadius ) {
		return true;
	}

	NiPoint3 shipPosition, shipVelocity, shipAcceleration, shipAngularAxis, shipAngularAcceleration, shipUnknownC0;
	float shipAngularSpeed, shipUnknownE4;
	NiMatrix3 shipRotation;
	ship->GetMotionState( &shipPosition, &shipVelocity, &shipAcceleration, &shipAngularAxis, &shipAngularSpeed, &shipAngularAcceleration, &shipUnknownC0, &shipUnknownE4, &shipRotation );

	PhysicsObjectClass *physical = PhysicsObjectClass::Cast( object );
	NiPoint3 objectPosition, objectVelocity, objectAcceleration, objectAngularAxis, objectAngularAcceleration, objectUnknownC0;
	float objectAngularSpeed, objectUnknownE4;
	NiMatrix3 objectRotation;
	if ( physical != NULL ) {
		physical->GetMotionState( &objectPosition, &objectVelocity, &objectAcceleration, &objectAngularAxis, &objectAngularSpeed, &objectAngularAcceleration, &objectUnknownC0, &objectUnknownE4, &objectRotation );
	} else {
		objectPosition = object->GetWorldLocation();
		objectVelocity = NiPoint3::ZERO;
	}

	bool collides = false;
	for ( float elapsed = 0.0f; elapsed < PREDICTION_TIME; elapsed += LOOK_AHEAD_STEP ) {
		NiPoint3 shipBefore = shipPosition;
		NiPoint3 objectBefore = objectPosition;
		ship->AdvanceMotionState( LOOK_AHEAD_STEP, &shipPosition, &shipVelocity, &shipAcceleration, &shipAngularAxis, &shipAngularSpeed, &shipAngularAcceleration, &shipUnknownC0, &shipUnknownE4, &shipRotation );
		if ( physical != NULL ) {
			physical->AdvanceMotionState( LOOK_AHEAD_STEP, &objectPosition, &objectVelocity, &objectAcceleration, &objectAngularAxis, &objectAngularSpeed, &objectAngularAcceleration, &objectUnknownC0, &objectUnknownE4, &objectRotation );
		}
		object->IsTypeOf( CT_PLANET );	// BUG: redundant: the result is unused
		NiPoint3 objectStep = objectPosition - objectBefore;
		NiPoint3 shipStep = shipPosition - shipBefore;
		if ( WillCollide( &shipBefore, &shipStep, &objectBefore, &objectStep, personalSpaceRadius, 1.0f ) ) {
			collides = true;
			break;
		}
	}
	return collides;
}

/*
================
OptimizedAvoidObstacles::WillCollide

Solves |( position - otherPosition ) + t * ( step - otherStep )| = radius for
the first t at or after 0 and tests it against maxTime. The quadratic of the
AvoidObstacles preprocessor's NeedToAvoid (scripts/AI/Preprocessors.py): the
same a, b and c, the same root choice and the same -1 for no hit.
================
*/
// FUNCTION: STBC 0x004800f0
bool OptimizedAvoidObstacles::WillCollide( NiPoint3 *position, NiPoint3 *step, NiPoint3 *otherPosition, NiPoint3 *otherStep, float radius, float maxTime ) {
	NiPoint3 velocity = *step - *otherStep;
	NiPoint3 offset = *position - *otherPosition;

	float a = velocity.SqrLength();
	if ( a > 0.0f ) {
		float b = 2.0f * offset.Dot( velocity );
		float c = -( radius * radius ) + offset.SqrLength();
		float hitTime = -1.0f;
		float sqrtPart = b * b - 4.0f * a * c;
		if ( sqrtPart >= 0.0f ) {
			float root = (float)sqrt( sqrtPart );
			float t1 = ( -b + root ) / ( 2.0f * a );
			float t2 = ( -b - root ) / ( 2.0f * a );
			if ( t1 < t2 ) {
				if ( t1 >= 0.0f ) {
					hitTime = t1;
				} else {
					hitTime = t2;
				}
			} else {
				if ( t2 >= 0.0f ) {
					hitTime = t2;
				} else {
					hitTime = t1;
				}
			}
		}
		if ( hitTime >= 0.0f && hitTime < maxTime ) {
			return true;
		}
	}
	return false;
}

/*
================
OptimizedAvoidObstacles::AvoidObjects

The port of the script's AvoidObjects: the direction info of each object,
then the best of the directions away from them and of the cube's 26
(the script tries 8 random ones), and full impulse if the ship faces a safe
direction.
================
*/
// FUNCTION: STBC 0x00480250
// DRAFT: frame as retail's (the forward vector a temporary); left: retail keeps the iterator in ebx and the distance in ebp (ours the reverse), the zero in edi, and calls NiTList::Block's scalar deleting destructor (0x4817F0) at the end where this build expands it (share 61 against 50)
void OptimizedAvoidObstacles::AvoidObjects( ShipClass *ship, NiTList<ObjectClass *> *objects, NiPoint3 *direction, float *impulse ) {
	NiTList<AvoidanceCandidate *> candidates( 2 );

	NiTListIterator pos = objects->GetHeadPos();
	while ( pos != NULL ) {
		ObjectClass *object = objects->GetNext( pos );
		AvoidanceCandidate *candidate = new AvoidanceCandidate;
		candidate->direction = object->GetWorldLocation() - ship->GetWorldLocation();
		float distance = candidate->direction.Unitize();

		PhysicsObjectClass *physical = PhysicsObjectClass::Cast( object );
		if ( physical != NULL ) {
			candidate->obstacleVelocity = physical->GetVelocity();
		} else {
			candidate->obstacleVelocity = NiPoint3::ZERO;
		}

		if ( distance <= 0.0f ) {
			delete candidate;
		} else {
			float reach = object->GetRadius() + ship->GetRadius();
			if ( distance <= reach ) {
				candidate->blockedDot = 0.0f;
			} else {
				candidate->blockedDot = NiSqrt( distance * distance - reach * reach ) / distance;
			}
			candidate->favorability = -( FAVORABILITY_SCALE / distance );
			candidates.AddTail( candidate );
		}
	}

	float best = -NI_INFINITY;
	pos = candidates.GetHeadPos();
	while ( pos != NULL ) {
		AvoidanceCandidate *candidate = candidates.GetNext( pos );
		NiPoint3 away = -candidate->direction;
		float rating = CalculateDirectionAppeal( ship, &away, &candidates );
		if ( rating > best ) {
			best = rating;
			*direction = away;
		}
	}

	for ( int x = -1; x <= 1; x++ ) {
		for ( int y = -1; y <= 1; y++ ) {
			for ( int z = -1; z <= 1; z++ ) {
				if ( x == 0 && y == 0 && z == 0 ) {
					continue;
				}
				NiPoint3 cell( (float)x, (float)y, (float)z );
				cell.Unitize();
				float rating = CalculateDirectionAppeal( ship, &cell, &candidates );
				if ( rating > best ) {
					best = rating;
					*direction = cell;
				}
			}
		}
	}

	if ( IsDirectionSafe( ship->GetWorldForwardTG(), &candidates ) ) {
		*impulse = 1.0f;
	} else {
		*impulse = 0.0f;
	}

	while ( candidates.GetSize() != 0 ) {
		delete candidates.RemoveHead();
	}
}

/*
================
OptimizedAvoidObstacles::CalculateDirectionAppeal

The C++ port of the AvoidObstacles preprocessor's CalculateDirectionAppeal
(scripts/AI/Preprocessors.py): each term an appeal added to the overall appeal.
================
*/
// FUNCTION: STBC 0x004806f0
// DRAFT: calls, branches and frame as retail's; left: the operand order of three sums (the cone dot x, y, z where VC6's sort puts the plain-dereference x term last; the heading dot z, x, y; the cross's z * pt.x)
float OptimizedAvoidObstacles::CalculateDirectionAppeal( ShipClass *ship, NiPoint3 *direction, NiTList<AvoidanceCandidate *> *candidates ) {
	float overallAppeal = 0.0f;
	NiTListIterator pos = candidates->GetHeadPos();
	while ( pos != NULL ) {
		AvoidanceCandidate *candidate = candidates->GetNext( pos );
		float appeal;

		// a direction into the object's cone is penalised by its weight
		float dot = candidate->direction.Dot( *direction );
		if ( dot >= candidate->blockedDot ) {
			appeal = candidate->favorability * 3.25f;
			overallAppeal += appeal;
			continue;
		}

		NiPoint3 heading = candidate->obstacleVelocity;
		if ( heading.Unitize() > 0.0625f ) {
			// a moving object: the direction's alignment with its heading, and how
			// the turn about the heading compares with the object's own
			float side = heading.Dot( *direction );
			if ( side < 0.0f ) {
				side = -side;
			}
			appeal = ( side - 0.5f ) * candidate->favorability * 2.0f;
			overallAppeal += appeal;

			NiPoint3 axis = candidate->direction.Cross( candidate->obstacleVelocity );
			axis.Unitize();
			NiPoint3 turn = TGPoint3( *direction ).GetPerpendicularComponent( TGPoint3( candidate->obstacleVelocity ) );
			NiPoint3 objectTurn = TGPoint3( candidate->direction ).GetPerpendicularComponent( TGPoint3( candidate->obstacleVelocity ) );
			turn.Unitize();
			objectTurn.Unitize();
			float turnAlignment = turn.Dot( objectTurn );
			if ( turnAlignment >= 0.0f ) {
				appeal = ( turnAlignment - 0.5f ) * candidate->favorability * 2.0f;
			} else {
				appeal = ( -1.0f - turnAlignment ) * candidate->favorability;
			}
			overallAppeal += appeal;
		} else {
			float alignment = direction->Dot( candidate->direction );
			appeal = ( ( ( alignment + 1.0f ) / ( candidate->blockedDot + 1.0f ) - 0.5f ) * 2.0f ) * candidate->favorability;
			overallAppeal += appeal;
		}

		// the ship's own heading is preferred
		appeal = ship->GetWorldForward().Dot( *direction ) * ( candidate->favorability * -0.25f );
		overallAppeal += appeal;
	}
	return overallAppeal;
}

/*
================
OptimizedAvoidObstacles::IsDirectionSafe

The script's IsDirectionSafe.
================
*/
// FUNCTION: STBC 0x00480b20
bool OptimizedAvoidObstacles::IsDirectionSafe( const NiPoint3 &direction, NiTList<AvoidanceCandidate *> *candidates ) {
	NiTListIterator pos = candidates->GetHeadPos();
	while ( pos != NULL ) {
		AvoidanceCandidate *candidate = candidates->GetNext( pos );
		if ( candidate->direction.Dot( direction ) >= candidate->blockedDot ) {
			return false;
		}
	}
	return true;
}

/*
================
OptimizedAvoidObstacles::Serialize
================
*/
// FUNCTION: STBC 0x00480b70
bool OptimizedAvoidObstacles::Serialize( TGStream *stream ) {
	if ( !PreprocessingAI::Serialize( stream ) ) {
		return false;
	}
	stream->WriteInt( obstacles.GetSize() );
	NiTListIterator pos = obstacles.GetHeadPos();
	while ( pos != NULL ) {
		AvoidedObstacle *obstacle = obstacles.GetNext( pos );
		stream->WriteID( obstacle->objectID );
		stream->WriteFloat( obstacle->time );
	}
	stream->WriteFloat( savedPowerPercentage );
	return true;
}

/*
================
OptimizedAvoidObstacles::OptimizedAvoidObstacles
================
*/
// FUNCTION: STBC 0x00480be0 ??0OptimizedAvoidObstacles@@QAE@PAVTGStream@@PA_N@Z
OptimizedAvoidObstacles::OptimizedAvoidObstacles( TGStream *stream, bool *ok ) : PreprocessingAI( stream, ok ),
	obstacles( 2 ) {
	if ( *ok ) {
		for ( int i = stream->ReadInt() - 1; i >= 0; i-- ) {
			AvoidedObstacle *obstacle = new AvoidedObstacle;
			obstacle->objectID = stream->ReadID();
			obstacle->time = stream->ReadFloat();
			obstacles.AddTail( obstacle );
		}
		savedPowerPercentage = stream->ReadFloat();
	}
}

/*
================
OptimizedAvoidObstacles::Create
================
*/
// FUNCTION: STBC 0x00480d60
ArtificialIntelligence *OptimizedAvoidObstacles::Create( TGStream *stream ) {
	bool ok = true;
	OptimizedAvoidObstacles *ai = new OptimizedAvoidObstacles( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}
