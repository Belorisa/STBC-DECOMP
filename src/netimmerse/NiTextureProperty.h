/*
===============================================================================

	NiTextureProperty.h

	The texture image of a surface. How it is applied is the business of
	NiTextureModeProperty.

	Evidence: the vtable at 0x89A288 (NiProperty's 14 slots, none added;
	Type, 0x80A8D0, returns 6); CreateClone (0x80A270) allocates 0x1C
	bytes, clears the flags and the smart pointer at 0x18, assigns it null
	again in the constructor's body and then takes the source's image; the
	viewer strings name "m_spImage"; the destructor (0x80A1D0) releases
	the image; LoadBinary (0x80A480) skips two
	values that files older than "3.04" store after the image's link ID.
	The NiRTTI is 0x9A24D8, named "NiTextureProperty".

===============================================================================
*/

#ifndef __NITEXTUREPROPERTY_H__
#define __NITEXTUREPROPERTY_H__

#include "renderer/NiImage.h"
#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0080a8a0 ??_GNiTextureProperty@@UAEPAXI@Z @netimmerse/NiTextureProperty
class NiTextureProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x80A890 ?GetRTTI@NiTextureProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiTextureProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTextureProperty );
public:

	/*
	================
	NiTextureProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs and the
	image's, under a vtable of its own (0x89A2C0). The class name is
	DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x0080a450 ??_GLinkRecord@NiTextureProperty@@UAEPAXI@Z @netimmerse/NiTextureProperty
	// FUNCTION: STBC 0x80A470 ??1LinkRecord@NiTextureProperty@@UAE@XZ @netimmerse/NiTextureProperty
	class LinkRecord : public NiObjectNET::LinkRecord {
	public:
		NiImage *				imageLinkID;	// not cleared: LoadBinary always reads it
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

							NiTextureProperty();
	// the image of the file, mipmapped in the default format
							NiTextureProperty( const char *fileName );
							NiTextureProperty( NiPointer<NiRawImageData> rawImage );
	virtual					~NiTextureProperty();

	NiImage *				GetImage() const;
	void					SetImage( NiImage *image_ );	// NiFlipController::Update (0x793DC0)

	// the texture property of objects without one
	static NiPointer<NiTextureProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiTextureProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	NiPointer<NiImage>		image;
};

NiRegisterStream( NiTextureProperty );

/*
================
NiTextureProperty::GetType
================
*/
inline int NiTextureProperty::GetType() {
	return TEXTURE;
}

/*
================
NiTextureProperty::GetImage
================
*/
// FUNCTION: STBC 0x45E1C0 ?GetImage@NiTextureProperty@@QBEPAVNiImage@@XZ @game/ModelHelpers
inline NiImage *NiTextureProperty::GetImage() const {
	return image;
}

/*
================
NiTextureProperty::SetImage
================
*/
inline void NiTextureProperty::SetImage( NiImage *image_ ) {
	image = image_;
}

/*
================
NiTextureProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820C80 ?GetDefault@NiTextureProperty@@SA?AV?$NiPointer@VNiTextureProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiTextureProperty> NiTextureProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiTextureProperty::Type
================
*/
// FUNCTION: STBC 0x80A8D0 ?Type@NiTextureProperty@@UAEHXZ @netimmerse/NiTextureProperty
inline int NiTextureProperty::Type() {
	return TEXTURE;
}

#endif /* !__NITEXTUREPROPERTY_H__ */
