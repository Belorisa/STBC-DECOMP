/*
===============================================================================

	TGEventQueue.cpp

===============================================================================
*/

#include <iostream>
#include "TGEventManager.h"
#include "TGEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006de4f0 _$E461
// FUNCTION: STBC 0x006de510 _$E460
// FUNCTION: STBC 0x006dd870 _$E36
// FUNCTION: STBC 0x006dd880 _$E33
// FUNCTION: STBC 0x006dd890 _$E35
// FUNCTION: STBC 0x006dd8a0 _$E34
// FUNCTION: STBC 0x006dd8b0 _$E42
// FUNCTION: STBC 0x006dd8c0 _$E39
// FUNCTION: STBC 0x006dd8d0 _$E41
// FUNCTION: STBC 0x006dd8e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006dd8f0 _$E88
// FUNCTION: STBC 0x006dd900 _$E87
// FUNCTION: STBC 0x006dd910 _$E92
// FUNCTION: STBC 0x006dd920 _$E91
// FUNCTION: STBC 0x006dd930 _$E112
// FUNCTION: STBC 0x006dd940 _$E111
// FUNCTION: STBC 0x006dd950 _$E116
// FUNCTION: STBC 0x006dd960 _$E115
// FUNCTION: STBC 0x006dd970 _$E120
// FUNCTION: STBC 0x006dd980 _$E119
// FUNCTION: STBC 0x006dd990 _$E124
// FUNCTION: STBC 0x006dd9a0 _$E123
// FUNCTION: STBC 0x006dd9b0 _$E130
// FUNCTION: STBC 0x006dd9c0 _$E129
// FUNCTION: STBC 0x006dd9d0 _$E141
// FUNCTION: STBC 0x006dd9e0 _$E140
// FUNCTION: STBC 0x006dd9f0 _$E155
// FUNCTION: STBC 0x006dda00 _$E154
// FUNCTION: STBC 0x006dda10 _$E160
// FUNCTION: STBC 0x006dda20 _$E159
// FUNCTION: STBC 0x006dda30 _$E169
// FUNCTION: STBC 0x006dda40 _$E168
// FUNCTION: STBC 0x006dda50 _$E173
// FUNCTION: STBC 0x006dda60 _$E172
// FUNCTION: STBC 0x006dda70 _$E180
// FUNCTION: STBC 0x006dda80 _$E179
// FUNCTION: STBC 0x006dda90 _$E187
// FUNCTION: STBC 0x006ddaa0 _$E186
// FUNCTION: STBC 0x006ddab0 _$E197
// FUNCTION: STBC 0x006ddac0 _$E196
// FUNCTION: STBC 0x006ddad0 _$E201
// FUNCTION: STBC 0x006ddae0 _$E200
// FUNCTION: STBC 0x006ddaf0 _$E206
// FUNCTION: STBC 0x006ddb00 _$E205
// FUNCTION: STBC 0x006ddb10 _$E211
// FUNCTION: STBC 0x006ddb20 _$E210
// FUNCTION: STBC 0x006ddb30 _$E220
// FUNCTION: STBC 0x006ddb40 _$E219
// FUNCTION: STBC 0x006ddb50 _$E224
// FUNCTION: STBC 0x006ddb60 _$E223
// FUNCTION: STBC 0x006ddb70 _$E231
// FUNCTION: STBC 0x006ddb80 _$E230
// FUNCTION: STBC 0x006ddb90 _$E235
// FUNCTION: STBC 0x006ddba0 _$E234
// FUNCTION: STBC 0x006ddbb0 _$E241
// FUNCTION: STBC 0x006ddbc0 _$E240
// FUNCTION: STBC 0x006ddbd0 _$E245
// FUNCTION: STBC 0x006ddbe0 _$E244
// FUNCTION: STBC 0x006ddbf0 _$E249
// FUNCTION: STBC 0x006ddc00 _$E248
// FUNCTION: STBC 0x006ddc10 _$E253
// FUNCTION: STBC 0x006ddc20 _$E252
// FUNCTION: STBC 0x006ddc30 _$E257
// FUNCTION: STBC 0x006ddc40 _$E256
// FUNCTION: STBC 0x006ddc50 _$E261
// FUNCTION: STBC 0x006ddc60 _$E260
// FUNCTION: STBC 0x006ddc70 _$E265
// FUNCTION: STBC 0x006ddc80 _$E264
// FUNCTION: STBC 0x006ddc90 _$E269
// FUNCTION: STBC 0x006ddca0 _$E268
// FUNCTION: STBC 0x006ddcb0 _$E273
// FUNCTION: STBC 0x006ddcc0 _$E272
// FUNCTION: STBC 0x006ddcd0 _$E277
// FUNCTION: STBC 0x006ddce0 _$E276
// FUNCTION: STBC 0x006ddcf0 _$E282
// FUNCTION: STBC 0x006ddd00 _$E281
// FUNCTION: STBC 0x006ddd10 _$E287
// FUNCTION: STBC 0x006ddd20 _$E286
// FUNCTION: STBC 0x006ddd30 _$E291
// FUNCTION: STBC 0x006ddd40 _$E290
// FUNCTION: STBC 0x006ddd50 _$E296
// FUNCTION: STBC 0x006ddd60 _$E295
// FUNCTION: STBC 0x006ddd70 _$E300
// FUNCTION: STBC 0x006ddd80 _$E299
// FUNCTION: STBC 0x006ddd90 _$E304
// FUNCTION: STBC 0x006ddda0 _$E303
// FUNCTION: STBC 0x006dddb0 _$E308
// FUNCTION: STBC 0x006dddc0 _$E307
// FUNCTION: STBC 0x006dddd0 _$E312
// FUNCTION: STBC 0x006ddde0 _$E311
// FUNCTION: STBC 0x006dddf0 _$E317
// FUNCTION: STBC 0x006dde00 _$E316
// FUNCTION: STBC 0x006dde10 _$E321
// FUNCTION: STBC 0x006dde20 _$E320
// FUNCTION: STBC 0x006dde30 _$E325
// FUNCTION: STBC 0x006dde40 _$E324
// FUNCTION: STBC 0x006dde50 _$E329
// FUNCTION: STBC 0x006dde60 _$E328
// FUNCTION: STBC 0x006dde70 _$E335
// FUNCTION: STBC 0x006dde80 _$E334
// FUNCTION: STBC 0x006dde90 _$E340
// FUNCTION: STBC 0x006ddea0 _$E339
// FUNCTION: STBC 0x006ddeb0 _$E345
// FUNCTION: STBC 0x006ddec0 _$E344
// FUNCTION: STBC 0x006dded0 _$E349
// FUNCTION: STBC 0x006ddee0 _$E348
// FUNCTION: STBC 0x006ddef0 _$E354
// FUNCTION: STBC 0x006ddf00 _$E353
// FUNCTION: STBC 0x006ddf10 _$E358
// FUNCTION: STBC 0x006ddf20 _$E357
// FUNCTION: STBC 0x006ddf30 _$E362
// FUNCTION: STBC 0x006ddf40 _$E361
// FUNCTION: STBC 0x006ddf50 _$E367
// FUNCTION: STBC 0x006ddf60 _$E366
// FUNCTION: STBC 0x006ddf70 _$E371
// FUNCTION: STBC 0x006ddf80 _$E370
// FUNCTION: STBC 0x006ddf90 _$E376
// FUNCTION: STBC 0x006ddfa0 _$E375
// FUNCTION: STBC 0x006ddfb0 _$E380
// FUNCTION: STBC 0x006ddfc0 _$E379
// FUNCTION: STBC 0x006ddfd0 _$E384
// FUNCTION: STBC 0x006ddfe0 _$E383
// FUNCTION: STBC 0x006ddff0 _$E389
// FUNCTION: STBC 0x006de000 _$E388
// FUNCTION: STBC 0x006de010 _$E394
// FUNCTION: STBC 0x006de020 _$E393
// FUNCTION: STBC 0x006de030 _$E398
// FUNCTION: STBC 0x006de040 _$E397
// FUNCTION: STBC 0x006de050 _$E402
// FUNCTION: STBC 0x006de060 _$E401
// FUNCTION: STBC 0x006de070 _$E407
// FUNCTION: STBC 0x006de080 _$E406
// FUNCTION: STBC 0x006de090 _$E411
// FUNCTION: STBC 0x006de0a0 _$E410
// FUNCTION: STBC 0x006de0b0 _$E415
// FUNCTION: STBC 0x006de0c0 _$E414
// FUNCTION: STBC 0x006de0d0 _$E419
// FUNCTION: STBC 0x006de0e0 _$E418
// FUNCTION: STBC 0x006de0f0 _$E423
// FUNCTION: STBC 0x006de100 _$E422
// FUNCTION: STBC 0x006de110 _$E432
// FUNCTION: STBC 0x006de120 _$E431
// FUNCTION: STBC 0x006de130 _$E437
// FUNCTION: STBC 0x006de140 _$E436
// FUNCTION: STBC 0x006de150 _$E441
// FUNCTION: STBC 0x006de160 _$E440
// FUNCTION: STBC 0x006de170 _$E446
// FUNCTION: STBC 0x006de180 _$E445
// FUNCTION: STBC 0x006de190 _$E451
// FUNCTION: STBC 0x006de1a0 _$E450

/*
================
TGEventQueue::TGEventQueue
================
*/
// FUNCTION: STBC 0x006de1b0
TGEventQueue::TGEventQueue( void ) {
	head = NULL;
	tail = NULL;
	count = 0;
}

/*
================
TGEventQueue::~TGEventQueue
================
*/
// FUNCTION: STBC 0x006de1c0
TGEventQueue::~TGEventQueue( void ) {
	Clear();
}

/*
================
TGEventQueue::Serialize

The first event's ID, the last saved event's ID and the number of events that are saved.
================
*/
// FUNCTION: STBC 0x006de1d0
bool TGEventQueue::Serialize( TGStream *stream ) {
	int saved = 0;
	TGEvent *first = head;
	// BUG: spins forever when the first event is not saved; it was meant to skip them
	while ( first != NULL && first->IsNotSaved() ) {
	}
	TGEvent *last = first;
	TGEvent *event;
	for ( event = first; event != NULL; event = event->nextEvent ) {
		if ( !event->IsNotSaved() ) {
			last = event;
			saved++;
		}
	}
	stream->WriteID( first != NULL ? first->GetObjID() : 0 );
	stream->WriteID( last != NULL ? last->GetObjID() : 0 );
	stream->WriteInt( saved );
	return true;
}

/*
================
TGEventQueue::UnSerialize

The events are IDs until PostFixUp.
================
*/
// FUNCTION: STBC 0x006de240
bool TGEventQueue::UnSerialize( TGStream *stream ) {
	Clear();
	head = (TGEvent *)stream->ReadID();
	tail = (TGEvent *)stream->ReadID();
	count = stream->ReadInt();
	return true;
}

/*
================
TGEventQueue::FixUpPointers

False while an ID names no event yet.
================
*/
// FUNCTION: STBC 0x006de280
bool TGEventQueue::FixUpPointers( void ) {
	if ( head != NULL && TGEvent::GetTGEventPtr( (long)head ) == NULL ) {
		return false;
	}
	if ( tail != NULL && TGEvent::GetTGEventPtr( (long)tail ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TGEventQueue::PostFixUp
================
*/
// FUNCTION: STBC 0x006de2c0
void TGEventQueue::PostFixUp( void ) {
	head = head != NULL ? TGEvent::GetTGEventPtr( (long)head ) : NULL;
	tail = tail != NULL ? TGEvent::GetTGEventPtr( (long)tail ) : NULL;
}

/*
================
TGEventQueue::Forget

Empties the queue without dropping the references.
================
*/
// FUNCTION: STBC 0x006de300
void TGEventQueue::Forget( void ) {
	head = NULL;
	tail = NULL;
	count = 0;
}

/*
================
TGEventQueue::Clear

Drops every event.
================
*/
// FUNCTION: STBC 0x006de310
void TGEventQueue::Clear( void ) {
	while ( count != 0 ) {
		RemoveHead();
	}
}

/*
================
TGEventQueue::AddEvent

Appends the event; the queue holds a reference to it.
================
*/
// FUNCTION: STBC 0x006de330
bool TGEventQueue::AddEvent( TGEvent *event ) {
	event->IncRefCount();
	if ( tail != NULL ) {
		tail->SetNextEvent(event);
		tail = event;
		event->SetNextEvent(NULL);
		count++;
		return true;
	}
	tail = event;
	head = event;
	event->SetNextEvent(NULL);
	count++;
	return true;
}

/*
================
TGEventQueue::RemoveHead

Drops the first event and the queue's reference to it.
================
*/
// FUNCTION: STBC 0x006de370
void TGEventQueue::RemoveHead( void ) {
	if ( head != NULL ) {
		TGEvent *event = head;
		head = event->nextEvent;
		count--;
		event->DecRefCount();
		if ( count == 0 ) {
			head = NULL;
			tail = NULL;
		}
	}
}

/*
================
TGEventQueue::RemoveEventByID

Takes the event with the ID out of the queue and drops the queue's
reference to it; false when the queue does not hold it.
================
*/
// FUNCTION: STBC 0x006de3a0
bool TGEventQueue::RemoveEventByID( long eventID ) {
	if ( head != NULL ) {
		TGEvent *previous = NULL;
		TGEvent *current = head;
		while ( current->GetObjID() != eventID && current->nextEvent != NULL ) {
			previous = current;
			current = current->nextEvent;
		}
		if ( current->GetObjID() == eventID ) {
			if ( head == current ) {
				head = current->nextEvent;
			}
			if ( tail == current ) {
				tail = previous;
			}
			if ( previous != NULL ) {
				previous->SetNextEvent(current->nextEvent);
			}
			current->DecRefCount();
			count--;
			return true;
		}
	}
	return false;
}

/*
================
TGEventQueue::RemoveEvent
================
*/
// FUNCTION: STBC 0x006de410
bool TGEventQueue::RemoveEvent( TGEvent *event ) {
	return RemoveEventByID( event->GetObjID() );
}

/*
================
TGEventQueue::RemoveEvents

Takes out the events sent to the destination, of the type when it is not 0;
true when there was one.
================
*/
// FUNCTION: STBC 0x006de420
bool TGEventQueue::RemoveEvents( TGEventHandlerObject *destination, int eventType ) {
	bool removed = false;
	if ( count == 0 ) {
		return false;
	}
	TGEvent *previous = NULL;
	TGEvent *current = head;
	while ( current != NULL ) {
		while ( current != NULL && current->GetDestination() != destination ) {
			previous = current;
			current = current->nextEvent;
		}
		if ( current != NULL ) {
			if ( eventType != 0 && current->GetEventType() != eventType ) {
				// BUG: previous is not moved on, so a later removal unlinks from the wrong event
				current = current->nextEvent;
			} else {
				if ( head == current ) {
					head = current->nextEvent;
				}
				if ( tail == current ) {
					tail = previous;
				}
				if ( previous != NULL ) {
					previous->SetNextEvent(current->nextEvent);
				}
				current->DecRefCount();
				count--;
				if ( previous != NULL ) {
					current = previous;
				} else {
					current = head;
				}
				removed = true;
			}
		}
	}
	return removed;
}

/*
================
TGEventQueue::ClearSource

Clears the source of every event that has this one; true when there was one.
================
*/
// FUNCTION: STBC 0x006de4b0
bool TGEventQueue::ClearSource( TGObject *source ) {
	bool found = false;
	TGEvent *event = head;
	while ( event != NULL ) {
		while ( event != NULL && event->GetSource() != source ) {
			event = event->nextEvent;
		}
		if ( event != NULL ) {
			event->SetSource( NULL );
			found = true;
		}
	}
	return found;
}
