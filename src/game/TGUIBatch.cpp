/*
===============================================================================

	TGUIBatch.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "NiMain.h"
#include "TGUIBatch.h"
#include "NiTriShapeDynamicData.h"
#include "TGIconPoly.h"
#include "TGIconManager.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00747b40 _$E32
// FUNCTION: STBC 0x00747b50 _$E29
// FUNCTION: STBC 0x00747b60 _$E31
// FUNCTION: STBC 0x00747b70 _$E30
// FUNCTION: STBC 0x00747b80 _$E38
// FUNCTION: STBC 0x00747b90 _$E35
// FUNCTION: STBC 0x00747ba0 _$E37
// FUNCTION: STBC 0x00747bb0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00747bc0 _$E68
// FUNCTION: STBC 0x00747bd0 _$E67
// FUNCTION: STBC 0x00747be0 _$E72
// FUNCTION: STBC 0x00747bf0 _$E71
// FUNCTION: STBC 0x00747c00 _$E76
// FUNCTION: STBC 0x00747c10 _$E75
// FUNCTION: STBC 0x00747c20 _$E80
// FUNCTION: STBC 0x00747c30 _$E79
// FUNCTION: STBC 0x00747c40 _$E84
// FUNCTION: STBC 0x00747c50 _$E83
// FUNCTION: STBC 0x00747c60 _$E88
// FUNCTION: STBC 0x00747c70 _$E87
// FUNCTION: STBC 0x00747c80 _$E110
// FUNCTION: STBC 0x00747c90 _$E109
// FUNCTION: STBC 0x00747ca0 _$E117
// FUNCTION: STBC 0x00747cb0 _$E116
// FUNCTION: STBC 0x00747cc0 _$E130
// FUNCTION: STBC 0x00747cd0 _$E129
// FUNCTION: STBC 0x00747ce0 _$E135
// FUNCTION: STBC 0x00747cf0 _$E134
// FUNCTION: STBC 0x00747d00 _$E142
// FUNCTION: STBC 0x00747d10 _$E141
// FUNCTION: STBC 0x00747d20 _$E146
// FUNCTION: STBC 0x00747d30 _$E145
// FUNCTION: STBC 0x00747d40 _$E150
// FUNCTION: STBC 0x00747d50 _$E149
// FUNCTION: STBC 0x00747d60 _$E157
// FUNCTION: STBC 0x00747d70 _$E156
// FUNCTION: STBC 0x00747d80 _$E167
// FUNCTION: STBC 0x00747d90 _$E166
// FUNCTION: STBC 0x00747da0 _$E171
// FUNCTION: STBC 0x00747db0 _$E170
// FUNCTION: STBC 0x00747dc0 _$E176
// FUNCTION: STBC 0x00747dd0 _$E175
// FUNCTION: STBC 0x00747de0 _$E188
// FUNCTION: STBC 0x00747df0 _$E187
// FUNCTION: STBC 0x00747e00 _$E192
// FUNCTION: STBC 0x00747e10 _$E191
// FUNCTION: STBC 0x00747e20 _$E196
// FUNCTION: STBC 0x00747e30 _$E195
// FUNCTION: STBC 0x00747e40 _$E203
// FUNCTION: STBC 0x00747e50 _$E202
// FUNCTION: STBC 0x00747e60 _$E207
// FUNCTION: STBC 0x00747e70 _$E206
// FUNCTION: STBC 0x00747e80 _$E213
// FUNCTION: STBC 0x00747e90 _$E212
// FUNCTION: STBC 0x00747ea0 _$E217
// FUNCTION: STBC 0x00747eb0 _$E216
// FUNCTION: STBC 0x00747ec0 _$E221
// FUNCTION: STBC 0x00747ed0 _$E220
// FUNCTION: STBC 0x00747ee0 _$E225
// FUNCTION: STBC 0x00747ef0 _$E224
// FUNCTION: STBC 0x00747f00 _$E229
// FUNCTION: STBC 0x00747f10 _$E228
// FUNCTION: STBC 0x00747f20 _$E233
// FUNCTION: STBC 0x00747f30 _$E232
// FUNCTION: STBC 0x00747f40 _$E237
// FUNCTION: STBC 0x00747f50 _$E236
// FUNCTION: STBC 0x00747f60 _$E241
// FUNCTION: STBC 0x00747f70 _$E240
// FUNCTION: STBC 0x00747f80 _$E245
// FUNCTION: STBC 0x00747f90 _$E244
// FUNCTION: STBC 0x00747fa0 _$E249
// FUNCTION: STBC 0x00747fb0 _$E248
// FUNCTION: STBC 0x00747fc0 _$E253
// FUNCTION: STBC 0x00747fd0 _$E252
// FUNCTION: STBC 0x00747fe0 _$E258
// FUNCTION: STBC 0x00747ff0 _$E257
// FUNCTION: STBC 0x00748000 _$E262
// FUNCTION: STBC 0x00748010 _$E261
// FUNCTION: STBC 0x00748020 _$E267
// FUNCTION: STBC 0x00748030 _$E266
// FUNCTION: STBC 0x00748040 _$E271
// FUNCTION: STBC 0x00748050 _$E270
// FUNCTION: STBC 0x00748060 _$E275
// FUNCTION: STBC 0x00748070 _$E274
// FUNCTION: STBC 0x00748080 _$E279
// FUNCTION: STBC 0x00748090 _$E278
// FUNCTION: STBC 0x007480a0 _$E283
// FUNCTION: STBC 0x007480b0 _$E282
// FUNCTION: STBC 0x007480c0 _$E288
// FUNCTION: STBC 0x007480d0 _$E287
// FUNCTION: STBC 0x007480e0 _$E292
// FUNCTION: STBC 0x007480f0 _$E291
// FUNCTION: STBC 0x00748100 _$E296
// FUNCTION: STBC 0x00748110 _$E295
// FUNCTION: STBC 0x00748120 _$E300
// FUNCTION: STBC 0x00748130 _$E299
// FUNCTION: STBC 0x00748140 _$E306
// FUNCTION: STBC 0x00748150 _$E305
// FUNCTION: STBC 0x00748160 _$E311
// FUNCTION: STBC 0x00748170 _$E310
// FUNCTION: STBC 0x00748180 _$E316
// FUNCTION: STBC 0x00748190 _$E315
// FUNCTION: STBC 0x007481a0 _$E320
// FUNCTION: STBC 0x007481b0 _$E319
// FUNCTION: STBC 0x007481c0 _$E325
// FUNCTION: STBC 0x007481d0 _$E324
// FUNCTION: STBC 0x007481e0 _$E329
// FUNCTION: STBC 0x007481f0 _$E328
// FUNCTION: STBC 0x00748200 _$E333
// FUNCTION: STBC 0x00748210 _$E332
// FUNCTION: STBC 0x00748220 _$E338
// FUNCTION: STBC 0x00748230 _$E337
// FUNCTION: STBC 0x00748240 _$E342
// FUNCTION: STBC 0x00748250 _$E341
// FUNCTION: STBC 0x00748260 _$E347
// FUNCTION: STBC 0x00748270 _$E346
// FUNCTION: STBC 0x00748280 _$E351
// FUNCTION: STBC 0x00748290 _$E350
// FUNCTION: STBC 0x007482a0 _$E355
// FUNCTION: STBC 0x007482b0 _$E354
// FUNCTION: STBC 0x007482c0 _$E360
// FUNCTION: STBC 0x007482d0 _$E359
// FUNCTION: STBC 0x007482e0 _$E365
// FUNCTION: STBC 0x007482f0 _$E364
// FUNCTION: STBC 0x00748300 _$E369
// FUNCTION: STBC 0x00748310 _$E368
// FUNCTION: STBC 0x00748320 _$E373
// FUNCTION: STBC 0x00748330 _$E372
// FUNCTION: STBC 0x00748340 _$E377
// FUNCTION: STBC 0x00748350 _$E376
// FUNCTION: STBC 0x00748360 _$E381
// FUNCTION: STBC 0x00748370 _$E380
// FUNCTION: STBC 0x00748380 _$E385
// FUNCTION: STBC 0x00748390 _$E384
// FUNCTION: STBC 0x007483a0 _$E389
// FUNCTION: STBC 0x007483b0 _$E388
// FUNCTION: STBC 0x007483c0 _$E393
// FUNCTION: STBC 0x007483d0 _$E392
// FUNCTION: STBC 0x007483e0 _$E397
// FUNCTION: STBC 0x007483f0 _$E396
// FUNCTION: STBC 0x00748400 _$E402
// FUNCTION: STBC 0x00748410 _$E401
// FUNCTION: STBC 0x00748420 _$E406
// FUNCTION: STBC 0x00748430 _$E405
// FUNCTION: STBC 0x00748440 _$E411
// FUNCTION: STBC 0x00748450 _$E410
// FUNCTION: STBC 0x00748460 _$E416
// FUNCTION: STBC 0x00748470 _$E415

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00748de0 _$E427
// FUNCTION: STBC 0x00748e00 _$E426

/*
================
TGUIBatch::TGUIBatch

An empty batch drawing from the texture: a shape with a unit bound and the
texture, a blending alpha, a vertex colour, a white emissive material and,
for a non-zero clamp mode, a texture mode clamping one way (1), the other
(2) or both.
================
*/
// FUNCTION: STBC 0x00748480
TGUIBatch::TGUIBatch( NiTextureProperty *texture_, int clamp ) {
	next = NULL;
	texture = texture_;
	shape = new NiTriShape( (NiTriShapeData *)NULL );
	shape->GetWorldBound().SetCenter( 0.5f, 0.5f, 1.5f );
	shape->GetWorldBound().SetRadius( 1.0f );
	iconPolys = NULL;
	numIconPolys = 0;
	maxIconPolys = 0;
	shape->AttachProperty( texture_ );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	shape->AttachProperty( alpha );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	shape->AttachProperty( vertexColor );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor::WHITE );
	shape->AttachProperty( material );

	if ( clamp != 0 ) {
		NiTextureModeProperty *textureMode = new NiTextureModeProperty;
		if ( clamp == 2 ) {
			textureMode->SetClampMode( NiTextureModeProperty::CLAMP_S_WRAP_T );
		} else if ( clamp == 1 ) {
			textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_CLAMP_T );
		} else {
			textureMode->SetClampMode( NiTextureModeProperty::CLAMP_S_CLAMP_T );
		}
		shape->AttachProperty( textureMode );
	}
	shape->UpdateProperties();
}

/*
================
TGUIBatch::~TGUIBatch

Releases the two NetImmerse objects and frees the block.
================
*/
// FUNCTION: STBC 0x007487b0
TGUIBatch::~TGUIBatch( void ) {
	texture = NULL;
	shape = NULL;
	if ( iconPolys != NULL ) {
		delete iconPolys;
	}
}

/*
================
TGUIBatch::AddIconPoly
================
*/
// FUNCTION: STBC 0x00748890
TGIconPoly *TGUIBatch::AddIconPoly( TGRect *rect, NiPoint2 *textureCoords, NiColorA *color ) {
	if ( numIconPolys == maxIconPolys ) {
		Grow();
	}
	TGIconPoly *poly = g_kIconManager.AllocIconPoly();
	NiTriShapeData *data = shape->GetShapeData();
	poly->index = numIconPolys;
	poly->batch = this;
	iconPolys[numIconPolys] = poly;
	numIconPolys++;
	data->SetActiveTriangleCount( numIconPolys * 2 );
	data->SetActiveVertexCount( numIconPolys * 4 );
	poly->rect = *rect;
	poly->UpdateVertices();
	poly->SetTextureCoords( textureCoords );
	poly->SetColor( color );
	data->IncRevisionID();
	return poly;
}

/*
================
TGUIBatch::RemoveIconPoly

The batch's last quad moves into the removed poly's place (its vertices,
texture coordinates and colours, and its poly), the active counts drop by
one quad, and the poly goes back to the icon manager.
================
*/
// FUNCTION: STBC 0x00748950 ?RemoveIconPoly@TGUIBatch@@QAEXPAVTGIconPoly@@@Z
void TGUIBatch::RemoveIconPoly( TGIconPoly *poly ) {
	unsigned short index = poly->index;
	NiTriShapeData *data = shape->GetShapeData();
	NiPoint3 *vertices = data->GetVertices();
	NiPoint2 *textures = data->GetTextures();
	NiColorA *colors = data->GetColors();

	if ( numIconPolys > 1 && index < numIconPolys - 1 ) {
		unsigned short to = index * 4;
		unsigned short from = numIconPolys * 4 - 4;
		for ( int i = 0; i < 4; i++ ) {
			vertices[to + i] = vertices[from + i];
			textures[to + i] = textures[from + i];
			colors[to + i] = colors[from + i];
		}
		iconPolys[index] = iconPolys[numIconPolys - 1];
		iconPolys[index]->index = index;
	}

	numIconPolys--;
	data->SetActiveVertexCount( numIconPolys * 4 );
	data->SetActiveTriangleCount( numIconPolys * 2 );
	data->IncRevisionID();
	g_kIconManager.FreeIconPoly( poly );
}

/*
================
TGUIBatch::Grow

Makes new shape data with room for more quads (as many again as there is
room for now, at least 8 and at most 64), copies the quads in, and gives
each new quad its two triangles.
================
*/
// FUNCTION: STBC 0x00748ac0
void TGUIBatch::Grow( void ) {
	unsigned short growth = maxIconPolys;
	// MATCH-PENDING: R17, the first test reads the member, the second the local: only the registers show it (growth stays in its frame slot, added from memory at 0x748B10)
	if ( maxIconPolys == 0 ) {
		growth = 8;
	} else if ( growth > 64 ) {
		growth = 64;
	}

	NiTriShapeData *oldData = shape->GetShapeData();
	unsigned short quads = numIconPolys + growth;
	unsigned short numVertices = quads * 4;
	unsigned short numTriangles = quads * 2;
	NiPoint3 *vertices = new NiPoint3[numVertices];
	NiColorA *colors = new NiColorA[numVertices];
	NiPoint2 *textures = new NiPoint2[numVertices];
	unsigned short *triangles = new unsigned short[numTriangles * 3];
	maxIconPolys += growth;
	TGIconPoly **polys = new TGIconPoly *[maxIconPolys];
	NiTriShapeDynamicData *data = new NiTriShapeDynamicData( numVertices, vertices, NULL, colors, textures, numTriangles, triangles, 0, 0 );

	unsigned short vertex = numIconPolys * 4;
	unsigned short triangle = numIconPolys * 6;
	if ( oldData != NULL ) {
		NiPoint3 *oldVertices = oldData->GetVertices();
		NiPoint2 *oldTextures = oldData->GetTextures();
		NiColorA *oldColors = oldData->GetColors();
		unsigned short *oldTriangles = oldData->GetTriList();
		memcpy( vertices, oldVertices, vertex * sizeof( NiPoint3 ) );
		memcpy( textures, oldTextures, vertex * sizeof( NiPoint2 ) );
		memcpy( colors, oldColors, vertex * sizeof( NiColorA ) );
		memcpy( triangles, oldTriangles, triangle * sizeof( unsigned short ) );
		memcpy( polys, iconPolys, numIconPolys * sizeof( TGIconPoly * ) );
		delete iconPolys;
	}
	shape->SetModelData( data );
	iconPolys = polys;

	while ( growth-- ) {
		triangles[triangle] = vertex;
		triangles[triangle + 1] = vertex + 1;
		triangles[triangle + 2] = vertex + 3;
		triangles[triangle + 3] = vertex + 1;
		triangles[triangle + 4] = vertex + 2;
		triangles[triangle + 5] = vertex + 3;
		triangle += 6;
		vertex += 4;
	}

	data->SetActiveVertexCount( numIconPolys * 4 );
	data->SetActiveTriangleCount( numIconPolys * 2 );
}
