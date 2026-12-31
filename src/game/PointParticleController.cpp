/*
===============================================================================

	PointParticleController.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "PointParticleController.h"
#include "TriShapeParticles.h"
#include "ImageManagerClass.h"
#include "NiAlphaProperty.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004d1bd0 _$E762
// FUNCTION: STBC 0x004d1bf0 _$E761

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004d0ab0 _$E36
// FUNCTION: STBC 0x004d0ac0 _$E33
// FUNCTION: STBC 0x004d0ad0 _$E35
// FUNCTION: STBC 0x004d0ae0 _$E34
// FUNCTION: STBC 0x004d0af0 _$E42
// FUNCTION: STBC 0x004d0b00 _$E39
// FUNCTION: STBC 0x004d0b10 _$E41
// FUNCTION: STBC 0x004d0b20 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004d06d0 _$E550
// FUNCTION: STBC 0x004d06e0 _$E549
// FUNCTION: STBC 0x004d06f0 _$E554
// FUNCTION: STBC 0x004d0700 _$E553
// FUNCTION: STBC 0x004d0710 _$E558
// FUNCTION: STBC 0x004d0720 _$E557
// FUNCTION: STBC 0x004d0730 _$E562
// FUNCTION: STBC 0x004d0740 _$E561
// FUNCTION: STBC 0x004d0750 _$E571
// FUNCTION: STBC 0x004d0760 _$E570
// FUNCTION: STBC 0x004d0770 _$E585
// FUNCTION: STBC 0x004d0780 _$E584
// FUNCTION: STBC 0x004d0790 _$E589
// FUNCTION: STBC 0x004d07a0 _$E588
// FUNCTION: STBC 0x004d07b0 _$E593
// FUNCTION: STBC 0x004d07c0 _$E592
// FUNCTION: STBC 0x004d07d0 _$E596
// FUNCTION: STBC 0x004d07e0 _$E595
// FUNCTION: STBC 0x004d07f0 _$E599
// FUNCTION: STBC 0x004d0800 _$E598
// FUNCTION: STBC 0x004d0810 _$E603
// FUNCTION: STBC 0x004d0820 _$E602
// FUNCTION: STBC 0x004d0830 _$E607
// FUNCTION: STBC 0x004d0840 _$E606
// FUNCTION: STBC 0x004d0850 _$E611
// FUNCTION: STBC 0x004d0860 _$E610
// FUNCTION: STBC 0x004d0870 _$E614
// FUNCTION: STBC 0x004d0880 _$E613
// FUNCTION: STBC 0x004d0890 _$E617
// FUNCTION: STBC 0x004d08a0 _$E616
// FUNCTION: STBC 0x004d08b0 _$E620
// FUNCTION: STBC 0x004d08c0 _$E619
// FUNCTION: STBC 0x004d08d0 _$E623
// FUNCTION: STBC 0x004d08e0 _$E622
// FUNCTION: STBC 0x004d08f0 _$E626
// FUNCTION: STBC 0x004d0900 _$E625
// FUNCTION: STBC 0x004d0910 _$E629
// FUNCTION: STBC 0x004d0920 _$E628
// FUNCTION: STBC 0x004d0930 _$E637
// FUNCTION: STBC 0x004d0940 _$E636
// FUNCTION: STBC 0x004d0950 _$E641
// FUNCTION: STBC 0x004d0960 _$E640
// FUNCTION: STBC 0x004d0970 _$E644
// FUNCTION: STBC 0x004d0980 _$E643
// FUNCTION: STBC 0x004d0990 _$E648
// FUNCTION: STBC 0x004d09a0 _$E647
// FUNCTION: STBC 0x004d09b0 _$E652
// FUNCTION: STBC 0x004d09c0 _$E651
// FUNCTION: STBC 0x004d09d0 _$E656
// FUNCTION: STBC 0x004d09e0 _$E655
// FUNCTION: STBC 0x004d09f0 _$E660
// FUNCTION: STBC 0x004d0a00 _$E659
// FUNCTION: STBC 0x004d0a10 _$E664
// FUNCTION: STBC 0x004d0a20 _$E663
// FUNCTION: STBC 0x004d0a30 _$E668
// FUNCTION: STBC 0x004d0a40 _$E667
// FUNCTION: STBC 0x004d0a50 _$E672
// FUNCTION: STBC 0x004d0a60 _$E671
// FUNCTION: STBC 0x004d0a70 _$E676
// FUNCTION: STBC 0x004d0a80 _$E675
// FUNCTION: STBC 0x004d0a90 _$E680
// FUNCTION: STBC 0x004d0aa0 _$E679
// FUNCTION: STBC 0x004d0b30 _$E683
// FUNCTION: STBC 0x004d0b40 _$E682
// FUNCTION: STBC 0x004d0b50 _$E686
// FUNCTION: STBC 0x004d0b60 _$E685
// FUNCTION: STBC 0x004d0b70 _$E690
// FUNCTION: STBC 0x004d0b80 _$E689
// FUNCTION: STBC 0x004d0b90 _$E694
// FUNCTION: STBC 0x004d0ba0 _$E693
// FUNCTION: STBC 0x004d0bb0 _$E698
// FUNCTION: STBC 0x004d0bc0 _$E697
// FUNCTION: STBC 0x004d0bd0 _$E702
// FUNCTION: STBC 0x004d0be0 _$E701
// FUNCTION: STBC 0x004d0bf0 _$E87
// FUNCTION: STBC 0x004d0c00 _$E86
// FUNCTION: STBC 0x004d0c10 _$E91
// FUNCTION: STBC 0x004d0c20 _$E90
// FUNCTION: STBC 0x004d0c30 _$E706
// FUNCTION: STBC 0x004d0c40 _$E705
// FUNCTION: STBC 0x004d0c50 _$E710
// FUNCTION: STBC 0x004d0c60 _$E709
// FUNCTION: STBC 0x004d0c70 _$E715
// FUNCTION: STBC 0x004d0c80 _$E714
// FUNCTION: STBC 0x004d0c90 _$E111
// FUNCTION: STBC 0x004d0ca0 _$E110
// FUNCTION: STBC 0x004d0cb0 _$E719
// FUNCTION: STBC 0x004d0cc0 _$E718
// FUNCTION: STBC 0x004d0cd0 _$E723
// FUNCTION: STBC 0x004d0ce0 _$E722
// FUNCTION: STBC 0x004d0cf0 _$E726
// FUNCTION: STBC 0x004d0d00 _$E725
// FUNCTION: STBC 0x004d0d10 _$E115
// FUNCTION: STBC 0x004d0d20 _$E114
// FUNCTION: STBC 0x004d0d30 _$E729
// FUNCTION: STBC 0x004d0d40 _$E728
// FUNCTION: STBC 0x004d0d50 _$E733
// FUNCTION: STBC 0x004d0d60 _$E732
// FUNCTION: STBC 0x004d0d70 _$E119
// FUNCTION: STBC 0x004d0d80 _$E118
// FUNCTION: STBC 0x004d0d90 _$E737
// FUNCTION: STBC 0x004d0da0 _$E736
// FUNCTION: STBC 0x004d0db0 _$E123
// FUNCTION: STBC 0x004d0dc0 _$E122
// FUNCTION: STBC 0x004d0dd0 _$E129
// FUNCTION: STBC 0x004d0de0 _$E128
// FUNCTION: STBC 0x004d13f0 _$E140
// FUNCTION: STBC 0x004d1400 _$E139
// FUNCTION: STBC 0x004d1410 _$E154
// FUNCTION: STBC 0x004d1420 _$E153
// FUNCTION: STBC 0x004d1430 _$E159
// FUNCTION: STBC 0x004d1440 _$E158
// FUNCTION: STBC 0x004d1450 _$E168
// FUNCTION: STBC 0x004d1460 _$E167
// FUNCTION: STBC 0x004d1470 _$E172
// FUNCTION: STBC 0x004d1480 _$E171
// FUNCTION: STBC 0x004d1490 _$E179
// FUNCTION: STBC 0x004d14a0 _$E178
// FUNCTION: STBC 0x004d14b0 _$E186
// FUNCTION: STBC 0x004d14c0 _$E185
// FUNCTION: STBC 0x004d14d0 _$E196
// FUNCTION: STBC 0x004d14e0 _$E195
// FUNCTION: STBC 0x004d14f0 _$E200
// FUNCTION: STBC 0x004d1500 _$E199
// FUNCTION: STBC 0x004d1510 _$E205
// FUNCTION: STBC 0x004d1520 _$E204
// FUNCTION: STBC 0x004d1530 _$E210
// FUNCTION: STBC 0x004d1540 _$E209
// FUNCTION: STBC 0x004d1550 _$E219
// FUNCTION: STBC 0x004d1560 _$E218
// FUNCTION: STBC 0x004d1570 _$E223
// FUNCTION: STBC 0x004d1580 _$E222
// FUNCTION: STBC 0x004d1590 _$E230
// FUNCTION: STBC 0x004d15a0 _$E229
// FUNCTION: STBC 0x004d15b0 _$E234
// FUNCTION: STBC 0x004d15c0 _$E233
// FUNCTION: STBC 0x004d15d0 _$E240
// FUNCTION: STBC 0x004d15e0 _$E239
// FUNCTION: STBC 0x004d15f0 _$E244
// FUNCTION: STBC 0x004d1600 _$E243
// FUNCTION: STBC 0x004d1610 _$E248
// FUNCTION: STBC 0x004d1620 _$E247
// FUNCTION: STBC 0x004d1630 _$E252
// FUNCTION: STBC 0x004d1640 _$E251
// FUNCTION: STBC 0x004d1650 _$E256
// FUNCTION: STBC 0x004d1660 _$E255
// FUNCTION: STBC 0x004d1670 _$E260
// FUNCTION: STBC 0x004d1680 _$E259
// FUNCTION: STBC 0x004d1690 _$E264
// FUNCTION: STBC 0x004d16a0 _$E263
// FUNCTION: STBC 0x004d16b0 _$E268
// FUNCTION: STBC 0x004d16c0 _$E267
// FUNCTION: STBC 0x004d16d0 _$E272
// FUNCTION: STBC 0x004d16e0 _$E271
// FUNCTION: STBC 0x004d16f0 _$E276
// FUNCTION: STBC 0x004d1700 _$E275
// FUNCTION: STBC 0x004d1710 _$E281
// FUNCTION: STBC 0x004d1720 _$E280
// FUNCTION: STBC 0x004d1730 _$E286
// FUNCTION: STBC 0x004d1740 _$E285
// FUNCTION: STBC 0x004d1750 _$E290
// FUNCTION: STBC 0x004d1760 _$E289
// FUNCTION: STBC 0x004d1770 _$E295
// FUNCTION: STBC 0x004d1780 _$E294
// FUNCTION: STBC 0x004d1790 _$E299
// FUNCTION: STBC 0x004d17a0 _$E298
// FUNCTION: STBC 0x004d17b0 _$E303
// FUNCTION: STBC 0x004d17c0 _$E302
// FUNCTION: STBC 0x004d17d0 _$E307
// FUNCTION: STBC 0x004d17e0 _$E306
// FUNCTION: STBC 0x004d17f0 _$E311
// FUNCTION: STBC 0x004d1800 _$E310
// FUNCTION: STBC 0x004d1810 _$E316
// FUNCTION: STBC 0x004d1820 _$E315
// FUNCTION: STBC 0x004d1830 _$E320
// FUNCTION: STBC 0x004d1840 _$E319
// FUNCTION: STBC 0x004d1850 _$E324
// FUNCTION: STBC 0x004d1860 _$E323
// FUNCTION: STBC 0x004d1870 _$E328
// FUNCTION: STBC 0x004d1880 _$E327
// FUNCTION: STBC 0x004d1890 _$E334
// FUNCTION: STBC 0x004d18a0 _$E333
// FUNCTION: STBC 0x004d18b0 _$E339
// FUNCTION: STBC 0x004d18c0 _$E338
// FUNCTION: STBC 0x004d18d0 _$E344
// FUNCTION: STBC 0x004d18e0 _$E343
// FUNCTION: STBC 0x004d18f0 _$E348
// FUNCTION: STBC 0x004d1900 _$E347
// FUNCTION: STBC 0x004d1910 _$E353
// FUNCTION: STBC 0x004d1920 _$E352
// FUNCTION: STBC 0x004d1930 _$E357
// FUNCTION: STBC 0x004d1940 _$E356
// FUNCTION: STBC 0x004d1950 _$E361
// FUNCTION: STBC 0x004d1960 _$E360
// FUNCTION: STBC 0x004d1970 _$E366
// FUNCTION: STBC 0x004d1980 _$E365
// FUNCTION: STBC 0x004d1990 _$E370
// FUNCTION: STBC 0x004d19a0 _$E369
// FUNCTION: STBC 0x004d19b0 _$E375
// FUNCTION: STBC 0x004d19c0 _$E374
// FUNCTION: STBC 0x004d19d0 _$E379
// FUNCTION: STBC 0x004d19e0 _$E378
// FUNCTION: STBC 0x004d19f0 _$E383
// FUNCTION: STBC 0x004d1a00 _$E382
// FUNCTION: STBC 0x004d1a10 _$E388
// FUNCTION: STBC 0x004d1a20 _$E387
// FUNCTION: STBC 0x004d1a30 _$E393
// FUNCTION: STBC 0x004d1a40 _$E392
// FUNCTION: STBC 0x004d1a50 _$E397
// FUNCTION: STBC 0x004d1a60 _$E396
// FUNCTION: STBC 0x004d1a70 _$E401
// FUNCTION: STBC 0x004d1a80 _$E400
// FUNCTION: STBC 0x004d1a90 _$E406
// FUNCTION: STBC 0x004d1aa0 _$E405
// FUNCTION: STBC 0x004d1ab0 _$E410
// FUNCTION: STBC 0x004d1ac0 _$E409
// FUNCTION: STBC 0x004d1ad0 _$E414
// FUNCTION: STBC 0x004d1ae0 _$E413
// FUNCTION: STBC 0x004d1af0 _$E418
// FUNCTION: STBC 0x004d1b00 _$E417
// FUNCTION: STBC 0x004d1b10 _$E422
// FUNCTION: STBC 0x004d1b20 _$E421
// FUNCTION: STBC 0x004d1b30 _$E431
// FUNCTION: STBC 0x004d1b40 _$E430
// FUNCTION: STBC 0x004d1b50 _$E436
// FUNCTION: STBC 0x004d1b60 _$E435
// FUNCTION: STBC 0x004d1b70 _$E440
// FUNCTION: STBC 0x004d1b80 _$E439
// FUNCTION: STBC 0x004d1b90 _$E445
// FUNCTION: STBC 0x004d1ba0 _$E444
// FUNCTION: STBC 0x004d1bb0 _$E450
// FUNCTION: STBC 0x004d1bc0 _$E449
// FUNCTION: STBC 0x004d1c00 _$E520
// FUNCTION: STBC 0x004d1c10 _$E519
// FUNCTION: STBC 0x004d1c20 _$E525
// FUNCTION: STBC 0x004d1c30 _$E524
// FUNCTION: STBC 0x004d1c40 _$E529
// FUNCTION: STBC 0x004d1c50 _$E528

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004d0df0 _$E750
// FUNCTION: STBC 0x004d0e00 _$E746
// FUNCTION: STBC 0x004d0e20 _$E749
// FUNCTION: STBC 0x004d0e30 _$E747
// DATA: STBC 0x00985238 ?rtti@PointParticleController@@2VNiRTTI@@B
const NiRTTI PointParticleController::rtti( "PointParticleController", &EmitterController::rtti );

/*
================
PointParticleController::FindController
================
*/
// FUNCTION: STBC 0x004d0e50
PointParticleController *PointParticleController::FindController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		PointParticleController *pointController = NiDynamicCast( PointParticleController, controller );
		if ( pointController ) {
			return pointController;
		}
	}
	return 0;
}

/*
================
PointParticleController::Create
================
*/
// FUNCTION: STBC 0x004d0ea0
PointParticleController *PointParticleController::Create( float lifeTime, float emitLife, float emitFrequency ) {
	return new PointParticleController( lifeTime, emitLife, emitFrequency, 1.0f, 0.0f, NULL );
}

/*
================
PointParticleController::PointParticleController

The emitter is built without an emit object.
================
*/
// FUNCTION: STBC 0x004d0f20
// BUG: emitFrom_ is dropped, so the object the Create functions of the particle controllers take is never used
PointParticleController::PointParticleController( float lifeTime_, float emitLife_, float emitFrequency_, float emitVelocity_, float angleVariance_, NiAVObject *emitFrom_ ) : EmitterController( lifeTime_, emitLife_, emitFrequency_, emitVelocity_, angleVariance_, NULL ) {
}

/*
================
PointParticleController::RemoveParticle

Also shrinks the drawn quads to the live particles.
================
*/
// FUNCTION: STBC 0x004d0f90
void PointParticleController::RemoveParticle( int index ) {
	EmitterController::RemoveParticle( index );
	( (TriShapeParticles *)target )->SetActiveParticleCount( numActive );
}

/*
================
PointParticleController::EmitParticle
================
*/
// FUNCTION: STBC 0x004d0fc0
bool PointParticleController::EmitParticle( float time ) {
	if ( EmitterController::EmitParticle( time ) ) {
		( (TriShapeParticles *)target )->SetActiveParticleCount( numActive );
		return true;
	}
	return false;
}

/*
================
PointParticleController::Update
================
*/
// FUNCTION: STBC 0x004d0ff0
void PointParticleController::Update( float time ) {
	EmitterController::Update( time );
	if ( target ) {
		( (TriShapeParticles *)target )->InvalidateBound();
	}
}

/*
================
PointParticleController::CreateTarget

Builds a quad per particle over the target's own arrays, textured with the
named image when there is one and blended over what is behind it.
================
*/
// FUNCTION: STBC 0x004d1010
void PointParticleController::CreateTarget( char *textureName ) {
	if ( numParticles <= 0 ) {
		AllocateParticles();
		if ( numParticles <= 0 ) {
			return;
		}
	}

	TriShapeParticles *particles = new TriShapeParticles( numParticles, false, true, true, true );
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
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
	alpha->SetAlphaBlending( true );
	particles->AttachProperty( alpha );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	particles->AttachProperty( zBuffer );

	particles->UpdateProperties();
	particles->SetActiveParticleCount( 0 );
	sizes = particles->GetSizes();
	positions = particles->GetPositions();
	colors = particles->GetParticleColors();
	SetTarget( particles );
}

/*
================
PointParticleController::RemoveAllParticles
================
*/
// FUNCTION: STBC 0x004d1390
void PointParticleController::RemoveAllParticles() {
	if ( target ) {
		( (TriShapeParticles *)target )->SetActiveParticleCount( 0 );
	}
	EmitterController::RemoveAllParticles();
}

/*
================
PointParticleController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x004d13b0
bool PointParticleController::TargetIsRequiredType() const {
	if ( !target ) {
		return false;
	}
	return target->IsKindOf( &TriShapeParticles::rtti );
}

/*
================
PointParticleController::GetTargetType

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x004d13e0
const NiRTTI *PointParticleController::GetTargetType() {
	return &TriShapeParticles::rtti;
}
