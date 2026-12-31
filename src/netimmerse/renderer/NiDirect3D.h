/*
===============================================================================

	NiDirect3D.h

	The Direct3D 7 implementation of NiRender.

	Evidence: the static initializer at 0x7BFCB0 registers "NiD3DRender"
	with NiRender's NiRTTI as its base; the constructor (0x7BFE40) stores the
	vtable at 0x898984 (NiRender's 55 slots, no new ones) and gives the
	layout (0x2AC bytes, the size both creation functions allocate); the
	destructor (0x7C0EA0) logs each step of the shutdown ("(Shutdown):
	Destroying texture manager", "Releasing D3D device", "Destroying
	framebuffers", ...), which names the helper objects it owns.

	The map at 0xCC instantiates NiTMap<unsigned int, NiD3DRender::VBData *>: this unit
	emits its ~NiTMap (0x7C49A0), RemoveAll (0x7C4A10, out of line in the
	map's destructor, inline in the renderer's), KeyToHashIndex (0x7C4A70),
	IsKeysEqual (0x7C4A80), SetValue (0x7C4AA0), ClearValue (0x7C4AC0) and
	scalar deleting destructor (0x7C4B40), all byte-identical to retail;
	their annotations belong above the template definitions in NiTMap.h.

	The helper classes have no strings of their own; their names are
	DamageTool.exe's COFF symbols, whose functions are byte-identical to
	retail's (tools/sibling.py syms), and AnimOnly.exe's asserts name their
	files (DDDevice.cpp, DDFramebuffer.cpp, D3DRenderState.cpp, ...).

===============================================================================
*/

#ifndef __NIDIRECT3D_H__
#define __NIDIRECT3D_H__

#include "NiRender.h"
#include "NiStream.h"
#include "NiPoint3.h"
#include "NiBound.h"
#include "NiTMap.h"
#include "NiSystem.h"
#include "NiD3D7.h"
// none of the helper classes' headers: behind NiRender's registration the initialiser numbers of
// DamageTool.exe's nine objects that read this header count NiDDImage.h's four static members and
// NiD3DRender's own, and DDDeviceObject's or D3DTextureManager's only where the unit names them
#include "NiDDImage.h"
#include "Ni3DDeviceDesc.h"

class DDDeviceObject;
class DDFramebuffer;
class D3DLightState;
class D3DRenderState;
class D3DTextureManager;
class D3DTexturePipeline;
class D3DVBManager;

// the corners of the particle billboards slot 49 draws, with normals
// (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX1) and without
// (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1) (names invented)
struct NiD3DParticleNormalVertex {
	float					x;				// the position
	float					y;
	float					z;
	float					nx;				// the particle's normal
	float					ny;
	float					nz;
	D3DCOLOR				color;
	float					u;
	float					v;
};

struct NiD3DParticleVertex {
	float					x;				// the position
	float					y;
	float					z;
	D3DCOLOR				color;
	float					u;
	float					v;
};

// NiD3DRender::flags
#define RENDER_CAPS_STENCIL			0x80	// the z-buffer format has stencil bits

class NiD3DRender : public NiRender {
public:
	// how the renderer presents its frames (DamageTool.exe's type name; the
	// enumerators' names invented)
	enum ModeType {
		RENDER_WINDOWED,
		RENDER_FULLSCREEN
	};

	// the creation flags, a mask (DamageTool.exe's type name; USE_NOFLAGS,
	// USE_STENCIL and USE_16BITBUFFERS are Gamebryo 1.1.2's
	// NiDX8Renderer::FlagType's, with other values there; the other names
	// invented after them)
	enum FlagType {
		USE_NOFLAGS				= 0x00,
		USE_ZBUFFER				= 0x01,		// a z-buffer
		USE_DEEP_ZBUFFER		= 0x02,		// a z-buffer, deeper than 16 bits first
		USE_STENCIL				= 0x04,		// with stencil bits first
		USE_16BITBUFFERS		= 0x08,		// a 16-bit display mode, what CreateBuffers takes without USE_32BITBUFFERS
		USE_32BITBUFFERS		= 0x10,		// a 32-bit fullscreen display mode
		USE_TRIPLE_BUFFER		= 0x20,		// two back buffers when the driver can
		USE_NO_MULTITEXTURE		= 0x40		// leaves multitexturing uninitialized
	};

	// the kinds of device GetCompatibleDeviceDesc looks for (DamageTool.exe's
	// type name; the enumerators' names invented from the devices each takes)
	enum HW3DClass {
		HW3D_SOFTWARE,			// the software device
		HW3D_RASTERIZE,			// fails as a hardware kind, but takes the software device
		HW3D_ANY_HARDWARE,		// the transform and lighting device, or else the other hardware one
		HW3D_TRANSFORM			// the transform and lighting device
	};

	// why GetCompatibleDeviceDesc found no device (DamageTool.exe's type name;
	// the enumerators' names invented from the test that returns each; 2 to 4
	// are not returned)
	enum CreationError {
		CREATE_OK,
		CREATE_BAD_BIT_DEPTH,
		CREATE_NO_FULLSCREEN = 5,
		CREATE_NO_WINDOWED,
		CREATE_NO_SOFTWARE,
		CREATE_NO_HARDWARE,
		CREATE_NO_TRANSFORM,
		CREATE_NO_SURFACE
	};

	// an entry of the cached geometry map (DamageTool.exe's name: its map,
	// NiTMap<unsigned int, NiD3DRender::VBData *>, ~NiTMap 0x49B140): the
	// destructor releases the vertex buffer at 0x00 and frees the entry
	class VBData {
	public:
		IDirect3DVertexBuffer7 *	vertexBuffer;	// "(Shutdown): Vertex buffer has extra reference"
		unsigned int			revision;		// the data's revision ID (GetRevisionID) the buffer was made for
		bool					optimized;		// the buffer was optimized for the device
	};

	// the record CreateFromStream hands the stream (vtable 0x898A78; DamageTool.exe's
	// name, ~LinkRecord 0x49AEA0)
	// FUNCTION: STBC 0x7C47D0 ??_GLinkRecord@NiD3DRender@@UAEPAXI@Z @netimmerse/renderer/NiDirect3D
	// FUNCTION: STBC 0x7C47F0 ??1LinkRecord@NiD3DRender@@UAE@XZ @netimmerse/renderer/NiDirect3D
	class LinkRecord : public NiObject::LinkRecord {
	};

	// FUNCTION: STBC 0x7C0120 ?GetRTTI@NiD3DRender@@UBEPBVNiRTTI@@XZ @netimmerse/renderer/NiDirect3D
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiD3DRender();

	// NiRender overrides
	virtual const char *	GetDriverInfo();
	virtual unsigned int	GetFlags();
	virtual bool			IsTextureFormatAvailable( NiImage::TexFormat format );
	virtual unsigned int	ValidateRenderState( const NiPropertyState &state, const NiDynamicEffectState *effects );
	virtual unsigned int	ValidateProperties( NiPropertyState *state );
	virtual void			SwapBuffers();
	virtual void			ClearBuffer( const NiRect<float> *rect, unsigned int flags );
	virtual unsigned int	GetBackbufferWidth();
	virtual unsigned int	GetBackbufferHeight();
	virtual unsigned int	GetBackbufferBitsPerPixel();
	virtual NiImage *		GetBuffer( BufferType which );
	virtual void			ImageBlt( NiImage *image, const NiRect<unsigned int> *rect, unsigned int x, unsigned int y, bool keyed );
	virtual bool			SetBackgroundColor( const NiColor &color );
	virtual void			SetStencilClear( unsigned int clear );
	virtual float			GetMaxFogValue();
	virtual void			SetMaxFogValue( float fogValue );
	virtual bool			PrecacheTexture( NiImage *image, bool forceLoad, bool locked );
	virtual bool			PurgeAllTextures( bool purgeLocked );
	virtual bool			PurgeTexture( NiImage *image );
	virtual bool			GetTextureMemoryStats( unsigned int &total, unsigned int &available );
	virtual bool			GetTextureStats( unsigned int &loadedTextures, unsigned int &usedTextures, unsigned int &stateChanges, unsigned int &newTextures, unsigned int &evictedTextures );
	virtual unsigned int	GetTextureManagerStatus();
	virtual bool			SetMipmapSkipLevel( unsigned int skip );
	virtual unsigned int	GetMipmapSkipLevel();
	virtual void			SetMaxTextureSize( unsigned int size );
	virtual void			GetMaxTextureSize( unsigned int *width, unsigned int *height );
	virtual void			BeginPaint( NiCamera *camera );
	virtual void			EndPaint();
	virtual void			PurgeEffect( const NiDynamicEffect *effect );
	virtual void			SetCameraData( const NiPoint3 &location, const NiPoint3 &direction, const NiPoint3 &up,
										   const NiPoint3 &right, const NiFrustum &frustum, const NiRect<float> &port );
	virtual void			SetModelTransform( const NiPoint3 &translate, const NiMatrix3 &rotate, float scale );

	virtual void			PushScreenPolyTransform( bool orthographic );
	virtual void			PopScreenPolyTransform();
	virtual void			RenderShape( NiTriShapeData *data, const NiBound &bound );

	virtual void			RenderTriangles( NiTrianglesData *data, const NiBound &bound );
	virtual void			RenderTristrip( NiTriStripData *data, const NiBound &bound );

	virtual void			RenderTristrips( NiTriStripsData *data, const NiBound &bound );
	virtual void			RenderPoints( NiParticlesData *data, const NiBound &bound );
	virtual void			RenderLines( NiLinesData *data, const NiBound &bound );
	virtual void			RenderScreenPolyAlreadyPushedTransform( unsigned int vertexCount, const NiPoint3 *vertices, const NiPoint2 *textures, const NiColorA *colors );
	virtual void			UseClipPlanes( NiPlane **planes, unsigned int count, unsigned int sideCount, unsigned int planeMask );
	virtual bool			PreloadTexture( NiImage *image );
	virtual void			PurgeGeometryData( const NiGeometryData *data );

							NiD3DRender();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	// has NiImage create the renderer's NiDDImages (DamageTool.exe's name,
	// 0x496770, the same bytes)
	static int				NiUseDirect3D();

	// a renderer on a display device, the preferred one of its kind when
	// none is given; NULL on failure, with the reason in errorString
	// (DamageTool.exe's name)
	static NiD3DRender *	Create( ModeType mode, unsigned int width, unsigned int height, FlagType flags,
									HWND window, HWND focusWindow, const Ni3DDeviceDesc *device );
	// a renderer on the application's DirectDraw object and surfaces; NULL
	// when one is missing or on failure (DamageTool.exe's name)
	static NiD3DRender *	Create( ModeType mode, FlagType flags, HWND window, IDirectDraw7 *directDraw,
												IDirectDrawSurface7 *front, IDirectDrawSurface7 *back,
												const Ni3DDeviceDesc *device );
	// copies the device of a kind on the application's DirectDraw object
	// and checks it against the mode and the front surface; CREATE_OK or the
	// error (DamageTool.exe's name)
	static CreationError	GetCompatibleDeviceDesc( IDirectDraw7 *directDraw, ModeType mode, IDirectDrawSurface7 *front,
										  IDirectDrawSurface7 *back, HW3DClass kind, Ni3DDeviceDesc &device );

protected:
	// finds the device's z-buffer formats of each kind (DamageTool.exe's name)
	void					GetZBufferFormats( const GUID *deviceGuid );
	// creates the frame buffer, on the application's surfaces when given,
	// then the device and the managers (DamageTool.exe's name)
	bool					CreateDeviceAndBuffers( DDDeviceObject *directDraw, ModeType mode, FlagType flags, unsigned int width,
										unsigned int height, HWND window, HWND focusWindow,
										IDirectDrawSurface7 *front, IDirectDrawSurface7 *back );
	// whether the device has the capabilities the renderer needs:
	// perspective-correct textures and Gouraud shading (DamageTool.exe's
	// name)
	bool					TestRequiredCaps( const D3DDEVICEDESC7 &desc );
public:

	IDirect3DDevice7 *		GetD3DDevice();
	IDirectDraw7 *			GetDirectDraw();
protected:
	bool					LostSurfaceRestore();		// "(Runtime): Recovered from Alt-Tab or minimization of application"
	// the cached vertex buffer of the geometry data, made or refreshed when
	// the data changed
	IDirect3DVertexBuffer7 *	GetVertexBuffer( NiGeometryData *data, bool optimize );
	// draws the vertices, through the given vertex buffer or the data's
	// cached one, indexed when there are indices, in as many passes as the
	// texture pipeline needs (DamageTool.exe's name)
	void					DrawPrimitive( D3DPRIMITIVETYPE type, unsigned int vertexCount, unsigned short *indices,
										   unsigned int indexCount, NiGeometryData *data, IDirect3DVertexBuffer7 *vertexBuffer,
										   unsigned int textureSets, const NiPoint3 *normals );
	// draws the strips one after another from the data's cached vertex
	// buffer, in as many passes as the texture pipeline needs (DamageTool.exe's name)
	void					DrawMultiPrimitive( D3DPRIMITIVETYPE type, unsigned int vertexCount, unsigned short stripCount,
										const unsigned short *stripLists, const unsigned short *stripLengths, NiGeometryData *data );
public:

	// more frame buffers, by index: the main one is 0; 0 also reports a
	// failed creation (DamageTool.exe's names)
	unsigned int			CreateOffscreenFramebuffer( unsigned int width, unsigned int height );
	unsigned int			CreateWindowedFramebuffer( HWND window );
	void					DestroyFramebuffer( unsigned int index );
	bool					SetCurrentFramebuffer( unsigned int index );
	// a copy of the current back surface (DamageTool.exe's name)
	NiRawImageData *		ScreenshotCurrentFramebuffer();

	// picks the coordinate generation of the pipeline's reflection stages
	void					UseWorldSpaceSphereMapping( bool worldSpace );
	void					SetAntiAliasing( bool enable );

	void					SetWBuffering( bool enable );
	IDirectDrawSurface7 *	GetZBufferSurface();
	const NiPixelDesc **	GetTextureFormats();
	const Ni3DDeviceDesc *	GetCurrentDeviceDesc();

	// hands an image that goes to every texture manager (slot 5); cdecl
	static void				PurgeImage( NiDDImage *image );

	// DDDeviceObject's display devices, for the application (DamageTool.exe's names)
	static const NiTList<const Ni3DDeviceDesc *> *	GetDeviceDescriptions();
	static const Ni3DDeviceDesc *	GetDefaultWindowedDeviceDesc();
	static const Ni3DDeviceDesc *	GetDefaultFullscreenDeviceDesc();
	static const Ni3DDeviceDesc *	GetDefaultSoftwareDeviceDesc();

	// log lines on the debugger output: "NI D3D Renderer: %s", the same with
	// WARNING and ERROR; an error is also kept in errorString
	static void				Message( const char *text );
	static void				Warning( const char *text );
	static void				Error( const char *text );
	// keeps the text as the last error, or none (name invented; AnimOnly.exe
	// 0x514140, which Error calls)
	static void				SetErrorString( const char *text ) {
								if ( text ) {
									strncpy( errorString, text, sizeof( errorString ) - 1 );
								} else {
									errorString[0] = '\0';
								}
							}

	static const NiRTTI		rtti;

protected:
	IDirect3D7 *			direct3D;		// queried from the DirectDraw object
	IDirect3DDevice7 *		device;			// "(Shutdown): Releasing D3D device"
	NiTArray<DDFramebuffer *>	frameBuffers;	// "(Shutdown): Destroying framebuffers"
	DDFramebuffer *		frameBuffer;	// the one being rendered to
	// the device's z-buffer formats with the most depth bits: of 16 bits or
	// less, deeper without stencil, and deeper with stencil
	DDPIXELFORMAT			zBufferFormat16;
	DDPIXELFORMAT			zBufferFormatDeep;
	DDPIXELFORMAT			zBufferFormatStencil;
	DDPIXELFORMAT			zBufferFormat;	// of the z-buffer the device was created with
	D3DRenderState *		renderState;		// "render state manager"
	D3DTexturePipeline *	texturePipeline;	// "texture pipeline manager"
	D3DLightState *		lightManager;		// the lights of the scene
	D3DTextureManager *		textureManager;		// "texture manager"
	D3DVBManager *	vertexBufferManager;
	NiTMap<unsigned int, VBData *>	cachedGeometryData;	// "(Shutdown): Destroying cached geometry data" (the value type as AnimOnly.exe 0x512BE5 reads it)
	// cameraRight-inScene: names invented from their uses
	NiPoint3				cameraRight;		// NiPoint3::UNIT_X at construction
	NiPoint3				cameraUp;			// NiPoint3::UNIT_Y at construction
	NiPoint3				modelRight;			// cameraRight, then in the model space of the object drawn, scaled
	NiPoint3				modelUp;			// cameraUp, the same way
	NiBound					currentBound;		// the world bound of the object drawn
	NiBound					screenBound;		// the bound PushScreenPolyTransform draws with
	float					nearDistance;		// the camera's near distance; 0.1 at construction
	float					depthRange;			// its far less its near distance; 100.0 at construction
	D3DMATRIX				viewTransform;		// the camera's, set by SetCameraData
	D3DMATRIX				projectionTransform;	// the camera's, set by SetCameraData
	D3DMATRIX				screenPerspective;	// the screen polygons' projection with the camera's depth
	D3DMATRIX				identityTransform;	// the view and world transforms of the screen polygons
	D3DMATRIX				screenOrthographic;	// the screen polygons' orthographic projection
	D3DVIEWPORT7			viewport;		// set before each clear
	bool					clipping;			// the camera has active culling planes (UseClipPlanes): ProcessMultipassVertices' clip

	D3DCOLOR				backgroundColor;	// the clear color
	DWORD					clearStencil;		// the stencil clear value
	bool					transformAndLight;		// the device transforms and lights in hardware
	bool					multipassVertices;	// draws the passes through ProcessMultipassVertices; false at creation, never set
	unsigned int			flags;      		// device capability flags
	bool					inScene;		// set while between BeginScene and EndScene
};

#endif /* !__NIDIRECT3D_H__ */
