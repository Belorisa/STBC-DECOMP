// NiGamePad.cpp -- the application framework's game pad

#include "NiRTLib.h"
#include "NiGamePad.h"
#include "NiMain.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bf000 _$E393
// FUNCTION: STBC 0x007bef70 _$E17
// FUNCTION: STBC 0x007bef90 _$E15
// FUNCTION: STBC 0x007befa0 _$E23
// FUNCTION: STBC 0x007befc0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007befd0 _$E37
// FUNCTION: STBC 0x007befe0 _$E41
// FUNCTION: STBC 0x007beff0 _$E45
// FUNCTION: STBC 0x007bf020 _$E49
// FUNCTION: STBC 0x007bf030 _$E53
// FUNCTION: STBC 0x007bf040 _$E57
// FUNCTION: STBC 0x007bf050 _$E79
// FUNCTION: STBC 0x007bf060 _$E86
// FUNCTION: STBC 0x007bf070 _$E99
// FUNCTION: STBC 0x007bf080 _$E104
// FUNCTION: STBC 0x007bf090 _$E191
// FUNCTION: STBC 0x007bf0a0 _$E195
// FUNCTION: STBC 0x007bf0b0 _$E199
// FUNCTION: STBC 0x007bf0c0 _$E206
// FUNCTION: STBC 0x007bf0d0 _$E228
// FUNCTION: STBC 0x007bf0e0 _$E232
// FUNCTION: STBC 0x007bf0f0 _$E109
// FUNCTION: STBC 0x007bf100 _$E217
// FUNCTION: STBC 0x007bf110 _$E221
// FUNCTION: STBC 0x007bf120 _$E244
// FUNCTION: STBC 0x007bf130 _$E251
// FUNCTION: STBC 0x007bf140 _$E291
// FUNCTION: STBC 0x007bf150 _$E297
// FUNCTION: STBC 0x007bf160 _$E236
// FUNCTION: STBC 0x007bf170 _$E240
// FUNCTION: STBC 0x007bf180 _$E255
// FUNCTION: STBC 0x007bf190 _$E259
// FUNCTION: STBC 0x007bf1a0 _$E263
// FUNCTION: STBC 0x007bf1b0 _$E267
// FUNCTION: STBC 0x007bf1c0 _$E271
// FUNCTION: STBC 0x007bf1d0 _$E275
// FUNCTION: STBC 0x007bf1e0 _$E279
// FUNCTION: STBC 0x007bf1f0 _$E283
// FUNCTION: STBC 0x007bf200 _$E114
// FUNCTION: STBC 0x007bf210 _$E287
// FUNCTION: STBC 0x007bf220 _$E119
// FUNCTION: STBC 0x007bf230 _$E301
// FUNCTION: STBC 0x007bf240 _$E305
// FUNCTION: STBC 0x007bf250 _$E309
// FUNCTION: STBC 0x007bf260 _$E313
// FUNCTION: STBC 0x007bf270 _$E128
// FUNCTION: STBC 0x007bf280 _$E317
// FUNCTION: STBC 0x007bf290 _$E321
// FUNCTION: STBC 0x007bf2a0 _$E325
// FUNCTION: STBC 0x007bf2b0 _$E134
// FUNCTION: STBC 0x007bf2c0 _$E139
// FUNCTION: STBC 0x007bf2d0 _$E149
// FUNCTION: STBC 0x007bf2e0 _$E329
// FUNCTION: STBC 0x007bf2f0 _$E154
// FUNCTION: STBC 0x007bf300 _$E333
// FUNCTION: STBC 0x007bf310 _$E337
// FUNCTION: STBC 0x007bf320 _$E159
// FUNCTION: STBC 0x007bf330 _$E341
// FUNCTION: STBC 0x007bf340 _$E144
// FUNCTION: STBC 0x007bf350 _$E345
// FUNCTION: STBC 0x007bf360 _$E349
// FUNCTION: STBC 0x007bf370 _$E164
// FUNCTION: STBC 0x007bf380 _$E169
// FUNCTION: STBC 0x007bf390 _$E353
// FUNCTION: STBC 0x007bf3a0 _$E357
// FUNCTION: STBC 0x007bf3b0 _$E361
// FUNCTION: STBC 0x007bf3c0 _$E365
// FUNCTION: STBC 0x007bf3d0 _$E369
// FUNCTION: STBC 0x007bf3e0 _$E373
// FUNCTION: STBC 0x007bf3f0 _$E377
// FUNCTION: STBC 0x007bf400 _$E381
// FUNCTION: STBC 0x007bf410 _$E174
// FUNCTION: STBC 0x007bf420 _$E385
// FUNCTION: STBC 0x007bf430 _$E179
// FUNCTION: STBC 0x007bf440 _$E184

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
