/*
===============================================================================

	WaypointPathDisplay.cpp

	The line along a waypoint's path (see WaypointPathDisplay.h).

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "WaypointPathDisplay.h"
#include "ImageManagerClass.h"
#include "NiLines.h"
#include "NiNode.h"
#include "NiColor.h"
#include "NiPoint2.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00590060 _$E552
// FUNCTION: STBC 0x00590080 _$E551

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0058fc40 _$E36
// FUNCTION: STBC 0x0058fc50 _$E33
// FUNCTION: STBC 0x0058fc60 _$E35
// FUNCTION: STBC 0x0058fc70 _$E34
// FUNCTION: STBC 0x0058fc80 _$E42
// FUNCTION: STBC 0x0058fc90 _$E39
// FUNCTION: STBC 0x0058fca0 _$E41
// FUNCTION: STBC 0x0058fcb0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0058fcc0 _$E87
// FUNCTION: STBC 0x0058fcd0 _$E86
// FUNCTION: STBC 0x0058fce0 _$E91
// FUNCTION: STBC 0x0058fcf0 _$E90
// FUNCTION: STBC 0x0058fd00 _$E111
// FUNCTION: STBC 0x0058fd10 _$E110
// FUNCTION: STBC 0x0058fd20 _$E115
// FUNCTION: STBC 0x0058fd30 _$E114
// FUNCTION: STBC 0x0058fd40 _$E119
// FUNCTION: STBC 0x0058fd50 _$E118
// FUNCTION: STBC 0x0058fd60 _$E123
// FUNCTION: STBC 0x0058fd70 _$E122
// FUNCTION: STBC 0x0058fd80 _$E129
// FUNCTION: STBC 0x0058fd90 _$E128
// FUNCTION: STBC 0x0058fda0 _$E140
// FUNCTION: STBC 0x0058fdb0 _$E139
// FUNCTION: STBC 0x0058fdc0 _$E154
// FUNCTION: STBC 0x0058fdd0 _$E153
// FUNCTION: STBC 0x0058fde0 _$E159
// FUNCTION: STBC 0x0058fdf0 _$E158
// FUNCTION: STBC 0x0058fe00 _$E168
// FUNCTION: STBC 0x0058fe10 _$E167
// FUNCTION: STBC 0x0058fe40 _$E172
// FUNCTION: STBC 0x0058fe50 _$E171
// FUNCTION: STBC 0x0058fe60 _$E179
// FUNCTION: STBC 0x0058fe70 _$E178
// FUNCTION: STBC 0x0058fe80 _$E186
// FUNCTION: STBC 0x0058fe90 _$E185
// FUNCTION: STBC 0x0058fea0 _$E196
// FUNCTION: STBC 0x0058feb0 _$E195
// FUNCTION: STBC 0x0058fec0 _$E200
// FUNCTION: STBC 0x0058fed0 _$E199
// FUNCTION: STBC 0x0058fee0 _$E205
// FUNCTION: STBC 0x0058fef0 _$E204
// FUNCTION: STBC 0x0058ff00 _$E210
// FUNCTION: STBC 0x0058ff10 _$E209
// FUNCTION: STBC 0x0058ff20 _$E219
// FUNCTION: STBC 0x0058ff30 _$E218
// FUNCTION: STBC 0x0058ff40 _$E223
// FUNCTION: STBC 0x0058ff50 _$E222
// FUNCTION: STBC 0x0058ff60 _$E230
// FUNCTION: STBC 0x0058ff70 _$E229
// FUNCTION: STBC 0x0058ff80 _$E234
// FUNCTION: STBC 0x0058ff90 _$E233
// FUNCTION: STBC 0x0058ffa0 _$E240
// FUNCTION: STBC 0x0058ffb0 _$E239
// FUNCTION: STBC 0x0058ffc0 _$E244
// FUNCTION: STBC 0x0058ffd0 _$E243
// FUNCTION: STBC 0x0058ffe0 _$E248
// FUNCTION: STBC 0x0058fff0 _$E247
// FUNCTION: STBC 0x00590000 _$E252
// FUNCTION: STBC 0x00590010 _$E251
// FUNCTION: STBC 0x00590020 _$E256
// FUNCTION: STBC 0x00590030 _$E255
// FUNCTION: STBC 0x00590040 _$E260
// FUNCTION: STBC 0x00590050 _$E259
// FUNCTION: STBC 0x00590090 _$E264
// FUNCTION: STBC 0x005900a0 _$E263
// FUNCTION: STBC 0x005900b0 _$E268
// FUNCTION: STBC 0x005900c0 _$E267
// FUNCTION: STBC 0x005900d0 _$E272
// FUNCTION: STBC 0x005900e0 _$E271
// FUNCTION: STBC 0x005900f0 _$E276
// FUNCTION: STBC 0x00590100 _$E275
// FUNCTION: STBC 0x00590110 _$E281
// FUNCTION: STBC 0x00590120 _$E280
// FUNCTION: STBC 0x00590130 _$E286
// FUNCTION: STBC 0x00590140 _$E285
// FUNCTION: STBC 0x00590150 _$E290
// FUNCTION: STBC 0x00590160 _$E289
// FUNCTION: STBC 0x00590170 _$E295
// FUNCTION: STBC 0x00590180 _$E294
// FUNCTION: STBC 0x00590190 _$E299
// FUNCTION: STBC 0x005901a0 _$E298
// FUNCTION: STBC 0x005901b0 _$E303
// FUNCTION: STBC 0x005901c0 _$E302
// FUNCTION: STBC 0x005901d0 _$E307
// FUNCTION: STBC 0x005901e0 _$E306
// FUNCTION: STBC 0x005901f0 _$E311
// FUNCTION: STBC 0x00590200 _$E310
// FUNCTION: STBC 0x00590210 _$E316
// FUNCTION: STBC 0x00590220 _$E315
// FUNCTION: STBC 0x00590230 _$E320
// FUNCTION: STBC 0x00590240 _$E319
// FUNCTION: STBC 0x00590250 _$E324
// FUNCTION: STBC 0x00590260 _$E323
// FUNCTION: STBC 0x00590270 _$E328
// FUNCTION: STBC 0x00590280 _$E327
// FUNCTION: STBC 0x00590290 _$E334
// FUNCTION: STBC 0x005902a0 _$E333
// FUNCTION: STBC 0x005902b0 _$E339
// FUNCTION: STBC 0x005902c0 _$E338
// FUNCTION: STBC 0x005902d0 _$E344
// FUNCTION: STBC 0x005902e0 _$E343
// FUNCTION: STBC 0x005902f0 _$E348
// FUNCTION: STBC 0x00590300 _$E347
// FUNCTION: STBC 0x00590310 _$E353
// FUNCTION: STBC 0x00590320 _$E352
// FUNCTION: STBC 0x00590330 _$E357
// FUNCTION: STBC 0x00590340 _$E356
// FUNCTION: STBC 0x00590350 _$E361
// FUNCTION: STBC 0x00590360 _$E360
// FUNCTION: STBC 0x00590370 _$E366
// FUNCTION: STBC 0x00590380 _$E365
// FUNCTION: STBC 0x00590390 _$E370
// FUNCTION: STBC 0x005903a0 _$E369
// FUNCTION: STBC 0x005903b0 _$E375
// FUNCTION: STBC 0x005903c0 _$E374
// FUNCTION: STBC 0x005903d0 _$E379
// FUNCTION: STBC 0x005903e0 _$E378
// FUNCTION: STBC 0x005903f0 _$E383
// FUNCTION: STBC 0x00590400 _$E382
// FUNCTION: STBC 0x00590410 _$E388
// FUNCTION: STBC 0x00590420 _$E387
// FUNCTION: STBC 0x00590430 _$E393
// FUNCTION: STBC 0x00590440 _$E392
// FUNCTION: STBC 0x00590450 _$E397
// FUNCTION: STBC 0x00590460 _$E396
// FUNCTION: STBC 0x00590470 _$E401
// FUNCTION: STBC 0x00590480 _$E400
// FUNCTION: STBC 0x00590490 _$E406
// FUNCTION: STBC 0x005904a0 _$E405
// FUNCTION: STBC 0x005904b0 _$E410
// FUNCTION: STBC 0x005904c0 _$E409
// FUNCTION: STBC 0x005904d0 _$E414
// FUNCTION: STBC 0x005904e0 _$E413
// FUNCTION: STBC 0x005904f0 _$E418
// FUNCTION: STBC 0x00590500 _$E417
// FUNCTION: STBC 0x00590510 _$E422
// FUNCTION: STBC 0x00590520 _$E421
// FUNCTION: STBC 0x00590530 _$E431
// FUNCTION: STBC 0x00590540 _$E430
// FUNCTION: STBC 0x00590550 _$E436
// FUNCTION: STBC 0x00590560 _$E435
// FUNCTION: STBC 0x00590570 _$E440
// FUNCTION: STBC 0x00590580 _$E439
// FUNCTION: STBC 0x00590590 _$E445
// FUNCTION: STBC 0x005905a0 _$E444
// FUNCTION: STBC 0x005905b0 _$E450
// FUNCTION: STBC 0x005905c0 _$E449
// FUNCTION: STBC 0x005905d0 _$E520
// FUNCTION: STBC 0x005905e0 _$E519
// FUNCTION: STBC 0x005905f0 _$E525
// FUNCTION: STBC 0x00590600 _$E524
// FUNCTION: STBC 0x00590610 _$E529
// FUNCTION: STBC 0x00590620 _$E528

/*
================
WaypointPathDisplay::WaypointPathDisplay
================
*/
// FUNCTION: STBC 0x0058f760
WaypointPathDisplay::WaypointPathDisplay( NiNode *parent_, const BezierCurve &curve_ ) : parent( parent_ ), curve( curve_ ) {
	Build();
}

/*
================
WaypointPathDisplay::~WaypointPathDisplay

Takes the lines off the parent.
================
*/
// FUNCTION: STBC 0x0058f7c0
WaypointPathDisplay::~WaypointPathDisplay() {
	parent->DetachChild( lines );
	lines = NULL;
}

/*
================
WaypointPathDisplay::Build

Nine points from the curve's start to its end, joined in order: every
point but the last is joined to the next.
================
*/
// FUNCTION: STBC 0x0058f890
void WaypointPathDisplay::Build() {
	// MATCH-PENDING: R17, NiColorA's assignment is written out here: only the inline budget shows it (with the operator
	// retail's inline NiColorA constructor and NiProperty constructor go out of line)
	if ( lines != NULL ) {
		parent->DetachChild( lines );
		lines = NULL;
	}

	NiPoint3 *vertices = new NiPoint3[NUM_POINTS];
	NiColorA *colors = new NiColorA[NUM_POINTS];
	unsigned char *connections = new unsigned char[NUM_POINTS];
	int i;
	for ( i = 0; i < NUM_POINTS; i++ ) {
		float t = i * ( 1.0f / ( NUM_POINTS - 1 ) );
		vertices[i] = curve.Evaluate( t );
		NiColorA &color = colors[i];
		color.r = NiColorA::WHITE.r;
		color.g = NiColorA::WHITE.g;
		color.b = NiColorA::WHITE.b;
		color.a = NiColorA::WHITE.a;
		connections[i] = true;
	}
	connections[NUM_POINTS - 1] = false;

	NiPoint2 *textures = new NiPoint2[NUM_POINTS];
	for ( i = 0; i < NUM_POINTS; i++ ) {
		textures[i] = NiPoint2::ZERO;
	}

	lines = new NiLines( NUM_POINTS, vertices, colors, textures, connections );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	lines->AttachProperty( vertexColor );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( true );
	lines->AttachProperty( zBuffer );

	NiTextureProperty *texture = new NiTextureProperty;
	texture->SetImage( g_kImageManager.GetImage( "data/Textures/White.tga", true, true ) );
	lines->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	lines->AttachProperty( textureMode );

	lines->UpdateProperties();
	parent->AttachChild( lines, false );
	lines->Update( 0.0f );
}
