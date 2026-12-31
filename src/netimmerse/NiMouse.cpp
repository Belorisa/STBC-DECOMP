// NiMouse.cpp -- the application framework's mouse

#include "NiRTLib.h"
#include "NiMouse.h"
#include "NiMain.h"
#include "NiApplication.h"
#include "NiKeyboard.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bd190 _$E443
// FUNCTION: STBC 0x007bd110 _$E17
// FUNCTION: STBC 0x007bd130 _$E15
// FUNCTION: STBC 0x007bd140 _$E23
// FUNCTION: STBC 0x007bd160 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007bd170 _$E56
// FUNCTION: STBC 0x007bd180 _$E60
// FUNCTION: STBC 0x007bd1b0 _$E80
// FUNCTION: STBC 0x007bd1c0 _$E84
// FUNCTION: STBC 0x007bd1d0 _$E88
// FUNCTION: STBC 0x007bd1e0 _$E92
// FUNCTION: STBC 0x007bd1f0 _$E98
// FUNCTION: STBC 0x007bd200 _$E109
// FUNCTION: STBC 0x007bd210 _$E123
// FUNCTION: STBC 0x007bd220 _$E128
// FUNCTION: STBC 0x007bd230 _$E137
// FUNCTION: STBC 0x007bd240 _$E141
// FUNCTION: STBC 0x007bd250 _$E148
// FUNCTION: STBC 0x007bd260 _$E155
// FUNCTION: STBC 0x007bd270 _$E165
// FUNCTION: STBC 0x007bd280 _$E169
// FUNCTION: STBC 0x007bd290 _$E174
// FUNCTION: STBC 0x007bd2a0 _$E179
// FUNCTION: STBC 0x007bd2b0 _$E188
// FUNCTION: STBC 0x007bd2c0 _$E192
// FUNCTION: STBC 0x007bd2d0 _$E199
// FUNCTION: STBC 0x007bd2e0 _$E203
// FUNCTION: STBC 0x007bd2f0 _$E209
// FUNCTION: STBC 0x007bd300 _$E213
// FUNCTION: STBC 0x007bd310 _$E217
// FUNCTION: STBC 0x007bd320 _$E221
// FUNCTION: STBC 0x007bd330 _$E225
// FUNCTION: STBC 0x007bd340 _$E229
// FUNCTION: STBC 0x007bd350 _$E233
// FUNCTION: STBC 0x007bd360 _$E237
// FUNCTION: STBC 0x007bd370 _$E241
// FUNCTION: STBC 0x007bd380 _$E245
// FUNCTION: STBC 0x007bd390 _$E250
// FUNCTION: STBC 0x007bd3a0 _$E255
// FUNCTION: STBC 0x007bd3b0 _$E259
// FUNCTION: STBC 0x007bd3c0 _$E264
// FUNCTION: STBC 0x007bd3d0 _$E268
// FUNCTION: STBC 0x007bd3e0 _$E272
// FUNCTION: STBC 0x007bd3f0 _$E276
// FUNCTION: STBC 0x007bd400 _$E280
// FUNCTION: STBC 0x007bd410 _$E285
// FUNCTION: STBC 0x007bd420 _$E289
// FUNCTION: STBC 0x007bd430 _$E293
// FUNCTION: STBC 0x007bd440 _$E297
// FUNCTION: STBC 0x007bd450 _$E303
// FUNCTION: STBC 0x007bd460 _$E308
// FUNCTION: STBC 0x007bd470 _$E313
// FUNCTION: STBC 0x007bd480 _$E317
// FUNCTION: STBC 0x007bd490 _$E322
// FUNCTION: STBC 0x007bd4a0 _$E326
// FUNCTION: STBC 0x007bd4b0 _$E330
// FUNCTION: STBC 0x007bd4c0 _$E335
// FUNCTION: STBC 0x007bd4d0 _$E339
// FUNCTION: STBC 0x007bd4e0 _$E344
// FUNCTION: STBC 0x007bd4f0 _$E348
// FUNCTION: STBC 0x007bd500 _$E352
// FUNCTION: STBC 0x007bd510 _$E357
// FUNCTION: STBC 0x007bd520 _$E362
// FUNCTION: STBC 0x007bd530 _$E366
// FUNCTION: STBC 0x007bd540 _$E370
// FUNCTION: STBC 0x007bd550 _$E375
// FUNCTION: STBC 0x007bd560 _$E379
// FUNCTION: STBC 0x007bd570 _$E383
// FUNCTION: STBC 0x007bd580 _$E387
// FUNCTION: STBC 0x007bd590 _$E391
// FUNCTION: STBC 0x007bd5a0 _$E400
// FUNCTION: STBC 0x007bd5b0 _$E405
// FUNCTION: STBC 0x007bd5c0 _$E409
// FUNCTION: STBC 0x007bd5d0 _$E414
// FUNCTION: STBC 0x007bd5e0 _$E419

/*
================
NiMouse::NiMouse

No button is down.
================
*/
// FUNCTION: STBC 0x7BCF50
NiMouse::NiMouse() {
	buttonsDown[0] = false;
	buttonsDown[1] = false;
	buttonsDown[2] = false;
}

/*
================
NiMouse::GetModifiers
================
*/
// FUNCTION: STBC 0x7BCF60
long NiMouse::GetModifiers( unsigned int keyState ) {
	NiKeyboard *keyboard = NiApplication::application->GetKeyboard();
	long modifiers = 0;
	if ( keyState & MK_CONTROL ) {
		modifiers = 1;
	}
	if ( keyboard->KeyIsDown( NiKeyboard::KEY_MENU ) ) {
		modifiers |= 2;
	}
	if ( keyboard->KeyIsDown( NiKeyboard::KEY_LWIN ) || keyboard->KeyIsDown( NiKeyboard::KEY_RWIN ) ) {
		modifiers |= 4;
	}
	if ( keyState & MK_SHIFT ) {
		modifiers |= 8;
	}
	if ( keyState & MK_LBUTTON ) {
		modifiers |= 0x10;
	}
	if ( keyState & MK_RBUTTON ) {
		modifiers |= 0x20;
	}
	if ( keyState & MK_MBUTTON ) {
		modifiers |= 0x40;
	}
	return modifiers;
}

/*
================
NiMouse::ButtonIsDown
================
*/
// FUNCTION: STBC 0x7BCFD0
bool NiMouse::ButtonIsDown( Button button ) {
	if ( !button ) {
		return false;
	}
	return buttonsDown[button - 1];
}

/*
================
NiMouse::GetMouseLocation

The cursor relative to the window rectangle. Outside fullscreen the cursor
is taken in client coordinates but the rectangle stays in screen
coordinates (a quirk of the original).
================
*/
// FUNCTION: STBC 0x7BCFF0 ?GetMouseLocation@NiMouse@@QAEXPAM0PAUHWND__@@@Z
void NiMouse::GetMouseLocation( float *x, float *y, HWND window ) {
	POINT point;
	GetCursorPos( &point );
	RECT rect;
	GetWindowRect( window, &rect );
	if ( !NiApplication::application->GetFullscreen() ) {
		ScreenToClient( window, &point );
	}
	*x = (float)( point.x - rect.left ) / ( rect.right - rect.left );
	*y = 1.0f - (float)( point.y - rect.top ) / ( rect.bottom - rect.top );
}

/*
================
NiMouse::GetMouseLocation
================
*/
// FUNCTION: STBC 0x7BD090 ?GetMouseLocation@NiMouse@@QAEXPAH0PAUHWND__@@@Z
void NiMouse::GetMouseLocation( int *x, int *y, HWND window ) {
	POINT point;
	GetCursorPos( &point );
	if ( !NiApplication::application->GetFullscreen() ) {
		ScreenToClient( window, &point );
	}
	*x = point.x;
	*y = point.y;
}

/*
================
NiMouse::RecordButtonPress
================
*/
// FUNCTION: STBC 0x7BD0F0
void NiMouse::RecordButtonPress( Button button ) {
	buttonsDown[button - 1] = true;
}

/*
================
NiMouse::RecordButtonRelease
================
*/
// FUNCTION: STBC 0x7BD100
void NiMouse::RecordButtonRelease( Button button ) {
	buttonsDown[button - 1] = false;
}
