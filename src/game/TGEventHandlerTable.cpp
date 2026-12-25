/*
===============================================================================

	TGEventHandlerTable.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGEventHandlerTable.h"
#include "TGEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006d85a0 _$E419
// FUNCTION: STBC 0x006d85c0 _$E418
// FUNCTION: STBC 0x006d71f0 _$E32
// FUNCTION: STBC 0x006d7200 _$E29
// FUNCTION: STBC 0x006d7210 _$E31
// FUNCTION: STBC 0x006d7220 _$E30
// FUNCTION: STBC 0x006d7230 _$E38
// FUNCTION: STBC 0x006d7240 _$E35
// FUNCTION: STBC 0x006d7250 _$E37
// FUNCTION: STBC 0x006d7260 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006d7270 _$E63
// FUNCTION: STBC 0x006d7280 _$E62
// FUNCTION: STBC 0x006d7290 _$E67
// FUNCTION: STBC 0x006d72a0 _$E66
// FUNCTION: STBC 0x006d72b0 _$E71
// FUNCTION: STBC 0x006d72c0 _$E70
// FUNCTION: STBC 0x006d72d0 _$E75
// FUNCTION: STBC 0x006d72e0 _$E74
// FUNCTION: STBC 0x006d72f0 _$E79
// FUNCTION: STBC 0x006d7300 _$E78
// FUNCTION: STBC 0x006d7310 _$E83
// FUNCTION: STBC 0x006d7320 _$E82
// FUNCTION: STBC 0x006d7330 _$E105
// FUNCTION: STBC 0x006d7340 _$E104
// FUNCTION: STBC 0x006d7350 _$E112
// FUNCTION: STBC 0x006d7360 _$E111
// FUNCTION: STBC 0x006d7370 _$E125
// FUNCTION: STBC 0x006d7380 _$E124
// FUNCTION: STBC 0x006d7390 _$E130
// FUNCTION: STBC 0x006d73a0 _$E129
// FUNCTION: STBC 0x006d73b0 _$E217
// FUNCTION: STBC 0x006d73c0 _$E216
// FUNCTION: STBC 0x006d73d0 _$E221
// FUNCTION: STBC 0x006d73e0 _$E220
// FUNCTION: STBC 0x006d73f0 _$E225
// FUNCTION: STBC 0x006d7400 _$E224
// FUNCTION: STBC 0x006d7410 _$E232
// FUNCTION: STBC 0x006d7420 _$E231
// FUNCTION: STBC 0x006d7430 _$E254
// FUNCTION: STBC 0x006d7440 _$E253
// FUNCTION: STBC 0x006d7450 _$E258
// FUNCTION: STBC 0x006d7460 _$E257
// FUNCTION: STBC 0x006d7470 _$E135
// FUNCTION: STBC 0x006d7480 _$E134
// FUNCTION: STBC 0x006d7490 _$E243
// FUNCTION: STBC 0x006d74a0 _$E242
// FUNCTION: STBC 0x006d74b0 _$E247
// FUNCTION: STBC 0x006d74c0 _$E246
// FUNCTION: STBC 0x006d74d0 _$E270
// FUNCTION: STBC 0x006d74e0 _$E269
// FUNCTION: STBC 0x006d74f0 _$E277
// FUNCTION: STBC 0x006d7500 _$E276
// FUNCTION: STBC 0x006d7510 _$E317
// FUNCTION: STBC 0x006d7520 _$E316
// FUNCTION: STBC 0x006d7530 _$E323
// FUNCTION: STBC 0x006d7540 _$E322
// FUNCTION: STBC 0x006d7550 _$E262
// FUNCTION: STBC 0x006d7560 _$E261
// FUNCTION: STBC 0x006d7570 _$E266
// FUNCTION: STBC 0x006d7580 _$E265
// FUNCTION: STBC 0x006d7590 _$E281
// FUNCTION: STBC 0x006d75a0 _$E280
// FUNCTION: STBC 0x006d75b0 _$E285
// FUNCTION: STBC 0x006d75c0 _$E284
// FUNCTION: STBC 0x006d75d0 _$E289
// FUNCTION: STBC 0x006d75e0 _$E288
// FUNCTION: STBC 0x006d75f0 _$E293
// FUNCTION: STBC 0x006d7600 _$E292
// FUNCTION: STBC 0x006d7610 _$E297
// FUNCTION: STBC 0x006d7620 _$E296
// FUNCTION: STBC 0x006d7630 _$E301
// FUNCTION: STBC 0x006d7640 _$E300
// FUNCTION: STBC 0x006d7650 _$E305
// FUNCTION: STBC 0x006d7660 _$E304
// FUNCTION: STBC 0x006d7670 _$E309
// FUNCTION: STBC 0x006d7680 _$E308
// FUNCTION: STBC 0x006d7690 _$E140
// FUNCTION: STBC 0x006d76a0 _$E139
// FUNCTION: STBC 0x006d76b0 _$E313
// FUNCTION: STBC 0x006d76c0 _$E312
// FUNCTION: STBC 0x006d76d0 _$E145
// FUNCTION: STBC 0x006d76e0 _$E144
// FUNCTION: STBC 0x006d76f0 _$E327
// FUNCTION: STBC 0x006d7700 _$E326
// FUNCTION: STBC 0x006d7710 _$E331
// FUNCTION: STBC 0x006d7720 _$E330
// FUNCTION: STBC 0x006d7730 _$E335
// FUNCTION: STBC 0x006d7740 _$E334
// FUNCTION: STBC 0x006d7750 _$E339
// FUNCTION: STBC 0x006d7760 _$E338
// FUNCTION: STBC 0x006d7770 _$E154
// FUNCTION: STBC 0x006d7780 _$E153
// FUNCTION: STBC 0x006d7790 _$E343
// FUNCTION: STBC 0x006d77a0 _$E342
// FUNCTION: STBC 0x006d77b0 _$E347
// FUNCTION: STBC 0x006d77c0 _$E346
// FUNCTION: STBC 0x006d77d0 _$E351
// FUNCTION: STBC 0x006d77e0 _$E350
// FUNCTION: STBC 0x006d77f0 _$E160
// FUNCTION: STBC 0x006d7800 _$E159
// FUNCTION: STBC 0x006d7810 _$E165
// FUNCTION: STBC 0x006d7820 _$E164
// FUNCTION: STBC 0x006d7830 _$E175
// FUNCTION: STBC 0x006d7840 _$E174
// FUNCTION: STBC 0x006d7850 _$E355
// FUNCTION: STBC 0x006d7860 _$E354
// FUNCTION: STBC 0x006d7870 _$E180
// FUNCTION: STBC 0x006d7880 _$E179
// FUNCTION: STBC 0x006d7890 _$E359
// FUNCTION: STBC 0x006d78a0 _$E358
// FUNCTION: STBC 0x006d78b0 _$E363
// FUNCTION: STBC 0x006d78c0 _$E362
// FUNCTION: STBC 0x006d78d0 _$E185
// FUNCTION: STBC 0x006d78e0 _$E184
// FUNCTION: STBC 0x006d78f0 _$E367
// FUNCTION: STBC 0x006d7900 _$E366
// FUNCTION: STBC 0x006d7910 _$E170
// FUNCTION: STBC 0x006d7920 _$E169
// FUNCTION: STBC 0x006d7930 _$E371
// FUNCTION: STBC 0x006d7940 _$E370
// FUNCTION: STBC 0x006d7950 _$E375
// FUNCTION: STBC 0x006d7960 _$E374
// FUNCTION: STBC 0x006d7970 _$E190
// FUNCTION: STBC 0x006d7980 _$E189
// FUNCTION: STBC 0x006d7990 _$E195
// FUNCTION: STBC 0x006d79a0 _$E194
// FUNCTION: STBC 0x006d79b0 _$E379
// FUNCTION: STBC 0x006d79c0 _$E378
// FUNCTION: STBC 0x006d79d0 _$E383
// FUNCTION: STBC 0x006d79e0 _$E382
// FUNCTION: STBC 0x006d79f0 _$E387
// FUNCTION: STBC 0x006d7a00 _$E386
// FUNCTION: STBC 0x006d7a10 _$E391
// FUNCTION: STBC 0x006d7a20 _$E390
// FUNCTION: STBC 0x006d7a30 _$E395
// FUNCTION: STBC 0x006d7a40 _$E394
// FUNCTION: STBC 0x006d7a50 _$E399
// FUNCTION: STBC 0x006d7a60 _$E398
// FUNCTION: STBC 0x006d7a70 _$E403
// FUNCTION: STBC 0x006d7a80 _$E402
// FUNCTION: STBC 0x006d7a90 _$E407
// FUNCTION: STBC 0x006d7aa0 _$E406
// FUNCTION: STBC 0x006d7ab0 _$E200
// FUNCTION: STBC 0x006d7ac0 _$E199
// FUNCTION: STBC 0x006d7ad0 _$E411
// FUNCTION: STBC 0x006d7ae0 _$E410
// FUNCTION: STBC 0x006d7af0 _$E205
// FUNCTION: STBC 0x006d7b00 _$E204
// FUNCTION: STBC 0x006d7b10 _$E210
// FUNCTION: STBC 0x006d7b20 _$E209

/*
================
TGEventHandlerTable::TGEventHandlerTable
================
*/
// FUNCTION: STBC 0x006d7b30
TGEventHandlerTable::TGEventHandlerTable( void ) {
	parent = NULL;
}

/*
================
TGEventHandlerTable::~TGEventHandlerTable
================
*/
// FUNCTION: STBC 0x006d7b80
TGEventHandlerTable::~TGEventHandlerTable( void ) {
	RemoveAllHandlers();
	parent = NULL;
}

/*
================
TGEventHandlerTable::Serialize

The number of event types, then for each the type, the number of its
handlers and the handlers.
================
*/
// FUNCTION: STBC 0x006d7c30
bool TGEventHandlerTable::Serialize( TGStream *stream ) {
	stream->WriteInt( handlers.GetCount() );

	NiTMapIterator pos = handlers.GetFirstPos();
	while ( pos != NULL ) {
		int eventType;
		TGHandler *first;
		handlers.GetNext( pos, eventType, first );
		stream->WriteInt( eventType );

		int numHandlers = 0;
		TGHandler *handler;
		for ( handler = first; handler != NULL; handler = handler->next ) {
			numHandlers++;
		}
		stream->WriteInt( numHandlers );

		for ( handler = first; handler != NULL; handler = handler->next ) {
			handler->Serialize( stream );
		}
	}
	return true;
}

/*
================
TGEventHandlerTable::UnSerialize

Reads what Serialize wrote, keeping the order of each list.
================
*/
// FUNCTION: STBC 0x006d7d00
bool TGEventHandlerTable::UnSerialize( TGStream *stream ) {
	bool result = true;

	int numTypes = stream->ReadInt();
	for ( int i = 0; i < numTypes; i++ ) {
		int eventType = stream->ReadInt();
		int numHandlers = stream->ReadInt();

		TGHandler *last = NULL;
		for ( int j = 0; j < numHandlers; j++ ) {
			TGHandler *handler = new TGHandler;
			if ( handler == NULL ) {
				result = false;
				continue;
			}
			if ( !handler->UnSerialize( stream ) ) {
				result = false;
			}

			if ( j == 0 ) {
				handlers.SetAt( eventType, handler );
				last = handler;
			} else {
				last->next = handler;
				last = handler;
			}
		}
	}
	return result;
}

/*
================
TGEventHandlerTable::AddHandler

Puts a new handler at the head of the event type's list: a registered C++
handler, or a Python one, called as a function or as a method.
================
*/
// FUNCTION: STBC 0x006d7eb0
bool TGEventHandlerTable::AddHandler( int eventType, char *name, bool registered, bool method ) {
	TGHandler *handler = new TGHandler;
	if ( handler == NULL ) {
		return false;
	}

	if ( registered ) {
		handler->SetCHandler( name, method );
	} else {
		handler->SetPythonFunction( name, method );
	}

	TGHandler *first;
	if ( handlers.GetAt( eventType, first ) ) {
		handler->next = first;
	}
	handlers.SetAt( eventType, handler );
	return true;
}

/*
================
TGEventHandlerTable::RemoveHandler

Unlinks the handler of the event type with the name: a registered C++
handler when one is registered under it, else a Python one. A handler that
is running is only marked; it deletes itself when it returns.
================
*/
// FUNCTION: STBC 0x006d8010
bool TGEventHandlerTable::RemoveHandler( int eventType, char *name ) {
	TGHandler *handler = GetHandlers( eventType );
	TGHandler *prev = NULL;

	TGHandlerFunction function = handlerRegistry.Find( TGHashString( name ) );
	if ( function != NULL ) {
		while ( handler != NULL && function != handler->cFunction ) {
			prev = handler;
			handler = handler->next;
		}
	} else {
		while ( handler != NULL && strcmp( name, handler->pythonName ) != 0 ) {
			prev = handler;
			handler = handler->next;
		}
	}

	if ( handler == NULL ) {
		return false;
	}

	if ( prev == NULL ) {
		if ( handler->next != NULL ) {
			handlers.SetAt( eventType, handler->next );
		} else {
			handlers.RemoveAt( eventType );
		}
	} else {
		prev->next = handler->next;
	}

	if ( handler->IsCalling() == true ) {
		handler->SetDeletePending();
		return true;
	}
	delete handler;
	return true;
}

/*
================
TGEventHandlerTable::GetHandlers

The newest handler of the event type, or NULL.
================
*/
// FUNCTION: STBC 0x006d8230
TGHandler *TGEventHandlerTable::GetHandlers( int eventType ) {
	TGHandler *handler;
	if ( handlers.GetAt( eventType, handler ) ) {
		return handler;
	}
	return NULL;
}

/*
================
TGEventHandlerTable::FindHandlers

The handlers of the event type in this table or the nearest parent that has
any; owner receives that table (the last one searched when none has).
================
*/
// FUNCTION: STBC 0x006d8270
TGHandler *TGEventHandlerTable::FindHandlers( int eventType, TGEventHandlerTable **owner ) {
	TGEventHandlerTable *table = this;
	TGHandler *handler = table->GetHandlers( eventType );
	while ( handler == NULL && table->parent != NULL ) {
		table = table->parent;
		handler = table->GetHandlers( eventType );
	}
	*owner = table;
	return handler;
}

/*
================
TGEventHandlerTable::RemoveAllHandlers

Running handlers are only marked, as in RemoveHandler.
================
*/
// FUNCTION: STBC 0x006d82b0
void TGEventHandlerTable::RemoveAllHandlers( void ) {
	while ( handlers.GetCount() != 0 ) {
		NiTMapIterator pos = handlers.GetFirstPos();
		int eventType;
		TGHandler *handler;
		handlers.GetNext( pos, eventType, handler );

		while ( handler != NULL ) {
			TGHandler *next = handler->next;
			if ( handler->IsCalling() == true ) {
				handler->SetDeletePending();
			} else {
				delete handler;
			}
			handler = next;
		}
		handlers.RemoveAt( eventType );
	}
}

/*
================
TGEventHandlerTable::CallNextHandler

Passes the event on from the handler running: to the next one in its list,
else to the handlers of the type in the parent tables.
================
*/
// FUNCTION: STBC 0x006d83e0
bool TGEventHandlerTable::CallNextHandler( TGEvent *event, TGEventHandlerObject *object ) {
	TGHandler *handler = event->currentHandler;
	if ( handler->next != NULL ) {
		event->currentHandler = handler->next;
		event->currentHandler->Call( event, object );
	} else if ( parent != NULL ) {
		TGEventHandlerTable *table = event->currentTable;
		event->currentHandler = parent->FindHandlers( event->GetEventType(), &event->currentTable );
		if ( event->currentHandler != NULL ) {
			event->currentHandler->Call( event, object );
		}
		event->currentTable = table;
	}
	event->currentHandler = handler;
	return true;
}
