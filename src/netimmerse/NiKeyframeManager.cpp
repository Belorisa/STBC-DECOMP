// NiKeyframeManager.cpp -- named animation sequences

#include "NiRTLib.h"
#include <string.h>

#include "NiKeyframeManager.h"
#include "NiMath.h"
#include "NiQuaternion.h"
#include "NiFile.h"
#include "NiStream.h"
#include "NiNode.h"
#include "NiSystem.h"
#include "NiSequenceStreamHelper.h"
#include "NiStringExtraData.h"
#include "NiTextKeyExtraData.h"
#include "NiForce.h"
#include "NiPlanarCollider.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007a4d10 _$E37
// FUNCTION: STBC 0x007a4d20 _$E36
// FUNCTION: STBC 0x007a4d30 _$E41
// FUNCTION: STBC 0x007a4d40 _$E40
// FUNCTION: STBC 0x007a5190 _$E92
// FUNCTION: STBC 0x007a51a0 _$E91
// FUNCTION: STBC 0x007a51b0 _$E96
// FUNCTION: STBC 0x007a51c0 _$E95
// FUNCTION: STBC 0x007a53c0 _$E100
// FUNCTION: STBC 0x007a53d0 _$E99
// FUNCTION: STBC 0x007a5400 _$E115
// FUNCTION: STBC 0x007a5410 _$E114
// FUNCTION: STBC 0x007a5620 _$E131
// FUNCTION: STBC 0x007a5630 _$E130
// FUNCTION: STBC 0x007a5640 _$E135
// FUNCTION: STBC 0x007a5650 _$E134
// FUNCTION: STBC 0x007a57b0 _$E80
// FUNCTION: STBC 0x007a57c0 _$E79
// FUNCTION: STBC 0x007a57d0 _$E60
// FUNCTION: STBC 0x007a57e0 _$E59
// FUNCTION: STBC 0x007a5820 _$E69
// FUNCTION: STBC 0x007a5830 _$E68
// FUNCTION: STBC 0x007a58c0 _$E84
// FUNCTION: STBC 0x007a58d0 _$E83
// FUNCTION: STBC 0x007a5a40 _$E88
// FUNCTION: STBC 0x007a5a50 _$E87
// FUNCTION: STBC 0x007a5ad0 _$E119
// FUNCTION: STBC 0x007a5ae0 _$E118
// FUNCTION: STBC 0x007a5b70 _$E123
// FUNCTION: STBC 0x007a5b80 _$E122
// FUNCTION: STBC 0x007a5c40 _$E139
// FUNCTION: STBC 0x007a5c50 _$E138
// FUNCTION: STBC 0x007a5c60 _$E143
// FUNCTION: STBC 0x007a5c70 _$E142

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007a57f0 _$E166
// FUNCTION: STBC 0x007a5810 _$E165
// FUNCTION: STBC 0x007a4c80 _$E17
// FUNCTION: STBC 0x007a4c90 _$E14
// FUNCTION: STBC 0x007a4ca0 _$E16
// FUNCTION: STBC 0x007a4cb0 _$E15
// FUNCTION: STBC 0x007a4cc0 _$E23
// FUNCTION: STBC 0x007a4cd0 _$E20
// FUNCTION: STBC 0x007a4ce0 _$E22
// FUNCTION: STBC 0x007a4cf0 _$E21

// FUNCTION: STBC 0x007a1440 _$E157
// FUNCTION: STBC 0x007a1450 _$E153
// FUNCTION: STBC 0x007a1470 _$E156
// FUNCTION: STBC 0x007a1480 _$E154
// DATA: STBC 0x9A03E0 ?rtti@NiKeyframeManager@@2VNiRTTI@@B
const NiRTTI NiKeyframeManager::rtti( "NiKeyframeManager", &NiTimeController::rtti );

// whether a sequence that came from a file is saved as a reference to it;
// RegisterStreamables then registers none of the sequences' members
// DATA: STBC 0x9760C8
static bool saveFileReferences = true;

/*
================
NiKeyframeManager::RegisterLoader
================
*/
// FUNCTION: STBC 0x7A14A0 ?RegisterLoader@NiKeyframeManager@@SAHXZ
NiImplementRegister( NiKeyframeManager )

/*
================
NiKeyframeManager::Sequence::Sequence

Both arrays start with maxSize slots growing by growBy.
================
*/
// FUNCTION: STBC 0x7A15F0
NiKeyframeManager::Sequence::Sequence( const char *name_, unsigned int maxSize, unsigned int growBy ) {
	name = new char[strlen( name_ ) + 1];
	strcpy( name, name_ );
	filename = 0;
	fileNum = 0;
	objectNames.SetSize( maxSize );
	objectNames.SetGrowBy( growBy );
	controllers.SetSize( maxSize );
	controllers.SetGrowBy( growBy );
	manager = 0;
	offset = 0.0f;
	state = INACTIVE;
	partnerSequence = 0;
	textKeys = 0;
	textKeyReference = 0;
}

/*
================
NiKeyframeManager::Sequence::~Sequence
================
*/
// FUNCTION: STBC 0x7A1890
// PARKED: inline budget: since RemoveAt compares against T( 0 ) (which closes its out-of-line copy, 0x7A4F60), the inlined NiTArray<char *>::RemoveAt costs more and the final ~NiPointer of textKeys goes out of line (DecRefCount 0x40CFE0); retail expands it
NiKeyframeManager::Sequence::~Sequence() {
	textKeys = 0;
	delete [] name;
	delete [] filename;
	for ( unsigned int i = 0; i < controllers.GetSize(); i++ ) {
		controllers.RemoveAt( i ) = 0;
		delete [] objectNames.RemoveAt( i );
	}
}

/*
================
NiKeyframeManager::Sequence::SetSequenceFileName

Keeps a standardized copy of the path of the file the sequence came from.
================
*/
// FUNCTION: STBC 0x7A1A10
void NiKeyframeManager::Sequence::SetSequenceFileName( const char *filename_ ) {
	delete [] filename;
	filename = new char[strlen( filename_ ) + 1];
	strcpy( filename, filename_ );
	NiStandardizeFilePath( filename );
}

/*
================
NiKeyframeManager::Sequence::Load

A new sequence from the object at index in the file: an
NiSequenceStreamHelper whose extra data holds the text keys, then the
name of each controller's node in step with its controllers. NULL when
the file does not load. The name is invented.
================
*/
// FUNCTION: STBC 0x7A1A70
NiKeyframeManager::Sequence *NiKeyframeManager::Sequence::Load( const char *filename_, const char *name_, unsigned int index ) {
	NiStream stream;
	if ( !stream.Load( filename_ ) ) {
		return 0;
	}

	NiSequenceStreamHelper *helper = NiDynamicCast( NiSequenceStreamHelper, stream.GetObjectAt( index ) );
	Sequence *sequence = new Sequence( name_, 12, 12 );
	sequence->SetSequenceFileName( filename_ );
	sequence->fileNum = index;
	sequence->textKeyReference = 0;

	NiExtraData *extra = helper->GetExtraData();
	NiTextKeyExtraData *keys = NiDynamicCast( NiTextKeyExtraData, extra );
	if ( keys ) {
		sequence->SetTextKeys( keys );
		extra = extra->GetNext();
	}
	NiTimeController *controller = helper->GetControllers();
	while ( extra ) {
		NiStringExtraData *nodeName = NiDynamicCast( NiStringExtraData, extra );
		sequence->AddNameControllerPair( nodeName->GetValue(), NiDynamicCast( NiKeyframeController, controller ) );
		extra = extra->GetNext();
		controller = controller->GetNext();
	}
	return sequence;
}

/*
================
NiKeyframeManager::Sequence::Copy

A new sequence like the source: its name, file and text keys, and a clone
of each of its controllers under the same node name.
================
*/
// FUNCTION: STBC 0x7A1C90
NiKeyframeManager::Sequence *NiKeyframeManager::Sequence::Copy( Sequence *source ) {
	// AnimOnly.exe 0x48DE9E (NiKeyframeManager.cpp): through the accessors
	Sequence *sequence = new Sequence( source->GetName(), 12, 12 );
	sequence->SetSequenceFileName( source->GetSequenceFileName() );
	sequence->SetSequenceFileNum( source->GetSequenceFileNum() );
	sequence->SetTextKeys( source->GetTextKeys() );
	sequence->SetTextKeyReference( source->GetTextKeyReference() );

	unsigned int count = source->GetCount();
	for ( unsigned int i = 0; i < count; i++ ) {
		char *nodeName = source->GetObjectName( i );
		NiKeyframeController *controller = source->GetController( i );
		NiKeyframeController *clone = (NiKeyframeController *)controller->CreateClone();
		sequence->AddNameControllerPair( nodeName, clone );
	}
	return sequence;
}

/*
================
NiKeyframeManager::Sequence::CombineSequences

A new sequence of that name, added to the first sequence's manager, with
the first sequence's text keys and offset and a clone of each controller
of the two sequences, walked in step over the manager's target.
================
*/
// FUNCTION: STBC 0x7A1DB0
NiKeyframeManager::Sequence *NiKeyframeManager::Sequence::CombineSequences( Sequence *first, Sequence *second, const char *name_ ) {
	Sequence *sequence = new Sequence( name_, 12, 12 );
	NiKeyframeManager *owner = first->manager;
	assert( owner == second->manager );
	sequence->SetTextKeys( first->textKeys );
	sequence->offset = first->GetOffset();

	unsigned int firstIndex = 0;
	unsigned int secondIndex = 0;
	NiAVObject *target = NiDynamicCast( NiAVObject, owner->GetTarget() );
	sequence->CombineControllers( target, firstIndex, secondIndex, first, second );
	owner->Add( sequence );
	return sequence;
}

/*
================
NiKeyframeManager::Sequence::AddNameControllerPair

Adds a controller to the sequence under a copy of the name of the node it
controls; returns where it was put.
================
*/
// FUNCTION: STBC 0x7A1EB0
unsigned int NiKeyframeManager::Sequence::AddNameControllerPair( const char *nodeName, NiKeyframeController *controller ) {
	unsigned int index = objectNames.GetSize();
	char *nameCopy = new char[strlen( nodeName ) + 1];
	strcpy( nameCopy, nodeName );
	objectNames.SetAtGrow( index, nameCopy );
	controllers.SetAtGrow( index, controller );
	return index;
}

/*
================
NiKeyframeManager::Sequence::GetTimeAt

The time from now until the sequence next reaches the text key of that
name: the first such key after the reference controller's scaled time, or
the first one of the next pass (a looping controller) or of the way back
(a reversing one); the reference controller's start when there is none.
================
*/
// FUNCTION: STBC 0x7A1FE0
float NiKeyframeManager::Sequence::GetTimeAt( const char *name_, float time ) {
	NiKeyframeController *reference = GetReferenceController();
	float keyTime = reference->loKeyTime;
	float scaledTime = reference->ComputeScaledTime( GetOffset() + time );
	NiTimeController::CycleType cycle = reference->GetCycleType();
	bool first = cycle != NiTimeController::CLAMP;
	bool found = false;

	if ( textKeys ) {
		unsigned int numKeys;
		NiTextKey *keys = textKeys->GetKeys( numKeys );
		for ( unsigned int i = 0; i < numKeys; i++ ) {
			if ( !strcmp( keys[i].text, name_ ) ) {
				float t = keys[i].time;
				if ( t > scaledTime ) {
					keyTime = t;
					found = true;
					break;
				}
				if ( first || cycle == NiTimeController::REVERSE ) {
					keyTime = t;
					first = false;
				}
			}
		}
	}

	if ( cycle == NiTimeController::REVERSE ) {
		float hi = reference->hiKeyTime;
		float lo = reference->loKeyTime;
		bool backward = (int)( ( ( GetOffset() + time ) * reference->frequency + reference->phase ) / ( hi - lo ) ) % 2 == 1;
		if ( found ) {
			if ( backward ) {
				keyTime += 2.0f * ( scaledTime - lo );
			}
		} else if ( backward ) {
			keyTime = 2.0f * scaledTime - keyTime;
		} else {
			keyTime = 2.0f * hi - keyTime - lo;
		}
	} else if ( !found && cycle == NiTimeController::LOOP ) {
		keyTime += reference->hiKeyTime - reference->loKeyTime;
	}
	return ( keyTime - scaledTime + time - reference->phase ) / reference->frequency;
}

/*
================
NiKeyframeManager::Sequence::Activate

Binds the controllers to the manager target's nodes from the first one;
when a node is missing, lets go of those bound.
================
*/
// FUNCTION: STBC 0x7A2170
bool NiKeyframeManager::Sequence::Activate() {
	unsigned int uiIndex = 0;
	NiAVObject *pTarget = NiDynamicCast( NiAVObject, manager->GetTarget() );
	assert( pTarget );
	if ( AddControllers( pTarget, uiIndex ) ) {
		return true;
	}
	if ( uiIndex == 0 ) {
		return false;
	}
	uiIndex--;
	bool bResult = RemoveControllers( pTarget, uiIndex );
	assert( bResult );
	return false;
}

/*
================
NiKeyframeManager::Sequence::Deactivate

Lets the controllers go from the last one; when a node is missing, binds
again those let go.
================
*/
// FUNCTION: STBC 0x7A21F0
bool NiKeyframeManager::Sequence::Deactivate() {
	unsigned int uiIndex = objectNames.GetSize() - 1;
	NiAVObject *pTarget = NiDynamicCast( NiAVObject, manager->GetTarget() );
	assert( pTarget );
	if ( RemoveControllers( pTarget, uiIndex ) ) {
		return true;
	}
	if ( uiIndex == objectNames.GetSize() - 1 ) {
		return false;
	}
	bool bResult = AddControllers( pTarget, uiIndex );
	assert( bResult );
	return false;
}

/*
================
NiKeyframeManager::Sequence::AddControllers

The object, then its children in order: a node named for the controller
at index takes it, stopped, and index moves on; true once every controller
is bound. A controller of the manager's own target goes right after the
manager in the target's list.
================
*/
// FUNCTION: STBC 0x7A2270
bool NiKeyframeManager::Sequence::AddControllers( NiAVObject *object, unsigned int &index ) {
	if ( !object ) {
		return false;
	}

	const char *objectName = object->GetName();
	if ( objectName ) {
		if ( !strcmp( objectName, objectNames.GetAt( index ) ) && strlen( objectName ) == strlen( objectNames.GetAt( index ) ) ) {
			NiPointer<NiKeyframeController> controller = controllers.GetAt( index++ );
			controller->SetTarget( object );
			controller->Stop();
			if ( object == manager->GetTarget() ) {
				object->RemoveController( controller );
				controller->SetNext( manager->GetNext() );
				manager->SetNext( controller );
			}
			controller = 0;
		}
	}
	if ( index == objectNames.GetSize() ) {
		return true;
	}

	if ( object->IsKindOf( &NiNode::rtti ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			if ( AddControllers( node->GetAt( i ), index ) ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
NiKeyframeManager::Sequence::RemoveControllers

The children last first, then the object: a node named for the controller
at index lets it go, and index moves back; true once the first controller
is let go.
================
*/
// FUNCTION: STBC 0x7A24B0
bool NiKeyframeManager::Sequence::RemoveControllers( NiAVObject *object, unsigned int &index ) {
	if ( !object ) {
		return false;
	}

	if ( object->IsKindOf( &NiNode::rtti ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = node->GetArrayCount(); i > 0; ) {
			i--;
			if ( RemoveControllers( node->GetAt( i ), index ) ) {
				return true;
			}
		}
	}

	const char *objectName = object->GetName();
	if ( objectName ) {
		if ( !strcmp( objectName, objectNames.GetAt( index ) ) && strlen( objectName ) == strlen( objectNames.GetAt( index ) ) ) {
			NiPointer<NiKeyframeController> controller = controllers.GetAt( index );
			object->RemoveController( controller );
			controller->SetTarget( 0 );
			controller = 0;
			if ( index == 0 ) {
				return true;
			}
			index--;
		}
	}
	return false;
}

/*
================
NiKeyframeManager::Sequence::CombineControllers

The object, then its children: a node named for the next controller of
only one of the two sequences gets a clone of it (one of the second
sequence shifted by the difference of their offsets); true once both
sequences are used up.
================
*/
// FUNCTION: STBC 0x7A2690
bool NiKeyframeManager::Sequence::CombineControllers( NiAVObject *object, unsigned int &firstIndex, unsigned int &secondIndex, Sequence *first, Sequence *second ) {
	// AnimOnly.exe 0x48E935 (NiKeyframeManager.cpp)
	bool firstMatch = false;
	bool secondMatch = false;
	bool more = false;
	const char *firstName;
	const char *secondName;

	if ( firstIndex != first->GetCount() ) {
		firstName = first->GetObjectName( firstIndex );
		firstMatch = !strcmp( object->GetName(), firstName ) && strlen( object->GetName() ) == strlen( firstName );
		more = true;
	}
	if ( secondIndex != second->GetCount() ) {
		secondName = second->GetObjectName( secondIndex );
		secondMatch = !strcmp( object->GetName(), secondName ) && strlen( object->GetName() ) == strlen( secondName );
		more = true;
	}

	if ( firstMatch && secondMatch ) {
		assert( false );
	} else if ( firstMatch ) {
		if ( firstIndex == GetTextKeyReference() ) {
			SetTextKeyReference( firstIndex + secondIndex );
		}
		NiKeyframeController *controller = first->GetController( firstIndex++ );
		NiPointer<NiObjectNET> target = controller->GetTarget();
		controller->SetTarget( 0 );
		NiKeyframeController *clone = (NiKeyframeController *)controller->CreateClone();
		controller->SetTarget( target );
		target = 0;
		AddNameControllerPair( firstName, clone );
	} else if ( secondMatch ) {
		NiKeyframeController *controller = second->GetController( secondIndex++ );
		NiPointer<NiObjectNET> target = controller->GetTarget();
		controller->SetTarget( 0 );
		NiKeyframeController *clone = (NiKeyframeController *)controller->CreateClone();
		controller->SetTarget( target );
		target = 0;
		clone->SetPhase( clone->GetPhase() + second->GetOffset() - first->GetOffset() );
		AddNameControllerPair( secondName, clone );
	}

	if ( !more ) {
		return true;
	} else {
		if ( NiIsKindOf( NiNode, object ) ) {
			NiNode *node = (NiNode *)object;
			for ( unsigned int i = 0; i < node->GetChildCount(); i++ ) {
				NiAVObject *child = node->GetAt( i );
				// MATCH-PENDING: R17, the two elses (this one and the one after `return true` above) have no instruction
				// of their own at /O2 or /Od (AnimOnly 0x48E935 reads the same without them); their tuples are what
				// expands the first branch's ~NiPointer<NiObjectNET> DecRefCount inline, as retail does
				if ( CombineControllers( child, firstIndex, secondIndex, first, second ) ) {
					return true;
				} else {
					continue;
				}
			}
		}
		return false;
	}
}

/*
================
NiKeyframeManager::Sequence::PerformAnimation

The ANIMATING step: the sequence at the time plus its offset.
================
*/
// FUNCTION: STBC 0x7A2A80
void NiKeyframeManager::Sequence::PerformAnimation( float time ) {
	UpdateControllers( GetOffset() + time );
}

/*
================
NiKeyframeManager::Sequence::PerformBlend

The BLENDING step. Before the blend's start only this sequence plays, after
the destination's start only the destination; in between this sequence is
held at its start and the destination is weighted in by the fraction of the
blend that has passed.
================
*/
// FUNCTION: STBC 0x7A2AA0
void NiKeyframeManager::Sequence::PerformBlend( float time ) {
	float start = endPointTime;
	Sequence *destination = partnerSequence;
	float end = destination->endPointTime;

	if ( time < start ) {
		PerformAnimation( time );
		return;
	}
	if ( time > end ) {
		destination->PerformAnimation( time );
		return;
	}
	UpdateControllers( GetOffset() + start );
	destination->BlendControllers( destination->GetOffset() + end, ( time - start ) / ( end - start ) );
}

/*
================
NiKeyframeManager::Sequence::PerformMorph

The MORPHING step. Before the morph's start only this sequence plays, after
the destination's start only the destination; in between the destination
runs at its own time, this sequence follows at the matching time, and the
destination is weighted in by the fraction of the morph that has passed.
================
*/
// FUNCTION: STBC 0x7A2B40
void NiKeyframeManager::Sequence::PerformMorph( float time ) {
	float start = endPointTime;
	Sequence *destination = partnerSequence;
	float end = destination->endPointTime;

	if ( time < start ) {
		PerformAnimation( time );
		return;
	}
	if ( time > end ) {
		destination->PerformAnimation( time );
		return;
	}
	float destinationTime = destination->GetOffset() + time;
	float sourceTime = FindCorrespondingMorphFrame( destination, destinationTime );
	UpdateControllers( sourceTime );
	destination->BlendControllers( destinationTime, ( time - start ) / ( end - start ) );
}

/*
================
NiKeyframeManager::Sequence::FindCorrespondingMorphFrame

The time of this sequence that matches the destination's time. The
destination's "morph:" keys around its time give how far it is between two
of them; the keys of this sequence with the same names, and the same
fraction between them, give the time. A key past the end of the destination's
morph keys wraps to its first. As the debug copy has it (AnimOnly.exe
0x48EEAC, NiKeyframeManager.cpp).
================
*/
// FUNCTION: STBC 0x7A2BF0
float NiKeyframeManager::Sequence::FindCorrespondingMorphFrame( Sequence *destination, float time ) {
	NiKeyframeController *reference = destination->GetReferenceController();
	float destinationTime = reference->ComputeScaledTime( time );

	NiTextKeyExtraData *textKeyData = destination->GetTextKeys();
	unsigned int i, numKeys;
	NiTextKey *keys = textKeyData->GetKeys( numKeys );
	NiTextKey *firstMorph = 0;
	NiTextKey *before = 0;
	NiTextKey *after = 0;
	NiTextKey *lastMorph = 0;
	for ( i = 0; i < numKeys; i++ ) {
		if ( !strncmp( keys[i].GetText(), MORPH_PREFIX, 6 ) ) {
			lastMorph = &keys[i];
			if ( !firstMorph ) {
				firstMorph = lastMorph;
			}
			if ( keys[i].GetTime() < destinationTime ) {
				before = lastMorph;
			} else if ( !after ) {
				after = lastMorph;
			}
		}
	}

	// BUG: a destination without "morph:" keys leaves before null and reads it
	float fraction;
	if ( !after || !before ) {
		if ( !after ) {
			float beforeTime = before->GetTime();
			float afterTime = reference->GetEndKeyTime() - reference->GetBeginKeyTime() + firstMorph->GetTime();
			fraction = ( destinationTime - beforeTime ) / ( afterTime - beforeTime );
			after = firstMorph;
		} else {
			float beforeTime = reference->GetBeginKeyTime() - reference->GetEndKeyTime() + lastMorph->GetTime();
			float afterTime = after->GetTime();
			fraction = ( destinationTime - beforeTime ) / ( afterTime - beforeTime );
			before = lastMorph;
		}
	} else {
		float beforeTime = before->GetTime();
		float afterTime = after->GetTime();
		fraction = ( destinationTime - beforeTime ) / ( afterTime - beforeTime );
	}

	textKeyData = GetTextKeys();
	assert( textKeyData );
	keys = textKeyData->GetKeys( numKeys );
	bool beforeFound = before == 0;
	bool afterFound = after == 0;
	NiTextKey *sourceBefore;
	NiTextKey *sourceAfter;
	for ( i = 0; i < numKeys; i++ ) {
		if ( beforeFound && afterFound ) {
			break;
		}
		if ( !beforeFound && !strcmp( keys[i].GetText(), before->GetText() ) ) {
			sourceBefore = &keys[i];
			beforeFound = true;
		}
		if ( !afterFound && !strcmp( keys[i].GetText(), after->GetText() ) ) {
			sourceAfter = &keys[i];
			afterFound = true;
		}
	}

	float afterTime = sourceAfter->GetTime();
	float beforeTime = sourceBefore->GetTime();
	if ( beforeTime > afterTime ) {
		afterTime += GetReferenceController()->GetEndKeyTime() - GetReferenceController()->GetBeginKeyTime();
	}
	return ( afterTime - beforeTime ) * fraction + beforeTime;
}

/*
================
NiKeyframeManager::Sequence::UpdateControllers

Runs every controller that has keys once at the time.
================
*/
// FUNCTION: STBC 0x7A2E30
void NiKeyframeManager::Sequence::UpdateControllers( float time ) {
	for ( unsigned int i = 0; i < controllers.GetSize(); i++ ) {
		NiKeyframeController *controller = controllers.GetAt( i );
		if ( controller->GetData() ) {
			controller->Start( -NI_INFINITY );
			controller->Update( time );
			controller->Stop();
		}
	}
}

/*
================
NiKeyframeManager::Sequence::BlendControllers

Runs every controller that has keys once at the time and weights the
transform it sets against the one its target had before: the translation
and the scale linearly, the rotation by slerp along the shorter arc. A
controller whose counterpart in the sequence being blended from has no keys
sets the transform outright.
================
*/
// FUNCTION: STBC 0x7A2EC0
void NiKeyframeManager::Sequence::BlendControllers( float time, float weight ) {
	float otherWeight = 1.0f - weight;
	for ( unsigned int i = 0; i < controllers.GetSize(); i++ ) {
		NiKeyframeController *controller = controllers.GetAt( i );
		if ( controller->GetData() ) {
			if ( !partnerSequence->controllers.GetAt( i )->GetData() ) {
				controller->Start( -NI_INFINITY );
				controller->Update( time );
				controller->Stop();
			} else {
				NiAVObject *target = NiDynamicCast( NiAVObject, controller->target );

				NiPoint3 translate = target->GetTranslate();
				NiQuaternion rotate;
				target->GetRotate( rotate );
				float scale = target->GetScale();

				controller->Start( -NI_INFINITY );
				controller->Update( time );
				controller->Stop();

				NiPoint3 newTranslate = target->GetTranslate();
				NiQuaternion newRotate;
				target->GetRotate( newRotate );
				float newScale = target->GetScale();

				NiPoint3 blendedTranslate = translate * otherWeight + newTranslate * weight;
				if ( NiQuaternion::Dot( rotate, newRotate ) < 0.0f ) {
					rotate = -rotate;
				}
				NiQuaternion blendedRotate = NiQuaternion::Slerp( weight, rotate, newRotate );
				float blendedScale = scale * otherWeight + newScale * weight;

				target->SetTranslate( blendedTranslate );
				target->SetRotate( blendedRotate );
				if ( blendedScale > 0.0f ) {
					target->SetScale( blendedScale );
				} else {
					target->SetScale( -blendedScale );
				}
			}
		}
	}
}

/*
================
NiKeyframeManager::NiKeyframeManager

Takes the target's controllers' head, out of its list first if the target
has controllers.
================
*/
// FUNCTION: STBC 0x7A3150
NiKeyframeManager::NiKeyframeManager( NiAVObject *target_ ) {
	if ( target_->GetControllers() ) {
		target_->RemoveController( this );
	}
	target_->PrependController( this );
	target = target_;
}

/*
================
NiKeyframeManager::~NiKeyframeManager

Destroys every sequence.
================
*/
// FUNCTION: STBC 0x7A3200
NiKeyframeManager::~NiKeyframeManager() {
	NiTMapIterator pos = sequences.GetFirstPos();
	while ( pos ) {
		const char *name;
		Sequence *sequence;
		sequences.GetNext( pos, name, sequence );
		delete sequence;
	}
}

/*
================
NiKeyframeManager::Add

Loads the sequence at index of the file under name and adds it.
================
*/
// FUNCTION: STBC 0x7A3360 ?Add@NiKeyframeManager@@QAEXPBD0I@Z
void NiKeyframeManager::Add( const char *file, const char *name, unsigned int index ) {
	Sequence *sequence = Sequence::Load( file, name, index );
	if ( sequence ) {
		Add( sequence );
	}
}

/*
================
NiKeyframeManager::Add

Adds the sequence under its name unless another manager already owns it.
================
*/
// FUNCTION: STBC 0x7A3390 ?Add@NiKeyframeManager@@QAEXPAVSequence@1@@Z
void NiKeyframeManager::Add( Sequence *sequence ) {
	if ( !sequence->manager ) {
		sequence->manager = this;
		sequences.SetAt( sequence->name, sequence );
	}
}

/*
================
NiKeyframeManager::Remove

Drops the sequence of that name from the map, without deleting it.
================
*/
// FUNCTION: STBC 0x7A3430 ?Remove@NiKeyframeManager@@QAE_NPBD@Z
bool NiKeyframeManager::Remove( const char *name ) {
	Sequence *sequence;
	sequences.GetAt( name, sequence );
	// BUG: a name not in the map leaves sequence unset; and SetOwner only
	// sets a manager where there is none, so the sequence keeps this one
	sequence->SetOwner( 0 );
	return sequences.RemoveAt( name );
}

/*
================
NiKeyframeManager::Remove

Drops the sequence from the map, without deleting it.
================
*/
// FUNCTION: STBC 0x7A3510 ?Remove@NiKeyframeManager@@QAE_NPAVSequence@1@@Z
bool NiKeyframeManager::Remove( Sequence *sequence ) {
	// BUG: SetOwner only sets a manager where there is none, so the
	// sequence keeps this one
	sequence->SetOwner( 0 );
	return sequences.RemoveAt( sequence->name );
}

/*
================
NiKeyframeManager::RemoveAll

Drops every sequence from the map, without deleting them.
================
*/
// FUNCTION: STBC 0x7A35C0
void NiKeyframeManager::RemoveAll() {
	NiTMapIterator pos = sequences.GetFirstPos();
	while ( pos ) {
		const char *name;
		Sequence *sequence;
		sequences.GetNext( pos, name, sequence );
		// BUG: as in Remove, the sequence keeps this manager
		sequence->SetOwner( 0 );
		sequences.RemoveAt( name );
	}
}

/*
================
NiKeyframeManager::Activate

Starts the sequence of that name animating.
================
*/
// FUNCTION: STBC 0x7A36E0 ?Activate@NiKeyframeManager@@QAE_NPBD@Z
bool NiKeyframeManager::Activate( const char *name ) {
	Sequence *sequence;
	if ( !sequences.GetAt( name, sequence ) || !sequence ) {
		return false;
	}
	return Activate( sequence );
}

/*
================
NiKeyframeManager::Activate

Binds the sequence's controllers and starts it animating.
================
*/
// FUNCTION: STBC 0x7A3740 ?Activate@NiKeyframeManager@@QAE_NPAVSequence@1@@Z
bool NiKeyframeManager::Activate( Sequence *sequence ) {
	if ( sequence->Activate() ) {
		sequence->state = Sequence::ANIMATING;
		return true;
	}
	return false;
}

/*
================
NiKeyframeManager::BlendActivate

Blends from the sequence of the first name to that of the second.
================
*/
// FUNCTION: STBC 0x7A3770 ?BlendActivate@NiKeyframeManager@@QAE_NPBD00MM@Z
bool NiKeyframeManager::BlendActivate( const char *name, const char *destinationName, const char *textKey, float start, float end ) {
	Sequence *sequence = 0;
	Sequence *destination = 0;
	sequences.GetAt( name, sequence );
	sequences.GetAt( destinationName, destination );
	if ( !sequence || !destination ) {
		return false;
	}
	return BlendActivate( sequence, destination, textKey, start, end );
}

/*
================
NiKeyframeManager::BlendActivate

Starts a blend from the sequence to the destination, both inactive: the
sequence blends from start, and the destination plays from its text key
of that name (or its start) once the blend reaches end.
================
*/
// FUNCTION: STBC 0x7A3830 ?BlendActivate@NiKeyframeManager@@QAE_NPAVSequence@1@0PBDMM@Z
bool NiKeyframeManager::BlendActivate( Sequence *sequence, Sequence *destination, const char *textKey, float start, float end ) {
	assert( end > start );
	if ( sequence->GetState() != Sequence::INACTIVE || destination->GetState() != Sequence::INACTIVE ) {
		NiOutputDebugString( "Attempting to blend a sequence that's already animating\n" );
		return false;
	}
	if ( !destination->Activate() || !sequence->Activate() ) {
		NiOutputDebugString( "Cannot activate a blending sequence\n" );
		return false;
	}

	sequence->SetPartnerSequence( destination );
	destination->SetPartnerSequence( sequence );
	float keyTime = 0.0f;
	if ( textKey ) {
		NiTextKeyExtraData *extraData = destination->GetTextKeys();
		if ( extraData ) {
			unsigned int numTextKeys;	// (name invented; fits the /Od frame order)
			NiTextKey *keys = extraData->GetKeys( numTextKeys );
			for ( unsigned int i = 0; i < numTextKeys; i++ ) {
				if ( !strcmp( keys[i].GetText(), textKey ) ) {
					keyTime = keys[i].GetTime();
					NiKeyframeController *controller = destination->GetReferenceController();
					keyTime -= controller->GetPhase();
					keyTime /= controller->GetFrequency();
					break;
				}
			}
		}
	}
	sequence->SetAnimationEndPoint( start );
	sequence->SetState( Sequence::BLENDING );
	destination->SetAnimationEndPoint( end );
	destination->SetOffset( keyTime - end );
	destination->SetState( Sequence::BLEND_DESTINATION );
	return true;
}

/*
================
NiKeyframeManager::MorphActivate

Morphs from the sequence of the first name to that of the second.
================
*/
// FUNCTION: STBC 0x7A3970 ?MorphActivate@NiKeyframeManager@@QAE_NPBD0MM@Z
bool NiKeyframeManager::MorphActivate( const char *name, const char *destinationName, float start, float end ) {
	Sequence *sequence = 0;
	Sequence *destinationSequence = 0;	// (name invented; fits the /Od frame order)
	sequences.GetAt( name, sequence );
	sequences.GetAt( destinationName, destinationSequence );
	if ( sequence && destinationSequence ) {
		return MorphActivate( sequence, destinationSequence, start, end );
	}
	return false;
}

/*
================
NiKeyframeManager::MorphActivate

Starts a morph from the sequence to the destination, both inactive: the
destination starts at its time matching the sequence's at start.
================
*/
// FUNCTION: STBC 0x7A3A30 ?MorphActivate@NiKeyframeManager@@QAE_NPAVSequence@1@0MM@Z
bool NiKeyframeManager::MorphActivate( Sequence *sequence, Sequence *destination, float start, float end ) {
	assert( end > start );
	if ( sequence->GetState() != Sequence::INACTIVE || destination->GetState() != Sequence::INACTIVE ) {
		NiOutputDebugString( "Attempting to morph a sequence that's already animating\n" );
		return false;
	}
	if ( !destination->Activate() || !sequence->Activate() ) {
		NiOutputDebugString( "Cannot activate a blending sequence\n" );
		return false;
	}

	sequence->SetPartnerSequence( destination );
	destination->SetPartnerSequence( sequence );
	float time = destination->FindCorrespondingMorphFrame( sequence, sequence->GetOffset() + start );
	NiKeyframeController *controller = destination->GetReferenceController();	// (name invented; fits the /Od frame order)
	time -= controller->GetPhase();
	time /= controller->GetFrequency();
	sequence->SetAnimationEndPoint( start );
	sequence->SetState( Sequence::MORPHING );
	destination->SetAnimationEndPoint( end );
	destination->SetOffset( time - start );
	destination->SetState( Sequence::MORPH_DESTINATION );
	return true;
}

/*
================
NiKeyframeManager::Deactivate

Stops the sequence of that name.
================
*/
// FUNCTION: STBC 0x7A3AF0 ?Deactivate@NiKeyframeManager@@QAE_NPBD@Z
bool NiKeyframeManager::Deactivate( const char *name ) {
	Sequence *sequence = 0;
	sequences.GetAt( name, sequence );
	if ( sequence ) {
		return Deactivate( sequence );
	}
	return false;
}

/*
================
NiKeyframeManager::Deactivate

Lets the sequence's controllers go and makes it inactive.
================
*/
// FUNCTION: STBC 0x7A3B50 ?Deactivate@NiKeyframeManager@@QAE_NPAVSequence@1@@Z
bool NiKeyframeManager::Deactivate( Sequence *sequence ) {
	if ( sequence->Deactivate() ) {
		sequence->SetState( Sequence::INACTIVE );
		return true;
	}
	return false;
}

/*
================
NiKeyframeManager::BlendDeactivate

Stops the blend between the sequences of those names.
================
*/
// FUNCTION: STBC 0x7A3B80 ?BlendDeactivate@NiKeyframeManager@@QAE_NPBD0@Z
bool NiKeyframeManager::BlendDeactivate( const char *name, const char *destinationName ) {
	Sequence *sequence = 0;
	Sequence *destinationSequence = 0;	// (name invented; fits the /Od frame order)
	sequences.GetAt( name, sequence );
	sequences.GetAt( destinationName, destinationSequence );
	if ( sequence && destinationSequence ) {
		return BlendDeactivate( sequence, destinationSequence );
	}
	return false;
}

/*
================
NiKeyframeManager::BlendDeactivate

Lets both sequences' controllers go, the destination's first, and makes
both inactive.
================
*/
// FUNCTION: STBC 0x7A3C30 ?BlendDeactivate@NiKeyframeManager@@QAE_NPAVSequence@1@0@Z
bool NiKeyframeManager::BlendDeactivate( Sequence *sequence, Sequence *destination ) {
	if ( !destination->Deactivate() || !sequence->Deactivate() ) {
		NiOutputDebugString( "Cannot deactivate a blending sequence\n" );
		return false;
	}
	sequence->SetState( Sequence::INACTIVE );
	destination->SetState( Sequence::INACTIVE );
	sequence->SetPartnerSequence( 0 );
	destination->SetPartnerSequence( 0 );
	return true;
}

/*
================
NiKeyframeManager::MorphDeactivate

Stops the morph between the sequences of those names.
================
*/
// FUNCTION: STBC 0x7A3C80 ?MorphDeactivate@NiKeyframeManager@@QAE_NPBD0@Z
bool NiKeyframeManager::MorphDeactivate( const char *name, const char *destinationName ) {
	Sequence *sequence = 0;
	Sequence *destinationSequence = 0;	// (name invented; fits the /Od frame order)
	sequences.GetAt( name, sequence );
	sequences.GetAt( destinationName, destinationSequence );
	if ( sequence && destinationSequence ) {
		return MorphDeactivate( sequence, destinationSequence );
	}
	return false;
}

/*
================
NiKeyframeManager::MorphDeactivate

As BlendDeactivate, for a morph.
================
*/
// FUNCTION: STBC 0x7A3D30 ?MorphDeactivate@NiKeyframeManager@@QAE_NPAVSequence@1@0@Z
bool NiKeyframeManager::MorphDeactivate( Sequence *sequence, Sequence *destination ) {
	if ( !destination->Deactivate() || !sequence->Deactivate() ) {
		NiOutputDebugString( "Cannot deactivate a morphing sequence\n" );
		return false;
	}
	sequence->SetState( Sequence::INACTIVE );
	destination->SetState( Sequence::INACTIVE );
	sequence->SetPartnerSequence( 0 );
	destination->SetPartnerSequence( 0 );
	return true;
}

/*
================
NiKeyframeManager::DeactivateAll

Stops every sequence; false when any of them could not let its
controllers go.
================
*/
// FUNCTION: STBC 0x7A3D80
bool NiKeyframeManager::DeactivateAll() {
	bool result = true;
	const char *name;
	Sequence *pSequence;	// (name invented; fits the /Od frame order)
	NiTMapIterator pos = sequences.GetFirstPos();
	while ( pos ) {
		sequences.GetNext( pos, name, pSequence );
		result = pSequence->Deactivate() & result;
		pSequence->SetState( Sequence::INACTIVE );
	}
	return result;
}

/*
================
NiKeyframeManager::Update

Steps every sequence by its state.
================
*/
// FUNCTION: STBC 0x7A3E10
void NiKeyframeManager::Update( float time ) {
	const char *name;
	Sequence *pSequence;	// (name invented; fits the /Od frame order)
	NiTMapIterator pos = sequences.GetFirstPos();
	while ( pos ) {
		sequences.GetNext( pos, name, pSequence );
		switch ( pSequence->GetState() ) {
		case Sequence::ANIMATING:
			pSequence->PerformAnimation( time );
			break;
		case Sequence::BLENDING:
			pSequence->PerformBlend( time );
			break;
		case Sequence::MORPHING:
			pSequence->PerformMorph( time );
			break;
		}
	}
}

/*
================
NiKeyframeManager::CreateClone

The clone takes the controller's members, not the sequences.
================
*/
// FUNCTION: STBC 0x7A3EB0
NiObject *NiKeyframeManager::CreateClone() {
	NiKeyframeManager *clone = new NiKeyframeManager;
	CopyMembers( clone );
	return clone;
}

/*
================
NiKeyframeManager::CopyMembers
================
*/
// FUNCTION: STBC 0x7A3F60
void NiKeyframeManager::CopyMembers( NiKeyframeManager *dest ) {
	NiTimeController::CopyMembers( dest );
}

/*
================
NiKeyframeManager::ProcessClone
================
*/
// FUNCTION: STBC 0x7A3F70
void NiKeyframeManager::ProcessClone( NiObject *clone ) {
	assert( NiIsKindOf( NiKeyframeManager, clone ) );
	NiTimeController::ProcessClone( clone );
}

/*
================
NiKeyframeManager::CreateFromStream
================
*/
// FUNCTION: STBC 0x7A3F80
void NiKeyframeManager::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiKeyframeManager *manager = new NiKeyframeManager;
	stream.SetLoadRecord( new NiKeyframeManager::LinkRecord );
	manager->LoadBinary( stream );
	object = manager;
}

/*
================
NiKeyframeManager::LoadBinary

Each sequence is its name and a flag. A sequence kept in a file of its own
is the file name and the sequence's index in it. Any other is saved whole:
its 0x40 value, the link ID of its text keys, and the node name and link ID
of each controller, all for LinkObject.
================
*/
// FUNCTION: STBC 0x7A41B0
void NiKeyframeManager::LoadBinary( NiStream &stream ) {
	NiTimeController::LoadBinary( stream );

	NiKeyframeManager::LinkRecord *record = (NiKeyframeManager::LinkRecord *)stream.GetLoadRecord();
	unsigned int sequenceCount;	// (name invented; fits the /Od frame order)
	NiStreamLoadBinary( stream, sequenceCount );
	while ( sequenceCount-- ) {
		char *name = 0;
		stream.LoadCString( name );
		bool inFile;
		NiStreamLoadBinary( stream, inFile );
		if ( inFile ) {
			char *file = 0;
			stream.LoadCString( file );
			unsigned int index;
			NiStreamLoadBinary( stream, index );
			Add( file, name, index );
			delete [] name;
			delete [] file;
		} else {
			record->sequenceNames.Add( name );
			long value;
			NiStreamLoadBinary( stream, value );
			record->sequenceValues.Add( value );
			NiTextKeyExtraData *textKeysRef;	// (name invented; fits the /Od frame order)
			NiStreamLoadBinary( stream, textKeysRef );
			record->textKeyLinkIDs.Add( textKeysRef );
			long numControllers;
			NiStreamLoadBinary( stream, numControllers );
			record->controllerCounts.Add( numControllers );
			while ( numControllers-- ) {
				char *nodeName = 0;
				stream.LoadCString( nodeName );
				record->controllerNames.Add( nodeName );
				NiKeyframeController *controllerID;	// (name invented; fits the /Od frame order)
				NiStreamLoadBinary( stream, controllerID );
				record->controllerLinkIDs.Add( controllerID );
			}
		}
	}
}

/*
================
NiKeyframeManager::LinkObject

Builds the sequences LoadBinary recorded: each one is named, takes its 0x40
value and text keys, and gets its controllers from the node names and link
IDs in sequence order.
================
*/
// FUNCTION: STBC 0x7A4480
void NiKeyframeManager::LinkObject( NiStream &stream ) {
	NiTimeController::LinkObject( stream );

	NiKeyframeManager::LinkRecord *record = (NiKeyframeManager::LinkRecord *)stream.GetLoadRecord();
	unsigned int numSequences = record->controllerCounts.GetSize();
	unsigned int i, controllerIndex;
	for ( i = 0, controllerIndex = 0; i < numSequences; i++ ) {
		char *name = record->sequenceNames.GetAt( i );
		Sequence *sequence = new Sequence( name, 12, 12 );
		delete [] name;
		sequence->SetTextKeyReference( record->sequenceValues.GetAt( i ) );
		NiTextKeyExtraData *textKeysRef = record->textKeyLinkIDs.GetAt( i );
		NiTextKeyExtraData *textKeys = (NiTextKeyExtraData *)stream.GetObjectFromLinkID( (unsigned int)textKeysRef );
		sequence->SetTextKeys( textKeys );
		long numControllers = record->controllerCounts.GetAt( i );
		while ( numControllers-- ) {
			// AnimOnly.exe's copy (0x490284) reads GetAt( controllerIndex ) and then
			// GetAt( controllerIndex++ ); retail scales one index for both reads,
			// which only this shared k gives (that spelling: 99.2). The debug copy's
			// two reads are exact only with NiPointer::operator=( T * ) taking the
			// reference through the member (see NiPointer.h)
			unsigned int k = controllerIndex++;
			char *nodeName = record->controllerNames.GetAt( k );
			NiKeyframeController *controllerID = record->controllerLinkIDs.GetAt( k );
			NiKeyframeController *controller = (NiKeyframeController *)stream.GetObjectFromLinkID( (unsigned int)controllerID );
			sequence->AddNameControllerPair( nodeName, controller );
			delete [] nodeName;
		}
		Add( sequence );
	}
}

/*
================
NiKeyframeManager::RegisterStreamables

Registers each sequence's text keys and controllers, unless the sequences
are saved as references to their files.
================
*/
// FUNCTION: STBC 0x7A45D0
bool NiKeyframeManager::RegisterStreamables( NiStream &stream ) {
	if ( !NiTimeController::RegisterStreamables( stream ) ) {
		return false;
	}
	if ( !saveFileReferences ) {
		const char *name;
		Sequence *pSequence;	// (name invented; fits the /Od frame order)
		NiTMapIterator pos = sequences.GetFirstPos();
		while ( pos ) {
			sequences.GetNext( pos, name, pSequence );
			NiTextKeyExtraData *textKeyData = pSequence->GetTextKeys();	// (name invented; fits the /Od frame order)
			if ( textKeyData ) {
				textKeyData->RegisterStreamables( stream );
			}
			for ( unsigned int i = 0; i < pSequence->GetCount(); i++ ) {
				pSequence->GetController( i )->RegisterStreamables( stream );
			}
		}
	}
	return true;
}

/*
================
NiKeyframeManager::SaveBinary

Each sequence is its name and a flag. A sequence that came from a file is
saved as the file name and its index when references are saved; any other
is saved whole.
The file name is read into a local before the reference flag is tested,
as the SDK's debug NetImmerse 3.1 does (AnimOnly.exe 0x490564).
================
*/
// FUNCTION: STBC 0x7A4730
void NiKeyframeManager::SaveBinary( NiStream &stream ) {
	NiTimeController::SaveBinary( stream );

	unsigned int entryCount = sequences.GetCount();	// (name invented; fits the /Od frame order)
	NiStreamSaveBinary( stream, entryCount );

	const char *name;
	Sequence *pSequence;	// (name invented; fits the /Od frame order)
	NiTMapIterator pos = sequences.GetFirstPos();
	while ( pos ) {
		sequences.GetNext( pos, name, pSequence );
		stream.SaveCString( name );
		const char *filename = pSequence->GetSequenceFileName();
		if ( saveFileReferences && filename ) {
			NiStreamSaveBinary( stream, true );
			stream.SaveCString( pSequence->GetSequenceFileName() );
			NiStreamSaveBinary( stream, pSequence->GetSequenceFileNum() );
		} else {
			NiStreamSaveBinary( stream, false );
			NiStreamSaveBinary( stream, pSequence->GetTextKeyReference() );
			NiStreamSaveBinary( stream, pSequence->GetTextKeys() );
			unsigned int numControllers = pSequence->GetCount();
			NiStreamSaveBinary( stream, numControllers );
			for ( unsigned int i = 0; i < numControllers; i++ ) {
				stream.SaveCString( pSequence->GetObjectName( i ) );
				NiStreamSaveBinary( stream, pSequence->GetController( i ) );
			}
		}
	}
}

/*
================
NiKeyframeManager::IsEqual

The sequences are compared in map order: by name, then either by file and
index, or by text keys and, per controller, node name and controller.
================
*/
// FUNCTION: STBC 0x7A4930
bool NiKeyframeManager::IsEqual( NiObject *object ) {
	if ( !NiTimeController::IsEqual( object ) ) {
		return false;
	}

	NiKeyframeManager *manager = (NiKeyframeManager *)object;
	if ( GetQuantity() != manager->GetQuantity() ) {
		return false;
	}

	NiTStringMap<Sequence *> *otherSequences = manager->GetMap();
	NiTMapIterator pos = sequences.GetFirstPos();
	NiTMapIterator otherPos = otherSequences->GetFirstPos();
	while ( pos && otherPos ) {
		const char *name;
		Sequence *sequence;
		sequences.GetNext( pos, name, sequence );
		const char *otherName;
		Sequence *otherSequence;
		otherSequences->GetNext( otherPos, otherName, otherSequence );
		if ( strcmp( name, otherName ) != 0 ) {
			return false;
		}
		const char *filename = sequence->GetSequenceFileName();
		const char *otherFilename = otherSequence->GetSequenceFileName();
		if ( filename && otherFilename ) {
			if ( strcmp( filename, otherFilename ) != 0 ) {
				return false;
			}
			if ( sequence->GetSequenceFileNum() != otherSequence->GetSequenceFileNum() ) {
				return false;
			}
		} else {
			NiTextKeyExtraData *textKeys = sequence->GetTextKeys();
			NiTextKeyExtraData *otherTextKeys = otherSequence->GetTextKeys();
			if ( ( textKeys && !otherTextKeys ) || ( !textKeys && otherTextKeys ) ) {
				return false;
			}
			if ( textKeys && !textKeys->IsEqual( otherTextKeys ) ) {
				return false;
			}
			unsigned int numControllers = sequence->GetCount();
			if ( numControllers != otherSequence->GetCount() ) {
				return false;
			}
			for ( unsigned int i = 0; i < numControllers; i++ ) {
				if ( strcmp( sequence->GetObjectName( i ), otherSequence->GetObjectName( i ) ) != 0 ) {
					return false;
				}
				if ( !sequence->GetController( i )->IsEqual( otherSequence->GetController( i ) ) ) {
					return false;
				}
			}
		}
	}
	if ( pos || otherPos ) {
		return false;
	}
	return true;
}
