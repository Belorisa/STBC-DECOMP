/*
===============================================================================

	NiFlipController.h

	Flips the image of its target, an NiTextureProperty, through a list of
	images at a fixed rate.

	Evidence: the vtable at 0x8981F8 (NiTimeController's 20 slots, none
	added); the constructor (0x793A70) builds an NiTArray of image smart
	pointers at 0x30 (one element, growing by one) and sets the index at
	0x48 to 0, the start time at 0x4C to FLT_MAX, the duration at 0x50 to 0
	and the seconds per frame at 0x54 to 1/30; Update (0x793DC0) stores the
	current image at the texture property's image; slot 19 (0x794780)
	tests the target against NiTextureProperty's NiRTTI. The NiRTTI is
	0x9A00D0, named "NiFlipController".

	Names: AttachImage, GetImage, SetSecsPerFrame, GetController,
	RegisterLoader and CreateFromStream are DamageTool.exe's (its
	NiFlipController, 0x47E470 and the bodies sibling.py pairs with
	retail's); the static GetController of the other NetImmerse controllers
	takes the same name, as DamageTool's NiSkinController (0x45C590) and
	NiTriShapeSkinController do.

===============================================================================
*/

#ifndef __NIFLIPCONTROLLER_H__
#define __NIFLIPCONTROLLER_H__

#include "NiTextureProperty.h"
#include "NiTimeController.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x00794680 ??_GNiFlipController@@UAEPAXI@Z @netimmerse/NiFlipController
// FUNCTION: STBC 0x7946A0 ??1NiFlipController@@UAE@XZ @netimmerse/NiFlipController
class NiFlipController : public NiTimeController {
public:
	// FUNCTION: STBC 0x794670 ?GetRTTI@NiFlipController@@UBEPBVNiRTTI@@XZ @netimmerse/NiFlipController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiFlipController );
public:

	/*
	================
	NiFlipController::LinkRecord

	The link IDs of the images, read by LoadBinary (0x794030) and resolved by
	LinkObject (0x794170). The class name is DamageTool.exe's.

	Evidence: the creation function (0x793F20) allocates 0x28 bytes: the
	controller record, then an array at 0x10 (vtable 0x89824C) of the default
	sizes. That vtable is the array's own; the element type is taken as the
	pointer type the IDs stand for, as NiNode::LinkRecord's are.
	================
	*/
	// FUNCTION: STBC 0x793FF0 ??_GLinkRecord@NiFlipController@@UAEPAXI@Z @netimmerse/NiFlipController
	// FUNCTION: STBC 0x794010 ??1LinkRecord@NiFlipController@@UAE@XZ @netimmerse/NiFlipController
	class LinkRecord : public NiTimeController::LinkRecord {
	public:
		NiTArray<NiImage *>		imageLinkIDs;
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual void			Update( float time );
protected:
	virtual bool			TargetIsRequiredType() const;
public:

							NiFlipController();

	// puts an image at an index, growing the list
	void					AttachImage( NiImage *image, unsigned int index );
	// takes the image at index out of the list
	NiPointer<NiImage>		DetachImage( unsigned int index );

	NiImage *				GetImageAt( unsigned int index );
	unsigned int			GetImageCount() const { return images.GetSize(); }

	// the image at the current index (not inlined, for the smart pointer
	// temporary's unwind state)
	NiImage *				GetImage() const;

protected:
	// the duration and the high key time follow the image count and rate
	// (GetSecondsPerFrame's name is invented: DamageTool.exe inlines it)
	void					UpdateDuration();
public:
	void					SetStartTime( float startTime_ );
	float					GetStartTime() const { return startTime; }
	void					SetSecsPerFrame( float secondsPerFrame_ );
	float					GetSecondsPerFrame() const { return secondsPerFrame; }

	// the first NiFlipController of the target's list
	static NiFlipController *	GetController( NiObjectNET *target );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	NiTArray<NiPointer<NiImage> >	images;
	unsigned int			currentIndex;
	float					startTime;		// FLT_MAX after construction
	float					duration;		// the image count times secondsPerFrame
	float					secondsPerFrame;	// 1/30 after construction
};

NiRegisterStream( NiFlipController );

/*
================
NiFlipController::GetImage
================
*/
// FUNCTION: STBC 0x794740 ?GetImage@NiFlipController@@QBEPAVNiImage@@XZ @netimmerse/NiFlipController
inline NiImage *NiFlipController::GetImage() const {
	return images.GetAt( currentIndex );
}

/*
================
NiFlipController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x794780 ?TargetIsRequiredType@NiFlipController@@MBE_NXZ @netimmerse/NiFlipController
inline bool NiFlipController::TargetIsRequiredType() const {
	return NiIsKindOf( NiTextureProperty, target );
}

#endif /* !__NIFLIPCONTROLLER_H__ */
