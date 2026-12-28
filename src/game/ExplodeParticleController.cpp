/*
===============================================================================

	ExplodeParticleController.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "ExplodeParticleController.h"
#include "NiNode.h"
#include "SetClass.h"
#include "SetManager.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004cea60 _$E673
// FUNCTION: STBC 0x004cea80 _$E672

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004cd870 _$E32
// FUNCTION: STBC 0x004cd880 _$E29
// FUNCTION: STBC 0x004cd890 _$E31
// FUNCTION: STBC 0x004cd8a0 _$E30
// FUNCTION: STBC 0x004cd8d0 _$E38
// FUNCTION: STBC 0x004cd8e0 _$E35
// FUNCTION: STBC 0x004cd8f0 _$E37
// FUNCTION: STBC 0x004cd900 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004cd470 _$E438
// FUNCTION: STBC 0x004cd480 _$E437
// FUNCTION: STBC 0x004cd490 _$E442
// FUNCTION: STBC 0x004cd4a0 _$E441
// FUNCTION: STBC 0x004cd4b0 _$E446
// FUNCTION: STBC 0x004cd4c0 _$E445
// FUNCTION: STBC 0x004cd4d0 _$E450
// FUNCTION: STBC 0x004cd4e0 _$E449
// FUNCTION: STBC 0x004cd4f0 _$E459
// FUNCTION: STBC 0x004cd500 _$E458
// FUNCTION: STBC 0x004cd510 _$E473
// FUNCTION: STBC 0x004cd520 _$E472
// FUNCTION: STBC 0x004cd530 _$E477
// FUNCTION: STBC 0x004cd540 _$E476
// FUNCTION: STBC 0x004cd550 _$E481
// FUNCTION: STBC 0x004cd560 _$E480
// FUNCTION: STBC 0x004cd570 _$E484
// FUNCTION: STBC 0x004cd580 _$E483
// FUNCTION: STBC 0x004cd590 _$E487
// FUNCTION: STBC 0x004cd5a0 _$E486
// FUNCTION: STBC 0x004cd5b0 _$E491
// FUNCTION: STBC 0x004cd5c0 _$E490
// FUNCTION: STBC 0x004cd5d0 _$E495
// FUNCTION: STBC 0x004cd5e0 _$E494
// FUNCTION: STBC 0x004cd5f0 _$E499
// FUNCTION: STBC 0x004cd600 _$E498
// FUNCTION: STBC 0x004cd610 _$E502
// FUNCTION: STBC 0x004cd620 _$E501
// FUNCTION: STBC 0x004cd630 _$E505
// FUNCTION: STBC 0x004cd640 _$E504
// FUNCTION: STBC 0x004cd650 _$E508
// FUNCTION: STBC 0x004cd660 _$E507
// FUNCTION: STBC 0x004cd670 _$E511
// FUNCTION: STBC 0x004cd680 _$E510
// FUNCTION: STBC 0x004cd690 _$E514
// FUNCTION: STBC 0x004cd6a0 _$E513
// FUNCTION: STBC 0x004cd6b0 _$E517
// FUNCTION: STBC 0x004cd6c0 _$E516
// FUNCTION: STBC 0x004cd6d0 _$E525
// FUNCTION: STBC 0x004cd6e0 _$E524
// FUNCTION: STBC 0x004cd6f0 _$E529
// FUNCTION: STBC 0x004cd700 _$E528
// FUNCTION: STBC 0x004cd710 _$E532
// FUNCTION: STBC 0x004cd720 _$E531
// FUNCTION: STBC 0x004cd730 _$E536
// FUNCTION: STBC 0x004cd740 _$E535
// FUNCTION: STBC 0x004cd750 _$E540
// FUNCTION: STBC 0x004cd760 _$E539
// FUNCTION: STBC 0x004cd770 _$E544
// FUNCTION: STBC 0x004cd780 _$E543
// FUNCTION: STBC 0x004cd790 _$E548
// FUNCTION: STBC 0x004cd7a0 _$E547
// FUNCTION: STBC 0x004cd7b0 _$E552
// FUNCTION: STBC 0x004cd7c0 _$E551
// FUNCTION: STBC 0x004cd7d0 _$E556
// FUNCTION: STBC 0x004cd7e0 _$E555
// FUNCTION: STBC 0x004cd7f0 _$E560
// FUNCTION: STBC 0x004cd800 _$E559
// FUNCTION: STBC 0x004cd810 _$E564
// FUNCTION: STBC 0x004cd820 _$E563
// FUNCTION: STBC 0x004cd830 _$E568
// FUNCTION: STBC 0x004cd840 _$E567
// FUNCTION: STBC 0x004cd850 _$E571
// FUNCTION: STBC 0x004cd860 _$E570
// FUNCTION: STBC 0x004cd8b0 _$E574
// FUNCTION: STBC 0x004cd8c0 _$E573
// FUNCTION: STBC 0x004cd910 _$E578
// FUNCTION: STBC 0x004cd920 _$E577
// FUNCTION: STBC 0x004cd930 _$E582
// FUNCTION: STBC 0x004cd940 _$E581
// FUNCTION: STBC 0x004cd950 _$E586
// FUNCTION: STBC 0x004cd960 _$E585
// FUNCTION: STBC 0x004cd970 _$E590
// FUNCTION: STBC 0x004cd980 _$E589
// FUNCTION: STBC 0x004cd990 _$E594
// FUNCTION: STBC 0x004cd9a0 _$E593
// FUNCTION: STBC 0x004cd9b0 _$E68
// FUNCTION: STBC 0x004cd9c0 _$E67
// FUNCTION: STBC 0x004cd9d0 _$E72
// FUNCTION: STBC 0x004cd9e0 _$E71
// FUNCTION: STBC 0x004cd9f0 _$E598
// FUNCTION: STBC 0x004cda00 _$E597
// FUNCTION: STBC 0x004cda10 _$E603
// FUNCTION: STBC 0x004cda20 _$E602
// FUNCTION: STBC 0x004cda30 _$E607
// FUNCTION: STBC 0x004cda40 _$E606
// FUNCTION: STBC 0x004cda50 _$E611
// FUNCTION: STBC 0x004cda60 _$E610
// FUNCTION: STBC 0x004cda70 _$E76
// FUNCTION: STBC 0x004cda80 _$E75
// FUNCTION: STBC 0x004cda90 _$E614
// FUNCTION: STBC 0x004cdaa0 _$E613
// FUNCTION: STBC 0x004cdab0 _$E617
// FUNCTION: STBC 0x004cdac0 _$E616
// FUNCTION: STBC 0x004cdad0 _$E80
// FUNCTION: STBC 0x004cdae0 _$E79
// FUNCTION: STBC 0x004cdaf0 _$E621
// FUNCTION: STBC 0x004cdb00 _$E620
// FUNCTION: STBC 0x004cdb10 _$E84
// FUNCTION: STBC 0x004cdb20 _$E83
// FUNCTION: STBC 0x004cdb30 _$E625
// FUNCTION: STBC 0x004cdb40 _$E624
// FUNCTION: STBC 0x004cdb50 _$E88
// FUNCTION: STBC 0x004cdb60 _$E87
// FUNCTION: STBC 0x004cdb70 _$E110
// FUNCTION: STBC 0x004cdb80 _$E109
// FUNCTION: STBC 0x004ce280 _$E117
// FUNCTION: STBC 0x004ce290 _$E116
// FUNCTION: STBC 0x004ce2a0 _$E130
// FUNCTION: STBC 0x004ce2b0 _$E129
// FUNCTION: STBC 0x004ce2c0 _$E135
// FUNCTION: STBC 0x004ce2d0 _$E134
// FUNCTION: STBC 0x004ce2e0 _$E142
// FUNCTION: STBC 0x004ce2f0 _$E141
// FUNCTION: STBC 0x004ce300 _$E146
// FUNCTION: STBC 0x004ce310 _$E145
// FUNCTION: STBC 0x004ce320 _$E150
// FUNCTION: STBC 0x004ce330 _$E149
// FUNCTION: STBC 0x004ce340 _$E157
// FUNCTION: STBC 0x004ce350 _$E156
// FUNCTION: STBC 0x004ce360 _$E167
// FUNCTION: STBC 0x004ce370 _$E166
// FUNCTION: STBC 0x004ce380 _$E171
// FUNCTION: STBC 0x004ce390 _$E170
// FUNCTION: STBC 0x004ce3a0 _$E176
// FUNCTION: STBC 0x004ce3b0 _$E175
// FUNCTION: STBC 0x004ce3c0 _$E188
// FUNCTION: STBC 0x004ce3d0 _$E187
// FUNCTION: STBC 0x004ce3e0 _$E192
// FUNCTION: STBC 0x004ce3f0 _$E191
// FUNCTION: STBC 0x004ce400 _$E196
// FUNCTION: STBC 0x004ce410 _$E195
// FUNCTION: STBC 0x004ce420 _$E203
// FUNCTION: STBC 0x004ce430 _$E202
// FUNCTION: STBC 0x004ce440 _$E207
// FUNCTION: STBC 0x004ce450 _$E206
// FUNCTION: STBC 0x004ce460 _$E213
// FUNCTION: STBC 0x004ce470 _$E212
// FUNCTION: STBC 0x004ce480 _$E217
// FUNCTION: STBC 0x004ce490 _$E216
// FUNCTION: STBC 0x004ce4a0 _$E221
// FUNCTION: STBC 0x004ce4b0 _$E220
// FUNCTION: STBC 0x004ce4c0 _$E225
// FUNCTION: STBC 0x004ce4d0 _$E224
// FUNCTION: STBC 0x004ce4e0 _$E229
// FUNCTION: STBC 0x004ce4f0 _$E228
// FUNCTION: STBC 0x004ce500 _$E233
// FUNCTION: STBC 0x004ce510 _$E232
// FUNCTION: STBC 0x004ce520 _$E237
// FUNCTION: STBC 0x004ce530 _$E236
// FUNCTION: STBC 0x004ce540 _$E241
// FUNCTION: STBC 0x004ce550 _$E240
// FUNCTION: STBC 0x004ce560 _$E245
// FUNCTION: STBC 0x004ce570 _$E244
// FUNCTION: STBC 0x004ce580 _$E249
// FUNCTION: STBC 0x004ce590 _$E248
// FUNCTION: STBC 0x004ce5a0 _$E253
// FUNCTION: STBC 0x004ce5b0 _$E252
// FUNCTION: STBC 0x004ce5c0 _$E258
// FUNCTION: STBC 0x004ce5d0 _$E257
// FUNCTION: STBC 0x004ce5e0 _$E262
// FUNCTION: STBC 0x004ce5f0 _$E261
// FUNCTION: STBC 0x004ce600 _$E267
// FUNCTION: STBC 0x004ce610 _$E266
// FUNCTION: STBC 0x004ce620 _$E271
// FUNCTION: STBC 0x004ce630 _$E270
// FUNCTION: STBC 0x004ce640 _$E275
// FUNCTION: STBC 0x004ce650 _$E274
// FUNCTION: STBC 0x004ce660 _$E279
// FUNCTION: STBC 0x004ce670 _$E278
// FUNCTION: STBC 0x004ce680 _$E283
// FUNCTION: STBC 0x004ce690 _$E282
// FUNCTION: STBC 0x004ce6a0 _$E288
// FUNCTION: STBC 0x004ce6b0 _$E287
// FUNCTION: STBC 0x004ce6c0 _$E292
// FUNCTION: STBC 0x004ce6d0 _$E291
// FUNCTION: STBC 0x004ce6e0 _$E296
// FUNCTION: STBC 0x004ce6f0 _$E295
// FUNCTION: STBC 0x004ce700 _$E300
// FUNCTION: STBC 0x004ce710 _$E299
// FUNCTION: STBC 0x004ce720 _$E306
// FUNCTION: STBC 0x004ce730 _$E305
// FUNCTION: STBC 0x004ce740 _$E311
// FUNCTION: STBC 0x004ce750 _$E310
// FUNCTION: STBC 0x004ce760 _$E316
// FUNCTION: STBC 0x004ce770 _$E315
// FUNCTION: STBC 0x004ce780 _$E320
// FUNCTION: STBC 0x004ce790 _$E319
// FUNCTION: STBC 0x004ce7a0 _$E325
// FUNCTION: STBC 0x004ce7b0 _$E324
// FUNCTION: STBC 0x004ce7c0 _$E329
// FUNCTION: STBC 0x004ce7d0 _$E328
// FUNCTION: STBC 0x004ce7e0 _$E333
// FUNCTION: STBC 0x004ce7f0 _$E332
// FUNCTION: STBC 0x004ce800 _$E338
// FUNCTION: STBC 0x004ce810 _$E337
// FUNCTION: STBC 0x004ce820 _$E342
// FUNCTION: STBC 0x004ce830 _$E341
// FUNCTION: STBC 0x004ce840 _$E347
// FUNCTION: STBC 0x004ce850 _$E346
// FUNCTION: STBC 0x004ce860 _$E351
// FUNCTION: STBC 0x004ce870 _$E350
// FUNCTION: STBC 0x004ce880 _$E355
// FUNCTION: STBC 0x004ce890 _$E354
// FUNCTION: STBC 0x004ce8a0 _$E360
// FUNCTION: STBC 0x004ce8b0 _$E359
// FUNCTION: STBC 0x004ce8c0 _$E365
// FUNCTION: STBC 0x004ce8d0 _$E364
// FUNCTION: STBC 0x004ce8e0 _$E369
// FUNCTION: STBC 0x004ce8f0 _$E368
// FUNCTION: STBC 0x004ce900 _$E373
// FUNCTION: STBC 0x004ce910 _$E372
// FUNCTION: STBC 0x004ce920 _$E377
// FUNCTION: STBC 0x004ce930 _$E376
// FUNCTION: STBC 0x004ce940 _$E381
// FUNCTION: STBC 0x004ce950 _$E380
// FUNCTION: STBC 0x004ce960 _$E385
// FUNCTION: STBC 0x004ce970 _$E384
// FUNCTION: STBC 0x004ce980 _$E389
// FUNCTION: STBC 0x004ce990 _$E388
// FUNCTION: STBC 0x004ce9a0 _$E393
// FUNCTION: STBC 0x004ce9b0 _$E392
// FUNCTION: STBC 0x004ce9c0 _$E397
// FUNCTION: STBC 0x004ce9d0 _$E396
// FUNCTION: STBC 0x004ce9e0 _$E402
// FUNCTION: STBC 0x004ce9f0 _$E401
// FUNCTION: STBC 0x004cea00 _$E406
// FUNCTION: STBC 0x004cea10 _$E405
// FUNCTION: STBC 0x004cea20 _$E411
// FUNCTION: STBC 0x004cea30 _$E410
// FUNCTION: STBC 0x004cea40 _$E416
// FUNCTION: STBC 0x004cea50 _$E415
// FUNCTION: STBC 0x004cea90 _$E420
// FUNCTION: STBC 0x004ceaa0 _$E419
// FUNCTION: STBC 0x004ceab0 _$E425
// FUNCTION: STBC 0x004ceac0 _$E424
// FUNCTION: STBC 0x004cead0 _$E429
// FUNCTION: STBC 0x004ceae0 _$E428

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004cdb90 _$E659
// FUNCTION: STBC 0x004cdba0 _$E655
// FUNCTION: STBC 0x004cdbc0 _$E658
// FUNCTION: STBC 0x004cdbd0 _$E656
// DATA: STBC 0x00984db0 ?rtti@ExplodeParticleController@@2VNiRTTI@@B
const NiRTTI ExplodeParticleController::rtti( "ExplodeParticleController", &PointParticleController::rtti );

/*
================
ExplodeParticleController::FindController
================
*/
// FUNCTION: STBC 0x004cdbf0
ExplodeParticleController *ExplodeParticleController::FindController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		ExplodeParticleController *explodeController = NiDynamicCast( ExplodeParticleController, controller );
		if ( explodeController ) {
			return explodeController;
		}
	}
	return 0;
}

// The light pointer's initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004cdc40 _$E665
// FUNCTION: STBC 0x004cdc50 _$E661
// FUNCTION: STBC 0x004cdc60 _$E664
// FUNCTION: STBC 0x004cdc70 _$E662
// DATA: STBC 0x984D88 ?light@ExplodeParticleController@@1V?$NiPointer@VNiLight@@@@A
NiPointer<NiLight> ExplodeParticleController::light;

/*
================
ExplodeParticleController::Create
================
*/
// FUNCTION: STBC 0x004cdcb0
ExplodeParticleController *ExplodeParticleController::Create( float lifeTime, float emitLife, float emitFrequency, float emitVelocity, float angleVariance, NiAVObject *emitFrom ) {
	return new ExplodeParticleController( lifeTime, emitLife, emitFrequency, emitVelocity, angleVariance, emitFrom );
}

/*
================
ExplodeParticleController::ExplodeParticleController

The emitter is built without an emit object.
================
*/
// FUNCTION: STBC 0x004cdd30
// BUG: emitFrom_ is dropped, as PointParticleController's constructor drops its own
ExplodeParticleController::ExplodeParticleController( float lifeTime_, float emitLife_, float emitFrequency_, float emitVelocity_, float angleVariance_, NiAVObject *emitFrom_ ) : PointParticleController( lifeTime_, emitLife_, emitFrequency_, emitVelocity_, angleVariance_, NULL ) {
	sceneRootName = NULL;
}

/*
================
ExplodeParticleController::~ExplodeParticleController

Takes the shared light out of the scene and releases it.
================
*/
// FUNCTION: STBC 0x004cddc0
ExplodeParticleController::~ExplodeParticleController() {
	RemoveAllIntensityKeys();
	if ( light ) {
		light->SetSwitch( false );
		if ( light->GetParent() ) {
			light->GetParent()->DetachChild( light );
		}
		light->DetachAllAffectedNodes();
		light = NULL;
	}
	if ( sceneRootName ) {
		delete [] sceneRootName;
	}
}

/*
================
ExplodeParticleController::CreateClone
================
*/
// FUNCTION: STBC 0x004cdef0
NiObject *ExplodeParticleController::CreateClone() {
	ExplodeParticleController *clone = new ExplodeParticleController( 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
ExplodeParticleController::CopyMembers
================
*/
// FUNCTION: STBC 0x004cdf70
void ExplodeParticleController::CopyMembers( ExplodeParticleController *dest ) {
	EmitterController::CopyMembers( dest );
	// BUG: frees this controller's set name instead of the copy's, so the name is never copied
	if ( sceneRootName ) {
		delete [] sceneRootName;
		sceneRootName = NULL;
	}
	if ( sceneRootName ) {
		dest->sceneRootName = new char[strlen( sceneRootName ) + 1];
		strcpy( dest->sceneRootName, sceneRootName );
	}
}

/*
================
ExplodeParticleController::Update

Dims the light by the intensity track while the effect runs.
================
*/
// FUNCTION: STBC 0x004cdff0
void ExplodeParticleController::Update( float time ) {
	// BUG: redundant: the stopped state passes the first test only to fail the second
	if ( ( GetField( STATE_MASK, STATE_POS ) == STATE_RUNNING || GetField( STATE_MASK, STATE_POS ) == STATE_STOPPED )
		 && GetField( STATE_MASK, STATE_POS ) != STATE_STOPPED ) {
		PointParticleController::Update( time );
		if ( light ) {
			GetIntensity( ( time - startTime ) / GetEffectLifeTime(), time );
			light->SetDimmer( time );
		}
	}
}

/*
================
ExplodeParticleController::AddDefaultKeys

An empty intensity track rises from 0 to 1 over the effect's life.
================
*/
// FUNCTION: STBC 0x004ce060
void ExplodeParticleController::AddDefaultKeys() {
	if ( intensityKeys.count == 0 ) {
		AddIntensityKey( 0.0f, 0.0f );
		AddIntensityKey( 1.0f, 1.0f );
	}
	EffectController::AddDefaultKeys();
}

/*
================
ExplodeParticleController::GetIntensity
================
*/
// FUNCTION: STBC 0x004ce0a0
void ExplodeParticleController::GetIntensity( float time, float &intensity ) {
	GetFloatValue( intensityKeys, time, intensity );
}

/*
================
ExplodeParticleController::AddIntensityKey
================
*/
// FUNCTION: STBC 0x004ce0c0
void ExplodeParticleController::AddIntensityKey( float time, float intensity ) {
	AddFloatKey( intensityKeys, time, intensity );
}

/*
================
ExplodeParticleController::RemoveIntensityKeyAt
================
*/
// FUNCTION: STBC 0x004ce0e0
void ExplodeParticleController::RemoveIntensityKeyAt( float time ) {
	RemoveFloatKey( intensityKeys, time );
}

/*
================
ExplodeParticleController::RemoveAllIntensityKeys
================
*/
// FUNCTION: STBC 0x004ce100
void ExplodeParticleController::RemoveAllIntensityKeys() {
	intensityKeys.RemoveAll();
}

/*
================
ExplodeParticleController::DetachEffect
================
*/
// FUNCTION: STBC 0x004ce110
void ExplodeParticleController::DetachEffect() {
	if ( light ) {
		light->DetachAllAffectedNodes();
		light->SetSwitch( false );
		light = NULL;
	}
	EmitterController::DetachEffect();
}

/*
================
ExplodeParticleController::AttachEffect

The light, if there is one, shines on the scene of the named set from the
emit position.
================
*/
// FUNCTION: STBC 0x004ce160
void ExplodeParticleController::AttachEffect( NiNode *parent ) {
	EmitterController::AttachEffect( parent );
	if ( sceneRootName && light ) {
		light->DetachAllAffectedNodes();
		SetClass *set = g_kSetManager.GetSet( sceneRootName );
		if ( set ) {
			light->AttachAffectedNode( set->GetSceneRoot() );
			set->SetSceneChanged( true );
		}
		light->SetTranslate( modelEmitPosition );
		light->Update( 0.0f );
	}
}

/*
================
ExplodeParticleController::CreateTarget
================
*/
// FUNCTION: STBC 0x004ce200
void ExplodeParticleController::CreateTarget( char *textureName ) {
	PointParticleController::CreateTarget( textureName );
}

/*
================
ExplodeParticleController::SetSceneRoot

Keeps a copy of the name of the set whose scene the light shines on.
================
*/
// FUNCTION: STBC 0x004ce210
void ExplodeParticleController::SetSceneRoot( char *setName ) {
	if ( setName != sceneRootName ) {
		if ( sceneRootName ) {
			delete [] sceneRootName;
			sceneRootName = NULL;
		}
		if ( setName ) {
			// MATCH-PENDING: R17, the single-use local `length` is shown by the register priorities alone: as one more candidate live in the copy's block it gives setName the 2 priority it needs over this (c2trace --why-retail), so retail's ebx/esi roles follow; no instruction of its own and no evidence shows it
			int length = strlen( setName );
			sceneRootName = new char[length + 1];
			strcpy( sceneRootName, setName );
		}
	}
}
