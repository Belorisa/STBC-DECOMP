/*
===============================================================================

	TGAnimationEntry.cpp

===============================================================================
*/

#include <iostream>
#include <new>
#include <string.h>

#include "TGAnimationEntry.h"
#include "TGNodeAnimation.h"
#include "TGAnimBlender.h"
#include "TGModelManager.h"
#include "NiKeyframeController.h"
#include "NiVisController.h"
#include "renderer/NiImage.h"
#include "NiNode.h"
#include "NiStream.h"
#include "NiMath.h"
#include "TGAnimTrack.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006cc7e0 _$E201
// FUNCTION: STBC 0x006cc800 _$E200

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006cc940 _$E158
// FUNCTION: STBC 0x006cc950 _$E157

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006cc5b0 _$E36
// FUNCTION: STBC 0x006cc5c0 _$E33
// FUNCTION: STBC 0x006cc5d0 _$E35
// FUNCTION: STBC 0x006cc5e0 _$E34
// FUNCTION: STBC 0x006cc5f0 _$E42
// FUNCTION: STBC 0x006cc600 _$E39
// FUNCTION: STBC 0x006cc610 _$E41
// FUNCTION: STBC 0x006cc620 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006cc6e0 _$E84
// FUNCTION: STBC 0x006cc6f0 _$E83
// FUNCTION: STBC 0x006cc700 _$E98
// FUNCTION: STBC 0x006cc710 _$E97
// FUNCTION: STBC 0x006cc7b0 _$E107
// FUNCTION: STBC 0x006cc7c0 _$E106
// FUNCTION: STBC 0x006cc810 _$E116
// FUNCTION: STBC 0x006cc820 _$E115
// FUNCTION: STBC 0x006cc830 _$E120
// FUNCTION: STBC 0x006cc840 _$E119
// FUNCTION: STBC 0x006cc880 _$E124
// FUNCTION: STBC 0x006cc890 _$E123
// FUNCTION: STBC 0x006cc8a0 _$E128
// FUNCTION: STBC 0x006cc8b0 _$E127
// FUNCTION: STBC 0x006cc8c0 _$E141
// FUNCTION: STBC 0x006cc8d0 _$E140
// FUNCTION: STBC 0x006cc8e0 _$E145
// FUNCTION: STBC 0x006cc8f0 _$E144
// FUNCTION: STBC 0x006cc900 _$E149
// FUNCTION: STBC 0x006cc910 _$E148
// FUNCTION: STBC 0x006cc920 _$E153
// FUNCTION: STBC 0x006cc930 _$E152
// FUNCTION: STBC 0x006cc960 _$E162
// FUNCTION: STBC 0x006cc970 _$E161
// FUNCTION: STBC 0x006cc980 _$E168
// FUNCTION: STBC 0x006cc990 _$E167
// FUNCTION: STBC 0x006cc9a0 _$E172
// FUNCTION: STBC 0x006cc9b0 _$E171
// FUNCTION: STBC 0x006cc9c0 _$E179
// FUNCTION: STBC 0x006cc9d0 _$E178
// FUNCTION: STBC 0x006cc9e0 _$E193
// FUNCTION: STBC 0x006cc9f0 _$E192

/*
================
TGAnimationEntry::TGAnimationEntry

An entry without a name. Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x006ca860 ??0TGAnimationEntry@@QAE@XZ
TGAnimationEntry::TGAnimationEntry( void ) {
	name = NULL;
	special = false;
	movesPelvis = false;
}

/*
================
TGAnimationEntry::TGAnimationEntry

Keeps a copy of the name; no nodes yet.
================
*/
// FUNCTION: STBC 0x006ca880 ??0TGAnimationEntry@@QAE@PAD@Z
TGAnimationEntry::TGAnimationEntry( char *name_ ) {
	if ( name_ != NULL ) {
		name = new char[strlen( name_ ) + 1];
		strcpy( name, name_ );
	}
	special = false;
}

/*
================
TGAnimationEntry::~TGAnimationEntry
================
*/
// FUNCTION: STBC 0x006ca930 ??1TGAnimationEntry@@QAE@XZ
TGAnimationEntry::~TGAnimationEntry( void ) {
	if ( name != NULL ) {
		delete name;
	}
}

/*
================
TGAnimationEntry::Load

Reads the animation file and takes the animation of its first top-level
object. A file whose name starts with '_' is a special animation. The
file's shared objects come from the model manager's map.
================
*/
// FUNCTION: STBC 0x006ca9b0 ?Load@TGAnimationEntry@@QAEHPAD@Z
int TGAnimationEntry::Load( char *file ) {
	NiPointer<NiNode> root;
	NiStream stream;
	int i;

	for ( i = strlen( file ) - 1; i >= 0 && file[i] != '\\' && file[i] != '/'; i-- ) {
	}
	if ( file[i + 1] == '_' ) {
		special = true;
	}
	stream.SetImagePalette( &g_kModelManager.sharedImages );
	if ( !stream.Load( file ) ) {
		return 0;
	}
	NiObject *object = stream.GetObjectAt( 0 );
	if ( NiIsKindOf( NiNode, object ) ) {
		root = (NiNode *)object;
	}
	LoadFromNode( root );
	return 1;
}

/*
================
TGAnimationEntry::LoadFromNode
================
*/
// FUNCTION: STBC 0x006caae0 ?LoadFromNode@TGAnimationEntry@@QAEHPAVNiNode@@@Z
int TGAnimationEntry::LoadFromNode( NiNode *node ) {
	AddNode( node );
	UpdateLength();
	return 1;
}

/*
================
TGAnimationEntry::AddNode

Copies the object's keyframe keys and visibility keys into a new
TGNodeAnimation under the object's name, with the object's transform, and
does the same for each child of a node. A node whose position keys are
copied and that is named "Bip01" makes the animation move the pelvis.
================
*/
// FUNCTION: STBC 0x006cab00 ?AddNode@TGAnimationEntry@@QAEXPAVNiAVObject@@@Z
// PARKED: declaration count: moved by <windows.h> in NiSystem.h; source unchanged since it was exact
void TGAnimationEntry::AddNode( NiAVObject *object ) {
	TGNodeAnimation *node = NULL;
	unsigned int i;

	NiKeyframeController *keyframes = FindKeyframeController( object );
	if ( keyframes != NULL ) {
		unsigned int numKeys;
		NiRotKey::KeyType rotKeyType;
		NiRotKey **rotKeys = keyframes->GetRotAnim( numKeys, rotKeyType );
		unsigned int numRotKeys = numKeys;
		NiPosKey::KeyType posKeyType;
		NiPosKey **posKeys = keyframes->GetPosAnim( numKeys, posKeyType );
		unsigned int numPosKeys = numKeys;
		NiFloatKey::KeyType scaleKeyType;
		NiFloatKey **scaleKeys = keyframes->GetScaleAnim( numKeys, scaleKeyType );

		const char *name = object->GetName();
		NiKeyframeData *copy = new NiKeyframeData;
		node = new TGNodeAnimation;
		node->SetKeyframeData( copy );
		node->SetName( name );
		nodes.Insert( node );
		node->rotate = object->GetRotate();
		node->translate = object->GetTranslate();
		node->scale = object->GetScale();

		if ( rotKeys != NULL ) {
			NiRotKey::CopyFunction copyKey = NiRotKey::GetCopyFunction( rotKeyType );
			NiRotKey **keys = new NiRotKey *[numRotKeys];
			for ( i = 0; i < numRotKeys; i++ ) {
				keys[i] = copyKey( rotKeys[i] );
			}
			copy->ReplaceRotAnim( keys, numRotKeys, rotKeyType );
		} else {
			copy->ReplaceRotAnim( NULL, 0, NiRotKey::NOINTERP );
		}
		if ( posKeys != NULL ) {
			NiPosKey::CopyFunction copyKey = NiPosKey::GetCopyFunction( posKeyType );
			NiPosKey **keys = new NiPosKey *[numPosKeys];
			for ( i = 0; i < numPosKeys; i++ ) {
				keys[i] = copyKey( posKeys[i] );
			}
			copy->ReplacePosAnim( keys, numPosKeys, posKeyType );
			if ( strcmp( name, "Bip01" ) == 0 ) {
				movesPelvis = true;
			}
		} else {
			copy->ReplacePosAnim( NULL, 0, NiPosKey::NOINTERP );
		}
		if ( scaleKeys != NULL ) {
			NiFloatKey::CopyFunction copyKey = NiFloatKey::GetCopyFunction( scaleKeyType );
			NiFloatKey **keys = new NiFloatKey *[numKeys];
			for ( i = 0; i < numKeys; i++ ) {
				keys[i] = copyKey( scaleKeys[i], 0 );
			}
			copy->ReplaceScaleAnim( keys, numKeys, scaleKeyType );
		} else {
			copy->ReplaceScaleAnim( NULL, 0, NiFloatKey::NOINTERP );
		}
	}

	NiVisController *visibility = FindVisController( object );
	if ( visibility != NULL ) {
		unsigned int numVisKeys;
		NiVisKey **visKeys = visibility->GetVisData( numVisKeys );
		if ( node == NULL ) {
			const char *name = object->GetName();
			node = new TGNodeAnimation;
			node->SetKeyframeData( NULL );	// BUG: redundant: the constructor cleared it
			node->SetName( name );
			nodes.Insert( node );
			node->appCulled = object->GetAppCulled();
		}
		NiVisData *copy = new NiVisData;
		node->SetVisData( copy );
		if ( visKeys != NULL ) {
			NiVisKey **keys = new NiVisKey *[numVisKeys];
			for ( i = 0; i < numVisKeys; i++ ) {
				keys[i] = new NiVisKey;
				keys[i]->time = visKeys[i]->GetTime();
				keys[i]->visible = visKeys[i]->visible;
			}
			copy->ReplaceAnim( keys, numVisKeys );
		} else {
			copy->ReplaceAnim( NULL, 0 );
		}
	}

	if ( object != NULL && object->IsKindOf( &NiNode::rtti ) ) {
		NiNode *parent = (NiNode *)object;
		for ( i = 0; i < parent->GetArrayCount(); i++ ) {
			NiAVObject *child = parent->GetAt( i );
			if ( child != NULL && child->IsKindOf( &NiAVObject::rtti ) ) {
				AddNode( child );
			}
		}
	}
}

/*
================
TGAnimationEntry::UseAnimation

Gives each track of the blender this animation's keys for its node, started
at start - end, and stops the track in the blender's other animations
unless exclusive is set. A track whose node this animation does not move is
stopped and cleared when exclusive is set. Always 1.
================
*/
// FUNCTION: STBC 0x006cb200 ?UseAnimation@TGAnimationEntry@@QAEHPAVTGAnimBlender@@_NMM@Z
int TGAnimationEntry::UseAnimation( TGAnimBlender *blender, bool exclusive, float start, float end ) {
	// MATCH-PENDING: R17, exact only with the track's time and duration set through the invented TGAnimTrack::SetTime and SetDuration, and the length read as a member in the first branch and through GetLength() in the second: that count of inline sites expands SetData's assignment in the first branch and calls DecRefCount (0x40CFE0) in the second, as retail; only the inline budget shows it
	int count = blender->GetTrackCount();
	TGAnimTrack **tracks = blender->GetTracks();
	for ( int i = 0; i < count; i++ ) {
		NiKeyframeController *keyframes = tracks[i]->keyframeController;
		NiVisController *visibility = tracks[i]->visController;
		TGNodeAnimation *node = nodes.GetItem( tracks[i]->name );
		if ( node != NULL ) {
			NiKeyframeData *keyframeData = node->keyframeData;
			NiVisData *visData = node->visData;
			if ( ( keyframeData != NULL && ( keyframeData->GetNumPosKeys() != 0 || keyframeData->GetNumRotKeys() != 0 ) )
				|| ( visData != NULL && visData->GetNumVisKeys() != 0 ) ) {
				if ( !tracks[i]->IsDone() ) {
					if ( keyframes != NULL ) {
						keyframes->Update( start );
					}
					if ( visibility != NULL ) {
						visibility->Update( start );
					}
				}
				float time = start - end;
				if ( keyframes != NULL ) {
					keyframes->Start( -NI_INFINITY );
					keyframes->SetData( keyframeData );
					keyframes->SetPhase( -time );
				}
				if ( visibility != NULL ) {
					visibility->Start( -NI_INFINITY );
					visibility->SetVisData( visData );
					visibility->SetPhase( -time );
				}
				tracks[i]->SetDone( false );
				tracks[i]->SetTime( time );
				tracks[i]->SetNextAnimation( NULL );
				tracks[i]->SetDuration( length );
				if ( !exclusive ) {
					blender->StopTrackInOthers( i );
				}
				continue;
			}
		}
		if ( exclusive ) {
			if ( keyframes != NULL ) {
				keyframes->SetData( NULL );
			}
			if ( visibility != NULL ) {
				visibility->SetEndKeyTime( 0.0f );
			}
			tracks[i]->SetTime( start - end );
			tracks[i]->SetDone( true );
			tracks[i]->SetNextAnimation( NULL );
			tracks[i]->SetDuration( GetLength() );
		}
	}
	return 1;
}

/*
================
TGAnimationEntry::BlendAnimation

Blends each track of the blender into this animation over the duration:
when useDefault is set, the track's frames move from the node's pose in the
animation file toward the keys (BlendRotKeys and its siblings), else from
the node's current pose. A track whose node the animation does not move is
stopped and cleared when exclusive is set. Each track then runs from
start, looping as asked, and goes on to nextAnimation; unless exclusive
is set, the blender's other animations stop the track. Always 1.
================
*/
// FUNCTION: STBC 0x006cb450 ?BlendAnimation@TGAnimationEntry@@QAEHPAVTGAnimBlender@@MM_N11PAD@Z
int TGAnimationEntry::BlendAnimation( TGAnimBlender *blender, float start, float duration, bool looping, bool exclusive, bool useDefault, char *nextAnimation ) {
	// MATCH-PENDING: R17, useDefault is tested once for each kind of key; retail runs the three tests as two straight chains of calls, so no instruction shows the second and the third, only the registers and the scale's frame slot, shared with rotKeys (0x6CB5B4, 0x6CB61A); one test around the three calls gives 64.9
	int count = blender->GetTrackCount();
	TGAnimTrack **tracks = blender->GetTracks();
	for ( int i = 0; i < count; i++ ) {
		NiKeyframeController *keyframes = tracks[i]->keyframeController;
		NiVisController *visibility = tracks[i]->visController;
		TGNodeAnimation *node = nodes.GetItem( tracks[i]->name );
		NiKeyframeData *keyframeData = NULL;
		NiVisData *visData = NULL;
		if ( node != NULL ) {
			keyframeData = node->keyframeData;
			visData = node->visData;
		}
		if ( node != NULL && ( ( keyframeData != NULL && ( keyframeData->GetNumPosKeys() != 0 || keyframeData->GetNumRotKeys() != 0 || useDefault ) )
						   || ( visData != NULL && visData->GetNumVisKeys() != 0 ) ) ) {
			if ( !tracks[i]->IsDone() ) {
				if ( keyframes != NULL ) {
					keyframes->Update( start );
				}
				if ( visibility != NULL ) {
					visibility->Update( start );
				}
			}
			if ( keyframeData != NULL ) {
				unsigned int numRotKeys;
				NiRotKey::KeyType rotKeyType;
				NiRotKey **rotKeys = keyframeData->GetRotAnim( numRotKeys, rotKeyType );
				unsigned int numPosKeys;
				NiPosKey::KeyType posKeyType;
				NiPosKey **posKeys = keyframeData->GetPosAnim( numPosKeys, posKeyType );
				unsigned int numScaleKeys;
				NiFloatKey::KeyType scaleKeyType;
				NiFloatKey **scaleKeys = keyframeData->GetScaleAnim( numScaleKeys, scaleKeyType );
				bool rotBlended;
				bool posBlended;
				bool scaleBlended;
				if ( useDefault ) {
					NiMatrix3 rotate = node->rotate;
					NiQuaternion rotation;
					rotation.FromRotation( rotate );
					rotBlended = BlendRotKeys( tracks[i], rotKeys, numRotKeys, rotKeyType, duration, &rotation );
				} else {
					rotBlended = BlendRotKeys( tracks[i], rotKeys, numRotKeys, rotKeyType, duration, NULL );
				}
				if ( useDefault ) {
					NiPoint3 translate = node->GetTranslate();
					posBlended = BlendPosKeys( tracks[i], posKeys, numPosKeys, posKeyType, duration, &translate );
				} else {
					posBlended = BlendPosKeys( tracks[i], posKeys, numPosKeys, posKeyType, duration, NULL );
				}
				if ( useDefault ) {
					float scale = node->GetScale();
					scaleBlended = BlendScaleKeys( tracks[i], scaleKeys, numScaleKeys, scaleKeyType, duration, &scale );
				} else {
					scaleBlended = BlendScaleKeys( tracks[i], scaleKeys, numScaleKeys, scaleKeyType, duration, NULL );
				}
				if ( !rotBlended && !posBlended && !scaleBlended ) {
					keyframes->SetData( NULL );
				} else {
					NiKeyframeData *data = tracks[i]->data;
					data->ReplaceRotAnim( NULL, 0, NiRotKey::NOINTERP );
					if ( rotBlended ) {
						data->ReplaceRotAnim( tracks[i]->rotKeys, tracks[i]->frameCount, NiRotKey::LINKEY );
					}
					data->ReplacePosAnim( NULL, 0, NiPosKey::NOINTERP );
					if ( posBlended ) {
						data->ReplacePosAnim( tracks[i]->posKeys, tracks[i]->frameCount, NiPosKey::LINKEY );
					}
					data->ReplaceScaleAnim( NULL, 0, NiFloatKey::LINKEY );
					if ( scaleBlended ) {
						data->ReplaceScaleAnim( tracks[i]->scaleKeys, tracks[i]->frameCount, NiFloatKey::LINKEY );
					}
					keyframes->SetData( data );
				}
			}
			if ( visData != NULL && visibility != NULL ) {
				visibility->SetVisData( visData );
			}
			if ( keyframes != NULL ) {
				keyframes->Start( -NI_INFINITY );
				keyframes->SetPhase( -start );
			}
			if ( visibility != NULL ) {
				visibility->Start( -NI_INFINITY );
				visibility->SetPhase( -start );
			}
			tracks[i]->SetDone( false );
			tracks[i]->SetTime( start );
			tracks[i]->SetLooping( looping );
			tracks[i]->SetUnknownFlag( exclusive );
			tracks[i]->SetNextAnimation( nextAnimation );
			tracks[i]->SetDuration( duration );
			if ( !exclusive ) {
				blender->StopTrackInOthers( i );
			}
		} else if ( exclusive ) {
			if ( keyframes != NULL ) {
				keyframes->SetData( NULL );
				keyframes->Start( -NI_INFINITY );
				keyframes->SetPhase( -start );
			}
			if ( visibility != NULL ) {
				visibility->SetEndKeyTime( 0.0f );
				visibility->Start( -NI_INFINITY );
				visibility->SetPhase( -start );
			}
			tracks[i]->SetTime( start );
			tracks[i]->SetLooping( false );
			tracks[i]->SetDone( true );
			tracks[i]->SetNextAnimation( nextAnimation );
			tracks[i]->SetDuration( duration );
		}
	}
	return 1;
}

/*
================
TGAnimationEntry::BlendRotKeys

Gives each of the track's rotation frames, spread evenly over the
duration, a rotation that starts at the node's own and turns step by step
toward the keys' rotation at the frame's time (or toward start when there
are no keys). False when there is nothing to blend toward, when the track
has no node, or when a key lies after a frame. The name is invented.
================
*/
// FUNCTION: STBC 0x006cb9a0
bool TGAnimationEntry::BlendRotKeys( TGAnimTrack *track, NiRotKey **keys, int keyCount, NiRotKey::KeyType &keyType, float duration, NiQuaternion *start ) {
	if ( ( keys == NULL || keyCount == 0 ) && start == NULL ) {
		return false;
	}
	NiKeyframeController *controller = track->keyframeController;
	if ( controller == NULL ) {
		return false;
	}
	NiRotKey unused;	// BUG: redundant: constructed and never used

	unsigned int frameCount = track->frameCount;
	NiRotKey **frames = track->rotKeys;
	float time = 0.0f;
	float step = duration / (float)( frameCount - 1 );
	unsigned int i;
	for ( i = 0; i < frameCount; i++ ) {
		frames[i]->time = time;
		time += step;
	}

	NiObjectNET *target = controller->GetTarget();
	if ( target == NULL || !target->IsKindOf( &NiAVObject::rtti ) ) {
		return false;
	}
	NiQuaternion rotation;
	NiDynamicCast( NiAVObject, target )->GetRotate( rotation );

	step = 1.0f / (float)( frameCount - 1 );
	time = 0.0f;
	int k = 0;
	for ( i = 0; i < frameCount; i++ ) {
		NiQuaternion quat;
		if ( start == NULL || keyCount != 0 ) {
			NiRotKey *frame = frames[i];
			if ( keys[k]->GetTime() > frame->GetTime() ) {
				return false;
			}
			while ( k < keyCount - 1 && keys[k + 1]->GetTime() <= frame->GetTime() ) {
				k++;
			}
			if ( k >= keyCount - 1 ) {
				quat = keys[keyCount - 1]->GetQuaternion();
			} else {
				float ratio = ( frame->GetTime() - keys[k]->GetTime() ) / ( keys[k + 1]->GetTime() - keys[k]->GetTime() );
				if ( ratio > 1.0f ) {
					ratio = 1.0f;
				}
				NiRotKey::InterpFunction interpolate = NiRotKey::interpFunctions[keyType];
				quat = interpolate( ratio, keys[k], keys[k + 1] );
			}
		} else {
			quat = *start;
		}
		SlerpNearer( rotation, quat, time );
		frames[i]->quat = rotation;
		time += step;
	}
	return true;
}

/*
================
TGAnimationEntry::SlerpNearer

Turns p by t toward q, or toward -q when that is nearer (the same
rotation the shorter way). The name is invented.
================
*/
// FUNCTION: STBC 0x006cbbc0
void TGAnimationEntry::SlerpNearer( NiQuaternion &p, const NiQuaternion &q, float t ) {
	NiQuaternion nearer;
	nearer = Nearer( p, q );
	p = NiQuaternion::Slerp( t, p, nearer );
}

/*
================
TGAnimationEntry::Nearer

q or -q, whichever is nearer p. The name is invented.
================
*/
// FUNCTION: STBC 0x006cbc10
NiQuaternion TGAnimationEntry::Nearer( const NiQuaternion &p, const NiQuaternion &q ) {
	NiQuaternion difference;
	difference = ( p - q ) * ( p - q );
	float distance = difference.w * difference.w + difference.x * difference.x + difference.y * difference.y + difference.z * difference.z;
	NiQuaternion sum;
	sum = ( p + q ) * ( p + q );
	if ( sum.w * sum.w + sum.x * sum.x + sum.y * sum.y + sum.z * sum.z < distance ) {
		return -q;
	}
	return q;
}

/*
================
TGAnimationEntry::UpdateLength
================
*/
// FUNCTION: STBC 0x006cbd10 ?UpdateLength@TGAnimationEntry@@QAEXXZ
void TGAnimationEntry::UpdateLength( void ) {
	TGNodeAnimation **items = nodes.GetItems();
	length = 0.0f;
	for ( int i = 0; i < nodes.GetCount(); i++ ) {
		NiKeyframeData *data = items[i]->keyframeData;
		if ( data != NULL ) {
			unsigned int numRotKeys;
			NiRotKey::KeyType rotKeyType;
			NiRotKey **rotKeys = data->GetRotAnim( numRotKeys, rotKeyType );
			unsigned int numPosKeys;
			NiPosKey::KeyType posKeyType;
			NiPosKey **posKeys = data->GetPosAnim( numPosKeys, posKeyType );
			if ( rotKeys != NULL ) {
				float time = rotKeys[numRotKeys - 1]->GetTime();
				if ( time > length ) {
					length = time;
				}
			}
			if ( posKeys != NULL ) {
				float time = posKeys[numPosKeys - 1]->GetTime();
				if ( time > length ) {
					length = time;
				}
			}
		}
	}
}

/*
================
TGAnimationEntry::UseDefault

Stops each track at the start of the animation: clears its keys and puts its
node where the animation file had it, with the node's culling flag when the
file kept visibility keys. Always 1.
================
*/
// FUNCTION: STBC 0x006cbd80 ?UseDefault@TGAnimationEntry@@QAEHPAVTGAnimBlender@@@Z
int TGAnimationEntry::UseDefault( TGAnimBlender *blender ) {
	int count = blender->GetTrackCount();
	TGAnimTrack **tracks = blender->GetTracks();
	for ( int i = 0; i < count; i++ ) {
		NiKeyframeController *keyframes = tracks[i]->keyframeController;
		NiVisController *visibility = tracks[i]->visController;
		TGNodeAnimation *node = nodes.GetItem( tracks[i]->name );
		NiKeyframeData *keyframeData;
		NiVisData *visData;
		if ( node != NULL ) {
			keyframeData = node->keyframeData;
			visData = node->visData;
		} else {
			keyframeData = NULL;
			visData = NULL;
		}
		keyframes->ReplaceRotAnim( NULL, 0, NiRotKey::LINKEY, true );
		keyframes->ReplacePosAnim( NULL, 0, NiPosKey::LINKEY, true );
		keyframes->ReplaceScaleAnim( NULL, 0, NiFloatKey::NOINTERP, true );
		tracks[i]->SetDone( true );
		tracks[i]->SetNextAnimation( NULL );
		tracks[i]->duration = 0.0f;
		if ( keyframes != NULL ) {
			keyframes->hiKeyTime = 0.0f;
		}
		if ( visibility != NULL ) {
			visibility->hiKeyTime = 0.0f;
		}
		if ( keyframeData != NULL ) {
			NiObjectNET *target = keyframes->GetTarget();
			if ( !NiIsKindOf( NiAVObject, target ) ) {
				continue;
			}
			NiAVObject *object = NiDynamicCast( NiAVObject, target );
			NiMatrix3 rotate = node->rotate;
			object->SetRotate( rotate );
			NiPoint3 translate = node->translate;
			object->SetTranslate( translate );
		}
		if ( visData != NULL ) {
			NiObjectNET *target = visibility->GetTarget();
			if ( !NiIsKindOf( NiAVObject, target ) ) {
				continue;
			}
			NiAVObject *object = NiDynamicCast( NiAVObject, target );
			object->SetAppCulled( node->appCulled );
		}
	}
	return 1;
}

/*
================
TGAnimationEntry::BlendPosKeys

BlendRotKeys for the track's position frames: each position moves from
the node's own toward the keys' position at the frame's time (or toward
start). The name is invented.
================
*/
// FUNCTION: STBC 0x006cbf90
bool TGAnimationEntry::BlendPosKeys( TGAnimTrack *track, NiPosKey **keys, int keyCount, NiPosKey::KeyType &keyType, float duration, NiPoint3 *start ) {
	if ( ( keys == NULL || keyCount == 0 ) && start == NULL ) {
		return false;
	}
	NiKeyframeController *controller = track->keyframeController;
	if ( controller == NULL ) {
		return false;
	}
	NiPosKey unused;	// BUG: redundant: constructed and never used

	unsigned int frameCount = track->frameCount;
	NiPosKey **frames = track->posKeys;
	float time = 0.0f;
	float step = duration / (float)( frameCount - 1 );
	unsigned int i;
	for ( i = 0; i < frameCount; i++ ) {
		frames[i]->time = time;
		time += step;
	}

	NiObjectNET *target = controller->GetTarget();
	if ( target == NULL || !target->IsKindOf( &NiAVObject::rtti ) ) {
		return false;
	}
	NiPoint3 position = NiDynamicCast( NiAVObject, target )->GetTranslate();

	step = 1.0f / (float)( frameCount - 1 );
	time = 0.0f;
	int k = 0;
	for ( i = 0; i < frameCount; i++ ) {
		NiPoint3 pos;
		if ( start == NULL || keyCount != 0 ) {
			while ( k < keyCount - 1 && keys[k + 1]->GetTime() <= frames[i]->GetTime() ) {
				k++;
			}
			if ( k >= keyCount - 1 ) {
				pos = keys[keyCount - 1]->GetPos();
			} else {
				float ratio = ( frames[i]->GetTime() - keys[k]->GetTime() ) / ( keys[k + 1]->GetTime() - keys[k]->GetTime() );
				if ( ratio > 1.0f ) {
					ratio = 1.0f;
				}
				NiPosKey::InterpFunction interpolate = NiPosKey::interpFunctions[keyType];
				pos = interpolate( ratio, keys[k], keys[k + 1] );
			}
		} else {
			pos = *start;
		}
		position = position * ( 1.0f - time ) + pos * time;
		frames[i]->pos = position;
		time += step;
	}
	return true;
}

/*
================
TGAnimationEntry::BlendScaleKeys

BlendRotKeys for the track's scale frames: each scale moves from the
node's own toward the keys' scale at the frame's time (or toward start).
The name is invented.
================
*/
// FUNCTION: STBC 0x006cc210
bool TGAnimationEntry::BlendScaleKeys( TGAnimTrack *track, NiFloatKey **keys, int keyCount, NiFloatKey::KeyType &keyType, float duration, float *start ) {
	if ( ( keys == NULL || keyCount == 0 ) && start == NULL ) {
		return false;
	}
	NiKeyframeController *controller = track->keyframeController;
	if ( controller == NULL ) {
		return false;
	}
	NiFloatKey unused;	// BUG: redundant: constructed and never used

	unsigned int frameCount = track->frameCount;
	NiFloatKey **frames = track->scaleKeys;
	float time = 0.0f;
	float step = duration / (float)( frameCount - 1 );
	unsigned int i;
	for ( i = 0; i < frameCount; i++ ) {
		frames[i]->time = time;
		time += step;
	}

	NiObjectNET *target = controller->GetTarget();
	if ( target == NULL || !target->IsKindOf( &NiAVObject::rtti ) ) {
		return false;
	}
	float scale = NiDynamicCast( NiAVObject, target )->GetScale();

	step = 1.0f / (float)( frameCount - 1 );
	time = 0.0f;
	int k = 0;
	for ( i = 0; i < frameCount; i++ ) {
		float value;
		if ( start == NULL || keyCount != 0 ) {
			while ( k < keyCount - 1 && keys[k + 1]->GetTime() <= frames[i]->GetTime() ) {
				k++;
			}
			if ( k >= keyCount - 1 ) {
				value = keys[keyCount - 1]->GetValue();
			} else {
				float ratio = ( frames[i]->GetTime() - keys[k]->GetTime() ) / ( keys[k + 1]->GetTime() - keys[k]->GetTime() );
				if ( ratio > 1.0f ) {
					ratio = 1.0f;
				}
				NiFloatKey::InterpFunction interpolate = NiFloatKey::interpFunctions[keyType];
				value = interpolate( ratio, keys[k], keys[k + 1] );
			}
		} else {
			value = *start;
		}
		scale = scale * ( 1.0f - time ) + value * time;
		frames[i]->value = scale;
		time += step;
	}
	return true;
}

/*
================
TGAnimationEntry::PositionUsingAnimation

Clears each track's keys and moves its node to where this animation starts:
the transform the animation file gave the node, then the first rotation
and position keys when they are at time 0. Always 1.
================
*/
// FUNCTION: STBC 0x006cc400 ?PositionUsingAnimation@TGAnimationEntry@@QAEHPAVTGAnimBlender@@@Z
int TGAnimationEntry::PositionUsingAnimation( TGAnimBlender *blender ) {
	int count = blender->GetTrackCount();
	TGAnimTrack **tracks = blender->GetTracks();
	for ( int i = 0; i < count; i++ ) {
		NiKeyframeController *keyframes = tracks[i]->keyframeController;
		keyframes->SetData( NULL );
		TGNodeAnimation *node = nodes.GetItem( tracks[i]->name );
		if ( node != NULL ) {
			NiKeyframeData *data = node->keyframeData;
			if ( data != NULL ) {
				NiObjectNET *target = keyframes->GetTarget();
				if ( NiIsKindOf( NiAVObject, target ) ) {
					NiAVObject *object = NiDynamicCast( NiAVObject, target );
					NiMatrix3 rotate = node->rotate;
					object->SetRotate( rotate );
					NiPoint3 translate = node->translate;
					object->SetTranslate( translate );
					unsigned int numRotKeys;
					NiRotKey::KeyType rotKeyType;
					NiRotKey **rotKeys = data->GetRotAnim( numRotKeys, rotKeyType );
					unsigned int numPosKeys;
					NiPosKey::KeyType posKeyType;
					NiPosKey **posKeys = data->GetPosAnim( numPosKeys, posKeyType );
					if ( rotKeys != NULL && rotKeys[0]->GetTime() == 0.0f ) {
						NiQuaternion quat;
						quat = rotKeys[0]->GetQuaternion();
						NiMatrix3 keyRotate;
						quat.ToRotation( keyRotate );
						object->SetRotate( keyRotate );
					}
					if ( posKeys != NULL && posKeys[0]->GetTime() == 0.0f ) {
						NiPoint3 keyTranslate = posKeys[0]->GetPos();
						object->SetTranslate( keyTranslate );
					}
				}
			}
		}
	}
	return 1;
}
