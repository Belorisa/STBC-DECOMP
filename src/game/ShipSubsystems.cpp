/*
===============================================================================

	ShipSubsystems.cpp

	A ship's subsystem lists and main subsystems (ShipSubsystems.h): their
	lifetime, streaming and the checksum of their figures. Retail keeps
	them as a unit of their own (0x5B5B60-0x5B7B20, bounded by its
	<iostream> quad and locale-id pair, its statics in .bss
	0x98EA34-0x98EB58).

===============================================================================
*/

#include <iostream>
#include "ShipSubsystems.h"
#include "NiMain.h"
#include "CloakingSubsystem.h"
#include "HullClass.h"
#include "ImpulseEngineProperty.h"
#include "ImpulseEngineSubsystem.h"
#include "PhaserBank.h"
#include "PhaserSystem.h"
#include "PowerProperty.h"
#include "PowerSubsystem.h"
#include "PulseWeapon.h"
#include "PulseWeaponSystem.h"
#include "RepairSubsystem.h"
#include "RepairSubsystemProperty.h"
#include "SensorSubsystem.h"
#include "ShieldClass.h"
#include "TGStream.h"
#include "TorpedoSystem.h"
#include "TorpedoSystemProperty.h"
#include "TorpedoTube.h"
#include "TractorBeamProjector.h"
#include "TractorBeamSystem.h"
#include "WarpEngineSubsystem.h"
#include "Weapon.h"
#include "WeaponSystem.h"
#include "WeaponSystemProperty.h"
#include "EnergyWeapon.h"
#include "PhaserProperty.h"
#include "PulseWeaponProperty.h"
#include "TorpedoTubeProperty.h"
#include "TractorBeamProperty.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005b5b60 _$E32
// FUNCTION: STBC 0x005b5b70 _$E29
// FUNCTION: STBC 0x005b5b80 _$E31
// FUNCTION: STBC 0x005b5b90 _$E30
// FUNCTION: STBC 0x005b5ba0 _$E38
// FUNCTION: STBC 0x005b5bb0 _$E35
// FUNCTION: STBC 0x005b5bc0 _$E37
// FUNCTION: STBC 0x005b5bd0 _$E36

// A static of an included header: its initialiser with a guard byte, and the exit-time registration.
// FUNCTION: STBC 0x005b7a90 _$E499
// FUNCTION: STBC 0x005b7ab0 _$E498

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005b5be0 _$E68
// FUNCTION: STBC 0x005b5bf0 _$E67
// FUNCTION: STBC 0x005b5c00 _$E72
// FUNCTION: STBC 0x005b5c10 _$E71
// FUNCTION: STBC 0x005b5c20 _$E76
// FUNCTION: STBC 0x005b5c30 _$E75
// FUNCTION: STBC 0x005b5c40 _$E80
// FUNCTION: STBC 0x005b5c50 _$E79
// FUNCTION: STBC 0x005b5c60 _$E84
// FUNCTION: STBC 0x005b5c70 _$E83
// FUNCTION: STBC 0x005b5c80 _$E88
// FUNCTION: STBC 0x005b5c90 _$E87
// FUNCTION: STBC 0x005b5ca0 _$E110
// FUNCTION: STBC 0x005b5cb0 _$E109
// FUNCTION: STBC 0x005b5cc0 _$E117
// FUNCTION: STBC 0x005b5cd0 _$E116
// FUNCTION: STBC 0x005b5ce0 _$E130
// FUNCTION: STBC 0x005b5cf0 _$E129
// FUNCTION: STBC 0x005b5d60 _$E135
// FUNCTION: STBC 0x005b5d70 _$E134
// FUNCTION: STBC 0x005b6bd0 _$E142
// FUNCTION: STBC 0x005b6be0 _$E141
// FUNCTION: STBC 0x005b6bf0 _$E146
// FUNCTION: STBC 0x005b6c00 _$E145
// FUNCTION: STBC 0x005b7140 _$E150
// FUNCTION: STBC 0x005b7150 _$E149
// FUNCTION: STBC 0x005b7370 _$E157
// FUNCTION: STBC 0x005b7380 _$E156
// FUNCTION: STBC 0x005b7390 _$E167
// FUNCTION: STBC 0x005b73a0 _$E166
// FUNCTION: STBC 0x005b73b0 _$E171
// FUNCTION: STBC 0x005b73c0 _$E170
// FUNCTION: STBC 0x005b73d0 _$E176
// FUNCTION: STBC 0x005b73e0 _$E175
// FUNCTION: STBC 0x005b73f0 _$E188
// FUNCTION: STBC 0x005b7400 _$E187
// FUNCTION: STBC 0x005b7410 _$E192
// FUNCTION: STBC 0x005b7420 _$E191
// FUNCTION: STBC 0x005b7430 _$E196
// FUNCTION: STBC 0x005b7440 _$E195
// FUNCTION: STBC 0x005b7450 _$E203
// FUNCTION: STBC 0x005b7460 _$E202
// FUNCTION: STBC 0x005b7470 _$E207
// FUNCTION: STBC 0x005b7480 _$E206
// FUNCTION: STBC 0x005b7490 _$E213
// FUNCTION: STBC 0x005b74a0 _$E212
// FUNCTION: STBC 0x005b74b0 _$E217
// FUNCTION: STBC 0x005b74c0 _$E216
// FUNCTION: STBC 0x005b74d0 _$E221
// FUNCTION: STBC 0x005b74e0 _$E220
// FUNCTION: STBC 0x005b74f0 _$E225
// FUNCTION: STBC 0x005b7500 _$E224
// FUNCTION: STBC 0x005b7510 _$E229
// FUNCTION: STBC 0x005b7520 _$E228
// FUNCTION: STBC 0x005b7530 _$E233
// FUNCTION: STBC 0x005b7540 _$E232
// FUNCTION: STBC 0x005b7550 _$E237
// FUNCTION: STBC 0x005b7560 _$E236
// FUNCTION: STBC 0x005b7570 _$E241
// FUNCTION: STBC 0x005b7580 _$E240
// FUNCTION: STBC 0x005b7590 _$E245
// FUNCTION: STBC 0x005b75a0 _$E244
// FUNCTION: STBC 0x005b75b0 _$E249
// FUNCTION: STBC 0x005b75c0 _$E248
// FUNCTION: STBC 0x005b75d0 _$E253
// FUNCTION: STBC 0x005b75e0 _$E252
// FUNCTION: STBC 0x005b75f0 _$E258
// FUNCTION: STBC 0x005b7600 _$E257
// FUNCTION: STBC 0x005b7610 _$E262
// FUNCTION: STBC 0x005b7620 _$E261
// FUNCTION: STBC 0x005b7630 _$E267
// FUNCTION: STBC 0x005b7640 _$E266
// FUNCTION: STBC 0x005b7650 _$E271
// FUNCTION: STBC 0x005b7660 _$E270
// FUNCTION: STBC 0x005b7670 _$E275
// FUNCTION: STBC 0x005b7680 _$E274
// FUNCTION: STBC 0x005b7690 _$E279
// FUNCTION: STBC 0x005b76a0 _$E278
// FUNCTION: STBC 0x005b76b0 _$E283
// FUNCTION: STBC 0x005b76c0 _$E282
// FUNCTION: STBC 0x005b76d0 _$E288
// FUNCTION: STBC 0x005b76e0 _$E287
// FUNCTION: STBC 0x005b76f0 _$E292
// FUNCTION: STBC 0x005b7700 _$E291
// FUNCTION: STBC 0x005b7710 _$E296
// FUNCTION: STBC 0x005b7720 _$E295
// FUNCTION: STBC 0x005b7730 _$E300
// FUNCTION: STBC 0x005b7740 _$E299
// FUNCTION: STBC 0x005b7750 _$E306
// FUNCTION: STBC 0x005b7760 _$E305
// FUNCTION: STBC 0x005b7770 _$E311
// FUNCTION: STBC 0x005b7780 _$E310
// FUNCTION: STBC 0x005b7790 _$E316
// FUNCTION: STBC 0x005b77a0 _$E315
// FUNCTION: STBC 0x005b77b0 _$E320
// FUNCTION: STBC 0x005b77c0 _$E319
// FUNCTION: STBC 0x005b77d0 _$E325
// FUNCTION: STBC 0x005b77e0 _$E324
// FUNCTION: STBC 0x005b77f0 _$E329
// FUNCTION: STBC 0x005b7800 _$E328
// FUNCTION: STBC 0x005b7810 _$E333
// FUNCTION: STBC 0x005b7820 _$E332
// FUNCTION: STBC 0x005b7830 _$E338
// FUNCTION: STBC 0x005b7840 _$E337
// FUNCTION: STBC 0x005b7850 _$E342
// FUNCTION: STBC 0x005b7860 _$E341
// FUNCTION: STBC 0x005b7870 _$E347
// FUNCTION: STBC 0x005b7880 _$E346
// FUNCTION: STBC 0x005b7890 _$E351
// FUNCTION: STBC 0x005b78a0 _$E350
// FUNCTION: STBC 0x005b78b0 _$E355
// FUNCTION: STBC 0x005b78c0 _$E354
// FUNCTION: STBC 0x005b78d0 _$E360
// FUNCTION: STBC 0x005b78e0 _$E359
// FUNCTION: STBC 0x005b78f0 _$E365
// FUNCTION: STBC 0x005b7900 _$E364
// FUNCTION: STBC 0x005b7910 _$E369
// FUNCTION: STBC 0x005b7920 _$E368
// FUNCTION: STBC 0x005b7930 _$E373
// FUNCTION: STBC 0x005b7940 _$E372
// FUNCTION: STBC 0x005b7950 _$E377
// FUNCTION: STBC 0x005b7960 _$E376
// FUNCTION: STBC 0x005b7970 _$E381
// FUNCTION: STBC 0x005b7980 _$E380
// FUNCTION: STBC 0x005b7990 _$E385
// FUNCTION: STBC 0x005b79a0 _$E384
// FUNCTION: STBC 0x005b79b0 _$E389
// FUNCTION: STBC 0x005b79c0 _$E388
// FUNCTION: STBC 0x005b79d0 _$E393
// FUNCTION: STBC 0x005b79e0 _$E392
// FUNCTION: STBC 0x005b79f0 _$E397
// FUNCTION: STBC 0x005b7a00 _$E396
// FUNCTION: STBC 0x005b7a10 _$E402
// FUNCTION: STBC 0x005b7a20 _$E401
// FUNCTION: STBC 0x005b7a30 _$E406
// FUNCTION: STBC 0x005b7a40 _$E405
// FUNCTION: STBC 0x005b7a50 _$E411
// FUNCTION: STBC 0x005b7a60 _$E410
// FUNCTION: STBC 0x005b7a70 _$E416
// FUNCTION: STBC 0x005b7a80 _$E415
// FUNCTION: STBC 0x005b7ac0 _$E482
// FUNCTION: STBC 0x005b7ad0 _$E481
// FUNCTION: STBC 0x005b7ae0 _$E487
// FUNCTION: STBC 0x005b7af0 _$E486
// FUNCTION: STBC 0x005b7b00 _$E491
// FUNCTION: STBC 0x005b7b10 _$E490

/*
================
ShipSubsystems::ShipSubsystems
================
*/
// FUNCTION: STBC 0x005b5d00
ShipSubsystems::ShipSubsystems( void ) : list( 2 ), updateList( 2 ) {
	powerSubsystem = NULL;
	hull = NULL;
	shields = NULL;
	torpedoSystem = NULL;
	phaserSystem = NULL;
	pulseWeaponSystem = NULL;
	sensorSubsystem = NULL;
	impulseEngineSubsystem = NULL;
	warpEngineSubsystem = NULL;
	tractorBeamSystem = NULL;
	repairSubsystem = NULL;
	cloakingSubsystem = NULL;
}

/*
================
ShipSubsystems::~ShipSubsystems

Deletes every subsystem the ship has and empties both lists.
================
*/
// FUNCTION: STBC 0x005b5d80
ShipSubsystems::~ShipSubsystems( void ) {
	NiTListIterator pos = list.GetHeadPos();
	while ( pos ) {
		ShipSubsystem *subsystem = list.GetNext( pos );
		if ( subsystem != NULL ) {
			delete subsystem;
		}
	}
	list.RemoveAll();
	updateList.RemoveAll();
}

// The tag written before each subsystem in the stream; the reader skips it
// (name invented).
#define SUBSYSTEM_STREAM_TAG		0xEA

/*
================
ShipSubsystems::GetChecksum
================
*/
// FUNCTION: STBC 0x005b5eb0
int ShipSubsystems::GetChecksum( void ) {
	int checksum = 0;
	// MATCH-PENDING: R17, the class's getters are invented (ShipSubsystems.h): only the scratch registers show them
	if ( GetHull() != NULL ) {
		AddToChecksum( GetSubsystemChecksum( GetHull() ), &checksum );
	}
	if ( GetShields() != NULL ) {
		ShieldProperty *shieldProperty = GetShields()->GetProperty();
		AddToChecksum( GetSubsystemChecksum( GetShields() ), &checksum );
		for ( int i = 0; i < ShieldClass::NUM_SHIELDS; i++ ) {
			AddToChecksum( shieldProperty->GetMaxShields( i ), &checksum );
			AddToChecksum( shieldProperty->GetShieldChargePerSecond( i ), &checksum );
		}
	}
	if ( GetPowerSubsystem() != NULL ) {
		PowerProperty *powerProperty = GetPowerSubsystem()->GetProperty();
		AddToChecksum( GetSubsystemChecksum( GetPowerSubsystem() ), &checksum );
		AddToChecksum( powerProperty->GetBackupBatteryLimit(), &checksum );
		AddToChecksum( powerProperty->GetMainBatteryLimit(), &checksum );
		AddToChecksum( powerProperty->GetBackupConduitCapacity(), &checksum );
		AddToChecksum( powerProperty->GetMainConduitCapacity(), &checksum );
		AddToChecksum( powerProperty->GetPowerOutput(), &checksum );
	}
	if ( GetSensorSubsystem() != NULL ) {
		SensorProperty *sensorProperty = GetSensorSubsystem()->GetProperty();
		AddToChecksum( GetSubsystemChecksum( GetSensorSubsystem() ), &checksum );
		AddToChecksum( sensorProperty->GetBaseSensorRange(), &checksum );
	}
	if ( GetImpulseEngineSubsystem() != NULL ) {
		ImpulseEngineProperty *impulseProperty = GetImpulseEngineSubsystem()->GetProperty();
		AddToChecksum( GetSubsystemChecksum( GetImpulseEngineSubsystem() ), &checksum );
		AddToChecksum( impulseProperty->GetMaxAccel(), &checksum );
		AddToChecksum( impulseProperty->GetMaxAngularAccel(), &checksum );
		AddToChecksum( impulseProperty->GetMaxAngularVelocity(), &checksum );
		AddToChecksum( impulseProperty->GetMaxSpeed(), &checksum );
	}
	if ( GetWarpEngineSubsystem() != NULL ) {
		AddToChecksum( GetSubsystemChecksum( GetWarpEngineSubsystem() ), &checksum );
	}
	if ( GetRepairSubsystem() != NULL ) {
		RepairSubsystemProperty *repairProperty = GetRepairSubsystem()->GetProperty();
		AddToChecksum( GetSubsystemChecksum( GetRepairSubsystem() ), &checksum );
		AddToChecksum( repairProperty->GetMaxRepairPoints(), &checksum );
	}
	if ( GetCloakingSubsystem() != NULL ) {
		// BUG: redundant: the cloak's property is fetched and never used
		cloakingSubsystem->GetProperty();
		AddToChecksum( GetSubsystemChecksum( GetCloakingSubsystem() ), &checksum );
	}
	if ( GetTorpedoSystem() != NULL ) {
		AddToChecksum( GetWeaponSystemChecksum( GetTorpedoSystem() ), &checksum );
	}
	if ( GetPhaserSystem() != NULL ) {
		AddToChecksum( GetWeaponSystemChecksum( GetPhaserSystem() ), &checksum );
	}
	if ( GetPulseWeaponSystem() != NULL ) {
		AddToChecksum( GetWeaponSystemChecksum( GetPulseWeaponSystem() ), &checksum );
	}
	if ( GetTractorBeamSystem() != NULL ) {
		AddToChecksum( GetWeaponSystemChecksum( GetTractorBeamSystem() ), &checksum );
	}
	return checksum;
}

/*
================
ShipSubsystems::GetSubsystemChecksum
================
*/
// FUNCTION: STBC 0x005b6170
float ShipSubsystems::GetSubsystemChecksum( ShipSubsystem *subsystem ) {
	// MATCH-PENDING: R17, the checksum is an int returned through `*(float *)&checksum`: the int's `= 0` is the store that gives retail's zero register its spill cost (docs/c2-backend.md); the checksum helper and the sibling 0x5B5EB0 treat it as an int, but nothing shows the float return was spelt through it (user's ruling, 2026-11-25)
	int checksum = 0;
	SubsystemProperty *property = subsystem->GetProperty();
	NiPoint3 position = property->GetPosition();
	AddToChecksum( property->GetMaxCondition(), &checksum );
	AddToChecksum( property->GetDisabledPercentage(), &checksum );
	AddToChecksum( position.x, &checksum );
	AddToChecksum( position.y, &checksum );
	AddToChecksum( position.z, &checksum );
	AddToChecksum( property->GetRadius(), &checksum );
	AddToChecksum( property->GetRepairComplexity(), &checksum );
	if ( subsystem->GetNumChildSubsystems() > 0 ) {
		for ( int i = 0; i < subsystem->GetNumChildSubsystems(); i++ ) {
			AddToChecksum( GetSubsystemChecksum( subsystem->GetChildSubsystem( i ) ), &checksum );
		}
	}
	AddToChecksum( subsystem->IsCritical() == true ? 64.001f : 76.6f, &checksum );
	AddToChecksum( subsystem->IsInvincible() == true ? 98.6f : 100.0f, &checksum );
	AddToChecksum( subsystem->IsTargetable() == true ? 14.3f : 456.1f, &checksum );
	AddToChecksum( property->IsPrimary() == true ? 27.3f : 16.1f, &checksum );
	PoweredSubsystem *powered = PoweredSubsystem::Cast( subsystem );
	if ( powered != NULL ) {
		PoweredSubsystemProperty *poweredProperty = powered->GetProperty();
		AddToChecksum( poweredProperty->GetNormalPowerPerSecond(), &checksum );
	}
	return *(float *)&checksum;
}

/*
================
ShipSubsystems::GetWeaponSystemChecksum
================
*/
// FUNCTION: STBC 0x005b6330
float ShipSubsystems::GetWeaponSystemChecksum( WeaponSystem *system ) {
	float checksum = 0.0f;
	WeaponSystemProperty *property = system->GetProperty();
	AddToChecksum( GetSubsystemChecksum( system ), &checksum );
	AddToChecksum( property->IsSingleFire() ? 0.4f : 99.1f, &checksum );
	AddToChecksum( property->IsAimedWeapon() ? 32.6f : 487.1f, &checksum );
	for ( int i = 0; i < system->GetNumChildSubsystems(); i++ ) {
		Weapon *weapon = Weapon::Cast( system->GetChildSubsystem( i ) );
		AddToChecksum( GetWeaponChecksum( weapon ), &checksum );
	}

	TorpedoSystem *torpedoes = TorpedoSystem::Cast( system );
	if ( torpedoes != NULL ) {
		TorpedoSystemProperty *torpedoProperty = torpedoes->GetProperty();
		for ( int type = 0; type < torpedoProperty->GetNumAmmoTypes(); type++ ) {
			AddToChecksum( (float)torpedoProperty->GetMaxTorpedoes( type ), &checksum );

			char *script = torpedoProperty->GetTorpedoScript( type );
			int length = strlen( script );
			for ( int j = 0; j < length; j++ ) {
				int product = script[j] * script[length - 1 - j];
				AddToChecksum( (float)product, &checksum );
			}

			TorpedoAmmoType *ammo = torpedoProperty->GetAmmoType( type );
			char *name = ammo->GetAmmoName();
			length = strlen( name );
			for ( int k = 0; k < length; k++ ) {
				int product = name[k] * name[length - 1 - k];
				AddToChecksum( (float)product, &checksum );
			}

			AddToChecksum( ammo->GetLaunchSpeed() * ammo->GetMaxTorpedoes(), &checksum );
		}
	}
	return checksum;
}

/*
================
ShipSubsystems::GetWeaponChecksum

The checksum of a weapon's figures: those of every subsystem, an energy
weapon's charge and damage figures, and the orientation, size, arcs and
timing of its kind's property.
================
*/
// FUNCTION: STBC 0x005b6560
float ShipSubsystems::GetWeaponChecksum( Weapon *weapon ) {
	// MATCH-PENDING: R17, the checksum is an int returned through `*(float *)&checksum`: the int's `= 0` is the store that gives retail's zero register its spill cost (docs/c2-backend.md); the checksum helper and the sibling 0x5B5EB0 treat it as an int, but nothing shows the float return was spelt through it (user's ruling, 2026-11-25)
	int checksum = 0;
	AddToChecksum( GetSubsystemChecksum( weapon ), &checksum );

	EnergyWeapon *energyWeapon = EnergyWeapon::Cast( weapon );
	if ( energyWeapon != NULL ) {
		AddToChecksum( energyWeapon->GetDamageRadiusFactor(), &checksum );
		AddToChecksum( energyWeapon->GetMaxCharge(), &checksum );
		AddToChecksum( energyWeapon->GetMaxDamage(), &checksum );
		AddToChecksum( energyWeapon->GetMaxDamageDistance(), &checksum );
		AddToChecksum( energyWeapon->GetMinFiringCharge(), &checksum );
		AddToChecksum( energyWeapon->GetNormalDischargeRate(), &checksum );
		AddToChecksum( energyWeapon->GetRechargeRate(), &checksum );
	}

	PhaserBank *phaser = PhaserBank::Cast( weapon );
	if ( phaser != NULL ) {
		PhaserProperty *property = phaser->GetProperty();
		NiPoint3 forward = property->GetOrientationForward();
		NiPoint3 up = property->GetOrientationUp();
		AddToChecksum( forward.x, &checksum );
		AddToChecksum( forward.y, &checksum );
		AddToChecksum( forward.z, &checksum );
		AddToChecksum( up.x, &checksum );
		AddToChecksum( up.y, &checksum );
		AddToChecksum( up.z, &checksum );
		AddToChecksum( property->GetWidth(), &checksum );
		AddToChecksum( property->GetLength(), &checksum );
		AddToChecksum( property->GetArcHeightAngleMax(), &checksum );
		AddToChecksum( property->GetArcHeightAngleMin(), &checksum );
		AddToChecksum( property->GetArcWidthAngleMax(), &checksum );
		AddToChecksum( property->GetArcWidthAngleMin(), &checksum );
	}

	TorpedoTube *tube = TorpedoTube::Cast( weapon );
	if ( tube != NULL ) {
		TorpedoTubeProperty *property = tube->GetProperty();
		NiPoint3 direction = property->GetDirection();
		NiPoint3 right = property->GetRight();
		AddToChecksum( direction.x, &checksum );
		AddToChecksum( direction.y, &checksum );
		AddToChecksum( direction.z, &checksum );
		AddToChecksum( right.x, &checksum );
		AddToChecksum( right.y, &checksum );
		AddToChecksum( right.z, &checksum );
		AddToChecksum( property->GetImmediateDelay(), &checksum );
		AddToChecksum( property->GetReloadDelay(), &checksum );
		AddToChecksum( (float)property->GetMaxReady(), &checksum );
	}

	PulseWeapon *pulse = PulseWeapon::Cast( weapon );
	if ( pulse != NULL ) {
		PulseWeaponProperty *property = pulse->GetProperty();
		NiPoint3 forward = property->GetOrientationForward();
		NiPoint3 up = property->GetOrientationUp();
		NiPoint3 right = property->GetOrientationRight();
		AddToChecksum( forward.x, &checksum );
		AddToChecksum( forward.y, &checksum );
		AddToChecksum( forward.z, &checksum );
		AddToChecksum( up.x, &checksum );
		AddToChecksum( up.y, &checksum );
		AddToChecksum( up.z, &checksum );
		AddToChecksum( right.x, &checksum );
		AddToChecksum( right.y, &checksum );
		AddToChecksum( right.z, &checksum );
		AddToChecksum( property->GetArcHeightAngleMax(), &checksum );
		AddToChecksum( property->GetArcHeightAngleMin(), &checksum );
		AddToChecksum( property->GetArcWidthAngleMax(), &checksum );
		AddToChecksum( property->GetArcWidthAngleMin(), &checksum );
		AddToChecksum( property->GetCooldownTime(), &checksum );

		char *moduleName = property->GetModuleName();
		int length = strlen( moduleName );
		int sum = 0;
		for ( int i = 0; i < length; i++ ) {
			sum += moduleName[i] * moduleName[length - 1 - i];
		}
		AddToChecksum( (float)sum, &checksum );
	}

	TractorBeamProjector *projector = TractorBeamProjector::Cast( weapon );
	if ( projector != NULL ) {
		TractorBeamProperty *property = projector->GetProperty();
		NiPoint3 forward = property->GetOrientationForward();
		NiPoint3 up = property->GetOrientationUp();
		NiPoint3 right = property->GetOrientationRight();
		AddToChecksum( forward.x, &checksum );
		AddToChecksum( forward.y, &checksum );
		AddToChecksum( forward.z, &checksum );
		AddToChecksum( up.x, &checksum );
		AddToChecksum( up.y, &checksum );
		AddToChecksum( up.z, &checksum );
		AddToChecksum( right.x, &checksum );
		AddToChecksum( right.y, &checksum );
		AddToChecksum( right.z, &checksum );
		AddToChecksum( property->GetArcHeightAngleMax(), &checksum );
		AddToChecksum( property->GetArcHeightAngleMin(), &checksum );
		AddToChecksum( property->GetArcWidthAngleMax(), &checksum );
		AddToChecksum( property->GetArcWidthAngleMin(), &checksum );
	}
	return *(float *)&checksum;
}

// The scales AddToChecksum applies to small figures before it truncates
// them (names invented).
#define CHECKSUM_SCALE			8192.0f
#define CHECKSUM_FRACTION_SCALE	65536.0f

/*
================
ShipSubsystems::AddToChecksum
================
*/
// FUNCTION: STBC 0x005b6c10
// ORIGINAL-ASM: the rotation is the original's inline `__asm rol` (an EBP frame and `rol dword ptr [ebp+8],1` that VC6 emits only for inline assembly), as in NetFile::GetFileChecksum
void ShipSubsystems::AddToChecksum( float value, void *checksum ) {
	bool negative = false;
	if ( value < 0.0f ) {
		value = -value;
		negative = true;
	}
	if ( value < 1.0f ) {
		value *= CHECKSUM_FRACTION_SCALE;
	} else if ( value < CHECKSUM_SCALE ) {
		value *= CHECKSUM_SCALE;
	}
	int bits = (int)value;
	if ( negative ) {
		bits = -bits;
	}
	char *bytes = (char *)checksum;
	char *valueBytes = (char *)&bits;
	for ( int i = 0; i < 4; i++ ) {
		bytes[i] ^= valueBytes[i];
	}
	int rotated = *(int *)checksum;
	__asm rol rotated, 1
	*(int *)checksum = rotated;
}

/*
================
ShipSubsystems::Serialize

Each subsystem in the list is written whole, behind a continue flag and
the tag the reader skips; the second list and the main subsystems are
written as IDs.
================
*/
// FUNCTION: STBC 0x005b6ca0 ?Serialize@ShipSubsystems@@UAE_NPAVTGStream@@@Z
bool ShipSubsystems::Serialize( TGStream *stream ) {
	NiTListIterator pos = list.GetHeadPos();
	while ( pos ) {
		ShipSubsystem *subsystem = list.GetNext( pos );
		if ( subsystem != NULL ) {
			stream->WriteBool( true );
			stream->WriteLong( SUBSYSTEM_STREAM_TAG );
			subsystem->Serialize( stream );
		}
	}
	stream->WriteBool( false );

	pos = updateList.GetHeadPos();
	while ( pos ) {
		ShipSubsystem *subsystem = updateList.GetNext( pos );
		if ( subsystem != NULL ) {
			stream->WriteBool( true );
			stream->WriteID( subsystem->GetObjID() );
		}
	}
	stream->WriteBool( false );

	stream->WriteID( TGObject::GetSavedID( powerSubsystem ) );
	stream->WriteID( TGObject::GetSavedID( hull ) );
	stream->WriteID( TGObject::GetSavedID( shields ) );
	stream->WriteID( TGObject::GetSavedID( torpedoSystem ) );
	stream->WriteID( TGObject::GetSavedID( phaserSystem ) );
	stream->WriteID( TGObject::GetSavedID( pulseWeaponSystem ) );
	stream->WriteID( TGObject::GetSavedID( sensorSubsystem ) );
	stream->WriteID( TGObject::GetSavedID( impulseEngineSubsystem ) );
	stream->WriteID( TGObject::GetSavedID( warpEngineSubsystem ) );
	stream->WriteID( TGObject::GetSavedID( tractorBeamSystem ) );
	stream->WriteID( TGObject::GetSavedID( repairSubsystem ) );
	stream->WriteID( TGObject::GetSavedID( cloakingSubsystem ) );
	return true;
}

/*
================
ShipSubsystems::UnSerialize

Reads what Serialize wrote. The second list and the main subsystems
hold the IDs until the fix-up pass (FixUpPointers) checks them.
================
*/
// FUNCTION: STBC 0x005b6e40 ?UnSerialize@ShipSubsystems@@UAE_NPAVTGStream@@@Z
bool ShipSubsystems::UnSerialize( TGStream *stream ) {
	if ( stream->ReadBool() == true ) {
		do {
			stream->ReadLong();
			list.AddTail( (ShipSubsystem *)TGObject::UnSerializeObject( stream, 0 ) );
		} while ( stream->ReadBool() == true );
	}
	if ( stream->ReadBool() == true ) {
		do {
			updateList.AddTail( (ShipSubsystem *)stream->ReadID() );
		} while ( stream->ReadBool() == true );
	}
	powerSubsystem = (PowerSubsystem *)stream->ReadID();
	hull = (HullClass *)stream->ReadID();
	shields = (ShieldClass *)stream->ReadID();
	torpedoSystem = (TorpedoSystem *)stream->ReadID();
	phaserSystem = (PhaserSystem *)stream->ReadID();
	pulseWeaponSystem = (PulseWeaponSystem *)stream->ReadID();
	sensorSubsystem = (SensorSubsystem *)stream->ReadID();
	impulseEngineSubsystem = (ImpulseEngineSubsystem *)stream->ReadID();
	warpEngineSubsystem = (WarpEngineSubsystem *)stream->ReadID();
	tractorBeamSystem = (TractorBeamSystem *)stream->ReadID();
	repairSubsystem = (RepairSubsystem *)stream->ReadID();
	cloakingSubsystem = (CloakingSubsystem *)stream->ReadID();
	return true;
}

/*
================
ShipSubsystems::FixUpPointers

Whether every ID read by UnSerialize names a loaded object.
================
*/
// FUNCTION: STBC 0x005b6fe0 ?FixUpPointers@ShipSubsystems@@UAE_NXZ
bool ShipSubsystems::FixUpPointers( void ) {
	NiTListIterator pos = updateList.GetHeadPos();
	while ( pos ) {
		ShipSubsystem *subsystem = updateList.GetNext( pos );
		if ( subsystem != NULL && TGObject::GetTGObjectPtr( (long)subsystem ) == NULL ) {
			return false;
		}
	}
	if ( powerSubsystem != NULL && TGObject::GetTGObjectPtr( (long)powerSubsystem ) == NULL ) {
		return false;
	}
	if ( hull != NULL && TGObject::GetTGObjectPtr( (long)hull ) == NULL ) {
		return false;
	}
	if ( shields != NULL && TGObject::GetTGObjectPtr( (long)shields ) == NULL ) {
		return false;
	}
	if ( torpedoSystem != NULL && TGObject::GetTGObjectPtr( (long)torpedoSystem ) == NULL ) {
		return false;
	}
	if ( phaserSystem != NULL && TGObject::GetTGObjectPtr( (long)phaserSystem ) == NULL ) {
		return false;
	}
	if ( pulseWeaponSystem != NULL && TGObject::GetTGObjectPtr( (long)pulseWeaponSystem ) == NULL ) {
		return false;
	}
	if ( sensorSubsystem != NULL && TGObject::GetTGObjectPtr( (long)sensorSubsystem ) == NULL ) {
		return false;
	}
	if ( impulseEngineSubsystem != NULL && TGObject::GetTGObjectPtr( (long)impulseEngineSubsystem ) == NULL ) {
		return false;
	}
	if ( warpEngineSubsystem != NULL && TGObject::GetTGObjectPtr( (long)warpEngineSubsystem ) == NULL ) {
		return false;
	}
	if ( tractorBeamSystem != NULL && TGObject::GetTGObjectPtr( (long)tractorBeamSystem ) == NULL ) {
		return false;
	}
	if ( repairSubsystem != NULL && TGObject::GetTGObjectPtr( (long)repairSubsystem ) == NULL ) {
		return false;
	}
	if ( cloakingSubsystem != NULL && TGObject::GetTGObjectPtr( (long)cloakingSubsystem ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
ShipSubsystems::PostFixUp

Turns the IDs UnSerialize read into the objects they name; the second
list is rebuilt from the subsystems among them.
================
*/
// FUNCTION: STBC 0x005b7160
void ShipSubsystems::PostFixUp( void ) {
	NiTListIterator pos = updateList.GetHeadPos();
	while ( pos ) {
		ShipSubsystem *id = updateList.Get( pos );
		NiTListIterator next = updateList.GetNextPos( pos );
		ShipSubsystem *subsystem = ShipSubsystem::Cast( TGObject::GetTGObjectPtr( (long)id ) );
		if ( subsystem != NULL ) {
			updateList.AddHead( subsystem );
		}
		updateList.RemovePos( pos );
		pos = next;
	}
	if ( powerSubsystem != NULL ) {
		powerSubsystem = (PowerSubsystem *)TGObject::GetTGObjectPtr( (long)powerSubsystem );
	}
	if ( hull != NULL ) {
		hull = (HullClass *)TGObject::GetTGObjectPtr( (long)hull );
	}
	if ( shields != NULL ) {
		shields = (ShieldClass *)TGObject::GetTGObjectPtr( (long)shields );
	}
	if ( torpedoSystem != NULL ) {
		torpedoSystem = (TorpedoSystem *)TGObject::GetTGObjectPtr( (long)torpedoSystem );
	}
	if ( phaserSystem != NULL ) {
		phaserSystem = (PhaserSystem *)TGObject::GetTGObjectPtr( (long)phaserSystem );
	}
	if ( pulseWeaponSystem != NULL ) {
		pulseWeaponSystem = (PulseWeaponSystem *)TGObject::GetTGObjectPtr( (long)pulseWeaponSystem );
	}
	if ( sensorSubsystem != NULL ) {
		sensorSubsystem = (SensorSubsystem *)TGObject::GetTGObjectPtr( (long)sensorSubsystem );
	}
	if ( impulseEngineSubsystem != NULL ) {
		impulseEngineSubsystem = (ImpulseEngineSubsystem *)TGObject::GetTGObjectPtr( (long)impulseEngineSubsystem );
	}
	if ( warpEngineSubsystem != NULL ) {
		warpEngineSubsystem = (WarpEngineSubsystem *)TGObject::GetTGObjectPtr( (long)warpEngineSubsystem );
	}
	if ( tractorBeamSystem != NULL ) {
		tractorBeamSystem = (TractorBeamSystem *)TGObject::GetTGObjectPtr( (long)tractorBeamSystem );
	}
	if ( repairSubsystem != NULL ) {
		repairSubsystem = (RepairSubsystem *)TGObject::GetTGObjectPtr( (long)repairSubsystem );
	}
	if ( cloakingSubsystem != NULL ) {
		cloakingSubsystem = (CloakingSubsystem *)TGObject::GetTGObjectPtr( (long)cloakingSubsystem );
	}
}
