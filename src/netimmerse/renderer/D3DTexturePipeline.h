/*
===============================================================================

	D3DTexturePipeline.h

	The renderer's texture pipeline manager: it maps texturing properties to
	texture stage setups, single pass or multipass, from what the device's
	multitexturing can do.

	Evidence: the creation function (0x7CCD10, "(Creation): Attempting to
	create texture pipeline manager") allocates 0x1D90 bytes; the
	constructor (0x7CBE60) and the destructor (0x7CCA90) give the layout:
	six alpha properties, eight 0x30-byte records and nine arrays or single
	members of 0x68-byte texture stages, each with its own unwind state; the
	capability checks log the multitexture modes it found ("(Creation):
	Number of available single-pass multitexture modes", ...). The class
	names are DamageTool.exe's (D3DTexturePipeline::D3DTexturePipeline,
	0x4A27D0, paired with 0x7CBE60), and AnimOnly.exe's asserts name the
	file D3DTexturePipeline.cpp.

===============================================================================
*/

#ifndef __D3DTEXTUREPIPELINE_H__
#define __D3DTEXTUREPIPELINE_H__

// Retail registers the alpha and stencil properties ahead of NiRender.h's run in
// this class's unit (0x8D6778-0x8D6794), and one after the other in NiDirect3D's
// too (0x8D6674, 0x8D6678).
#include "NiAlphaProperty.h"
#include "NiStencilProperty.h"
#include "NiDirect3D.h"
#include "D3DTextureManager.h"
#include "NiD3D7.h"
#include "NiPointer.h"
#include "NiImage.h"
#include "NiDDImage.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiMultiTextureProperty.h"
#include "NiTextureModeProperty.h"
#include <string.h>

class D3DRenderState;
class NiPropertyState;
class NiDynamicEffectState;
class NiTextureEffect;

class D3DVBManager;

/*
================
NiD3DTextureOps

A texture mode's stage operations. The name is invented.
================
*/
struct NiD3DTextureOps {
	unsigned int			unknown00;		// nothing reads or writes it
	DWORD					colorOp;		// D3DTOP_
	DWORD					alphaOp;		// D3DTOP_
};

class D3DTexturePipeline {
public:
	// the blending setups of the passes and the multitexture modes, indices of
	// alphaProperties, multiTextureOps and multiTexturePasses (DamageTool.exe's
	// type name; the enumerators' names invented from the blend modes and
	// stage 1's color operation)
	enum MTextBlend {
		BLEND_ADD,							// one, one
		BLEND_ALPHA_ADD,					// source alpha, one
		BLEND_ALPHA,						// source alpha, inverse source alpha
		BLEND_MULTIPLY,						// zero, source color
		BLEND_MULTIPLY_2X					// the detail map: D3DTOP_MODULATE2X in a single pass, no blending of its own
	};

	// One texture stage's setup: the image and the stage's texture transform.
	// The constructor is 0x7D0EE0 and the destructor 0x7CCA70, both emitted
	// for the pipeline's arrays. The name is DamageTool.exe's
	// (D3DTexturePipeline::TextureSettings::TextureSettings, 0x4A7800).
	// FUNCTION: STBC 0x7CCA70 ??1TextureSettings@D3DTexturePipeline@@QAE@XZ @netimmerse/renderer/D3DTexturePipeline
	class TextureSettings {
	public:
								TextureSettings();

		NiPointer<NiDDImage>	image;
		unsigned int			textureFormat;	// the texture manager's GetTextureFormat for the image; 7 (none) at construction (name invented)
		unsigned int			filterMode;		// NiTextureModeProperty::FilterMode
		DWORD					addressU;		// D3DTADDRESS_; wrap at construction
		DWORD					addressV;		// D3DTADDRESS_; wrap at construction
		DWORD					texCoordIndex;	// D3DTSS_TEXCOORDINDEX: the coordinate set, or a D3DTSS_TCI_ generation mode
		D3DMATRIX				transform;		// identity at construction
		bool					projected;		// a perspective projection: its coordinates take textureTransformFlags (name invented)
		MTextBlend				blend;			// the pass's blending setup (BLEND_); BLEND_MULTIPLY at construction
		bool					vertexColor;	// its stage takes the vertex color; true at construction (name invented)
		unsigned int			source;			// the address of what the stage was set up from: the texture property, a multi-texture map or a texture effect (name invented)
	};

	// The texture stage states last set on one of the device's stages; the
	// pipeline keeps one per stage and sets a state on the device only when it
	// changes. Only its reference at 0x18 is constructed (0x7CCA40) and
	// destroyed (0x7CCA50). The class name is DamageTool.exe's
	// (D3DTexturePipeline::DeviceStage::DeviceStage, 0x4A33B0); the member
	// names are invented from the stage states 0x7CFD60 sets from them.
	// FUNCTION: STBC 0x7CCA40 ??0DeviceStage@D3DTexturePipeline@@QAE@XZ @netimmerse/renderer/D3DTexturePipeline
	// FUNCTION: STBC 0x7CCA50 ??1DeviceStage@D3DTexturePipeline@@QAE@XZ @netimmerse/renderer/D3DTexturePipeline
	class DeviceStage {
	public:
		DWORD					colorOp;		// D3DTOP_
		DWORD					colorArg1;		// D3DTA_
		DWORD					colorArg2;		// D3DTA_
		DWORD					alphaOp;		// D3DTOP_
		DWORD					alphaArg1;		// D3DTA_
		DWORD					alphaArg2;		// D3DTA_
		NiPointer<NiDDImage>	texture;		// set on the device stage
		DWORD					texCoordIndex;	// D3DTSS_TEXCOORDINDEX
		DWORD					addressU;		// D3DTADDRESS_; set on the device for both directions
		DWORD					addressV;		// D3DTADDRESS_
		unsigned int			filterMode;		// the NetImmerse filter mode, a row of filterModes
		unsigned int			transformMode;	// D3DTSS_TEXTURETRANSFORMFLAGS as set: 0 disabled, 1 two coordinates, 2 the pipeline's textureTransformFlags (name invented)
	};

	// flags (names invented from the device capabilities they copy)
	enum {
		INDEPENDENT_UV		= 0x01,			// D3DPTADDRESSCAPS_INDEPENDENTUV
		TRILINEAR			= 0x02,			// both stages filter trilinearly in a single pass
		SEPARATE_MEMORIES	= 0x04,			// D3DDEVCAPS_SEPARATETEXTUREMEMORIES
		VERTEX_COLOR_LAST	= 0x08,			// single passes take the vertex color in the last stage
		STAGE1_TRILINEAR	= 0x10,			// stage 1 filters trilinearly in a single pass
		INDEPENDENT_ADDRESSING	= 0x20,		// the stages address apart in a single pass
		HARDWARE			= 0x40,			// the device is a hardware device
		DECAL_ALPHA			= 0x80,			// D3DPTBLENDCAPS_DECALALPHA
		PROJECTED			= 0x100			// D3DPTEXTURECAPS_PROJECTED
	};

	// the flags set, cleared and tested by mask (names invented): AnimOnly.exe's debug copies
	// 0x52B910, 0x52B940, 0x52B970 and 0x52B9A0 (D3DTexturePipeline.cpp), which every flag
	// change and test of the pipeline calls
	void					SetFlag( unsigned int mask ) { flags |= mask; }
	void					ClearFlag( unsigned int mask ) { flags &= ~mask; }
	bool					IsFlagSet( unsigned int mask ) const { return ( mask & flags ) != 0; }
	bool					IsFlagClear( unsigned int mask ) const { return ( mask & flags ) == 0; }

	// a multitexture mode a single pass draws (multiTexturePasses)
	enum {
		SINGLE_PASS			= 0x80
	};

	// "(Creation): Attempting to create texture pipeline manager" (DamageTool.exe's name)
	static D3DTexturePipeline *	Create( IDirect3DDevice7 *device, const D3DDEVICEDESC7 &deviceDesc,
											D3DRenderState *renderState, D3DTextureManager *textureManager, bool hardware );

protected:
							D3DTexturePipeline( IDirect3DDevice7 *device_, const D3DDEVICEDESC7 &deviceDesc_,
												  D3DRenderState *renderState_, D3DTextureManager *textureManager_ );
public:
							~D3DTexturePipeline();

	// sets the stages up for an object's properties and effects and returns
	// the flags of what they ask for that the device can't give
	unsigned int			ValidateRenderState( const NiPropertyState &state, const NiDynamicEffectState *effects );
protected:
	void					ClearProjectedTextures();
	// the default states of the first three stages, kept and set on the
	// device (DamageTool.exe's name)
	void					InitPipeline();
public:
	// draws two screen triangles to validate the stage setup with (name
	// invented)
	void					DrawTestTriangles();

	// the camera's frame: its right, up and direction vectors as the
	// columns of cameraRotate, its location as cameraTranslate
	void					UpdateCameraTransforms( const NiPoint3 &direction, const NiPoint3 &up, const NiPoint3 &right, float x, float y, float z );


protected:
	// reads the texture capabilities of the device description (DamageTool.exe's name)
	void					ReadPipelineCaps();
	// the filter table from the DirectX 5 or the DirectX 6 filter
	// capabilities (DamageTool.exe's names)
	void					ReadFilterCapsDX5();
	void					ReadFilterCapsDX6();

	// a stage's addressing for a NetImmerse clamp mode (DamageTool.exe's name)
	void					SetClamping( NiTextureModeProperty::ClampMode clampMode, TextureSettings *stage );
	void					SetFiltering( NiTextureModeProperty::FilterMode filterMode, TextureSettings *stage );	// DamageTool.exe's name
	// set a device stage's addressing and filtering from a pass stage
	// (pipelineStages); DamageTool.exe's names
	void					ApplyClamping( unsigned int stage, unsigned int index );
	void					UpdateTextureCoords( unsigned int stage, unsigned int index );
	// sets stages 0 and 1 up for two pass stages (DamageTool.exe's name)
	void					LoadTwoTextures( unsigned int index0, unsigned int index1 );
	// sets stage 0 up for one pass stage
	void					LoadSingleTexture( unsigned int index );
	void					ApplyFiltering( bool mipmapped, bool trilinear, unsigned int stage, unsigned int index );
	// a map with an image that none of the stages in pipelineStages was set up
	// from
	bool					IsMapDropped( const NiMultiTextureProperty::Map *map );
	// a stage of staticStages for an image, or NULL when the texture manager
	// can't take the image. The source is an unsigned int in DamageTool.exe's
	// symbol (0x4A3EF0), whose callers pass the property and the maps as
	// retail's do (0x4A3FEF, 0x7CD640)
	TextureSettings *		InitStaticPipelineTexture( NiDDImage *image, NiTextureModeProperty::ClampMode clamp, NiTextureModeProperty::FilterMode filter,
										   MTextBlend blend, unsigned int texCoordIndex, unsigned int source );
	// whether a texture effect still needs stages: on, with an image, and
	// not yet set up in pipelineStages; sets the flags of what the effect asks
	// for that the passes can't give (DamageTool.exe's names)
	bool					IsDynamicMapDropped( const NiTextureEffect *effect, bool &clipperDropped, bool &projected );
	// sets a stage up for a texture effect's image and coordinates; false
	// when the effect stages are full, the effect is off or the texture
	// manager can't take its image
	bool					PushProjectedTexture( const NiTextureEffect *effect, TextureSettings *stage );
	// the next clipping plane stage of lightClippers and of shadowClippers: a
	// texture effect's clipping plane in camera space, the second one
	// facing the other way
	bool					PushLightClipper( const NiTextureEffect *effect );
	bool					PushShadowClipper( const NiTextureEffect *effect );
	// sets the effect stages up for an effect state's projected lights and
	// shadows, environment map and fog map, unless they are already set up
	// for it
	void					UpdateProjectedTextures( const NiDynamicEffectState *effects );
	// adds one or two stages to pipelineStages, in one pass when the device can
	// draw them together; returns which were added
	unsigned int			AddTexturePairToPipelineConditional( TextureSettings *stage0, TextureSettings *stage1, bool onlyPair );
	// adds two stages to pipelineStages, in one pass when the device can draw
	// them together; returns how many were added
	unsigned int			AddTexturePairToPipeline( TextureSettings *tex0, TextureSettings *tex1 );
	// adds a stage to pipelineStages in a pass of its own, when there is room
	// (DamageTool.exe's name)
	bool					AddTextureToPipeline( TextureSettings *stage );
	// the passes the device needs for a blending setup (an index of
	// alphaProperties): two when it can blend them, none when it can't
	// (DamageTool.exe's name)
	unsigned char			ValidateMultipassMode( MTextBlend blend );
	bool					ValidateMultitexturing( bool unknown );

	// stage 0: the operations of a mode (a row of textureOps), or the
	// texture modulated or selected, or no texture (the diffuse color)
	void					ConfigureStage0( unsigned int mode, bool textured, bool vertexColor );
	// stage 1 on, with the color operation of a multitexture mode
	void					ConfigureStage1( MTextBlend mode );
	// stages 1 and 2 off, and stage 1's texture cleared
	void					DisableStage1();
	// stage 2: the operations of a mode, or the current color passed
	void					ConfigureStage2( unsigned int mode, bool vertexColor );
	// the blending of the current pass, after the first
	void					ConfigureMultipass();
public:

	// "(Creation): Attempting to initialize multitexturing" precedes it
	bool					InitSinglePassMultitexture();

	// set up a stage's texture coordinates (the third argument is the stage)
	typedef void			( D3DTexturePipeline::*StageFunction )( const NiMatrix3 &rotate, const NiPoint3 &translate, TextureSettings *stage );

protected:
	void					PackWorldParallelEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, TextureSettings *stage );
	void					PackWorldPerspectiveEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, TextureSettings *stage );
	void					PackWorldSphereEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, TextureSettings *stage );
	void					PackCameraSphereEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, TextureSettings *stage );
public:

	// sets up the stages for an object's properties; true when the object
	// is drawn in passes through the pipeline
	bool					UpdatePipeline( const NiPropertyState &state, const NiDynamicEffectState *effects, bool normals, unsigned int textureSets );
	// the vertex buffer the stages draw from, set up from the object's

	IDirect3DVertexBuffer7 *	ProcessMultipassVertices( bool lighting, bool clip, unsigned int vertexCount, unsigned int textureSets,
										   IDirect3DVertexBuffer7 *vertexBuffer );
	// sets up the next pass; false after the last one
	bool					SetupRenderingPass();

	// resets the pass state, at the start of each frame and after each
	// object drawn in passes (name invented)
	void					ResetPasses() { effectState = NULL; ClearProjectedTextures(); }
	// how the sphere-mapped effects get their coordinates, in world space or
	// in the camera's (name invented; AnimOnly.exe 0x513EA0)
	void					SetWorldSpaceSphereMapping( bool worldSpace ) { coordGenFunctions[2] = worldSpace ? &D3DTexturePipeline::PackWorldSphereEffect : &D3DTexturePipeline::PackCameraSphereEffect; }

	IDirect3DDevice7 *		device;					// referenced at construction
	D3DDEVICEDESC7			deviceDesc;				// copied at construction
	D3DRenderState *		renderState;			// referenced at construction
	unsigned int			flags;					// INDEPENDENT_UV, HARDWARE, ...
	unsigned int			applyMode;				// the texture mode property's apply mode, a row of textureOps (name invented)
	DWORD					addressModes[4][2];	// D3DTADDRESS_ u and v per NetImmerse clamp mode (name invented)
	DWORD					filterModes[6][3];	// D3DTFN_, D3DTFG_, D3DTFP_ per NetImmerse filter mode (name invented)
	NiD3DTextureOps			textureOps[6];			// by texture apply mode (NiTextureModeProperty::APPLY_)
	NiD3DTextureOps			multiTextureOps[5];		// stage 1's, by multitexture mode
	unsigned int			unknown1E8;			// 0x1E8-0x1F0: nothing reads or writes them, here or in AnimOnly.exe's debug copy
	unsigned int			unknown1EC;
	unsigned int			unknown1F0;
	// the passes of each multitexture mode by the pixel formats of the two
	// stages' textures: SINGLE_PASS, or the blend passes (name invented)
	unsigned char			multiTexturePasses[5][8][8];
	unsigned int			unknown334;			// cleared by the constructor (AnimOnly.exe 0x524125 too); never read
	NiPointer<NiAlphaProperty>	alphaProperties[6];	// one per blending setup, made at construction
	D3DTextureManager *		textureManager;			// referenced at construction
	unsigned int			stageLimit;				// the room in pipelineStages: 8, or 7 while the lights are added (name invented)
	DWORD					textureTransformFlags;	// D3DTTFF_ flags of the texture coordinates
	DeviceStage	stageStates[8];		// the states last set on each device stage (name invented)
	// pipelineStages-hasFogMap: names invented from their uses
	TextureSettings *		pipelineStages[8];		// the stages of the passes, in order
	unsigned int			stageCount;				// stages in pipelineStages
	unsigned int			nextStage;				// the pipelineStages index the next pass starts at
	// texturesPerPass and currentPass: AnimOnly.exe 0x526607
	// (D3DTexturePipeline.cpp, SetupRenderingPass) asserts
	// m_pTexturesPerPass[m_uiCurrentPass]
	unsigned int			texturesPerPass[8];
	unsigned int			unknown524;			// nothing reads or writes it, here or in AnimOnly.exe's debug copy
	unsigned int			currentPass;
	unsigned int			passCount;				// the passes UpdatePipeline set up
	TextureSettings		staticStages[8];		// InitStaticPipelineTexture's, for the property state's maps
	unsigned int			staticStageCount;
	TextureSettings		emptyStage;				// no image: a pass of the vertex color alone
	unsigned int			effectStageCount;		// the texture effect stages set up, at most 8
	TextureSettings		projectedLights[8];		// projected lights without a clipping plane
	unsigned int			projectedLightCount;
	NiPointer<NiDDImage>	clipperImage;		// a 2x1 black and white image made at construction: the clippers' texture
	TextureSettings		clippedLights[8];		// projected lights with a clipping plane, each with its clipper
	TextureSettings		lightClippers[8];		// PushLightClipper's stages
	unsigned int			clippedLightCount;
	TextureSettings		clippedShadows[8];		// projected shadows with a clipping plane, each with its clipper
	TextureSettings		shadowClippers[8];		// PushShadowClipper's stages
	unsigned int			clippedShadowCount;
	TextureSettings		projectedShadows[8];	// projected shadows without a clipping plane
	unsigned int			projectedShadowCount;
	TextureSettings		environmentMap;			// the effect state's environment map
	bool					hasEnvironmentMap;
	TextureSettings		fogMap;					// the effect state's fog map
	bool					hasFogMap;
	NiMatrix3				cameraRotate;			// UpdateCameraTransforms' right, up and direction columns; identity at construction (name invented)
	NiPoint3				cameraTranslate;		// UpdateCameraTransforms' location; zero at construction (name invented)
	// the stage setup of each texture effect coordinate mode
	// (NiTextureEffect::CoordGenType): PackWorldParallelEffect, PackWorldPerspectiveEffect and
	// PackCameraSphereEffect at construction; NiD3DRender::UseWorldSpaceSphereMapping picks the
	// third of two (name invented)
	StageFunction			coordGenFunctions[3];
	D3DVBManager *	vertexBufferManager;	// made by Create
	const NiDynamicEffectState *	effectState;			// the effect state the effect stages were set up for; cleared at the start of each frame (name invented)
};

/*
================
D3DTexturePipeline::TextureSettings::TextureSettings
================
*/
// FUNCTION: STBC 0x7D0EE0 @netimmerse/renderer/D3DTexturePipeline
inline D3DTexturePipeline::TextureSettings::TextureSettings() {
	textureFormat = 7;
	filterMode = 0;
	addressU = D3DTADDRESS_WRAP;
	addressV = D3DTADDRESS_WRAP;
	texCoordIndex = 0;
	blend = BLEND_MULTIPLY;
	memset( &transform, 0, sizeof( transform ) );
	transform._11 = transform._22 = transform._33 = transform._44 = 1.0f;
	projected = false;
	vertexColor = true;
	source = NULL;
}

#endif /* !__D3DTEXTUREPIPELINE_H__ */
