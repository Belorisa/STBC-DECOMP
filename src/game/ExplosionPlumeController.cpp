/*
===============================================================================

	ExplosionPlumeController.cpp

===============================================================================
*/

#include <iostream>
#include <stdlib.h>

#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "ExplosionPlumeController.h"
#include "NiNode.h"
#include "NiMath.h"
#include "NiPick.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004d0640 _$E638
// FUNCTION: STBC 0x004d0660 _$E637

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004ceef0 _$E32
// FUNCTION: STBC 0x004cef00 _$E29
// FUNCTION: STBC 0x004cef10 _$E31
// FUNCTION: STBC 0x004cef20 _$E30
// FUNCTION: STBC 0x004cef50 _$E38
// FUNCTION: STBC 0x004cef60 _$E35
// FUNCTION: STBC 0x004cef70 _$E37
// FUNCTION: STBC 0x004cef80 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004ceaf0 _$E438
// FUNCTION: STBC 0x004ceb00 _$E437
// FUNCTION: STBC 0x004ceb10 _$E442
// FUNCTION: STBC 0x004ceb20 _$E441
// FUNCTION: STBC 0x004ceb30 _$E446
// FUNCTION: STBC 0x004ceb40 _$E445
// FUNCTION: STBC 0x004ceb50 _$E450
// FUNCTION: STBC 0x004ceb60 _$E449
// FUNCTION: STBC 0x004ceb70 _$E459
// FUNCTION: STBC 0x004ceb80 _$E458
// FUNCTION: STBC 0x004ceb90 _$E473
// FUNCTION: STBC 0x004ceba0 _$E472
// FUNCTION: STBC 0x004cebb0 _$E477
// FUNCTION: STBC 0x004cebc0 _$E476
// FUNCTION: STBC 0x004cebd0 _$E481
// FUNCTION: STBC 0x004cebe0 _$E480
// FUNCTION: STBC 0x004cebf0 _$E484
// FUNCTION: STBC 0x004cec00 _$E483
// FUNCTION: STBC 0x004cec10 _$E487
// FUNCTION: STBC 0x004cec20 _$E486
// FUNCTION: STBC 0x004cec30 _$E491
// FUNCTION: STBC 0x004cec40 _$E490
// FUNCTION: STBC 0x004cec50 _$E495
// FUNCTION: STBC 0x004cec60 _$E494
// FUNCTION: STBC 0x004cec70 _$E499
// FUNCTION: STBC 0x004cec80 _$E498
// FUNCTION: STBC 0x004cec90 _$E502
// FUNCTION: STBC 0x004ceca0 _$E501
// FUNCTION: STBC 0x004cecb0 _$E505
// FUNCTION: STBC 0x004cecc0 _$E504
// FUNCTION: STBC 0x004cecd0 _$E508
// FUNCTION: STBC 0x004cece0 _$E507
// FUNCTION: STBC 0x004cecf0 _$E511
// FUNCTION: STBC 0x004ced00 _$E510
// FUNCTION: STBC 0x004ced10 _$E514
// FUNCTION: STBC 0x004ced20 _$E513
// FUNCTION: STBC 0x004ced30 _$E517
// FUNCTION: STBC 0x004ced40 _$E516
// FUNCTION: STBC 0x004ced50 _$E525
// FUNCTION: STBC 0x004ced60 _$E524
// FUNCTION: STBC 0x004ced70 _$E529
// FUNCTION: STBC 0x004ced80 _$E528
// FUNCTION: STBC 0x004ced90 _$E532
// FUNCTION: STBC 0x004ceda0 _$E531
// FUNCTION: STBC 0x004cedb0 _$E536
// FUNCTION: STBC 0x004cedc0 _$E535
// FUNCTION: STBC 0x004cedd0 _$E540
// FUNCTION: STBC 0x004cede0 _$E539
// FUNCTION: STBC 0x004cedf0 _$E544
// FUNCTION: STBC 0x004cee00 _$E543
// FUNCTION: STBC 0x004cee10 _$E548
// FUNCTION: STBC 0x004cee20 _$E547
// FUNCTION: STBC 0x004cee30 _$E552
// FUNCTION: STBC 0x004cee40 _$E551
// FUNCTION: STBC 0x004cee50 _$E556
// FUNCTION: STBC 0x004cee60 _$E555
// FUNCTION: STBC 0x004cee70 _$E560
// FUNCTION: STBC 0x004cee80 _$E559
// FUNCTION: STBC 0x004cee90 _$E564
// FUNCTION: STBC 0x004ceea0 _$E563
// FUNCTION: STBC 0x004ceeb0 _$E568
// FUNCTION: STBC 0x004ceec0 _$E567
// FUNCTION: STBC 0x004ceed0 _$E571
// FUNCTION: STBC 0x004ceee0 _$E570
// FUNCTION: STBC 0x004cef30 _$E574
// FUNCTION: STBC 0x004cef40 _$E573
// FUNCTION: STBC 0x004cef90 _$E578
// FUNCTION: STBC 0x004cefa0 _$E577
// FUNCTION: STBC 0x004cefb0 _$E582
// FUNCTION: STBC 0x004cefc0 _$E581
// FUNCTION: STBC 0x004cefd0 _$E586
// FUNCTION: STBC 0x004cefe0 _$E585
// FUNCTION: STBC 0x004ceff0 _$E590
// FUNCTION: STBC 0x004cf000 _$E589
// FUNCTION: STBC 0x004cf010 _$E594
// FUNCTION: STBC 0x004cf020 _$E593
// FUNCTION: STBC 0x004cf030 _$E68
// FUNCTION: STBC 0x004cf040 _$E67
// FUNCTION: STBC 0x004cf050 _$E72
// FUNCTION: STBC 0x004cf060 _$E71
// FUNCTION: STBC 0x004cf070 _$E598
// FUNCTION: STBC 0x004cf080 _$E597
// FUNCTION: STBC 0x004cf090 _$E603
// FUNCTION: STBC 0x004cf0a0 _$E602
// FUNCTION: STBC 0x004cf0b0 _$E607
// FUNCTION: STBC 0x004cf0c0 _$E606
// FUNCTION: STBC 0x004cf0d0 _$E611
// FUNCTION: STBC 0x004cf0e0 _$E610
// FUNCTION: STBC 0x004cf0f0 _$E76
// FUNCTION: STBC 0x004cf100 _$E75
// FUNCTION: STBC 0x004cf110 _$E614
// FUNCTION: STBC 0x004cf120 _$E613
// FUNCTION: STBC 0x004cf130 _$E617
// FUNCTION: STBC 0x004cf140 _$E616
// FUNCTION: STBC 0x004cf150 _$E80
// FUNCTION: STBC 0x004cf160 _$E79
// FUNCTION: STBC 0x004cf170 _$E621
// FUNCTION: STBC 0x004cf180 _$E620
// FUNCTION: STBC 0x004cf190 _$E84
// FUNCTION: STBC 0x004cf1a0 _$E83
// FUNCTION: STBC 0x004cf1b0 _$E625
// FUNCTION: STBC 0x004cf1c0 _$E624
// FUNCTION: STBC 0x004cf1d0 _$E88
// FUNCTION: STBC 0x004cf1e0 _$E87
// FUNCTION: STBC 0x004cf1f0 _$E110
// FUNCTION: STBC 0x004cf200 _$E109
// FUNCTION: STBC 0x004cfe60 _$E117
// FUNCTION: STBC 0x004cfe70 _$E116
// FUNCTION: STBC 0x004cfe80 _$E130
// FUNCTION: STBC 0x004cfe90 _$E129
// FUNCTION: STBC 0x004cfea0 _$E135
// FUNCTION: STBC 0x004cfeb0 _$E134
// FUNCTION: STBC 0x004cfec0 _$E142
// FUNCTION: STBC 0x004cfed0 _$E141
// FUNCTION: STBC 0x004cfee0 _$E146
// FUNCTION: STBC 0x004cfef0 _$E145
// FUNCTION: STBC 0x004cff00 _$E150
// FUNCTION: STBC 0x004cff10 _$E149
// FUNCTION: STBC 0x004cff20 _$E157
// FUNCTION: STBC 0x004cff30 _$E156
// FUNCTION: STBC 0x004cff40 _$E167
// FUNCTION: STBC 0x004cff50 _$E166
// FUNCTION: STBC 0x004cff60 _$E171
// FUNCTION: STBC 0x004cff70 _$E170
// FUNCTION: STBC 0x004cff80 _$E176
// FUNCTION: STBC 0x004cff90 _$E175
// FUNCTION: STBC 0x004cffa0 _$E188
// FUNCTION: STBC 0x004cffb0 _$E187
// FUNCTION: STBC 0x004cffc0 _$E192
// FUNCTION: STBC 0x004cffd0 _$E191
// FUNCTION: STBC 0x004cffe0 _$E196
// FUNCTION: STBC 0x004cfff0 _$E195
// FUNCTION: STBC 0x004d0000 _$E203
// FUNCTION: STBC 0x004d0010 _$E202
// FUNCTION: STBC 0x004d0020 _$E207
// FUNCTION: STBC 0x004d0030 _$E206
// FUNCTION: STBC 0x004d0040 _$E213
// FUNCTION: STBC 0x004d0050 _$E212
// FUNCTION: STBC 0x004d0060 _$E217
// FUNCTION: STBC 0x004d0070 _$E216
// FUNCTION: STBC 0x004d0080 _$E221
// FUNCTION: STBC 0x004d0090 _$E220
// FUNCTION: STBC 0x004d00a0 _$E225
// FUNCTION: STBC 0x004d00b0 _$E224
// FUNCTION: STBC 0x004d00c0 _$E229
// FUNCTION: STBC 0x004d00d0 _$E228
// FUNCTION: STBC 0x004d00e0 _$E233
// FUNCTION: STBC 0x004d00f0 _$E232
// FUNCTION: STBC 0x004d0100 _$E237
// FUNCTION: STBC 0x004d0110 _$E236
// FUNCTION: STBC 0x004d0120 _$E241
// FUNCTION: STBC 0x004d0130 _$E240
// FUNCTION: STBC 0x004d0140 _$E245
// FUNCTION: STBC 0x004d0150 _$E244
// FUNCTION: STBC 0x004d0160 _$E249
// FUNCTION: STBC 0x004d0170 _$E248
// FUNCTION: STBC 0x004d0180 _$E253
// FUNCTION: STBC 0x004d0190 _$E252
// FUNCTION: STBC 0x004d01a0 _$E258
// FUNCTION: STBC 0x004d01b0 _$E257
// FUNCTION: STBC 0x004d01c0 _$E262
// FUNCTION: STBC 0x004d01d0 _$E261
// FUNCTION: STBC 0x004d01e0 _$E267
// FUNCTION: STBC 0x004d01f0 _$E266
// FUNCTION: STBC 0x004d0200 _$E271
// FUNCTION: STBC 0x004d0210 _$E270
// FUNCTION: STBC 0x004d0220 _$E275
// FUNCTION: STBC 0x004d0230 _$E274
// FUNCTION: STBC 0x004d0240 _$E279
// FUNCTION: STBC 0x004d0250 _$E278
// FUNCTION: STBC 0x004d0260 _$E283
// FUNCTION: STBC 0x004d0270 _$E282
// FUNCTION: STBC 0x004d0280 _$E288
// FUNCTION: STBC 0x004d0290 _$E287
// FUNCTION: STBC 0x004d02a0 _$E292
// FUNCTION: STBC 0x004d02b0 _$E291
// FUNCTION: STBC 0x004d02c0 _$E296
// FUNCTION: STBC 0x004d02d0 _$E295
// FUNCTION: STBC 0x004d02e0 _$E300
// FUNCTION: STBC 0x004d02f0 _$E299
// FUNCTION: STBC 0x004d0300 _$E306
// FUNCTION: STBC 0x004d0310 _$E305
// FUNCTION: STBC 0x004d0320 _$E311
// FUNCTION: STBC 0x004d0330 _$E310
// FUNCTION: STBC 0x004d0340 _$E316
// FUNCTION: STBC 0x004d0350 _$E315
// FUNCTION: STBC 0x004d0360 _$E320
// FUNCTION: STBC 0x004d0370 _$E319
// FUNCTION: STBC 0x004d0380 _$E325
// FUNCTION: STBC 0x004d0390 _$E324
// FUNCTION: STBC 0x004d03a0 _$E329
// FUNCTION: STBC 0x004d03b0 _$E328
// FUNCTION: STBC 0x004d03c0 _$E333
// FUNCTION: STBC 0x004d03d0 _$E332
// FUNCTION: STBC 0x004d03e0 _$E338
// FUNCTION: STBC 0x004d03f0 _$E337
// FUNCTION: STBC 0x004d0400 _$E342
// FUNCTION: STBC 0x004d0410 _$E341
// FUNCTION: STBC 0x004d0420 _$E347
// FUNCTION: STBC 0x004d0430 _$E346
// FUNCTION: STBC 0x004d0440 _$E351
// FUNCTION: STBC 0x004d0450 _$E350
// FUNCTION: STBC 0x004d0460 _$E355
// FUNCTION: STBC 0x004d0470 _$E354
// FUNCTION: STBC 0x004d0480 _$E360
// FUNCTION: STBC 0x004d0490 _$E359
// FUNCTION: STBC 0x004d04a0 _$E365
// FUNCTION: STBC 0x004d04b0 _$E364
// FUNCTION: STBC 0x004d04c0 _$E369
// FUNCTION: STBC 0x004d04d0 _$E368
// FUNCTION: STBC 0x004d04e0 _$E373
// FUNCTION: STBC 0x004d04f0 _$E372
// FUNCTION: STBC 0x004d0500 _$E377
// FUNCTION: STBC 0x004d0510 _$E376
// FUNCTION: STBC 0x004d0520 _$E381
// FUNCTION: STBC 0x004d0530 _$E380
// FUNCTION: STBC 0x004d0540 _$E385
// FUNCTION: STBC 0x004d0550 _$E384
// FUNCTION: STBC 0x004d0560 _$E389
// FUNCTION: STBC 0x004d0570 _$E388
// FUNCTION: STBC 0x004d0580 _$E393
// FUNCTION: STBC 0x004d0590 _$E392
// FUNCTION: STBC 0x004d05a0 _$E397
// FUNCTION: STBC 0x004d05b0 _$E396
// FUNCTION: STBC 0x004d05c0 _$E402
// FUNCTION: STBC 0x004d05d0 _$E401
// FUNCTION: STBC 0x004d05e0 _$E406
// FUNCTION: STBC 0x004d05f0 _$E405
// FUNCTION: STBC 0x004d0600 _$E411
// FUNCTION: STBC 0x004d0610 _$E410
// FUNCTION: STBC 0x004d0620 _$E416
// FUNCTION: STBC 0x004d0630 _$E415
// FUNCTION: STBC 0x004d0670 _$E420
// FUNCTION: STBC 0x004d0680 _$E419
// FUNCTION: STBC 0x004d0690 _$E425
// FUNCTION: STBC 0x004d06a0 _$E424
// FUNCTION: STBC 0x004d06b0 _$E429
// FUNCTION: STBC 0x004d06c0 _$E428

/*
================
ExplosionPlumeController::ExplosionPlumeController
================
*/
// FUNCTION: STBC 0x004cf210
ExplosionPlumeController::ExplosionPlumeController() : emitterVelocity( NiPoint3::ZERO ) {
	pick = NULL;
}

/*
================
ExplosionPlumeController::~ExplosionPlumeController
================
*/
// FUNCTION: STBC 0x004cf270
ExplosionPlumeController::~ExplosionPlumeController() {
	delete pick;
}

/*
================
ExplosionPlumeController::SetPickRoot

Sets up a pick of the subtree's triangles, nearest first, with their
normals and texture coordinates in world space.
================
*/
// FUNCTION: STBC 0x004cf2e0
void ExplosionPlumeController::SetPickRoot( NiNode *root ) {
	if ( root ) {
		if ( pick == NULL ) {
			pick = new NiPick;
			pick->SetPickType( NiPick::FIND_ALL );
			pick->SetSortType( NiPick::SORT );
			pick->SetIntersectType( NiPick::TRIANGLE_INTERSECT );
			pick->SetFrontOnly( true );
			pick->SetReturnTexture( false );
			pick->SetReturnNormal( true );
			pick->SetReturnColor( false );
			pick->SetCoordinateType( NiPick::WORLD_COORDINATES );
		}
		pick->SetTarget( root );
	} else {
		delete pick;
	}
	// BUG: forgets the pick in both cases: the one just set up leaks, and
	// the next call builds another
	pick = NULL;
}

/*
================
ExplosionPlumeController::Update

Keeps the time since the plume started.
================
*/
// FUNCTION: STBC 0x004cf3f0
void ExplosionPlumeController::Update( float time ) {
	if ( lastTime >= 0.0f ) {
		elapsed = time - lastTime;
	} else {
		elapsed = 0.0f;
	}
	AnimTSParticleController::Update( time );
}

/*
================
ExplosionPlumeController::SetUpRandomVelocity
================
*/
// FUNCTION: STBC 0x004cf440
void ExplosionPlumeController::SetUpRandomVelocity( float angleVariance, float speed, float speedVariance ) {
	NiPoint3 direction = NiPoint3::UNIT_X;
	NiMatrix3 rotation;
	float angle = rand() * ( angleVariance * ( 1.0f / 360.0f ) ) * NI_PI * ( 1.0f / RAND_MAX );
	rotation.MakeZRotation( angle );
	direction = rotation * direction;
	angle = rand() * NI_TWO_PI * ( 1.0f / RAND_MAX );
	rotation.MakeXRotation( angle );
	direction = rotation * direction;
	if ( emitFrom ) {
		direction = emitFrom->GetWorldRotate() * direction;
	}
	direction.Unitize();
	float randomSpeed = rand() * speedVariance * ( 1.0f / RAND_MAX ) + speed;
	emitterVelocity = direction * randomSpeed;
	EmitterController::UpdateEmitPosition();
}

/*
================
ExplosionPlumeController::UpdateEmitPosition

Moves the plume's emit position by its velocity over the time since the
last update, in world space. A hit of the pick against the scene turns the
velocity round off the surface's normal at a fraction of its speed, and
leaves the rest of the time to the next step; with nothing to hit, the
velocity is now and then nudged in a random direction. Gravity and damping
act on the velocity, then the emit position and direction are brought into
the target's model space as EmitterController::UpdateEmitPosition does.
================
*/
// FUNCTION: STBC 0x004cf610
void ExplosionPlumeController::UpdateEmitPosition() {
	if ( elapsed <= 0.0f ) {
		return;
	}
	NiAVObject *targetObject = (NiAVObject *)target;
	if ( !targetObject ) {
		return;
	}

	NiPoint3 worldPosition = targetObject->GetWorldRotate() * ( modelEmitPosition * targetObject->GetWorldScale() ) + targetObject->GetWorldTranslate();
	NiPoint3 worldMove = ( targetObject->GetWorldRotate() * emitterVelocity ) * targetObject->GetWorldScale() * elapsed;

	if ( pick && pick->PickObjects( worldPosition, worldMove, false ) ) {
		NiPick::Record *record = pick->GetRecord( 0 );
		if ( record->GetDistance() <= 2.0f ) {
			NiPoint3 normal = record->normal * targetObject->GetWorldRotate();
			NiPoint3 incoming = -emitterVelocity;
			emitterVelocity = ( 2.0f * ( incoming * normal ) * normal - incoming ) * 0.6f;
			elapsed = elapsed - record->GetDistance() * elapsed;
			emitPosition = ( ( record->GetIntersection() - targetObject->GetWorldTranslate() ) * targetObject->GetWorldRotate() ) / targetObject->GetWorldScale() - modelEmitPosition;
		}
	} else if ( rand() % 200 <= 1 ) {
		// retail draws y first, then x, then z (the stores at 0x4CF966, 0x4CF983 and 0x4CF9B4)
		float y = NiSymmetricRandom();
		float x = NiSymmetricRandom();
		float z = NiSymmetricRandom();
		NiPoint3 kick( x, y, z );
		kick.Unitize();
		float speed = emitterVelocity.Length();
		NiPoint3 keep = emitterVelocity * 0.7f;
		NiPoint3 add = kick * 0.3f;
		emitterVelocity = add * speed + keep;
	}

	if ( elapsed > 0.0f ) {
		emitPosition += elapsed * emitterVelocity;
		emitterVelocity += elapsed * gravity;
		if ( damping > 0.0f ) {
			emitterVelocity -= ( elapsed * damping ) * emitterVelocity;
		}
	}

	// the same transform as EmitterController::UpdateEmitPosition
	if ( emitFrom ) {
		modelEmitDirection = emitFrom->GetWorldRotate() * emitDirection;
		modelEmitPosition = emitFrom->GetWorldTranslate() + emitFrom->GetWorldScale() * ( emitFrom->GetWorldRotate() * emitPosition );
		if ( GetBit( INHERITS_VELOCITY_POS ) ) {
			inheritedVelocity = emitFrom->GetWorldVelocity();
			inheritedVelocity = ( inheritedVelocity * targetObject->GetWorldRotate() ) / targetObject->GetWorldScale();
		}
		modelEmitPosition = ( ( modelEmitPosition - targetObject->GetWorldTranslate() ) * targetObject->GetWorldRotate() ) / targetObject->GetWorldScale();
		modelEmitDirection = targetObject->GetWorldRotate().TransposeTimes( modelEmitDirection );
	} else {
		modelEmitPosition = ( ( emitPosition - targetObject->GetWorldTranslate() ) * targetObject->GetWorldRotate() ) / targetObject->GetWorldScale();
		modelEmitDirection = targetObject->GetWorldRotate().TransposeTimes( emitDirection );
	}
}
