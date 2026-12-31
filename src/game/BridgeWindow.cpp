/*
===============================================================================

	BridgeWindow.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "BridgeWindow.h"
#include "PyEmbed.h"
#include "SetManager.h"
#include "SubtitleWindow.h"
#include "TopWindow.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004fc120 _$E607
// FUNCTION: STBC 0x004fc140 _$E606

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004fba60 _$E36
// FUNCTION: STBC 0x004fba70 _$E33
// FUNCTION: STBC 0x004fba80 _$E35
// FUNCTION: STBC 0x004fba90 _$E34
// FUNCTION: STBC 0x004fbaa0 _$E42
// FUNCTION: STBC 0x004fbab0 _$E39
// FUNCTION: STBC 0x004fbac0 _$E41
// FUNCTION: STBC 0x004fbad0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004fbae0 _$E87
// FUNCTION: STBC 0x004fbaf0 _$E86
// FUNCTION: STBC 0x004fbb00 _$E91
// FUNCTION: STBC 0x004fbb10 _$E90
// FUNCTION: STBC 0x004fbb20 _$E111
// FUNCTION: STBC 0x004fbb30 _$E110
// FUNCTION: STBC 0x004fbb40 _$E115
// FUNCTION: STBC 0x004fbb50 _$E114
// FUNCTION: STBC 0x004fbb60 _$E119
// FUNCTION: STBC 0x004fbb70 _$E118
// FUNCTION: STBC 0x004fbb80 _$E123
// FUNCTION: STBC 0x004fbb90 _$E122
// FUNCTION: STBC 0x004fbba0 _$E129
// FUNCTION: STBC 0x004fbbb0 _$E128
// FUNCTION: STBC 0x004fbbc0 _$E140
// FUNCTION: STBC 0x004fbbd0 _$E139
// FUNCTION: STBC 0x004fbbe0 _$E154
// FUNCTION: STBC 0x004fbbf0 _$E153
// FUNCTION: STBC 0x004fbc00 _$E159
// FUNCTION: STBC 0x004fbc10 _$E158
// FUNCTION: STBC 0x004fbc20 _$E168
// FUNCTION: STBC 0x004fbc30 _$E167
// FUNCTION: STBC 0x004fbc40 _$E172
// FUNCTION: STBC 0x004fbc50 _$E171
// FUNCTION: STBC 0x004fbc60 _$E179
// FUNCTION: STBC 0x004fbc70 _$E178
// FUNCTION: STBC 0x004fbc80 _$E186
// FUNCTION: STBC 0x004fbc90 _$E185
// FUNCTION: STBC 0x004fbca0 _$E196
// FUNCTION: STBC 0x004fbcb0 _$E195
// FUNCTION: STBC 0x004fbcc0 _$E200
// FUNCTION: STBC 0x004fbcd0 _$E199
// FUNCTION: STBC 0x004fbce0 _$E205
// FUNCTION: STBC 0x004fbcf0 _$E204
// FUNCTION: STBC 0x004fbd00 _$E210
// FUNCTION: STBC 0x004fbd10 _$E209
// FUNCTION: STBC 0x004fbd20 _$E219
// FUNCTION: STBC 0x004fbd30 _$E218
// FUNCTION: STBC 0x004fbd40 _$E223
// FUNCTION: STBC 0x004fbd50 _$E222
// FUNCTION: STBC 0x004fbd60 _$E230
// FUNCTION: STBC 0x004fbd70 _$E229
// FUNCTION: STBC 0x004fbd80 _$E234
// FUNCTION: STBC 0x004fbd90 _$E233
// FUNCTION: STBC 0x004fbda0 _$E240
// FUNCTION: STBC 0x004fbdb0 _$E239
// FUNCTION: STBC 0x004fbdc0 _$E244
// FUNCTION: STBC 0x004fbdd0 _$E243
// FUNCTION: STBC 0x004fbde0 _$E248
// FUNCTION: STBC 0x004fbdf0 _$E247
// FUNCTION: STBC 0x004fbe00 _$E252
// FUNCTION: STBC 0x004fbe10 _$E251
// FUNCTION: STBC 0x004fbe20 _$E256
// FUNCTION: STBC 0x004fbe30 _$E255
// FUNCTION: STBC 0x004fbe40 _$E260
// FUNCTION: STBC 0x004fbe50 _$E259
// FUNCTION: STBC 0x004fbe60 _$E264
// FUNCTION: STBC 0x004fbe70 _$E263
// FUNCTION: STBC 0x004fbe80 _$E268
// FUNCTION: STBC 0x004fbe90 _$E267
// FUNCTION: STBC 0x004fbea0 _$E272
// FUNCTION: STBC 0x004fbeb0 _$E271
// FUNCTION: STBC 0x004fbec0 _$E276
// FUNCTION: STBC 0x004fbed0 _$E275
// FUNCTION: STBC 0x004fbee0 _$E281
// FUNCTION: STBC 0x004fbef0 _$E280
// FUNCTION: STBC 0x004fbf00 _$E286
// FUNCTION: STBC 0x004fbf10 _$E285
// FUNCTION: STBC 0x004fbf20 _$E290
// FUNCTION: STBC 0x004fbf30 _$E289
// FUNCTION: STBC 0x004fbf40 _$E295
// FUNCTION: STBC 0x004fbf50 _$E294
// FUNCTION: STBC 0x004fbf60 _$E299
// FUNCTION: STBC 0x004fbf70 _$E298
// FUNCTION: STBC 0x004fbf80 _$E303
// FUNCTION: STBC 0x004fbf90 _$E302
// FUNCTION: STBC 0x004fbfa0 _$E307
// FUNCTION: STBC 0x004fbfb0 _$E306
// FUNCTION: STBC 0x004fbfc0 _$E311
// FUNCTION: STBC 0x004fbfd0 _$E310
// FUNCTION: STBC 0x004fbfe0 _$E316
// FUNCTION: STBC 0x004fbff0 _$E315
// FUNCTION: STBC 0x004fc000 _$E320
// FUNCTION: STBC 0x004fc010 _$E319
// FUNCTION: STBC 0x004fc020 _$E324
// FUNCTION: STBC 0x004fc030 _$E323
// FUNCTION: STBC 0x004fc040 _$E328
// FUNCTION: STBC 0x004fc050 _$E327
// FUNCTION: STBC 0x004fc060 _$E334
// FUNCTION: STBC 0x004fc070 _$E333
// FUNCTION: STBC 0x004fc080 _$E339
// FUNCTION: STBC 0x004fc090 _$E338
// FUNCTION: STBC 0x004fc0a0 _$E344
// FUNCTION: STBC 0x004fc0b0 _$E343
// FUNCTION: STBC 0x004fc0c0 _$E348
// FUNCTION: STBC 0x004fc0d0 _$E347
// FUNCTION: STBC 0x004fc0e0 _$E353
// FUNCTION: STBC 0x004fc0f0 _$E352
// FUNCTION: STBC 0x004fc100 _$E357
// FUNCTION: STBC 0x004fc110 _$E356
// FUNCTION: STBC 0x004fc150 _$E361
// FUNCTION: STBC 0x004fc160 _$E360
// FUNCTION: STBC 0x004fc170 _$E366
// FUNCTION: STBC 0x004fc180 _$E365
// FUNCTION: STBC 0x004fc190 _$E370
// FUNCTION: STBC 0x004fc1a0 _$E369
// FUNCTION: STBC 0x004fc1b0 _$E375
// FUNCTION: STBC 0x004fc1c0 _$E374
// FUNCTION: STBC 0x004fc1d0 _$E379
// FUNCTION: STBC 0x004fc1e0 _$E378
// FUNCTION: STBC 0x004fc1f0 _$E383
// FUNCTION: STBC 0x004fc200 _$E382
// FUNCTION: STBC 0x004fc210 _$E388
// FUNCTION: STBC 0x004fc220 _$E387
// FUNCTION: STBC 0x004fc230 _$E393
// FUNCTION: STBC 0x004fc240 _$E392
// FUNCTION: STBC 0x004fc250 _$E397
// FUNCTION: STBC 0x004fc260 _$E396
// FUNCTION: STBC 0x004fc270 _$E401
// FUNCTION: STBC 0x004fc280 _$E400
// FUNCTION: STBC 0x004fc290 _$E406
// FUNCTION: STBC 0x004fc2a0 _$E405
// FUNCTION: STBC 0x004fc2b0 _$E410
// FUNCTION: STBC 0x004fc2c0 _$E409
// FUNCTION: STBC 0x004fc2d0 _$E414
// FUNCTION: STBC 0x004fc2e0 _$E413
// FUNCTION: STBC 0x004fc2f0 _$E418
// FUNCTION: STBC 0x004fc300 _$E417
// FUNCTION: STBC 0x004fc310 _$E422
// FUNCTION: STBC 0x004fc320 _$E421
// FUNCTION: STBC 0x004fc330 _$E431
// FUNCTION: STBC 0x004fc340 _$E430
// FUNCTION: STBC 0x004fc350 _$E436
// FUNCTION: STBC 0x004fc360 _$E435
// FUNCTION: STBC 0x004fc370 _$E440
// FUNCTION: STBC 0x004fc380 _$E439
// FUNCTION: STBC 0x004fc390 _$E445
// FUNCTION: STBC 0x004fc3a0 _$E444
// FUNCTION: STBC 0x004fc3b0 _$E450
// FUNCTION: STBC 0x004fc3c0 _$E449
// FUNCTION: STBC 0x004fc3d0 _$E520
// FUNCTION: STBC 0x004fc3e0 _$E519
// FUNCTION: STBC 0x004fc3f0 _$E525
// FUNCTION: STBC 0x004fc400 _$E524
// FUNCTION: STBC 0x004fc410 _$E529
// FUNCTION: STBC 0x004fc420 _$E528

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004fb6d0 _$E596
// FUNCTION: STBC 0x004fb6e0 _$E592
// FUNCTION: STBC 0x004fb6f0 _$E595
// FUNCTION: STBC 0x004fb700 _$E593
// DATA: STBC 0x00986c38
TGEventHandlerTable BridgeWindow::classHandlers;

/*
================
BridgeWindow::Cast

The object as a BridgeWindow; NULL when it is none.
================
*/
// FUNCTION: STBC 0x004fb720
BridgeWindow *BridgeWindow::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_BRIDGE_WINDOW ) ) {
		return (BridgeWindow *)object;
	}
	return NULL;
}

/*
================
BridgeWindow::BridgeWindow
================
*/
// FUNCTION: STBC 0x004fb750
BridgeWindow::BridgeWindow( void ) : MainWindow( MWT_BRIDGE, 1.0f, 1.0f ) {
}

/*
================
BridgeWindow::Initialize

Lets the scripts build the bridge menus, then set up their handlers. The
error print runs whether or not a call failed.
================
*/
// FUNCTION: STBC 0x004fb870
void BridgeWindow::Initialize( void ) {
	PyObject *self = GetPythonInstance();
	// BUG: self is never released when building the menus fails
	if ( PyEmbed::CallFunction( "Bridge.BridgeMenus", "Initialize", "", NULL, "(O)", self ) != -1 ) {
		PyEmbed::CallFunction( "BridgeHandlers", "Initialize", "", NULL, "(O)", self );
		Py_DECREF( self );
	}
	PyErr_Print();
}

/*
================
BridgeWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x004fb8e0
void BridgeWindow::RegisterHandlerNames( void ) {
}

/*
================
BridgeWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x004fb8f0
void BridgeWindow::RegisterHandlers( void ) {
	AddPythonFuncHandlerForClass( &classHandlers, ET_MOUSE, "BridgeHandlers.HandleMouse" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_KEYBOARD, "BridgeHandlers.HandleKeyboard" );
}

/*
================
BridgeWindow::GotFocus

Renders the set the top window remembered (the bridge when there is
none), brings the subtitles to the front placed for the bridge, shows
the window and tells the scripts.
================
*/
// FUNCTION: STBC 0x004fb920
void BridgeWindow::GotFocus( bool layout ) {
	TopWindow *top = TopWindow::GetTopWindow();
	SetClass *set = top->GetLastRenderedSet();
	if ( set != NULL ) {
		g_kSetManager.MakeRenderedSet( set );
	} else {
		g_kSetManager.MakeRenderedSet( "bridge" );
	}
	top->SetLastRenderedSet( NULL );

	SubtitleWindow *subtitles = (SubtitleWindow *)top->FindMainWindow( MWT_SUBTITLE );
	if ( subtitles != NULL ) {
		MoveToFront( subtitles, true );
		subtitles->SetPositionForMode( SM_BRIDGE, false );
		SetVisible( layout );

		PyObject *self = GetPythonInstance();
		int status = PyEmbed::CallFunction( "BridgeHandlers", "GotFocus", "", NULL, "(Oi)", self, layout );
		Py_DECREF( self );
		if ( status == -1 ) {
			PyErr_Print();
		}
	}
}

/*
================
BridgeWindow::LostFocus

Hides the window and tells the scripts.
================
*/
// FUNCTION: STBC 0x004fb9f0
void BridgeWindow::LostFocus( bool layout ) {
	SetNotVisible( false );

	PyObject *self = GetPythonInstance();
	int status = PyEmbed::CallFunction( "BridgeHandlers", "LostFocus", "", NULL, "(Oi)", self, layout );
	Py_DECREF( self );
	if ( status == -1 ) {
		PyErr_Print();
	}
}
