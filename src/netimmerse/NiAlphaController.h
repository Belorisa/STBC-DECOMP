/*
===============================================================================

	NiAlphaController.h

	Animates the alpha of its target, an NiMaterialProperty.

	Evidence: the vtable at 0x88D018 (NiTimeController's 20 slots, none
	added); CreateClone (0x795A50) allocates 0x38 bytes, NiFloatController's
	size; Update (0x7959D0) stores the interpolated value at the material's
	alpha (0x50); slot 19 (0x4DB1A0, an inline copy in the game code) tests
	the target against NiMaterialProperty's NiRTTI. The NiRTTI is 0x9A0138,
	named "NiAlphaController".

===============================================================================
*/

#ifndef __NIALPHACONTROLLER_H__
#define __NIALPHACONTROLLER_H__

#include "NiMaterialProperty.h"
#include "NiFloatController.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x004db170 ??_GNiAlphaController@@UAEPAXI@Z @game/BlinkingLightUnit
// FUNCTION: STBC 0x4DB190 ??1NiAlphaController@@UAE@XZ @game/BlinkingLightUnit
class NiAlphaController : public NiFloatController {
public:
	// FUNCTION: STBC 0x4DB160 ?GetRTTI@NiAlphaController@@UBEPBVNiRTTI@@XZ @game/BlinkingLightUnit
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiAlphaController );
public:

	/*
	================
	NiAlphaController::LinkRecord

	The record CreateFromStream hands the stream, under a vtable of its own
	(0x898284). The class name follows DamageTool.exe's records (no build shows this one).
	================
	*/
	// FUNCTION: STBC 0x00795b80 ??_GLinkRecord@NiAlphaController@@UAEPAXI@Z @netimmerse/NiAlphaController
	// FUNCTION: STBC 0x795BA0 ??1LinkRecord@NiAlphaController@@UAE@XZ @netimmerse/NiAlphaController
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
							// passes the default, AnimOnly.exe 0x47A9E7)
							NiAlphaController( NiFloatData *data_ = 0 ) : NiFloatController( data_ ) {}

	// the first NiAlphaController of the target's list (name invented)
	static NiAlphaController *	GetController( NiObjectNET *target );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;
};

NiRegisterStream( NiAlphaController );

/*
================
NiAlphaController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x4DB1A0 ?TargetIsRequiredType@NiAlphaController@@UBE_NXZ @game/BlinkingLightUnit
inline bool NiAlphaController::TargetIsRequiredType() const {
	return NiIsKindOf( NiMaterialProperty, target );
}

#endif /* !__NIALPHACONTROLLER_H__ */
