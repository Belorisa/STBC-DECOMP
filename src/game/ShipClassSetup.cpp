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

#include <iostream>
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
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005b3c20 _$E32
// FUNCTION: STBC 0x005b3c30 _$E29
// FUNCTION: STBC 0x005b3c40 _$E31
// FUNCTION: STBC 0x005b3c50 _$E30
// FUNCTION: STBC 0x005b3c60 _$E38
// FUNCTION: STBC 0x005b3c70 _$E35
// FUNCTION: STBC 0x005b3c80 _$E37
// FUNCTION: STBC 0x005b3c90 _$E36

// A static of an included header: its initialiser with a guard byte, and the exit-time registration.
// FUNCTION: STBC 0x005b5ab0 _$E502
// FUNCTION: STBC 0x005b5ad0 _$E501

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005b3ca0 _$E73
// FUNCTION: STBC 0x005b3cb0 _$E72
// FUNCTION: STBC 0x005b3cc0 _$E232
// FUNCTION: STBC 0x005b3cd0 _$E231
// FUNCTION: STBC 0x005b3ce0 _$E77
// FUNCTION: STBC 0x005b3cf0 _$E76
// FUNCTION: STBC 0x005b3d00 _$E81
// FUNCTION: STBC 0x005b3d10 _$E80
// FUNCTION: STBC 0x005b3d20 _$E85
// FUNCTION: STBC 0x005b3d30 _$E84
// FUNCTION: STBC 0x005b3d40 _$E89
// FUNCTION: STBC 0x005b3d50 _$E88
// FUNCTION: STBC 0x005b3d60 _$E104
// FUNCTION: STBC 0x005b3d70 _$E103
// FUNCTION: STBC 0x005b3d80 _$E239
// FUNCTION: STBC 0x005b3d90 _$E238
// FUNCTION: STBC 0x005b3da0 _$E252
// FUNCTION: STBC 0x005b3db0 _$E251
// FUNCTION: STBC 0x005b3dc0 _$E109
// FUNCTION: STBC 0x005b3dd0 _$E108
// FUNCTION: STBC 0x005b3de0 _$E334
// FUNCTION: STBC 0x005b3df0 _$E333
// FUNCTION: STBC 0x005b3e00 _$E113
// FUNCTION: STBC 0x005b3e10 _$E112
// FUNCTION: STBC 0x005b4ff0 _$E338
// FUNCTION: STBC 0x005b5000 _$E337
// FUNCTION: STBC 0x005b5010 _$E345
// FUNCTION: STBC 0x005b5020 _$E344
// FUNCTION: STBC 0x005b53b0 _$E355
// FUNCTION: STBC 0x005b53c0 _$E354
// FUNCTION: STBC 0x005b53d0 _$E359
// FUNCTION: STBC 0x005b53e0 _$E358
// FUNCTION: STBC 0x005b53f0 _$E257
// FUNCTION: STBC 0x005b5400 _$E256
// FUNCTION: STBC 0x005b5410 _$E137
// FUNCTION: STBC 0x005b5420 _$E136
// FUNCTION: STBC 0x005b5430 _$E141
// FUNCTION: STBC 0x005b5440 _$E140
// FUNCTION: STBC 0x005b5450 _$E145
// FUNCTION: STBC 0x005b5460 _$E144
// FUNCTION: STBC 0x005b5470 _$E152
// FUNCTION: STBC 0x005b5480 _$E151
// FUNCTION: STBC 0x005b5490 _$E156
// FUNCTION: STBC 0x005b54a0 _$E155
// FUNCTION: STBC 0x005b54b0 _$E162
// FUNCTION: STBC 0x005b54c0 _$E161
// FUNCTION: STBC 0x005b54d0 _$E178
// FUNCTION: STBC 0x005b54e0 _$E177
// FUNCTION: STBC 0x005b54f0 _$E182
// FUNCTION: STBC 0x005b5500 _$E181
// FUNCTION: STBC 0x005b5510 _$E363
// FUNCTION: STBC 0x005b5520 _$E362
// FUNCTION: STBC 0x005b5530 _$E367
// FUNCTION: STBC 0x005b5540 _$E366
// FUNCTION: STBC 0x005b5550 _$E371
// FUNCTION: STBC 0x005b5560 _$E370
// FUNCTION: STBC 0x005b5570 _$E375
// FUNCTION: STBC 0x005b5580 _$E374
// FUNCTION: STBC 0x005b5590 _$E193
// FUNCTION: STBC 0x005b55a0 _$E192
// FUNCTION: STBC 0x005b55b0 _$E379
// FUNCTION: STBC 0x005b55c0 _$E378
// FUNCTION: STBC 0x005b55d0 _$E383
// FUNCTION: STBC 0x005b55e0 _$E382
// FUNCTION: STBC 0x005b55f0 _$E387
// FUNCTION: STBC 0x005b5600 _$E386
// FUNCTION: STBC 0x005b5610 _$E262
// FUNCTION: STBC 0x005b5620 _$E261
// FUNCTION: STBC 0x005b5630 _$E391
// FUNCTION: STBC 0x005b5640 _$E390
// FUNCTION: STBC 0x005b5650 _$E267
// FUNCTION: STBC 0x005b5660 _$E266
// FUNCTION: STBC 0x005b5670 _$E395
// FUNCTION: STBC 0x005b5680 _$E394
// FUNCTION: STBC 0x005b5690 _$E399
// FUNCTION: STBC 0x005b56a0 _$E398
// FUNCTION: STBC 0x005b56b0 _$E403
// FUNCTION: STBC 0x005b56c0 _$E402
// FUNCTION: STBC 0x005b56d0 _$E407
// FUNCTION: STBC 0x005b56e0 _$E406
// FUNCTION: STBC 0x005b56f0 _$E272
// FUNCTION: STBC 0x005b5700 _$E271
// FUNCTION: STBC 0x005b5710 _$E411
// FUNCTION: STBC 0x005b5720 _$E410
// FUNCTION: STBC 0x005b5730 _$E415
// FUNCTION: STBC 0x005b5740 _$E414
// FUNCTION: STBC 0x005b5750 _$E419
// FUNCTION: STBC 0x005b5760 _$E418
// FUNCTION: STBC 0x005b5770 _$E278
// FUNCTION: STBC 0x005b5780 _$E277
// FUNCTION: STBC 0x005b5790 _$E283
// FUNCTION: STBC 0x005b57a0 _$E282
// FUNCTION: STBC 0x005b57b0 _$E293
// FUNCTION: STBC 0x005b57c0 _$E292
// FUNCTION: STBC 0x005b57d0 _$E423
// FUNCTION: STBC 0x005b57e0 _$E422
// FUNCTION: STBC 0x005b57f0 _$E298
// FUNCTION: STBC 0x005b5800 _$E297
// FUNCTION: STBC 0x005b5810 _$E427
// FUNCTION: STBC 0x005b5820 _$E426
// FUNCTION: STBC 0x005b5830 _$E431
// FUNCTION: STBC 0x005b5840 _$E430
// FUNCTION: STBC 0x005b5850 _$E303
// FUNCTION: STBC 0x005b5860 _$E302
// FUNCTION: STBC 0x005b5870 _$E435
// FUNCTION: STBC 0x005b5880 _$E434
// FUNCTION: STBC 0x005b5890 _$E288
// FUNCTION: STBC 0x005b58a0 _$E287
// FUNCTION: STBC 0x005b58b0 _$E439
// FUNCTION: STBC 0x005b58c0 _$E438
// FUNCTION: STBC 0x005b58d0 _$E443
// FUNCTION: STBC 0x005b58e0 _$E442
// FUNCTION: STBC 0x005b58f0 _$E308
// FUNCTION: STBC 0x005b5900 _$E307
// FUNCTION: STBC 0x005b5910 _$E313
// FUNCTION: STBC 0x005b5920 _$E312
// FUNCTION: STBC 0x005b5930 _$E447
// FUNCTION: STBC 0x005b5940 _$E446
// FUNCTION: STBC 0x005b5950 _$E451
// FUNCTION: STBC 0x005b5960 _$E450
// FUNCTION: STBC 0x005b5970 _$E455
// FUNCTION: STBC 0x005b5980 _$E454
// FUNCTION: STBC 0x005b5990 _$E459
// FUNCTION: STBC 0x005b59a0 _$E458
// FUNCTION: STBC 0x005b59b0 _$E463
// FUNCTION: STBC 0x005b59c0 _$E462
// FUNCTION: STBC 0x005b59d0 _$E467
// FUNCTION: STBC 0x005b59e0 _$E466
// FUNCTION: STBC 0x005b59f0 _$E471
// FUNCTION: STBC 0x005b5a00 _$E470
// FUNCTION: STBC 0x005b5a10 _$E475
// FUNCTION: STBC 0x005b5a20 _$E474
// FUNCTION: STBC 0x005b5a30 _$E318
// FUNCTION: STBC 0x005b5a40 _$E317
// FUNCTION: STBC 0x005b5a50 _$E479
// FUNCTION: STBC 0x005b5a60 _$E478
// FUNCTION: STBC 0x005b5a70 _$E323
// FUNCTION: STBC 0x005b5a80 _$E322
// FUNCTION: STBC 0x005b5a90 _$E328
// FUNCTION: STBC 0x005b5aa0 _$E327
// FUNCTION: STBC 0x005b5ae0 _$E483
// FUNCTION: STBC 0x005b5af0 _$E482
// FUNCTION: STBC 0x005b5b00 _$E488
// FUNCTION: STBC 0x005b5b10 _$E487
// FUNCTION: STBC 0x005b5b20 _$E492
// FUNCTION: STBC 0x005b5b30 _$E491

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
// PARKED: inline budget: the body and frame are retail's; retail calls TGPoolManager::AllocateObject (0x40F030) out of line for every Create but the tube's and the projector's and Length out of line in the pulse case, where this build expands the five weapon-system allocations ([18]-[30], shares 42-45) and the pulse case's (52) and Lengths (70, 67): an own cost about 350 lower moves the tube's and the pulse's allocations together, so retail also spent more between them (c2trace --whatif)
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
// DRAFT: complete; schedule: retail loads the radius, period and duration through the FPU (fld/fstp) after GetPosition, this build copies them as integers before it and spills one (frame 0x50 against 0x4C)
void ShipClass::AddBlinkingLight( TGModelProperty *property ) {
	BlinkingLightProperty *light = BlinkingLightProperty::Cast( property );
	if ( light != NULL ) {
		NiColor color( light->GetColor().r, light->GetColor().g, light->GetColor().b );
		if ( node != NULL ) {
			node->AttachChild( CreateBlinkingLight( light->GetPosition(), color, light->GetRadius(), light->GetPeriod(), light->GetDuration(), light->GetTextureName() ), false );
		}
	}
}
