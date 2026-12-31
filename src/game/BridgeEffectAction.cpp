/*
===============================================================================

	BridgeEffectAction.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <windows.h>

#include "BridgeEffectAction.h"
#include "BridgeObjectClass.h"
#include "DebrisParticleController.h"
#include "EffectEmitterProperty.h"
#include "ExplodeEmitterProperty.h"
#include "ExplodeParticleController.h"
#include "SetClass.h"
#include "SmokeEmitterProperty.h"
#include "SparkEmitterProperty.h"
#include "SparkParticleController.h"
#include "NiTriBasedGeomData.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004dd0f0 _$E767
// FUNCTION: STBC 0x004dd110 _$E766

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004dbfd0 _$E36
// FUNCTION: STBC 0x004dbfe0 _$E33
// FUNCTION: STBC 0x004dbff0 _$E35
// FUNCTION: STBC 0x004dc000 _$E34
// FUNCTION: STBC 0x004dc010 _$E42
// FUNCTION: STBC 0x004dc020 _$E39
// FUNCTION: STBC 0x004dc030 _$E41
// FUNCTION: STBC 0x004dc040 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004dbc30 _$E554
// FUNCTION: STBC 0x004dbc40 _$E553
// FUNCTION: STBC 0x004dbc50 _$E558
// FUNCTION: STBC 0x004dbc60 _$E557
// FUNCTION: STBC 0x004dbc70 _$E562
// FUNCTION: STBC 0x004dbc80 _$E561
// FUNCTION: STBC 0x004dbc90 _$E566
// FUNCTION: STBC 0x004dbca0 _$E565
// FUNCTION: STBC 0x004dbcb0 _$E575
// FUNCTION: STBC 0x004dbcc0 _$E574
// FUNCTION: STBC 0x004dbcd0 _$E589
// FUNCTION: STBC 0x004dbce0 _$E588
// FUNCTION: STBC 0x004dbcf0 _$E593
// FUNCTION: STBC 0x004dbd00 _$E592
// FUNCTION: STBC 0x004dbd10 _$E597
// FUNCTION: STBC 0x004dbd20 _$E596
// FUNCTION: STBC 0x004dbd30 _$E600
// FUNCTION: STBC 0x004dbd40 _$E599
// FUNCTION: STBC 0x004dbd50 _$E603
// FUNCTION: STBC 0x004dbd60 _$E602
// FUNCTION: STBC 0x004dbd70 _$E607
// FUNCTION: STBC 0x004dbd80 _$E606
// FUNCTION: STBC 0x004dbd90 _$E611
// FUNCTION: STBC 0x004dbda0 _$E610
// FUNCTION: STBC 0x004dbdb0 _$E615
// FUNCTION: STBC 0x004dbdc0 _$E614
// FUNCTION: STBC 0x004dbdd0 _$E618
// FUNCTION: STBC 0x004dbde0 _$E617
// FUNCTION: STBC 0x004dbdf0 _$E621
// FUNCTION: STBC 0x004dbe00 _$E620
// FUNCTION: STBC 0x004dbe10 _$E624
// FUNCTION: STBC 0x004dbe20 _$E623
// FUNCTION: STBC 0x004dbe30 _$E627
// FUNCTION: STBC 0x004dbe40 _$E626
// FUNCTION: STBC 0x004dbe50 _$E630
// FUNCTION: STBC 0x004dbe60 _$E629
// FUNCTION: STBC 0x004dbe70 _$E633
// FUNCTION: STBC 0x004dbe80 _$E632
// FUNCTION: STBC 0x004dbe90 _$E641
// FUNCTION: STBC 0x004dbea0 _$E640
// FUNCTION: STBC 0x004dbeb0 _$E645
// FUNCTION: STBC 0x004dbec0 _$E644
// FUNCTION: STBC 0x004dbed0 _$E648
// FUNCTION: STBC 0x004dbee0 _$E647
// FUNCTION: STBC 0x004dbef0 _$E652
// FUNCTION: STBC 0x004dbf00 _$E651
// FUNCTION: STBC 0x004dbf10 _$E656
// FUNCTION: STBC 0x004dbf20 _$E655
// FUNCTION: STBC 0x004dbf30 _$E660
// FUNCTION: STBC 0x004dbf40 _$E659
// FUNCTION: STBC 0x004dbf50 _$E664
// FUNCTION: STBC 0x004dbf60 _$E663
// FUNCTION: STBC 0x004dbf70 _$E668
// FUNCTION: STBC 0x004dbf80 _$E667
// FUNCTION: STBC 0x004dbf90 _$E672
// FUNCTION: STBC 0x004dbfa0 _$E671
// FUNCTION: STBC 0x004dbfb0 _$E676
// FUNCTION: STBC 0x004dbfc0 _$E675
// FUNCTION: STBC 0x004dc050 _$E680
// FUNCTION: STBC 0x004dc060 _$E679
// FUNCTION: STBC 0x004dc070 _$E684
// FUNCTION: STBC 0x004dc080 _$E683
// FUNCTION: STBC 0x004dc090 _$E687
// FUNCTION: STBC 0x004dc0a0 _$E686
// FUNCTION: STBC 0x004dc0b0 _$E690
// FUNCTION: STBC 0x004dc0c0 _$E689
// FUNCTION: STBC 0x004dc0d0 _$E694
// FUNCTION: STBC 0x004dc0e0 _$E693
// FUNCTION: STBC 0x004dc0f0 _$E698
// FUNCTION: STBC 0x004dc100 _$E697
// FUNCTION: STBC 0x004dc110 _$E87
// FUNCTION: STBC 0x004dc120 _$E86
// FUNCTION: STBC 0x004dc130 _$E91
// FUNCTION: STBC 0x004dc140 _$E90
// FUNCTION: STBC 0x004dc150 _$E702
// FUNCTION: STBC 0x004dc160 _$E701
// FUNCTION: STBC 0x004dc170 _$E706
// FUNCTION: STBC 0x004dc180 _$E705
// FUNCTION: STBC 0x004dc190 _$E710
// FUNCTION: STBC 0x004dc1a0 _$E709
// FUNCTION: STBC 0x004dc1b0 _$E714
// FUNCTION: STBC 0x004dc1c0 _$E713
// FUNCTION: STBC 0x004dc1d0 _$E719
// FUNCTION: STBC 0x004dc1e0 _$E718
// FUNCTION: STBC 0x004dc1f0 _$E111
// FUNCTION: STBC 0x004dc200 _$E110
// FUNCTION: STBC 0x004dc210 _$E115
// FUNCTION: STBC 0x004dc220 _$E114
// FUNCTION: STBC 0x004dc230 _$E119
// FUNCTION: STBC 0x004dc240 _$E118
// FUNCTION: STBC 0x004dc250 _$E723
// FUNCTION: STBC 0x004dc260 _$E722
// FUNCTION: STBC 0x004dc270 _$E727
// FUNCTION: STBC 0x004dc280 _$E726
// FUNCTION: STBC 0x004dc290 _$E123
// FUNCTION: STBC 0x004dc2a0 _$E122
// FUNCTION: STBC 0x004dc2b0 _$E730
// FUNCTION: STBC 0x004dc2c0 _$E729
// FUNCTION: STBC 0x004dc2d0 _$E733
// FUNCTION: STBC 0x004dc2e0 _$E732
// FUNCTION: STBC 0x004dc2f0 _$E129
// FUNCTION: STBC 0x004dc300 _$E128
// FUNCTION: STBC 0x004dc310 _$E737
// FUNCTION: STBC 0x004dc320 _$E736
// FUNCTION: STBC 0x004dc330 _$E741
// FUNCTION: STBC 0x004dc340 _$E740
// FUNCTION: STBC 0x004dc350 _$E140
// FUNCTION: STBC 0x004dc360 _$E139
// FUNCTION: STBC 0x004dc370 _$E154
// FUNCTION: STBC 0x004dc380 _$E153
// FUNCTION: STBC 0x004dc390 _$E159
// FUNCTION: STBC 0x004dc3a0 _$E158
// FUNCTION: STBC 0x004dc3b0 _$E168
// FUNCTION: STBC 0x004dc3c0 _$E167
// FUNCTION: STBC 0x004dc3d0 _$E172
// FUNCTION: STBC 0x004dc3e0 _$E171
// FUNCTION: STBC 0x004dc3f0 _$E179
// FUNCTION: STBC 0x004dc400 _$E178
// FUNCTION: STBC 0x004dc410 _$E186
// FUNCTION: STBC 0x004dc420 _$E185
// FUNCTION: STBC 0x004dc430 _$E196
// FUNCTION: STBC 0x004dc440 _$E195
// FUNCTION: STBC 0x004dc450 _$E200
// FUNCTION: STBC 0x004dc460 _$E199
// FUNCTION: STBC 0x004dc470 _$E205
// FUNCTION: STBC 0x004dc480 _$E204
// FUNCTION: STBC 0x004dc490 _$E210
// FUNCTION: STBC 0x004dc4a0 _$E209
// FUNCTION: STBC 0x004dc4b0 _$E219
// FUNCTION: STBC 0x004dc4c0 _$E218
// FUNCTION: STBC 0x004dc9d0 _$E223
// FUNCTION: STBC 0x004dc9e0 _$E222
// FUNCTION: STBC 0x004dcab0 _$E230
// FUNCTION: STBC 0x004dcac0 _$E229
// FUNCTION: STBC 0x004dcad0 _$E234
// FUNCTION: STBC 0x004dcae0 _$E233
// FUNCTION: STBC 0x004dcaf0 _$E240
// FUNCTION: STBC 0x004dcb00 _$E239
// FUNCTION: STBC 0x004dcb10 _$E244
// FUNCTION: STBC 0x004dcb20 _$E243
// FUNCTION: STBC 0x004dcb30 _$E248
// FUNCTION: STBC 0x004dcb40 _$E247
// FUNCTION: STBC 0x004dcb50 _$E252
// FUNCTION: STBC 0x004dcb60 _$E251
// FUNCTION: STBC 0x004dcb70 _$E256
// FUNCTION: STBC 0x004dcb80 _$E255
// FUNCTION: STBC 0x004dcb90 _$E260
// FUNCTION: STBC 0x004dcba0 _$E259
// FUNCTION: STBC 0x004dcbb0 _$E264
// FUNCTION: STBC 0x004dcbc0 _$E263
// FUNCTION: STBC 0x004dcbd0 _$E268
// FUNCTION: STBC 0x004dcbe0 _$E267
// FUNCTION: STBC 0x004dcbf0 _$E272
// FUNCTION: STBC 0x004dcc00 _$E271
// FUNCTION: STBC 0x004dcc10 _$E276
// FUNCTION: STBC 0x004dcc20 _$E275
// FUNCTION: STBC 0x004dcc30 _$E281
// FUNCTION: STBC 0x004dcc40 _$E280
// FUNCTION: STBC 0x004dcc50 _$E286
// FUNCTION: STBC 0x004dcc60 _$E285
// FUNCTION: STBC 0x004dcc70 _$E290
// FUNCTION: STBC 0x004dcc80 _$E289
// FUNCTION: STBC 0x004dcc90 _$E295
// FUNCTION: STBC 0x004dcca0 _$E294
// FUNCTION: STBC 0x004dccb0 _$E299
// FUNCTION: STBC 0x004dccc0 _$E298
// FUNCTION: STBC 0x004dccd0 _$E303
// FUNCTION: STBC 0x004dcce0 _$E302
// FUNCTION: STBC 0x004dccf0 _$E307
// FUNCTION: STBC 0x004dcd00 _$E306
// FUNCTION: STBC 0x004dcd10 _$E311
// FUNCTION: STBC 0x004dcd20 _$E310
// FUNCTION: STBC 0x004dcd30 _$E316
// FUNCTION: STBC 0x004dcd40 _$E315
// FUNCTION: STBC 0x004dcd50 _$E320
// FUNCTION: STBC 0x004dcd60 _$E319
// FUNCTION: STBC 0x004dcd70 _$E324
// FUNCTION: STBC 0x004dcd80 _$E323
// FUNCTION: STBC 0x004dcd90 _$E328
// FUNCTION: STBC 0x004dcda0 _$E327
// FUNCTION: STBC 0x004dcdb0 _$E334
// FUNCTION: STBC 0x004dcdc0 _$E333
// FUNCTION: STBC 0x004dcdd0 _$E339
// FUNCTION: STBC 0x004dcde0 _$E338
// FUNCTION: STBC 0x004dcdf0 _$E344
// FUNCTION: STBC 0x004dce00 _$E343
// FUNCTION: STBC 0x004dce10 _$E348
// FUNCTION: STBC 0x004dce20 _$E347
// FUNCTION: STBC 0x004dce30 _$E353
// FUNCTION: STBC 0x004dce40 _$E352
// FUNCTION: STBC 0x004dce50 _$E357
// FUNCTION: STBC 0x004dce60 _$E356
// FUNCTION: STBC 0x004dce70 _$E361
// FUNCTION: STBC 0x004dce80 _$E360
// FUNCTION: STBC 0x004dce90 _$E366
// FUNCTION: STBC 0x004dcea0 _$E365
// FUNCTION: STBC 0x004dceb0 _$E370
// FUNCTION: STBC 0x004dcec0 _$E369
// FUNCTION: STBC 0x004dced0 _$E375
// FUNCTION: STBC 0x004dcee0 _$E374
// FUNCTION: STBC 0x004dcef0 _$E379
// FUNCTION: STBC 0x004dcf00 _$E378
// FUNCTION: STBC 0x004dcf10 _$E383
// FUNCTION: STBC 0x004dcf20 _$E382
// FUNCTION: STBC 0x004dcf30 _$E388
// FUNCTION: STBC 0x004dcf40 _$E387
// FUNCTION: STBC 0x004dcf50 _$E393
// FUNCTION: STBC 0x004dcf60 _$E392
// FUNCTION: STBC 0x004dcf70 _$E397
// FUNCTION: STBC 0x004dcf80 _$E396
// FUNCTION: STBC 0x004dcf90 _$E401
// FUNCTION: STBC 0x004dcfa0 _$E400
// FUNCTION: STBC 0x004dcfb0 _$E406
// FUNCTION: STBC 0x004dcfc0 _$E405
// FUNCTION: STBC 0x004dcfd0 _$E410
// FUNCTION: STBC 0x004dcfe0 _$E409
// FUNCTION: STBC 0x004dcff0 _$E414
// FUNCTION: STBC 0x004dd000 _$E413
// FUNCTION: STBC 0x004dd010 _$E418
// FUNCTION: STBC 0x004dd020 _$E417
// FUNCTION: STBC 0x004dd030 _$E422
// FUNCTION: STBC 0x004dd040 _$E421
// FUNCTION: STBC 0x004dd050 _$E431
// FUNCTION: STBC 0x004dd060 _$E430
// FUNCTION: STBC 0x004dd070 _$E436
// FUNCTION: STBC 0x004dd080 _$E435
// FUNCTION: STBC 0x004dd090 _$E440
// FUNCTION: STBC 0x004dd0a0 _$E439
// FUNCTION: STBC 0x004dd0b0 _$E445
// FUNCTION: STBC 0x004dd0c0 _$E444
// FUNCTION: STBC 0x004dd0d0 _$E450
// FUNCTION: STBC 0x004dd0e0 _$E449
// FUNCTION: STBC 0x004dd120 _$E520
// FUNCTION: STBC 0x004dd130 _$E519
// FUNCTION: STBC 0x004dd140 _$E525
// FUNCTION: STBC 0x004dd150 _$E524
// FUNCTION: STBC 0x004dd160 _$E529
// FUNCTION: STBC 0x004dd170 _$E528

/*
================
BridgeEffectAction::Create
================
*/
// FUNCTION: STBC 0x004dc4d0
BridgeEffectAction *BridgeEffectAction::Create( float lifeTime, float emitLife, float emitFrequency, BridgeObjectClass *bridgeObject, char *hardpointName, char *textureName ) {
	return new BridgeEffectAction( EFFECT_POINT, lifeTime, emitLife, emitFrequency, bridgeObject, hardpointName, textureName );
}

/*
================
BridgeEffectAction::CreateSmoke
================
*/
// FUNCTION: STBC 0x004dc520
BridgeEffectAction *BridgeEffectAction::CreateSmoke( float lifeTime, float emitLife, float emitFrequency, BridgeObjectClass *bridgeObject, char *hardpointName, char *textureName ) {
	return new BridgeEffectAction( EFFECT_SMOKE, lifeTime, emitLife, emitFrequency, bridgeObject, hardpointName, textureName );
}

/*
================
BridgeEffectAction::CreateSparks
================
*/
// FUNCTION: STBC 0x004dc570
BridgeEffectAction *BridgeEffectAction::CreateSparks( float lifeTime, float emitLife, float emitFrequency, BridgeObjectClass *bridgeObject, char *hardpointName, char *textureName ) {
	return new BridgeEffectAction( EFFECT_SPARKS, lifeTime, emitLife, emitFrequency, bridgeObject, hardpointName, textureName );
}

/*
================
BridgeEffectAction::CreateExplosion
================
*/
// FUNCTION: STBC 0x004dc5c0
BridgeEffectAction *BridgeEffectAction::CreateExplosion( float lifeTime, float emitLife, float emitFrequency, BridgeObjectClass *bridgeObject, char *hardpointName, char *textureName ) {
	return new BridgeEffectAction( EFFECT_EXPLOSION, lifeTime, emitLife, emitFrequency, bridgeObject, hardpointName, textureName );
}

/*
================
BridgeEffectAction::CreateDebris
================
*/
// FUNCTION: STBC 0x004dc610
BridgeEffectAction *BridgeEffectAction::CreateDebris( float lifeTime, float emitLife, float emitFrequency, BridgeObjectClass *bridgeObject, char *hardpointName, char *textureName ) {
	return new BridgeEffectAction( EFFECT_DEBRIS, lifeTime, emitLife, emitFrequency, bridgeObject, hardpointName, textureName );
}

/*
================
BridgeEffectAction::BridgeEffectAction

Builds the controller of the effect type and attaches it at the bridge
object's emitter hardpoint. Without a bridge object or a texture the
action has no controller.
================
*/
// FUNCTION: STBC 0x004dc660
BridgeEffectAction::BridgeEffectAction( int type, float lifeTime, float emitLife, float emitFrequency, BridgeObjectClass *bridgeObject, char *hardpointName_, char *textureName ) : EffectAction( NULL ), hardpointName( NULL ) {
	if ( bridgeObject && textureName ) {
		switch ( type ) {
		case EFFECT_POINT:
			controller = PointParticleController::Create( lifeTime, emitLife, emitFrequency );
			hardpointName = bridgeObject->CreateEffect( NiDynamicCast( PointParticleController, controller ), CT_EFFECT_EMITTER_PROPERTY, textureName, hardpointName_ );
			break;
		case EFFECT_SMOKE:
			controller = PointParticleController::Create( lifeTime, emitLife, emitFrequency );
			hardpointName = bridgeObject->CreateEffect( NiDynamicCast( PointParticleController, controller ), CT_SMOKE_EMITTER_PROPERTY, textureName, hardpointName_ );
			break;
		case EFFECT_SPARKS:
			controller = SparkParticleController::Create( lifeTime, emitLife, emitFrequency );
			hardpointName = bridgeObject->CreateEffect( NiDynamicCast( PointParticleController, controller ), CT_SPARK_EMITTER_PROPERTY, textureName, hardpointName_ );
			break;
		case EFFECT_EXPLOSION: {
			controller = ExplodeParticleController::Create( lifeTime, emitLife, emitFrequency );
			SetClass *set = bridgeObject->GetContainingSet();
			NiDynamicCast( ExplodeParticleController, controller )->SetSceneRoot( set->GetName() );
			hardpointName = bridgeObject->CreateEffect( NiDynamicCast( PointParticleController, controller ), CT_EXPLODE_EMITTER_PROPERTY, textureName, hardpointName_ );
			break;
		}
		case EFFECT_DEBRIS:
			controller = DebrisParticleController::Create( lifeTime, emitLife, emitFrequency );
			hardpointName = bridgeObject->CreateEffect( NiDynamicCast( PointParticleController, controller ), CT_EXPLODE_EMITTER_PROPERTY, textureName, hardpointName_ );
			break;
		}
	}
}

/*
================
BridgeEffectAction::~BridgeEffectAction
================
*/
// FUNCTION: STBC 0x004dc9b0
// FUNCTION: STBC 0x004dc980 ??_GBridgeEffectAction@@UAEPAXI@Z
BridgeEffectAction::~BridgeEffectAction( void ) {
	delete [] hardpointName;
}

/*
================
BridgeEffectAction::GetController
================
*/
// FUNCTION: STBC 0x004dc9f0
EmitterController *BridgeEffectAction::GetController( void ) {
	return NiDynamicCast( EmitterController, controller );
}

/*
================
BridgeEffectAction::GetSparkController
================
*/
// FUNCTION: STBC 0x004dca30
SparkParticleController *BridgeEffectAction::GetSparkController( void ) {
	return NiDynamicCast( SparkParticleController, controller );
}

/*
================
BridgeEffectAction::GetExplosionController
================
*/
// FUNCTION: STBC 0x004dca70
ExplodeParticleController *BridgeEffectAction::GetExplosionController( void ) {
	return NiDynamicCast( ExplodeParticleController, controller );
}
