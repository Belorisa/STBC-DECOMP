/*
===============================================================================

	TGRect.cpp

===============================================================================
*/

#include <iostream>
#include "TGRect.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00739470 _$E36
// FUNCTION: STBC 0x00739480 _$E33
// FUNCTION: STBC 0x00739490 _$E35
// FUNCTION: STBC 0x007394a0 _$E34
// FUNCTION: STBC 0x007394b0 _$E42
// FUNCTION: STBC 0x007394c0 _$E39
// FUNCTION: STBC 0x007394d0 _$E41
// FUNCTION: STBC 0x007394e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007394f0 _$E78
// FUNCTION: STBC 0x00739500 _$E77
// FUNCTION: STBC 0x00739510 _$E82
// FUNCTION: STBC 0x00739520 _$E81
// FUNCTION: STBC 0x00739530 _$E102
// FUNCTION: STBC 0x00739540 _$E101
// FUNCTION: STBC 0x00739550 _$E106
// FUNCTION: STBC 0x00739560 _$E105
// FUNCTION: STBC 0x00739570 _$E110
// FUNCTION: STBC 0x00739580 _$E109
// FUNCTION: STBC 0x00739590 _$E114
// FUNCTION: STBC 0x007395a0 _$E113
// FUNCTION: STBC 0x007395b0 _$E120
// FUNCTION: STBC 0x007395c0 _$E119
// FUNCTION: STBC 0x007395d0 _$E131
// FUNCTION: STBC 0x007395e0 _$E130
// FUNCTION: STBC 0x007395f0 _$E145
// FUNCTION: STBC 0x00739600 _$E144
// FUNCTION: STBC 0x00739610 _$E150
// FUNCTION: STBC 0x00739620 _$E149
// FUNCTION: STBC 0x00739630 _$E159
// FUNCTION: STBC 0x00739640 _$E158
// FUNCTION: STBC 0x00739650 _$E163
// FUNCTION: STBC 0x00739660 _$E162
// FUNCTION: STBC 0x00739670 _$E167
// FUNCTION: STBC 0x00739680 _$E166
// FUNCTION: STBC 0x00739690 _$E174
// FUNCTION: STBC 0x007396a0 _$E173
// FUNCTION: STBC 0x007396b0 _$E184
// FUNCTION: STBC 0x007396c0 _$E183
// FUNCTION: STBC 0x007396d0 _$E188
// FUNCTION: STBC 0x007396e0 _$E187
// FUNCTION: STBC 0x007396f0 _$E193
// FUNCTION: STBC 0x00739700 _$E192
// FUNCTION: STBC 0x00739710 _$E198
// FUNCTION: STBC 0x00739720 _$E197
// FUNCTION: STBC 0x00739730 _$E207
// FUNCTION: STBC 0x00739740 _$E206
// FUNCTION: STBC 0x00739750 _$E211
// FUNCTION: STBC 0x00739760 _$E210
// FUNCTION: STBC 0x00739770 _$E218
// FUNCTION: STBC 0x00739780 _$E217
// FUNCTION: STBC 0x00739790 _$E222
// FUNCTION: STBC 0x007397a0 _$E221
// FUNCTION: STBC 0x007397b0 _$E228
// FUNCTION: STBC 0x007397c0 _$E227
// FUNCTION: STBC 0x007397d0 _$E232
// FUNCTION: STBC 0x007397e0 _$E231
// FUNCTION: STBC 0x007397f0 _$E236
// FUNCTION: STBC 0x00739800 _$E235
// FUNCTION: STBC 0x00739810 _$E240
// FUNCTION: STBC 0x00739820 _$E239
// FUNCTION: STBC 0x00739830 _$E244
// FUNCTION: STBC 0x00739840 _$E243
// FUNCTION: STBC 0x00739850 _$E248
// FUNCTION: STBC 0x00739860 _$E247
// FUNCTION: STBC 0x00739870 _$E252
// FUNCTION: STBC 0x00739880 _$E251
// FUNCTION: STBC 0x00739890 _$E256
// FUNCTION: STBC 0x007398a0 _$E255
// FUNCTION: STBC 0x007398b0 _$E260
// FUNCTION: STBC 0x007398c0 _$E259
// FUNCTION: STBC 0x007398d0 _$E264
// FUNCTION: STBC 0x007398e0 _$E263
// FUNCTION: STBC 0x007398f0 _$E269
// FUNCTION: STBC 0x00739900 _$E268
// FUNCTION: STBC 0x00739910 _$E274
// FUNCTION: STBC 0x00739920 _$E273
// FUNCTION: STBC 0x00739930 _$E278
// FUNCTION: STBC 0x00739940 _$E277
// FUNCTION: STBC 0x00739950 _$E283
// FUNCTION: STBC 0x00739960 _$E282
// FUNCTION: STBC 0x00739970 _$E287
// FUNCTION: STBC 0x00739980 _$E286
// FUNCTION: STBC 0x00739990 _$E291
// FUNCTION: STBC 0x007399a0 _$E290
// FUNCTION: STBC 0x007399b0 _$E295
// FUNCTION: STBC 0x007399c0 _$E294
// FUNCTION: STBC 0x007399d0 _$E299
// FUNCTION: STBC 0x007399e0 _$E298
// FUNCTION: STBC 0x007399f0 _$E304
// FUNCTION: STBC 0x00739a00 _$E303
// FUNCTION: STBC 0x00739a10 _$E308
// FUNCTION: STBC 0x00739a20 _$E307
// FUNCTION: STBC 0x00739a30 _$E312
// FUNCTION: STBC 0x00739a40 _$E311
// FUNCTION: STBC 0x00739a50 _$E316
// FUNCTION: STBC 0x00739a60 _$E315
// FUNCTION: STBC 0x00739a70 _$E322
// FUNCTION: STBC 0x00739a80 _$E321
// FUNCTION: STBC 0x00739a90 _$E327
// FUNCTION: STBC 0x00739aa0 _$E326
// FUNCTION: STBC 0x00739ab0 _$E332
// FUNCTION: STBC 0x00739ac0 _$E331
// FUNCTION: STBC 0x00739ad0 _$E336
// FUNCTION: STBC 0x00739ae0 _$E335
// FUNCTION: STBC 0x00739af0 _$E341
// FUNCTION: STBC 0x00739b00 _$E340
// FUNCTION: STBC 0x00739b10 _$E345
// FUNCTION: STBC 0x00739b20 _$E344
// FUNCTION: STBC 0x00739b30 _$E349
// FUNCTION: STBC 0x00739b40 _$E348
// FUNCTION: STBC 0x00739b50 _$E354
// FUNCTION: STBC 0x00739b60 _$E353
// FUNCTION: STBC 0x00739b70 _$E358
// FUNCTION: STBC 0x00739b80 _$E357
// FUNCTION: STBC 0x00739b90 _$E363
// FUNCTION: STBC 0x00739ba0 _$E362
// FUNCTION: STBC 0x00739bb0 _$E367
// FUNCTION: STBC 0x00739bc0 _$E366
// FUNCTION: STBC 0x00739bd0 _$E371
// FUNCTION: STBC 0x00739be0 _$E370
// FUNCTION: STBC 0x00739bf0 _$E376
// FUNCTION: STBC 0x00739c00 _$E375
// FUNCTION: STBC 0x00739c10 _$E381
// FUNCTION: STBC 0x00739c20 _$E380
// FUNCTION: STBC 0x00739c30 _$E385
// FUNCTION: STBC 0x00739c40 _$E384
// FUNCTION: STBC 0x00739c50 _$E389
// FUNCTION: STBC 0x00739c60 _$E388
// FUNCTION: STBC 0x00739c70 _$E394
// FUNCTION: STBC 0x00739c80 _$E393
// FUNCTION: STBC 0x00739c90 _$E398
// FUNCTION: STBC 0x00739ca0 _$E397
// FUNCTION: STBC 0x00739cb0 _$E402
// FUNCTION: STBC 0x00739cc0 _$E401
// FUNCTION: STBC 0x00739cd0 _$E406
// FUNCTION: STBC 0x00739ce0 _$E405
// FUNCTION: STBC 0x00739cf0 _$E410
// FUNCTION: STBC 0x00739d00 _$E409
// FUNCTION: STBC 0x00739d10 _$E419
// FUNCTION: STBC 0x00739d20 _$E418
// FUNCTION: STBC 0x00739d30 _$E424
// FUNCTION: STBC 0x00739d40 _$E423
// FUNCTION: STBC 0x00739d50 _$E428
// FUNCTION: STBC 0x00739d60 _$E427
// FUNCTION: STBC 0x00739d70 _$E433
// FUNCTION: STBC 0x00739d80 _$E432
// FUNCTION: STBC 0x00739d90 _$E438
// FUNCTION: STBC 0x00739da0 _$E437

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0073a1b0 _$E448
// FUNCTION: STBC 0x0073a1d0 _$E447

/*
================
TGRect::TGRect
================
*/
// FUNCTION: STBC 0x00739db0 ??0TGRect@@QAE@XZ
TGRect::TGRect( void ) {
	left = 0.0f;
	top = 0.0f;
	width = 0.0f;
	height = 0.0f;
}

/*
================
TGRect::TGRect
================
*/
// FUNCTION: STBC 0x00739dc0 ??0TGRect@@QAE@ABV0@@Z
TGRect::TGRect( const TGRect &rect ) {
	left = rect.left;
	top = rect.top;
	width = rect.width;
	height = rect.height;
}

/*
================
TGRect::Copy

The copy constructor's body as a member function. Nothing calls it. It
is not the class's operator=: declared so (out of line here), the TGRect
assignments of TGUIObject::GetClipRect, TGWindow::Resize, SetIndent,
TGUIBatch::AddIconPoly and the TGTextButton frames call it, where retail
copies the four members inline.
================
*/
// FUNCTION: STBC 0x00739de0
TGRect &TGRect::Copy( const TGRect &rect ) {
	left = rect.left;
	top = rect.top;
	width = rect.width;
	height = rect.height;
	return *this;
}

/*
================
TGRect::TGRect
================
*/
// FUNCTION: STBC 0x00739e00 ??0TGRect@@QAE@MMMM@Z
TGRect::TGRect( float left, float top, float width, float height ) {
	this->left = left;
	this->top = top;
	this->width = width;
	this->height = height;
}

/*
================
TGRect::~TGRect
================
*/
// FUNCTION: STBC 0x00739e20
TGRect::~TGRect( void ) {
}

/*
================
TGRect::DoesIntersect

True when the rectangles overlap; rectangles that only touch do not.
================
*/
// FUNCTION: STBC 0x00739e30
bool TGRect::DoesIntersect( TGRect *rect ) {
	if ( GetRight() <= rect->left ) {
		return false;
	}
	if ( GetBottom() <= rect->top ) {
		return false;
	}
	if ( rect->GetRight() <= left ) {
		return false;
	}
	if ( rect->GetBottom() <= top ) {
		return false;
	}
	return true;
}

/*
================
TGRect::IsWithin

True when the point is within the rectangle or on its edge. Nothing is
within an empty rectangle.
================
*/
// FUNCTION: STBC 0x00739e90
bool TGRect::IsWithin( float x, float y ) {
	if ( IsEmpty() ) {
		return false;
	}
	if ( x >= left && x <= GetRight() && y >= top && y <= top + GetHeight() ) {
		return true;
	}
	return false;
}

/*
================
TGRect::GetContainment

Counts the corners of the rectangle that are within this one: COMPLETELY_WITHIN_RECT
when all four are, PARTIALLY_WITHIN_RECT for some, NOT_WITHIN_RECT for none or when
this rectangle is empty.
================
*/
// FUNCTION: STBC 0x00739f00
int TGRect::GetContainment( TGRect *rect ) {
	int corners = 0;

	if ( IsEmpty() ) {
		return NOT_WITHIN_RECT;
	}

	if ( IsWithin( rect->left, rect->top ) ) {
		corners++;
	}
	if ( IsWithin( rect->left, rect->GetBottom() ) ) {
		corners++;
	}
	if ( IsWithin( rect->GetRight(), rect->top ) ) {
		corners++;
	}
	if ( IsWithin( rect->GetRight(), rect->GetBottom() ) ) {
		corners++;
	}

	if ( corners == 0 ) {
		return NOT_WITHIN_RECT;
	}
	if ( corners < 4 ) {
		return PARTIALLY_WITHIN_RECT;
	}
	return COMPLETELY_WITHIN_RECT;
}

/*
================
TGRect::ClipTo

Shrinks the rectangle to its overlap with the other; clears it when they
do not overlap.
================
*/
// FUNCTION: STBC 0x00739fc0
void TGRect::ClipTo( TGRect *rect ) {
	if ( !DoesIntersect( rect ) ) {
		Clear();
		return;
	}

	float right = GetRight();
	float clipRight = rect->GetRight();
	float bottom = top + GetHeight();
	float clipBottom = rect->GetBottom();

	if ( left < rect->left ) {
		width -= rect->left - left;
		left = rect->left;
	}
	if ( right > clipRight ) {
		width -= right - clipRight;
	}
	if ( top < rect->top ) {
		height -= rect->top - top;
		top = rect->top;
	}
	if ( bottom > clipBottom ) {
		height -= bottom - clipBottom;
	}
}

/*
================
TGRect::Clear
================
*/
// FUNCTION: STBC 0x0073a080
void TGRect::Clear( void ) {
	left = 0.0f;
	top = 0.0f;
	width = 0.0f;
	height = 0.0f;
}

/*
================
TGRect::operator-

Moves the rectangle itself, then returns a copy of it: unlike the usual
binary operator, the left operand changes.
================
*/
// FUNCTION: STBC 0x0073a090 ??GTGRect@@QAE?AV0@VNiPoint2@@@Z
TGRect TGRect::operator-( NiPoint2 offset ) {
	left -= offset.x;
	top -= offset.y;
	return *this;
}

/*
================
TGRect::operator-=
================
*/
// FUNCTION: STBC 0x0073a0c0 ??ZTGRect@@QAEXVNiPoint2@@@Z
void TGRect::operator-=( NiPoint2 offset ) {
	left -= offset.x;
	top -= offset.y;
}

/*
================
TGRect::operator+

Like operator-, moves the rectangle itself and returns a copy of it.
================
*/
// FUNCTION: STBC 0x0073a0e0 ??HTGRect@@QAE?AV0@VNiPoint2@@@Z
TGRect TGRect::operator+( NiPoint2 offset ) {
	left += offset.x;
	top += offset.y;
	return *this;
}

/*
================
TGRect::operator+=
================
*/
// FUNCTION: STBC 0x0073a110 ??YTGRect@@QAEXVNiPoint2@@@Z
void TGRect::operator+=( NiPoint2 offset ) {
	left += offset.x;
	top += offset.y;
}

/*
================
TGRect::Serialize
================
*/
// FUNCTION: STBC 0x0073a130
bool TGRect::Serialize( TGStream *stream ) {
	stream->WriteFloat( left );
	stream->WriteFloat( top );
	stream->WriteFloat( width );
	stream->WriteFloat( height );
	return true;
}

/*
================
TGRect::UnSerialize
================
*/
// FUNCTION: STBC 0x0073a170
bool TGRect::UnSerialize( TGStream *stream ) {
	left = stream->ReadFloat();
	top = stream->ReadFloat();
	width = stream->ReadFloat();
	height = stream->ReadFloat();
	return true;
}
