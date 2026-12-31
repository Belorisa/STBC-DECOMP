/*
===============================================================================

	ExplodeParticleController.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "ExplodeParticleController.h"
#include "NiNode.h"
#include "SetClass.h"
#include "SetManager.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004cea60 _$E773
// FUNCTION: STBC 0x004cea80 _$E772

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004cd870 _$E36
// FUNCTION: STBC 0x004cd880 _$E33
// FUNCTION: STBC 0x004cd890 _$E35
// FUNCTION: STBC 0x004cd8a0 _$E34
// FUNCTION: STBC 0x004cd8d0 _$E42
// FUNCTION: STBC 0x004cd8e0 _$E39
// FUNCTION: STBC 0x004cd8f0 _$E41
// FUNCTION: STBC 0x004cd900 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004cd470 _$E550
// FUNCTION: STBC 0x004cd480 _$E549
// FUNCTION: STBC 0x004cd490 _$E554
// FUNCTION: STBC 0x004cd4a0 _$E553
// FUNCTION: STBC 0x004cd4b0 _$E558
// FUNCTION: STBC 0x004cd4c0 _$E557
// FUNCTION: STBC 0x004cd4d0 _$E562
// FUNCTION: STBC 0x004cd4e0 _$E561
// FUNCTION: STBC 0x004cd4f0 _$E571
// FUNCTION: STBC 0x004cd500 _$E570
// FUNCTION: STBC 0x004cd510 _$E585
// FUNCTION: STBC 0x004cd520 _$E584
// FUNCTION: STBC 0x004cd530 _$E589
// FUNCTION: STBC 0x004cd540 _$E588
// FUNCTION: STBC 0x004cd550 _$E593
// FUNCTION: STBC 0x004cd560 _$E592
// FUNCTION: STBC 0x004cd570 _$E596
// FUNCTION: STBC 0x004cd580 _$E595
// FUNCTION: STBC 0x004cd590 _$E599
// FUNCTION: STBC 0x004cd5a0 _$E598
// FUNCTION: STBC 0x004cd5b0 _$E603
// FUNCTION: STBC 0x004cd5c0 _$E602
// FUNCTION: STBC 0x004cd5d0 _$E607
// FUNCTION: STBC 0x004cd5e0 _$E606
// FUNCTION: STBC 0x004cd5f0 _$E611
// FUNCTION: STBC 0x004cd600 _$E610
// FUNCTION: STBC 0x004cd610 _$E614
// FUNCTION: STBC 0x004cd620 _$E613
// FUNCTION: STBC 0x004cd630 _$E617
// FUNCTION: STBC 0x004cd640 _$E616
// FUNCTION: STBC 0x004cd650 _$E620
// FUNCTION: STBC 0x004cd660 _$E619
// FUNCTION: STBC 0x004cd670 _$E623
// FUNCTION: STBC 0x004cd680 _$E622
// FUNCTION: STBC 0x004cd690 _$E626
// FUNCTION: STBC 0x004cd6a0 _$E625
// FUNCTION: STBC 0x004cd6b0 _$E629
// FUNCTION: STBC 0x004cd6c0 _$E628
// FUNCTION: STBC 0x004cd6d0 _$E637
// FUNCTION: STBC 0x004cd6e0 _$E636
// FUNCTION: STBC 0x004cd6f0 _$E641
// FUNCTION: STBC 0x004cd700 _$E640
// FUNCTION: STBC 0x004cd710 _$E644
// FUNCTION: STBC 0x004cd720 _$E643
// FUNCTION: STBC 0x004cd730 _$E648
// FUNCTION: STBC 0x004cd740 _$E647
// FUNCTION: STBC 0x004cd750 _$E652
// FUNCTION: STBC 0x004cd760 _$E651
// FUNCTION: STBC 0x004cd770 _$E656
// FUNCTION: STBC 0x004cd780 _$E655
// FUNCTION: STBC 0x004cd790 _$E660
// FUNCTION: STBC 0x004cd7a0 _$E659
// FUNCTION: STBC 0x004cd7b0 _$E664
// FUNCTION: STBC 0x004cd7c0 _$E663
// FUNCTION: STBC 0x004cd7d0 _$E668
// FUNCTION: STBC 0x004cd7e0 _$E667
// FUNCTION: STBC 0x004cd7f0 _$E672
// FUNCTION: STBC 0x004cd800 _$E671
// FUNCTION: STBC 0x004cd810 _$E676
// FUNCTION: STBC 0x004cd820 _$E675
// FUNCTION: STBC 0x004cd830 _$E680
// FUNCTION: STBC 0x004cd840 _$E679
// FUNCTION: STBC 0x004cd850 _$E683
// FUNCTION: STBC 0x004cd860 _$E682
// FUNCTION: STBC 0x004cd8b0 _$E686
// FUNCTION: STBC 0x004cd8c0 _$E685
// FUNCTION: STBC 0x004cd910 _$E690
// FUNCTION: STBC 0x004cd920 _$E689
// FUNCTION: STBC 0x004cd930 _$E694
// FUNCTION: STBC 0x004cd940 _$E693
// FUNCTION: STBC 0x004cd950 _$E698
// FUNCTION: STBC 0x004cd960 _$E697
// FUNCTION: STBC 0x004cd970 _$E702
// FUNCTION: STBC 0x004cd980 _$E701
// FUNCTION: STBC 0x004cd990 _$E706
// FUNCTION: STBC 0x004cd9a0 _$E705
// FUNCTION: STBC 0x004cd9b0 _$E87
// FUNCTION: STBC 0x004cd9c0 _$E86
// FUNCTION: STBC 0x004cd9d0 _$E91
// FUNCTION: STBC 0x004cd9e0 _$E90
// FUNCTION: STBC 0x004cd9f0 _$E710
// FUNCTION: STBC 0x004cda00 _$E709
// FUNCTION: STBC 0x004cda10 _$E715
// FUNCTION: STBC 0x004cda20 _$E714
// FUNCTION: STBC 0x004cda30 _$E719
// FUNCTION: STBC 0x004cda40 _$E718
// FUNCTION: STBC 0x004cda50 _$E723
// FUNCTION: STBC 0x004cda60 _$E722
// FUNCTION: STBC 0x004cda70 _$E111
// FUNCTION: STBC 0x004cda80 _$E110
// FUNCTION: STBC 0x004cda90 _$E726
// FUNCTION: STBC 0x004cdaa0 _$E725
// FUNCTION: STBC 0x004cdab0 _$E729
// FUNCTION: STBC 0x004cdac0 _$E728
// FUNCTION: STBC 0x004cdad0 _$E115
// FUNCTION: STBC 0x004cdae0 _$E114
// FUNCTION: STBC 0x004cdaf0 _$E733
// FUNCTION: STBC 0x004cdb00 _$E732
// FUNCTION: STBC 0x004cdb10 _$E119
// FUNCTION: STBC 0x004cdb20 _$E118
// FUNCTION: STBC 0x004cdb30 _$E737
// FUNCTION: STBC 0x004cdb40 _$E736
// FUNCTION: STBC 0x004cdb50 _$E123
// FUNCTION: STBC 0x004cdb60 _$E122
// FUNCTION: STBC 0x004cdb70 _$E129
// FUNCTION: STBC 0x004cdb80 _$E128
// FUNCTION: STBC 0x004ce280 _$E140
// FUNCTION: STBC 0x004ce290 _$E139
// FUNCTION: STBC 0x004ce2a0 _$E154
// FUNCTION: STBC 0x004ce2b0 _$E153
// FUNCTION: STBC 0x004ce2c0 _$E159
// FUNCTION: STBC 0x004ce2d0 _$E158
// FUNCTION: STBC 0x004ce2e0 _$E168
// FUNCTION: STBC 0x004ce2f0 _$E167
// FUNCTION: STBC 0x004ce300 _$E172
// FUNCTION: STBC 0x004ce310 _$E171
// FUNCTION: STBC 0x004ce320 _$E179
// FUNCTION: STBC 0x004ce330 _$E178
// FUNCTION: STBC 0x004ce340 _$E186
// FUNCTION: STBC 0x004ce350 _$E185
// FUNCTION: STBC 0x004ce360 _$E196
// FUNCTION: STBC 0x004ce370 _$E195
// FUNCTION: STBC 0x004ce380 _$E200
// FUNCTION: STBC 0x004ce390 _$E199
// FUNCTION: STBC 0x004ce3a0 _$E205
// FUNCTION: STBC 0x004ce3b0 _$E204
// FUNCTION: STBC 0x004ce3c0 _$E210
// FUNCTION: STBC 0x004ce3d0 _$E209
// FUNCTION: STBC 0x004ce3e0 _$E219
// FUNCTION: STBC 0x004ce3f0 _$E218
// FUNCTION: STBC 0x004ce400 _$E223
// FUNCTION: STBC 0x004ce410 _$E222
// FUNCTION: STBC 0x004ce420 _$E230
// FUNCTION: STBC 0x004ce430 _$E229
// FUNCTION: STBC 0x004ce440 _$E234
// FUNCTION: STBC 0x004ce450 _$E233
// FUNCTION: STBC 0x004ce460 _$E240
// FUNCTION: STBC 0x004ce470 _$E239
// FUNCTION: STBC 0x004ce480 _$E244
// FUNCTION: STBC 0x004ce490 _$E243
// FUNCTION: STBC 0x004ce4a0 _$E248
// FUNCTION: STBC 0x004ce4b0 _$E247
// FUNCTION: STBC 0x004ce4c0 _$E252
// FUNCTION: STBC 0x004ce4d0 _$E251
// FUNCTION: STBC 0x004ce4e0 _$E256
// FUNCTION: STBC 0x004ce4f0 _$E255
// FUNCTION: STBC 0x004ce500 _$E260
// FUNCTION: STBC 0x004ce510 _$E259
// FUNCTION: STBC 0x004ce520 _$E264
// FUNCTION: STBC 0x004ce530 _$E263
// FUNCTION: STBC 0x004ce540 _$E268
// FUNCTION: STBC 0x004ce550 _$E267
// FUNCTION: STBC 0x004ce560 _$E272
// FUNCTION: STBC 0x004ce570 _$E271
// FUNCTION: STBC 0x004ce580 _$E276
// FUNCTION: STBC 0x004ce590 _$E275
// FUNCTION: STBC 0x004ce5a0 _$E281
// FUNCTION: STBC 0x004ce5b0 _$E280
// FUNCTION: STBC 0x004ce5c0 _$E286
// FUNCTION: STBC 0x004ce5d0 _$E285
// FUNCTION: STBC 0x004ce5e0 _$E290
// FUNCTION: STBC 0x004ce5f0 _$E289
// FUNCTION: STBC 0x004ce600 _$E295
// FUNCTION: STBC 0x004ce610 _$E294
// FUNCTION: STBC 0x004ce620 _$E299
// FUNCTION: STBC 0x004ce630 _$E298
// FUNCTION: STBC 0x004ce640 _$E303
// FUNCTION: STBC 0x004ce650 _$E302
// FUNCTION: STBC 0x004ce660 _$E307
// FUNCTION: STBC 0x004ce670 _$E306
// FUNCTION: STBC 0x004ce680 _$E311
// FUNCTION: STBC 0x004ce690 _$E310
// FUNCTION: STBC 0x004ce6a0 _$E316
// FUNCTION: STBC 0x004ce6b0 _$E315
// FUNCTION: STBC 0x004ce6c0 _$E320
// FUNCTION: STBC 0x004ce6d0 _$E319
// FUNCTION: STBC 0x004ce6e0 _$E324
// FUNCTION: STBC 0x004ce6f0 _$E323
// FUNCTION: STBC 0x004ce700 _$E328
// FUNCTION: STBC 0x004ce710 _$E327
// FUNCTION: STBC 0x004ce720 _$E334
// FUNCTION: STBC 0x004ce730 _$E333
// FUNCTION: STBC 0x004ce740 _$E339
// FUNCTION: STBC 0x004ce750 _$E338
// FUNCTION: STBC 0x004ce760 _$E344
// FUNCTION: STBC 0x004ce770 _$E343
// FUNCTION: STBC 0x004ce780 _$E348
// FUNCTION: STBC 0x004ce790 _$E347
// FUNCTION: STBC 0x004ce7a0 _$E353
// FUNCTION: STBC 0x004ce7b0 _$E352
// FUNCTION: STBC 0x004ce7c0 _$E357
// FUNCTION: STBC 0x004ce7d0 _$E356
// FUNCTION: STBC 0x004ce7e0 _$E361
// FUNCTION: STBC 0x004ce7f0 _$E360
// FUNCTION: STBC 0x004ce800 _$E366
// FUNCTION: STBC 0x004ce810 _$E365
// FUNCTION: STBC 0x004ce820 _$E370
// FUNCTION: STBC 0x004ce830 _$E369
// FUNCTION: STBC 0x004ce840 _$E375
// FUNCTION: STBC 0x004ce850 _$E374
// FUNCTION: STBC 0x004ce860 _$E379
// FUNCTION: STBC 0x004ce870 _$E378
// FUNCTION: STBC 0x004ce880 _$E383
// FUNCTION: STBC 0x004ce890 _$E382
// FUNCTION: STBC 0x004ce8a0 _$E388
// FUNCTION: STBC 0x004ce8b0 _$E387
// FUNCTION: STBC 0x004ce8c0 _$E393
// FUNCTION: STBC 0x004ce8d0 _$E392
// FUNCTION: STBC 0x004ce8e0 _$E397
// FUNCTION: STBC 0x004ce8f0 _$E396
// FUNCTION: STBC 0x004ce900 _$E401
// FUNCTION: STBC 0x004ce910 _$E400
// FUNCTION: STBC 0x004ce920 _$E406
// FUNCTION: STBC 0x004ce930 _$E405
// FUNCTION: STBC 0x004ce940 _$E410
// FUNCTION: STBC 0x004ce950 _$E409
// FUNCTION: STBC 0x004ce960 _$E414
// FUNCTION: STBC 0x004ce970 _$E413
// FUNCTION: STBC 0x004ce980 _$E418
// FUNCTION: STBC 0x004ce990 _$E417
// FUNCTION: STBC 0x004ce9a0 _$E422
// FUNCTION: STBC 0x004ce9b0 _$E421
// FUNCTION: STBC 0x004ce9c0 _$E431
// FUNCTION: STBC 0x004ce9d0 _$E430
// FUNCTION: STBC 0x004ce9e0 _$E436
// FUNCTION: STBC 0x004ce9f0 _$E435
// FUNCTION: STBC 0x004cea00 _$E440
// FUNCTION: STBC 0x004cea10 _$E439
// FUNCTION: STBC 0x004cea20 _$E445
// FUNCTION: STBC 0x004cea30 _$E444
// FUNCTION: STBC 0x004cea40 _$E450
// FUNCTION: STBC 0x004cea50 _$E449
// FUNCTION: STBC 0x004cea90 _$E520
// FUNCTION: STBC 0x004ceaa0 _$E519
// FUNCTION: STBC 0x004ceab0 _$E525
// FUNCTION: STBC 0x004ceac0 _$E524
// FUNCTION: STBC 0x004cead0 _$E529
// FUNCTION: STBC 0x004ceae0 _$E528

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004cdb90 _$E755
// FUNCTION: STBC 0x004cdba0 _$E751
// FUNCTION: STBC 0x004cdbc0 _$E754
// FUNCTION: STBC 0x004cdbd0 _$E752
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
// FUNCTION: STBC 0x004cdc40 _$E761
// FUNCTION: STBC 0x004cdc50 _$E757
// FUNCTION: STBC 0x004cdc60 _$E760
// FUNCTION: STBC 0x004cdc70 _$E758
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
