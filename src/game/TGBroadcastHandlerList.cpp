/*
===============================================================================

	TGBroadcastHandlerList.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGBroadcastHandlerTable.h"
#include "TGEventHandlerObject.h"
#include "TGHandler.h"
#include "TGEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006e2570 _$E419
// FUNCTION: STBC 0x006e2590 _$E418
// FUNCTION: STBC 0x006e0f30 _$E32
// FUNCTION: STBC 0x006e0f40 _$E29
// FUNCTION: STBC 0x006e0f50 _$E31
// FUNCTION: STBC 0x006e0f60 _$E30
// FUNCTION: STBC 0x006e0f70 _$E38
// FUNCTION: STBC 0x006e0f80 _$E35
// FUNCTION: STBC 0x006e0f90 _$E37
// FUNCTION: STBC 0x006e0fa0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006e0fb0 _$E63
// FUNCTION: STBC 0x006e0fc0 _$E62
// FUNCTION: STBC 0x006e0fd0 _$E67
// FUNCTION: STBC 0x006e0fe0 _$E66
// FUNCTION: STBC 0x006e0ff0 _$E71
// FUNCTION: STBC 0x006e1000 _$E70
// FUNCTION: STBC 0x006e1010 _$E75
// FUNCTION: STBC 0x006e1020 _$E74
// FUNCTION: STBC 0x006e1030 _$E79
// FUNCTION: STBC 0x006e1040 _$E78
// FUNCTION: STBC 0x006e1050 _$E83
// FUNCTION: STBC 0x006e1060 _$E82
// FUNCTION: STBC 0x006e1070 _$E105
// FUNCTION: STBC 0x006e1080 _$E104
// FUNCTION: STBC 0x006e1090 _$E112
// FUNCTION: STBC 0x006e10a0 _$E111
// FUNCTION: STBC 0x006e10b0 _$E125
// FUNCTION: STBC 0x006e10c0 _$E124
// FUNCTION: STBC 0x006e10d0 _$E130
// FUNCTION: STBC 0x006e10e0 _$E129
// FUNCTION: STBC 0x006e10f0 _$E217
// FUNCTION: STBC 0x006e1100 _$E216
// FUNCTION: STBC 0x006e1110 _$E221
// FUNCTION: STBC 0x006e1120 _$E220
// FUNCTION: STBC 0x006e1130 _$E225
// FUNCTION: STBC 0x006e1140 _$E224
// FUNCTION: STBC 0x006e1150 _$E232
// FUNCTION: STBC 0x006e1160 _$E231
// FUNCTION: STBC 0x006e1170 _$E254
// FUNCTION: STBC 0x006e1180 _$E253
// FUNCTION: STBC 0x006e1190 _$E258
// FUNCTION: STBC 0x006e11a0 _$E257
// FUNCTION: STBC 0x006e11b0 _$E135
// FUNCTION: STBC 0x006e11c0 _$E134
// FUNCTION: STBC 0x006e11d0 _$E243
// FUNCTION: STBC 0x006e11e0 _$E242
// FUNCTION: STBC 0x006e11f0 _$E247
// FUNCTION: STBC 0x006e1200 _$E246
// FUNCTION: STBC 0x006e1210 _$E270
// FUNCTION: STBC 0x006e1220 _$E269
// FUNCTION: STBC 0x006e1230 _$E277
// FUNCTION: STBC 0x006e1240 _$E276
// FUNCTION: STBC 0x006e1250 _$E317
// FUNCTION: STBC 0x006e1260 _$E316
// FUNCTION: STBC 0x006e1270 _$E323
// FUNCTION: STBC 0x006e1280 _$E322
// FUNCTION: STBC 0x006e1290 _$E262
// FUNCTION: STBC 0x006e12a0 _$E261
// FUNCTION: STBC 0x006e12b0 _$E266
// FUNCTION: STBC 0x006e12c0 _$E265
// FUNCTION: STBC 0x006e12d0 _$E281
// FUNCTION: STBC 0x006e12e0 _$E280
// FUNCTION: STBC 0x006e12f0 _$E285
// FUNCTION: STBC 0x006e1300 _$E284
// FUNCTION: STBC 0x006e1310 _$E289
// FUNCTION: STBC 0x006e1320 _$E288
// FUNCTION: STBC 0x006e1330 _$E293
// FUNCTION: STBC 0x006e1340 _$E292
// FUNCTION: STBC 0x006e1350 _$E297
// FUNCTION: STBC 0x006e1360 _$E296
// FUNCTION: STBC 0x006e1370 _$E301
// FUNCTION: STBC 0x006e1380 _$E300
// FUNCTION: STBC 0x006e1390 _$E305
// FUNCTION: STBC 0x006e13a0 _$E304
// FUNCTION: STBC 0x006e13b0 _$E309
// FUNCTION: STBC 0x006e13c0 _$E308
// FUNCTION: STBC 0x006e13d0 _$E140
// FUNCTION: STBC 0x006e13e0 _$E139
// FUNCTION: STBC 0x006e13f0 _$E313
// FUNCTION: STBC 0x006e1400 _$E312
// FUNCTION: STBC 0x006e1410 _$E145
// FUNCTION: STBC 0x006e1420 _$E144
// FUNCTION: STBC 0x006e1430 _$E327
// FUNCTION: STBC 0x006e1440 _$E326
// FUNCTION: STBC 0x006e1450 _$E331
// FUNCTION: STBC 0x006e1460 _$E330
// FUNCTION: STBC 0x006e1470 _$E335
// FUNCTION: STBC 0x006e1480 _$E334
// FUNCTION: STBC 0x006e1490 _$E339
// FUNCTION: STBC 0x006e14a0 _$E338
// FUNCTION: STBC 0x006e14b0 _$E154
// FUNCTION: STBC 0x006e14c0 _$E153
// FUNCTION: STBC 0x006e14d0 _$E343
// FUNCTION: STBC 0x006e14e0 _$E342
// FUNCTION: STBC 0x006e14f0 _$E347
// FUNCTION: STBC 0x006e1500 _$E346
// FUNCTION: STBC 0x006e1510 _$E351
// FUNCTION: STBC 0x006e1520 _$E350
// FUNCTION: STBC 0x006e1530 _$E160
// FUNCTION: STBC 0x006e1540 _$E159
// FUNCTION: STBC 0x006e1550 _$E165
// FUNCTION: STBC 0x006e1560 _$E164
// FUNCTION: STBC 0x006e1570 _$E175
// FUNCTION: STBC 0x006e1580 _$E174
// FUNCTION: STBC 0x006e1590 _$E355
// FUNCTION: STBC 0x006e15a0 _$E354
// FUNCTION: STBC 0x006e15b0 _$E180
// FUNCTION: STBC 0x006e15c0 _$E179
// FUNCTION: STBC 0x006e15d0 _$E359
// FUNCTION: STBC 0x006e15e0 _$E358
// FUNCTION: STBC 0x006e15f0 _$E363
// FUNCTION: STBC 0x006e1600 _$E362
// FUNCTION: STBC 0x006e1610 _$E185
// FUNCTION: STBC 0x006e1620 _$E184
// FUNCTION: STBC 0x006e1630 _$E367
// FUNCTION: STBC 0x006e1640 _$E366
// FUNCTION: STBC 0x006e1650 _$E170
// FUNCTION: STBC 0x006e1660 _$E169
// FUNCTION: STBC 0x006e1670 _$E371
// FUNCTION: STBC 0x006e1680 _$E370
// FUNCTION: STBC 0x006e1690 _$E375
// FUNCTION: STBC 0x006e16a0 _$E374
// FUNCTION: STBC 0x006e16b0 _$E190
// FUNCTION: STBC 0x006e16c0 _$E189
// FUNCTION: STBC 0x006e16d0 _$E195
// FUNCTION: STBC 0x006e16e0 _$E194
// FUNCTION: STBC 0x006e16f0 _$E379
// FUNCTION: STBC 0x006e1700 _$E378
// FUNCTION: STBC 0x006e1710 _$E383
// FUNCTION: STBC 0x006e1720 _$E382
// FUNCTION: STBC 0x006e1730 _$E387
// FUNCTION: STBC 0x006e1740 _$E386
// FUNCTION: STBC 0x006e1750 _$E391
// FUNCTION: STBC 0x006e1760 _$E390
// FUNCTION: STBC 0x006e1770 _$E395
// FUNCTION: STBC 0x006e1780 _$E394
// FUNCTION: STBC 0x006e1790 _$E399
// FUNCTION: STBC 0x006e17a0 _$E398
// FUNCTION: STBC 0x006e17b0 _$E403
// FUNCTION: STBC 0x006e17c0 _$E402
// FUNCTION: STBC 0x006e17d0 _$E407
// FUNCTION: STBC 0x006e17e0 _$E406
// FUNCTION: STBC 0x006e17f0 _$E200
// FUNCTION: STBC 0x006e1800 _$E199
// FUNCTION: STBC 0x006e1810 _$E411
// FUNCTION: STBC 0x006e1820 _$E410
// FUNCTION: STBC 0x006e1830 _$E205
// FUNCTION: STBC 0x006e1840 _$E204
// FUNCTION: STBC 0x006e1850 _$E210
// FUNCTION: STBC 0x006e1860 _$E209

/*
================
TGBroadcastHandlerList::TGBroadcastHandlerList
================
*/
// FUNCTION: STBC 0x006e1870
TGBroadcastHandlerList::TGBroadcastHandlerList( void ) : handlers( 2, 4 ) {
	callDepth = 0;
}

/*
================
TGBroadcastHandlerList::~TGBroadcastHandlerList
================
*/
// FUNCTION: STBC 0x006e1900
TGBroadcastHandlerList::~TGBroadcastHandlerList( void ) {
	RemoveAllHandlers();
}

/*
================
TGBroadcastHandlerList::Serialize

The number of slots, then for each a flag for a handler, the ID of its
destination (0 when that object is gone) and the handler.
================
*/
// FUNCTION: STBC 0x006e1960
bool TGBroadcastHandlerList::Serialize( TGStream *stream ) {
	bool result = true;

	// BUG: writes the non-null count but a flag per slot; equal as long as the array has no holes, which RemoveAt keeps true
	stream->WriteInt( handlers.GetEffectiveSize() );
	for ( unsigned int i = 0; i < handlers.GetSize(); i++ ) {
		TGBroadcastHandler *entry = handlers.GetAt( i );
		if ( entry != NULL ) {
			stream->WriteBool( true );
			if ( entry->destination != NULL ) {
				stream->WriteBool( true );
				long id = entry->destination->GetObjID();
				if ( TGObject::GetTGObjectPtr( id ) != NULL ) {
					stream->WriteID( id );
				} else {
					stream->WriteID( 0 );
				}
			} else {
				stream->WriteBool( false );
			}
			if ( !entry->handler->Serialize( stream ) ) {
				result = false;
			}
		} else {
			stream->WriteBool( false );
		}
	}
	return result;
}

/*
================
TGBroadcastHandlerList::UnSerialize

Reads what Serialize wrote; the destinations stay IDs until PostFixUp.
================
*/
// FUNCTION: STBC 0x006e1a30
bool TGBroadcastHandlerList::UnSerialize( TGStream *stream ) {
	bool result = true;

	int numSlots = stream->ReadInt();
	for ( int i = 0; i < numSlots; i++ ) {
		if ( stream->ReadBool() != true ) {
			continue;
		}

		TGBroadcastHandler *entry = new TGBroadcastHandler;
		if ( entry != NULL ) {
			if ( stream->ReadBool() == true ) {
				entry->destination = (TGEventHandlerObject *)stream->ReadID();
			} else {
				entry->destination = NULL;
			}

			TGHandler *handler = new TGHandler;
			if ( handler != NULL ) {
				if ( !handler->UnSerialize( stream ) ) {
					result = false;
				}
				entry->handler = handler;
				handlers.Add( entry );
				continue;
			}
		}
		result = false;
	}
	return result;
}

/*
================
TGBroadcastHandlerList::FixUpPointers

False when a destination is gone or a handler cannot fix up its own.
================
*/
// FUNCTION: STBC 0x006e1c00
bool TGBroadcastHandlerList::FixUpPointers( void ) {
	for ( unsigned int i = 0; i < handlers.GetSize(); i++ ) {
		TGBroadcastHandler *entry = handlers.GetAt( i );
		if ( entry == NULL ) {
			continue;
		}
		if ( entry->destination != NULL && TGObject::GetTGObjectPtr( (long)entry->destination ) == NULL ) {
			return false;
		}
		if ( entry->handler != NULL && !entry->handler->FixUpPointers() ) {
			return false;
		}
	}
	return true;
}

/*
================
TGBroadcastHandlerList::PostFixUp

Turns the destination IDs back into pointers.
================
*/
// FUNCTION: STBC 0x006e1c50
void TGBroadcastHandlerList::PostFixUp( void ) {
	for ( unsigned int i = 0; i < handlers.GetSize(); i++ ) {
		TGBroadcastHandler *entry = handlers.GetAt( i );
		if ( entry == NULL ) {
			continue;
		}
		if ( entry->destination != NULL ) {
			entry->destination = (TGEventHandlerObject *)TGObject::GetTGObjectPtr( (long)entry->destination );
		}
		if ( entry->handler != NULL ) {
			entry->handler->PostFixUp();
		}
	}
}

/*
================
TGBroadcastHandlerList::ForgetHandlers
================
*/
// FUNCTION: STBC 0x006e1ca0
void TGBroadcastHandlerList::ForgetHandlers( void ) {
	handlers.RemoveAll();
}

/*
================
TGBroadcastHandlerList::AddHandler
================
*/
// FUNCTION: STBC 0x006e1cd0
bool TGBroadcastHandlerList::AddHandler( TGEventHandlerObject *destination, TGHandler *handler ) {
	TGBroadcastHandler *entry = new TGBroadcastHandler;
	if ( entry != NULL ) {
		entry->destination = destination;
		entry->handler = handler;
		return Insert( entry );
	}
	return false;
}

/*
================
TGBroadcastHandlerList::Insert

Puts the handler after those with the same target ID, keeping the list
sorted; while the list is calling, it waits in the pending array.
================
*/
// FUNCTION: STBC 0x006e1d60
bool TGBroadcastHandlerList::Insert( TGBroadcastHandler *entry ) {
	if ( callDepth != 0 ) {
		pending.Add( entry );
		return true;
	}

	unsigned int index = FindInsertIndex( entry->GetTargetID() );
	unsigned int size = handlers.GetSize();
	if ( index >= size ) {
		handlers.Add( entry );
		return true;
	}

	handlers.Add( handlers.GetAt( size - 1 ) );
	for ( int i = size - 2; i >= (int)index; i-- ) {
		handlers.SetAt( i + 1, handlers.GetAt( i ) );
	}
	handlers.SetAt( index, entry );
	return true;
}

/*
================
TGBroadcastHandlerList::RemoveHandler

Removes the handler with the name, sent to target, of destination: a
registered C++ handler when one is registered under the name, else a Python
one. A pending handler is deleted, but the result is then false.
================
*/
// FUNCTION: STBC 0x006e1ed0
bool TGBroadcastHandlerList::RemoveHandler( TGEventHandlerObject *destination, char *name, TGEventHandlerObject *target ) {
	TGHandlerFunction function = handlerRegistry.Find( TGHashString( name ) );

	for ( unsigned int i = 0; i < handlers.GetSize(); i++ ) {
		if ( IsHandler( handlers.GetAt( i ), destination, function, name, target ) ) {
			return RemoveAt( i );
		}
	}

	for ( int j = pending.GetSize() - 1; j >= 0; j-- ) {
		TGBroadcastHandler *entry = pending.GetAt( j );
		if ( IsHandler( entry, destination, function, name, target ) ) {
			delete entry;
			if ( j < (int)pending.GetSize() - 1 ) {
				pending.SetAt( j, pending.RemoveEnd() );
			} else {
				pending.RemoveEnd();
			}
		}
	}
	return false;
}

/*
================
TGBroadcastHandlerList::IsHandler

The handler is the registered function (or, without one, the Python
handler with the name) for target on behalf of destination.
================
*/
// FUNCTION: STBC 0x006e2030
bool TGBroadcastHandlerList::IsHandler( TGBroadcastHandler *entry, TGEventHandlerObject *destination, TGHandlerFunction function, char *name, TGEventHandlerObject *target ) {
	if ( entry->handler->target == target && entry->destination == destination ) {
		if ( function != NULL ) {
			if ( entry->handler->cFunction == function ) {
				return true;
			}
		} else if ( strcmp( entry->handler->pythonName, name ) == 0 ) {
			return true;
		}
	}
	return false;
}

/*
================
TGBroadcastHandlerList::RemoveAllHandlersForObject

True when a handler of the sorted array went.
================
*/
// FUNCTION: STBC 0x006e20b0
bool TGBroadcastHandlerList::RemoveAllHandlersForObject( TGEventHandlerObject *object ) {
	bool removed = false;

	for ( int i = handlers.GetSize() - 1; i >= 0; i-- ) {
		TGBroadcastHandler *entry = handlers.GetAt( i );
		if ( entry->destination == object || entry->handler->target == object ) {
			RemoveAt( i );
			removed = true;
		}
	}

	for ( int j = pending.GetSize() - 1; j >= 0; j-- ) {
		TGBroadcastHandler *entry = pending.GetAt( j );
		if ( entry->destination == object || entry->handler->target == object ) {
			delete entry;
			if ( j < (int)pending.GetSize() - 1 ) {
				pending.SetAt( j, pending.RemoveEnd() );
			} else {
				pending.RemoveEnd();
			}
		}
	}
	return removed;
}

/*
================
TGBroadcastHandlerList::CallHandlers

The handlers for any target come first in the sorted array; then those of
the event's destination. The outermost call deletes the handlers removed
meanwhile and inserts the ones added.
================
*/
// FUNCTION: STBC 0x006e21d0
void TGBroadcastHandlerList::CallHandlers( TGEvent *event ) {
	callDepth++;

	long destinationID = 0;
	TGEventHandlerObject *destination = event->GetDestination();
	if ( destination != NULL ) {
		destinationID = destination->GetObjID();
	}

	unsigned int i;
	for ( i = 0; i < handlers.GetSize(); i++ ) {
		TGBroadcastHandler *entry = handlers.GetAt( i );
		if ( entry->removed ) {
			continue;
		}
		if ( entry->GetTargetID() != 0 ) {
			break;
		}
		if ( entry->handler->target == ANY_TARGET || ( entry->handler->target == NULL && destination == NULL ) ) {
			event->currentHandler = entry->handler;
			event->currentTable = NULL;
			event->currentHandler->Call( event, entry->destination );
		}
	}

	if ( destinationID != 0 ) {
		for ( i = FindFirst( destinationID ); i < handlers.GetSize(); i++ ) {
			TGBroadcastHandler *entry = handlers.GetAt( i );
			if ( entry->removed ) {
				continue;
			}
			if ( entry->GetTargetID() != destinationID ) {
				break;
			}
			event->currentHandler = entry->handler;
			event->currentTable = NULL;
			event->currentHandler->Call( event, entry->destination );
		}
	}

	if ( --callDepth == 0 ) {
		i = handlers.GetSize();
		while ( i != 0 ) {
			i--;
			if ( handlers.GetAt( i )->removed ) {
				RemoveAt( i );
			}
		}
		while ( pending.GetSize() != 0 ) {
			Insert( pending.RemoveEnd() );
		}
	}
}

/*
================
TGBroadcastHandlerList::RemoveAllHandlers
================
*/
// FUNCTION: STBC 0x006e2310
void TGBroadcastHandlerList::RemoveAllHandlers( void ) {
	for ( int i = handlers.GetSize() - 1; i >= 0; i-- ) {
		RemoveAt( i );
	}
}

/*
================
TGBroadcastHandlerList::FindInsertIndex

The index after the last handler whose target ID is not above the ID.
================
*/
// FUNCTION: STBC 0x006e2330
unsigned int TGBroadcastHandlerList::FindInsertIndex( long targetID ) {
	int low = 0;
	int high = handlers.GetSize();
	while ( low != high ) {
		int mid = ( low + high ) / 2;
		if ( handlers.GetAt( mid )->GetTargetID() <= targetID ) {
			low = mid + 1;
		} else {
			high = mid;
		}
	}
	return low;
}

/*
================
TGBroadcastHandlerList::FindFirst

The index of the first handler with the target ID, or where it would go.
================
*/
// FUNCTION: STBC 0x006e2380
unsigned int TGBroadcastHandlerList::FindFirst( long targetID ) {
	int low = 0;
	int high = handlers.GetSize();
	while ( low != high ) {
		int mid = ( low + high ) / 2;
		long id = handlers.GetAt( mid )->GetTargetID();
		if ( id < targetID ) {
			low = mid + 1;
		} else if ( id > targetID ) {
			high = mid;
		} else {
			while ( true ) {
				mid--;
				if ( mid < 0 || handlers.GetAt( mid )->GetTargetID() != targetID ) {
					return mid + 1;
				}
			}
		}
	}
	return low;
}

/*
================
TGBroadcastHandlerList::RemoveAt

Deletes the handler and closes the gap; while the list is calling, the
handler is only marked.
================
*/
// FUNCTION: STBC 0x006e23f0
bool TGBroadcastHandlerList::RemoveAt( unsigned int index ) {
	TGBroadcastHandler *entry = handlers.GetAt( index );
	if ( callDepth != 0 ) {
		entry->removed = true;
		return true;
	}

	delete entry;
	for ( unsigned int i = index + 1; i < handlers.GetSize(); i++ ) {
		handlers.SetAt( i - 1, handlers.GetAt( i ) );
	}
	handlers.RemoveEnd();
	return true;
}
