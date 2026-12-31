/*
===============================================================================

	DDDevice.h

	The renderer's DirectDraw encapsulation object: the DirectDraw 7 object
	of one display device, shared by the frame buffers that render on it.

	Evidence: the creation functions (0x7C7F80 and 0x7C8360, "(Creation):
	Attempting to initialize DirectDraw device") allocate 0x1A4 bytes; the
	destructor (0x7C7D90) logs "(Shutdown): Releasing DirectDraw
	encapsulation object"; the owners release it through the reference count
	at 0x1A0 and delete it at zero. The class name is DamageTool.exe's
	(DDDeviceObject::DDDeviceObject, 0x49E5D0, byte-identical to 0x7C7D40;
	its SetPrimarySurface takes an IDirectDrawSurface7 * and an
	NiDDBufferImage *), and AnimOnly.exe's asserts name the file DDDevice.cpp.

	The device descriptions stand in Ni3DDeviceDesc.h.

===============================================================================
*/

#ifndef __DDDEVICE_H__
#define __DDDEVICE_H__

#include <string.h>

#include "NiPointer.h"
#include "NiTList.h"
#include "NiImage.h"
#include "NiDDImage.h"
#include "Ni3DDeviceDesc.h"
#include "NiD3D7.h"

// what EnumDevicesCallback learns about the driver it enumerates (name
// invented)
struct NiD3DDeviceEnumContext {
	NiTList<const Ni3DDeviceDesc *> *	devices;	// the list to add to
	GUID *				driverGuid;		// NULL for the primary display
	DDCAPS_DX7 *		driverCaps;
	IDirectDraw7 *		directDraw;		// created on the driver
};

// what EnumDisplayModesCallback adds to (name invented)
struct NiD3DModeEnumContext {
	Ni3DDeviceDesc *	device;
	DWORD				renderBitDepths;	// the device's DDBD_* render depths
};

// DirectDrawCreateEx, looked up in DDRAW.DLL (the type name is invented;
// ddraw.h declares the function only)
typedef HRESULT (WINAPI *DirectDrawCreateExFunction)( GUID *guid, LPVOID *directDraw, REFIID iid, IUnknown *outer );

class DDDeviceObject {
protected:
							DDDeviceObject();
							~DDDeviceObject();
public:

	// a frame buffer's reference; the last one released deletes the object
	void					IncRefCount() { refCount++; }
	void					DecRefCount() {
								assert( refCount > 0 );
								if ( --refCount == 0 ) {
									delete this;
								}
							}

	// the total and free texture memory (name invented)
	bool					GetTextureMemory( unsigned int *total, unsigned int *free ) const;

	// creates the object on a display device (0x7C7F80, "(Creation):
	// Attempting to initialize DirectDraw device"), on the default device
	// (0x7C7F60, which tests its argument but takes the windowed device
	// either way), or around a DirectDraw object the application made
	// (0x7C8360); DamageTool.exe's names
	static DDDeviceObject *	Create( const Ni3DDeviceDesc &device );
	static DDDeviceObject *	Create( bool unknown );
	static DDDeviceObject *	Create( IDirectDraw7 *directDraw_, const Ni3DDeviceDesc &device );

	// sets the cooperative level and, fullscreen, the display mode, once
	// (DamageTool.exe's name)
	bool					SetDisplayMode( HWND window_, bool fullscreen_, unsigned int width, unsigned int height, unsigned int bitDepth_ );
	// the display mode's depth (name invented; AnimOnly.exe 0x513F80, which
	// DDFramebuffer's surface creation and NiD3DRender::CreateDeviceAndBuffers call)
	unsigned int			GetBitDepth() const { return bitDepth; }
	// leaves fullscreen: restores the display mode and the normal
	// cooperative level (DamageTool.exe's name)
	void					RestoreDisplayMode();
	// keeps the primary surface and an image of it (names invented)
	void					SetPrimarySurface( IDirectDrawSurface7 *surface, NiDDBufferImage *image );
	NiDDBufferImage *		GetPrimaryImage() const { return primaryImage; }
	// the primary surface and the DirectDraw object, as the frame buffer
	// and the renderer read them (AnimOnly.exe 0x51EDB0 and 0x513500;
	// names invented)
	IDirectDrawSurface7 *	GetPrimarySurface() const { return primarySurface; }
	IDirectDraw7 *			GetDirectDraw() const { return directDraw; }
	// the device this object was created on (name invented)
	Ni3DDeviceDesc *	GetDisplayDevice() const { return displayDevice; }

	// the display devices, enumerated on the first call (DamageTool.exe's names)
	static const NiTList<const Ni3DDeviceDesc *> *	GetDeviceDescriptions();
	// the preferred devices, enumerating first when needed (names invented)
	static const Ni3DDeviceDesc *	GetFullscreenDevice();
	static const Ni3DDeviceDesc *	GetWindowedDevice();
	static const Ni3DDeviceDesc *	GetSoftwareDevice();
protected:
	static bool				IsDirectDrawCreateEx();
public:
	static void				CharacterizeDirectDrawObject( IDirectDraw7 *directDraw_, GUID *driverGuid, NiTList<const Ni3DDeviceDesc *> *devices );

protected:
	// the enumeration callbacks: DirectDrawEnumerateEx's and
	// DirectDrawEnumerate's for the drivers and EnumDisplayModes' for its
	// modes (DamageTool.exe's names)
	static BOOL WINAPI		DirectDrawEnumCallbackEx( GUID *guid, LPSTR description, LPSTR name, LPVOID context, HMONITOR monitor );
	static BOOL WINAPI		DirectDrawEnumCallback( GUID *guid, LPSTR description, LPSTR name, LPVOID context );
public:
	static HRESULT CALLBACK	EnumDisplayModesCallback( LPDDSURFACEDESC2 desc, LPVOID context );

	IDirectDrawSurface7 *	primarySurface;	// "(Shutdown): Release of DirectDraw Primary Surface returned a refcount of %d"
	NiPointer<NiDDBufferImage>	primaryImage;	// the primary surface's image (the destructor's unwind reaches 0x4177D0)
	bool					fullscreen;		// the display mode and the exclusive level were set
	IDirectDraw7 *			directDraw;		// "Creation failed: Could not query Direct3D from DirectDraw"
	bool					hardware;		// the driver has 3D capabilities ("Using DirectDraw software" otherwise)
	DDCAPS_DX7				caps;			// of the driver, or of the software emulation
	Ni3DDeviceDesc *	displayDevice;	// a copy of the device this object was created on
	unsigned int			bitDepth;		// of the display mode
	bool					displayModeSet;	// SetDisplayMode ran
	HWND					window;			// the cooperative level's window
	int						refCount;		// deleted when the last frame buffer lets go

	static NiTList<DDDeviceObject *>	objects;	// every live object
	static NiTList<const Ni3DDeviceDesc *> *	devices;
	static const Ni3DDeviceDesc *	defFullscreenDev;	// the preferred fullscreen device
	static const Ni3DDeviceDesc *	defWindowedDev;		// the preferred device on the primary display
	static const Ni3DDeviceDesc *	defSoftwareDev;		// the first device without hardware rasterization
	static DirectDrawCreateExFunction	directDrawCreateEx;
};

/*
================
DDDeviceObject::GetTextureMemory
================
*/
inline bool DDDeviceObject::GetTextureMemory( unsigned int *total, unsigned int *free ) const {
	DDSCAPS2 caps;
	memset( &caps, 0, sizeof( caps ) );
	caps.dwCaps = DDSCAPS_TEXTURE;
	if ( directDraw->GetAvailableVidMem( &caps, (LPDWORD)total, (LPDWORD)free ) != DD_OK ) {
		*free = 0;
		*total = 0;
		return false;
	}
	return true;
}

/*
================
DDDeviceObject::GetFullscreenDevice
================
*/
inline const Ni3DDeviceDesc *DDDeviceObject::GetFullscreenDevice() {
	if ( !defFullscreenDev ) {
		GetDeviceDescriptions();
	}
	return defFullscreenDev;
}

/*
================
DDDeviceObject::GetWindowedDevice
================
*/
inline const Ni3DDeviceDesc *DDDeviceObject::GetWindowedDevice() {
	if ( !defWindowedDev ) {
		GetDeviceDescriptions();
	}
	return defWindowedDev;
}

/*
================
DDDeviceObject::GetSoftwareDevice
================
*/
inline const Ni3DDeviceDesc *DDDeviceObject::GetSoftwareDevice() {
	if ( !defSoftwareDev ) {
		GetDeviceDescriptions();
	}
	return defSoftwareDev;
}

#endif /* !__DDDEVICE_H__ */
