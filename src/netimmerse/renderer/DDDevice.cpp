// DDDevice.cpp -- the renderer's DirectDraw encapsulation object
//
// The file name is AnimOnly.exe's: its NiDirect3D\DDDevice.cpp asserts on
// DDDeviceObject::ms_objects (0x51BCD0), right after the debug copies of
// DDDeviceObject's members (0x51A2C8-0x51BB56).

#include "NiRTLib.h"
#include <stdio.h>

#include "NiDirect3D.h"
#include "DDDevice.h"
#include "NiDDImage.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007c9500 _$E166
// FUNCTION: STBC 0x007c92d0 _$E17
// FUNCTION: STBC 0x007c92f0 _$E15
// FUNCTION: STBC 0x007c9300 _$E23
// FUNCTION: STBC 0x007c9320 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007c9520 _$E56
// FUNCTION: STBC 0x007c9580 _$E60
// FUNCTION: STBC 0x007c9630 _$E71
// FUNCTION: STBC 0x007c9640 _$E85
// FUNCTION: STBC 0x007c9650 _$E105
// FUNCTION: STBC 0x007c9660 _$E109
// FUNCTION: STBC 0x007c9670 _$E113
// FUNCTION: STBC 0x007c9680 _$E117
// FUNCTION: STBC 0x007c9690 _$E123
// FUNCTION: STBC 0x007c96a0 _$E128
// FUNCTION: STBC 0x007c96b0 _$E137

// FUNCTION: STBC 0x007c7bc0 _$E154
// FUNCTION: STBC 0x007c7c00 _$E151
// DATA: STBC 0x9A1268 ?objects@DDDeviceObject@@2V?$NiTList@PAVDDDeviceObject@@@@A
NiTList<DDDeviceObject *> DDDeviceObject::objects( 2 );

// DATA: STBC 0x9A1294 ?devices@DDDeviceObject@@2PAV?$NiTList@PBVNi3DDeviceDesc@@@@A
NiTList<const Ni3DDeviceDesc *> *DDDeviceObject::devices;
// DATA: STBC 0x9A1298 ?defFullscreenDev@DDDeviceObject@@2PBVNi3DDeviceDesc@@B
const Ni3DDeviceDesc *DDDeviceObject::defFullscreenDev;
// DATA: STBC 0x9A129C ?defWindowedDev@DDDeviceObject@@2PBVNi3DDeviceDesc@@B
const Ni3DDeviceDesc *DDDeviceObject::defWindowedDev;
// DATA: STBC 0x9A12A0 ?defSoftwareDev@DDDeviceObject@@2PBVNi3DDeviceDesc@@B
const Ni3DDeviceDesc *DDDeviceObject::defSoftwareDev;
// DATA: STBC 0x9A12A4 ?directDrawCreateEx@DDDeviceObject@@2P6GJPAU_GUID@@PAPAXABU2@PAUIUnknown@@@ZA
DirectDrawCreateExFunction DDDeviceObject::directDrawCreateEx;

/*
================
Ni3DDeviceDescCleanup

Deletes the enumerated display devices at exit (the class name is
invented).
================
*/
class Ni3DDeviceDescCleanup {
public:
	~Ni3DDeviceDescCleanup() {
		if ( DDDeviceObject::devices ) {
			while ( DDDeviceObject::devices->GetSize() ) {
				delete (Ni3DDeviceDesc *)DDDeviceObject::devices->RemoveHead();
			}
			delete DDDeviceObject::devices;
			DDDeviceObject::devices = 0;
		}
		DDDeviceObject::defFullscreenDev = 0;
		DDDeviceObject::defWindowedDev = 0;
		// BUG: defSoftwareDev isn't cleared, and points to a deleted device
	}
};

// FUNCTION: STBC 0x007c7c70 _$E159
// FUNCTION: STBC 0x007c7c80 _$E157
static Ni3DDeviceDescCleanup displayDeviceCleanup;

/*
================
DDDeviceObject::DDDeviceObject
================
*/
// FUNCTION: STBC 0x7C7D40
DDDeviceObject::DDDeviceObject() {
	primarySurface = 0;
	fullscreen = false;
	directDraw = 0;
	hardware = false;
	memset( &caps, 0, sizeof( caps ) );
	displayDevice = 0;
	bitDepth = 0;
	window = 0;
	displayModeSet = false;
	refCount = 0;
}

/*
================
DDDeviceObject::~DDDeviceObject
================
*/
// FUNCTION: STBC 0x7C7D90
DDDeviceObject::~DDDeviceObject() {
	NiD3DRender::Message( "(Shutdown): Releasing DirectDraw encapsulation object" );
	if ( directDraw ) {
		RestoreDisplayMode();
		delete displayDevice;
		primaryImage = 0;
		if ( primarySurface ) {
			ULONG references = primarySurface->Release();
			if ( references ) {
				char text[256];
				sprintf( text, "(Shutdown): Release of DirectDraw Primary Surface returned a refcount of %d", references );
				NiD3DRender::Warning( text );
			}
		}
		NiDDImage::ClearAllDDImages( directDraw );
		directDraw->Release();
	}
	NiD3DRender::Message( "(Shutdown): DirectDraw encapsulation object released" );
	objects.Remove( this );
}

/*
================
DDDeviceObject::Create

Every choice is the windowed device (an original quirk): AnimOnly.exe
0x51A6D8 (NiDirect3D) reads the windowed device in all three arms, and
release merges them, keeping only the argument's test.
================
*/
// FUNCTION: STBC 0x7C7F60 ?Create@DDDeviceObject@@SAPAV1@_N@Z
DDDeviceObject *DDDeviceObject::Create( bool unknown ) {
	const Ni3DDeviceDesc *device = 0;
	if ( unknown ) {
		device = defWindowedDev;
	} else if ( defFullscreenDev ) {
		device = defWindowedDev;	// BUG: the fullscreen arm takes the windowed device
	} else {
		device = defWindowedDev;
	}
	return Create( *device );
}

/*
================
DDDeviceObject::Create

Written as the SDK's debug NetImmerse 3.1 compiles it (AnimOnly.exe
0x51A737): each query's result kept in a local, the driver read through its
accessor, the object cleared after each delete (a store the release build
drops), and the software caps copied with memcpy.
================
*/
// FUNCTION: STBC 0x7C7F80 ?Create@DDDeviceObject@@SAPAV1@ABVNi3DDeviceDesc@@@Z
DDDeviceObject *DDDeviceObject::Create( const Ni3DDeviceDesc &device ) {
	NiD3DRender::Message( "(Creation): Attempting to initialize DirectDraw device" );

	DDDeviceObject *object = new DDDeviceObject;
	object->hardware = false;
	object->directDraw = 0;
	object->primarySurface = 0;
	object->primaryImage = 0;
	object->displayDevice = new Ni3DDeviceDesc( device );

	HRESULT result;
	if ( !IsDirectDrawCreateEx()
		|| ( result = directDrawCreateEx( object->displayDevice ? object->displayDevice->GetDriverGuid() : 0,
			(LPVOID *)&object->directDraw, IID_IDirectDraw7, 0 ) ) != DD_OK ) {
		NiD3DRender::Error( "Creation failed: DirectDrawCreate for HEL failed" );
		return 0;
	}

	DDCAPS_DX7 helCaps;
	memset( &object->caps, 0, sizeof( object->caps ) );
	memset( &helCaps, 0, sizeof( helCaps ) );
	object->caps.dwSize = sizeof( object->caps );
	helCaps.dwSize = sizeof( helCaps );
	result = object->directDraw->GetCaps( &object->caps, &helCaps );
	if ( result != DD_OK ) {
		NiD3DRender::Error( "Creation failed: Direct Draw Caps query failed" );
		delete object;
		object = 0;
		return 0;
	}

	if ( !( object->caps.dwCaps & DDCAPS_3D ) ) {
		NiD3DRender::Warning( "(Creation): Hardware DirectDraw has no 3D capabilities" );
		NiD3DRender::Warning( "(Creation): Using DirectDraw software" );
		if ( !( helCaps.dwCaps & DDCAPS_3D ) ) {
			NiD3DRender::Error( "Creation failed: Software DirectDraw has no 3D capabilities" );
			delete object;
			object = 0;
			return 0;
		}
		object->hardware = false;
		memcpy( &object->caps, &helCaps, sizeof( helCaps ) );
	} else {
		object->hardware = true;
	}

	object->refCount = 1;
	objects.AddTail( object );
	NiD3DRender::Message( "(Creation): DirectDraw device initialization succeeded" );
	return object;
}

/*
================
DDDeviceObject::Create

Wraps an application's DirectDraw object. Written as the SDK's debug
NetImmerse 3.1 compiles it (AnimOnly.exe 0x51AAEC, in its NiDirect3D
library): each query's result kept in a local, the object cleared after
each delete (a store the release build drops), AddRef through the member,
and the software caps copied with memcpy.
================
*/
// FUNCTION: STBC 0x7C8360 ?Create@DDDeviceObject@@SAPAV1@PAUIDirectDraw7@@ABVNi3DDeviceDesc@@@Z
DDDeviceObject *DDDeviceObject::Create( IDirectDraw7 *directDraw_, const Ni3DDeviceDesc &device ) {
	NiD3DRender::Message( "(Creation): Attempting to initialize DirectDraw device from app-supplied DirectDraw object" );

	DDDeviceObject *object = new DDDeviceObject;
	object->hardware = false;
	object->directDraw = 0;
	object->window = 0;
	object->primarySurface = 0;
	object->primaryImage = 0;
	object->displayDevice = new Ni3DDeviceDesc( device );

	object->directDraw = directDraw_;
	object->directDraw->AddRef();

	DDSURFACEDESC2 surfaceDesc;
	memset( &surfaceDesc, 0, sizeof( surfaceDesc ) );
	surfaceDesc.dwSize = sizeof( surfaceDesc );
	HRESULT result = object->directDraw->GetDisplayMode( &surfaceDesc );
	if ( result != DD_OK ) {
		NiD3DRender::Error( "Creation failed: Get Display Mode failed" );
		delete object;
		object = 0;
		return 0;
	}
	object->bitDepth = surfaceDesc.ddpfPixelFormat.dwRGBBitCount;

	DDCAPS_DX7 helCaps;
	memset( &object->caps, 0, sizeof( object->caps ) );
	memset( &helCaps, 0, sizeof( helCaps ) );
	object->caps.dwSize = sizeof( object->caps );
	helCaps.dwSize = sizeof( helCaps );
	result = object->directDraw->GetCaps( &object->caps, &helCaps );
	if ( result != DD_OK ) {
		NiD3DRender::Error( "Creation failed: Direct Draw Caps query failed" );
		delete object;
		object = 0;
		return 0;
	}

	if ( !( object->caps.dwCaps & DDCAPS_3D ) ) {
		NiD3DRender::Warning( "(Creation): Hardware DirectDraw has no 3D capabilities" );
		NiD3DRender::Warning( "(Creation): Using DirectDraw software" );
		if ( !( helCaps.dwCaps & DDCAPS_3D ) ) {
			NiD3DRender::Error( "Creation failed: Software DirectDraw has no 3D capabilities" );
			delete object;
			object = 0;
			return 0;
		}
		object->hardware = false;
		memcpy( &object->caps, &helCaps, sizeof( helCaps ) );
	} else {
		object->hardware = true;
	}

	object->refCount = 1;
	objects.AddTail( object );
	NiD3DRender::Message( "(Creation): DirectDraw device initialization succeeded" );
	return object;
}

/*
================
DDDeviceObject::EnumDisplayModesCallback

Keeps the 16- and 32-bit modes the device renders at.
================
*/
// FUNCTION: STBC 0x7C8710
HRESULT CALLBACK DDDeviceObject::EnumDisplayModesCallback( LPDDSURFACEDESC2 surfaceDesc, LPVOID context ) {
	if ( !surfaceDesc || !context ) {
		return DDENUMRET_CANCEL;
	}
	NiD3DModeEnumContext *modeContext = (NiD3DModeEnumContext *)context;
	DWORD renderBitDepths = modeContext->renderBitDepths;
	DWORD modeBitDepth = surfaceDesc->ddpfPixelFormat.dwRGBBitCount;
	if ( ( modeBitDepth == 32 && ( renderBitDepths & DDBD_32 ) )
		|| ( modeBitDepth == 16 && ( renderBitDepths & DDBD_16 ) ) ) {
		modeContext->device->AddDisplayMode( surfaceDesc->dwWidth, surfaceDesc->dwHeight, surfaceDesc->ddpfPixelFormat.dwRGBBitCount );
	}
	return DDENUMRET_OK;
}

/*
================
DDDeviceObject::IsDirectDrawCreateEx

Looks up DirectDrawCreateEx in DDRAW.DLL once.
================
*/
// FUNCTION: STBC 0x7C8770
bool DDDeviceObject::IsDirectDrawCreateEx() {
	if ( directDrawCreateEx ) {
		return true;
	}
	HMODULE module = GetModuleHandle( "DDRAW.DLL" );
	if ( module ) {
		directDrawCreateEx = (DirectDrawCreateExFunction)GetProcAddress( module, "DirectDrawCreateEx" );
		if ( directDrawCreateEx ) {
			return true;
		}
	}
	return false;
}

// EnumDevices' callback, file-local in DamageTool.exe's symbol table.
static HRESULT CALLBACK D3DDeviceEnumCallback( LPSTR description, LPSTR name, LPD3DDEVICEDESC7 desc, LPVOID context );

/*
================
DDDeviceObject::CharacterizeDirectDrawObject

Adds the Direct3D devices of a driver with hardware capabilities.
================
*/
// FUNCTION: STBC 0x7C87B0
void DDDeviceObject::CharacterizeDirectDrawObject( IDirectDraw7 *directDraw_, GUID *driverGuid, NiTList<const Ni3DDeviceDesc *> *devices ) {
	DDCAPS_DX7 driverCaps;
	DDCAPS_DX7 helCaps;
	memset( &driverCaps, 0, sizeof( driverCaps ) );
	memset( &helCaps, 0, sizeof( helCaps ) );
	driverCaps.dwSize = sizeof( driverCaps );
	helCaps.dwSize = sizeof( helCaps );
	directDraw_->GetCaps( &driverCaps, &helCaps );
	if ( !driverCaps.dwCaps ) {
		return;
	}
	IDirect3D7 *direct3D;
	if ( directDraw_->QueryInterface( IID_IDirect3D7, (LPVOID *)&direct3D ) != DD_OK ) {
		return;
	}
	NiD3DDeviceEnumContext context;
	context.driverGuid = driverGuid;
	context.devices = devices;
	context.driverCaps = &driverCaps;
	context.directDraw = directDraw_;
	direct3D->EnumDevices( D3DDeviceEnumCallback, &context );
	direct3D->Release();
}

/*
================
D3DDeviceEnumCallback

The name is DamageTool.exe's (0x49F100, a file-local function in its symbol table).

Makes a display device of each Direct3D device: the hardware devices of
every driver, the software one only on the primary display. The primary
display's hardware devices go first.
================
*/
// FUNCTION: STBC 0x7C8870
static HRESULT CALLBACK D3DDeviceEnumCallback( LPSTR description, LPSTR name, LPD3DDEVICEDESC7 desc, LPVOID context ) {
	NiD3DDeviceEnumContext *enumContext = (NiD3DDeviceEnumContext *)context;
	if ( !desc || !context ) {
		return D3DENUMRET_CANCEL;
	}
	if ( ( desc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION ) || !enumContext->driverGuid ) {
		bool hardware = false;
		unsigned int flags = 0;
		DWORD renderBitDepths = 0;
		const GUID *deviceGuid = NULL;
		if ( desc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION ) {
			if ( desc->dwDevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT ) {
				deviceGuid = &IID_IDirect3DTnLHalDevice;
				flags |= DEVICE_DESC_TRANSFORM_AND_LIGHT;
			} else {
				deviceGuid = &IID_IDirect3DHALDevice;
			}
			flags |= ( desc->dwDevCaps & D3DDEVCAPS_SEPARATETEXTUREMEMORIES ) ? DEVICE_DESC_SEPARATE_TEXTURE_MEMORIES : 0;
			flags |= ( desc->dwDeviceRenderBitDepth & DDBD_32 ) ? DEVICE_DESC_RENDERS_32_BIT : 0;
			renderBitDepths = desc->dwDeviceRenderBitDepth;
			hardware = true;
		} else {
			if ( !desc->dwDevCaps ) {
				return D3DENUMRET_OK;
			}
			deviceGuid = &IID_IDirect3DRGBDevice;
			flags |= ( desc->dwDevCaps & D3DDEVCAPS_SEPARATETEXTUREMEMORIES ) ? DEVICE_DESC_SEPARATE_TEXTURE_MEMORIES : 0;
			flags |= ( desc->dwDeviceRenderBitDepth & DDBD_32 ) ? DEVICE_DESC_RENDERS_32_BIT : 0;
			renderBitDepths = desc->dwDeviceRenderBitDepth;
			hardware = false;
		}

		bool windowed = ( !enumContext->driverGuid && ( enumContext->driverCaps->dwCaps2 & DDCAPS2_CANRENDERWINDOWED ) ) ? true : false;

		DDDEVICEIDENTIFIER2 identifier;
		enumContext->directDraw->GetDeviceIdentifier( &identifier, 0 );
		char *deviceName = new char[strlen( name ) + strlen( identifier.szDescription ) + 16];
		sprintf( deviceName, "%s on %s", name, identifier.szDescription );
		Ni3DDeviceDesc *device = new Ni3DDeviceDesc( deviceName, windowed, true, hardware,
			enumContext->driverGuid, deviceGuid, flags );
		delete [] deviceName;

		NiD3DModeEnumContext modeContext;
		modeContext.device = device;
		modeContext.renderBitDepths = renderBitDepths;
		enumContext->directDraw->EnumDisplayModes( 0, 0, &modeContext, DDDeviceObject::EnumDisplayModesCallback );

		if ( !enumContext->driverGuid && hardware ) {
			enumContext->devices->AddHead( device );
		} else {
			enumContext->devices->AddTail( device );
		}
	}
	return D3DENUMRET_OK;
}

/*
================
DDDeviceObject::DirectDrawEnumCallbackEx
================
*/
// FUNCTION: STBC 0x7C8C70
BOOL WINAPI DDDeviceObject::DirectDrawEnumCallbackEx( GUID *guid, LPSTR description, LPSTR name, LPVOID context, HMONITOR monitor ) {
	NiTList<const Ni3DDeviceDesc *> *driverDevices = (NiTList<const Ni3DDeviceDesc *> *)context;	// (name invented)
	IDirectDraw7 *driver;
	if ( !IsDirectDrawCreateEx() || directDrawCreateEx( guid, (LPVOID *)&driver, IID_IDirectDraw7, 0 ) != DD_OK ) {
		return DDENUMRET_OK;
	}
	CharacterizeDirectDrawObject( driver, guid, driverDevices );
	driver->Release();
	return DDENUMRET_OK;
}

/*
================
DDDeviceObject::DirectDrawEnumCallback
================
*/
// FUNCTION: STBC 0x7C8D90
BOOL WINAPI DDDeviceObject::DirectDrawEnumCallback( GUID *guid, LPSTR description, LPSTR name, LPVOID context ) {
	return DirectDrawEnumCallbackEx( guid, description, name, context, 0 );
}

/*
================
DDDeviceObject::GetDeviceDescriptions

Enumerates the drivers and their devices on the first call, and picks the
software, windowed and fullscreen devices: the windowed device is on the
primary display, preferring hardware transform and lighting, then hardware
rasterization; the fullscreen device prefers the same, on any driver.
================
*/
// FUNCTION: STBC 0x7C8EB0
const NiTList<const Ni3DDeviceDesc *> *DDDeviceObject::GetDeviceDescriptions() {
	if ( !devices ) {
		devices = new NiTList<const Ni3DDeviceDesc *>( 2 );

		// every driver, through DirectDrawEnumerateEx when DDRAW.DLL has it
		HMODULE module = GetModuleHandle( "DDRAW.DLL" );
		if ( module ) {
			LPDIRECTDRAWENUMERATEEXA enumerateEx = (LPDIRECTDRAWENUMERATEEXA)GetProcAddress( module, "DirectDrawEnumerateExA" );
			if ( enumerateEx ) {
				enumerateEx( DirectDrawEnumCallbackEx, devices,
					DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_DETACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES );
			} else {
				DirectDrawEnumerateA( DirectDrawEnumCallback, devices );
			}
		} else {
			DirectDrawEnumerateA( DirectDrawEnumCallback, devices );
		}

		NiTListIterator pos = devices->GetHeadPos();
		while ( pos ) {
			const Ni3DDeviceDesc *device = devices->GetNext( pos );
			if ( !device->IsHardware() ) {
				defSoftwareDev = device;
				break;
			}
		}

		pos = devices->GetHeadPos();
		while ( pos ) {
			const Ni3DDeviceDesc *device = devices->GetNext( pos );
			if ( device->IsWindowed() && !device->GetDriverGuid() ) {
				if ( device->GetFlags() & DEVICE_DESC_TRANSFORM_AND_LIGHT ) {
					defWindowedDev = device;
					break;
				}
				if ( device->IsHardware() ) {
					defWindowedDev = device;
				}
			}
		}

		if ( defWindowedDev && defWindowedDev->IsFullscreen() ) {
			defFullscreenDev = defWindowedDev;
		}

		pos = devices->GetHeadPos();
		while ( pos ) {
			const Ni3DDeviceDesc *device = devices->GetNext( pos );
			if ( device->IsFullscreen() ) {
				if ( !device->GetDriverGuid() ) {
					if ( device->GetFlags() & DEVICE_DESC_TRANSFORM_AND_LIGHT ) {
						defFullscreenDev = device;
						break;
					}
					if ( device->IsHardware() && !( defFullscreenDev->GetFlags() & DEVICE_DESC_TRANSFORM_AND_LIGHT ) ) {
						defFullscreenDev = device;
					}
				} else if ( !device->IsWindowed() && !( defFullscreenDev->GetFlags() & DEVICE_DESC_TRANSFORM_AND_LIGHT ) ) {
					defFullscreenDev = device;
				}
			}
		}
	}
	return devices;
}

/*
================
DDDeviceObject::SetDisplayMode

Fullscreen, takes the exclusive level (the multi-monitor one when there
are several DirectDraw objects) and sets a mode the device lists; in a
window, takes the normal level and reads the display's bit depth.
================
*/
// FUNCTION: STBC 0x7C9020
bool DDDeviceObject::SetDisplayMode( HWND window_, bool fullscreen_, unsigned int width, unsigned int height, unsigned int bitDepth_ ) {
	if ( displayModeSet ) {
		return true;
	}
	window = window_;

	if ( fullscreen_ ) {
		if ( !window ) {
			NiD3DRender::Error( "Creation failed: Fullscreen renderer requires a non-NULL top-level window handle" );
			return false;
		}
		if ( objects.GetSize() <= 1 ) {
			if ( directDraw->SetCooperativeLevel( window, DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT | DDSCL_EXCLUSIVE
					| DDSCL_MULTITHREADED ) != DD_OK ) {
				NiD3DRender::Error( "Creation failed: Set Cooperative Level failed" );
				return false;
			}
		} else {
			// several displays: the multi-monitor exclusive level
			if ( directDraw->SetCooperativeLevel( window, DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT | DDSCL_EXCLUSIVE
					| DDSCL_SETFOCUSWINDOW | DDSCL_CREATEDEVICEWINDOW | DDSCL_MULTITHREADED ) != DD_OK ) {
				NiD3DRender::Error( "Creation failed: Set Multimon Cooperative Level failed" );
				return false;
			}
		}
		displayModeSet = true;

		if ( displayDevice ) {
			bool supported = false;
			NiTListIterator pos = displayDevice->GetDisplayModes()->GetHeadPos();
			while ( pos ) {
				const Ni3DDeviceDesc::DisplayMode *mode = displayDevice->GetDisplayModes()->GetNext( pos );
				if ( mode->height == height && mode->width == width && mode->bitDepth == bitDepth_ ) {
					supported = true;
					break;
				}
			}
			if ( !supported ) {
				NiD3DRender::Error( "Creation failed: Desired fullscreen display mode not supported" );
				goto failed;
			}
		}

		if ( directDraw->SetDisplayMode( width, height, bitDepth_, 0, 0 ) != DD_OK ) {
			NiD3DRender::Error( "Creation failed: Set Display Mode failed" );
			goto failed;
		}
		bitDepth = bitDepth_;
		fullscreen = true;
	} else {
		if ( directDraw->SetCooperativeLevel( window, DDSCL_NORMAL | DDSCL_MULTITHREADED ) != DD_OK ) {
			NiD3DRender::Error( "Creation failed: Set Cooperative Level failed" );
			goto failed;
		}
		displayModeSet = true;
		DDSURFACEDESC2 desc;
		memset( &desc, 0, sizeof( desc ) );
		desc.dwSize = sizeof( desc );
		if ( directDraw->GetDisplayMode( &desc ) != DD_OK ) {
			NiD3DRender::Error( "Creation failed: Get Display Mode failed" );
			goto failed;
		}
		bitDepth = desc.ddpfPixelFormat.dwRGBBitCount;
	}
	return true;

failed:
	// back to the normal level
	directDraw->SetCooperativeLevel( window, DDSCL_NORMAL | DDSCL_MULTITHREADED );
	return false;
}

/*
================
DDDeviceObject::RestoreDisplayMode
================
*/
// FUNCTION: STBC 0x7C91E0
void DDDeviceObject::RestoreDisplayMode() {
	if ( fullscreen ) {
		if ( directDraw->RestoreDisplayMode() != DD_OK ) {
			NiD3DRender::Warning( "(Shutdown): Restore Display Mode failed" );
		}
		if ( directDraw->SetCooperativeLevel( window, DDSCL_NORMAL | DDSCL_MULTITHREADED ) != DD_OK ) {
			NiD3DRender::Warning( "(Shutdown): Set Cooperative Level failed" );
		}
	}
	fullscreen = false;
}

/*
================
DDDeviceObject::SetPrimarySurface

Only the first surface is kept; without an image, one is made of it.
================
*/
// FUNCTION: STBC 0x7C9230
void DDDeviceObject::SetPrimarySurface( IDirectDrawSurface7 *surface, NiDDBufferImage *image ) {
	if ( primarySurface || !surface ) {
		return;
	}
	primarySurface = surface;
	primarySurface->AddRef();
	if ( image ) {
		primaryImage = image;
	} else {
		primaryImage = NiDDBufferImage::Create( primarySurface, directDraw );
	}
}

/*
================
Ni3DDeviceDesc::AddDisplayMode
================
*/
// FUNCTION: STBC 0x7C9330
void Ni3DDeviceDesc::AddDisplayMode( unsigned int width, unsigned int height, unsigned int bitDepth ) {
	Ni3DDeviceDesc::DisplayMode *mode = new Ni3DDeviceDesc::DisplayMode;
	mode->width = width;
	mode->height = height;
	mode->bitDepth = bitDepth;
	modes->AddTail( mode );
}
