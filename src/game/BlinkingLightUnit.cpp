/*
===============================================================================

	BlinkingLightUnit.cpp

	The light sprites of the ships' blinking lights. The unit's name is
	invented: retail keeps its <iostream> quad and NetImmerse registrations
	at 0x4DA130 and its code at 0x4DABA0-0x4DB260, with the inline copies of
	NiFloatController's and NiAlphaController's members it instantiates.

===============================================================================
*/

#include <iostream>
#include "BlinkingLightUnit.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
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
// FUNCTION: STBC 0x004db6e0 _$E461
// FUNCTION: STBC 0x004db700 _$E460

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004db260 _$E32
// FUNCTION: STBC 0x004db270 _$E29
// FUNCTION: STBC 0x004db280 _$E31
// FUNCTION: STBC 0x004db290 _$E30
// FUNCTION: STBC 0x004db2a0 _$E38
// FUNCTION: STBC 0x004db2b0 _$E35
// FUNCTION: STBC 0x004db2c0 _$E37
// FUNCTION: STBC 0x004db2d0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004dab00 _$E438
// FUNCTION: STBC 0x004dab10 _$E437
// FUNCTION: STBC 0x004dab20 _$E442
// FUNCTION: STBC 0x004dab30 _$E441
// FUNCTION: STBC 0x004dab40 _$E446
// FUNCTION: STBC 0x004dab50 _$E445
// FUNCTION: STBC 0x004dab60 _$E450
// FUNCTION: STBC 0x004dab70 _$E449
// FUNCTION: STBC 0x004dab80 _$E453
// FUNCTION: STBC 0x004dab90 _$E452
// FUNCTION: STBC 0x004db2e0 _$E68
// FUNCTION: STBC 0x004db2f0 _$E67
// FUNCTION: STBC 0x004db300 _$E72
// FUNCTION: STBC 0x004db310 _$E71
// FUNCTION: STBC 0x004db320 _$E76
// FUNCTION: STBC 0x004db330 _$E75
// FUNCTION: STBC 0x004db340 _$E80
// FUNCTION: STBC 0x004db350 _$E79
// FUNCTION: STBC 0x004db360 _$E84
// FUNCTION: STBC 0x004db370 _$E83
// FUNCTION: STBC 0x004db380 _$E88
// FUNCTION: STBC 0x004db390 _$E87
// FUNCTION: STBC 0x004db3a0 _$E110
// FUNCTION: STBC 0x004db3b0 _$E109
// FUNCTION: STBC 0x004db3c0 _$E117
// FUNCTION: STBC 0x004db3d0 _$E116
// FUNCTION: STBC 0x004db3e0 _$E130
// FUNCTION: STBC 0x004db3f0 _$E129
// FUNCTION: STBC 0x004db400 _$E135
// FUNCTION: STBC 0x004db410 _$E134
// FUNCTION: STBC 0x004db420 _$E142
// FUNCTION: STBC 0x004db430 _$E141
// FUNCTION: STBC 0x004db440 _$E146
// FUNCTION: STBC 0x004db450 _$E145
// FUNCTION: STBC 0x004db460 _$E150
// FUNCTION: STBC 0x004db470 _$E149
// FUNCTION: STBC 0x004db480 _$E157
// FUNCTION: STBC 0x004db490 _$E156
// FUNCTION: STBC 0x004db4a0 _$E167
// FUNCTION: STBC 0x004db4b0 _$E166
// FUNCTION: STBC 0x004db4c0 _$E171
// FUNCTION: STBC 0x004db4d0 _$E170
// FUNCTION: STBC 0x004db4e0 _$E176
// FUNCTION: STBC 0x004db4f0 _$E175
// FUNCTION: STBC 0x004db500 _$E188
// FUNCTION: STBC 0x004db510 _$E187
// FUNCTION: STBC 0x004db520 _$E192
// FUNCTION: STBC 0x004db530 _$E191
// FUNCTION: STBC 0x004db540 _$E196
// FUNCTION: STBC 0x004db550 _$E195
// FUNCTION: STBC 0x004db560 _$E203
// FUNCTION: STBC 0x004db570 _$E202
// FUNCTION: STBC 0x004db580 _$E207
// FUNCTION: STBC 0x004db590 _$E206
// FUNCTION: STBC 0x004db5a0 _$E213
// FUNCTION: STBC 0x004db5b0 _$E212
// FUNCTION: STBC 0x004db5c0 _$E217
// FUNCTION: STBC 0x004db5d0 _$E216
// FUNCTION: STBC 0x004db5e0 _$E221
// FUNCTION: STBC 0x004db5f0 _$E220
// FUNCTION: STBC 0x004db600 _$E225
// FUNCTION: STBC 0x004db610 _$E224
// FUNCTION: STBC 0x004db620 _$E229
// FUNCTION: STBC 0x004db630 _$E228
// FUNCTION: STBC 0x004db640 _$E233
// FUNCTION: STBC 0x004db650 _$E232
// FUNCTION: STBC 0x004db660 _$E237
// FUNCTION: STBC 0x004db670 _$E236
// FUNCTION: STBC 0x004db680 _$E241
// FUNCTION: STBC 0x004db690 _$E240
// FUNCTION: STBC 0x004db6a0 _$E245
// FUNCTION: STBC 0x004db6b0 _$E244
// FUNCTION: STBC 0x004db6c0 _$E249
// FUNCTION: STBC 0x004db6d0 _$E248
// FUNCTION: STBC 0x004db710 _$E253
// FUNCTION: STBC 0x004db720 _$E252
// FUNCTION: STBC 0x004db730 _$E258
// FUNCTION: STBC 0x004db740 _$E257
// FUNCTION: STBC 0x004db750 _$E262
// FUNCTION: STBC 0x004db760 _$E261
// FUNCTION: STBC 0x004db770 _$E267
// FUNCTION: STBC 0x004db780 _$E266
// FUNCTION: STBC 0x004db790 _$E271
// FUNCTION: STBC 0x004db7a0 _$E270
// FUNCTION: STBC 0x004db7b0 _$E275
// FUNCTION: STBC 0x004db7c0 _$E274
// FUNCTION: STBC 0x004db7d0 _$E279
// FUNCTION: STBC 0x004db7e0 _$E278
// FUNCTION: STBC 0x004db7f0 _$E283
// FUNCTION: STBC 0x004db800 _$E282
// FUNCTION: STBC 0x004db810 _$E288
// FUNCTION: STBC 0x004db820 _$E287
// FUNCTION: STBC 0x004db830 _$E292
// FUNCTION: STBC 0x004db840 _$E291
// FUNCTION: STBC 0x004db850 _$E296
// FUNCTION: STBC 0x004db860 _$E295
// FUNCTION: STBC 0x004db870 _$E300
// FUNCTION: STBC 0x004db880 _$E299
// FUNCTION: STBC 0x004db890 _$E306
// FUNCTION: STBC 0x004db8a0 _$E305
// FUNCTION: STBC 0x004db8b0 _$E311
// FUNCTION: STBC 0x004db8c0 _$E310
// FUNCTION: STBC 0x004db8d0 _$E316
// FUNCTION: STBC 0x004db8e0 _$E315
// FUNCTION: STBC 0x004db8f0 _$E320
// FUNCTION: STBC 0x004db900 _$E319
// FUNCTION: STBC 0x004db910 _$E325
// FUNCTION: STBC 0x004db920 _$E324
// FUNCTION: STBC 0x004db930 _$E329
// FUNCTION: STBC 0x004db940 _$E328
// FUNCTION: STBC 0x004db950 _$E333
// FUNCTION: STBC 0x004db960 _$E332
// FUNCTION: STBC 0x004db970 _$E338
// FUNCTION: STBC 0x004db980 _$E337
// FUNCTION: STBC 0x004db990 _$E342
// FUNCTION: STBC 0x004db9a0 _$E341
// FUNCTION: STBC 0x004db9b0 _$E347
// FUNCTION: STBC 0x004db9c0 _$E346
// FUNCTION: STBC 0x004db9d0 _$E351
// FUNCTION: STBC 0x004db9e0 _$E350
// FUNCTION: STBC 0x004db9f0 _$E355
// FUNCTION: STBC 0x004dba00 _$E354
// FUNCTION: STBC 0x004dba10 _$E360
// FUNCTION: STBC 0x004dba20 _$E359
// FUNCTION: STBC 0x004dba30 _$E365
// FUNCTION: STBC 0x004dba40 _$E364
// FUNCTION: STBC 0x004dba50 _$E369
// FUNCTION: STBC 0x004dba60 _$E368
// FUNCTION: STBC 0x004dba70 _$E373
// FUNCTION: STBC 0x004dba80 _$E372
// FUNCTION: STBC 0x004dba90 _$E377
// FUNCTION: STBC 0x004dbaa0 _$E376
// FUNCTION: STBC 0x004dbab0 _$E381
// FUNCTION: STBC 0x004dbac0 _$E380
// FUNCTION: STBC 0x004dbad0 _$E385
// FUNCTION: STBC 0x004dbae0 _$E384
// FUNCTION: STBC 0x004dbaf0 _$E389
// FUNCTION: STBC 0x004dbb00 _$E388
// FUNCTION: STBC 0x004dbb10 _$E393
// FUNCTION: STBC 0x004dbb20 _$E392
// FUNCTION: STBC 0x004dbb30 _$E397
// FUNCTION: STBC 0x004dbb40 _$E396
// FUNCTION: STBC 0x004dbb50 _$E402
// FUNCTION: STBC 0x004dbb60 _$E401
// FUNCTION: STBC 0x004dbb70 _$E406
// FUNCTION: STBC 0x004dbb80 _$E405
// FUNCTION: STBC 0x004dbb90 _$E411
// FUNCTION: STBC 0x004dbba0 _$E410
// FUNCTION: STBC 0x004dbbb0 _$E416
// FUNCTION: STBC 0x004dbbc0 _$E415
// FUNCTION: STBC 0x004dbbd0 _$E420
// FUNCTION: STBC 0x004dbbe0 _$E419
// FUNCTION: STBC 0x004dbbf0 _$E425
// FUNCTION: STBC 0x004dbc00 _$E424
// FUNCTION: STBC 0x004dbc10 _$E429
// FUNCTION: STBC 0x004dbc20 _$E428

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
