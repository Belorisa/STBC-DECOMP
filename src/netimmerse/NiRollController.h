/*
===============================================================================

	NiRollController.h

	Rolls its target, an NiAVObject, about its z axis by the keys' angle.

	Evidence: the vtable at 0x8987F4 (NiTimeController's 20 slots, none
	added); CreateClone (0x7B3F90) allocates 0x38 bytes, NiFloatController's
	size; Update (0x7B3EB0) multiplies the target's local rotation by a z
	rotation of the negated value; slot 19 (0x7B4470) tests the target
	against NiAVObject's NiRTTI. The NiRTTI is 0x9A07D8, named
	"NiRollController".

===============================================================================
*/

#ifndef __NIROLLCONTROLLER_H__
#define __NIROLLCONTROLLER_H__

#include "NiFloatController.h"
#include "NiAVObject.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x007b4420 ??_GNiRollController@@UAEPAXI@Z @netimmerse/NiRollController
// FUNCTION: STBC 0x7B4440 ??1NiRollController@@UAE@XZ @netimmerse/NiRollController
class NiRollController : public NiFloatController {
public:
	// FUNCTION: STBC 0x7B4410 ?GetRTTI@NiRollController@@UBEPBVNiRTTI@@XZ @netimmerse/NiRollController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiRollController );
public:

	/*
	================
	NiRollController::LinkRecord

	The record CreateFromStream hands the stream, under a vtable of its own
	(0x898844). The class name follows DamageTool.exe's records (no build shows this one).
	================
	*/
	// FUNCTION: STBC 0x007b40c0 ??_GLinkRecord@NiRollController@@UAEPAXI@Z @netimmerse/NiRollController
	// FUNCTION: STBC 0x7B40E0 ??1LinkRecord@NiRollController@@UAE@XZ @netimmerse/NiRollController
	class LinkRecord : public NiFloatController::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual void			Update( float time );
	virtual bool			TargetIsRequiredType() const;

							// the data defaults to none (Gamebryo lineage; CreateClone
							// passes the default, AnimOnly.exe 0x4A5498)
							NiRollController( NiFloatData *data_ = 0 ) : NiFloatController( data_ ) {}

	// the first NiRollController of the target's list (name invented)
	static NiRollController *	GetController( NiObjectNET *target );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;
};

NiRegisterStream( NiRollController );

/*
================
NiRollController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x7B4470 ?TargetIsRequiredType@NiRollController@@UBE_NXZ @netimmerse/NiRollController
inline bool NiRollController::TargetIsRequiredType() const {
	return NiIsKindOf( NiAVObject, target );
}

#endif /* !__NIROLLCONTROLLER_H__ */
