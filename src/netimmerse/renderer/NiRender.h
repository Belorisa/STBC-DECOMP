/*
===============================================================================

	NiRender.h

	The abstract renderer that the scene graph draws through. NiD3DRender is
	the only implementation in the image.

	Evidence: the static initializer at 0x7E2A00 registers "NiRender" with
	NiObject's NiRTTI as its base; the constructor (0x7E2C40) stores the
	vtable at 0x898E50 (55 slots, 34 of them _purecall) and adds the renderer
	to a static list; the scalar deleting destructor is slot 10 (0x7E2D80).
	No string names the virtual functions; the slot names are DamageTool.exe's,
	except the three slots retail adds (16, 21 and 37), named below.

	This header lives with the renderer until the NiRender unit itself is
	reconstructed.

===============================================================================
*/

#ifndef __NIRENDER_H__
#define __NIRENDER_H__

#include "NiObject.h"
#include "NiPointer.h"
#include "NiTList.h"
#include "NiFrustum.h"
#include "NiRect.h"
#include "NiAccumulator.h"
// Gamebryo 1.1.2's NiRenderer.h reads NiColor.h here. Retail shows it: SetClass
// keeps NiColor's copies (0x40DB20, 0x40DB40) ahead of NiAlphaProperty's (0x40DB60),
// and between NiAlphaProperty's and NiGeometryData's registration stubs there is no
// room for it (Game, 0x406750 and 0x406C70; TopWindow, 0x50E2E0 and 0x50E7A0).
#include "NiColor.h"
#include "NiImage.h"
#include "NiDynamicEffect.h"
#include "NiPropertyState.h"
#include "NiDynamicEffectState.h"
#include "NiStreamMacros.h"

class NiPlane;



class NiPoint2;
class NiDynamicEffect;
class NiAVObject;
class NiGeometryData;
class NiTriBasedGeomData;
class NiTrianglesData;
class NiTriStripData;
class NiTriShapeData;
class NiTriStripsData;
class NiParticlesData;
class NiLinesData;
class NiCamera;
class NiDrawableItem;

class NiBound;

class NiImage;
class NiPoint3;
class NiMatrix3;


// FUNCTION: STBC 0x7E2D80 ??_GNiRender@@UAEPAXI@Z @netimmerse/renderer/NiRender
class NiRender : public NiObject {
public:
	// the images GetBuffer gives (DamageTool.exe's type name; the enumerators'
	// names invented)
	enum BufferType {
		BACK_BUFFER = 1,
		FRONT_BUFFER
	};

	// registers the class's loader once; every unit that includes this
	// header calls it from a static initializer (0x7E2A40)
	static int				RegisterLoader();
	// the loader RegisterLoader registers; it creates nothing, the class being
	// abstract (0x7E31B0)
	static void				CreateFromStream( NiStream &stream, NiObject *&object );

	// FUNCTION: STBC 0x7E3520 ?GetRTTI@NiRender@@UBEPBVNiRTTI@@XZ @netimmerse/renderer/NiRender
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiRender();

	virtual const char *	GetDriverInfo() = 0;	// the display device's name
	virtual unsigned int	GetFlags() = 0;
	virtual bool			IsTextureFormatAvailable( NiImage::TexFormat format ) = 0;
	virtual unsigned int	ValidateRenderState( const NiPropertyState &state, const NiDynamicEffectState *effects );
	// the render state's half of ValidateRenderState: what the properties ask
	// for that the device can't give (name invented; NiD3DRender's override)
	// FUNCTION: STBC 0x7E3530 ?ValidateProperties@NiRender@@UAEIPAVNiPropertyState@@@Z @netimmerse/renderer/NiRender
	virtual unsigned int	ValidateProperties( NiPropertyState *state ) { return 0x800000; }
	virtual void			SwapBuffers() = 0;
	virtual void			ClearBuffer( const NiRect<float> *rect, unsigned int flags ) = 0;
	virtual unsigned int	GetBackbufferWidth() = 0;
	virtual unsigned int	GetBackbufferHeight() = 0;
	// the frame buffer's bits per pixel (Gamebryo 1.2.2: NiRenderer::
	// GetBackbufferBitsPerPixel, after GetBackbufferHeight as here)
	// FUNCTION: STBC 0x7E3540 ?GetBackbufferBitsPerPixel@NiRender@@UAEIXZ @netimmerse/renderer/NiRender
	virtual unsigned int	GetBackbufferBitsPerPixel() { return 0; }
	virtual NiImage *		GetBuffer( BufferType which ) = 0;
	virtual void			ImageBlt( NiImage *image, const NiRect<unsigned int> *rect, unsigned int x, unsigned int y, bool keyed ) = 0;
	virtual bool			SetBackgroundColor( const NiColor &color ) = 0;
	// FUNCTION: STBC 0x7E3550 ?SetStencilClear@NiRender@@UAEXI@Z @netimmerse/renderer/NiRender
	virtual void			SetStencilClear( unsigned int clear ) {}
	// FUNCTION: STBC 0x7E3560 ?GetMaxFogValue@NiRender@@UAEMXZ @netimmerse/renderer/NiRender
	virtual float			GetMaxFogValue() { return 1.0f; }
	// FUNCTION: STBC 0x7E3570 ?SetMaxFogValue@NiRender@@UAEXM@Z @netimmerse/renderer/NiRender
	virtual void			SetMaxFogValue( float fogValue ) {}
	virtual bool			PrecacheTexture( NiImage *image, bool forceLoad, bool locked ) = 0;
	virtual bool			PurgeAllTextures( bool purgeLocked ) = 0;
	virtual bool			PurgeTexture( NiImage *image ) = 0;	// purges an image from the texture manager
	// the argument names of the texture slots are the lineage's (Gamebryo
	// 1.2.2: NiRenderer::PrecacheTexture, PurgeAllTextures, GetTextureMemoryStats,
	// GetTextureStats, SetMipmapSkipLevel, SetStencilClear, SetMaxFogValue)
	virtual bool			GetTextureMemoryStats( unsigned int &total, unsigned int &available );
	virtual bool			GetTextureStats( unsigned int &loadedTextures, unsigned int &usedTextures, unsigned int &stateChanges, unsigned int &newTextures, unsigned int &evictedTextures );
	virtual unsigned int	GetTextureManagerStatus();
	virtual bool			SetMipmapSkipLevel( unsigned int skip ) = 0;
	virtual unsigned int	GetMipmapSkipLevel() = 0;
	// FUNCTION: STBC 0x7E3580 ?SetMaxTextureSize@NiRender@@UAEXI@Z @netimmerse/renderer/NiRender
	virtual void			SetMaxTextureSize( unsigned int size ) {}
	// the texture size limits SetMaxTextureSize set, else the device's (name
	// invented: the slot after SetMaxTextureSize, its counterpart)
	// FUNCTION: STBC 0x7E3590 ?GetMaxTextureSize@NiRender@@UAEXPAI0@Z @netimmerse/renderer/NiRender
	virtual void			GetMaxTextureSize( unsigned int *width, unsigned int *height ) {}
	virtual void			BeginPaint( NiCamera *camera );
	virtual void			EndPaint();
	// the effect is being deleted
	// FUNCTION: STBC 0x7E35A0 ?PurgeEffect@NiRender@@UAEXPBVNiDynamicEffect@@@Z @netimmerse/renderer/NiRender
	virtual void			PurgeEffect( const NiDynamicEffect *effect ) {}
	// the camera: location, direction, up and right vectors, frustum and
	// view port
	virtual void			SetCameraData( const NiPoint3 &location, const NiPoint3 &direction, const NiPoint3 &up,
										   const NiPoint3 &right, const NiFrustum &frustum, const NiRect<float> &port ) = 0;
	// the world transform of the object drawn next
	virtual void			SetModelTransform( const NiPoint3 &translate, const NiMatrix3 &rotate, float scale ) = 0;
	virtual void			PushScreenPolyTransform( bool orthographic );									// releases unknown10
	virtual void			PopScreenPolyTransform() = 0;
	// the draw functions take the geometry data and its world bound
	virtual void			RenderShape( NiTriShapeData *data, const NiBound &bound ) = 0;
	virtual void			RenderTriangles( NiTrianglesData *data, const NiBound &bound ) = 0;
	virtual void			RenderTristrip( NiTriStripData *data, const NiBound &bound ) = 0;
	virtual void			RenderTristrips( NiTriStripsData *data, const NiBound &bound ) = 0;
	virtual void			RenderPoints( NiParticlesData *data, const NiBound &bound ) = 0;	// draws particles
	virtual void			RenderLines( NiLinesData *data, const NiBound &bound ) = 0;
	virtual void			RenderScreenPolyAlreadyPushedTransform( unsigned int vertexCount, const NiPoint3 *vertices, const NiPoint2 *textures, const NiColorA *colors ) = 0;
	// the camera's active culling planes (NiCamera's call)
	virtual void			UseClipPlanes( NiPlane **planes, unsigned int count, unsigned int sideCount, unsigned int planeMask ) = 0;
	// FUNCTION: STBC 0x7E35B0 ?PreloadTexture@NiRender@@UAE_NPAVNiImage@@@Z @netimmerse/renderer/NiRender
	virtual bool			PreloadTexture( NiImage *image ) { return true; }
	// the data is being deleted
	// FUNCTION: STBC 0x7E35C0 ?PurgeGeometryData@NiRender@@UAEXPBVNiGeometryData@@@Z @netimmerse/renderer/NiRender
	virtual void			PurgeGeometryData( const NiGeometryData *data ) {}

							NiRender();

	// tell every renderer that an effect or geometry data is being deleted,
	// so that it drops what it caches for it (names after the Gamebryo
	// lineage)
	static void				RemoveEffect( NiDynamicEffect *effect );
	static void				RemoveGeometryData( NiGeometryData *data );

	// the window point as fractions of the back buffer, y from the bottom;
	// false when the buffer has no size (Gamebryo 1.2.2:
	// NiRenderer::MapWindowPointToBufferPoint)
	bool					MapWindowPointToBufferPoint( unsigned int x, unsigned int y, float &bufferX, float &bufferY );

	static const NiRTTI		rtti;

	static NiTList<NiRender *>	allRenderers;	// every live renderer, added to by the constructor
	// the last creation error, which the game reads when a renderer can't be
	// made; NiD3DRender fills it (DamageTool.exe's ms_pErrorString, a member of
	// this class there too, protected)
	static char				errorString[256];

	// the accumulator that sorts what a camera draws; NiCamera::Click
	// (0x7E7FA0) brackets the scene with its slots 12 and 13 (names after
	// the Gamebryo lineage)
	NiAccumulator *			GetSorter() const { return sorter; }
	// hands a geometry object to the sorter; false when there is none or it
	// does not take the object, and the caller draws it at once (name
	// invented after the accumulator slot it forwards to)
	bool					SortObject( NiAVObject *geometry );
	void					SetSorter( NiAccumulator *sorter_ ) { sorter = sorter_; }

	// the properties the next object is drawn with (Gamebryo lineage name)
	void					SetPropertyState( NiPropertyState *state ) { propertyState = state; }
	NiPropertyState *		GetPropertyState() const { return propertyState; }
	// the lights the next object is drawn with (Gamebryo lineage name)
	void					SetEffectState( NiDynamicEffectState *state ) { effectState = state; }
	NiDynamicEffectState *	GetEffectState() const { return effectState; }

	// a screen polygon drawn on its own, between slots 43 and 44 (name
	// invented); NiCamera draws its polygons through slot 51 between its
	// own calls
	void					DrawScreenPolygon( unsigned int vertices, NiPoint3 *vertex, NiPoint2 *texture, NiColorA *color ) {
								PushScreenPolyTransform( false );
								RenderScreenPolyAlreadyPushedTransform( vertices, vertex, texture, color );
								PopScreenPolyTransform();
							}

	// draws a cluster-sorted object with its own properties and effects
	// (0x7E2FD0; DamageTool.exe's name); NiCamera's 0x7E8B90 calls it
	void					DrawDrawable( NiCamera *camera, NiDrawableItem *object );

protected:
	NiPointer<NiAccumulator>	sorter;
	NiPointer<NiPropertyState>	propertyState;	// the properties of the object being drawn
	NiPointer<NiDynamicEffectState>	effectState;	// its lights; released by slot 43
};

NiRegisterStream( NiRender );

/*
================
NiRender::ValidateRenderState
================
*/
// FUNCTION: STBC 0x7E35E0 ?ValidateRenderState@NiRender@@UAEIABVNiPropertyState@@PBVNiDynamicEffectState@@@Z @netimmerse/renderer/NiRender
inline unsigned int NiRender::ValidateRenderState( const NiPropertyState &state, const NiDynamicEffectState *effects ) {
	return 0x800000;
}

/*
================
NiRender::GetTextureMemoryStats
================
*/
// FUNCTION: STBC 0x7E35F0 ?GetTextureMemoryStats@NiRender@@UAE_NAAI0@Z @netimmerse/renderer/NiRender
inline bool NiRender::GetTextureMemoryStats( unsigned int &total, unsigned int &available ) {
	return false;
}

/*
================
NiRender::GetTextureStats
================
*/
// FUNCTION: STBC 0x7E3600 ?GetTextureStats@NiRender@@UAE_NAAI0000@Z @netimmerse/renderer/NiRender
inline bool NiRender::GetTextureStats( unsigned int &loadedTextures, unsigned int &usedTextures, unsigned int &stateChanges, unsigned int &newTextures, unsigned int &evictedTextures ) {
	return false;
}

/*
================
NiRender::GetTextureManagerStatus
================
*/
// FUNCTION: STBC 0x7E3610 ?GetTextureManagerStatus@NiRender@@UAEIXZ @netimmerse/renderer/NiRender
inline unsigned int NiRender::GetTextureManagerStatus() {
	return 0;
}

#endif /* !__NIRENDER_H__ */
