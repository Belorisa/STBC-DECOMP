/*
===============================================================================

	TGSoundAction.cpp

===============================================================================
*/

#include <iostream>
#include <windows.h>
#include <string.h>

#include "TGSoundAction.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "TGActionManager.h"
#include "TGObjPtrEvent.h"
#include "TGPointerMap.h"
#include "TGSound.h"
#include "TGSoundManager.h"
#include "TGSoundRegion.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00702600 _$E36
// FUNCTION: STBC 0x00702610 _$E33
// FUNCTION: STBC 0x00702620 _$E35
// FUNCTION: STBC 0x00702630 _$E34
// FUNCTION: STBC 0x00702640 _$E42
// FUNCTION: STBC 0x00702650 _$E39
// FUNCTION: STBC 0x00702660 _$E41
// FUNCTION: STBC 0x00702670 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00702680 _$E98
// FUNCTION: STBC 0x00702690 _$E97
// FUNCTION: STBC 0x007026a0 _$E102
// FUNCTION: STBC 0x007026b0 _$E101
// FUNCTION: STBC 0x007026c0 _$E106
// FUNCTION: STBC 0x007026d0 _$E105
// FUNCTION: STBC 0x007026e0 _$E110
// FUNCTION: STBC 0x007026f0 _$E109
// FUNCTION: STBC 0x00702700 _$E114
// FUNCTION: STBC 0x00702710 _$E113
// FUNCTION: STBC 0x00702720 _$E120
// FUNCTION: STBC 0x00702730 _$E119
// FUNCTION: STBC 0x00702740 _$E125
// FUNCTION: STBC 0x00702750 _$E124
// FUNCTION: STBC 0x00702760 _$E129
// FUNCTION: STBC 0x00702770 _$E128
// FUNCTION: STBC 0x00702780 _$E133
// FUNCTION: STBC 0x00702790 _$E132
// FUNCTION: STBC 0x007027a0 _$E138
// FUNCTION: STBC 0x007027b0 _$E137
// FUNCTION: STBC 0x007027c0 _$E142
// FUNCTION: STBC 0x007027d0 _$E141
// FUNCTION: STBC 0x007027e0 _$E155
// FUNCTION: STBC 0x007027f0 _$E154
// FUNCTION: STBC 0x00702800 _$E166
// FUNCTION: STBC 0x00702810 _$E165
// FUNCTION: STBC 0x00702820 _$E180
// FUNCTION: STBC 0x00702830 _$E179
// FUNCTION: STBC 0x00702840 _$E189
// FUNCTION: STBC 0x00702850 _$E188
// FUNCTION: STBC 0x00702860 _$E196
// FUNCTION: STBC 0x00702870 _$E195
// FUNCTION: STBC 0x00702880 _$E203
// FUNCTION: STBC 0x00702890 _$E202
// FUNCTION: STBC 0x007028a0 _$E213
// FUNCTION: STBC 0x007028b0 _$E212
// FUNCTION: STBC 0x007028c0 _$E217
// FUNCTION: STBC 0x007028d0 _$E216
// FUNCTION: STBC 0x007028e0 _$E222
// FUNCTION: STBC 0x007028f0 _$E221
// FUNCTION: STBC 0x00702900 _$E227
// FUNCTION: STBC 0x00702910 _$E226
// FUNCTION: STBC 0x00702920 _$E236
// FUNCTION: STBC 0x00702930 _$E235
// FUNCTION: STBC 0x00702940 _$E240
// FUNCTION: STBC 0x00702950 _$E239
// FUNCTION: STBC 0x00702960 _$E247
// FUNCTION: STBC 0x00702970 _$E246
// FUNCTION: STBC 0x00702980 _$E251
// FUNCTION: STBC 0x00702990 _$E250
// FUNCTION: STBC 0x007029a0 _$E257
// FUNCTION: STBC 0x007029b0 _$E256
// FUNCTION: STBC 0x007029c0 _$E261
// FUNCTION: STBC 0x007029d0 _$E260
// FUNCTION: STBC 0x007029e0 _$E265
// FUNCTION: STBC 0x007029f0 _$E264
// FUNCTION: STBC 0x00702a00 _$E269
// FUNCTION: STBC 0x00702a10 _$E268
// FUNCTION: STBC 0x00702a20 _$E273
// FUNCTION: STBC 0x00702a30 _$E272
// FUNCTION: STBC 0x00702a40 _$E277
// FUNCTION: STBC 0x00702a50 _$E276
// FUNCTION: STBC 0x00702a60 _$E281
// FUNCTION: STBC 0x00702a70 _$E280
// FUNCTION: STBC 0x00702a80 _$E285
// FUNCTION: STBC 0x00702a90 _$E284
// FUNCTION: STBC 0x00702aa0 _$E289
// FUNCTION: STBC 0x00702ab0 _$E288
// FUNCTION: STBC 0x00702ac0 _$E293
// FUNCTION: STBC 0x00702ad0 _$E292
// FUNCTION: STBC 0x00702ae0 _$E298
// FUNCTION: STBC 0x00702af0 _$E297
// FUNCTION: STBC 0x00702b00 _$E303
// FUNCTION: STBC 0x00702b10 _$E302
// FUNCTION: STBC 0x00702b20 _$E307
// FUNCTION: STBC 0x00702b30 _$E306
// FUNCTION: STBC 0x00702b40 _$E312
// FUNCTION: STBC 0x00702b50 _$E311
// FUNCTION: STBC 0x00702b60 _$E316
// FUNCTION: STBC 0x00702b70 _$E315
// FUNCTION: STBC 0x00702b80 _$E320
// FUNCTION: STBC 0x00702b90 _$E319
// FUNCTION: STBC 0x00702ba0 _$E324
// FUNCTION: STBC 0x00702bb0 _$E323
// FUNCTION: STBC 0x00702bc0 _$E328
// FUNCTION: STBC 0x00702bd0 _$E327
// FUNCTION: STBC 0x00702be0 _$E333
// FUNCTION: STBC 0x00702bf0 _$E332
// FUNCTION: STBC 0x00702c00 _$E337
// FUNCTION: STBC 0x00702c10 _$E336
// FUNCTION: STBC 0x00702c20 _$E341
// FUNCTION: STBC 0x00702c30 _$E340
// FUNCTION: STBC 0x00702c40 _$E345
// FUNCTION: STBC 0x00702c50 _$E344
// FUNCTION: STBC 0x00702c60 _$E351
// FUNCTION: STBC 0x00702c70 _$E350
// FUNCTION: STBC 0x00702c80 _$E356
// FUNCTION: STBC 0x00702c90 _$E355
// FUNCTION: STBC 0x00702ca0 _$E361
// FUNCTION: STBC 0x00702cb0 _$E360
// FUNCTION: STBC 0x00702cc0 _$E365
// FUNCTION: STBC 0x00702cd0 _$E364
// FUNCTION: STBC 0x00702ce0 _$E370
// FUNCTION: STBC 0x00702cf0 _$E369
// FUNCTION: STBC 0x00702d00 _$E374
// FUNCTION: STBC 0x00702d10 _$E373
// FUNCTION: STBC 0x00702d20 _$E378
// FUNCTION: STBC 0x00702d30 _$E377
// FUNCTION: STBC 0x00702d40 _$E383
// FUNCTION: STBC 0x00702d50 _$E382
// FUNCTION: STBC 0x00702d60 _$E387
// FUNCTION: STBC 0x00702d70 _$E386
// FUNCTION: STBC 0x00702d80 _$E392
// FUNCTION: STBC 0x00702d90 _$E391
// FUNCTION: STBC 0x00702da0 _$E396
// FUNCTION: STBC 0x00702db0 _$E395
// FUNCTION: STBC 0x00702dc0 _$E400
// FUNCTION: STBC 0x00702dd0 _$E399
// FUNCTION: STBC 0x00702de0 _$E405
// FUNCTION: STBC 0x00702df0 _$E404
// FUNCTION: STBC 0x00702e00 _$E410
// FUNCTION: STBC 0x00702e10 _$E409
// FUNCTION: STBC 0x00702e20 _$E414
// FUNCTION: STBC 0x00702e30 _$E413
// FUNCTION: STBC 0x00702e40 _$E418
// FUNCTION: STBC 0x00702e50 _$E417
// FUNCTION: STBC 0x00702e60 _$E423
// FUNCTION: STBC 0x00702e70 _$E422
// FUNCTION: STBC 0x00702e80 _$E427
// FUNCTION: STBC 0x00702e90 _$E426
// FUNCTION: STBC 0x00702ea0 _$E431
// FUNCTION: STBC 0x00702eb0 _$E430
// FUNCTION: STBC 0x00702ec0 _$E435
// FUNCTION: STBC 0x00702ed0 _$E434
// FUNCTION: STBC 0x00702ee0 _$E439
// FUNCTION: STBC 0x00702ef0 _$E438
// FUNCTION: STBC 0x00702f00 _$E448
// FUNCTION: STBC 0x00702f10 _$E447
// FUNCTION: STBC 0x00702f20 _$E453
// FUNCTION: STBC 0x00702f30 _$E452
// FUNCTION: STBC 0x00702f40 _$E457
// FUNCTION: STBC 0x00702f50 _$E456
// FUNCTION: STBC 0x00702f60 _$E462
// FUNCTION: STBC 0x00702f70 _$E461
// FUNCTION: STBC 0x00702f80 _$E467
// FUNCTION: STBC 0x00702f90 _$E466

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).

// FUNCTION: STBC 0x00703620 _$E477
// FUNCTION: STBC 0x00703640 _$E476

/*
================
TGSoundAction::TGSoundAction

A looping sound always stops with the action.
================
*/
// FUNCTION: STBC 0x00702fa0
TGSoundAction::TGSoundAction( char *sound_, int flags_, char *region_, float volume_ ) {
	sound = new char[strlen( sound_ ) + 1];
	strcpy( sound, sound_ );
	volume = volume_;
	region = NULL;
	if ( region_ != NULL ) {
		region = new char[strlen( region_ ) + 1];
		strcpy( region, region_ );
	}
	playingID = PSID_INVALID;
	if ( ( flags_ & TGSAF_ALLOW_SOUND_TO_CONTINUE_PLAYING_WHEN_STOPPED ) && ( flags_ & TGSAF_LOOPING ) ) {
		flags_ &= ~TGSAF_ALLOW_SOUND_TO_CONTINUE_PLAYING_WHEN_STOPPED;
	}
	flags = flags_;
	usePriority = false;
	priority = 0.5f;
	node = NULL;
	savedNode = 0;
}

/*
================
TGSoundAction::~TGSoundAction
================
*/
// FUNCTION: STBC 0x007030c0
TGSoundAction::~TGSoundAction( void ) {
	delete [] sound;
	delete [] region;
}

/*
================
TGSoundAction::Play

Plays the sound with the action's settings; its end sends the action
manager the action's completion event. A sound the manager does not know
completes the action at once.
================
*/
// FUNCTION: STBC 0x00703140
void TGSoundAction::Play( void ) {
	if ( playingID != PSID_INVALID ) {
		g_kSoundManager.StopSound( playingID );
		playingID = PSID_INVALID;
	}

	TGSound *playing = g_kSoundManager.GetSound( sound );
	if ( playing == NULL ) {
		Completed();
		return;
	}

	TGObjPtrEvent *event = new TGObjPtrEvent;
	event->SetEventType( ET_ACTION_COMPLETED );
	event->SetDestination( &g_kTGActionManager );
	event->SetObjPtr( this );

	if ( region != NULL ) {
		TGSoundRegion *soundRegion = TGSoundRegion::GetRegion( region );
		if ( soundRegion != NULL ) {
			soundRegion->AddSound( playing );
		}
	}

	bool restart = ( flags & TGSAF_RESTART ) != 0;
	bool allowDuplicates = ( flags & TGSAF_ALLOW_DUPLICATES ) != 0;
	playing->SetVolume( volume );
	playing->SetLooping( ( flags & TGSAF_LOOPING ) != 0 );
	playing->SetVoice( ( flags & TGSAF_VOICE ) != 0 );
	if ( usePriority ) {
		playing->SetPriority( priority );
	}
	if ( node != NULL ) {
		playing->AttachToNode( node );
	}
	if ( !allowDuplicates ) {
		g_kSoundManager.StopSound( sound );
	}
	playingID = playing->PlayAndNotify( event, restart );

	TGAction::Play();
}

/*
================
TGSoundAction::Restart

As Play, from delay seconds into the sound; a sound the manager does not
know does nothing.
================
*/
// FUNCTION: STBC 0x00703270
void TGSoundAction::Restart( float delay ) {
	if ( playingID != PSID_INVALID ) {
		g_kSoundManager.StopSound( playingID );
		playingID = PSID_INVALID;
	}

	TGSound *playing = g_kSoundManager.GetSound( sound );
	if ( playing == NULL ) {
		return;
	}

	TGObjPtrEvent *event = new TGObjPtrEvent;
	event->SetEventType( ET_ACTION_COMPLETED );
	event->SetDestination( &g_kTGActionManager );
	event->SetObjPtr( this );

	if ( region != NULL ) {
		TGSoundRegion *soundRegion = TGSoundRegion::GetRegion( region );
		if ( soundRegion != NULL ) {
			soundRegion->AddSound( playing );
		}
	}

	bool restart = ( flags & TGSAF_RESTART ) != 0;
	bool allowDuplicates = ( flags & TGSAF_ALLOW_DUPLICATES ) != 0;
	playing->SetVolume( volume );
	playing->SetLooping( ( flags & TGSAF_LOOPING ) != 0 );
	if ( usePriority ) {
		playing->SetPriority( priority );
	}
	if ( node != NULL ) {
		playing->AttachToNode( node );
	}
	if ( !allowDuplicates ) {
		g_kSoundManager.StopSound( sound );
	}
	playingID = playing->PlayAndNotify( event, restart );
	TGSound *started = g_kSoundManager.GetPlayingSound( playingID );
	started->SetPlayPositionSeconds( delay );

	TGAction::Restart( delay );
}

/*
================
TGSoundAction::Completed

Stops the sound unless it is allowed to play on; its end event is
dropped first.
================
*/
// FUNCTION: STBC 0x007033b0
void TGSoundAction::Completed( void ) {
	if ( playingID != PSID_INVALID && !( flags & TGSAF_ALLOW_SOUND_TO_CONTINUE_PLAYING_WHEN_STOPPED ) ) {
		TGSound *playing = g_kSoundManager.GetPlayingSound( playingID );
		if ( playing != NULL ) {
			playing->SetEndEvent( NULL );
		}
		g_kSoundManager.StopSound( playingID );
		playingID = PSID_INVALID;
	}
	TGAction::Completed();
}

/*
================
TGSoundAction::ReleaseCompletedEvents

The playing sound's end event goes with the others.
================
*/
// FUNCTION: STBC 0x00703400
void TGSoundAction::ReleaseCompletedEvents( void ) {
	if ( playingID != PSID_INVALID ) {
		TGSound *playing = g_kSoundManager.GetPlayingSound( playingID );
		if ( playing != NULL ) {
			playing->SetEndEvent( NULL );
		}
	}
	TGAction::ReleaseCompletedEvents();
}

/*
================
TGSoundAction::Skip

Stops the sound; the action does not complete.
================
*/
// FUNCTION: STBC 0x00703440
void TGSoundAction::Skip( void ) {
	g_kSoundManager.StopSound( playingID );
	playingID = PSID_INVALID;
}

/*
================
TGSoundAction::Serialize
================
*/
// FUNCTION: STBC 0x00703460
bool TGSoundAction::Serialize( TGStream *stream ) {
	if ( !TGAction::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( sound );
	stream->WriteAllocatedString( region );
	stream->WriteLong( flags );
	stream->WriteID( playingID );
	stream->WriteFloat( volume );
	stream->WriteBool( usePriority );
	stream->WriteFloat( priority );
	stream->WritePointer( (long)(NiNode *)node );
	return true;
}

/*
================
TGSoundAction::UnSerialize
================
*/
// FUNCTION: STBC 0x007034e0
bool TGSoundAction::UnSerialize( TGStream *stream ) {
	if ( !TGAction::UnSerialize( stream ) ) {
		return false;
	}
	sound = stream->ReadAllocatedString( -1 );
	region = stream->ReadAllocatedString( -1 );
	flags = stream->ReadLong();
	playingID = stream->ReadID();
	volume = stream->ReadFloat();
	usePriority = stream->ReadBool();
	priority = stream->ReadFloat();
	savedNode = stream->ReadPointer();
	return true;
}

/*
================
TGSoundAction::FixUpPointers

A node that was not loaded is left out.
================
*/
// FUNCTION: STBC 0x00703560
bool TGSoundAction::FixUpPointers( void ) {
	return TGAction::FixUpPointers() ? true : false;
}

/*
================
TGSoundAction::PostFixUp
================
*/
// FUNCTION: STBC 0x00703570
void TGSoundAction::PostFixUp( void ) {
	TGAction::PostFixUp();
	if ( savedNode != 0 ) {
		node = (NiNode *)g_kTGPointerMap.Find( savedNode );
	}
	savedNode = 0;
}

/*
================
TGSoundAction::SetVoice

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x00703600
void TGSoundAction::SetVoice( bool voice ) {
	if ( voice ) {
		flags |= TGSAF_VOICE;
	} else {
		flags &= ~TGSAF_VOICE;
	}
}
