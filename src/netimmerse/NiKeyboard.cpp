// NiKeyboard.cpp -- the application framework's keyboard

// ahead of <iostream>: DamageTool.exe's numbers count this header's one static member before the
// stream initialisers, in this unit and NiAppWindow.cpp's alone
#include "NiKeyboard.h"
#include "NiRTLib.h"
#include <string.h>
#include <windows.h>

#include "NiApplication.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bde20 _$E443
// FUNCTION: STBC 0x007bdd90 _$E18
// FUNCTION: STBC 0x007bddb0 _$E16
// FUNCTION: STBC 0x007bddc0 _$E24
// FUNCTION: STBC 0x007bdde0 _$E22

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007bddf0 _$E57
// FUNCTION: STBC 0x007bde00 _$E61
// FUNCTION: STBC 0x007bde10 _$E81
// FUNCTION: STBC 0x007bde40 _$E85
// FUNCTION: STBC 0x007bde50 _$E89
// FUNCTION: STBC 0x007bde60 _$E93
// FUNCTION: STBC 0x007bde70 _$E99
// FUNCTION: STBC 0x007bde80 _$E110
// FUNCTION: STBC 0x007bde90 _$E124
// FUNCTION: STBC 0x007bdea0 _$E129
// FUNCTION: STBC 0x007bdeb0 _$E138
// FUNCTION: STBC 0x007bdec0 _$E142
// FUNCTION: STBC 0x007bded0 _$E149
// FUNCTION: STBC 0x007bdee0 _$E156
// FUNCTION: STBC 0x007bdef0 _$E166
// FUNCTION: STBC 0x007bdf00 _$E170
// FUNCTION: STBC 0x007bdf10 _$E175
// FUNCTION: STBC 0x007bdf20 _$E180
// FUNCTION: STBC 0x007bdf30 _$E189
// FUNCTION: STBC 0x007bdf40 _$E193
// FUNCTION: STBC 0x007bdf50 _$E200
// FUNCTION: STBC 0x007bdf60 _$E204
// FUNCTION: STBC 0x007bdf70 _$E210
// FUNCTION: STBC 0x007bdf80 _$E214
// FUNCTION: STBC 0x007bdf90 _$E218
// FUNCTION: STBC 0x007bdfa0 _$E222
// FUNCTION: STBC 0x007bdfb0 _$E226
// FUNCTION: STBC 0x007bdfc0 _$E230
// FUNCTION: STBC 0x007bdfd0 _$E234
// FUNCTION: STBC 0x007bdfe0 _$E238
// FUNCTION: STBC 0x007bdff0 _$E242
// FUNCTION: STBC 0x007be000 _$E246
// FUNCTION: STBC 0x007be010 _$E251
// FUNCTION: STBC 0x007be020 _$E256
// FUNCTION: STBC 0x007be030 _$E260
// FUNCTION: STBC 0x007be040 _$E265
// FUNCTION: STBC 0x007be050 _$E269
// FUNCTION: STBC 0x007be060 _$E273
// FUNCTION: STBC 0x007be070 _$E277
// FUNCTION: STBC 0x007be080 _$E281
// FUNCTION: STBC 0x007be090 _$E286
// FUNCTION: STBC 0x007be0a0 _$E290
// FUNCTION: STBC 0x007be0b0 _$E294
// FUNCTION: STBC 0x007be0c0 _$E298
// FUNCTION: STBC 0x007be0d0 _$E304
// FUNCTION: STBC 0x007be0e0 _$E309
// FUNCTION: STBC 0x007be0f0 _$E314
// FUNCTION: STBC 0x007be100 _$E318
// FUNCTION: STBC 0x007be110 _$E323
// FUNCTION: STBC 0x007be120 _$E327
// FUNCTION: STBC 0x007be130 _$E331
// FUNCTION: STBC 0x007be140 _$E336
// FUNCTION: STBC 0x007be150 _$E340
// FUNCTION: STBC 0x007be160 _$E345
// FUNCTION: STBC 0x007be170 _$E349
// FUNCTION: STBC 0x007be180 _$E353
// FUNCTION: STBC 0x007be190 _$E358
// FUNCTION: STBC 0x007be1a0 _$E363
// FUNCTION: STBC 0x007be1b0 _$E367
// FUNCTION: STBC 0x007be1c0 _$E371
// FUNCTION: STBC 0x007be1d0 _$E376
// FUNCTION: STBC 0x007be1e0 _$E380
// FUNCTION: STBC 0x007be1f0 _$E384
// FUNCTION: STBC 0x007be200 _$E388
// FUNCTION: STBC 0x007be210 _$E392
// FUNCTION: STBC 0x007be220 _$E401
// FUNCTION: STBC 0x007be230 _$E406
// FUNCTION: STBC 0x007be240 _$E410
// FUNCTION: STBC 0x007be250 _$E415
// FUNCTION: STBC 0x007be260 _$E420

// DATA: STBC 0x9A0F08
NiKeyboard::KeyCode *NiKeyboard::virtualKeyTable;

/*
================
NiKeyboard::NiKeyboard

Reads the toggle of caps lock. The first keyboard made fills in the key
table: most virtual-key codes are their own key code, escape, num lock,
scroll lock and the punctuation keys have codes of their own.
================
*/
// FUNCTION: STBC 0x7BD5F0
NiKeyboard::NiKeyboard() {
	memset( keysDown, 0, sizeof( keysDown ) );

	BYTE keyState[256];
	GetKeyboardState( keyState );
	capsLock = keyState[VK_CAPITAL] != 0;

	if ( !virtualKeyTable ) {
		virtualKeyTable = new KeyCode[256];
		memset( virtualKeyTable, 0, 256 * sizeof( KeyCode ) );
		virtualKeyTable[VK_BACK] = KEY_BACK;
		virtualKeyTable[VK_TAB] = KEY_TAB;
		virtualKeyTable[VK_RETURN] = KEY_RETURN;
		virtualKeyTable[VK_SHIFT] = KEY_SHIFT;
		virtualKeyTable[VK_CONTROL] = KEY_CONTROL;
		virtualKeyTable[VK_MENU] = KEY_MENU;
		virtualKeyTable[VK_PAUSE] = KEY_PAUSE;
		virtualKeyTable[VK_CAPITAL] = KEY_CAPITAL;
		virtualKeyTable[VK_ESCAPE] = KEY_ESCAPE;
		virtualKeyTable[VK_SPACE] = KEY_SPACE;
		virtualKeyTable[VK_PRIOR] = KEY_PRIOR;
		virtualKeyTable[VK_NEXT] = KEY_NEXT;
		virtualKeyTable[VK_END] = KEY_END;
		virtualKeyTable[VK_HOME] = KEY_HOME;
		virtualKeyTable[VK_LEFT] = KEY_LEFT;
		virtualKeyTable[VK_UP] = KEY_UP;
		virtualKeyTable[VK_RIGHT] = KEY_RIGHT;
		virtualKeyTable[VK_DOWN] = KEY_DOWN;
		virtualKeyTable[VK_SNAPSHOT] = KEY_SNAPSHOT;
		virtualKeyTable[VK_INSERT] = KEY_INSERT;
		virtualKeyTable[VK_DELETE] = KEY_DELETE;
		virtualKeyTable['0'] = KEY_0;
		virtualKeyTable['1'] = KEY_1;
		virtualKeyTable['2'] = KEY_2;
		virtualKeyTable['3'] = KEY_3;
		virtualKeyTable['4'] = KEY_4;
		virtualKeyTable['5'] = KEY_5;
		virtualKeyTable['6'] = KEY_6;
		virtualKeyTable['7'] = KEY_7;
		virtualKeyTable['8'] = KEY_8;
		virtualKeyTable['9'] = KEY_9;
		virtualKeyTable['A'] = KEY_A;
		virtualKeyTable['B'] = KEY_B;
		virtualKeyTable['C'] = KEY_C;
		virtualKeyTable['D'] = KEY_D;
		virtualKeyTable['E'] = KEY_E;
		virtualKeyTable['F'] = KEY_F;
		virtualKeyTable['G'] = KEY_G;
		virtualKeyTable['H'] = KEY_H;
		virtualKeyTable['I'] = KEY_I;
		virtualKeyTable['J'] = KEY_J;
		virtualKeyTable['K'] = KEY_K;
		virtualKeyTable['L'] = KEY_L;
		virtualKeyTable['M'] = KEY_M;
		virtualKeyTable['N'] = KEY_N;
		virtualKeyTable['O'] = KEY_O;
		virtualKeyTable['P'] = KEY_P;
		virtualKeyTable['Q'] = KEY_Q;
		virtualKeyTable['R'] = KEY_R;
		virtualKeyTable['S'] = KEY_S;
		virtualKeyTable['T'] = KEY_T;
		virtualKeyTable['U'] = KEY_U;
		virtualKeyTable['V'] = KEY_V;
		virtualKeyTable['W'] = KEY_W;
		virtualKeyTable['X'] = KEY_X;
		virtualKeyTable['Y'] = KEY_Y;
		virtualKeyTable['Z'] = KEY_Z;
		virtualKeyTable[VK_LWIN] = KEY_LWIN;
		virtualKeyTable[VK_RWIN] = KEY_RWIN;
		virtualKeyTable[VK_APPS] = KEY_APPS;
		virtualKeyTable[VK_NUMPAD0] = KEY_NUMPAD0;
		virtualKeyTable[VK_NUMPAD1] = KEY_NUMPAD1;
		virtualKeyTable[VK_NUMPAD2] = KEY_NUMPAD2;
		virtualKeyTable[VK_NUMPAD3] = KEY_NUMPAD3;
		virtualKeyTable[VK_NUMPAD4] = KEY_NUMPAD4;
		virtualKeyTable[VK_NUMPAD5] = KEY_NUMPAD5;
		virtualKeyTable[VK_NUMPAD6] = KEY_NUMPAD6;
		virtualKeyTable[VK_NUMPAD7] = KEY_NUMPAD7;
		virtualKeyTable[VK_NUMPAD8] = KEY_NUMPAD8;
		virtualKeyTable[VK_NUMPAD9] = KEY_NUMPAD9;
		virtualKeyTable[VK_MULTIPLY] = KEY_MULTIPLY;
		virtualKeyTable[VK_ADD] = KEY_ADD;
		virtualKeyTable[VK_SUBTRACT] = KEY_SUBTRACT;
		virtualKeyTable[VK_DECIMAL] = KEY_DECIMAL;
		virtualKeyTable[VK_DIVIDE] = KEY_DIVIDE;
		virtualKeyTable[VK_F1] = KEY_F1;
		virtualKeyTable[VK_F2] = KEY_F2;
		virtualKeyTable[VK_F3] = KEY_F3;
		virtualKeyTable[VK_F4] = KEY_F4;
		virtualKeyTable[VK_F5] = KEY_F5;
		virtualKeyTable[VK_F6] = KEY_F6;
		virtualKeyTable[VK_F7] = KEY_F7;
		virtualKeyTable[VK_F8] = KEY_F8;
		virtualKeyTable[VK_F9] = KEY_F9;
		virtualKeyTable[VK_F10] = KEY_F10;
		virtualKeyTable[VK_F11] = KEY_F11;
		virtualKeyTable[VK_F12] = KEY_F12;
		virtualKeyTable[VK_NUMLOCK] = KEY_NUMLOCK;
		virtualKeyTable[VK_SCROLL] = KEY_SCROLL;
		virtualKeyTable[0xBA /* ';' */] = KEY_SEMICOLON;
		virtualKeyTable[0xBB /* '=' */] = KEY_EQUALS;
		virtualKeyTable[0xBC /* ',' */] = KEY_COMMA;
		virtualKeyTable[0xBD /* '-' */] = KEY_MINUS;
		virtualKeyTable[0xBE /* '.' */] = KEY_PERIOD;
		virtualKeyTable[0xBF /* '/' */] = KEY_SLASH;
		virtualKeyTable[0xC0 /* '`' */] = KEY_GRAVE;
		virtualKeyTable[0xDB /* '[' */] = KEY_LBRACKET;
		virtualKeyTable[0xDC /* '\' */] = KEY_BACKSLASH;
		virtualKeyTable[0xDD /* ']' */] = KEY_RBRACKET;
		virtualKeyTable[0xDE /* "'" */] = KEY_APOSTROPHE;
	}
}

/*
================
NiKeyboard::~NiKeyboard
================
*/
// FUNCTION: STBC 0x7BDC70
NiKeyboard::~NiKeyboard() {
	if ( virtualKeyTable ) {
		// BUG: the table all keyboards share is freed and left dangling
		delete [] virtualKeyTable;
	}
}

/*
================
NiKeyboard::NiTranslateKeyCode
================
*/
// FUNCTION: STBC 0x7BDC90
NiKeyboard::KeyCode NiKeyboard::NiTranslateKeyCode( unsigned char virtualKey ) {
	return virtualKeyTable[virtualKey];
}

/*
================
NiKeyboard::GetModifiers
================
*/
// FUNCTION: STBC 0x7BDCB0
long NiKeyboard::GetModifiers( long unused ) {
	long modifiers = 0;
	if ( keysDown[VK_CONTROL >> 3] & ( 1 << ( VK_CONTROL & 7 ) ) ) {
		modifiers = 1;
	}
	if ( keysDown[VK_MENU >> 3] & ( 1 << ( VK_MENU & 7 ) ) ) {
		modifiers |= 2;
	}
	if ( keysDown[VK_LWIN >> 3] & ( ( 1 << ( VK_LWIN & 7 ) ) | ( 1 << ( VK_RWIN & 7 ) ) ) ) {
		modifiers |= 4;
	}
	if ( keysDown[VK_SHIFT >> 3] & ( 1 << ( VK_SHIFT & 7 ) ) ) {
		modifiers |= 8;
	}
	if ( capsLock ) {
		modifiers |= 0x10;
	}
	return modifiers;
}

/*
================
NiKeyboard::KeyIsDown

Caps lock counts as down while it is toggled on. Key 0 is never down.
================
*/
// FUNCTION: STBC 0x7BDCF0
bool NiKeyboard::KeyIsDown( KeyCode key ) {
	if ( key ) {
		if ( ( keysDown[key >> 3] >> ( key & 7 ) ) & 1 ) {
			return true;
		}
		if ( key == KEY_CAPITAL ) {
			return capsLock;
		}
	}
	return false;
}

/*
================
NiKeyboard::RecordKeyPress
================
*/
// FUNCTION: STBC 0x7BDD30
void NiKeyboard::RecordKeyPress( KeyCode key ) {
	keysDown[key >> 3] |= 1 << ( key & 7 );
}

/*
================
NiKeyboard::RecordKeyRelease
================
*/
// FUNCTION: STBC 0x7BDD50
void NiKeyboard::RecordKeyRelease( KeyCode key ) {
	keysDown[key >> 3] &= ~( 1 << ( key & 7 ) );
	if ( key == KEY_CAPITAL ) {
		capsLock = !capsLock;
	}
}
