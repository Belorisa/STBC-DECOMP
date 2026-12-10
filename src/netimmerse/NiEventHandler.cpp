// NiEventHandler.cpp -- the application framework's message loop

#include "NiRTLib.h"
#include "NiEventHandler.h"
#include "NiApplication.h"
#include "NiAppWindow.h"
#include "NiKeyboard.h"
#include "NiMouse.h"
#include "NiMain.h"
#include <ctype.h>

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007baf60 _$E41
// FUNCTION: STBC 0x007baf70 _$E92
// FUNCTION: STBC 0x007baf80 _$E45
// FUNCTION: STBC 0x007baf90 _$E49
// FUNCTION: STBC 0x007bafc0 _$E53
// FUNCTION: STBC 0x007bafd0 _$E57
// FUNCTION: STBC 0x007bafe0 _$E79
// FUNCTION: STBC 0x007baff0 _$E99
// FUNCTION: STBC 0x007bb000 _$E112
// FUNCTION: STBC 0x007bb010 _$E84
// FUNCTION: STBC 0x007bb020 _$E195
// FUNCTION: STBC 0x007bb030 _$E88
// FUNCTION: STBC 0x007bb040 _$E199
// FUNCTION: STBC 0x007bb050 _$E206
// FUNCTION: STBC 0x007bb060 _$E234
// FUNCTION: STBC 0x007bb070 _$E238
// FUNCTION: STBC 0x007bb080 _$E117
// FUNCTION: STBC 0x007bb090 _$E223
// FUNCTION: STBC 0x007bb0a0 _$E227
// FUNCTION: STBC 0x007bb0b0 _$E250
// FUNCTION: STBC 0x007bb0c0 _$E257
// FUNCTION: STBC 0x007bb0d0 _$E297
// FUNCTION: STBC 0x007bb0e0 _$E303
// FUNCTION: STBC 0x007bb0f0 _$E242
// FUNCTION: STBC 0x007bb100 _$E246
// FUNCTION: STBC 0x007bb110 _$E261
// FUNCTION: STBC 0x007bb120 _$E265
// FUNCTION: STBC 0x007bb130 _$E269
// FUNCTION: STBC 0x007bb140 _$E273
// FUNCTION: STBC 0x007bb150 _$E277
// FUNCTION: STBC 0x007bb160 _$E281
// FUNCTION: STBC 0x007bb170 _$E285
// FUNCTION: STBC 0x007bb180 _$E289
// FUNCTION: STBC 0x007bb190 _$E122
// FUNCTION: STBC 0x007bb1a0 _$E293
// FUNCTION: STBC 0x007bb1b0 _$E127
// FUNCTION: STBC 0x007bb1c0 _$E307
// FUNCTION: STBC 0x007bb1d0 _$E311
// FUNCTION: STBC 0x007bb1e0 _$E315
// FUNCTION: STBC 0x007bb1f0 _$E319
// FUNCTION: STBC 0x007bb200 _$E132
// FUNCTION: STBC 0x007bb210 _$E323
// FUNCTION: STBC 0x007bb220 _$E327
// FUNCTION: STBC 0x007bb230 _$E331
// FUNCTION: STBC 0x007bb240 _$E138
// FUNCTION: STBC 0x007bb250 _$E143
// FUNCTION: STBC 0x007bb260 _$E153
// FUNCTION: STBC 0x007bb270 _$E335
// FUNCTION: STBC 0x007bb280 _$E158
// FUNCTION: STBC 0x007bb290 _$E339
// FUNCTION: STBC 0x007bb2a0 _$E343
// FUNCTION: STBC 0x007bb2b0 _$E163
// FUNCTION: STBC 0x007bb2c0 _$E347
// FUNCTION: STBC 0x007bb2d0 _$E148
// FUNCTION: STBC 0x007bb2e0 _$E351
// FUNCTION: STBC 0x007bb2f0 _$E355
// FUNCTION: STBC 0x007bb300 _$E168
// FUNCTION: STBC 0x007bb310 _$E173
// FUNCTION: STBC 0x007bb320 _$E359
// FUNCTION: STBC 0x007bb330 _$E363
// FUNCTION: STBC 0x007bb340 _$E367
// FUNCTION: STBC 0x007bb350 _$E371
// FUNCTION: STBC 0x007bb360 _$E375
// FUNCTION: STBC 0x007bb370 _$E379
// FUNCTION: STBC 0x007bb380 _$E383
// FUNCTION: STBC 0x007bb390 _$E387
// FUNCTION: STBC 0x007bb3a0 _$E178
// FUNCTION: STBC 0x007bb3b0 _$E391
// FUNCTION: STBC 0x007bb3c0 _$E183
// FUNCTION: STBC 0x007bb3d0 _$E188

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bafa0 _$E399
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
// PARKED: tail merge: retail keeps WM_MOUSEMOVE's handled-return (test al; je; return 0) apart, this build cross-jumps it into WM_RBUTTONUP's shared copy like the other cases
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
