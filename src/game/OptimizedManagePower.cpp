/*
===============================================================================

	OptimizedManagePower.cpp

===============================================================================
*/

#include <iostream>
#include "OptimizedManagePower.h"
#include "NiMain.h"
#include "CloakingSubsystem.h"
#include "PowerSubsystem.h"
#include "PoweredSubsystem.h"
#include "PyEmbed.h"
#include "SensorSubsystem.h"
#include "ShipClass.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "WarpEngineSubsystem.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00487fe0 _$E543
// FUNCTION: STBC 0x00488000 _$E542

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00486df0 _$E32
// FUNCTION: STBC 0x00486e00 _$E29
// FUNCTION: STBC 0x00486e10 _$E31
// FUNCTION: STBC 0x00486e20 _$E30
// FUNCTION: STBC 0x00486e30 _$E38
// FUNCTION: STBC 0x00486e40 _$E35
// FUNCTION: STBC 0x00486e50 _$E37
// FUNCTION: STBC 0x00486e60 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00487740 _$E92
// FUNCTION: STBC 0x00487750 _$E91
// FUNCTION: STBC 0x00487760 _$E96
// FUNCTION: STBC 0x00487770 _$E95
// FUNCTION: STBC 0x00487780 _$E100
// FUNCTION: STBC 0x00487790 _$E99
// FUNCTION: STBC 0x004877a0 _$E104
// FUNCTION: STBC 0x004877b0 _$E103
// FUNCTION: STBC 0x004877c0 _$E108
// FUNCTION: STBC 0x004877d0 _$E107
// FUNCTION: STBC 0x004877e0 _$E112
// FUNCTION: STBC 0x004877f0 _$E111
// FUNCTION: STBC 0x00487800 _$E134
// FUNCTION: STBC 0x00487810 _$E133
// FUNCTION: STBC 0x00487820 _$E141
// FUNCTION: STBC 0x00487830 _$E140
// FUNCTION: STBC 0x00487840 _$E154
// FUNCTION: STBC 0x00487850 _$E153
// FUNCTION: STBC 0x00487860 _$E159
// FUNCTION: STBC 0x00487870 _$E158
// FUNCTION: STBC 0x00487880 _$E166
// FUNCTION: STBC 0x00487890 _$E165
// FUNCTION: STBC 0x004878a0 _$E170
// FUNCTION: STBC 0x004878b0 _$E169
// FUNCTION: STBC 0x004878c0 _$E174
// FUNCTION: STBC 0x004878d0 _$E173
// FUNCTION: STBC 0x004878e0 _$E181
// FUNCTION: STBC 0x004878f0 _$E180
// FUNCTION: STBC 0x00487900 _$E191
// FUNCTION: STBC 0x00487910 _$E190
// FUNCTION: STBC 0x00487920 _$E195
// FUNCTION: STBC 0x00487930 _$E194
// FUNCTION: STBC 0x00487940 _$E200
// FUNCTION: STBC 0x00487950 _$E199
// FUNCTION: STBC 0x00487960 _$E212
// FUNCTION: STBC 0x00487970 _$E211
// FUNCTION: STBC 0x00487980 _$E216
// FUNCTION: STBC 0x00487990 _$E215
// FUNCTION: STBC 0x004879a0 _$E220
// FUNCTION: STBC 0x004879b0 _$E219
// FUNCTION: STBC 0x004879c0 _$E227
// FUNCTION: STBC 0x004879d0 _$E226
// FUNCTION: STBC 0x004879e0 _$E231
// FUNCTION: STBC 0x004879f0 _$E230
// FUNCTION: STBC 0x00487a00 _$E237
// FUNCTION: STBC 0x00487a10 _$E236
// FUNCTION: STBC 0x00487a20 _$E241
// FUNCTION: STBC 0x00487a30 _$E240
// FUNCTION: STBC 0x00487a40 _$E245
// FUNCTION: STBC 0x00487a50 _$E244
// FUNCTION: STBC 0x00487a60 _$E249
// FUNCTION: STBC 0x00487a70 _$E248
// FUNCTION: STBC 0x00487a80 _$E253
// FUNCTION: STBC 0x00487a90 _$E252
// FUNCTION: STBC 0x00487aa0 _$E257
// FUNCTION: STBC 0x00487ab0 _$E256
// FUNCTION: STBC 0x00487ac0 _$E261
// FUNCTION: STBC 0x00487ad0 _$E260
// FUNCTION: STBC 0x00487ae0 _$E265
// FUNCTION: STBC 0x00487af0 _$E264
// FUNCTION: STBC 0x00487b00 _$E269
// FUNCTION: STBC 0x00487b10 _$E268
// FUNCTION: STBC 0x00487b20 _$E273
// FUNCTION: STBC 0x00487b30 _$E272
// FUNCTION: STBC 0x00487b40 _$E277
// FUNCTION: STBC 0x00487b50 _$E276
// FUNCTION: STBC 0x00487b60 _$E282
// FUNCTION: STBC 0x00487b70 _$E281
// FUNCTION: STBC 0x00487b80 _$E286
// FUNCTION: STBC 0x00487b90 _$E285
// FUNCTION: STBC 0x00487ba0 _$E291
// FUNCTION: STBC 0x00487bb0 _$E290
// FUNCTION: STBC 0x00487bc0 _$E295
// FUNCTION: STBC 0x00487bd0 _$E294
// FUNCTION: STBC 0x00487be0 _$E299
// FUNCTION: STBC 0x00487bf0 _$E298
// FUNCTION: STBC 0x00487c00 _$E303
// FUNCTION: STBC 0x00487c10 _$E302
// FUNCTION: STBC 0x00487c20 _$E307
// FUNCTION: STBC 0x00487c30 _$E306
// FUNCTION: STBC 0x00487c40 _$E312
// FUNCTION: STBC 0x00487c50 _$E311
// FUNCTION: STBC 0x00487c60 _$E316
// FUNCTION: STBC 0x00487c70 _$E315
// FUNCTION: STBC 0x00487cc0 _$E320
// FUNCTION: STBC 0x00487cd0 _$E319
// FUNCTION: STBC 0x00487ce0 _$E324
// FUNCTION: STBC 0x00487cf0 _$E323
// FUNCTION: STBC 0x00487d00 _$E330
// FUNCTION: STBC 0x00487d10 _$E329
// FUNCTION: STBC 0x00487d20 _$E335
// FUNCTION: STBC 0x00487d30 _$E334
// FUNCTION: STBC 0x00487d40 _$E340
// FUNCTION: STBC 0x00487d50 _$E339
// FUNCTION: STBC 0x00487d60 _$E344
// FUNCTION: STBC 0x00487d70 _$E343
// FUNCTION: STBC 0x00487d80 _$E349
// FUNCTION: STBC 0x00487d90 _$E348
// FUNCTION: STBC 0x00487da0 _$E353
// FUNCTION: STBC 0x00487db0 _$E352
// FUNCTION: STBC 0x00487dc0 _$E357
// FUNCTION: STBC 0x00487dd0 _$E356
// FUNCTION: STBC 0x00487de0 _$E362
// FUNCTION: STBC 0x00487df0 _$E361
// FUNCTION: STBC 0x00487e00 _$E366
// FUNCTION: STBC 0x00487e10 _$E365
// FUNCTION: STBC 0x00487e20 _$E371
// FUNCTION: STBC 0x00487e30 _$E370
// FUNCTION: STBC 0x00487e40 _$E375
// FUNCTION: STBC 0x00487e50 _$E374
// FUNCTION: STBC 0x00487e60 _$E379
// FUNCTION: STBC 0x00487e70 _$E378
// FUNCTION: STBC 0x00487e80 _$E384
// FUNCTION: STBC 0x00487e90 _$E383
// FUNCTION: STBC 0x00487ea0 _$E389
// FUNCTION: STBC 0x00487eb0 _$E388
// FUNCTION: STBC 0x00488010 _$E393
// FUNCTION: STBC 0x00488020 _$E392
// FUNCTION: STBC 0x00488030 _$E397
// FUNCTION: STBC 0x00488040 _$E396
// FUNCTION: STBC 0x00488050 _$E401
// FUNCTION: STBC 0x00488060 _$E400
// FUNCTION: STBC 0x00488070 _$E405
// FUNCTION: STBC 0x00488080 _$E404
// FUNCTION: STBC 0x00488090 _$E409
// FUNCTION: STBC 0x004880a0 _$E408
// FUNCTION: STBC 0x004880b0 _$E413
// FUNCTION: STBC 0x004880c0 _$E412
// FUNCTION: STBC 0x004880d0 _$E417
// FUNCTION: STBC 0x004880e0 _$E416
// FUNCTION: STBC 0x004880f0 _$E421
// FUNCTION: STBC 0x00488100 _$E420
// FUNCTION: STBC 0x00488110 _$E426
// FUNCTION: STBC 0x00488120 _$E425
// FUNCTION: STBC 0x00488130 _$E430
// FUNCTION: STBC 0x00488140 _$E429
// FUNCTION: STBC 0x00488150 _$E435
// FUNCTION: STBC 0x00488160 _$E434
// FUNCTION: STBC 0x00488170 _$E440
// FUNCTION: STBC 0x00488180 _$E439
// FUNCTION: STBC 0x00488190 _$E518
// FUNCTION: STBC 0x004881a0 _$E517
// FUNCTION: STBC 0x004881b0 _$E523
// FUNCTION: STBC 0x004881c0 _$E522
// FUNCTION: STBC 0x004881d0 _$E527
// FUNCTION: STBC 0x004881e0 _$E526

// The seconds between two sharings of the power (the script's
// GetNextUpdateTime).
static const float UPDATE_INTERVAL = 3.0f;

// The most a subsystem is asked for, as a fraction of its normal power.
static const float MAX_POWER_PERCENTAGE = 1.25f;

// FUNCTION: STBC 0x00486e70 _$E530
// FUNCTION: STBC 0x00486e80 _$E529
static AICreateFunctionRegistration managePowerRegistration( AI_TYPE_MANAGE_POWER, OptimizedManagePower::Create );

// FUNCTION: STBC 0x00486ed0 _$E533
// FUNCTION: STBC 0x00486ee0 _$E532
static OptimizedVersionRegistration managePowerVersion( "ManagePower", OptimizedManagePower::CreateFromScript );

/*
================
OptimizedManagePower::OptimizedManagePower
================
*/
// FUNCTION: STBC 0x00486fa0 ??0OptimizedManagePower@@QAE@PAVPreprocessingAI@@@Z
OptimizedManagePower::OptimizedManagePower( PreprocessingAI *ai ) : PreprocessingAI( ai->GetObject(), ai->name ) {
	containedAI = ai->containedAI;
	ai->containedAI = NULL;
	containedAI->SetParentID( GetID() );
	SetInterruptable(ai->interruptable);
	PyEmbed::GetBoolAttribute( ai->preprocessingInstance, "bConservePower", &conservePower );
	PyErr_Print();
}

/*
================
OptimizedManagePower::GetAIType
================
*/
// FUNCTION: STBC 0x00487030
int OptimizedManagePower::GetAIType( void ) {
	return AI_TYPE_MANAGE_POWER;
}

/*
================
OptimizedManagePower::IsAIType
================
*/
// FUNCTION: STBC 0x00487040
bool OptimizedManagePower::IsAIType( int type ) {
	if ( type == AI_TYPE_MANAGE_POWER ) {
		return true;
	}
	return PreprocessingAI::IsAIType( type );
}

/*
================
OptimizedManagePower::~OptimizedManagePower
================
*/
// FUNCTION: STBC 0x00487080
// FUNCTION: STBC 0x00487060 ??_GOptimizedManagePower@@UAEPAXI@Z
OptimizedManagePower::~OptimizedManagePower( void ) {
}

/*
================
OptimizedManagePower::CreateFromScript
================
*/
// FUNCTION: STBC 0x00487090
ArtificialIntelligence *OptimizedManagePower::CreateFromScript( PreprocessingAI *ai ) {
	ArtificialIntelligence *optimized = new OptimizedManagePower( ai );
	delete ai;
	return optimized;
}

/*
================
OptimizedManagePower::CallPreprocessingMethod

Shares the power when the time has come; the contained AI always runs.
================
*/
// FUNCTION: STBC 0x00487100
int OptimizedManagePower::CallPreprocessingMethod( double time ) {
	if ( !forceUpdate && g_kUtopiaModule.GetGameTime() < nextUpdateTime ) {
		return preprocessStatus;
	}
	ShipClass *ship = GetShip();
	if ( ship == NULL ) {
		return PS_DONE;
	}
	PowerSubsystem *power = ship->GetPowerSubsystem();
	if ( power == NULL ) {
		return PS_NORMAL;
	}
	nextUpdateTime = g_kUtopiaModule.GetGameTime() + UPDATE_INTERVAL;
	float level = GetBatteryLevel( power );
	SetPowerLevel( power, level );
	return PS_NORMAL;
}

/*
================
OptimizedManagePower::GetBatteryLevel
================
*/
// FUNCTION: STBC 0x00487180
float OptimizedManagePower::GetBatteryLevel( PowerSubsystem *power ) {
	float batteryPower = power->GetMainBatteryPower();
	float limit = power->GetMainBatteryLimit();
	float base = 0.0f;
	float threshold = limit * 0.9f;
	if ( conservePower ) {
		threshold = limit * 1.0625f;
	}
	float fraction;
	if ( batteryPower < threshold ) {
		fraction = 1.0f - ( threshold - batteryPower ) / threshold;
	} else {
		fraction = ( limit - batteryPower ) / ( limit - threshold );
		base = 1.0f - fraction;
	}
	return fraction * 0.5f + base;
}

/*
================
OptimizedManagePower::SetPowerLevel
================
*/
// FUNCTION: STBC 0x00487220
void OptimizedManagePower::SetPowerLevel( PowerSubsystem *power, float level ) {
	float mainPower = power->GetMainBatteryPower();
	if ( power->GetMainConduitCapacity() < mainPower ) {
		mainPower = power->GetMainConduitCapacity();
	}
	float backupPower = power->GetBackupBatteryPower();
	if ( power->GetBackupConduitCapacity() < backupPower ) {
		backupPower = power->GetBackupConduitCapacity();
	}
	float batteryPower = backupPower + mainPower;
	float shortfall = 0.0f;
	float batteryFraction = 0.0f;
	float outputFraction;
	if ( level < 0.5f ) {
		shortfall = ( 0.5f - level ) * 2.0f;
		outputFraction = 1.0f - shortfall;
	} else {
		outputFraction = ( 1.0f - level ) * 2.0f;
		batteryFraction = 1.0f - outputFraction;
	}
	float available = power->GetPowerOutput() * outputFraction
		+ power->GetPowerOutput() * shortfall * 0.1f
		+ batteryFraction * batteryPower;
	DistributePower( power, available );
}

/*
================
OptimizedManagePower::DistributePower
================
*/
// FUNCTION: STBC 0x00487330
void OptimizedManagePower::DistributePower( PowerSubsystem *power, float available ) {
	NiTList<PowerShare *> shares( 2 );
	float totalWeight = 0.0f;

	NiTList<PoweredSubsystem *> &subsystems = power->GetPoweredSubsystems();
	NiTListIterator pos = subsystems.GetHeadPos();
	while ( pos != NULL ) {
		PoweredSubsystem *subsystem = subsystems.GetNext( pos );
		if ( !subsystem->IsTypeOf( CT_CLOAKING_SUBSYSTEM ) ) {
			PowerShare *share = new PowerShare;
			share->weight = GetWeight( subsystem );
			share->subsystem = subsystem;
			totalWeight += share->weight;
			shares.AddTail( share );
		}
	}

	bool capped;
	do {
		capped = false;
		pos = shares.GetHeadPos();
		while ( pos != NULL ) {
			NiTListIterator sharePos = pos;
			PowerShare *share = shares.GetNext( pos );
			float wanted = share->weight / totalWeight * available;
			float percentage = 0.0f;
			float normalPower = share->subsystem->GetNormalPowerWanted();
			if ( normalPower != 0.0f ) {
				percentage = wanted / normalPower;
			}
			if ( percentage > MAX_POWER_PERCENTAGE ) {
				available -= MAX_POWER_PERCENTAGE * normalPower;
				totalWeight -= share->weight;
				share->subsystem->SetPowerPercentageWanted( MAX_POWER_PERCENTAGE );
				shares.RemovePos( sharePos );
				delete share;
				capped = true;
			} else {
				share->subsystem->SetPowerPercentageWanted( percentage );
			}
		}
	} while ( capped );

	while ( shares.GetSize() != 0 ) {
		delete shares.RemoveHead();
	}
}

/*
================
OptimizedManagePower::GetWeight
================
*/
// FUNCTION: STBC 0x004875d0
float OptimizedManagePower::GetWeight( PoweredSubsystem *subsystem ) {
	if ( subsystem->IsTypeOf( CT_SENSOR_SUBSYSTEM ) ) {
		return 0.25f;
	}
	if ( subsystem->IsTypeOf( CT_WARP_ENGINE_SUBSYSTEM ) ) {
		return 0.05f;
	}
	return 1.0f;
}

/*
================
OptimizedManagePower::Serialize
================
*/
// FUNCTION: STBC 0x00487620
bool OptimizedManagePower::Serialize( TGStream *stream ) {
	if ( !PreprocessingAI::Serialize( stream ) ) {
		return false;
	}
	stream->WriteBool( conservePower );
	return true;
}

/*
================
OptimizedManagePower::OptimizedManagePower
================
*/
// FUNCTION: STBC 0x00487650 ??0OptimizedManagePower@@QAE@PAVTGStream@@PA_N@Z
OptimizedManagePower::OptimizedManagePower( TGStream *stream, bool *ok ) : PreprocessingAI( stream, ok ) {
	if ( *ok ) {
		conservePower = stream->ReadBool();
	}
}

/*
================
OptimizedManagePower::Create
================
*/
// FUNCTION: STBC 0x004876c0
ArtificialIntelligence *OptimizedManagePower::Create( TGStream *stream ) {
	bool ok = true;
	OptimizedManagePower *ai = new OptimizedManagePower( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}
