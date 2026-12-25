/*
===============================================================================

	TGTimerManager.cpp

===============================================================================
*/

#include <iostream>
#include "TGTimerManager.h"
#include "TGTimer.h"
#include "TGEvent.h"
#include "TGEventManager.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006dc5e0 _$E423
// FUNCTION: STBC 0x006dc600 _$E422
// FUNCTION: STBC 0x006db900 _$E32
// FUNCTION: STBC 0x006db910 _$E29
// FUNCTION: STBC 0x006db920 _$E31
// FUNCTION: STBC 0x006db930 _$E30
// FUNCTION: STBC 0x006db940 _$E38
// FUNCTION: STBC 0x006db950 _$E35
// FUNCTION: STBC 0x006db960 _$E37
// FUNCTION: STBC 0x006db970 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006db980 _$E67
// FUNCTION: STBC 0x006db990 _$E66
// FUNCTION: STBC 0x006db9a0 _$E71
// FUNCTION: STBC 0x006db9b0 _$E70
// FUNCTION: STBC 0x006db9c0 _$E75
// FUNCTION: STBC 0x006db9d0 _$E74
// FUNCTION: STBC 0x006db9e0 _$E79
// FUNCTION: STBC 0x006db9f0 _$E78
// FUNCTION: STBC 0x006dba00 _$E83
// FUNCTION: STBC 0x006dba10 _$E82
// FUNCTION: STBC 0x006dba20 _$E87
// FUNCTION: STBC 0x006dba30 _$E86
// FUNCTION: STBC 0x006dba40 _$E109
// FUNCTION: STBC 0x006dba50 _$E108
// FUNCTION: STBC 0x006dba60 _$E116
// FUNCTION: STBC 0x006dba70 _$E115
// FUNCTION: STBC 0x006dba80 _$E129
// FUNCTION: STBC 0x006dba90 _$E128
// FUNCTION: STBC 0x006dbaa0 _$E134
// FUNCTION: STBC 0x006dbab0 _$E133
// FUNCTION: STBC 0x006dbac0 _$E221
// FUNCTION: STBC 0x006dbad0 _$E220
// FUNCTION: STBC 0x006dbae0 _$E225
// FUNCTION: STBC 0x006dbaf0 _$E224
// FUNCTION: STBC 0x006dbb00 _$E229
// FUNCTION: STBC 0x006dbb10 _$E228
// FUNCTION: STBC 0x006dbb20 _$E236
// FUNCTION: STBC 0x006dbb30 _$E235
// FUNCTION: STBC 0x006dbb40 _$E258
// FUNCTION: STBC 0x006dbb50 _$E257
// FUNCTION: STBC 0x006dbb60 _$E262
// FUNCTION: STBC 0x006dbb70 _$E261
// FUNCTION: STBC 0x006dbb80 _$E139
// FUNCTION: STBC 0x006dbb90 _$E138
// FUNCTION: STBC 0x006dbba0 _$E247
// FUNCTION: STBC 0x006dbbb0 _$E246
// FUNCTION: STBC 0x006dbbc0 _$E251
// FUNCTION: STBC 0x006dbbd0 _$E250
// FUNCTION: STBC 0x006dbbe0 _$E274
// FUNCTION: STBC 0x006dbbf0 _$E273
// FUNCTION: STBC 0x006dbc00 _$E281
// FUNCTION: STBC 0x006dbc10 _$E280
// FUNCTION: STBC 0x006dbc20 _$E321
// FUNCTION: STBC 0x006dbc30 _$E320
// FUNCTION: STBC 0x006dbc40 _$E327
// FUNCTION: STBC 0x006dbc50 _$E326
// FUNCTION: STBC 0x006dbc60 _$E266
// FUNCTION: STBC 0x006dbc70 _$E265
// FUNCTION: STBC 0x006dbc80 _$E270
// FUNCTION: STBC 0x006dbc90 _$E269
// FUNCTION: STBC 0x006dbca0 _$E285
// FUNCTION: STBC 0x006dbcb0 _$E284
// FUNCTION: STBC 0x006dbcc0 _$E289
// FUNCTION: STBC 0x006dbcd0 _$E288
// FUNCTION: STBC 0x006dbce0 _$E293
// FUNCTION: STBC 0x006dbcf0 _$E292
// FUNCTION: STBC 0x006dbd00 _$E297
// FUNCTION: STBC 0x006dbd10 _$E296
// FUNCTION: STBC 0x006dbd20 _$E301
// FUNCTION: STBC 0x006dbd30 _$E300
// FUNCTION: STBC 0x006dbd40 _$E305
// FUNCTION: STBC 0x006dbd50 _$E304
// FUNCTION: STBC 0x006dbd60 _$E309
// FUNCTION: STBC 0x006dbd70 _$E308
// FUNCTION: STBC 0x006dbd80 _$E313
// FUNCTION: STBC 0x006dbd90 _$E312
// FUNCTION: STBC 0x006dbda0 _$E144
// FUNCTION: STBC 0x006dbdb0 _$E143
// FUNCTION: STBC 0x006dbdc0 _$E317
// FUNCTION: STBC 0x006dbdd0 _$E316
// FUNCTION: STBC 0x006dbde0 _$E149
// FUNCTION: STBC 0x006dbdf0 _$E148
// FUNCTION: STBC 0x006dbe00 _$E331
// FUNCTION: STBC 0x006dbe10 _$E330
// FUNCTION: STBC 0x006dbe20 _$E335
// FUNCTION: STBC 0x006dbe30 _$E334
// FUNCTION: STBC 0x006dbe40 _$E339
// FUNCTION: STBC 0x006dbe50 _$E338
// FUNCTION: STBC 0x006dbe60 _$E343
// FUNCTION: STBC 0x006dbe70 _$E342
// FUNCTION: STBC 0x006dbe80 _$E158
// FUNCTION: STBC 0x006dbe90 _$E157
// FUNCTION: STBC 0x006dbea0 _$E347
// FUNCTION: STBC 0x006dbeb0 _$E346
// FUNCTION: STBC 0x006dbec0 _$E351
// FUNCTION: STBC 0x006dbed0 _$E350
// FUNCTION: STBC 0x006dbee0 _$E355
// FUNCTION: STBC 0x006dbef0 _$E354
// FUNCTION: STBC 0x006dbf00 _$E164
// FUNCTION: STBC 0x006dbf10 _$E163
// FUNCTION: STBC 0x006dbf20 _$E169
// FUNCTION: STBC 0x006dbf30 _$E168
// FUNCTION: STBC 0x006dbf40 _$E179
// FUNCTION: STBC 0x006dbf50 _$E178
// FUNCTION: STBC 0x006dbf60 _$E359
// FUNCTION: STBC 0x006dbf70 _$E358
// FUNCTION: STBC 0x006dbf80 _$E184
// FUNCTION: STBC 0x006dbf90 _$E183
// FUNCTION: STBC 0x006dbfa0 _$E363
// FUNCTION: STBC 0x006dbfb0 _$E362
// FUNCTION: STBC 0x006dbfc0 _$E367
// FUNCTION: STBC 0x006dbfd0 _$E366
// FUNCTION: STBC 0x006dbfe0 _$E189
// FUNCTION: STBC 0x006dbff0 _$E188
// FUNCTION: STBC 0x006dc000 _$E371
// FUNCTION: STBC 0x006dc010 _$E370
// FUNCTION: STBC 0x006dc020 _$E174
// FUNCTION: STBC 0x006dc030 _$E173
// FUNCTION: STBC 0x006dc040 _$E375
// FUNCTION: STBC 0x006dc050 _$E374
// FUNCTION: STBC 0x006dc060 _$E379
// FUNCTION: STBC 0x006dc070 _$E378
// FUNCTION: STBC 0x006dc080 _$E194
// FUNCTION: STBC 0x006dc090 _$E193
// FUNCTION: STBC 0x006dc0a0 _$E199
// FUNCTION: STBC 0x006dc0b0 _$E198
// FUNCTION: STBC 0x006dc0c0 _$E383
// FUNCTION: STBC 0x006dc0d0 _$E382
// FUNCTION: STBC 0x006dc0e0 _$E387
// FUNCTION: STBC 0x006dc0f0 _$E386
// FUNCTION: STBC 0x006dc100 _$E391
// FUNCTION: STBC 0x006dc110 _$E390
// FUNCTION: STBC 0x006dc120 _$E395
// FUNCTION: STBC 0x006dc130 _$E394
// FUNCTION: STBC 0x006dc140 _$E399
// FUNCTION: STBC 0x006dc150 _$E398
// FUNCTION: STBC 0x006dc160 _$E403
// FUNCTION: STBC 0x006dc170 _$E402
// FUNCTION: STBC 0x006dc180 _$E407
// FUNCTION: STBC 0x006dc190 _$E406
// FUNCTION: STBC 0x006dc1a0 _$E411
// FUNCTION: STBC 0x006dc1b0 _$E410
// FUNCTION: STBC 0x006dc1c0 _$E204
// FUNCTION: STBC 0x006dc1d0 _$E203
// FUNCTION: STBC 0x006dc1e0 _$E415
// FUNCTION: STBC 0x006dc1f0 _$E414
// FUNCTION: STBC 0x006dc200 _$E209
// FUNCTION: STBC 0x006dc210 _$E208
// FUNCTION: STBC 0x006dc220 _$E214
// FUNCTION: STBC 0x006dc230 _$E213

/*
================
TGTimerManager::TGTimerManager
================
*/
// FUNCTION: STBC 0x006dc240
TGTimerManager::TGTimerManager( void ) {
	eventManager = &g_kEventManager;
	timers = new TGTimerList;
	ResetTime();
}

/*
================
TGTimerManager::~TGTimerManager
================
*/
// FUNCTION: STBC 0x006dc2b0
TGTimerManager::~TGTimerManager( void ) {
	if ( timers != NULL ) {
		delete timers;
		timers = NULL;
	}
}

/*
================
TGTimerManager::Serialize
================
*/
// FUNCTION: STBC 0x006dc2e0
bool TGTimerManager::Serialize( TGStream *stream ) {
	stream->WriteFloat( lastUpdate );
	return timers->Serialize( stream ) ? true : false;
}

/*
================
TGTimerManager::UnSerialize
================
*/
// FUNCTION: STBC 0x006dc310
bool TGTimerManager::UnSerialize( TGStream *stream ) {
	if ( timers != NULL ) {
		delete timers;
		timers = new TGTimerList;
		if ( timers == NULL ) {
			return false;
		}
	}
	lastUpdate = stream->ReadFloat();
	return timers->UnSerialize( stream ) ? true : false;
}

/*
================
TGTimerManager::FixUpPointers
================
*/
// FUNCTION: STBC 0x006dc3c0
bool TGTimerManager::FixUpPointers( void ) {
	return timers->FixUpPointers() ? true : false;
}

/*
================
TGTimerManager::PostFixUp
================
*/
// FUNCTION: STBC 0x006dc3d0
void TGTimerManager::PostFixUp( void ) {
	timers->PostFixUp();
}

/*
================
TGTimerManager::ForgetAll

Forgets the timers without deleting them.
================
*/
// FUNCTION: STBC 0x006dc3e0
void TGTimerManager::ForgetAll( void ) {
	timers->ForgetAll();
}

/*
================
TGTimerManager::AddTimer
================
*/
// FUNCTION: STBC 0x006dc3f0 ?AddTimer@TGTimerManager@@QAE_NPAVTGTimer@@@Z
bool TGTimerManager::AddTimer( TGTimer *timer ) {
	if ( timers != NULL ) {
		return timers->AddTimer( timer );
	}
	return false;
}

/*
================
TGTimerManager::RemoveTimer
================
*/
// FUNCTION: STBC 0x006dc410 ?RemoveTimer@TGTimerManager@@QAE_NPAVTGTimer@@@Z
bool TGTimerManager::RemoveTimer( TGTimer *timer ) {
	if ( timers != NULL ) {
		return timers->RemoveTimer( timer );
	}
	return false;
}

/*
================
TGTimerManager::RemoveTimer
================
*/
// FUNCTION: STBC 0x006dc430 ?RemoveTimer@TGTimerManager@@QAE_NJ@Z
bool TGTimerManager::RemoveTimer( long id ) {
	if ( timers != NULL ) {
		return timers->RemoveTimer( id );
	}
	return false;
}

/*
================
TGTimerManager::DeleteTimer
================
*/
// FUNCTION: STBC 0x006dc450 ?DeleteTimer@TGTimerManager@@QAE_NPAVTGTimer@@@Z
bool TGTimerManager::DeleteTimer( TGTimer *timer ) {
	if ( timers != NULL ) {
		return timers->DeleteTimer( timer );
	}
	return false;
}

/*
================
TGTimerManager::DeleteTimer
================
*/
// FUNCTION: STBC 0x006dc470 ?DeleteTimer@TGTimerManager@@QAE_NJ@Z
bool TGTimerManager::DeleteTimer( long id ) {
	if ( timers != NULL ) {
		return timers->DeleteTimer( id );
	}
	return false;
}

/*
================
TGTimerManager::ProcessTimers

Sends the event of every timer that is due by the time: a timer with a
duration sends a copy, and goes back in the list while it runs on.
False when any event was refused, or there is no list.
================
*/
// FUNCTION: STBC 0x006dc490 ?ProcessTimers@TGTimerManager@@QAE_NM@Z
bool TGTimerManager::ProcessTimers( float time ) {
	bool result = true;
	if ( timers != NULL ) {
		if ( time < lastUpdate ) {
			lastUpdate = time;
		}
		TGTimer *timer;
		for ( timer = timers->GetHead(); timer != NULL && timer->GetNextTime() <= time; timer = timers->GetHead() ) {
			timers->RemoveHead();
			timer->SetNextTimer( NULL );	// SWON's queue clears the link through the setter too (TGTimer.h)
			TGEvent *event;
			if ( timer->GetDuration() != 0.0f ) {
				event = (TGEvent *)TGObject::CreateObject( timer->GetEvent()->GetObjType(), 0 );
				if ( event != NULL ) {
					event->Copy( timer->GetEvent() );
				}
			} else {
				event = timer->GetEvent();
			}
			event->SetTimestamp( timer->GetNextTime() );
			if ( !eventManager->AddEvent( event ) ) {
				result = false;
			}
			if ( timer->Update( time ) ) {
				timers->AddTimer( timer );
			} else {
				delete timer;
			}
		}
		lastUpdate = time;
		return result;
	}
	return false;
}

/*
================
TGTimerManager::RebaseTime
================
*/
// FUNCTION: STBC 0x006dc580
void TGTimerManager::RebaseTime( float time ) {
	float delta = time - lastUpdate;
	for ( TGTimer *timer = timers->GetHead(); timer != NULL; timer = timer->nextTimer ) {
		timer->SetTimerStart( timer->GetTimerStart() + delta );
		timer->nextTime = timer->GetNextTime() + delta;	// BUG: SetTimerStart already moved the next send to the new start, so it moves twice
	}
	lastUpdate = time;
}

/*
================
TGTimerManager::DeleteAllTimers
================
*/
// FUNCTION: STBC 0x006dc5c0 ?DeleteAllTimers@TGTimerManager@@QAEXXZ
void TGTimerManager::DeleteAllTimers( void ) {
	if ( timers != NULL ) {
		timers->DeleteAll();
	}
}

/*
================
TGTimerManager::ResetTime
================
*/
// FUNCTION: STBC 0x006dc5d0 ?ResetTime@TGTimerManager@@QAEXXZ
void TGTimerManager::ResetTime( void ) {
	lastUpdate = 0.0f;
}
