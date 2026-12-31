// D3DTexturePipeline.cpp -- the renderer's texture pipeline manager

#include "NiRTLib.h"
#include <stdio.h>
#include <string.h>

#include "D3DRenderState.h"
#include "D3DTexturePipeline.h"
#include "NiDirect3D.h"
#include "D3DVBManager.h"
#include "D3DTextureManager.h"
#include "NiRawImageData.h"
#include "NiTextureEffect.h"
// retail's run registers NiFogProperty (0x7D0F40)
#include "NiFogProperty.h"
#include "NiTextureProperty.h"
#include "NiDDImage.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007d0e50 _$E187
// FUNCTION: STBC 0x007cfcd0 _$E17
// FUNCTION: STBC 0x007cfcf0 _$E15
// FUNCTION: STBC 0x007cfd00 _$E23
// FUNCTION: STBC 0x007cfd20 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007d0720 _$E56
// FUNCTION: STBC 0x007d0890 _$E60
// FUNCTION: STBC 0x007d0da0 _$E64
// FUNCTION: STBC 0x007d0db0 _$E68
// FUNCTION: STBC 0x007d0dc0 _$E72
// FUNCTION: STBC 0x007d0dd0 _$E78
// FUNCTION: STBC 0x007d0de0 _$E83
// FUNCTION: STBC 0x007d0df0 _$E87
// FUNCTION: STBC 0x007d0e00 _$E98
// FUNCTION: STBC 0x007d0e10 _$E112
// FUNCTION: STBC 0x007d0e40 _$E134
// FUNCTION: STBC 0x007d0e70 _$E139
// FUNCTION: STBC 0x007d0e80 _$E147
// FUNCTION: STBC 0x007d0e90 _$E161
// FUNCTION: STBC 0x007d0ea0 _$E166
// FUNCTION: STBC 0x007d0ed0 _$E170
// FUNCTION: STBC 0x007d0f40 _$E175
// FUNCTION: STBC 0x007d0f50 _$E180

/*
================
D3DTexturePipeline::D3DTexturePipeline

Takes references to the device, the render state and the texture
manager, makes the alpha properties of the blending setups and a black
and white image for the default stages, and copies the device
description.
================
*/
// FUNCTION: STBC 0x7CBE60
D3DTexturePipeline::D3DTexturePipeline( IDirect3DDevice7 *device_, const D3DDEVICEDESC7 &deviceDesc_,
											D3DRenderState *renderState_, D3DTextureManager *textureManager_ ) {
	unsigned int i;

	device = device_;
	device->AddRef();
	renderState = renderState_;
	renderState->IncRefCount();
	textureManager = textureManager_;
	textureManager->AddReference();

	applyMode = 0;
	for ( i = 0; i < 6; i++ ) {
		filterModes[i][0] = D3DTFN_POINT;
		filterModes[i][1] = D3DTFG_POINT;
		filterModes[i][2] = D3DTFP_NONE;
	}
	addressModes[3][0] = D3DTADDRESS_WRAP;
	addressModes[3][1] = D3DTADDRESS_WRAP;
	addressModes[2][0] = D3DTADDRESS_WRAP;
	addressModes[2][1] = D3DTADDRESS_CLAMP;
	addressModes[1][0] = D3DTADDRESS_CLAMP;
	addressModes[1][1] = D3DTADDRESS_WRAP;
	addressModes[0][0] = D3DTADDRESS_CLAMP;
	addressModes[0][1] = D3DTADDRESS_CLAMP;

	alphaProperties[BLEND_ADD] = new NiAlphaProperty;
	alphaProperties[BLEND_ADD]->SetAlphaBlending( true );
	alphaProperties[BLEND_ADD]->SetSrcBlendMode( NiAlphaProperty::ALPHA_ONE );
	alphaProperties[BLEND_ADD]->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );

	alphaProperties[BLEND_ALPHA_ADD] = new NiAlphaProperty;
	alphaProperties[BLEND_ALPHA_ADD]->SetAlphaBlending( true );
	alphaProperties[BLEND_ALPHA_ADD]->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alphaProperties[BLEND_ALPHA_ADD]->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );

	alphaProperties[BLEND_ALPHA] = new NiAlphaProperty;
	alphaProperties[BLEND_ALPHA]->SetAlphaBlending( true );
	alphaProperties[BLEND_ALPHA]->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alphaProperties[BLEND_ALPHA]->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );

	alphaProperties[BLEND_MULTIPLY] = new NiAlphaProperty;
	alphaProperties[BLEND_MULTIPLY]->SetAlphaBlending( true );
	alphaProperties[BLEND_MULTIPLY]->SetSrcBlendMode( NiAlphaProperty::ALPHA_ZERO );
	alphaProperties[BLEND_MULTIPLY]->SetDestBlendMode( NiAlphaProperty::ALPHA_SRCCOLOR );

	alphaProperties[BLEND_MULTIPLY_2X] = new NiAlphaProperty;
	alphaProperties[BLEND_MULTIPLY_2X]->SetAlphaBlending( false );

	alphaProperties[5] = new NiAlphaProperty;
	alphaProperties[5]->SetAlphaBlending( false );

	stageCount = 0;
	nextStage = 0;
	unknown334 = 0;
	effectStageCount = 0;
	projectedLightCount = 0;
	projectedShadowCount = 0;
	hasEnvironmentMap = false;
	hasFogMap = false;
	environmentMap.blend = BLEND_ADD;
	fogMap.blend = BLEND_ALPHA;
	for ( i = 0; i < 8; i++ ) {
		projectedLights[i].blend = BLEND_ADD;
	}
	for ( i = 0; i < 8; i++ ) {
		projectedShadows[i].blend = BLEND_MULTIPLY;
	}
	for ( i = 0; i < 8; i++ ) {
		clippedLights[i].blend = BLEND_ADD;
	}

	NiPointer<NiRawImageData> raw = new NiRawImageData( NiRawImageData::FORMAT_RGB, 2, 1 );
	unsigned char *pixels = raw->GetPixels();
	pixels[0] = pixels[1] = pixels[2] = 0;
	pixels[3] = pixels[4] = pixels[5] = 0xFF;
	clipperImage = (NiDDImage *)NiImage::Create( raw, NiImage::NO, NiImage::TEX_DEFAULT, NiImage::FLAG_DEFAULT );

	unsigned int texture = textureManager->GetTextureFormat( clipperImage );
	assert( texture != 7 );
	for ( i = 0; i < 8; i++ ) {
		lightClippers[i].image = clipperImage;
		lightClippers[i].textureFormat = texture;
		lightClippers[i].filterMode = 0;
		lightClippers[i].addressU = D3DTADDRESS_CLAMP;
		lightClippers[i].addressV = D3DTADDRESS_CLAMP;
		lightClippers[i].texCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
		lightClippers[i].projected = false;
		lightClippers[i].vertexColor = false;
		lightClippers[i].source = 0;
		lightClippers[i].blend = BLEND_MULTIPLY;
		memset( &lightClippers[i].transform, 0, sizeof( lightClippers[i].transform ) );
	}
	clippedLightCount = 0;
	for ( i = 0; i < 8; i++ ) {
		clippedShadows[i].blend = BLEND_MULTIPLY;
	}
	for ( i = 0; i < 8; i++ ) {
		shadowClippers[i].image = clipperImage;
		shadowClippers[i].textureFormat = texture;
		shadowClippers[i].filterMode = 0;
		shadowClippers[i].addressU = D3DTADDRESS_CLAMP;
		shadowClippers[i].addressV = D3DTADDRESS_CLAMP;
		shadowClippers[i].texCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
		shadowClippers[i].projected = false;
		shadowClippers[i].vertexColor = false;
		shadowClippers[i].source = 0;
		shadowClippers[i].blend = BLEND_ADD;
		memset( &shadowClippers[i].transform, 0, sizeof( shadowClippers[i].transform ) );
	}
	clippedShadowCount = 0;

	textureTransformFlags = D3DTTFF_COUNT2;
	memcpy( &deviceDesc, &deviceDesc_, sizeof( deviceDesc ) );
	flags = 0;
	stageLimit = 8;
	for ( i = 0; i < 8; i++ ) {
		texturesPerPass[i] = 0;
	}
	currentPass = 0;
	passCount = 0;
	cameraRotate = NiMatrix3::IDENTITY;
	cameraTranslate = NiPoint3::ZERO;
	vertexBufferManager = NULL;
	effectState = NULL;

	// the stage operations of each apply mode, the decal and modulate
	// alpha ones by the blend caps, and stage 1's color operation of each
	// multitexture mode
	textureOps[0].colorOp = D3DTOP_SELECTARG1;
	textureOps[0].alphaOp = D3DTOP_SELECTARG1;
	textureOps[1].colorOp = ( deviceDesc.dpcTriCaps.dwTextureBlendCaps & D3DPTBLENDCAPS_DECALALPHA ) ? D3DTOP_BLENDTEXTUREALPHA : D3DTOP_SELECTARG1;
	textureOps[1].alphaOp = D3DTOP_SELECTARG1;
	textureOps[2].colorOp = D3DTOP_MODULATE;
	textureOps[2].alphaOp = ( deviceDesc.dpcTriCaps.dwTextureBlendCaps & D3DPTBLENDCAPS_MODULATEALPHA ) ? D3DTOP_MODULATE : D3DTOP_SELECTARG1;
	textureOps[3].colorOp = D3DTOP_MODULATE;
	textureOps[3].alphaOp = D3DTOP_SELECTARG2;
	textureOps[4].colorOp = D3DTOP_MODULATE;
	textureOps[4].alphaOp = D3DTOP_SELECTARG1;
	textureOps[5].colorOp = D3DTOP_MODULATE;
	textureOps[5].alphaOp = D3DTOP_SELECTARG1;
	multiTextureOps[BLEND_MULTIPLY].colorOp = D3DTOP_MODULATE;
	multiTextureOps[BLEND_ADD].colorOp = D3DTOP_ADD;
	multiTextureOps[BLEND_ALPHA_ADD].colorOp = multiTextureOps[BLEND_ALPHA].colorOp = D3DTOP_BLENDTEXTUREALPHA;
	multiTextureOps[BLEND_MULTIPLY_2X].colorOp = D3DTOP_MODULATE2X;

	coordGenFunctions[0] = PackWorldParallelEffect;
	coordGenFunctions[1] = PackWorldPerspectiveEffect;
	coordGenFunctions[2] = PackCameraSphereEffect;
}

/*
================
D3DTexturePipeline::~D3DTexturePipeline

Clears the device's first two texture stages and releases the device, the
texture manager and the render state, then deletes the vertex buffer
manager.
================
*/
// FUNCTION: STBC 0x7CCA90
D3DTexturePipeline::~D3DTexturePipeline() {
	if ( device ) {
		device->SetTexture( 0, NULL );
		device->SetTexture( 1, NULL );
		device->Release();
		device = NULL;
	}

	if ( textureManager ) {
		textureManager->Release();
		textureManager = NULL;
	}

	if ( renderState ) {
		renderState->DecRefCount();
		renderState = NULL;
	}

	delete vertexBufferManager;
}

/*
================
D3DTexturePipeline::Create

Makes the pipeline of a device, with its own vertex buffer manager, and
checks the device's multitexturing; null when the check fails.
================
*/
// FUNCTION: STBC 0x7CCD10
D3DTexturePipeline *D3DTexturePipeline::Create( IDirect3DDevice7 *device, const D3DDEVICEDESC7 &deviceDesc,
													D3DRenderState *renderState, D3DTextureManager *textureManager, bool hardware ) {
	NiD3DRender::Message( "(Creation): Attempting to create texture pipeline manager" );

	D3DTexturePipeline *pipeline = new D3DTexturePipeline( device, deviceDesc, renderState, textureManager );
	if ( hardware ) {
		pipeline->SetFlag( HARDWARE );
	}

	IDirect3D7 *d3d = NULL;	// (name invented; fits the /Od frame order)
	pipeline->device->GetDirect3D( &d3d );
	pipeline->vertexBufferManager = new D3DVBManager( d3d, pipeline->device, true );
	d3d->Release();

	pipeline->ReadPipelineCaps();
	if ( !pipeline->ValidateMultitexturing( false ) ) {
		goto failed;
	}
	NiD3DRender::Message( "(Creation): Texture pipeline manager creation succeeded" );
	return pipeline;

failed:
	delete pipeline;
	return NULL;
}

/*
================
D3DTexturePipeline::InitSinglePassMultitexture
================
*/
// FUNCTION: STBC 0x7CCE50
bool D3DTexturePipeline::InitSinglePassMultitexture() {
	return ValidateMultitexturing( true );
}

/*
================
D3DTexturePipeline::ReadPipelineCaps

Picks the filter setup by whether the device reports DirectX 6 filter
capabilities, and copies the addressing, blending and projection
capabilities into the flags.
================
*/
// FUNCTION: STBC 0x7CCE60
void D3DTexturePipeline::ReadPipelineCaps() {
	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & ( D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MINFANISOTROPIC
		| D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR | D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR
		| D3DPTFILTERCAPS_MAGFANISOTROPIC | D3DPTFILTERCAPS_MAGFAFLATCUBIC | D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC ) ) {
		ReadFilterCapsDX6();
	} else {
		ReadFilterCapsDX5();
	}

	if ( deviceDesc.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_INDEPENDENTUV ) {
		SetFlag( INDEPENDENT_UV );
	} else {
		ClearFlag( INDEPENDENT_UV );
	}

	if ( deviceDesc.dpcTriCaps.dwTextureBlendCaps & D3DPTBLENDCAPS_DECALALPHA ) {
		SetFlag( DECAL_ALPHA );
	} else {
		ClearFlag( DECAL_ALPHA );
	}

	if ( deviceDesc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_PROJECTED ) {
		SetFlag( PROJECTED );
		textureTransformFlags = D3DTTFF_COUNT3 | D3DTTFF_PROJECTED;
	} else {
		textureTransformFlags = D3DTTFF_COUNT2;
		ClearFlag( PROJECTED );
	}
}

/*
================
D3DTexturePipeline::ReadFilterCapsDX5

Fills the filter table from the DirectX 5 filter capabilities: bilinear
modes fall back to point sampling, and the mipmap modes to the nearest
mipmap mode the device has.
================
*/
// FUNCTION: STBC 0x7CCEF0
void D3DTexturePipeline::ReadFilterCapsDX5() {
	filterModes[0][1] = D3DTFG_POINT;
	filterModes[3][1] = D3DTFG_POINT;
	filterModes[4][1] = D3DTFG_POINT;
	filterModes[0][0] = D3DTFN_POINT;
	filterModes[3][0] = D3DTFN_POINT;
	filterModes[4][0] = D3DTFN_POINT;
	filterModes[0][2] = D3DTFP_NONE;
	filterModes[1][2] = D3DTFP_NONE;

	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEAR ) {
		filterModes[2][1] = D3DTFG_LINEAR;
		filterModes[5][1] = D3DTFG_LINEAR;
		filterModes[1][1] = D3DTFG_LINEAR;
		filterModes[2][0] = D3DTFN_LINEAR;
		filterModes[5][0] = D3DTFN_LINEAR;
		filterModes[1][0] = D3DTFN_LINEAR;
	} else if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_NEAREST ) {
		filterModes[2][1] = D3DTFG_POINT;
		filterModes[5][1] = D3DTFG_POINT;
		filterModes[1][1] = D3DTFG_POINT;
		filterModes[2][0] = D3DTFN_POINT;
		filterModes[5][0] = D3DTFN_POINT;
		filterModes[1][0] = D3DTFN_POINT;
	} else {
		NiD3DRender::Warning( "(Creation): Device does not support texture filtering" );
		assert( 0 );
	}

	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPNEAREST ) {
		filterModes[3][2] = D3DTFP_POINT;
	} else {
		filterModes[3][2] = D3DTFP_NONE;
	}
	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPLINEAR ) {
		filterModes[5][2] = D3DTFP_POINT;
	} else {
		filterModes[5][2] = D3DTFP_NONE;
	}
	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEARMIPNEAREST ) {
		filterModes[4][2] = D3DTFP_LINEAR;
	} else {
		filterModes[4][2] = filterModes[5][2];
	}
	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEARMIPLINEAR ) {
		filterModes[2][2] = D3DTFP_LINEAR;
	} else {
		filterModes[2][2] = filterModes[5][2];
	}
}

/*
================
D3DTexturePipeline::ReadFilterCapsDX6

Fills the filter table from the DirectX 6 filter capabilities, which give
the magnification, minification and mipmap filters apart.
================
*/
// FUNCTION: STBC 0x7CD000
void D3DTexturePipeline::ReadFilterCapsDX6() {
	filterModes[0][1] = D3DTFG_POINT;
	filterModes[3][1] = D3DTFG_POINT;
	filterModes[4][1] = D3DTFG_POINT;
	filterModes[0][0] = D3DTFN_POINT;
	filterModes[3][0] = D3DTFN_POINT;
	filterModes[4][0] = D3DTFN_POINT;
	filterModes[0][2] = D3DTFP_NONE;
	filterModes[1][2] = D3DTFP_NONE;

	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MAGFLINEAR ) {
		filterModes[2][1] = D3DTFG_LINEAR;
		filterModes[5][1] = D3DTFG_LINEAR;
		filterModes[1][1] = D3DTFG_LINEAR;
	} else if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MAGFPOINT ) {
		filterModes[2][1] = D3DTFG_POINT;
		filterModes[5][1] = D3DTFG_POINT;
		filterModes[1][1] = D3DTFG_POINT;
	} else {
		NiD3DRender::Warning( "(Creation): Device does not support texture filtering" );
		assert( 0 );
	}

	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MINFLINEAR ) {
		filterModes[2][0] = D3DTFN_LINEAR;
		filterModes[5][0] = D3DTFN_LINEAR;
		filterModes[1][0] = D3DTFN_LINEAR;
	} else if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MINFPOINT ) {
		filterModes[2][0] = D3DTFN_POINT;
		filterModes[5][0] = D3DTFN_POINT;
		filterModes[1][0] = D3DTFN_POINT;
	} else {
		NiD3DRender::Warning( "(Creation): Device does not support texture filtering" );
		assert( 0 );
	}

	if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR ) {
		filterModes[5][2] = D3DTFP_POINT;
		filterModes[3][2] = D3DTFP_POINT;
		filterModes[2][2] = D3DTFP_LINEAR;
		filterModes[4][2] = D3DTFP_LINEAR;
	} else if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPFPOINT ) {
		filterModes[2][2] = D3DTFP_POINT;
		filterModes[4][2] = D3DTFP_POINT;
		filterModes[5][2] = D3DTFP_POINT;
		filterModes[3][2] = D3DTFP_POINT;
	} else {
		filterModes[2][2] = D3DTFP_NONE;
		filterModes[4][2] = D3DTFP_NONE;
		filterModes[5][2] = D3DTFP_NONE;
		filterModes[3][2] = D3DTFP_NONE;
	}
}

/*
================
D3DTexturePipeline::AddTextureToPipeline
================
*/
// FUNCTION: STBC 0x7CD140
bool D3DTexturePipeline::AddTextureToPipeline( D3DTexturePipeline::TextureSettings *stage ) {
	if ( stageCount >= stageLimit || !stage ) {
		return false;
	}
	pipelineStages[stageCount++] = stage;
	texturesPerPass[currentPass++] = 1;
	return true;
}

/*
================
D3DTexturePipeline::AddTexturePairToPipeline

Adds two stages to pipelineStages: in one pass when the device can draw them
together (as AddTexturePairToPipelineConditional tests), else in a pass each; only the first
when a single stage is left. Returns how many stages were added.
The parameters are named by AnimOnly.exe 0x5252D8's assert (pTex0, pTex1);
its ways out of the pair test are the gotos of AddTexturePairToPipelineConditional.
================
*/
// FUNCTION: STBC 0x7CD1A0
unsigned int D3DTexturePipeline::AddTexturePairToPipeline( D3DTexturePipeline::TextureSettings *tex0, D3DTexturePipeline::TextureSettings *tex1 ) {
	unsigned char passes;

	assert( tex0 && tex1 );
	if ( stageCount >= stageLimit ) {
		return 0;
	}
	if ( stageCount >= stageLimit - 1 ) {
		pipelineStages[stageCount++] = tex0;
		texturesPerPass[currentPass++] = 1;
		return 1;
	}
	if ( IsFlagSet( SEPARATE_MEMORIES ) ) {
		if ( tex0->image && NiIsExactKindOf( NiDDBufferImage, tex0->image ) ) {
			goto separate;
		}
		if ( NiIsExactKindOf( NiDDBufferImage, tex1->image ) ) {
			goto separate;
		}
	}
	passes = multiTexturePasses[tex1->blend][tex0->textureFormat][tex1->textureFormat];
	if ( IsFlagClear( INDEPENDENT_ADDRESSING ) ) {
		if ( tex0->addressU != tex1->addressU || tex0->addressV != tex1->addressV ) {
			goto separate;
		}
	}
	if ( passes & SINGLE_PASS ) {
		texturesPerPass[currentPass++] = 2;
		pipelineStages[stageCount++] = tex0;
		pipelineStages[stageCount] = tex1;
		stageCount++;
		return 2;
	}
separate:
	texturesPerPass[currentPass++] = 1;
	pipelineStages[stageCount++] = tex0;
	texturesPerPass[currentPass++] = 1;
	pipelineStages[stageCount] = tex1;
	stageCount++;
	return 2;
}

/*
================
D3DTexturePipeline::AddTexturePairToPipelineConditional

Adds one or two stages to pipelineStages: two stages go into one pass when the
device can draw them together (their textures in one memory, their
addressing alike unless the stages address apart, and their pixel formats
a single pass of the second stage's multitexture mode), else each takes a
pass of its own; with onlyPair the second stage isn't added alone. Returns
which stages were added: 1 the first, 2 the second, 3 both, 0 none.
The three ways out of the pair test are gotos, as AnimOnly.exe 0x525613
(D3DTexturePipeline.cpp) shows them (its jump stubs after the returns).
================
*/
// FUNCTION: STBC 0x7CD350
unsigned int D3DTexturePipeline::AddTexturePairToPipelineConditional( D3DTexturePipeline::TextureSettings *stage0, D3DTexturePipeline::TextureSettings *stage1, bool onlyPair ) {
	unsigned char passes;

	if ( stageCount >= stageLimit ) {
		return 0;
	}
	if ( !stage1 ) {
		if ( stage0 ) {
			pipelineStages[stageCount++] = stage0;
			texturesPerPass[currentPass++] = 1;
			return 1;
		}
		return 0;
	}
	if ( !stage0 ) {
		if ( onlyPair ) {
			return 0;
		}
		pipelineStages[stageCount++] = stage1;
		texturesPerPass[currentPass++] = 1;
		return 2;
	}
	if ( stageCount >= stageLimit - 1 ) {
		pipelineStages[stageCount++] = stage0;
		texturesPerPass[currentPass++] = 1;
		return 1;
	}
	if ( IsFlagSet( SEPARATE_MEMORIES ) ) {
		if ( stage0->image && NiIsExactKindOf( NiDDBufferImage, stage0->image ) ) {
			goto separate;
		}
		if ( NiIsExactKindOf( NiDDBufferImage, stage1->image ) ) {
			goto separate;
		}
	}
	passes = multiTexturePasses[stage1->blend][stage0->textureFormat][stage1->textureFormat];
	if ( IsFlagClear( INDEPENDENT_ADDRESSING ) ) {
		if ( stage0->addressU != stage1->addressU || stage0->addressV != stage1->addressV ) {
			goto separate;
		}
	}
	if ( passes & SINGLE_PASS ) {
		texturesPerPass[currentPass++] = 2;
		pipelineStages[stageCount++] = stage0;
		pipelineStages[stageCount] = stage1;
		stageCount++;
		return 3;
	}
separate:
	texturesPerPass[currentPass++] = 1;
	pipelineStages[stageCount++] = stage0;
	if ( !onlyPair ) {
		texturesPerPass[currentPass++] = 1;
		pipelineStages[stageCount] = stage1;
		stageCount++;
		return 3;
	}
	return 1;
}

/*
================
D3DTexturePipeline::InitStaticPipelineTexture

Takes the next stage of staticStages for an image the texture manager can
take, with the addressing and filtering of the given modes.
================
*/
// FUNCTION: STBC 0x7CD580
D3DTexturePipeline::TextureSettings *D3DTexturePipeline::InitStaticPipelineTexture( NiDDImage *image, NiTextureModeProperty::ClampMode clamp,
	NiTextureModeProperty::FilterMode filter, MTextBlend blend, unsigned int texCoordIndex, unsigned int source ) {
	if ( !image ) {
		return NULL;
	}
	unsigned int texture = textureManager->GetTextureFormat( image );
	if ( texture != 7 ) {
		D3DTexturePipeline::TextureSettings *stage = &staticStages[staticStageCount++];
		stage->textureFormat = texture;
		stage->image = image;
		SetClamping( clamp, stage );
		SetFiltering( filter, stage );
		stage->blend = blend;
		stage->texCoordIndex = texCoordIndex;
		stage->projected = false;
		stage->vertexColor = false;
		stage->source = source;
		return stage;
	}
	return NULL;
}

/*
================
D3DTexturePipeline::UpdatePipeline

Sets up the passes for an object's properties and effects: the base
texture alone when the object has no multi-texture maps and no effects,
else the dark map with the base texture and the glow alpha or detail map,
or the projected lights with the base texture, then the decal maps, the
projected shadows, the environment map with the gloss map, or the glow
map, and the fog map. Each map uses its own texture coordinate set when
the object has it, else the last one. True when the object takes more
than one pass and none of them is a clipped effect's.
================
*/
// FUNCTION: STBC 0x7CD640
bool D3DTexturePipeline::UpdatePipeline( const NiPropertyState &state, const NiDynamicEffectState *effects, bool normals, unsigned int textureSets ) {
	bool result = true;
	unsigned int i;

	UpdateProjectedTextures( effects );

	NiMultiTextureProperty *multiTexture = state.GetMultiTexture();
	staticStageCount = 0;
	nextStage = 0;
	currentPass = 0;
	passCount = 0;

	NiTextureProperty *texture = state.GetTexture();
	NiTextureModeProperty *mode = state.GetTextureMode();
	// a second pointer to the property, read for its maps: the debug copy
	// (AnimOnly.exe 0x525BDD) copies it into a local of its own (name invented)
	NiMultiTextureProperty *maps = multiTexture;
	NiImage *image = texture->GetImage();
	applyMode = mode->GetApplyMode();
	bool vertexColor = mode->GetApplyMode() ? true : false;
	D3DTexturePipeline::TextureSettings *baseStage = InitStaticPipelineTexture( (NiDDImage *)image, mode->GetClampMode(), mode->GetFilterMode(),
		BLEND_MULTIPLY, 0, (unsigned int)texture );
	stageCount = 0;

	if ( effectStageCount || multiTexture != NiMultiTextureProperty::GetDefault() ) {
		unsigned int lastSet = textureSets ? textureSets - 1 : 0;
		D3DTexturePipeline::TextureSettings *darkStage = NULL;
		D3DTexturePipeline::TextureSettings *detailStage = NULL;
		D3DTexturePipeline::TextureSettings *glowStage = NULL;
		D3DTexturePipeline::TextureSettings *glowAlphaStage = NULL;
		NiMultiTextureProperty::Map *dark;
		NiMultiTextureProperty::Map *gloss;
		NiMultiTextureProperty::Map *glow;
		NiMultiTextureProperty::Map *glowAlpha;
		NiMultiTextureProperty::Map *detail;
		unsigned int decals;
		if ( textureSets ) {
			decals = maps->GetDecalArrayCount();
			dark = maps->GetDarkMap();
			gloss = maps->GetGlossMap();
			glow = maps->GetGlowMap();
			glowAlpha = maps->GetGlowAlphaMap();
			detail = maps->GetDetailMap();
			if ( detail ) {
				unsigned int texCoord = detail->GetTextureIndex();
				detailStage = InitStaticPipelineTexture( (NiDDImage *)detail->GetImage(), detail->GetClampMode(), detail->GetFilterMode(), BLEND_MULTIPLY_2X,
					texCoord < textureSets ? texCoord : lastSet, (unsigned int)detail );
			}
			if ( glow ) {
				unsigned int texCoord = glow->GetTextureIndex();
				glowStage = InitStaticPipelineTexture( (NiDDImage *)glow->GetImage(), glow->GetClampMode(), glow->GetFilterMode(), BLEND_ADD,
					texCoord < textureSets ? texCoord : lastSet, (unsigned int)glow );
			}
			if ( glowAlpha ) {
				unsigned int texCoord = glowAlpha->GetTextureIndex();
				glowAlphaStage = InitStaticPipelineTexture( (NiDDImage *)glowAlpha->GetImage(), glowAlpha->GetClampMode(), glowAlpha->GetFilterMode(), BLEND_ALPHA_ADD,
					texCoord < textureSets ? texCoord : lastSet, (unsigned int)glowAlpha );
			}
			if ( dark ) {
				unsigned int texCoord = dark->GetTextureIndex();
				darkStage = InitStaticPipelineTexture( (NiDDImage *)dark->GetImage(), dark->GetClampMode(), dark->GetFilterMode(), BLEND_MULTIPLY,
					texCoord < textureSets ? texCoord : lastSet, (unsigned int)dark );
			}
		} else {
			decals = 0;
			dark = NULL;
			gloss = NULL;
			glow = NULL;
			glowAlpha = NULL;
			detail = NULL;
		}

		stageCount = 0;
		if ( projectedLightCount || clippedLightCount ) {
			stageLimit = 7;
			if ( projectedLightCount ) {
				i = 0;
				if ( darkStage ) {
					darkStage->blend = BLEND_ADD;
					AddTexturePairToPipelineConditional( darkStage, &projectedLights[0], false );
					i = 1;
				}
				unsigned int last = projectedLightCount - 1;
				for ( ; i < last; i += 2 ) {
					AddTexturePairToPipeline( &projectedLights[i], &projectedLights[i + 1] );
				}
				if ( i < projectedLightCount ) {
					AddTextureToPipeline( &projectedLights[i] );
				}
			} else if ( darkStage ) {
				darkStage->blend = BLEND_ADD;
				AddTextureToPipeline( darkStage );
			}
			for ( i = 0; i < clippedLightCount; i++ ) {
				result = false;
				AddTexturePairToPipelineConditional( &clippedLights[i], &lightClippers[i], true );
			}
			stageLimit = 8;
			if ( !AddTexturePairToPipelineConditional( baseStage, detailStage, true ) ) {
				AddTextureToPipeline( &emptyStage );
			} else {
				baseStage->vertexColor = vertexColor;
			}
		} else if ( glowAlphaStage ) {
			AddTextureToPipeline( darkStage );
			unsigned int added = AddTexturePairToPipelineConditional( baseStage, glowAlphaStage, true );
			if ( !added ) {
				AddTexturePairToPipelineConditional( &emptyStage, glowAlphaStage, false );
			} else if ( added & 1 ) {
				baseStage->vertexColor = vertexColor;
			}
		} else if ( detailStage ) {
			AddTextureToPipeline( darkStage );
			if ( !AddTexturePairToPipelineConditional( baseStage, detailStage, true ) ) {
				AddTextureToPipeline( &emptyStage );
			} else {
				baseStage->vertexColor = vertexColor;
			}
		} else {
			unsigned int added = AddTexturePairToPipelineConditional( baseStage, darkStage, false );
			if ( added & 1 ) {
				baseStage->vertexColor = vertexColor;
			} else if ( added == 2 ) {
				darkStage->vertexColor = vertexColor;
			} else {
				AddTextureToPipeline( &emptyStage );
			}
		}

		for ( i = 0; i < decals; i++ ) {
			NiMultiTextureProperty::Map *decal = maps->GetDecalMap( i );
			if ( decal ) {
				unsigned int texCoord = decal->GetTextureIndex();
				D3DTexturePipeline::TextureSettings *stage = InitStaticPipelineTexture( (NiDDImage *)decal->GetImage(), decal->GetClampMode(), decal->GetFilterMode(), BLEND_ALPHA,
					texCoord < textureSets ? texCoord : lastSet, (unsigned int)decal );
				if ( stage ) {
					stage->vertexColor = vertexColor;
				}
				AddTextureToPipeline( stage );
			}
		}

		if ( projectedShadowCount ) {
			unsigned int last = projectedShadowCount - 1;
			for ( i = 0; i < last; i += 2 ) {
				AddTexturePairToPipeline( &projectedShadows[i], &projectedShadows[i + 1] );
			}
			if ( i < projectedShadowCount ) {
				AddTextureToPipeline( &projectedShadows[i] );
			}
		}
		for ( i = 0; i < clippedShadowCount; i++ ) {
			result = false;
			AddTexturePairToPipelineConditional( &clippedShadows[i], &shadowClippers[i], true );
		}

		if ( hasEnvironmentMap && normals ) {
			if ( gloss ) {
				unsigned int texCoord = gloss->GetTextureIndex();
				D3DTexturePipeline::TextureSettings *glossStage = InitStaticPipelineTexture( (NiDDImage *)gloss->GetImage(), gloss->GetClampMode(), gloss->GetFilterMode(), BLEND_MULTIPLY,
					texCoord < textureSets ? texCoord : lastSet, (unsigned int)gloss );
				AddTexturePairToPipelineConditional( &environmentMap, glossStage, true );
				if ( glowStage ) {
					AddTextureToPipeline( glowStage );
				}
			} else if ( glowStage ) {
				AddTexturePairToPipelineConditional( glowStage, &environmentMap, false );
			} else {
				AddTextureToPipeline( &environmentMap );
			}
		} else if ( glow ) {
			AddTextureToPipeline( glowStage );
		}
		if ( hasFogMap ) {
			AddTextureToPipeline( &fogMap );
		}

		if ( stageCount ) {
			if ( stageCount < 8 ) {
				pipelineStages[stageCount] = NULL;
			}
		} else {
			AddTextureToPipeline( &emptyStage );
			pipelineStages[1] = NULL;
		}
	} else {
		if ( !AddTextureToPipeline( baseStage ) ) {
			AddTextureToPipeline( &emptyStage );
		} else {
			baseStage->vertexColor = vertexColor;
		}
		pipelineStages[1] = NULL;
	}

	passCount = currentPass;
	nextStage = 0;
	currentPass = 0;
	return ( passCount > 1 && result ) ? true : false;
}

/*
================
D3DTexturePipeline::SetupRenderingPass

Sets up the next pass: its blending after the first pass, then one stage
(the stage's texture on device stage 0) or two (stage 1 on with the second
stage's multitexture mode); with the vertex color last, the vertex color
goes to stage 2. True while passes remain.
The asserts and the vertex color's ternary are AnimOnly.exe 0x526607's
(D3DTexturePipeline.cpp).
================
*/
// FUNCTION: STBC 0x7CE040
bool D3DTexturePipeline::SetupRenderingPass() {
	assert( !currentPass || texturesPerPass[currentPass] );
	if ( texturesPerPass[currentPass] > 1 ) {
		assert( texturesPerPass[currentPass] == 2 );
		ConfigureMultipass();
		bool vertexColor = ( pipelineStages[nextStage]->vertexColor || pipelineStages[nextStage + 1]->vertexColor ) ? true : false;
		ConfigureStage1( pipelineStages[nextStage + 1]->blend );
		LoadTwoTextures( nextStage, nextStage + 1 );
		if ( IsFlagSet( VERTEX_COLOR_LAST ) ) {
			ConfigureStage0( NiTextureModeProperty::APPLY_REPLACE, stageStates[0].texture ? true : false, vertexColor );
			ConfigureStage2( applyMode, vertexColor );
		} else {
			ConfigureStage0( applyMode, stageStates[0].texture ? true : false, vertexColor );
		}
		nextStage += 2;
	} else {
		DisableStage1();
		ConfigureMultipass();
		bool vertexColor = pipelineStages[nextStage]->vertexColor;
		LoadSingleTexture( nextStage );
		ConfigureStage0( applyMode, stageStates[0].texture ? true : false, vertexColor );
		nextStage++;
	}
	currentPass++;
	if ( nextStage >= stageCount ) {
		return false;
	}
	return true;
}

/*
================
D3DTexturePipeline::UpdateTextureCoords

Sets a device stage's texture coordinates to a pass stage's: the stage's
texture transform when it generates camera-space coordinates, none
otherwise, and its coordinate index.
================
*/
// FUNCTION: STBC 0x7CE2A0
void D3DTexturePipeline::UpdateTextureCoords( unsigned int stage, unsigned int index ) {
	DWORD texCoordIndex = pipelineStages[index]->texCoordIndex;
	if ( texCoordIndex == D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR || texCoordIndex == D3DTSS_TCI_CAMERASPACEPOSITION ) {
		device->SetTransform( (D3DTRANSFORMSTATETYPE)( D3DTRANSFORMSTATE_TEXTURE0 + stage ), &pipelineStages[index]->transform );
		if ( pipelineStages[index]->projected ) {
			if ( stageStates[stage].transformMode != 2 ) {
				stageStates[stage].transformMode = 2;
				device->SetTextureStageState( stage, D3DTSS_TEXTURETRANSFORMFLAGS, textureTransformFlags );
			}
		} else if ( stageStates[stage].transformMode != 1 ) {
			stageStates[stage].transformMode = 1;
			device->SetTextureStageState( stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2 );
		}
	} else if ( stageStates[stage].transformMode != 0 ) {
		stageStates[stage].transformMode = 0;
		device->SetTextureStageState( stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE );
	}

	if ( texCoordIndex != stageStates[stage].texCoordIndex ) {
		stageStates[stage].texCoordIndex = texCoordIndex;
		device->SetTextureStageState( stage, D3DTSS_TEXCOORDINDEX, texCoordIndex );
	}
}

/*
================
D3DTexturePipeline::LoadTwoTextures

Sets the textures of two pass stages on device stages 0 and 1, then the
coordinates, filtering and addressing of each stage that has a texture.
Stage 1 filters by the second pass stage only when it can filter
trilinearly in a single pass, by the first one otherwise.
================
*/
// FUNCTION: STBC 0x7CE390
void D3DTexturePipeline::LoadTwoTextures( unsigned int index0, unsigned int index1 ) {
	IDirectDrawSurface7 *surfaces[2];
	bool newTexture0;	// (name invented; fits the /Od frame order)
	bool newTexture1;	// (name invented; fits the /Od frame order)
	bool hasMips0;	// (name invented; fits the /Od frame order)
	bool hasMips1;	// (name invented; fits the /Od frame order)

	surfaces[0] = NULL;
	surfaces[1] = NULL;

	if ( !textureManager->PrepareTextureForRendering( 0, pipelineStages[index0]->image, stageStates[0].texture, surfaces[0], newTexture0, hasMips0 ) ) {
		surfaces[0] = NULL;
	}
	if ( !textureManager->PrepareTextureForRendering( 1, pipelineStages[index1]->image, stageStates[1].texture, surfaces[1], newTexture1, hasMips1 ) ) {
		surfaces[1] = NULL;
	}

	if ( newTexture0 ) {
		device->SetTexture( 0, surfaces[0] );
	}
	if ( surfaces[0] ) {
		UpdateTextureCoords( 0, index0 );
		ApplyFiltering( hasMips0, IsFlagSet( TRILINEAR ), 0, index0 );
		ApplyClamping( 0, index0 );
	}

	if ( newTexture1 ) {
		device->SetTexture( 1, surfaces[1] );
	}
	if ( surfaces[1] ) {
		// stage 1 filters as the first pass stage unless it filters
		// trilinearly in a single pass
		unsigned int filterIndex = IsFlagSet( STAGE1_TRILINEAR ) ? index1 : index0;
		UpdateTextureCoords( 1, index1 );
		ApplyFiltering( hasMips1, IsFlagSet( TRILINEAR ), 1, filterIndex );
		ApplyClamping( 1, index1 );
	}
}

/*
================
D3DTexturePipeline::LoadSingleTexture

Sets the texture of one pass stage on device stage 0, then its
coordinates, filtering and addressing when it has a texture: the
single-stage form of LoadTwoTextures.
================
*/
// FUNCTION: STBC 0x7CE4E0
void D3DTexturePipeline::LoadSingleTexture( unsigned int index ) {
	IDirectDrawSurface7 *surface = NULL;
	bool changed;
	bool mipmapped;

	if ( !textureManager->PrepareTextureForRendering( -1, pipelineStages[index]->image, stageStates[0].texture, surface, changed, mipmapped ) ) {
		surface = NULL;
	}
	if ( changed ) {
		device->SetTexture( 0, surface );
	}
	if ( surface ) {
		UpdateTextureCoords( 0, index );
		ApplyFiltering( mipmapped, true, 0, index );
		ApplyClamping( 0, index );
	}
}

/*
================
D3DTexturePipeline::ConfigureStage2

Sets the third stage's color and alpha operations, from the texture
operations of the mode or to select the first argument, sending each to
the device only when it changed. The operations are written out, as in
AnimOnly.exe 0x526D37 (D3DTexturePipeline.cpp).
================
*/
// FUNCTION: STBC 0x7CE580
void D3DTexturePipeline::ConfigureStage2( unsigned int mode, bool vertexColor ) {
	if ( vertexColor ) {
		const NiD3DTextureOps &ops = textureOps[mode];
		if ( stageStates[2].colorOp != ops.colorOp ) {
			device->SetTextureStageState( 2, D3DTSS_COLOROP, ops.colorOp );
			stageStates[2].colorOp = ops.colorOp;
		}
		if ( stageStates[2].alphaOp != ops.alphaOp ) {
			device->SetTextureStageState( 2, D3DTSS_ALPHAOP, ops.alphaOp );
			stageStates[2].alphaOp = ops.alphaOp;
		}
	} else {
		if ( stageStates[2].colorOp != D3DTOP_SELECTARG1 ) {
			device->SetTextureStageState( 2, D3DTSS_COLOROP, D3DTOP_SELECTARG1 );
			stageStates[2].colorOp = D3DTOP_SELECTARG1;
		}
		if ( stageStates[2].alphaOp != D3DTOP_SELECTARG1 ) {
			device->SetTextureStageState( 2, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1 );
			stageStates[2].alphaOp = D3DTOP_SELECTARG1;
		}
	}
}

/*
================
D3DTexturePipeline::ConfigureStage1
================
*/
// FUNCTION: STBC 0x7CE640
void D3DTexturePipeline::ConfigureStage1( MTextBlend mode ) {
	if ( stageStates[1].colorOp == D3DTOP_DISABLE ) {
		device->SetTextureStageState( 1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2 );
	}
	const NiD3DTextureOps &ops = multiTextureOps[mode];
	if ( stageStates[1].colorOp != ops.colorOp ) {
		device->SetTextureStageState( 1, D3DTSS_COLOROP, ops.colorOp );
		stageStates[1].colorOp = ops.colorOp;
	}

}

/*
================
D3DTexturePipeline::DisableStage1
================
*/
// FUNCTION: STBC 0x7CE6A0
void D3DTexturePipeline::DisableStage1() {
	if ( stageStates[1].colorOp != D3DTOP_DISABLE ) {
		stageStates[1].colorOp = D3DTOP_DISABLE;
		device->SetTextureStageState( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );
		device->SetTextureStageState( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
		if ( stageStates[2].colorOp != D3DTOP_DISABLE ) {
			stageStates[2].colorOp = D3DTOP_DISABLE;
			device->SetTextureStageState( 2, D3DTSS_COLOROP, D3DTOP_DISABLE );
		}
		if ( stageStates[2].alphaOp != D3DTOP_DISABLE ) {
			stageStates[2].alphaOp = D3DTOP_DISABLE;
			device->SetTextureStageState( 2, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
		}
		device->SetTexture( 1, NULL );
		stageStates[1].texture = NULL;
	}
}

/*
================
D3DTexturePipeline::ConfigureMultipass
================
*/
// FUNCTION: STBC 0x7CE750
void D3DTexturePipeline::ConfigureMultipass() {
	if ( nextStage ) {
		renderState->ApplyAlpha( alphaProperties[pipelineStages[nextStage]->blend] );
	}
}

/*
================
D3DTexturePipeline::ConfigureStage0
================
*/
// FUNCTION: STBC 0x7CE780
void D3DTexturePipeline::ConfigureStage0( unsigned int mode, bool textured, bool vertexColor ) {
	// AnimOnly.exe 0x5270BB (D3DTexturePipeline.cpp) writes each operation
	// out, as ConfigureStage2 does
	if ( textured ) {
		if ( vertexColor ) {
			const NiD3DTextureOps &ops = textureOps[mode];
			if ( stageStates[0].colorOp != ops.colorOp ) {
				device->SetTextureStageState( 0, D3DTSS_COLOROP, ops.colorOp );
				stageStates[0].colorOp = ops.colorOp;
			}
			if ( stageStates[0].alphaOp != ops.alphaOp ) {
				device->SetTextureStageState( 0, D3DTSS_ALPHAOP, ops.alphaOp );
				stageStates[0].alphaOp = ops.alphaOp;
			}
		} else if ( mode == NiTextureModeProperty::APPLY_MODULATE_VERTEX ) {
			if ( stageStates[0].colorOp != D3DTOP_SELECTARG1 ) {
				device->SetTextureStageState( 0, D3DTSS_COLOROP, D3DTOP_SELECTARG1 );
				stageStates[0].colorOp = D3DTOP_SELECTARG1;
			}
			if ( stageStates[0].alphaOp != D3DTOP_MODULATE ) {
				device->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE );
				stageStates[0].alphaOp = D3DTOP_MODULATE;
			}
		} else {
			if ( stageStates[0].colorOp != D3DTOP_SELECTARG1 ) {
				device->SetTextureStageState( 0, D3DTSS_COLOROP, D3DTOP_SELECTARG1 );
				stageStates[0].colorOp = D3DTOP_SELECTARG1;
			}
			if ( stageStates[0].alphaOp != D3DTOP_SELECTARG1 ) {
				device->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1 );
				stageStates[0].alphaOp = D3DTOP_SELECTARG1;
			}
		}
	} else {
		if ( stageStates[0].colorOp != D3DTOP_SELECTARG2 ) {
			device->SetTextureStageState( 0, D3DTSS_COLOROP, D3DTOP_SELECTARG2 );
			stageStates[0].colorOp = D3DTOP_SELECTARG2;
		}
		if ( stageStates[0].alphaOp != D3DTOP_SELECTARG2 ) {
			device->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2 );
			stageStates[0].alphaOp = D3DTOP_SELECTARG2;
		}
		device->SetTexture( 0, NULL );
		stageStates[0].texture = NULL;
	}
}

/*
================
D3DTexturePipeline::ValidateMultipassMode

The cases are in retail's order (its block layout); each returns on its
own.
================
*/
// FUNCTION: STBC 0x7CE920
unsigned char D3DTexturePipeline::ValidateMultipassMode( MTextBlend blend ) {
	switch ( blend ) {
	case BLEND_MULTIPLY:
		if ( ( renderState->GetSourceBlendModes() & ( 1 << NiAlphaProperty::ALPHA_ZERO ) ) && ( renderState->GetDestBlendModes() & ( 1 << NiAlphaProperty::ALPHA_SRCCOLOR ) ) ) {
			return 2;
		}
		return 0;
	case BLEND_ALPHA:
		if ( ( renderState->GetSourceBlendModes() & ( 1 << NiAlphaProperty::ALPHA_SRCALPHA ) ) && ( renderState->GetDestBlendModes() & ( 1 << NiAlphaProperty::ALPHA_INVSRCALPHA ) ) ) {
			return 2;
		}
		return 0;
	case BLEND_ADD:
		if ( ( renderState->GetSourceBlendModes() & ( 1 << NiAlphaProperty::ALPHA_ONE ) ) && ( renderState->GetDestBlendModes() & ( 1 << NiAlphaProperty::ALPHA_ONE ) ) ) {
			return 2;
		}
		return 0;
	case BLEND_ALPHA_ADD:
		if ( ( renderState->GetSourceBlendModes() & ( 1 << NiAlphaProperty::ALPHA_SRCALPHA ) ) && ( renderState->GetDestBlendModes() & ( 1 << NiAlphaProperty::ALPHA_ONE ) ) ) {
			return 2;
		}
		return 0;
	}
	return 0;
}

/*
================
D3DTexturePipeline::DrawTestTriangles

Two screen triangles, one of each winding, so that one of them is drawn
whatever the culling.
================
*/
inline void D3DTexturePipeline::DrawTestTriangles() {
	device->BeginScene();

	D3DTLVERTEX vertices[6];
	memset( vertices, 0, sizeof( vertices ) );
	vertices[1].sy = 2.0f;
	vertices[2].sx = 2.0f;
	vertices[4].sx = 2.0f;
	vertices[5].sy = 2.0f;
	vertices[0].rhw = vertices[1].rhw = vertices[2].rhw = vertices[3].rhw = vertices[4].rhw = vertices[5].rhw = 0.5f;
	vertices[0].sz = vertices[1].sz = vertices[2].sz = vertices[3].sz = vertices[4].sz = vertices[5].sz = 0.5f;
	device->DrawPrimitive( D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, vertices, 6, D3DDP_WAIT );

	device->EndScene();
}

/*
================
D3DTexturePipeline::ValidateMultitexturing

Finds the passes each multitexture mode takes with each pair of texture
pixel formats: a mode the device validates in one pass is SINGLE_PASS,
any other takes the passes of its blending setup. Without a test, or on
a device with fewer than two stages, every mode takes its blend passes.
The test runs with the vertex color in the first stage, then in the last
one, and keeps the order that validates more single-pass modes. It also
checks trilinear filtering and independent addressing in a single pass.
================
*/
// FUNCTION: STBC 0x7CE9C0
bool D3DTexturePipeline::ValidateMultitexturing( bool test ) {
	InitPipeline();
	SetFlag( TRILINEAR );
	ClearFlag( SEPARATE_MEMORIES );
	ClearFlag( VERTEX_COLOR_LAST );
	SetFlag( INDEPENDENT_ADDRESSING );
	SetFlag( STAGE1_TRILINEAR );
	device->SetTexture( 0, NULL );
	device->SetTexture( 1, NULL );
	if ( stageStates[0].colorOp != D3DTOP_SELECTARG2 ) {
		device->SetTextureStageState( 0, D3DTSS_COLOROP, D3DTOP_SELECTARG2 );
		stageStates[0].colorOp = D3DTOP_SELECTARG2;
	}
	if ( stageStates[0].alphaOp != D3DTOP_SELECTARG2 ) {
		device->SetTextureStageState( 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2 );
		stageStates[0].alphaOp = D3DTOP_SELECTARG2;
	}

	DWORD passes = 0;
	HRESULT result;
	if ( !( deviceDesc.dwTextureOpCaps & D3DTEXOPCAPS_SELECTARG2 ) ) {
		result = device->ValidateDevice( &passes );
		if ( result != D3D_OK ) {
			NiD3DRender::Warning( "(Creation): Device cannot support required SELECTARG2 mode" );
			NiD3DRender::Error( "Creation failed: 3D Device cannot support required capabilities" );
			return false;
		}
	}

	// the test needs two stages
	if ( deviceDesc.wMaxTextureBlendStages < 2 ) {
		goto noTest;
	}
	if ( deviceDesc.wMaxSimultaneousTextures < 2 ) {
		goto noTest;
	}
	if ( deviceDesc.dwDevCaps & D3DDEVCAPS_SEPARATETEXTUREMEMORIES ) {
		SetFlag( SEPARATE_MEMORIES );
	}
	if ( !test ) {
		goto noTest;
	}

	{
		// unused: the debug copy (AnimOnly.exe 0x527691) reads it too
		bool hardware = IsFlagSet( HARDWARE );

		// a test texture of each pixel format for each stage
		int memory0;
		int memory1;
		if ( IsFlagSet( SEPARATE_MEMORIES ) ) {
			memory0 = 0;
			memory1 = 1;
		} else {
			memory0 = -1;
			memory1 = -1;
		}
		unsigned int format;
		IDirectDrawSurface7 *textures0[8];
		IDirectDrawSurface7 *textures1[8];
		for ( format = 0; format < 7; format++ ) {
			textures0[format] = textureManager->CreateTestTexture( (NiImage::TexFormat)format, memory0 );
			textures1[format] = textureManager->CreateTestTexture( (NiImage::TexFormat)format, memory1 );
		}
		textures0[7] = NULL;
		textures1[7] = NULL;

		unsigned char modes[2][5][8][8];
		unsigned int singlePass[2];
		unsigned int multiPass[2];
		unsigned int invalid[2];
		singlePass[0] = 0;
		multiPass[0] = 0;
		invalid[0] = 0;
		singlePass[1] = 0;
		multiPass[1] = 0;
		invalid[1] = 0;

		stageStates[0].texCoordIndex = 0;
		device->SetTextureStageState( 0, D3DTSS_TEXCOORDINDEX, 0 );
		stageStates[1].texCoordIndex = 0;
		device->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, 0 );

		unsigned int order;
		unsigned int mode;
		unsigned int i;
		unsigned int j;
		for ( order = 0; order < 2; order++ ) {
			for ( mode = 0; mode < 5; mode++ ) {
				ConfigureStage1( (MTextBlend)mode );
				for ( i = 0; i < 8; i++ ) {
					for ( j = 0; j < 8; j++ ) {
						// BUG: tests stage 0's texture of the second format, then sets stage 1's
						if ( textures0[i] && textures0[j] ) {
							device->SetTexture( 0, textures0[i] );
							device->SetTexture( 1, textures1[j] );
						} else {
							modes[order][mode][i][j] = 0;
							continue;
						}
						// LINEAGE: unused: the SDK's debug NetImmerse 3.1 (AnimOnly.exe 0x5279AC) computes it too
						bool alphaFormat = ( i == 4 || i == 3 || i == 5 ) ? true : false;		// (name invented)
						if ( IsFlagSet( VERTEX_COLOR_LAST ) ) {
							ConfigureStage2( NiTextureModeProperty::APPLY_MODULATE, true );
							ConfigureStage0( NiTextureModeProperty::APPLY_REPLACE, true, true );
						} else {
							ConfigureStage0( NiTextureModeProperty::APPLY_MODULATE, true, true );
						}
						DrawTestTriangles();

						passes = 0;
						result = device->ValidateDevice( &passes );
						if ( result != D3D_OK ) {
							modes[order][mode][i][j] = ValidateMultipassMode( (MTextBlend)mode );
							if ( modes[order][mode][i][j] ) {
								multiPass[order]++;
							} else {
								invalid[order]++;
							}
						} else if ( passes > 1 ) {
							modes[order][mode][i][j] = ValidateMultipassMode( (MTextBlend)mode );
							if ( modes[order][mode][i][j] ) {
								multiPass[order]++;
							} else {
								invalid[order]++;
							}
						} else {
							if ( !singlePass[order] ) {
								// the first single pass: whether stage 1 filters
								// trilinearly too
								device->SetTextureStageState( 1, D3DTSS_MAGFILTER, D3DTFG_LINEAR );
								device->SetTextureStageState( 1, D3DTSS_MINFILTER, D3DTFN_LINEAR );
								device->SetTextureStageState( 1, D3DTSS_MIPFILTER, D3DTFP_LINEAR );
								DrawTestTriangles();
								passes = 0;
								result = device->ValidateDevice( &passes );
								if ( result != D3D_OK ) {
									ClearFlag( STAGE1_TRILINEAR );
								}
								device->SetTextureStageState( 1, D3DTSS_MAGFILTER, D3DTFG_POINT );
								device->SetTextureStageState( 1, D3DTSS_MINFILTER, D3DTFN_POINT );
								device->SetTextureStageState( 1, D3DTSS_MIPFILTER, D3DTFP_NONE );
							}
							modes[order][mode][i][j] = ValidateMultipassMode( (MTextBlend)mode ) | SINGLE_PASS;
							singlePass[order]++;
						}
					}
				}
			}

			if ( singlePass[order] ) {
				char message[256];
				if ( IsFlagSet( VERTEX_COLOR_LAST ) ) {
					sprintf( message, "(Creation): Device supports vertex-lastsingle pass multitexturing: %u modes", singlePass[order] );
				} else {
					sprintf( message, "(Creation): Device supports vertex-firstsingle pass multitexturing: %u modes", singlePass[order] );
				}
				NiD3DRender::Message( message );
			}

			if ( IsFlagClear( VERTEX_COLOR_LAST ) && deviceDesc.wMaxSimultaneousTextures < deviceDesc.wMaxTextureBlendStages ) {
				SetFlag( VERTEX_COLOR_LAST );
				NiD3DRender::Message( "(Creation): - trying single-pass vertex-last" );
				continue;
			}
			break;
		}

		// the order of the vertex color kept (name invented)
		unsigned int best;
		if ( singlePass[0] > singlePass[1] ) {
			best = 0;
			ClearFlag( VERTEX_COLOR_LAST );
			NiD3DRender::Message( "(Creation): Device supports more single-pass vertex-first than vertex-last modes" );
		} else if ( singlePass[0] == singlePass[1] ) {
			best = 0;
			ClearFlag( VERTEX_COLOR_LAST );
			NiD3DRender::Message( "(Creation): Device supports an equal number ofsingle-pass vertex-first and vertex-last modes" );
		} else if ( !singlePass[0] && !singlePass[1] ) {
			best = 0;
			ClearFlag( VERTEX_COLOR_LAST );
			NiD3DRender::Message( "(Creation): Device supports no single-pass modes" );
		} else {
			best = 1;
			SetFlag( VERTEX_COLOR_LAST );
			NiD3DRender::Message( "(Creation): Device supports more single-pass vertex-last than vertex-first modes" );
		}
		memcpy( multiTexturePasses, modes[best], sizeof( multiTexturePasses ) );

		char message[256];
		sprintf( message, "(Creation): Number of available single-pass multitexture modes: %u", singlePass[best] );
		NiD3DRender::Message( message );
		sprintf( message, "(Creation): Number of available multi-pass multitexture modes: %u", multiPass[best] );
		NiD3DRender::Message( message );
		sprintf( message, "(Creation): Number of available invalid multitexture modes: %u", invalid[best] );
		NiD3DRender::Message( message );

		if ( textures0[1] && textures1[1] ) {
			device->SetTexture( 0, textures0[1] );
			device->SetTexture( 1, textures1[1] );
			if ( IsFlagSet( VERTEX_COLOR_LAST ) ) {
				ConfigureStage0( NiTextureModeProperty::APPLY_REPLACE, true, true );
			} else {
				ConfigureStage0( NiTextureModeProperty::APPLY_MODULATE, true, true );
			}
			device->SetTextureStageState( 2, D3DTSS_COLOROP, D3DTOP_DISABLE );
			stageStates[2].colorOp = D3DTOP_DISABLE;
			device->SetTextureStageState( 2, D3DTSS_ALPHAOP, D3DTOP_DISABLE );
			stageStates[2].alphaOp = D3DTOP_DISABLE;

			// the stages addressed apart
			device->SetTextureStageState( 0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP );
			device->SetTextureStageState( 1, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP );
			for ( mode = 0; mode < 5; mode++ ) {
				if ( multiTexturePasses[mode][1][1] & SINGLE_PASS ) {
					ConfigureStage1( (MTextBlend)mode );
					DrawTestTriangles();
					result = device->ValidateDevice( &passes );
					if ( result != D3D_OK ) {
						ClearFlag( INDEPENDENT_ADDRESSING );
						break;
					}
				}
			}
			device->SetTextureStageState( 0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP );
			device->SetTextureStageState( 1, D3DTSS_ADDRESS, D3DTADDRESS_WRAP );

			// both stages filtered trilinearly
			if ( deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR ) {
				device->SetTextureStageState( 0, D3DTSS_MAGFILTER, D3DTFG_LINEAR );
				device->SetTextureStageState( 0, D3DTSS_MINFILTER, D3DTFN_LINEAR );
				device->SetTextureStageState( 0, D3DTSS_MIPFILTER, D3DTFP_LINEAR );
				device->SetTextureStageState( 1, D3DTSS_MAGFILTER, D3DTFG_LINEAR );
				device->SetTextureStageState( 1, D3DTSS_MINFILTER, D3DTFN_LINEAR );
				device->SetTextureStageState( 1, D3DTSS_MIPFILTER, D3DTFP_LINEAR );
				for ( mode = 0; mode < 5; mode++ ) {
					if ( multiTexturePasses[mode][1][1] & SINGLE_PASS ) {
						ConfigureStage1( (MTextBlend)mode );
						DrawTestTriangles();
						result = device->ValidateDevice( &passes );
						if ( result != D3D_OK ) {
							ClearFlag( TRILINEAR );
							break;
						}
					}
				}
			}
		}

		if ( IsFlagClear( TRILINEAR ) ) {
			NiD3DRender::Message( "(Creation): Device cannot do trilerp in multitexture mode" );
		}
		if ( IsFlagClear( INDEPENDENT_ADDRESSING ) ) {
			NiD3DRender::Message( "(Creation): Device cannot do independent texture addressing inmultitexture mode" );
			NiD3DRender::Message( "(Creation): NI D3D Renderer will multipass these cases" );
		}

		for ( format = 0; format < 7; format++ ) {
			if ( textures0[format] ) {
				textures0[format]->Release();
			}
			if ( textures1[format] ) {
				textures1[format]->Release();
			}
		}
		device->SetTexture( 0, NULL );
		device->SetTexture( 1, NULL );
		device->SetTexture( 0, NULL );
		device->SetTexture( 1, NULL );

		InitPipeline();
		return true;
	}

noTest:
	// every mode takes the passes of its blending setup
	for ( unsigned int mode = 0; mode < 5; mode++ ) {
		for ( unsigned int i = 0; i < 8; i++ ) {
			for ( unsigned int j = 0; j < 8; j++ ) {
				multiTexturePasses[mode][i][j] = ValidateMultipassMode( (MTextBlend)mode );
			}
		}
	}
	InitPipeline();
	return true;
}

/*
================
D3DTexturePipeline::SetClamping
================
*/
// FUNCTION: STBC 0x7CF6E0
void D3DTexturePipeline::SetClamping( NiTextureModeProperty::ClampMode clampMode, D3DTexturePipeline::TextureSettings *stage ) {
	stage->addressU = addressModes[clampMode][0];
	stage->addressV = addressModes[clampMode][1];
}

/*
================
D3DTexturePipeline::ApplyClamping

Sets a device stage's addressing to a pass stage's, in both directions at
once when the device can't address them apart.
================
*/
// FUNCTION: STBC 0x7CF710
void D3DTexturePipeline::ApplyClamping( unsigned int stage, unsigned int index ) {
	DWORD addressU = pipelineStages[index]->addressU;
	DWORD addressV = pipelineStages[index]->addressV;
	if ( IsFlagSet( INDEPENDENT_UV ) ) {
		if ( stageStates[stage].addressU != addressU ) {
			stageStates[stage].addressU = addressU;
			device->SetTextureStageState( stage, D3DTSS_ADDRESSU, addressU );
		}
		if ( stageStates[stage].addressV != addressV ) {
			stageStates[stage].addressV = addressV;
			device->SetTextureStageState( stage, D3DTSS_ADDRESSV, addressV );
		}
	} else if ( stageStates[stage].addressU != addressU ) {
		stageStates[stage].addressU = addressU;
		stageStates[stage].addressV = addressU;
		device->SetTextureStageState( stage, D3DTSS_ADDRESS, addressU );
	}
}

/*
================
D3DTexturePipeline::SetFiltering
================
*/
// FUNCTION: STBC 0x7CF7C0
void D3DTexturePipeline::SetFiltering( NiTextureModeProperty::FilterMode filterMode, D3DTexturePipeline::TextureSettings *stage ) {
	stage->filterMode = filterMode;
}

/*
================
D3DTexturePipeline::ApplyFiltering

Sets a device stage's filtering to a pass stage's filter mode: without
mipmaps the mipmapped modes fall back to their plain filter, and without
trilinear filtering the modes that blend mipmaps take the nearest one.
================
*/
// FUNCTION: STBC 0x7CF7D0
void D3DTexturePipeline::ApplyFiltering( bool mipmapped, bool trilinear, unsigned int stage, unsigned int index ) {
	unsigned int stageFilter = pipelineStages[index]->filterMode;	// (name invented)
	unsigned int filterMode;
	if ( mipmapped ) {
		if ( trilinear ) {
			filterMode = stageFilter;
		} else if ( stageFilter == NiTextureModeProperty::FILTER_TRILERP ) {
			filterMode = NiTextureModeProperty::FILTER_BILERP_MIPNEAREST;
		} else if ( stageFilter == NiTextureModeProperty::FILTER_NEAREST_MIPLERP ) {
			filterMode = NiTextureModeProperty::FILTER_NEAREST_MIPNEAREST;
		} else {
			filterMode = stageFilter;
		}
	} else if ( stageFilter == NiTextureModeProperty::FILTER_NEAREST_MIPNEAREST || stageFilter == NiTextureModeProperty::FILTER_NEAREST_MIPLERP ) {
		filterMode = NiTextureModeProperty::FILTER_NEAREST;
	} else if ( stageFilter == NiTextureModeProperty::FILTER_BILERP_MIPNEAREST || stageFilter == NiTextureModeProperty::FILTER_TRILERP ) {
		filterMode = NiTextureModeProperty::FILTER_BILERP;
	} else {
		filterMode = stageFilter;
	}

	if ( stageStates[stage].filterMode != filterMode ) {
		stageStates[stage].filterMode = filterMode;
		device->SetTextureStageState( stage, D3DTSS_MAGFILTER, filterModes[filterMode][1] );
		device->SetTextureStageState( stage, D3DTSS_MINFILTER, filterModes[filterMode][0] );
		device->SetTextureStageState( stage, D3DTSS_MIPFILTER, filterModes[filterMode][2] );
	}
}

/*
================
D3DTexturePipeline::PushProjectedTexture

Sets a stage up for a texture effect: its image, addressing and filtering,
and its coordinates through the setup of the effect's coordinate mode.
================
*/
// FUNCTION: STBC 0x7CF8A0
bool D3DTexturePipeline::PushProjectedTexture( const NiTextureEffect *effect, D3DTexturePipeline::TextureSettings *stage ) {
	if ( effectStageCount >= 8 ) {
		return false;
	}
	if ( !effect->GetSwitch() ) {
		return false;
	}
	NiDDImage *image = static_cast<NiDDImage *>( effect->GetEffectTexture() );
	if ( !image ) {
		return false;
	}
	unsigned int texture = textureManager->GetTextureFormat( image );
	if ( texture == 7 ) {
		return false;
	}

	stage->texCoordIndex = 1;
	const NiMatrix3 &rotate = effect->GetWorldProjectionMatrix();
	const NiPoint3 &translate = effect->GetWorldProjectionTranslation();
	( this->*coordGenFunctions[effect->GetTextureCoordGen()] )( rotate, translate, stage );
	effectStageCount++;
	stage->image = image;
	stage->textureFormat = texture;
	stage->source = (unsigned int)effect;
	stage->vertexColor = false;
	SetFiltering( effect->GetTextureFilter(), stage );
	SetClamping( effect->GetTextureClamp(), stage );
	return true;
}

/*
================
D3DTexturePipeline::PushLightClipper

The next stage of lightClippers takes the effect's clipping plane, moved
into camera space, as its u coordinate: the distance from the plane, a
half texel row in front of it.
================
*/
// FUNCTION: STBC 0x7CF9A0
bool D3DTexturePipeline::PushLightClipper( const NiTextureEffect *effect ) {
	D3DTexturePipeline::TextureSettings *stage = &lightClippers[clippedLightCount];
	const NiPlane &plane = effect->GetWorldClippingPlane();
	float x = plane.GetNormal().x;
	float y = plane.GetNormal().y;
	float z = plane.GetNormal().z;
	float constant = plane.GetConstant();

	D3DMATRIX &transform = stage->transform;
	transform._11 = cameraRotate.GetEntry( 0, 0 ) * x + cameraRotate.GetEntry( 1, 0 ) * y + cameraRotate.GetEntry( 2, 0 ) * z;
	transform._21 = cameraRotate.GetEntry( 0, 1 ) * x + cameraRotate.GetEntry( 1, 1 ) * y + cameraRotate.GetEntry( 2, 1 ) * z;
	transform._31 = cameraRotate.GetEntry( 0, 2 ) * x + cameraRotate.GetEntry( 1, 2 ) * y + cameraRotate.GetEntry( 2, 2 ) * z;
	transform._41 = 0.5f + x * cameraTranslate.x + y * cameraTranslate.y + z * cameraTranslate.z - constant;
	effectStageCount++;
	stage->source = (unsigned int)effect;
	return true;
}

/*
================
D3DTexturePipeline::PushShadowClipper

As PushLightClipper, for the next stage of shadowClippers and the plane facing
the other way.
================
*/
// FUNCTION: STBC 0x7CFA70
bool D3DTexturePipeline::PushShadowClipper( const NiTextureEffect *effect ) {
	D3DTexturePipeline::TextureSettings *stage = &shadowClippers[clippedShadowCount];
	const NiPlane &plane = effect->GetWorldClippingPlane();
	float x = -plane.GetNormal().x;
	float y = -plane.GetNormal().y;
	float z = -plane.GetNormal().z;
	float constant = -plane.GetConstant();

	D3DMATRIX &transform = stage->transform;
	transform._11 = cameraRotate.GetEntry( 0, 0 ) * x + cameraRotate.GetEntry( 1, 0 ) * y + cameraRotate.GetEntry( 2, 0 ) * z;
	transform._21 = cameraRotate.GetEntry( 0, 1 ) * x + cameraRotate.GetEntry( 1, 1 ) * y + cameraRotate.GetEntry( 2, 1 ) * z;
	transform._31 = cameraRotate.GetEntry( 0, 2 ) * x + cameraRotate.GetEntry( 1, 2 ) * y + cameraRotate.GetEntry( 2, 2 ) * z;
	transform._41 = 0.5f + x * cameraTranslate.x + y * cameraTranslate.y + z * cameraTranslate.z - constant;
	effectStageCount++;
	stage->source = (unsigned int)effect;
	return true;
}

/*
================
D3DTexturePipeline::UpdateProjectedTextures

Sets the effect stages up for an effect state: each projected light and
shadow takes a stage, a clipping one also a clipping plane stage, and the
environment and fog maps take their own stages.
================
*/
// FUNCTION: STBC 0x7CFB50
void D3DTexturePipeline::UpdateProjectedTextures( const NiDynamicEffectState *effects ) {
	if ( effects == effectState ) {
		return;
	}

	ClearProjectedTextures();
	if ( !effects ) {
		return;
	}
	effectState = effects;

	NiDynamicEffectState::ListItem *pos = effects->GetProjLightHeadPos();
	while ( pos ) {
		NiTextureEffect *effect = effects->GetNextProjLight( pos );
		if ( effect->GetClippingPlaneEnable() ) {
			if ( PushProjectedTexture( effect, &clippedLights[clippedLightCount] ) ) {
				PushLightClipper( effect );
				clippedLightCount++;
			}
		} else if ( PushProjectedTexture( effect, &projectedLights[projectedLightCount] ) ) {
			projectedLightCount++;
		}
	}

	pos = effects->GetProjShadowHeadPos();
	while ( pos ) {
		NiTextureEffect *effect = effects->GetNextProjShadow( pos );
		if ( effect->GetClippingPlaneEnable() ) {
			if ( PushProjectedTexture( effect, &clippedShadows[clippedShadowCount] ) ) {
				PushShadowClipper( effect );
				clippedShadowCount++;
			}
		} else if ( PushProjectedTexture( effect, &projectedShadows[projectedShadowCount] ) ) {
			projectedShadowCount++;
		}
	}

	NiTextureEffect *map = effects->GetEnvironmentMap();
	if ( map ) {
		hasEnvironmentMap = PushProjectedTexture( map, &environmentMap );
	}
	map = effects->GetFogMap();
	if ( map ) {
		hasFogMap = PushProjectedTexture( map, &fogMap );
	}
}

/*
================
D3DTexturePipeline::ClearProjectedTextures

Clears the per-frame state.
================
*/
// FUNCTION: STBC 0x7CFD30
void D3DTexturePipeline::ClearProjectedTextures() {
	projectedLightCount = 0;
	clippedLightCount = 0;
	projectedShadowCount = 0;
	clippedShadowCount = 0;
	hasEnvironmentMap = false;
	hasFogMap = false;
	effectStageCount = 0;
}

/*
================
D3DTexturePipeline::InitPipeline

Stage 0 passes its texture through, and stages 1 and 2 are off; the
states are kept and set on the device. Stage 3 is turned off and the
texture wrapping of the first two coordinate sets cleared.
================
*/
// FUNCTION: STBC 0x7CFD60
void D3DTexturePipeline::InitPipeline() {
	DeviceStage &stage0 = stageStates[0];
	stage0.colorOp = D3DTOP_SELECTARG1;
	stage0.colorArg1 = D3DTA_TEXTURE;
	stage0.colorArg2 = D3DTA_DIFFUSE;
	stage0.alphaOp = D3DTOP_SELECTARG1;
	stage0.alphaArg1 = D3DTA_TEXTURE;
	stage0.alphaArg2 = D3DTA_DIFFUSE;
	stage0.texture = NULL;
	stage0.texCoordIndex = 0;
	stage0.addressU = D3DTADDRESS_WRAP;
	stage0.addressV = D3DTADDRESS_WRAP;
	stage0.filterMode = 0;
	stage0.transformMode = 0;

	DeviceStage &stage1 = stageStates[1];
	stage1.colorOp = D3DTOP_DISABLE;
	stage1.colorArg1 = D3DTA_TEXTURE;
	stage1.colorArg2 = D3DTA_CURRENT;
	stage1.alphaOp = D3DTOP_DISABLE;
	stage1.alphaArg1 = D3DTA_TEXTURE;
	stage1.alphaArg2 = D3DTA_CURRENT;
	stage1.texture = NULL;
	stage1.texCoordIndex = 1;
	stage1.addressU = D3DTADDRESS_WRAP;
	stage1.addressV = D3DTADDRESS_WRAP;
	stage1.filterMode = 0;
	stage1.transformMode = 0;

	DeviceStage &stage2 = stageStates[2];
	stage2.colorOp = D3DTOP_DISABLE;
	stage2.colorArg1 = D3DTA_CURRENT;
	stage2.colorArg2 = D3DTA_DIFFUSE;
	stage2.alphaOp = D3DTOP_DISABLE;
	stage2.alphaArg1 = D3DTA_CURRENT;
	stage2.alphaArg2 = D3DTA_DIFFUSE;
	stage2.texture = NULL;
	stage2.texCoordIndex = 0;
	stage2.addressU = D3DTADDRESS_WRAP;
	stage2.addressV = D3DTADDRESS_WRAP;
	stage2.filterMode = 0;
	stage2.transformMode = 0;

	device->SetTextureStageState( 0, D3DTSS_COLOROP, stage0.colorOp );
	device->SetTextureStageState( 0, D3DTSS_COLORARG1, stage0.colorArg1 );
	device->SetTextureStageState( 0, D3DTSS_COLORARG2, stage0.colorArg2 );
	device->SetTextureStageState( 0, D3DTSS_ALPHAOP, stage0.alphaOp );
	device->SetTextureStageState( 0, D3DTSS_ALPHAARG1, stage0.alphaArg1 );
	device->SetTextureStageState( 0, D3DTSS_ALPHAARG2, stage0.alphaArg2 );
	device->SetTextureStageState( 0, D3DTSS_TEXCOORDINDEX, stage0.texCoordIndex );
	device->SetTextureStageState( 0, D3DTSS_ADDRESS, stage0.addressU );
	device->SetTextureStageState( 0, D3DTSS_MAGFILTER, filterModes[stage0.filterMode][1] );
	device->SetTextureStageState( 0, D3DTSS_MINFILTER, filterModes[stage0.filterMode][0] );
	device->SetTextureStageState( 0, D3DTSS_MIPFILTER, filterModes[stage0.filterMode][2] );

	device->SetTextureStageState( 1, D3DTSS_COLOROP, stage1.colorOp );
	device->SetTextureStageState( 1, D3DTSS_COLORARG1, stage1.colorArg1 );
	device->SetTextureStageState( 1, D3DTSS_COLORARG2, stage1.colorArg2 );
	device->SetTextureStageState( 1, D3DTSS_ALPHAOP, stage1.alphaOp );
	device->SetTextureStageState( 1, D3DTSS_ALPHAARG1, stage1.alphaArg1 );
	device->SetTextureStageState( 1, D3DTSS_ALPHAARG2, stage1.alphaArg2 );
	device->SetTextureStageState( 1, D3DTSS_TEXCOORDINDEX, stage1.texCoordIndex );
	device->SetTextureStageState( 1, D3DTSS_ADDRESS, stage1.addressU );
	device->SetTextureStageState( 1, D3DTSS_MAGFILTER, filterModes[stage1.filterMode][1] );
	device->SetTextureStageState( 1, D3DTSS_MINFILTER, filterModes[stage1.filterMode][0] );
	device->SetTextureStageState( 1, D3DTSS_MIPFILTER, filterModes[stage1.filterMode][2] );

	device->SetTextureStageState( 2, D3DTSS_COLOROP, stage2.colorOp );
	device->SetTextureStageState( 2, D3DTSS_COLORARG1, stage2.colorArg1 );
	device->SetTextureStageState( 2, D3DTSS_COLORARG2, stage2.colorArg2 );
	device->SetTextureStageState( 2, D3DTSS_ALPHAOP, stage2.alphaOp );
	device->SetTextureStageState( 2, D3DTSS_ALPHAARG1, stage2.alphaArg1 );
	device->SetTextureStageState( 2, D3DTSS_ALPHAARG2, stage2.alphaArg2 );

	device->SetTextureStageState( 3, D3DTSS_COLOROP, D3DTOP_DISABLE );
	device->SetTextureStageState( 3, D3DTSS_ALPHAOP, D3DTOP_DISABLE );

	device->SetRenderState( D3DRENDERSTATE_WRAP0, 0 );
	device->SetRenderState( D3DRENDERSTATE_WRAP1, 0 );
}

/*
================
D3DTexturePipeline::ProcessMultipassVertices

Transforms (and lights and clips, when asked) an object's vertices into
a screen-space vertex buffer of the vertex buffer manager. Each texture
set takes a stage that passes its coordinates through the first pass
stage's coordinate setup, and each pass stage that generates its
coordinates takes the next stage; its coordinates are then read from
that set. Returns NULL when the processing fails. As the debug copy has
it (AnimOnly.exe 0x529916, D3DTexturePipeline.cpp: one counter for both
loops, the stage disabled through its cached state written out, the
vertex format and flags in locals, assert( !hErr )).
================
*/
// FUNCTION: STBC 0x7D0170
IDirect3DVertexBuffer7 *D3DTexturePipeline::ProcessMultipassVertices( bool lighting, bool clip, unsigned int vertexCount, unsigned int textureSets,
															 IDirect3DVertexBuffer7 *vertexBuffer ) {
	unsigned int i;
	for ( i = 0; i < textureSets; i++ ) {
		DWORD texCoordIndex = pipelineStages[0]->texCoordIndex;
		pipelineStages[0]->texCoordIndex = i;
		UpdateTextureCoords( i, 0 );
		pipelineStages[0]->texCoordIndex = texCoordIndex;
		device->SetTextureStageState( i, D3DTSS_COLOROP, D3DTOP_SELECTARG1 );
		stageStates[i].colorOp = D3DTOP_SELECTARG1;
	}

	// the generated coordinates take the stages after the texture sets
	unsigned int stage = textureSets;
	for ( i = 0; i < stageCount; i++ ) {
		if ( pipelineStages[i]->texCoordIndex >= 8 ) {
			if ( stage < 8 ) {
				UpdateTextureCoords( stage, i );
				pipelineStages[i]->texCoordIndex = stage;
				device->SetTextureStageState( stage, D3DTSS_COLOROP, D3DTOP_SELECTARG1 );
				stageStates[stage].colorOp = D3DTOP_SELECTARG1;
				stage++;
			} else {
				pipelineStages[i]->texCoordIndex = 7;
				break;
			}
		}
	}

	if ( stage < 8 && stageStates[stage].colorOp != D3DTOP_DISABLE ) {
		device->SetTextureStageState( stage, D3DTSS_COLOROP, D3DTOP_DISABLE );
		stageStates[stage].colorOp = D3DTOP_DISABLE;
	}

	DWORD fvf = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | ( ( ( stage ? stage : 1 ) << D3DFVF_TEXCOUNT_SHIFT ) & 0xF00 );	// 0xF00: the texture count's bits
	IDirect3DVertexBuffer7 *screenBuffer = vertexBufferManager->GetBuffer( fvf, vertexCount );
	DWORD flags = ( clip ? D3DVOP_CLIP : 0 ) | D3DVOP_TRANSFORM | ( lighting ? D3DVOP_LIGHT : 0 );
	HRESULT result = screenBuffer->ProcessVertices( flags, 0, vertexCount, vertexBuffer, 0, device, 0 );
	assert( !result );

	device->SetTextureStageState( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );
	stageStates[1].colorOp = D3DTOP_DISABLE;
	device->SetTextureStageState( 2, D3DTSS_COLOROP, D3DTOP_DISABLE );
	stageStates[2].colorOp = D3DTOP_DISABLE;

	if ( result ) {
		return NULL;
	}
	return screenBuffer;
}

/*
================
D3DTexturePipeline::UpdateCameraTransforms

Keeps the camera's frame, which the projected texture stages use.
================
*/
// FUNCTION: STBC 0x7D0320
void D3DTexturePipeline::UpdateCameraTransforms( const NiPoint3 &direction, const NiPoint3 &up, const NiPoint3 &right, float x, float y, float z ) {
	cameraRotate.SetCol( 0, right.x, right.y, right.z );
	cameraRotate.SetCol( 1, up.x, up.y, up.z );
	cameraRotate.SetCol( 2, direction.x, direction.y, direction.z );
	cameraTranslate = NiPoint3( x, y, z );
}

/*
================
D3DTexturePipeline::PackWorldParallelEffect

Generates the stage's coordinates from the camera-space position, through
the given transform followed by the pipeline's own (cameraRotate,
cameraTranslate).
================
*/
// FUNCTION: STBC 0x7D03A0
void D3DTexturePipeline::PackWorldParallelEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, D3DTexturePipeline::TextureSettings *stage ) {
	stage->texCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
	stage->projected = false;
	D3DMATRIX &transform = stage->transform;
	transform._11 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._21 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._31 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._12 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._22 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._32 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._13 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._23 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._33 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._41 = rotate.GetEntry( 0, 0 ) * cameraTranslate[0] + rotate.GetEntry( 0, 1 ) * cameraTranslate[1] + rotate.GetEntry( 0, 2 ) * cameraTranslate[2]
		+ translate.x;
	transform._42 = rotate.GetEntry( 1, 0 ) * cameraTranslate[0] + rotate.GetEntry( 1, 1 ) * cameraTranslate[1] + rotate.GetEntry( 1, 2 ) * cameraTranslate[2]
		+ translate.y;
	transform._43 = rotate.GetEntry( 2, 0 ) * cameraTranslate[0] + rotate.GetEntry( 2, 1 ) * cameraTranslate[1] + rotate.GetEntry( 2, 2 ) * cameraTranslate[2]
		+ translate.z;
}

/*
================
D3DTexturePipeline::PackWorldPerspectiveEffect

As PackWorldParallelEffect, with the stage's projected set.
================
*/
// FUNCTION: STBC 0x7D0560
void D3DTexturePipeline::PackWorldPerspectiveEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, D3DTexturePipeline::TextureSettings *stage ) {
	stage->texCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
	stage->projected = true;
	D3DMATRIX &transform = stage->transform;
	transform._11 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._21 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._31 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._12 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._22 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._32 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._13 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._23 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._33 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._41 = rotate.GetEntry( 0, 0 ) * cameraTranslate[0] + rotate.GetEntry( 0, 1 ) * cameraTranslate[1] + rotate.GetEntry( 0, 2 ) * cameraTranslate[2]
		+ translate.x;
	transform._42 = rotate.GetEntry( 1, 0 ) * cameraTranslate[0] + rotate.GetEntry( 1, 1 ) * cameraTranslate[1] + rotate.GetEntry( 1, 2 ) * cameraTranslate[2]
		+ translate.y;
	transform._43 = rotate.GetEntry( 2, 0 ) * cameraTranslate[0] + rotate.GetEntry( 2, 1 ) * cameraTranslate[1] + rotate.GetEntry( 2, 2 ) * cameraTranslate[2]
		+ translate.z;
}

/*
================
D3DTexturePipeline::PackWorldSphereEffect

Generates the stage's coordinates from the camera-space reflection vector,
through the given rotation followed by the pipeline's own (cameraRotate),
then the given translation.
================
*/
// FUNCTION: STBC 0x7D0730
void D3DTexturePipeline::PackWorldSphereEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, D3DTexturePipeline::TextureSettings *stage ) {
	stage->texCoordIndex = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR;
	stage->projected = false;
	D3DMATRIX &transform = stage->transform;
	transform._11 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._21 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._31 = rotate.GetEntry( 0, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 0, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 0, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._12 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._22 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._32 = rotate.GetEntry( 1, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 1, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 1, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._13 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 0 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 0 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 0 );
	transform._23 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 1 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 1 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 1 );
	transform._33 = rotate.GetEntry( 2, 0 ) * cameraRotate.GetEntry( 0, 2 ) + rotate.GetEntry( 2, 1 ) * cameraRotate.GetEntry( 1, 2 )
		+ rotate.GetEntry( 2, 2 ) * cameraRotate.GetEntry( 2, 2 );
	transform._41 = translate.x;
	transform._42 = translate.y;
	transform._43 = translate.z;
}

/*
================
D3DTexturePipeline::PackCameraSphereEffect

Maps the camera-space reflection vector into the texture: u and v from x
and y, scaled by a half and moved to the middle of the texture.
================
*/
// FUNCTION: STBC 0x7D08A0
void D3DTexturePipeline::PackCameraSphereEffect( const NiMatrix3 &rotate, const NiPoint3 &translate, D3DTexturePipeline::TextureSettings *stage ) {
	stage->texCoordIndex = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR;
	stage->projected = false;
	D3DMATRIX &transform = stage->transform;
	transform._11 = transform._12 = transform._13 = transform._21 = transform._23 = transform._32 = transform._33 = 0.0f;
	transform._22 = 0.5f;
	transform._31 = 0.5f;
	transform._41 = 0.5f;
	transform._42 = 0.5f;
	transform._43 = 0.0f;
}

/*
================
D3DTexturePipeline::IsMapDropped

Whether the map has an image and none of the stages in pipelineStages was
set up from it.
================
*/
// FUNCTION: STBC 0x7D08E0
bool D3DTexturePipeline::IsMapDropped( const NiMultiTextureProperty::Map *map ) {
	if ( map && map->GetImage() ) {
		for ( unsigned int i = 0; i < stageCount; i++ ) {
			if ( pipelineStages[i]->source == (unsigned int)map ) {
				return false;
			}
		}
		return true;
	}
	return false;
}

/*
================
D3DTexturePipeline::IsDynamicMapDropped

Whether a texture effect is on, has an image and none of the stages in
pipelineStages was set up from it yet. For an effect already set up, flags
what the passes can't give it: projection from the camera, and its
clipping plane when the stage after it isn't one of the plane stages of
its kind.
================
*/
// FUNCTION: STBC 0x7D0920
bool D3DTexturePipeline::IsDynamicMapDropped( const NiTextureEffect *effect, bool &clipperDropped, bool &projected ) {
	if ( effect && effect->GetSwitch() && effect->GetEffectTexture() ) {
		for ( unsigned int i = 0; i < stageCount; i++ ) {
			if ( pipelineStages[i]->source == (unsigned int)effect ) {
				if ( effect->GetTextureCoordGen() == NiTextureEffect::WORLD_PERSPECTIVE ) {
					projected = true;
				}
				if ( effect->GetClippingPlaneEnable() ) {
					bool dropped = true;	// (name invented)
					if ( i < stageCount - 1 ) {
						D3DTexturePipeline::TextureSettings *next = pipelineStages[i + 1];
						if ( effect->GetEffectType() == NiDynamicEffect::AMBIENT_LIGHT ) {
							for ( unsigned int j = 0; j < 8; j++ ) {
								if ( &lightClippers[j] == next ) {
									dropped = false;
									break;
								}
							}
						} else {
							for ( unsigned int j = 0; j < 8; j++ ) {
								if ( &shadowClippers[j] == next ) {
									dropped = false;
									break;
								}
							}
						}
					}
					if ( dropped ) {
						clipperDropped = true;
					}
				}
				return false;
			}
		}
		return true;
	}
	return false;
}

/*
================
D3DTexturePipeline::ValidateRenderState

Sets the stages up for an object's properties and effects, then returns
the flags of what they ask for that the passes or the device can't give:
multi-texture maps and texture effects left without a stage, addressing
the device can't do, a stage without a source, and too many stages. The
effect stages are cleared again for the next object.
================
*/
// FUNCTION: STBC 0x7D0A00
unsigned int D3DTexturePipeline::ValidateRenderState( const NiPropertyState &state, const NiDynamicEffectState *effects ) {
	NiMultiTextureProperty *multiTexture = state.GetMultiTexture();
	NiTextureProperty *texture = state.GetTexture();	// LINEAGE: AnimOnly.exe 0x52B2C5 (D3DTexturePipeline.cpp) reads it here too, unused
	unsigned int result = 0;
	unsigned int i;

	effectState = NULL;
	UpdatePipeline( state, effects, true, 16 );

	if ( IsMapDropped( multiTexture->GetDarkMap() ) ) {
		result |= 0x2000;
	}
	if ( IsMapDropped( multiTexture->GetDetailMap() ) ) {
		result |= 0x4000;
	}
	if ( IsMapDropped( multiTexture->GetGlossMap() ) ) {
		result |= 0x8000;
	}
	if ( IsMapDropped( multiTexture->GetGlowMap() ) ) {
		result |= 0x10000;
	}
	for ( i = 0; i < multiTexture->GetDecalArrayCount(); i++ ) {
		if ( IsMapDropped( multiTexture->GetDecalMap( i ) ) ) {
			result |= 0x10000;
			break;
		}
	}

	if ( effects ) {
		bool projected = false;
		bool clipperDropped = false;
		if ( IsDynamicMapDropped( effects->GetEnvironmentMap(), clipperDropped, projected ) ) {
			result |= 0x800;
		}
		if ( IsDynamicMapDropped( effects->GetFogMap(), clipperDropped, projected ) ) {
			result |= 0x1000;
		}
		NiDynamicEffectState::ListItem *pos = effects->GetProjLightHeadPos();
		while ( pos ) {
			NiTextureEffect *effect = effects->GetNextProjLight( pos );
			if ( IsDynamicMapDropped( effect, clipperDropped, projected ) ) {
				result |= 0x200;
			}
		}
		pos = effects->GetProjShadowHeadPos();
		while ( pos ) {
			NiTextureEffect *effect = effects->GetNextProjShadow( pos );
			if ( IsDynamicMapDropped( effect, clipperDropped, projected ) ) {
				result |= 0x400;
			}
		}
		if ( projected && !IsFlagSet( PROJECTED ) ) {
			result |= 0x80000;
		}
		if ( clipperDropped ) {
			result |= 0x100000;
		}
	}

	if ( !IsFlagSet( INDEPENDENT_UV ) ) {
		for ( i = 0; i < stageCount; i++ ) {
			if ( pipelineStages[i]->addressU != pipelineStages[i]->addressV ) {
				result |= 0x20;
				break;
			}
		}
	}
	if ( !IsFlagSet( DECAL_ALPHA ) ) {
		for ( i = 0; i < stageCount; i++ ) {
			if ( pipelineStages[i]->addressU == D3DTADDRESS_CLAMP || pipelineStages[i]->addressV == D3DTADDRESS_CLAMP ) {
				result |= 0x10;
				break;
			}
		}
	}
	if ( passCount > 1 ) {
		result |= 0x01;
		if ( state.GetAlpha()->GetAlphaBlending() ) {
			result |= 0x08;
		}
		if ( state.GetFog()->GetFog() ) {
			result |= 0x40;
		}
	}
	for ( i = 0; i < stageCount; i++ ) {
		if ( !pipelineStages[i]->source ) {
			result |= 0x80;
			break;
		}
	}
	if ( ( result & 0x77600 ) && stageCount >= 8 ) {
		result |= 0x100;
	}

	ClearProjectedTextures();
	effectState = NULL;
	return result;
}
