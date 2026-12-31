/*
===============================================================================

	NiPointer.h

	The reference-counting smart pointer that holds NetImmerse objects.

	Evidence: every pointer member that the destructors release follows the
	same inlined pattern: when the pointer changes, decrement the old
	object's count and call its scalar deleting destructor (vtable slot 10)
	at zero, then increment the new object's count.

===============================================================================
*/

#ifndef __NIPOINTER_H__
#define __NIPOINTER_H__

// The vector deleting destructors of the smart pointer arrays that NiTArray
// deletes (the node children's and the camera's screen polygons').
// FUNCTION: STBC 0x7A5470 ??_E?$NiPointer@VNiKeyframeController@@@@QAEPAXI@Z @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x401E30 ??_E?$NiPointer@VNiAVObject@@@@QAEPAXI@Z @game/ChangeRenderedSetAction
// FUNCTION: STBC 0x401EC0 ??_E?$NiPointer@VNiScreenPolygon@@@@QAEPAXI@Z @game/ChangeRenderedSetAction
// 0x7AF040 passes 0x416F80, the NiNode pointer's destructor, to the vector
// destructor iterator.
// FUNCTION: STBC 0x7AF040 ??_E?$NiPointer@VNiNode@@@@QAEPAXI@Z @netimmerse/NiPSysController
// FUNCTION: STBC 0x4547D0 ??_E?$NiPointer@VOBBForest@@@@QAEPAXI@Z @game/LODModel
// FUNCTION: STBC 0x407D60 ??_E?$NiPointer@VMetaVolume@@@@QAEPAXI@Z @game/Game
// FUNCTION: STBC 0x407CD0 ??_E?$NiPointer@VNiImage@@@@QAEPAXI@Z @game/Game
// FUNCTION: STBC 0x401FB0 ??_E?$NiPointer@VNiTextureProperty@@@@QAEPAXI@Z @game/ChangeRenderedSetAction
template <class T> class NiPointer {
public:
					NiPointer( T *object_ = 0 );
					NiPointer( const NiPointer &ptr );
					~NiPointer();

					operator T *() const;
	T &				operator*() const { return *object; }
	T *				operator->() const { return object; }

	bool			operator==( T *object_ ) const { return object == object_; }
	bool			operator!=( T *object_ ) const { return object != object_; }
	bool			operator==( const NiPointer &ptr ) const { return object == ptr.object; }
	bool			operator!=( const NiPointer &ptr ) const { return object != ptr.object; }

	NiPointer &		operator=( T *object_ );
	NiPointer &		operator=( const NiPointer &ptr );

protected:
	T *				object;
};

/*
================
NiPointer::NiPointer
================
*/
// FUNCTION: STBC 0x7A54E0 ??_F?$NiPointer@VNiKeyframeController@@@@QAEXXZ @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x72AFE0 ??_F?$NiPointer@VNiTextureProperty@@@@QAEXXZ @game/TGIconManager
// FUNCTION: STBC 0x7AF440 ??_F?$NiPointer@VNiNode@@@@QAEXXZ @netimmerse/NiPSysController
// FUNCTION: STBC 0x7BB620 ??_F?$NiPointer@VNiScreenPolygon@@@@QAEXXZ @netimmerse/NiFrameRate
// FUNCTION: STBC 0x7E6500 ??_F?$NiPointer@VNiAVObject@@@@QAEXXZ @netimmerse/NiNode
// FUNCTION: STBC 0x8204D0 ??_F?$NiPointer@VNiProperty@@@@QAEXXZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x7A4D50 ??0?$NiPointer@VNiKeyframeController@@@@QAE@PAVNiKeyframeController@@@Z @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x7CCA30 ??_F?$NiPointer@VNiAlphaProperty@@@@QAEXXZ @netimmerse/renderer/D3DTexturePipeline
// FUNCTION: STBC 0x4E1750 ??_F?$NiPointer@VNiTriShape@@@@QAEXXZ @game/Glow
// FUNCTION: STBC 0x4B23E0 ??_F?$NiPointer@VMetaVolume@@@@QAEXXZ @game/VisibleDamage
// FUNCTION: STBC 0x4546F0 ??_F?$NiPointer@VNiImage@@@@QAEXXZ @game/LODModel
// FUNCTION: STBC 0x454840 ??_F?$NiPointer@VOBBForest@@@@QAEXXZ @game/LODModel
// FUNCTION: STBC 0x46C4C0 ??0?$NiPointer@VNiAVObject@@@@QAE@PAVNiAVObject@@@Z @game/OBBRoot
// FUNCTION: STBC 0x4B21B0 ??0?$NiPointer@VNiBinaryVoxelData@@@@QAE@PAVNiBinaryVoxelData@@@Z @game/VisibleDamage
// FUNCTION: STBC 0x4E1380 ??0?$NiPointer@VNiD3DRender@@@@QAE@PAVNiD3DRender@@@Z @game/Glow
// FUNCTION: STBC 0x46C440 ??0?$NiPointer@VNiTriShape@@@@QAE@PAVNiTriShape@@@Z @game/OBBRoot
// FUNCTION: STBC 0x4E1270 ??0?$NiPointer@VNiAccumulator@@@@QAE@PAVNiAccumulator@@@Z @game/Glow
// FUNCTION: STBC 0x7C59D0 ??_F?$NiPointer@VNiRawImageData@@@@QAEXXZ @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7BC8A0 ??0?$NiPointer@VNiRawImageData@@@@QAE@PAVNiRawImageData@@@Z @netimmerse/NiFrameRate
// FUNCTION: STBC 0x42FD00 ??0?$NiPointer@VNiProperty@@@@QAE@PAVNiProperty@@@Z @game/SpaceCamera
// FUNCTION: STBC 0x453AA0 ??0?$NiPointer@VNiImage@@@@QAE@PAVNiImage@@@Z @game/LODModel
// FUNCTION: STBC 0x4544F0 ??0?$NiPointer@VOBBForest@@@@QAE@PAVOBBForest@@@Z @game/LODModel
// FUNCTION: STBC 0x46C560 ??0?$NiPointer@VNiNode@@@@QAE@PAVNiNode@@@Z @game/OBBRoot
// FUNCTION: STBC 0x596170 ??0?$NiPointer@VMetaVolume@@@@QAE@PAVMetaVolume@@@Z @game/DamageableObject
template <class T> inline NiPointer<T>::NiPointer( T *object_ ) {
	object = object_;
	if ( object )
		object->IncRefCount();
}

/*
================
NiPointer::NiPointer
================
*/
// FUNCTION: STBC 0x4E1100 ??0?$NiPointer@VNiProperty@@@@QAE@ABV0@@Z @game/Glow
// FUNCTION: STBC 0x78EC60 ??0?$NiPointer@VNiSource@@@@QAE@ABV0@@Z @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x458070 ??0?$NiPointer@VNiRawImageData@@@@QAE@ABV0@@Z @game/TGOverlayController
// FUNCTION: STBC 0x4E8FA0 ??0?$NiPointer@VNiNode@@@@QAE@ABV0@@Z @game/PulsingLight
// FUNCTION: STBC 0x453A80 ??0?$NiPointer@VNiImage@@@@QAE@ABV0@@Z @game/LODModel
template <class T> inline NiPointer<T>::NiPointer( const NiPointer &ptr ) {
	object = ptr.object;
	if ( object )
		object->IncRefCount();
}

/*
================
NiPointer::~NiPointer
================
*/
// FUNCTION: STBC 0x7A4D70 ??1?$NiPointer@VNiKeyframeController@@@@QAE@XZ @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x7A5070 ??1?$NiPointer@VNiTextKeyExtraData@@@@QAE@XZ @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x78E8B0 ??1?$NiPointer@VNiListener@@@@QAE@XZ @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x78EAB0 ??1?$NiPointer@VNiProvider_Info@@@@QAE@XZ @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x7B3500 ??1?$NiPointer@VNiColorData@@@@QAE@XZ @netimmerse/NiPSysController
// FUNCTION: STBC 0x70CF30 ??1?$NiPointer@VNiSource@@@@QAE@XZ @game/TGSound
// FUNCTION: STBC 0x416EC0 ??1?$NiPointer@VNiProperty@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x417020 ??1?$NiPointer@VNiWireframeProperty@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x416FE0 ??1?$NiPointer@VNiRender@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x417000 ??1?$NiPointer@VNiFogProperty@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x4177D0 ??1?$NiPointer@VNiDDBufferImage@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x834B40 ??1?$NiPointer@VNiTriShapeData@@@@QAE@XZ @netimmerse/NiBezierPatch
// 0x407D40 and 0x407CD0 are Game's, through DamageableObject.h's LODModel.h.
// FUNCTION: STBC 0x407D40 ??1?$NiPointer@VNiImage@@@@QAE@XZ @game/Game
// 0x7D0E20 is the NiDDImage pointer's: the Direct3D texture pipeline's stages and
// its black and white image (DamageTool.exe's D3DTexturePipeline takes its
// textures as NiDDImage *).
// FUNCTION: STBC 0x7D0E20 ??1?$NiPointer@VNiDDImage@@@@QAE@XZ @netimmerse/renderer/D3DTexturePipeline
// FUNCTION: STBC 0x401EA0 ??1?$NiPointer@VNiAVObject@@@@QAE@XZ @game/ChangeRenderedSetAction
// 0x416F80 is the NiNode pointer's destructor (the unwind funclets
// of NiApplication's scene, PulsingLight's node list and BaseObjectClass::node reach
// it; NiNode's child arrays use 0x401EA0): NiParticleSystemController's particle
// objects are NiNode pointers.
// FUNCTION: STBC 0x416F80 ??1?$NiPointer@VNiNode@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x46C460 ??1?$NiPointer@VNiTriShape@@@@QAE@XZ @game/OBBRoot
// FUNCTION: STBC 0x401F30 ??1?$NiPointer@VNiScreenPolygon@@@@QAE@XZ @game/ChangeRenderedSetAction
// 0x402020 is the NiTextureProperty pointer's: the vector deleting destructor
// before it (0x401FB0) passes it to the iterator, and NiPropertyState::Reset's
// unwind reaches it for NiTextureProperty::GetDefault's pointer. Retail keeps
// the first unit's copies of both: ChangeRenderedSetAction emits them
// through TGIconGroup.h, whose inline constructor builds the array of
// texture properties.
// FUNCTION: STBC 0x402020 ??1?$NiPointer@VNiTextureProperty@@@@QAE@XZ @game/ChangeRenderedSetAction
// FUNCTION: STBC 0x6CCCC0 ??1?$NiPointer@VNiVisData@@@@QAE@XZ @game/TGNodeAnimation
// FUNCTION: STBC 0x407DD0 ??1?$NiPointer@VMetaVolume@@@@QAE@XZ @game/Game
// FUNCTION: STBC 0x58FE20 ??1?$NiPointer@VNiLines@@@@QAE@XZ @game/WaypointPathDisplay
// FUNCTION: STBC 0x66F3C0 ??1?$NiPointer@VTGOverlayController@@@@QAE@XZ @game/CharacterClass
// FUNCTION: STBC 0x4E1210 ??1?$NiPointer@VNiDynamicEffectState@@@@QAE@XZ @game/Glow
// FUNCTION: STBC 0x458090 ??1?$NiPointer@VNiRawImageData@@@@QAE@XZ @game/TGOverlayController
// FUNCTION: STBC 0x4580B0 ??1?$NiPointer@VTGImageOverlay@@@@QAE@XZ @game/TGOverlayController
// FUNCTION: STBC 0x4E12F0 ??1?$NiPointer@VNiPropertyState@@@@QAE@XZ @game/Glow
// FUNCTION: STBC 0x8209C0 ??1?$NiPointer@VNiCorrectionProperty@@@@QAE@XZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x8209E0 ??1?$NiPointer@VNiShadeProperty@@@@QAE@XZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x820A00 ??1?$NiPointer@VNiTransparentProperty@@@@QAE@XZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x820A20 ??1?$NiPointer@VNiDitherProperty@@@@QAE@XZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x820A40 ??1?$NiPointer@VNiSpecularProperty@@@@QAE@XZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x820A60 ??1?$NiPointer@VNiStencilProperty@@@@QAE@XZ @netimmerse/NiPropertyState
// FUNCTION: STBC 0x831F30 ??1?$NiPointer@VNiBezierPatch@@@@QAE@XZ @netimmerse/NiBezierMesh
// FUNCTION: STBC 0x831F60 ??1?$NiPointer@VNiBezierRectangle@@@@QAE@XZ @netimmerse/NiBezierMesh
// FUNCTION: STBC 0x831F80 ??1?$NiPointer@VNiBezierTriangle@@@@QAE@XZ @netimmerse/NiBezierMesh
// FUNCTION: STBC 0x596150 ??1?$NiPointer@VTGAnimNode@@@@QAE@XZ @game/DamageableObject
// 0x596270 is the NiLODNode pointer's: only the two callers of
// LODModel::BuildModel, which builds the model as an NiLODNode, reach it.
// FUNCTION: STBC 0x596270 ??1?$NiPointer@VNiLODNode@@@@QAE@XZ @game/DamageableObject
// FUNCTION: STBC 0x436D40 ??1?$NiPointer@VOBBForest@@@@QAE@XZ @game/ObjectClass
// FUNCTION: STBC 0x439150 ??1?$NiPointer@VNiCamera@@@@QAE@XZ @game/UtopiaApp
// FUNCTION: STBC 0x453A50 ??1?$NiPointer@VNiMaterialProperty@@@@QAE@XZ @game/LODModel
// FUNCTION: STBC 0x664FB0 ??1?$NiPointer@VNiTimeController@@@@QAE@XZ @game/BridgeObjectClass
// FUNCTION: STBC 0x66F200 ??1?$NiPointer@VTGOverlayManager@@@@QAE@XZ @game/CharacterClass
// FUNCTION: STBC 0x4B2190 ??1?$NiPointer@VMetaVolumePool@@@@QAE@XZ @game/VisibleDamage
// FUNCTION: STBC 0x4E13C0 ??1?$NiPointer@VNiAlphaProperty@@@@QAE@XZ @game/Glow
// FUNCTION: STBC 0x453C10 ??1?$NiPointer@VNiVertexColorProperty@@@@QAE@XZ @game/LODModel
// FUNCTION: STBC 0x4E1290 ??1?$NiPointer@VNiAccumulator@@@@QAE@XZ @game/Glow
// FUNCTION: STBC 0x7D98B0 ??1?$NiPointer@VNiExtraData@@@@QAE@XZ @netimmerse/NiExtraData
// FUNCTION: STBC 0x6CA550 ??1?$NiPointer@VNiKeyframeData@@@@QAE@XZ @game/TGAnimTrack
// FUNCTION: STBC 0x4BB0E0 ??1?$NiPointer@VNiTextureModeProperty@@@@QAE@XZ @game/VisibleDamageBuilder
// 0x4DEAA0 is the NiObject pointer's destructor: NiObject::CreateDeepCopy's
// and TGOverlayManager's entries' unwinds reach it, with EffectAction's target.
// FUNCTION: STBC 0x4DEAA0 ??1?$NiPointer@VNiObject@@@@QAE@XZ @game/EffectAction
// FUNCTION: STBC 0x7A53E0 ??1?$NiPointer@VNiObjectNET@@@@QAE@XZ @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x7A6E30 ??1?$NiPointer@VNiPosData@@@@QAE@XZ @netimmerse/NiLightColorController
// FUNCTION: STBC 0x453B70 ??1?$NiPointer@VNiMultiTextureProperty@@@@QAE@XZ @game/LODModel
// FUNCTION: STBC 0x4E1410 ??1?$NiPointer@VNiZBufferProperty@@@@QAE@XZ @game/Glow
// FUNCTION: STBC 0x430060 ??1?$NiPointer@VNiParticles@@@@QAE@XZ @game/SpaceCamera
// FUNCTION: STBC 0x794DD0 ??1?$NiPointer@VNiFloatData@@@@QAE@XZ @netimmerse/NiFloatController
// FUNCTION: STBC 0x55FDB0 ??1?$NiPointer@VNiLight@@@@QAE@XZ @game/CloakingSubsystem
// FUNCTION: STBC 0x454680 ??1?$NiPointer@VNiBinaryVoxelExtraData@@@@QAE@XZ @game/LODModel
// FUNCTION: STBC 0x573B60 ??1?$NiPointer@VPhaserGraphic@@@@QAE@XZ @game/PhaserBank
// FUNCTION: STBC 0x581DB0 ??1?$NiPointer@VTractorBeamGraphic@@@@QAE@XZ @game/TractorBeamProjector
// FUNCTION: STBC 0x7ABA20 ??1?$NiPointer@VNiMorphData@@@@QAE@XZ @netimmerse/NiMorpherController
// FUNCTION: STBC 0x4396C0 ??1?$NiPointer@VNiD3DRender@@@@QAE@XZ @game/UtopiaApp
// FUNCTION: STBC 0x677BA0 ??1?$NiPointer@VNiFlipController@@@@QAE@XZ @game/ViewScreenNode
// FUNCTION: STBC 0x4B0F10 ??1?$NiPointer@VNiBinaryVoxelData@@@@QAE@XZ @game/Voxelizer
// FUNCTION: STBC 0x7EE970 ??1?$NiPointer@VNiGeometryData@@@@QAE@XZ @netimmerse/NiGeometry
template <class T> inline NiPointer<T>::~NiPointer() {
	if ( object )
		object->DecRefCount();
}

/*
================
NiPointer::operator T *
================
*/
// FUNCTION: STBC 0x4E1400 ??B?$NiPointer@VNiFogProperty@@@@QBEPAVNiFogProperty@@XZ @game/Glow
// FUNCTION: STBC 0x453C30 ??B?$NiPointer@VNiVertexColorProperty@@@@QBEPAVNiVertexColorProperty@@XZ @game/LODModel
// FUNCTION: STBC 0x453A70 ??B?$NiPointer@VNiMaterialProperty@@@@QBEPAVNiMaterialProperty@@XZ @game/LODModel
// FUNCTION: STBC 0x453BE0 ??B?$NiPointer@VNiTextureProperty@@@@QBEPAVNiTextureProperty@@XZ @game/LODModel
// FUNCTION: STBC 0x453B90 ??B?$NiPointer@VNiMultiTextureProperty@@@@QBEPAVNiMultiTextureProperty@@XZ @game/LODModel
template <class T> inline NiPointer<T>::operator T *() const {
	return object;
}

/*
================
NiPointer::operator=

Releases the old object and takes a reference to the new one. The
reference is taken through the member, as the SDK's debug NetImmerse 3.1
does (AnimOnly.exe 0x491790, 0x4910E0 and 46 more copies, byte-identical at
/Od only in that form) and Gamebryo 1.1.2's NiSmartPointer.h.
================
*/
// RULE-EXCEPTION: R35, the inner tests have no braces, as in Gamebryo 1.1.2's
// NiSmartPointer.h: the braces add four tuples to its inline cost (97 for 93)
// FUNCTION: STBC 0x7BCE00 ??4?$NiPointer@VNiScreenPolygon@@@@QAEAAV0@ABV0@@Z @netimmerse/NiFrameRate
// FUNCTION: STBC 0x7DB910 ??4?$NiPointer@VNiExtraData@@@@QAEAAV0@PAVNiExtraData@@@Z @netimmerse/NiObjectNET
// FUNCTION: STBC 0x7AE690 ??4?$NiPointer@VNiPosData@@@@QAEAAV0@PAVNiPosData@@@Z @netimmerse/NiPathController
// FUNCTION: STBC 0x7AE6D0 ??4?$NiPointer@VNiFloatData@@@@QAEAAV0@PAVNiFloatData@@@Z @netimmerse/NiPathController
// FUNCTION: STBC 0x7DB950 ??4?$NiPointer@VNiTimeController@@@@QAEAAV0@PAVNiTimeController@@@Z @netimmerse/NiObjectNET
// FUNCTION: STBC 0x7BC780 ??4?$NiPointer@VNiAlphaProperty@@@@QAEAAV0@PAVNiAlphaProperty@@@Z @netimmerse/NiFrameRate
// FUNCTION: STBC 0x7BC7C0 ??4?$NiPointer@VNiTextureModeProperty@@@@QAEAAV0@PAVNiTextureModeProperty@@@Z @netimmerse/NiFrameRate
// FUNCTION: STBC 0x7BC800 ??4?$NiPointer@VNiVertexColorProperty@@@@QAEAAV0@PAVNiVertexColorProperty@@@Z @netimmerse/NiFrameRate
// FUNCTION: STBC 0x453850 ??4?$NiPointer@VNiProperty@@@@QAEAAV0@PAVNiProperty@@@Z @game/LODModel
// FUNCTION: STBC 0x45D9A0 ??4?$NiPointer@VNiImage@@@@QAEAAV0@PAVNiImage@@@Z @game/ModelHelpers
// FUNCTION: STBC 0x7B3520 ??4?$NiPointer@VNiColorData@@@@QAEAAV0@PAVNiColorData@@@Z @netimmerse/NiPSysController
// FUNCTION: STBC 0x454510 ??4?$NiPointer@VOBBForest@@@@QAEAAV0@PAVOBBForest@@@Z @game/LODModel
// FUNCTION: STBC 0x453F50 ??4?$NiPointer@VNiBinaryVoxelData@@@@QAEAAV0@PAVNiBinaryVoxelData@@@Z @game/LODModel
// FUNCTION: STBC 0x6CC6A0 ??4?$NiPointer@VNiKeyframeData@@@@QAEAAV0@PAVNiKeyframeData@@@Z @game/TGAnimationEntry
// FUNCTION: STBC 0x416FA0 ??4?$NiPointer@VNiNode@@@@QAEAAV0@PAVNiNode@@@Z @game/SetClass
// FUNCTION: STBC 0x42D5B0 ??4?$NiPointer@VNiRender@@@@QAEAAV0@PAVNiRender@@@Z @game/CameraObjectClass
// The copy NiOBBLeaf::FindIntersections calls lies among the OBB game units (0x46C4E0): OBBLeaf's
// ray tests build their pick records through it.
// FUNCTION: STBC 0x46C4E0 ??4?$NiPointer@VNiAVObject@@@@QAEAAV0@PAVNiAVObject@@@Z @game/OBBRoot
// FUNCTION: STBC 0x46C480 ??4?$NiPointer@VNiTriShape@@@@QAEAAV0@PAVNiTriShape@@@Z @game/OBBRoot
// FUNCTION: STBC 0x4E1230 ??4?$NiPointer@VNiDynamicEffectState@@@@QAEAAV0@PAVNiDynamicEffectState@@@Z @game/Glow
// FUNCTION: STBC 0x4E12B0 ??4?$NiPointer@VNiAccumulator@@@@QAEAAV0@PAVNiAccumulator@@@Z @game/Glow
// FUNCTION: STBC 0x4E1320 ??4?$NiPointer@VNiPropertyState@@@@QAEAAV0@PAVNiPropertyState@@@Z @game/Glow
template <class T> inline NiPointer<T> &NiPointer<T>::operator=( T *object_ ) {
	if ( object != object_ ) {
		if ( object )
			object->DecRefCount();
		object = object_;
		if ( object )
			object->IncRefCount();
	}
	return *this;
}

/*
================
NiPointer::operator=

Reads ptr.object at each use: DDFramebuffer's constructor (0x7C9CE0)
reloads it after the old object's release.
================
*/
// RULE-EXCEPTION: R35, the inner tests have no braces, as in Gamebryo 1.1.2's
// NiSmartPointer.h: the braces' four tuples of inline cost keep the assignment
// out of line in ~NiCamera's RemoveAll (0x7E7DB0), where retail expands it
// FUNCTION: STBC 0x7A5660 ??4?$NiPointer@VNiKeyframeController@@@@QAEAAV0@ABV0@@Z @netimmerse/NiKeyframeManager
// FUNCTION: STBC 0x7E6520 ??4?$NiPointer@VNiAVObject@@@@QAEAAV0@ABV0@@Z @netimmerse/NiNode
// FUNCTION: STBC 0x4B2590 ??4?$NiPointer@VMetaVolume@@@@QAEAAV0@ABV0@@Z @game/VisibleDamage
// FUNCTION: STBC 0x72CE60 ??4?$NiPointer@VNiTextureProperty@@@@QAEAAV0@ABV0@@Z @game/TGIconGroup
// FUNCTION: STBC 0x44F130 ??4?$NiPointer@VNiImage@@@@QAEAAV0@ABV0@@Z @game/ImageManagerClass
// FUNCTION: STBC 0x4E1120 ??4?$NiPointer@VNiProperty@@@@QAEAAV0@ABV0@@Z @game/Glow
// FUNCTION: STBC 0x4549C0 ??4?$NiPointer@VOBBForest@@@@QAEAAV0@ABV0@@Z @game/LODModel
template <class T> inline NiPointer<T> &NiPointer<T>::operator=( const NiPointer &ptr ) {
	if ( object != ptr.object ) {
		if ( object )
			object->DecRefCount();
		object = ptr.object;
		if ( object )
			object->IncRefCount();
	}
	return *this;
}

// The object a smart pointer holds, as one of its derived classes (Gamebryo
// lineage; AnimOnly.exe's asserts quote it: "usTriangle <
// NiSmartPointerCast(NiTrianglesData, m_spModelData) ->GetTriangleCount()" at 0x45097B)
#define NiSmartPointerCast( type, smartptr ) ( (type *)(void *)( smartptr ) )

#endif /* !__NIPOINTER_H__ */
