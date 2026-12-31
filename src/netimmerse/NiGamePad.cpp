// NiGamePad.cpp -- the application framework's game pad

#include "NiRTLib.h"
#include "NiGamePad.h"
#include "NiApplication.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bf000 _$E443
// FUNCTION: STBC 0x007bef70 _$E17
// FUNCTION: STBC 0x007bef90 _$E15
// FUNCTION: STBC 0x007befa0 _$E23
// FUNCTION: STBC 0x007befc0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007befd0 _$E56
// FUNCTION: STBC 0x007befe0 _$E60
// FUNCTION: STBC 0x007beff0 _$E80
// FUNCTION: STBC 0x007bf020 _$E84
// FUNCTION: STBC 0x007bf030 _$E88
// FUNCTION: STBC 0x007bf040 _$E92
// FUNCTION: STBC 0x007bf050 _$E98
// FUNCTION: STBC 0x007bf060 _$E109
// FUNCTION: STBC 0x007bf070 _$E123
// FUNCTION: STBC 0x007bf080 _$E128
// FUNCTION: STBC 0x007bf090 _$E137
// FUNCTION: STBC 0x007bf0a0 _$E141
// FUNCTION: STBC 0x007bf0b0 _$E148
// FUNCTION: STBC 0x007bf0c0 _$E155
// FUNCTION: STBC 0x007bf0d0 _$E165
// FUNCTION: STBC 0x007bf0e0 _$E169
// FUNCTION: STBC 0x007bf0f0 _$E174
// FUNCTION: STBC 0x007bf100 _$E179
// FUNCTION: STBC 0x007bf110 _$E188
// FUNCTION: STBC 0x007bf120 _$E192
// FUNCTION: STBC 0x007bf130 _$E199
// FUNCTION: STBC 0x007bf140 _$E203
// FUNCTION: STBC 0x007bf150 _$E209
// FUNCTION: STBC 0x007bf160 _$E213
// FUNCTION: STBC 0x007bf170 _$E217
// FUNCTION: STBC 0x007bf180 _$E221
// FUNCTION: STBC 0x007bf190 _$E225
// FUNCTION: STBC 0x007bf1a0 _$E229
// FUNCTION: STBC 0x007bf1b0 _$E233
// FUNCTION: STBC 0x007bf1c0 _$E237
// FUNCTION: STBC 0x007bf1d0 _$E241
// FUNCTION: STBC 0x007bf1e0 _$E245
// FUNCTION: STBC 0x007bf1f0 _$E250
// FUNCTION: STBC 0x007bf200 _$E255
// FUNCTION: STBC 0x007bf210 _$E259
// FUNCTION: STBC 0x007bf220 _$E264
// FUNCTION: STBC 0x007bf230 _$E268
// FUNCTION: STBC 0x007bf240 _$E272
// FUNCTION: STBC 0x007bf250 _$E276
// FUNCTION: STBC 0x007bf260 _$E280
// FUNCTION: STBC 0x007bf270 _$E285
// FUNCTION: STBC 0x007bf280 _$E289
// FUNCTION: STBC 0x007bf290 _$E293
// FUNCTION: STBC 0x007bf2a0 _$E297
// FUNCTION: STBC 0x007bf2b0 _$E303
// FUNCTION: STBC 0x007bf2c0 _$E308
// FUNCTION: STBC 0x007bf2d0 _$E313
// FUNCTION: STBC 0x007bf2e0 _$E317
// FUNCTION: STBC 0x007bf2f0 _$E322
// FUNCTION: STBC 0x007bf300 _$E326
// FUNCTION: STBC 0x007bf310 _$E330
// FUNCTION: STBC 0x007bf320 _$E335
// FUNCTION: STBC 0x007bf330 _$E339
// FUNCTION: STBC 0x007bf340 _$E344
// FUNCTION: STBC 0x007bf350 _$E348
// FUNCTION: STBC 0x007bf360 _$E352
// FUNCTION: STBC 0x007bf370 _$E357
// FUNCTION: STBC 0x007bf380 _$E362
// FUNCTION: STBC 0x007bf390 _$E366
// FUNCTION: STBC 0x007bf3a0 _$E370
// FUNCTION: STBC 0x007bf3b0 _$E375
// FUNCTION: STBC 0x007bf3c0 _$E379
// FUNCTION: STBC 0x007bf3d0 _$E383
// FUNCTION: STBC 0x007bf3e0 _$E387
// FUNCTION: STBC 0x007bf3f0 _$E391
// FUNCTION: STBC 0x007bf400 _$E400
// FUNCTION: STBC 0x007bf410 _$E405
// FUNCTION: STBC 0x007bf420 _$E409
// FUNCTION: STBC 0x007bf430 _$E414
// FUNCTION: STBC 0x007bf440 _$E419

/*
================
NiGamePad::NiGamePad

Sixteen buttons, none down, and two centred sticks.
================
*/
// FUNCTION: STBC 0x7BECF0
NiGamePad::NiGamePad() {
	numButtons = 16;
	numSticks = 2;
	buttons = new PadButton *[numButtons];
	sticks = new PadAnalog *[numSticks];

	unsigned int i;
	for ( i = 0; i < numButtons; i++ ) {
		buttons[i] = new PadButton( 1 << i );
	}
	for ( i = 0; i < numSticks; i++ ) {
		sticks[i] = new PadAnalog;
	}
	unknown08 = 0;
	unknown04 = 0;
	lastProcessTime = 0.0f;
}

/*
================
NiGamePad::~NiGamePad
================
*/
// FUNCTION: STBC 0x7BEDA0
NiGamePad::~NiGamePad() {
	unsigned int i;

	if ( buttons ) {
		for ( i = 0; i < numButtons; i++ ) {
			delete buttons[i];
		}
		delete [] buttons;
	}
	if ( sticks ) {
		for ( i = 0; i < numSticks; i++ ) {
			delete sticks[i];
		}
		delete [] sticks;
	}
}

/*
================
NiGamePad::Open

Nothing in the game calls this or the queries after it; the linker kept
them. Their names are not known.
================
*/
// FUNCTION: STBC 0x7BEE10
bool NiGamePad::Open() {
	return false;
}

/*
================
NiGamePad::Close
================
*/
// FUNCTION: STBC 0x7BEE20
bool NiGamePad::Close() {
	return false;
}

/*
================
NiGamePad::NiTranslateButtonCode
================
*/
// FUNCTION: STBC 0x7BEE30
unsigned int NiGamePad::NiTranslateButtonCode( unsigned int ) {
	return 0;
}

/*
================
NiGamePad::GrabPadAnalog

The stick's axes, NULL outside the first four.
================
*/
// FUNCTION: STBC 0x7BEE40
NiGamePad::PadAnalog *NiGamePad::GrabPadAnalog( AnalogStick stick ) {
	PadAnalog *analog = 0;
	if ( stick > -1 && stick < 4 ) {
		analog = sticks[stick];
	}
	return analog;
}

/*
================
NiGamePad::GetModifiers
================
*/
// FUNCTION: STBC 0x7BEE60
long NiGamePad::GetModifiers( long ) {
	return 0;
}

/*
================
NiGamePad::SetButtonPressType

Sets the first word of the button and returns its old value; 0
for an index outside the sixteen buttons.
================
*/
// FUNCTION: STBC 0x7BEE70 ?SetButtonPressType@NiGamePad@@QAE?AW4PressType@1@W4Button@1@W421@@Z
NiGamePad::PressType NiGamePad::SetButtonPressType( Button button, PressType pressType ) {
	int old = 0;
	if ( button >= 0 && button <= 15 ) {
		PadButton *padButton = buttons[button];
		if ( padButton ) {
			old = padButton->pressType;
			padButton->pressType = pressType;
		}
	}
	return (PressType)old;
}

/*
================
NiGamePad::SetButtonPressType

Sets the first word of count buttons from first.
================
*/
// FUNCTION: STBC 0x7BEEA0 ?SetButtonPressType@NiGamePad@@QAEXW4PressType@1@W4Button@1@I@Z
void NiGamePad::SetButtonPressType( PressType pressType, Button first, unsigned int count ) {
	for ( int i = first; i < first + count; i++ ) {
		if ( i >= 0 && i <= 15 ) {
			PadButton *button = buttons[i];
			if ( button ) {
				button->pressType = pressType;
			}
		}
	}
}

/*
================
NiGamePad::ButtonIsDown

Whether the button is down; with a non-zero mask, a button
outside the mask reads as up.
================
*/
// FUNCTION: STBC 0x7BEEE0
bool NiGamePad::ButtonIsDown( Button button, long *mask ) {
	bool down = false;
	if ( button >= 0 && button <= 15 ) {
		PadButton *padButton = buttons[button];
		if ( padButton ) {
			if ( mask && *mask && !( padButton->modifiers & *mask ) ) {
				return false;
			}
			down = padButton->down;
		}
	}
	return down;
}

/*
================
NiGamePad::RecordButtonPress
================
*/
// FUNCTION: STBC 0x7BEF20
void NiGamePad::RecordButtonPress( Button ) {
}

/*
================
NiGamePad::RecordButtonRelease
================
*/
// FUNCTION: STBC 0x7BEF30
void NiGamePad::RecordButtonRelease( Button ) {
}

/*
================
NiGamePad::Process
================
*/
// FUNCTION: STBC 0x7BEF40
void NiGamePad::Process( float time ) {
	lastProcessTime = time;
}

/*
================
NiGamePad::IsAnalog
================
*/
// FUNCTION: STBC 0x7BEF50
bool NiGamePad::IsAnalog() {
	return false;
}

/*
================
NiGamePad::PollAnalogStick
================
*/
// FUNCTION: STBC 0x7BEF60
bool NiGamePad::PollAnalogStick( AnalogStick, unsigned char &, unsigned char & ) {
	return false;
}
