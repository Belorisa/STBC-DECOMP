/*
===============================================================================

	DebrisParticleController.cpp

===============================================================================
*/

#include <iostream>
#include <stdlib.h>

#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "DebrisParticleController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004c9400 _$E645
// FUNCTION: STBC 0x004c9420 _$E644

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004c8580 _$E32
// FUNCTION: STBC 0x004c8590 _$E29
// FUNCTION: STBC 0x004c85a0 _$E31
// FUNCTION: STBC 0x004c85b0 _$E30
// FUNCTION: STBC 0x004c85e0 _$E38
// FUNCTION: STBC 0x004c85f0 _$E35
// FUNCTION: STBC 0x004c8600 _$E37
// FUNCTION: STBC 0x004c8610 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c8180 _$E438
// FUNCTION: STBC 0x004c8190 _$E437
// FUNCTION: STBC 0x004c81a0 _$E442
// FUNCTION: STBC 0x004c81b0 _$E441
// FUNCTION: STBC 0x004c81c0 _$E446
// FUNCTION: STBC 0x004c81d0 _$E445
// FUNCTION: STBC 0x004c81e0 _$E450
// FUNCTION: STBC 0x004c81f0 _$E449
// FUNCTION: STBC 0x004c8200 _$E459
// FUNCTION: STBC 0x004c8210 _$E458
// FUNCTION: STBC 0x004c8220 _$E473
// FUNCTION: STBC 0x004c8230 _$E472
// FUNCTION: STBC 0x004c8240 _$E477
// FUNCTION: STBC 0x004c8250 _$E476
// FUNCTION: STBC 0x004c8260 _$E481
// FUNCTION: STBC 0x004c8270 _$E480
// FUNCTION: STBC 0x004c8280 _$E484
// FUNCTION: STBC 0x004c8290 _$E483
// FUNCTION: STBC 0x004c82a0 _$E487
// FUNCTION: STBC 0x004c82b0 _$E486
// FUNCTION: STBC 0x004c82c0 _$E491
// FUNCTION: STBC 0x004c82d0 _$E490
// FUNCTION: STBC 0x004c82e0 _$E495
// FUNCTION: STBC 0x004c82f0 _$E494
// FUNCTION: STBC 0x004c8300 _$E499
// FUNCTION: STBC 0x004c8310 _$E498
// FUNCTION: STBC 0x004c8320 _$E502
// FUNCTION: STBC 0x004c8330 _$E501
// FUNCTION: STBC 0x004c8340 _$E505
// FUNCTION: STBC 0x004c8350 _$E504
// FUNCTION: STBC 0x004c8360 _$E508
// FUNCTION: STBC 0x004c8370 _$E507
// FUNCTION: STBC 0x004c8380 _$E511
// FUNCTION: STBC 0x004c8390 _$E510
// FUNCTION: STBC 0x004c83a0 _$E514
// FUNCTION: STBC 0x004c83b0 _$E513
// FUNCTION: STBC 0x004c83c0 _$E517
// FUNCTION: STBC 0x004c83d0 _$E516
// FUNCTION: STBC 0x004c83e0 _$E525
// FUNCTION: STBC 0x004c83f0 _$E524
// FUNCTION: STBC 0x004c8400 _$E529
// FUNCTION: STBC 0x004c8410 _$E528
// FUNCTION: STBC 0x004c8420 _$E532
// FUNCTION: STBC 0x004c8430 _$E531
// FUNCTION: STBC 0x004c8440 _$E536
// FUNCTION: STBC 0x004c8450 _$E535
// FUNCTION: STBC 0x004c8460 _$E540
// FUNCTION: STBC 0x004c8470 _$E539
// FUNCTION: STBC 0x004c8480 _$E544
// FUNCTION: STBC 0x004c8490 _$E543
// FUNCTION: STBC 0x004c84a0 _$E548
// FUNCTION: STBC 0x004c84b0 _$E547
// FUNCTION: STBC 0x004c84c0 _$E552
// FUNCTION: STBC 0x004c84d0 _$E551
// FUNCTION: STBC 0x004c84e0 _$E556
// FUNCTION: STBC 0x004c84f0 _$E555
// FUNCTION: STBC 0x004c8500 _$E560
// FUNCTION: STBC 0x004c8510 _$E559
// FUNCTION: STBC 0x004c8520 _$E564
// FUNCTION: STBC 0x004c8530 _$E563
// FUNCTION: STBC 0x004c8540 _$E568
// FUNCTION: STBC 0x004c8550 _$E567
// FUNCTION: STBC 0x004c8560 _$E571
// FUNCTION: STBC 0x004c8570 _$E570
// FUNCTION: STBC 0x004c85c0 _$E574
// FUNCTION: STBC 0x004c85d0 _$E573
// FUNCTION: STBC 0x004c8620 _$E578
// FUNCTION: STBC 0x004c8630 _$E577
// FUNCTION: STBC 0x004c8640 _$E582
// FUNCTION: STBC 0x004c8650 _$E581
// FUNCTION: STBC 0x004c8660 _$E586
// FUNCTION: STBC 0x004c8670 _$E585
// FUNCTION: STBC 0x004c8680 _$E590
// FUNCTION: STBC 0x004c8690 _$E589
// FUNCTION: STBC 0x004c86a0 _$E594
// FUNCTION: STBC 0x004c86b0 _$E593
// FUNCTION: STBC 0x004c86c0 _$E68
// FUNCTION: STBC 0x004c86d0 _$E67
// FUNCTION: STBC 0x004c86e0 _$E72
// FUNCTION: STBC 0x004c86f0 _$E71
// FUNCTION: STBC 0x004c8700 _$E598
// FUNCTION: STBC 0x004c8710 _$E597
// FUNCTION: STBC 0x004c8720 _$E603
// FUNCTION: STBC 0x004c8730 _$E602
// FUNCTION: STBC 0x004c8740 _$E607
// FUNCTION: STBC 0x004c8750 _$E606
// FUNCTION: STBC 0x004c8760 _$E611
// FUNCTION: STBC 0x004c8770 _$E610
// FUNCTION: STBC 0x004c8780 _$E76
// FUNCTION: STBC 0x004c8790 _$E75
// FUNCTION: STBC 0x004c87a0 _$E614
// FUNCTION: STBC 0x004c87b0 _$E613
// FUNCTION: STBC 0x004c87c0 _$E617
// FUNCTION: STBC 0x004c87d0 _$E616
// FUNCTION: STBC 0x004c87e0 _$E80
// FUNCTION: STBC 0x004c87f0 _$E79
// FUNCTION: STBC 0x004c8800 _$E621
// FUNCTION: STBC 0x004c8810 _$E620
// FUNCTION: STBC 0x004c8820 _$E84
// FUNCTION: STBC 0x004c8830 _$E83
// FUNCTION: STBC 0x004c8840 _$E625
// FUNCTION: STBC 0x004c8850 _$E624
// FUNCTION: STBC 0x004c8860 _$E88
// FUNCTION: STBC 0x004c8870 _$E87
// FUNCTION: STBC 0x004c8880 _$E110
// FUNCTION: STBC 0x004c8890 _$E109
// FUNCTION: STBC 0x004c8c20 _$E117
// FUNCTION: STBC 0x004c8c30 _$E116
// FUNCTION: STBC 0x004c8c40 _$E130
// FUNCTION: STBC 0x004c8c50 _$E129
// FUNCTION: STBC 0x004c8c60 _$E135
// FUNCTION: STBC 0x004c8c70 _$E134
// FUNCTION: STBC 0x004c8c80 _$E142
// FUNCTION: STBC 0x004c8c90 _$E141
// FUNCTION: STBC 0x004c8ca0 _$E146
// FUNCTION: STBC 0x004c8cb0 _$E145
// FUNCTION: STBC 0x004c8cc0 _$E150
// FUNCTION: STBC 0x004c8cd0 _$E149
// FUNCTION: STBC 0x004c8ce0 _$E157
// FUNCTION: STBC 0x004c8cf0 _$E156
// FUNCTION: STBC 0x004c8d00 _$E167
// FUNCTION: STBC 0x004c8d10 _$E166
// FUNCTION: STBC 0x004c8d20 _$E171
// FUNCTION: STBC 0x004c8d30 _$E170
// FUNCTION: STBC 0x004c8d40 _$E176
// FUNCTION: STBC 0x004c8d50 _$E175
// FUNCTION: STBC 0x004c8d60 _$E188
// FUNCTION: STBC 0x004c8d70 _$E187
// FUNCTION: STBC 0x004c8d80 _$E192
// FUNCTION: STBC 0x004c8d90 _$E191
// FUNCTION: STBC 0x004c8da0 _$E196
// FUNCTION: STBC 0x004c8db0 _$E195
// FUNCTION: STBC 0x004c8dc0 _$E203
// FUNCTION: STBC 0x004c8dd0 _$E202
// FUNCTION: STBC 0x004c8de0 _$E207
// FUNCTION: STBC 0x004c8df0 _$E206
// FUNCTION: STBC 0x004c8e00 _$E213
// FUNCTION: STBC 0x004c8e10 _$E212
// FUNCTION: STBC 0x004c8e20 _$E217
// FUNCTION: STBC 0x004c8e30 _$E216
// FUNCTION: STBC 0x004c8e40 _$E221
// FUNCTION: STBC 0x004c8e50 _$E220
// FUNCTION: STBC 0x004c8e60 _$E225
// FUNCTION: STBC 0x004c8e70 _$E224
// FUNCTION: STBC 0x004c8e80 _$E229
// FUNCTION: STBC 0x004c8e90 _$E228
// FUNCTION: STBC 0x004c8ea0 _$E233
// FUNCTION: STBC 0x004c8eb0 _$E232
// FUNCTION: STBC 0x004c8ec0 _$E237
// FUNCTION: STBC 0x004c8ed0 _$E236
// FUNCTION: STBC 0x004c8ee0 _$E241
// FUNCTION: STBC 0x004c8ef0 _$E240
// FUNCTION: STBC 0x004c8f00 _$E245
// FUNCTION: STBC 0x004c8f10 _$E244
// FUNCTION: STBC 0x004c8f20 _$E249
// FUNCTION: STBC 0x004c8f30 _$E248
// FUNCTION: STBC 0x004c8f40 _$E253
// FUNCTION: STBC 0x004c8f50 _$E252
// FUNCTION: STBC 0x004c8f60 _$E258
// FUNCTION: STBC 0x004c8f70 _$E257
// FUNCTION: STBC 0x004c8f80 _$E262
// FUNCTION: STBC 0x004c8f90 _$E261
// FUNCTION: STBC 0x004c8fa0 _$E267
// FUNCTION: STBC 0x004c8fb0 _$E266
// FUNCTION: STBC 0x004c8fc0 _$E271
// FUNCTION: STBC 0x004c8fd0 _$E270
// FUNCTION: STBC 0x004c8fe0 _$E275
// FUNCTION: STBC 0x004c8ff0 _$E274
// FUNCTION: STBC 0x004c9000 _$E279
// FUNCTION: STBC 0x004c9010 _$E278
// FUNCTION: STBC 0x004c9020 _$E283
// FUNCTION: STBC 0x004c9030 _$E282
// FUNCTION: STBC 0x004c9040 _$E288
// FUNCTION: STBC 0x004c9050 _$E287
// FUNCTION: STBC 0x004c9060 _$E292
// FUNCTION: STBC 0x004c9070 _$E291
// FUNCTION: STBC 0x004c9080 _$E296
// FUNCTION: STBC 0x004c9090 _$E295
// FUNCTION: STBC 0x004c90a0 _$E300
// FUNCTION: STBC 0x004c90b0 _$E299
// FUNCTION: STBC 0x004c90c0 _$E306
// FUNCTION: STBC 0x004c90d0 _$E305
// FUNCTION: STBC 0x004c90e0 _$E311
// FUNCTION: STBC 0x004c90f0 _$E310
// FUNCTION: STBC 0x004c9100 _$E316
// FUNCTION: STBC 0x004c9110 _$E315
// FUNCTION: STBC 0x004c9120 _$E320
// FUNCTION: STBC 0x004c9130 _$E319
// FUNCTION: STBC 0x004c9140 _$E325
// FUNCTION: STBC 0x004c9150 _$E324
// FUNCTION: STBC 0x004c9160 _$E329
// FUNCTION: STBC 0x004c9170 _$E328
// FUNCTION: STBC 0x004c9180 _$E333
// FUNCTION: STBC 0x004c9190 _$E332
// FUNCTION: STBC 0x004c91a0 _$E338
// FUNCTION: STBC 0x004c91b0 _$E337
// FUNCTION: STBC 0x004c91c0 _$E342
// FUNCTION: STBC 0x004c91d0 _$E341
// FUNCTION: STBC 0x004c91e0 _$E347
// FUNCTION: STBC 0x004c91f0 _$E346
// FUNCTION: STBC 0x004c9200 _$E351
// FUNCTION: STBC 0x004c9210 _$E350
// FUNCTION: STBC 0x004c9220 _$E355
// FUNCTION: STBC 0x004c9230 _$E354
// FUNCTION: STBC 0x004c9240 _$E360
// FUNCTION: STBC 0x004c9250 _$E359
// FUNCTION: STBC 0x004c9260 _$E365
// FUNCTION: STBC 0x004c9270 _$E364
// FUNCTION: STBC 0x004c9280 _$E369
// FUNCTION: STBC 0x004c9290 _$E368
// FUNCTION: STBC 0x004c92a0 _$E373
// FUNCTION: STBC 0x004c92b0 _$E372
// FUNCTION: STBC 0x004c92c0 _$E377
// FUNCTION: STBC 0x004c92d0 _$E376
// FUNCTION: STBC 0x004c92e0 _$E381
// FUNCTION: STBC 0x004c92f0 _$E380
// FUNCTION: STBC 0x004c9300 _$E385
// FUNCTION: STBC 0x004c9310 _$E384
// FUNCTION: STBC 0x004c9320 _$E389
// FUNCTION: STBC 0x004c9330 _$E388
// FUNCTION: STBC 0x004c9340 _$E393
// FUNCTION: STBC 0x004c9350 _$E392
// FUNCTION: STBC 0x004c9360 _$E397
// FUNCTION: STBC 0x004c9370 _$E396
// FUNCTION: STBC 0x004c9380 _$E402
// FUNCTION: STBC 0x004c9390 _$E401
// FUNCTION: STBC 0x004c93a0 _$E406
// FUNCTION: STBC 0x004c93b0 _$E405
// FUNCTION: STBC 0x004c93c0 _$E411
// FUNCTION: STBC 0x004c93d0 _$E410
// FUNCTION: STBC 0x004c93e0 _$E416
// FUNCTION: STBC 0x004c93f0 _$E415
// FUNCTION: STBC 0x004c9430 _$E420
// FUNCTION: STBC 0x004c9440 _$E419
// FUNCTION: STBC 0x004c9450 _$E425
// FUNCTION: STBC 0x004c9460 _$E424
// FUNCTION: STBC 0x004c9470 _$E429
// FUNCTION: STBC 0x004c9480 _$E428

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004c88a0 _$E637
// FUNCTION: STBC 0x004c88b0 _$E633
// FUNCTION: STBC 0x004c88d0 _$E636
// FUNCTION: STBC 0x004c88e0 _$E634
// DATA: STBC 0x00984938 ?rtti@DebrisParticleController@@2VNiRTTI@@B
const NiRTTI DebrisParticleController::rtti( "DebrisParticleController", &PointParticleController::rtti );

/*
================
DebrisParticleController::Create
================
*/
// FUNCTION: STBC 0x004c8900
DebrisParticleController *DebrisParticleController::Create( float lifeTime, float emitLife, float emitFrequency, float emitVelocity, float angleVariance, NiAVObject *emitFrom ) {
	return new DebrisParticleController( lifeTime, emitLife, emitFrequency, emitVelocity, angleVariance, emitFrom );
}

/*
================
DebrisParticleController::DebrisParticleController

The emitter is built without an emit object.
================
*/
// FUNCTION: STBC 0x004c8980
// BUG: emitFrom_ is dropped, as PointParticleController's constructor drops its own
DebrisParticleController::DebrisParticleController( float lifeTime_, float emitLife_, float emitFrequency_, float emitVelocity_, float angleVariance_, NiAVObject *emitFrom_ ) : PointParticleController( lifeTime_, emitLife_, emitFrequency_, emitVelocity_, angleVariance_, NULL ) {
}

/*
================
DebrisParticleController::CreateClone
================
*/
// FUNCTION: STBC 0x004c8a00
NiObject *DebrisParticleController::CreateClone() {
	DebrisParticleController *clone = new DebrisParticleController( 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
DebrisParticleController::CopyMembers
================
*/
// FUNCTION: STBC 0x004c8a80
void DebrisParticleController::CopyMembers( DebrisParticleController *dest ) {
	EmitterController::CopyMembers( dest );
}

/*
================
DebrisParticleController::UpdateParticle

Debris keeps the size it was given; it is coloured over its life, and its
velocity is updated before it moves.
================
*/
// FUNCTION: STBC 0x004c8a90
void DebrisParticleController::UpdateParticle( int index, float time, float deltaTime, float lifeFraction ) {
	GetColor( lifeFraction, colors[index].r, colors[index].g, colors[index].b );
	GetAlpha( lifeFraction, colors[index].a );
	velocities[index] += gravity * deltaTime;
	velocities[index] -= deltaTime * damping * velocities[index];
	positions[index] += velocities[index] * deltaTime;
}

/*
================
DebrisParticleController::EmitParticle

Each piece of debris gets a size from a random point of the size track.
================
*/
// FUNCTION: STBC 0x004c8bc0
bool DebrisParticleController::EmitParticle( float time ) {
	if ( PointParticleController::EmitParticle( time ) ) {
		float fraction = NiUnitRandom();
		GetSize( fraction, sizes[numActive - 1] );
		return true;
	}
	return false;
}
