/*
===============================================================================

	TGGamepad.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGGamepad.h"
#include "TGDirectInput7.h"
#include "TGSystemWrapperClass.h"
#include "NiMain.h"
#include "NiApplication.h"
#include "NiAppWindow.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00722410 _$E464
// FUNCTION: STBC 0x00722430 _$E463

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x007222b0 _$E36
// FUNCTION: STBC 0x007222c0 _$E33
// FUNCTION: STBC 0x007222d0 _$E35
// FUNCTION: STBC 0x007222e0 _$E34
// FUNCTION: STBC 0x007222f0 _$E42
// FUNCTION: STBC 0x00722300 _$E39
// FUNCTION: STBC 0x00722310 _$E41
// FUNCTION: STBC 0x00722320 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00722330 _$E77
// FUNCTION: STBC 0x00722340 _$E76
// FUNCTION: STBC 0x00722350 _$E81
// FUNCTION: STBC 0x00722360 _$E80
// FUNCTION: STBC 0x00722370 _$E101
// FUNCTION: STBC 0x00722380 _$E100
// FUNCTION: STBC 0x00722390 _$E105
// FUNCTION: STBC 0x007223a0 _$E104
// FUNCTION: STBC 0x007223b0 _$E109
// FUNCTION: STBC 0x007223c0 _$E108
// FUNCTION: STBC 0x007223d0 _$E113
// FUNCTION: STBC 0x007223e0 _$E112
// FUNCTION: STBC 0x007223f0 _$E119
// FUNCTION: STBC 0x00722400 _$E118
// FUNCTION: STBC 0x00722440 _$E130
// FUNCTION: STBC 0x00722450 _$E129
// FUNCTION: STBC 0x00722460 _$E144
// FUNCTION: STBC 0x00722470 _$E143
// FUNCTION: STBC 0x00722480 _$E149
// FUNCTION: STBC 0x00722490 _$E148
// FUNCTION: STBC 0x007224a0 _$E158
// FUNCTION: STBC 0x007224b0 _$E157
// FUNCTION: STBC 0x007224c0 _$E162
// FUNCTION: STBC 0x007224d0 _$E161
// FUNCTION: STBC 0x007224e0 _$E169
// FUNCTION: STBC 0x007224f0 _$E168
// FUNCTION: STBC 0x00722500 _$E176
// FUNCTION: STBC 0x00722510 _$E175
// FUNCTION: STBC 0x00722520 _$E186
// FUNCTION: STBC 0x00722530 _$E185
// FUNCTION: STBC 0x00722540 _$E190
// FUNCTION: STBC 0x00722550 _$E189
// FUNCTION: STBC 0x00722560 _$E195
// FUNCTION: STBC 0x00722570 _$E194
// FUNCTION: STBC 0x00722580 _$E200
// FUNCTION: STBC 0x00722590 _$E199
// FUNCTION: STBC 0x007225a0 _$E209
// FUNCTION: STBC 0x007225b0 _$E208
// FUNCTION: STBC 0x007225c0 _$E213
// FUNCTION: STBC 0x007225d0 _$E212
// FUNCTION: STBC 0x007225e0 _$E220
// FUNCTION: STBC 0x007225f0 _$E219
// FUNCTION: STBC 0x00722600 _$E224
// FUNCTION: STBC 0x00722610 _$E223
// FUNCTION: STBC 0x00722620 _$E230
// FUNCTION: STBC 0x00722630 _$E229
// FUNCTION: STBC 0x00722640 _$E234
// FUNCTION: STBC 0x00722650 _$E233
// FUNCTION: STBC 0x00722660 _$E238
// FUNCTION: STBC 0x00722670 _$E237
// FUNCTION: STBC 0x00722680 _$E242
// FUNCTION: STBC 0x00722690 _$E241
// FUNCTION: STBC 0x007226a0 _$E246
// FUNCTION: STBC 0x007226b0 _$E245
// FUNCTION: STBC 0x007226c0 _$E250
// FUNCTION: STBC 0x007226d0 _$E249
// FUNCTION: STBC 0x007226e0 _$E254
// FUNCTION: STBC 0x007226f0 _$E253
// FUNCTION: STBC 0x00722700 _$E258
// FUNCTION: STBC 0x00722710 _$E257
// FUNCTION: STBC 0x00722720 _$E262
// FUNCTION: STBC 0x00722730 _$E261
// FUNCTION: STBC 0x00722740 _$E266
// FUNCTION: STBC 0x00722750 _$E265
// FUNCTION: STBC 0x00722760 _$E271
// FUNCTION: STBC 0x00722770 _$E270
// FUNCTION: STBC 0x00722780 _$E276
// FUNCTION: STBC 0x00722790 _$E275
// FUNCTION: STBC 0x007227a0 _$E280
// FUNCTION: STBC 0x007227b0 _$E279
// FUNCTION: STBC 0x007227c0 _$E285
// FUNCTION: STBC 0x007227d0 _$E284
// FUNCTION: STBC 0x007227e0 _$E289
// FUNCTION: STBC 0x007227f0 _$E288
// FUNCTION: STBC 0x00722800 _$E293
// FUNCTION: STBC 0x00722810 _$E292
// FUNCTION: STBC 0x00722820 _$E297
// FUNCTION: STBC 0x00722830 _$E296
// FUNCTION: STBC 0x00722840 _$E301
// FUNCTION: STBC 0x00722850 _$E300
// FUNCTION: STBC 0x00722860 _$E306
// FUNCTION: STBC 0x00722870 _$E305
// FUNCTION: STBC 0x00722880 _$E310
// FUNCTION: STBC 0x00722890 _$E309
// FUNCTION: STBC 0x007228a0 _$E314
// FUNCTION: STBC 0x007228b0 _$E313
// FUNCTION: STBC 0x007228c0 _$E318
// FUNCTION: STBC 0x007228d0 _$E317
// FUNCTION: STBC 0x007228e0 _$E324
// FUNCTION: STBC 0x007228f0 _$E323
// FUNCTION: STBC 0x00722900 _$E329
// FUNCTION: STBC 0x00722910 _$E328
// FUNCTION: STBC 0x00722920 _$E334
// FUNCTION: STBC 0x00722930 _$E333
// FUNCTION: STBC 0x00722940 _$E338
// FUNCTION: STBC 0x00722950 _$E337
// FUNCTION: STBC 0x00722960 _$E343
// FUNCTION: STBC 0x00722970 _$E342
// FUNCTION: STBC 0x00722980 _$E347
// FUNCTION: STBC 0x00722990 _$E346
// FUNCTION: STBC 0x007229a0 _$E351
// FUNCTION: STBC 0x007229b0 _$E350
// FUNCTION: STBC 0x007229c0 _$E356
// FUNCTION: STBC 0x007229d0 _$E355
// FUNCTION: STBC 0x007229e0 _$E360
// FUNCTION: STBC 0x007229f0 _$E359
// FUNCTION: STBC 0x00722a00 _$E365
// FUNCTION: STBC 0x00722a10 _$E364
// FUNCTION: STBC 0x00722a20 _$E369
// FUNCTION: STBC 0x00722a30 _$E368
// FUNCTION: STBC 0x00722a40 _$E373
// FUNCTION: STBC 0x00722a50 _$E372
// FUNCTION: STBC 0x00722a60 _$E378
// FUNCTION: STBC 0x00722a70 _$E377
// FUNCTION: STBC 0x00722a80 _$E383
// FUNCTION: STBC 0x00722a90 _$E382
// FUNCTION: STBC 0x00722aa0 _$E387
// FUNCTION: STBC 0x00722ab0 _$E386
// FUNCTION: STBC 0x00722ac0 _$E391
// FUNCTION: STBC 0x00722ad0 _$E390
// FUNCTION: STBC 0x00722ae0 _$E396
// FUNCTION: STBC 0x00722af0 _$E395
// FUNCTION: STBC 0x00722b00 _$E400
// FUNCTION: STBC 0x00722b10 _$E399
// FUNCTION: STBC 0x00722b20 _$E404
// FUNCTION: STBC 0x00722b30 _$E403
// FUNCTION: STBC 0x00722b40 _$E408
// FUNCTION: STBC 0x00722b50 _$E407
// FUNCTION: STBC 0x00722b60 _$E412
// FUNCTION: STBC 0x00722b70 _$E411
// FUNCTION: STBC 0x00722b80 _$E421
// FUNCTION: STBC 0x00722b90 _$E420
// FUNCTION: STBC 0x00722ba0 _$E426
// FUNCTION: STBC 0x00722bb0 _$E425
// FUNCTION: STBC 0x00722bc0 _$E430
// FUNCTION: STBC 0x00722bd0 _$E429
// FUNCTION: STBC 0x00722be0 _$E435
// FUNCTION: STBC 0x00722bf0 _$E434
// FUNCTION: STBC 0x00722c00 _$E440
// FUNCTION: STBC 0x00722c10 _$E439

// DATA: STBC 0x0099cbf0
TGGamepad::JoystickList TGGamepad::joysticks;

// DATA: STBC 0x0099cc3c
int TGGamepad::refCount;

/*
================
TGGamepad::TGGamepad

Takes the index's joystick, if there is one: each axis it has is scaled to
GAMEPAD_AXIS_MINIMUM to GAMEPAD_AXIS_MAXIMUM, and the device is acquired.
================
*/
// FUNCTION: STBC 0x00721d50
TGGamepad::TGGamepad( NiApplication *application, int index ) {
	if ( refCount == 0 ) {
		EnumerateDevices( application );
	}
	refCount++;
	memset( &state, 0, sizeof( state ) );

	IDirectInputDevice2A *joystick = joysticks.devices[index];
	device = joystick;
	if ( joystick == NULL ) {
		return;
	}

	DIPROPRANGE range;
	range.diph.dwSize = sizeof( DIPROPRANGE );
	range.diph.dwHeaderSize = sizeof( DIPROPHEADER );
	range.diph.dwObj = DIJOFS_X;
	range.diph.dwHow = DIPH_BYOFFSET;
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_X );
		state.minimums[GAMEPAD_AXIS_X] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_X] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_Y;
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_Y );
		state.minimums[GAMEPAD_AXIS_Y] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_Y] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_Z;
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_Z );
		state.minimums[GAMEPAD_AXIS_Z] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_Z] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_RX;
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_RX );
		state.minimums[GAMEPAD_AXIS_RX] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_RX] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_RY;
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_RY );
		state.minimums[GAMEPAD_AXIS_RY] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_RY] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_RZ;
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_RZ );
		state.minimums[GAMEPAD_AXIS_RZ] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_RZ] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_SLIDER( 0 );
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_SLIDER0 );
		state.minimums[GAMEPAD_AXIS_SLIDER0] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_SLIDER0] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}
	range.diph.dwObj = DIJOFS_SLIDER( 1 );
	if ( SUCCEEDED( joystick->GetProperty( DIPROP_RANGE, &range.diph ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_SLIDER1 );
		state.minimums[GAMEPAD_AXIS_SLIDER1] = range.lMin = GAMEPAD_AXIS_MINIMUM;
		state.maximums[GAMEPAD_AXIS_SLIDER1] = range.lMax = GAMEPAD_AXIS_MAXIMUM;
		joystick->SetProperty( DIPROP_RANGE, &range.diph );
	}

	DIDEVICEOBJECTINSTANCE pov;
	pov.dwSize = sizeof( DIDEVICEOBJECTINSTANCE );
	if ( SUCCEEDED( joystick->GetObjectInfo( &pov, DIJOFS_POV( 0 ), DIPH_BYOFFSET ) ) ) {
		state.axes |= GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_POV );
		state.minimums[GAMEPAD_AXIS_POV] = 0;
		state.maximums[GAMEPAD_AXIS_POV] = GAMEPAD_POV_MAXIMUM;
	} else {
		state.minimums[GAMEPAD_AXIS_POV] = 0;
		state.maximums[GAMEPAD_AXIS_POV] = 0;
	}
	joystick->Acquire();
}

/*
================
TGGamepad::~TGGamepad
================
*/
// FUNCTION: STBC 0x00722020
TGGamepad::~TGGamepad( void ) {
	if ( refCount == 1 ) {
		ReleaseDevices();
	}
	refCount--;
}

/*
================
TGGamepad::EnumerateDevices
================
*/
// FUNCTION: STBC 0x00722040
void TGGamepad::EnumerateDevices( NiApplication *application ) {
	joysticks.numDevices = 0;
	IDirectInput7A *input = g_kSystemWrapper.GetDirectInput();
	if ( input != NULL ) {
		input->EnumDevices( DIDEVTYPE_JOYSTICK, EnumerateDevice, application, DIEDFL_ATTACHEDONLY );
	}
}

/*
================
TGGamepad::ReleaseDevices
================
*/
// FUNCTION: STBC 0x00722070
void TGGamepad::ReleaseDevices( void ) {
	for ( int i = 0; i < TGGAMEPAD_MAX_DEVICES; i++ ) {
		if ( joysticks.devices[i] != NULL ) {
			joysticks.devices[i]->Unacquire();
			joysticks.devices[i]->Release();
			joysticks.devices[i] = NULL;
		}
	}
	joysticks.numDevices = 0;
}

/*
================
TGGamepad::Poll
================
*/
// FUNCTION: STBC 0x007220d0
bool TGGamepad::Poll( void ) {
	IDirectInputDevice2A *joystick = device;
	if ( joystick == NULL ) {
		return false;
	}
	joystick->Poll();

	DIJOYSTATE joyState;
	HRESULT result = joystick->GetDeviceState( sizeof( DIJOYSTATE ), &joyState );
	if ( result != DI_OK ) {
		if ( result == DIERR_INPUTLOST || result == DIERR_NOTACQUIRED ) {
			joystick->Acquire();
		}
		return false;
	}

	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_X ) ) {
		state.values[GAMEPAD_AXIS_X] = joyState.lX;
	} else {
		state.values[GAMEPAD_AXIS_X] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_Y ) ) {
		state.values[GAMEPAD_AXIS_Y] = joyState.lY;
	} else {
		// BUG: clears the X axis, not the Y axis.
		state.values[GAMEPAD_AXIS_X] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_Z ) ) {
		state.values[GAMEPAD_AXIS_Z] = joyState.lZ;
	} else {
		state.values[GAMEPAD_AXIS_Z] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_RZ ) ) {
		state.values[GAMEPAD_AXIS_RZ] = joyState.lRz;
	} else {
		state.values[GAMEPAD_AXIS_RZ] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_RX ) ) {
		state.values[GAMEPAD_AXIS_RX] = joyState.lRx;
	} else {
		state.values[GAMEPAD_AXIS_RX] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_RY ) ) {
		state.values[GAMEPAD_AXIS_RY] = joyState.lRy;
	} else {
		state.values[GAMEPAD_AXIS_RY] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_SLIDER0 ) ) {
		state.values[GAMEPAD_AXIS_SLIDER0] = joyState.rglSlider[0];
	} else {
		state.values[GAMEPAD_AXIS_SLIDER0] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_SLIDER1 ) ) {
		state.values[GAMEPAD_AXIS_SLIDER1] = joyState.rglSlider[1];
	} else {
		state.values[GAMEPAD_AXIS_SLIDER1] = 0;
	}
	if ( state.axes & GAMEPAD_AXIS_BIT( GAMEPAD_AXIS_POV ) ) {
		state.values[GAMEPAD_AXIS_POV] = joyState.rgdwPOV[0];
	}

	for ( int i = 0; i < TGGAMEPAD_MAX_BUTTONS; i++ ) {
		if ( joyState.rgbButtons[i] & 0x80 ) {
			state.buttons |= 1 << i;
			state.buttonStates[i] = 0xFF;
		} else {
			state.buttons &= ~( 1 << i );
			state.buttonStates[i] = 0;
		}
	}
	return true;
}

/*
================
TGGamepad::EnumerateDevice

Keeps each attached joystick, up to TGGAMEPAD_MAX_DEVICES, set up to read
joystick states in the foreground without exclusive access.
================
*/
// FUNCTION: STBC 0x007221f0
int __stdcall TGGamepad::EnumerateDevice( const DIDEVICEINSTANCEA *instance, void *application ) {
	IDirectInputDevice2A *joystick;
	IDirectInput7A *input = g_kSystemWrapper.GetDirectInput();
	if ( input != NULL && input->CreateDeviceEx( instance->guidInstance, IID_IDirectInputDevice7A, (void **)&joystick, NULL ) == DI_OK &&
		joysticks.numDevices < TGGAMEPAD_MAX_DEVICES ) {
		// BUG: a joystick past the last slot is created and never released.
		if ( joystick->SetDataFormat( &c_dfDIJoystick ) != DI_OK ) {
			joystick->Release();
			return DIENUM_CONTINUE;
		}
		if ( joystick->SetCooperativeLevel( ( (NiApplication *)application )->GetWindowReference(), DISCL_NONEXCLUSIVE | DISCL_FOREGROUND ) != DI_OK ) {
			joystick->Release();
			return DIENUM_CONTINUE;
		}
		joysticks.devices[joysticks.numDevices] = joystick;
		joysticks.numDevices++;
	}
	return DIENUM_CONTINUE;
}
