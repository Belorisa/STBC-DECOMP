/*
===============================================================================

	NiKeyboard.h

	The application framework's keyboard: which keys are down, one bit per
	key code, and the caps-lock toggle. A table shared by all instances
	maps the Windows virtual-key codes to the framework's key codes.

	Evidence: NiApplication's constructor (0x7B7180) allocates it (0x11
	bytes) and calls the constructor (0x7BD5F0), which reads the toggle of
	VK_CAPITAL with GetKeyboardState and, on first use, allocates and
	fills the 256-entry key table (0x9A0F08). The destructor (0x7BDC70)
	frees the table. 0x7BDCF0 tests a key's bit, 0x7BDD30 sets it and
	0x7BDD50 clears it (toggling caps lock for key 0x14); the mouse's
	modifier query (0x7BCF60) asks it for the Alt and Windows keys. The
	class name is invented in the framework's Ni style; no string names
	it.

===============================================================================
*/

#ifndef __NIKEYBOARD_H__
#define __NIKEYBOARD_H__

class NiKeyboard {
public:
	// the framework's key codes: the values are the constructor's table's;
	// DamageTool.exe's symbols name the type, Gamebryo 1.1.2's
	// NiInputKeyboard::KeyCode the keys (KEY_SHIFT, KEY_CONTROL, KEY_MENU
	// and KEY_SNAPSHOT invented: 1.1.2 has left and right keys and SYSRQ)
	enum KeyCode {
		KEY_NOKEY           = 0,
		KEY_BACK            = 8,
		KEY_TAB             = 9,
		KEY_ESCAPE          = 10,
		KEY_RETURN          = 13,
		KEY_SHIFT           = 16,
		KEY_CONTROL         = 17,
		KEY_MENU            = 18,
		KEY_PAUSE           = 19,
		KEY_CAPITAL         = 20,
		KEY_SEMICOLON       = 21,
		KEY_EQUALS          = 22,
		KEY_COMMA           = 23,
		KEY_MINUS           = 24,
		KEY_PERIOD          = 25,
		KEY_SLASH           = 26,
		KEY_GRAVE           = 27,
		KEY_LBRACKET        = 28,
		KEY_BACKSLASH       = 29,
		KEY_RBRACKET        = 30,
		KEY_APOSTROPHE      = 31,
		KEY_SPACE           = 32,
		KEY_PRIOR           = 33,
		KEY_NEXT            = 34,
		KEY_END             = 35,
		KEY_HOME            = 36,
		KEY_LEFT            = 37,
		KEY_UP              = 38,
		KEY_RIGHT           = 39,
		KEY_DOWN            = 40,
		KEY_SNAPSHOT        = 44,
		KEY_INSERT          = 45,
		KEY_DELETE          = 46,
		KEY_0               = 48,
		KEY_1               = 49,
		KEY_2               = 50,
		KEY_3               = 51,
		KEY_4               = 52,
		KEY_5               = 53,
		KEY_6               = 54,
		KEY_7               = 55,
		KEY_8               = 56,
		KEY_9               = 57,
		KEY_A               = 65,
		KEY_B               = 66,
		KEY_C               = 67,
		KEY_D               = 68,
		KEY_E               = 69,
		KEY_F               = 70,
		KEY_G               = 71,
		KEY_H               = 72,
		KEY_I               = 73,
		KEY_J               = 74,
		KEY_K               = 75,
		KEY_L               = 76,
		KEY_M               = 77,
		KEY_N               = 78,
		KEY_O               = 79,
		KEY_P               = 80,
		KEY_Q               = 81,
		KEY_R               = 82,
		KEY_S               = 83,
		KEY_T               = 84,
		KEY_U               = 85,
		KEY_V               = 86,
		KEY_W               = 87,
		KEY_X               = 88,
		KEY_Y               = 89,
		KEY_Z               = 90,
		KEY_LWIN            = 91,
		KEY_RWIN            = 92,
		KEY_APPS            = 93,
		KEY_NUMLOCK         = 95,
		KEY_NUMPAD0         = 96,
		KEY_NUMPAD1         = 97,
		KEY_NUMPAD2         = 98,
		KEY_NUMPAD3         = 99,
		KEY_NUMPAD4         = 100,
		KEY_NUMPAD5         = 101,
		KEY_NUMPAD6         = 102,
		KEY_NUMPAD7         = 103,
		KEY_NUMPAD8         = 104,
		KEY_NUMPAD9         = 105,
		KEY_MULTIPLY        = 106,
		KEY_ADD             = 107,
		KEY_SUBTRACT        = 109,
		KEY_DECIMAL         = 110,
		KEY_DIVIDE          = 111,
		KEY_F1              = 112,
		KEY_F2              = 113,
		KEY_F3              = 114,
		KEY_F4              = 115,
		KEY_F5              = 116,
		KEY_F6              = 117,
		KEY_F7              = 118,
		KEY_F8              = 119,
		KEY_F9              = 120,
		KEY_F10             = 121,
		KEY_F11             = 122,
		KEY_F12             = 123,
		KEY_SCROLL          = 124
	};

							NiKeyboard();
							~NiKeyboard();

	// the framework's key code of a virtual-key code
	KeyCode					NiTranslateKeyCode( unsigned char virtualKey );
	// the modifier bits of the keys down: 1 Control, 2 Alt, 4 Windows,
	// 8 Shift, 0x10 caps lock (the argument is not read)
	long					GetModifiers( long unused );

	bool					KeyIsDown( KeyCode key );
	void					RecordKeyPress( KeyCode key );
	// releasing caps lock toggles it
	void					RecordKeyRelease( KeyCode key );

protected:
	bool					capsLock;				// 0x00 the caps-lock toggle
	char					keysDown[16];			// 0x01 one bit per key code

	// virtual-key code to key code (DamageTool.exe's symbols: ms_pVirtualKeyTable)
	static KeyCode *		virtualKeyTable;
};

#endif /* !__NIKEYBOARD_H__ */
