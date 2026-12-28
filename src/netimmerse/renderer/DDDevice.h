/*
===============================================================================

	DDDevice.h

	The renderer's DirectDraw encapsulation object: the DirectDraw 7 object
	of one display device, shared by the frame buffers that render on it;
	and the device descriptions the DirectDraw enumeration finds.

	Evidence: the creation functions (0x7C7F80 and 0x7C8360, "(Creation):
	Attempting to initialize DirectDraw device") allocate 0x1A4 bytes; the
	destructor (0x7C7D90) logs "(Shutdown): Releasing DirectDraw
	encapsulation object"; the owners release it through the reference count
	at 0x1A0 and delete it at zero. The class name is DamageTool.exe's
	(DDDeviceObject::DDDeviceObject, 0x49E5D0, byte-identical to 0x7C7D40;
	its SetPrimarySurface takes an IDirectDrawSurface7 * and an
	NiDDBufferImage *), and AnimOnly.exe's asserts name the file DDDevice.cpp.

	A device description (Ni3DDeviceDesc) is 0x1C bytes with a virtual
	destructor (vtable 0x88B9F8, one slot: the scalar deleting destructor,
	whose retail copy 0x462A90 a game unit emitted). The class name is the
	SWIG type of GraphicsModeInfo's description ("_p_Ni3DDeviceDesc",
	GraphicsModeInfo_GetDesc), and GraphicsModeInfo::operator= (0x462240)
	builds an object of this vtable for it; Gamebryo's later DirectX 8
	renderer has the same role under NiDX8DeviceDesc. The Direct3D device
	enumeration callback (0x7C8870) builds one for each Direct3D device of
	each DirectDraw driver and names it "%s on %s" (the Direct3D device on
	the driver); the DirectDraw object keeps its own copy (0x7C8055), made by
	the inline copy constructor. Its display modes are the 0x0C-byte width,
	height and bit depth that SetDisplayMode (0x7C9020) searches before a
	fullscreen mode change; DamageTool.exe names the class
	Ni3DDeviceDesc::DisplayMode.

===============================================================================
*/

#ifndef __DDDEVICE_H__
#define __DDDEVICE_H__

#include <string.h>

#include "NiPointer.h"
#include "NiTList.h"
#include "NiImage.h"
#include "NiDDImage.h"
#include "NiD3D7.h"

// Ni3DDeviceDesc::flags
#define DEVICE_DESC_SEPARATE_TEXTURE_MEMORIES	0x01	// D3DDEVCAPS_SEPARATETEXTUREMEMORIES
#define DEVICE_DESC_RENDERS_32_BIT				0x02	// DDBD_32 among the render bit depths
#define DEVICE_DESC_TRANSFORM_AND_LIGHT			0x04	// the hardware transform and lighting device

/*
================
Ni3DDeviceDesc

The description of a Direct3D device on a DirectDraw driver.
================
*/
class Ni3DDeviceDesc {
public:
	// A fullscreen mode a display device supports (DamageTool.exe's name:
	// NiTList<DisplayMode const *>, 0x49AFC0).
	class DisplayMode {
	public:
							DisplayMode() { width = height = bitDepth = 0; }

		unsigned int		width;
		unsigned int		height;
		unsigned int		bitDepth;		// 16 or 32
	};

							// an empty device, to copy one into (the movie manager's)
							Ni3DDeviceDesc() : name( 0 ), windowed( false ), fullscreen( false ), hardware( false ),
												   driverGuid( 0 ), deviceGuid( 0 ), flags( 0 ),
												   modes( new NiTList<DisplayMode *>( 2 ) ) {}
							Ni3DDeviceDesc( const char *name_, bool windowed_, bool fullscreen_, bool hardware_,
												const GUID *driverGuid_, const GUID *deviceGuid_, unsigned int flags_ );
							Ni3DDeviceDesc( const Ni3DDeviceDesc &device );
	virtual					~Ni3DDeviceDesc();

	Ni3DDeviceDesc &	operator=( const Ni3DDeviceDesc &device );

	// adds a fullscreen mode (DamageTool.exe's name)
	void					AddDisplayMode( unsigned int width, unsigned int height, unsigned int bitDepth );
	// renders in hardware (name invented)
	bool					IsHardware() const { return hardware; }
	// the name (name invented; AnimOnly.exe 0x513C20)
	const char *			GetName() const { return name; }
	// (names invented; AnimOnly.exe 0x5130C0, 0x5130E0, 0x513100, 0x513120, called by
	// NiD3DRender::GetCompatibleDeviceDesc's debug copy)
	bool					IsWindowed() const { return windowed; }
	bool					IsFullscreen() const { return fullscreen; }
	const GUID *			GetDeviceGuid() const { return deviceGuid; }
	// the DirectDraw driver (name invented; AnimOnly.exe 0x51BE10, called by
	// DDDeviceObject::Create's debug copy)
	GUID *					GetDriverGuid() const { return driverGuid; }
	unsigned int			GetFlags() const { return flags; }
	// (name invented; AnimOnly.exe 0x51C440)
	NiTList<DisplayMode *> *	GetDisplayModes() const { return modes; }

	char *					name;			// "%s on %s": the Direct3D device on the driver
	bool					windowed;		// the primary driver, and it can render into a window
	bool					fullscreen;		// can render fullscreen (every enumerated device)
	bool					hardware;		// D3DDEVCAPS_HWRASTERIZATION
	GUID *					driverGuid;		// the DirectDraw driver; NULL for the primary display
	const GUID *			deviceGuid;		// the Direct3D device type: IID_IDirect3DTnLHalDevice, IID_IDirect3DHALDevice or IID_IDirect3DRGBDevice
	unsigned int			flags;			// DEVICE_DESC_*
	NiTList<DisplayMode *> *	modes;	// the fullscreen modes
};

/*
================
Ni3DDeviceDesc::Ni3DDeviceDesc
================
*/
inline Ni3DDeviceDesc::Ni3DDeviceDesc( const char *name_, bool windowed_, bool fullscreen_, bool hardware_,
												const GUID *driverGuid_, const GUID *deviceGuid_, unsigned int flags_ )
	: modes( new NiTList<Ni3DDeviceDesc::DisplayMode *>( 2 ) ) {
	name = 0;
	unsigned int length = strlen( name_ ) + 1;
	name = new char[length];
	memcpy( name, name_, length );
	windowed = windowed_;
	fullscreen = fullscreen_;
	hardware = hardware_;
	if ( driverGuid_ ) {
		driverGuid = new GUID;
		*driverGuid = *driverGuid_;
	} else {
		driverGuid = 0;
	}
	deviceGuid = deviceGuid_;
	flags = flags_;
}

/*
================
Ni3DDeviceDesc::Ni3DDeviceDesc

A deep copy: the name, the driver GUID and every mode.
================
*/
inline Ni3DDeviceDesc::Ni3DDeviceDesc( const Ni3DDeviceDesc &device ) {
	if ( device.name ) {
		unsigned int length = strlen( device.name ) + 1;
		name = new char[length];
		memcpy( name, device.name, length );
	} else {
		name = 0;
	}
	windowed = device.windowed;
	fullscreen = device.fullscreen;
	hardware = device.hardware;
	if ( device.driverGuid ) {
		driverGuid = new GUID;
		*driverGuid = *device.driverGuid;
	} else {
		driverGuid = 0;
	}
	deviceGuid = device.deviceGuid;
	flags = device.flags;
	if ( device.modes ) {
		modes = new NiTList<Ni3DDeviceDesc::DisplayMode *>( 2 );
		NiTListIterator pos = device.modes->GetHeadPos();
		while ( pos ) {
			modes->AddTail( new Ni3DDeviceDesc::DisplayMode( *device.modes->GetNext( pos ) ) );
		}
	} else {
		modes = 0;
	}
}

/*
================
Ni3DDeviceDesc::operator=

A deep copy: frees the name, the driver GUID and the modes, then copies
the device's. Written as the SDK's debug NetImmerse 3.1 compiles it
(AnimOnly.exe 0x513140): the GUID copied with memcpy, the modes emptied
while GetSize() is non-zero.
================
*/
// FUNCTION: STBC 0x7C0700 ??4Ni3DDeviceDesc@@QAEAAV0@ABV0@@Z
inline Ni3DDeviceDesc &Ni3DDeviceDesc::operator=( const Ni3DDeviceDesc &device ) {
	delete [] name;
	name = 0;
	if ( device.name ) {
		unsigned int length = strlen( device.name ) + 1;
		name = new char[length];
		memcpy( name, device.name, length );
	}
	hardware = device.hardware;
	windowed = device.windowed;
	fullscreen = device.fullscreen;
	if ( driverGuid ) {
		delete driverGuid;
		driverGuid = 0;
	}
	if ( device.driverGuid ) {
		driverGuid = new GUID;
		memcpy( driverGuid, device.driverGuid, sizeof( GUID ) );
	}
	deviceGuid = device.deviceGuid;
	flags = device.flags;
	if ( modes ) {
		while ( modes->GetSize() ) {
			delete modes->RemoveHead();
		}
		delete modes;
		modes = 0;
	}
	if ( device.modes ) {
		modes = new NiTList<Ni3DDeviceDesc::DisplayMode *>( 2 );
		NiTListIterator pos = device.modes->GetHeadPos();
		while ( pos ) {
			modes->AddTail( new Ni3DDeviceDesc::DisplayMode( *device.modes->GetNext( pos ) ) );
		}
	}
	return *this;
}

/*
================
Ni3DDeviceDesc::~Ni3DDeviceDesc

Frees what the constructors allocated.
================
*/
// FUNCTION: STBC 0x462A90 ??_GNi3DDeviceDesc@@UAEPAXI@Z
inline Ni3DDeviceDesc::~Ni3DDeviceDesc() {
	delete [] name;
	name = 0;
	if ( driverGuid ) {
		delete driverGuid;
	}
	while ( !modes->IsEmpty() ) {
		delete modes->RemoveHead();
	}
	if ( modes ) {	// BUG: redundant: repeats the loop above, which emptied the list and would have crashed without one
		while ( !modes->IsEmpty() ) {
			delete modes->RemoveHead();
		}
	}
	delete modes;
	modes = 0;
}

// what EnumDevicesCallback learns about the driver it enumerates (name
// invented)
struct NiD3DDeviceEnumContext {
	NiTList<Ni3DDeviceDesc *> *	devices;	// the list to add to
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
	static NiTList<Ni3DDeviceDesc *> *	GetDeviceDescriptions();
	// the preferred devices, enumerating first when needed (names invented)
	static Ni3DDeviceDesc *	GetFullscreenDevice();
	static Ni3DDeviceDesc *	GetWindowedDevice();
	static Ni3DDeviceDesc *	GetSoftwareDevice();
protected:
	static bool				IsDirectDrawCreateEx();
public:
	static void				CharacterizeDirectDrawObject( IDirectDraw7 *directDraw_, GUID *driverGuid, NiTList<Ni3DDeviceDesc *> *devices );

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
	static NiTList<Ni3DDeviceDesc *> *	devices;
	static Ni3DDeviceDesc *	defFullscreenDev;	// the preferred fullscreen device
	static Ni3DDeviceDesc *	defWindowedDev;		// the preferred device on the primary display
	static Ni3DDeviceDesc *	defSoftwareDev;		// the first device without hardware rasterization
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
inline Ni3DDeviceDesc *DDDeviceObject::GetFullscreenDevice() {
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
inline Ni3DDeviceDesc *DDDeviceObject::GetWindowedDevice() {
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
inline Ni3DDeviceDesc *DDDeviceObject::GetSoftwareDevice() {
	if ( !defSoftwareDev ) {
		GetDeviceDescriptions();
	}
	return defSoftwareDev;
}

#endif /* !__DDDEVICE_H__ */
