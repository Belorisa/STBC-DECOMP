/*
===============================================================================

	TGBroadcastList.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGBroadcastListManager.h"
#include "TGEventHandlerObject.h"
#include "TGHandler.h"
#include "TGEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006e2570 _$E459
// FUNCTION: STBC 0x006e2590 _$E458
// FUNCTION: STBC 0x006e0f30 _$E36
// FUNCTION: STBC 0x006e0f40 _$E33
// FUNCTION: STBC 0x006e0f50 _$E35
// FUNCTION: STBC 0x006e0f60 _$E34
// FUNCTION: STBC 0x006e0f70 _$E42
// FUNCTION: STBC 0x006e0f80 _$E39
// FUNCTION: STBC 0x006e0f90 _$E41
// FUNCTION: STBC 0x006e0fa0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006e0fb0 _$E86
// FUNCTION: STBC 0x006e0fc0 _$E85
// FUNCTION: STBC 0x006e0fd0 _$E90
// FUNCTION: STBC 0x006e0fe0 _$E89
// FUNCTION: STBC 0x006e0ff0 _$E110
// FUNCTION: STBC 0x006e1000 _$E109
// FUNCTION: STBC 0x006e1010 _$E114
// FUNCTION: STBC 0x006e1020 _$E113
// FUNCTION: STBC 0x006e1030 _$E118
// FUNCTION: STBC 0x006e1040 _$E117
// FUNCTION: STBC 0x006e1050 _$E122
// FUNCTION: STBC 0x006e1060 _$E121
// FUNCTION: STBC 0x006e1070 _$E128
// FUNCTION: STBC 0x006e1080 _$E127
// FUNCTION: STBC 0x006e1090 _$E139
// FUNCTION: STBC 0x006e10a0 _$E138
// FUNCTION: STBC 0x006e10b0 _$E153
// FUNCTION: STBC 0x006e10c0 _$E152
// FUNCTION: STBC 0x006e10d0 _$E158
// FUNCTION: STBC 0x006e10e0 _$E157
// FUNCTION: STBC 0x006e10f0 _$E167
// FUNCTION: STBC 0x006e1100 _$E166
// FUNCTION: STBC 0x006e1110 _$E171
// FUNCTION: STBC 0x006e1120 _$E170
// FUNCTION: STBC 0x006e1130 _$E178
// FUNCTION: STBC 0x006e1140 _$E177
// FUNCTION: STBC 0x006e1150 _$E185
// FUNCTION: STBC 0x006e1160 _$E184
// FUNCTION: STBC 0x006e1170 _$E195
// FUNCTION: STBC 0x006e1180 _$E194
// FUNCTION: STBC 0x006e1190 _$E199
// FUNCTION: STBC 0x006e11a0 _$E198
// FUNCTION: STBC 0x006e11b0 _$E204
// FUNCTION: STBC 0x006e11c0 _$E203
// FUNCTION: STBC 0x006e11d0 _$E209
// FUNCTION: STBC 0x006e11e0 _$E208
// FUNCTION: STBC 0x006e11f0 _$E218
// FUNCTION: STBC 0x006e1200 _$E217
// FUNCTION: STBC 0x006e1210 _$E222
// FUNCTION: STBC 0x006e1220 _$E221
// FUNCTION: STBC 0x006e1230 _$E229
// FUNCTION: STBC 0x006e1240 _$E228
// FUNCTION: STBC 0x006e1250 _$E233
// FUNCTION: STBC 0x006e1260 _$E232
// FUNCTION: STBC 0x006e1270 _$E239
// FUNCTION: STBC 0x006e1280 _$E238
// FUNCTION: STBC 0x006e1290 _$E243
// FUNCTION: STBC 0x006e12a0 _$E242
// FUNCTION: STBC 0x006e12b0 _$E247
// FUNCTION: STBC 0x006e12c0 _$E246
// FUNCTION: STBC 0x006e12d0 _$E251
// FUNCTION: STBC 0x006e12e0 _$E250
// FUNCTION: STBC 0x006e12f0 _$E255
// FUNCTION: STBC 0x006e1300 _$E254
// FUNCTION: STBC 0x006e1310 _$E259
// FUNCTION: STBC 0x006e1320 _$E258
// FUNCTION: STBC 0x006e1330 _$E263
// FUNCTION: STBC 0x006e1340 _$E262
// FUNCTION: STBC 0x006e1350 _$E267
// FUNCTION: STBC 0x006e1360 _$E266
// FUNCTION: STBC 0x006e1370 _$E271
// FUNCTION: STBC 0x006e1380 _$E270
// FUNCTION: STBC 0x006e1390 _$E275
// FUNCTION: STBC 0x006e13a0 _$E274
// FUNCTION: STBC 0x006e13b0 _$E280
// FUNCTION: STBC 0x006e13c0 _$E279
// FUNCTION: STBC 0x006e13d0 _$E285
// FUNCTION: STBC 0x006e13e0 _$E284
// FUNCTION: STBC 0x006e13f0 _$E289
// FUNCTION: STBC 0x006e1400 _$E288
// FUNCTION: STBC 0x006e1410 _$E294
// FUNCTION: STBC 0x006e1420 _$E293
// FUNCTION: STBC 0x006e1430 _$E298
// FUNCTION: STBC 0x006e1440 _$E297
// FUNCTION: STBC 0x006e1450 _$E302
// FUNCTION: STBC 0x006e1460 _$E301
// FUNCTION: STBC 0x006e1470 _$E306
// FUNCTION: STBC 0x006e1480 _$E305
// FUNCTION: STBC 0x006e1490 _$E310
// FUNCTION: STBC 0x006e14a0 _$E309
// FUNCTION: STBC 0x006e14b0 _$E315
// FUNCTION: STBC 0x006e14c0 _$E314
// FUNCTION: STBC 0x006e14d0 _$E319
// FUNCTION: STBC 0x006e14e0 _$E318
// FUNCTION: STBC 0x006e14f0 _$E323
// FUNCTION: STBC 0x006e1500 _$E322
// FUNCTION: STBC 0x006e1510 _$E327
// FUNCTION: STBC 0x006e1520 _$E326
// FUNCTION: STBC 0x006e1530 _$E333
// FUNCTION: STBC 0x006e1540 _$E332
// FUNCTION: STBC 0x006e1550 _$E338
// FUNCTION: STBC 0x006e1560 _$E337
// FUNCTION: STBC 0x006e1570 _$E343
// FUNCTION: STBC 0x006e1580 _$E342
// FUNCTION: STBC 0x006e1590 _$E347
// FUNCTION: STBC 0x006e15a0 _$E346
// FUNCTION: STBC 0x006e15b0 _$E352
// FUNCTION: STBC 0x006e15c0 _$E351
// FUNCTION: STBC 0x006e15d0 _$E356
// FUNCTION: STBC 0x006e15e0 _$E355
// FUNCTION: STBC 0x006e15f0 _$E360
// FUNCTION: STBC 0x006e1600 _$E359
// FUNCTION: STBC 0x006e1610 _$E365
// FUNCTION: STBC 0x006e1620 _$E364
// FUNCTION: STBC 0x006e1630 _$E369
// FUNCTION: STBC 0x006e1640 _$E368
// FUNCTION: STBC 0x006e1650 _$E374
// FUNCTION: STBC 0x006e1660 _$E373
// FUNCTION: STBC 0x006e1670 _$E378
// FUNCTION: STBC 0x006e1680 _$E377
// FUNCTION: STBC 0x006e1690 _$E382
// FUNCTION: STBC 0x006e16a0 _$E381
// FUNCTION: STBC 0x006e16b0 _$E387
// FUNCTION: STBC 0x006e16c0 _$E386
// FUNCTION: STBC 0x006e16d0 _$E392
// FUNCTION: STBC 0x006e16e0 _$E391
// FUNCTION: STBC 0x006e16f0 _$E396
// FUNCTION: STBC 0x006e1700 _$E395
// FUNCTION: STBC 0x006e1710 _$E400
// FUNCTION: STBC 0x006e1720 _$E399
// FUNCTION: STBC 0x006e1730 _$E405
// FUNCTION: STBC 0x006e1740 _$E404
// FUNCTION: STBC 0x006e1750 _$E409
// FUNCTION: STBC 0x006e1760 _$E408
// FUNCTION: STBC 0x006e1770 _$E413
// FUNCTION: STBC 0x006e1780 _$E412
// FUNCTION: STBC 0x006e1790 _$E417
// FUNCTION: STBC 0x006e17a0 _$E416
// FUNCTION: STBC 0x006e17b0 _$E421
// FUNCTION: STBC 0x006e17c0 _$E420
// FUNCTION: STBC 0x006e17d0 _$E430
// FUNCTION: STBC 0x006e17e0 _$E429
// FUNCTION: STBC 0x006e17f0 _$E435
// FUNCTION: STBC 0x006e1800 _$E434
// FUNCTION: STBC 0x006e1810 _$E439
// FUNCTION: STBC 0x006e1820 _$E438
// FUNCTION: STBC 0x006e1830 _$E444
// FUNCTION: STBC 0x006e1840 _$E443
// FUNCTION: STBC 0x006e1850 _$E449
// FUNCTION: STBC 0x006e1860 _$E448

/*
================
TGBroadcastList::TGBroadcastList
================
*/
// FUNCTION: STBC 0x006e1870
TGBroadcastList::TGBroadcastList( void ) : broadcastList( 2, 4 ) {
	broadcasting = 0;
}

/*
================
TGBroadcastList::~TGBroadcastList
================
*/
// FUNCTION: STBC 0x006e1900
TGBroadcastList::~TGBroadcastList( void ) {
	RemoveAllHandlers();
}

/*
================
TGBroadcastList::Serialize

The number of slots, then for each a flag for a handler, the ID of its
destination (0 when that object is gone) and the handler.
================
*/
// FUNCTION: STBC 0x006e1960
bool TGBroadcastList::Serialize( TGStream *stream ) {
	bool result = true;

	// BUG: writes the non-null count but a flag per slot; equal as long as the array has no holes, which RemoveAt keeps true
	stream->WriteInt( broadcastList.GetEffectiveSize() );
	for ( unsigned int i = 0; i < broadcastList.GetSize(); i++ ) {
		TGBroadcastListEntry *entry = broadcastList.GetAt( i );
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
TGBroadcastList::UnSerialize

Reads what Serialize wrote; the destinations stay IDs until PostFixUp.
================
*/
// FUNCTION: STBC 0x006e1a30
bool TGBroadcastList::UnSerialize( TGStream *stream ) {
	bool result = true;

	int numSlots = stream->ReadInt();
	for ( int i = 0; i < numSlots; i++ ) {
		if ( stream->ReadBool() != true ) {
			continue;
		}

		TGBroadcastListEntry *entry = new TGBroadcastListEntry;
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
				broadcastList.Add( entry );
				continue;
			}
		}
		result = false;
	}
	return result;
}

/*
================
TGBroadcastList::FixUpPointers

False when a destination is gone or a handler cannot fix up its own.
================
*/
// FUNCTION: STBC 0x006e1c00
bool TGBroadcastList::FixUpPointers( void ) {
	for ( unsigned int i = 0; i < broadcastList.GetSize(); i++ ) {
		TGBroadcastListEntry *entry = broadcastList.GetAt( i );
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
TGBroadcastList::PostFixUp

Turns the destination IDs back into pointers.
================
*/
// FUNCTION: STBC 0x006e1c50
void TGBroadcastList::PostFixUp( void ) {
	for ( unsigned int i = 0; i < broadcastList.GetSize(); i++ ) {
		TGBroadcastListEntry *entry = broadcastList.GetAt( i );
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
TGBroadcastList::ForgetHandlers
================
*/
// FUNCTION: STBC 0x006e1ca0
void TGBroadcastList::ForgetHandlers( void ) {
	broadcastList.RemoveAll();
}

/*
================
TGBroadcastList::AddHandler
================
*/
// FUNCTION: STBC 0x006e1cd0
bool TGBroadcastList::AddHandler( TGEventHandlerObject *destination, TGHandler *handler ) {
	TGBroadcastListEntry *entry = new TGBroadcastListEntry;
	if ( entry != NULL ) {
		entry->destination = destination;
		entry->handler = handler;
		return Insert( entry );
	}
	return false;
}

/*
================
TGBroadcastList::Insert

Puts the handler after those with the same target ID, keeping the list
sorted; while the list is calling, it waits in the pending array.
================
*/
// FUNCTION: STBC 0x006e1d60
bool TGBroadcastList::Insert( TGBroadcastListEntry *entry ) {
	if ( broadcasting != 0 ) {
		pending.Add( entry );
		return true;
	}

	unsigned int index = FindInsertIndex( entry->GetTargetID() );
	unsigned int size = broadcastList.GetSize();
	if ( index >= size ) {
		broadcastList.Add( entry );
		return true;
	}

	broadcastList.Add( broadcastList.GetAt( size - 1 ) );
	for ( int i = size - 2; i >= (int)index; i-- ) {
		broadcastList.SetAt( i + 1, broadcastList.GetAt( i ) );
	}
	broadcastList.SetAt( index, entry );
	return true;
}

/*
================
TGBroadcastList::RemoveHandler

Removes the handler with the name, sent to target, of destination: a
registered C++ handler when one is registered under the name, else a Python
one. A pending handler is deleted, but the result is then false.
================
*/
// FUNCTION: STBC 0x006e1ed0
bool TGBroadcastList::RemoveHandler( TGEventHandlerObject *destination, char *name, TGEventHandlerObject *target ) {
	TGHandlerFunction function = handlerRegistry.Find( TGHashString( name ) );

	for ( unsigned int i = 0; i < broadcastList.GetSize(); i++ ) {
		if ( IsHandler( broadcastList.GetAt( i ), destination, function, name, target ) ) {
			return RemoveAt( i );
		}
	}

	for ( int j = pending.GetSize() - 1; j >= 0; j-- ) {
		TGBroadcastListEntry *entry = pending.GetAt( j );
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
TGBroadcastList::IsHandler

The handler is the registered function (or, without one, the Python
handler with the name) for target on behalf of destination.
================
*/
// FUNCTION: STBC 0x006e2030
bool TGBroadcastList::IsHandler( TGBroadcastListEntry *entry, TGEventHandlerObject *destination, TGHandlerFunction function, char *name, TGEventHandlerObject *target ) {
	if ( entry->handler->target == target && entry->destination == destination ) {
		if ( function != NULL ) {
			if ( entry->handler->GetFunction() == function ) {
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
TGBroadcastList::RemoveAllHandlersForObject

True when a handler of the sorted array went.
================
*/
// FUNCTION: STBC 0x006e20b0
bool TGBroadcastList::RemoveAllHandlersForObject( TGEventHandlerObject *object ) {
	bool removed = false;

	for ( int i = broadcastList.GetSize() - 1; i >= 0; i-- ) {
		TGBroadcastListEntry *entry = broadcastList.GetAt( i );
		if ( entry->destination == object || entry->handler->target == object ) {
			RemoveAt( i );
			removed = true;
		}
	}

	for ( int j = pending.GetSize() - 1; j >= 0; j-- ) {
		TGBroadcastListEntry *entry = pending.GetAt( j );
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
TGBroadcastList::CallHandlers

The handlers for any target come first in the sorted array; then those of
the event's destination. The outermost call deletes the handlers removed
meanwhile and inserts the ones added.
================
*/
// FUNCTION: STBC 0x006e21d0
void TGBroadcastList::CallHandlers( TGEvent *event ) {
	broadcasting++;

	long destinationID = 0;
	TGEventHandlerObject *destination = event->GetDestination();
	if ( destination != NULL ) {
		destinationID = destination->GetObjID();
	}

	unsigned int i;
	for ( i = 0; i < broadcastList.GetSize(); i++ ) {
		TGBroadcastListEntry *entry = broadcastList.GetAt( i );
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
		for ( i = FindFirst( destinationID ); i < broadcastList.GetSize(); i++ ) {
			TGBroadcastListEntry *entry = broadcastList.GetAt( i );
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

	broadcasting--;
	if ( broadcasting == 0 ) {
		i = broadcastList.GetSize();
		while ( i != 0 ) {
			i--;
			if ( broadcastList.GetAt( i )->removed ) {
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
TGBroadcastList::RemoveAllHandlers
================
*/
// FUNCTION: STBC 0x006e2310
void TGBroadcastList::RemoveAllHandlers( void ) {
	for ( int i = broadcastList.GetSize() - 1; i >= 0; i-- ) {
		RemoveAt( i );
	}
}

/*
================
TGBroadcastList::FindInsertIndex

The index after the last handler whose target ID is not above the ID.
================
*/
// FUNCTION: STBC 0x006e2330
unsigned int TGBroadcastList::FindInsertIndex( long targetID ) {
	int low = 0;
	int high = broadcastList.GetSize();
	while ( low != high ) {
		int mid = ( low + high ) / 2;
		if ( broadcastList.GetAt( mid )->GetTargetID() <= targetID ) {
			low = mid + 1;
		} else {
			high = mid;
		}
	}
	return low;
}

/*
================
TGBroadcastList::FindFirst

The index of the first handler with the target ID, or where it would go.
================
*/
// FUNCTION: STBC 0x006e2380
unsigned int TGBroadcastList::FindFirst( long targetID ) {
	int low = 0;
	int high = broadcastList.GetSize();
	while ( low != high ) {
		int mid = ( low + high ) / 2;
		long id = broadcastList.GetAt( mid )->GetTargetID();
		if ( id < targetID ) {
			low = mid + 1;
		} else if ( id > targetID ) {
			high = mid;
		} else {
			while ( true ) {
				mid--;
				if ( mid < 0 || broadcastList.GetAt( mid )->GetTargetID() != targetID ) {
					return mid + 1;
				}
			}
		}
	}
	return low;
}

/*
================
TGBroadcastList::RemoveAt

Deletes the handler and closes the gap; while the list is calling, the
handler is only marked.
================
*/
// FUNCTION: STBC 0x006e23f0
bool TGBroadcastList::RemoveAt( unsigned int index ) {
	TGBroadcastListEntry *entry = broadcastList.GetAt( index );
	if ( broadcasting != 0 ) {
		entry->removed = true;
		return true;
	}

	delete entry;
	for ( unsigned int i = index + 1; i < broadcastList.GetSize(); i++ ) {
		broadcastList.SetAt( i - 1, broadcastList.GetAt( i ) );
	}
	broadcastList.RemoveEnd();
	return true;
}
