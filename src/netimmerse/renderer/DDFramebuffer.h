/*
===============================================================================

	DDFramebuffer.h

	A set of DirectDraw surfaces the renderer draws to: front and back
	buffers, a z-buffer and their images.

	Evidence: the creation functions (0x7C9E50 and 0x7CA030, "(Creation):
	Creating framebuffer object") allocate 0xC8 bytes and run the
	constructor (0x7C9CE0); the destructor (0x7CABB0) releases the two image
	pointers and the DirectDraw object; NiD3DRender's destructor deletes each
	frame buffer when the reference count at 0xC4 drops to zero ("(Shutdown):
	Destroying framebuffers"); the viewport set before a clear takes its
	width from 0x4C and its height from 0x48; SwapBuffers (0x7CAD30) flips
	the surface at 0x14, or in a window blits the surface at 0x18 into it
	with the DDBLTFX at 0x60 after mapping the client rectangle of the window
	at 0x58. The class name is DamageTool.exe's (its constructor
	DDFramebuffer::DDFramebuffer, 0x4A0680, is byte-identical to 0x7C9CE0),
	and AnimOnly.exe's asserts name the file DDFramebuffer.cpp.

===============================================================================
*/

#ifndef __DDFRAMEBUFFER_H__
#define __DDFRAMEBUFFER_H__

#include "NiPointer.h"
#include "NiImage.h"
#include "NiDDImage.h"
#include "NiD3D7.h"
#include "NiD3DPixelFormat.h"

class DDDeviceObject;
class Ni3DDeviceDesc;

// DDFramebuffer::mode (names invented)
#define FRAMEBUFFER_WINDOWED		0	// blitted into a window
#define FRAMEBUFFER_FLIPPING		1	// a fullscreen flipping chain; the back surface goes with the front
#define FRAMEBUFFER_OFFSCREEN		2	// an offscreen texture surface

// the flags of DDFramebuffer::Create (names invented)
#define FRAMEBUFFER_32_BIT			0x10	// a 32-bit fullscreen display mode, else 16-bit
#define FRAMEBUFFER_TRIPLE_BUFFER	0x20	// two back buffers when the driver can

class DDFramebuffer {
protected:
							DDFramebuffer();
							~DDFramebuffer();
public:

	// releases a reference; the last one deletes the frame buffer
	void					DecRefCount() { if ( --refCount == 0 ) delete this; }

	// a frame buffer on the DirectDraw object: mode 0 renders into a window,
	// 1 into a fullscreen flipping chain and 2 into an offscreen texture
	// surface (DamageTool.exe's names)
	static DDFramebuffer *	Create( DDDeviceObject *directDraw_, int mode, unsigned int flags, unsigned int width_,
										unsigned int height_, HWND window_, HWND focusWindow, IDirect3DDevice7 *device );
	// a frame buffer around the application's own surfaces: mode 0 in a
	// window, 1 a flipping chain (DamageTool.exe's names)
	static DDFramebuffer *	Create( DDDeviceObject *directDraw_, int mode, HWND window_,
													IDirectDrawSurface7 *front, IDirectDrawSurface7 *back );

	// the DirectDraw object for a new frame buffer: on the display device
	// when there is one, else on the default device (DamageTool.exe's name)
	static DDDeviceObject *	InitDevice( int unknown, const Ni3DDeviceDesc *device );
	// on the application's DirectDraw object
	static DDDeviceObject *	InitDeviceFromDDraw( IDirectDraw7 *directDraw, const Ni3DDeviceDesc &device );

protected:
	// a surface's size; false when its description fails (DamageTool.exe's name)
	static bool				GetSurfaceDims( IDirectDrawSurface7 *surface, unsigned int *width_, unsigned int *height_ );
	// a surface's description (DamageTool.exe's name)
	static bool				GetSurfaceDesc( IDirectDrawSurface7 *surface, DDSURFACEDESC2 &desc );


	// the surfaces and the pixel format of the two creation functions, and
	// the images of the surfaces (DamageTool.exe's names)
	bool					CreateBuffers( int mode, unsigned int flags, unsigned int width_, unsigned int height_,
											HWND window_, HWND focusWindow, bool videoMemory, IDirect3DDevice7 *device );
	bool					UseAppBuffers( int mode, HWND window_, IDirectDrawSurface7 *front, IDirectDrawSurface7 *back );
	bool					CreateBufferImages();

	// the front and back surfaces: a fullscreen flipping chain, or the
	// display's primary surface in a window (DamageTool.exe's names)
	bool					CreateOnscreenFlippingBuffers( bool tripleBuffer );
	bool					CreateWindowedFrontBuffer();
	// device: the renderer's device, when it adds a frame buffer; unused
	bool					CreateBackBuffer( bool videoMemory, bool texture, IDirect3DDevice7 *device );
public:
	bool					CreateZBuffer( bool videoMemory, DDPIXELFORMAT *format );
	// detaches the z-buffer from the back surface and releases it (DamageTool.exe's name)
	bool					ReleaseZBuffer();
protected:
	// gives a windowed front surface a clipper on the window (DamageTool.exe's name)
	bool					CreateClipper();
public:
	bool					SwapBuffers();		// "(Swap buffers):Error flipping surfaces"
	void					ReleaseBuffers();	// releases the surfaces
	bool					IsLost();
	bool					Restore();	// restores the surfaces
	// the surface the device renders to (AnimOnly.exe 0x513E80; name
	// invented)
	IDirectDrawSurface7 *	GetBackSurface() const { return backSurface; }
	// the DirectDraw object, the z-buffer, the width, the height and the
	// pixel format, as the renderer reads them (names invented; AnimOnly.exe
	// 0x513810, 0x513BA0, 0x513940, 0x513960, 0x513C00)
	DDDeviceObject *		GetDirectDraw() const { return directDraw; }
	IDirectDrawSurface7 *	GetZBuffer() const { return zBuffer; }
	unsigned int			GetWidth() const { return width; }
	unsigned int			GetHeight() const { return height; }
	NiDDPixelDesc *	GetPixelFormat() { return &pixelFormat; }
	// the back surface's image (name invented; AnimOnly.exe 0x5138A0)
	NiDDBufferImage *		GetBackImage() const { return backImage; }
	// the back (1) or front (2) image; a frame buffer without a front image
	// gives its back image (name invented; AnimOnly.exe 0x513980)
	bool					GetImage( int which, NiImage *&image ) {
								if ( which == 1 ) {
									if ( !backImage ) {
										return false;
									}
									image = backImage;
									return true;
								} else if ( which == 2 ) {
									if ( !frontImage ) {
										if ( !backImage ) {
											return false;
										}
										image = backImage;
									} else {
										image = frontImage;
									}
									return true;
								}
								return false;
							}

	DDDeviceObject *		directDraw;		// shared, reference counted
	unsigned int			bufferFlags;	// 0x20: the z-buffer was not attached (name invented)
	int						mode;			// FRAMEBUFFER_*
	// buffer images: the unwinds destroy them as NiDDBufferImage pointers (0x4177D0)
	NiPointer<NiDDBufferImage>	frontImage;	// "Front buffer surface image could not be created"
	NiPointer<NiDDBufferImage>	backImage;	// "Back buffer surface image could not be created"
	IDirectDrawSurface7 *	frontSurface;	// flipped, or blitted into in a window
	IDirectDrawSurface7 *	backSurface;	// the surface the device renders to
	IDirectDrawSurface7 *	zBuffer;		// "Error detaching ZBuffer surface from backbuffer"
	NiDDPixelDesc	pixelFormat;
	unsigned int			height;
	unsigned int			width;
	IUnknown *				unknown50;		// released by ReleaseBuffers; nothing sets it, here or in AnimOnly.exe's debug copy
	LPDIRECTDRAWCLIPPER		clipper;		// set on the front surface before a blit
	HWND					window;			// the window presented into
	bool					flipped;		// set once a flip went through (name invented)
	DDBLTFX					bltFX;			// for the windowed blit
	int						refCount;
};

#endif /* !__DDFRAMEBUFFER_H__ */
