/*
===============================================================================

	TGFrame.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "NiMain.h"
#include "TGFrame.h"
#include "TGEventHandlerTable.h"
#include "TGIconPoly.h"
#include "TGIconManager.h"
#include "TGIconGroup.h"
#include "TGPane.h"
#include "TGUIBatch.h"
#include "TGStream.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00740ca0 _$E36
// FUNCTION: STBC 0x00740cb0 _$E33
// FUNCTION: STBC 0x00740cc0 _$E35
// FUNCTION: STBC 0x00740cd0 _$E34
// FUNCTION: STBC 0x00740ce0 _$E42
// FUNCTION: STBC 0x00740cf0 _$E39
// FUNCTION: STBC 0x00740d00 _$E41
// FUNCTION: STBC 0x00740d10 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00740d20 _$E75
// FUNCTION: STBC 0x00740d30 _$E74
// FUNCTION: STBC 0x00740d40 _$E79
// FUNCTION: STBC 0x00740d50 _$E78
// FUNCTION: STBC 0x00740d60 _$E99
// FUNCTION: STBC 0x00740d70 _$E98
// FUNCTION: STBC 0x00740d80 _$E103
// FUNCTION: STBC 0x00740d90 _$E102
// FUNCTION: STBC 0x00740da0 _$E107
// FUNCTION: STBC 0x00740db0 _$E106
// FUNCTION: STBC 0x00740dc0 _$E111
// FUNCTION: STBC 0x00740dd0 _$E110
// FUNCTION: STBC 0x00740de0 _$E117
// FUNCTION: STBC 0x00740df0 _$E116
// FUNCTION: STBC 0x00740e00 _$E128
// FUNCTION: STBC 0x00740e10 _$E127
// FUNCTION: STBC 0x00740e20 _$E142
// FUNCTION: STBC 0x00740e30 _$E141
// FUNCTION: STBC 0x00740e40 _$E147
// FUNCTION: STBC 0x00740e50 _$E146
// FUNCTION: STBC 0x00740e60 _$E156
// FUNCTION: STBC 0x00740e70 _$E155
// FUNCTION: STBC 0x00740e80 _$E160
// FUNCTION: STBC 0x00740e90 _$E159
// FUNCTION: STBC 0x00740ea0 _$E167
// FUNCTION: STBC 0x00740eb0 _$E166
// FUNCTION: STBC 0x00740ec0 _$E174
// FUNCTION: STBC 0x00740ed0 _$E173
// FUNCTION: STBC 0x00740ee0 _$E184
// FUNCTION: STBC 0x00740ef0 _$E183
// FUNCTION: STBC 0x00740f00 _$E188
// FUNCTION: STBC 0x00740f10 _$E187
// FUNCTION: STBC 0x00740f20 _$E193
// FUNCTION: STBC 0x00740f30 _$E192
// FUNCTION: STBC 0x00740f40 _$E198
// FUNCTION: STBC 0x00740f50 _$E197
// FUNCTION: STBC 0x00740f60 _$E207
// FUNCTION: STBC 0x00740f70 _$E206
// FUNCTION: STBC 0x00740f80 _$E211
// FUNCTION: STBC 0x00740f90 _$E210
// FUNCTION: STBC 0x00740fa0 _$E218
// FUNCTION: STBC 0x00740fb0 _$E217
// FUNCTION: STBC 0x00740fc0 _$E222
// FUNCTION: STBC 0x00740fd0 _$E221
// FUNCTION: STBC 0x00740fe0 _$E228
// FUNCTION: STBC 0x00740ff0 _$E227
// FUNCTION: STBC 0x00741000 _$E232
// FUNCTION: STBC 0x00741010 _$E231
// FUNCTION: STBC 0x00741020 _$E236
// FUNCTION: STBC 0x00741030 _$E235
// FUNCTION: STBC 0x00741040 _$E240
// FUNCTION: STBC 0x00741050 _$E239
// FUNCTION: STBC 0x00741060 _$E244
// FUNCTION: STBC 0x00741070 _$E243
// FUNCTION: STBC 0x00741080 _$E248
// FUNCTION: STBC 0x00741090 _$E247
// FUNCTION: STBC 0x007410a0 _$E252
// FUNCTION: STBC 0x007410b0 _$E251
// FUNCTION: STBC 0x007410c0 _$E256
// FUNCTION: STBC 0x007410d0 _$E255
// FUNCTION: STBC 0x007410e0 _$E260
// FUNCTION: STBC 0x007410f0 _$E259
// FUNCTION: STBC 0x00741100 _$E264
// FUNCTION: STBC 0x00741110 _$E263
// FUNCTION: STBC 0x00741120 _$E269
// FUNCTION: STBC 0x00741130 _$E268
// FUNCTION: STBC 0x00741140 _$E274
// FUNCTION: STBC 0x00741150 _$E273
// FUNCTION: STBC 0x00741160 _$E278
// FUNCTION: STBC 0x00741170 _$E277
// FUNCTION: STBC 0x00741180 _$E283
// FUNCTION: STBC 0x00741190 _$E282
// FUNCTION: STBC 0x007411a0 _$E287
// FUNCTION: STBC 0x007411b0 _$E286
// FUNCTION: STBC 0x007411c0 _$E291
// FUNCTION: STBC 0x007411d0 _$E290
// FUNCTION: STBC 0x007411e0 _$E295
// FUNCTION: STBC 0x007411f0 _$E294
// FUNCTION: STBC 0x00741200 _$E299
// FUNCTION: STBC 0x00741210 _$E298
// FUNCTION: STBC 0x00741220 _$E304
// FUNCTION: STBC 0x00741230 _$E303
// FUNCTION: STBC 0x00741240 _$E308
// FUNCTION: STBC 0x00741250 _$E307
// FUNCTION: STBC 0x00741260 _$E312
// FUNCTION: STBC 0x00741270 _$E311
// FUNCTION: STBC 0x00741280 _$E316
// FUNCTION: STBC 0x00741290 _$E315
// FUNCTION: STBC 0x007412a0 _$E322
// FUNCTION: STBC 0x007412b0 _$E321
// FUNCTION: STBC 0x007412c0 _$E327
// FUNCTION: STBC 0x007412d0 _$E326
// FUNCTION: STBC 0x007412e0 _$E332
// FUNCTION: STBC 0x007412f0 _$E331
// FUNCTION: STBC 0x00741300 _$E336
// FUNCTION: STBC 0x00741310 _$E335
// FUNCTION: STBC 0x00741320 _$E341
// FUNCTION: STBC 0x00741330 _$E340
// FUNCTION: STBC 0x00741340 _$E345
// FUNCTION: STBC 0x00741350 _$E344
// FUNCTION: STBC 0x00741360 _$E349
// FUNCTION: STBC 0x00741370 _$E348
// FUNCTION: STBC 0x00741380 _$E354
// FUNCTION: STBC 0x00741390 _$E353
// FUNCTION: STBC 0x007413a0 _$E358
// FUNCTION: STBC 0x007413b0 _$E357
// FUNCTION: STBC 0x007413c0 _$E363
// FUNCTION: STBC 0x007413d0 _$E362
// FUNCTION: STBC 0x007413e0 _$E367
// FUNCTION: STBC 0x007413f0 _$E366
// FUNCTION: STBC 0x00741400 _$E371
// FUNCTION: STBC 0x00741410 _$E370
// FUNCTION: STBC 0x00741420 _$E376
// FUNCTION: STBC 0x00741430 _$E375
// FUNCTION: STBC 0x00741440 _$E381
// FUNCTION: STBC 0x00741450 _$E380
// FUNCTION: STBC 0x00741460 _$E385
// FUNCTION: STBC 0x00741470 _$E384
// FUNCTION: STBC 0x00741480 _$E389
// FUNCTION: STBC 0x00741490 _$E388
// FUNCTION: STBC 0x007414a0 _$E394
// FUNCTION: STBC 0x007414b0 _$E393
// FUNCTION: STBC 0x007414c0 _$E398
// FUNCTION: STBC 0x007414d0 _$E397
// FUNCTION: STBC 0x007414e0 _$E402
// FUNCTION: STBC 0x007414f0 _$E401
// FUNCTION: STBC 0x00741500 _$E406
// FUNCTION: STBC 0x00741510 _$E405
// FUNCTION: STBC 0x00741520 _$E410
// FUNCTION: STBC 0x00741530 _$E409
// FUNCTION: STBC 0x00741540 _$E419
// FUNCTION: STBC 0x00741550 _$E418
// FUNCTION: STBC 0x00741560 _$E424
// FUNCTION: STBC 0x00741570 _$E423
// FUNCTION: STBC 0x00741580 _$E428
// FUNCTION: STBC 0x00741590 _$E427
// FUNCTION: STBC 0x007415a0 _$E433
// FUNCTION: STBC 0x007415b0 _$E432
// FUNCTION: STBC 0x007415c0 _$E438
// FUNCTION: STBC 0x007415d0 _$E437

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x007415e0 _$E457
// FUNCTION: STBC 0x007415f0 _$E453
// FUNCTION: STBC 0x00741600 _$E456
// FUNCTION: STBC 0x00741610 _$E454

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00742f20 _$E468
// FUNCTION: STBC 0x00742f40 _$E467
// DATA: STBC 0x0099e4c0
TGEventHandlerTable TGFrame::classHandlers;

/*
================
TGFrame::Cast

The object as a frame; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00741630
TGFrame *TGFrame::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( TGFRAME_TYPE ) ) {
		return (TGFrame *)object;
	}
	return NULL;
}

/*
================
TGFrame::TGFrame

A frame without a group name keeps none of the other arguments.
================
*/
// FUNCTION: STBC 0x00741660 ??0TGFrame@@QAE@PADHPAVTGRect@@MH@Z
TGFrame::TGFrame( char *iconGroupName, int firstIconNum, TGRect *bounds, float scale, int stretchType ) : TGUIObject( 0 ) {
	if ( iconGroupName == NULL ) {
		this->iconGroupName = NULL;
		return;
	}
	this->iconGroupName = new char[strlen( iconGroupName ) + 1];
	strcpy( this->iconGroupName, iconGroupName );
	this->firstIconNum = firstIconNum;
	SetBounds( bounds, false );
	this->scale = scale;
	this->stretchType = stretchType;
	color = NiColorA( 1.0f, 1.0f, 1.0f, 1.0f );
	flags &= ~TGUIO_BATCH_CHILD_POLYS;
	edgeStretch = 0;
}

/*
================
TGFrame::~TGFrame
================
*/
// FUNCTION: STBC 0x00741790
TGFrame::~TGFrame( void ) {
	if ( iconGroupName != NULL ) {
		delete[] iconGroupName;
		iconGroupName = NULL;
	}
	ReleasePolys();
}

/*
================
TGFrame::ReleasePolys

Takes the polys out of their batches and empties the array.
================
*/
// FUNCTION: STBC 0x00741820
void TGFrame::ReleasePolys( void ) {
	int numPolys = polys.GetSize();
	if ( numPolys > 0 ) {
		for ( int i = numPolys - 1; i >= 0; i-- ) {
			TGIconPoly *poly = polys.GetAt( i );
			if ( poly != NULL ) {
				poly->batch->RemoveIconPoly( poly );
			}
			polys.RemoveAt( i );
		}
	}
}

/*
================
TGFrame::MovePolys
================
*/
// FUNCTION: STBC 0x00741880
void TGFrame::MovePolys( NiPoint2 *offset ) {
	int numPolys = polys.GetSize();
	if ( numPolys > 0 ) {
		for ( int i = numPolys - 1; i >= 0; i-- ) {
			TGIconPoly *poly = polys.GetAt( i );
			if ( poly != NULL ) {
				poly->Move( offset );
			}
		}
	}
}

/*
================
TGFrame::ClipPolys
================
*/
// FUNCTION: STBC 0x007418b0
void TGFrame::ClipPolys( TGRect *clipRect ) {
	int numPolys = polys.GetSize();
	if ( numPolys > 0 ) {
		for ( int i = numPolys - 1; i >= 0; i-- ) {
			TGIconPoly *poly = polys.GetAt( i );
			if ( poly != NULL ) {
				poly->SetClipRect( clipRect );
			}
		}
	}
}

/*
================
TGFrame::Layout
================
*/
// FUNCTION: STBC 0x007418e0
void TGFrame::Layout( void ) {
	TGUIObject::Layout();
	if ( iconGroupName == NULL ) {
		return;
	}
	ReleasePolys();
	switch ( stretchType ) {
		case FRAME_STRETCH_TO_FIT:
			StretchFrame();
			break;
		case FRAME_WRAP_TEXTURES_TO_FIT:
			WrapFrame();
			break;
		case FRAME_TILE_POLYS_TO_FIT:
			TileFrame();
			break;
	}
}

/*
================
TGFrame::WrapFrame

Lays the frame out from nine icons: the four corners at their own size, the
edges between them wrapping their textures to fit, and the middle the same
way. The middle's rectangle is kept in innerRect.
================
*/
// FUNCTION: STBC 0x00741930
void TGFrame::WrapFrame( void ) {
	// MATCH-PENDING: R17, the parentheses of the bounds accessors GetRight() and GetBottom() (TGRect.h, TGUIObject.h; invented) decide it: retail has no copy of their value, only the schedule shows them (measured: 99.7 without)
	TGIconGroup *iconGroup = g_kIconManager.GetIconGroup( iconGroupName );

	float width = iconGroup->GetIconScreenWidth( firstIconNum ) * scale;
	float height = iconGroup->GetIconScreenHeight( firstIconNum ) * scale;
	TGRect topLeft( bounds.GetLeft(), bounds.GetTop(), width, height );
	AddPoly( FRAME_ICON_TOP_LEFT, &topLeft, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_TOP_RIGHT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_TOP_RIGHT ) * scale;
	TGRect topRight( bounds.GetRight() - width, bounds.GetTop(), width, height );
	AddPoly( FRAME_ICON_TOP_RIGHT, &topRight, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM_RIGHT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM_RIGHT ) * scale;
	TGRect bottomRight( bounds.GetRight() - width, bounds.GetBottom() - height, width, height );
	AddPoly( FRAME_ICON_BOTTOM_RIGHT, &bottomRight, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM_LEFT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM_LEFT ) * scale;
	TGRect bottomLeft( bounds.GetLeft(), bounds.GetBottom() - height, width, height );
	AddPoly( FRAME_ICON_BOTTOM_LEFT, &bottomLeft, true );

	height = ( edgeStretch & 1 ) ? iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_TOP ) * scale : topLeft.GetHeight();
	TGRect top( topLeft.GetRight(), bounds.GetTop(), topRight.GetLeft() - topLeft.GetRight(), height );
	AddPoly( FRAME_ICON_TOP, &top, false );

	height = ( edgeStretch & 1 ) ? iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM ) * scale : bottomLeft.GetHeight();
	TGRect bottom( bottomLeft.GetRight(), bounds.GetBottom() - height, bottomRight.GetLeft() - bottomLeft.GetRight(), height );
	AddPoly( FRAME_ICON_BOTTOM, &bottom, false );

	width = ( edgeStretch & 2 ) ? iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_LEFT ) * scale : topLeft.GetWidth();
	TGRect leftEdge( bounds.left, topLeft.GetBottom(), width, bottomLeft.GetTop() - topLeft.GetBottom() );
	AddPoly( FRAME_ICON_LEFT, &leftEdge, false );

	width = ( edgeStretch & 2 ) ? iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_RIGHT ) * scale : topRight.GetWidth();
	TGRect right( bounds.GetRight() - width, topRight.GetBottom(), width, bottomRight.GetTop() - topRight.GetBottom() );
	AddPoly( FRAME_ICON_RIGHT, &right, false );

	TGRect center( leftEdge.GetRight(), top.GetBottom(), right.GetLeft() - leftEdge.GetRight(), bottom.GetTop() - top.GetBottom() );
	AddPoly( FRAME_ICON_CENTER, &center, false );
	innerRect = center;
}

/*
================
TGFrame::TileFrame

Lays the frame out as WrapFrame does, with the edges and the middle made of
as many whole icons as fit, the last one of each row clipped to the
rectangle. The middle's rectangle after tiling is kept in innerRect.
================
*/
// FUNCTION: STBC 0x00741e10
void TGFrame::TileFrame( void ) {
	// MATCH-PENDING: R17, the parentheses of the bounds accessors GetRight() and GetBottom() (TGRect.h, TGUIObject.h; invented) decide it: retail has no copy of their value, only the schedule shows them (measured: 99.5 without)
	TGIconGroup *iconGroup = g_kIconManager.GetIconGroup( iconGroupName );
	NiPoint2 offset;
	GetScreenOffset( &offset );

	float width = iconGroup->GetIconScreenWidth( firstIconNum ) * scale;
	float height = iconGroup->GetIconScreenHeight( firstIconNum ) * scale;
	TGRect topLeft( bounds.GetLeft(), bounds.GetTop(), width, height );
	AddPoly( FRAME_ICON_TOP_LEFT, &topLeft, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_TOP_RIGHT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_TOP_RIGHT ) * scale;
	TGRect topRight( bounds.GetRight() - width, bounds.GetTop(), width, height );
	AddPoly( FRAME_ICON_TOP_RIGHT, &topRight, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM_RIGHT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM_RIGHT ) * scale;
	TGRect bottomRight( bounds.GetRight() - width, bounds.GetBottom() - height, width, height );
	AddPoly( FRAME_ICON_BOTTOM_RIGHT, &bottomRight, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM_LEFT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM_LEFT ) * scale;
	TGRect bottomLeft( bounds.GetLeft(), bounds.GetBottom() - height, width, height );
	AddPoly( FRAME_ICON_BOTTOM_LEFT, &bottomLeft, true );

	// BUG: poly is not set when an edge has no room for a whole icon, and the
	// clip below then runs on whatever it held.
	TGIconPoly *poly;

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_TOP ) * scale;
	height = ( edgeStretch != 1 ) ? topLeft.GetHeight() : iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_TOP ) * scale;
	TGRect top( topLeft.GetRight(), bounds.GetTop(), width, height );
	while ( top.left < topRight.left ) {
		poly = AddPoly( FRAME_ICON_TOP, &top, true );
		top.left += width;
	}
	if ( poly != NULL ) {
		top.left -= width;
		top.width = topRight.left - top.left;
		top.left += offset.x;
		top.top += offset.y;
		poly->SetClipRect( &top );
	}

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM ) * scale;
	height = ( edgeStretch & 1 ) ? iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM ) * scale : bottomLeft.GetHeight();
	TGRect bottom( bottomLeft.GetRight(), bounds.GetBottom() - height, width, height );
	while ( bottom.left < bottomRight.left ) {
		poly = AddPoly( FRAME_ICON_BOTTOM, &bottom, true );
		bottom.left += width;
	}
	if ( poly != NULL ) {
		bottom.width = bottomRight.left - ( bottom.left - width );
		bottom.left = ( bottom.left - width ) + offset.x;
		bottom.top = bottom.top + offset.y;
		poly->SetClipRect( &bottom );
	}

	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_LEFT ) * scale;
	width = ( edgeStretch & 2 ) ? iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_LEFT ) * scale : topLeft.GetWidth();
	TGRect leftEdge( bounds.left, topLeft.GetBottom(), width, height );
	while ( leftEdge.GetTop() < bottomLeft.GetTop() ) {
		poly = AddPoly( FRAME_ICON_LEFT, &leftEdge, true );
		leftEdge.top += height;
	}
	if ( poly != NULL ) {
		leftEdge.height = bottomLeft.top - ( leftEdge.top - height );
		leftEdge.left = leftEdge.left + offset.x;
		leftEdge.top = ( leftEdge.top - height ) + offset.y;
		poly->SetClipRect( &leftEdge );
	}

	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_RIGHT ) * scale;
	width = ( edgeStretch & 2 ) ? iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_RIGHT ) * scale : topRight.GetWidth();
	TGRect rightEdge( bounds.GetRight() - width, topRight.GetBottom(), width, height );
	while ( rightEdge.GetTop() < bottomRight.GetTop() ) {
		poly = AddPoly( FRAME_ICON_RIGHT, &rightEdge, true );
		rightEdge.top += height;
	}
	if ( poly != NULL ) {
		rightEdge.height = bottomRight.top - ( rightEdge.top - height );
		rightEdge.left = rightEdge.left + offset.x;
		rightEdge.top = ( rightEdge.top - height ) + offset.y;
		poly->SetClipRect( &rightEdge );
	}

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_CENTER ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_CENTER ) * scale;
	TGRect center( leftEdge.GetRight(), top.GetBottom(), width, height );
	while ( center.GetTop() < bottom.GetTop() ) {
		while ( center.left < rightEdge.left ) {
			poly = AddPoly( FRAME_ICON_CENTER, &center, true );
			if ( center.GetBottom() > bottom.GetTop() ) {
				center.height = bottom.top - center.top;
				center.left = center.left + offset.x;
				center.top = center.top + offset.y;
				poly->SetClipRect( &center );
				center.left = center.left - offset.x;
				center.top = center.top - offset.y;
				center.height = height;
			}
			center.left += width;
		}
		if ( poly != NULL ) {
			center.width = rightEdge.left - ( center.left - width );
			center.left = ( center.left - width ) + offset.x;
			center.top = center.top + offset.y;
			poly->SetClipRect( &center );
			center.top = center.top - offset.y;
		}
		center.top += height;
		center.left = leftEdge.GetRight();
	}
	innerRect = center;
}

/*
================
TGFrame::StretchFrame

Lays the frame out as WrapFrame does, with the edges and the middle
stretching their icons' textures over their rectangles.
================
*/
// FUNCTION: STBC 0x00742600
void TGFrame::StretchFrame( void ) {
	// MATCH-PENDING: R17, the parentheses of the bounds accessors GetRight() and GetBottom() (TGRect.h, TGUIObject.h; invented) decide it: retail has no copy of their value, only the schedule shows them (measured: 99.5 without)
	TGIconGroup *iconGroup = g_kIconManager.GetIconGroup( iconGroupName );

	float width = iconGroup->GetIconScreenWidth( firstIconNum ) * scale;
	float height = iconGroup->GetIconScreenHeight( firstIconNum ) * scale;
	TGRect topLeft( bounds.left, bounds.GetTop(), width, height );
	AddPoly( FRAME_ICON_TOP_LEFT, &topLeft, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_TOP_RIGHT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_TOP_RIGHT ) * scale;
	TGRect topRight( bounds.GetRight() - width, bounds.GetTop(), width, height );
	AddPoly( FRAME_ICON_TOP_RIGHT, &topRight, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM_RIGHT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM_RIGHT ) * scale;
	TGRect bottomRight( bounds.GetRight() - width, bounds.GetBottom() - height, width, height );
	AddPoly( FRAME_ICON_BOTTOM_RIGHT, &bottomRight, true );

	width = iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_BOTTOM_LEFT ) * scale;
	height = iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM_LEFT ) * scale;
	TGRect bottomLeft( bounds.left, bounds.GetBottom() - height, width, height );
	AddPoly( FRAME_ICON_BOTTOM_LEFT, &bottomLeft, true );

	height = ( edgeStretch & 1 ) ? iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_TOP ) * scale : topLeft.GetHeight();
	TGRect top( topLeft.GetRight(), bounds.top, topRight.GetLeft() - topLeft.GetRight(), height );
	AddPoly( FRAME_ICON_TOP, &top, true );

	height = ( edgeStretch & 1 ) ? iconGroup->GetIconScreenHeight( firstIconNum + FRAME_ICON_BOTTOM ) * scale : bottomLeft.GetHeight();
	TGRect bottom( bottomLeft.GetRight(), bounds.GetBottom() - height, bottomRight.GetLeft() - bottomLeft.GetRight(), height );
	AddPoly( FRAME_ICON_BOTTOM, &bottom, true );

	width = ( edgeStretch & 2 ) ? iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_LEFT ) * scale : topLeft.GetWidth();
	TGRect leftEdge( bounds.GetLeft(), topLeft.GetBottom(), width, bottomLeft.GetTop() - topLeft.GetBottom() );
	AddPoly( FRAME_ICON_LEFT, &leftEdge, true );

	width = ( edgeStretch & 2 ) ? iconGroup->GetIconScreenWidth( firstIconNum + FRAME_ICON_RIGHT ) * scale : topRight.GetWidth();
	TGRect right( bounds.GetRight() - width, topRight.GetBottom(), width, bottomRight.GetTop() - topRight.GetBottom() );
	AddPoly( FRAME_ICON_RIGHT, &right, true );

	TGRect center( leftEdge.GetRight(), top.GetBottom(), right.GetLeft() - leftEdge.GetRight(), bottom.GetTop() - top.GetBottom() );
	AddPoly( FRAME_ICON_CENTER, &center, true );
	innerRect = center;
}

/*
================
TGFrame::AddPoly

Makes the icon poly of the frame's icon (firstIconNum + iconOffset) for the
rectangle, within the frame's clip rectangle, and keeps it in the poly
array. Unless noWrap, the poly's texture coordinates are widened so the
texture repeats over the rectangle instead of stretching. NULL when the
rectangle is outside the clip rectangle (the name is invented).
================
*/
// FUNCTION: STBC 0x00742ad0
TGIconPoly *TGFrame::AddPoly( int iconOffset, TGRect *rect, bool noWrap ) {
	// MATCH-PENDING: R17, exact only through the invented TGIconPoly::GetBatch (TGIconPoly.h): only the registers show the accessor
	TGRect clipRect;
	GetClipRect( &clipRect );
	int within = clipRect.GetContainment( rect );
	if ( within != NOT_WITHIN_RECT ) {
		TGIconPoly *poly = g_kIconManager.CreateIconPoly( GetBatches(), iconGroupName, firstIconNum + iconOffset, rect, &color, 0 );
		if ( poly != NULL ) {
			polys.Add( poly );

			if ( !noWrap ) {
				TGIconGroup *iconGroup = g_kIconManager.GetIconGroup( iconGroupName );
				float iconWidth = iconGroup->GetIconScreenWidth( firstIconNum + iconOffset ) * scale;
				float iconHeight = iconGroup->GetIconScreenHeight( firstIconNum + iconOffset ) * scale;
				float xRatio = ( rect->GetRight() - rect->left ) / iconWidth;
				float yRatio = ( rect->GetBottom() - rect->top ) / iconHeight;
				NiPoint2 *textures = poly->GetTextureCoords();
				if ( xRatio != 1.0f ) {
					float width = textures[2].x - textures[0].x;
					float extra = ( xRatio - width ) * width;
					textures[2].x += extra;
					textures[3].x += extra;
				}
				if ( yRatio != 1.0f ) {
					float height = textures[2].y - textures[0].y;
					float extra = ( yRatio - height ) * height;
					textures[1].y += extra;
					textures[2].y += extra;
				}
				poly->TexturesChanged();
			}
			if ( within == PARTIALLY_WITHIN_RECT ) {
				poly->SetClipRect( &clipRect );
			}
			if ( parent != NULL ) {
				NiPoint2 offset;
				parent->GetScreenOffset( &offset );
				poly->Move( &offset );
			}
			return poly;
		}
	}
	return NULL;
}

/*
================
TGFrame::SetFirstIconNum
================
*/
// FUNCTION: STBC 0x00742ce0
void TGFrame::SetFirstIconNum( int firstIconNum, bool layout ) {
	this->firstIconNum = firstIconNum;
	if ( layout == true ) {
		Layout();
	}
}

/*
================
TGFrame::SetStretchType
================
*/
// FUNCTION: STBC 0x00742d00
void TGFrame::SetStretchType( int stretchType, bool layout ) {
	this->stretchType = stretchType;
	if ( layout == true ) {
		Layout();
	}
}

/*
================
TGFrame::SetScale
================
*/
// FUNCTION: STBC 0x00742d20
void TGFrame::SetScale( float scale, bool layout ) {
	this->scale = scale;
	if ( layout == true ) {
		Layout();
	}
}

/*
================
TGFrame::SetIconGroupName
================
*/
// FUNCTION: STBC 0x00742d40
void TGFrame::SetIconGroupName( char *iconGroupName, bool layout ) {
	if ( this->iconGroupName != NULL ) {
		delete[] this->iconGroupName;
		this->iconGroupName = NULL;
	}
	if ( iconGroupName != NULL ) {
		this->iconGroupName = new char[strlen( iconGroupName ) + 1];
		strcpy( this->iconGroupName, iconGroupName );
	}
	if ( layout == true ) {
		Layout();
	}
}

/*
================
TGFrame::SetEdgeStretch
================
*/
// FUNCTION: STBC 0x00742dc0
void TGFrame::SetEdgeStretch( int edgeStretch, bool layout ) {
	this->edgeStretch = edgeStretch;
	if ( layout == true ) {
		Layout();
	}
}

/*
================
TGFrame::Serialize
================
*/
// FUNCTION: STBC 0x00742de0
bool TGFrame::Serialize( TGStream *stream ) {
	if ( !TGUIObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( iconGroupName );
	stream->WriteLong( firstIconNum );
	stream->WriteFloat( scale );
	stream->WriteLong( stretchType );
	innerRect.Serialize( stream );
	stream->WriteFloat( color.r );
	stream->WriteFloat( color.g );
	stream->WriteFloat( color.b );
	stream->WriteFloat( color.a );
	stream->WriteLong( edgeStretch );
	return true;
}

/*
================
TGFrame::UnSerialize

The polys are made again by the next layout.
================
*/
// FUNCTION: STBC 0x00742e70
bool TGFrame::UnSerialize( TGStream *stream ) {
	if ( !TGUIObject::UnSerialize( stream ) ) {
		return false;
	}
	polys.RemoveAll();
	iconGroupName = stream->ReadAllocatedString( -1 );
	firstIconNum = stream->ReadLong();
	scale = stream->ReadFloat();
	stretchType = stream->ReadLong();
	innerRect.UnSerialize( stream );
	color.r = stream->ReadFloat();
	color.g = stream->ReadFloat();
	color.b = stream->ReadFloat();
	color.a = stream->ReadFloat();
	edgeStretch = stream->ReadLong();
	return true;
}
