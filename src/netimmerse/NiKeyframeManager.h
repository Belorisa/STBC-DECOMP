/*
===============================================================================

	NiKeyframeManager.h

	A controller that keeps named animation sequences and plays, blends and
	morphs them on its target.

	Evidence: the NiRTTI at 0x9A03E0 is named "NiKeyframeManager" with
	NiTimeController's as parent; RegisterLoader (0x7A14A0) registers CreateFromStream
	(0x7A3F80). The vtable at 0x898490 has NiTimeController's 20 slots and
	three more (0x7A5B10, 0x7A5B40, 0x7A5C00); CreateClone (0x7A3EB0)
	allocates 0x40 bytes and builds a string map of 37 buckets at 0x30
	(NiTMap vptr 0x898500, NiTStringMap vptr 0x8984EC). The destructor
	(0x7A3200) destroys and frees every sequence of the map. The log strings
	"Attempting to blend a sequence that's already animating", "Cannot
	activate a blending sequence" and the morphing ones name the sequence
	operations.

===============================================================================
*/

#ifndef __NIKEYFRAMEMANAGER_H__
#define __NIKEYFRAMEMANAGER_H__

#include "NiTimeController.h"
#include "NiKeyframeController.h"
#include "NiAVObject.h"
#include "NiTextKeyExtraData.h"
#include "NiTStringMap.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x7A5B50 ??_GNiKeyframeManager@@UAEPAXI@Z @netimmerse/NiKeyframeManager
class NiKeyframeManager : public NiTimeController {
public:
	/*
	================
	NiKeyframeManager::Sequence

	One named animation of the manager. The constructor (0x7A15F0) copies
	the name into a new block at 0x00 and builds the two arrays at 0x0C and
	0x24 with the size and growth it is given; the destructor (0x7A1890)
	frees the name and the block at 0x04, every element of the first array,
	and releases the second array's objects and the object at 0x3C. Update
	(0x7A3E10) picks the per-frame step by the state at 0x48. The member
	order is Gamebryo 1.1.2's NiSequence (NiSequence.h: m_pcName,
	m_pcFileName, m_uiFileNum, m_kObjectName, m_kCtrl, m_spTextKeys,
	m_uiTextKeyReference, m_pkOwner, m_eState, m_fEndPointTime,
	m_pkPartnerSequence, m_fOffset), which names the members and methods
	whose signatures and bodies agree with retail's; its m_kTargets array and
	the blend pairs are later additions BC's layout doesn't have.
	================
	*/
	class Sequence {
	public:
		// the states Update steps; the names are invented from the log
		// strings ("Attempting to blend a sequence that's already
		// animating", "Cannot activate a blending sequence", the morphing
		// ones)
		enum sequenceState_t {
			INACTIVE			= 0,
			ANIMATING			= 1,
			BLENDING			= 2,
			BLEND_DESTINATION	= 3,	// the sequence a blend goes to (name invented)
			MORPHING			= 4,
			MORPH_DESTINATION	= 5		// the sequence a morph goes to (name invented)
		};

								Sequence( const char *name_, unsigned int maxSize, unsigned int growBy );
								~Sequence();

		// a new sequence from a sequence file (name invented)
		static Sequence *		Load( const char *filename_, const char *name_, unsigned int index );
		// a new sequence with the source's name, file, text keys and clones
		// of its controllers (name invented; nothing in retail calls it)
		static Sequence *		Copy( Sequence *source );
		void					SetSequenceFileName( const char *filename_ );

		// the file the sequence was loaded from (AnimOnly.exe 0x492EE0;
		// Gamebryo 1.1.2: NiSequence::GetSequenceFileName)
		const char *			GetSequenceFileName() const { return filename; }
		float					GetOffset() const { return offset; }
		void					SetOffset( float offset_ ) { offset = offset_; }
		NiTextKeyExtraData *	GetTextKeys() const { return textKeys; }
		// the state, the other sequence of a blend or morph and the time it
		// started or ends (Gamebryo 1.1.2: NiSequence::GetState,
		// GetPartnerSequence, GetAnimationEndPoint and their setters):
		// AnimOnly.exe's debug copies 0x492F40, 0x492F60, 0x492F80, 0x492FA0,
		// 0x493010 and 0x493030 (NiKeyframeManager.cpp), which the manager's
		// blends and morphs call
		sequenceState_t			GetState() const { return state; }
		void					SetState( sequenceState_t state_ ) { state = state_; }
		Sequence *				GetPartnerSequence() const { return partnerSequence; }
		void					SetPartnerSequence( Sequence *partner ) { partnerSequence = partner; }
		float					GetAnimationEndPoint() const { return endPointTime; }
		void					SetAnimationEndPoint( float time ) { endPointTime = time; }
		// the text keys the sequence matches (Gamebryo lineage name)
		void					SetTextKeys( NiTextKeyExtraData *keys ) { textKeys = keys; }
		unsigned int			GetSequenceFileNum() const { return fileNum; }
		void					SetSequenceFileNum( unsigned int value ) { fileNum = value; }
		unsigned int			GetTextKeyReference() const { return textKeyReference; }
		void					SetTextKeyReference( unsigned int value ) { textKeyReference = value; }
		// the file's index of the sequence, the controller whose timing the
		// text keys follow, the sequence's name and the names of the nodes
		// its controllers play on (Gamebryo 1.1.2: NiSequence's accessors of
		// the same names): AnimOnly.exe's debug copies 0x492C60, 0x492C70,
		// 0x492D50, 0x492F20 and 0x492E50 (NiKeyframeManager.cpp), which Copy
		// calls
		const char *			GetName() const { return name; }
		unsigned int			GetCount() const { return objectNames.GetSize(); }
		char *					GetObjectName( unsigned int index ) const { return objectNames.GetAt( index ); }

		NiKeyframeController *	GetReferenceController();

		NiPointer<NiKeyframeController>	GetController( unsigned int index );

		// the per-frame steps for each state (Gamebryo 1.1.2 names)
		void					PerformAnimation( float time );	// ANIMATING: updates at time plus the offset
		void					PerformBlend( float time );	// BLENDING: blends toward the sequence at 0x50
		void					PerformMorph( float time );	// MORPHING

		// Activate and Deactivate (Gamebryo 1.1.2 names: NiSequence::Activate and
		// Deactivate, which the manager's activations call; the lineage's take
		// a priority and a flag these don't): binds the controllers to the target's nodes named
		// for them, from the first (0x7A2170), and lets them go from the last
		// (0x7A21F0); false when a node is missing, after undoing the ones
		// done
		bool					Activate();
		bool					Deactivate();
		// the walks behind them: the object and then its children in order,
		// each node named objectNames[index] taking controllers[index]
		// (0x7A2270); the children last first and then the object (0x7A24B0)
		// (names after Gamebryo 1.1.2's NiSequence::AddControllers and
		// RemoveControllers, which do the same over stored targets)
		bool					AddControllers( NiAVObject *object, unsigned int &index );
		bool					RemoveControllers( NiAVObject *object, unsigned int &index );
		// a new sequence merging the controllers of two (0x7A1DB0), and the
		// walk that clones them over the target (0x7A2690) (Gamebryo 1.1.2:
		// NiSequence::CombineSequences, CombineControllers)
		static Sequence *		CombineSequences( Sequence *first, Sequence *second, const char *name_ );
		// the time until the sequence next reaches the text key of that name
		// (0x7A1FE0; Gamebryo 1.1.2: NiSequence::GetTimeAt)
		float					GetTimeAt( const char *name_, float time );
		bool					CombineControllers( NiAVObject *object, unsigned int &firstIndex, unsigned int &secondIndex, Sequence *first, Sequence *second );
		// the sequence's manager (Gamebryo 1.1.2: NiSequence::GetOwner;
		// AnimOnly.exe 0x492FC0, called by CombineSequences)
		NiKeyframeManager *		GetOwner() const { return manager; }
		// a manager takes a sequence only while it has none (Gamebryo 1.1.2:
		// NiSequence::SetOwner)
		bool					SetOwner( NiKeyframeManager *manager_ ) {
									if ( manager ) {
										return false;
									}
									manager = manager_;
									return true;
								}

		// this sequence's time matching the destination's time, the update of
		// its controllers at a time and the adding of a controller under a
		// copy of the node name (Gamebryo 1.1.2 names)
		float					FindCorrespondingMorphFrame( Sequence *destination, float time );
		void					UpdateControllers( float time );
		unsigned int			AddNameControllerPair( const char *nodeName, NiKeyframeController *controller );
		// UpdateControllers weighted against what is already there (name
		// invented)
		void					BlendControllers( float time, float weight );

		char *					name;				// 0x00 own copy
		char *					filename;			// 0x04 the file the sequence came from, standardized
		unsigned int			fileNum;			// 0x08 the sequence's index in its file
		NiTArray<char *>		objectNames;		// 0x0C elements freed by the destructor
		NiTArray<NiPointer<NiKeyframeController> >	controllers;	// 0x24 the controllers the sequence plays
		NiPointer<NiTextKeyExtraData>	textKeys;	// 0x3C the "morph:" keys FindCorrespondingMorphFrame matches
		unsigned int			textKeyReference;	// 0x40 the index of the controller the text keys refer to
		NiKeyframeManager *		manager;			// 0x44 the manager that owns the sequence, once added (name invented)
		sequenceState_t			state;				// 0x48
		float					endPointTime;		// 0x4C a time the blend interpolates from
		Sequence *				partnerSequence;	// 0x50 the sequence a blend goes to
		float					offset;				// 0x54 added to the time (Gamebryo lineage name)
	};

	// FUNCTION: STBC 0x7A5AF0 ?GetRTTI@NiKeyframeManager@@UBEPBVNiRTTI@@XZ @netimmerse/NiKeyframeManager
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiKeyframeManager );
public:

	/*
	================
	NiKeyframeManager::LinkRecord

	What NiKeyframeManager::LoadBinary reads for LinkObject: per sequence its
	name, the 0x40 value and the text keys' link ID, and per controller of the
	sequence the node name and the controller's link ID. The record's vtable is
	0x898514. Each array's vtable has its own scalar deleting destructor
	(0x7A54F0, 0x7A5520, 0x7A5550): the sequence values and the controller counts
	share the first with NiSwitchNode's revision IDs (AnimOnly.exe's three call one
	Add, 0x43FD10, and read the values as unsigned ints, 0x40E6F0), the text key
	link IDs have the second and the controller link IDs the third. The class name
	follows DamageTool.exe's records (no build shows this one).
	================
	*/
	// FUNCTION: STBC 0x7A4110 ??_GLinkRecord@NiKeyframeManager@@UAEPAXI@Z @netimmerse/NiKeyframeManager
	// FUNCTION: STBC 0x7A4130 ??1LinkRecord@NiKeyframeManager@@UAE@XZ @netimmerse/NiKeyframeManager
	class LinkRecord : public NiTimeController::LinkRecord {
	public:
		NiTArray<char *>			sequenceNames;		// 0x10 owned strings
		NiTArray<unsigned int>		sequenceValues;		// 0x28 the 0x40 value of each sequence
		NiTArray<NiTextKeyExtraData *>	textKeyLinkIDs;	// 0x40 the sequences' 0x3C link IDs
		NiTArray<unsigned int>		controllerCounts;	// 0x58 controllers per sequence
		NiTArray<char *>			controllerNames;	// 0x70 owned strings, the controllers in sequence order
		NiTArray<NiKeyframeController *>	controllerLinkIDs;	// 0x88 the controllers' link IDs
	};

	virtual void			ProcessClone( NiObject *clone );

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiKeyframeManager();

	// FUNCTION: STBC 0x7A5B00 ?Start@NiKeyframeManager@@UAEXM@Z @netimmerse/NiKeyframeManager
	virtual void			Start( float time ) {}
	// FUNCTION: STBC 0x7A5B10 ?Start@NiKeyframeManager@@UAEXXZ @netimmerse/NiKeyframeManager
	// Gamebryo 1.1.2's Start() { }, declared between Start(float) and Stop() as
	// retail's addresses order them
	virtual void			Start() {}
	// FUNCTION: STBC 0x7A5B20 ?Stop@NiKeyframeManager@@UAEXXZ @netimmerse/NiKeyframeManager
	virtual void			Stop() {}
	virtual void			Update( float time );
	// FUNCTION: STBC 0x7A5B30 ?OnPreDisplay@NiKeyframeManager@@UAEXXZ @netimmerse/NiKeyframeManager
	virtual void			OnPreDisplay() {}
	// the target must be an NiAVObject
	virtual bool			TargetIsRequiredType() const;

	// FUNCTION: STBC 0x7A5B40 ?VirtualSlot21@NiKeyframeManager@@UAEXXZ @netimmerse/NiKeyframeManager
	virtual void			VirtualSlot21() {}
	// returns NiAVObject's NiRTTI, the type TargetIsRequiredType asks for
	// (Gamebryo 1.1.2: NiKeyframeManager::GetTargetRTTI)
	virtual const NiRTTI *	GetTargetRTTI() const;

							NiKeyframeManager() {}
	// a manager put at the head of the target's controllers (nothing in
	// retail calls it)
							NiKeyframeManager( NiAVObject *target_ );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

public:
	// adds the sequence under its name unless a manager owns it (public:
	// Sequence::CombineSequences calls it)
	void					Add( Sequence *sequence );
	// the sequence operations nothing in retail calls. Each takes a sequence
	// by name or by itself: drops it from the map (0x7A3430, 0x7A3510) or
	// drops them all (0x7A35C0), and starts one animating (0x7A36E0,
	// 0x7A3740; Activate and Deactivate below are invented names, after
	// BlendActivate and MorphActivate: Gamebryo 1.1.2's LayerActivate takes a
	// priority). The names are Gamebryo 1.1.2's (NiKeyframeManager.h), whose
	// overloads have these signatures.
	bool					Remove( const char *name );
	bool					Remove( Sequence *sequence );
	void					RemoveAll();
	bool					Activate( const char *name );
	bool					Activate( Sequence *sequence );
	// blends (0x7A3770, 0x7A3830) and morphs (0x7A3970, 0x7A3A30) from the
	// first sequence to the second, from start to end
	bool					BlendActivate( const char *name, const char *destinationName, const char *textKey, float start, float end );
	bool					BlendActivate( Sequence *sequence, Sequence *destination, const char *textKey, float start, float end );
	bool					MorphActivate( const char *name, const char *destinationName, float start, float end );
	bool					MorphActivate( Sequence *sequence, Sequence *destination, float start, float end );
	// stops one (0x7A3AF0, 0x7A3B50), a blend pair (0x7A3B80, 0x7A3C30, "Cannot
	// deactivate a blending sequence"), a morph pair (0x7A3C80, 0x7A3D30,
	// "Cannot deactivate a morphing sequence") or all of them (0x7A3D80)
	bool					Deactivate( const char *name );
	bool					Deactivate( Sequence *sequence );
	bool					BlendDeactivate( const char *name, const char *destinationName );
	bool					BlendDeactivate( Sequence *sequence, Sequence *destination );
	bool					MorphDeactivate( const char *name, const char *destinationName );
	bool					MorphDeactivate( Sequence *sequence, Sequence *destination );
	bool					DeactivateAll();
	void					Add( const char *file, const char *name, unsigned int index );	// loads the sequence at index of the file under name and adds it
	// the sequences' count and map (Gamebryo 1.1.2 names; AnimOnly.exe
	// 0x493060, 0x493080)
	unsigned int			GetQuantity() const { return sequences.GetCount(); }
	NiTStringMap<Sequence *> *	GetMap() { return &sequences; }

	NiTStringMap<Sequence *>	sequences;		// the sequences by name
};

NiRegisterStream( NiKeyframeManager );

/*
================
NiKeyframeManager::Sequence::GetController
================
*/
// FUNCTION: STBC 0x7A5B90 ?GetController@Sequence@NiKeyframeManager@@QAE?AV?$NiPointer@VNiKeyframeController@@@@I@Z @netimmerse/NiKeyframeManager
inline NiPointer<NiKeyframeController> NiKeyframeManager::Sequence::GetController( unsigned int index ) {
	return controllers.GetAt( index );
}

/*
================
NiKeyframeManager::Sequence::GetReferenceController
================
*/
// FUNCTION: STBC 0x7A5BC0 ?GetReferenceController@Sequence@NiKeyframeManager@@QAEPAVNiKeyframeController@@XZ @netimmerse/NiKeyframeManager
inline NiKeyframeController *NiKeyframeManager::Sequence::GetReferenceController() {
	return controllers.GetAt( textKeyReference );
}

/*
================
NiKeyframeManager::GetTargetRTTI
================
*/
// FUNCTION: STBC 0x7A5C00 ?GetTargetRTTI@NiKeyframeManager@@UBEPBVNiRTTI@@XZ @netimmerse/NiKeyframeManager
inline const NiRTTI *NiKeyframeManager::GetTargetRTTI() const {
	return &NiAVObject::rtti;
}

/*
================
NiKeyframeManager::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x7A5C10 ?TargetIsRequiredType@NiKeyframeManager@@UBE_NXZ @netimmerse/NiKeyframeManager
inline bool NiKeyframeManager::TargetIsRequiredType() const {
	return NiIsKindOf( NiAVObject, target );
}

#endif /* !__NIKEYFRAMEMANAGER_H__ */
