// NiAppWindow.cpp -- the application framework's main window

// ahead of <iostream>: DamageTool.exe's numbers count this header's one static member before the
// stream initialisers, in this unit and NiKeyboard.cpp's alone
#include "NiAppWindow.h"
#include "NiRTLib.h"
#include <windows.h>
#include <commctrl.h>
#include "NiApplication.h"
#include <string.h>

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007be870 _$E57
// FUNCTION: STBC 0x007be880 _$E61
// FUNCTION: STBC 0x007be8b0 _$E81
// FUNCTION: STBC 0x007be8c0 _$E85
// FUNCTION: STBC 0x007be8d0 _$E89
// FUNCTION: STBC 0x007be8e0 _$E93
// FUNCTION: STBC 0x007be8f0 _$E99
// FUNCTION: STBC 0x007be900 _$E110
// FUNCTION: STBC 0x007be910 _$E124
// FUNCTION: STBC 0x007be920 _$E129
// FUNCTION: STBC 0x007be930 _$E138
// FUNCTION: STBC 0x007be940 _$E142
// FUNCTION: STBC 0x007be950 _$E149
// FUNCTION: STBC 0x007be960 _$E156
// FUNCTION: STBC 0x007be970 _$E166
// FUNCTION: STBC 0x007be980 _$E170
// FUNCTION: STBC 0x007be990 _$E175
// FUNCTION: STBC 0x007be9a0 _$E180
// FUNCTION: STBC 0x007be9b0 _$E189
// FUNCTION: STBC 0x007be9c0 _$E193
// FUNCTION: STBC 0x007be9d0 _$E200
// FUNCTION: STBC 0x007be9e0 _$E204
// FUNCTION: STBC 0x007be9f0 _$E210
// FUNCTION: STBC 0x007bea00 _$E214
// FUNCTION: STBC 0x007bea10 _$E218
// FUNCTION: STBC 0x007bea20 _$E222
// FUNCTION: STBC 0x007bea30 _$E226
// FUNCTION: STBC 0x007bea40 _$E230
// FUNCTION: STBC 0x007bea50 _$E234
// FUNCTION: STBC 0x007bea60 _$E238
// FUNCTION: STBC 0x007bea70 _$E242
// FUNCTION: STBC 0x007bea80 _$E246
// FUNCTION: STBC 0x007bea90 _$E251
// FUNCTION: STBC 0x007beaa0 _$E256
// FUNCTION: STBC 0x007beab0 _$E260
// FUNCTION: STBC 0x007beac0 _$E265
// FUNCTION: STBC 0x007bead0 _$E269
// FUNCTION: STBC 0x007beae0 _$E273
// FUNCTION: STBC 0x007beaf0 _$E277
// FUNCTION: STBC 0x007beb00 _$E281
// FUNCTION: STBC 0x007beb10 _$E286
// FUNCTION: STBC 0x007beb20 _$E290
// FUNCTION: STBC 0x007beb30 _$E294
// FUNCTION: STBC 0x007beb40 _$E298
// FUNCTION: STBC 0x007beb50 _$E304
// FUNCTION: STBC 0x007beb60 _$E309
// FUNCTION: STBC 0x007beb70 _$E314
// FUNCTION: STBC 0x007beb80 _$E318
// FUNCTION: STBC 0x007beb90 _$E323
// FUNCTION: STBC 0x007beba0 _$E327
// FUNCTION: STBC 0x007bebb0 _$E331
// FUNCTION: STBC 0x007bebc0 _$E336
// FUNCTION: STBC 0x007bebd0 _$E340
// FUNCTION: STBC 0x007bebe0 _$E345
// FUNCTION: STBC 0x007bebf0 _$E349
// FUNCTION: STBC 0x007bec00 _$E353
// FUNCTION: STBC 0x007bec10 _$E358
// FUNCTION: STBC 0x007bec20 _$E363
// FUNCTION: STBC 0x007bec30 _$E367
// FUNCTION: STBC 0x007bec40 _$E371
// FUNCTION: STBC 0x007bec50 _$E376
// FUNCTION: STBC 0x007bec60 _$E380
// FUNCTION: STBC 0x007bec70 _$E384
// FUNCTION: STBC 0x007bec80 _$E388
// FUNCTION: STBC 0x007bec90 _$E392
// FUNCTION: STBC 0x007beca0 _$E401
// FUNCTION: STBC 0x007becb0 _$E406
// FUNCTION: STBC 0x007becc0 _$E410
// FUNCTION: STBC 0x007becd0 _$E415
// FUNCTION: STBC 0x007bece0 _$E420

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007be890 _$E443
// FUNCTION: STBC 0x007be810 _$E18
// FUNCTION: STBC 0x007be830 _$E16
// FUNCTION: STBC 0x007be840 _$E24
// FUNCTION: STBC 0x007be860 _$E22

// DATA: STBC 0x9766AC
char NiAppWindow::windowClassName[] = "NetImmerse Application";

/*
================
NiAppWindow::NiAppWindow

Keeps a copy of the caption, windowClassName when none is given.
The window is created later.
================
*/
// FUNCTION: STBC 0x7BE270
NiAppWindow::NiAppWindow( const char *caption_, unsigned int width_, unsigned int height_,
						  unsigned int numStatusPanes_, unsigned long style_ ) {
	if ( caption_ && *caption_ ) {
		caption = new char[strlen( caption_ ) + 1];
		strcpy( caption, caption_ );
	} else {
		caption = new char[strlen( windowClassName ) + 1];
		strcpy( caption, windowClassName );
	}
	width = parentWidth = width_;
	height = parentHeight = height_;
	window = 0;
	renderWindow = 0;
	statusWindows = 0;
	style = style_;
	numStatusPanes = numStatusPanes_;
	statusBarCreated = false;
}

/*
================
NiAppWindow::~NiAppWindow

Takes the status bar down, shrinking the window by its height, and frees
the caption.
================
*/
// FUNCTION: STBC 0x7BE320
NiAppWindow::~NiAppWindow() {
	if ( statusBarCreated ) {
		if ( IsWindow( window ) ) {
			StatusWindowDestroy();
		}
		if ( statusWindows ) {
			delete [] statusWindows;
		}
	}
	delete [] caption;
	window = 0;
	renderWindow = 0;
}

/*
================
NiAppWindow::SetWindowCaption

Keeps a copy of the caption and shows it in the title bar (Gamebryo 1.1.2:
NiAppWindow::SetWindowCaption).
================
*/
// FUNCTION: STBC 0x7BE440
void NiAppWindow::SetWindowCaption( char *caption_ ) {
	delete [] caption;
	caption = new char[strlen( caption_ ) + 1];
	strcpy( caption, caption_ );
	SetWindowText( window, caption );
}

/*
================
NiAppWindow::StatusWindowCreate

A full screen has no status bar. Otherwise the bar is created along the
bottom of the window, which grows by its height.
================
*/
// FUNCTION: STBC 0x7BE4A0
void NiAppWindow::StatusWindowCreate() {
	if ( NiApplication::application->GetFullscreen() ) {
		numStatusPanes = 0;
	}
	if ( numStatusPanes && !statusBarCreated ) {
		INITCOMMONCONTROLSEX controls;
		controls.dwSize = sizeof( INITCOMMONCONTROLSEX );
		controls.dwICC = ICC_BAR_CLASSES;
		InitCommonControlsEx( &controls );
		SetStatusWindow( CreateWindowEx( 0, STATUSCLASSNAME, "", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, window, 0,
										 NiApplication::GetInstanceReference(), 0 ) );
		RECT statusRect;
		RECT windowRect;
		GetWindowRect( GetStatusWindow(), &statusRect );
		GetWindowRect( window, &windowRect );
		statusBarCreated = true;
		MoveWindow( window, windowRect.left, windowRect.top, windowRect.right - windowRect.left,
					windowRect.bottom - windowRect.top + ( statusRect.bottom - statusRect.top ), TRUE );
	}
}

/*
================
NiAppWindow::WriteToStatusWindow

Sets the text of a pane of the status bar and has the bar repaint, if the
bar is up.
================
*/
// FUNCTION: STBC 0x7BE5B0
void NiAppWindow::WriteToStatusWindow( unsigned int pane, char *text ) const {
	if ( pane < numStatusPanes && statusBarCreated ) {
		SendMessage( GetStatusWindow(), SB_SETTEXT, pane, (LPARAM)text );
		SendMessage( GetStatusWindow(), WM_PAINT, 0, 0 );
	}
}

/*
================
NiAppWindow::StatusWindowDestroy

Takes the status bar down and shrinks the window by its height.
================
*/
// FUNCTION: STBC 0x7BE620
void NiAppWindow::StatusWindowDestroy() {
	if ( numStatusPanes == 0 || !statusBarCreated ) {
		return;
	}
	RECT statusRect;
	RECT windowRect;
	GetWindowRect( GetStatusWindow(), &statusRect );
	GetWindowRect( window, &windowRect );
	DestroyWindow( GetStatusWindow() );
	SetStatusWindow( 0 );
	statusBarCreated = false;
	MoveWindow( window, windowRect.left, windowRect.top, windowRect.right - windowRect.left,
				windowRect.bottom - windowRect.top - ( statusRect.bottom - statusRect.top ), TRUE );
}

/*
================
NiAppWindow::CreateMainWindow

Sizes the window so that its client area is the size asked for, creates
it, the status bar and a child window over the client area, and shows it.
A full screen that is not Direct3D's takes a pop-up window and leaves the
child hidden.
================
*/
// FUNCTION: STBC 0x7BE6F0
HWND NiAppWindow::CreateMainWindow( int showCommand ) {
	RECT rect = { 0, 0, GetWidth(), GetHeight() };
	AdjustWindowRect( &rect, GetWindowStyle(), NiApplication::application->GetMenuID() );

	unsigned long childStyle = WS_CHILD;
	HWND mainWindow;
	if ( NiApplication::application->GetFullscreen() && NiApplication::application->GetRendererType() != RENDERER_DIRECT3D ) {
		mainWindow = CreateWindowEx( 0, windowClassName, GetWindowCaption(), WS_POPUP, 0, 0, rect.right - rect.left,
									 rect.bottom - rect.top, 0, 0, NiApplication::GetInstanceReference(), 0 );
	} else {
		childStyle = WS_CHILD | WS_VISIBLE;
		mainWindow = CreateWindowEx( 0, windowClassName, GetWindowCaption(), GetWindowStyle(), 0, 0, rect.right - rect.left,
									 rect.bottom - rect.top, 0, 0, NiApplication::GetInstanceReference(), 0 );
	}
	window = mainWindow;
	if ( numStatusPanes ) {
		StatusWindowCreate();
	}
	renderWindow = CreateWindowEx( 0, windowClassName, 0, childStyle, 0, 0, GetWidth(), GetHeight(), mainWindow, 0,
								NiApplication::GetInstanceReference(), 0 );
	ShowWindow( window, showCommand );
	UpdateWindow( window );
	return mainWindow;
}
