/*
===============================================================================

	TGFrameWindow.cpp

===============================================================================
*/

#include <iostream>
#include "TGFrameWindow.h"
#include "TGFrame.h"
#include "TGEventHandlerTable.h"
#include "TGUITheme.h"
#include "TGUIThemeManager.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00744690 _$E32
// FUNCTION: STBC 0x007446a0 _$E29
// FUNCTION: STBC 0x007446b0 _$E31
// FUNCTION: STBC 0x007446c0 _$E30
// FUNCTION: STBC 0x007446d0 _$E38
// FUNCTION: STBC 0x007446e0 _$E35
// FUNCTION: STBC 0x007446f0 _$E37
// FUNCTION: STBC 0x00744700 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00744710 _$E80
// FUNCTION: STBC 0x00744720 _$E79
// FUNCTION: STBC 0x00744730 _$E84
// FUNCTION: STBC 0x00744740 _$E83
// FUNCTION: STBC 0x00744750 _$E88
// FUNCTION: STBC 0x00744760 _$E87
// FUNCTION: STBC 0x00744770 _$E92
// FUNCTION: STBC 0x00744780 _$E91
// FUNCTION: STBC 0x00744790 _$E96
// FUNCTION: STBC 0x007447a0 _$E95
// FUNCTION: STBC 0x007447b0 _$E100
// FUNCTION: STBC 0x007447c0 _$E99
// FUNCTION: STBC 0x007447d0 _$E122
// FUNCTION: STBC 0x007447e0 _$E121
// FUNCTION: STBC 0x007447f0 _$E129
// FUNCTION: STBC 0x00744800 _$E128
// FUNCTION: STBC 0x00744810 _$E142
// FUNCTION: STBC 0x00744820 _$E141
// FUNCTION: STBC 0x00744830 _$E147
// FUNCTION: STBC 0x00744840 _$E146
// FUNCTION: STBC 0x00744850 _$E154
// FUNCTION: STBC 0x00744860 _$E153
// FUNCTION: STBC 0x00744870 _$E158
// FUNCTION: STBC 0x00744880 _$E157
// FUNCTION: STBC 0x00744890 _$E162
// FUNCTION: STBC 0x007448a0 _$E161
// FUNCTION: STBC 0x007448b0 _$E169
// FUNCTION: STBC 0x007448c0 _$E168
// FUNCTION: STBC 0x007448d0 _$E188
// FUNCTION: STBC 0x007448e0 _$E187
// FUNCTION: STBC 0x007448f0 _$E192
// FUNCTION: STBC 0x00744900 _$E191
// FUNCTION: STBC 0x00744910 _$E197
// FUNCTION: STBC 0x00744920 _$E196
// FUNCTION: STBC 0x00744930 _$E202
// FUNCTION: STBC 0x00744940 _$E201
// FUNCTION: STBC 0x00744950 _$E206
// FUNCTION: STBC 0x00744960 _$E205
// FUNCTION: STBC 0x00744970 _$E210
// FUNCTION: STBC 0x00744980 _$E209
// FUNCTION: STBC 0x00744990 _$E217
// FUNCTION: STBC 0x007449a0 _$E216
// FUNCTION: STBC 0x007449b0 _$E221
// FUNCTION: STBC 0x007449c0 _$E220
// FUNCTION: STBC 0x007449d0 _$E227
// FUNCTION: STBC 0x007449e0 _$E226
// FUNCTION: STBC 0x007449f0 _$E231
// FUNCTION: STBC 0x00744a00 _$E230
// FUNCTION: STBC 0x00744a10 _$E235
// FUNCTION: STBC 0x00744a20 _$E234
// FUNCTION: STBC 0x00744a30 _$E239
// FUNCTION: STBC 0x00744a40 _$E238
// FUNCTION: STBC 0x00744a50 _$E243
// FUNCTION: STBC 0x00744a60 _$E242
// FUNCTION: STBC 0x00744a70 _$E247
// FUNCTION: STBC 0x00744a80 _$E246
// FUNCTION: STBC 0x00744a90 _$E251
// FUNCTION: STBC 0x00744aa0 _$E250
// FUNCTION: STBC 0x00744ab0 _$E255
// FUNCTION: STBC 0x00744ac0 _$E254
// FUNCTION: STBC 0x00744ad0 _$E259
// FUNCTION: STBC 0x00744ae0 _$E258
// FUNCTION: STBC 0x00744af0 _$E263
// FUNCTION: STBC 0x00744b00 _$E262
// FUNCTION: STBC 0x00744b10 _$E267
// FUNCTION: STBC 0x00744b20 _$E266
// FUNCTION: STBC 0x00744b30 _$E272
// FUNCTION: STBC 0x00744b40 _$E271
// FUNCTION: STBC 0x00744b50 _$E276
// FUNCTION: STBC 0x00744b60 _$E275
// FUNCTION: STBC 0x00744b70 _$E281
// FUNCTION: STBC 0x00744b80 _$E280
// FUNCTION: STBC 0x00744b90 _$E285
// FUNCTION: STBC 0x00744ba0 _$E284
// FUNCTION: STBC 0x00744bb0 _$E289
// FUNCTION: STBC 0x00744bc0 _$E288
// FUNCTION: STBC 0x00744bd0 _$E293
// FUNCTION: STBC 0x00744be0 _$E292
// FUNCTION: STBC 0x00744bf0 _$E297
// FUNCTION: STBC 0x00744c00 _$E296
// FUNCTION: STBC 0x00744c10 _$E302
// FUNCTION: STBC 0x00744c20 _$E301
// FUNCTION: STBC 0x00744c30 _$E306
// FUNCTION: STBC 0x00744c40 _$E305
// FUNCTION: STBC 0x00744c50 _$E310
// FUNCTION: STBC 0x00744c60 _$E309
// FUNCTION: STBC 0x00744c70 _$E314
// FUNCTION: STBC 0x00744c80 _$E313
// FUNCTION: STBC 0x00744c90 _$E320
// FUNCTION: STBC 0x00744ca0 _$E319
// FUNCTION: STBC 0x00744cb0 _$E325
// FUNCTION: STBC 0x00744cc0 _$E324
// FUNCTION: STBC 0x00744cd0 _$E330
// FUNCTION: STBC 0x00744ce0 _$E329
// FUNCTION: STBC 0x00744cf0 _$E334
// FUNCTION: STBC 0x00744d00 _$E333
// FUNCTION: STBC 0x00744d10 _$E339
// FUNCTION: STBC 0x00744d20 _$E338
// FUNCTION: STBC 0x00744d30 _$E343
// FUNCTION: STBC 0x00744d40 _$E342
// FUNCTION: STBC 0x00744d50 _$E347
// FUNCTION: STBC 0x00744d60 _$E346
// FUNCTION: STBC 0x00744d70 _$E352
// FUNCTION: STBC 0x00744d80 _$E351
// FUNCTION: STBC 0x00744d90 _$E356
// FUNCTION: STBC 0x00744da0 _$E355
// FUNCTION: STBC 0x00744db0 _$E361
// FUNCTION: STBC 0x00744dc0 _$E360
// FUNCTION: STBC 0x00744dd0 _$E365
// FUNCTION: STBC 0x00744de0 _$E364
// FUNCTION: STBC 0x00744df0 _$E369
// FUNCTION: STBC 0x00744e00 _$E368
// FUNCTION: STBC 0x00744e10 _$E374
// FUNCTION: STBC 0x00744e20 _$E373
// FUNCTION: STBC 0x00744e30 _$E379
// FUNCTION: STBC 0x00744e40 _$E378
// FUNCTION: STBC 0x00744e50 _$E383
// FUNCTION: STBC 0x00744e60 _$E382
// FUNCTION: STBC 0x00744e70 _$E387
// FUNCTION: STBC 0x00744e80 _$E386
// FUNCTION: STBC 0x00744e90 _$E391
// FUNCTION: STBC 0x00744ea0 _$E390
// FUNCTION: STBC 0x00744eb0 _$E395
// FUNCTION: STBC 0x00744ec0 _$E394
// FUNCTION: STBC 0x00744ed0 _$E399
// FUNCTION: STBC 0x00744ee0 _$E398
// FUNCTION: STBC 0x00744ef0 _$E403
// FUNCTION: STBC 0x00744f00 _$E402
// FUNCTION: STBC 0x00744f10 _$E407
// FUNCTION: STBC 0x00744f20 _$E406
// FUNCTION: STBC 0x00744f30 _$E411
// FUNCTION: STBC 0x00744f40 _$E410
// FUNCTION: STBC 0x00744f50 _$E416
// FUNCTION: STBC 0x00744f60 _$E415
// FUNCTION: STBC 0x00744f70 _$E420
// FUNCTION: STBC 0x00744f80 _$E419
// FUNCTION: STBC 0x00744f90 _$E425
// FUNCTION: STBC 0x00744fa0 _$E424
// FUNCTION: STBC 0x00744fb0 _$E430
// FUNCTION: STBC 0x00744fc0 _$E429

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00744fd0 _$E436
// FUNCTION: STBC 0x00744fe0 _$E432
// FUNCTION: STBC 0x00744ff0 _$E435
// FUNCTION: STBC 0x00745000 _$E433

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00745310 _$E444
// FUNCTION: STBC 0x00745330 _$E443
// DATA: STBC 0x0099e8f0
TGEventHandlerTable TGFrameWindow::classHandlers;

/*
================
TGFrameWindow::TGFrameWindow

A window of the given size with a frame drawn from the icon group around it;
the sub pane is fitted to the frame's middle.
================
*/
// FUNCTION: STBC 0x00745020
TGFrameWindow::TGFrameWindow( float width, float height, char *frameName, int firstIconNum, float frameSize,
		int stretchType, TGPane *subPane ) : TGWindow( width, height, 0.0f, 0.0f, subPane ) {
	TGRect bounds( 0.0f, 0.0f, width, height );
	TGFrame *frame = new TGFrame( frameName, firstIconNum, &bounds, frameSize, stretchType );
	TGPane::InsertChild( BIGGEST_POSITIVE_INT, frame, 0.0f, 0.0f, true );
	frame->Layout();
	TGRect inner = frame->GetInnerRect();
	TGUIObject *pane = TGPane::GetFirstChild();
	pane->Resize( inner.width, inner.height, true );
	pane->Move( inner.left, inner.top, true );
}

/*
================
TGFrameWindow::Create
================
*/
// FUNCTION: STBC 0x00745150
TGFrameWindow *TGFrameWindow::Create( float width, float height, char *frameName, int arg4, float frameSize, int arg6,
		TGPane *subPane ) {
	return new TGFrameWindow( width, height, frameName, arg4, frameSize, arg6, subPane );
}

/*
================
TGFrameWindow::~TGFrameWindow
================
*/
// FUNCTION: STBC 0x007451a0
TGFrameWindow::~TGFrameWindow( void ) {
}

/*
================
TGFrameWindow::GetFramePane

The frame is the window's own last child, outside the sub pane.
================
*/
// FUNCTION: STBC 0x007451b0
TGFrame *TGFrameWindow::GetFramePane( void ) {
	TGUIObject *child = TGPane::GetLastChild();
	// The type check survives in the release build with its result unused,
	// as an assertion that keeps its expression would.
	child->IsTypeOf( TGFRAME_TYPE );
	return (TGFrame *)child;
}

/*
================
TGFrameWindow::Resize

Resizes the frame by as much as the window, then the window.
================
*/
// FUNCTION: STBC 0x007451d0
void TGFrameWindow::Resize( float width, float height, bool layout ) {
	TGRect windowBounds;
	TGRect frameBounds;
	TGFrame *frame = GetFramePane();
	GetBounds( &windowBounds );
	frame->GetBounds( &frameBounds );
	float dWidth = windowBounds.width - width;
	float dHeight = windowBounds.height - height;
	frame->Resize( frameBounds.width - dWidth, frameBounds.height - dHeight, true );
	TGWindow::Resize( width, height, layout );
}

/*
================
TGFrameWindow::CreateFromTheme

A frame window in the current theme's window frame; NULL when no theme is
current.

The new window reaches the caller only through EAX: the source has no
return statement after the call. Retail passes the frame size through the
FPU, which VC6 does for an inline float accessor only when the call's
result is unused; a returned call copies it with integer moves.
================
*/
// FUNCTION: STBC 0x007452d0
TGFrameWindow *TGFrameWindow::CreateFromTheme( float width, float height, TGPane *subPane ) {
	TGUITheme *theme = g_kUIThemeManager.GetCurrentTheme();
	if ( theme == NULL ) {
		return NULL;
	}
	return Create( width, height, theme->GetWindowFrameName(), 0, theme->GetWindowFrameScale(), 0, subPane );
}
