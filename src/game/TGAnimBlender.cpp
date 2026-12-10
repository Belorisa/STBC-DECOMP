/*
===============================================================================

	TGAnimBlender.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGAnimBlender.h"
#include "TGAnimationManagerClass.h"
#include "TGAnimNode.h"
#include "UtopiaModule.h"
#include "NiKeyframeController.h"
#include "NiVisController.h"
#include "NiNode.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>):
// retail lays them out after the unit's code, then the registrations with
// the locale-id pair among them. Their <iostream> bytes (0x9978A0) and the
// class's rtti (0x997970) lie among the registrations' stores.
// FUNCTION: STBC 0x006c7290 _$E32
// FUNCTION: STBC 0x006c72a0 _$E29
// FUNCTION: STBC 0x006c72b0 _$E31
// FUNCTION: STBC 0x006c72c0 _$E30
// FUNCTION: STBC 0x006c72d0 _$E38
// FUNCTION: STBC 0x006c72e0 _$E35
// FUNCTION: STBC 0x006c72f0 _$E37
// FUNCTION: STBC 0x006c7300 _$E36

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c74c0 _$E476
// FUNCTION: STBC 0x006c74e0 _$E475

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006c7310 _$E52
// FUNCTION: STBC 0x006c7320 _$E51
// FUNCTION: STBC 0x006c7330 _$E56
// FUNCTION: STBC 0x006c7340 _$E55
// FUNCTION: STBC 0x006c7350 _$E132
// FUNCTION: STBC 0x006c7360 _$E131
// FUNCTION: STBC 0x006c7370 _$E114
// FUNCTION: STBC 0x006c7380 _$E113
// FUNCTION: STBC 0x006c7390 _$E123
// FUNCTION: STBC 0x006c73a0 _$E122
// FUNCTION: STBC 0x006c73b0 _$E136
// FUNCTION: STBC 0x006c73c0 _$E135
// FUNCTION: STBC 0x006c7480 _$E60
// FUNCTION: STBC 0x006c7490 _$E59
// FUNCTION: STBC 0x006c74a0 _$E64
// FUNCTION: STBC 0x006c74b0 _$E63
// FUNCTION: STBC 0x006c74f0 _$E68
// FUNCTION: STBC 0x006c7500 _$E67
// FUNCTION: STBC 0x006c7510 _$E90
// FUNCTION: STBC 0x006c7520 _$E89
// FUNCTION: STBC 0x006c7530 _$E95
// FUNCTION: STBC 0x006c7540 _$E94
// FUNCTION: STBC 0x006c7550 _$E99
// FUNCTION: STBC 0x006c7560 _$E98
// FUNCTION: STBC 0x006c7570 _$E275
// FUNCTION: STBC 0x006c7580 _$E274
// FUNCTION: STBC 0x006c7590 _$E279
// FUNCTION: STBC 0x006c75a0 _$E278
// FUNCTION: STBC 0x006c75b0 _$E283
// FUNCTION: STBC 0x006c75c0 _$E282
// FUNCTION: STBC 0x006c75d0 _$E148
// FUNCTION: STBC 0x006c75e0 _$E147
// FUNCTION: STBC 0x006c75f0 _$E155
// FUNCTION: STBC 0x006c7600 _$E154
// FUNCTION: STBC 0x006c7610 _$E168
// FUNCTION: STBC 0x006c7620 _$E167
// FUNCTION: STBC 0x006c7630 _$E251
// FUNCTION: STBC 0x006c7640 _$E250
// FUNCTION: STBC 0x006c7650 _$E255
// FUNCTION: STBC 0x006c7660 _$E254
// FUNCTION: STBC 0x006c7670 _$E262
// FUNCTION: STBC 0x006c7680 _$E261
// FUNCTION: STBC 0x006c7690 _$E305
// FUNCTION: STBC 0x006c76a0 _$E304
// FUNCTION: STBC 0x006c76b0 _$E309
// FUNCTION: STBC 0x006c76c0 _$E308
// FUNCTION: STBC 0x006c76d0 _$E173
// FUNCTION: STBC 0x006c76e0 _$E172
// FUNCTION: STBC 0x006c76f0 _$E294
// FUNCTION: STBC 0x006c7700 _$E293
// FUNCTION: STBC 0x006c7710 _$E298
// FUNCTION: STBC 0x006c7720 _$E297
// FUNCTION: STBC 0x006c7730 _$E321
// FUNCTION: STBC 0x006c7740 _$E320
// FUNCTION: STBC 0x006c7750 _$E328
// FUNCTION: STBC 0x006c7760 _$E327
// FUNCTION: STBC 0x006c7770 _$E368
// FUNCTION: STBC 0x006c7780 _$E367
// FUNCTION: STBC 0x006c7790 _$E374
// FUNCTION: STBC 0x006c77a0 _$E373
// FUNCTION: STBC 0x006c77b0 _$E313
// FUNCTION: STBC 0x006c77c0 _$E312
// FUNCTION: STBC 0x006c77d0 _$E317
// FUNCTION: STBC 0x006c77e0 _$E316
// FUNCTION: STBC 0x006c77f0 _$E332
// FUNCTION: STBC 0x006c7800 _$E331
// FUNCTION: STBC 0x006c7810 _$E336
// FUNCTION: STBC 0x006c7820 _$E335
// FUNCTION: STBC 0x006c7830 _$E340
// FUNCTION: STBC 0x006c7840 _$E339
// FUNCTION: STBC 0x006c7850 _$E344
// FUNCTION: STBC 0x006c7860 _$E343
// FUNCTION: STBC 0x006c7870 _$E348
// FUNCTION: STBC 0x006c7880 _$E347
// FUNCTION: STBC 0x006c7890 _$E352
// FUNCTION: STBC 0x006c78a0 _$E351
// FUNCTION: STBC 0x006c78b0 _$E356
// FUNCTION: STBC 0x006c78c0 _$E355
// FUNCTION: STBC 0x006c78d0 _$E360
// FUNCTION: STBC 0x006c78e0 _$E359
// FUNCTION: STBC 0x006c78f0 _$E178
// FUNCTION: STBC 0x006c7900 _$E177
// FUNCTION: STBC 0x006c7910 _$E364
// FUNCTION: STBC 0x006c7920 _$E363
// FUNCTION: STBC 0x006c7930 _$E183
// FUNCTION: STBC 0x006c7940 _$E182
// FUNCTION: STBC 0x006c7950 _$E378
// FUNCTION: STBC 0x006c7960 _$E377
// FUNCTION: STBC 0x006c7970 _$E382
// FUNCTION: STBC 0x006c7980 _$E381
// FUNCTION: STBC 0x006c7990 _$E386
// FUNCTION: STBC 0x006c79a0 _$E385
// FUNCTION: STBC 0x006c79b0 _$E390
// FUNCTION: STBC 0x006c79c0 _$E389
// FUNCTION: STBC 0x006c79d0 _$E188
// FUNCTION: STBC 0x006c79e0 _$E187
// FUNCTION: STBC 0x006c79f0 _$E394
// FUNCTION: STBC 0x006c7a00 _$E393
// FUNCTION: STBC 0x006c7a10 _$E398
// FUNCTION: STBC 0x006c7a20 _$E397
// FUNCTION: STBC 0x006c7a30 _$E402
// FUNCTION: STBC 0x006c7a40 _$E401
// FUNCTION: STBC 0x006c7a50 _$E194
// FUNCTION: STBC 0x006c7a60 _$E193
// FUNCTION: STBC 0x006c7a70 _$E199
// FUNCTION: STBC 0x006c7a80 _$E198
// FUNCTION: STBC 0x006c7a90 _$E209
// FUNCTION: STBC 0x006c7aa0 _$E208
// FUNCTION: STBC 0x006c7ab0 _$E406
// FUNCTION: STBC 0x006c7ac0 _$E405
// FUNCTION: STBC 0x006c7ad0 _$E214
// FUNCTION: STBC 0x006c7ae0 _$E213
// FUNCTION: STBC 0x006c7af0 _$E410
// FUNCTION: STBC 0x006c7b00 _$E409
// FUNCTION: STBC 0x006c7b10 _$E414
// FUNCTION: STBC 0x006c7b20 _$E413
// FUNCTION: STBC 0x006c7b30 _$E219
// FUNCTION: STBC 0x006c7b40 _$E218
// FUNCTION: STBC 0x006c7b50 _$E418
// FUNCTION: STBC 0x006c7b60 _$E417
// FUNCTION: STBC 0x006c7b70 _$E204
// FUNCTION: STBC 0x006c7b80 _$E203
// FUNCTION: STBC 0x006c7b90 _$E422
// FUNCTION: STBC 0x006c7ba0 _$E421
// FUNCTION: STBC 0x006c7bb0 _$E426
// FUNCTION: STBC 0x006c7bc0 _$E425
// FUNCTION: STBC 0x006c7bd0 _$E224
// FUNCTION: STBC 0x006c7be0 _$E223
// FUNCTION: STBC 0x006c7bf0 _$E229
// FUNCTION: STBC 0x006c7c00 _$E228
// FUNCTION: STBC 0x006c7c10 _$E430
// FUNCTION: STBC 0x006c7c20 _$E429
// FUNCTION: STBC 0x006c7c30 _$E434
// FUNCTION: STBC 0x006c7c40 _$E433
// FUNCTION: STBC 0x006c7c50 _$E438
// FUNCTION: STBC 0x006c7c60 _$E437
// FUNCTION: STBC 0x006c7c70 _$E442
// FUNCTION: STBC 0x006c7c80 _$E441
// FUNCTION: STBC 0x006c7c90 _$E446
// FUNCTION: STBC 0x006c7ca0 _$E445
// FUNCTION: STBC 0x006c7cb0 _$E450
// FUNCTION: STBC 0x006c7cc0 _$E449
// FUNCTION: STBC 0x006c7cd0 _$E454
// FUNCTION: STBC 0x006c7ce0 _$E453
// FUNCTION: STBC 0x006c7cf0 _$E458
// FUNCTION: STBC 0x006c7d00 _$E457
// FUNCTION: STBC 0x006c7d10 _$E234
// FUNCTION: STBC 0x006c7d20 _$E233
// FUNCTION: STBC 0x006c7d30 _$E462
// FUNCTION: STBC 0x006c7d40 _$E461
// FUNCTION: STBC 0x006c7d50 _$E239
// FUNCTION: STBC 0x006c7d60 _$E238
// FUNCTION: STBC 0x006c7d70 _$E244
// FUNCTION: STBC 0x006c7d80 _$E243

// The frames of a track's blend per second of blend time.
#define BLEND_FRAMES_PER_SECOND		15.0f

// The object's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006c6320 _$E468
// FUNCTION: STBC 0x006c6330 _$E464
// FUNCTION: STBC 0x006c6350 _$E467
// FUNCTION: STBC 0x006c6360 _$E465
// DATA: STBC 0x997970 ?rtti@TGAnimBlender@@2VNiRTTI@@B
const NiRTTI TGAnimBlender::rtti( "TGAnimBlender", &NiTimeController::rtti );

/*
================
TGAnimBlender::TargetIsRequiredType

The blender drives a scene-graph object (an NiAVObject).
================
*/
// FUNCTION: STBC 0x006c6380 ?TargetIsRequiredType@TGAnimBlender@@UBE_NXZ
bool TGAnimBlender::TargetIsRequiredType() const {
	if ( !target ) {
		return false;
	}
	return target->IsKindOf( &NiAVObject::rtti );
}

/*
================
TGAnimBlender::GetTracks
================
*/
// FUNCTION: STBC 0x006c63b0
TGAnimTrack **TGAnimBlender::GetTracks( void ) {
	return tracks.GetItems();
}

/*
================
TGAnimBlender::GetTrackCount
================
*/
// FUNCTION: STBC 0x006c63c0
int TGAnimBlender::GetTrackCount( void ) {
	return tracks.GetCount();
}

/*
================
TGAnimBlender::SetPlaying

Notes the game time of the change.
================
*/
// FUNCTION: STBC 0x006c63d0
void TGAnimBlender::SetPlaying( bool playing_ ) {
	playing = playing_;
	startTime = g_kUtopiaModule.GetGameTime();
}

/*
================
TGAnimBlender::GetTargetRTTI
================
*/
// FUNCTION: STBC 0x006c63f0
const NiRTTI *TGAnimBlender::GetTargetRTTI() {
	return &NiAVObject::rtti;
}

/*
================
TGAnimBlender::TGAnimBlender

A blender that plays nothing, with the defaults Init sets.
================
*/
// FUNCTION: STBC 0x006c6400
TGAnimBlender::TGAnimBlender() {
	animationName = NULL;
	Init();
}

/*
================
TGAnimBlender::Init

Not playing, the default blend time, exclusive, blending, started now.
================
*/
// FUNCTION: STBC 0x006c6460
void TGAnimBlender::Init( void ) {
	playing = false;
	blendTime = 0.34f;
	rootNode = NULL;
	SetAnimationName( NULL );
	looping = false;
	exclusive = true;
	useDefault = false;
	blend = true;
	startTime = g_kUtopiaModule.GetGameTime();
	maxIdleTime = 0.0f;
	callback = NULL;
	id = 0;
}

/*
================
TGAnimBlender::~TGAnimBlender

Calls back if the animation was still running.
================
*/
// FUNCTION: STBC 0x006c64b0
TGAnimBlender::~TGAnimBlender() {
	DoCallback();
	if ( animationName != NULL ) {
		delete [] animationName;
	}
}

/*
================
TGAnimBlender::CreateClone
================
*/
// FUNCTION: STBC 0x006c6590
NiObject *TGAnimBlender::CreateClone() {
	TGAnimBlender *clone = new TGAnimBlender;
	CopyMembers( clone );
	return clone;
}

/*
================
TGAnimBlender::CopyMembers

The clone's copy: the controller's members, then the blender's.
================
*/
// FUNCTION: STBC 0x006c65e0
void TGAnimBlender::CopyMembers( TGAnimBlender *dest ) {
	NiTimeController::CopyMembers( dest );
	dest->CopyFrom( this );
}

/*
================
TGAnimBlender::CopyFrom

Takes the source's settings, builds the tracks of the target and copies
the source's tracks into them.
================
*/
// FUNCTION: STBC 0x006c6600
void TGAnimBlender::CopyFrom( TGAnimBlender *source ) {
	playing = source->playing;
	blendTime = source->blendTime;
	looping = source->looping;
	exclusive = source->exclusive;
	useDefault = source->useDefault;
	blend = source->blend;
	rootNode = source->rootNode;
	startTime = source->startTime;
	maxIdleTime = source->maxIdleTime;
	if ( source->animationName != NULL ) {
		SetAnimationName( source->animationName );
	}
	if ( target && target->IsKindOf( &NiNode::rtti ) ) {
		AddNode( (NiNode *)target );
	}

	unsigned int count = source->GetTrackCount();
	TGAnimTrack **sourceTracks = source->GetTracks();
	TGAnimTrack **destTracks = tracks.GetItems();
	for ( unsigned int i = 0; i < count; i++ ) {
		destTracks[i]->CopyFrom( sourceTracks[i] );
	}
}

/*
================
TGAnimBlender::SetCallback
================
*/
// FUNCTION: STBC 0x006c66b0
void TGAnimBlender::SetCallback( TGAnimCallbackPtr callback_, long id_ ) {
	callback = callback_;
	id = id_;
}

/*
================
TGAnimBlender::Update

Advances the tracks while the blender plays.
================
*/
// FUNCTION: STBC 0x006c66d0
void TGAnimBlender::Update( float time ) {
	if ( playing ) {
		UpdateTracks( time );
	}
}

/*
================
TGAnimBlender::UpdateTracks

Steps every track; once all of them are done, calls back and stops
playing.
================
*/
// FUNCTION: STBC 0x006c66f0
void TGAnimBlender::UpdateTracks( float time ) {
	bool done = true;
	int count = tracks.GetCount();
	TGAnimTrack **items = tracks.GetItems();
	for ( int i = 0; i < count; i++ ) {
		items[i]->Update( time, this );
		done &= items[i]->IsDone();
	}
	if ( done ) {
		DoCallback();
		SetPlaying( false );
	}
}

/*
================
TGAnimBlender::Start

Plays the blender's animation the way it was last started.
================
*/
// FUNCTION: STBC 0x006c6750 ?Start@TGAnimBlender@@UAEXM@Z
void TGAnimBlender::Start( float time ) {
	NiTimeController::Start( time );
	if ( blend ) {
		if ( exclusive ) {
			if ( useDefault ) {
				SetExclusiveAnimationUseDefault( animationName, time, looping );
			} else {
				SetExclusiveAnimation( animationName, time, looping );
			}
		} else {
			SetNonExclusiveAnimation( animationName, time, looping );
		}
	} else {
		UseAnimation( animationName, exclusive, time, 0.0f );
	}
}

/*
================
TGAnimBlender::Start

Starts at the game time.
================
*/
// FUNCTION: STBC 0x006c67d0 ?Start@TGAnimBlender@@UAEXXZ
void TGAnimBlender::Start() {
	Start( g_kUtopiaModule.GetGameTime() );
}

/*
================
TGAnimBlender::Stop

Stops the controllers of every track and marks the tracks done.
================
*/
// FUNCTION: STBC 0x006c67f0
void TGAnimBlender::Stop() {
	NiTimeController::Stop();
	int count = tracks.GetCount();
	TGAnimTrack **items = tracks.GetItems();
	for ( int i = 0; i < count; i++ ) {
		if ( items[i]->keyframeController ) {
			items[i]->keyframeController->Stop();
		}
		if ( items[i]->visController ) {
			items[i]->visController->Stop();
		}
		items[i]->SetDone( true );
	}
	SetPlaying( false );
}

/*
================
TGAnimBlender::SetAnimationName
================
*/
// FUNCTION: STBC 0x006c6840
void TGAnimBlender::SetAnimationName( char *name ) {
	if ( animationName != NULL ) {
		delete [] animationName;
		animationName = NULL;
	}
	if ( name != NULL ) {
		int length = strlen( name );
		animationName = new char[length + 1];
		strcpy( animationName, name );
		animationName[length] = '\0';
	}
}

/*
================
TGAnimBlender::UseAnimation

Plays the animation through the animation manager; the blender plays
while the manager has it.
================
*/
// FUNCTION: STBC 0x006c68c0
void TGAnimBlender::UseAnimation( char *animation, bool exclusive, float start, float end ) {
	if ( g_kAnimationManager.UseAnimation( this, animation, exclusive, start, end ) ) {
		playing = true;
	} else {
		playing = false;
	}
}

/*
================
TGAnimBlender::SetTarget

Builds the tracks of a node target and notes a TGAnimNode's root node.
================
*/
// FUNCTION: STBC 0x006c6900
void TGAnimBlender::SetTarget( NiObjectNET *target_ ) {
	NiTimeController::SetTarget( target_ );
	if ( target_ && target_->IsKindOf( &NiNode::rtti ) ) {
		AddNode( (NiNode *)target_ );
	}
	TGAnimNode *animNode = NiDynamicCast( TGAnimNode, target_ );
	if ( animNode ) {
		rootNode = animNode->GetRootNode();
	} else {
		rootNode = NULL;
	}
}

/*
================
TGAnimBlender::AddNode

Makes a track for the object if it has a keyframe or visibility
controller, set to clamp and run at the application's time, then does the
same for the children of a node, but not for animated nodes, which have
blenders of their own.
================
*/
// FUNCTION: STBC 0x006c6980
void TGAnimBlender::AddNode( NiAVObject *object ) {
	TGAnimTrack *track = NULL;

	NiKeyframeController *keyframeController = FindKeyframeController( object );
	if ( keyframeController ) {
		keyframeController->SetCycleType( CLAMP );
		keyframeController->SetAnimType( APP_TIME );
		keyframeController->SetFrequency( 1.0f );
		track = new TGAnimTrack;
		track->SetKeyframeController( keyframeController );
		track->SetName( object->GetName() );
		track->SetFrameCount( GetBlendTime() * BLEND_FRAMES_PER_SECOND );
		tracks.Insert( track );
	}

	NiVisController *visController = FindVisController( object );
	if ( visController ) {
		visController->SetCycleType( CLAMP );
		visController->SetAnimType( APP_TIME );
		visController->SetFrequency( 1.0f );
		visController->Update( 0.0f );
		if ( track == NULL ) {
			track = new TGAnimTrack;
			track->SetName( object->GetName() );
			track->SetFrameCount( GetBlendTime() * BLEND_FRAMES_PER_SECOND );
			tracks.Insert( track );
		}
		track->SetVisController( visController );
	}

	if ( object && object->IsKindOf( &NiNode::rtti ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			NiAVObject *child = node->GetAt( i );
			if ( child && child->IsKindOf( &NiAVObject::rtti ) && !child->IsKindOf( &TGAnimNode::rtti ) ) {
				AddNode( child );
			}
		}
	}
}

/*
================
TGAnimBlender::RemoveNode

Deletes the object's track and those of the nodes under it.
================
*/
// FUNCTION: STBC 0x006c6d60
void TGAnimBlender::RemoveNode( NiAVObject *object ) {
	NiKeyframeController *keyframeController = FindKeyframeController( object );
	NiVisController *visController = FindVisController( object );
	if ( keyframeController || visController ) {
		tracks.Delete( object->GetName() );
	}

	if ( object && object->IsKindOf( &NiNode::rtti ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			NiAVObject *child = node->GetAt( i );
			if ( child && child->IsKindOf( &NiAVObject::rtti ) && !child->IsKindOf( &TGAnimNode::rtti ) ) {
				RemoveNode( child );
			}
		}
	}
}

/*
================
TGAnimBlender::ClearAnimations

Empties the keys of every track's controllers.
================
*/
// FUNCTION: STBC 0x006c6eb0
void TGAnimBlender::ClearAnimations( void ) {
	int count = tracks.GetCount();
	TGAnimTrack **items = tracks.GetItems();
	for ( int i = 0; i < count; i++ ) {
		NiKeyframeController *keyframeController = items[i]->keyframeController;
		if ( keyframeController ) {
			keyframeController->ReplaceRotAnim( NULL, 0, NiRotKey::NOINTERP, true );
			keyframeController->ReplacePosAnim( NULL, 0, NiPosKey::NOINTERP, true );
			keyframeController->ReplaceScaleAnim( NULL, 0, NiFloatKey::NOINTERP, true );
		}
		NiVisController *visController = items[i]->visController;
		if ( visController ) {
			visController->ReplaceKeys( NULL, 0, true );
		}
	}
}

/*
================
TGAnimBlender::SetExclusiveAnimation
================
*/
// FUNCTION: STBC 0x006c6f20
void TGAnimBlender::SetExclusiveAnimation( char *animation, float time, bool looping ) {
	if ( BlendAnimation( animation, time, blendTime, looping, true, false ) ) {
		playing = true;
	} else {
		playing = false;
	}
}

/*
================
TGAnimBlender::SetNonExclusiveAnimation
================
*/
// FUNCTION: STBC 0x006c6f60
void TGAnimBlender::SetNonExclusiveAnimation( char *animation, float time, bool looping ) {
	if ( BlendAnimation( animation, time, blendTime, looping, false, false ) ) {
		playing = true;
	} else {
		playing = false;
	}
}

/*
================
TGAnimBlender::SetExclusiveAnimationUseDefault
================
*/
// FUNCTION: STBC 0x006c6fa0
void TGAnimBlender::SetExclusiveAnimationUseDefault( char *animation, float time, bool looping ) {
	if ( BlendAnimation( animation, time, blendTime, looping, true, true ) ) {
		playing = true;
	} else {
		playing = false;
	}
}

/*
================
TGAnimBlender::BlendAnimation

Blends the animation in, through the animation manager.
================
*/
// FUNCTION: STBC 0x006c6fe0
int TGAnimBlender::BlendAnimation( char *animation, float time, float blendTime_, bool looping, bool exclusive, bool useDefault ) {
	return g_kAnimationManager.BlendAnimation( this, time, blendTime_, looping, exclusive, useDefault, animation );
}

/*
================
TGAnimBlender::SetBlendTime

Resizes every track's blend to the new time.
================
*/
// FUNCTION: STBC 0x006c7010
void TGAnimBlender::SetBlendTime( float time ) {
	TGAnimTrack **items = tracks.GetItems();
	int count = tracks.GetCount();
	if ( blendTime != time ) {
		blendTime = time;
		int frames = time * BLEND_FRAMES_PER_SECOND;
		for ( int i = 0; i < count; i++ ) {
			items[i]->SetFrameCount( frames );
		}
	}
}

/*
================
TGAnimBlender::IsAnimating

True while playing and some track is not done.
================
*/
// FUNCTION: STBC 0x006c7060
bool TGAnimBlender::IsAnimating( void ) {
	if ( playing ) {
		int count = tracks.GetCount();
		TGAnimTrack **items = tracks.GetItems();
		for ( int i = 0; i < count; i++ ) {
			if ( ( items[i]->GetFlags() & TGAnimTrack::DONE ) != TGAnimTrack::DONE ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
TGAnimBlender::PositionUsingAnimation

Poses the node with the animation, through the animation manager.
================
*/
// FUNCTION: STBC 0x006c70a0
int TGAnimBlender::PositionUsingAnimation( char *animation ) {
	return g_kAnimationManager.PositionUsingAnimation( this, animation );
}

/*
================
TGAnimBlender::PoseAtAnimationStart

Puts every track at the start of the animation and marks it done.
================
*/
// FUNCTION: STBC 0x006c70c0
void TGAnimBlender::PoseAtAnimationStart( char *animation ) {
	g_kAnimationManager.UseAnimation( this, animation, true, 0.0f, 0.0f );
	int count = tracks.GetCount();
	TGAnimTrack **items = tracks.GetItems();
	for ( int i = 0; i < count; i++ ) {
		items[i]->Update( 0.0f, this );
		items[i]->SetDone( true );
	}
}

/*
================
TGAnimBlender::PoseAtAnimationStartAndStop

Puts every track at the start of the animation, marks it done and stops
playing.
================
*/
// FUNCTION: STBC 0x006c7110
void TGAnimBlender::PoseAtAnimationStartAndStop( char *animation ) {
	UseAnimation( animation, true, 0.0f, 0.0f );
	int count = tracks.GetCount();
	TGAnimTrack **items = tracks.GetItems();
	for ( int i = 0; i < count; i++ ) {
		items[i]->Update( 0.0f, this );
		items[i]->SetDone( true );
	}
	playing = false;
}

/*
================
TGAnimBlender::UseDefault

Stops the tracks at the named animation's start pose, through the
animation manager.
================
*/
// FUNCTION: STBC 0x006c7160
int TGAnimBlender::UseDefault( char *animation ) {
	return g_kAnimationManager.UseDefault( this, animation );
}

/*
================
TGAnimBlender::StopTrack

Ends the track at the index at once.
================
*/
// FUNCTION: STBC 0x006c7180
void TGAnimBlender::StopTrack( int index ) {
	TGAnimTrack **items = tracks.GetItems();
	if ( index < tracks.GetCount() ) {
		items[index]->SetDone( true );
		items[index]->duration = 0.0f;
	}
}

/*
================
TGAnimBlender::StopTrackInOthers

Stops the track of the index in the target's other playing blenders.
================
*/
// FUNCTION: STBC 0x006c71b0
void TGAnimBlender::StopTrackInOthers( int index ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		TGAnimBlender *blender = NiDynamicCast( TGAnimBlender, controller );
		if ( blender && blender != this && blender->playing ) {
			blender->StopTrack( index );
		}
	}
}
