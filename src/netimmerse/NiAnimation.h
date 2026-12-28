/*
===============================================================================

	NiAnimation.h

	The NetImmerse animation library's umbrella header: the keys, key data
	and controllers, in nearly alphabetical order.

	Evidence: FlareController's unit (statics 0x4F1040-0x4F3D90, .bss
	0x986728-0x986910) registers these 46 classes beside NiMain.h's run and
	the sound headers', and no other include list gives them together.
	Gamebryo 1.1.2 keeps the header under this name with the list in
	alphabetical order (sdk/NIANIMATION.H); the headers that version adds
	and retail lacks are left out.

===============================================================================
*/

#ifndef __NIANIMATION_H__
#define __NIANIMATION_H__

// not quite the alphabet: the order all 15 retail runs of this header have
#include "NiFloatKey.h"
#include "NiFloatData.h"
#include "NiFloatController.h"
#include "NiAlphaController.h"
#include "NiRotKey.h"
#include "NiPosKey.h"
#include "NiKeyframeData.h"
#include "NiKeyframeController.h"
#include "NiLinPosKey.h"
#include "NiLinRotKey.h"
#include "NiEulerRotKey.h"
#include "NiTextKeyExtraData.h"
#include "NiAnimBlender.h"
#include "NiTCBFloatKey.h"
#include "NiKeyType4FloatKey.h"
#include "NiMorphKey.h"
#include "NiBezFloatKey.h"
#include "NiBezPosKey.h"
#include "NiBezRotKey.h"
#include "NiColorKey.h"
#include "NiColorData.h"
#include "NiKeyType6FloatKey.h"
#include "NiFlipController.h"
#include "NiGravity.h"
#include "NiParticleBomb.h"
#include "NiSphericalCollider.h"
#include "NiPlanarCollider.h"
#include "NiKeyframeManager.h"
#include "NiPosData.h"
#include "NiLightColorController.h"
#include "NiLinColorKey.h"
#include "NiLinFloatKey.h"
#include "NiLookAtController.h"
#include "NiMorphController.h"
#include "NiMorphData.h"
#include "NiMorpherController.h"
#include "NiMtlColorController.h"
#include "NiPathController.h"
#include "NiPSysController.h"
#include "NiRollController.h"
#include "NiSequenceStreamHelper.h"
#include "NiTCBPosKey.h"
#include "NiTCBRotKey.h"
#include "NiVisData.h"
#include "NiVisController.h"

#endif /* !__NIANIMATION_H__ */
