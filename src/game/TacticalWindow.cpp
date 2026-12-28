/*
===============================================================================

	TacticalWindow.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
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
#include "TGEventHandlerTable.h"
#include "TGInputManager.h"
#include "TGKeyboardEvent.h"
#include "TGMouseEvent.h"
#include "TopWindow.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0050b7b0 _$E68
// FUNCTION: STBC 0x0050b7c0 _$E67
// FUNCTION: STBC 0x0050b7d0 _$E72
// FUNCTION: STBC 0x0050b7e0 _$E71
// FUNCTION: STBC 0x0050b7f0 _$E76
// FUNCTION: STBC 0x0050b800 _$E75
// FUNCTION: STBC 0x0050b810 _$E80
// FUNCTION: STBC 0x0050b820 _$E79
// FUNCTION: STBC 0x0050b830 _$E84
// FUNCTION: STBC 0x0050b840 _$E83
// FUNCTION: STBC 0x0050b850 _$E88
// FUNCTION: STBC 0x0050b860 _$E87
// FUNCTION: STBC 0x0050b870 _$E110
// FUNCTION: STBC 0x0050b880 _$E109
// FUNCTION: STBC 0x0050b890 _$E117
// FUNCTION: STBC 0x0050b8a0 _$E116
// FUNCTION: STBC 0x0050b8b0 _$E130
// FUNCTION: STBC 0x0050b8c0 _$E129
// FUNCTION: STBC 0x0050b8d0 _$E135
// FUNCTION: STBC 0x0050b8e0 _$E134
// FUNCTION: STBC 0x0050b8f0 _$E142
// FUNCTION: STBC 0x0050b900 _$E141
// FUNCTION: STBC 0x0050b910 _$E146
// FUNCTION: STBC 0x0050b920 _$E145
// FUNCTION: STBC 0x0050b930 _$E150
// FUNCTION: STBC 0x0050b940 _$E149
// FUNCTION: STBC 0x0050b950 _$E157
// FUNCTION: STBC 0x0050b960 _$E156
// FUNCTION: STBC 0x0050b970 _$E167
// FUNCTION: STBC 0x0050b980 _$E166
// FUNCTION: STBC 0x0050b990 _$E171
// FUNCTION: STBC 0x0050b9a0 _$E170
// FUNCTION: STBC 0x0050b9b0 _$E176
// FUNCTION: STBC 0x0050b9c0 _$E175
// FUNCTION: STBC 0x0050b9d0 _$E188
// FUNCTION: STBC 0x0050b9e0 _$E187
// FUNCTION: STBC 0x0050b9f0 _$E192
// FUNCTION: STBC 0x0050ba00 _$E191
// FUNCTION: STBC 0x0050ba10 _$E196
// FUNCTION: STBC 0x0050ba20 _$E195
// FUNCTION: STBC 0x0050ba30 _$E203
// FUNCTION: STBC 0x0050ba40 _$E202
// FUNCTION: STBC 0x0050ba50 _$E207
// FUNCTION: STBC 0x0050ba60 _$E206
// FUNCTION: STBC 0x0050ba70 _$E213
// FUNCTION: STBC 0x0050ba80 _$E212
// FUNCTION: STBC 0x0050ba90 _$E217
// FUNCTION: STBC 0x0050baa0 _$E216
// FUNCTION: STBC 0x0050bab0 _$E221
// FUNCTION: STBC 0x0050bac0 _$E220
// FUNCTION: STBC 0x0050bad0 _$E225
// FUNCTION: STBC 0x0050bae0 _$E224
// FUNCTION: STBC 0x0050baf0 _$E229
// FUNCTION: STBC 0x0050bb00 _$E228
// FUNCTION: STBC 0x0050bb10 _$E233
// FUNCTION: STBC 0x0050bb20 _$E232
// FUNCTION: STBC 0x0050bb30 _$E237
// FUNCTION: STBC 0x0050bb40 _$E236
// FUNCTION: STBC 0x0050bb50 _$E241
// FUNCTION: STBC 0x0050bb60 _$E240
// FUNCTION: STBC 0x0050bb70 _$E245
// FUNCTION: STBC 0x0050bb80 _$E244
// FUNCTION: STBC 0x0050bb90 _$E249
// FUNCTION: STBC 0x0050bba0 _$E248
// FUNCTION: STBC 0x0050bbb0 _$E253
// FUNCTION: STBC 0x0050bbc0 _$E252
// FUNCTION: STBC 0x0050bbd0 _$E258
// FUNCTION: STBC 0x0050bbe0 _$E257
// FUNCTION: STBC 0x0050bbf0 _$E262
// FUNCTION: STBC 0x0050bc00 _$E261
// FUNCTION: STBC 0x0050bc10 _$E267
// FUNCTION: STBC 0x0050bc20 _$E266
// FUNCTION: STBC 0x0050bc30 _$E271
// FUNCTION: STBC 0x0050bc40 _$E270
// FUNCTION: STBC 0x0050bc50 _$E275
// FUNCTION: STBC 0x0050bc60 _$E274
// FUNCTION: STBC 0x0050bc70 _$E279
// FUNCTION: STBC 0x0050bc80 _$E278
// FUNCTION: STBC 0x0050bc90 _$E283
// FUNCTION: STBC 0x0050bca0 _$E282
// FUNCTION: STBC 0x0050bcb0 _$E288
// FUNCTION: STBC 0x0050bcc0 _$E287
// FUNCTION: STBC 0x0050bcd0 _$E292
// FUNCTION: STBC 0x0050bce0 _$E291
// FUNCTION: STBC 0x0050bcf0 _$E296
// FUNCTION: STBC 0x0050bd00 _$E295
// FUNCTION: STBC 0x0050bd10 _$E300
// FUNCTION: STBC 0x0050bd20 _$E299
// FUNCTION: STBC 0x0050bd30 _$E306
// FUNCTION: STBC 0x0050bd40 _$E305
// FUNCTION: STBC 0x0050bd50 _$E311
// FUNCTION: STBC 0x0050bd60 _$E310
// FUNCTION: STBC 0x0050bd70 _$E316
// FUNCTION: STBC 0x0050bd80 _$E315
// FUNCTION: STBC 0x0050bd90 _$E320
// FUNCTION: STBC 0x0050bda0 _$E319
// FUNCTION: STBC 0x0050bdb0 _$E325
// FUNCTION: STBC 0x0050bdc0 _$E324
// FUNCTION: STBC 0x0050bdd0 _$E329
// FUNCTION: STBC 0x0050bde0 _$E328
// FUNCTION: STBC 0x0050bdf0 _$E333
// FUNCTION: STBC 0x0050be00 _$E332
// FUNCTION: STBC 0x0050be10 _$E338
// FUNCTION: STBC 0x0050be20 _$E337
// FUNCTION: STBC 0x0050be30 _$E342
// FUNCTION: STBC 0x0050be40 _$E341
// FUNCTION: STBC 0x0050be50 _$E347
// FUNCTION: STBC 0x0050be60 _$E346
// FUNCTION: STBC 0x0050bea0 _$E351
// FUNCTION: STBC 0x0050beb0 _$E350
// FUNCTION: STBC 0x0050bec0 _$E355
// FUNCTION: STBC 0x0050bed0 _$E354
// FUNCTION: STBC 0x0050bee0 _$E360
// FUNCTION: STBC 0x0050bef0 _$E359
// FUNCTION: STBC 0x0050bf00 _$E365
// FUNCTION: STBC 0x0050bf10 _$E364
// FUNCTION: STBC 0x0050bf20 _$E369
// FUNCTION: STBC 0x0050bf30 _$E368
// FUNCTION: STBC 0x0050bf40 _$E373
// FUNCTION: STBC 0x0050bf50 _$E372
// FUNCTION: STBC 0x0050bf60 _$E377
// FUNCTION: STBC 0x0050bf70 _$E376
// FUNCTION: STBC 0x0050bf80 _$E381
// FUNCTION: STBC 0x0050bf90 _$E380
// FUNCTION: STBC 0x0050bfa0 _$E385
// FUNCTION: STBC 0x0050bfb0 _$E384
// FUNCTION: STBC 0x0050bfc0 _$E389
// FUNCTION: STBC 0x0050bfd0 _$E388
// FUNCTION: STBC 0x0050bfe0 _$E393
// FUNCTION: STBC 0x0050bff0 _$E392
// FUNCTION: STBC 0x0050c000 _$E397
// FUNCTION: STBC 0x0050c010 _$E396
// FUNCTION: STBC 0x0050c020 _$E402
// FUNCTION: STBC 0x0050c030 _$E401
// FUNCTION: STBC 0x0050c040 _$E406
// FUNCTION: STBC 0x0050c050 _$E405
// FUNCTION: STBC 0x0050c060 _$E411
// FUNCTION: STBC 0x0050c070 _$E410
// FUNCTION: STBC 0x0050c080 _$E416
// FUNCTION: STBC 0x0050c090 _$E415
// FUNCTION: STBC 0x0050c0a0 _$E502
// FUNCTION: STBC 0x0050c0b0 _$E501
// FUNCTION: STBC 0x0050c0c0 _$E507
// FUNCTION: STBC 0x0050c0d0 _$E506
// FUNCTION: STBC 0x0050c0e0 _$E511
// FUNCTION: STBC 0x0050c0f0 _$E510

// The locale's ctype id initialiser and its exit-time destructor (<string>).
// FUNCTION: STBC 0x0050be90 _$E524
// FUNCTION: STBC 0x0050be70 _$E525

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0050b5d0 _$E29
// FUNCTION: STBC 0x0050b5f0 _$E30
// FUNCTION: STBC 0x0050b5e0 _$E31
// FUNCTION: STBC 0x0050b5c0 _$E32
// FUNCTION: STBC 0x0050b680 _$E35
// FUNCTION: STBC 0x0050b6a0 _$E36
// FUNCTION: STBC 0x0050b690 _$E37
// FUNCTION: STBC 0x0050b670 _$E38

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0050b220 _$E513
// FUNCTION: STBC 0x0050b240 _$E514
// FUNCTION: STBC 0x0050b230 _$E516
// FUNCTION: STBC 0x0050b210 _$E517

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
TacticalWindow::GetObjType
================
*/
// FUNCTION: STBC 0x0050b2b0
int TacticalWindow::GetObjType( void ) {
	return CT_TACTICAL_WINDOW;
}

/*
================
TacticalWindow::IsTypeOf
================
*/
// FUNCTION: STBC 0x0050b2c0
bool TacticalWindow::IsTypeOf( int type ) {
	if ( type == CT_TACTICAL_WINDOW ) {
		return true;
	}
	return MainWindow::IsTypeOf( type );
}

/*
================
TacticalWindow::GetClassName
================
*/
// FUNCTION: STBC 0x0050b320
char *TacticalWindow::GetClassName( void ) {
	return "TacticalWindow";
}

/*
================
TacticalWindow::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x0050b330
char *TacticalWindow::GetSwigTypeName( void ) {
	return "_p_TacticalWindow";
}

/*
================
TacticalWindow::GetPythonClassName
================
*/
// FUNCTION: STBC 0x0050b340
char *TacticalWindow::GetPythonClassName( void ) {
	return "TacticalWindowPtr";
}

/*
================
TacticalWindow::GetClassHandlers
================
*/
// FUNCTION: STBC 0x0050b350
TGEventHandlerTable *TacticalWindow::GetClassHandlers( void ) {
	return &classHandlers;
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
