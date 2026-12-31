/*
===============================================================================

	TGIconPoly.cpp

	One icon drawn as a quad of a UI batch.

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "TGIconPoly.h"
#include "NiColor.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiTriShape.h"
#include "TGIconManager.h"
#include "TGUIBatch.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00740c70 _$E448
// FUNCTION: STBC 0x00740c90 _$E447

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0073fd50 _$E36
// FUNCTION: STBC 0x0073fd60 _$E33
// FUNCTION: STBC 0x0073fd70 _$E35
// FUNCTION: STBC 0x0073fd80 _$E34
// FUNCTION: STBC 0x0073fd90 _$E42
// FUNCTION: STBC 0x0073fda0 _$E39
// FUNCTION: STBC 0x0073fdb0 _$E41
// FUNCTION: STBC 0x0073fdc0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0073fdd0 _$E75
// FUNCTION: STBC 0x0073fde0 _$E74
// FUNCTION: STBC 0x0073fdf0 _$E79
// FUNCTION: STBC 0x0073fe00 _$E78
// FUNCTION: STBC 0x0073fe10 _$E99
// FUNCTION: STBC 0x0073fe20 _$E98
// FUNCTION: STBC 0x0073fe30 _$E103
// FUNCTION: STBC 0x0073fe40 _$E102
// FUNCTION: STBC 0x0073fe50 _$E107
// FUNCTION: STBC 0x0073fe60 _$E106
// FUNCTION: STBC 0x0073fe70 _$E111
// FUNCTION: STBC 0x0073fe80 _$E110
// FUNCTION: STBC 0x0073fe90 _$E117
// FUNCTION: STBC 0x0073fea0 _$E116
// FUNCTION: STBC 0x0073feb0 _$E128
// FUNCTION: STBC 0x0073fec0 _$E127
// FUNCTION: STBC 0x0073fed0 _$E142
// FUNCTION: STBC 0x0073fee0 _$E141
// FUNCTION: STBC 0x0073fef0 _$E147
// FUNCTION: STBC 0x0073ff00 _$E146
// FUNCTION: STBC 0x0073ff10 _$E156
// FUNCTION: STBC 0x0073ff20 _$E155
// FUNCTION: STBC 0x0073ff30 _$E160
// FUNCTION: STBC 0x0073ff40 _$E159
// FUNCTION: STBC 0x0073ff50 _$E167
// FUNCTION: STBC 0x0073ff60 _$E166
// FUNCTION: STBC 0x0073ff70 _$E174
// FUNCTION: STBC 0x0073ff80 _$E173
// FUNCTION: STBC 0x0073ff90 _$E184
// FUNCTION: STBC 0x0073ffa0 _$E183
// FUNCTION: STBC 0x0073ffb0 _$E188
// FUNCTION: STBC 0x0073ffc0 _$E187
// FUNCTION: STBC 0x0073ffd0 _$E193
// FUNCTION: STBC 0x0073ffe0 _$E192
// FUNCTION: STBC 0x0073fff0 _$E198
// FUNCTION: STBC 0x00740000 _$E197
// FUNCTION: STBC 0x00740010 _$E207
// FUNCTION: STBC 0x00740020 _$E206
// FUNCTION: STBC 0x00740030 _$E211
// FUNCTION: STBC 0x00740040 _$E210
// FUNCTION: STBC 0x00740050 _$E218
// FUNCTION: STBC 0x00740060 _$E217
// FUNCTION: STBC 0x00740070 _$E222
// FUNCTION: STBC 0x00740080 _$E221
// FUNCTION: STBC 0x00740090 _$E228
// FUNCTION: STBC 0x007400a0 _$E227
// FUNCTION: STBC 0x007400b0 _$E232
// FUNCTION: STBC 0x007400c0 _$E231
// FUNCTION: STBC 0x007400d0 _$E236
// FUNCTION: STBC 0x007400e0 _$E235
// FUNCTION: STBC 0x007400f0 _$E240
// FUNCTION: STBC 0x00740100 _$E239
// FUNCTION: STBC 0x00740110 _$E244
// FUNCTION: STBC 0x00740120 _$E243
// FUNCTION: STBC 0x00740130 _$E248
// FUNCTION: STBC 0x00740140 _$E247
// FUNCTION: STBC 0x00740150 _$E252
// FUNCTION: STBC 0x00740160 _$E251
// FUNCTION: STBC 0x00740170 _$E256
// FUNCTION: STBC 0x00740180 _$E255
// FUNCTION: STBC 0x00740190 _$E260
// FUNCTION: STBC 0x007401a0 _$E259
// FUNCTION: STBC 0x007401b0 _$E264
// FUNCTION: STBC 0x007401c0 _$E263
// FUNCTION: STBC 0x007401d0 _$E269
// FUNCTION: STBC 0x007401e0 _$E268
// FUNCTION: STBC 0x007401f0 _$E274
// FUNCTION: STBC 0x00740200 _$E273
// FUNCTION: STBC 0x00740210 _$E278
// FUNCTION: STBC 0x00740220 _$E277
// FUNCTION: STBC 0x00740230 _$E283
// FUNCTION: STBC 0x00740240 _$E282
// FUNCTION: STBC 0x00740250 _$E287
// FUNCTION: STBC 0x00740260 _$E286
// FUNCTION: STBC 0x00740270 _$E291
// FUNCTION: STBC 0x00740280 _$E290
// FUNCTION: STBC 0x00740290 _$E295
// FUNCTION: STBC 0x007402a0 _$E294
// FUNCTION: STBC 0x007402b0 _$E299
// FUNCTION: STBC 0x007402c0 _$E298
// FUNCTION: STBC 0x007402d0 _$E304
// FUNCTION: STBC 0x007402e0 _$E303
// FUNCTION: STBC 0x007402f0 _$E308
// FUNCTION: STBC 0x00740300 _$E307
// FUNCTION: STBC 0x00740310 _$E312
// FUNCTION: STBC 0x00740320 _$E311
// FUNCTION: STBC 0x00740330 _$E316
// FUNCTION: STBC 0x00740340 _$E315
// FUNCTION: STBC 0x00740350 _$E322
// FUNCTION: STBC 0x00740360 _$E321
// FUNCTION: STBC 0x00740370 _$E327
// FUNCTION: STBC 0x00740380 _$E326
// FUNCTION: STBC 0x00740390 _$E332
// FUNCTION: STBC 0x007403a0 _$E331
// FUNCTION: STBC 0x007403b0 _$E336
// FUNCTION: STBC 0x007403c0 _$E335
// FUNCTION: STBC 0x007403d0 _$E341
// FUNCTION: STBC 0x007403e0 _$E340
// FUNCTION: STBC 0x007403f0 _$E345
// FUNCTION: STBC 0x00740400 _$E344
// FUNCTION: STBC 0x00740410 _$E349
// FUNCTION: STBC 0x00740420 _$E348
// FUNCTION: STBC 0x00740430 _$E354
// FUNCTION: STBC 0x00740440 _$E353
// FUNCTION: STBC 0x00740450 _$E358
// FUNCTION: STBC 0x00740460 _$E357
// FUNCTION: STBC 0x00740470 _$E363
// FUNCTION: STBC 0x00740480 _$E362
// FUNCTION: STBC 0x00740490 _$E367
// FUNCTION: STBC 0x007404a0 _$E366
// FUNCTION: STBC 0x007404b0 _$E371
// FUNCTION: STBC 0x007404c0 _$E370
// FUNCTION: STBC 0x007404d0 _$E376
// FUNCTION: STBC 0x007404e0 _$E375
// FUNCTION: STBC 0x007404f0 _$E381
// FUNCTION: STBC 0x00740500 _$E380
// FUNCTION: STBC 0x00740510 _$E385
// FUNCTION: STBC 0x00740520 _$E384
// FUNCTION: STBC 0x00740530 _$E389
// FUNCTION: STBC 0x00740540 _$E388
// FUNCTION: STBC 0x00740550 _$E394
// FUNCTION: STBC 0x00740560 _$E393
// FUNCTION: STBC 0x00740570 _$E398
// FUNCTION: STBC 0x00740580 _$E397
// FUNCTION: STBC 0x00740590 _$E402
// FUNCTION: STBC 0x007405a0 _$E401
// FUNCTION: STBC 0x007405b0 _$E406
// FUNCTION: STBC 0x007405c0 _$E405
// FUNCTION: STBC 0x007405d0 _$E410
// FUNCTION: STBC 0x007405e0 _$E409
// FUNCTION: STBC 0x007405f0 _$E419
// FUNCTION: STBC 0x00740600 _$E418
// FUNCTION: STBC 0x00740610 _$E424
// FUNCTION: STBC 0x00740620 _$E423
// FUNCTION: STBC 0x00740630 _$E428
// FUNCTION: STBC 0x00740640 _$E427
// FUNCTION: STBC 0x00740650 _$E433
// FUNCTION: STBC 0x00740660 _$E432
// FUNCTION: STBC 0x00740670 _$E438
// FUNCTION: STBC 0x00740680 _$E437

/*
================
TGIconPoly::SetClipRect

Cuts the quad's texture coordinates to the clip rectangle: where the
rectangle lies beyond a clip edge, the coordinates on that side move in by the
fraction of the rectangle cut off, along the texture's horizontal or vertical
extent. Then the rectangle itself is clipped and the vertices rewritten.
================
*/
// FUNCTION: STBC 0x00740690
void TGIconPoly::SetClipRect( TGRect *clipRect ) {
	// MATCH-PENDING: R17, the locals shape, data and overlap are shown only by the inline budget: with all three the
	// bottom edge's products expand as retail's (0x740994), 90.4 without any one of them
	const float epsilon = 1e-05f;
	float width = GetWidth();
	float height = GetHeight();
	unsigned short vertex = index << 2;
	NiTriShape *shape = batch->shape;
	NiGeometryData *data = shape->GetModelDataPointer();
	NiPoint2 *textures = data->GetTextures();
	NiPoint2 horizontal = textures[vertex + 2] - textures[vertex + 1];
	NiPoint2 vertical = textures[vertex + 1] - textures[vertex];

	if ( rect.GetLeft() < clipRect->GetLeft() - epsilon ) {
		float overlap = clipRect->GetLeft() - rect.GetLeft();
		float cut = overlap / width;
		textures[vertex] += horizontal * cut;
		textures[vertex + 1] += horizontal * cut;
	}
	if ( rect.GetRight() > clipRect->GetRight() + epsilon ) {
		float overlap = rect.GetRight() - clipRect->GetRight();
		float cut = overlap / width;
		textures[vertex + 2] -= horizontal * cut;
		textures[vertex + 3] -= horizontal * cut;
	}
	if ( rect.GetTop() < clipRect->GetTop() - epsilon ) {
		float overlap = clipRect->GetTop() - rect.GetTop();
		float cut = overlap / height;
		textures[vertex] += vertical * cut;
		textures[vertex + 3] += vertical * cut;
	}
	if ( rect.GetBottom() > clipRect->GetBottom() + epsilon ) {
		float overlap = rect.GetBottom() - clipRect->GetBottom();
		float cut = overlap / height;
		textures[vertex + 1] -= vertical * cut;
		textures[vertex + 2] -= vertical * cut;
	}

	rect.ClipTo( clipRect );
	UpdateVertices();
}

/*
================
TGIconPoly::Move

Moves the rectangle by the offset and rewrites the quad.
================
*/
// FUNCTION: STBC 0x00740A10
void TGIconPoly::Move( NiPoint2 *offset ) {
	rect.left = offset->x + rect.left;
	rect.top = offset->y + rect.top;
	UpdateVertices();
}

/*
================
TGIconPoly::UpdateVertices

Writes the rectangle, pixel centre adjusted, into the quad's four vertices:
top left, bottom left, bottom right and top right.
================
*/
// FUNCTION: STBC 0x00740A30
void TGIconPoly::UpdateVertices( void ) {
	NiGeometryData *data = batch->shape->GetModelDataPointer();
	unsigned short vertex = index << 2;
	float left = rect.GetLeft() + g_kIconManager.screenCenterAdjX;
	float top = rect.GetTop() + g_kIconManager.screenCenterAdjY;
	float width = GetWidth();
	float height = GetHeight();
	NiPoint3 *vertices = data->GetVertices();

	vertices[vertex + 1].x = left;
	vertices[vertex].x = left;
	left += width;
	vertices[vertex + 3].x = left;
	vertices[vertex + 2].x = left;
	vertices[vertex].y = vertices[vertex + 3].y = 1.0f - top;
	top += height;
	vertices[vertex + 1].y = vertices[vertex + 2].y = 1.0f - top;
	vertices[vertex + 3].z = 1.0f;
	vertices[vertex + 2].z = 1.0f;
	vertices[vertex + 1].z = 1.0f;
	vertices[vertex].z = 1.0f;
	data->IncRevisionID();
}

/*
================
TGIconPoly::SetColor

Gives the quad's four vertices the colour.
================
*/
// FUNCTION: STBC 0x00740AE0
void TGIconPoly::SetColor( NiColorA *color ) {
	unsigned short vertex = index << 2;
	NiGeometryData *data = batch->shape->GetModelDataPointer();
	NiColorA *colors = data->GetColors();

	colors[vertex++] = *color;
	colors[vertex++] = *color;
	colors[vertex++] = *color;
	colors[vertex++] = *color;
	data->IncRevisionID();
}

/*
================
TGIconPoly::SetTextureCoords

Copies the four texture coordinates into the quad's.
================
*/
// FUNCTION: STBC 0x00740BB0
void TGIconPoly::SetTextureCoords( NiPoint2 *coords ) {
	unsigned short vertex = index << 2;
	NiGeometryData *data = batch->shape->GetModelDataPointer();
	NiPoint2 *textures = data->GetTextures();
	for ( int i = 0; i < 4; i++ ) {
		textures[vertex + i] = coords[i];
	}
	data->IncRevisionID();
}

/*
================
TGIconPoly::GetVertices

The quad's four vertices.
================
*/
// FUNCTION: STBC 0x00740C10
NiPoint3 *TGIconPoly::GetVertices( void ) {
	return batch->shape->GetModelDataPointer()->GetVertices() + index * 4;
}

/*
================
TGIconPoly::GetTextureCoords

The quad's four texture coordinates.
================
*/
// FUNCTION: STBC 0x00740C30
NiPoint2 *TGIconPoly::GetTextureCoords( void ) {
	return batch->shape->GetModelDataPointer()->GetTextures() + index * 4;
}

/*
================
TGIconPoly::GetColors

The quad's four vertex colors. Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x00740C50
NiColorA *TGIconPoly::GetColors( void ) {
	return batch->shape->GetModelDataPointer()->GetColors() + index * 4;
}
