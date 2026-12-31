/*
===============================================================================

	ShipClassSetup.cpp

	ShipClass's setup from its model's properties: the subsystems built
	from their properties, and their attachment to the ship's systems.
	The unit's name is invented: retail keeps it as a unit of its own
	(0x5B3C20-0x5B5B40, between ShipClass's and ShipSubsystems' units,
	bounded by its <iostream> quad and locale-id pair, its statics in
	.bss 0x98E90C-0x98EA30), and no string names it.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ShipClass.h"
#include "CloakingSubsystem.h"
#include "EngineProperty.h"
#include "ImpulseEngineSubsystem.h"
#include "PhaserBank.h"
#include "PhaserSystem.h"
#include "PoweredSubsystem.h"
#include "PulseWeapon.h"
#include "PulseWeaponSystem.h"
#include "ShipProperty.h"
#include "TorpedoSystem.h"
#include "TorpedoTube.h"
#include "TractorBeamProjector.h"
#include "TractorBeamSystem.h"
#include "WarpEngineSubsystem.h"
#include "Weapon.h"
#include "WeaponSystem.h"
#include "HullClass.h"
#include "PowerSubsystem.h"
#include "RepairSubsystem.h"
#include "SensorSubsystem.h"
#include "ShieldClass.h"
#include "PhaserProperty.h"
#include "PulseWeaponProperty.h"
#include "TractorBeamProperty.h"
#include "TorpedoTubeProperty.h"
#include "TorpedoSystemProperty.h"
#include "WeaponSystemProperty.h"
#include "SubsystemProperty.h"
#include "PowerProperty.h"
#include "RepairSubsystemProperty.h"
#include "CloakingSubsystemProperty.h"
#include "ShieldProperty.h"
#include "ImpulseEngineProperty.h"
#include "WarpEngineProperty.h"
#include "HullProperty.h"
#include "SensorProperty.h"
#include "BlinkingLightProperty.h"
#include "BlinkingLightUnit.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005b3c20 _$E36
// FUNCTION: STBC 0x005b3c30 _$E33
// FUNCTION: STBC 0x005b3c40 _$E35
// FUNCTION: STBC 0x005b3c50 _$E34
// FUNCTION: STBC 0x005b3c60 _$E42
// FUNCTION: STBC 0x005b3c70 _$E39
// FUNCTION: STBC 0x005b3c80 _$E41
// FUNCTION: STBC 0x005b3c90 _$E40

// A static of an included header: its initialiser with a guard byte, and the exit-time registration.
// FUNCTION: STBC 0x005b5ab0 _$E613
// FUNCTION: STBC 0x005b5ad0 _$E612

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005b3ca0 _$E87
// FUNCTION: STBC 0x005b3cb0 _$E86
// FUNCTION: STBC 0x005b3cc0 _$E91
// FUNCTION: STBC 0x005b3cd0 _$E90
// FUNCTION: STBC 0x005b3ce0 _$E111
// FUNCTION: STBC 0x005b3cf0 _$E110
// FUNCTION: STBC 0x005b3d00 _$E115
// FUNCTION: STBC 0x005b3d10 _$E114
// FUNCTION: STBC 0x005b3d20 _$E119
// FUNCTION: STBC 0x005b3d30 _$E118
// FUNCTION: STBC 0x005b3d40 _$E123
// FUNCTION: STBC 0x005b3d50 _$E122
// FUNCTION: STBC 0x005b3d60 _$E129
// FUNCTION: STBC 0x005b3d70 _$E128
// FUNCTION: STBC 0x005b3d80 _$E140
// FUNCTION: STBC 0x005b3d90 _$E139
// FUNCTION: STBC 0x005b3da0 _$E154
// FUNCTION: STBC 0x005b3db0 _$E153
// FUNCTION: STBC 0x005b3dc0 _$E159
// FUNCTION: STBC 0x005b3dd0 _$E158
// FUNCTION: STBC 0x005b3de0 _$E168
// FUNCTION: STBC 0x005b3df0 _$E167
// FUNCTION: STBC 0x005b3e00 _$E172
// FUNCTION: STBC 0x005b3e10 _$E171
// FUNCTION: STBC 0x005b4ff0 _$E179
// FUNCTION: STBC 0x005b5000 _$E178
// FUNCTION: STBC 0x005b5010 _$E186
// FUNCTION: STBC 0x005b5020 _$E185
// FUNCTION: STBC 0x005b53b0 _$E196
// FUNCTION: STBC 0x005b53c0 _$E195
// FUNCTION: STBC 0x005b53d0 _$E200
// FUNCTION: STBC 0x005b53e0 _$E199
// FUNCTION: STBC 0x005b53f0 _$E205
// FUNCTION: STBC 0x005b5400 _$E204
// FUNCTION: STBC 0x005b5410 _$E210
// FUNCTION: STBC 0x005b5420 _$E209
// FUNCTION: STBC 0x005b5430 _$E219
// FUNCTION: STBC 0x005b5440 _$E218
// FUNCTION: STBC 0x005b5450 _$E223
// FUNCTION: STBC 0x005b5460 _$E222
// FUNCTION: STBC 0x005b5470 _$E230
// FUNCTION: STBC 0x005b5480 _$E229
// FUNCTION: STBC 0x005b5490 _$E234
// FUNCTION: STBC 0x005b54a0 _$E233
// FUNCTION: STBC 0x005b54b0 _$E240
// FUNCTION: STBC 0x005b54c0 _$E239
// FUNCTION: STBC 0x005b54d0 _$E244
// FUNCTION: STBC 0x005b54e0 _$E243
// FUNCTION: STBC 0x005b54f0 _$E248
// FUNCTION: STBC 0x005b5500 _$E247
// FUNCTION: STBC 0x005b5510 _$E252
// FUNCTION: STBC 0x005b5520 _$E251
// FUNCTION: STBC 0x005b5530 _$E256
// FUNCTION: STBC 0x005b5540 _$E255
// FUNCTION: STBC 0x005b5550 _$E260
// FUNCTION: STBC 0x005b5560 _$E259
// FUNCTION: STBC 0x005b5570 _$E264
// FUNCTION: STBC 0x005b5580 _$E263
// FUNCTION: STBC 0x005b5590 _$E268
// FUNCTION: STBC 0x005b55a0 _$E267
// FUNCTION: STBC 0x005b55b0 _$E272
// FUNCTION: STBC 0x005b55c0 _$E271
// FUNCTION: STBC 0x005b55d0 _$E276
// FUNCTION: STBC 0x005b55e0 _$E275
// FUNCTION: STBC 0x005b55f0 _$E281
// FUNCTION: STBC 0x005b5600 _$E280
// FUNCTION: STBC 0x005b5610 _$E286
// FUNCTION: STBC 0x005b5620 _$E285
// FUNCTION: STBC 0x005b5630 _$E290
// FUNCTION: STBC 0x005b5640 _$E289
// FUNCTION: STBC 0x005b5650 _$E295
// FUNCTION: STBC 0x005b5660 _$E294
// FUNCTION: STBC 0x005b5670 _$E299
// FUNCTION: STBC 0x005b5680 _$E298
// FUNCTION: STBC 0x005b5690 _$E303
// FUNCTION: STBC 0x005b56a0 _$E302
// FUNCTION: STBC 0x005b56b0 _$E307
// FUNCTION: STBC 0x005b56c0 _$E306
// FUNCTION: STBC 0x005b56d0 _$E311
// FUNCTION: STBC 0x005b56e0 _$E310
// FUNCTION: STBC 0x005b56f0 _$E316
// FUNCTION: STBC 0x005b5700 _$E315
// FUNCTION: STBC 0x005b5710 _$E320
// FUNCTION: STBC 0x005b5720 _$E319
// FUNCTION: STBC 0x005b5730 _$E324
// FUNCTION: STBC 0x005b5740 _$E323
// FUNCTION: STBC 0x005b5750 _$E328
// FUNCTION: STBC 0x005b5760 _$E327
// FUNCTION: STBC 0x005b5770 _$E334
// FUNCTION: STBC 0x005b5780 _$E333
// FUNCTION: STBC 0x005b5790 _$E339
// FUNCTION: STBC 0x005b57a0 _$E338
// FUNCTION: STBC 0x005b57b0 _$E344
// FUNCTION: STBC 0x005b57c0 _$E343
// FUNCTION: STBC 0x005b57d0 _$E348
// FUNCTION: STBC 0x005b57e0 _$E347
// FUNCTION: STBC 0x005b57f0 _$E353
// FUNCTION: STBC 0x005b5800 _$E352
// FUNCTION: STBC 0x005b5810 _$E357
// FUNCTION: STBC 0x005b5820 _$E356
// FUNCTION: STBC 0x005b5830 _$E361
// FUNCTION: STBC 0x005b5840 _$E360
// FUNCTION: STBC 0x005b5850 _$E366
// FUNCTION: STBC 0x005b5860 _$E365
// FUNCTION: STBC 0x005b5870 _$E370
// FUNCTION: STBC 0x005b5880 _$E369
// FUNCTION: STBC 0x005b5890 _$E375
// FUNCTION: STBC 0x005b58a0 _$E374
// FUNCTION: STBC 0x005b58b0 _$E379
// FUNCTION: STBC 0x005b58c0 _$E378
// FUNCTION: STBC 0x005b58d0 _$E383
// FUNCTION: STBC 0x005b58e0 _$E382
// FUNCTION: STBC 0x005b58f0 _$E388
// FUNCTION: STBC 0x005b5900 _$E387
// FUNCTION: STBC 0x005b5910 _$E393
// FUNCTION: STBC 0x005b5920 _$E392
// FUNCTION: STBC 0x005b5930 _$E397
// FUNCTION: STBC 0x005b5940 _$E396
// FUNCTION: STBC 0x005b5950 _$E401
// FUNCTION: STBC 0x005b5960 _$E400
// FUNCTION: STBC 0x005b5970 _$E406
// FUNCTION: STBC 0x005b5980 _$E405
// FUNCTION: STBC 0x005b5990 _$E410
// FUNCTION: STBC 0x005b59a0 _$E409
// FUNCTION: STBC 0x005b59b0 _$E414
// FUNCTION: STBC 0x005b59c0 _$E413
// FUNCTION: STBC 0x005b59d0 _$E418
// FUNCTION: STBC 0x005b59e0 _$E417
// FUNCTION: STBC 0x005b59f0 _$E422
// FUNCTION: STBC 0x005b5a00 _$E421
// FUNCTION: STBC 0x005b5a10 _$E431
// FUNCTION: STBC 0x005b5a20 _$E430
// FUNCTION: STBC 0x005b5a30 _$E436
// FUNCTION: STBC 0x005b5a40 _$E435
// FUNCTION: STBC 0x005b5a50 _$E440
// FUNCTION: STBC 0x005b5a60 _$E439
// FUNCTION: STBC 0x005b5a70 _$E445
// FUNCTION: STBC 0x005b5a80 _$E444
// FUNCTION: STBC 0x005b5a90 _$E450
// FUNCTION: STBC 0x005b5aa0 _$E449
// FUNCTION: STBC 0x005b5ae0 _$E520
// FUNCTION: STBC 0x005b5af0 _$E519
// FUNCTION: STBC 0x005b5b00 _$E525
// FUNCTION: STBC 0x005b5b10 _$E524
// FUNCTION: STBC 0x005b5b20 _$E529
// FUNCTION: STBC 0x005b5b30 _$E528

/*
================
ShipClass::FinishSetupProperties

Calls LinkSubsystem for each of the ship's subsystems.
================
*/
// FUNCTION: STBC 0x005b3e20
void ShipClass::FinishSetupProperties( void ) {
	NiTListIterator pos = subsystems.list.GetHeadPos();
	while ( pos ) {
		LinkSubsystem( subsystems.list.GetNext( pos ) );
	}
}

/*
================
ShipClass::AddSubsystem

Adds the subsystem to the ship's list. Unless it is a weapon system, a
weapon, the warp engines or the cloak, it also goes in the second list.
================
*/
// FUNCTION: STBC 0x005b3e50
void ShipClass::AddSubsystem( ShipSubsystem *subsystem ) {
	subsystems.list.AddTail( subsystem );
	if ( subsystem->IsTypeOf( CT_PHASER_SYSTEM )
		|| subsystem->IsTypeOf( CT_TRACTOR_BEAM_SYSTEM )
		|| subsystem->IsTypeOf( CT_PHASER_BANK )
		|| subsystem->IsTypeOf( CT_TORPEDO_TUBE )
		|| subsystem->IsTypeOf( CT_TRACTOR_BEAM_PROJECTOR )
		|| subsystem->IsTypeOf( CT_PULSE_WEAPON )
		|| subsystem->IsTypeOf( CT_WARP_ENGINE_SUBSYSTEM )
		|| subsystem->IsTypeOf( CT_CLOAKING_SUBSYSTEM ) ) {
		return;
	}
	subsystems.updateList.AddTail( subsystem );
}

/*
================
ShipClass::SetupProperty

Takes one of the model's properties: the ship's own property, a blinking
light, or a subsystem's property, for which it builds the subsystem, gives
it the property and adds it to the ship. A primary system becomes the
ship's system of its kind. The weapons' orientations are made unit vectors
first (a zero forward becomes the model's forward, a zero up or right the
model's up or right), and their arcs ordered.
================
*/
// FUNCTION: STBC 0x005b3fb0
// PARKED: inline budget: the body and frame are retail's; retail calls TGPoolManager::AllocateObject (0x40F030) out of line for every Create but the tube's and the projector's and Length out of line in the pulse case. Exact only with a header change that costs a match (Creates that pass the file and line to operator new) and, in each arc's if, the two angles named, exchanged by an invented Swap that holds both in locals, and set, with one-statement ifs unbraced: the text and its arithmetic are on the card; std::swap in its place leaves the order of the sums at 0x5B4CA8 and 0x5B4D17
void ShipClass::SetupProperty( TGModelProperty *property ) {
	switch ( property->GetObjType() ) {
	case CT_SHIP_PROPERTY:
		SetShipProperty( ShipProperty::Cast( property ) );
		return;
	case CT_BLINKING_LIGHT_PROPERTY:
		AddBlinkingLight( property );
		break;
	}

	SubsystemProperty *subsystemProperty = SubsystemProperty::Cast( property );
	if ( subsystemProperty == NULL ) {
		return;
	}

	ShipSubsystem *subsystem = NULL;
	switch ( property->GetObjType() ) {
	case CT_POWER_PROPERTY:
		subsystem = PowerSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.powerSubsystem = PowerSubsystem::Cast( subsystem );
		}
		break;
	case CT_REPAIR_SUBSYSTEM_PROPERTY:
		subsystem = RepairSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.repairSubsystem = RepairSubsystem::Cast( subsystem );
		}
		break;
	case CT_CLOAKING_SUBSYSTEM_PROPERTY:
		subsystem = CloakingSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.cloakingSubsystem = CloakingSubsystem::Cast( subsystem );
		}
		break;
	case CT_SHIELD_PROPERTY:
		subsystem = ShieldClass::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.shields = ShieldClass::Cast( subsystem );
		}
		break;
	case CT_ENGINE_PROPERTY:
		subsystem = ShipSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		break;
	case CT_IMPULSE_ENGINE_PROPERTY:
		subsystem = ImpulseEngineSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.impulseEngineSubsystem = ImpulseEngineSubsystem::Cast( subsystem );
		}
		break;
	case CT_WARP_ENGINE_PROPERTY:
		subsystem = WarpEngineSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.warpEngineSubsystem = WarpEngineSubsystem::Cast( subsystem );
		}
		break;
	case CT_HULL_PROPERTY:
		subsystem = HullClass::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.hull = HullClass::Cast( subsystem );
		}
		break;
	case CT_SENSOR_PROPERTY:
		subsystem = SensorSubsystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.sensorSubsystem = SensorSubsystem::Cast( subsystem );
		}
		break;
	case CT_TORPEDO_SYSTEM_PROPERTY:
		subsystem = TorpedoSystem::Create();
		subsystem->SetProperty( subsystemProperty );
		if ( subsystemProperty->IsPrimary() == true ) {
			subsystems.torpedoSystem = TorpedoSystem::Cast( subsystem );
		}
		TorpedoSystemProperty::Cast( subsystemProperty )->SetAimedWeapon( true );
		WeaponSystem::Cast( subsystem )->SetFiringChains( &WeaponSystemProperty::Cast( subsystemProperty )->GetFiringChainString() );
		break;
	case CT_WEAPON_SYSTEM_PROPERTY:
		switch ( WeaponSystemProperty::Cast( subsystemProperty )->GetWeaponSystemType() ) {
		case WeaponSystemProperty::WST_PHASER:
			subsystem = PhaserSystem::Create();
			if ( subsystemProperty->IsPrimary() == true ) {
				subsystems.phaserSystem = PhaserSystem::Cast( subsystem );
			}
			break;
		case WeaponSystemProperty::WST_PULSE:
			subsystem = PulseWeaponSystem::Create();
			if ( subsystemProperty->IsPrimary() == true ) {
				subsystems.pulseWeaponSystem = PulseWeaponSystem::Cast( subsystem );
			}
			break;
		case WeaponSystemProperty::WST_TRACTOR:
			subsystem = TractorBeamSystem::Create();
			if ( subsystemProperty->IsPrimary() == true ) {
				subsystems.tractorBeamSystem = TractorBeamSystem::Cast( subsystem );
			}
			break;
		}
		WeaponSystem::Cast( subsystem )->SetFiringChains( &WeaponSystemProperty::Cast( subsystemProperty )->GetFiringChainString() );
		subsystem->SetProperty( subsystemProperty );
		break;
	case CT_PHASER_PROPERTY: {
		subsystem = PhaserBank::Create();
		subsystem->SetProperty( subsystemProperty );
		PhaserProperty *phaser = PhaserProperty::Cast( subsystemProperty );
		if ( phaser->GetArcWidthAngleMin() > phaser->GetArcWidthAngleMax() ) {
			phaser->SetArcWidthAngles( phaser->GetArcWidthAngleMax(), phaser->GetArcWidthAngleMin() );
		}
		if ( phaser->GetArcHeightAngleMin() > phaser->GetArcHeightAngleMax() ) {
			phaser->SetArcHeightAngles( phaser->GetArcHeightAngleMax(), phaser->GetArcHeightAngleMin() );
		}
		NiPoint3 forward = phaser->GetOrientationForward();
		NiPoint3 up = phaser->GetOrientationUp();
		forward.Unitize();
		up.Unitize();
		if ( forward == NiPoint3::ZERO ) {
			forward = NiPoint3::UNIT_Y;
		}
		if ( up == NiPoint3::ZERO ) {
			up = NiPoint3::UNIT_Z;
		}
		phaser->SetOrientation( forward, up );
		PhaserBank::Cast( subsystem )->CenterOnArc();
		break;
	}
	case CT_TORPEDO_TUBE_PROPERTY: {
		subsystem = TorpedoTube::Create();
		subsystem->SetProperty( subsystemProperty );
		TorpedoTubeProperty *tube = TorpedoTubeProperty::Cast( subsystemProperty );
		NiPoint3 direction = tube->GetDirection();
		NiPoint3 right = tube->GetRight();
		direction.Unitize();
		right.Unitize();
		if ( direction == NiPoint3::ZERO ) {
			direction = NiPoint3::UNIT_Y;
		}
		if ( right == NiPoint3::ZERO ) {
			right = NiPoint3::UNIT_X;
		}
		tube->SetDirection( &TGPoint3( direction ) );
		tube->SetRight( &TGPoint3( right ) );
		break;
	}
	case CT_PULSE_WEAPON_PROPERTY: {
		subsystem = PulseWeapon::Create();
		subsystem->SetProperty( subsystemProperty );
		PulseWeaponProperty *pulse = PulseWeaponProperty::Cast( subsystemProperty );
		if ( pulse->GetArcWidthAngleMin() > pulse->GetArcWidthAngleMax() ) {
			pulse->SetArcWidthAngles( pulse->GetArcWidthAngleMax(), pulse->GetArcWidthAngleMin() );
		}
		if ( pulse->GetArcHeightAngleMin() > pulse->GetArcHeightAngleMax() ) {
			pulse->SetArcHeightAngles( pulse->GetArcHeightAngleMax(), pulse->GetArcHeightAngleMin() );
		}
		NiPoint3 forward = pulse->GetOrientationForward();
		NiPoint3 up = pulse->GetOrientationUp();
		forward.Unitize();
		up.Unitize();
		if ( forward == NiPoint3::ZERO ) {
			forward = NiPoint3::UNIT_Y;
		}
		if ( up == NiPoint3::ZERO ) {
			up = NiPoint3::UNIT_Z;
		}
		pulse->SetOrientation( forward, up );
		break;
	}
	case CT_TRACTOR_BEAM_PROPERTY: {
		subsystem = TractorBeamProjector::Create();
		subsystem->SetProperty( subsystemProperty );
		TractorBeamProperty *tractor = TractorBeamProperty::Cast( subsystemProperty );
		if ( tractor->GetArcWidthAngleMin() > tractor->GetArcWidthAngleMax() ) {
			tractor->SetArcWidthAngles( tractor->GetArcWidthAngleMax(), tractor->GetArcWidthAngleMin() );
		}
		if ( tractor->GetArcHeightAngleMin() > tractor->GetArcHeightAngleMax() ) {
			tractor->SetArcHeightAngles( tractor->GetArcHeightAngleMax(), tractor->GetArcHeightAngleMin() );
		}
		NiPoint3 forward = tractor->GetOrientationForward();
		NiPoint3 up = tractor->GetOrientationUp();
		forward.Unitize();
		up.Unitize();
		if ( forward == NiPoint3::ZERO ) {
			forward = NiPoint3::UNIT_Y;
		}
		if ( up == NiPoint3::ZERO ) {
			up = NiPoint3::UNIT_Z;
		}
		tractor->SetOrientation( forward, up );
		break;
	}
	default:
		return;
	}

	if ( subsystem != NULL ) {
		AddSubsystem( subsystem );
		subsystem->SetParentShip( this );
	}
}
/*
================
ShipClass::LinkSubsystem

Attaches a subsystem to the ship's systems once they are all loaded: a
powered subsystem draws on the power plant, a weapon becomes a child of
its weapon system and an engine a child of the impulse or warp engines;
both then leave the ship's own list.
================
*/
// FUNCTION: STBC 0x005b5030
void ShipClass::LinkSubsystem( ShipSubsystem *subsystem ) {
	subsystem->UpdateDamagePoint();
	if ( subsystem->IsTypeOf( CT_POWERED_SUBSYSTEM ) ) {
		PoweredSubsystem *powered = PoweredSubsystem::Cast( subsystem );
		if ( GetPowerSubsystem() == NULL ) {
			return;
		}
		powered->SetPowerSource( GetPowerSubsystem() );
	}
	if ( subsystem->IsTypeOf( CT_WEAPON ) ) {
		WeaponSystem *system;
		switch ( subsystem->GetObjType() ) {
		case CT_PHASER_BANK:
			system = GetPhaserSystem();
			break;
		case CT_PULSE_WEAPON:
			system = GetPulseWeaponSystem();
			break;
		case CT_TRACTOR_BEAM_PROJECTOR:
			system = GetTractorBeamSystem();
			break;
		case CT_TORPEDO_TUBE:
			system = GetTorpedoSystem();
			break;
		default:
			return;
		}
		if ( system == NULL ) {
			return;
		}
		system->AddChildSubsystem( subsystem );
		subsystems.list.Remove( subsystem );
	}
	if ( subsystem->GetProperty()->IsTypeOf( CT_ENGINE_PROPERTY ) ) {
		EngineProperty *property = EngineProperty::Cast( subsystem->GetProperty() );
		ShipSubsystem *engines;
		switch ( property->GetEngineType() ) {
		case EngineProperty::EP_IMPULSE:
			engines = GetImpulseEngineSubsystem();
			break;
		case EngineProperty::EP_WARP:
			engines = GetWarpEngineSubsystem();
			break;
		default:
			return;
		}
		if ( engines == NULL ) {
			return;
		}
		engines->AddChildSubsystem( subsystem );
		subsystems.list.Remove( subsystem );
	}
}

/*
================
ShipClass::SetShipProperty
================
*/
// FUNCTION: STBC 0x005b5240
void ShipClass::SetShipProperty( ShipProperty *property ) {
	shipProperty = property;
	SetAffiliation( property->GetAffiliation() );
	SetMass( property->GetMass() );
	SetRotationalInertia( property->GetRotationalInertia() );
	SetStatic( property->IsStationary() );
}

/*
================
ShipClass::AddBlinkingLight

A blinking light property's light, attached under the ship's node.
================
*/
// FUNCTION: STBC 0x005b5280
void ShipClass::AddBlinkingLight( TGModelProperty *property ) {
	BlinkingLightProperty *light = BlinkingLightProperty::Cast( property );
	if ( light != NULL ) {
		NiColor color( light->GetColor().r, light->GetColor().g, light->GetColor().b );
		if ( node != NULL ) {
			node->AttachChild( CreateBlinkingLight( light->GetPosition(), color, light->GetRadius(), light->GetPeriod(), light->GetDuration(), light->GetTextureName() ), false );
		}
	}
}
