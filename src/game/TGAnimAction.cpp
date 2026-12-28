/*
===============================================================================

	TGAnimAction.cpp

===============================================================================
*/

#include <iostream>
#include <windows.h>
#include <string.h>

// <windows.h>'s ANSI/wide macro would rename TGObject's method.
#undef GetClassName

#include "TGAnimAction.h"
#include "TGAnimationManagerClass.h"
#include "TGPointerMap.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00703650 _$E32
// FUNCTION: STBC 0x00703660 _$E29
// FUNCTION: STBC 0x00703670 _$E31
// FUNCTION: STBC 0x00703680 _$E30
// FUNCTION: STBC 0x00703690 _$E38
// FUNCTION: STBC 0x007036a0 _$E35
// FUNCTION: STBC 0x007036b0 _$E37
// FUNCTION: STBC 0x007036c0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007036d0 _$E75
// FUNCTION: STBC 0x007036e0 _$E74
// FUNCTION: STBC 0x007036f0 _$E79
// FUNCTION: STBC 0x00703700 _$E78
// FUNCTION: STBC 0x00703710 _$E83
// FUNCTION: STBC 0x00703720 _$E82
// FUNCTION: STBC 0x00703730 _$E87
// FUNCTION: STBC 0x00703740 _$E86
// FUNCTION: STBC 0x00703750 _$E91
// FUNCTION: STBC 0x00703760 _$E90
// FUNCTION: STBC 0x00703770 _$E113
// FUNCTION: STBC 0x00703780 _$E112
// FUNCTION: STBC 0x00703790 _$E118
// FUNCTION: STBC 0x007037a0 _$E117
// FUNCTION: STBC 0x007037b0 _$E122
// FUNCTION: STBC 0x007037c0 _$E121
// FUNCTION: STBC 0x007037d0 _$E130
// FUNCTION: STBC 0x007037e0 _$E129
// FUNCTION: STBC 0x007037f0 _$E137
// FUNCTION: STBC 0x00703800 _$E136
// FUNCTION: STBC 0x00703810 _$E150
// FUNCTION: STBC 0x00703820 _$E149
// FUNCTION: STBC 0x00703830 _$E157
// FUNCTION: STBC 0x00703840 _$E156
// FUNCTION: STBC 0x00703850 _$E182
// FUNCTION: STBC 0x00703860 _$E181
// FUNCTION: STBC 0x00703870 _$E189
// FUNCTION: STBC 0x00703880 _$E188
// FUNCTION: STBC 0x00703890 _$E208
// FUNCTION: STBC 0x007038a0 _$E207
// FUNCTION: STBC 0x007038b0 _$E212
// FUNCTION: STBC 0x007038c0 _$E211
// FUNCTION: STBC 0x007038d0 _$E217
// FUNCTION: STBC 0x007038e0 _$E216
// FUNCTION: STBC 0x007038f0 _$E225
// FUNCTION: STBC 0x00703900 _$E224
// FUNCTION: STBC 0x00703910 _$E229
// FUNCTION: STBC 0x00703920 _$E228
// FUNCTION: STBC 0x00703930 _$E233
// FUNCTION: STBC 0x00703940 _$E232
// FUNCTION: STBC 0x00703950 _$E240
// FUNCTION: STBC 0x00703960 _$E239
// FUNCTION: STBC 0x00703970 _$E244
// FUNCTION: STBC 0x00703980 _$E243
// FUNCTION: STBC 0x00703990 _$E250
// FUNCTION: STBC 0x007039a0 _$E249
// FUNCTION: STBC 0x007039b0 _$E254
// FUNCTION: STBC 0x007039c0 _$E253
// FUNCTION: STBC 0x007039d0 _$E258
// FUNCTION: STBC 0x007039e0 _$E257
// FUNCTION: STBC 0x007039f0 _$E262
// FUNCTION: STBC 0x00703a00 _$E261
// FUNCTION: STBC 0x00703a10 _$E266
// FUNCTION: STBC 0x00703a20 _$E265
// FUNCTION: STBC 0x00703a30 _$E270
// FUNCTION: STBC 0x00703a40 _$E269
// FUNCTION: STBC 0x00703a50 _$E274
// FUNCTION: STBC 0x00703a60 _$E273
// FUNCTION: STBC 0x00703a70 _$E278
// FUNCTION: STBC 0x00703a80 _$E277
// FUNCTION: STBC 0x00703a90 _$E282
// FUNCTION: STBC 0x00703aa0 _$E281
// FUNCTION: STBC 0x00703ab0 _$E286
// FUNCTION: STBC 0x00703ac0 _$E285
// FUNCTION: STBC 0x00703ad0 _$E290
// FUNCTION: STBC 0x00703ae0 _$E289
// FUNCTION: STBC 0x00703af0 _$E295
// FUNCTION: STBC 0x00703b00 _$E294
// FUNCTION: STBC 0x00703b10 _$E299
// FUNCTION: STBC 0x00703b20 _$E298
// FUNCTION: STBC 0x00703b30 _$E304
// FUNCTION: STBC 0x00703b40 _$E303
// FUNCTION: STBC 0x00703b50 _$E308
// FUNCTION: STBC 0x00703b60 _$E307
// FUNCTION: STBC 0x00703b70 _$E312
// FUNCTION: STBC 0x00703b80 _$E311
// FUNCTION: STBC 0x00703b90 _$E316
// FUNCTION: STBC 0x00703ba0 _$E315
// FUNCTION: STBC 0x00703bb0 _$E320
// FUNCTION: STBC 0x00703bc0 _$E319
// FUNCTION: STBC 0x00703bd0 _$E325
// FUNCTION: STBC 0x00703be0 _$E324
// FUNCTION: STBC 0x00703bf0 _$E329
// FUNCTION: STBC 0x00703c00 _$E328
// FUNCTION: STBC 0x00703c10 _$E333
// FUNCTION: STBC 0x00703c20 _$E332
// FUNCTION: STBC 0x00703c30 _$E337
// FUNCTION: STBC 0x00703c40 _$E336
// FUNCTION: STBC 0x00703c50 _$E343
// FUNCTION: STBC 0x00703c60 _$E342
// FUNCTION: STBC 0x00703c70 _$E348
// FUNCTION: STBC 0x00703c80 _$E347
// FUNCTION: STBC 0x00703c90 _$E353
// FUNCTION: STBC 0x00703ca0 _$E352
// FUNCTION: STBC 0x00703cb0 _$E357
// FUNCTION: STBC 0x00703cc0 _$E356
// FUNCTION: STBC 0x00703cd0 _$E362
// FUNCTION: STBC 0x00703ce0 _$E361
// FUNCTION: STBC 0x00703cf0 _$E366
// FUNCTION: STBC 0x00703d00 _$E365
// FUNCTION: STBC 0x00703d10 _$E370
// FUNCTION: STBC 0x00703d20 _$E369
// FUNCTION: STBC 0x00703d30 _$E375
// FUNCTION: STBC 0x00703d40 _$E374
// FUNCTION: STBC 0x00703d50 _$E379
// FUNCTION: STBC 0x00703d60 _$E378
// FUNCTION: STBC 0x00703d70 _$E384
// FUNCTION: STBC 0x00703d80 _$E383
// FUNCTION: STBC 0x00703d90 _$E388
// FUNCTION: STBC 0x00703da0 _$E387
// FUNCTION: STBC 0x00703db0 _$E392
// FUNCTION: STBC 0x00703dc0 _$E391
// FUNCTION: STBC 0x00703dd0 _$E397
// FUNCTION: STBC 0x00703de0 _$E396
// FUNCTION: STBC 0x00703df0 _$E402
// FUNCTION: STBC 0x00703e00 _$E401
// FUNCTION: STBC 0x00703e10 _$E406
// FUNCTION: STBC 0x00703e20 _$E405
// FUNCTION: STBC 0x00703e30 _$E410
// FUNCTION: STBC 0x00703e40 _$E409
// FUNCTION: STBC 0x00703e50 _$E414
// FUNCTION: STBC 0x00703e60 _$E413
// FUNCTION: STBC 0x00703e70 _$E418
// FUNCTION: STBC 0x00703e80 _$E417
// FUNCTION: STBC 0x00703e90 _$E422
// FUNCTION: STBC 0x00703ea0 _$E421
// FUNCTION: STBC 0x00703eb0 _$E426
// FUNCTION: STBC 0x00703ec0 _$E425
// FUNCTION: STBC 0x00703ed0 _$E430
// FUNCTION: STBC 0x00703ee0 _$E429
// FUNCTION: STBC 0x00703ef0 _$E434
// FUNCTION: STBC 0x00703f00 _$E433
// FUNCTION: STBC 0x00703f10 _$E439
// FUNCTION: STBC 0x00703f20 _$E438
// FUNCTION: STBC 0x00703f30 _$E443
// FUNCTION: STBC 0x00703f40 _$E442
// FUNCTION: STBC 0x00703f50 _$E448
// FUNCTION: STBC 0x00703f60 _$E447
// FUNCTION: STBC 0x00703f70 _$E453
// FUNCTION: STBC 0x00703f80 _$E452

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).

// FUNCTION: STBC 0x00704580 _$E461
// FUNCTION: STBC 0x007045a0 _$E460

// The longest time a blended animation takes to blend in, and the share of
// a shorter action's duration it takes (names invented).
#define MAX_BLEND_TIME			0.34f
#define BLEND_TIME_FRACTION		0.75f

/*
================
TGAnimAction::TGAnimAction

The duration is the animation's length.
================
*/
// FUNCTION: STBC 0x00703f90 ??0TGAnimAction@@QAE@PAVTGAnimNode@@PADHHHH@Z
TGAnimAction::TGAnimAction( TGAnimNode *node_, char *animation_, int exclusive_, int looping_, int useDefault_, int blend_ ) {
	node = node_;
	animation = NULL;
	if ( animation_ != NULL ) {
		animation = new char[strlen( animation_ ) + 1];
		strcpy( animation, animation_ );
	}
	exclusive = exclusive_ != 0;
	useDefault = useDefault_ != 0;
	looping = looping_ != 0;
	blend = blend_ != 0;
	SetDuration( g_kAnimationManager.GetAnimationLength( animation ) );
	startTime = 0.0f;
}

/*
================
TGAnimAction::~TGAnimAction
================
*/
// FUNCTION: STBC 0x007040a0
TGAnimAction::~TGAnimAction( void ) {
	delete animation;
}

/*
================
TGAnimAction::AnimationDone
================
*/
// FUNCTION: STBC 0x00704120
void TGAnimAction::AnimationDone( long id ) {
	TGAnimAction *action = (TGAnimAction *)TGObject::GetSavedObject( id );
	if ( action != NULL ) {
		action->Completed();
	}
}

/*
================
TGAnimAction::Play

An animation the manager has not loaded completes at once. A timed action
also completes after its length, as given.
================
*/
// FUNCTION: STBC 0x00704140
void TGAnimAction::Play( void ) {
	float length = duration;
	if ( !g_kAnimationManager.IsLoaded( animation ) ) {
		Completed();
		return;
	}

	if ( duration <= 0.0f ) {
		SetDuration( g_kAnimationManager.GetAnimationLength( animation ) );
	}
	if ( duration <= 0.0f ) {
		return;
	}

	float now = g_kUtopiaModule.GetGameTime();
	startTime = now;
	if ( blend ) {
		if ( length < MAX_BLEND_TIME && length > 0.0f ) {
			node->blendTime = length * BLEND_TIME_FRACTION;
		} else {
			node->blendTime = MAX_BLEND_TIME;
		}

		if ( !exclusive ) {
			node->SetNonExclusiveAnimation( animation, startTime, looping, AnimationDone, GetObjID() );
		} else if ( useDefault ) {
			node->SetExclusiveAnimationUseDefault( animation, startTime, looping, AnimationDone, GetObjID() );
		} else {
			node->SetExclusiveAnimation( animation, startTime, looping, AnimationDone, GetObjID() );
		}
		SetDuration( g_kAnimationManager.GetAnimationLength( animation ) );
	} else {
		node->UseAnimation( animation, exclusive, now, 0, AnimationDone, GetObjID() );
	}

	if ( length > 0.0f && looping == true ) {
		SetDuration( length );
		TGTimedAction::Play();
	}
}

/*
================
TGAnimAction::Restart

As Play, started delay seconds ago.
================
*/
// FUNCTION: STBC 0x007042d0
void TGAnimAction::Restart( float delay ) {
	float length = duration;
	if ( duration <= 0.0f ) {
		SetDuration( g_kAnimationManager.GetAnimationLength( animation ) );
	}
	if ( duration <= 0.0f ) {
		return;
	}

	float start = g_kUtopiaModule.GetGameTime() - delay;
	startTime = start;
	if ( blend ) {
		if ( !exclusive ) {
			node->SetNonExclusiveAnimation( animation, start, looping, AnimationDone, GetObjID() );
		} else if ( useDefault ) {
			node->SetExclusiveAnimationUseDefault( animation, start, looping, AnimationDone, GetObjID() );
		} else {
			node->SetExclusiveAnimation( animation, start, looping, AnimationDone, GetObjID() );
		}
		SetDuration( g_kAnimationManager.GetAnimationLength( animation ) );
	} else {
		node->UseAnimation( animation, exclusive, start, 0, AnimationDone, GetObjID() );
	}

	if ( length > 0.0f && looping == true ) {
		TGTimedAction::Restart( delay );
	}
}

/*
================
TGAnimAction::Completed
================
*/
// FUNCTION: STBC 0x00704400
void TGAnimAction::Completed( void ) {
	TGTimedAction::Completed();
}

/*
================
TGAnimAction::Skip
================
*/
// FUNCTION: STBC 0x00704410
void TGAnimAction::Skip( void ) {
	Completed();
}

/*
================
TGAnimAction::Serialize
================
*/
// FUNCTION: STBC 0x00704420
bool TGAnimAction::Serialize( TGStream *stream ) {
	if ( !TGTimedAction::Serialize( stream ) ) {
		return false;
	}

	stream->WritePointer( (long)(TGAnimNode *)node );
	stream->WriteAllocatedString( animation );
	stream->WriteBool( exclusive );
	stream->WriteBool( useDefault );
	stream->WriteBool( looping );
	stream->WriteBool( blend );
	return true;
}

/*
================
TGAnimAction::UnSerialize
================
*/
// FUNCTION: STBC 0x00704480
bool TGAnimAction::UnSerialize( TGStream *stream ) {
	if ( !TGTimedAction::UnSerialize( stream ) ) {
		return false;
	}

	savedNode = stream->ReadPointer();
	animation = stream->ReadAllocatedString( -1 );
	exclusive = stream->ReadBool();
	useDefault = stream->ReadBool();
	looping = stream->ReadBool();
	blend = stream->ReadBool();
	return true;
}

/*
================
TGAnimAction::FixUpPointers
================
*/
// FUNCTION: STBC 0x007044e0
bool TGAnimAction::FixUpPointers( void ) {
	return TGTimedAction::FixUpPointers() ? true : false;
}

/*
================
TGAnimAction::PostFixUp
================
*/
// FUNCTION: STBC 0x007044f0
void TGAnimAction::PostFixUp( void ) {
	TGTimedAction::PostFixUp();
	node = (TGAnimNode *)pointerMap.Find( savedNode );
}

/*
================
TGAnimAction::PlaysOn

Whether the action plays on the node.
================
*/
// FUNCTION: STBC 0x00704570
bool TGAnimAction::PlaysOn( TGAnimNode *node_ ) {
	return ( node_ == node ) ? true : false;
}
