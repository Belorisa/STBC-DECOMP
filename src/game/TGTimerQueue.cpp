/*
===============================================================================

	TGTimerQueue.cpp

	A unit of its own: retail's <iostream> initialisers (0x6DE4F0) and class
	registrations (0x6DE5A0) open it, between TGEventQueue's code and
	TGTimerQueue's.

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
// FUNCTION: STBC 0x006df2d0 _$E463
// FUNCTION: STBC 0x006df2f0 _$E462
// FUNCTION: STBC 0x006de520 _$E36
// FUNCTION: STBC 0x006de530 _$E33
// FUNCTION: STBC 0x006de540 _$E35
// FUNCTION: STBC 0x006de550 _$E34
// FUNCTION: STBC 0x006de560 _$E42
// FUNCTION: STBC 0x006de570 _$E39
// FUNCTION: STBC 0x006de580 _$E41
// FUNCTION: STBC 0x006de590 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006de5a0 _$E90
// FUNCTION: STBC 0x006de5b0 _$E89
// FUNCTION: STBC 0x006de5c0 _$E94
// FUNCTION: STBC 0x006de5d0 _$E93
// FUNCTION: STBC 0x006de5e0 _$E114
// FUNCTION: STBC 0x006de5f0 _$E113
// FUNCTION: STBC 0x006de600 _$E118
// FUNCTION: STBC 0x006de610 _$E117
// FUNCTION: STBC 0x006de620 _$E122
// FUNCTION: STBC 0x006de630 _$E121
// FUNCTION: STBC 0x006de640 _$E126
// FUNCTION: STBC 0x006de650 _$E125
// FUNCTION: STBC 0x006de660 _$E132
// FUNCTION: STBC 0x006de670 _$E131
// FUNCTION: STBC 0x006de680 _$E143
// FUNCTION: STBC 0x006de690 _$E142
// FUNCTION: STBC 0x006de6a0 _$E157
// FUNCTION: STBC 0x006de6b0 _$E156
// FUNCTION: STBC 0x006de6c0 _$E162
// FUNCTION: STBC 0x006de6d0 _$E161
// FUNCTION: STBC 0x006de6e0 _$E171
// FUNCTION: STBC 0x006de6f0 _$E170
// FUNCTION: STBC 0x006de700 _$E175
// FUNCTION: STBC 0x006de710 _$E174
// FUNCTION: STBC 0x006de720 _$E182
// FUNCTION: STBC 0x006de730 _$E181
// FUNCTION: STBC 0x006de740 _$E189
// FUNCTION: STBC 0x006de750 _$E188
// FUNCTION: STBC 0x006de760 _$E199
// FUNCTION: STBC 0x006de770 _$E198
// FUNCTION: STBC 0x006de780 _$E203
// FUNCTION: STBC 0x006de790 _$E202
// FUNCTION: STBC 0x006de7a0 _$E208
// FUNCTION: STBC 0x006de7b0 _$E207
// FUNCTION: STBC 0x006de7c0 _$E213
// FUNCTION: STBC 0x006de7d0 _$E212
// FUNCTION: STBC 0x006de7e0 _$E222
// FUNCTION: STBC 0x006de7f0 _$E221
// FUNCTION: STBC 0x006de800 _$E226
// FUNCTION: STBC 0x006de810 _$E225
// FUNCTION: STBC 0x006de820 _$E233
// FUNCTION: STBC 0x006de830 _$E232
// FUNCTION: STBC 0x006de840 _$E237
// FUNCTION: STBC 0x006de850 _$E236
// FUNCTION: STBC 0x006de860 _$E243
// FUNCTION: STBC 0x006de870 _$E242
// FUNCTION: STBC 0x006de880 _$E247
// FUNCTION: STBC 0x006de890 _$E246
// FUNCTION: STBC 0x006de8a0 _$E251
// FUNCTION: STBC 0x006de8b0 _$E250
// FUNCTION: STBC 0x006de8c0 _$E255
// FUNCTION: STBC 0x006de8d0 _$E254
// FUNCTION: STBC 0x006de8e0 _$E259
// FUNCTION: STBC 0x006de8f0 _$E258
// FUNCTION: STBC 0x006de900 _$E263
// FUNCTION: STBC 0x006de910 _$E262
// FUNCTION: STBC 0x006de920 _$E267
// FUNCTION: STBC 0x006de930 _$E266
// FUNCTION: STBC 0x006de940 _$E271
// FUNCTION: STBC 0x006de950 _$E270
// FUNCTION: STBC 0x006de960 _$E275
// FUNCTION: STBC 0x006de970 _$E274
// FUNCTION: STBC 0x006de980 _$E279
// FUNCTION: STBC 0x006de990 _$E278
// FUNCTION: STBC 0x006de9a0 _$E284
// FUNCTION: STBC 0x006de9b0 _$E283
// FUNCTION: STBC 0x006de9c0 _$E289
// FUNCTION: STBC 0x006de9d0 _$E288
// FUNCTION: STBC 0x006de9e0 _$E293
// FUNCTION: STBC 0x006de9f0 _$E292
// FUNCTION: STBC 0x006dea00 _$E298
// FUNCTION: STBC 0x006dea10 _$E297
// FUNCTION: STBC 0x006dea20 _$E302
// FUNCTION: STBC 0x006dea30 _$E301
// FUNCTION: STBC 0x006dea40 _$E306
// FUNCTION: STBC 0x006dea50 _$E305
// FUNCTION: STBC 0x006dea60 _$E310
// FUNCTION: STBC 0x006dea70 _$E309
// FUNCTION: STBC 0x006dea80 _$E314
// FUNCTION: STBC 0x006dea90 _$E313
// FUNCTION: STBC 0x006deaa0 _$E319
// FUNCTION: STBC 0x006deab0 _$E318
// FUNCTION: STBC 0x006deac0 _$E323
// FUNCTION: STBC 0x006dead0 _$E322
// FUNCTION: STBC 0x006deae0 _$E327
// FUNCTION: STBC 0x006deaf0 _$E326
// FUNCTION: STBC 0x006deb00 _$E331
// FUNCTION: STBC 0x006deb10 _$E330
// FUNCTION: STBC 0x006deb20 _$E337
// FUNCTION: STBC 0x006deb30 _$E336
// FUNCTION: STBC 0x006deb40 _$E342
// FUNCTION: STBC 0x006deb50 _$E341
// FUNCTION: STBC 0x006deb60 _$E347
// FUNCTION: STBC 0x006deb70 _$E346
// FUNCTION: STBC 0x006deb80 _$E351
// FUNCTION: STBC 0x006deb90 _$E350
// FUNCTION: STBC 0x006deba0 _$E356
// FUNCTION: STBC 0x006debb0 _$E355
// FUNCTION: STBC 0x006debc0 _$E360
// FUNCTION: STBC 0x006debd0 _$E359
// FUNCTION: STBC 0x006debe0 _$E364
// FUNCTION: STBC 0x006debf0 _$E363
// FUNCTION: STBC 0x006dec00 _$E369
// FUNCTION: STBC 0x006dec10 _$E368
// FUNCTION: STBC 0x006dec20 _$E373
// FUNCTION: STBC 0x006dec30 _$E372
// FUNCTION: STBC 0x006dec40 _$E378
// FUNCTION: STBC 0x006dec50 _$E377
// FUNCTION: STBC 0x006dec60 _$E382
// FUNCTION: STBC 0x006dec70 _$E381
// FUNCTION: STBC 0x006dec80 _$E386
// FUNCTION: STBC 0x006dec90 _$E385
// FUNCTION: STBC 0x006deca0 _$E391
// FUNCTION: STBC 0x006decb0 _$E390
// FUNCTION: STBC 0x006decc0 _$E396
// FUNCTION: STBC 0x006decd0 _$E395
// FUNCTION: STBC 0x006dece0 _$E400
// FUNCTION: STBC 0x006decf0 _$E399
// FUNCTION: STBC 0x006ded00 _$E404
// FUNCTION: STBC 0x006ded10 _$E403
// FUNCTION: STBC 0x006ded20 _$E409
// FUNCTION: STBC 0x006ded30 _$E408
// FUNCTION: STBC 0x006ded40 _$E413
// FUNCTION: STBC 0x006ded50 _$E412
// FUNCTION: STBC 0x006ded60 _$E417
// FUNCTION: STBC 0x006ded70 _$E416
// FUNCTION: STBC 0x006ded80 _$E421
// FUNCTION: STBC 0x006ded90 _$E420
// FUNCTION: STBC 0x006deda0 _$E425
// FUNCTION: STBC 0x006dedb0 _$E424
// FUNCTION: STBC 0x006dedc0 _$E434
// FUNCTION: STBC 0x006dedd0 _$E433
// FUNCTION: STBC 0x006dede0 _$E439
// FUNCTION: STBC 0x006dedf0 _$E438
// FUNCTION: STBC 0x006dee00 _$E443
// FUNCTION: STBC 0x006dee10 _$E442
// FUNCTION: STBC 0x006dee20 _$E448
// FUNCTION: STBC 0x006dee30 _$E447
// FUNCTION: STBC 0x006dee40 _$E453
// FUNCTION: STBC 0x006dee50 _$E452

/*
================
TGTimerQueue::TGTimerQueue
================
*/
// FUNCTION: STBC 0x006dee60 ??0TGTimerQueue@@QAE@XZ
TGTimerQueue::TGTimerQueue( void ) {
	head = NULL;
	tail = NULL;
	count = 0;
}

/*
================
TGTimerQueue::~TGTimerQueue
================
*/
// FUNCTION: STBC 0x006dee70 ??1TGTimerQueue@@QAE@XZ
TGTimerQueue::~TGTimerQueue( void ) {
	DeleteAll();
}
/*
================
TGTimerQueue::Serialize

The first timer's ID, the last saved timer's ID and the number of timers
that are saved; a timer is saved when its event is.
================
*/
// FUNCTION: STBC 0x006dee80
bool TGTimerQueue::Serialize( TGStream *stream ) {
	TGTimer *first = head;
	while ( first != NULL && first->GetEvent()->IsNotSaved() ) {
		first = first->nextTimer;
	}
	int saved = 0;
	TGTimer *timer = first;
	TGTimer *last = first;
	for ( ; timer != NULL; timer = timer->nextTimer ) {
		if ( !timer->GetEvent()->IsNotSaved() ) {
			saved++;
			last = timer;
		}
	}
	stream->WriteID( first != NULL ? first->GetObjID() : 0 );
	stream->WriteID( last != NULL ? last->GetObjID() : 0 );
	stream->WriteLong( saved );
	return true;
}

/*
================
TGTimerQueue::UnSerialize

The timers are IDs until PostFixUp.
================
*/
// FUNCTION: STBC 0x006def00
bool TGTimerQueue::UnSerialize( TGStream *stream ) {
	DeleteAll();
	head = (TGTimer *)stream->ReadID();
	tail = (TGTimer *)stream->ReadID();
	count = stream->ReadLong();
	return true;
}

/*
================
TGTimerQueue::FixUpPointers

False while an ID names no object yet.
================
*/
// FUNCTION: STBC 0x006def40
bool TGTimerQueue::FixUpPointers( void ) {
	if ( head != NULL && TGObject::GetTGObjectPtr( (long)head ) == NULL ) {
		return false;
	}
	if ( tail != NULL && TGObject::GetTGObjectPtr( (long)tail ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TGTimerQueue::PostFixUp
================
*/
// FUNCTION: STBC 0x006def80
void TGTimerQueue::PostFixUp( void ) {
	head = head != NULL ? TGTimer::GetTGTimerPtr( (long)head ) : NULL;
	tail = tail != NULL ? TGTimer::GetTGTimerPtr( (long)tail ) : NULL;
}

/*
================
TGTimerQueue::ForgetAll

Forgets the timers without deleting them.
================
*/
// FUNCTION: STBC 0x006defc0
void TGTimerQueue::ForgetAll( void ) {
	head = NULL;
	tail = NULL;
	count = 0;
}

/*
================
TGTimerQueue::DeleteAll
================
*/
// FUNCTION: STBC 0x006defd0 ?DeleteAll@TGTimerQueue@@QAEXXZ
void TGTimerQueue::DeleteAll( void ) {
	while ( count != 0 ) {
		TGTimer *timer = head;
		RemoveHead();
		if ( timer != NULL ) {
			delete timer;
		}
	}
}

/*
================
TGTimerQueue::AddTimer

Links the timer in before the first one due at or after its time.
================
*/
// FUNCTION: STBC 0x006df000 ?AddTimer@TGTimerQueue@@QAE_NPAVTGTimer@@@Z
bool TGTimerQueue::AddTimer( TGTimer *timer ) {
	TGTimer *previous = NULL;
	TGTimer *current = GetHead();
	while ( current != NULL && current->GetNextTime() < timer->GetNextTime() ) {
		previous = current;
		current = current->nextTimer;
	}
	if ( current == NULL ) {
		if ( previous != NULL ) {
			tail->SetNextTimer( timer );
			tail = timer;
			timer->SetNextTimer( NULL );
			count++;
			return true;
		}
		head = timer;
		tail = timer;
		timer->SetNextTimer( NULL );
		count++;
		return true;
	}
	if ( previous != NULL ) {
		timer->SetNextTimer( previous->nextTimer );
		previous->SetNextTimer( timer );
		count++;
		return true;
	}
	timer->SetNextTimer( head );
	head = timer;
	count++;
	return true;
}

/*
================
TGTimerQueue::RemoveHead

Unlinks the timer due first and returns it; NULL when the list is empty.
================
*/
// FUNCTION: STBC 0x006df0a0 ?RemoveHead@TGTimerQueue@@QAEPAVTGTimer@@XZ
TGTimer *TGTimerQueue::RemoveHead( void ) {
	TGTimer *timer = head;
	if ( timer != NULL ) {
		head = timer->nextTimer;
		count--;
		if ( count == 0 ) {
			tail = NULL;
		}
	}
	return timer;
}

/*
================
TGTimerQueue::DeleteHead
================
*/
// FUNCTION: STBC 0x006df0c0 ?DeleteHead@TGTimerQueue@@QAEXXZ
void TGTimerQueue::DeleteHead( void ) {
	TGTimer *timer = RemoveHead();
	if ( timer != NULL ) {
		delete timer;
	}
}

/*
================
TGTimerQueue::RemoveTimer

Unlinks the timer of the ID; false when the list has none.
================
*/
// FUNCTION: STBC 0x006df0e0 ?RemoveTimer@TGTimerQueue@@QAE_NJ@Z
bool TGTimerQueue::RemoveTimer( long id ) {
	if ( GetHead() != NULL ) {
		TGTimer *previous = NULL;
		TGTimer *current = GetHead();
		while ( current->GetObjID() != id && current->nextTimer != NULL ) {
			previous = current;
			current = current->nextTimer;
		}
		if ( current->GetObjID() == id ) {
			if ( head == current ) {
				head = current->nextTimer;
			}
			if ( tail == current ) {
				tail = previous;
			}
			if ( previous != NULL ) {
				previous->SetNextTimer( current->nextTimer );
			}
			current->SetNextTimer( NULL );
			count--;
			return true;
		}
	}
	return false;
}

/*
================
TGTimerQueue::RemoveTimer

Unlinks the timer; false for NULL or a timer that is not in the list.
================
*/
// FUNCTION: STBC 0x006df150 ?RemoveTimer@TGTimerQueue@@QAE_NPAVTGTimer@@@Z
bool TGTimerQueue::RemoveTimer( TGTimer *timer ) {
	if ( timer == NULL ) {
		return false;
	}
	return RemoveTimer( timer->GetObjID() );
}

/*
================
TGTimerQueue::DeleteTimer

Unlinks the timer of the ID and deletes it.
================
*/
// FUNCTION: STBC 0x006df170 ?DeleteTimer@TGTimerQueue@@QAE_NJ@Z
bool TGTimerQueue::DeleteTimer( long id ) {
	if ( RemoveTimer( id ) == true ) {
		TGTimer *timer = TGTimer::GetTGTimerPtr( id );
		if ( timer != NULL ) {
			delete timer;
			return true;
		}
	}
	return false;
}

/*
================
TGTimerQueue::DeleteTimer

Unlinks the timer and deletes it; false for NULL.
================
*/
// FUNCTION: STBC 0x006df1a0 ?DeleteTimer@TGTimerQueue@@QAE_NPAVTGTimer@@@Z
bool TGTimerQueue::DeleteTimer( TGTimer *timer ) {
	if ( timer != NULL ) {
		RemoveTimer( timer );
		delete timer;
		return true;
	}
	return false;
}

/*
================
TGTimerQueue::DeleteTimersForDestination
================
*/
// FUNCTION: STBC 0x006df1d0
bool TGTimerQueue::DeleteTimersForDestination( TGEventHandlerObject *destination, int eventType ) {
	bool deleted = false;
	TGTimer *previous = NULL;
	TGTimer *timer = GetHead();
	while ( timer != NULL ) {
		TGEvent *event = timer->GetEvent();
		if ( event != NULL && event->GetDestination() == destination && ( eventType == 0 || eventType == event->GetEventType() ) ) {
			DeleteTimer( timer->GetObjID() );
			deleted = true;
			timer = previous;
		}
		previous = timer;
		timer = timer != NULL ? timer->nextTimer : GetHead();
	}
	return deleted;
}

/*
================
TGTimerQueue::ClearSource
================
*/
// FUNCTION: STBC 0x006df230
bool TGTimerQueue::ClearSource( TGObject *source ) {
	bool found = false;
	TGTimer *timer = GetHead();
	while ( timer != NULL ) {
		TGEvent *event = timer->GetEvent();
		if ( event != NULL && event->GetSource() == source ) {
			event->SetSource( NULL );
			found = true;
		}
		timer = timer != NULL ? timer->nextTimer : GetHead();
	}
	return found;
}

/*
================
TGTimerQueue::IsInQueue
================
*/
// FUNCTION: STBC 0x006df270
bool TGTimerQueue::IsInQueue( TGTimer *timer ) {
	for ( TGTimer *current = GetHead(); current != NULL; current = current->nextTimer ) {
		if ( timer == current ) {
			return true;
		}
	}
	return false;
}

/*
================
TGTimerQueue::IsValid

Head and tail are both set or both clear, and the chain is not longer than
the count.
================
*/
// FUNCTION: STBC 0x006df290
bool TGTimerQueue::IsValid( void ) {
	if ( ( head != NULL && tail != NULL ) || ( head == NULL && tail == NULL ) ) {
		int numTimers = 0;
		for ( TGTimer *timer = GetHead(); timer != NULL && numTimers <= count; timer = timer->nextTimer ) {
			numTimers++;
		}
		return numTimers > count ? false : true;
	}
	return false;
}
