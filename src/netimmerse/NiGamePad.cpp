// NiGamePad.cpp -- the application framework's game pad

#include "NiRTLib.h"
#include "NiGamePad.h"
#include "NiMain.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bf000 _$E409
// FUNCTION: STBC 0x007bef70 _$E17
// FUNCTION: STBC 0x007bef90 _$E15
// FUNCTION: STBC 0x007befa0 _$E23
// FUNCTION: STBC 0x007befc0 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007befd0 _$E53
// FUNCTION: STBC 0x007befe0 _$E57
// FUNCTION: STBC 0x007beff0 _$E61
// FUNCTION: STBC 0x007bf020 _$E65
// FUNCTION: STBC 0x007bf030 _$E69
// FUNCTION: STBC 0x007bf040 _$E73
// FUNCTION: STBC 0x007bf050 _$E95
// FUNCTION: STBC 0x007bf060 _$E102
// FUNCTION: STBC 0x007bf070 _$E115
// FUNCTION: STBC 0x007bf080 _$E120
// FUNCTION: STBC 0x007bf090 _$E127
// FUNCTION: STBC 0x007bf0a0 _$E131
// FUNCTION: STBC 0x007bf0b0 _$E135
// FUNCTION: STBC 0x007bf0c0 _$E142
// FUNCTION: STBC 0x007bf0d0 _$E152
// FUNCTION: STBC 0x007bf0e0 _$E156
// FUNCTION: STBC 0x007bf0f0 _$E161
// FUNCTION: STBC 0x007bf100 _$E173
// FUNCTION: STBC 0x007bf110 _$E177
// FUNCTION: STBC 0x007bf120 _$E181
// FUNCTION: STBC 0x007bf130 _$E188
// FUNCTION: STBC 0x007bf140 _$E192
// FUNCTION: STBC 0x007bf150 _$E198
// FUNCTION: STBC 0x007bf160 _$E202
// FUNCTION: STBC 0x007bf170 _$E206
// FUNCTION: STBC 0x007bf180 _$E210
// FUNCTION: STBC 0x007bf190 _$E214
// FUNCTION: STBC 0x007bf1a0 _$E218
// FUNCTION: STBC 0x007bf1b0 _$E222
// FUNCTION: STBC 0x007bf1c0 _$E226
// FUNCTION: STBC 0x007bf1d0 _$E230
// FUNCTION: STBC 0x007bf1e0 _$E234
// FUNCTION: STBC 0x007bf1f0 _$E238
// FUNCTION: STBC 0x007bf200 _$E243
// FUNCTION: STBC 0x007bf210 _$E247
// FUNCTION: STBC 0x007bf220 _$E252
// FUNCTION: STBC 0x007bf230 _$E256
// FUNCTION: STBC 0x007bf240 _$E260
// FUNCTION: STBC 0x007bf250 _$E264
// FUNCTION: STBC 0x007bf260 _$E268
// FUNCTION: STBC 0x007bf270 _$E273
// FUNCTION: STBC 0x007bf280 _$E277
// FUNCTION: STBC 0x007bf290 _$E281
// FUNCTION: STBC 0x007bf2a0 _$E285
// FUNCTION: STBC 0x007bf2b0 _$E291
// FUNCTION: STBC 0x007bf2c0 _$E296
// FUNCTION: STBC 0x007bf2d0 _$E301
// FUNCTION: STBC 0x007bf2e0 _$E305
// FUNCTION: STBC 0x007bf2f0 _$E310
// FUNCTION: STBC 0x007bf300 _$E314
// FUNCTION: STBC 0x007bf310 _$E318
// FUNCTION: STBC 0x007bf320 _$E323
// FUNCTION: STBC 0x007bf330 _$E327
// FUNCTION: STBC 0x007bf340 _$E332
// FUNCTION: STBC 0x007bf350 _$E336
// FUNCTION: STBC 0x007bf360 _$E340
// FUNCTION: STBC 0x007bf370 _$E345
// FUNCTION: STBC 0x007bf380 _$E350
// FUNCTION: STBC 0x007bf390 _$E354
// FUNCTION: STBC 0x007bf3a0 _$E358
// FUNCTION: STBC 0x007bf3b0 _$E362
// FUNCTION: STBC 0x007bf3c0 _$E366
// FUNCTION: STBC 0x007bf3d0 _$E370
// FUNCTION: STBC 0x007bf3e0 _$E374
// FUNCTION: STBC 0x007bf3f0 _$E378
// FUNCTION: STBC 0x007bf400 _$E382
// FUNCTION: STBC 0x007bf410 _$E387
// FUNCTION: STBC 0x007bf420 _$E391
// FUNCTION: STBC 0x007bf430 _$E396
// FUNCTION: STBC 0x007bf440 _$E401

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
