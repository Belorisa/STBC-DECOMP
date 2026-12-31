/*
===============================================================================

	AnimTSParticleController.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "AnimTSParticleController.h"
#include "AnimatedTriShapeParticles.h"
#include "TextureAnimManager.h"
#include "NiAlphaProperty.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004c80f0 _$E767
// FUNCTION: STBC 0x004c8110 _$E766

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004c6b40 _$E36
// FUNCTION: STBC 0x004c6b50 _$E33
// FUNCTION: STBC 0x004c6b60 _$E35
// FUNCTION: STBC 0x004c6b70 _$E34
// FUNCTION: STBC 0x004c6ba0 _$E42
// FUNCTION: STBC 0x004c6bb0 _$E39
// FUNCTION: STBC 0x004c6bc0 _$E41
// FUNCTION: STBC 0x004c6bd0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c6740 _$E550
// FUNCTION: STBC 0x004c6750 _$E549
// FUNCTION: STBC 0x004c6760 _$E554
// FUNCTION: STBC 0x004c6770 _$E553
// FUNCTION: STBC 0x004c6780 _$E558
// FUNCTION: STBC 0x004c6790 _$E557
// FUNCTION: STBC 0x004c67a0 _$E562
// FUNCTION: STBC 0x004c67b0 _$E561
// FUNCTION: STBC 0x004c67c0 _$E571
// FUNCTION: STBC 0x004c67d0 _$E570
// FUNCTION: STBC 0x004c67e0 _$E585
// FUNCTION: STBC 0x004c67f0 _$E584
// FUNCTION: STBC 0x004c6800 _$E589
// FUNCTION: STBC 0x004c6810 _$E588
// FUNCTION: STBC 0x004c6820 _$E593
// FUNCTION: STBC 0x004c6830 _$E592
// FUNCTION: STBC 0x004c6840 _$E596
// FUNCTION: STBC 0x004c6850 _$E595
// FUNCTION: STBC 0x004c6860 _$E599
// FUNCTION: STBC 0x004c6870 _$E598
// FUNCTION: STBC 0x004c6880 _$E603
// FUNCTION: STBC 0x004c6890 _$E602
// FUNCTION: STBC 0x004c68a0 _$E607
// FUNCTION: STBC 0x004c68b0 _$E606
// FUNCTION: STBC 0x004c68c0 _$E611
// FUNCTION: STBC 0x004c68d0 _$E610
// FUNCTION: STBC 0x004c68e0 _$E614
// FUNCTION: STBC 0x004c68f0 _$E613
// FUNCTION: STBC 0x004c6900 _$E617
// FUNCTION: STBC 0x004c6910 _$E616
// FUNCTION: STBC 0x004c6920 _$E620
// FUNCTION: STBC 0x004c6930 _$E619
// FUNCTION: STBC 0x004c6940 _$E623
// FUNCTION: STBC 0x004c6950 _$E622
// FUNCTION: STBC 0x004c6960 _$E626
// FUNCTION: STBC 0x004c6970 _$E625
// FUNCTION: STBC 0x004c6980 _$E629
// FUNCTION: STBC 0x004c6990 _$E628
// FUNCTION: STBC 0x004c69a0 _$E637
// FUNCTION: STBC 0x004c69b0 _$E636
// FUNCTION: STBC 0x004c69c0 _$E641
// FUNCTION: STBC 0x004c69d0 _$E640
// FUNCTION: STBC 0x004c69e0 _$E644
// FUNCTION: STBC 0x004c69f0 _$E643
// FUNCTION: STBC 0x004c6a00 _$E648
// FUNCTION: STBC 0x004c6a10 _$E647
// FUNCTION: STBC 0x004c6a20 _$E652
// FUNCTION: STBC 0x004c6a30 _$E651
// FUNCTION: STBC 0x004c6a40 _$E656
// FUNCTION: STBC 0x004c6a50 _$E655
// FUNCTION: STBC 0x004c6a60 _$E660
// FUNCTION: STBC 0x004c6a70 _$E659
// FUNCTION: STBC 0x004c6a80 _$E664
// FUNCTION: STBC 0x004c6a90 _$E663
// FUNCTION: STBC 0x004c6aa0 _$E668
// FUNCTION: STBC 0x004c6ab0 _$E667
// FUNCTION: STBC 0x004c6ac0 _$E672
// FUNCTION: STBC 0x004c6ad0 _$E671
// FUNCTION: STBC 0x004c6ae0 _$E676
// FUNCTION: STBC 0x004c6af0 _$E675
// FUNCTION: STBC 0x004c6b00 _$E680
// FUNCTION: STBC 0x004c6b10 _$E679
// FUNCTION: STBC 0x004c6b20 _$E683
// FUNCTION: STBC 0x004c6b30 _$E682
// FUNCTION: STBC 0x004c6b80 _$E686
// FUNCTION: STBC 0x004c6b90 _$E685
// FUNCTION: STBC 0x004c6be0 _$E690
// FUNCTION: STBC 0x004c6bf0 _$E689
// FUNCTION: STBC 0x004c6c00 _$E694
// FUNCTION: STBC 0x004c6c10 _$E693
// FUNCTION: STBC 0x004c6c20 _$E698
// FUNCTION: STBC 0x004c6c30 _$E697
// FUNCTION: STBC 0x004c6c40 _$E702
// FUNCTION: STBC 0x004c6c50 _$E701
// FUNCTION: STBC 0x004c6c60 _$E706
// FUNCTION: STBC 0x004c6c70 _$E705
// FUNCTION: STBC 0x004c6c80 _$E87
// FUNCTION: STBC 0x004c6c90 _$E86
// FUNCTION: STBC 0x004c6ca0 _$E91
// FUNCTION: STBC 0x004c6cb0 _$E90
// FUNCTION: STBC 0x004c6cc0 _$E710
// FUNCTION: STBC 0x004c6cd0 _$E709
// FUNCTION: STBC 0x004c6ce0 _$E715
// FUNCTION: STBC 0x004c6cf0 _$E714
// FUNCTION: STBC 0x004c6d00 _$E719
// FUNCTION: STBC 0x004c6d10 _$E718
// FUNCTION: STBC 0x004c6d20 _$E723
// FUNCTION: STBC 0x004c6d30 _$E722
// FUNCTION: STBC 0x004c6d40 _$E111
// FUNCTION: STBC 0x004c6d50 _$E110
// FUNCTION: STBC 0x004c6d60 _$E726
// FUNCTION: STBC 0x004c6d70 _$E725
// FUNCTION: STBC 0x004c6d80 _$E729
// FUNCTION: STBC 0x004c6d90 _$E728
// FUNCTION: STBC 0x004c6da0 _$E115
// FUNCTION: STBC 0x004c6db0 _$E114
// FUNCTION: STBC 0x004c6dc0 _$E733
// FUNCTION: STBC 0x004c6dd0 _$E732
// FUNCTION: STBC 0x004c6de0 _$E119
// FUNCTION: STBC 0x004c6df0 _$E118
// FUNCTION: STBC 0x004c6e00 _$E737
// FUNCTION: STBC 0x004c6e10 _$E736
// FUNCTION: STBC 0x004c6e20 _$E123
// FUNCTION: STBC 0x004c6e30 _$E122
// FUNCTION: STBC 0x004c6e40 _$E129
// FUNCTION: STBC 0x004c6e50 _$E128
// FUNCTION: STBC 0x004c78c0 _$E140
// FUNCTION: STBC 0x004c78d0 _$E139
// FUNCTION: STBC 0x004c78e0 _$E154
// FUNCTION: STBC 0x004c78f0 _$E153
// FUNCTION: STBC 0x004c7900 _$E159
// FUNCTION: STBC 0x004c7910 _$E158
// FUNCTION: STBC 0x004c7920 _$E168
// FUNCTION: STBC 0x004c7930 _$E167
// FUNCTION: STBC 0x004c7940 _$E172
// FUNCTION: STBC 0x004c7950 _$E171
// FUNCTION: STBC 0x004c7960 _$E179
// FUNCTION: STBC 0x004c7970 _$E178
// FUNCTION: STBC 0x004c7980 _$E186
// FUNCTION: STBC 0x004c7990 _$E185
// FUNCTION: STBC 0x004c79a0 _$E196
// FUNCTION: STBC 0x004c79b0 _$E195
// FUNCTION: STBC 0x004c79c0 _$E200
// FUNCTION: STBC 0x004c79d0 _$E199
// FUNCTION: STBC 0x004c79e0 _$E205
// FUNCTION: STBC 0x004c79f0 _$E204
// FUNCTION: STBC 0x004c7a00 _$E210
// FUNCTION: STBC 0x004c7a10 _$E209
// FUNCTION: STBC 0x004c7a20 _$E219
// FUNCTION: STBC 0x004c7a30 _$E218
// FUNCTION: STBC 0x004c7a40 _$E223
// FUNCTION: STBC 0x004c7a50 _$E222
// FUNCTION: STBC 0x004c7a60 _$E230
// FUNCTION: STBC 0x004c7a70 _$E229
// FUNCTION: STBC 0x004c7a80 _$E234
// FUNCTION: STBC 0x004c7a90 _$E233
// FUNCTION: STBC 0x004c7aa0 _$E240
// FUNCTION: STBC 0x004c7ab0 _$E239
// FUNCTION: STBC 0x004c7ac0 _$E244
// FUNCTION: STBC 0x004c7ad0 _$E243
// FUNCTION: STBC 0x004c7ae0 _$E248
// FUNCTION: STBC 0x004c7af0 _$E247
// FUNCTION: STBC 0x004c7b00 _$E252
// FUNCTION: STBC 0x004c7b10 _$E251
// FUNCTION: STBC 0x004c7b20 _$E256
// FUNCTION: STBC 0x004c7b30 _$E255
// FUNCTION: STBC 0x004c7b40 _$E260
// FUNCTION: STBC 0x004c7b50 _$E259
// FUNCTION: STBC 0x004c7b60 _$E264
// FUNCTION: STBC 0x004c7b70 _$E263
// FUNCTION: STBC 0x004c7b80 _$E268
// FUNCTION: STBC 0x004c7b90 _$E267
// FUNCTION: STBC 0x004c7ba0 _$E272
// FUNCTION: STBC 0x004c7bb0 _$E271
// FUNCTION: STBC 0x004c7bc0 _$E276
// FUNCTION: STBC 0x004c7bd0 _$E275
// FUNCTION: STBC 0x004c7be0 _$E281
// FUNCTION: STBC 0x004c7bf0 _$E280
// FUNCTION: STBC 0x004c7c00 _$E286
// FUNCTION: STBC 0x004c7c10 _$E285
// FUNCTION: STBC 0x004c7c20 _$E290
// FUNCTION: STBC 0x004c7c30 _$E289
// FUNCTION: STBC 0x004c7c40 _$E295
// FUNCTION: STBC 0x004c7c50 _$E294
// FUNCTION: STBC 0x004c7c60 _$E299
// FUNCTION: STBC 0x004c7c70 _$E298
// FUNCTION: STBC 0x004c7c80 _$E303
// FUNCTION: STBC 0x004c7c90 _$E302
// FUNCTION: STBC 0x004c7ca0 _$E307
// FUNCTION: STBC 0x004c7cb0 _$E306
// FUNCTION: STBC 0x004c7cc0 _$E311
// FUNCTION: STBC 0x004c7cd0 _$E310
// FUNCTION: STBC 0x004c7ce0 _$E316
// FUNCTION: STBC 0x004c7cf0 _$E315
// FUNCTION: STBC 0x004c7d00 _$E320
// FUNCTION: STBC 0x004c7d10 _$E319
// FUNCTION: STBC 0x004c7d20 _$E324
// FUNCTION: STBC 0x004c7d30 _$E323
// FUNCTION: STBC 0x004c7d40 _$E328
// FUNCTION: STBC 0x004c7d50 _$E327
// FUNCTION: STBC 0x004c7d60 _$E334
// FUNCTION: STBC 0x004c7d70 _$E333
// FUNCTION: STBC 0x004c7d80 _$E339
// FUNCTION: STBC 0x004c7d90 _$E338
// FUNCTION: STBC 0x004c7da0 _$E344
// FUNCTION: STBC 0x004c7db0 _$E343
// FUNCTION: STBC 0x004c7dc0 _$E348
// FUNCTION: STBC 0x004c7dd0 _$E347
// FUNCTION: STBC 0x004c7de0 _$E353
// FUNCTION: STBC 0x004c7df0 _$E352
// FUNCTION: STBC 0x004c7e00 _$E357
// FUNCTION: STBC 0x004c7e10 _$E356
// FUNCTION: STBC 0x004c7e20 _$E361
// FUNCTION: STBC 0x004c7e30 _$E360
// FUNCTION: STBC 0x004c7e40 _$E366
// FUNCTION: STBC 0x004c7e50 _$E365
// FUNCTION: STBC 0x004c7e60 _$E370
// FUNCTION: STBC 0x004c7e70 _$E369
// FUNCTION: STBC 0x004c7e80 _$E375
// FUNCTION: STBC 0x004c7e90 _$E374
// FUNCTION: STBC 0x004c7ea0 _$E379
// FUNCTION: STBC 0x004c7eb0 _$E378
// FUNCTION: STBC 0x004c7ec0 _$E383
// FUNCTION: STBC 0x004c7ed0 _$E382
// FUNCTION: STBC 0x004c7ee0 _$E388
// FUNCTION: STBC 0x004c7ef0 _$E387
// FUNCTION: STBC 0x004c7f00 _$E393
// FUNCTION: STBC 0x004c7f10 _$E392
// FUNCTION: STBC 0x004c7f20 _$E397
// FUNCTION: STBC 0x004c7f30 _$E396
// FUNCTION: STBC 0x004c7f40 _$E401
// FUNCTION: STBC 0x004c7f50 _$E400
// FUNCTION: STBC 0x004c7fb0 _$E406
// FUNCTION: STBC 0x004c7fc0 _$E405
// FUNCTION: STBC 0x004c7fd0 _$E410
// FUNCTION: STBC 0x004c7fe0 _$E409
// FUNCTION: STBC 0x004c7ff0 _$E414
// FUNCTION: STBC 0x004c8000 _$E413
// FUNCTION: STBC 0x004c8010 _$E418
// FUNCTION: STBC 0x004c8020 _$E417
// FUNCTION: STBC 0x004c8030 _$E422
// FUNCTION: STBC 0x004c8040 _$E421
// FUNCTION: STBC 0x004c8050 _$E431
// FUNCTION: STBC 0x004c8060 _$E430
// FUNCTION: STBC 0x004c8070 _$E436
// FUNCTION: STBC 0x004c8080 _$E435
// FUNCTION: STBC 0x004c8090 _$E440
// FUNCTION: STBC 0x004c80a0 _$E439
// FUNCTION: STBC 0x004c80b0 _$E445
// FUNCTION: STBC 0x004c80c0 _$E444
// FUNCTION: STBC 0x004c80d0 _$E450
// FUNCTION: STBC 0x004c80e0 _$E449
// FUNCTION: STBC 0x004c8120 _$E520
// FUNCTION: STBC 0x004c8130 _$E519
// FUNCTION: STBC 0x004c8140 _$E525
// FUNCTION: STBC 0x004c8150 _$E524
// FUNCTION: STBC 0x004c8160 _$E529
// FUNCTION: STBC 0x004c8170 _$E528

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004c6e60 _$E750
// FUNCTION: STBC 0x004c6e70 _$E746
// FUNCTION: STBC 0x004c6e90 _$E749
// FUNCTION: STBC 0x004c6ea0 _$E747
// DATA: STBC 0x984750 ?rtti@AnimTSParticleController@@2VNiRTTI@@B
const NiRTTI AnimTSParticleController::rtti( "AnimTSParticleController", &EmitterController::rtti );

/*
================
AnimTSParticleController::FindController
================
*/
// FUNCTION: STBC 0x004c6ec0
AnimTSParticleController *AnimTSParticleController::FindController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		AnimTSParticleController *animTSController = NiDynamicCast( AnimTSParticleController, controller );
		if ( animTSController ) {
			return animTSController;
		}
	}
	return 0;
}

/*
================
AnimTSParticleController::AnimTSParticleController
================
*/
// FUNCTION: STBC 0x004c6f10
AnimTSParticleController::AnimTSParticleController() : EmitterController( 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, NULL ) {
	textureAnim = NULL;
	positions = NULL;
	sizes = NULL;
	colors = NULL;
	frames = NULL;
	tracks = NULL;
	drawOldToNew = true;
}

/*
================
AnimTSParticleController::~AnimTSParticleController

The arrays the target was built over are the controller's.
================
*/
// FUNCTION: STBC 0x004c6fd0
AnimTSParticleController::~AnimTSParticleController() {
	delete [] positions;
	delete [] sizes;
	delete [] colors;
	delete [] frames;
	delete [] tracks;
}

/*
================
AnimTSParticleController::CreateClone
================
*/
// FUNCTION: STBC 0x004c7030
NiObject *AnimTSParticleController::CreateClone() {
	AnimTSParticleController *clone = new AnimTSParticleController;
	CopyMembers( clone );
	return clone;
}

/*
================
AnimTSParticleController::CopyMembers
================
*/
// FUNCTION: STBC 0x004c70a0
void AnimTSParticleController::CopyMembers( AnimTSParticleController *dest ) {
	EmitterController::CopyMembers( dest );
	dest->textureAnim = textureAnim;
}

/*
================
AnimTSParticleController::Update

Drawn newest first, the live quads' triangles are listed from the last
particle back.
================
*/
// FUNCTION: STBC 0x004c70c0
void AnimTSParticleController::Update( float time ) {
	EmitterController::Update( time );
	if ( !drawOldToNew ) {
		unsigned short *triList = ( (AnimatedTriShapeParticles *)target )->GetDynamicData()->GetTriList();
		int vertex = numActive * 4 - 4;
		for ( int i = 0; i < numActive; i++ ) {
			*triList++ = vertex;
			*triList++ = vertex + 1;
			*triList++ = vertex + 2;
			*triList++ = vertex;
			*triList++ = vertex + 2;
			*triList++ = vertex + 3;
			vertex -= 4;
		}
	}
}

/*
================
AnimTSParticleController::RemoveParticle
================
*/
// FUNCTION: STBC 0x004c7140
void AnimTSParticleController::RemoveParticle( int index ) {
	if ( index != numActive - 1 ) {
		int following = numActive - index - 1;
		memmove( &tracks[index], &tracks[index + 1], following * sizeof( TextureAnimTrack * ) );
		memmove( &frames[index], &frames[index + 1], following * sizeof( unsigned short ) );
		memmove( &positions[index], &positions[index + 1], following * sizeof( NiPoint3 ) );
		if ( colors ) {
			memmove( &colors[index], &colors[index + 1], following * sizeof( NiColorA ) );
		}
		if ( sizes ) {
			memmove( &sizes[index], &sizes[index + 1], following * sizeof( float ) );
		}
		memmove( &lifeSpans[index], &lifeSpans[index + 1], following * sizeof( float ) );
		// BUG: moves a float per particle, a third of the velocities
		memmove( &velocities[index], &velocities[index + 1], following * sizeof( float ) );
		memmove( &birthTimes[index], &birthTimes[index + 1], following * sizeof( float ) );
	}
	numActive--;
	( (AnimatedTriShapeParticles *)target )->SetActiveParticleCount( numActive );
}

/*
================
AnimTSParticleController::EmitParticle

A new particle takes a random track of the texture animation, from its
first frame.
================
*/
// FUNCTION: STBC 0x004c7280
bool AnimTSParticleController::EmitParticle( float time ) {
	if ( EmitterController::EmitParticle( time ) ) {
		AnimatedTriShapeParticles *particles = (AnimatedTriShapeParticles *)target;
		int track = 0;
		if ( textureAnim->GetNumTracks() > 1 ) {
			track = g_kSystemWrapper.GetRandomNumber( textureAnim->GetNumTracks() - 1 );
		}
		tracks[numActive - 1] = textureAnim->GetTrack( track );
		frames[numActive - 1] = 0;
		particles->SetActiveParticleCount( numActive );
		return true;
	}
	return false;
}

/*
================
AnimTSParticleController::UpdateParticle

A particle plays its track once over its life.
================
*/
// FUNCTION: STBC 0x004c7310
void AnimTSParticleController::UpdateParticle( int index, float time, float deltaTime, float lifeFraction ) {
	EmitterController::UpdateParticle( index, time, deltaTime, lifeFraction );
	frames[index] = (unsigned short)( ( tracks[index]->GetNumFrames() - 1 ) * lifeFraction );
}

/*
================
AnimTSParticleController::CreateTarget

Builds the particles over arrays of the controller's: one quad per
particle, textured with the texture animation's image and blended over
what is behind it.
================
*/
// FUNCTION: STBC 0x004c7360
void AnimTSParticleController::CreateTarget( char *textureAnimName ) {
	if ( numParticles <= 0 ) {
		AllocateParticles();
		if ( numParticles <= 0 ) {
			return;
		}
	}

	textureAnim = g_kTextureAnimManager.GetContainer( textureAnimName );
	if ( textureAnim == NULL || textureAnim->GetImage() == NULL ) {
		return;
	}

	NiPoint3 *vertices = new NiPoint3[numParticles * 4];
	NiColorA *vertexColors = new NiColorA[numParticles * 4];
	NiPoint2 *textures = new NiPoint2[numParticles * 4];
	positions = new NiPoint3[numParticles];
	sizes = new float[numParticles];
	colors = new NiColorA[numParticles];
	frames = new unsigned short[numParticles];
	tracks = new TextureAnimTrack *[numParticles];

	// two triangles per quad
	unsigned short *triList = new unsigned short[numParticles * 6];
	unsigned short vertex = 0;
	for ( int i = 0; i < numParticles * 6; i += 6 ) {
		triList[i] = vertex;
		triList[i + 1] = vertex + 1;
		triList[i + 2] = vertex + 2;
		triList[i + 3] = vertex;
		triList[i + 4] = vertex + 2;
		triList[i + 5] = vertex + 3;
		vertex += 4;
	}

	AnimatedTriShapeParticles *particles = new AnimatedTriShapeParticles( numParticles, vertices, NULL, vertexColors, textures, triList, positions, sizes, colors, frames, tracks );

	NiTextureProperty *texture = new NiTextureProperty;
	texture->SetImage( textureAnim->GetImage() );
	particles->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetFilterMode( NiTextureModeProperty::FILTER_TRILERP );
	particles->AttachProperty( textureMode );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	particles->AttachProperty( vertexColor );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
	particles->AttachProperty( alpha );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	particles->AttachProperty( zBuffer );

	particles->UpdateProperties();
	particles->SetActiveParticleCount( 0 );
	SetTarget( particles );
}

/*
================
AnimTSParticleController::RemoveAllParticles
================
*/
// FUNCTION: STBC 0x004c78a0
void AnimTSParticleController::RemoveAllParticles() {
	EmitterController::RemoveAllParticles();
	if ( target ) {
		( (AnimatedTriShapeParticles *)target )->SetActiveParticleCount( 0 );
	}
}
