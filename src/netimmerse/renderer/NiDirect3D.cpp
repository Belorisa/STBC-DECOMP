// NiDirect3D.cpp -- the Direct3D 7 renderer

#include "NiRTLib.h"
#include <stdio.h>
#include <string.h>

// the renderer's own headers stand where DamageTool.exe's initialiser numbers count their static members: NiDirect3D.h's
// ahead of NiTextureModeProperty's registration, D3DTextureManager's ahead of NiMultiTextureProperty's, DDDeviceObject's
// and NiDDPixelDescTable's behind the last one. NiCamera.h first: retail registers NiAVObject (0x7BFB20) ahead of
// NiAccumulator (0x7BFB30), which NiDirect3D.h alone brings in before it
#include "NiCamera.h"
#include "NiLight.h"
// the data headers in alphabetical order: retail registers NiLinesData (0x7BFBD0) ahead of NiTriBasedGeomData
// (0x7BFBE0), then NiParticlesData, NiTextureProperty and NiTrianglesData (0x7BFC10)
#include "NiLinesData.h"
#include "NiParticlesData.h"
#include "NiTextureProperty.h"
#include "NiTrianglesData.h"
#include "NiTriShapeData.h"
#include "NiTriStripData.h"
#include "NiTriStripsData.h"
#include "NiDirect3D.h"
#include "NiTextureModeProperty.h"
#include "NiVertexColorProperty.h"
#include "D3DTexturePipeline.h"
#include "NiTextureEffect.h"
#include "D3DLightState.h"
#include "D3DRenderState.h"
#include "D3DVBManager.h"
#include "NiD3DTextureManager.h"
#include "DDDevice.h"
#include "DDFramebuffer.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007bfad0 _$E72
// FUNCTION: STBC 0x007bfae0 _$E76
// FUNCTION: STBC 0x007bfaf0 _$E80
// FUNCTION: STBC 0x007bfb00 _$E84
// FUNCTION: STBC 0x007bfb10 _$E88
// FUNCTION: STBC 0x007bfb20 _$E94
// FUNCTION: STBC 0x007bfb30 _$E98
// FUNCTION: STBC 0x007bfb40 _$E109
// FUNCTION: STBC 0x007bfb50 _$E123
// FUNCTION: STBC 0x007bfb60 _$E128
// FUNCTION: STBC 0x007bfb70 _$E137
// FUNCTION: STBC 0x007bfb80 _$E141
// FUNCTION: STBC 0x007bfb90 _$E148
// FUNCTION: STBC 0x007bfba0 _$E155
// FUNCTION: STBC 0x007bfbb0 _$E159
// FUNCTION: STBC 0x007bfbc0 _$E164
// FUNCTION: STBC 0x007bfbd0 _$E168
// FUNCTION: STBC 0x007bfbe0 _$E172
// FUNCTION: STBC 0x007bfbf0 _$E176
// FUNCTION: STBC 0x007bfc00 _$E181
// FUNCTION: STBC 0x007bfc10 _$E185
// FUNCTION: STBC 0x007bfc20 _$E189
// FUNCTION: STBC 0x007bfc30 _$E193
// FUNCTION: STBC 0x007bfc40 _$E197
// FUNCTION: STBC 0x007bfc50 _$E207
// FUNCTION: STBC 0x007bfc60 _$E212
// FUNCTION: STBC 0x007bfc70 _$E217
// FUNCTION: STBC 0x007bfc80 _$E222
// FUNCTION: STBC 0x007bfc90 _$E231
// FUNCTION: STBC 0x007bfca0 _$E235

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007c4ca0 _$E257
// FUNCTION: STBC 0x007bfa70 _$E17
// FUNCTION: STBC 0x007bfa90 _$E15
// FUNCTION: STBC 0x007bfaa0 _$E23
// FUNCTION: STBC 0x007bfac0 _$E21

// The library's copyright and version, which nothing reads. DamageTool.exe's symbol
// table has both names in this file's object, and Gamebryo keeps the pair at the head
// of its renderer's file (NiDX8Renderer.cpp).
// DATA: STBC 0x9766D8 _NDLCopyRight
static char NDLCopyRight[] = "Copyright 2000 Numerical Design, Ltd.";
// DATA: STBC 0x976700 _NetImmerseVersion
static char NetImmerseVersion[] = "NiDirect3D NetImmerse Version 3.1";

// FUNCTION: STBC 0x007bfcb0 _$E248
// FUNCTION: STBC 0x007bfcd0 _$E245
// DATA: STBC 0x9A1160 ?rtti@NiD3DRender@@2VNiRTTI@@B
const NiRTTI NiD3DRender::rtti( "NiD3DRender", &NiRender::rtti );

/*
================
NiD3DRender::RegisterLoader

Nothing calls it: the stream registers no renderer.
================
*/
// FUNCTION: STBC 0x7BFCF0 ?RegisterLoader@NiD3DRender@@SAHXZ
NiImplementRegister( NiD3DRender )

/*
================
NiD3DRender::NiD3DRender

Nothing is created here: the creation functions build the frame buffer, the
device and the managers.
================
*/
// FUNCTION: STBC 0x7BFE40
NiD3DRender::NiD3DRender() {
	frameBuffer = 0;
	direct3D = 0;
	device = 0;
	renderState = 0;
	texturePipeline = 0;
	lightManager = 0;
	textureManager = 0;
	backgroundColor = 0;
	clearStencil = 0;
	flags = 0;
	nearDistance = 0.1f;
	depthRange = 100.0f;

	screenPerspective._11 = 2.0f;
	screenPerspective._21 = 0.0f;
	screenPerspective._31 = -1.0f;
	screenPerspective._41 = 0.0f;
	screenPerspective._12 = 0.0f;
	screenPerspective._22 = 2.0f;
	screenPerspective._32 = -1.0f;
	screenPerspective._42 = 0.0f;
	screenPerspective._13 = 0.0f;
	screenPerspective._23 = 0.0f;
	screenPerspective._33 = 1.0f;
	screenPerspective._43 = 0.0f;
	screenPerspective._14 = 0.0f;
	screenPerspective._24 = 0.0f;
	screenPerspective._34 = 1.0f;
	screenPerspective._44 = 0.0f;

	screenOrthographic._11 = 2.0f;
	screenOrthographic._21 = 0.0f;
	screenOrthographic._31 = -1.0f;
	screenOrthographic._41 = 0.0f;
	screenOrthographic._12 = 0.0f;
	screenOrthographic._22 = 2.0f;
	screenOrthographic._32 = -1.0f;
	screenOrthographic._42 = 0.0f;
	screenOrthographic._13 = 0.0f;
	screenOrthographic._23 = 0.0f;
	screenOrthographic._33 = 1.0f;
	screenOrthographic._43 = 0.0f;
	screenOrthographic._14 = 0.0f;
	screenOrthographic._24 = 0.0f;
	screenOrthographic._34 = 0.0f;
	screenOrthographic._44 = 1.0f;

	memset( &identityTransform, 0, sizeof( identityTransform ) );
	identityTransform._11 = identityTransform._22 = identityTransform._33 = identityTransform._44 = 1.0f;

	cameraRight = NiPoint3::UNIT_X;
	cameraUp = NiPoint3::UNIT_Y;
	vertexBufferManager = 0;

	memset( &zBufferFormat16, 0, sizeof( zBufferFormat16 ) );
	memset( &zBufferFormatDeep, 0, sizeof( zBufferFormatDeep ) );
	memset( &zBufferFormatStencil, 0, sizeof( zBufferFormatStencil ) );
	memset( &zBufferFormat, 0, sizeof( zBufferFormat ) );

	memset( &viewport, 0, sizeof( viewport ) );
	viewport.dwX = 0;
	viewport.dwY = 0;
	viewport.dwWidth = 1;
	viewport.dwHeight = 1;
	viewport.dvMinZ = 0.0f;
	viewport.dvMaxZ = 1.0f;

	clipping = true;
	transformAndLight = false;
	multipassVertices = false;
	inScene = false;
}

/*
================
NiD3DRender::NiUseDirect3D

Has NiImage create NiDDImages. Both Create functions expand it; the SDK's
debug NetImmerse 3.1 calls it there (AnimOnly.exe 0x50DB2A). Nobody reads
the result.
================
*/
// FUNCTION: STBC 0x7C0150
int NiD3DRender::NiUseDirect3D() {
	NiDDImage::SetImageCreator();
	return 1;
}

/*
================
NiD3DRender::GetCompatibleDeviceDesc

Copies the device of the given kind on the application's DirectDraw object
into device, and checks that it can render in the mode and at the bit depth
of the front surface. Returns CREATE_OK, or the first test that failed.
HW3D_TRANSFORM fails with CREATE_NO_TRANSFORM even when it copied the
device.
================
*/
// FUNCTION: STBC 0x7C0160
NiD3DRender::CreationError NiD3DRender::GetCompatibleDeviceDesc( IDirectDraw7 *directDraw, ModeType mode, IDirectDrawSurface7 *front, IDirectDrawSurface7 *back,
								HW3DClass kind, Ni3DDeviceDesc &device ) {
	if ( !back || !front ) {
		return CREATE_NO_SURFACE;
	}

	NiTList<const Ni3DDeviceDesc *> devices( 2 );
	DDDeviceObject::CharacterizeDirectDrawObject( directDraw, 0, &devices );

	// the software device, the hardware one, and the transform and lighting one
	// for kind 2 and for kind 3 (name invented)
	// One array: retail reserves 16 bytes for the four, and the debug NetImmerse 3.1 (AnimOnly 0x50DB40) stores them in a row.
	const Ni3DDeviceDesc *found[4] = { 0, 0, 0, 0 };
	NiTListIterator pos = devices.GetHeadPos();
	while ( pos ) {
		const Ni3DDeviceDesc *candidate = devices.GetNext( pos );
		if ( candidate->GetDeviceGuid() == &IID_IDirect3DHALDevice ) {
			found[1] = candidate;
		} else if ( candidate->GetDeviceGuid() == &IID_IDirect3DTnLHalDevice ) {
			found[2] = candidate;
			found[3] = candidate;
		} else if ( candidate->GetDeviceGuid() == &IID_IDirect3DRGBDevice ) {
			found[0] = candidate;
		}
	}

	CreationError error = CREATE_OK;
	switch ( kind ) {
	case HW3D_SOFTWARE:
		if ( found[0] ) {
			device = *found[0];
		} else {
			error = CREATE_NO_SOFTWARE;
		}
		break;
	case HW3D_RASTERIZE:
		if ( found[0] ) {
			device = *found[0];
		} else {
			error = CREATE_NO_HARDWARE;
		}
		break;
	case HW3D_ANY_HARDWARE:
		if ( found[2] ) {
			device = *found[2];
		} else if ( found[1] ) {
			device = *found[1];
		} else {
			error = CREATE_NO_HARDWARE;
		}
		break;
	case HW3D_TRANSFORM:
		if ( found[3] ) {
			device = *found[3];
		}
		error = CREATE_NO_TRANSFORM;	// BUG: also set when the device was found and copied
		break;
	}

	while ( devices.GetSize() ) {
		delete (Ni3DDeviceDesc *)devices.RemoveHead();
	}
	if ( error != CREATE_OK ) {
		return error;
	}

	if ( mode == RENDER_FULLSCREEN ) {
		if ( !device.IsFullscreen() ) {
			return CREATE_NO_FULLSCREEN;
		}
	} else if ( !device.IsWindowed() ) {
		return CREATE_NO_WINDOWED;
	}

	DDSURFACEDESC2 desc;
	memset( &desc, 0, sizeof( desc ) );
	desc.dwSize = sizeof( desc );
	front->GetSurfaceDesc( &desc );
	unsigned int bitDepth = desc.ddpfPixelFormat.dwRGBBitCount;
	if ( bitDepth == 16 || ( bitDepth == 32 && ( device.GetFlags() & DEVICE_DESC_RENDERS_32_BIT ) ) ) {
		return CREATE_OK;
	}
	return CREATE_BAD_BIT_DEPTH;
}

/*
================
NiD3DRender::Create

Fullscreen takes the preferred fullscreen device, a window the preferred
device on the primary display, and either falls back to software. The
focus window defaults to the rendering window.
================
*/
// FUNCTION: STBC 0x7C09C0 ?Create@NiD3DRender@@SAPAV1@W4ModeType@1@IIW4FlagType@1@PAUHWND__@@2PBVNi3DDeviceDesc@@@Z
NiD3DRender *NiD3DRender::Create( ModeType mode, unsigned int width, unsigned int height, FlagType flags,
									HWND window, HWND focusWindow, const Ni3DDeviceDesc *device ) {
	Message( "(Creation): Attempting to create Direct3D renderer" );
	NiUseDirect3D();
	if ( !focusWindow ) {
		focusWindow = window;
	}

	DDFramebuffer::BufferType frameBufferMode = DDFramebuffer::FRAMEBUFFER_WINDOWED;
	if ( mode == RENDER_FULLSCREEN ) {
		frameBufferMode = DDFramebuffer::FRAMEBUFFER_FLIPPING;
		if ( !device ) {
			device = GetDefaultFullscreenDeviceDesc();
		}
	} else if ( !device ) {
		device = GetDefaultWindowedDeviceDesc();
	}
	if ( !device ) {
		device = GetDefaultSoftwareDeviceDesc();
		if ( !device ) {
			Error( "Creation failed: Could not find any Direct3D-compatible 3D hardware or software" );
			return 0;
		}
	}
	assert( device );

	NiD3DRender *render = new NiD3DRender;
	assert( render );
	DDDeviceObject *directDraw = DDFramebuffer::InitDevice( frameBufferMode, device );
	if ( !directDraw ) {
		goto failed;
	}
	if ( directDraw->GetDirectDraw()->QueryInterface( IID_IDirect3D7, (void **)&render->direct3D ) != DD_OK ) {
		Error( "Creation failed: Could not query Direct3D from DirectDraw" );
		goto failed;
	}
	if ( !render->CreateDeviceAndBuffers( directDraw, mode, flags, width, height, window, focusWindow, 0, 0 ) ) {
		goto failed;
	}
	directDraw->DecRefCount();
	Message( "(Creation): Renderer creation successful" );
	return render;

failed:
	if ( render->direct3D ) {
		render->direct3D->Release();
		render->direct3D = 0;
	}
	if ( directDraw ) {
		directDraw->DecRefCount();
	}
	delete render;
	return 0;
}

/*
================
NiD3DRender::Create

As Create, on the application's own DirectDraw object, display device and
front and back surfaces; the window is also the focus window.
================
*/
// FUNCTION: STBC 0x7C0C90 ?Create@NiD3DRender@@SAPAV1@W4ModeType@1@W4FlagType@1@PAUHWND__@@PAUIDirectDraw7@@PAUIDirectDrawSurface7@@4PBVNi3DDeviceDesc@@@Z
NiD3DRender *NiD3DRender::Create( ModeType mode, FlagType flags, HWND window, IDirectDraw7 *directDraw,
											  IDirectDrawSurface7 *front, IDirectDrawSurface7 *back,
											  const Ni3DDeviceDesc *device ) {
	Message( "(Creation): Attempting to create Direct3D renderer from app-supplied buffers" );
	NiUseDirect3D();
	if ( !device || !back || !front ) {
		return 0;
	}

	NiD3DRender *render = new NiD3DRender;
	DDDeviceObject *appDirectDraw = DDFramebuffer::InitDeviceFromDDraw( directDraw, *device );
	if ( !appDirectDraw ) {
		goto failed;
	}
	if ( appDirectDraw->GetDirectDraw()->QueryInterface( IID_IDirect3D7, (void **)&render->direct3D ) != DD_OK ) {
		Error( "Creation failed: Could not query Direct3D from DirectDraw" );
		goto failed;
	}
	if ( !render->CreateDeviceAndBuffers( appDirectDraw, mode, flags, 0, 0, window, window, front, back ) ) {
		goto failed;
	}
	appDirectDraw->DecRefCount();
	Message( "(Creation): Renderer creation successful" );
	return render;

failed:
	if ( render->direct3D ) {
		render->direct3D->Release();
		render->direct3D = 0;
	}
	if ( appDirectDraw ) {
		appDirectDraw->DecRefCount();
	}
	delete render;
	return 0;
}

/*
================
NiD3DRender::~NiD3DRender

Destroys the managers, the cached geometry, the device and the frame
buffers, logging each step.
================
*/
// FUNCTION: STBC 0x7C0EA0
// FUNCTION: STBC 0x7C0130 ??_GNiD3DRender@@UAEPAXI@Z
NiD3DRender::~NiD3DRender() {
	Message( "(Shutdown): Shutting down D3D Renderer" );

	delete lightManager;
	delete texturePipeline;

	Message( "(Shutdown): Destroying cached geometry data" );
	NiTMapIterator pos = cachedGeometryData.GetFirstPos();
	NiD3DRender::VBData *data = 0;
	while ( pos ) {
		unsigned int key;
		cachedGeometryData.GetNext( pos, key, data );
		if ( data ) {
			if ( data->vertexBuffer ) {
				ULONG references = data->vertexBuffer->Release();
				if ( references ) {
					Warning( "(Shutdown): Vertex buffer has extra reference" );
				}
			}
			delete data;
		}
	}
	cachedGeometryData.RemoveAll();
	Message( "(Shutdown): Finished destroying cached geometry data" );

	Message( "(Shutdown): Destroying texture manager" );
	if ( textureManager ) {
		textureManager->Release();
	}
	Message( "(Shutdown): Finished destroying texture manager" );

	if ( renderState ) {
		renderState->DecRefCount();
	}

	if ( device ) {
		Message( "(Shutdown): Releasing D3D device" );
		device->Release();
		device = 0;
		Message( "(Shutdown): Released D3D device" );
	}
	if ( direct3D ) {
		direct3D->Release();
		direct3D = 0;
	}

	delete vertexBufferManager;
	frameBuffer = 0;

	Message( "(Shutdown): Destroying framebuffers" );
	for ( unsigned int i = 0; i < frameBuffers.GetSize(); i++ ) {
		if ( frameBuffers.GetAt( i ) ) {
			frameBuffers.GetAt( i )->DecRefCount();
			frameBuffers.SetAt( i, 0 );
		}
	}
	Message( "(Shutdown): Finished destroying framebuffers" );

	Message( "(Shutdown): Finished shutting down D3D Renderer" );
}

/*
================
NiD3DRender::GetDirectDraw
================
*/
// FUNCTION: STBC 0x7C1320
IDirectDraw7 *NiD3DRender::GetDirectDraw() {
	return frameBuffer->GetDirectDraw()->GetDirectDraw();
}

/*
================
NiD3DRender::BeginPaint

Starts a frame: once the surfaces are usable, resets the per-frame state of
the managers and begins the scene.
================
*/
// FUNCTION: STBC 0x7C1330
void NiD3DRender::BeginPaint( NiCamera *camera ) {
	NiRender::BeginPaint( camera );
	if ( LostSurfaceRestore() ) {
		textureManager->NextFrame();
		lightManager->NextFrame();
		renderState->NextFrame();
		texturePipeline->ResetPasses();
		if ( device->BeginScene() == D3D_OK ) {
			inScene = true;
		}
	}
}

/*
================
NiD3DRender::EndPaint

Ends the scene, and counts the presentation on the back buffer image.
================
*/
// FUNCTION: STBC 0x7C13A0
void NiD3DRender::EndPaint() {
	NiRender::EndPaint();
	if ( inScene ) {
		if ( device->EndScene() == D3D_OK ) {
			inScene = false;
			if ( frameBuffer->GetBackImage() ) {
				frameBuffer->GetBackImage()->IncChangeCount();
			}
		}
	}
}

/*
================
NiD3DRender::SetAntiAliasing
================
*/
// FUNCTION: STBC 0x7C13E0
void NiD3DRender::SetAntiAliasing( bool enable ) {
	renderState->SetAntiAlias( enable );
}

/*
================
NiD3DRender::SetWBuffering
================
*/
// FUNCTION: STBC 0x7C1400
void NiD3DRender::SetWBuffering( bool enable ) {
	renderState->SetWBuffer( enable );
}

/*
================
NiD3DRender::GetMaxFogValue
================
*/
// FUNCTION: STBC 0x7C1420
float NiD3DRender::GetMaxFogValue() {
	return renderState->GetMaxFogValue();
}

/*
================
NiD3DRender::SetMaxFogValue

Sets the render state's value, kept above zero, and its reciprocal less one.
================
*/
// FUNCTION: STBC 0x7C1430
void NiD3DRender::SetMaxFogValue( float fogValue ) {
	renderState->SetMaxFogValue( fogValue );
}

/*
================
NiD3DRender::SwapBuffers

Shows the back buffer of the current frame buffer.
================
*/
// FUNCTION: STBC 0x7C1480
void NiD3DRender::SwapBuffers() {
	frameBuffer->SwapBuffers();
}

/*
================
NiD3DRender::ClearBuffer

Clears the current frame buffer: its back buffer (flag 1), the stencil
buffer (flag 2, when the z-buffer format has one) and the z-buffer (flag 4),
inside the rectangle given as fractions of the frame buffer (left, right,
top, bottom, from the bottom up), or all of it.
================
*/
// FUNCTION: STBC 0x7C1490
void NiD3DRender::ClearBuffer( const NiRect<float> *rect, unsigned int flags ) {
	if ( frameBuffer->IsLost() && !LostSurfaceRestore() ) {
		return;
	}

	DWORD clearFlags = ( ( flags & 1 ) ? D3DCLEAR_TARGET : 0 ) | ( ( flags & 4 ) ? D3DCLEAR_ZBUFFER : 0 ) |
		( ( ( flags & 2 ) && ( this->flags & RENDER_CAPS_STENCIL ) ) ? D3DCLEAR_STENCIL : 0 );

	D3DRECT clearRect;
	if ( !rect ) {
		clearRect.x1 = clearRect.y1 = 0;
		clearRect.x2 = frameBuffer->GetWidth();
		clearRect.y2 = frameBuffer->GetHeight();
	} else {
		float width = (float)frameBuffer->GetWidth();
		float height = (float)frameBuffer->GetHeight();
		clearRect.x1 = (LONG)( width * rect->left );
		clearRect.y1 = (LONG)( ( 1.0f - rect->top ) * height );
		clearRect.x2 = (LONG)( width * rect->right );
		clearRect.y2 = (LONG)( ( 1.0f - rect->bottom ) * height );
	}

	viewport.dwWidth = frameBuffer->GetWidth();
	viewport.dwHeight = frameBuffer->GetHeight();
	device->SetViewport( &viewport );
	device->Clear( 1, &clearRect, clearFlags, backgroundColor, 1.0f, clearStencil );
}

/*
================
NiD3DRender::SetBackgroundColor

The color the frame buffer is cleared to.
================
*/
// FUNCTION: STBC 0x7C15D0
bool NiD3DRender::SetBackgroundColor( const NiColor &color ) {
	backgroundColor = (unsigned char)( color.b * 255.0f ) | ( (unsigned char)( color.g * 255.0f ) << 8 ) | ( (unsigned char)( color.r * 255.0f ) << 16 );
	return true;
}

/*
================
NiD3DRender::SetStencilClear

Sets the value the stencil buffer is cleared to.
================
*/
// FUNCTION: STBC 0x7C1620
void NiD3DRender::SetStencilClear( unsigned int clear ) {
	clearStencil = clear;
}

/*
================
NiD3DRender::GetBuffer

The current frame buffer's back or front image; a frame buffer
without a front image shows its back image.
================
*/
// FUNCTION: STBC 0x7C1630
NiImage *NiD3DRender::GetBuffer( BufferType which ) {
	NiImage *image = 0;
	if ( frameBuffer->GetImage( which, image ) ) {
		return image;
	}
	return 0;
}

/*
================
NiD3DRender::GetBackbufferWidth

The width of the current frame buffer.
================
*/
// FUNCTION: STBC 0x7C1670
unsigned int NiD3DRender::GetBackbufferWidth() {
	return frameBuffer->GetWidth();
}

/*
================
NiD3DRender::GetBackbufferHeight

The height of the current frame buffer.
================
*/
// FUNCTION: STBC 0x7C1680
unsigned int NiD3DRender::GetBackbufferHeight() {
	return frameBuffer->GetHeight();
}

/*
================
NiD3DRender::GetBackbufferBitsPerPixel
================
*/
// FUNCTION: STBC 0x7C1690
unsigned int NiD3DRender::GetBackbufferBitsPerPixel() {
	return frameBuffer->pixelFormat.bitsPerPixel;
}

/*
================
NiD3DRender::PurgeEffect

Drops a light that is being deleted from the light manager; other effects
need nothing.
================
*/
// FUNCTION: STBC 0x7C16A0
void NiD3DRender::PurgeEffect( const NiDynamicEffect *effect ) {
	NiLight *light = NiDynamicCast( NiLight, effect );
	if ( light ) {
		lightManager->RemoveLight( *light );
	}
}

/*
================
NiD3DRender::SetCameraData

Sets the camera: the view transform from its frame, the projection from
its frustum and the viewport from the port, a fraction of the frame
buffer from the bottom up.
================
*/
// FUNCTION: STBC 0x7C16F0
void NiD3DRender::SetCameraData( const NiPoint3 &location, const NiPoint3 &direction, const NiPoint3 &up,
								 const NiPoint3 &right, const NiFrustum &frustum, const NiRect<float> &port ) {
	viewTransform._11 = right.x;
	viewTransform._12 = up.x;
	viewTransform._13 = direction.x;
	viewTransform._21 = right.y;
	viewTransform._22 = up.y;
	viewTransform._23 = direction.y;
	viewTransform._31 = right.z;
	viewTransform._32 = up.z;
	viewTransform._33 = direction.z;
	viewTransform._41 = -( right * location );
	viewTransform._42 = -( up * location );
	viewTransform._43 = -( direction * location );
	viewTransform._44 = 1.0f;
	viewTransform._14 = viewTransform._24 = viewTransform._34 = 0.0f;
	device->SetTransform( D3DTRANSFORMSTATE_VIEW, &viewTransform );

	modelRight = cameraRight = right;
	modelUp = cameraUp = up;

	if ( texturePipeline ) {
		texturePipeline->UpdateCameraTransforms( direction, up, right, location.x, location.y, location.z );
	}

	nearDistance = frustum.nearDistance;
	depthRange = frustum.farDistance - frustum.nearDistance;
	float width = frustum.right - frustum.left;
	float centerX = frustum.right + frustum.left;
	float height = frustum.top - frustum.bottom;
	float centerY = frustum.top + frustum.bottom;
	float invDepth = 1.0f / depthRange;
	projectionTransform._11 = 2.0f / width;
	projectionTransform._21 = 0.0f;
	projectionTransform._31 = -centerX / width;
	projectionTransform._41 = 0.0f;
	projectionTransform._12 = 0.0f;
	projectionTransform._22 = 2.0f / height;
	projectionTransform._32 = -centerY / height;
	projectionTransform._42 = 0.0f;
	projectionTransform._13 = 0.0f;
	projectionTransform._23 = 0.0f;
	projectionTransform._33 = invDepth * frustum.farDistance;
	// the debug copy (AnimOnly.exe 0x50EC69) has -( near * far * invDepth ); retail's bytes multiply in this order
	projectionTransform._43 = -( invDepth * frustum.nearDistance ) * frustum.farDistance;
	screenPerspective._33 = projectionTransform._33;
	screenPerspective._43 = projectionTransform._43;
	projectionTransform._14 = 0.0f;
	projectionTransform._24 = 0.0f;
	projectionTransform._34 = 1.0f;
	projectionTransform._44 = 0.0f;
	device->SetTransform( D3DTRANSFORMSTATE_PROJECTION, &projectionTransform );

	D3DVIEWPORT7 portViewport;
	memset( &portViewport, 0, sizeof( portViewport ) );
	portViewport.dwX = (DWORD)( frameBuffer->GetWidth() * port.left );
	portViewport.dwY = (DWORD)( ( 1.0f - port.top ) * frameBuffer->GetHeight() );
	portViewport.dwWidth = (DWORD)( ( port.right - port.left ) * frameBuffer->GetWidth() );
	portViewport.dwHeight = (DWORD)( ( port.top - port.bottom ) * frameBuffer->GetHeight() );
	portViewport.dvMinZ = 0.0f;
	portViewport.dvMaxZ = 1.0f;
	device->SetViewport( &portViewport );

	if ( renderState ) {
		renderState->SetCameraRange( frustum.nearDistance, frustum.farDistance );
	}
}

/*
================
NiD3DRender::UseClipPlanes

Only notes whether there are culling planes; the planes are not used.
================
*/
// FUNCTION: STBC 0x7C1A60
void NiD3DRender::UseClipPlanes( NiPlane **planes, unsigned int count, unsigned int sideCount, unsigned int planeMask ) {
	clipping = count ? true : false;
}

/*
================
NiD3DRender::SetModelTransform

Sets the world transform of the object drawn next, and the camera's right
and up vectors in its model space.
================
*/
// FUNCTION: STBC 0x7C1A80
void NiD3DRender::SetModelTransform( const NiPoint3 &translate, const NiMatrix3 &rotate, float scale ) {
	D3DMATRIX world;
	world._11 = rotate.GetEntry( 0, 0 ) * scale;
	world._12 = rotate.GetEntry( 1, 0 ) * scale;
	world._13 = rotate.GetEntry( 2, 0 ) * scale;
	world._21 = rotate.GetEntry( 0, 1 ) * scale;
	world._22 = rotate.GetEntry( 1, 1 ) * scale;
	world._23 = rotate.GetEntry( 2, 1 ) * scale;
	world._31 = rotate.GetEntry( 0, 2 ) * scale;
	world._32 = rotate.GetEntry( 1, 2 ) * scale;
	world._33 = rotate.GetEntry( 2, 2 ) * scale;
	world._41 = translate.x;
	world._42 = translate.y;
	world._43 = translate.z;
	world._14 = world._24 = world._34 = 0.0f;
	world._44 = 1.0f;

	device->SetTransform( D3DTRANSFORMSTATE_WORLD, &world );
	renderState->SetModelTransform( scale, rotate, translate );

	modelRight = cameraRight * rotate * scale;
	modelUp = cameraUp * rotate * scale;
}

/*
================
NiD3DRender::PushScreenPolyTransform

Inside a scene: restores the saved bound and puts identity view and world
transforms on the device, with one of the two fixed projections.
================
*/
// FUNCTION: STBC 0x7C1BF0
void NiD3DRender::PushScreenPolyTransform( bool orthographic ) {
	if ( !inScene ) {
		return;
	}
	NiRender::PushScreenPolyTransform( orthographic );
	currentBound = screenBound;
	device->SetTransform( D3DTRANSFORMSTATE_VIEW, &identityTransform );
	device->SetTransform( D3DTRANSFORMSTATE_WORLD, &identityTransform );
	if ( orthographic == true ) {
		device->SetTransform( D3DTRANSFORMSTATE_PROJECTION, &screenOrthographic );
	} else {
		device->SetTransform( D3DTRANSFORMSTATE_PROJECTION, &screenPerspective );
	}
}

/*
================
NiD3DRender::PopScreenPolyTransform

Puts the camera's view and projection transforms back on the device.
================
*/
// FUNCTION: STBC 0x7C1C70
void NiD3DRender::PopScreenPolyTransform() {
	device->SetTransform( D3DTRANSFORMSTATE_VIEW, &viewTransform );
	device->SetTransform( D3DTRANSFORMSTATE_PROJECTION, &projectionTransform );
}

/*
================
NiD3DRender::RenderShape

Draws an indexed triangle list (NiTriShapeData), with its world bound.
================
*/
// FUNCTION: STBC 0x7C1CA0
void NiD3DRender::RenderShape( NiTriShapeData *data, const NiBound &bound ) {
	assert( data );
	if ( !inScene ) {
		return;
	}
	if ( !data->GetTriList() || !data->GetActiveTriangleCount() ) {
		return;
	}
	currentBound = bound;
	DrawPrimitive( D3DPT_TRIANGLELIST, data->GetActiveVertexCount(), data->GetTriList(),
		data->GetActiveTriangleCount() * 3, data, 0, 0, 0 );
}

/*
================
NiD3DRender::RenderTriangles

Draws a triangle list without indices: three vertices per triangle.
================
*/
// FUNCTION: STBC 0x7C1D10
void NiD3DRender::RenderTriangles( NiTrianglesData *data, const NiBound &bound ) {
	assert( data );
	if ( !inScene ) {
		return;
	}
	currentBound = bound;
	DrawPrimitive( D3DPT_TRIANGLELIST, data->GetActiveTriangleCount() * 3, 0, 0, data, 0, 0, 0 );
}

/*
================
NiD3DRender::RenderTristrip

Draws one triangle strip without indices.
================
*/
// FUNCTION: STBC 0x7C1D60
void NiD3DRender::RenderTristrip( NiTriStripData *data, const NiBound &bound ) {
	assert( data );
	if ( !inScene ) {
		return;
	}
	currentBound = bound;
	DrawPrimitive( D3DPT_TRIANGLESTRIP, data->GetActiveVertexCount(), 0, 0, data, 0, 0, 0 );
}

/*
================
NiD3DRender::RenderTristrips

Draws the triangle strips of an NiTriStripsData, with its world bound.
================
*/
// FUNCTION: STBC 0x7C1DB0
void NiD3DRender::RenderTristrips( NiTriStripsData *data, const NiBound &bound ) {
	assert( data );
	if ( !inScene ) {
		return;
	}
	if ( !data->GetStripLists() || !data->GetStripCount() ) {
		return;
	}
	currentBound = bound;
	DrawMultiPrimitive( D3DPT_TRIANGLESTRIP, data->GetActiveVertexCount(), data->GetStripCount(),
		data->GetStripLists(), data->GetStripLengths(), data );
}

/*
================
NiD3DRender::RenderPoints

Draws the active particles of an NiParticlesData as camera-facing squares:
each particle's four corners lie its size times the radius along the
camera's right and up vectors (modelRight and modelUp, in the model
space) from its vertex, as two triangles each.
================
*/
// FUNCTION: STBC 0x7C1E10
void NiD3DRender::RenderPoints( NiParticlesData *data, const NiBound &bound ) {
	assert( data );
	assert( propertyState );
	if ( !inScene ) {
		return;
	}
	unsigned short particleCount = data->GetActiveParticleCount();
	if ( !particleCount ) {
		return;
	}
	currentBound = bound;

	unsigned int vertexCount = particleCount * 4;
	renderState->UpdateRenderState( propertyState );
	texturePipeline->UpdatePipeline( *propertyState, effectState, data->GetNormals() ? true : false, 1 );
	lightManager->SetState( effectState, propertyState->GetTexture()->GetImage() ? true : false,
		propertyState->GetTextureMode(), propertyState->GetVertexColor() );
	texturePipeline->SetupRenderingPass();
	unsigned short *indices = vertexBufferManager->ResizeTempPointConnectivity( vertexCount );

	NiColorA *colors = data->GetColors();
	float *sizes = data->GetSizes();
	float radius = data->GetRadius();
	NiPoint3 *vertices = data->GetVertices();
	NiPoint3 *normals = data->GetNormals();
	// the corner offsets: down and right, down and left
	NiPoint3 downRight = radius * ( modelUp - modelRight );
	NiPoint3 downLeft = radius * ( modelUp + modelRight );
	unsigned int i;

	if ( normals ) {
		IDirect3DVertexBuffer7 *vertexBuffer = vertexBufferManager->GetBuffer(
			D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX1, vertexCount );
		if ( !vertexBuffer ) {
			return;
		}
		NiD3DParticleNormalVertex *vertex = 0;
		DWORD size;
		if ( vertexBuffer->Lock( DDLOCK_WRITEONLY | DDLOCK_DISCARDCONTENTS, (void **)&vertex, &size ) != D3D_OK ) {
			return;
		}
		if ( colors ) {
			for ( i = 0; i < particleCount; i++ ) {
				D3DCOLOR color = RGBA_MAKE( FloatToInt( colors->r * 255.0f ), FloatToInt( colors->g * 255.0f ),
					FloatToInt( colors->b * 255.0f ), FloatToInt( colors->a * 255.0f ) );
				NiPoint3 left = *sizes * downLeft;
				NiPoint3 right = *sizes * downRight;

				NiPoint3 normal = *normals;

				NiPoint3 corner0 = *vertices - left;
				vertex->x = corner0.x;
				vertex->y = corner0.y;
				vertex->z = corner0.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = color;
				vertex->u = 0.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner1 = *vertices - right;
				vertex->x = corner1.x;
				vertex->y = corner1.y;
				vertex->z = corner1.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = color;
				vertex->u = 1.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner2 = *vertices + left;
				vertex->x = corner2.x;
				vertex->y = corner2.y;
				vertex->z = corner2.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = color;
				vertex->u = 1.0f;
				vertex->v = 1.0f;
				vertex++;
				NiPoint3 corner3 = *vertices + right;
				vertex->x = corner3.x;
				vertex->y = corner3.y;
				vertex->z = corner3.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = color;
				vertex->u = 0.0f;
				vertex->v = 1.0f;
				vertex++;

				vertices++;
				colors++;
				sizes++;
				normals++;
			}
		} else {
			for ( i = 0; i < particleCount; i++ ) {
				NiPoint3 left = *sizes * downLeft;
				NiPoint3 right = *sizes * downRight;

				NiPoint3 normal = *normals;

				NiPoint3 corner0 = *vertices - left;
				vertex->x = corner0.x;
				vertex->y = corner0.y;
				vertex->z = corner0.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 0.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner1 = *vertices - right;
				vertex->x = corner1.x;
				vertex->y = corner1.y;
				vertex->z = corner1.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 1.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner2 = *vertices + left;
				vertex->x = corner2.x;
				vertex->y = corner2.y;
				vertex->z = corner2.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 1.0f;
				vertex->v = 1.0f;
				vertex++;
				NiPoint3 corner3 = *vertices + right;
				vertex->x = corner3.x;
				vertex->y = corner3.y;
				vertex->z = corner3.z;
				vertex->nx = normal.x;
				vertex->ny = normal.y;
				vertex->nz = normal.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 0.0f;
				vertex->v = 1.0f;
				vertex++;

				vertices++;
				sizes++;
				normals++;
			}
		}
		vertexBuffer->Unlock();
		device->DrawIndexedPrimitiveVB( D3DPT_TRIANGLELIST, vertexBuffer, 0, vertexCount, indices, particleCount * 6, 0 );
	} else {
		IDirect3DVertexBuffer7 *vertexBuffer = vertexBufferManager->GetBuffer(
			D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, vertexCount );
		if ( !vertexBuffer ) {
			return;
		}
		NiD3DParticleVertex *vertex = 0;
		DWORD size;
		if ( vertexBuffer->Lock( DDLOCK_WRITEONLY | DDLOCK_DISCARDCONTENTS, (void **)&vertex, &size ) != D3D_OK ) {
			return;
		}
		if ( colors ) {
			for ( i = 0; i < particleCount; i++ ) {
				D3DCOLOR color = RGBA_MAKE( FloatToInt( colors->r * 255.0f ), FloatToInt( colors->g * 255.0f ),
					FloatToInt( colors->b * 255.0f ), FloatToInt( colors->a * 255.0f ) );
				NiPoint3 left = *sizes * downLeft;
				NiPoint3 right = *sizes * downRight;


				NiPoint3 corner0 = *vertices - left;
				vertex->x = corner0.x;
				vertex->y = corner0.y;
				vertex->z = corner0.z;
				vertex->color = color;
				vertex->u = 0.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner1 = *vertices - right;
				vertex->x = corner1.x;
				vertex->y = corner1.y;
				vertex->z = corner1.z;
				vertex->color = color;
				vertex->u = 1.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner2 = *vertices + left;
				vertex->x = corner2.x;
				vertex->y = corner2.y;
				vertex->z = corner2.z;
				vertex->color = color;
				vertex->u = 1.0f;
				vertex->v = 1.0f;
				vertex++;
				NiPoint3 corner3 = *vertices + right;
				vertex->x = corner3.x;
				vertex->y = corner3.y;
				vertex->z = corner3.z;
				vertex->color = color;
				vertex->u = 0.0f;
				vertex->v = 1.0f;
				vertex++;

				vertices++;
				colors++;
				sizes++;
			}
		} else {
			for ( i = 0; i < particleCount; i++ ) {
				NiPoint3 left = *sizes * downLeft;
				NiPoint3 right = *sizes * downRight;


				NiPoint3 corner0 = *vertices - left;
				vertex->x = corner0.x;
				vertex->y = corner0.y;
				vertex->z = corner0.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 0.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner1 = *vertices - right;
				vertex->x = corner1.x;
				vertex->y = corner1.y;
				vertex->z = corner1.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 1.0f;
				vertex->v = 0.0f;
				vertex++;
				NiPoint3 corner2 = *vertices + left;
				vertex->x = corner2.x;
				vertex->y = corner2.y;
				vertex->z = corner2.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 1.0f;
				vertex->v = 1.0f;
				vertex++;
				NiPoint3 corner3 = *vertices + right;
				vertex->x = corner3.x;
				vertex->y = corner3.y;
				vertex->z = corner3.z;
				vertex->color = 0xFFFFFFFF;
				vertex->u = 0.0f;
				vertex->v = 1.0f;
				vertex++;

				vertices++;
				sizes++;
			}
		}
		vertexBuffer->Unlock();
		device->DrawIndexedPrimitiveVB( D3DPT_TRIANGLELIST, vertexBuffer, 0, vertexCount, indices, particleCount * 6, 0 );
	}
}

/*
================
NiD3DRender::RenderLines

Draws the lines of an NiLinesData: each flagged vertex is joined to the
next one, and a flagged last vertex to the first.
================
*/
// FUNCTION: STBC 0x7C28A0
void NiD3DRender::RenderLines( NiLinesData *data, const NiBound &bound ) {
	assert( data );
	if ( !inScene ) {
		return;
	}
	currentBound = bound;
	unsigned short vertexCount = data->GetVertexCount();
	unsigned char *flags = data->GetFlags();
	// LINEAGE: AnimOnly.exe 0x5105F9 (NiDirect3D.cpp) reads the three arrays here too, unused
	NiPoint3 *vertices = data->GetVertices();
	NiPoint2 *textures = data->GetTextures();
	NiColorA *colors = data->GetColors();
	unsigned short *indices = vertexBufferManager->ResizeTempLineConnectivity( vertexCount * 2 );
	unsigned int indexCount = 0;
	unsigned short *index = indices;
	unsigned int last = vertexCount - 1;
	for ( unsigned int i = 0; i < last; i++ ) {
		if ( *flags ) {
			index[0] = i;
			index[1] = i + 1;
			index += 2;
			indexCount += 2;
		}
		flags++;
	}
	if ( *flags ) {
		index[0] = last;
		index[1] = 0;
		index += 2;		// LINEAGE: AnimOnly.exe 0x5105F9 (NiDirect3D.cpp) steps past the last line too
		indexCount += 2;
	}
	DrawPrimitive( D3DPT_LINELIST, vertexCount, indices, indexCount, data, 0, 0, 0 );
}

/*
================
NiD3DRender::RenderScreenPolyAlreadyPushedTransform

Draws a triangle fan from a vertex buffer the vertex buffer manager fills.
================
*/
// FUNCTION: STBC 0x7C2960
void NiD3DRender::RenderScreenPolyAlreadyPushedTransform( unsigned int vertexCount, const NiPoint3 *vertices, const NiPoint2 *textures, const NiColorA *colors ) {
	IDirect3DVertexBuffer7 *vertexBuffer = vertexBufferManager->PackScreenPolyVB( vertexCount, vertices, textures, colors, nearDistance, depthRange );
	if ( vertexBuffer ) {
		DrawPrimitive( D3DPT_TRIANGLEFAN, vertexCount, 0, 0, 0, vertexBuffer, textures != 0, 0 );
	}
}

/*
================
NiD3DRender::ValidateRenderState
================
*/
// FUNCTION: STBC 0x7C29C0
unsigned int NiD3DRender::ValidateRenderState( const NiPropertyState &state, const NiDynamicEffectState *effects ) {
	return texturePipeline->ValidateRenderState( state, effects ) | renderState->ValidateRenderState( state );
}

/*
================
NiD3DRender::ValidateProperties
================
*/
// FUNCTION: STBC 0x7C29F0
unsigned int NiD3DRender::ValidateProperties( NiPropertyState *state ) {
	return renderState->ValidateRenderState( *state );
}

/*
================
NiD3DRender::PreloadTexture

Hands the image to the texture manager; objects that are not NiDDImages go
as null.
================
*/
// FUNCTION: STBC 0x7C2A10
bool NiD3DRender::PreloadTexture( NiImage *image ) {
	return textureManager->PreloadTexture( NiDynamicCast( NiDDImage, image ) );
}

/*
================
NiD3DRender::PrecacheTexture
================
*/
// FUNCTION: STBC 0x7C2A70
bool NiD3DRender::PrecacheTexture( NiImage *image, bool forceLoad, bool locked ) {
	return textureManager->PrecacheTexture( NiDynamicCast( NiDDImage, image ), forceLoad, locked, -1 );
}

/*
================
NiD3DRender::PurgeAllTextures
================
*/
// FUNCTION: STBC 0x7C2AD0
bool NiD3DRender::PurgeAllTextures( bool purgeLocked ) {
	return textureManager->PurgeTextures( 0, purgeLocked, -1 );
}

/*
================
NiD3DRender::PurgeTexture
================
*/
// FUNCTION: STBC 0x7C2AF0
bool NiD3DRender::PurgeTexture( NiImage *image ) {
	return textureManager->PurgeTextures( static_cast<NiDDImage *>( image ), true, -1 );
}

/*
================
NiD3DRender::IsTextureFormatAvailable

True when the device has a pixel format of the texture format
(AnimOnly.exe 0x5109D4, NiDirect3D.cpp).
================
*/
// FUNCTION: STBC 0x7C2B10
bool NiD3DRender::IsTextureFormatAvailable( NiImage::TexFormat format ) {
	assert( format < NiImage::TEX_DEFAULT );
	return textureManager->GetTextureFormats()[format] ? true : false;
}

/*
================
NiD3DRender::GetZBufferSurface

The current frame buffer's z-buffer, if there is a frame buffer.
================
*/
// FUNCTION: STBC 0x7C2B30
IDirectDrawSurface7 *NiD3DRender::GetZBufferSurface() {
	// AnimOnly.exe 0x510A27 (NiDirect3D.cpp)
	return frameBuffer ? frameBuffer->GetZBuffer() : 0;
}

/*
================
NiD3DRender::GetD3DDevice
================
*/
// FUNCTION: STBC 0x7C2B40
IDirect3DDevice7 *NiD3DRender::GetD3DDevice() {
	return device;
}

/*
================
NiD3DRender::GetTextureFormats

The texture manager's format of each kind. DamageTool.exe declares it
returning const NiPixelDesc ** while the manager keeps NiDDPixelDesc
pointers, so the array is handed out through the base type.
================
*/
// FUNCTION: STBC 0x7C2B50
const NiPixelDesc **NiD3DRender::GetTextureFormats() {
	return (const NiPixelDesc **)textureManager->GetTextureFormats();
}

/*
================
NiD3DRender::GetFlags

The device capability flags.
================
*/
// FUNCTION: STBC 0x7C2B60
unsigned int NiD3DRender::GetFlags() {
	return flags;
}

/*
================
NiD3DRender::ImageBlt

Copies a rectangle of an image (all of it without one) into the current
frame buffer's back image at (x, y), clipped to the back image, through
the image's color key when keyed is set.
================
*/
// FUNCTION: STBC 0x7C2B70
void NiD3DRender::ImageBlt( NiImage *image, const NiRect<unsigned int> *rect, unsigned int x, unsigned int y, bool keyed ) {
	NiDDImage *ddImage = NiDynamicCast( NiDDImage, image );
	NiDDBufferImage *backImage = (NiDDBufferImage *)GetBuffer( BACK_BUFFER );

	IDirectDrawSurface7 *sourceSurface;
	IDirectDrawSurface7 *destSurface;
	if ( ddImage->GetDDSurface( frameBuffer->GetDirectDraw()->GetDirectDraw(), frameBuffer->GetPixelFormat(), false, sourceSurface ) &&
		backImage->GetDDSourceSurface( destSurface ) ) {
		DDBLTFX fx;
		memset( &fx, 0, sizeof( fx ) );
		fx.dwSize = sizeof( fx );
		fx.ddckSrcColorkey.dwColorSpaceLowValue = fx.ddckSrcColorkey.dwColorSpaceHighValue = 0;

		RECT source;
		if ( rect ) {
			source.left = rect->left;
			source.right = rect->right;
			source.top = rect->top;
			source.bottom = rect->bottom;
			if ( source.left > image->GetWidth() ) {
				source.left = image->GetWidth();
			}
			if ( source.right > image->GetWidth() ) {
				source.right = image->GetWidth();
			}
			if ( source.top > image->GetHeight() ) {
				source.top = image->GetHeight();
			}
			if ( source.bottom > image->GetHeight() ) {
				source.bottom = image->GetHeight();
			}
		} else {
			source.left = source.top = 0;
			source.right = image->GetWidth();
			source.bottom = image->GetHeight();
		}

		RECT dest;
		dest.left = x;
		dest.top = y;
		dest.right = dest.left + ( source.right - source.left );
		dest.bottom = dest.top + ( source.bottom - source.top );
		int over = dest.right - backImage->GetWidth();
		if ( over > 0 ) {
			dest.right -= over;
			source.right -= over;
		}
		over = dest.bottom - backImage->GetHeight();
		if ( over > 0 ) {
			dest.bottom -= over;
			source.bottom -= over;
		}

		if ( keyed ) {
			destSurface->Blt( &dest, sourceSurface, &source, DDBLT_KEYSRCOVERRIDE | DDBLT_WAIT, &fx );
		} else {
			destSurface->Blt( &dest, sourceSurface, &source, DDBLT_WAIT, &fx );
		}
	}
}

/*
================
NiD3DRender::GetDriverInfo
================
*/
// FUNCTION: STBC 0x7C2D30
const char *NiD3DRender::GetDriverInfo() {
	return frameBuffers.GetAt( 0 )->GetDirectDraw()->GetDisplayDevice()->GetName();
}

/*
================
NiD3DRender::GetTextureMemoryStats

The total and free texture memory of the display device.
================
*/
// FUNCTION: STBC 0x7C2D50
bool NiD3DRender::GetTextureMemoryStats( unsigned int &total, unsigned int &available ) {
	return frameBuffers.GetAt( 0 )->GetDirectDraw()->GetTextureMemory( &total, &available );
}

/*
================
NiD3DRender::GetTextureStats
================
*/
// FUNCTION: STBC 0x7C2DC0
bool NiD3DRender::GetTextureStats( unsigned int &loadedTextures, unsigned int &usedTextures, unsigned int &stateChanges, unsigned int &newTextures, unsigned int &evictedTextures ) {
	return textureManager->GetTextureStats( &loadedTextures, &usedTextures, &newTextures, &evictedTextures );
}

/*
================
NiD3DRender::GetTextureManagerStatus
================
*/
// FUNCTION: STBC 0x7C2E00
unsigned int NiD3DRender::GetTextureManagerStatus() {
	return textureManager->GetStatus();
}

/*
================
NiD3DRender::SetMipmapSkipLevel
================
*/
// FUNCTION: STBC 0x7C2E10
bool NiD3DRender::SetMipmapSkipLevel( unsigned int skip ) {
	textureManager->SetMipmapSkipLevel( skip );
	return true;
}

/*
================
NiD3DRender::SetMaxTextureSize

Sets both texture manager values that the new value does not exceed the
limit of.
================
*/
// FUNCTION: STBC 0x7C2E30
void NiD3DRender::SetMaxTextureSize( unsigned int size ) {
	// AnimOnly.exe 0x510EC5 (NiDirect3D.cpp; its vtable puts it two slots
	// earlier)
	textureManager->SetMaxTextureSize( size );
}

/*
================
NiD3DRender::GetMaxTextureSize

The two texture manager values, or their limits where they are unset.
================
*/
// FUNCTION: STBC 0x7C2E60
void NiD3DRender::GetMaxTextureSize( unsigned int *width, unsigned int *height ) {
	D3DTextureManager *manager = textureManager;
	if ( manager->maxTextureWidth ) {
		*width = manager->maxTextureWidth;
	} else {
		*width = manager->deviceMaxTextureWidth;
	}
	if ( manager->maxTextureHeight ) {
		*height = manager->maxTextureHeight;
	} else {
		*height = manager->deviceMaxTextureHeight;
	}
}

/*
================
NiD3DRender::GetMipmapSkipLevel
================
*/
// FUNCTION: STBC 0x7C2EA0
unsigned int NiD3DRender::GetMipmapSkipLevel() {
	// AnimOnly.exe 0x510EF5 (NiDirect3D.cpp; its vtable puts it two slots
	// earlier)
	return textureManager->GetMipmapSkipLevel();
}

/*
================
NiD3DRender::PurgeImage

Lets every texture manager drop what it holds for an image.
================
*/
// FUNCTION: STBC 0x7C2EB0
void NiD3DRender::PurgeImage( NiDDImage *image ) {
	NiTextureManagerList *node = D3DTextureManager::GetManagerList();
	while ( node ) {
		if ( node->GetItem() ) {
			node->GetItem()->PurgeTextures( image, true, -1 );
		}
		node = node->GetNext();
	}
}

/*
================
NiD3DRender::GetCurrentDeviceDesc

The display device the first frame buffer was created on.
================
*/
// FUNCTION: STBC 0x7C2EE0
const Ni3DDeviceDesc *NiD3DRender::GetCurrentDeviceDesc() {
	return frameBuffers.GetAt( 0 )->GetDirectDraw()->GetDisplayDevice();
}

/*
================
NiD3DRender::GetDeviceDescriptions

Every display device, enumerated on the first call.
================
*/
// FUNCTION: STBC 0x7C2EF0
const NiTList<const Ni3DDeviceDesc *> *NiD3DRender::GetDeviceDescriptions() {
	return DDDeviceObject::GetDeviceDescriptions();
}

/*
================
NiD3DRender::GetDefaultWindowedDeviceDesc

The device for a window.
================
*/
// FUNCTION: STBC 0x7C2F00
const Ni3DDeviceDesc *NiD3DRender::GetDefaultWindowedDeviceDesc() {
	return DDDeviceObject::GetWindowedDevice();
}

/*
================
NiD3DRender::GetDefaultFullscreenDeviceDesc

The device for the full screen.
================
*/
// FUNCTION: STBC 0x7C2F20
const Ni3DDeviceDesc *NiD3DRender::GetDefaultFullscreenDeviceDesc() {
	return DDDeviceObject::GetFullscreenDevice();
}

/*
================
NiD3DRender::GetDefaultSoftwareDeviceDesc

The software device.
================
*/
// FUNCTION: STBC 0x7C2F40
const Ni3DDeviceDesc *NiD3DRender::GetDefaultSoftwareDeviceDesc() {
	return DDDeviceObject::GetSoftwareDevice();
}


/*
================
NiD3DRender::CreateOffscreenFramebuffer

A frame buffer on an offscreen texture surface of the given size, on the
main frame buffer's DirectDraw object, with a z-buffer like the main one's.
It goes at the first free index past the main frame buffer's. Returns the
index, 0 on failure.
================
*/
// FUNCTION: STBC 0x7C2F60
unsigned int NiD3DRender::CreateOffscreenFramebuffer( unsigned int width, unsigned int height ) {
	DDDeviceObject *directDraw = frameBuffers.GetAt( 0 )->GetDirectDraw();
	DDFramebuffer *buffer = DDFramebuffer::Create( directDraw, DDFramebuffer::FRAMEBUFFER_OFFSCREEN, USE_NOFLAGS, width, height, 0, 0, device );
	if ( !buffer ) {
		return 0;
	}
	if ( frameBuffers.GetAt( 0 )->GetZBuffer() ) {
		if ( !buffer->CreateZBuffer( directDraw->GetDisplayDevice()->IsHardware(), &zBufferFormat ) ) {
			buffer->DecRefCount();
			return 0;
		}
	}
	unsigned int index;
	for ( index = 1; index < frameBuffers.GetSize(); index++ ) {
		if ( !frameBuffers.GetAt( index ) ) {
			break;
		}
	}
	frameBuffers.SetAtGrow( index, buffer );
	return index;
}

/*
================
NiD3DRender::CreateWindowedFramebuffer

A frame buffer presented into a window, otherwise as
CreateOffscreenFramebuffer. Returns its index, 0 on failure.
================
*/
// FUNCTION: STBC 0x7C30C0
unsigned int NiD3DRender::CreateWindowedFramebuffer( HWND window ) {
	DDDeviceObject *directDraw = frameBuffers.GetAt( 0 )->GetDirectDraw();
	DDFramebuffer *buffer = DDFramebuffer::Create( directDraw, DDFramebuffer::FRAMEBUFFER_WINDOWED, USE_NOFLAGS, 0, 0, window, 0, 0 );
	if ( !buffer ) {
		return 0;
	}
	if ( frameBuffers.GetAt( 0 )->GetZBuffer() ) {
		if ( !buffer->CreateZBuffer( directDraw->GetDisplayDevice()->IsHardware(), &zBufferFormat ) ) {
			buffer->DecRefCount();
			return 0;
		}
	}
	unsigned int index;
	for ( index = 1; index < frameBuffers.GetSize(); index++ ) {
		if ( !frameBuffers.GetAt( index ) ) {
			break;
		}
	}
	frameBuffers.SetAtGrow( index, buffer );
	return index;
}

/*
================
NiD3DRender::DestroyFramebuffer

Releases an added frame buffer and frees its index; the main frame buffer
(index 0) stays.
================
*/
// FUNCTION: STBC 0x7C3210
void NiD3DRender::DestroyFramebuffer( unsigned int index ) {
	if ( index && index < frameBuffers.GetSize() && frameBuffers.GetAt( index ) ) {
		frameBuffers.GetAt( index )->DecRefCount();
		frameBuffers.SetAt( index, 0 );
	}
}

/*
================
NiD3DRender::SetCurrentFramebuffer

Renders into the frame buffer at the index from now on, with a camera at
the origin looking down the x axis. False when there is none, or when the
device can't take its back surface (the current one stays).
================
*/
// FUNCTION: STBC 0x7C3290
bool NiD3DRender::SetCurrentFramebuffer( unsigned int index ) {
	if ( index >= frameBuffers.GetSize() ) {
		return false;
	}
	DDFramebuffer *buffer = frameBuffers.GetAt( index );
	if ( buffer ) {
		// the debug copy (AnimOnly.exe 0x51128D) neither tests SetRenderTarget nor puts the previous one back
		DDFramebuffer *previous = frameBuffer;
		frameBuffer = buffer;
		if ( buffer->IsLost() ) {
			LostSurfaceRestore();
		} else if ( device->SetRenderTarget( buffer->GetBackSurface(), 0 ) != D3D_OK ) {
			frameBuffer = previous;
			return false;
		}
		NiFrustum frustum;
		frustum.left = frustum.bottom = -1.0f;
		frustum.right = frustum.top = 1.0f;
		frustum.nearDistance = 0.1f;
		frustum.farDistance = 1.0f;
		SetCameraData( NiPoint3::ZERO, NiPoint3::UNIT_X, NiPoint3::UNIT_Y, NiPoint3::UNIT_Z,
			frustum, NiRect<float>( 0.0f, 1.0f, 1.0f, 0.0f ) );
		return true;
	}
	return false;
}

/*
================
NiD3DRender::UseWorldSpaceSphereMapping

Has the texture pipeline generate reflection coordinates through its
camera frame (PackWorldSphereEffect) or with the fixed sphere map (PackCameraSphereEffect).
================
*/
// FUNCTION: STBC 0x7C3380
void NiD3DRender::UseWorldSpaceSphereMapping( bool worldSpace ) {
	texturePipeline->SetWorldSpaceSphereMapping( worldSpace );
}

/*
================
NiD3DRender::ScreenshotCurrentFramebuffer

A new raw image of the current frame buffer's back surface, in the
surface's pixel format; NULL when there is no frame buffer or the surface
can't be read.
================
*/
// FUNCTION: STBC 0x7C33B0
NiRawImageData *NiD3DRender::ScreenshotCurrentFramebuffer() {
	if ( !frameBuffer ) {
		return 0;
	}
	NiPointer<NiDDBufferImage> image = frameBuffer->GetBackImage();
	if ( !image ) {
		return 0;
	}
	NiRawImageData *raw = new NiRawImageData;
	if ( image->CopyBufferToRawData( raw ) ) {
		return raw;
	}
	return 0;	// BUG: the image made above leaks when the surface can't be read
}

/*
================
NiD3DRender::CreateDeviceAndBuffers

Creates the frame buffer and the device, checks the device's capabilities
and creates the managers. With a z-buffer, the device is tried on the
z-buffer formats in the order the flags prefer until one takes.
================
*/
// FUNCTION: STBC 0x7C3480
bool NiD3DRender::CreateDeviceAndBuffers( DDDeviceObject *directDraw, ModeType mode, FlagType flags, unsigned int width,
								unsigned int height, HWND window, HWND focusWindow,
								IDirectDrawSurface7 *front, IDirectDrawSurface7 *back ) {
	// every failure after the frame buffer's creation goes to the one return
	// false, where the debug copy (AnimOnly.exe 0x511517) jumps to it too
	bool multitexture = ( flags & USE_NO_MULTITEXTURE ) ? false : true;
	DDFramebuffer::BufferType frameBufferMode = DDFramebuffer::FRAMEBUFFER_WINDOWED;
	if ( mode == RENDER_FULLSCREEN ) {
		frameBufferMode = DDFramebuffer::FRAMEBUFFER_FLIPPING;
	}
	if ( front || back ) {
		frameBuffer = DDFramebuffer::Create( directDraw, frameBufferMode, window, front, back );
	} else {
		frameBuffer = DDFramebuffer::Create( directDraw, frameBufferMode, flags, width, height, window, focusWindow, 0 );
	}
	if ( !frameBuffer ) {
		return false;
	}

	// ahead of the gotos, which can't pass an initialised local
	bool trueColor;
	NiFrustum frustum;
	bool hardware = directDraw->GetDisplayDevice()->IsHardware();
	frameBuffers.SetAtGrow( 0, frameBuffer );

	const GUID *deviceGuid = directDraw->GetDisplayDevice()->GetDeviceGuid();
	GetZBufferFormats( deviceGuid );
	DDPIXELFORMAT *zBufferFormats[3];

	if ( flags & ( USE_ZBUFFER | USE_DEEP_ZBUFFER ) ) {
		Message( "(Creation): Attempting to create z-buffer" );
		if ( flags & USE_STENCIL ) {
			if ( flags & USE_DEEP_ZBUFFER ) {
				zBufferFormats[0] = &zBufferFormatStencil;
				zBufferFormats[1] = &zBufferFormatDeep;
				zBufferFormats[2] = &zBufferFormat16;
			} else {
				zBufferFormats[0] = &zBufferFormatStencil;
				zBufferFormats[1] = &zBufferFormat16;
				zBufferFormats[2] = &zBufferFormatDeep;
			}
		} else {
			if ( flags & USE_DEEP_ZBUFFER ) {
				zBufferFormats[0] = &zBufferFormatDeep;
				zBufferFormats[1] = &zBufferFormatStencil;
				zBufferFormats[2] = &zBufferFormat16;
			} else {
				zBufferFormats[0] = &zBufferFormat16;
				zBufferFormats[1] = &zBufferFormatDeep;
				zBufferFormats[2] = &zBufferFormatStencil;
			}
		}

		for ( unsigned int i = 0; i < 3; i++ ) {
			device = 0;
			if ( frameBuffer->CreateZBuffer( hardware, zBufferFormats[i] ) ) {
				Message( "(Creation): Attempting to create Direct3D device" );
				if ( direct3D->CreateDevice( *deviceGuid, frameBuffer->GetBackSurface(), &device ) != D3D_OK ) {
					Warning( "(Creation): D3D device creation with attached z-buffer failed" );
					device = 0;
				}
			}
			if ( device ) {
				if ( frameBuffer->GetZBuffer() ) {
					Message( "(Creation): Z-buffer creation successful" );
					DDSURFACEDESC2 desc;
					memset( &desc, 0, sizeof( desc ) );
					desc.dwSize = sizeof( desc );
					frameBuffer->GetZBuffer()->GetSurfaceDesc( &desc );
					memcpy( &zBufferFormat, &desc.ddpfPixelFormat, sizeof( zBufferFormat ) );
				}
				break;
			}
			Message( "(Creation): Trying different Z-buffer format" );
			if ( !frameBuffer->ReleaseZBuffer() ) {
				Warning( "Creation failed: Error detaching ZBuffer surface from backbuffer" );
				break;
			}
		}
	} else {
		device = 0;
		Message( "(Creation): Attempting to create Direct3D device" );
		if ( direct3D->CreateDevice( *deviceGuid, frameBuffer->GetBackSurface(), &device ) != D3D_OK ) {
			device = 0;
		}
	}
	if ( !device ) {
		Error( "Creation failed: Cannot create D3D device" );
		goto failed;
	}
	Message( "(Creation): Direct3D device creation successful" );

	if ( zBufferFormat.dwFlags && ( zBufferFormat.dwFlags & DDPF_STENCILBUFFER ) ) {
		this->flags |= RENDER_CAPS_STENCIL;
		Message( "(Creation): Z-buffer format includes a Stencil buffer" );
	} else {
		this->flags &= ~RENDER_CAPS_STENCIL;
		Message( "(Creation): Z-buffer format does NOT include a Stencil buffer" );
	}

	D3DDEVICEDESC7 deviceDesc;
	memset( &deviceDesc, 0, sizeof( deviceDesc ) );
	device->GetCaps( &deviceDesc );
	Message( "(Creation): Checking Direct3D device for required capabilities" );
	if ( !TestRequiredCaps( deviceDesc ) ) {
		Error( "Creation failed: D3D device cannot support required capabilities" );
		goto failed;
	}
	Message( "(Creation): Direct3D device has all required capabilities" );

	if ( directDraw->GetDisplayDevice()->GetFlags() & DEVICE_DESC_TRANSFORM_AND_LIGHT ) {
		transformAndLight = true;
		vertexBufferManager = new D3DVBManager( direct3D, device, false );
	} else {
		transformAndLight = false;
		vertexBufferManager = new D3DVBManager( direct3D, device, true );
	}
	multipassVertices = false;
	if ( deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_WBUFFER ) {
		this->flags |= 0x200;
		Message( "(Creation): Direct3D device supports w-buffering" );
	}

	// the default camera: at the origin, looking down x
	frustum.left = frustum.bottom = -1.0f;
	frustum.right = frustum.top = 1.0f;
	frustum.nearDistance = 0.1f;
	frustum.farDistance = 1.0f;
	SetCameraData( NiPoint3::ZERO, NiPoint3::UNIT_X, NiPoint3::UNIT_Y, NiPoint3::UNIT_Z,
		frustum, NiRect<float>( 0.0f, 1.0f, 1.0f, 0.0f ) );

	trueColor = frameBuffer->GetDirectDraw()->GetBitDepth() > 16;
	textureManager = D3DTextureManager::Create( multitexture, trueColor, frameBuffer->GetDirectDraw()->GetDirectDraw(), device,
		deviceDesc, hardware );
	if ( !textureManager ) {
		goto failed;
	}
	renderState = D3DRenderState::Create( device, deviceDesc, hardware, frameBuffer->GetZBuffer() ? true : false,
		( this->flags & RENDER_CAPS_STENCIL ) ? true : false );
	if ( !renderState ) {
		goto failed;
	}
	texturePipeline = D3DTexturePipeline::Create( device, deviceDesc, renderState, textureManager, hardware );
	if ( !texturePipeline ) {
		goto failed;
	}
	if ( multitexture ) {
		Message( "(Creation): Attempting to initialize multitexturing" );
		texturePipeline->InitSinglePassMultitexture();
	}

	lightManager = new D3DLightState( device );
	this->flags |= 0x04;
	if ( textureManager->TestFlags( TEXTURE_MANAGER_SQUARE ) ) {
		Message( "(Creation): D3D device requires square textures" );
		this->flags |= 0x02;
	}
	if ( textureManager->SupportsAlpha() ) {
		Message( "(Creation): D3D device supports alpha blending" );
		this->flags |= 0x40;
	}
	this->flags |= 0x01;
	if ( trueColor ) {
		Message( "(Creation): D3D device is true color (24-32 bits)" );
		this->flags |= 0x100;
	}
	if ( hardware ) {
		this->flags |= 0x08;
	}
	assert( device );
	return true;

failed:
	return false;
}

/*
================
EnumZBufferCallback

The name is DamageTool.exe's (0x49A390, a file-local function in its symbol table).

Sorts each z-buffer format by its depth bits, less its stencil bits; a
stencil format wins only with more than one stencil bit.
================
*/
// FUNCTION: STBC 0x7C3DA0
static HRESULT CALLBACK EnumZBufferCallback( LPDDPIXELFORMAT format, LPVOID context ) {
	DDPIXELFORMAT **formats = (DDPIXELFORMAT **)context;
	if ( !( format->dwFlags & DDPF_ZBUFFER ) ) {
		return D3DENUMRET_OK;
	}

	bool stencil = ( format->dwFlags & DDPF_STENCILBUFFER ) ? true : false;
	DWORD stencilBits = stencil ? format->dwStencilBitDepth : 0;
	DWORD depthBits = format->dwZBufferBitDepth - stencilBits;
	if ( depthBits > 16 ) {
		if ( stencil ) {
			if ( formats[2]->dwStencilBitDepth <= 1 ) {
				if ( stencilBits > 1 ) {
					memcpy( formats[2], format, sizeof( DDPIXELFORMAT ) );
				}
			} else if ( stencilBits > 1 && depthBits > formats[2]->dwZBufferBitDepth ) {
				// BUG: the kept format's stencil bits aren't taken off its depth, as they are off the new one's
				memcpy( formats[2], format, sizeof( DDPIXELFORMAT ) );
			}
		} else if ( depthBits > formats[1]->dwZBufferBitDepth ) {
			memcpy( formats[1], format, sizeof( DDPIXELFORMAT ) );
		}
	} else if ( depthBits > formats[0]->dwZBufferBitDepth ) {
		memcpy( formats[0], format, sizeof( DDPIXELFORMAT ) );
	}
	return D3DENUMRET_OK;
}

/*
================
NiD3DRender::GetZBufferFormats

Keeps the deepest z-buffer format of 16 bits or less, the deepest without
stencil and the deepest with stencil; a kind the device lacks stays
zeroed.
================
*/
// FUNCTION: STBC 0x7C3E50
void NiD3DRender::GetZBufferFormats( const GUID *deviceGuid ) {
	memset( &zBufferFormat16, 0, sizeof( zBufferFormat16 ) );
	memset( &zBufferFormatDeep, 0, sizeof( zBufferFormatDeep ) );
	memset( &zBufferFormatStencil, 0, sizeof( zBufferFormatStencil ) );
	DDPIXELFORMAT *formats[3];
	formats[0] = &zBufferFormat16;
	formats[1] = &zBufferFormatDeep;
	formats[2] = &zBufferFormatStencil;
	direct3D->EnumZBufferFormats( *deviceGuid, EnumZBufferCallback, formats );
}

/*
================
NiD3DRender::TestRequiredCaps

Whether the device draws perspective-correct textures and Gouraud-shaded
color: the capabilities CreateDeviceAndBuffers requires. The debug copy
(AnimOnly.exe 0x51218E) tests them with two early returns.
================
*/
// FUNCTION: STBC 0x7C3EB0
bool NiD3DRender::TestRequiredCaps( const D3DDEVICEDESC7 &desc ) {
	if ( !( desc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_PERSPECTIVE ) ) {
		return false;
	}
	if ( !( desc.dpcTriCaps.dwShadeCaps & D3DPSHADECAPS_COLORGOURAUDRGB ) ) {
		return false;
	}
	return true;
}

/*
================
NiD3DRender::GetVertexBuffer

The data's cached vertex buffer, refilled when the data's revision
changed since it was made. Data that never changes gets its buffer
optimized for the device when asked; a buffer that was optimized is
remade when it is asked for unoptimized. Shaped as the debug copy
(AnimOnly.exe 0x5121C6, NiDirect3D.cpp: one return of the buffer local),
which also stores the revision of a remade buffer that is NULL; retail's
bytes test the buffer first.
================
*/
// FUNCTION: STBC 0x7C3ED0
IDirect3DVertexBuffer7 *NiD3DRender::GetVertexBuffer( NiGeometryData *data, bool optimize ) {
	// the debug copy also warns "(Shutdown): Vertex buffer has extra reference" after both releases; retail doesn't
	unsigned int id = data->GetID();
	NiD3DRender::VBData *entry = 0;
	IDirect3DVertexBuffer7 *vertexBuffer = 0;
	if ( cachedGeometryData.GetAt( id, entry ) ) {
		if ( entry->revision == data->GetRevisionID() ) {
			if ( !optimize && entry->optimized ) {
				if ( entry->vertexBuffer ) {
					entry->vertexBuffer->Release();
				}
				entry->vertexBuffer = vertexBufferManager->PackUntransformedVB( data, NULL );
				entry->optimized = false;
			}
			vertexBuffer = entry->vertexBuffer;
		} else {
			vertexBuffer = vertexBufferManager->PackUntransformedVB( data, entry->vertexBuffer );
			if ( entry->vertexBuffer != vertexBuffer ) {
				if ( entry->vertexBuffer ) {
					entry->vertexBuffer->Release();
				}
				entry->vertexBuffer = vertexBuffer;
				if ( optimize && data->IsStatic() && vertexBuffer ) {
					vertexBuffer->Optimize( device, 0 );
					entry->optimized = true;
				} else {
					entry->optimized = false;
				}
			}
			if ( vertexBuffer ) {
				entry->revision = data->GetRevisionID();
			}
		}
	} else {
		vertexBuffer = vertexBufferManager->PackUntransformedVB( data, NULL );
		entry = new NiD3DRender::VBData;
		entry->vertexBuffer = vertexBuffer;
		entry->revision = data->GetRevisionID();
		if ( optimize && data->IsStatic() && vertexBuffer ) {
			vertexBuffer->Optimize( device, 0 );
			entry->optimized = true;
		} else {
			entry->optimized = false;
		}
		cachedGeometryData.SetAt( id, entry );
	}
	return vertexBuffer;
}

/*
================
NiD3DRender::DrawPrimitive

Applies the object's properties and lights, then draws, once per pass of
the texture pipeline.
================
*/
// FUNCTION: STBC 0x7C40D0
void NiD3DRender::DrawPrimitive( D3DPRIMITIVETYPE type, unsigned int vertexCount, unsigned short *indices,
								 unsigned int indexCount, NiGeometryData *data, IDirect3DVertexBuffer7 *vertexBuffer,
								 unsigned int textureSets, const NiPoint3 *normals ) {
	if ( !vertexCount ) {
		return;
	}
	if ( !vertexBuffer ) {
		textureSets = data->GetTextureSets();
		normals = data->GetNormals();
	}
	textureSets = textureSets > 8 ? 8 : textureSets;

	assert( propertyState );
	renderState->UpdateRenderState( propertyState );
	bool passes = texturePipeline->UpdatePipeline( *propertyState, effectState, normals ? true : false, textureSets );
	lightManager->SetState( effectState, propertyState->GetTexture()->GetImage() ? true : false,
		propertyState->GetTextureMode(), propertyState->GetVertexColor() );

	if ( passes && multipassVertices ) {
		if ( !vertexBuffer ) {
			vertexBuffer = GetVertexBuffer( data, false );
			if ( !vertexBuffer ) {
				return;
			}
		}
		IDirect3DVertexBuffer7 *passBuffer = texturePipeline->ProcessMultipassVertices( lightManager->GetLighting(), clipping, vertexCount, textureSets, vertexBuffer );
		if ( !passBuffer ) {
			return;
		}
		bool more = texturePipeline->SetupRenderingPass();
		while ( true ) {
			if ( indices ) {
				device->DrawIndexedPrimitiveVB( type, passBuffer, 0, vertexCount, indices, indexCount, 0 );
			} else {
				device->DrawPrimitiveVB( type, passBuffer, 0, vertexCount, 0 );
			}
			if ( more ) {
				more = texturePipeline->SetupRenderingPass();
			} else {
				break;
			}
		}
		texturePipeline->ResetPasses();
	} else {
		if ( !vertexBuffer ) {
			vertexBuffer = GetVertexBuffer( data, true );
			if ( !vertexBuffer ) {
				return;
			}
		}
		bool more = texturePipeline->SetupRenderingPass();
		while ( true ) {
			if ( indices ) {
				device->DrawIndexedPrimitiveVB( type, vertexBuffer, 0, vertexCount, indices, indexCount, 0 );
			} else {
				device->DrawPrimitiveVB( type, vertexBuffer, 0, vertexCount, 0 );
			}
			if ( more ) {
				more = texturePipeline->SetupRenderingPass();
			} else {
				break;
			}
		}
	}
}

/*
================
NiD3DRender::DrawMultiPrimitive

Applies the object's properties and lights, then draws each strip from
the data's cached vertex buffer, once per pass of the texture pipeline.
================
*/
// FUNCTION: STBC 0x7C42C0
void NiD3DRender::DrawMultiPrimitive( D3DPRIMITIVETYPE type, unsigned int vertexCount, unsigned short stripCount,
							  const unsigned short *stripLists, const unsigned short *stripLengths, NiGeometryData *data ) {
	unsigned int textureSets = data->GetTextureSets();
	textureSets = textureSets > 8 ? 8 : textureSets;
	assert( stripLists );
	if ( !vertexCount ) {
		return;
	}

	assert( propertyState );
	renderState->UpdateRenderState( propertyState );
	texturePipeline->UpdatePipeline( *propertyState, effectState, data->GetNormals() ? true : false, textureSets );
	lightManager->SetState( effectState, propertyState->GetTexture()->GetImage() ? true : false,
		propertyState->GetTextureMode(), propertyState->GetVertexColor() );

	IDirect3DVertexBuffer7 *vertexBuffer = GetVertexBuffer( data, true );
	if ( !vertexBuffer ) {
		return;
	}
	if ( multipassVertices ) {
		IDirect3DVertexBuffer7 *passBuffer = texturePipeline->ProcessMultipassVertices( lightManager->GetLighting(), clipping, vertexCount, textureSets, vertexBuffer );
		if ( !passBuffer ) {
			return;
		}
		bool more = texturePipeline->SetupRenderingPass();
		while ( true ) {
			const unsigned short *indices = stripLists;
			for ( unsigned int i = 0; i < stripCount; i++ ) {
				device->DrawIndexedPrimitiveVB( type, passBuffer, 0, vertexCount, (unsigned short *)indices, stripLengths[i], 0 );
				indices += stripLengths[i];
			}
			if ( more ) {
				more = texturePipeline->SetupRenderingPass();
			} else {
				break;
			}
		}
		texturePipeline->ResetPasses();
	} else {
		bool more = texturePipeline->SetupRenderingPass();
		while ( true ) {
			const unsigned short *indices = stripLists;
			for ( unsigned int i = 0; i < stripCount; i++ ) {
				device->DrawIndexedPrimitiveVB( type, vertexBuffer, 0, vertexCount, (unsigned short *)indices, stripLengths[i], 0 );
				indices += stripLengths[i];
			}
			if ( more ) {
				more = texturePipeline->SetupRenderingPass();
			} else {
				break;
			}
		}
	}
}

/*
================
NiD3DRender::PurgeGeometryData

Drops the vertex buffer cached for geometry data that is being deleted.
================
*/
// FUNCTION: STBC 0x7C44C0
void NiD3DRender::PurgeGeometryData( const NiGeometryData *data ) {
	unsigned int id = data->GetID();
	NiD3DRender::VBData *geometry = 0;
	if ( cachedGeometryData.GetAt( id, geometry ) ) {
		if ( geometry->vertexBuffer ) {
			// the debug copy (AnimOnly.exe 0x512B1E) warns about an extra reference here; retail doesn't
			geometry->vertexBuffer->Release();
		}
		delete geometry;
		geometry = 0;
		cachedGeometryData.RemoveAt( id );
	}
}

/*
================
NiD3DRender::LostSurfaceRestore

Once the frame buffer's surfaces were lost (Alt-Tab or minimization),
drops the cached vertex buffers, restores the surfaces and puts the back
surface back under the device. False while the surfaces cannot be used.
The back surface is read through the frame buffer's accessor, as the SDK's
debug NetImmerse 3.1 does (AnimOnly.exe 0x512BE5, NiDirect3D.cpp); BC's
version also checks SetRenderTarget, which 3.1 doesn't.
================
*/
// FUNCTION: STBC 0x7C45B0
bool NiD3DRender::LostSurfaceRestore() {
	if ( frameBuffer->IsLost() ) {
		NiTMapIterator pos = cachedGeometryData.GetFirstPos();
		NiD3DRender::VBData *data = 0;
		while ( pos ) {
			unsigned int key;
			cachedGeometryData.GetNext( pos, key, data );
			if ( data ) {
				if ( data->vertexBuffer ) {
					ULONG references = data->vertexBuffer->Release();
					if ( references ) {
						Warning( "(Shutdown): Vertex buffer has extra reference" );
					}
				}
				delete data;
			}
		}
		cachedGeometryData.RemoveAll();

		if ( frameBuffer->Restore() ) {
			Message( "(Runtime): Recovered from Alt-Tab or minimization of application" );
			if ( device->SetRenderTarget( frameBuffer->GetBackSurface(), 0 ) != D3D_OK ) {
				return false;
			}
			textureManager->LostSurfaceRestore();
			return true;
		}
		return false;
	}
	return true;
}

/*
================
NiD3DRender::CreateFromStream

Creates a renderer and loads it, with a record of its own.
================
*/
// FUNCTION: STBC 0x7C4740
void NiD3DRender::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiD3DRender *render = new NiD3DRender;
	stream.SetLoadRecord( new NiD3DRender::LinkRecord );
	render->LoadBinary( stream );
	object = render;
}

/*
================
NiD3DRender::LoadBinary
================
*/
// FUNCTION: STBC 0x7C4800
void NiD3DRender::LoadBinary( NiStream &stream ) {
	NiRender::LoadBinary( stream );
}

/*
================
NiD3DRender::LinkObject
================
*/
// FUNCTION: STBC 0x7C4810
void NiD3DRender::LinkObject( NiStream &stream ) {
	NiRender::LinkObject( stream );
}

/*
================
NiD3DRender::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7C4820
bool NiD3DRender::RegisterStreamables( NiStream &stream ) {
	return NiRender::RegisterStreamables( stream );
}

/*
================
NiD3DRender::SaveBinary
================
*/
// FUNCTION: STBC 0x7C4830
void NiD3DRender::SaveBinary( NiStream &stream ) {
	NiRender::SaveBinary( stream );
}

/*
================
NiD3DRender::IsEqual
================
*/
// FUNCTION: STBC 0x7C4840
bool NiD3DRender::IsEqual( NiObject *object ) {
	return NiRender::IsEqual( object );
}

/*
================
NiD3DRender::Message
================
*/
// FUNCTION: STBC 0x7C4850
void NiD3DRender::Message( const char *text ) {
	char buffer[256];
	_snprintf( buffer, sizeof( buffer ) - 2, "NI D3D Renderer: %s\n", text );
	NiOutputDebugString( buffer );
}

/*
================
NiD3DRender::Warning
================
*/
// FUNCTION: STBC 0x7C4880
void NiD3DRender::Warning( const char *text ) {
	char buffer[256];
	_snprintf( buffer, sizeof( buffer ) - 2, "NI D3D Renderer WARNING: %s\n", text );
	NiOutputDebugString( buffer );
}

/*
================
NiD3DRender::Error

Logs the error and keeps it as the last error.
================
*/
// FUNCTION: STBC 0x7C48B0
void NiD3DRender::Error( const char *text ) {
	char buffer[256];
	_snprintf( buffer, sizeof( buffer ) - 2, "NI D3D Renderer ERROR: %s\n", text );
	NiOutputDebugString( buffer );
	SetErrorString( text );
}

