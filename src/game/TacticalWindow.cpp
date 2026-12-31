/*
===============================================================================

	TacticalWindow.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "TacticalWindow.h"
#include "CameraObjectClass.h"
#include "Game.h"
#include "NiMatrix3.h"
#include "PyEmbed.h"
#include "ReticleManagerWindow.h"
#include "SetClass.h"
#include "SetManager.h"
#include "SubtitleWindow.h"
#include "TacticalControlWindow.h"
#include "TopWindow.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0050b7b0 _$E87
// FUNCTION: STBC 0x0050b7c0 _$E86
// FUNCTION: STBC 0x0050b7d0 _$E91
// FUNCTION: STBC 0x0050b7e0 _$E90
// FUNCTION: STBC 0x0050b7f0 _$E111
// FUNCTION: STBC 0x0050b800 _$E110
// FUNCTION: STBC 0x0050b810 _$E115
// FUNCTION: STBC 0x0050b820 _$E114
// FUNCTION: STBC 0x0050b830 _$E119
// FUNCTION: STBC 0x0050b840 _$E118
// FUNCTION: STBC 0x0050b850 _$E123
// FUNCTION: STBC 0x0050b860 _$E122
// FUNCTION: STBC 0x0050b870 _$E129
// FUNCTION: STBC 0x0050b880 _$E128
// FUNCTION: STBC 0x0050b890 _$E140
// FUNCTION: STBC 0x0050b8a0 _$E139
// FUNCTION: STBC 0x0050b8b0 _$E154
// FUNCTION: STBC 0x0050b8c0 _$E153
// FUNCTION: STBC 0x0050b8d0 _$E159
// FUNCTION: STBC 0x0050b8e0 _$E158
// FUNCTION: STBC 0x0050b8f0 _$E168
// FUNCTION: STBC 0x0050b900 _$E167
// FUNCTION: STBC 0x0050b910 _$E172
// FUNCTION: STBC 0x0050b920 _$E171
// FUNCTION: STBC 0x0050b930 _$E179
// FUNCTION: STBC 0x0050b940 _$E178
// FUNCTION: STBC 0x0050b950 _$E186
// FUNCTION: STBC 0x0050b960 _$E185
// FUNCTION: STBC 0x0050b970 _$E196
// FUNCTION: STBC 0x0050b980 _$E195
// FUNCTION: STBC 0x0050b990 _$E200
// FUNCTION: STBC 0x0050b9a0 _$E199
// FUNCTION: STBC 0x0050b9b0 _$E205
// FUNCTION: STBC 0x0050b9c0 _$E204
// FUNCTION: STBC 0x0050b9d0 _$E210
// FUNCTION: STBC 0x0050b9e0 _$E209
// FUNCTION: STBC 0x0050b9f0 _$E219
// FUNCTION: STBC 0x0050ba00 _$E218
// FUNCTION: STBC 0x0050ba10 _$E223
// FUNCTION: STBC 0x0050ba20 _$E222
// FUNCTION: STBC 0x0050ba30 _$E230
// FUNCTION: STBC 0x0050ba40 _$E229
// FUNCTION: STBC 0x0050ba50 _$E234
// FUNCTION: STBC 0x0050ba60 _$E233
// FUNCTION: STBC 0x0050ba70 _$E240
// FUNCTION: STBC 0x0050ba80 _$E239
// FUNCTION: STBC 0x0050ba90 _$E244
// FUNCTION: STBC 0x0050baa0 _$E243
// FUNCTION: STBC 0x0050bab0 _$E248
// FUNCTION: STBC 0x0050bac0 _$E247
// FUNCTION: STBC 0x0050bad0 _$E252
// FUNCTION: STBC 0x0050bae0 _$E251
// FUNCTION: STBC 0x0050baf0 _$E256
// FUNCTION: STBC 0x0050bb00 _$E255
// FUNCTION: STBC 0x0050bb10 _$E260
// FUNCTION: STBC 0x0050bb20 _$E259
// FUNCTION: STBC 0x0050bb30 _$E264
// FUNCTION: STBC 0x0050bb40 _$E263
// FUNCTION: STBC 0x0050bb50 _$E268
// FUNCTION: STBC 0x0050bb60 _$E267
// FUNCTION: STBC 0x0050bb70 _$E272
// FUNCTION: STBC 0x0050bb80 _$E271
// FUNCTION: STBC 0x0050bb90 _$E276
// FUNCTION: STBC 0x0050bba0 _$E275
// FUNCTION: STBC 0x0050bbb0 _$E281
// FUNCTION: STBC 0x0050bbc0 _$E280
// FUNCTION: STBC 0x0050bbd0 _$E286
// FUNCTION: STBC 0x0050bbe0 _$E285
// FUNCTION: STBC 0x0050bbf0 _$E290
// FUNCTION: STBC 0x0050bc00 _$E289
// FUNCTION: STBC 0x0050bc10 _$E295
// FUNCTION: STBC 0x0050bc20 _$E294
// FUNCTION: STBC 0x0050bc30 _$E299
// FUNCTION: STBC 0x0050bc40 _$E298
// FUNCTION: STBC 0x0050bc50 _$E303
// FUNCTION: STBC 0x0050bc60 _$E302
// FUNCTION: STBC 0x0050bc70 _$E307
// FUNCTION: STBC 0x0050bc80 _$E306
// FUNCTION: STBC 0x0050bc90 _$E311
// FUNCTION: STBC 0x0050bca0 _$E310
// FUNCTION: STBC 0x0050bcb0 _$E316
// FUNCTION: STBC 0x0050bcc0 _$E315
// FUNCTION: STBC 0x0050bcd0 _$E320
// FUNCTION: STBC 0x0050bce0 _$E319
// FUNCTION: STBC 0x0050bcf0 _$E324
// FUNCTION: STBC 0x0050bd00 _$E323
// FUNCTION: STBC 0x0050bd10 _$E328
// FUNCTION: STBC 0x0050bd20 _$E327
// FUNCTION: STBC 0x0050bd30 _$E334
// FUNCTION: STBC 0x0050bd40 _$E333
// FUNCTION: STBC 0x0050bd50 _$E339
// FUNCTION: STBC 0x0050bd60 _$E338
// FUNCTION: STBC 0x0050bd70 _$E344
// FUNCTION: STBC 0x0050bd80 _$E343
// FUNCTION: STBC 0x0050bd90 _$E348
// FUNCTION: STBC 0x0050bda0 _$E347
// FUNCTION: STBC 0x0050bdb0 _$E353
// FUNCTION: STBC 0x0050bdc0 _$E352
// FUNCTION: STBC 0x0050bdd0 _$E357
// FUNCTION: STBC 0x0050bde0 _$E356
// FUNCTION: STBC 0x0050bdf0 _$E361
// FUNCTION: STBC 0x0050be00 _$E360
// FUNCTION: STBC 0x0050be10 _$E366
// FUNCTION: STBC 0x0050be20 _$E365
// FUNCTION: STBC 0x0050be30 _$E370
// FUNCTION: STBC 0x0050be40 _$E369
// FUNCTION: STBC 0x0050be50 _$E375
// FUNCTION: STBC 0x0050be60 _$E374
// FUNCTION: STBC 0x0050bea0 _$E379
// FUNCTION: STBC 0x0050beb0 _$E378
// FUNCTION: STBC 0x0050bec0 _$E383
// FUNCTION: STBC 0x0050bed0 _$E382
// FUNCTION: STBC 0x0050bee0 _$E388
// FUNCTION: STBC 0x0050bef0 _$E387
// FUNCTION: STBC 0x0050bf00 _$E393
// FUNCTION: STBC 0x0050bf10 _$E392
// FUNCTION: STBC 0x0050bf20 _$E397
// FUNCTION: STBC 0x0050bf30 _$E396
// FUNCTION: STBC 0x0050bf40 _$E401
// FUNCTION: STBC 0x0050bf50 _$E400
// FUNCTION: STBC 0x0050bf60 _$E406
// FUNCTION: STBC 0x0050bf70 _$E405
// FUNCTION: STBC 0x0050bf80 _$E410
// FUNCTION: STBC 0x0050bf90 _$E409
// FUNCTION: STBC 0x0050bfa0 _$E414
// FUNCTION: STBC 0x0050bfb0 _$E413
// FUNCTION: STBC 0x0050bfc0 _$E418
// FUNCTION: STBC 0x0050bfd0 _$E417
// FUNCTION: STBC 0x0050bfe0 _$E422
// FUNCTION: STBC 0x0050bff0 _$E421
// FUNCTION: STBC 0x0050c000 _$E431
// FUNCTION: STBC 0x0050c010 _$E430
// FUNCTION: STBC 0x0050c020 _$E436
// FUNCTION: STBC 0x0050c030 _$E435
// FUNCTION: STBC 0x0050c040 _$E440
// FUNCTION: STBC 0x0050c050 _$E439
// FUNCTION: STBC 0x0050c060 _$E445
// FUNCTION: STBC 0x0050c070 _$E444
// FUNCTION: STBC 0x0050c080 _$E450
// FUNCTION: STBC 0x0050c090 _$E449
// FUNCTION: STBC 0x0050c0a0 _$E520
// FUNCTION: STBC 0x0050c0b0 _$E519
// FUNCTION: STBC 0x0050c0c0 _$E525
// FUNCTION: STBC 0x0050c0d0 _$E524
// FUNCTION: STBC 0x0050c0e0 _$E529
// FUNCTION: STBC 0x0050c0f0 _$E528

// The locale's ctype id initialiser and its exit-time destructor (<string>).
// FUNCTION: STBC 0x0050be90 _$E620
// FUNCTION: STBC 0x0050be70 _$E621

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0050b5d0 _$E33
// FUNCTION: STBC 0x0050b5f0 _$E34
// FUNCTION: STBC 0x0050b5e0 _$E35
// FUNCTION: STBC 0x0050b5c0 _$E36
// FUNCTION: STBC 0x0050b680 _$E39
// FUNCTION: STBC 0x0050b6a0 _$E40
// FUNCTION: STBC 0x0050b690 _$E41
// FUNCTION: STBC 0x0050b670 _$E42

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0050b220 _$E606
// FUNCTION: STBC 0x0050b240 _$E607
// FUNCTION: STBC 0x0050b230 _$E609
// FUNCTION: STBC 0x0050b210 _$E610

// DATA: STBC 0x00987688
TGEventHandlerTable TacticalWindow::classHandlers;

/*
================
TacticalWindow::Cast

The object as a TacticalWindow; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0050b260
TacticalWindow *TacticalWindow::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_TACTICAL_WINDOW ) ) {
		return (TacticalWindow *)object;
	}
	return NULL;
}

/*
================
TacticalWindow::TacticalWindow
================
*/
// FUNCTION: STBC 0x0050b290
TacticalWindow::TacticalWindow( void ) : MainWindow( MWT_TACTICAL, 1.0f, 1.0f ) {
}

/*
================
TacticalWindow::Initialize

Lets the scripts set up the tactical interface.
================
*/
// FUNCTION: STBC 0x0050b3a0
void TacticalWindow::Initialize( void ) {
	PyObject *self = GetPythonInstance();
	int status = PyEmbed::CallFunction( "TacticalInterfaceHandlers", "Initialize", "", NULL, "(O)", self );
	Py_DECREF( self );
	if ( status == -1 ) {
		PyErr_Print();
	}
}

/*
================
TacticalWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0050b3f0
void TacticalWindow::RegisterHandlerNames( void ) {
}

/*
================
TacticalWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0050b400
void TacticalWindow::RegisterHandlers( void ) {
	AddPythonFuncHandlerForClass( &classHandlers, ET_MOUSE, "TacticalInterfaceHandlers.HandleMouse" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_KEYBOARD, "TacticalInterfaceHandlers.HandleKeyboard" );
}

/*
================
TacticalWindow::GotFocus

Renders the set the top window remembered (the player's set when there is
none), places the subtitles for the tactical view, shows the window, tells
the scripts, and takes the tactical control window in as the focused
child: shown, with its first child, unless a cutscene is playing.
================
*/
// FUNCTION: STBC 0x0050b430
void TacticalWindow::GotFocus( bool layout ) {
	TopWindow *top = TopWindow::GetTopWindow();
	TGUIObject::GotFocus( false );

	if ( Game::GetCurrentGame() != NULL ) {
		SetClass *playerSet = Game::GetCurrentGame()->GetPlayerSet();
		SetClass *set = top->GetLastRenderedSet();
		if ( set != NULL ) {
			g_kSetManager.MakeRenderedSet( set );
		} else if ( playerSet != NULL ) {
			g_kSetManager.MakeRenderedSet( playerSet );
		}
		top->SetLastRenderedSet( NULL );
	}

	SubtitleWindow *subtitles = (SubtitleWindow *)top->FindMainWindow( MWT_SUBTITLE );
	if ( subtitles == NULL ) {
		return;
	}
	MoveToFront( subtitles, false );
	subtitles->SetPositionForMode( SM_TACTICAL, false );
	SetVisible( layout );

	PyObject *self = GetPythonInstance();
	int status = PyEmbed::CallFunction( "TacticalInterfaceHandlers", "GotFocus", "", NULL, "(Oi)", self, layout );
	Py_DECREF( self );
	if ( status == -1 ) {
		PyErr_Print();
	}

	ReticleManagerWindow *reticleManagerWindow = ReticleManagerWindow::GetReticleManagerWindow();
	if ( reticleManagerWindow == NULL ) {
		return;
	}
	reticleManagerWindow->FitArrowPanes();

	TacticalControlWindow *control = TacticalControlWindow::GetTacticalControlWindow();
	if ( control == NULL ) {
		return;
	}
	TGPane *controlParent = control->GetParent();
	if ( controlParent != NULL && controlParent != this ) {
		controlParent->RemoveChild( control, false );
	}
	if ( controlParent != this ) {
		AddChild( control, 0.0f, 0.0f, false );
	}
	if ( !top->IsCutsceneMode() ) {
		control->SetVisible( false );
		if ( control->GetFirstChild() != NULL ) {
			control->GetFirstChild()->SetVisible( false );
		}
	}
	if ( layout == true ) {
		control->Layout();
	}
	SetFocus( control, layout );
}

/*
================
TacticalWindow::LostFocus

Hides the window and tells the scripts.
================
*/
// FUNCTION: STBC 0x0050b600
void TacticalWindow::LostFocus( bool layout ) {
	TGUIObject::LostFocus( layout );
	SetNotVisible( layout );

	PyObject *self = GetPythonInstance();
	int status = PyEmbed::CallFunction( "TacticalInterfaceHandlers", "LostFocus", "", NULL, "(Oi)", self, layout );
	Py_DECREF( self );
	if ( status == -1 ) {
		PyErr_Print();
	}
}

/*
================
TacticalWindow::SpaceCameraRotation

Turns the rendered set's active camera with the mouse: sideways about its up
axis, up and down about its right axis.
================
*/
// FUNCTION: STBC 0x0050b6b0
void TacticalWindow::SpaceCameraRotation( void ) {
	// MATCH-PENDING: R17, the parentheses around the two conversions are shown only by the schedule
	// (retail multiplies after the axis is stored, 0x50B72E and 0x50B77A)
	int dx = g_kInputManager.GetMouseDeltaX();
	int dy = g_kInputManager.GetMouseDeltaY();
	if ( ( dx != 0 || dy != 0 ) && g_kSetManager.GetRenderedSet() != NULL ) {
		CameraObjectClass *camera = g_kSetManager.GetRenderedSet()->GetActiveCamera();
		if ( camera != NULL ) {
			if ( dx != 0 ) {
				NiMatrix3 rotation;
				NiPoint3 axis;
				axis = camera->GetWorldUp();
				rotation.MakeRotation( ( (float)dx ) * 0.00075f, axis );
				camera->Rotate( rotation );
			}
			if ( dy != 0 ) {
				NiMatrix3 rotation;
				NiPoint3 axis;
				axis = camera->GetWorldRight();
				rotation.MakeRotation( ( (float)dy ) * 0.00075f, axis );
				camera->Rotate( rotation );
			}
		}
	}
}
