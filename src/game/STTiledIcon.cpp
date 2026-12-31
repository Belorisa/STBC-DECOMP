/*
===============================================================================

	STTiledIcon.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "STTiledIcon.h"
#include "NiPoint2.h"
#include "NiTriShape.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0053af30 _$E552
// FUNCTION: STBC 0x0053af50 _$E551

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0053abb0 _$E87
// FUNCTION: STBC 0x0053abc0 _$E86
// FUNCTION: STBC 0x0053abd0 _$E91
// FUNCTION: STBC 0x0053abe0 _$E90
// FUNCTION: STBC 0x0053abf0 _$E111
// FUNCTION: STBC 0x0053ac00 _$E110
// FUNCTION: STBC 0x0053ac10 _$E115
// FUNCTION: STBC 0x0053ac20 _$E114
// FUNCTION: STBC 0x0053ac30 _$E119
// FUNCTION: STBC 0x0053ac40 _$E118
// FUNCTION: STBC 0x0053ac50 _$E123
// FUNCTION: STBC 0x0053ac60 _$E122
// FUNCTION: STBC 0x0053ac70 _$E129
// FUNCTION: STBC 0x0053ac80 _$E128
// FUNCTION: STBC 0x0053ac90 _$E140
// FUNCTION: STBC 0x0053aca0 _$E139
// FUNCTION: STBC 0x0053acb0 _$E154
// FUNCTION: STBC 0x0053acc0 _$E153
// FUNCTION: STBC 0x0053acd0 _$E159
// FUNCTION: STBC 0x0053ace0 _$E158
// FUNCTION: STBC 0x0053acf0 _$E168
// FUNCTION: STBC 0x0053ad00 _$E167
// FUNCTION: STBC 0x0053ad10 _$E172
// FUNCTION: STBC 0x0053ad20 _$E171
// FUNCTION: STBC 0x0053ad30 _$E179
// FUNCTION: STBC 0x0053ad40 _$E178
// FUNCTION: STBC 0x0053ad50 _$E186
// FUNCTION: STBC 0x0053ad60 _$E185
// FUNCTION: STBC 0x0053ad70 _$E196
// FUNCTION: STBC 0x0053ad80 _$E195
// FUNCTION: STBC 0x0053ad90 _$E200
// FUNCTION: STBC 0x0053ada0 _$E199
// FUNCTION: STBC 0x0053adb0 _$E205
// FUNCTION: STBC 0x0053adc0 _$E204
// FUNCTION: STBC 0x0053add0 _$E210
// FUNCTION: STBC 0x0053ade0 _$E209
// FUNCTION: STBC 0x0053adf0 _$E219
// FUNCTION: STBC 0x0053ae00 _$E218
// FUNCTION: STBC 0x0053ae10 _$E223
// FUNCTION: STBC 0x0053ae20 _$E222
// FUNCTION: STBC 0x0053ae30 _$E230
// FUNCTION: STBC 0x0053ae40 _$E229
// FUNCTION: STBC 0x0053ae50 _$E234
// FUNCTION: STBC 0x0053ae60 _$E233
// FUNCTION: STBC 0x0053ae70 _$E240
// FUNCTION: STBC 0x0053ae80 _$E239
// FUNCTION: STBC 0x0053ae90 _$E244
// FUNCTION: STBC 0x0053aea0 _$E243
// FUNCTION: STBC 0x0053aeb0 _$E248
// FUNCTION: STBC 0x0053aec0 _$E247
// FUNCTION: STBC 0x0053aed0 _$E252
// FUNCTION: STBC 0x0053aee0 _$E251
// FUNCTION: STBC 0x0053aef0 _$E256
// FUNCTION: STBC 0x0053af00 _$E255
// FUNCTION: STBC 0x0053af10 _$E260
// FUNCTION: STBC 0x0053af20 _$E259
// FUNCTION: STBC 0x0053af60 _$E264
// FUNCTION: STBC 0x0053af70 _$E263
// FUNCTION: STBC 0x0053af80 _$E268
// FUNCTION: STBC 0x0053af90 _$E267
// FUNCTION: STBC 0x0053afa0 _$E272
// FUNCTION: STBC 0x0053afb0 _$E271
// FUNCTION: STBC 0x0053afc0 _$E276
// FUNCTION: STBC 0x0053afd0 _$E275
// FUNCTION: STBC 0x0053afe0 _$E281
// FUNCTION: STBC 0x0053aff0 _$E280
// FUNCTION: STBC 0x0053b000 _$E286
// FUNCTION: STBC 0x0053b010 _$E285
// FUNCTION: STBC 0x0053b020 _$E290
// FUNCTION: STBC 0x0053b030 _$E289
// FUNCTION: STBC 0x0053b040 _$E295
// FUNCTION: STBC 0x0053b050 _$E294
// FUNCTION: STBC 0x0053b060 _$E299
// FUNCTION: STBC 0x0053b070 _$E298
// FUNCTION: STBC 0x0053b080 _$E303
// FUNCTION: STBC 0x0053b090 _$E302
// FUNCTION: STBC 0x0053b0a0 _$E307
// FUNCTION: STBC 0x0053b0b0 _$E306
// FUNCTION: STBC 0x0053b0c0 _$E311
// FUNCTION: STBC 0x0053b0d0 _$E310
// FUNCTION: STBC 0x0053b0e0 _$E316
// FUNCTION: STBC 0x0053b0f0 _$E315
// FUNCTION: STBC 0x0053b100 _$E320
// FUNCTION: STBC 0x0053b110 _$E319
// FUNCTION: STBC 0x0053b120 _$E324
// FUNCTION: STBC 0x0053b130 _$E323
// FUNCTION: STBC 0x0053b140 _$E328
// FUNCTION: STBC 0x0053b150 _$E327
// FUNCTION: STBC 0x0053b160 _$E334
// FUNCTION: STBC 0x0053b170 _$E333
// FUNCTION: STBC 0x0053b180 _$E339
// FUNCTION: STBC 0x0053b190 _$E338
// FUNCTION: STBC 0x0053b1a0 _$E344
// FUNCTION: STBC 0x0053b1b0 _$E343
// FUNCTION: STBC 0x0053b1c0 _$E348
// FUNCTION: STBC 0x0053b1d0 _$E347
// FUNCTION: STBC 0x0053b1e0 _$E353
// FUNCTION: STBC 0x0053b1f0 _$E352
// FUNCTION: STBC 0x0053b200 _$E357
// FUNCTION: STBC 0x0053b210 _$E356
// FUNCTION: STBC 0x0053b220 _$E361
// FUNCTION: STBC 0x0053b230 _$E360
// FUNCTION: STBC 0x0053b240 _$E366
// FUNCTION: STBC 0x0053b250 _$E365
// FUNCTION: STBC 0x0053b260 _$E370
// FUNCTION: STBC 0x0053b270 _$E369
// FUNCTION: STBC 0x0053b280 _$E375
// FUNCTION: STBC 0x0053b290 _$E374
// FUNCTION: STBC 0x0053b2a0 _$E379
// FUNCTION: STBC 0x0053b2b0 _$E378
// FUNCTION: STBC 0x0053b2c0 _$E383
// FUNCTION: STBC 0x0053b2d0 _$E382
// FUNCTION: STBC 0x0053b2e0 _$E388
// FUNCTION: STBC 0x0053b2f0 _$E387
// FUNCTION: STBC 0x0053b300 _$E393
// FUNCTION: STBC 0x0053b310 _$E392
// FUNCTION: STBC 0x0053b320 _$E397
// FUNCTION: STBC 0x0053b330 _$E396
// FUNCTION: STBC 0x0053b340 _$E401
// FUNCTION: STBC 0x0053b350 _$E400
// FUNCTION: STBC 0x0053b360 _$E406
// FUNCTION: STBC 0x0053b370 _$E405
// FUNCTION: STBC 0x0053b380 _$E410
// FUNCTION: STBC 0x0053b390 _$E409
// FUNCTION: STBC 0x0053b3a0 _$E414
// FUNCTION: STBC 0x0053b3b0 _$E413
// FUNCTION: STBC 0x0053b3c0 _$E418
// FUNCTION: STBC 0x0053b3d0 _$E417
// FUNCTION: STBC 0x0053b3e0 _$E422
// FUNCTION: STBC 0x0053b3f0 _$E421
// FUNCTION: STBC 0x0053b400 _$E431
// FUNCTION: STBC 0x0053b410 _$E430
// FUNCTION: STBC 0x0053b420 _$E436
// FUNCTION: STBC 0x0053b430 _$E435
// FUNCTION: STBC 0x0053b440 _$E440
// FUNCTION: STBC 0x0053b450 _$E439
// FUNCTION: STBC 0x0053b460 _$E445
// FUNCTION: STBC 0x0053b470 _$E444
// FUNCTION: STBC 0x0053b480 _$E450
// FUNCTION: STBC 0x0053b490 _$E449
// FUNCTION: STBC 0x0053b4f0 _$E520
// FUNCTION: STBC 0x0053b500 _$E519
// FUNCTION: STBC 0x0053b510 _$E525
// FUNCTION: STBC 0x0053b520 _$E524
// FUNCTION: STBC 0x0053b530 _$E529
// FUNCTION: STBC 0x0053b540 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0053ab30 _$E36
// FUNCTION: STBC 0x0053ab40 _$E33
// FUNCTION: STBC 0x0053ab50 _$E35
// FUNCTION: STBC 0x0053ab60 _$E34
// FUNCTION: STBC 0x0053ab70 _$E42
// FUNCTION: STBC 0x0053ab80 _$E39
// FUNCTION: STBC 0x0053ab90 _$E41
// FUNCTION: STBC 0x0053aba0 _$E40

/*
================
STTiledIcon::Cast

The object as a tiled icon; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0053a6d0
STTiledIcon *STTiledIcon::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_TILED_ICON ) ) {
		return (STTiledIcon *)object;
	}
	return NULL;
}

/*
================
STTiledIcon::STTiledIcon

Stretches on both axes until told to tile.
================
*/
// FUNCTION: STBC 0x0053a700 ??0STTiledIcon@@QAE@PADHPAVNiColorA@@@Z
STTiledIcon::STTiledIcon( char *groupName, int iconNum, NiColorA *color ) : TGIcon( groupName, iconNum, color ) {
	tileNumX = 1.0f;
	tileNumY = 1.0f;
}

/*
================
STTiledIcon::~STTiledIcon
================
*/
// FUNCTION: STBC 0x0053a800
STTiledIcon::~STTiledIcon( void ) {
}

/*
================
STTiledIcon::IsTiling
================
*/
// FUNCTION: STBC 0x0053a810
bool STTiledIcon::IsTiling( int axis ) {
	if ( axis == DIRECTION_X ) {
		return GetFlags() & TILE_X ? true : false;
	}
	return GetFlags() & TILE_Y ? true : false;
}

/*
================
STTiledIcon::IsTileSize
================
*/
// FUNCTION: STBC 0x0053a830
bool STTiledIcon::IsTileSize( int axis ) {
	if ( axis == DIRECTION_X ) {
		return GetFlags() & TILE_SIZE_X ? true : false;
	}
	return GetFlags() & TILE_SIZE_Y ? true : false;
}

/*
================
STTiledIcon::SetTiling
================
*/
// FUNCTION: STBC 0x0053a850
void STTiledIcon::SetTiling( int axis, bool tiling ) {
	if ( axis == DIRECTION_X ) {
		if ( tiling == true ) {
			flags |= TILE_X;
		} else {
			flags &= ~TILE_X;
		}
	} else {
		if ( tiling == true ) {
			flags |= TILE_Y;
		} else {
			flags &= ~TILE_Y;
		}
	}
}

/*
================
STTiledIcon::SetTileSize
================
*/
// FUNCTION: STBC 0x0053a8a0
void STTiledIcon::SetTileSize( int axis, bool tileSize ) {
	if ( axis == DIRECTION_X ) {
		if ( tileSize == true ) {
			flags |= TILE_SIZE_X;
		} else {
			flags &= ~TILE_SIZE_X;
		}
	} else {
		if ( tileSize == true ) {
			flags |= TILE_SIZE_Y;
		} else {
			flags &= ~TILE_SIZE_Y;
		}
	}
}

/*
================
STTiledIcon::SetTileNum
================
*/
// FUNCTION: STBC 0x0053a8f0
void STTiledIcon::SetTileNum( int axis, float tileNum ) {
	if ( axis == DIRECTION_X ) {
		tileNumX = tileNum;
	} else {
		tileNumY = tileNum;
	}
}

/*
================
STTiledIcon::GetTileNum
================
*/
// FUNCTION: STBC 0x0053a910
float STTiledIcon::GetTileNum( int axis ) {
	if ( axis == DIRECTION_X ) {
		return tileNumX;
	}
	return tileNumY;
}

/*
================
STTiledIcon::Layout

Lays the icon out as any icon, then widens the poly's texture
coordinates on each tiling axis: by the icon's size over the art's with
tile size, to the tile number without.
================
*/
// FUNCTION: STBC 0x0053a930
void STTiledIcon::Layout( void ) {
	// MATCH-PENDING: R17, exact only through the invented TGIconPoly::GetBatch (TGIconPoly.h): only the registers show the accessor
	TGIcon::Layout();
	TGIconPoly *poly = GetIconPoly();
	if ( poly != NULL ) {
		NiPoint2 *coords = poly->GetTextureCoords();
		TGRect rect;
		TGIconGroup *iconGroup = g_kIconManager.GetIconGroup( GetIconGroupName() );
		GetBounds( &rect );
		if ( IsTiling( DIRECTION_X ) == true ) {
			if ( IsTileSize( DIRECTION_X ) == true ) {
				float iconWidth = iconGroup->GetIconScreenWidth( GetIconNum() );
				float repeatU = ( rect.GetRight() - rect.left ) / iconWidth;
				float sizeU = coords[2].x - coords[0].x;
				// The repeat less the span, times the span: what the right edge moves by.
				float extraU = ( repeatU - sizeU ) * sizeU;
				coords[2].x += extraU;
				coords[3].x += extraU;
			} else {
				coords[2].x = tileNumX;
				coords[3].x = tileNumX;
			}
		}
		if ( IsTiling( DIRECTION_Y ) == true ) {
			if ( IsTileSize( DIRECTION_Y ) == true ) {
				float iconHeight = iconGroup->GetIconScreenHeight( GetIconNum() );
				float repeatV = ( rect.GetBottom() - rect.top ) / iconHeight;
				float sizeV = coords[2].y - coords[0].y;
				float extraV = ( repeatV - sizeV ) * sizeV;
				coords[1].y += extraV;
				coords[2].y += extraV;
			} else {
				coords[1].y = tileNumY;
				coords[2].y = tileNumY;
			}
		}
		poly->TexturesChanged();
	}
}

/*
================
STTiledIcon::Serialize
================
*/
// FUNCTION: STBC 0x0053aab0
bool STTiledIcon::Serialize( TGStream *stream ) {
	if ( !TGIcon::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( tileNumX );
	stream->WriteFloat( tileNumY );
	return true;
}

/*
================
STTiledIcon::UnSerialize
================
*/
// FUNCTION: STBC 0x0053aaf0
bool STTiledIcon::UnSerialize( TGStream *stream ) {
	if ( !TGIcon::UnSerialize( stream ) ) {
		return false;
	}
	tileNumX = stream->ReadFloat();
	tileNumY = stream->ReadFloat();
	return true;
}
