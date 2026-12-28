/*
===============================================================================

	SparkParticleController.cpp

	SparkParticleController and TexturedSparksController. Retail keeps the
	two classes in one object: one .CRT$XCU list (entries 6404-6527, closed
	by the one locale-id pair at 0x4D40A0) holds the <iostream> quad, the
	registrations and both NiRTTIs' initialisers, and its .text runs from
	the registrations at 0x4D1C60 through SparkParticleController's code
	(0x4D2380-0x4D2D3F) and TexturedSparksController's (0x4D2D40-0x4D37EF)
	to the trailing run ending at 0x4D4120. The file's name is invented
	(unit name invented), after the first class it defines.

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "SparkParticleController.h"
#include "TexturedSparksController.h"
#include "NiNode.h"
#include "TriShapeParticles.h"
#include "TriShapeOrientedParticles.h"
#include "ImageManagerClass.h"
#include "NiAlphaProperty.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004d2380 _$E642
// FUNCTION: STBC 0x004d2390 _$E638
// FUNCTION: STBC 0x004d23b0 _$E641
// FUNCTION: STBC 0x004d23c0 _$E639
// DATA: STBC 0x00985450 ?rtti@SparkParticleController@@2VNiRTTI@@B
const NiRTTI SparkParticleController::rtti( "SparkParticleController", &PointParticleController::rtti );

/*
================
SparkParticleController::FindController
================
*/
// FUNCTION: STBC 0x004d23e0
SparkParticleController *SparkParticleController::FindController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		SparkParticleController *found = NiDynamicCast( SparkParticleController, controller );
		if ( found ) {
			return found;
		}
	}
	return 0;
}

/*
================
SparkParticleController::Create
================
*/
// FUNCTION: STBC 0x004d2430
SparkParticleController *SparkParticleController::Create( float lifeTime, float emitLife, float emitFrequency, float emitVelocity, float angleVariance, NiAVObject *emitFrom ) {
	return new SparkParticleController( lifeTime, emitLife, emitFrequency, emitVelocity, angleVariance, emitFrom );
}

/*
================
SparkParticleController::SparkParticleController
================
*/
// FUNCTION: STBC 0x004d24b0
SparkParticleController::SparkParticleController( float lifeTime_, float emitLife_, float emitFrequency_, float emitVelocity_, float angleVariance_, NiAVObject *emitFrom_ ) : PointParticleController( lifeTime_, emitLife_, emitFrequency_, emitVelocity_, angleVariance_, emitFrom_ ), tails( NULL ) {
	tailLength = 1.0f;
	tailFade = 0.2f;
}

/*
================
SparkParticleController::CreateClone
================
*/
// FUNCTION: STBC 0x004d25b0
NiObject *SparkParticleController::CreateClone() {
	SparkParticleController *clone = new SparkParticleController( 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
SparkParticleController::CopyMembers

The tails are not copied.
================
*/
// FUNCTION: STBC 0x004d2630
void SparkParticleController::CopyMembers( SparkParticleController *dest ) {
	EmitterController::CopyMembers( dest );
	dest->tailLength = tailLength;
	dest->tailFade = tailFade;
}

/*
================
SparkParticleController::CreateTarget

Builds the point particles, then the tails: a line per pair of vertices,
from a white head, blended over what is behind them.
================
*/
// FUNCTION: STBC 0x004d2660
void SparkParticleController::CreateTarget( char *textureName ) {
	PointParticleController::CreateTarget( textureName );
	if ( target ) {
		int count = ( (TriShapeParticles *)target )->GetShapeData()->GetVertexCount() * 2;
		NiPoint3 *vertices = new NiPoint3[count];
		NiColorA *tailColors = new NiColorA[count];
		unsigned char *flags = new unsigned char[count];
		for ( int i = 0; i < count; i++ ) {
			vertices[i] = NiPoint3::ZERO;
			tailColors[i].r = 1.0f;
			tailColors[i].g = 0.0f;
			tailColors[i].b = 0.0f;
			tailColors[i].a = 0.0f;
			// each head joins its tail, and not the next head
			if ( i & 1 ) {
				flags[i] = false;
			} else {
				flags[i] = true;
			}
		}
		tails = new NiLines( count, vertices, tailColors, NULL, flags );

		NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		tails->AttachProperty( vertexColor );

		NiAlphaProperty *alpha = new NiAlphaProperty;
		alpha->SetAlphaBlending( true );
		alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
		alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
		tails->AttachProperty( alpha );

		NiZBufferProperty *zBuffer = new NiZBufferProperty;
		zBuffer->SetZBufferTest( true );
		zBuffer->SetZBufferWrite( false );
		tails->AttachProperty( zBuffer );

		tails->UpdateProperties();
		tails->Update( 0.0f );
	}
}

/*
================
SparkParticleController::UpdateParticle

The tail runs from the particle back along the direction it was moving in
before the step, its far end faded.
================
*/
// FUNCTION: STBC 0x004d2980
void SparkParticleController::UpdateParticle( int index, float time, float deltaTime, float lifeFraction ) {
	NiPoint3 direction = velocities[index];
	EmitterController::UpdateParticle( index, time, deltaTime, lifeFraction );
	if ( tails ) {
		NiColorA *tailColors = tails->GetLinesData()->GetColors();
		tailColors[index * 2] = colors[index];
		tailColors[index * 2 + 1] = colors[index];
		tailColors[index * 2 + 1].a *= tailFade;
		NiPoint3 *vertices = tails->GetLinesData()->GetVertices();
		vertices[index * 2] = positions[index];
		direction.Unitize();
		vertices[index * 2 + 1] = positions[index] - direction * tailLength;
		tails->GetLinesData()->IncRevisionID();
		tails->GetLinesData()->GetBound().needUpdate = true;
	}
}

/*
================
SparkParticleController::RemoveParticle

The last tail moves into the removed particle's place, and the last pair of
vertices is hidden.
================
*/
// FUNCTION: STBC 0x004d2b70
void SparkParticleController::RemoveParticle( int index ) {
	if ( tails && index != numActive - 1 ) {
		NiLinesData *data = tails->GetLinesData();
		NiPoint3 *vertices = data->GetVertices();
		NiColorA *tailColors = data->GetColors();
		vertices[index * 2] = vertices[( numActive - 1 ) * 2];
		vertices[index * 2 + 1] = vertices[( numActive - 1 ) * 2 + 1];
		tailColors[index * 2] = tailColors[( numActive - 1 ) * 2];
		tailColors[index * 2 + 1] = tailColors[( numActive - 1 ) * 2 + 1];
		tailColors[( numActive - 1 ) * 2].a = 0.0f;
		tailColors[( numActive - 1 ) * 2 + 1].a = 0.0f;
		tails->GetLinesData()->IncRevisionID();
		tails->GetLinesData()->GetBound().needUpdate = true;
	}
	PointParticleController::RemoveParticle( index );
}

/*
================
SparkParticleController::DetachEffect
================
*/
// FUNCTION: STBC 0x004d2c90
void SparkParticleController::DetachEffect() {
	if ( tails && tails->GetParent() ) {
		tails->GetParent()->DetachChild( tails );
	}
	tails = NULL;
	EmitterController::DetachEffect();
}

/*
================
SparkParticleController::AttachEffect
================
*/
// FUNCTION: STBC 0x004d2d10
void SparkParticleController::AttachEffect( NiNode *parent ) {
	EffectController::AttachEffect( parent );
	if ( tails ) {
		parent->AttachChild( tails, false );
	}
}

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004d40a0 _$E659
// FUNCTION: STBC 0x004d40c0 _$E658

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004d2040 _$E32
// FUNCTION: STBC 0x004d2050 _$E29
// FUNCTION: STBC 0x004d2060 _$E31
// FUNCTION: STBC 0x004d2070 _$E30
// FUNCTION: STBC 0x004d2080 _$E38
// FUNCTION: STBC 0x004d2090 _$E35
// FUNCTION: STBC 0x004d20a0 _$E37
// FUNCTION: STBC 0x004d20b0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004d1c60 _$E438
// FUNCTION: STBC 0x004d1c70 _$E437
// FUNCTION: STBC 0x004d1c80 _$E442
// FUNCTION: STBC 0x004d1c90 _$E441
// FUNCTION: STBC 0x004d1ca0 _$E446
// FUNCTION: STBC 0x004d1cb0 _$E445
// FUNCTION: STBC 0x004d1cc0 _$E450
// FUNCTION: STBC 0x004d1cd0 _$E449
// FUNCTION: STBC 0x004d1ce0 _$E459
// FUNCTION: STBC 0x004d1cf0 _$E458
// FUNCTION: STBC 0x004d1d00 _$E473
// FUNCTION: STBC 0x004d1d10 _$E472
// FUNCTION: STBC 0x004d1d20 _$E477
// FUNCTION: STBC 0x004d1d30 _$E476
// FUNCTION: STBC 0x004d1d40 _$E481
// FUNCTION: STBC 0x004d1d50 _$E480
// FUNCTION: STBC 0x004d1d60 _$E484
// FUNCTION: STBC 0x004d1d70 _$E483
// FUNCTION: STBC 0x004d1d80 _$E487
// FUNCTION: STBC 0x004d1d90 _$E486
// FUNCTION: STBC 0x004d1da0 _$E491
// FUNCTION: STBC 0x004d1db0 _$E490
// FUNCTION: STBC 0x004d1dc0 _$E495
// FUNCTION: STBC 0x004d1dd0 _$E494
// FUNCTION: STBC 0x004d1de0 _$E499
// FUNCTION: STBC 0x004d1df0 _$E498
// FUNCTION: STBC 0x004d1e00 _$E502
// FUNCTION: STBC 0x004d1e10 _$E501
// FUNCTION: STBC 0x004d1e20 _$E505
// FUNCTION: STBC 0x004d1e30 _$E504
// FUNCTION: STBC 0x004d1e40 _$E508
// FUNCTION: STBC 0x004d1e50 _$E507
// FUNCTION: STBC 0x004d1e60 _$E511
// FUNCTION: STBC 0x004d1e70 _$E510
// FUNCTION: STBC 0x004d1e80 _$E514
// FUNCTION: STBC 0x004d1e90 _$E513
// FUNCTION: STBC 0x004d1ea0 _$E517
// FUNCTION: STBC 0x004d1eb0 _$E516
// FUNCTION: STBC 0x004d1ec0 _$E525
// FUNCTION: STBC 0x004d1ed0 _$E524
// FUNCTION: STBC 0x004d1ee0 _$E529
// FUNCTION: STBC 0x004d1ef0 _$E528
// FUNCTION: STBC 0x004d1f00 _$E532
// FUNCTION: STBC 0x004d1f10 _$E531
// FUNCTION: STBC 0x004d1f20 _$E536
// FUNCTION: STBC 0x004d1f30 _$E535
// FUNCTION: STBC 0x004d1f40 _$E540
// FUNCTION: STBC 0x004d1f50 _$E539
// FUNCTION: STBC 0x004d1f60 _$E544
// FUNCTION: STBC 0x004d1f70 _$E543
// FUNCTION: STBC 0x004d1f80 _$E548
// FUNCTION: STBC 0x004d1f90 _$E547
// FUNCTION: STBC 0x004d1fa0 _$E552
// FUNCTION: STBC 0x004d1fb0 _$E551
// FUNCTION: STBC 0x004d1fc0 _$E556
// FUNCTION: STBC 0x004d1fd0 _$E555
// FUNCTION: STBC 0x004d1fe0 _$E560
// FUNCTION: STBC 0x004d1ff0 _$E559
// FUNCTION: STBC 0x004d2000 _$E564
// FUNCTION: STBC 0x004d2010 _$E563
// FUNCTION: STBC 0x004d2020 _$E568
// FUNCTION: STBC 0x004d2030 _$E567
// FUNCTION: STBC 0x004d20c0 _$E571
// FUNCTION: STBC 0x004d20d0 _$E570
// FUNCTION: STBC 0x004d20e0 _$E574
// FUNCTION: STBC 0x004d20f0 _$E573
// FUNCTION: STBC 0x004d2100 _$E578
// FUNCTION: STBC 0x004d2110 _$E577
// FUNCTION: STBC 0x004d2120 _$E582
// FUNCTION: STBC 0x004d2130 _$E581
// FUNCTION: STBC 0x004d2140 _$E586
// FUNCTION: STBC 0x004d2150 _$E585
// FUNCTION: STBC 0x004d2160 _$E590
// FUNCTION: STBC 0x004d2170 _$E589
// FUNCTION: STBC 0x004d2180 _$E68
// FUNCTION: STBC 0x004d2190 _$E67
// FUNCTION: STBC 0x004d21a0 _$E72
// FUNCTION: STBC 0x004d21b0 _$E71
// FUNCTION: STBC 0x004d21c0 _$E594
// FUNCTION: STBC 0x004d21d0 _$E593
// FUNCTION: STBC 0x004d21e0 _$E598
// FUNCTION: STBC 0x004d21f0 _$E597
// FUNCTION: STBC 0x004d2200 _$E603
// FUNCTION: STBC 0x004d2210 _$E602
// FUNCTION: STBC 0x004d2220 _$E76
// FUNCTION: STBC 0x004d2230 _$E75
// FUNCTION: STBC 0x004d2240 _$E607
// FUNCTION: STBC 0x004d2250 _$E606
// FUNCTION: STBC 0x004d2260 _$E611
// FUNCTION: STBC 0x004d2270 _$E610
// FUNCTION: STBC 0x004d2280 _$E614
// FUNCTION: STBC 0x004d2290 _$E613
// FUNCTION: STBC 0x004d22a0 _$E80
// FUNCTION: STBC 0x004d22b0 _$E79
// FUNCTION: STBC 0x004d22c0 _$E617
// FUNCTION: STBC 0x004d22d0 _$E616
// FUNCTION: STBC 0x004d22e0 _$E84
// FUNCTION: STBC 0x004d22f0 _$E83
// FUNCTION: STBC 0x004d2300 _$E621
// FUNCTION: STBC 0x004d2310 _$E620
// FUNCTION: STBC 0x004d2320 _$E625
// FUNCTION: STBC 0x004d2330 _$E624
// FUNCTION: STBC 0x004d2340 _$E88
// FUNCTION: STBC 0x004d2350 _$E87
// FUNCTION: STBC 0x004d2360 _$E110
// FUNCTION: STBC 0x004d2370 _$E109
// FUNCTION: STBC 0x004d37f0 _$E117
// FUNCTION: STBC 0x004d3800 _$E116
// FUNCTION: STBC 0x004d3810 _$E130
// FUNCTION: STBC 0x004d3820 _$E129
// FUNCTION: STBC 0x004d3830 _$E135
// FUNCTION: STBC 0x004d3840 _$E134
// FUNCTION: STBC 0x004d3850 _$E142
// FUNCTION: STBC 0x004d3860 _$E141
// FUNCTION: STBC 0x004d3920 _$E146
// FUNCTION: STBC 0x004d3930 _$E145
// FUNCTION: STBC 0x004d3940 _$E150
// FUNCTION: STBC 0x004d3950 _$E149
// FUNCTION: STBC 0x004d3960 _$E157
// FUNCTION: STBC 0x004d3970 _$E156
// FUNCTION: STBC 0x004d3980 _$E167
// FUNCTION: STBC 0x004d3990 _$E166
// FUNCTION: STBC 0x004d39a0 _$E171
// FUNCTION: STBC 0x004d39b0 _$E170
// FUNCTION: STBC 0x004d39c0 _$E176
// FUNCTION: STBC 0x004d39d0 _$E175
// FUNCTION: STBC 0x004d39e0 _$E188
// FUNCTION: STBC 0x004d39f0 _$E187
// FUNCTION: STBC 0x004d3a00 _$E192
// FUNCTION: STBC 0x004d3a10 _$E191
// FUNCTION: STBC 0x004d3a20 _$E196
// FUNCTION: STBC 0x004d3a30 _$E195
// FUNCTION: STBC 0x004d3a40 _$E203
// FUNCTION: STBC 0x004d3a50 _$E202
// FUNCTION: STBC 0x004d3a60 _$E207
// FUNCTION: STBC 0x004d3a70 _$E206
// FUNCTION: STBC 0x004d3a80 _$E213
// FUNCTION: STBC 0x004d3a90 _$E212
// FUNCTION: STBC 0x004d3aa0 _$E217
// FUNCTION: STBC 0x004d3ab0 _$E216
// FUNCTION: STBC 0x004d3ac0 _$E221
// FUNCTION: STBC 0x004d3ad0 _$E220
// FUNCTION: STBC 0x004d3ae0 _$E225
// FUNCTION: STBC 0x004d3af0 _$E224
// FUNCTION: STBC 0x004d3b00 _$E229
// FUNCTION: STBC 0x004d3b10 _$E228
// FUNCTION: STBC 0x004d3b20 _$E233
// FUNCTION: STBC 0x004d3b30 _$E232
// FUNCTION: STBC 0x004d3b40 _$E237
// FUNCTION: STBC 0x004d3b50 _$E236
// FUNCTION: STBC 0x004d3b60 _$E241
// FUNCTION: STBC 0x004d3b70 _$E240
// FUNCTION: STBC 0x004d3b80 _$E245
// FUNCTION: STBC 0x004d3b90 _$E244
// FUNCTION: STBC 0x004d3ba0 _$E249
// FUNCTION: STBC 0x004d3bb0 _$E248
// FUNCTION: STBC 0x004d3bc0 _$E253
// FUNCTION: STBC 0x004d3bd0 _$E252
// FUNCTION: STBC 0x004d3be0 _$E258
// FUNCTION: STBC 0x004d3bf0 _$E257
// FUNCTION: STBC 0x004d3c00 _$E262
// FUNCTION: STBC 0x004d3c10 _$E261
// FUNCTION: STBC 0x004d3c20 _$E267
// FUNCTION: STBC 0x004d3c30 _$E266
// FUNCTION: STBC 0x004d3c40 _$E271
// FUNCTION: STBC 0x004d3c50 _$E270
// FUNCTION: STBC 0x004d3c60 _$E275
// FUNCTION: STBC 0x004d3c70 _$E274
// FUNCTION: STBC 0x004d3c80 _$E279
// FUNCTION: STBC 0x004d3c90 _$E278
// FUNCTION: STBC 0x004d3ca0 _$E283
// FUNCTION: STBC 0x004d3cb0 _$E282
// FUNCTION: STBC 0x004d3cc0 _$E288
// FUNCTION: STBC 0x004d3cd0 _$E287
// FUNCTION: STBC 0x004d3ce0 _$E292
// FUNCTION: STBC 0x004d3cf0 _$E291
// FUNCTION: STBC 0x004d3d00 _$E296
// FUNCTION: STBC 0x004d3d10 _$E295
// FUNCTION: STBC 0x004d3d20 _$E300
// FUNCTION: STBC 0x004d3d30 _$E299
// FUNCTION: STBC 0x004d3d40 _$E306
// FUNCTION: STBC 0x004d3d50 _$E305
// FUNCTION: STBC 0x004d3d60 _$E311
// FUNCTION: STBC 0x004d3d70 _$E310
// FUNCTION: STBC 0x004d3d80 _$E316
// FUNCTION: STBC 0x004d3d90 _$E315
// FUNCTION: STBC 0x004d3da0 _$E320
// FUNCTION: STBC 0x004d3db0 _$E319
// FUNCTION: STBC 0x004d3dc0 _$E325
// FUNCTION: STBC 0x004d3dd0 _$E324
// FUNCTION: STBC 0x004d3de0 _$E329
// FUNCTION: STBC 0x004d3df0 _$E328
// FUNCTION: STBC 0x004d3e00 _$E333
// FUNCTION: STBC 0x004d3e10 _$E332
// FUNCTION: STBC 0x004d3e20 _$E338
// FUNCTION: STBC 0x004d3e30 _$E337
// FUNCTION: STBC 0x004d3e40 _$E342
// FUNCTION: STBC 0x004d3e50 _$E341
// FUNCTION: STBC 0x004d3e60 _$E347
// FUNCTION: STBC 0x004d3e70 _$E346
// FUNCTION: STBC 0x004d3e80 _$E351
// FUNCTION: STBC 0x004d3e90 _$E350
// FUNCTION: STBC 0x004d3ea0 _$E355
// FUNCTION: STBC 0x004d3eb0 _$E354
// FUNCTION: STBC 0x004d3ec0 _$E360
// FUNCTION: STBC 0x004d3ed0 _$E359
// FUNCTION: STBC 0x004d3ee0 _$E365
// FUNCTION: STBC 0x004d3ef0 _$E364
// FUNCTION: STBC 0x004d3f00 _$E369
// FUNCTION: STBC 0x004d3f10 _$E368
// FUNCTION: STBC 0x004d3f20 _$E373
// FUNCTION: STBC 0x004d3f30 _$E372
// FUNCTION: STBC 0x004d3f40 _$E377
// FUNCTION: STBC 0x004d3f50 _$E376
// FUNCTION: STBC 0x004d3f60 _$E381
// FUNCTION: STBC 0x004d3f70 _$E380
// FUNCTION: STBC 0x004d3f80 _$E385
// FUNCTION: STBC 0x004d3f90 _$E384
// FUNCTION: STBC 0x004d3fa0 _$E389
// FUNCTION: STBC 0x004d3fb0 _$E388
// FUNCTION: STBC 0x004d3fc0 _$E393
// FUNCTION: STBC 0x004d3fd0 _$E392
// FUNCTION: STBC 0x004d3fe0 _$E397
// FUNCTION: STBC 0x004d3ff0 _$E396
// FUNCTION: STBC 0x004d4000 _$E402
// FUNCTION: STBC 0x004d4010 _$E401
// FUNCTION: STBC 0x004d4020 _$E406
// FUNCTION: STBC 0x004d4030 _$E405
// FUNCTION: STBC 0x004d4040 _$E411
// FUNCTION: STBC 0x004d4050 _$E410
// FUNCTION: STBC 0x004d4060 _$E416
// FUNCTION: STBC 0x004d4070 _$E415
// FUNCTION: STBC 0x004d40d0 _$E420
// FUNCTION: STBC 0x004d40e0 _$E419
// FUNCTION: STBC 0x004d40f0 _$E425
// FUNCTION: STBC 0x004d4100 _$E424
// FUNCTION: STBC 0x004d4110 _$E429
// FUNCTION: STBC 0x004d4120 _$E428

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004d2d40 _$E650
// FUNCTION: STBC 0x004d2d50 _$E646
// FUNCTION: STBC 0x004d2d70 _$E649
// FUNCTION: STBC 0x004d2d80 _$E647
// DATA: STBC 0x985478 ?rtti@TexturedSparksController@@2VNiRTTI@@B
const NiRTTI TexturedSparksController::rtti( "TexturedSparksController", &EmitterController::rtti );

/*
================
TexturedSparksController::FindController
================
*/
// FUNCTION: STBC 0x004d2da0
TexturedSparksController *TexturedSparksController::FindController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		TexturedSparksController *found = NiDynamicCast( TexturedSparksController, controller );
		if ( found ) {
			return found;
		}
	}
	return 0;
}

/*
================
TexturedSparksController::Create
================
*/
// FUNCTION: STBC 0x004d2df0
TexturedSparksController *TexturedSparksController::Create( float lifeTime, float emitLife, float emitFrequency, float emitVelocity, float angleVariance, NiAVObject *emitFrom ) {
	return new TexturedSparksController( lifeTime, emitLife, emitFrequency, emitVelocity, angleVariance, emitFrom );
}

/*
================
TexturedSparksController::TexturedSparksController
================
*/
// FUNCTION: STBC 0x004d2e70
TexturedSparksController::TexturedSparksController( float lifeTime_, float emitLife_, float emitFrequency_, float emitVelocity_, float angleVariance_, NiAVObject *emitFrom_ )
	: EmitterController( lifeTime_, emitLife_, emitFrequency_, emitVelocity_, angleVariance_, emitFrom_ ) {
	directions = NULL;
	dimensions = NULL;
}

/*
================
TexturedSparksController::CreateClone
================
*/
// FUNCTION: STBC 0x004d2f90
NiObject *TexturedSparksController::CreateClone() {
	TexturedSparksController *clone = new TexturedSparksController( 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
TexturedSparksController::CopyMembers
================
*/
// FUNCTION: STBC 0x004d3010
void TexturedSparksController::CopyMembers( TexturedSparksController *dest ) {
	EmitterController::CopyMembers( dest );
}

/*
================
TexturedSparksController::CreateTarget

Builds a quad per particle over the target's own arrays, textured with the
named image when there is one and added to what is behind it. Without
dimensions of their own the quads take the first dimension key's size.
================
*/
// FUNCTION: STBC 0x004d3020
void TexturedSparksController::CreateTarget( char *textureName ) {
	// MATCH-PENDING: R17, exact only with KeyArray's invented GetKeys (one more inline site): only the inline budget shows it
	if ( numParticles <= 0 ) {
		AllocateParticles();
		if ( numParticles <= 0 ) {
			return;
		}
	}

	TriShapeOrientedParticles *particles = new TriShapeOrientedParticles( numParticles, false, true, dimensionKeys.GetCount() > 1, true );
	particles->SetTextureCoordinates();

	if ( textureName ) {
		NiTextureProperty *texture = new NiTextureProperty;
		texture->SetImage( g_kImageManager.GetImage( textureName, true, true ) );
		particles->AttachProperty( texture );

		NiTextureModeProperty *textureMode = new NiTextureModeProperty;
		textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
		textureMode->SetFilterMode( g_kImageManager.GetTextureFilterMode() );
		particles->AttachProperty( textureMode );
	}

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	particles->AttachProperty( vertexColor );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );
	alpha->SetAlphaBlending( true );
	particles->AttachProperty( alpha );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	particles->AttachProperty( zBuffer );

	particles->UpdateProperties();
	particles->SetActiveParticleCount( 0 );
	dimensions = particles->GetDimensions();
	positions = particles->GetPositions();
	colors = particles->GetParticleColors();
	directions = particles->GetDirections();
	if ( dimensions == NULL && dimensionKeys.GetCount() != 0 ) {
		NiLinPosKey *keys = dimensionKeys.GetKeys();
		particles->SetDefaultDimensions( NiPoint2( keys[0].GetPos().x, keys[0].GetPos().y ) );
	}
	SetTarget( particles );
}

/*
================
TexturedSparksController::AddDimensionKey
================
*/
// FUNCTION: STBC 0x004d33d0
void TexturedSparksController::AddDimensionKey( float time, float width, float length ) {
	dimensionKeys.Insert( NiLinPosKey( time, NiPoint3( width, length, 0.0f ) ) );
}

/*
================
TexturedSparksController::UpdateParticle

The quad lies along the particle's velocity, sized by the dimension keys.
================
*/
// FUNCTION: STBC 0x004d3570
void TexturedSparksController::UpdateParticle( int index, float time, float deltaTime, float lifeFraction ) {
	directions[index] = velocities[index];
	directions[index].Unitize();
	EmitterController::UpdateParticle( index, time, deltaTime, lifeFraction );
	if ( dimensions ) {
		int count = dimensionKeys.GetCount();
		NiLinPosKey *keys = dimensionKeys.GetKeys();
		for ( int i = 0; i < count; i++ ) {
			if ( keys[i].GetTime() > lifeFraction ) {
				if ( i == 0 ) {
					dimensions[index].x = keys[0].GetPos().x;
					dimensions[index].y = keys[0].GetPos().y;
				} else {
					NiPosKey::InterpFunction interpolate = NiPosKey::interpFunctions[NiPosKey::LINKEY];
					float time0 = keys[i - 1].GetTime();
					NiPoint3 dimension = interpolate( ( lifeFraction - time0 ) / ( keys[i].GetTime() - time0 ), &keys[i - 1], &keys[i] );
					dimensions[index].x = dimension.x;
					dimensions[index].y = dimension.y;
				}
				break;
			}
		}
		// BUG: the last key's dimensions are always stored, over the ones
		// just found
		dimensions[index].x = keys[count - 1].GetPos().x;
		dimensions[index].y = keys[count - 1].GetPos().y;
	}
}

/*
================
TexturedSparksController::RemoveParticle
================
*/
// FUNCTION: STBC 0x004d3700
void TexturedSparksController::RemoveParticle( int index ) {
	EmitterController::RemoveParticle( index );
	if ( target ) {
		( (TriShapeParticles *)target )->SetActiveParticleCount( numActive );
	}
}

/*
================
TexturedSparksController::EmitParticle
================
*/
// FUNCTION: STBC 0x004d3730
bool TexturedSparksController::EmitParticle( float time ) {
	if ( EmitterController::EmitParticle( time ) ) {
		if ( target ) {
			( (TriShapeParticles *)target )->SetActiveParticleCount( numActive );
		}
		return true;
	}
	return false;
}

/*
================
TexturedSparksController::RemoveAllParticles
================
*/
// FUNCTION: STBC 0x004d3770
void TexturedSparksController::RemoveAllParticles() {
	EmitterController::RemoveAllParticles();
	if ( target ) {
		( (TriShapeParticles *)target )->SetActiveParticleCount( 0 );
	}
}

/*
================
TexturedSparksController::Update
================
*/
// FUNCTION: STBC 0x004d3790
void TexturedSparksController::Update( float time ) {
	EmitterController::Update( time );
	if ( target ) {
		( (TriShapeParticles *)target )->InvalidateBound();
	}
}

/*
================
TexturedSparksController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x004d37b0
bool TexturedSparksController::TargetIsRequiredType() const {
	if ( !target ) {
		return false;
	}
	return target->IsKindOf( &TriShapeOrientedParticles::rtti );
}
