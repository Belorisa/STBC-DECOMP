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
// FUNCTION: STBC 0x006d85a0 _$E459
// FUNCTION: STBC 0x006d85c0 _$E458
// FUNCTION: STBC 0x006d71f0 _$E36
// FUNCTION: STBC 0x006d7200 _$E33
// FUNCTION: STBC 0x006d7210 _$E35
// FUNCTION: STBC 0x006d7220 _$E34
// FUNCTION: STBC 0x006d7230 _$E42
// FUNCTION: STBC 0x006d7240 _$E39
// FUNCTION: STBC 0x006d7250 _$E41
// FUNCTION: STBC 0x006d7260 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006d7270 _$E86
// FUNCTION: STBC 0x006d7280 _$E85
// FUNCTION: STBC 0x006d7290 _$E90
// FUNCTION: STBC 0x006d72a0 _$E89
// FUNCTION: STBC 0x006d72b0 _$E110
// FUNCTION: STBC 0x006d72c0 _$E109
// FUNCTION: STBC 0x006d72d0 _$E114
// FUNCTION: STBC 0x006d72e0 _$E113
// FUNCTION: STBC 0x006d72f0 _$E118
// FUNCTION: STBC 0x006d7300 _$E117
// FUNCTION: STBC 0x006d7310 _$E122
// FUNCTION: STBC 0x006d7320 _$E121
// FUNCTION: STBC 0x006d7330 _$E128
// FUNCTION: STBC 0x006d7340 _$E127
// FUNCTION: STBC 0x006d7350 _$E139
// FUNCTION: STBC 0x006d7360 _$E138
// FUNCTION: STBC 0x006d7370 _$E153
// FUNCTION: STBC 0x006d7380 _$E152
// FUNCTION: STBC 0x006d7390 _$E158
// FUNCTION: STBC 0x006d73a0 _$E157
// FUNCTION: STBC 0x006d73b0 _$E167
// FUNCTION: STBC 0x006d73c0 _$E166
// FUNCTION: STBC 0x006d73d0 _$E171
// FUNCTION: STBC 0x006d73e0 _$E170
// FUNCTION: STBC 0x006d73f0 _$E178
// FUNCTION: STBC 0x006d7400 _$E177
// FUNCTION: STBC 0x006d7410 _$E185
// FUNCTION: STBC 0x006d7420 _$E184
// FUNCTION: STBC 0x006d7430 _$E195
// FUNCTION: STBC 0x006d7440 _$E194
// FUNCTION: STBC 0x006d7450 _$E199
// FUNCTION: STBC 0x006d7460 _$E198
// FUNCTION: STBC 0x006d7470 _$E204
// FUNCTION: STBC 0x006d7480 _$E203
// FUNCTION: STBC 0x006d7490 _$E209
// FUNCTION: STBC 0x006d74a0 _$E208
// FUNCTION: STBC 0x006d74b0 _$E218
// FUNCTION: STBC 0x006d74c0 _$E217
// FUNCTION: STBC 0x006d74d0 _$E222
// FUNCTION: STBC 0x006d74e0 _$E221
// FUNCTION: STBC 0x006d74f0 _$E229
// FUNCTION: STBC 0x006d7500 _$E228
// FUNCTION: STBC 0x006d7510 _$E233
// FUNCTION: STBC 0x006d7520 _$E232
// FUNCTION: STBC 0x006d7530 _$E239
// FUNCTION: STBC 0x006d7540 _$E238
// FUNCTION: STBC 0x006d7550 _$E243
// FUNCTION: STBC 0x006d7560 _$E242
// FUNCTION: STBC 0x006d7570 _$E247
// FUNCTION: STBC 0x006d7580 _$E246
// FUNCTION: STBC 0x006d7590 _$E251
// FUNCTION: STBC 0x006d75a0 _$E250
// FUNCTION: STBC 0x006d75b0 _$E255
// FUNCTION: STBC 0x006d75c0 _$E254
// FUNCTION: STBC 0x006d75d0 _$E259
// FUNCTION: STBC 0x006d75e0 _$E258
// FUNCTION: STBC 0x006d75f0 _$E263
// FUNCTION: STBC 0x006d7600 _$E262
// FUNCTION: STBC 0x006d7610 _$E267
// FUNCTION: STBC 0x006d7620 _$E266
// FUNCTION: STBC 0x006d7630 _$E271
// FUNCTION: STBC 0x006d7640 _$E270
// FUNCTION: STBC 0x006d7650 _$E275
// FUNCTION: STBC 0x006d7660 _$E274
// FUNCTION: STBC 0x006d7670 _$E280
// FUNCTION: STBC 0x006d7680 _$E279
// FUNCTION: STBC 0x006d7690 _$E285
// FUNCTION: STBC 0x006d76a0 _$E284
// FUNCTION: STBC 0x006d76b0 _$E289
// FUNCTION: STBC 0x006d76c0 _$E288
// FUNCTION: STBC 0x006d76d0 _$E294
// FUNCTION: STBC 0x006d76e0 _$E293
// FUNCTION: STBC 0x006d76f0 _$E298
// FUNCTION: STBC 0x006d7700 _$E297
// FUNCTION: STBC 0x006d7710 _$E302
// FUNCTION: STBC 0x006d7720 _$E301
// FUNCTION: STBC 0x006d7730 _$E306
// FUNCTION: STBC 0x006d7740 _$E305
// FUNCTION: STBC 0x006d7750 _$E310
// FUNCTION: STBC 0x006d7760 _$E309
// FUNCTION: STBC 0x006d7770 _$E315
// FUNCTION: STBC 0x006d7780 _$E314
// FUNCTION: STBC 0x006d7790 _$E319
// FUNCTION: STBC 0x006d77a0 _$E318
// FUNCTION: STBC 0x006d77b0 _$E323
// FUNCTION: STBC 0x006d77c0 _$E322
// FUNCTION: STBC 0x006d77d0 _$E327
// FUNCTION: STBC 0x006d77e0 _$E326
// FUNCTION: STBC 0x006d77f0 _$E333
// FUNCTION: STBC 0x006d7800 _$E332
// FUNCTION: STBC 0x006d7810 _$E338
// FUNCTION: STBC 0x006d7820 _$E337
// FUNCTION: STBC 0x006d7830 _$E343
// FUNCTION: STBC 0x006d7840 _$E342
// FUNCTION: STBC 0x006d7850 _$E347
// FUNCTION: STBC 0x006d7860 _$E346
// FUNCTION: STBC 0x006d7870 _$E352
// FUNCTION: STBC 0x006d7880 _$E351
// FUNCTION: STBC 0x006d7890 _$E356
// FUNCTION: STBC 0x006d78a0 _$E355
// FUNCTION: STBC 0x006d78b0 _$E360
// FUNCTION: STBC 0x006d78c0 _$E359
// FUNCTION: STBC 0x006d78d0 _$E365
// FUNCTION: STBC 0x006d78e0 _$E364
// FUNCTION: STBC 0x006d78f0 _$E369
// FUNCTION: STBC 0x006d7900 _$E368
// FUNCTION: STBC 0x006d7910 _$E374
// FUNCTION: STBC 0x006d7920 _$E373
// FUNCTION: STBC 0x006d7930 _$E378
// FUNCTION: STBC 0x006d7940 _$E377
// FUNCTION: STBC 0x006d7950 _$E382
// FUNCTION: STBC 0x006d7960 _$E381
// FUNCTION: STBC 0x006d7970 _$E387
// FUNCTION: STBC 0x006d7980 _$E386
// FUNCTION: STBC 0x006d7990 _$E392
// FUNCTION: STBC 0x006d79a0 _$E391
// FUNCTION: STBC 0x006d79b0 _$E396
// FUNCTION: STBC 0x006d79c0 _$E395
// FUNCTION: STBC 0x006d79d0 _$E400
// FUNCTION: STBC 0x006d79e0 _$E399
// FUNCTION: STBC 0x006d79f0 _$E405
// FUNCTION: STBC 0x006d7a00 _$E404
// FUNCTION: STBC 0x006d7a10 _$E409
// FUNCTION: STBC 0x006d7a20 _$E408
// FUNCTION: STBC 0x006d7a30 _$E413
// FUNCTION: STBC 0x006d7a40 _$E412
// FUNCTION: STBC 0x006d7a50 _$E417
// FUNCTION: STBC 0x006d7a60 _$E416
// FUNCTION: STBC 0x006d7a70 _$E421
// FUNCTION: STBC 0x006d7a80 _$E420
// FUNCTION: STBC 0x006d7a90 _$E430
// FUNCTION: STBC 0x006d7aa0 _$E429
// FUNCTION: STBC 0x006d7ab0 _$E435
// FUNCTION: STBC 0x006d7ac0 _$E434
// FUNCTION: STBC 0x006d7ad0 _$E439
// FUNCTION: STBC 0x006d7ae0 _$E438
// FUNCTION: STBC 0x006d7af0 _$E444
// FUNCTION: STBC 0x006d7b00 _$E443
// FUNCTION: STBC 0x006d7b10 _$E449
// FUNCTION: STBC 0x006d7b20 _$E448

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
		while ( handler != NULL && function != handler->GetFunction() ) {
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
