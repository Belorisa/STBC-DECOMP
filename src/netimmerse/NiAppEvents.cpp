// NiAppEvents.cpp -- NiApplication's event handlers, its message pump and its idle loop
//
// Gamebryo 1.1.2: NiAppEvents.cpp holds these handlers apart from NiApplication.cpp; retail
// keeps them in a unit of their own, after NiApplication's statics (0x7B8400).

#include "NiRTLib.h"
#include "NiApplication.h"
#include "NiAppWindow.h"
#include "NiFrameRate.h"
#include <commctrl.h>
#include "NiMain.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007b88c0 _$E17
// FUNCTION: STBC 0x007b88e0 _$E15
// FUNCTION: STBC 0x007b88f0 _$E23
// FUNCTION: STBC 0x007b8910 _$E21
// FUNCTION: STBC 0x007b8960 _$E398

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007b8920 _$E41
// FUNCTION: STBC 0x007b8930 _$E92
// FUNCTION: STBC 0x007b8940 _$E45
// FUNCTION: STBC 0x007b8950 _$E49
// FUNCTION: STBC 0x007b8980 _$E53
// FUNCTION: STBC 0x007b8990 _$E57
// FUNCTION: STBC 0x007b89a0 _$E79
// FUNCTION: STBC 0x007b89b0 _$E99
// FUNCTION: STBC 0x007b89c0 _$E112
// FUNCTION: STBC 0x007b89d0 _$E84
// FUNCTION: STBC 0x007b89e0 _$E195
// FUNCTION: STBC 0x007b89f0 _$E88
// FUNCTION: STBC 0x007b8a00 _$E199
// FUNCTION: STBC 0x007b8a10 _$E206
// FUNCTION: STBC 0x007b8a20 _$E233
// FUNCTION: STBC 0x007b8a30 _$E237
// FUNCTION: STBC 0x007b8a40 _$E117
// FUNCTION: STBC 0x007b8a50 _$E222
// FUNCTION: STBC 0x007b8a60 _$E226
// FUNCTION: STBC 0x007b8a70 _$E249
// FUNCTION: STBC 0x007b8a80 _$E256
// FUNCTION: STBC 0x007b8a90 _$E296
// FUNCTION: STBC 0x007b8aa0 _$E302
// FUNCTION: STBC 0x007b8ab0 _$E241
// FUNCTION: STBC 0x007b8ac0 _$E245
// FUNCTION: STBC 0x007b8ad0 _$E260
// FUNCTION: STBC 0x007b8ae0 _$E264
// FUNCTION: STBC 0x007b8af0 _$E268
// FUNCTION: STBC 0x007b8b00 _$E272
// FUNCTION: STBC 0x007b8b10 _$E276
// FUNCTION: STBC 0x007b8b20 _$E280
// FUNCTION: STBC 0x007b8b30 _$E284
// FUNCTION: STBC 0x007b8b40 _$E288
// FUNCTION: STBC 0x007b8b50 _$E122
// FUNCTION: STBC 0x007b8b60 _$E292
// FUNCTION: STBC 0x007b8b70 _$E127
// FUNCTION: STBC 0x007b8b80 _$E306
// FUNCTION: STBC 0x007b8b90 _$E310
// FUNCTION: STBC 0x007b8ba0 _$E314
// FUNCTION: STBC 0x007b8bb0 _$E318
// FUNCTION: STBC 0x007b8bc0 _$E132
// FUNCTION: STBC 0x007b8bd0 _$E322
// FUNCTION: STBC 0x007b8be0 _$E326
// FUNCTION: STBC 0x007b8bf0 _$E330
// FUNCTION: STBC 0x007b8c00 _$E138
// FUNCTION: STBC 0x007b8c10 _$E143
// FUNCTION: STBC 0x007b8c20 _$E153
// FUNCTION: STBC 0x007b8c30 _$E334
// FUNCTION: STBC 0x007b8c40 _$E158
// FUNCTION: STBC 0x007b8c50 _$E338
// FUNCTION: STBC 0x007b8c60 _$E342
// FUNCTION: STBC 0x007b8c70 _$E163
// FUNCTION: STBC 0x007b8c80 _$E346
// FUNCTION: STBC 0x007b8c90 _$E148
// FUNCTION: STBC 0x007b8ca0 _$E350
// FUNCTION: STBC 0x007b8cb0 _$E354
// FUNCTION: STBC 0x007b8cc0 _$E168
// FUNCTION: STBC 0x007b8cd0 _$E173
// FUNCTION: STBC 0x007b8ce0 _$E358
// FUNCTION: STBC 0x007b8cf0 _$E362
// FUNCTION: STBC 0x007b8d00 _$E366
// FUNCTION: STBC 0x007b8d10 _$E370
// FUNCTION: STBC 0x007b8d20 _$E374
// FUNCTION: STBC 0x007b8d30 _$E378
// FUNCTION: STBC 0x007b8d40 _$E382
// FUNCTION: STBC 0x007b8d50 _$E386
// FUNCTION: STBC 0x007b8d60 _$E178
// FUNCTION: STBC 0x007b8d70 _$E390
// FUNCTION: STBC 0x007b8d80 _$E183
// FUNCTION: STBC 0x007b8d90 _$E188

/*
================
NiApplication::OnHighLevelEvent
================
*/
// FUNCTION: STBC 0x7B8400
bool NiApplication::OnHighLevelEvent( unsigned int event ) {
	return false;
}

/*
================
NiApplication::OnOSEvent
================
*/
// FUNCTION: STBC 0x7B8410
bool NiApplication::OnOSEvent( unsigned int event ) {
	return false;
}

/*
================
NiApplication::OnDiskEvent
================
*/
// FUNCTION: STBC 0x7B8420
bool NiApplication::OnDiskEvent( unsigned int message ) {
	return false;
}

/*
================
NiApplication::OnCommand
================
*/
// FUNCTION: STBC 0x7B8430
bool NiApplication::OnCommand( unsigned int param1, unsigned int param2, unsigned int control ) {
	return false;
}

/*
================
NiApplication::OnWindowDraw
================
*/
// FUNCTION: STBC 0x7B8440
bool NiApplication::OnWindowDraw( HDC dc ) {
	return false;
}

/*
================
NiApplication::OnWindowErase
================
*/
// FUNCTION: STBC 0x7B8450
bool NiApplication::OnWindowErase( HWND window ) {
	return false;
}

/*
================
NiApplication::OnWindowActivate
================
*/
// FUNCTION: STBC 0x7B8460
bool NiApplication::OnWindowActivate( unsigned int drawContext, unsigned int activate ) {
	return false;
}

/*
================
NiApplication::OnWindowCreate

The window may be created.
================
*/
// FUNCTION: STBC 0x7B8470
bool NiApplication::OnWindowCreate( unsigned int createStruct ) {
	return true;
}

/*
================
NiApplication::OnWindowResize

Keeps the new client size, spreads the status bar's panes evenly over the
width, and fits the render window between the top and the status bar.
================
*/
// FUNCTION: STBC 0x7B8480
bool NiApplication::OnWindowResize( int width, int height, unsigned int sizeType, HWND window ) {
	RECT rect;

	appWindow->SetParentWidth( width );
	appWindow->SetParentHeight( height );

	unsigned int numPanes = appWindow->GetNumStatusPanes();
	if ( numPanes && appWindow->GetStatusBarCreated() ) {
		HWND statusWindow = appWindow->GetStatusWindow();
		SendMessage( statusWindow, WM_SIZE, sizeType, MAKELPARAM( width, height ) );

		GetClientRect( appWindow->GetWindow(), &rect );
		int *edges = new int[numPanes];
		for ( unsigned int i = 0; i < numPanes - 1; i++ ) {
			edges[i] = ( i + 1 ) * rect.right / numPanes;
		}
		edges[numPanes - 1] = rect.right;
		SendMessage( statusWindow, SB_SETPARTS, numPanes, (LPARAM)edges );
		SendMessage( statusWindow, WM_PAINT, 0, 0 );
		delete [] edges;
	}

	HWND renderWindow = appWindow->GetRenderWindow();
	if ( renderWindow ) {
		RECT client;
		GetClientRect( appWindow->GetWindow(), &client );
		int renderWidth = client.right - client.left;
		int renderHeight = client.bottom - client.top;
		if ( appWindow->GetStatusBarCreated() ) {
			RECT status;
			GetWindowRect( appWindow->GetStatusWindow(), &status );
			renderHeight -= status.bottom - status.top;
		}
		MoveWindow( renderWindow, 0, 0, renderWidth, renderHeight, FALSE );
		if ( appWindow->GetStatusBarCreated() ) {
			SendMessage( appWindow->GetStatusWindow(), WM_PAINT, 0, 0 );
		}

		GetWindowRect( renderWindow, &rect );
		appWindow->SetWidth( rect.right - rect.left );
		appWindow->SetHeight( rect.bottom - rect.top );
	}
	return true;
}

/*
================
NiApplication::OnWindowZoom
================
*/
// FUNCTION: STBC 0x7B8660
bool NiApplication::OnWindowZoom( unsigned int window, unsigned int zoomDir ) {
	return false;
}

/*
================
NiApplication::OnWindowDestroy

The renderer goes with the window.
================
*/
// FUNCTION: STBC 0x7B8670
bool NiApplication::OnWindowDestroy( HWND window, bool option ) {
	renderer = 0;
	return true;
}

/*
================
NiApplication::OnWindowMove
================
*/
// FUNCTION: STBC 0x7B86A0
bool NiApplication::OnWindowMove( unsigned int xPos, unsigned int yPos, unsigned int window ) {
	return false;
}

/*
================
NiApplication::GetKeyboardModifiers
================
*/
// FUNCTION: STBC 0x7B86B0
short NiApplication::GetKeyboardModifiers( NiEventRecord *event ) {
	return 0;
}

/*
================
NiApplication::OnSystemCharPress
================
*/
// FUNCTION: STBC 0x7B86C0
bool NiApplication::OnSystemCharPress( char key, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnSystemKeyPress
================
*/
// FUNCTION: STBC 0x7B86D0
bool NiApplication::OnSystemKeyPress( unsigned int key, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnSystemKeyRelease
================
*/
// FUNCTION: STBC 0x7B86E0
bool NiApplication::OnSystemKeyRelease( unsigned int key, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnCharPress
================
*/
// FUNCTION: STBC 0x7B86F0
bool NiApplication::OnCharPress( char key, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnKeyPress
================
*/
// FUNCTION: STBC 0x7B8700
bool NiApplication::OnKeyPress( unsigned int key, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnKeyRelease
================
*/
// FUNCTION: STBC 0x7B8710
bool NiApplication::OnKeyRelease( unsigned int key, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::GetMouseModifiers
================
*/
// FUNCTION: STBC 0x7B8720
short NiApplication::GetMouseModifiers( NiEventRecord *event ) {
	return 0;
}

/*
================
NiApplication::OnMousePress
================
*/
// FUNCTION: STBC 0x7B8730
bool NiApplication::OnMousePress( unsigned int x, unsigned int y, unsigned int button, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnMouseRelease
================
*/
// FUNCTION: STBC 0x7B8740
bool NiApplication::OnMouseRelease( unsigned int x, unsigned int y, unsigned int button, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnMouseMove
================
*/
// FUNCTION: STBC 0x7B8750
bool NiApplication::OnMouseMove( unsigned int x, unsigned int y, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::GetGamePadModifiers
================
*/
// FUNCTION: STBC 0x7B8760
unsigned short NiApplication::GetGamePadModifiers( unsigned int unknown ) {
	return 0;
}

/*
================
NiApplication::OnPadButtonPress
================
*/
// FUNCTION: STBC 0x7B8770
bool NiApplication::OnPadButtonPress( unsigned int button, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::OnPadButtonRelease
================
*/
// FUNCTION: STBC 0x7B8780
bool NiApplication::OnPadButtonRelease( unsigned int button, unsigned int modifiers ) {
	return false;
}

/*
================
NiApplication::Process

Handles one waiting message, or runs an idle frame when there is none.
It works on the instance pointer, not on this.

Quirk: after an idle frame exitCode takes the wParam of a message that
was never received.
================
*/
// FUNCTION: STBC 0x7B8790
bool NiApplication::Process( int &exitCode ) {
	MSG message;

	if ( PeekMessage( &message, NULL, 0, 0, PM_REMOVE ) ) {
		if ( message.message == WM_QUIT ) {
			return false;
		}
		if ( !TranslateAccelerator( application->appWindow->GetWindow(), accelerator, &message ) ) {
			TranslateMessage( &message );
			DispatchMessage( &message );
		}
	} else {
		application->OnIdle();
	}
	exitCode = message.wParam;
	return true;
}

/*
================
NiApplication::OnDefault

No message is handled by default (Gamebryo 1.1.2: NiApplication::OnDefault).
================
*/
// FUNCTION: STBC 0x7B8830
bool NiApplication::OnDefault( NiEventRecord *event ) {
	return false;
}

/*
================
NiApplication::OnIdle

Renders a frame once the frame period has passed: the overlay is updated,
the camera clears its port, draws and presents, and the status bar shows
the frame rate.
================
*/
// FUNCTION: STBC 0x7B8840
void NiApplication::OnIdle() {
	MeasureTime();
	if ( accumTime >= lastFrame + minFramePeriod ) {
		lastFrame = accumTime;
		if ( frameRateEnabled && frameRateDisplay ) {
			frameRateDisplay->TakeSample();
			frameRateDisplay->Update();
		}
		camera->Clear( 5 );
		camera->Click();
		camera->SwapBuffers();
		if ( appWindow->GetStatusBarCreated() && appWindow->GetNumStatusPanes() ) {
			DrawFrameRate();
		}
		clicks++;
	}
}
