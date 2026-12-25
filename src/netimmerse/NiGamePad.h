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
	// DamageTool.exe's symbols name these types; no build names their
	// values: Button is a button's index (0 to 15), AnalogStick a stick's
	// (0 to 3), PressType what SetButtonPressType stores
	enum Button {
	};
	enum PressType {
	};
	enum AnalogStick {
	};

							NiGamePad();
							~NiGamePad();

	// nothing in the game calls these; the names, and the order the class
	// defines them in, are DamageTool.exe's (0x421D90 to 0x421EE0)
	bool					Open();
	bool					Close();
	long					GetModifiers( long );
	PressType				SetButtonPressType( Button button, PressType pressType );
	void					SetButtonPressType( PressType pressType, Button first, unsigned int count );
	bool					ButtonIsDown( Button button, long *mask );
	void					RecordButtonPress( Button );
	void					RecordButtonRelease( Button );
	void					Process( float time );
	bool					IsAnalog();
	bool					PollAnalogStick( AnalogStick, unsigned char &, unsigned char & );

protected:
	// a button: its mask among the buttons and whether it is down. No build
	// names the record (DamageTool.exe's symbols give the name Button to an
	// enum, W4Button@NiGamePad). PadButton is invented after DamageTool's
	// PadAnalog beside it (name invented)
	class PadButton {
	public:
						PadButton( unsigned int mask_ ) { pressType = 0; down = false; modifiers = 0; mask = mask_; }

		int				pressType;		// 0x00 the PressType SetButtonPressType sets and returns (DamageTool.exe 0x421DF0)
		unsigned int	mask;			// 0x04 1 << index
		bool			down;			// 0x08
		int				modifiers;		// 0x0C the modifier bits ButtonIsDown tests against its mask (name invented)
	};

	// a stick: its two axes, 0x7F at rest (DamageTool.exe's name)
	class PadAnalog {
	public:
						PadAnalog() { x = 0x7F; y = 0x7F; }

		unsigned char	x;				// 0x00
		unsigned char	y;				// 0x01
	};

	unsigned int			NiTranslateButtonCode( unsigned int );
	PadAnalog *				GrabPadAnalog( AnalogStick stick );

	float					lastProcessTime;		// 0x00 the time Process was last given (name invented)
	int						unknown04;				// 0x04 cleared by the constructor; nothing reads it (DamageTool.exe's Process, 0x421EA0, is an empty stub)
	int						unknown08;				// 0x08 the same
	unsigned int			numButtons;				// 0x0C
	PadButton **			buttons;				// 0x10
	unsigned int			numSticks;				// 0x14
	PadAnalog **			sticks;					// 0x18
};

#endif /* !__NIGAMEPAD_H__ */
