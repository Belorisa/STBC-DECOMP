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
// FUNCTION: STBC 0x007037d0 _$E134
// FUNCTION: STBC 0x007037e0 _$E133
// FUNCTION: STBC 0x007037f0 _$E141
// FUNCTION: STBC 0x00703800 _$E140
// FUNCTION: STBC 0x00703810 _$E154
// FUNCTION: STBC 0x00703820 _$E153
// FUNCTION: STBC 0x00703830 _$E161
// FUNCTION: STBC 0x00703840 _$E160
// FUNCTION: STBC 0x00703850 _$E165
// FUNCTION: STBC 0x00703860 _$E164
// FUNCTION: STBC 0x00703870 _$E172
// FUNCTION: STBC 0x00703880 _$E171
// FUNCTION: STBC 0x00703890 _$E191
// FUNCTION: STBC 0x007038a0 _$E190
// FUNCTION: STBC 0x007038b0 _$E195
// FUNCTION: STBC 0x007038c0 _$E194
// FUNCTION: STBC 0x007038d0 _$E200
// FUNCTION: STBC 0x007038e0 _$E199
// FUNCTION: STBC 0x007038f0 _$E208
// FUNCTION: STBC 0x00703900 _$E207
// FUNCTION: STBC 0x00703910 _$E212
// FUNCTION: STBC 0x00703920 _$E211
// FUNCTION: STBC 0x00703930 _$E216
// FUNCTION: STBC 0x00703940 _$E215
// FUNCTION: STBC 0x00703950 _$E223
// FUNCTION: STBC 0x00703960 _$E222
// FUNCTION: STBC 0x00703970 _$E227
// FUNCTION: STBC 0x00703980 _$E226
// FUNCTION: STBC 0x00703990 _$E233
// FUNCTION: STBC 0x007039a0 _$E232
// FUNCTION: STBC 0x007039b0 _$E237
// FUNCTION: STBC 0x007039c0 _$E236
// FUNCTION: STBC 0x007039d0 _$E241
// FUNCTION: STBC 0x007039e0 _$E240
// FUNCTION: STBC 0x007039f0 _$E245
// FUNCTION: STBC 0x00703a00 _$E244
// FUNCTION: STBC 0x00703a10 _$E249
// FUNCTION: STBC 0x00703a20 _$E248
// FUNCTION: STBC 0x00703a30 _$E253
// FUNCTION: STBC 0x00703a40 _$E252
// FUNCTION: STBC 0x00703a50 _$E257
// FUNCTION: STBC 0x00703a60 _$E256
// FUNCTION: STBC 0x00703a70 _$E261
// FUNCTION: STBC 0x00703a80 _$E260
// FUNCTION: STBC 0x00703a90 _$E265
// FUNCTION: STBC 0x00703aa0 _$E264
// FUNCTION: STBC 0x00703ab0 _$E269
// FUNCTION: STBC 0x00703ac0 _$E268
// FUNCTION: STBC 0x00703ad0 _$E273
// FUNCTION: STBC 0x00703ae0 _$E272
// FUNCTION: STBC 0x00703af0 _$E278
// FUNCTION: STBC 0x00703b00 _$E277
// FUNCTION: STBC 0x00703b10 _$E282
// FUNCTION: STBC 0x00703b20 _$E281
// FUNCTION: STBC 0x00703b30 _$E287
// FUNCTION: STBC 0x00703b40 _$E286
// FUNCTION: STBC 0x00703b50 _$E291
// FUNCTION: STBC 0x00703b60 _$E290
// FUNCTION: STBC 0x00703b70 _$E295
// FUNCTION: STBC 0x00703b80 _$E294
// FUNCTION: STBC 0x00703b90 _$E299
// FUNCTION: STBC 0x00703ba0 _$E298
// FUNCTION: STBC 0x00703bb0 _$E303
// FUNCTION: STBC 0x00703bc0 _$E302
// FUNCTION: STBC 0x00703bd0 _$E308
// FUNCTION: STBC 0x00703be0 _$E307
// FUNCTION: STBC 0x00703bf0 _$E312
// FUNCTION: STBC 0x00703c00 _$E311
// FUNCTION: STBC 0x00703c10 _$E316
// FUNCTION: STBC 0x00703c20 _$E315
// FUNCTION: STBC 0x00703c30 _$E320
// FUNCTION: STBC 0x00703c40 _$E319
// FUNCTION: STBC 0x00703c50 _$E326
// FUNCTION: STBC 0x00703c60 _$E325
// FUNCTION: STBC 0x00703c70 _$E331
// FUNCTION: STBC 0x00703c80 _$E330
// FUNCTION: STBC 0x00703c90 _$E336
// FUNCTION: STBC 0x00703ca0 _$E335
// FUNCTION: STBC 0x00703cb0 _$E340
// FUNCTION: STBC 0x00703cc0 _$E339
// FUNCTION: STBC 0x00703cd0 _$E345
// FUNCTION: STBC 0x00703ce0 _$E344
// FUNCTION: STBC 0x00703cf0 _$E349
// FUNCTION: STBC 0x00703d00 _$E348
// FUNCTION: STBC 0x00703d10 _$E353
// FUNCTION: STBC 0x00703d20 _$E352
// FUNCTION: STBC 0x00703d30 _$E358
// FUNCTION: STBC 0x00703d40 _$E357
// FUNCTION: STBC 0x00703d50 _$E362
// FUNCTION: STBC 0x00703d60 _$E361
// FUNCTION: STBC 0x00703d70 _$E367
// FUNCTION: STBC 0x00703d80 _$E366
// FUNCTION: STBC 0x00703d90 _$E371
// FUNCTION: STBC 0x00703da0 _$E370
// FUNCTION: STBC 0x00703db0 _$E375
// FUNCTION: STBC 0x00703dc0 _$E374
// FUNCTION: STBC 0x00703dd0 _$E380
// FUNCTION: STBC 0x00703de0 _$E379
// FUNCTION: STBC 0x00703df0 _$E385
// FUNCTION: STBC 0x00703e00 _$E384
// FUNCTION: STBC 0x00703e10 _$E389
// FUNCTION: STBC 0x00703e20 _$E388
// FUNCTION: STBC 0x00703e30 _$E393
// FUNCTION: STBC 0x00703e40 _$E392
// FUNCTION: STBC 0x00703e50 _$E397
// FUNCTION: STBC 0x00703e60 _$E396
// FUNCTION: STBC 0x00703e70 _$E401
// FUNCTION: STBC 0x00703e80 _$E400
// FUNCTION: STBC 0x00703e90 _$E405
// FUNCTION: STBC 0x00703ea0 _$E404
// FUNCTION: STBC 0x00703eb0 _$E409
// FUNCTION: STBC 0x00703ec0 _$E408
// FUNCTION: STBC 0x00703ed0 _$E413
// FUNCTION: STBC 0x00703ee0 _$E412
// FUNCTION: STBC 0x00703ef0 _$E417
// FUNCTION: STBC 0x00703f00 _$E416
// FUNCTION: STBC 0x00703f10 _$E422
// FUNCTION: STBC 0x00703f20 _$E421
// FUNCTION: STBC 0x00703f30 _$E426
// FUNCTION: STBC 0x00703f40 _$E425
// FUNCTION: STBC 0x00703f50 _$E431
// FUNCTION: STBC 0x00703f60 _$E430
// FUNCTION: STBC 0x00703f70 _$E436
// FUNCTION: STBC 0x00703f80 _$E435

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).

// FUNCTION: STBC 0x00704580 _$E444
// FUNCTION: STBC 0x007045a0 _$E443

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
