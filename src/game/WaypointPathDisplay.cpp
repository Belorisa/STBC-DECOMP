/*
===============================================================================

	WaypointPathDisplay.cpp

	The line along a waypoint's path (see WaypointPathDisplay.h).

===============================================================================
*/

#include <iostream>
#include "WaypointPathDisplay.h"
#include "NiMain.h"
#include "ImageManagerClass.h"
#include "NiLines.h"
#include "NiNode.h"
#include "NiColor.h"
#include "NiPoint2.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00590060 _$E437
// FUNCTION: STBC 0x00590080 _$E436

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0058fc40 _$E32
// FUNCTION: STBC 0x0058fc50 _$E29
// FUNCTION: STBC 0x0058fc60 _$E31
// FUNCTION: STBC 0x0058fc70 _$E30
// FUNCTION: STBC 0x0058fc80 _$E38
// FUNCTION: STBC 0x0058fc90 _$E35
// FUNCTION: STBC 0x0058fca0 _$E37
// FUNCTION: STBC 0x0058fcb0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0058fcc0 _$E73
// FUNCTION: STBC 0x0058fcd0 _$E72
// FUNCTION: STBC 0x0058fce0 _$E77
// FUNCTION: STBC 0x0058fcf0 _$E76
// FUNCTION: STBC 0x0058fd00 _$E81
// FUNCTION: STBC 0x0058fd10 _$E80
// FUNCTION: STBC 0x0058fd20 _$E85
// FUNCTION: STBC 0x0058fd30 _$E84
// FUNCTION: STBC 0x0058fd40 _$E89
// FUNCTION: STBC 0x0058fd50 _$E88
// FUNCTION: STBC 0x0058fd60 _$E93
// FUNCTION: STBC 0x0058fd70 _$E92
// FUNCTION: STBC 0x0058fd80 _$E110
// FUNCTION: STBC 0x0058fd90 _$E109
// FUNCTION: STBC 0x0058fda0 _$E117
// FUNCTION: STBC 0x0058fdb0 _$E116
// FUNCTION: STBC 0x0058fdc0 _$E130
// FUNCTION: STBC 0x0058fdd0 _$E129
// FUNCTION: STBC 0x0058fde0 _$E135
// FUNCTION: STBC 0x0058fdf0 _$E134
// FUNCTION: STBC 0x0058fe00 _$E142
// FUNCTION: STBC 0x0058fe10 _$E141
// FUNCTION: STBC 0x0058fe40 _$E146
// FUNCTION: STBC 0x0058fe50 _$E145
// FUNCTION: STBC 0x0058fe60 _$E150
// FUNCTION: STBC 0x0058fe70 _$E149
// FUNCTION: STBC 0x0058fe80 _$E157
// FUNCTION: STBC 0x0058fe90 _$E156
// FUNCTION: STBC 0x0058fea0 _$E167
// FUNCTION: STBC 0x0058feb0 _$E166
// FUNCTION: STBC 0x0058fec0 _$E171
// FUNCTION: STBC 0x0058fed0 _$E170
// FUNCTION: STBC 0x0058fee0 _$E176
// FUNCTION: STBC 0x0058fef0 _$E175
// FUNCTION: STBC 0x0058ff00 _$E188
// FUNCTION: STBC 0x0058ff10 _$E187
// FUNCTION: STBC 0x0058ff20 _$E192
// FUNCTION: STBC 0x0058ff30 _$E191
// FUNCTION: STBC 0x0058ff40 _$E196
// FUNCTION: STBC 0x0058ff50 _$E195
// FUNCTION: STBC 0x0058ff60 _$E203
// FUNCTION: STBC 0x0058ff70 _$E202
// FUNCTION: STBC 0x0058ff80 _$E207
// FUNCTION: STBC 0x0058ff90 _$E206
// FUNCTION: STBC 0x0058ffa0 _$E213
// FUNCTION: STBC 0x0058ffb0 _$E212
// FUNCTION: STBC 0x0058ffc0 _$E217
// FUNCTION: STBC 0x0058ffd0 _$E216
// FUNCTION: STBC 0x0058ffe0 _$E221
// FUNCTION: STBC 0x0058fff0 _$E220
// FUNCTION: STBC 0x00590000 _$E225
// FUNCTION: STBC 0x00590010 _$E224
// FUNCTION: STBC 0x00590020 _$E229
// FUNCTION: STBC 0x00590030 _$E228
// FUNCTION: STBC 0x00590040 _$E233
// FUNCTION: STBC 0x00590050 _$E232
// FUNCTION: STBC 0x00590090 _$E237
// FUNCTION: STBC 0x005900a0 _$E236
// FUNCTION: STBC 0x005900b0 _$E241
// FUNCTION: STBC 0x005900c0 _$E240
// FUNCTION: STBC 0x005900d0 _$E245
// FUNCTION: STBC 0x005900e0 _$E244
// FUNCTION: STBC 0x005900f0 _$E249
// FUNCTION: STBC 0x00590100 _$E248
// FUNCTION: STBC 0x00590110 _$E253
// FUNCTION: STBC 0x00590120 _$E252
// FUNCTION: STBC 0x00590130 _$E258
// FUNCTION: STBC 0x00590140 _$E257
// FUNCTION: STBC 0x00590150 _$E262
// FUNCTION: STBC 0x00590160 _$E261
// FUNCTION: STBC 0x00590170 _$E267
// FUNCTION: STBC 0x00590180 _$E266
// FUNCTION: STBC 0x00590190 _$E271
// FUNCTION: STBC 0x005901a0 _$E270
// FUNCTION: STBC 0x005901b0 _$E275
// FUNCTION: STBC 0x005901c0 _$E274
// FUNCTION: STBC 0x005901d0 _$E279
// FUNCTION: STBC 0x005901e0 _$E278
// FUNCTION: STBC 0x005901f0 _$E283
// FUNCTION: STBC 0x00590200 _$E282
// FUNCTION: STBC 0x00590210 _$E288
// FUNCTION: STBC 0x00590220 _$E287
// FUNCTION: STBC 0x00590230 _$E292
// FUNCTION: STBC 0x00590240 _$E291
// FUNCTION: STBC 0x00590250 _$E296
// FUNCTION: STBC 0x00590260 _$E295
// FUNCTION: STBC 0x00590270 _$E300
// FUNCTION: STBC 0x00590280 _$E299
// FUNCTION: STBC 0x00590290 _$E306
// FUNCTION: STBC 0x005902a0 _$E305
// FUNCTION: STBC 0x005902b0 _$E311
// FUNCTION: STBC 0x005902c0 _$E310
// FUNCTION: STBC 0x005902d0 _$E316
// FUNCTION: STBC 0x005902e0 _$E315
// FUNCTION: STBC 0x005902f0 _$E320
// FUNCTION: STBC 0x00590300 _$E319
// FUNCTION: STBC 0x00590310 _$E325
// FUNCTION: STBC 0x00590320 _$E324
// FUNCTION: STBC 0x00590330 _$E329
// FUNCTION: STBC 0x00590340 _$E328
// FUNCTION: STBC 0x00590350 _$E333
// FUNCTION: STBC 0x00590360 _$E332
// FUNCTION: STBC 0x00590370 _$E338
// FUNCTION: STBC 0x00590380 _$E337
// FUNCTION: STBC 0x00590390 _$E342
// FUNCTION: STBC 0x005903a0 _$E341
// FUNCTION: STBC 0x005903b0 _$E347
// FUNCTION: STBC 0x005903c0 _$E346
// FUNCTION: STBC 0x005903d0 _$E351
// FUNCTION: STBC 0x005903e0 _$E350
// FUNCTION: STBC 0x005903f0 _$E355
// FUNCTION: STBC 0x00590400 _$E354
// FUNCTION: STBC 0x00590410 _$E360
// FUNCTION: STBC 0x00590420 _$E359
// FUNCTION: STBC 0x00590430 _$E365
// FUNCTION: STBC 0x00590440 _$E364
// FUNCTION: STBC 0x00590450 _$E369
// FUNCTION: STBC 0x00590460 _$E368
// FUNCTION: STBC 0x00590470 _$E373
// FUNCTION: STBC 0x00590480 _$E372
// FUNCTION: STBC 0x00590490 _$E377
// FUNCTION: STBC 0x005904a0 _$E376
// FUNCTION: STBC 0x005904b0 _$E381
// FUNCTION: STBC 0x005904c0 _$E380
// FUNCTION: STBC 0x005904d0 _$E385
// FUNCTION: STBC 0x005904e0 _$E384
// FUNCTION: STBC 0x005904f0 _$E389
// FUNCTION: STBC 0x00590500 _$E388
// FUNCTION: STBC 0x00590510 _$E393
// FUNCTION: STBC 0x00590520 _$E392
// FUNCTION: STBC 0x00590530 _$E397
// FUNCTION: STBC 0x00590540 _$E396
// FUNCTION: STBC 0x00590550 _$E402
// FUNCTION: STBC 0x00590560 _$E401
// FUNCTION: STBC 0x00590570 _$E406
// FUNCTION: STBC 0x00590580 _$E405
// FUNCTION: STBC 0x00590590 _$E411
// FUNCTION: STBC 0x005905a0 _$E410
// FUNCTION: STBC 0x005905b0 _$E416
// FUNCTION: STBC 0x005905c0 _$E415
// FUNCTION: STBC 0x005905d0 _$E420
// FUNCTION: STBC 0x005905e0 _$E419
// FUNCTION: STBC 0x005905f0 _$E425
// FUNCTION: STBC 0x00590600 _$E424
// FUNCTION: STBC 0x00590610 _$E429
// FUNCTION: STBC 0x00590620 _$E428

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
