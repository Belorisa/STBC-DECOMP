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
// FUNCTION: STBC 0x00739470 _$E32
// FUNCTION: STBC 0x00739480 _$E29
// FUNCTION: STBC 0x00739490 _$E31
// FUNCTION: STBC 0x007394a0 _$E30
// FUNCTION: STBC 0x007394b0 _$E38
// FUNCTION: STBC 0x007394c0 _$E35
// FUNCTION: STBC 0x007394d0 _$E37
// FUNCTION: STBC 0x007394e0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007394f0 _$E55
// FUNCTION: STBC 0x00739500 _$E54
// FUNCTION: STBC 0x00739510 _$E59
// FUNCTION: STBC 0x00739520 _$E58
// FUNCTION: STBC 0x00739530 _$E63
// FUNCTION: STBC 0x00739540 _$E62
// FUNCTION: STBC 0x00739550 _$E67
// FUNCTION: STBC 0x00739560 _$E66
// FUNCTION: STBC 0x00739570 _$E71
// FUNCTION: STBC 0x00739580 _$E70
// FUNCTION: STBC 0x00739590 _$E75
// FUNCTION: STBC 0x007395a0 _$E74
// FUNCTION: STBC 0x007395b0 _$E97
// FUNCTION: STBC 0x007395c0 _$E96
// FUNCTION: STBC 0x007395d0 _$E104
// FUNCTION: STBC 0x007395e0 _$E103
// FUNCTION: STBC 0x007395f0 _$E117
// FUNCTION: STBC 0x00739600 _$E116
// FUNCTION: STBC 0x00739610 _$E122
// FUNCTION: STBC 0x00739620 _$E121
// FUNCTION: STBC 0x00739630 _$E209
// FUNCTION: STBC 0x00739640 _$E208
// FUNCTION: STBC 0x00739650 _$E213
// FUNCTION: STBC 0x00739660 _$E212
// FUNCTION: STBC 0x00739670 _$E217
// FUNCTION: STBC 0x00739680 _$E216
// FUNCTION: STBC 0x00739690 _$E224
// FUNCTION: STBC 0x007396a0 _$E223
// FUNCTION: STBC 0x007396b0 _$E243
// FUNCTION: STBC 0x007396c0 _$E242
// FUNCTION: STBC 0x007396d0 _$E247
// FUNCTION: STBC 0x007396e0 _$E246
// FUNCTION: STBC 0x007396f0 _$E127
// FUNCTION: STBC 0x00739700 _$E126
// FUNCTION: STBC 0x00739710 _$E232
// FUNCTION: STBC 0x00739720 _$E231
// FUNCTION: STBC 0x00739730 _$E236
// FUNCTION: STBC 0x00739740 _$E235
// FUNCTION: STBC 0x00739750 _$E259
// FUNCTION: STBC 0x00739760 _$E258
// FUNCTION: STBC 0x00739770 _$E266
// FUNCTION: STBC 0x00739780 _$E265
// FUNCTION: STBC 0x00739790 _$E306
// FUNCTION: STBC 0x007397a0 _$E305
// FUNCTION: STBC 0x007397b0 _$E312
// FUNCTION: STBC 0x007397c0 _$E311
// FUNCTION: STBC 0x007397d0 _$E251
// FUNCTION: STBC 0x007397e0 _$E250
// FUNCTION: STBC 0x007397f0 _$E255
// FUNCTION: STBC 0x00739800 _$E254
// FUNCTION: STBC 0x00739810 _$E270
// FUNCTION: STBC 0x00739820 _$E269
// FUNCTION: STBC 0x00739830 _$E274
// FUNCTION: STBC 0x00739840 _$E273
// FUNCTION: STBC 0x00739850 _$E278
// FUNCTION: STBC 0x00739860 _$E277
// FUNCTION: STBC 0x00739870 _$E282
// FUNCTION: STBC 0x00739880 _$E281
// FUNCTION: STBC 0x00739890 _$E286
// FUNCTION: STBC 0x007398a0 _$E285
// FUNCTION: STBC 0x007398b0 _$E290
// FUNCTION: STBC 0x007398c0 _$E289
// FUNCTION: STBC 0x007398d0 _$E294
// FUNCTION: STBC 0x007398e0 _$E293
// FUNCTION: STBC 0x007398f0 _$E298
// FUNCTION: STBC 0x00739900 _$E297
// FUNCTION: STBC 0x00739910 _$E132
// FUNCTION: STBC 0x00739920 _$E131
// FUNCTION: STBC 0x00739930 _$E302
// FUNCTION: STBC 0x00739940 _$E301
// FUNCTION: STBC 0x00739950 _$E137
// FUNCTION: STBC 0x00739960 _$E136
// FUNCTION: STBC 0x00739970 _$E316
// FUNCTION: STBC 0x00739980 _$E315
// FUNCTION: STBC 0x00739990 _$E320
// FUNCTION: STBC 0x007399a0 _$E319
// FUNCTION: STBC 0x007399b0 _$E324
// FUNCTION: STBC 0x007399c0 _$E323
// FUNCTION: STBC 0x007399d0 _$E328
// FUNCTION: STBC 0x007399e0 _$E327
// FUNCTION: STBC 0x007399f0 _$E146
// FUNCTION: STBC 0x00739a00 _$E145
// FUNCTION: STBC 0x00739a10 _$E332
// FUNCTION: STBC 0x00739a20 _$E331
// FUNCTION: STBC 0x00739a30 _$E336
// FUNCTION: STBC 0x00739a40 _$E335
// FUNCTION: STBC 0x00739a50 _$E340
// FUNCTION: STBC 0x00739a60 _$E339
// FUNCTION: STBC 0x00739a70 _$E152
// FUNCTION: STBC 0x00739a80 _$E151
// FUNCTION: STBC 0x00739a90 _$E157
// FUNCTION: STBC 0x00739aa0 _$E156
// FUNCTION: STBC 0x00739ab0 _$E167
// FUNCTION: STBC 0x00739ac0 _$E166
// FUNCTION: STBC 0x00739ad0 _$E344
// FUNCTION: STBC 0x00739ae0 _$E343
// FUNCTION: STBC 0x00739af0 _$E172
// FUNCTION: STBC 0x00739b00 _$E171
// FUNCTION: STBC 0x00739b10 _$E348
// FUNCTION: STBC 0x00739b20 _$E347
// FUNCTION: STBC 0x00739b30 _$E352
// FUNCTION: STBC 0x00739b40 _$E351
// FUNCTION: STBC 0x00739b50 _$E177
// FUNCTION: STBC 0x00739b60 _$E176
// FUNCTION: STBC 0x00739b70 _$E356
// FUNCTION: STBC 0x00739b80 _$E355
// FUNCTION: STBC 0x00739b90 _$E162
// FUNCTION: STBC 0x00739ba0 _$E161
// FUNCTION: STBC 0x00739bb0 _$E360
// FUNCTION: STBC 0x00739bc0 _$E359
// FUNCTION: STBC 0x00739bd0 _$E364
// FUNCTION: STBC 0x00739be0 _$E363
// FUNCTION: STBC 0x00739bf0 _$E182
// FUNCTION: STBC 0x00739c00 _$E181
// FUNCTION: STBC 0x00739c10 _$E187
// FUNCTION: STBC 0x00739c20 _$E186
// FUNCTION: STBC 0x00739c30 _$E368
// FUNCTION: STBC 0x00739c40 _$E367
// FUNCTION: STBC 0x00739c50 _$E372
// FUNCTION: STBC 0x00739c60 _$E371
// FUNCTION: STBC 0x00739c70 _$E376
// FUNCTION: STBC 0x00739c80 _$E375
// FUNCTION: STBC 0x00739c90 _$E380
// FUNCTION: STBC 0x00739ca0 _$E379
// FUNCTION: STBC 0x00739cb0 _$E384
// FUNCTION: STBC 0x00739cc0 _$E383
// FUNCTION: STBC 0x00739cd0 _$E388
// FUNCTION: STBC 0x00739ce0 _$E387
// FUNCTION: STBC 0x00739cf0 _$E392
// FUNCTION: STBC 0x00739d00 _$E391
// FUNCTION: STBC 0x00739d10 _$E396
// FUNCTION: STBC 0x00739d20 _$E395
// FUNCTION: STBC 0x00739d30 _$E192
// FUNCTION: STBC 0x00739d40 _$E191
// FUNCTION: STBC 0x00739d50 _$E400
// FUNCTION: STBC 0x00739d60 _$E399
// FUNCTION: STBC 0x00739d70 _$E197
// FUNCTION: STBC 0x00739d80 _$E196
// FUNCTION: STBC 0x00739d90 _$E202
// FUNCTION: STBC 0x00739da0 _$E201

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0073a1b0 _$E408
// FUNCTION: STBC 0x0073a1d0 _$E407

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
