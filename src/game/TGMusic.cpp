/*
===============================================================================

	TGMusic.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>
#include "TGEventManager.h"
#include "TGMusicFadeEvent.h"
#include "TGStringEvent.h"
#include "TGMusic.h"
#include "TGConfigMapping.h"
#include "TGSound.h"
#include "TGSoundManager.h"
#include "TGStream.h"
#include "TGTimer.h"
#include "TGTimerManager.h"
#include "UtopiaApp.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00715190 _$E32
// FUNCTION: STBC 0x007151a0 _$E29
// FUNCTION: STBC 0x007151b0 _$E31
// FUNCTION: STBC 0x007151c0 _$E30
// FUNCTION: STBC 0x007151d0 _$E38
// FUNCTION: STBC 0x007151e0 _$E35
// FUNCTION: STBC 0x007151f0 _$E37
// FUNCTION: STBC 0x00715200 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00715210 _$E75
// FUNCTION: STBC 0x00715220 _$E74
// FUNCTION: STBC 0x00715230 _$E132
// FUNCTION: STBC 0x00715240 _$E131
// FUNCTION: STBC 0x00715250 _$E79
// FUNCTION: STBC 0x00715260 _$E78
// FUNCTION: STBC 0x00715270 _$E83
// FUNCTION: STBC 0x00715280 _$E82
// FUNCTION: STBC 0x00715290 _$E87
// FUNCTION: STBC 0x007152a0 _$E86
// FUNCTION: STBC 0x007152b0 _$E91
// FUNCTION: STBC 0x007152c0 _$E90
// FUNCTION: STBC 0x007152d0 _$E106
// FUNCTION: STBC 0x007152e0 _$E105
// FUNCTION: STBC 0x007152f0 _$E139
// FUNCTION: STBC 0x00715300 _$E138
// FUNCTION: STBC 0x00715310 _$E152
// FUNCTION: STBC 0x00715320 _$E151
// FUNCTION: STBC 0x00715330 _$E111
// FUNCTION: STBC 0x00715340 _$E110
// FUNCTION: STBC 0x00715350 _$E235
// FUNCTION: STBC 0x00715360 _$E234
// FUNCTION: STBC 0x00715370 _$E115
// FUNCTION: STBC 0x00715380 _$E114
// FUNCTION: STBC 0x00715490 _$E239
// FUNCTION: STBC 0x007154a0 _$E238
// FUNCTION: STBC 0x00715590 _$E246
// FUNCTION: STBC 0x007155a0 _$E245
// FUNCTION: STBC 0x007155e0 _$E274
// FUNCTION: STBC 0x007155f0 _$E273
// FUNCTION: STBC 0x00715600 _$E278
// FUNCTION: STBC 0x00715610 _$E277
// FUNCTION: STBC 0x00715620 _$E157
// FUNCTION: STBC 0x00715630 _$E156
// FUNCTION: STBC 0x00715640 _$E263
// FUNCTION: STBC 0x00715650 _$E262
// FUNCTION: STBC 0x00715660 _$E267
// FUNCTION: STBC 0x00715670 _$E266
// FUNCTION: STBC 0x00715680 _$E290
// FUNCTION: STBC 0x00715690 _$E289
// FUNCTION: STBC 0x007156a0 _$E297
// FUNCTION: STBC 0x007156b0 _$E296
// FUNCTION: STBC 0x007156c0 _$E337
// FUNCTION: STBC 0x007156d0 _$E336
// FUNCTION: STBC 0x007156e0 _$E343
// FUNCTION: STBC 0x007156f0 _$E342
// FUNCTION: STBC 0x00715700 _$E282
// FUNCTION: STBC 0x00715710 _$E281
// FUNCTION: STBC 0x00715720 _$E286
// FUNCTION: STBC 0x00715730 _$E285
// FUNCTION: STBC 0x00715740 _$E301
// FUNCTION: STBC 0x00715750 _$E300
// FUNCTION: STBC 0x00715760 _$E305
// FUNCTION: STBC 0x00715770 _$E304
// FUNCTION: STBC 0x00715780 _$E309
// FUNCTION: STBC 0x00715790 _$E308
// FUNCTION: STBC 0x007157a0 _$E313
// FUNCTION: STBC 0x007157b0 _$E312
// FUNCTION: STBC 0x007157c0 _$E317
// FUNCTION: STBC 0x007157d0 _$E316
// FUNCTION: STBC 0x007157e0 _$E321
// FUNCTION: STBC 0x007157f0 _$E320
// FUNCTION: STBC 0x00715800 _$E325
// FUNCTION: STBC 0x00715810 _$E324
// FUNCTION: STBC 0x00715820 _$E329
// FUNCTION: STBC 0x00715830 _$E328
// FUNCTION: STBC 0x00715840 _$E162
// FUNCTION: STBC 0x00715850 _$E161
// FUNCTION: STBC 0x00715860 _$E333
// FUNCTION: STBC 0x00715870 _$E332
// FUNCTION: STBC 0x00715880 _$E167
// FUNCTION: STBC 0x00715890 _$E166
// FUNCTION: STBC 0x007158a0 _$E347
// FUNCTION: STBC 0x007158b0 _$E346
// FUNCTION: STBC 0x007158c0 _$E351
// FUNCTION: STBC 0x007158d0 _$E350
// FUNCTION: STBC 0x007158e0 _$E355
// FUNCTION: STBC 0x007158f0 _$E354
// FUNCTION: STBC 0x00715900 _$E359
// FUNCTION: STBC 0x00715910 _$E358
// FUNCTION: STBC 0x00715920 _$E172
// FUNCTION: STBC 0x00715930 _$E171
// FUNCTION: STBC 0x00715940 _$E363
// FUNCTION: STBC 0x00715950 _$E362
// FUNCTION: STBC 0x00715960 _$E367
// FUNCTION: STBC 0x00715970 _$E366
// FUNCTION: STBC 0x00715980 _$E371
// FUNCTION: STBC 0x00715990 _$E370
// FUNCTION: STBC 0x007159a0 _$E178
// FUNCTION: STBC 0x007159b0 _$E177
// FUNCTION: STBC 0x007159c0 _$E183
// FUNCTION: STBC 0x007159d0 _$E182
// FUNCTION: STBC 0x007159e0 _$E193
// FUNCTION: STBC 0x007159f0 _$E192
// FUNCTION: STBC 0x00715a00 _$E375
// FUNCTION: STBC 0x00715a10 _$E374
// FUNCTION: STBC 0x00715a20 _$E198
// FUNCTION: STBC 0x00715a30 _$E197
// FUNCTION: STBC 0x00715a40 _$E379
// FUNCTION: STBC 0x00715a50 _$E378
// FUNCTION: STBC 0x00715a60 _$E383
// FUNCTION: STBC 0x00715a70 _$E382
// FUNCTION: STBC 0x00715a80 _$E203
// FUNCTION: STBC 0x00715a90 _$E202
// FUNCTION: STBC 0x00715aa0 _$E387
// FUNCTION: STBC 0x00715ab0 _$E386
// FUNCTION: STBC 0x00715ac0 _$E188
// FUNCTION: STBC 0x00715ad0 _$E187
// FUNCTION: STBC 0x00715ae0 _$E391
// FUNCTION: STBC 0x00715af0 _$E390
// FUNCTION: STBC 0x00715b00 _$E395
// FUNCTION: STBC 0x00715b10 _$E394
// FUNCTION: STBC 0x00715b20 _$E208
// FUNCTION: STBC 0x00715b30 _$E207
// FUNCTION: STBC 0x00715b40 _$E213
// FUNCTION: STBC 0x00715b50 _$E212
// FUNCTION: STBC 0x00715b60 _$E399
// FUNCTION: STBC 0x00715b70 _$E398
// FUNCTION: STBC 0x00715b80 _$E403
// FUNCTION: STBC 0x00715b90 _$E402
// FUNCTION: STBC 0x00715ba0 _$E407
// FUNCTION: STBC 0x00715bb0 _$E406
// FUNCTION: STBC 0x00715bc0 _$E411
// FUNCTION: STBC 0x00715bd0 _$E410
// FUNCTION: STBC 0x00715be0 _$E415
// FUNCTION: STBC 0x00715bf0 _$E414
// FUNCTION: STBC 0x00715c00 _$E419
// FUNCTION: STBC 0x00715c10 _$E418
// FUNCTION: STBC 0x00715c20 _$E423
// FUNCTION: STBC 0x00715c30 _$E422
// FUNCTION: STBC 0x00715c40 _$E427
// FUNCTION: STBC 0x00715c50 _$E426
// FUNCTION: STBC 0x00715c60 _$E218
// FUNCTION: STBC 0x00715c70 _$E217
// FUNCTION: STBC 0x00715c80 _$E431
// FUNCTION: STBC 0x00715c90 _$E430
// FUNCTION: STBC 0x00715ca0 _$E223
// FUNCTION: STBC 0x00715cb0 _$E222
// FUNCTION: STBC 0x00715cc0 _$E228
// FUNCTION: STBC 0x00715cd0 _$E227
// FUNCTION: STBC 0x00715ce0 _$E435
// FUNCTION: STBC 0x00715cf0 _$E434
// FUNCTION: STBC 0x00715d00 _$E440
// FUNCTION: STBC 0x00715d10 _$E439
// FUNCTION: STBC 0x00715d20 _$E119
// FUNCTION: STBC 0x00715d30 _$E118

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x007155b0 _$E459
// FUNCTION: STBC 0x007155d0 _$E458

// The music player's construction and exit-time destruction.
// FUNCTION: STBC 0x007136d0 _$E445
// FUNCTION: STBC 0x007136e0 _$E442
// FUNCTION: STBC 0x007136f0 _$E444
// FUNCTION: STBC 0x00713700 _$E443
// DATA: STBC 0x0099bda0
TGMusic g_kMusicManager;

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00713710 _$E451
// FUNCTION: STBC 0x00713720 _$E447
// FUNCTION: STBC 0x00713730 _$E450
// FUNCTION: STBC 0x00713740 _$E448
// DATA: STBC 0x0099be88
TGEventHandlerTable TGMusic::classHandlers;

/*
================
TGMusic::TGMusic
================
*/
// FUNCTION: STBC 0x00713760 ??0TGMusic@@QAE@XZ
TGMusic::TGMusic( void ) : fades( 2 ), fadeEvents( 2 ) {
	musicName = NULL;
	soundID = PSID_INVALID;
	volume = 1.0f;
	lastUpdateTime = 0.0f;
	enabled = true;
	fanfarePlaying = false;
	resumeName = NULL;
	resumeLooping = true;
	resumePosition = 0.0f;
}

/*
================
TGMusic::~TGMusic
================
*/
// FUNCTION: STBC 0x00713840 ??1TGMusic@@UAE@XZ
TGMusic::~TGMusic( void ) {
	ClearFanfare();
	DeletePeriods();
	if ( musicName != NULL ) {
		delete musicName;
	}
}

/*
================
TGMusic::DeletePeriods
================
*/
// FUNCTION: STBC 0x007139b0 ?DeletePeriods@TGMusic@@IAEXXZ
void TGMusic::DeletePeriods( void ) {
	NiTMapIterator pos = periods.GetFirstPos();
	while ( pos ) {
		const char *name;
		TGMusicPeriod *period;
		periods.GetNext( pos, name, period );
		periods.RemoveAt( name );
		delete period;
	}
}

/*
================
TGMusic::LoadMusic

Loads a piece of music as a sound of the Music group, streamed when the
options ask for it, and files the period of its fanfare under the name.
================
*/
// FUNCTION: STBC 0x00713ad0
bool TGMusic::LoadMusic( char *fileName, char *name, float period ) {
	long flags = 0;
	if ( g_kConfigMapping.HasValue( "Sound", "StreamMusic" ) && g_kConfigMapping.GetIntValue( "Sound", "StreamMusic" ) != 0 ) {
		flags = LS_STREAMED;
	}
	TGSound *sound = new TGSound( fileName, name, flags );
	if ( !sound->IsLoaded() ) {
		delete sound;
		return false;
	}
	sound->SetGroup( "Music" );
	sound->SetSFX( false );
	sound->SetPriority( 1.0f );
	TGMusicPeriod *fanfarePeriod = new TGMusicPeriod;
	fanfarePeriod->period = period;
	periods.SetAt( name, fanfarePeriod );
	return true;
}

/*
================
TGMusic::UnloadMusic

Deletes the piece's sound and its fanfare period; with no name, every
piece of the Music group. Always true.
================
*/
// FUNCTION: STBC 0x00713c50 ?UnloadMusic@TGMusic@@QAE_NPAD@Z
bool TGMusic::UnloadMusic( char *name ) {
	if ( name != NULL ) {
		TGMusicPeriod *period;
		if ( periods.GetAt( name, period ) ) {
			periods.RemoveAt( name );
			delete period;
			g_kSoundManager.DeleteSound( name );
		}
	} else {
		g_kSoundManager.DeleteAllSoundsInGroup( "Music" );
		DeletePeriods();
	}
	return true;
}

/*
================
TGMusic::StartMusic

Plays the piece, fading it in over the piece playing, which fades out. While
a fanfare plays, the piece is only remembered to play after it. The piece
already playing only takes the looping flag. The fade events sent before
are sent nowhere. False when the piece has no sound.
================
*/
// FUNCTION: STBC 0x00713d60 ?StartMusic@TGMusic@@QAE_NPAD_N@Z
bool TGMusic::StartMusic( char *name, bool looping ) {
	bool result = true;
	TGSound *sound = g_kSoundManager.GetSound( name );
	if ( sound == NULL ) {
		result = false;
	}

	if ( fanfarePlaying ) {
		if ( resumeName != NULL ) {
			delete resumeName;
			resumeName = NULL;
		}
		resumeName = new char[strlen( name ) + 1];
		strcpy( resumeName, name );
		resumeLooping = looping;
		resumePosition = 0.0f;
		return result;
	}

	TGSound *playing = g_kSoundManager.GetPlayingSound( soundID );
	if ( musicName != NULL && strcmp( musicName, name ) == 0 && playing != NULL ) {
		playing->SetLooping( looping );
		return true;
	}

	float time = UtopiaApp::GetApp()->GetGameTime();
	float fadeTime = 0.0f;
	float fromVolume = 1.0f;
	if ( musicName != NULL && playing != NULL ) {
		FadeOutMusic( &time, &fadeTime );
		fromVolume = 0.0f;
	}

	while ( fadeEvents.GetSize() != 0 ) {
		TGEvent *fadeEvent = TGEvent::GetTGEventPtr( fadeEvents.RemoveHead() );
		if ( fadeEvent != NULL ) {
			fadeEvent->SetDestination( INVALID_DESTINATION );
		}
	}

	if ( sound != NULL ) {
		TGTimer *timer = new TGTimer;
		timer->SetTimerStart( time );
		TGMusicFadeEvent *fadeIn = new TGMusicFadeEvent;
		fadeIn->SetEventType( ET_MUSIC_FADE );
		fadeIn->SetDestination( this );
		fadeIn->SetMusicName( name );
		fadeIn->SetFadeTime( fadeTime );
		fadeIn->fromVolume = fromVolume;
		fadeIn->toVolume = 1.0f;
		fadeIn->SetStartPosition( 0.0f );
		fadeIn->looping = looping;
		fadeEvents.AddTail( fadeIn->GetObjID() );
		timer->SetEvent( fadeIn );
		g_kTimerManager.AddTimer( timer );
	}
	return result;
}

/*
================
TGMusic::FadeOutMusic

Fades the piece playing out over two seconds, or over its fanfare period
from the next multiple of the period, and forgets it. time and fadeTime
come back with the fade's start and length (the game time and 0 when
nothing plays). The name is invented.
================
*/
// FUNCTION: STBC 0x00714050
void TGMusic::FadeOutMusic( float *time, float *fadeTime ) {
	*time = UtopiaApp::GetApp()->GetGameTime();
	*fadeTime = 0.0f;
	TGSound *playing = g_kSoundManager.GetPlayingSound( soundID );
	if ( playing == NULL ) {
		return;
	}

	float position = playing->GetPlayPositionSeconds();
	*fadeTime = 2.0f;
	TGMusicPeriod *period;
	if ( periods.GetAt( playing->GetSoundName(), period ) && period->period >= 0.0f ) {
		*time += (float)( (int)( position / period->period ) + 1 ) * period->period - position;
		*fadeTime = period->period;
	}

	TGTimer *timer = new TGTimer;
	timer->SetTimerStart( *time );
	TGMusicFadeEvent *fadeOut = new TGMusicFadeEvent;
	fadeOut->SetEventType( ET_MUSIC_FADE );
	fadeOut->SetDestination( this );
	fadeOut->SetMusicName( playing->GetSoundName() );
	fadeOut->SetFadeTime( *fadeTime );
	fadeOut->fromVolume = -1.0f;
	fadeOut->toVolume = 0.0f;
	fadeOut->SetStartPosition( 0.0f );
	fadeOut->looping = playing->GetLooping();
	timer->SetEvent( fadeOut );
	g_kTimerManager.AddTimer( timer );

	if ( musicName != NULL ) {
		delete musicName;
		musicName = NULL;
	}
	musicName = NULL;	// BUG: redundant: the test above already cleared it
	soundID = PSID_INVALID;
}

/*
================
TGMusic::StopMusic

A fanfare in progress is dropped with the music.
================
*/
// FUNCTION: STBC 0x00714230 ?StopMusic@TGMusic@@QAEXXZ
void TGMusic::StopMusic( void ) {
	if ( fanfarePlaying ) {
		ClearFanfare();
	}
	if ( musicName != NULL ) {
		g_kSoundManager.StopSound( soundID );
		soundID = PSID_INVALID;
	}
}

/*
================
TGMusic::PlayFanfare

Does nothing with the player off or a fanfare already playing, or when the
fanfare has no sound. Otherwise fades the piece playing out and the fanfare
in, both at the next multiple of the piece's fanfare period and over that
period (at once when it has none), and remembers the piece and its position
to resume after the fanfare.
================
*/
// FUNCTION: STBC 0x00714260 ?PlayFanfare@TGMusic@@QAEXPAD@Z
void TGMusic::PlayFanfare( char *name ) {
	if ( !enabled || fanfarePlaying ) {
		return;
	}
	if ( g_kSoundManager.GetSound( name ) == NULL ) {
		return;
	}

	float time = UtopiaApp::GetApp()->GetGameTime();
	float fadeTime = 0.0f;
	TGSound *playing = g_kSoundManager.GetPlayingSound( soundID );
	if ( playing != NULL && musicName != NULL ) {
		TGMusicPeriod *period;
		if ( periods.GetAt( playing->GetSoundName(), period ) && period->period >= 0.0f ) {
			float position = playing->GetPlayPositionSeconds();
			time += (float)( (int)( position / period->period ) + 1 ) * period->period - position;
			fadeTime = period->period;
		}

		TGTimer *timer = new TGTimer;
		timer->SetTimerStart( time );
		TGMusicFadeEvent *fadeOut = new TGMusicFadeEvent;
		fadeOut->SetEventType( ET_MUSIC_FADE );
		fadeOut->SetDestination( this );
		fadeOut->SetMusicName( playing->GetSoundName() );
		fadeOut->SetFadeTime( fadeTime );
		fadeOut->fromVolume = -1.0f;
		fadeOut->toVolume = 0.0f;
		fadeOut->SetStartPosition( 0.0f );
		fadeOut->looping = playing->GetLooping();
		timer->SetEvent( fadeOut );
		g_kTimerManager.AddTimer( timer );
	}

	TGTimer *timer = new TGTimer;
	timer->SetTimerStart( time );
	TGMusicFadeEvent *fadeIn = new TGMusicFadeEvent;
	fadeIn->SetEventType( ET_MUSIC_FADE );
	fadeIn->SetDestination( this );
	fadeIn->SetMusicName( name );
	fadeIn->SetFadeTime( fadeTime );
	fadeIn->fromVolume = 0.0f;
	fadeIn->toVolume = 1.0f;
	fadeIn->SetStartPosition( 0.0f );
	fadeIn->looping = false;
	fadeEvents.AddTail( fadeIn->GetObjID() );
	timer->SetEvent( fadeIn );
	g_kTimerManager.AddTimer( timer );

	fanfarePlaying = true;
	fanfareName = new char[strlen( name ) + 1];
	strcpy( fanfareName, name );
	if ( playing != NULL && musicName != NULL ) {
		resumeName = new char[strlen( musicName ) + 1];
		strcpy( resumeName, musicName );
	}
	resumeLooping = false;
	resumePosition = 0.0f;
	if ( playing != NULL && musicName != NULL ) {
		resumePosition = playing->GetPlayPositionSeconds();
		resumeLooping = playing->GetLooping();
	}
}
/*
================
TGMusic::SetEnabled

Turning the music off stops it; turning it on starts the piece that was
chosen, from the start.
================
*/
// FUNCTION: STBC 0x00714630 ?SetEnabled@TGMusic@@QAEX_N@Z
void TGMusic::SetEnabled( bool enabled_ ) {
	if ( enabled != enabled_ ) {
		enabled = enabled_;
		if ( enabled_ ) {
			if ( musicName != NULL ) {
				StartMusic( musicName, true );
			}
		} else {
			StopMusic();
		}
	}
}

/*
================
TGMusic::SetVolume

The piece that plays follows at once.
================
*/
// FUNCTION: STBC 0x00714660 ?SetVolume@TGMusic@@QAEXM@Z
void TGMusic::SetVolume( float volume_ ) {
	volume = volume_;
	TGSound *sound = g_kSoundManager.GetPlayingSound( soundID );
	if ( sound != NULL ) {
		sound->SetVolume( volume );
	}
}

/*
================
TGMusic::Update

Steps the fades by the game time since the last call, setting each sound's
volume and stopping the sounds faded out to nothing; a finished fade is
deleted. With no fade left, the piece playing and no fanfare, stops every
other loaded piece.
================
*/
// FUNCTION: STBC 0x00714690 ?Update@TGMusic@@QAEXXZ
void TGMusic::Update( void ) {
	float now = UtopiaApp::GetApp()->GetGameTime();
	float elapsed = now - lastUpdateTime;
	lastUpdateTime = now;

	NiTListIterator pos = fades.GetHeadPos();
	while ( pos ) {
		NiTListIterator fadePos = pos;
		TGMusicFade *fade = fades.GetNext( pos );
		fade->timeLeft -= elapsed;
		if ( fade->timeLeft < 0.0f ) {
			fade->timeLeft = 0.0f;
		}
		TGSound *sound = g_kSoundManager.GetPlayingSound( fade->soundID );
		if ( sound != NULL ) {
			float level = fade->toVolume;
			if ( fade->duration > 0.0f ) {
				float t = fade->timeLeft / fade->duration;
				level = ( 1.0f - t ) * fade->toVolume + t * fade->fromVolume;
			}
			sound->SetVolume( level * volume );
			if ( fade->timeLeft <= 0.0f && fade->toVolume <= 0.0f ) {
				sound->Stop();
			}
		}
		if ( fade->timeLeft <= 0.0f ) {
			delete fades.RemovePos( fadePos );
		}
	}

	if ( fades.GetSize() == 0 && musicName != NULL && !fanfarePlaying ) {
		NiTMapIterator periodPos = periods.GetFirstPos();
		while ( periodPos ) {
			const char *name;
			TGMusicPeriod *period;
			periods.GetNext( periodPos, name, period );
			if ( name != NULL && strcmp( name, musicName ) != 0 ) {
				g_kSoundManager.StopSound( (char *)name );
			}
		}
	}
}

/*
================
TGMusic::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x007148e0
void TGMusic::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TGMusic::HandleFadeEvent, "TGMusic::HandleFadeEvent" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TGMusic::MusicDone, "TGMusic::MusicDone" );
}

/*
================
TGMusic::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00714910
void TGMusic::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_MUSIC_FADE, "TGMusic::HandleFadeEvent" );
	AddMethodHandlerForClass( &classHandlers, ET_MUSIC_DONE, "TGMusic::MusicDone" );
}

/*
================
TGMusic::HandleFadeEvent

Starts a fade of the event's piece: when it is not playing yet, starts it
(with the player enabled) at the event's position and volume, with an
event to MusicDone at its end, and makes it the piece playing. A fade
from -1 starts from the volume the piece has.
================
*/
// FUNCTION: STBC 0x00714940 ?HandleFadeEvent@TGMusic@@QAEXPAVTGEvent@@@Z
// PARKED: register: the call set, branches and frame agree; retail stores playingID before pushing esi and picks other scratch registers for the musicName, RemovePos and looping copies
void TGMusic::HandleFadeEvent( TGEvent *event ) {
	TGMusicFadeEvent *fadeEvent = (TGMusicFadeEvent *)event;
	long playingID = PSID_INVALID;
	float currentVolume = 0.0f;

	TGSound *sound = g_kSoundManager.GetPlayingSound( fadeEvent->musicName );
	if ( sound == NULL ) {
		fadeEvents.Remove( fadeEvent->GetObjID() );
		sound = g_kSoundManager.GetSound( fadeEvent->musicName );
		if ( sound != NULL && IsEnabled() ) {
			sound->SetLooping( fadeEvent->looping );
			sound->SetVolume( fadeEvent->GetFromVolume() * GetVolume() );
			sound->SetPlayPositionSeconds( fadeEvent->GetStartPosition() );
			TGStringEvent *done = new TGStringEvent;
			done->SetEventType( ET_MUSIC_DONE );
			done->SetDestination( this );
			done->SetString( sound->GetSoundName() );
			playingID = sound->PlayAndNotify( done, true );
		}
		if ( musicName != NULL ) {
			delete musicName;
		}
		musicName = new char[strlen( fadeEvent->musicName ) + 1];
		strcpy( musicName, fadeEvent->musicName );
		soundID = playingID;
	} else {
		playingID = sound->id;
		currentVolume = sound->GetVolume();
		sound->SetLooping( fadeEvent->looping );
	}

	if ( playingID != PSID_INVALID ) {
		TGMusicFade *fade = new TGMusicFade;
		fade->soundID = playingID;
		fade->timeLeft = fade->duration = fadeEvent->GetFadeTime();
		fade->toVolume = fadeEvent->GetToVolume();
		if ( fadeEvent->GetFromVolume() == -1.0f ) {
			fade->fromVolume = currentVolume;
		} else {
			fade->fromVolume = fadeEvent->GetFromVolume();
		}
		fades.AddTail( fade );
	}
}

/*
================
TGMusic::Serialize
================
*/
// FUNCTION: STBC 0x00714b50 ?Serialize@TGMusic@@UAE_NPAVTGStream@@@Z
bool TGMusic::Serialize( TGStream *stream ) {
	if ( !TGEventHandlerObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( musicName );
	stream->WriteLong( soundID );
	stream->WriteFloat( volume );
	stream->WriteFloat( lastUpdateTime );
	stream->WriteBool( enabled );

	stream->WriteInt( fades.GetSize() );
	NiTListIterator fadePos = fades.GetHeadPos();
	while ( fadePos ) {
		TGMusicFade *fade = fades.GetNext( fadePos );
		if ( !fade->Serialize( stream ) ) {
			return false;
		}
	}

	stream->WriteInt( periods.GetCount() );
	NiTMapIterator periodPos = periods.GetFirstPos();
	while ( periodPos ) {
		const char *name;
		TGMusicPeriod *period;
		periods.GetNext( periodPos, name, period );
		stream->WriteAllocatedString( (char *)name );
		if ( !period->Serialize( stream ) ) {
			return false;
		}
	}

	stream->WriteInt( fadeEvents.GetSize() );
	NiTListIterator eventPos = fadeEvents.GetHeadPos();
	while ( eventPos ) {
		stream->WriteID( fadeEvents.GetNext( eventPos ) );
	}

	stream->WriteBool( fanfarePlaying );
	stream->WriteAllocatedString( fanfareName );
	stream->WriteAllocatedString( resumeName );
	stream->WriteBool( resumeLooping );
	stream->WriteFloat( resumePosition );
	return true;
}

/*
================
TGMusic::UnSerialize
================
*/
// FUNCTION: STBC 0x00714ce0 ?UnSerialize@TGMusic@@UAE_NPAVTGStream@@@Z
bool TGMusic::UnSerialize( TGStream *stream ) {
	int i;

	if ( !TGEventHandlerObject::UnSerialize( stream ) ) {
		return false;
	}
	musicName = stream->ReadAllocatedString( -1 );
	soundID = stream->ReadLong();
	volume = stream->ReadFloat();
	lastUpdateTime = stream->ReadFloat();
	enabled = stream->ReadBool();

	for ( i = stream->ReadInt() - 1; i >= 0; i-- ) {
		TGMusicFade *fade = new TGMusicFade;
		if ( !fade->UnSerialize( stream ) ) {
			return false;
		}
		fades.AddTail( fade );
	}

	for ( i = stream->ReadInt() - 1; i >= 0; i-- ) {
		char *name = stream->ReadAllocatedString( -1 );
		TGMusicPeriod *period = new TGMusicPeriod;
		if ( !period->UnSerialize( stream ) ) {
			return false;
		}
		periods.SetAt( name, period );
		delete name;
	}

	for ( i = stream->ReadInt() - 1; i >= 0; i-- ) {
		fadeEvents.AddTail( stream->ReadID() );
	}

	fanfarePlaying = stream->ReadBool();
	fanfareName = stream->ReadAllocatedString( -1 );
	resumeName = stream->ReadAllocatedString( -1 );
	resumeLooping = stream->ReadBool();
	resumePosition = stream->ReadFloat();
	return true;
}

/*
================
TGMusicFade::Serialize
================
*/
// FUNCTION: STBC 0x00714f50 ?Serialize@TGMusicFade@@QAE_NPAVTGStream@@@Z
bool TGMusicFade::Serialize( TGStream *stream ) {
	stream->WriteLong( soundID );
	stream->WriteFloat( duration );
	stream->WriteFloat( timeLeft );
	stream->WriteFloat( fromVolume );
	stream->WriteFloat( toVolume );
	return true;
}

/*
================
TGMusicFade::UnSerialize
================
*/
// FUNCTION: STBC 0x00714fa0 ?UnSerialize@TGMusicFade@@QAE_NPAVTGStream@@@Z
bool TGMusicFade::UnSerialize( TGStream *stream ) {
	soundID = stream->ReadLong();
	duration = stream->ReadFloat();
	timeLeft = stream->ReadFloat();
	fromVolume = stream->ReadFloat();
	toVolume = stream->ReadFloat();
	return true;
}

/*
================
TGMusicPeriod::Serialize
================
*/
// FUNCTION: STBC 0x00714fe0 ?Serialize@TGMusicPeriod@@QAE_NPAVTGStream@@@Z
bool TGMusicPeriod::Serialize( TGStream *stream ) {
	stream->WriteFloat( period );
	return true;
}

/*
================
TGMusicPeriod::UnSerialize
================
*/
// FUNCTION: STBC 0x00715000 ?UnSerialize@TGMusicPeriod@@QAE_NPAVTGStream@@@Z
bool TGMusicPeriod::UnSerialize( TGStream *stream ) {
	period = stream->ReadFloat();
	return true;
}

/*
================
TGMusic::MusicDone

The fanfare's piece has ended: the piece that was playing before it fades
back in from where it was left, and the fanfare is forgotten. The event
names the piece that ended.
================
*/
// FUNCTION: STBC 0x00715020
void TGMusic::MusicDone( TGEvent *event ) {
	if ( fanfarePlaying ) {
		// BUG: the narrowed copy of the name is never freed.
		if ( strcmp( ( (TGStringEvent *)event )->GetCString(), fanfareName ) == 0 ) {
			if ( resumeName != NULL ) {
				TGMusicFadeEvent *fade = new TGMusicFadeEvent;
				fade->SetEventType( ET_MUSIC_FADE );
				fade->SetDestination( this );
				fade->SetMusicName( resumeName );
				fade->SetFadeTime( 0.0f );
				fade->fromVolume = 1.0f;
				fade->toVolume = 1.0f;
				fade->SetStartPosition( resumePosition );
				fade->looping = resumeLooping;
				ProcessEvent( fade );
				delete fade;
			}
			ClearFanfare();
		}
	}
	CallNextHandler( event );
}

/*
================
TGMusic::ClearFanfare
================
*/
// FUNCTION: STBC 0x00715150 ?ClearFanfare@TGMusic@@IAEXXZ
void TGMusic::ClearFanfare( void ) {
	fanfarePlaying = false;
	if ( fanfareName != NULL ) {
		delete fanfareName;
		fanfareName = NULL;
	}
	if ( resumeName != NULL ) {
		delete resumeName;
		resumeName = NULL;
	}
	resumePosition = 0.0f;
	resumeLooping = true;
}
