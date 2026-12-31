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
// FUNCTION: STBC 0x006dc5e0 _$E463
// FUNCTION: STBC 0x006dc600 _$E462
// FUNCTION: STBC 0x006db900 _$E36
// FUNCTION: STBC 0x006db910 _$E33
// FUNCTION: STBC 0x006db920 _$E35
// FUNCTION: STBC 0x006db930 _$E34
// FUNCTION: STBC 0x006db940 _$E42
// FUNCTION: STBC 0x006db950 _$E39
// FUNCTION: STBC 0x006db960 _$E41
// FUNCTION: STBC 0x006db970 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006db980 _$E90
// FUNCTION: STBC 0x006db990 _$E89
// FUNCTION: STBC 0x006db9a0 _$E94
// FUNCTION: STBC 0x006db9b0 _$E93
// FUNCTION: STBC 0x006db9c0 _$E114
// FUNCTION: STBC 0x006db9d0 _$E113
// FUNCTION: STBC 0x006db9e0 _$E118
// FUNCTION: STBC 0x006db9f0 _$E117
// FUNCTION: STBC 0x006dba00 _$E122
// FUNCTION: STBC 0x006dba10 _$E121
// FUNCTION: STBC 0x006dba20 _$E126
// FUNCTION: STBC 0x006dba30 _$E125
// FUNCTION: STBC 0x006dba40 _$E132
// FUNCTION: STBC 0x006dba50 _$E131
// FUNCTION: STBC 0x006dba60 _$E143
// FUNCTION: STBC 0x006dba70 _$E142
// FUNCTION: STBC 0x006dba80 _$E157
// FUNCTION: STBC 0x006dba90 _$E156
// FUNCTION: STBC 0x006dbaa0 _$E162
// FUNCTION: STBC 0x006dbab0 _$E161
// FUNCTION: STBC 0x006dbac0 _$E171
// FUNCTION: STBC 0x006dbad0 _$E170
// FUNCTION: STBC 0x006dbae0 _$E175
// FUNCTION: STBC 0x006dbaf0 _$E174
// FUNCTION: STBC 0x006dbb00 _$E182
// FUNCTION: STBC 0x006dbb10 _$E181
// FUNCTION: STBC 0x006dbb20 _$E189
// FUNCTION: STBC 0x006dbb30 _$E188
// FUNCTION: STBC 0x006dbb40 _$E199
// FUNCTION: STBC 0x006dbb50 _$E198
// FUNCTION: STBC 0x006dbb60 _$E203
// FUNCTION: STBC 0x006dbb70 _$E202
// FUNCTION: STBC 0x006dbb80 _$E208
// FUNCTION: STBC 0x006dbb90 _$E207
// FUNCTION: STBC 0x006dbba0 _$E213
// FUNCTION: STBC 0x006dbbb0 _$E212
// FUNCTION: STBC 0x006dbbc0 _$E222
// FUNCTION: STBC 0x006dbbd0 _$E221
// FUNCTION: STBC 0x006dbbe0 _$E226
// FUNCTION: STBC 0x006dbbf0 _$E225
// FUNCTION: STBC 0x006dbc00 _$E233
// FUNCTION: STBC 0x006dbc10 _$E232
// FUNCTION: STBC 0x006dbc20 _$E237
// FUNCTION: STBC 0x006dbc30 _$E236
// FUNCTION: STBC 0x006dbc40 _$E243
// FUNCTION: STBC 0x006dbc50 _$E242
// FUNCTION: STBC 0x006dbc60 _$E247
// FUNCTION: STBC 0x006dbc70 _$E246
// FUNCTION: STBC 0x006dbc80 _$E251
// FUNCTION: STBC 0x006dbc90 _$E250
// FUNCTION: STBC 0x006dbca0 _$E255
// FUNCTION: STBC 0x006dbcb0 _$E254
// FUNCTION: STBC 0x006dbcc0 _$E259
// FUNCTION: STBC 0x006dbcd0 _$E258
// FUNCTION: STBC 0x006dbce0 _$E263
// FUNCTION: STBC 0x006dbcf0 _$E262
// FUNCTION: STBC 0x006dbd00 _$E267
// FUNCTION: STBC 0x006dbd10 _$E266
// FUNCTION: STBC 0x006dbd20 _$E271
// FUNCTION: STBC 0x006dbd30 _$E270
// FUNCTION: STBC 0x006dbd40 _$E275
// FUNCTION: STBC 0x006dbd50 _$E274
// FUNCTION: STBC 0x006dbd60 _$E279
// FUNCTION: STBC 0x006dbd70 _$E278
// FUNCTION: STBC 0x006dbd80 _$E284
// FUNCTION: STBC 0x006dbd90 _$E283
// FUNCTION: STBC 0x006dbda0 _$E289
// FUNCTION: STBC 0x006dbdb0 _$E288
// FUNCTION: STBC 0x006dbdc0 _$E293
// FUNCTION: STBC 0x006dbdd0 _$E292
// FUNCTION: STBC 0x006dbde0 _$E298
// FUNCTION: STBC 0x006dbdf0 _$E297
// FUNCTION: STBC 0x006dbe00 _$E302
// FUNCTION: STBC 0x006dbe10 _$E301
// FUNCTION: STBC 0x006dbe20 _$E306
// FUNCTION: STBC 0x006dbe30 _$E305
// FUNCTION: STBC 0x006dbe40 _$E310
// FUNCTION: STBC 0x006dbe50 _$E309
// FUNCTION: STBC 0x006dbe60 _$E314
// FUNCTION: STBC 0x006dbe70 _$E313
// FUNCTION: STBC 0x006dbe80 _$E319
// FUNCTION: STBC 0x006dbe90 _$E318
// FUNCTION: STBC 0x006dbea0 _$E323
// FUNCTION: STBC 0x006dbeb0 _$E322
// FUNCTION: STBC 0x006dbec0 _$E327
// FUNCTION: STBC 0x006dbed0 _$E326
// FUNCTION: STBC 0x006dbee0 _$E331
// FUNCTION: STBC 0x006dbef0 _$E330
// FUNCTION: STBC 0x006dbf00 _$E337
// FUNCTION: STBC 0x006dbf10 _$E336
// FUNCTION: STBC 0x006dbf20 _$E342
// FUNCTION: STBC 0x006dbf30 _$E341
// FUNCTION: STBC 0x006dbf40 _$E347
// FUNCTION: STBC 0x006dbf50 _$E346
// FUNCTION: STBC 0x006dbf60 _$E351
// FUNCTION: STBC 0x006dbf70 _$E350
// FUNCTION: STBC 0x006dbf80 _$E356
// FUNCTION: STBC 0x006dbf90 _$E355
// FUNCTION: STBC 0x006dbfa0 _$E360
// FUNCTION: STBC 0x006dbfb0 _$E359
// FUNCTION: STBC 0x006dbfc0 _$E364
// FUNCTION: STBC 0x006dbfd0 _$E363
// FUNCTION: STBC 0x006dbfe0 _$E369
// FUNCTION: STBC 0x006dbff0 _$E368
// FUNCTION: STBC 0x006dc000 _$E373
// FUNCTION: STBC 0x006dc010 _$E372
// FUNCTION: STBC 0x006dc020 _$E378
// FUNCTION: STBC 0x006dc030 _$E377
// FUNCTION: STBC 0x006dc040 _$E382
// FUNCTION: STBC 0x006dc050 _$E381
// FUNCTION: STBC 0x006dc060 _$E386
// FUNCTION: STBC 0x006dc070 _$E385
// FUNCTION: STBC 0x006dc080 _$E391
// FUNCTION: STBC 0x006dc090 _$E390
// FUNCTION: STBC 0x006dc0a0 _$E396
// FUNCTION: STBC 0x006dc0b0 _$E395
// FUNCTION: STBC 0x006dc0c0 _$E400
// FUNCTION: STBC 0x006dc0d0 _$E399
// FUNCTION: STBC 0x006dc0e0 _$E404
// FUNCTION: STBC 0x006dc0f0 _$E403
// FUNCTION: STBC 0x006dc100 _$E409
// FUNCTION: STBC 0x006dc110 _$E408
// FUNCTION: STBC 0x006dc120 _$E413
// FUNCTION: STBC 0x006dc130 _$E412
// FUNCTION: STBC 0x006dc140 _$E417
// FUNCTION: STBC 0x006dc150 _$E416
// FUNCTION: STBC 0x006dc160 _$E421
// FUNCTION: STBC 0x006dc170 _$E420
// FUNCTION: STBC 0x006dc180 _$E425
// FUNCTION: STBC 0x006dc190 _$E424
// FUNCTION: STBC 0x006dc1a0 _$E434
// FUNCTION: STBC 0x006dc1b0 _$E433
// FUNCTION: STBC 0x006dc1c0 _$E439
// FUNCTION: STBC 0x006dc1d0 _$E438
// FUNCTION: STBC 0x006dc1e0 _$E443
// FUNCTION: STBC 0x006dc1f0 _$E442
// FUNCTION: STBC 0x006dc200 _$E448
// FUNCTION: STBC 0x006dc210 _$E447
// FUNCTION: STBC 0x006dc220 _$E453
// FUNCTION: STBC 0x006dc230 _$E452

/*
================
TGTimerManager::TGTimerManager
================
*/
// FUNCTION: STBC 0x006dc240
TGTimerManager::TGTimerManager( void ) {
	eventManager = &g_kEventManager;
	timerQueue = new TGTimerQueue;
	ResetTime();
}

/*
================
TGTimerManager::~TGTimerManager
================
*/
// FUNCTION: STBC 0x006dc2b0
TGTimerManager::~TGTimerManager( void ) {
	if ( timerQueue != NULL ) {
		delete timerQueue;
		timerQueue = NULL;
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
	return timerQueue->Serialize( stream ) ? true : false;
}

/*
================
TGTimerManager::UnSerialize
================
*/
// FUNCTION: STBC 0x006dc310
bool TGTimerManager::UnSerialize( TGStream *stream ) {
	if ( timerQueue != NULL ) {
		delete timerQueue;
		timerQueue = new TGTimerQueue;
		if ( timerQueue == NULL ) {
			return false;
		}
	}
	lastUpdate = stream->ReadFloat();
	return timerQueue->UnSerialize( stream ) ? true : false;
}

/*
================
TGTimerManager::FixUpPointers
================
*/
// FUNCTION: STBC 0x006dc3c0
bool TGTimerManager::FixUpPointers( void ) {
	return timerQueue->FixUpPointers() ? true : false;
}

/*
================
TGTimerManager::PostFixUp
================
*/
// FUNCTION: STBC 0x006dc3d0
void TGTimerManager::PostFixUp( void ) {
	timerQueue->PostFixUp();
}

/*
================
TGTimerManager::ForgetAll

Forgets the timers without deleting them.
================
*/
// FUNCTION: STBC 0x006dc3e0
void TGTimerManager::ForgetAll( void ) {
	timerQueue->ForgetAll();
}

/*
================
TGTimerManager::AddTimer
================
*/
// FUNCTION: STBC 0x006dc3f0 ?AddTimer@TGTimerManager@@QAE_NPAVTGTimer@@@Z
bool TGTimerManager::AddTimer( TGTimer *timer ) {
	if ( timerQueue != NULL ) {
		return timerQueue->AddTimer( timer );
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
	if ( timerQueue != NULL ) {
		return timerQueue->RemoveTimer( timer );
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
	if ( timerQueue != NULL ) {
		return timerQueue->RemoveTimer( id );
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
	if ( timerQueue != NULL ) {
		return timerQueue->DeleteTimer( timer );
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
	if ( timerQueue != NULL ) {
		return timerQueue->DeleteTimer( id );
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
	if ( timerQueue != NULL ) {
		if ( time < lastUpdate ) {
			lastUpdate = time;
		}
		TGTimer *timer;
		for ( timer = timerQueue->GetHead(); timer != NULL && timer->GetNextTime() <= time; timer = timerQueue->GetHead() ) {
			timerQueue->RemoveHead();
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
				timerQueue->AddTimer( timer );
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
	for ( TGTimer *timer = timerQueue->GetHead(); timer != NULL; timer = timer->nextTimer ) {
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
	if ( timerQueue != NULL ) {
		timerQueue->DeleteAll();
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
