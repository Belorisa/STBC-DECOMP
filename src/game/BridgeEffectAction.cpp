/*
===============================================================================

	BridgeEffectAction.cpp

===============================================================================
*/

#include <iostream>
#include <windows.h>

// <windows.h>'s ANSI/wide macro would rename TGObject's method.
#undef GetClassName

#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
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
// FUNCTION: STBC 0x004dd0f0 _$E666
// FUNCTION: STBC 0x004dd110 _$E665

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004dbfd0 _$E32
// FUNCTION: STBC 0x004dbfe0 _$E29
// FUNCTION: STBC 0x004dbff0 _$E31
// FUNCTION: STBC 0x004dc000 _$E30
// FUNCTION: STBC 0x004dc010 _$E38
// FUNCTION: STBC 0x004dc020 _$E35
// FUNCTION: STBC 0x004dc030 _$E37
// FUNCTION: STBC 0x004dc040 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004dbc30 _$E457
// FUNCTION: STBC 0x004dbc40 _$E456
// FUNCTION: STBC 0x004dbc50 _$E461
// FUNCTION: STBC 0x004dbc60 _$E460
// FUNCTION: STBC 0x004dbc70 _$E465
// FUNCTION: STBC 0x004dbc80 _$E464
// FUNCTION: STBC 0x004dbc90 _$E469
// FUNCTION: STBC 0x004dbca0 _$E468
// FUNCTION: STBC 0x004dbcb0 _$E478
// FUNCTION: STBC 0x004dbcc0 _$E477
// FUNCTION: STBC 0x004dbcd0 _$E492
// FUNCTION: STBC 0x004dbce0 _$E491
// FUNCTION: STBC 0x004dbcf0 _$E496
// FUNCTION: STBC 0x004dbd00 _$E495
// FUNCTION: STBC 0x004dbd10 _$E500
// FUNCTION: STBC 0x004dbd20 _$E499
// FUNCTION: STBC 0x004dbd30 _$E503
// FUNCTION: STBC 0x004dbd40 _$E502
// FUNCTION: STBC 0x004dbd50 _$E506
// FUNCTION: STBC 0x004dbd60 _$E505
// FUNCTION: STBC 0x004dbd70 _$E510
// FUNCTION: STBC 0x004dbd80 _$E509
// FUNCTION: STBC 0x004dbd90 _$E514
// FUNCTION: STBC 0x004dbda0 _$E513
// FUNCTION: STBC 0x004dbdb0 _$E518
// FUNCTION: STBC 0x004dbdc0 _$E517
// FUNCTION: STBC 0x004dbdd0 _$E521
// FUNCTION: STBC 0x004dbde0 _$E520
// FUNCTION: STBC 0x004dbdf0 _$E524
// FUNCTION: STBC 0x004dbe00 _$E523
// FUNCTION: STBC 0x004dbe10 _$E527
// FUNCTION: STBC 0x004dbe20 _$E526
// FUNCTION: STBC 0x004dbe30 _$E530
// FUNCTION: STBC 0x004dbe40 _$E529
// FUNCTION: STBC 0x004dbe50 _$E533
// FUNCTION: STBC 0x004dbe60 _$E532
// FUNCTION: STBC 0x004dbe70 _$E536
// FUNCTION: STBC 0x004dbe80 _$E535
// FUNCTION: STBC 0x004dbe90 _$E544
// FUNCTION: STBC 0x004dbea0 _$E543
// FUNCTION: STBC 0x004dbeb0 _$E548
// FUNCTION: STBC 0x004dbec0 _$E547
// FUNCTION: STBC 0x004dbed0 _$E551
// FUNCTION: STBC 0x004dbee0 _$E550
// FUNCTION: STBC 0x004dbef0 _$E555
// FUNCTION: STBC 0x004dbf00 _$E554
// FUNCTION: STBC 0x004dbf10 _$E559
// FUNCTION: STBC 0x004dbf20 _$E558
// FUNCTION: STBC 0x004dbf30 _$E563
// FUNCTION: STBC 0x004dbf40 _$E562
// FUNCTION: STBC 0x004dbf50 _$E567
// FUNCTION: STBC 0x004dbf60 _$E566
// FUNCTION: STBC 0x004dbf70 _$E571
// FUNCTION: STBC 0x004dbf80 _$E570
// FUNCTION: STBC 0x004dbf90 _$E575
// FUNCTION: STBC 0x004dbfa0 _$E574
// FUNCTION: STBC 0x004dbfb0 _$E579
// FUNCTION: STBC 0x004dbfc0 _$E578
// FUNCTION: STBC 0x004dc050 _$E583
// FUNCTION: STBC 0x004dc060 _$E582
// FUNCTION: STBC 0x004dc070 _$E587
// FUNCTION: STBC 0x004dc080 _$E586
// FUNCTION: STBC 0x004dc090 _$E590
// FUNCTION: STBC 0x004dc0a0 _$E589
// FUNCTION: STBC 0x004dc0b0 _$E593
// FUNCTION: STBC 0x004dc0c0 _$E592
// FUNCTION: STBC 0x004dc0d0 _$E597
// FUNCTION: STBC 0x004dc0e0 _$E596
// FUNCTION: STBC 0x004dc0f0 _$E601
// FUNCTION: STBC 0x004dc100 _$E600
// FUNCTION: STBC 0x004dc110 _$E68
// FUNCTION: STBC 0x004dc120 _$E67
// FUNCTION: STBC 0x004dc130 _$E72
// FUNCTION: STBC 0x004dc140 _$E71
// FUNCTION: STBC 0x004dc150 _$E605
// FUNCTION: STBC 0x004dc160 _$E604
// FUNCTION: STBC 0x004dc170 _$E609
// FUNCTION: STBC 0x004dc180 _$E608
// FUNCTION: STBC 0x004dc190 _$E613
// FUNCTION: STBC 0x004dc1a0 _$E612
// FUNCTION: STBC 0x004dc1b0 _$E617
// FUNCTION: STBC 0x004dc1c0 _$E616
// FUNCTION: STBC 0x004dc1d0 _$E622
// FUNCTION: STBC 0x004dc1e0 _$E621
// FUNCTION: STBC 0x004dc1f0 _$E76
// FUNCTION: STBC 0x004dc200 _$E75
// FUNCTION: STBC 0x004dc210 _$E80
// FUNCTION: STBC 0x004dc220 _$E79
// FUNCTION: STBC 0x004dc230 _$E84
// FUNCTION: STBC 0x004dc240 _$E83
// FUNCTION: STBC 0x004dc250 _$E626
// FUNCTION: STBC 0x004dc260 _$E625
// FUNCTION: STBC 0x004dc270 _$E630
// FUNCTION: STBC 0x004dc280 _$E629
// FUNCTION: STBC 0x004dc290 _$E88
// FUNCTION: STBC 0x004dc2a0 _$E87
// FUNCTION: STBC 0x004dc2b0 _$E633
// FUNCTION: STBC 0x004dc2c0 _$E632
// FUNCTION: STBC 0x004dc2d0 _$E636
// FUNCTION: STBC 0x004dc2e0 _$E635
// FUNCTION: STBC 0x004dc2f0 _$E110
// FUNCTION: STBC 0x004dc300 _$E109
// FUNCTION: STBC 0x004dc310 _$E640
// FUNCTION: STBC 0x004dc320 _$E639
// FUNCTION: STBC 0x004dc330 _$E644
// FUNCTION: STBC 0x004dc340 _$E643
// FUNCTION: STBC 0x004dc350 _$E117
// FUNCTION: STBC 0x004dc360 _$E116
// FUNCTION: STBC 0x004dc370 _$E130
// FUNCTION: STBC 0x004dc380 _$E129
// FUNCTION: STBC 0x004dc390 _$E135
// FUNCTION: STBC 0x004dc3a0 _$E134
// FUNCTION: STBC 0x004dc3b0 _$E142
// FUNCTION: STBC 0x004dc3c0 _$E141
// FUNCTION: STBC 0x004dc3d0 _$E146
// FUNCTION: STBC 0x004dc3e0 _$E145
// FUNCTION: STBC 0x004dc3f0 _$E150
// FUNCTION: STBC 0x004dc400 _$E149
// FUNCTION: STBC 0x004dc410 _$E157
// FUNCTION: STBC 0x004dc420 _$E156
// FUNCTION: STBC 0x004dc430 _$E167
// FUNCTION: STBC 0x004dc440 _$E166
// FUNCTION: STBC 0x004dc450 _$E171
// FUNCTION: STBC 0x004dc460 _$E170
// FUNCTION: STBC 0x004dc470 _$E176
// FUNCTION: STBC 0x004dc480 _$E175
// FUNCTION: STBC 0x004dc490 _$E188
// FUNCTION: STBC 0x004dc4a0 _$E187
// FUNCTION: STBC 0x004dc4b0 _$E192
// FUNCTION: STBC 0x004dc4c0 _$E191
// FUNCTION: STBC 0x004dc9d0 _$E196
// FUNCTION: STBC 0x004dc9e0 _$E195
// FUNCTION: STBC 0x004dcab0 _$E203
// FUNCTION: STBC 0x004dcac0 _$E202
// FUNCTION: STBC 0x004dcad0 _$E207
// FUNCTION: STBC 0x004dcae0 _$E206
// FUNCTION: STBC 0x004dcaf0 _$E213
// FUNCTION: STBC 0x004dcb00 _$E212
// FUNCTION: STBC 0x004dcb10 _$E217
// FUNCTION: STBC 0x004dcb20 _$E216
// FUNCTION: STBC 0x004dcb30 _$E221
// FUNCTION: STBC 0x004dcb40 _$E220
// FUNCTION: STBC 0x004dcb50 _$E225
// FUNCTION: STBC 0x004dcb60 _$E224
// FUNCTION: STBC 0x004dcb70 _$E229
// FUNCTION: STBC 0x004dcb80 _$E228
// FUNCTION: STBC 0x004dcb90 _$E233
// FUNCTION: STBC 0x004dcba0 _$E232
// FUNCTION: STBC 0x004dcbb0 _$E237
// FUNCTION: STBC 0x004dcbc0 _$E236
// FUNCTION: STBC 0x004dcbd0 _$E241
// FUNCTION: STBC 0x004dcbe0 _$E240
// FUNCTION: STBC 0x004dcbf0 _$E245
// FUNCTION: STBC 0x004dcc00 _$E244
// FUNCTION: STBC 0x004dcc10 _$E249
// FUNCTION: STBC 0x004dcc20 _$E248
// FUNCTION: STBC 0x004dcc30 _$E253
// FUNCTION: STBC 0x004dcc40 _$E252
// FUNCTION: STBC 0x004dcc50 _$E258
// FUNCTION: STBC 0x004dcc60 _$E257
// FUNCTION: STBC 0x004dcc70 _$E262
// FUNCTION: STBC 0x004dcc80 _$E261
// FUNCTION: STBC 0x004dcc90 _$E267
// FUNCTION: STBC 0x004dcca0 _$E266
// FUNCTION: STBC 0x004dccb0 _$E271
// FUNCTION: STBC 0x004dccc0 _$E270
// FUNCTION: STBC 0x004dccd0 _$E275
// FUNCTION: STBC 0x004dcce0 _$E274
// FUNCTION: STBC 0x004dccf0 _$E279
// FUNCTION: STBC 0x004dcd00 _$E278
// FUNCTION: STBC 0x004dcd10 _$E283
// FUNCTION: STBC 0x004dcd20 _$E282
// FUNCTION: STBC 0x004dcd30 _$E288
// FUNCTION: STBC 0x004dcd40 _$E287
// FUNCTION: STBC 0x004dcd50 _$E292
// FUNCTION: STBC 0x004dcd60 _$E291
// FUNCTION: STBC 0x004dcd70 _$E296
// FUNCTION: STBC 0x004dcd80 _$E295
// FUNCTION: STBC 0x004dcd90 _$E300
// FUNCTION: STBC 0x004dcda0 _$E299
// FUNCTION: STBC 0x004dcdb0 _$E306
// FUNCTION: STBC 0x004dcdc0 _$E305
// FUNCTION: STBC 0x004dcdd0 _$E311
// FUNCTION: STBC 0x004dcde0 _$E310
// FUNCTION: STBC 0x004dcdf0 _$E316
// FUNCTION: STBC 0x004dce00 _$E315
// FUNCTION: STBC 0x004dce10 _$E320
// FUNCTION: STBC 0x004dce20 _$E319
// FUNCTION: STBC 0x004dce30 _$E325
// FUNCTION: STBC 0x004dce40 _$E324
// FUNCTION: STBC 0x004dce50 _$E329
// FUNCTION: STBC 0x004dce60 _$E328
// FUNCTION: STBC 0x004dce70 _$E333
// FUNCTION: STBC 0x004dce80 _$E332
// FUNCTION: STBC 0x004dce90 _$E338
// FUNCTION: STBC 0x004dcea0 _$E337
// FUNCTION: STBC 0x004dceb0 _$E342
// FUNCTION: STBC 0x004dcec0 _$E341
// FUNCTION: STBC 0x004dced0 _$E347
// FUNCTION: STBC 0x004dcee0 _$E346
// FUNCTION: STBC 0x004dcef0 _$E351
// FUNCTION: STBC 0x004dcf00 _$E350
// FUNCTION: STBC 0x004dcf10 _$E355
// FUNCTION: STBC 0x004dcf20 _$E354
// FUNCTION: STBC 0x004dcf30 _$E360
// FUNCTION: STBC 0x004dcf40 _$E359
// FUNCTION: STBC 0x004dcf50 _$E365
// FUNCTION: STBC 0x004dcf60 _$E364
// FUNCTION: STBC 0x004dcf70 _$E369
// FUNCTION: STBC 0x004dcf80 _$E368
// FUNCTION: STBC 0x004dcf90 _$E373
// FUNCTION: STBC 0x004dcfa0 _$E372
// FUNCTION: STBC 0x004dcfb0 _$E377
// FUNCTION: STBC 0x004dcfc0 _$E376
// FUNCTION: STBC 0x004dcfd0 _$E381
// FUNCTION: STBC 0x004dcfe0 _$E380
// FUNCTION: STBC 0x004dcff0 _$E385
// FUNCTION: STBC 0x004dd000 _$E384
// FUNCTION: STBC 0x004dd010 _$E389
// FUNCTION: STBC 0x004dd020 _$E388
// FUNCTION: STBC 0x004dd030 _$E393
// FUNCTION: STBC 0x004dd040 _$E392
// FUNCTION: STBC 0x004dd050 _$E397
// FUNCTION: STBC 0x004dd060 _$E396
// FUNCTION: STBC 0x004dd070 _$E402
// FUNCTION: STBC 0x004dd080 _$E401
// FUNCTION: STBC 0x004dd090 _$E406
// FUNCTION: STBC 0x004dd0a0 _$E405
// FUNCTION: STBC 0x004dd0b0 _$E411
// FUNCTION: STBC 0x004dd0c0 _$E410
// FUNCTION: STBC 0x004dd0d0 _$E416
// FUNCTION: STBC 0x004dd0e0 _$E415
// FUNCTION: STBC 0x004dd120 _$E420
// FUNCTION: STBC 0x004dd130 _$E419
// FUNCTION: STBC 0x004dd140 _$E425
// FUNCTION: STBC 0x004dd150 _$E424
// FUNCTION: STBC 0x004dd160 _$E429
// FUNCTION: STBC 0x004dd170 _$E428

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
