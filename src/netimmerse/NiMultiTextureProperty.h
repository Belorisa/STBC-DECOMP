/*
===============================================================================

	NiMultiTextureProperty.h

	The extra texture maps of a surface, each with its own image, clamp and
	filter modes and texture coordinate set: a dark map, a detail map, a
	gloss map, a glow map, a glow alpha map and any number of decal maps.

	Evidence: the vtable at 0x899F38 (NiProperty's 14 slots, none added;
	Type, 0x803750, returns 13); CreateClone (0x8022A0) allocates 0x34
	bytes, clears the flags, builds an array of map pointers at 0x18
	(vtable 0x899F70, one element growing by one), empties its first six
	elements, clears 0x30, then copies 0x30 and each map (0x18 bytes); the
	destructor is 0x8021F0. RegisterStreamables (0x802D10) and SaveBinary
	(0x802DE0) skip the glow alpha map. The viewer strings (0x802F40) name each map by
	its index ("MultiTexture Dark Map %d" for 0, then Detail, Gloss, Glow,
	Glow Alpha, and "MultiTexture Decal Map %d" from 5 on) and format a
	map's "m_spImage " (0x00), "m_eClamp " (0x04) and "m_eFilter " (0x08)
	with NiTextureModeProperty's mode names, "m_uiTexCoord " (0x0C), "m_sL"
	(0x10) and "m_sK" (0x12). The NiRTTI is 0x9A2268, named
	"NiMultiTextureProperty".

===============================================================================
*/

#ifndef __NIMULTITEXTUREPROPERTY_H__
#define __NIMULTITEXTUREPROPERTY_H__

#include "renderer/NiImage.h"
#include "NiTextureModeProperty.h"
#include "NiTArray.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x803720 ??_GNiMultiTextureProperty@@UAEPAXI@Z @netimmerse/NiMultiTextureProperty
class NiMultiTextureProperty : public NiProperty {
public:
	// one texture map (DamageTool.exe's name: ?IsEqual@Map@NiMultiTextureProperty@@QAE_NPAV12@@Z, 0x45ACA0)
	class Map {
	public:
		NiPointer<NiImage>		image;
		NiTextureModeProperty::ClampMode	clamp;
		NiTextureModeProperty::FilterMode	filter;
		unsigned int			texCoord;		// the texture coordinate set
		short					l;				// as NiTextureModeProperty's
		short					k;
		// whether l and k were set by hand (SetL, SetK), streamed after them from
		// "3.04" on; nothing else reads them (Gamebryo 1.2.2: NiTexturingProperty::
		// Map::LoadBinary reads them from older files into a discarded NiBool
		// abManual[2])
		unsigned char			manualL;
		unsigned char			manualK;

		// an empty map for LoadBinary to fill
								Map();

		// an image's map; its out-of-line copy (0x453D80) comes from a game
		// unit (Gamebryo lineage order: image, texture set, clamp, filter)
								Map( NiPointer<NiImage> image_, unsigned int texCoord_, NiTextureModeProperty::ClampMode clamp_, NiTextureModeProperty::FilterMode filter_ );

		// a copy of a map, sharing its image (CopyMembers expands it)
								Map( const Map &map );

		// the members, as the SDK's debug NetImmerse 3.1 has them
		// (AnimOnly.exe 0x4472C0-0x4473B0; names after Gamebryo's
		// NiTexturingProperty::Map, SetImage DamageTool.exe's). SetImage's
		// by-value smart pointer gives it an unwind frame, so every caller
		// calls it out of line; retail keeps ModelHelpers' copy, the first
		// unit that calls it
		NiImage *				GetImage() const;
		void					SetImage( NiPointer<NiImage> image_ );
		NiTextureModeProperty::ClampMode	GetClampMode() const;
		NiTextureModeProperty::FilterMode	GetFilterMode() const;
		// the setters of l and k as the SDK's STBCExporter.dlu expands them
		// (0x1002CDC5, 0x1002D9F5): each marks its value as set by hand
		void					SetL( short l_ );
		short					GetL() const;
		void					SetK( short k_ );
		short					GetK() const;
		unsigned int			GetTextureIndex() const;

		// the image as its link ID, then the members (DamageTool.exe's names); the
		// load records the link ID under the map's index for LinkObject
		void					LoadBinary( NiStream &stream, unsigned int index );
		void					SaveBinary( NiStream &stream );
		// the images are equal when both or neither are set
		bool					IsEqual( Map *map );
	};

	// the maps' indices; decal maps follow from DECAL_BASE on (the name in
	// NiMultiTextureProperty.inl's assert at line 281, AnimOnly.exe 0x52BAF0).
	// The glow alpha map is not saved.
	enum {
		DARK_INDEX,
		DETAIL_INDEX,
		GLOSS_INDEX,
		GLOW_INDEX,
		GLOW_ALPHA_INDEX,
		DECAL_BASE
	};

	// FUNCTION: STBC 0x803710 ?GetRTTI@NiMultiTextureProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiMultiTextureProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiMultiTextureProperty );
public:

	/*
	================
	NiMultiTextureProperty::LinkRecord

	The link IDs of the maps' images, by map index, read by LoadBinary
	(0x8029D0) and resolved by LinkObject (0x802C60). The class name is
	DamageTool.exe's.

	Evidence: CreateFromStream (0x802630) allocates 0x28 bytes: NiObjectNET's link
	IDs, then an array at 0x10 (vtable 0x89824C, NiFlipController::LinkRecord's
	image array) of the default sizes. Between NiObjectNET's record and this
	one CreateFromStream stores the vtable 0x899F78, the one NiStencilProperty's
	record has, and this unit emits that class's scalar deleting destructor
	(0x8027F0) beside this record's (0x8027A0): it is the base, NiProperty's
	own record, which NiStencilProperty uses unchanged (DamageTool.exe's
	NiMultiTextureProperty::CreateFromStream stores ??_7LinkRecord@NiProperty@@6B@
	the same way).
	================
	*/
	// FUNCTION: STBC 0x8027A0 ??_GLinkRecord@NiMultiTextureProperty@@UAEPAXI@Z @netimmerse/NiMultiTextureProperty
	// FUNCTION: STBC 0x8027D0 ??1LinkRecord@NiMultiTextureProperty@@UAE@XZ @netimmerse/NiMultiTextureProperty
	class LinkRecord : public NiProperty::LinkRecord {
	public:
		NiTArray<NiImage *>		imageLinkIDs;
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual int				Type();
	static int				GetType();

							NiMultiTextureProperty();
							~NiMultiTextureProperty();

	// each map, null where absent, and the decal maps by their own index
	// (NiMultiTextureProperty.inl, AnimOnly.exe 0x52BA00-0x52BB50; names after
	// Gamebryo's NiTexturingProperty, the glow alpha map's after its viewer
	// string). A setter deletes the map it replaces: the game's EnableGlossMaps
	// (0x45C8D0), DisableGlossMaps (0x45CD20), EnableGlowAlphaMaps (0x45C290)
	// and DisableGlowAlphaMaps (0x45C540) and BackdropSphere's mesh builder
	// (0x58DB00) expand them. SetDarkMap, SetGlowMap and SetDecalMap have no
	// caller in retail: STBCExporter.dlu expands them (0x1002AC3D, 0x1002B50A,
	// 0x1002B0CE; its engine has no glow alpha map, the decal maps start at 4)
	Map *					GetDarkMap() const;
	void					SetDarkMap( Map *map );
	Map *					GetDetailMap() const;
	void					SetDetailMap( Map *map );
	Map *					GetGlossMap() const;
	void					SetGlossMap( Map *map );
	Map *					GetGlowMap() const;
	void					SetGlowMap( Map *map );
	Map *					GetGlowAlphaMap() const;
	void					SetGlowAlphaMap( Map *map );
	Map *					GetDecalMap( unsigned int index ) const;
	void					SetDecalMap( unsigned int index, Map *map );
	unsigned int			GetDecalArrayCount() const;	// the slots, empty ones included

	// the multi-texture property of objects without one
	static NiPointer<NiMultiTextureProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiMultiTextureProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	NiTArray<Map *>			maps;			// indexed as above; null where absent
	unsigned int			decals;			// the decal maps set (Gamebryo's m_uiDecals); SetDecalMap keeps it, nothing in retail reads it
};

NiRegisterStream( NiMultiTextureProperty );

// The bodies stand in the order of AnimOnly.exe's copies (the map's at
// 0x447130-0x4473B0, the property's at 0x52BA00-0x52BB50), which is that of
// Gamebryo's NiTexturingProperty.inl.

/*
================
NiMultiTextureProperty::Map::Map
================
*/
inline NiMultiTextureProperty::Map::Map() {
	image = NULL;
	clamp = NiTextureModeProperty::WRAP_S_WRAP_T;
	filter = NiTextureModeProperty::FILTER_NEAREST;
	texCoord = 0;
	l = 0;
	k = -75;
	manualL = 0;
	manualK = 0;
}

/*
================
NiMultiTextureProperty::Map::Map
================
*/
// FUNCTION: STBC 0x453D80 ??0Map@NiMultiTextureProperty@@QAE@V?$NiPointer@VNiImage@@@@IW4ClampMode@NiTextureModeProperty@@W4FilterMode@4@@Z @game/LODModel
inline NiMultiTextureProperty::Map::Map( NiPointer<NiImage> image_, unsigned int texCoord_, NiTextureModeProperty::ClampMode clamp_, NiTextureModeProperty::FilterMode filter_ ) {
	image = image_;
	clamp = clamp_;
	filter = filter_;
	texCoord = texCoord_;
	l = 0;
	k = -75;
	manualL = 0;
	manualK = 0;
}

/*
================
NiMultiTextureProperty::Map::Map
================
*/
inline NiMultiTextureProperty::Map::Map( const Map &map ) {
	image = map.image;
	clamp = map.clamp;
	filter = map.filter;
	texCoord = map.texCoord;
	l = map.l;
	k = map.k;
	manualL = map.manualL;
	manualK = map.manualK;
}

/*
================
NiMultiTextureProperty::Map::GetImage
================
*/
inline NiImage *NiMultiTextureProperty::Map::GetImage() const {
	return image;
}

/*
================
NiMultiTextureProperty::Map::SetImage
================
*/
// FUNCTION: STBC 0x45DFF0 ?SetImage@Map@NiMultiTextureProperty@@QAEXV?$NiPointer@VNiImage@@@@@Z @game/ModelHelpers
inline void NiMultiTextureProperty::Map::SetImage( NiPointer<NiImage> image_ ) {
	image = image_;
}

/*
================
NiMultiTextureProperty::Map::GetClampMode
================
*/
inline NiTextureModeProperty::ClampMode NiMultiTextureProperty::Map::GetClampMode() const {
	return clamp;
}

/*
================
NiMultiTextureProperty::Map::GetFilterMode
================
*/
inline NiTextureModeProperty::FilterMode NiMultiTextureProperty::Map::GetFilterMode() const {
	return filter;
}

/*
================
NiMultiTextureProperty::Map::SetL
================
*/
inline void NiMultiTextureProperty::Map::SetL( short l_ ) {
	l = l_;
	manualL = 1;
}

/*
================
NiMultiTextureProperty::Map::GetL
================
*/
inline short NiMultiTextureProperty::Map::GetL() const {
	return l;
}

/*
================
NiMultiTextureProperty::Map::SetK
================
*/
inline void NiMultiTextureProperty::Map::SetK( short k_ ) {
	k = k_;
	manualK = 1;
}

/*
================
NiMultiTextureProperty::Map::GetK
================
*/
inline short NiMultiTextureProperty::Map::GetK() const {
	return k;
}

/*
================
NiMultiTextureProperty::Map::GetTextureIndex
================
*/
inline unsigned int NiMultiTextureProperty::Map::GetTextureIndex() const {
	return texCoord;
}

/*
================
NiMultiTextureProperty::GetDarkMap
================
*/
inline NiMultiTextureProperty::Map *NiMultiTextureProperty::GetDarkMap() const {
	return maps.GetAt( DARK_INDEX );
}

/*
================
NiMultiTextureProperty::SetDarkMap
================
*/
inline void NiMultiTextureProperty::SetDarkMap( Map *map ) {
	Map *old = maps.GetAt( DARK_INDEX );
	if ( map != old ) {
		delete old;
		maps.SetAt( DARK_INDEX, map );
	}
}

/*
================
NiMultiTextureProperty::GetDetailMap
================
*/
inline NiMultiTextureProperty::Map *NiMultiTextureProperty::GetDetailMap() const {
	return maps.GetAt( DETAIL_INDEX );
}

/*
================
NiMultiTextureProperty::SetDetailMap
================
*/
inline void NiMultiTextureProperty::SetDetailMap( Map *map ) {
	Map *old = maps.GetAt( DETAIL_INDEX );
	if ( map != old ) {
		delete old;
		maps.SetAt( DETAIL_INDEX, map );
	}
}

/*
================
NiMultiTextureProperty::GetGlossMap
================
*/
inline NiMultiTextureProperty::Map *NiMultiTextureProperty::GetGlossMap() const {
	return maps.GetAt( GLOSS_INDEX );
}

/*
================
NiMultiTextureProperty::SetGlossMap
================
*/
inline void NiMultiTextureProperty::SetGlossMap( Map *map ) {
	Map *old = maps.GetAt( GLOSS_INDEX );
	if ( map != old ) {
		delete old;
		maps.SetAt( GLOSS_INDEX, map );
	}
}

/*
================
NiMultiTextureProperty::GetGlowMap
================
*/
inline NiMultiTextureProperty::Map *NiMultiTextureProperty::GetGlowMap() const {
	return maps.GetAt( GLOW_INDEX );
}

/*
================
NiMultiTextureProperty::SetGlowMap
================
*/
inline void NiMultiTextureProperty::SetGlowMap( Map *map ) {
	Map *old = maps.GetAt( GLOW_INDEX );
	if ( map != old ) {
		delete old;
		maps.SetAt( GLOW_INDEX, map );
	}
}

/*
================
NiMultiTextureProperty::GetGlowAlphaMap
================
*/
inline NiMultiTextureProperty::Map *NiMultiTextureProperty::GetGlowAlphaMap() const {
	return maps.GetAt( GLOW_ALPHA_INDEX );
}

/*
================
NiMultiTextureProperty::SetGlowAlphaMap
================
*/
inline void NiMultiTextureProperty::SetGlowAlphaMap( Map *map ) {
	Map *old = maps.GetAt( GLOW_ALPHA_INDEX );
	if ( map != old ) {
		delete old;
		maps.SetAt( GLOW_ALPHA_INDEX, map );
	}
}

/*
================
NiMultiTextureProperty::GetDecalMap
================
*/
inline NiMultiTextureProperty::Map *NiMultiTextureProperty::GetDecalMap( unsigned int index ) const {
	assert( ( index + DECAL_BASE ) < maps.GetSize() );
	return maps.GetAt( index + DECAL_BASE );
}

/*
================
NiMultiTextureProperty::SetDecalMap

Replaces a decal map, or grows the array for a new one, and keeps the count
of the decal maps set.
================
*/
inline void NiMultiTextureProperty::SetDecalMap( unsigned int index, Map *map ) {
	if ( index + DECAL_BASE < maps.GetSize() ) {
		Map *old = maps.GetAt( index + DECAL_BASE );
		if ( map ) {
			if ( !old ) {
				decals++;
			}
		} else if ( old ) {
			decals--;
		}
		maps.SetAt( index + DECAL_BASE, map );
		delete old;
	} else {
		maps.SetAtGrow( index + DECAL_BASE, map );
		if ( map ) {
			decals++;
		}
	}
}

/*
================
NiMultiTextureProperty::GetDecalArrayCount
================
*/
inline unsigned int NiMultiTextureProperty::GetDecalArrayCount() const {
	return maps.GetSize() - DECAL_BASE;
}

/*
================
NiMultiTextureProperty::Type
================
*/
// FUNCTION: STBC 0x803750 ?Type@NiMultiTextureProperty@@UAEHXZ @netimmerse/NiMultiTextureProperty
inline int NiMultiTextureProperty::Type() {
	return MULTI_TEXTURE;
}

/*
================
NiMultiTextureProperty::GetType
================
*/
inline int NiMultiTextureProperty::GetType() {
	return MULTI_TEXTURE;
}

/*
================
NiMultiTextureProperty::GetDefault
================
*/
// FUNCTION: STBC 0x7D0EB0 ?GetDefault@NiMultiTextureProperty@@SA?AV?$NiPointer@VNiMultiTextureProperty@@@@XZ @netimmerse/renderer/D3DTexturePipeline
inline NiPointer<NiMultiTextureProperty> NiMultiTextureProperty::GetDefault() {
	return defaultProperty;
}

#endif /* !__NIMULTITEXTUREPROPERTY_H__ */
