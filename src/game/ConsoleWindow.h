/*
===============================================================================

	ConsoleWindow.h

	The main window (MWT_CONSOLE) that holds the Python console.

	0x50 bytes. Evidence: the constructor (0x50EBC0) calls MainWindow's
	with MWT_CONSOLE, 1.0 by 0.5, stores the vtable 0x88F098 (84 slots;
	the destructor, GetObjType, IsTypeOf, the class strings,
	GetClassHandlers and SetFocus overridden), hides the window and adds the
	console pane (font "Tahoma", 14) and its background icon ("Console");
	the class strings are "ConsoleWindow", "_p_ConsoleWindow" and
	"ConsoleWindowPtr"; GetObjType returns 0x8113. The top window's
	constructor (0x50C430) allocates 0x50 bytes for it. No SWIG wrappers
	name its methods.

===============================================================================
*/

#ifndef __CONSOLEWINDOW_H__
#define __CONSOLEWINDOW_H__

#include "MainWindow.h"

class TGConsole;
class TGEventHandlerTable;

// GetObjType's value for a ConsoleWindow.
#define CT_CONSOLE_WINDOW		0x8113

// FUNCTION: STBC 0x0050ed80 ??_GConsoleWindow@@UAEPAXI@Z @game/TopWindow
// FUNCTION: STBC 0x0050edb0 ??1ConsoleWindow@@UAE@XZ @game/TopWindow
class ConsoleWindow : public MainWindow {
public:
	// The stream loader's: the stream fills the members (InterfaceModule's creator).
	// FUNCTION: STBC 0x00558450 ??0ConsoleWindow@@QAE@J@Z @game/InterfaceModule
					ConsoleWindow( long id ) : MainWindow( id ) {}
	// The class's handler table, for the module that links the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

					ConsoleWindow( void );

	// TGObject
	// FUNCTION: STBC 0x0050ecd0 ?GetObjType@ConsoleWindow@@UAEHXZ @game/TopWindow
	virtual int		GetObjType( void ) { return CT_CONSOLE_WINDOW; }
	// FUNCTION: STBC 0x0050ece0 ?IsTypeOf@ConsoleWindow@@UAE_NH@Z @game/TopWindow
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_CONSOLE_WINDOW ) {
			return true;
		}
		return MainWindow::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x0050ed40 ?GetClassNameA@ConsoleWindow@@UAEPADXZ @game/TopWindow
	virtual char *	GetClassName( void ) { return "ConsoleWindow"; }
	// FUNCTION: STBC 0x0050ed50 ?GetSwigTypeName@ConsoleWindow@@UAEPADXZ @game/TopWindow
	virtual char *	GetSwigTypeName( void ) { return "_p_ConsoleWindow"; }
	// FUNCTION: STBC 0x0050ed60 ?GetPythonClassName@ConsoleWindow@@UAEPADXZ @game/TopWindow
	virtual char *	GetPythonClassName( void ) { return "ConsoleWindowPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0050ed70 ?GetClassHandlers@ConsoleWindow@@UAEPAVTGEventHandlerTable@@XZ @game/TopWindow
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// TGPane
	// The focus always goes to the first child, the console.
	virtual void	SetFocus( TGUIObject *child, bool layout = true );

	// The console pane; NULL when there is none (invented name; the chat
	// window's functions call it).
	TGConsole *		GetConsole( void );

protected:
	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__CONSOLEWINDOW_H__ */
