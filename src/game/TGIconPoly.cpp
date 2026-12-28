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
// FUNCTION: STBC 0x00740c70 _$E424
// FUNCTION: STBC 0x00740c90 _$E423

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0073fd50 _$E32
// FUNCTION: STBC 0x0073fd60 _$E29
// FUNCTION: STBC 0x0073fd70 _$E31
// FUNCTION: STBC 0x0073fd80 _$E30
// FUNCTION: STBC 0x0073fd90 _$E38
// FUNCTION: STBC 0x0073fda0 _$E35
// FUNCTION: STBC 0x0073fdb0 _$E37
// FUNCTION: STBC 0x0073fdc0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0073fdd0 _$E68
// FUNCTION: STBC 0x0073fde0 _$E67
// FUNCTION: STBC 0x0073fdf0 _$E72
// FUNCTION: STBC 0x0073fe00 _$E71
// FUNCTION: STBC 0x0073fe10 _$E76
// FUNCTION: STBC 0x0073fe20 _$E75
// FUNCTION: STBC 0x0073fe30 _$E80
// FUNCTION: STBC 0x0073fe40 _$E79
// FUNCTION: STBC 0x0073fe50 _$E84
// FUNCTION: STBC 0x0073fe60 _$E83
// FUNCTION: STBC 0x0073fe70 _$E88
// FUNCTION: STBC 0x0073fe80 _$E87
// FUNCTION: STBC 0x0073fe90 _$E110
// FUNCTION: STBC 0x0073fea0 _$E109
// FUNCTION: STBC 0x0073feb0 _$E117
// FUNCTION: STBC 0x0073fec0 _$E116
// FUNCTION: STBC 0x0073fed0 _$E130
// FUNCTION: STBC 0x0073fee0 _$E129
// FUNCTION: STBC 0x0073fef0 _$E135
// FUNCTION: STBC 0x0073ff00 _$E134
// FUNCTION: STBC 0x0073ff10 _$E142
// FUNCTION: STBC 0x0073ff20 _$E141
// FUNCTION: STBC 0x0073ff30 _$E146
// FUNCTION: STBC 0x0073ff40 _$E145
// FUNCTION: STBC 0x0073ff50 _$E150
// FUNCTION: STBC 0x0073ff60 _$E149
// FUNCTION: STBC 0x0073ff70 _$E157
// FUNCTION: STBC 0x0073ff80 _$E156
// FUNCTION: STBC 0x0073ff90 _$E167
// FUNCTION: STBC 0x0073ffa0 _$E166
// FUNCTION: STBC 0x0073ffb0 _$E171
// FUNCTION: STBC 0x0073ffc0 _$E170
// FUNCTION: STBC 0x0073ffd0 _$E176
// FUNCTION: STBC 0x0073ffe0 _$E175
// FUNCTION: STBC 0x0073fff0 _$E188
// FUNCTION: STBC 0x00740000 _$E187
// FUNCTION: STBC 0x00740010 _$E192
// FUNCTION: STBC 0x00740020 _$E191
// FUNCTION: STBC 0x00740030 _$E196
// FUNCTION: STBC 0x00740040 _$E195
// FUNCTION: STBC 0x00740050 _$E203
// FUNCTION: STBC 0x00740060 _$E202
// FUNCTION: STBC 0x00740070 _$E207
// FUNCTION: STBC 0x00740080 _$E206
// FUNCTION: STBC 0x00740090 _$E213
// FUNCTION: STBC 0x007400a0 _$E212
// FUNCTION: STBC 0x007400b0 _$E217
// FUNCTION: STBC 0x007400c0 _$E216
// FUNCTION: STBC 0x007400d0 _$E221
// FUNCTION: STBC 0x007400e0 _$E220
// FUNCTION: STBC 0x007400f0 _$E225
// FUNCTION: STBC 0x00740100 _$E224
// FUNCTION: STBC 0x00740110 _$E229
// FUNCTION: STBC 0x00740120 _$E228
// FUNCTION: STBC 0x00740130 _$E233
// FUNCTION: STBC 0x00740140 _$E232
// FUNCTION: STBC 0x00740150 _$E237
// FUNCTION: STBC 0x00740160 _$E236
// FUNCTION: STBC 0x00740170 _$E241
// FUNCTION: STBC 0x00740180 _$E240
// FUNCTION: STBC 0x00740190 _$E245
// FUNCTION: STBC 0x007401a0 _$E244
// FUNCTION: STBC 0x007401b0 _$E249
// FUNCTION: STBC 0x007401c0 _$E248
// FUNCTION: STBC 0x007401d0 _$E253
// FUNCTION: STBC 0x007401e0 _$E252
// FUNCTION: STBC 0x007401f0 _$E258
// FUNCTION: STBC 0x00740200 _$E257
// FUNCTION: STBC 0x00740210 _$E262
// FUNCTION: STBC 0x00740220 _$E261
// FUNCTION: STBC 0x00740230 _$E267
// FUNCTION: STBC 0x00740240 _$E266
// FUNCTION: STBC 0x00740250 _$E271
// FUNCTION: STBC 0x00740260 _$E270
// FUNCTION: STBC 0x00740270 _$E275
// FUNCTION: STBC 0x00740280 _$E274
// FUNCTION: STBC 0x00740290 _$E279
// FUNCTION: STBC 0x007402a0 _$E278
// FUNCTION: STBC 0x007402b0 _$E283
// FUNCTION: STBC 0x007402c0 _$E282
// FUNCTION: STBC 0x007402d0 _$E288
// FUNCTION: STBC 0x007402e0 _$E287
// FUNCTION: STBC 0x007402f0 _$E292
// FUNCTION: STBC 0x00740300 _$E291
// FUNCTION: STBC 0x00740310 _$E296
// FUNCTION: STBC 0x00740320 _$E295
// FUNCTION: STBC 0x00740330 _$E300
// FUNCTION: STBC 0x00740340 _$E299
// FUNCTION: STBC 0x00740350 _$E306
// FUNCTION: STBC 0x00740360 _$E305
// FUNCTION: STBC 0x00740370 _$E311
// FUNCTION: STBC 0x00740380 _$E310
// FUNCTION: STBC 0x00740390 _$E316
// FUNCTION: STBC 0x007403a0 _$E315
// FUNCTION: STBC 0x007403b0 _$E320
// FUNCTION: STBC 0x007403c0 _$E319
// FUNCTION: STBC 0x007403d0 _$E325
// FUNCTION: STBC 0x007403e0 _$E324
// FUNCTION: STBC 0x007403f0 _$E329
// FUNCTION: STBC 0x00740400 _$E328
// FUNCTION: STBC 0x00740410 _$E333
// FUNCTION: STBC 0x00740420 _$E332
// FUNCTION: STBC 0x00740430 _$E338
// FUNCTION: STBC 0x00740440 _$E337
// FUNCTION: STBC 0x00740450 _$E342
// FUNCTION: STBC 0x00740460 _$E341
// FUNCTION: STBC 0x00740470 _$E347
// FUNCTION: STBC 0x00740480 _$E346
// FUNCTION: STBC 0x00740490 _$E351
// FUNCTION: STBC 0x007404a0 _$E350
// FUNCTION: STBC 0x007404b0 _$E355
// FUNCTION: STBC 0x007404c0 _$E354
// FUNCTION: STBC 0x007404d0 _$E360
// FUNCTION: STBC 0x007404e0 _$E359
// FUNCTION: STBC 0x007404f0 _$E365
// FUNCTION: STBC 0x00740500 _$E364
// FUNCTION: STBC 0x00740510 _$E369
// FUNCTION: STBC 0x00740520 _$E368
// FUNCTION: STBC 0x00740530 _$E373
// FUNCTION: STBC 0x00740540 _$E372
// FUNCTION: STBC 0x00740550 _$E377
// FUNCTION: STBC 0x00740560 _$E376
// FUNCTION: STBC 0x00740570 _$E381
// FUNCTION: STBC 0x00740580 _$E380
// FUNCTION: STBC 0x00740590 _$E385
// FUNCTION: STBC 0x007405a0 _$E384
// FUNCTION: STBC 0x007405b0 _$E389
// FUNCTION: STBC 0x007405c0 _$E388
// FUNCTION: STBC 0x007405d0 _$E393
// FUNCTION: STBC 0x007405e0 _$E392
// FUNCTION: STBC 0x007405f0 _$E397
// FUNCTION: STBC 0x00740600 _$E396
// FUNCTION: STBC 0x00740610 _$E402
// FUNCTION: STBC 0x00740620 _$E401
// FUNCTION: STBC 0x00740630 _$E406
// FUNCTION: STBC 0x00740640 _$E405
// FUNCTION: STBC 0x00740650 _$E411
// FUNCTION: STBC 0x00740660 _$E410
// FUNCTION: STBC 0x00740670 _$E416
// FUNCTION: STBC 0x00740680 _$E415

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
