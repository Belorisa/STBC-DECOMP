/*
===============================================================================

	NiTriShapeSkinController.h

	Skins the vertices of an NiTriShape. Update only computes the bound of
	the bones' vertices and marks the deformation pending; slot 15 deforms
	the vertices when one is.

	Evidence: the NiRTTI (0x9A25F0, built at 0x80C920) is named
	"NiTriShapeSkinController" with NiSkinController's as its base; the
	vtable at 0x89A460 has NiSkinController's 24 slots and adds none (the
	load record's vtable, 0x89A4C0, follows it). AllocateClone (0x80CB10) and
	the creation function the stream registers (0x80CCD0) allocate 0x4C
	bytes, one member past NiSkinController's 0x48, and a 0x14-byte record.
	Update (0x80CBC0) sets the byte at 0x48, slot 15 (0x80CC60) tests it,
	slot 17 (0x80CF70) clears it; slot 19 (0x80CF90) tests the target
	against NiTriShape's NiRTTI (0x9A1BB8).

===============================================================================
*/

#ifndef __NITRISHAPESKINCONTROLLER_H__
#define __NITRISHAPESKINCONTROLLER_H__

#include "NiSkinController.h"
#include "NiTriShape.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x80CB90 ??_GNiTriShapeSkinController@@UAEPAXI@Z @netimmerse/NiTriShapeSkinController
// FUNCTION: STBC 0x80CBB0 ??1NiTriShapeSkinController@@UAE@XZ @netimmerse/NiTriShapeSkinController
class NiTriShapeSkinController : public NiSkinController {
public:
	/*
	================
	NiTriShapeSkinController::LinkRecord

	The record CreateFromStream hands the stream: NiSkinController's, under a
	vtable of its own (0x89A4C0). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x80CD80 ??_GLinkRecord@NiTriShapeSkinController@@UAEPAXI@Z @netimmerse/NiTriShapeSkinController
	// FUNCTION: STBC 0x80CDA0 ??1LinkRecord@NiTriShapeSkinController@@UAE@XZ @netimmerse/NiTriShapeSkinController
	class LinkRecord : public NiSkinController::LinkRecord {
	};

	// FUNCTION: STBC 0x80CF50 ?GetRTTI@NiTriShapeSkinController@@UBEPBVNiRTTI@@XZ @netimmerse/NiTriShapeSkinController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual void			Update( float time );
	virtual void			OnPreDisplay();
	virtual void			DisplayComplete();
protected:
	virtual bool			TargetIsRequiredType() const;

	virtual unsigned short	GetMaxVertexCount() const;
	// a new default object, which NiSkinController::CreateClone fills
	virtual NiSkinController *	AllocateClone();
public:

	// the first NiTriShapeSkinController of the target's list (name
	// invented; nothing calls it)
	static NiTriShapeSkinController *	GetController( NiObjectNET *target );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	// set by Update, cleared once slot 15 has deformed the vertices (name
	// invented); the constructor leaves it unset
	bool					deformPending;
};

NiRegisterStream( NiTriShapeSkinController );

/*
================
NiTriShapeSkinController::DisplayComplete
================
*/
// FUNCTION: STBC 0x80CF70 ?DisplayComplete@NiTriShapeSkinController@@UAEXXZ @netimmerse/NiTriShapeSkinController
inline void NiTriShapeSkinController::DisplayComplete() {
	NiTimeController::DisplayComplete();
	deformPending = false;
}

/*
================
NiTriShapeSkinController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x80CF90 ?TargetIsRequiredType@NiTriShapeSkinController@@MBE_NXZ @netimmerse/NiTriShapeSkinController
inline bool NiTriShapeSkinController::TargetIsRequiredType() const {
	return NiIsKindOf( NiTriShape, target );
}

#endif /* !__NITRISHAPESKINCONTROLLER_H__ */
