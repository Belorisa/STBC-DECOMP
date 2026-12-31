/*
===============================================================================

	BlinkingLightUnit.cpp

	The light sprites of the ships' blinking lights. The unit's name is
	invented: retail keeps its <iostream> quad and NetImmerse registrations
	at 0x4DA130 and its code at 0x4DABA0-0x4DB260, with the inline copies of
	NiFloatController's and NiAlphaController's members it instantiates.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "BlinkingLightUnit.h"
#include "ImageManagerClass.h"
#include "NiAlphaController.h"
#include "NiAlphaProperty.h"
#include "NiBillboardNode.h"
#include "NiLinFloatKey.h"
#include "NiMath.h"
#include "NiMaterialProperty.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiTriShape.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004db6e0 _$E576
// FUNCTION: STBC 0x004db700 _$E575

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004db260 _$E36
// FUNCTION: STBC 0x004db270 _$E33
// FUNCTION: STBC 0x004db280 _$E35
// FUNCTION: STBC 0x004db290 _$E34
// FUNCTION: STBC 0x004db2a0 _$E42
// FUNCTION: STBC 0x004db2b0 _$E39
// FUNCTION: STBC 0x004db2c0 _$E41
// FUNCTION: STBC 0x004db2d0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004dab00 _$E550
// FUNCTION: STBC 0x004dab10 _$E549
// FUNCTION: STBC 0x004dab20 _$E554
// FUNCTION: STBC 0x004dab30 _$E553
// FUNCTION: STBC 0x004dab40 _$E558
// FUNCTION: STBC 0x004dab50 _$E557
// FUNCTION: STBC 0x004dab60 _$E562
// FUNCTION: STBC 0x004dab70 _$E561
// FUNCTION: STBC 0x004dab80 _$E565
// FUNCTION: STBC 0x004dab90 _$E564
// FUNCTION: STBC 0x004db2e0 _$E87
// FUNCTION: STBC 0x004db2f0 _$E86
// FUNCTION: STBC 0x004db300 _$E91
// FUNCTION: STBC 0x004db310 _$E90
// FUNCTION: STBC 0x004db320 _$E111
// FUNCTION: STBC 0x004db330 _$E110
// FUNCTION: STBC 0x004db340 _$E115
// FUNCTION: STBC 0x004db350 _$E114
// FUNCTION: STBC 0x004db360 _$E119
// FUNCTION: STBC 0x004db370 _$E118
// FUNCTION: STBC 0x004db380 _$E123
// FUNCTION: STBC 0x004db390 _$E122
// FUNCTION: STBC 0x004db3a0 _$E129
// FUNCTION: STBC 0x004db3b0 _$E128
// FUNCTION: STBC 0x004db3c0 _$E140
// FUNCTION: STBC 0x004db3d0 _$E139
// FUNCTION: STBC 0x004db3e0 _$E154
// FUNCTION: STBC 0x004db3f0 _$E153
// FUNCTION: STBC 0x004db400 _$E159
// FUNCTION: STBC 0x004db410 _$E158
// FUNCTION: STBC 0x004db420 _$E168
// FUNCTION: STBC 0x004db430 _$E167
// FUNCTION: STBC 0x004db440 _$E172
// FUNCTION: STBC 0x004db450 _$E171
// FUNCTION: STBC 0x004db460 _$E179
// FUNCTION: STBC 0x004db470 _$E178
// FUNCTION: STBC 0x004db480 _$E186
// FUNCTION: STBC 0x004db490 _$E185
// FUNCTION: STBC 0x004db4a0 _$E196
// FUNCTION: STBC 0x004db4b0 _$E195
// FUNCTION: STBC 0x004db4c0 _$E200
// FUNCTION: STBC 0x004db4d0 _$E199
// FUNCTION: STBC 0x004db4e0 _$E205
// FUNCTION: STBC 0x004db4f0 _$E204
// FUNCTION: STBC 0x004db500 _$E210
// FUNCTION: STBC 0x004db510 _$E209
// FUNCTION: STBC 0x004db520 _$E219
// FUNCTION: STBC 0x004db530 _$E218
// FUNCTION: STBC 0x004db540 _$E223
// FUNCTION: STBC 0x004db550 _$E222
// FUNCTION: STBC 0x004db560 _$E230
// FUNCTION: STBC 0x004db570 _$E229
// FUNCTION: STBC 0x004db580 _$E234
// FUNCTION: STBC 0x004db590 _$E233
// FUNCTION: STBC 0x004db5a0 _$E240
// FUNCTION: STBC 0x004db5b0 _$E239
// FUNCTION: STBC 0x004db5c0 _$E244
// FUNCTION: STBC 0x004db5d0 _$E243
// FUNCTION: STBC 0x004db5e0 _$E248
// FUNCTION: STBC 0x004db5f0 _$E247
// FUNCTION: STBC 0x004db600 _$E252
// FUNCTION: STBC 0x004db610 _$E251
// FUNCTION: STBC 0x004db620 _$E256
// FUNCTION: STBC 0x004db630 _$E255
// FUNCTION: STBC 0x004db640 _$E260
// FUNCTION: STBC 0x004db650 _$E259
// FUNCTION: STBC 0x004db660 _$E264
// FUNCTION: STBC 0x004db670 _$E263
// FUNCTION: STBC 0x004db680 _$E268
// FUNCTION: STBC 0x004db690 _$E267
// FUNCTION: STBC 0x004db6a0 _$E272
// FUNCTION: STBC 0x004db6b0 _$E271
// FUNCTION: STBC 0x004db6c0 _$E276
// FUNCTION: STBC 0x004db6d0 _$E275
// FUNCTION: STBC 0x004db710 _$E281
// FUNCTION: STBC 0x004db720 _$E280
// FUNCTION: STBC 0x004db730 _$E286
// FUNCTION: STBC 0x004db740 _$E285
// FUNCTION: STBC 0x004db750 _$E290
// FUNCTION: STBC 0x004db760 _$E289
// FUNCTION: STBC 0x004db770 _$E295
// FUNCTION: STBC 0x004db780 _$E294
// FUNCTION: STBC 0x004db790 _$E299
// FUNCTION: STBC 0x004db7a0 _$E298
// FUNCTION: STBC 0x004db7b0 _$E303
// FUNCTION: STBC 0x004db7c0 _$E302
// FUNCTION: STBC 0x004db7d0 _$E307
// FUNCTION: STBC 0x004db7e0 _$E306
// FUNCTION: STBC 0x004db7f0 _$E311
// FUNCTION: STBC 0x004db800 _$E310
// FUNCTION: STBC 0x004db810 _$E316
// FUNCTION: STBC 0x004db820 _$E315
// FUNCTION: STBC 0x004db830 _$E320
// FUNCTION: STBC 0x004db840 _$E319
// FUNCTION: STBC 0x004db850 _$E324
// FUNCTION: STBC 0x004db860 _$E323
// FUNCTION: STBC 0x004db870 _$E328
// FUNCTION: STBC 0x004db880 _$E327
// FUNCTION: STBC 0x004db890 _$E334
// FUNCTION: STBC 0x004db8a0 _$E333
// FUNCTION: STBC 0x004db8b0 _$E339
// FUNCTION: STBC 0x004db8c0 _$E338
// FUNCTION: STBC 0x004db8d0 _$E344
// FUNCTION: STBC 0x004db8e0 _$E343
// FUNCTION: STBC 0x004db8f0 _$E348
// FUNCTION: STBC 0x004db900 _$E347
// FUNCTION: STBC 0x004db910 _$E353
// FUNCTION: STBC 0x004db920 _$E352
// FUNCTION: STBC 0x004db930 _$E357
// FUNCTION: STBC 0x004db940 _$E356
// FUNCTION: STBC 0x004db950 _$E361
// FUNCTION: STBC 0x004db960 _$E360
// FUNCTION: STBC 0x004db970 _$E366
// FUNCTION: STBC 0x004db980 _$E365
// FUNCTION: STBC 0x004db990 _$E370
// FUNCTION: STBC 0x004db9a0 _$E369
// FUNCTION: STBC 0x004db9b0 _$E375
// FUNCTION: STBC 0x004db9c0 _$E374
// FUNCTION: STBC 0x004db9d0 _$E379
// FUNCTION: STBC 0x004db9e0 _$E378
// FUNCTION: STBC 0x004db9f0 _$E383
// FUNCTION: STBC 0x004dba00 _$E382
// FUNCTION: STBC 0x004dba10 _$E388
// FUNCTION: STBC 0x004dba20 _$E387
// FUNCTION: STBC 0x004dba30 _$E393
// FUNCTION: STBC 0x004dba40 _$E392
// FUNCTION: STBC 0x004dba50 _$E397
// FUNCTION: STBC 0x004dba60 _$E396
// FUNCTION: STBC 0x004dba70 _$E401
// FUNCTION: STBC 0x004dba80 _$E400
// FUNCTION: STBC 0x004dba90 _$E406
// FUNCTION: STBC 0x004dbaa0 _$E405
// FUNCTION: STBC 0x004dbab0 _$E410
// FUNCTION: STBC 0x004dbac0 _$E409
// FUNCTION: STBC 0x004dbad0 _$E414
// FUNCTION: STBC 0x004dbae0 _$E413
// FUNCTION: STBC 0x004dbaf0 _$E418
// FUNCTION: STBC 0x004dbb00 _$E417
// FUNCTION: STBC 0x004dbb10 _$E422
// FUNCTION: STBC 0x004dbb20 _$E421
// FUNCTION: STBC 0x004dbb30 _$E431
// FUNCTION: STBC 0x004dbb40 _$E430
// FUNCTION: STBC 0x004dbb50 _$E436
// FUNCTION: STBC 0x004dbb60 _$E435
// FUNCTION: STBC 0x004dbb70 _$E440
// FUNCTION: STBC 0x004dbb80 _$E439
// FUNCTION: STBC 0x004dbb90 _$E445
// FUNCTION: STBC 0x004dbba0 _$E444
// FUNCTION: STBC 0x004dbbb0 _$E450
// FUNCTION: STBC 0x004dbbc0 _$E449
// FUNCTION: STBC 0x004dbbd0 _$E520
// FUNCTION: STBC 0x004dbbe0 _$E519
// FUNCTION: STBC 0x004dbbf0 _$E525
// FUNCTION: STBC 0x004dbc00 _$E524
// FUNCTION: STBC 0x004dbc10 _$E529
// FUNCTION: STBC 0x004dbc20 _$E528

/*
================
CreateLightSprite

A billboard facing the camera rigidly, holding a unit quad at position
scaled by radius. The quad is textured with textureName, blended additively
over the scene without writing depth, and lit by color through its
material, whose alpha an NiAlphaController animates by numKeys linear keys,
looping at frequency.
================
*/
// FUNCTION: STBC 0x004daba0
NiNode *CreateLightSprite( const NiPoint3 &position, const NiColor &color, float radius, float frequency, unsigned int numKeys, float *times, float *values, char *textureName ) {
	NiBillboardNode *node = new NiBillboardNode;
	node->SetMode( NiBillboardNode::RIGID_FACE_CAMERA );

	NiPoint3 *vertices = new NiPoint3[4];
	vertices[0] = NiPoint3( -0.5f, -0.5f, 0.0f );
	vertices[1] = NiPoint3( 0.5f, -0.5f, 0.0f );
	vertices[2] = NiPoint3( 0.5f, 0.5f, 0.0f );
	vertices[3] = NiPoint3( -0.5f, 0.5f, 0.0f );

	NiPoint2 *textures = new NiPoint2[4];
	textures[0] = NiPoint2( 0.0f, 0.0f );
	textures[1] = NiPoint2( 0.0f, 1.0f );
	textures[2] = NiPoint2( 1.0f, 1.0f );
	textures[3] = NiPoint2( 1.0f, 0.0f );

	unsigned short *triangles = new unsigned short[6];
	triangles[0] = 0;
	triangles[1] = 1;
	triangles[2] = 2;
	triangles[3] = 0;
	triangles[4] = 2;
	triangles[5] = 3;

	NiTriShape *quad = new NiTriShape( 4, vertices, NULL, NULL, textures, 2, triangles );
	quad->SetTranslate( position );
	quad->SetScale( radius );

	NiTextureProperty *texture = new NiTextureProperty;
	texture->SetImage( g_kImageManager.GetImage( textureName, true, true ) );
	quad->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetFilterMode( g_kImageManager.GetTextureFilterMode() );
	quad->AttachProperty( textureMode );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );
	alpha->SetAlphaBlending( true );
	quad->AttachProperty( alpha );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	quad->AttachProperty( zBuffer );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	quad->AttachProperty( vertexColor );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( color );
	material->SetDiffuseColor( color );
	material->SetAlpha( 1.0f );
	quad->AttachProperty( material );

	NiFloatKey **keys = new NiFloatKey *[numKeys];
	for ( unsigned int i = 0; i < numKeys; i++ ) {
		keys[i] = new NiLinFloatKey( times[i], values[i] );
	}

	NiAlphaController *controller = new NiAlphaController;
	controller->SetTarget( material );
	controller->ReplaceAnim( numKeys, keys, NiFloatKey::LINKEY );
	controller->Start( -NI_INFINITY );
	controller->SetCycleType( NiTimeController::LOOP );
	controller->SetFrequency( frequency );

	node->AttachChild( quad, false );
	node->UpdateProperties();
	return node;
}

/*
================
CreateBlinkingLight

Four alpha keys over one cycle, in cycles: dark at 0, lit from a tenth of
the lit time until a tenth before its end, dark again at its end.
================
*/
// FUNCTION: STBC 0x004db1d0
NiNode *CreateBlinkingLight( const NiPoint3 &position, const NiColor &color, float radius, float period, float duration, char *textureName ) {
	float *times = new float[4];
	float *values = new float[4];
	float litTime = duration / period;
	float fadeTime = litTime / 10.0f;
	times[0] = 0.0f;
	values[0] = 0.0f;
	times[1] = fadeTime;
	values[1] = 1.0f;
	times[2] = litTime - fadeTime;
	values[2] = 1.0f;
	times[3] = litTime;
	values[3] = 0.0f;
	NiNode *node = CreateLightSprite( position, color, radius, period, 4, times, values, textureName );
	delete[] times;
	delete[] values;
	return node;
}
