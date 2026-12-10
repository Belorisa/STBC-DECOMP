/*
===============================================================================

	NiMouse.h

	The application framework's mouse: the state of its three buttons, the
	cursor position and the modifier keys of a mouse message.

	Evidence: NiApplication's constructor (0x7B7180) allocates it (3 bytes)
	and calls the constructor (0x7BCF50), which clears three flags.
	0x7BCF60 turns a mouse message's MK_ flags and the keyboard's Alt and
	Windows keys into modifier bits; 0x7BCFF0 and 0x7BD090 read the cursor
	with GetCursorPos and ScreenToClient. The class name is invented in the
	framework's Ni style; no string names it.

===============================================================================
*/

#ifndef __NIMOUSE_H__
#define __NIMOUSE_H__

#include <windows.h>

class NiMouse {
public:
	// the buttons as the window procedure numbers them (DamageTool.exe's
	// symbols name the type; the enumerators are Gamebryo 1.1.2's
	// NiInputMouse::Button spelling, whose numbering differs)
	enum Button {
		NIM_NONE,
		NIM_LEFT,
		NIM_MIDDLE,
		NIM_RIGHT
	};

							NiMouse();
							~NiMouse() {}

	// the modifier bits of a mouse message's MK_ flags: 1 Control, 2 Alt,
	// 4 Windows (from the keyboard), 8 Shift, 0x10 left, 0x20 right and
	// 0x40 middle button
	long					GetModifiers( unsigned int keyState );

	// button 0 is never down
	bool					ButtonIsDown( Button button );
	void					RecordButtonPress( Button button );
	void					RecordButtonRelease( Button button );

	// the cursor over the window, from 0 to 1 left to right and bottom to
	// top, and in pixels (the client area unless the application is
	// fullscreen)
	void					GetMouseLocation( float *x, float *y, HWND window );
	void					GetMouseLocation( int *x, int *y, HWND window );

protected:
	bool					buttonsDown[3];			// 0x00 left, middle, right
};

#endif /* !__NIMOUSE_H__ */
