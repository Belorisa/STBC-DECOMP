/*
===============================================================================

	CinematicWindow.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "CinematicWindow.h"
#include "Game.h"
#include "PyEmbed.h"
#include "ReticleManagerWindow.h"
#include "SetManager.h"
#include "ShipClass.h"
#include "SubtitleWindow.h"
#include "TGEventHandlerTable.h"
#include "TGKeyboardEvent.h"
#include "TGMouseEvent.h"
#include "TopWindow.h"
#include "WarpEngineSubsystem.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004fe270 _$E544
// FUNCTION: STBC 0x004fe290 _$E543

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004fd540 _$E32
// FUNCTION: STBC 0x004fd550 _$E29
// FUNCTION: STBC 0x004fd560 _$E31
// FUNCTION: STBC 0x004fd570 _$E30
// FUNCTION: STBC 0x004fd580 _$E38
// FUNCTION: STBC 0x004fd590 _$E35
// FUNCTION: STBC 0x004fd5a0 _$E37
// FUNCTION: STBC 0x004fd5b0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004fd5c0 _$E68
// FUNCTION: STBC 0x004fd5d0 _$E67
// FUNCTION: STBC 0x004fd5e0 _$E72
// FUNCTION: STBC 0x004fd5f0 _$E71
// FUNCTION: STBC 0x004fd600 _$E76
// FUNCTION: STBC 0x004fd610 _$E75
// FUNCTION: STBC 0x004fd620 _$E80
// FUNCTION: STBC 0x004fd630 _$E79
// FUNCTION: STBC 0x004fd640 _$E84
// FUNCTION: STBC 0x004fd650 _$E83
// FUNCTION: STBC 0x004fd660 _$E88
// FUNCTION: STBC 0x004fd670 _$E87
// FUNCTION: STBC 0x004fd680 _$E110
// FUNCTION: STBC 0x004fd690 _$E109
// FUNCTION: STBC 0x004fda90 _$E117
// FUNCTION: STBC 0x004fdaa0 _$E116
// FUNCTION: STBC 0x004fdab0 _$E130
// FUNCTION: STBC 0x004fdac0 _$E129
// FUNCTION: STBC 0x004fdad0 _$E135
// FUNCTION: STBC 0x004fdae0 _$E134
// FUNCTION: STBC 0x004fdaf0 _$E142
// FUNCTION: STBC 0x004fdb00 _$E141
// FUNCTION: STBC 0x004fdb10 _$E146
// FUNCTION: STBC 0x004fdb20 _$E145
// FUNCTION: STBC 0x004fdb30 _$E150
// FUNCTION: STBC 0x004fdb40 _$E149
// FUNCTION: STBC 0x004fdb50 _$E157
// FUNCTION: STBC 0x004fdb60 _$E156
// FUNCTION: STBC 0x004fdb70 _$E167
// FUNCTION: STBC 0x004fdb80 _$E166
// FUNCTION: STBC 0x004fdb90 _$E171
// FUNCTION: STBC 0x004fdba0 _$E170
// FUNCTION: STBC 0x004fdbb0 _$E176
// FUNCTION: STBC 0x004fdbc0 _$E175
// FUNCTION: STBC 0x004fdbd0 _$E188
// FUNCTION: STBC 0x004fdbe0 _$E187
// FUNCTION: STBC 0x004fdbf0 _$E192
// FUNCTION: STBC 0x004fdc00 _$E191
// FUNCTION: STBC 0x004fdc10 _$E196
// FUNCTION: STBC 0x004fdc20 _$E195
// FUNCTION: STBC 0x004fdc30 _$E203
// FUNCTION: STBC 0x004fdc40 _$E202
// FUNCTION: STBC 0x004fdc50 _$E207
// FUNCTION: STBC 0x004fdc60 _$E206
// FUNCTION: STBC 0x004fdc70 _$E213
// FUNCTION: STBC 0x004fdc80 _$E212
// FUNCTION: STBC 0x004fdc90 _$E217
// FUNCTION: STBC 0x004fdca0 _$E216
// FUNCTION: STBC 0x004fdcb0 _$E221
// FUNCTION: STBC 0x004fdcc0 _$E220
// FUNCTION: STBC 0x004fdcd0 _$E225
// FUNCTION: STBC 0x004fdce0 _$E224
// FUNCTION: STBC 0x004fdcf0 _$E229
// FUNCTION: STBC 0x004fdd00 _$E228
// FUNCTION: STBC 0x004fdd10 _$E233
// FUNCTION: STBC 0x004fdd20 _$E232
// FUNCTION: STBC 0x004fdd30 _$E237
// FUNCTION: STBC 0x004fdd40 _$E236
// FUNCTION: STBC 0x004fdd50 _$E241
// FUNCTION: STBC 0x004fdd60 _$E240
// FUNCTION: STBC 0x004fdd70 _$E245
// FUNCTION: STBC 0x004fdd80 _$E244
// FUNCTION: STBC 0x004fdd90 _$E249
// FUNCTION: STBC 0x004fdda0 _$E248
// FUNCTION: STBC 0x004fddb0 _$E253
// FUNCTION: STBC 0x004fddc0 _$E252
// FUNCTION: STBC 0x004fddd0 _$E258
// FUNCTION: STBC 0x004fdde0 _$E257
// FUNCTION: STBC 0x004fddf0 _$E262
// FUNCTION: STBC 0x004fde00 _$E261
// FUNCTION: STBC 0x004fde10 _$E267
// FUNCTION: STBC 0x004fde20 _$E266
// FUNCTION: STBC 0x004fde30 _$E271
// FUNCTION: STBC 0x004fde40 _$E270
// FUNCTION: STBC 0x004fde50 _$E275
// FUNCTION: STBC 0x004fde60 _$E274
// FUNCTION: STBC 0x004fde70 _$E279
// FUNCTION: STBC 0x004fde80 _$E278
// FUNCTION: STBC 0x004fde90 _$E283
// FUNCTION: STBC 0x004fdea0 _$E282
// FUNCTION: STBC 0x004fdeb0 _$E288
// FUNCTION: STBC 0x004fdec0 _$E287
// FUNCTION: STBC 0x004fded0 _$E292
// FUNCTION: STBC 0x004fdee0 _$E291
// FUNCTION: STBC 0x004fdef0 _$E296
// FUNCTION: STBC 0x004fdf00 _$E295
// FUNCTION: STBC 0x004fdf10 _$E300
// FUNCTION: STBC 0x004fdf20 _$E299
// FUNCTION: STBC 0x004fdf30 _$E306
// FUNCTION: STBC 0x004fdf40 _$E305
// FUNCTION: STBC 0x004fdf50 _$E311
// FUNCTION: STBC 0x004fdf60 _$E310
// FUNCTION: STBC 0x004fdf70 _$E316
// FUNCTION: STBC 0x004fdf80 _$E315
// FUNCTION: STBC 0x004fdf90 _$E320
// FUNCTION: STBC 0x004fdfa0 _$E319
// FUNCTION: STBC 0x004fdfb0 _$E325
// FUNCTION: STBC 0x004fdfc0 _$E324
// FUNCTION: STBC 0x004fdfd0 _$E329
// FUNCTION: STBC 0x004fdfe0 _$E328
// FUNCTION: STBC 0x004fdff0 _$E333
// FUNCTION: STBC 0x004fe000 _$E332
// FUNCTION: STBC 0x004fe010 _$E338
// FUNCTION: STBC 0x004fe020 _$E337
// FUNCTION: STBC 0x004fe030 _$E342
// FUNCTION: STBC 0x004fe040 _$E341
// FUNCTION: STBC 0x004fe050 _$E347
// FUNCTION: STBC 0x004fe060 _$E346
// FUNCTION: STBC 0x004fe070 _$E351
// FUNCTION: STBC 0x004fe080 _$E350
// FUNCTION: STBC 0x004fe090 _$E355
// FUNCTION: STBC 0x004fe0a0 _$E354
// FUNCTION: STBC 0x004fe0b0 _$E360
// FUNCTION: STBC 0x004fe0c0 _$E359
// FUNCTION: STBC 0x004fe0d0 _$E365
// FUNCTION: STBC 0x004fe0e0 _$E364
// FUNCTION: STBC 0x004fe0f0 _$E369
// FUNCTION: STBC 0x004fe100 _$E368
// FUNCTION: STBC 0x004fe110 _$E373
// FUNCTION: STBC 0x004fe120 _$E372
// FUNCTION: STBC 0x004fe130 _$E377
// FUNCTION: STBC 0x004fe140 _$E376
// FUNCTION: STBC 0x004fe150 _$E381
// FUNCTION: STBC 0x004fe160 _$E380
// FUNCTION: STBC 0x004fe170 _$E385
// FUNCTION: STBC 0x004fe180 _$E384
// FUNCTION: STBC 0x004fe190 _$E389
// FUNCTION: STBC 0x004fe1a0 _$E388
// FUNCTION: STBC 0x004fe1b0 _$E393
// FUNCTION: STBC 0x004fe1c0 _$E392
// FUNCTION: STBC 0x004fe1d0 _$E397
// FUNCTION: STBC 0x004fe1e0 _$E396
// FUNCTION: STBC 0x004fe1f0 _$E402
// FUNCTION: STBC 0x004fe200 _$E401
// FUNCTION: STBC 0x004fe210 _$E406
// FUNCTION: STBC 0x004fe220 _$E405
// FUNCTION: STBC 0x004fe230 _$E411
// FUNCTION: STBC 0x004fe240 _$E410
// FUNCTION: STBC 0x004fe250 _$E416
// FUNCTION: STBC 0x004fe260 _$E415
// FUNCTION: STBC 0x004fe2a0 _$E519
// FUNCTION: STBC 0x004fe2b0 _$E518
// FUNCTION: STBC 0x004fe2c0 _$E524
// FUNCTION: STBC 0x004fe2d0 _$E523
// FUNCTION: STBC 0x004fe2e0 _$E528
// FUNCTION: STBC 0x004fe2f0 _$E527

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004fd6a0 _$E534
// FUNCTION: STBC 0x004fd6b0 _$E530
// FUNCTION: STBC 0x004fd6c0 _$E533
// FUNCTION: STBC 0x004fd6d0 _$E531
// DATA: STBC 0x00986e30
TGEventHandlerTable CinematicWindow::classHandlers;

/*
================
CinematicWindow::CinematicWindow

Hidden and interactive at first.
================
*/
// FUNCTION: STBC 0x004fd6f0
CinematicWindow::CinematicWindow( void ) : MainWindow( MWT_CINEMATIC, 1.0f, 1.0f ) {
	SetNotVisible();
	SetInteractive( true );
}

/*
================
CinematicWindow::GetObjType
================
*/
// FUNCTION: STBC 0x004fd750
int CinematicWindow::GetObjType( void ) {
	return CT_CINEMATIC_WINDOW;
}

/*
================
CinematicWindow::IsTypeOf
================
*/
// FUNCTION: STBC 0x004fd760
bool CinematicWindow::IsTypeOf( int type ) {
	if ( type == CT_CINEMATIC_WINDOW ) {
		return true;
	}
	return MainWindow::IsTypeOf( type );
}

/*
================
CinematicWindow::GetClassName
================
*/
// FUNCTION: STBC 0x004fd7c0
char *CinematicWindow::GetClassName( void ) {
	return "CinematicWindow";
}

/*
================
CinematicWindow::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x004fd7d0
char *CinematicWindow::GetSwigTypeName( void ) {
	return "_p_CinematicWindow";
}

/*
================
CinematicWindow::GetPythonClassName
================
*/
// FUNCTION: STBC 0x004fd7e0
char *CinematicWindow::GetPythonClassName( void ) {
	return "CinematicWindowPtr";
}

/*
================
CinematicWindow::GetClassHandlers
================
*/
// FUNCTION: STBC 0x004fd7f0
TGEventHandlerTable *CinematicWindow::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
CinematicWindow::SetInteractive

Sets or clears the window's interactive state flag.
================
*/
// FUNCTION: STBC 0x004fd840
void CinematicWindow::SetInteractive( bool interactive ) {
	if ( interactive ) {
		flags |= CINEMATICWINDOW_INTERACTIVE;
	} else {
		flags &= ~CINEMATICWINDOW_INTERACTIVE;
	}
}

/*
================
CinematicWindow::GotFocus

Renders the player's set, unless the ship is warping or the options or
console window has the focus; switches the player's camera to the
cinematic view, updates the reticles, places the subtitles for the
cinematic and shows the window.
================
*/
// FUNCTION: STBC 0x004fd870
void CinematicWindow::GotFocus( bool layout ) {
	TopWindow *top = TopWindow::GetTopWindow();
	TGUIObject::GotFocus( false );

	if ( Game::GetCurrentGame() != NULL ) {
		ShipClass *player = Game::GetCurrentGame()->GetPlayer();
		if ( player != NULL ) {
			SetClass *set = player->GetContainingSet();
			WarpEngineSubsystem *warpEngines = player->GetWarpEngineSubsystem();
			if ( set != NULL && ( warpEngines == NULL || warpEngines->GetWarpState() == WarpEngineSubsystem::WES_NOT_WARPING ) ) {
				MainWindow *options = top->FindMainWindow( MWT_OPTIONS );
				MainWindow *console = top->FindMainWindow( MWT_CONSOLE );
				if ( ( options == NULL || !options->IsInTrueFocusPath() ) && ( console == NULL || !console->IsInTrueFocusPath() ) ) {
					g_kSetManager.MakeRenderedSet( set );
				}
			}
		}
	}
	top->SetLastRenderedSet( NULL );

	PyEmbed::CallFunction( "Camera", "PlayerCameraAsCinematic", "", NULL, "()" );
	PyErr_Print();

	ReticleManagerWindow::GetReticleManagerWindow()->UpdateVisibility();

	SubtitleWindow *subtitles = (SubtitleWindow *)top->FindMainWindow( MWT_SUBTITLE );
	MoveToFront( subtitles, false );
	subtitles->SetPositionForMode( SM_CINEMATIC, false );
	SetVisible( layout );
}

/*
================
CinematicWindow::LostFocus

Hides the window, updates the reticles and places the subtitles for the
end of the cinematic.
================
*/
// FUNCTION: STBC 0x004fd970
void CinematicWindow::LostFocus( bool layout ) {
	TGUIObject::LostFocus( layout );
	SetNotVisible( layout );
	ReticleManagerWindow::GetReticleManagerWindow()->UpdateVisibility();
	SubtitleWindow *subtitles = (SubtitleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_SUBTITLE );
	subtitles->SetPositionForMode( SM_END_CINEMATIC, false );
}

/*
================
CinematicWindow::Initialize

Lets the scripts set up the cinematic interface.
================
*/
// FUNCTION: STBC 0x004fd9c0
void CinematicWindow::Initialize( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "CinematicInterfaceHandlers", "Initialize", "", NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
CinematicWindow::Update
================
*/
// FUNCTION: STBC 0x004fda00
void CinematicWindow::Update( float time ) {
}

/*
================
CinematicWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x004fda10
void CinematicWindow::RegisterHandlerNames( void ) {
}

/*
================
CinematicWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x004fda20
void CinematicWindow::RegisterHandlers( void ) {
	AddPythonFuncHandlerForClass( &classHandlers, ET_MOUSE, "CinematicInterfaceHandlers.HandleMouse" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_KEYBOARD, "CinematicInterfaceHandlers.HandleKeyboard" );
}

/*
================
CinematicWindow::Serialize
================
*/
// FUNCTION: STBC 0x004fda50
bool CinematicWindow::Serialize( TGStream *stream ) {
	if ( !MainWindow::Serialize( stream ) ) {
		return false;
	}
	return true;
}

/*
================
CinematicWindow::UnSerialize
================
*/
// FUNCTION: STBC 0x004fda70
bool CinematicWindow::UnSerialize( TGStream *stream ) {
	if ( !MainWindow::UnSerialize( stream ) ) {
		return false;
	}
	return true;
}
