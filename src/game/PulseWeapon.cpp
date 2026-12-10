/*
===============================================================================

	PulseWeapon.cpp

===============================================================================
*/

#include <math.h>

#include "PulseWeapon.h"
#include "MultiplayerGame.h"
#include "TGBufferStream.h"
#include "TGMessage.h"
#include "TGNetwork.h"
#include "PulseWeaponProperty.h"
#include "PoweredSubsystem.h"
#include "PyEmbed.h"
#include "ShipClass.h"
#include "TGEventManager.h"
#include "TGObjPtrEvent.h"
#include "Torpedo.h"
#include "TGEventHandlerTable.h"
#include "TGStream.h"
#include <iostream>
#include "UtopiaModule.h"
#include "WeaponSystem.h"
#include "Game.h"
#include "SetClass.h"
#include "TGSound.h"
#include "TGSoundManager.h"
#include "TGSoundRegion.h"
#include "NiMath.h"
#include "TGMatrix3.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "TGModelUtils.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00577220 _$E528
// FUNCTION: STBC 0x00577240 _$E527

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00574dd0 _$E108
// FUNCTION: STBC 0x00574de0 _$E107
// FUNCTION: STBC 0x00574df0 _$E220
// FUNCTION: STBC 0x00574e00 _$E219
// FUNCTION: STBC 0x00574e10 _$E112
// FUNCTION: STBC 0x00574e20 _$E111
// FUNCTION: STBC 0x00574e30 _$E116
// FUNCTION: STBC 0x00574e40 _$E115
// FUNCTION: STBC 0x00574e50 _$E120
// FUNCTION: STBC 0x00574e60 _$E119
// FUNCTION: STBC 0x00574e70 _$E124
// FUNCTION: STBC 0x00574e80 _$E123
// FUNCTION: STBC 0x00574e90 _$E139
// FUNCTION: STBC 0x00574ea0 _$E138
// FUNCTION: STBC 0x00576a40 _$E227
// FUNCTION: STBC 0x00576a50 _$E226
// FUNCTION: STBC 0x00576a60 _$E240
// FUNCTION: STBC 0x00576a70 _$E239
// FUNCTION: STBC 0x00576a80 _$E144
// FUNCTION: STBC 0x00576a90 _$E143
// FUNCTION: STBC 0x00576aa0 _$E322
// FUNCTION: STBC 0x00576ab0 _$E321
// FUNCTION: STBC 0x00576ac0 _$E148
// FUNCTION: STBC 0x00576ad0 _$E147
// FUNCTION: STBC 0x00576ae0 _$E326
// FUNCTION: STBC 0x00576af0 _$E325
// FUNCTION: STBC 0x00576b00 _$E333
// FUNCTION: STBC 0x00576b10 _$E332
// FUNCTION: STBC 0x00576b20 _$E367
// FUNCTION: STBC 0x00576b30 _$E366
// FUNCTION: STBC 0x00576b40 _$E371
// FUNCTION: STBC 0x00576b50 _$E370
// FUNCTION: STBC 0x00576b60 _$E245
// FUNCTION: STBC 0x00576b70 _$E244
// FUNCTION: STBC 0x00576b80 _$E169
// FUNCTION: STBC 0x00576b90 _$E168
// FUNCTION: STBC 0x00576ba0 _$E173
// FUNCTION: STBC 0x00576bb0 _$E172
// FUNCTION: STBC 0x00576bc0 _$E177
// FUNCTION: STBC 0x00576bd0 _$E176
// FUNCTION: STBC 0x00576be0 _$E184
// FUNCTION: STBC 0x00576bf0 _$E183
// FUNCTION: STBC 0x00576c00 _$E188
// FUNCTION: STBC 0x00576c10 _$E187
// FUNCTION: STBC 0x00576c20 _$E194
// FUNCTION: STBC 0x00576c30 _$E193
// FUNCTION: STBC 0x00576c40 _$E375
// FUNCTION: STBC 0x00576c50 _$E374
// FUNCTION: STBC 0x00576c60 _$E379
// FUNCTION: STBC 0x00576c70 _$E378
// FUNCTION: STBC 0x00576c80 _$E383
// FUNCTION: STBC 0x00576c90 _$E382
// FUNCTION: STBC 0x00576ca0 _$E387
// FUNCTION: STBC 0x00576cb0 _$E386
// FUNCTION: STBC 0x00576cc0 _$E391
// FUNCTION: STBC 0x00576cd0 _$E390
// FUNCTION: STBC 0x00576ce0 _$E395
// FUNCTION: STBC 0x00576cf0 _$E394
// FUNCTION: STBC 0x00576d00 _$E399
// FUNCTION: STBC 0x00576d10 _$E398
// FUNCTION: STBC 0x00576d20 _$E403
// FUNCTION: STBC 0x00576d30 _$E402
// FUNCTION: STBC 0x00576d40 _$E407
// FUNCTION: STBC 0x00576d50 _$E406
// FUNCTION: STBC 0x00576d60 _$E411
// FUNCTION: STBC 0x00576d70 _$E410
// FUNCTION: STBC 0x00576d80 _$E250
// FUNCTION: STBC 0x00576d90 _$E249
// FUNCTION: STBC 0x00576da0 _$E415
// FUNCTION: STBC 0x00576db0 _$E414
// FUNCTION: STBC 0x00576dc0 _$E255
// FUNCTION: STBC 0x00576dd0 _$E254
// FUNCTION: STBC 0x00576de0 _$E419
// FUNCTION: STBC 0x00576df0 _$E418
// FUNCTION: STBC 0x00576e00 _$E423
// FUNCTION: STBC 0x00576e10 _$E422
// FUNCTION: STBC 0x00576e20 _$E427
// FUNCTION: STBC 0x00576e30 _$E426
// FUNCTION: STBC 0x00576e40 _$E431
// FUNCTION: STBC 0x00576e50 _$E430
// FUNCTION: STBC 0x00576e60 _$E260
// FUNCTION: STBC 0x00576e70 _$E259
// FUNCTION: STBC 0x00576e80 _$E435
// FUNCTION: STBC 0x00576e90 _$E434
// FUNCTION: STBC 0x00576ea0 _$E439
// FUNCTION: STBC 0x00576eb0 _$E438
// FUNCTION: STBC 0x00576ec0 _$E443
// FUNCTION: STBC 0x00576ed0 _$E442
// FUNCTION: STBC 0x00576ee0 _$E266
// FUNCTION: STBC 0x00576ef0 _$E265
// FUNCTION: STBC 0x00576f00 _$E271
// FUNCTION: STBC 0x00576f10 _$E270
// FUNCTION: STBC 0x00576f20 _$E281
// FUNCTION: STBC 0x00576f30 _$E280
// FUNCTION: STBC 0x00576f40 _$E447
// FUNCTION: STBC 0x00576f50 _$E446
// FUNCTION: STBC 0x00576f60 _$E286
// FUNCTION: STBC 0x00576f70 _$E285
// FUNCTION: STBC 0x00576f80 _$E451
// FUNCTION: STBC 0x00576f90 _$E450
// FUNCTION: STBC 0x00576fa0 _$E455
// FUNCTION: STBC 0x00576fb0 _$E454
// FUNCTION: STBC 0x00576fc0 _$E291
// FUNCTION: STBC 0x00576fd0 _$E290
// FUNCTION: STBC 0x00576fe0 _$E459
// FUNCTION: STBC 0x00576ff0 _$E458
// FUNCTION: STBC 0x00577000 _$E276
// FUNCTION: STBC 0x00577010 _$E275
// FUNCTION: STBC 0x00577020 _$E463
// FUNCTION: STBC 0x00577030 _$E462
// FUNCTION: STBC 0x00577040 _$E467
// FUNCTION: STBC 0x00577050 _$E466
// FUNCTION: STBC 0x00577060 _$E296
// FUNCTION: STBC 0x00577070 _$E295
// FUNCTION: STBC 0x00577080 _$E301
// FUNCTION: STBC 0x00577090 _$E300
// FUNCTION: STBC 0x005770a0 _$E471
// FUNCTION: STBC 0x005770b0 _$E470
// FUNCTION: STBC 0x005770c0 _$E475
// FUNCTION: STBC 0x005770d0 _$E474
// FUNCTION: STBC 0x005770e0 _$E479
// FUNCTION: STBC 0x005770f0 _$E478
// FUNCTION: STBC 0x00577100 _$E483
// FUNCTION: STBC 0x00577110 _$E482
// FUNCTION: STBC 0x00577120 _$E487
// FUNCTION: STBC 0x00577130 _$E486
// FUNCTION: STBC 0x00577140 _$E491
// FUNCTION: STBC 0x00577150 _$E490
// FUNCTION: STBC 0x00577160 _$E495
// FUNCTION: STBC 0x00577170 _$E494
// FUNCTION: STBC 0x00577180 _$E499
// FUNCTION: STBC 0x00577190 _$E498
// FUNCTION: STBC 0x005771a0 _$E306
// FUNCTION: STBC 0x005771b0 _$E305
// FUNCTION: STBC 0x005771c0 _$E503
// FUNCTION: STBC 0x005771d0 _$E502
// FUNCTION: STBC 0x005771e0 _$E311
// FUNCTION: STBC 0x005771f0 _$E310
// FUNCTION: STBC 0x00577200 _$E316
// FUNCTION: STBC 0x00577210 _$E315
// FUNCTION: STBC 0x00577250 _$E507
// FUNCTION: STBC 0x00577260 _$E506
// FUNCTION: STBC 0x00577270 _$E512
// FUNCTION: STBC 0x00577280 _$E511
// FUNCTION: STBC 0x00577290 _$E353
// FUNCTION: STBC 0x005772a0 _$E352

// Standard streams, handler tables and other file-scope statics.
// FUNCTION: STBC 0x00574d50 _$E208
// FUNCTION: STBC 0x00574d60 _$E205
// FUNCTION: STBC 0x00574d70 _$E207
// FUNCTION: STBC 0x00574d80 _$E206
// FUNCTION: STBC 0x00574d90 _$E214
// FUNCTION: STBC 0x00574da0 _$E211
// FUNCTION: STBC 0x00574db0 _$E213
// FUNCTION: STBC 0x00574dc0 _$E212
// FUNCTION: STBC 0x00574eb0 _$E518
// FUNCTION: STBC 0x00574ec0 _$E514
// FUNCTION: STBC 0x00574ed0 _$E517
// FUNCTION: STBC 0x00574ee0 _$E515

// How urgently a launch sound plays.
#define PULSE_LAUNCH_PRIORITY			0.5f
#define PLAYER_PULSE_LAUNCH_PRIORITY	0.9f

// What a pulse with guidance gets: a sharper turn and a longer guided life.
#define PULSE_TURN_SCALE				1.5f
#define PULSE_GUIDANCE_SCALE			1.25f

/*
================
PulseWeapon::Cast

The object as a PulseWeapon; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00574f00
PulseWeapon *PulseWeapon::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_PULSE_WEAPON ) ) {
		return (PulseWeapon *)object;
	}
	return NULL;
}

/*
================
PulseWeapon::GetProperty
================
*/
// FUNCTION: STBC 0x00574f30
PulseWeaponProperty *PulseWeapon::GetProperty( void ) {
	return (PulseWeaponProperty *)property;
}

/*
================
PulseWeapon::GetArcHeightAngleMin
================
*/
// FUNCTION: STBC 0x00574f40
float PulseWeapon::GetArcHeightAngleMin( void ) {
	return GetProperty()->GetArcHeightAngleMin();
}

/*
================
PulseWeapon::GetArcHeightAngleMax
================
*/
// FUNCTION: STBC 0x00574f50
float PulseWeapon::GetArcHeightAngleMax( void ) {
	return GetProperty()->GetArcHeightAngleMax();
}

/*
================
PulseWeapon::GetArcWidthAngleMin
================
*/
// FUNCTION: STBC 0x00574f60
float PulseWeapon::GetArcWidthAngleMin( void ) {
	return GetProperty()->GetArcWidthAngleMin();
}

/*
================
PulseWeapon::GetArcWidthAngleMax
================
*/
// FUNCTION: STBC 0x00574f70
float PulseWeapon::GetArcWidthAngleMax( void ) {
	return GetProperty()->GetArcWidthAngleMax();
}

/*
================
PulseWeapon::GetArcHeightAngles
================
*/
// FUNCTION: STBC 0x00574f80
void PulseWeapon::GetArcHeightAngles( float *min, float *max ) {
	*min = GetArcHeightAngleMin();
	*max = GetArcHeightAngleMax();
}

/*
================
PulseWeapon::GetArcWidthAngles
================
*/
// FUNCTION: STBC 0x00574fa0
void PulseWeapon::GetArcWidthAngles( float *min, float *max ) {
	*min = GetArcWidthAngleMin();
	*max = GetArcWidthAngleMax();
}

/*
================
PulseWeapon::GetCooldownTime
================
*/
// FUNCTION: STBC 0x00574fc0
float PulseWeapon::GetCooldownTime( void ) {
	return GetProperty()->GetCooldownTime();
}

/*
================
PulseWeapon::PulseWeapon

Ready to fire at once.
================
*/
// FUNCTION: STBC 0x00574fd0
PulseWeapon::PulseWeapon( long id ) : EnergyWeapon( id ) {
	lastFireTime = -100000.0f;
	launchSpeed = 1.0f;
	launchSound = NULL;
}

/*
================
PulseWeapon::GetObjType
================
*/
// FUNCTION: STBC 0x00575010
int PulseWeapon::GetObjType( void ) {
	return CT_PULSE_WEAPON;
}

// DATA: STBC 0x0098c918
TGEventHandlerTable PulseWeapon::classHandlers;

/*
================
PulseWeapon::GetClassName
================
*/
// FUNCTION: STBC 0x00575080
char *PulseWeapon::GetClassName( void ) {
	return "PulseWeapon";
}

/*
================
PulseWeapon::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00575090
char *PulseWeapon::GetSwigTypeName( void ) {
	return "_p_PulseWeapon";
}

/*
================
PulseWeapon::GetPythonClassName
================
*/
// FUNCTION: STBC 0x005750a0
char *PulseWeapon::GetPythonClassName( void ) {
	return "PulseWeaponPtr";
}

/*
================
PulseWeapon::GetClassHandlers
================
*/
// FUNCTION: STBC 0x005750b0
TGEventHandlerTable *PulseWeapon::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
PulseWeapon::CalculateWeaponAppeal

Full appeal while the weapon can fire, none otherwise.
================
*/
// FUNCTION: STBC 0x005750c0
float PulseWeapon::CalculateWeaponAppeal( void ) {
	return CanFire();
}

/*
================
PulseWeapon::~PulseWeapon

The launch sound's name is not freed.
================
*/
// FUNCTION: STBC 0x00575110
// FUNCTION: STBC 0x005750e0 ??_GPulseWeapon@@UAEPAXI@Z
PulseWeapon::~PulseWeapon( void ) {
}

/*
================
PulseWeapon::Update

The weapon recharges at its system's normal power while it is above its
disabled condition.
================
*/
// FUNCTION: STBC 0x00575120
void PulseWeapon::Update( float deltaTime ) {
	PoweredSubsystem *system = (PoweredSubsystem *)GetParentSubsystem();
	float condition = system->GetConditionPercentage();
	if ( condition > system->GetDisabledPercentage() ) {
		UpdateCharge( deltaTime, system->GetNormalPowerPercentage() );
	}
	EnergyWeapon::Update( deltaTime );
}

/*
================
PulseWeapon::VirtualSlot37
================
*/
// FUNCTION: STBC 0x00575170
float PulseWeapon::VirtualSlot37( void ) {
	return 1.0f;
}

/*
================
PulseWeapon::CanFire

Not while the ship is cloaked. A weapon that is not firing needs the
minimum firing charge, and every shot needs the charge of its power
setting; the cooldown must have passed since the last shot, and the
weapon must not be disabled.
================
*/
// FUNCTION: STBC 0x00575180
// PARKED: one register: retail loads the parent subsystem into eax for the disabled test, ours into edx
bool PulseWeapon::CanFire( void ) {
	if ( parentShip != NULL && parentShip->IsCloaked() == true ) {
		return false;
	}

	float now = UtopiaApp::GetApp()->GetGameTime();
	switch ( firing ) {
	case false:
		if ( GetMinFiringCharge() > chargeLevel ) {
			return false;
		}
	case true:
		if ( GetPowerScaled() > chargeLevel ) {
			return false;
		}
	default:
		if ( GetCooldownTime() + lastFireTime > now ) {
			return false;
		}
	}

	if ( GetOverallConditionPercentage() < GetDisabledPercentage() ) {
		return false;
	}
	return true;
}

/*
================
PulseWeapon::GetPowerScaled

The normal discharge rate, scaled by the power setting.
================
*/
// FUNCTION: STBC 0x00575230
float PulseWeapon::GetPowerScaled( void ) {
	// MATCH-PENDING: R17, named local only to stop VC6's tail jmp (retail call; ret); no fld/fstp copy shows it; the original spelling is open
	switch ( GetPowerSetting() ) {
	case 0:
		return GetNormalDischargeRate() * 0.5f;
	case 1: {
		float rate = GetNormalDischargeRate();
		return rate;
	}
	case 2:
		return GetNormalDischargeRate() * 2.0f;
	default:
		return 0.0f;
	}
}

/*
================
PulseWeapon::GetDamageScale

The damage a pulse does at the power setting.
================
*/
// FUNCTION: STBC 0x00575270
float PulseWeapon::GetDamageScale( void ) {
	switch ( GetPowerSetting() ) {
	case 0:
		return 0.2f;
	case 1:
		return 0.5f;
	case 2:
		return 1.0f;
	}
	return 0.0f;
}

/*
================
PulseWeapon::Fire

Launches a pulse at the weapon's target: the weapon system finds where the
target is, and the weapon stops firing when it can't. The pulse needs a
direction within the weapon's arcs; it costs the charge of the power
setting, and the weapon's and the ship's handlers hear of the shot. In
multiplayer the shot is sent to the other players.
================
*/
// FUNCTION: STBC 0x005752a0
bool PulseWeapon::Fire( float, bool playSound ) {
	if ( !CanFire() ) {
		return false;
	}

	ShipClass *ship = GetParentSubsystem()->GetParentShip();
	ObjectClass *targetObject = NULL;
	NiPoint3 targetPosition;
	if ( !( (WeaponSystem *)GetParentSubsystem() )->GetTargetPosition( &target, &targetPosition, &targetObject ) ) {
		StopFiring();
		return false;
	}

	// The target in the ship's frame. Nothing uses it.
	NiNode *node = ship->GetNode();
	NiPoint3 localPosition = TGModelUtils::WorldToLocalPoint( node, targetPosition );

	NiPoint3 direction;
	if ( !CanHitTarget( &targetPosition, &direction ) ) {
		return false;
	}

	Torpedo *pulse = CreatePulse( &direction, playSound );
	pulse->SetTarget( target.targetID );
	pulse->SetTargetOffset( target.offset );
	chargeLevel -= GetPowerScaled();
	lastFireTime = g_kUtopiaModule.GetGameTime();
	SetFiring(true);

	TGObjPtrEvent *event = new TGObjPtrEvent;
	event->SetSource( this );
	event->SetDestination( GetParentShip() );
	event->SetEventType( ET_WEAPON_FIRED );
	event->SetObjPtr( targetObject );
	g_kEventManager.AddEvent( event );

	if ( g_kUtopiaModule.IsMultiplayer() ) {
		SendCreatePulseMessage( pulse, playSound, &direction );
	}
	return true;
}

/*
================
PulseWeapon::SendCreatePulseMessage

Sends the other players the pulse just fired: the weapon, the firing
player, the direction and the flags, then the target when there is one.
The host sends it to every other player, a client to the host.
================
*/
// FUNCTION: STBC 0x00575480
void PulseWeapon::SendCreatePulseMessage( Torpedo *pulse, bool playSound, NiPoint3 *direction ) {
	TGNetwork *network = g_kUtopiaModule.GetNetwork();
	if ( network == NULL ) {
		return;
	}

	TGBufferStream stream;
	char buffer[1024];
	stream.AttachBuffer( buffer, sizeof( buffer ) );
	stream.WriteChar( CREATE_PULSE_MESSAGE );
	stream.WriteID( GetObjID() );
	stream.WriteChar( pulse->GetPlayerID() );
	stream.WriteUnitVector( direction->x, direction->y, direction->z );

	char flags = 0;
	if ( playSound ) {
		flags |= CREATE_PULSE_PLAY_SOUND;
	}
	ShipClass *targetShip = ShipClass::GetObjectByID( NULL, GetTargetID() );
	if ( targetShip != NULL ) {
		flags |= CREATE_PULSE_HAS_TARGET;
	}
	stream.WriteChar( flags );
	if ( targetShip != NULL ) {
		stream.WriteID( GetTargetID() );
	}

	TGMessage *message = new TGMessage;
	message->SetData( buffer, stream.GetPos() );
	message->SetGuaranteed( true );
	if ( g_kUtopiaModule.IsHost() ) {
		network->SendTGMessageToGroup( "NoMe", message );
	} else {
		network->SendTGMessage( network->GetHostID(), message, 0 );
	}
}

/*
================
PulseWeapon::CanHitTarget

Whether a pulse fired now from the weapon could hit the target at the point,
and the direction to fire it in. The pulse closes on the target at the ship's
speed less the target's, both along the line to the point, plus the launch
speed; it has to arrive within the pulse script's lifetime (8 seconds unless
GetLifetime says otherwise). The target's predicted position, seen from the
moving ship, has to be within 30 seconds' closing distance and in the
weapon's arc.
================
*/
// FUNCTION: STBC 0x00575610
// DRAFT: the launch position as location + rotation * point gives retail's call order and EH states; the predicted offset is a temporary (retail packs it into the ship velocity's dead slot) and the closing speed sums the two dot products as named terms; left: the closing *direction = predicted - position's operator= stays out of line (inline budget: own cost +11..+16, or 21..32 fewer units before it, with operator- still out)
bool PulseWeapon::CanHitTarget( NiPoint3 *targetPosition, NiPoint3 *direction ) {
	ShipSubsystem *system = GetParentSubsystem();
	ShipClass *ship = system->GetParentShip();
	PhysicsObjectClass *targetObject = PhysicsObjectClass::GetObjectByID( ship->GetContainingSet(), GetTargetID() );
	if ( targetObject != NULL ) {
		NiPoint3 position = ship->GetWorldLocation() + ship->GetWorldRotation() * TGPoint3( GetDamagePoint() );
		NiPoint3 target = *targetPosition;
		NiPoint3 toTarget = target - position;
		toTarget.Unitize();

		NiPoint3 shipVelocity = ship->GetVelocity();
		NiPoint3 targetVelocity = targetObject->GetVelocity();
		NiPoint3 targetAcceleration = targetObject->GetAcceleration();
		float targetSpeed = -targetVelocity.Dot( toTarget );
		float shipSpeed = shipVelocity.Dot( toTarget );
		float speed = targetSpeed + shipSpeed + launchSpeed;
		if ( speed > 0.0f ) {
			NiPoint3 distance = target - position;
			float time = distance.Length() / speed;
			if ( time > 0.0f ) {
				float lifetime = 8.0f;
				if ( PyEmbed::CallFunction( GetProperty()->GetModuleName(), "GetLifetime", "f", &lifetime, "()" ) == -1 ) {
					PyErr_Clear();
				}
				if ( lifetime >= time ) {
					NiPoint3 predicted;
					predicted = targetObject->PredictPosition( target, targetVelocity, targetAcceleration, time );
					predicted -= time * ship->GetVelocity();
					speed *= 30.0f;
					if ( speed * speed >= ( predicted - position ).SqrLength() && IsInArc( predicted ) == true ) {
						*direction = predicted - position;
						direction->Unitize();
						return true;
					}
				}
			}
		}
	}
	return false;
}

/*
================
PulseWeapon::IsInArc

Whether the point is in front of the weapon and within its width and height
arcs, measured about the weapon's forward direction.
================
*/
// FUNCTION: STBC 0x00575a60
bool PulseWeapon::IsInArc( NiPoint3 position ) {
	ShipClass *ship = GetParentShip();
	NiMatrix3 rotation( ship->GetWorldRotation() );

	NiPoint3 origin = ship->GetWorldLocation() + rotation * GetDamagePoint();
	NiPoint3 offset = position - origin;

	TGPoint3 forward, right, up;
	forward = rotation * GetProperty()->GetOrientationForward();
	right = rotation * GetProperty()->GetOrientationRight();
	up = rotation * GetProperty()->GetOrientationUp();

	float ahead = forward * offset;
	if ( ahead <= 0.0f ) {
		return false;
	}

	float side = right * offset;
	float above = up * offset;
	float horizontal = NiFastATan2( side, ahead );
	if ( GetArcWidthAngleMin() <= horizontal && horizontal <= GetArcWidthAngleMax() ) {
		float vertical = NiFastATan2( above, ahead );
		if ( GetArcHeightAngleMin() <= vertical && vertical <= GetArcHeightAngleMax() ) {
			return true;
		}
	}
	return false;
}

/*
================
PulseWeapon::CalculateRoughDirection

The direction the weapon points, in the world: the centre of its arc, turned
from forward by the width angle and then the height angle.
================
*/
// FUNCTION: STBC 0x00575db0
TGPoint3 PulseWeapon::CalculateRoughDirection( void ) {
	// BUG: the centre of the arc is the minimum plus half the maximum, not the
	// mean of the two (the same in the height angle below).
	float width = GetArcWidthAngleMin() + GetArcWidthAngleMax() * 0.5f;
	float widthSin = sinf( width );
	NiPoint3 direction = cosf( width ) * GetProperty()->GetOrientationForward() + widthSin * GetProperty()->GetOrientationRight();
	direction.Unitize();

	float height = GetArcHeightAngleMin() + GetArcHeightAngleMax() * 0.5f;
	float heightSin = sinf( height );
	direction = direction * cosf( height ) + GetProperty()->GetOrientationUp() * heightSin;
	direction.Unitize();

	return TGPoint3( GetParentShip()->GetWorldRotation() * TGPoint3( direction ) );
}

/*
================
PulseWeapon::CreatePulse

Creates a pulse at the weapon, in the ship's set, moving with the ship plus
the launch speed along the direction; NULL when the ship is in no set. The
pulse does the weapon's damage scale of its damage. The launch sound plays
from the ship when asked.
================
*/
// FUNCTION: STBC 0x00576080
// PARKED: stack frame: retail's launch position shares its slot with the TGPoint3 temporary of the damage point (a 0x24 byte frame); this build keeps them apart (0x30), the same wall as TorpedoTube::CreateTorpedo; every instruction otherwise matches
Torpedo *PulseWeapon::CreatePulse( NiPoint3 *direction, bool playSound ) {
	ShipClass *ship = parentShip;
	SetClass *set = ship->GetContainingSet();
	if ( set == NULL ) {
		return NULL;
	}

	NiPoint3 position = ship->GetWorldRotation() * GetDamagePoint() + ship->GetWorldLocation();
	Torpedo *pulse = Torpedo::Create( GetProperty()->GetModuleName(), position, 0 );

	NiPoint3 velocity = *direction * pulse->GetLaunchSpeed() + ship->GetVelocity();
	pulse->SetVelocity( &velocity );

	pulse->SetParent( ship );
	pulse->SetDamage( GetDamageScale() * pulse->GetDamage() );
	pulse->UpdateNodeOnly();
	set->AddObjectToSet( pulse, NULL );

	if ( g_kUtopiaModule.IsMultiplayer() ) {
		if ( ship != NULL ) {
			pulse->SetPlayerID( ship->GetNetPlayerID() );
		} else {
			pulse->SetPlayerID( 0 );
		}
	}

	if ( playSound == true && launchSound != NULL ) {
		TGSound *sound = g_kSoundManager.GetSound( launchSound );
		if ( sound != NULL ) {
			if ( sound->GetParentNode() != ship->GetNode() ) {
				sound->AttachToNode( ship->GetNode() );
			}
			TGSoundRegion *region = TGSoundRegion::GetRegion( set->GetName() );
			if ( region != NULL ) {
				region->AddSound( sound );
			}
			float priority = PULSE_LAUNCH_PRIORITY;
			if ( ship == Game::GetCurrentPlayer() ) {
				priority = PLAYER_PULSE_LAUNCH_PRIORITY;
			}
			sound->SetPriority( priority );
			sound->Play( true );
		}
	}
	return pulse;
}

/*
================
PulseWeapon::CreateNetPulse

The pulse another player fired: made as CreatePulse makes it, for the firing
player and the target the message names. A pulse with guidance gets a longer
life and a sharper turn; one without is set to fly at the target's predicted
position. NULL when the weapon has no parent ship in a set.
================
*/
// FUNCTION: STBC 0x005762b0
// PARKED: x87 operand order of the launch position's x fadd (retail loads the product first): operator+'s pt #265 against the location's temp #312, keys mod 8; c2keys --flip asks 2-4 more reader temps before it, which no spelling with evidence gives (a named launch velocity flips it but costs 18 points)
Torpedo *PulseWeapon::CreateNetPulse( bool playSound, int playerID, long targetID, NiPoint3 *direction ) {
	ShipClass *ship = parentShip;
	if ( ship == NULL ) {
		return NULL;
	}
	SetClass *set = ship->GetContainingSet();
	if ( set == NULL ) {
		return NULL;
	}

	NiPoint3 position = ship->GetWorldRotation() * GetDamagePoint() + ship->GetWorldLocation();
	Torpedo *pulse = Torpedo::Create( GetProperty()->GetModuleName(), position, 0 );

	pulse->SetVelocity( &( *direction * pulse->GetLaunchSpeed() + ship->GetVelocity() ) );

	pulse->SetParent( ship );
	pulse->SetDamage( GetDamageScale() * pulse->GetDamage() );
	pulse->UpdateNodeOnly();
	set->AddObjectToSet( pulse, NULL );

	if ( g_kUtopiaModule.IsMultiplayer() ) {
		pulse->SetPlayerID( playerID );
	}
	pulse->SetTarget( targetID );

	if ( playSound == true && launchSound != NULL ) {
		TGSound *sound = g_kSoundManager.GetSound( launchSound );
		if ( sound != NULL ) {
			if ( sound->GetParentNode() != ship->GetNode() ) {
				sound->AttachToNode( ship->GetNode() );
			}
			TGSoundRegion *region = TGSoundRegion::GetRegion( set->GetName() );
			if ( region != NULL ) {
				region->AddSound( sound );
			}
			sound->Play( true );
		}
	}

	float maxAngularAccel = pulse->GetMaxAngularAccel();
	float guidanceLifetime = pulse->GetGuidanceLifeTime();
	if ( maxAngularAccel != 0.0f && guidanceLifetime != 0.0f ) {
		guidanceLifetime *= PULSE_GUIDANCE_SCALE;
		pulse->SetMaxAngularAccel( maxAngularAccel * PULSE_TURN_SCALE );
		pulse->SetGuidanceLifetime( guidanceLifetime );
	} else {
		ShipClass *target = ShipClass::GetObjectByID( NULL, targetID );
		if ( target != NULL ) {
			NiPoint3 pulsePosition = pulse->GetTranslate();
			NiPoint3 targetPosition = target->GetWorldLocation();
			NiPoint3 pulseVelocity = pulse->GetVelocity();
			float speed = pulseVelocity.Length();
			NiPoint3 targetVelocity = target->GetVelocity();
			NiPoint3 targetAcceleration = target->GetAcceleration();
			if ( speed > 0.0f ) {
				NiPoint3 offset = targetPosition - pulsePosition;
				float time = offset.Length() / speed;
				if ( time > 0.0f ) {
					NiPoint3 predicted;
					predicted = target->PredictPosition( targetPosition, targetVelocity, targetAcceleration, time );
					pulseVelocity = predicted - pulsePosition;
					pulseVelocity.Unitize();
					pulseVelocity = pulseVelocity * speed;
					pulse->SetVelocity( &pulseVelocity );
				}
			}
		}
	}
	return pulse;
}

/*
================
PulseWeapon::FireDumb

Launches a pulse straight along the weapon's orientation, with no target
and no arc test; the shot costs the same, and the same handlers hear of it.
================
*/
// FUNCTION: STBC 0x005767d0
bool PulseWeapon::FireDumb( float, bool playSound ) {
	if ( !CanFire() ) {
		return false;
	}

	ShipClass *ship = GetParentShip();
	NiPoint3 direction = ship->GetWorldRotation() * GetProperty()->GetOrientationForward();
	Torpedo *pulse = CreatePulse( &direction, playSound );
	chargeLevel -= GetPowerScaled();
	lastFireTime = g_kUtopiaModule.GetGameTime();
	SetFiring(true);

	TGObjPtrEvent *event = new TGObjPtrEvent;
	event->SetSource( this );
	event->SetDestination( GetParentShip() );
	event->SetEventType( ET_WEAPON_FIRED );
	event->SetObjPtr( NULL );
	g_kEventManager.AddEvent( event );

	if ( g_kUtopiaModule.IsMultiplayer() ) {
		SendCreatePulseMessage( pulse, playSound, &direction );
	}
	return true;
}

/*
================
PulseWeapon::SetProperty

The launch speed and sound come from the property's script module.
================
*/
// FUNCTION: STBC 0x00576930
void PulseWeapon::SetProperty( SubsystemProperty *property_ ) {
	EnergyWeapon::SetProperty( property_ );

	PyEmbed::CallFunction( GetProperty()->GetModuleName(), "GetLaunchSpeed", "f", &launchSpeed, "" );
	PyEmbed::CallFunction( GetProperty()->GetModuleName(), "GetLaunchSound", "z", &launchSound, "" );
}

/*
================
PulseWeapon::Serialize
================
*/
// FUNCTION: STBC 0x005769a0
bool PulseWeapon::Serialize( TGStream *stream ) {
	if ( !EnergyWeapon::Serialize( stream ) ) {
		return false;
	}

	stream->WriteFloat( lastFireTime );
	stream->WriteFloat( launchSpeed );
	stream->WriteAllocatedString( launchSound );
	return true;
}

/*
================
PulseWeapon::UnSerialize
================
*/
// FUNCTION: STBC 0x005769f0
bool PulseWeapon::UnSerialize( TGStream *stream ) {
	if ( !EnergyWeapon::UnSerialize( stream ) ) {
		return false;
	}

	lastFireTime = stream->ReadFloat();
	launchSpeed = stream->ReadFloat();
	launchSound = stream->ReadAllocatedString( -1 );
	return true;
}
