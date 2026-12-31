/*
===============================================================================

	NiApplication.h

	The NetImmerse 3.1 application framework: the one application object,
	which owns the main window, the renderer, the camera and the scene,
	runs the message loop, measures the frame time and shows the frame
	rate in the status bar. The game's application derives from it.

	Evidence: the constructor (0x7B7180) stores the vtable 0x8988D4 (39
	slots) and the object in the static instance pointer 0x9A09D0, which
	the window procedure (0x7BA5E0) and the message loop read. Initialize
	(slot 1, 0x7B7C70) calls slots 35, 36 and 34 in turn, the creators of
	the camera (an NiCamera, 0x7E7AF0), the renderer and the scene (an
	NiNode, 0x7E37C0); Terminate (slot 2) releases all three. The window
	procedure sends WM_CREATE to slot 11, WM_DESTROY to slot 14 (then
	PostQuitMessage), WM_MOVE to slot 15, WM_SIZE to slot 12 and WM_PAINT
	to slot 8. Slot 30 is one turn of the message loop (PeekMessage); slot
	32, called when there is no message, renders a frame when the frame
	period has passed; slot 38 shows "fps: %.1f" (0x976428) in the status
	bar. The command-line options "full", "direct3d", "opengl" and
	"software" (0x976358 down) select the renderer.

	The class name and the names of the lineage's functions (Initialize,
	Terminate, OnIdle, OnWindowResize, OnWindowDestroy, CreateScene,
	CreateCamera, CreateRenderer, MeasureTime, DrawFrameRate, Process,
	SetCommandLine, CommandSelectRenderer) follow the Gamebryo framework;
	no string in this binary names them. Slots 3 to 15 are Gamebryo's
	CreateMenuBar through OnWindowMove in its order, each taking as many
	arguments as its retail body pops; the window procedure's WM_COMMAND,
	WM_PAINT, WM_ERASEBKGND, WM_CREATE, WM_SIZE, WM_DESTROY and WM_MOVE
	cases call the slots of those names. Member names are invented from
	their use.

===============================================================================
*/

#ifndef __NIAPPLICATION_H__
#define __NIAPPLICATION_H__

#include <windows.h>
// Gamebryo 1.1.2's list (NiInputSystem.h took the three input devices' place):
// DamageTool.exe's initialiser numbers count the static members of NiCommand, NiAppWindow,
// NiKeyboard, NiFrameRate and NiApplication, 14 in all, in each of its six objects that read
// this header, NiKeyboard's and NiGamePad's too
#include "NiMain.h"
#include "NiSystem.h"
#include "NiCommand.h"
#include "NiAppWindow.h"
#include "NiEventHandler.h"
#include "NiKeyboard.h"
#include "NiMouse.h"
#include "NiGamePad.h"
#include "NiFrameRate.h"

// a window message as the window procedure hands it to the application
// (Gamebryo lineage name and layout)
struct NiEventRecord {
	HWND					hWnd;
	UINT					uiMsg;
	WPARAM					wParam;
	LPARAM					lParam;
};

// the renderer the command line selects
enum rendererType_t {
	RENDERER_DIRECT3D,				// "direct3d"
	RENDERER_OPENGL,				// "opengl"
	RENDERER_SOFTWARE,				// "software"
	RENDERER_PSX2					// not built in this binary
};

class NiApplication {
public:
							NiApplication( const char *caption, unsigned int width, unsigned int height,
										   unsigned int menuID, unsigned int numStatusPanes, unsigned int bitDepth );
	virtual					~NiApplication();

	virtual bool			Initialize();
	virtual void			Terminate();
	virtual void			CreateMenuBar();
	// the handlers' parameter types are DamageTool.exe's symbols' (Gamebryo
	// 1.1.2's NiApplication.h agrees); the parameters' names are Gamebryo
	// 1.1.2's for the events, commands and window messages, and named from
	// what the window procedure passes them for the keyboard, mouse and pad
	// handlers (names invented)
	virtual bool			OnHighLevelEvent( NiEventRecord *event );
	virtual bool			OnOSEvent( NiEventRecord *event );
	virtual bool			OnDiskEvent( int message );
	virtual bool			OnCommand( int param1, int param2, HWND control );	// WM_COMMAND
	virtual bool			OnWindowDraw( HDC dc );						// WM_PAINT, the BeginPaint context
	virtual bool			OnWindowErase( HDC dc );					// WM_ERASEBKGND
	virtual bool			OnWindowActivate( HDC drawContext, bool activate );
	virtual bool			OnWindowCreate( LPCREATESTRUCT createStruct );			// WM_CREATE: false fails the creation
	virtual bool			OnWindowResize( int width, int height, unsigned int sizeType, HWND window );
	virtual bool			OnWindowZoom( HWND window, short zoomDir );
	virtual bool			OnWindowDestroy( HWND window, bool option );
	virtual bool			OnWindowMove( int xPos, int yPos, HWND window );	// WM_MOVE
	virtual short			GetKeyboardModifiers( NiEventRecord *event );					// keyboard messages: the modifiers' high word
	virtual bool			OnSystemCharPress( char key, long modifiers );	// WM_SYSCHAR
	virtual bool			OnSystemKeyPress( NiKeyboard::KeyCode key, long modifiers );	// WM_SYSKEYDOWN
	virtual bool			OnSystemKeyRelease( NiKeyboard::KeyCode key, long modifiers );	// WM_SYSKEYUP
	virtual bool			OnCharPress( char key, long modifiers );	// WM_CHAR
	virtual bool			OnKeyPress( NiKeyboard::KeyCode key, long modifiers );
	virtual bool			OnKeyRelease( NiKeyboard::KeyCode key, long modifiers );
	virtual short			GetMouseModifiers( NiEventRecord *event );					// mouse messages: the modifiers' high word
	virtual bool			OnMousePress( int x, int y, NiMouse::Button button, long modifiers );
	virtual bool			OnMouseRelease( int x, int y, NiMouse::Button button, long modifiers );
	virtual bool			OnMouseMove( int x, int y, long modifiers );
	virtual short			GetGamePadModifiers( NiEventRecord *event );
	virtual bool			OnPadButtonPress( NiGamePad::Button button, long modifiers );
	virtual bool			OnPadButtonRelease( NiGamePad::Button button, long modifiers );
	// one turn of the message loop: false on WM_QUIT
	virtual bool			Process( long *exitCode );
	// a window message the window procedure doesn't handle; true when it
	// is handled (Gamebryo 1.1.2: NiApplication::OnDefault)
	virtual bool			OnDefault( NiEventRecord *event );
	// renders a frame when the frame period has passed
	virtual void			OnIdle();
	// shows or hides the frame-rate overlay (Gamebryo lineage name)
	virtual void			EnableFrameRate( bool enable );
protected:
	virtual bool			CreateScene();
	virtual bool			CreateCamera();
	virtual bool			CreateRenderer();
	virtual void			MeasureTime();
	virtual void			DrawFrameRate();
public:

	// the command line, parsed for the options
	// the camera the application draws with (name invented; out of line,
	// as a class returned by value under /GX)
	// FUNCTION: STBC 0x0042e330 ?GetCamera@NiApplication@@QBE?AV?$NiPointer@VNiCamera@@@@XZ @game/CameraObjectClass
	NiPointer<NiCamera>		GetCamera() const { return camera; }
	NiAppWindow *			GetAppWindow() const { return appWindow; }
	NiKeyboard *			GetKeyboard() const { return keyboard; }
	NiMouse *				GetMouse() const { return mouse; }
	// the event handler's loop and quit (Gamebryo lineage: NiApplication.inl's
	// inline wrappers, defined behind the class)
	inline long				MainLoop();
	inline void				QuitApplication();
	unsigned int			GetMenuID() const { return menuID; }
	bool					GetFullscreen() const { return fullscreen; }
	rendererType_t			GetRendererType() const { return rendererType; }
	// the time of the last measurement, the seconds the last frame took,
	// and the seconds since the first measurement (Gamebryo lineage names)
	float					GetCurrentTime() const { return currentTime; }
	float					GetFrameTime() const { return frameTime; }
	float					GetAccumTime() const { return accumTime; }

	// the main window's and the render window's handles (Gamebryo lineage:
	// NiApplication.inl's GetWindowReference and GetRenderWindowReference,
	// the app window's own accessors wrapped; defined behind the class)
	inline HWND				GetWindowReference() const;
	inline HWND				GetRenderWindowReference() const;
	// the module handle the windows are created with (Gamebryo lineage name)
	static HINSTANCE		GetInstanceReference() { return instance; }
	static void				SetInstanceReference( HINSTANCE instance_ ) { instance = instance_; }

	// the mouse pointer, one ShowCursor call each (DamageTool.exe's names,
	// 0x420D30 and 0x420D40, the same bytes)
	void					HidePointer();
	void					ShowPointer();

	static void				SetCommandLine( char *commandLine );
	// creates the application: the program defines it (Gamebryo lineage
	// name; the game's is in UtopiaApp's unit)
	static NiApplication *	Create();
	static void				CommandSelectRenderer();

	static NiApplication *	application;		// the one instance
	static HINSTANCE		instance;
	static NiCommand *		command;
	static HACCEL			accel;				// the message loop's accelerator table (DamageTool.exe's ms_pAccel, which Process passes there too)
	static int				winMode;			// DamageTool.exe's ms_iWinMode, right behind command in both builds; nothing in retail reads or writes it
	static bool				direct3DCreated;	// DamageTool.exe's ms_bDirect3DCreated: set by CreateRenderer for Direct3D (and by the game's own renderer setup, 0x438290); never read

protected:
	NiPointer<NiNode>		scene;					// 0x04
	NiPointer<NiCamera>		camera;					// 0x08
	NiPointer<NiRender>		renderer;				// 0x0C
	NiAppWindow *			appWindow;				// 0x10
	NiEventHandler *		eventHandler;			// 0x14 (Gamebryo lineage: m_pkEventHandler)
	unsigned int			menuID;					// 0x18
	NiKeyboard *			keyboard;				// 0x1C
	NiMouse *				mouse;					// 0x20
	NiGamePad *				gamePad;				// 0x24 never created by the framework
	rendererType_t			rendererType;			// 0x28
	bool					fullscreen;				// 0x2C a bit depth was given, or the "full" option
	bool					hardware;				// 0x2D the default device is the hardware one; set from the renderer's flag 8 (name invented)
	bool					stencil;				// 0x2E asks for stencil bits (Gamebryo lineage: m_bStencil; NiD3DSelect's argument)
	bool					unknown2F;				// 0x2F cleared by the constructor; nothing reads it
	bool					multitexture;			// 0x30 false adds USE_NO_MULTITEXTURE (name invented)
	bool					rendererDialog;			// 0x31 the renderer comes from NiD3DSelect's dialog (Gamebryo lineage: m_bRendererDialog, true by default)
	unsigned int			bitDepth;				// 0x34
	NiColor					backgroundColor;		// 0x38 half grey (Gamebryo lineage name)
	NiFrameRate *			frameRateDisplay;		// 0x44 the overlay Initialize creates (0x1F0 bytes, constructor 0x7BB440)
	bool					frameRateEnabled;		// 0x48
	int						maxTimer;				// 0x4C frames between frame-rate updates
	int						timer;					// 0x50 frames to the next update
	float					currentTime;			// 0x54 seconds, NiGetCurrentTimeInSec
	float					lastTime;				// 0x58 -1 until the first measurement
	float					frameTime;				// 0x5C
	float					accumTime;				// 0x60 seconds since the first measurement
	int						clicks;					// 0x64 frames rendered
	float					frameRate;				// 0x68
	float					lastFrameRateTime;		// 0x6C accumTime at the last update
	int						lastFrameRateClicks;	// 0x70 clicks at the last update
	float					minFramePeriod;			// 0x74 seconds
	float					lastFrame;				// 0x78 accumTime of the last frame rendered
};

// the wrappers around the window and the event handler (Gamebryo lineage: NiApplication.inl)
inline HWND NiApplication::GetWindowReference() const {
	return appWindow->GetWindow();
}

inline HWND NiApplication::GetRenderWindowReference() const {
	return appWindow->GetRenderWindow();
}

inline long NiApplication::MainLoop() {
	return eventHandler->MainLoop();
}

inline void NiApplication::QuitApplication() {
	eventHandler->QuitApplication();
}

#endif /* !__NIAPPLICATION_H__ */
