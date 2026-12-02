/*
===============================================================================

	NiGamePad.h

	The application framework's game pad: sixteen buttons and two sticks.

	Evidence: the constructor (0x7BECF0) allocates sixteen 0x10-byte button
	records, each with its mask 1 << index, and two 2-byte stick records
	centred at 0x7F; the destructor (0x7BEDA0) frees both arrays. Only
	NiApplication's destructor (0x7B7390) deletes the one at +0x24; the
	framework itself never creates it. The class name is invented in the
	framework's Ni style; no string names it.

===============================================================================
*/

#ifndef __NIGAMEPAD_H__
#define __NIGAMEPAD_H__

class NiGamePad {
public:
							NiGamePad();
							~NiGamePad();

	// nothing in the game calls these; the names, and the order the class
	// defines them in, are DamageTool.exe's (0x421D90 to 0x421EE0), whose
	// Button, PressType and AnalogStick enums the parameters stay int for
	bool					Open();
	bool					Close();
	long					GetModifiers( long );
	int						SetButtonPressType( int index, int value );
	void					SetButtonPressType( int value, int first, unsigned int count );
	bool					ButtonIsDown( int index, long *mask );
	void					RecordButtonPress( int );
	void					RecordButtonRelease( int );
	void					Process( float time );
	bool					IsAnalog();
	bool					PollAnalogStick( int, unsigned char &, unsigned char & );

protected:
	// a button: its mask among the buttons and whether it is down. No build
	// names the record (DamageTool.exe's symbols give the name Button to an
	// enum, W4Button@NiGamePad); the placeholder is the address of
	// NiGamePad's constructor (0x7BECF0), which creates them
	class UnknownClass7BECF0 {
	public:
						UnknownClass7BECF0( unsigned int mask_ ) { unknown00 = 0; down = false; unknown0C = 0; mask = mask_; }

		int				unknown00;		// 0x00
		unsigned int	mask;			// 0x04 1 << index
		bool			down;			// 0x08
		int				unknown0C;		// 0x0C
	};

	// a stick: its two axes, 0x7F at rest (DamageTool.exe's name)
	class PadAnalog {
	public:
						PadAnalog() { x = 0x7F; y = 0x7F; }

		unsigned char	x;				// 0x00
		unsigned char	y;				// 0x01
	};

	unsigned int			NiTranslateButtonCode( unsigned int );
	PadAnalog *				GrabPadAnalog( int index );

	float					unknown00;				// 0x00 set by Process
	int						unknown04;				// 0x04
	int						unknown08;				// 0x08
	unsigned int			numButtons;				// 0x0C
	UnknownClass7BECF0 **	buttons;				// 0x10
	unsigned int			numSticks;				// 0x14
	PadAnalog **			sticks;					// 0x18
};

#endif /* !__NIGAMEPAD_H__ */
