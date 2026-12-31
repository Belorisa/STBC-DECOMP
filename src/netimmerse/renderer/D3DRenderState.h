/*
===============================================================================

	D3DRenderState.h

	The renderer's render state manager: a cache of the Direct3D device's
	render states and their capability limits.

	Evidence: the creation function (0x7D2230, "(Creation): Attempting to
	create render state manager") allocates 0x1E8 bytes and runs the
	constructor (0x7D1FF0) with the device and its description; its
	functions set device render states through IDirect3DDevice7::
	SetRenderState (slot 0x50) on the device at 0x04; NiD3DRender releases
	it through the reference count at 0x00 and its scalar deleting
	destructor (0x7C1300). The class name is DamageTool.exe's
	(D3DRenderState::D3DRenderState, 0x4A8930, byte-identical to 0x7D1FF0),
	and AnimOnly.exe's asserts name the file D3DRenderState.cpp.

	The blend table at 0xF8 is indexed by the alpha property's blend modes
	(ONE, ZERO, SRCCOLOR, INVSRCCOLOR, DESTCOLOR, INVDESTCOLOR, SRCALPHA,
	INVSRCALPHA, DESTALPHA, INVDESTALPHA, SRCALPHASAT, the Gamebryo order)
	and the test table at 0x124 by its test functions (ALWAYS, LESS, EQUAL,
	LESSEQUAL, GREATER, NOTEQUAL, GREATEREQUAL, NEVER). The reset (0x7D2460)
	sets the cached states, each followed by the render state it tracks.

===============================================================================
*/

#ifndef __D3DRENDERSTATE_H__
#define __D3DRENDERSTATE_H__

#include "NiPropertyState.h"
#include "NiD3D7.h"
#include "D3DMaterialState.h"

class NiColor;
class NiMatrix3;
class NiPoint3;
class NiAlphaProperty;
class NiFogProperty;
class NiStencilProperty;
class NiMaterialProperty;
class NiCorrectionProperty;
class NiDitherProperty;
class NiShadeProperty;
class NiSpecularProperty;
class NiWireframeProperty;
class NiTransparentProperty;
class NiZBufferProperty;

// FUNCTION: STBC 0x7C1300 ??_GD3DRenderState@@IAEPAXI@Z @netimmerse/renderer/NiDirect3D
class D3DRenderState {
protected:
							D3DRenderState( IDirect3DDevice7 *device_, const D3DDEVICEDESC7 &deviceDesc_ );
							~D3DRenderState();
public:

	// creates the manager for a device; the flags enable optional features
	// (DamageTool.exe's names)
	static D3DRenderState *	Create( IDirect3DDevice7 *device, const D3DDEVICEDESC7 &deviceDesc, bool hardware, bool zBuffer, bool stencil );

	void					IncRefCount() { refCount++; }

	// releases a reference; the last one deletes the manager
	void					DecRefCount() { if ( --refCount == 0 ) delete this; }

	// the flags set, cleared and tested by mask (names invented): AnimOnly.exe's
	// debug copies 0x520FB0, 0x520FE0 and 0x521040 (D3DRenderState.cpp), which
	// every flag change and test of the manager calls, as D3DTexturePipeline's
	void					SetFlag( unsigned int mask ) { flags |= mask; }
	void					ClearFlag( unsigned int mask ) { flags &= ~mask; }
	bool					IsFlagSet( unsigned int mask ) const { return ( mask & flags ) != 0; }
	// the alpha property blend modes the device takes, a bit per mode (names
	// invented; AnimOnly.exe 0x52BB80, 0x52BBA0, which
	// D3DTexturePipeline::ValidateMultipassMode calls)
	unsigned int			GetSourceBlendModes() const { return sourceBlendModes; }
	unsigned int			GetDestBlendModes() const { return destBlendModes; }
	// maxFogValue, kept above zero, and fogEndScale with it (names invented,
	// after NiRender::GetMaxFogValue and SetMaxFogValue, which call them;
	// AnimOnly.exe 0x5138D0, 0x5138F0)
	float					GetMaxFogValue() const { return maxFogValue; }
	void					SetMaxFogValue( float value ) {
								if ( value <= 0.0f ) {
									value = 1e-5f;
								}
								maxFogValue = value;
								fogEndScale = 1.0f / value - 1.0f;
							}

protected:
	void					ReadRenderStateCaps();
public:
	// the features of a property state the device can't render: 2 for an
	// alpha blend it can't do, 4 for a texture apply mode, 0x200000 for
	// stencilling (the bits as NiD3DRender's slots 15 and 16 return them)
	unsigned int			ValidateRenderState( const NiPropertyState &state );
protected:
	void					InitRenderModes();
public:
	// sets the device's render states for a property state (DamageTool.exe's name)
	void					UpdateRenderState( const NiPropertyState *state );
	// the camera's near and far distances (name invented)
	void					SetCameraRange( float nearDistance_, float farDistance_ ) {
								nearDistance = nearDistance_;
								farDistance = farDistance_;
								depthRange = farDistance_ - nearDistance_;
							}

	void					SetModelTransform( float scale, const NiMatrix3 &rotate, const NiPoint3 &translate );
protected:
	void					ApplyFogColor( const NiColor &color );	// DamageTool.exe's name
public:
	void					ApplyAlpha( const NiAlphaProperty *property );		// DamageTool.exe's name
protected:
	void					ApplyStencil( const NiStencilProperty *property );	// DamageTool.exe's name
	void					ApplyFog( const NiFogProperty *property );			// DamageTool.exe's name
	void					ApplyMaterial( const NiMaterialProperty *property );	// DamageTool.exe's name
	void					ApplyPerspectiveCorrect( const NiCorrectionProperty *property );	// DamageTool.exe's name
	void					ApplyDitherMode( const NiDitherProperty *property );		// DamageTool.exe's name
	void					ApplyShading( const NiShadeProperty *property );		// DamageTool.exe's name
	void					ApplySpecular( const NiSpecularProperty *property );	// DamageTool.exe's name
	void					ApplyTransparency( const NiTransparentProperty *property );	// DamageTool.exe's name
	void					ApplyWireframe( const NiWireframeProperty *property );	// DamageTool.exe's name
	void					ApplyZBuffer( const NiZBufferProperty *property );	// DamageTool.exe's name
public:
	void					NextFrame();						// forgets the properties applied, at the start of each frame
	void					SetAntiAlias( bool enable );		// toggles D3DRENDERSTATE_ANTIALIAS
	void					SetWBuffer( bool enable );		// toggles w-buffering (D3DRENDERSTATE_ZENABLE)

	// flags
	enum {
		PIXEL_FOG			= 0x01,		// the device fogs per pixel by z
		HARDWARE		= 0x02,		// Create's hardware (name invented)
		STENCIL				= 0x04,		// the z-buffer has stencil bits

		Z_BUFFER		= 0x08,		// Create's zBuffer: the frame buffer has a z-buffer (name invented)
		W_BUFFER			= 0x10		// the device supports w-buffering
	};

	int						refCount;
	IDirect3DDevice7 *		device;
	D3DDEVICEDESC7			deviceDesc;
	unsigned int			flags;
	D3DBLEND				blendModes[11];			// by alpha property blend mode
	D3DCMPFUNC				alphaTestFunctions[8];	// by alpha property test function
	unsigned int			sourceBlendModes;		// a bit per blendModes entry the device takes as a source
	unsigned int			destBlendModes;			// a bit per blendModes entry the device takes as a destination
	D3DBLEND				sourceBlend;			// D3DRENDERSTATE_SRCBLEND as set on the device
	D3DBLEND				destBlend;				// D3DRENDERSTATE_DESTBLEND as set on the device
	D3DCMPFUNC				alphaTestFunction;		// D3DRENDERSTATE_ALPHAFUNC as set on the device
	DWORD					alphaTestReference;		// D3DRENDERSTATE_ALPHAREF as set on the device
	const NiAlphaProperty *	alphaProperty;	// the alpha property last applied (0x7D29C0)
	D3DCOLOR				fogColor;		// D3DRENDERSTATE_FOGCOLOR as set on the device
	float					fogStart;		// D3DRENDERSTATE_FOGTABLESTART as set on the device; -1 at construction
	float					fogEnd;			// D3DRENDERSTATE_FOGTABLEEND as set on the device; -1 at construction
	float					nearDistance;	// the camera's: fog ends at the far plane
	float					farDistance;
	float					depthRange;		// far less near: scales the fog property's depth

	float					fogEndScale;	// 1 / maxFogValue - 1: the fog depth past the far plane where fog ends (name invented)
	float					maxFogValue;	// NiRender::SetMaxFogValue's, kept above zero
	bool					fog;			// D3DRENDERSTATE_FOGENABLE as set on the device
	bool					rangeFog;		// D3DRENDERSTATE_RANGEFOGENABLE as set on the device
	const NiFogProperty *	fogProperty;	// the fog property last applied (0x7D2B50)
	bool					perspectiveCorrection;	// D3DRENDERSTATE_TEXTUREPERSPECTIVE
	bool					dither;					// D3DRENDERSTATE_DITHERENABLE
	bool					gouraudShading;			// D3DRENDERSTATE_SHADEMODE
	bool					specular;				// D3DRENDERSTATE_SPECULARENABLE
	bool					stencil;				// D3DRENDERSTATE_STENCILENABLE
	bool					colorKey;				// D3DRENDERSTATE_COLORKEYENABLE
	bool					wireframe;				// D3DRENDERSTATE_FILLMODE
	bool					zWrite;					// D3DRENDERSTATE_ZWRITEENABLE
	bool					zTest;					// D3DRENDERSTATE_ZFUNC: LESSEQUAL, else ALWAYS
	bool					alphaBlend;				// D3DRENDERSTATE_ALPHABLENDENABLE
	bool					alphaTest;				// D3DRENDERSTATE_ALPHATESTENABLE
	D3DCMPFUNC				stencilTestFunctions[8];	// by stencil property test function
	D3DSTENCILOP			stencilActions[6];		// by stencil property action
	D3DMaterialState	materials;
	bool					normalizeNormals;	// D3DRENDERSTATE_NORMALIZENORMALS as set on the device
};

#endif /* !__D3DRENDERSTATE_H__ */
