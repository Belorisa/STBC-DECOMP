/*
===============================================================================

	Ni3DDeviceDesc.h

	The device descriptions the DirectDraw enumeration finds. The file name
	is invented after the class.

	Evidence that they stand apart from DDDevice.h: DamageTool.exe's
	NiD3DSelect names Ni3DDeviceDesc::DisplayMode in a static member's type,
	so its header completes the class, and the initialiser numbers of its
	object, NiApplication's, D3DRenderState's, D3DTexturePipeline's and
	NiDDImage's count none of DDDeviceObject's six static members.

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

#ifndef __NI3DDEVICEDESC_H__
#define __NI3DDEVICEDESC_H__

#include <string.h>

#include "NiTList.h"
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
												   modes( new NiTList<const DisplayMode *>( 2 ) ) {}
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
	NiTList<const DisplayMode *> *	GetDisplayModes() const { return modes; }

	char *					name;			// "%s on %s": the Direct3D device on the driver
	bool					windowed;		// the primary driver, and it can render into a window
	bool					fullscreen;		// can render fullscreen (every enumerated device)
	bool					hardware;		// D3DDEVCAPS_HWRASTERIZATION
	GUID *					driverGuid;		// the DirectDraw driver; NULL for the primary display
	const GUID *			deviceGuid;		// the Direct3D device type: IID_IDirect3DTnLHalDevice, IID_IDirect3DHALDevice or IID_IDirect3DRGBDevice
	unsigned int			flags;			// DEVICE_DESC_*
	NiTList<const DisplayMode *> *	modes;	// the fullscreen modes
};

/*
================
Ni3DDeviceDesc::Ni3DDeviceDesc
================
*/
inline Ni3DDeviceDesc::Ni3DDeviceDesc( const char *name_, bool windowed_, bool fullscreen_, bool hardware_,
												const GUID *driverGuid_, const GUID *deviceGuid_, unsigned int flags_ )
	: modes( new NiTList<const Ni3DDeviceDesc::DisplayMode *>( 2 ) ) {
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
		modes = new NiTList<const Ni3DDeviceDesc::DisplayMode *>( 2 );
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
// FUNCTION: STBC 0x7C0700 ??4Ni3DDeviceDesc@@QAEAAV0@ABV0@@Z @netimmerse/renderer/NiDirect3D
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
			delete (DisplayMode *)modes->RemoveHead();
		}
		delete modes;
		modes = 0;
	}
	if ( device.modes ) {
		modes = new NiTList<const Ni3DDeviceDesc::DisplayMode *>( 2 );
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
// FUNCTION: STBC 0x462A90 ??_GNi3DDeviceDesc@@UAEPAXI@Z @game/GraphicsModeInfo
inline Ni3DDeviceDesc::~Ni3DDeviceDesc() {
	delete [] name;
	name = 0;
	if ( driverGuid ) {
		delete driverGuid;
	}
	while ( !modes->IsEmpty() ) {
		delete (DisplayMode *)modes->RemoveHead();
	}
	if ( modes ) {	// BUG: redundant: repeats the loop above, which emptied the list and would have crashed without one
		while ( !modes->IsEmpty() ) {
			delete (DisplayMode *)modes->RemoveHead();
		}
	}
	delete modes;
	modes = 0;
}

#endif /* !__NI3DDEVICEDESC_H__ */
