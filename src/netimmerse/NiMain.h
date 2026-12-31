/*
===============================================================================

	NiMain.h

	The NetImmerse core library's umbrella header: the scene graph, property,
	geometry, light and particle classes, in alphabetical order (NiTriShape.h
	stands where the original's NiAlphaSorter.h included it).

	Evidence: units that include it carry the 73 class registrations of these
	headers (NiStreamMacros.h) in the order this list gives, each header's own
	includes first (SetClass's run from 0x40CA80, ScriptObject's
	at 0x40A600). Gamebryo 1.1.2 keeps the header under this name with the
	list, in alphabetical order throughout.

===============================================================================
*/

#ifndef __NIMAIN_H__
#define __NIMAIN_H__

#include "NiAccumulator.h"
#include "NiAlphaAccumulator.h"
#include "NiAlphaProperty.h"
// the original's NiAlphaSorter.h stood here (the file name after its class; the
// strings of retail and the SDK's tools don't have its two classes, NiAlphaSorter
// and NiAlphaProxy, which the NetImmerse 3.1 in Dark Age of Camelot's game.dll
// names): DamageTool.exe's initialiser numbers count two static members between
// NiTriShape's registration and NiLight's, and it brought NiTriShape.h, which all
// 341 retail runs have ahead of NiLight
#include "NiTriShape.h"
#include "NiAmbientLight.h"
#include "NiAutoParticles.h"
#include "NiAVObject.h"
#include "NiBillboardNode.h"
#include "NiBone.h"
#include "NiBSPNode.h"
#include "NiCamera.h"
// registers nothing; DamageTool.exe's initialiser numbers count its class's NiRTTI
// between NiBSPNode's registration and NiCollisionSwitch's
#include "NiCloneExtraData.h"
#include "NiClusterAccumulator.h"
#include "NiCollisionSwitch.h"
#include "NiCorrectionProperty.h"
#include "NiDirectionalLight.h"
#include "NiDitherProperty.h"
#include "NiDynamicEffect.h"
#include "NiEnvMappedTriShape.h"
#include "NiExtraData.h"
#include "NiFltAnimationNode.h"
#include "NiFogProperty.h"
#include "NiGeometry.h"
#include "NiLight.h"
#include "NiLines.h"
#include "NiLODNode.h"
#include "NiMaterialProperty.h"
#include "NiMultiTextureProperty.h"
#include "NiNode.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiParticles.h"
#include "NiPointLight.h"
#include "NiProperty.h"
#include "NiScreenPolygon.h"
#include "NiShadeProperty.h"
#include "NiSkinController.h"
#include "NiSortAdjustNode.h"
#include "NiSpecularProperty.h"
#include "NiSpotLight.h"
#include "NiStencilProperty.h"
#include "NiStringExtraData.h"
#include "NiSwitchNode.h"
#include "NiTextureEffect.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiTransparentProperty.h"
#include "NiTriangles.h"
// registers nothing; DamageTool.exe's initialiser numbers count its epsilon between
// NiTriangles's registration and NiTriShapeDynamicData's
#include "NiTriIntersect.h"
#include "NiTriShapeDynamicData.h"
#include "NiTriShapeSkinController.h"
#include "NiTriStrip.h"
#include "NiTriStrips.h"
#include "NiVertexColorProperty.h"
#include "NiVertWeightsExtraData.h"
#include "NiWireframeProperty.h"
#include "NiZBufferProperty.h"

#endif /* !__NIMAIN_H__ */
