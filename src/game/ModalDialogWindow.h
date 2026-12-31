/*
===============================================================================

	ModalDialogWindow.h

	The window that asks the player a question (a message and one or two
	buttons), or whether to quit. Its buttons send events of their own to
	the window, whose handlers pass on the events the callers gave and
	close the dialog.

	0x64 bytes. Evidence: the constructor (0x5023C0) calls MainWindow's
	with MWT_MODAL_DIALOG, 1.0 by 1.0, stores the vtable 0x88E5FC (84
	slots; the destructor, GetObjType, IsTypeOf, the stream functions,
	FixUpPointers, PostFixUp, the class strings, GetClassHandlers,
	SetNotVisible and Update overridden), clears 0x50-0x60 and calls
	SetNotVisible; the class strings "ModalDialogWindow",
	"_p_ModalDialogWindow" and "ModalDialogWindowPtr"; the handler table at
	0x987168 and the handler names "ModalDialogWindow::...Handler"
	(0x502FA0); the top window's constructor (0x50C430) allocates 0x64
	bytes for it.

===============================================================================
*/

#ifndef __MODALDIALOGWINDOW_H__
#define __MODALDIALOGWINDOW_H__

#include "MainWindow.h"

// Event types of the dialog's buttons (the App constants), and the handlers the class registers for them:
// OkayHandler, CancelHandler, ExitGameHandler and ExitProgramHandler.
#define ET_OKAY						0x8000CE
#define ET_CANCEL					0x8000CF
#define ET_EXIT_GAME				0x8000D0
#define ET_EXIT_PROGRAM				0x8000D1

// GetObjType's value for a ModalDialogWindow.
#define CT_MODAL_DIALOG_WINDOW		0x811B

class STButton;
class TGEvent;
class TGEventHandlerTable;
class TGIntEvent;
class TGKeyboardEvent;
class TGMouseEvent;
class TGObject;
class TGStream;
class TGString;

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x005024e0 ??_GModalDialogWindow@@UAEPAXI@Z @game/ModalDialogWindow
// FUNCTION: STBC 0x00502510 ??1ModalDialogWindow@@UAE@XZ @game/ModalDialogWindow
class ModalDialogWindow : public MainWindow {
public:
	// The class's handler table, for the module that links the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

					ModalDialogWindow( void );
					// The window the stream loader makes before reading it (0x502520).
					ModalDialogWindow( long id );
	void	SetAsKeyboardConfig( bool keyboardConfig_ ) { keyboardConfig = keyboardConfig_; }

	// TGObject
	// FUNCTION: STBC 0x00502430 ?GetObjType@ModalDialogWindow@@UAEHXZ @game/ModalDialogWindow
	virtual int		GetObjType( void ) { return CT_MODAL_DIALOG_WINDOW; }
	// FUNCTION: STBC 0x00502440 ?IsTypeOf@ModalDialogWindow@@UAE_NH@Z @game/ModalDialogWindow
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_MODAL_DIALOG_WINDOW ) {
			return true;
		}
		return MainWindow::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x005024a0 ?GetClassNameA@ModalDialogWindow@@UAEPADXZ @game/ModalDialogWindow
	virtual char *	GetClassName( void ) { return "ModalDialogWindow"; }
	// FUNCTION: STBC 0x005024b0 ?GetSwigTypeName@ModalDialogWindow@@UAEPADXZ @game/ModalDialogWindow
	virtual char *	GetSwigTypeName( void ) { return "_p_ModalDialogWindow"; }
	// FUNCTION: STBC 0x005024c0 ?GetPythonClassName@ModalDialogWindow@@UAEPADXZ @game/ModalDialogWindow
	virtual char *	GetPythonClassName( void ) { return "ModalDialogWindowPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x005024d0 ?GetClassHandlers@ModalDialogWindow@@UAEPAVTGEventHandlerTable@@XZ @game/ModalDialogWindow
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// TGUIObject
	virtual void	SetNotVisible( bool layout = true );

	// MainWindow
	virtual void	Update( float time );

	static void		RegisterHandlerNames( void );		// invented name
	static void		RegisterHandlers( void );			// invented name

	static ModalDialogWindow *	Cast( TGObject * );
	void	Run( TGString *, TGString *, TGString *, TGEvent *, TGString *, TGEvent * );
	void	RunQuitDialog( void );		// invented name: asks whether to quit, with Exit Program, Exit Game (not in multiplayer) and Cancel
	void	Cancel( void );

	// The handlers, by their registered names; the top window passes the keyboard on to KeyboardHandler.
	void			KeyboardHandler( TGKeyboardEvent *event );

protected:
	void			OkayHandler( TGEvent *event );
	void			CancelHandler( TGEvent *event );
	void			ExitGameHandler( TGEvent *event );
	void			ExitProgramHandler( TGEvent *event );
	void			MouseHandler( TGMouseEvent *event );
	void			RestoreGraphicsModeHandler( TGIntEvent *event );

	static TGEventHandlerTable	classHandlers;		// invented name

	TGEvent *		firstEvent;				// 0x50 a reference held, sent for the first button (invented name)
	TGEvent *		secondEvent;			// 0x54 a reference held, sent for the second button (invented name)
	bool			quitDialog;				// 0x58 the dialog RunQuitDialog built (invented name)
	bool			keyboardConfig;			// 0x59
	bool			mouseGrabbed;				// 0x5A set while one of the buttons holds the mouse during key configuration (invented name)
	STButton *		firstButton;			// 0x5C (invented name)
	STButton *		secondButton;			// 0x60 (invented name)
};

#endif /* !__MODALDIALOGWINDOW_H__ */
