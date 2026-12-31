/*
===============================================================================

	NiRendererDialog.h

	The application framework's display-settings dialog: the user picks
	windowed or fullscreen, the Direct3D device and the fullscreen mode, and
	whether to ask for a deeper z-buffer, and the dialog creates the
	renderer. The dialog template is built in memory, the way the DirectX
	SDK samples' device selection dialog builds its own. The class and its
	static members are DamageTool.exe's (NiD3DSelect, 0x425AA0 to 0x426500);
	the strings name only the dialog ("Select Display Device", "Select New
	DirectDraw Driver") and its controls.

	Evidence: NiApplication::CreateRenderer (0x7B77B0) calls 0x7BA2E0 with
	the application window, its render window, the flag it otherwise turns
	into creation flag 4, and the full-screen flag by address, and takes the
	renderer it returns. 0x7BA2E0 clears the flag, builds the template
	(0x7B9EF0), runs it with DialogBoxIndirectParamA and the dialog
	procedure 0x7B9B20, sets the flag from the choice and creates the
	renderer with NiD3DRender::Create (0x7C09C0); a failure restores the
	window, reports the renderer's error string and runs the dialog again.
	0x7BA250, which nothing calls, runs the same dialog and only reports
	the choice. The choice lives in the unit's statics 0x9A0B34 (the
	device), 0x9A0B38 (the mode), 0x9A0B3C (fullscreen) and 0x9A0B3D (the
	z-buffer box).

===============================================================================
*/

#ifndef __NIRENDERERDIALOG_H__
#define __NIRENDERERDIALOG_H__

#include <windows.h>

// not DDDevice.h (Ni3DDeviceDesc.h); the pixel formats' static member is counted beside NiD3DSelect's
// four in DamageTool.exe's NiD3DSelect and NiApplication objects
#include "renderer/NiDDPixelDesc.h"
#include "renderer/Ni3DDeviceDesc.h"

class NiD3DRender;

// the dialog's controls
#define IDC_DEVICE					1000	// "Driver:"
#define IDC_WINDOWED				1001	// "Mode:", windowed or fullscreen
#define IDC_DISPLAY_MODE			1002	// "Resolution:"
#define IDC_DEEP_Z_BUFFER			1003	// "Use 24/32-bit ZBuffer if available"
#define IDC_STATIC					( -1 )	// the labels, as the resource headers define it

class NiD3DSelect {
public:
	// runs the dialog until it creates a renderer; NULL when the user cancels
	static NiD3DRender *		CreateRenderer( HWND window, HWND renderWindow, bool stencil, bool &fullscreen );

protected:
	// what Select reports (DamageTool.exe's type name; the enumerators are
	// Gamebryo 1.1.2's NiDX8Select::ReturnVal, whose values retail's Select
	// returns: 0 for a choice, 2 when the dialog fails or is cancelled)
	typedef enum {
		RETURN_OK,
		RETURN_FAIL,
		RETURN_CANCEL
	} ReturnVal;

	// the device and mode lists of the dialog
	static void					EnumerateDrivers( HWND dialog );
	static void					EnumerateResolutions( HWND dialog );

	// the selection of the device and mode lists into the statics
	static void					UpdateDriver( HWND dialog );
	static void					UpdateResolution( HWND dialog );

	// the dialog procedure
	static BOOL CALLBACK		Callback( HWND dialog, UINT message, WPARAM wParam, LPARAM lParam );

	// the pieces of the dialog template
	static void					CopyToWideChar( WCHAR **out, const char *string );
	static void					AddDialogControl( WORD **out, unsigned int style, short x, short y, short cx, short cy, WORD id,
												  const char *className, const char *text );

	// the dialog template, in a heap block the caller deletes
	static DLGTEMPLATE *		BuildDriverSelectTemplate();

	// runs the dialog once and reports the choice
	static ReturnVal			Select( HWND window, bool &fullscreen_, bool &deepZBuffer,
										const Ni3DDeviceDesc *&device, const Ni3DDeviceDesc::DisplayMode *&mode_ );

	static const Ni3DDeviceDesc *		desc;			// DamageTool.exe's ms_pDesc, ms_pMode and ms_bFullscreen
	static const Ni3DDeviceDesc::DisplayMode *	mode;
	static bool					fullscreen;
	static bool					deepZBufferSelected;	// the original's ms_b32BitZBuffer, no identifier without its prefix
};

#endif /* !__NIRENDERERDIALOG_H__ */
