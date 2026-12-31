/*
===============================================================================

	TGFrameWindow.cpp

===============================================================================
*/

#include <iostream>
// first: retail registers NiAccumulator (0x744730) ahead of NiExtraData (0x744750)
#include "NiMain.h"
#include "TGFrameWindow.h"
#include "TGFrame.h"
#include "TGEventHandlerTable.h"
#include "TGUITheme.h"
#include "TGUIThemeManager.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00744690 _$E36
// FUNCTION: STBC 0x007446a0 _$E33
// FUNCTION: STBC 0x007446b0 _$E35
// FUNCTION: STBC 0x007446c0 _$E34
// FUNCTION: STBC 0x007446d0 _$E42
// FUNCTION: STBC 0x007446e0 _$E39
// FUNCTION: STBC 0x007446f0 _$E41
// FUNCTION: STBC 0x00744700 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00744710 _$E75
// FUNCTION: STBC 0x00744720 _$E74
// FUNCTION: STBC 0x00744730 _$E79
// FUNCTION: STBC 0x00744740 _$E78
// FUNCTION: STBC 0x00744750 _$E99
// FUNCTION: STBC 0x00744760 _$E98
// FUNCTION: STBC 0x00744770 _$E103
// FUNCTION: STBC 0x00744780 _$E102
// FUNCTION: STBC 0x00744790 _$E107
// FUNCTION: STBC 0x007447a0 _$E106
// FUNCTION: STBC 0x007447b0 _$E111
// FUNCTION: STBC 0x007447c0 _$E110
// FUNCTION: STBC 0x007447d0 _$E117
// FUNCTION: STBC 0x007447e0 _$E116
// FUNCTION: STBC 0x007447f0 _$E128
// FUNCTION: STBC 0x00744800 _$E127
// FUNCTION: STBC 0x00744810 _$E142
// FUNCTION: STBC 0x00744820 _$E141
// FUNCTION: STBC 0x00744830 _$E147
// FUNCTION: STBC 0x00744840 _$E146
// FUNCTION: STBC 0x00744850 _$E156
// FUNCTION: STBC 0x00744860 _$E155
// FUNCTION: STBC 0x00744870 _$E160
// FUNCTION: STBC 0x00744880 _$E159
// FUNCTION: STBC 0x00744890 _$E167
// FUNCTION: STBC 0x007448a0 _$E166
// FUNCTION: STBC 0x007448b0 _$E174
// FUNCTION: STBC 0x007448c0 _$E173
// FUNCTION: STBC 0x007448d0 _$E184
// FUNCTION: STBC 0x007448e0 _$E183
// FUNCTION: STBC 0x007448f0 _$E188
// FUNCTION: STBC 0x00744900 _$E187
// FUNCTION: STBC 0x00744910 _$E193
// FUNCTION: STBC 0x00744920 _$E192
// FUNCTION: STBC 0x00744930 _$E198
// FUNCTION: STBC 0x00744940 _$E197
// FUNCTION: STBC 0x00744950 _$E207
// FUNCTION: STBC 0x00744960 _$E206
// FUNCTION: STBC 0x00744970 _$E211
// FUNCTION: STBC 0x00744980 _$E210
// FUNCTION: STBC 0x00744990 _$E218
// FUNCTION: STBC 0x007449a0 _$E217
// FUNCTION: STBC 0x007449b0 _$E222
// FUNCTION: STBC 0x007449c0 _$E221
// FUNCTION: STBC 0x007449d0 _$E228
// FUNCTION: STBC 0x007449e0 _$E227
// FUNCTION: STBC 0x007449f0 _$E232
// FUNCTION: STBC 0x00744a00 _$E231
// FUNCTION: STBC 0x00744a10 _$E236
// FUNCTION: STBC 0x00744a20 _$E235
// FUNCTION: STBC 0x00744a30 _$E240
// FUNCTION: STBC 0x00744a40 _$E239
// FUNCTION: STBC 0x00744a50 _$E244
// FUNCTION: STBC 0x00744a60 _$E243
// FUNCTION: STBC 0x00744a70 _$E248
// FUNCTION: STBC 0x00744a80 _$E247
// FUNCTION: STBC 0x00744a90 _$E252
// FUNCTION: STBC 0x00744aa0 _$E251
// FUNCTION: STBC 0x00744ab0 _$E256
// FUNCTION: STBC 0x00744ac0 _$E255
// FUNCTION: STBC 0x00744ad0 _$E260
// FUNCTION: STBC 0x00744ae0 _$E259
// FUNCTION: STBC 0x00744af0 _$E264
// FUNCTION: STBC 0x00744b00 _$E263
// FUNCTION: STBC 0x00744b10 _$E269
// FUNCTION: STBC 0x00744b20 _$E268
// FUNCTION: STBC 0x00744b30 _$E274
// FUNCTION: STBC 0x00744b40 _$E273
// FUNCTION: STBC 0x00744b50 _$E278
// FUNCTION: STBC 0x00744b60 _$E277
// FUNCTION: STBC 0x00744b70 _$E283
// FUNCTION: STBC 0x00744b80 _$E282
// FUNCTION: STBC 0x00744b90 _$E287
// FUNCTION: STBC 0x00744ba0 _$E286
// FUNCTION: STBC 0x00744bb0 _$E291
// FUNCTION: STBC 0x00744bc0 _$E290
// FUNCTION: STBC 0x00744bd0 _$E295
// FUNCTION: STBC 0x00744be0 _$E294
// FUNCTION: STBC 0x00744bf0 _$E299
// FUNCTION: STBC 0x00744c00 _$E298
// FUNCTION: STBC 0x00744c10 _$E304
// FUNCTION: STBC 0x00744c20 _$E303
// FUNCTION: STBC 0x00744c30 _$E308
// FUNCTION: STBC 0x00744c40 _$E307
// FUNCTION: STBC 0x00744c50 _$E312
// FUNCTION: STBC 0x00744c60 _$E311
// FUNCTION: STBC 0x00744c70 _$E316
// FUNCTION: STBC 0x00744c80 _$E315
// FUNCTION: STBC 0x00744c90 _$E322
// FUNCTION: STBC 0x00744ca0 _$E321
// FUNCTION: STBC 0x00744cb0 _$E327
// FUNCTION: STBC 0x00744cc0 _$E326
// FUNCTION: STBC 0x00744cd0 _$E332
// FUNCTION: STBC 0x00744ce0 _$E331
// FUNCTION: STBC 0x00744cf0 _$E336
// FUNCTION: STBC 0x00744d00 _$E335
// FUNCTION: STBC 0x00744d10 _$E341
// FUNCTION: STBC 0x00744d20 _$E340
// FUNCTION: STBC 0x00744d30 _$E345
// FUNCTION: STBC 0x00744d40 _$E344
// FUNCTION: STBC 0x00744d50 _$E349
// FUNCTION: STBC 0x00744d60 _$E348
// FUNCTION: STBC 0x00744d70 _$E354
// FUNCTION: STBC 0x00744d80 _$E353
// FUNCTION: STBC 0x00744d90 _$E358
// FUNCTION: STBC 0x00744da0 _$E357
// FUNCTION: STBC 0x00744db0 _$E363
// FUNCTION: STBC 0x00744dc0 _$E362
// FUNCTION: STBC 0x00744dd0 _$E367
// FUNCTION: STBC 0x00744de0 _$E366
// FUNCTION: STBC 0x00744df0 _$E371
// FUNCTION: STBC 0x00744e00 _$E370
// FUNCTION: STBC 0x00744e10 _$E376
// FUNCTION: STBC 0x00744e20 _$E375
// FUNCTION: STBC 0x00744e30 _$E381
// FUNCTION: STBC 0x00744e40 _$E380
// FUNCTION: STBC 0x00744e50 _$E385
// FUNCTION: STBC 0x00744e60 _$E384
// FUNCTION: STBC 0x00744e70 _$E389
// FUNCTION: STBC 0x00744e80 _$E388
// FUNCTION: STBC 0x00744e90 _$E394
// FUNCTION: STBC 0x00744ea0 _$E393
// FUNCTION: STBC 0x00744eb0 _$E398
// FUNCTION: STBC 0x00744ec0 _$E397
// FUNCTION: STBC 0x00744ed0 _$E402
// FUNCTION: STBC 0x00744ee0 _$E401
// FUNCTION: STBC 0x00744ef0 _$E406
// FUNCTION: STBC 0x00744f00 _$E405
// FUNCTION: STBC 0x00744f10 _$E410
// FUNCTION: STBC 0x00744f20 _$E409
// FUNCTION: STBC 0x00744f30 _$E419
// FUNCTION: STBC 0x00744f40 _$E418
// FUNCTION: STBC 0x00744f50 _$E424
// FUNCTION: STBC 0x00744f60 _$E423
// FUNCTION: STBC 0x00744f70 _$E428
// FUNCTION: STBC 0x00744f80 _$E427
// FUNCTION: STBC 0x00744f90 _$E433
// FUNCTION: STBC 0x00744fa0 _$E432
// FUNCTION: STBC 0x00744fb0 _$E438
// FUNCTION: STBC 0x00744fc0 _$E437

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00744fd0 _$E458
// FUNCTION: STBC 0x00744fe0 _$E454
// FUNCTION: STBC 0x00744ff0 _$E457
// FUNCTION: STBC 0x00745000 _$E455

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00745310 _$E468
// FUNCTION: STBC 0x00745330 _$E467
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
