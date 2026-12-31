/*
===============================================================================

	NiKeyframeController.h

	Animates its target's transform by the rotation, position and scale keys
	of an NiKeyframeData.

	Evidence: the vtable at 0x89819C (NiTimeController's 20 slots, none
	added); the constructor (0x792CE0) takes the data into the smart
	pointer at 0x3C and clears the three key indices at 0x30, 0x34 and
	0x38; CreateClone (0x793210) allocates 0x40 bytes; slot 19 (0x793840)
	tests the target against NiAVObject's NiRTTI. The NiRTTI is 0x9A0058,
	named "NiKeyframeController".

===============================================================================
*/

#ifndef __NIKEYFRAMECONTROLLER_H__
#define __NIKEYFRAMECONTROLLER_H__

#include "NiNode.h"
#include "NiTimeController.h"
#include "NiKeyframeData.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x007937d0 ??_GNiKeyframeController@@UAEPAXI@Z @netimmerse/NiKeyframeController
class NiKeyframeController : public NiTimeController {
public:
	// FUNCTION: STBC 0x7937C0 ?GetRTTI@NiKeyframeController@@UBEPBVNiRTTI@@XZ @netimmerse/NiKeyframeController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiKeyframeController );
public:

	/*
	================
	NiKeyframeController::LinkRecord

	The record CreateFromStream hands the stream: NiTimeController's link IDs and
	the data's, under a vtable of its own (0x8981F4). The class name follows
	DamageTool.exe's records (no build shows this one).
	================
	*/
	// FUNCTION: STBC 0x007937f0 ??_GLinkRecord@NiKeyframeController@@UAEPAXI@Z @netimmerse/NiKeyframeController
	// FUNCTION: STBC 0x793810 ??1LinkRecord@NiKeyframeController@@UAE@XZ @netimmerse/NiKeyframeController
	class LinkRecord : public NiTimeController::LinkRecord {
	public:
								LinkRecord() { dataLinkID = 0; }

		NiKeyframeData *		dataLinkID;
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiKeyframeController();

	virtual void			Update( float time );
	virtual bool			TargetIsRequiredType() const;

							NiKeyframeController( NiKeyframeData *data_ = 0 );

	// shares the data, restarting the key search; the key times bound the
	// controller's time, or are cleared without data (Gamebryo lineage name)
	void					SetData( NiKeyframeData *data_ ) {
								data = data_;
								lastRotIndex = 0;
								lastPosIndex = 0;
								lastScaleIndex = 0;
								if ( !data_ ) {
									loKeyTime = 0.0f;
									hiKeyTime = 0.0f;
								} else {
									ResetTimeExtrema();
								}
							}

	NiKeyframeData *		GetData() const { return data; }	// Gamebryo lineage name

	// the data's keys of each group, their count and type; none without
	// data (Gamebryo lineage names)
	NiRotKey **              GetRotAnim( unsigned int &numKeys, NiRotKey::KeyType &keyType ) const {
								if ( data ) {
									return data->GetRotAnim( numKeys, keyType );
								}
								numKeys = 0;
								keyType = NiRotKey::NOINTERP;
								return 0;
							}
	NiPosKey **              GetPosAnim( unsigned int &numKeys, NiPosKey::KeyType &keyType ) const {
								if ( data ) {
									return data->GetPosAnim( numKeys, keyType );
								}
								numKeys = 0;
								keyType = NiPosKey::NOINTERP;
								return 0;
							}
	NiFloatKey **            GetScaleAnim( unsigned int &numKeys, NiFloatKey::KeyType &keyType ) const {
								if ( data ) {
									return data->GetScaleAnim( numKeys, keyType );
								}
								numKeys = 0;
								keyType = NiFloatKey::NOINTERP;
								return 0;
							}

	// the data's key counts, 0 without data (Gamebryo lineage names). Retail has
	// no caller; the SDK's STBCExporter.dlu expands the three in one test, each
	// asking for the data again (0x1001CC78)
	unsigned int			GetNumRotKeys() const;
	unsigned int			GetNumPosKeys() const;
	unsigned int			GetNumScaleKeys() const;

	// the key times bound the controller's time (Gamebryo lineage name)
	void					ResetTimeExtrema();

	// the first keyframe controller of the object's list, or NULL (name
	// invented; 0x792C90)
	static NiKeyframeController *	FindKeyframeController( NiObjectNET *object );

	// hand the keys to the data, creating it if there is none, and restart
	// that group's key search; resetTimes bounds the controller's time by
	// the new keys (Gamebryo lineage names)
	void					ReplaceRotAnim( NiRotKey **keys, unsigned int numKeys, NiRotKey::KeyType keyType, bool resetTimes );
	void					ReplacePosAnim( NiPosKey **keys, unsigned int numKeys, NiPosKey::KeyType keyType, bool resetTimes );
	void					ReplaceScaleAnim( NiFloatKey **keys, unsigned int numKeys, NiFloatKey::KeyType keyType, bool resetTimes );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	unsigned int			lastRotIndex;	// the keys the last update found
	unsigned int			lastPosIndex;
	unsigned int			lastScaleIndex;
	NiPointer<NiKeyframeData>	data;
};

NiRegisterStream( NiKeyframeController );

/*
================
NiKeyframeController::GetNumRotKeys
================
*/
inline unsigned int NiKeyframeController::GetNumRotKeys() const {
	return data ? data->GetNumRotKeys() : 0;
}

/*
================
NiKeyframeController::GetNumPosKeys
================
*/
inline unsigned int NiKeyframeController::GetNumPosKeys() const {
	return data ? data->GetNumPosKeys() : 0;
}

/*
================
NiKeyframeController::GetNumScaleKeys
================
*/
inline unsigned int NiKeyframeController::GetNumScaleKeys() const {
	return data ? data->GetNumScaleKeys() : 0;
}

/*
================
NiKeyframeController::TargetIsRequiredType

The target must be an NiAVObject. The test is NetImmerse 3.1's
NiIsKindOf( NiAVObject, target ), a null test around the member IsKindOf
(AnimOnly.exe 0x4784A0).
================
*/
// FUNCTION: STBC 0x793840 ?TargetIsRequiredType@NiKeyframeController@@UBE_NXZ @netimmerse/NiKeyframeController
inline bool NiKeyframeController::TargetIsRequiredType() const {
	return NiIsKindOf( NiAVObject, target );
}

#endif /* !__NIKEYFRAMECONTROLLER_H__ */
