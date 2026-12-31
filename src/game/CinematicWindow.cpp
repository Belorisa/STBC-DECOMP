/*
===============================================================================

	CinematicWindow.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "CinematicWindow.h"
#include "Game.h"
#include "PyEmbed.h"
#include "ReticleManagerWindow.h"
#include "SetManager.h"
#include "ShipClass.h"
#include "SubtitleWindow.h"
#include "TopWindow.h"
#include "WarpEngineSubsystem.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004fe270 _$E639
// FUNCTION: STBC 0x004fe290 _$E638

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004fd540 _$E36
// FUNCTION: STBC 0x004fd550 _$E33
// FUNCTION: STBC 0x004fd560 _$E35
// FUNCTION: STBC 0x004fd570 _$E34
// FUNCTION: STBC 0x004fd580 _$E42
// FUNCTION: STBC 0x004fd590 _$E39
// FUNCTION: STBC 0x004fd5a0 _$E41
// FUNCTION: STBC 0x004fd5b0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004fd5c0 _$E87
// FUNCTION: STBC 0x004fd5d0 _$E86
// FUNCTION: STBC 0x004fd5e0 _$E91
// FUNCTION: STBC 0x004fd5f0 _$E90
// FUNCTION: STBC 0x004fd600 _$E111
// FUNCTION: STBC 0x004fd610 _$E110
// FUNCTION: STBC 0x004fd620 _$E115
// FUNCTION: STBC 0x004fd630 _$E114
// FUNCTION: STBC 0x004fd640 _$E119
// FUNCTION: STBC 0x004fd650 _$E118
// FUNCTION: STBC 0x004fd660 _$E123
// FUNCTION: STBC 0x004fd670 _$E122
// FUNCTION: STBC 0x004fd680 _$E129
// FUNCTION: STBC 0x004fd690 _$E128
// FUNCTION: STBC 0x004fda90 _$E140
// FUNCTION: STBC 0x004fdaa0 _$E139
// FUNCTION: STBC 0x004fdab0 _$E154
// FUNCTION: STBC 0x004fdac0 _$E153
// FUNCTION: STBC 0x004fdad0 _$E159
// FUNCTION: STBC 0x004fdae0 _$E158
// FUNCTION: STBC 0x004fdaf0 _$E168
// FUNCTION: STBC 0x004fdb00 _$E167
// FUNCTION: STBC 0x004fdb10 _$E172
// FUNCTION: STBC 0x004fdb20 _$E171
// FUNCTION: STBC 0x004fdb30 _$E179
// FUNCTION: STBC 0x004fdb40 _$E178
// FUNCTION: STBC 0x004fdb50 _$E186
// FUNCTION: STBC 0x004fdb60 _$E185
// FUNCTION: STBC 0x004fdb70 _$E196
// FUNCTION: STBC 0x004fdb80 _$E195
// FUNCTION: STBC 0x004fdb90 _$E200
// FUNCTION: STBC 0x004fdba0 _$E199
// FUNCTION: STBC 0x004fdbb0 _$E205
// FUNCTION: STBC 0x004fdbc0 _$E204
// FUNCTION: STBC 0x004fdbd0 _$E210
// FUNCTION: STBC 0x004fdbe0 _$E209
// FUNCTION: STBC 0x004fdbf0 _$E219
// FUNCTION: STBC 0x004fdc00 _$E218
// FUNCTION: STBC 0x004fdc10 _$E223
// FUNCTION: STBC 0x004fdc20 _$E222
// FUNCTION: STBC 0x004fdc30 _$E230
// FUNCTION: STBC 0x004fdc40 _$E229
// FUNCTION: STBC 0x004fdc50 _$E234
// FUNCTION: STBC 0x004fdc60 _$E233
// FUNCTION: STBC 0x004fdc70 _$E240
// FUNCTION: STBC 0x004fdc80 _$E239
// FUNCTION: STBC 0x004fdc90 _$E244
// FUNCTION: STBC 0x004fdca0 _$E243
// FUNCTION: STBC 0x004fdcb0 _$E248
// FUNCTION: STBC 0x004fdcc0 _$E247
// FUNCTION: STBC 0x004fdcd0 _$E252
// FUNCTION: STBC 0x004fdce0 _$E251
// FUNCTION: STBC 0x004fdcf0 _$E256
// FUNCTION: STBC 0x004fdd00 _$E255
// FUNCTION: STBC 0x004fdd10 _$E260
// FUNCTION: STBC 0x004fdd20 _$E259
// FUNCTION: STBC 0x004fdd30 _$E264
// FUNCTION: STBC 0x004fdd40 _$E263
// FUNCTION: STBC 0x004fdd50 _$E268
// FUNCTION: STBC 0x004fdd60 _$E267
// FUNCTION: STBC 0x004fdd70 _$E272
// FUNCTION: STBC 0x004fdd80 _$E271
// FUNCTION: STBC 0x004fdd90 _$E276
// FUNCTION: STBC 0x004fdda0 _$E275
// FUNCTION: STBC 0x004fddb0 _$E281
// FUNCTION: STBC 0x004fddc0 _$E280
// FUNCTION: STBC 0x004fddd0 _$E286
// FUNCTION: STBC 0x004fdde0 _$E285
// FUNCTION: STBC 0x004fddf0 _$E290
// FUNCTION: STBC 0x004fde00 _$E289
// FUNCTION: STBC 0x004fde10 _$E295
// FUNCTION: STBC 0x004fde20 _$E294
// FUNCTION: STBC 0x004fde30 _$E299
// FUNCTION: STBC 0x004fde40 _$E298
// FUNCTION: STBC 0x004fde50 _$E303
// FUNCTION: STBC 0x004fde60 _$E302
// FUNCTION: STBC 0x004fde70 _$E307
// FUNCTION: STBC 0x004fde80 _$E306
// FUNCTION: STBC 0x004fde90 _$E311
// FUNCTION: STBC 0x004fdea0 _$E310
// FUNCTION: STBC 0x004fdeb0 _$E316
// FUNCTION: STBC 0x004fdec0 _$E315
// FUNCTION: STBC 0x004fded0 _$E320
// FUNCTION: STBC 0x004fdee0 _$E319
// FUNCTION: STBC 0x004fdef0 _$E324
// FUNCTION: STBC 0x004fdf00 _$E323
// FUNCTION: STBC 0x004fdf10 _$E328
// FUNCTION: STBC 0x004fdf20 _$E327
// FUNCTION: STBC 0x004fdf30 _$E334
// FUNCTION: STBC 0x004fdf40 _$E333
// FUNCTION: STBC 0x004fdf50 _$E339
// FUNCTION: STBC 0x004fdf60 _$E338
// FUNCTION: STBC 0x004fdf70 _$E344
// FUNCTION: STBC 0x004fdf80 _$E343
// FUNCTION: STBC 0x004fdf90 _$E348
// FUNCTION: STBC 0x004fdfa0 _$E347
// FUNCTION: STBC 0x004fdfb0 _$E353
// FUNCTION: STBC 0x004fdfc0 _$E352
// FUNCTION: STBC 0x004fdfd0 _$E357
// FUNCTION: STBC 0x004fdfe0 _$E356
// FUNCTION: STBC 0x004fdff0 _$E361
// FUNCTION: STBC 0x004fe000 _$E360
// FUNCTION: STBC 0x004fe010 _$E366
// FUNCTION: STBC 0x004fe020 _$E365
// FUNCTION: STBC 0x004fe030 _$E370
// FUNCTION: STBC 0x004fe040 _$E369
// FUNCTION: STBC 0x004fe050 _$E375
// FUNCTION: STBC 0x004fe060 _$E374
// FUNCTION: STBC 0x004fe070 _$E379
// FUNCTION: STBC 0x004fe080 _$E378
// FUNCTION: STBC 0x004fe090 _$E383
// FUNCTION: STBC 0x004fe0a0 _$E382
// FUNCTION: STBC 0x004fe0b0 _$E388
// FUNCTION: STBC 0x004fe0c0 _$E387
// FUNCTION: STBC 0x004fe0d0 _$E393
// FUNCTION: STBC 0x004fe0e0 _$E392
// FUNCTION: STBC 0x004fe0f0 _$E397
// FUNCTION: STBC 0x004fe100 _$E396
// FUNCTION: STBC 0x004fe110 _$E401
// FUNCTION: STBC 0x004fe120 _$E400
// FUNCTION: STBC 0x004fe130 _$E406
// FUNCTION: STBC 0x004fe140 _$E405
// FUNCTION: STBC 0x004fe150 _$E410
// FUNCTION: STBC 0x004fe160 _$E409
// FUNCTION: STBC 0x004fe170 _$E414
// FUNCTION: STBC 0x004fe180 _$E413
// FUNCTION: STBC 0x004fe190 _$E418
// FUNCTION: STBC 0x004fe1a0 _$E417
// FUNCTION: STBC 0x004fe1b0 _$E422
// FUNCTION: STBC 0x004fe1c0 _$E421
// FUNCTION: STBC 0x004fe1d0 _$E431
// FUNCTION: STBC 0x004fe1e0 _$E430
// FUNCTION: STBC 0x004fe1f0 _$E436
// FUNCTION: STBC 0x004fe200 _$E435
// FUNCTION: STBC 0x004fe210 _$E440
// FUNCTION: STBC 0x004fe220 _$E439
// FUNCTION: STBC 0x004fe230 _$E445
// FUNCTION: STBC 0x004fe240 _$E444
// FUNCTION: STBC 0x004fe250 _$E450
// FUNCTION: STBC 0x004fe260 _$E449
// FUNCTION: STBC 0x004fe2a0 _$E520
// FUNCTION: STBC 0x004fe2b0 _$E519
// FUNCTION: STBC 0x004fe2c0 _$E525
// FUNCTION: STBC 0x004fe2d0 _$E524
// FUNCTION: STBC 0x004fe2e0 _$E529
// FUNCTION: STBC 0x004fe2f0 _$E528

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004fd6a0 _$E626
// FUNCTION: STBC 0x004fd6b0 _$E622
// FUNCTION: STBC 0x004fd6c0 _$E625
// FUNCTION: STBC 0x004fd6d0 _$E623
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
