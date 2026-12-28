// NiEventHandler.cpp -- the application framework's message loop

#include "NiRTLib.h"
#include "NiMain.h"
#include "NiEventHandler.h"
#include "NiApplication.h"
#include "NiAppWindow.h"
#include "NiKeyboard.h"
#include "NiMouse.h"
#include <ctype.h>

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007baf60 _$E53
// FUNCTION: STBC 0x007baf70 _$E57
// FUNCTION: STBC 0x007baf80 _$E61
// FUNCTION: STBC 0x007baf90 _$E65
// FUNCTION: STBC 0x007bafc0 _$E69
// FUNCTION: STBC 0x007bafd0 _$E73
// FUNCTION: STBC 0x007bafe0 _$E95
// FUNCTION: STBC 0x007baff0 _$E102
// FUNCTION: STBC 0x007bb000 _$E115
// FUNCTION: STBC 0x007bb010 _$E120
// FUNCTION: STBC 0x007bb020 _$E127
// FUNCTION: STBC 0x007bb030 _$E131
// FUNCTION: STBC 0x007bb040 _$E135
// FUNCTION: STBC 0x007bb050 _$E142
// FUNCTION: STBC 0x007bb060 _$E152
// FUNCTION: STBC 0x007bb070 _$E156
// FUNCTION: STBC 0x007bb080 _$E161
// FUNCTION: STBC 0x007bb090 _$E173
// FUNCTION: STBC 0x007bb0a0 _$E177
// FUNCTION: STBC 0x007bb0b0 _$E181
// FUNCTION: STBC 0x007bb0c0 _$E188
// FUNCTION: STBC 0x007bb0d0 _$E192
// FUNCTION: STBC 0x007bb0e0 _$E198
// FUNCTION: STBC 0x007bb0f0 _$E202
// FUNCTION: STBC 0x007bb100 _$E206
// FUNCTION: STBC 0x007bb110 _$E210
// FUNCTION: STBC 0x007bb120 _$E214
// FUNCTION: STBC 0x007bb130 _$E218
// FUNCTION: STBC 0x007bb140 _$E222
// FUNCTION: STBC 0x007bb150 _$E226
// FUNCTION: STBC 0x007bb160 _$E230
// FUNCTION: STBC 0x007bb170 _$E234
// FUNCTION: STBC 0x007bb180 _$E238
// FUNCTION: STBC 0x007bb190 _$E243
// FUNCTION: STBC 0x007bb1a0 _$E247
// FUNCTION: STBC 0x007bb1b0 _$E252
// FUNCTION: STBC 0x007bb1c0 _$E256
// FUNCTION: STBC 0x007bb1d0 _$E260
// FUNCTION: STBC 0x007bb1e0 _$E264
// FUNCTION: STBC 0x007bb1f0 _$E268
// FUNCTION: STBC 0x007bb200 _$E273
// FUNCTION: STBC 0x007bb210 _$E277
// FUNCTION: STBC 0x007bb220 _$E281
// FUNCTION: STBC 0x007bb230 _$E285
// FUNCTION: STBC 0x007bb240 _$E291
// FUNCTION: STBC 0x007bb250 _$E296
// FUNCTION: STBC 0x007bb260 _$E301
// FUNCTION: STBC 0x007bb270 _$E305
// FUNCTION: STBC 0x007bb280 _$E310
// FUNCTION: STBC 0x007bb290 _$E314
// FUNCTION: STBC 0x007bb2a0 _$E318
// FUNCTION: STBC 0x007bb2b0 _$E323
// FUNCTION: STBC 0x007bb2c0 _$E327
// FUNCTION: STBC 0x007bb2d0 _$E332
// FUNCTION: STBC 0x007bb2e0 _$E336
// FUNCTION: STBC 0x007bb2f0 _$E340
// FUNCTION: STBC 0x007bb300 _$E345
// FUNCTION: STBC 0x007bb310 _$E350
// FUNCTION: STBC 0x007bb320 _$E354
// FUNCTION: STBC 0x007bb330 _$E358
// FUNCTION: STBC 0x007bb340 _$E362
// FUNCTION: STBC 0x007bb350 _$E366
// FUNCTION: STBC 0x007bb360 _$E370
// FUNCTION: STBC 0x007bb370 _$E374
// FUNCTION: STBC 0x007bb380 _$E378
// FUNCTION: STBC 0x007bb390 _$E382
// FUNCTION: STBC 0x007bb3a0 _$E387
// FUNCTION: STBC 0x007bb3b0 _$E391
// FUNCTION: STBC 0x007bb3c0 _$E396
// FUNCTION: STBC 0x007bb3d0 _$E401

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bafa0 _$E415
// FUNCTION: STBC 0x007baf00 _$E17
// FUNCTION: STBC 0x007baf20 _$E15
// FUNCTION: STBC 0x007baf30 _$E23
// FUNCTION: STBC 0x007baf50 _$E21

/*
================
NiEventHandler::NiEventHandler
================
*/
// FUNCTION: STBC 0x7BA590
NiEventHandler::NiEventHandler() {
}

/*
================
NiEventHandler::MainLoop

Runs the application until WM_QUIT; the exit code is the message's wParam.
================
*/
// FUNCTION: STBC 0x7BA5A0
long NiEventHandler::MainLoop() {
	long exitCode;
	bool running;

	do {
		running = NiApplication::application->Process( &exitCode );
	} while ( running );
	return exitCode;
}

/*
================
NiEventHandler::QuitApplication

Destroys the main window, which ends the loop.
================
*/
// FUNCTION: STBC 0x7BA5C0
void NiEventHandler::QuitApplication() {
	PostMessage( NiApplication::application->GetWindowReference(), WM_DESTROY, 0, 0 );
}

/*
================
NiEventHandler::WinProc

Each message goes to an application slot; a slot that returns false leaves
the message to DefWindowProc. Keyboard and mouse messages first update the
keyboard and mouse state and gather the modifiers, whose high word comes
from slots 16 and 23. Messages without a case go to slot 31 whole.
================
*/
// FUNCTION: STBC 0x7BA5E0
LRESULT CALLBACK NiEventHandler::WinProc( HWND window, UINT message, WPARAM wParam, LPARAM lParam ) {
	NiApplication *app = NiApplication::application;
	if ( !app ) {
		return DefWindowProc( window, message, wParam, lParam );
	}

	switch ( message ) {
		case WM_CREATE:
			return app->OnWindowCreate( (LPCREATESTRUCT)lParam ) ? 0 : -1;

		case WM_DESTROY:
			app->OnWindowDestroy( 0, false );
			PostQuitMessage( 0 );
			return 0;

		case WM_MOVE:
			if ( app->OnWindowMove( LOWORD( lParam ), HIWORD( lParam ), 0 ) ) {
				return 0;
			}
			break;

		case WM_SIZE:
			if ( app->OnWindowResize( LOWORD( lParam ), HIWORD( lParam ), wParam, 0 ) ) {
				return 0;
			}
			break;

		case WM_PAINT: {
			PAINTSTRUCT paint;
			HDC dc = BeginPaint( window, &paint );
			if ( app->OnWindowDraw( dc ) ) {
				EndPaint( window, &paint );
				return 0;
			}
			EndPaint( window, &paint );
			break;
		}

		case WM_ERASEBKGND:
			// BUG: the window goes in as the device context (Gamebryo 1.1.2's
			// WinProc has the same HDC( hWnd ))
			if ( app->OnWindowErase( (HDC)window ) ) {
				return 0;
			}
			break;

		case WM_CHAR: {
			NiKeyboard *keyboard = app->GetKeyboard();
			char key = (char)wParam;
			if ( iscntrl( wParam & 0xFF ) ) {
				key = (char)keyboard->NiTranslateKeyCode( wParam );
			}
			long modifiers = keyboard->GetModifiers( lParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetKeyboardModifiers( &event ) << 16;
			if ( app->OnCharPress( key, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_KEYDOWN: {
			NiKeyboard *keyboard = app->GetKeyboard();
			long modifiers = keyboard->GetModifiers( lParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetKeyboardModifiers( &event ) << 16;
			NiKeyboard::KeyCode key = keyboard->NiTranslateKeyCode( wParam );
			keyboard->RecordKeyPress( key );
			if ( app->OnKeyPress( key, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_KEYUP: {
			NiKeyboard *keyboard = app->GetKeyboard();
			long modifiers = keyboard->GetModifiers( lParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetKeyboardModifiers( &event ) << 16;
			NiKeyboard::KeyCode key = keyboard->NiTranslateKeyCode( wParam );
			keyboard->RecordKeyRelease( key );
			if ( app->OnKeyRelease( key, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_SYSKEYDOWN: {
			NiKeyboard *keyboard = app->GetKeyboard();
			long modifiers = keyboard->GetModifiers( lParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = WM_SYSKEYDOWN;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetKeyboardModifiers( &event ) << 16;
			NiKeyboard::KeyCode key = keyboard->NiTranslateKeyCode( wParam );
			if ( !keyboard->KeyIsDown( NiKeyboard::KEY_MENU ) ) {
				keyboard->RecordKeyPress( key );
			}
			if ( app->OnSystemKeyPress( key, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_COMMAND:
			if ( app->OnCommand( HIWORD( wParam ), LOWORD( wParam ), (HWND)lParam ) ) {
				return 0;
			}
			break;

		case WM_SYSCHAR: {
			NiKeyboard *keyboard = app->GetKeyboard();
			char key = (char)wParam;
			if ( iscntrl( wParam & 0xFF ) ) {
				key = (char)keyboard->NiTranslateKeyCode( wParam );
			}
			long modifiers = keyboard->GetModifiers( lParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetKeyboardModifiers( &event ) << 16;
			if ( app->OnSystemCharPress( key, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_SYSKEYUP: {
			NiKeyboard *keyboard = app->GetKeyboard();
			long modifiers = keyboard->GetModifiers( lParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetKeyboardModifiers( &event ) << 16;
			NiKeyboard::KeyCode key = keyboard->NiTranslateKeyCode( wParam );
			keyboard->RecordKeyRelease( key );
			if ( app->OnSystemKeyRelease( key, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_LBUTTONDOWN: {
			NiMouse *mouse = app->GetMouse();
			long modifiers = mouse->GetModifiers( wParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = WM_LBUTTONDOWN;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetMouseModifiers( &event ) << 16;
			mouse->RecordButtonPress( NiMouse::NIM_LEFT );
			if ( app->OnMousePress( LOWORD( lParam ), HIWORD( lParam ), NiMouse::NIM_LEFT, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_LBUTTONUP: {
			NiMouse *mouse = app->GetMouse();
			long modifiers = mouse->GetModifiers( wParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = WM_LBUTTONUP;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetMouseModifiers( &event ) << 16;
			mouse->RecordButtonRelease( NiMouse::NIM_LEFT );
			if ( app->OnMouseRelease( LOWORD( lParam ), HIWORD( lParam ), NiMouse::NIM_LEFT, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_RBUTTONDOWN: {
			NiMouse *mouse = app->GetMouse();
			long modifiers = mouse->GetModifiers( wParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = WM_RBUTTONDOWN;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetMouseModifiers( &event ) << 16;
			mouse->RecordButtonPress( NiMouse::NIM_RIGHT );
			if ( app->OnMousePress( LOWORD( lParam ), HIWORD( lParam ), NiMouse::NIM_RIGHT, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_RBUTTONUP: {
			NiMouse *mouse = app->GetMouse();
			long modifiers = mouse->GetModifiers( wParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = WM_RBUTTONUP;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetMouseModifiers( &event ) << 16;
			mouse->RecordButtonRelease( NiMouse::NIM_RIGHT );
			if ( app->OnMouseRelease( LOWORD( lParam ), HIWORD( lParam ), NiMouse::NIM_RIGHT, modifiers ) ) {
				return 0;
			}
			break;
		}

		case WM_MOUSEMOVE: {
			long modifiers = app->GetMouse()->GetModifiers( wParam );
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			modifiers |= app->GetMouseModifiers( &event ) << 16;
			if ( app->OnMouseMove( LOWORD( lParam ), HIWORD( lParam ), modifiers ) ) {
				return 0;
			}
			break;
		}

		default: {
			NiEventRecord event;
			event.hWnd = window;
			event.uiMsg = message;
			event.wParam = wParam;
			event.lParam = lParam;
			if ( app->OnDefault( &event ) ) {
				return 0;
			}
			break;
		}
	}

	return DefWindowProc( window, message, wParam, lParam );
}
