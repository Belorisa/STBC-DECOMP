/*
===============================================================================

	TGEventHandlerObject.cpp

===============================================================================
*/

#include <iostream>
#include "TGEventHandlerObject.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006d9610 _$E427
// FUNCTION: STBC 0x006d9630 _$E426
// FUNCTION: STBC 0x006d85d0 _$E32
// FUNCTION: STBC 0x006d85e0 _$E29
// FUNCTION: STBC 0x006d85f0 _$E31
// FUNCTION: STBC 0x006d8600 _$E30
// FUNCTION: STBC 0x006d8610 _$E38
// FUNCTION: STBC 0x006d8620 _$E35
// FUNCTION: STBC 0x006d8630 _$E37
// FUNCTION: STBC 0x006d8640 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006d8650 _$E65
// FUNCTION: STBC 0x006d8660 _$E64
// FUNCTION: STBC 0x006d8670 _$E69
// FUNCTION: STBC 0x006d8680 _$E68
// FUNCTION: STBC 0x006d8690 _$E73
// FUNCTION: STBC 0x006d86a0 _$E72
// FUNCTION: STBC 0x006d86b0 _$E77
// FUNCTION: STBC 0x006d86c0 _$E76
// FUNCTION: STBC 0x006d86d0 _$E81
// FUNCTION: STBC 0x006d86e0 _$E80
// FUNCTION: STBC 0x006d86f0 _$E85
// FUNCTION: STBC 0x006d8700 _$E84
// FUNCTION: STBC 0x006d8710 _$E107
// FUNCTION: STBC 0x006d8720 _$E106
// FUNCTION: STBC 0x006d8730 _$E114
// FUNCTION: STBC 0x006d8740 _$E113
// FUNCTION: STBC 0x006d8750 _$E127
// FUNCTION: STBC 0x006d8760 _$E126
// FUNCTION: STBC 0x006d8770 _$E132
// FUNCTION: STBC 0x006d8780 _$E131
// FUNCTION: STBC 0x006d8790 _$E219
// FUNCTION: STBC 0x006d87a0 _$E218
// FUNCTION: STBC 0x006d87b0 _$E223
// FUNCTION: STBC 0x006d87c0 _$E222
// FUNCTION: STBC 0x006d87d0 _$E227
// FUNCTION: STBC 0x006d87e0 _$E226
// FUNCTION: STBC 0x006d87f0 _$E234
// FUNCTION: STBC 0x006d8800 _$E233
// FUNCTION: STBC 0x006d8810 _$E256
// FUNCTION: STBC 0x006d8820 _$E255
// FUNCTION: STBC 0x006d8830 _$E260
// FUNCTION: STBC 0x006d8840 _$E259
// FUNCTION: STBC 0x006d8850 _$E137
// FUNCTION: STBC 0x006d8860 _$E136
// FUNCTION: STBC 0x006d8870 _$E245
// FUNCTION: STBC 0x006d8880 _$E244
// FUNCTION: STBC 0x006d8890 _$E249
// FUNCTION: STBC 0x006d88a0 _$E248
// FUNCTION: STBC 0x006d88b0 _$E272
// FUNCTION: STBC 0x006d88c0 _$E271
// FUNCTION: STBC 0x006d88d0 _$E279
// FUNCTION: STBC 0x006d88e0 _$E278
// FUNCTION: STBC 0x006d88f0 _$E319
// FUNCTION: STBC 0x006d8900 _$E318
// FUNCTION: STBC 0x006d8910 _$E325
// FUNCTION: STBC 0x006d8920 _$E324
// FUNCTION: STBC 0x006d8930 _$E264
// FUNCTION: STBC 0x006d8940 _$E263
// FUNCTION: STBC 0x006d8950 _$E268
// FUNCTION: STBC 0x006d8960 _$E267
// FUNCTION: STBC 0x006d8970 _$E283
// FUNCTION: STBC 0x006d8980 _$E282
// FUNCTION: STBC 0x006d8990 _$E287
// FUNCTION: STBC 0x006d89a0 _$E286
// FUNCTION: STBC 0x006d89b0 _$E291
// FUNCTION: STBC 0x006d89c0 _$E290
// FUNCTION: STBC 0x006d89d0 _$E295
// FUNCTION: STBC 0x006d89e0 _$E294
// FUNCTION: STBC 0x006d89f0 _$E299
// FUNCTION: STBC 0x006d8a00 _$E298
// FUNCTION: STBC 0x006d8a10 _$E303
// FUNCTION: STBC 0x006d8a20 _$E302
// FUNCTION: STBC 0x006d8a30 _$E307
// FUNCTION: STBC 0x006d8a40 _$E306
// FUNCTION: STBC 0x006d8a50 _$E311
// FUNCTION: STBC 0x006d8a60 _$E310
// FUNCTION: STBC 0x006d8a70 _$E142
// FUNCTION: STBC 0x006d8a80 _$E141
// FUNCTION: STBC 0x006d8a90 _$E315
// FUNCTION: STBC 0x006d8aa0 _$E314
// FUNCTION: STBC 0x006d8ab0 _$E147
// FUNCTION: STBC 0x006d8ac0 _$E146
// FUNCTION: STBC 0x006d8ad0 _$E329
// FUNCTION: STBC 0x006d8ae0 _$E328
// FUNCTION: STBC 0x006d8af0 _$E333
// FUNCTION: STBC 0x006d8b00 _$E332
// FUNCTION: STBC 0x006d8b10 _$E337
// FUNCTION: STBC 0x006d8b20 _$E336
// FUNCTION: STBC 0x006d8b30 _$E341
// FUNCTION: STBC 0x006d8b40 _$E340
// FUNCTION: STBC 0x006d8b50 _$E156
// FUNCTION: STBC 0x006d8b60 _$E155
// FUNCTION: STBC 0x006d8b70 _$E345
// FUNCTION: STBC 0x006d8b80 _$E344
// FUNCTION: STBC 0x006d8b90 _$E349
// FUNCTION: STBC 0x006d8ba0 _$E348
// FUNCTION: STBC 0x006d8bb0 _$E353
// FUNCTION: STBC 0x006d8bc0 _$E352
// FUNCTION: STBC 0x006d8bd0 _$E162
// FUNCTION: STBC 0x006d8be0 _$E161
// FUNCTION: STBC 0x006d8bf0 _$E167
// FUNCTION: STBC 0x006d8c00 _$E166
// FUNCTION: STBC 0x006d8c10 _$E177
// FUNCTION: STBC 0x006d8c20 _$E176
// FUNCTION: STBC 0x006d8c30 _$E357
// FUNCTION: STBC 0x006d8c40 _$E356
// FUNCTION: STBC 0x006d8c50 _$E182
// FUNCTION: STBC 0x006d8c60 _$E181
// FUNCTION: STBC 0x006d8c70 _$E361
// FUNCTION: STBC 0x006d8c80 _$E360
// FUNCTION: STBC 0x006d8c90 _$E365
// FUNCTION: STBC 0x006d8ca0 _$E364
// FUNCTION: STBC 0x006d8cb0 _$E187
// FUNCTION: STBC 0x006d8cc0 _$E186
// FUNCTION: STBC 0x006d8cd0 _$E369
// FUNCTION: STBC 0x006d8ce0 _$E368
// FUNCTION: STBC 0x006d8cf0 _$E172
// FUNCTION: STBC 0x006d8d00 _$E171
// FUNCTION: STBC 0x006d8d10 _$E373
// FUNCTION: STBC 0x006d8d20 _$E372
// FUNCTION: STBC 0x006d8d30 _$E377
// FUNCTION: STBC 0x006d8d40 _$E376
// FUNCTION: STBC 0x006d8d50 _$E192
// FUNCTION: STBC 0x006d8d60 _$E191
// FUNCTION: STBC 0x006d8d70 _$E197
// FUNCTION: STBC 0x006d8d80 _$E196
// FUNCTION: STBC 0x006d8d90 _$E381
// FUNCTION: STBC 0x006d8da0 _$E380
// FUNCTION: STBC 0x006d8db0 _$E385
// FUNCTION: STBC 0x006d8dc0 _$E384
// FUNCTION: STBC 0x006d8dd0 _$E389
// FUNCTION: STBC 0x006d8de0 _$E388
// FUNCTION: STBC 0x006d8df0 _$E393
// FUNCTION: STBC 0x006d8e00 _$E392
// FUNCTION: STBC 0x006d8e10 _$E397
// FUNCTION: STBC 0x006d8e20 _$E396
// FUNCTION: STBC 0x006d8e30 _$E401
// FUNCTION: STBC 0x006d8e40 _$E400
// FUNCTION: STBC 0x006d8e50 _$E405
// FUNCTION: STBC 0x006d8e60 _$E404
// FUNCTION: STBC 0x006d8e70 _$E409
// FUNCTION: STBC 0x006d8e80 _$E408
// FUNCTION: STBC 0x006d8e90 _$E202
// FUNCTION: STBC 0x006d8ea0 _$E201
// FUNCTION: STBC 0x006d8eb0 _$E413
// FUNCTION: STBC 0x006d8ec0 _$E412
// FUNCTION: STBC 0x006d8ed0 _$E207
// FUNCTION: STBC 0x006d8ee0 _$E206
// FUNCTION: STBC 0x006d8ef0 _$E212
// FUNCTION: STBC 0x006d8f00 _$E211

// DATA: STBC 0x0095adf8
TGEventHandlerObject *ANY_TARGET = (TGEventHandlerObject *)-1;

// DATA: STBC 0x0095adfc
TGEventHandlerObject *INVALID_DESTINATION = (TGEventHandlerObject *)-1;

/*
================
TGEventHandlerObject::Cast

The object as an event handler; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006d8f10
TGEventHandlerObject *TGEventHandlerObject::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_TGEVENTHANDLEROBJECT ) ) {
		return (TGEventHandlerObject *)object;
	}
	return NULL;
}

// The constructor and destructor of classHandlers.
// FUNCTION: STBC 0x006d8f40 _$E419
// FUNCTION: STBC 0x006d8f50 _$E415
// FUNCTION: STBC 0x006d8f60 _$E418
// FUNCTION: STBC 0x006d8f70 _$E416

// DATA: STBC 0x00998558
TGEventHandlerTable TGEventHandlerObject::classHandlers;

/*
================
TGEventHandlerObject::TGEventHandlerObject
================
*/
// FUNCTION: STBC 0x006d8f90
TGEventHandlerObject::TGEventHandlerObject( long id ) : TGTemplatedAttrObject( id ) {
	handlers = NULL;
}

/*
================
TGEventHandlerObject::GetObjType
================
*/
// FUNCTION: STBC 0x006d8fb0
int TGEventHandlerObject::GetObjType( void ) {
	return CT_TGEVENTHANDLEROBJECT;
}

/*
================
TGEventHandlerObject::GetClassName
================
*/
// FUNCTION: STBC 0x006d8ff0
char *TGEventHandlerObject::GetClassName( void ) {
	return "TGEventHandlerObject";
}

/*
================
TGEventHandlerObject::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x006d9000
char *TGEventHandlerObject::GetSwigTypeName( void ) {
	return "_p_TGEventHandlerObject";
}

/*
================
TGEventHandlerObject::GetPythonClassName
================
*/
// FUNCTION: STBC 0x006d9010
char *TGEventHandlerObject::GetPythonClassName( void ) {
	return "TGEventHandlerObjectPtr";
}

/*
================
TGEventHandlerObject::GetClassHandlers

The handlers of the class; every handler class returns its own static table.
================
*/
// FUNCTION: STBC 0x006d9020
TGEventHandlerTable *TGEventHandlerObject::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
TGEventHandlerObject::~TGEventHandlerObject
================
*/
// FUNCTION: STBC 0x006d9060
TGEventHandlerObject::~TGEventHandlerObject( void ) {
	if ( handlers != NULL ) {
		delete handlers;
		handlers = NULL;
	}
	g_kEventManager.RemoveAllBroadcastHandlersForObject( this );
}

/*
================
TGEventHandlerObject::CallNextHandler

Passes the event on to the handler after the one running; false when the
event is not being handled.
================
*/
// FUNCTION: STBC 0x006d90e0
bool TGEventHandlerObject::CallNextHandler( TGEvent *event ) {
	if ( event->currentTable != NULL ) {
		return event->currentTable->CallNextHandler( event, this );
	}
	return false;
}

/*
================
TGEventHandlerObject::Serialize

A flag for the instance handlers, then the handlers.
================
*/
// FUNCTION: STBC 0x006d9100
bool TGEventHandlerObject::Serialize( TGStream *stream ) {
	bool result = true;
	if ( !TGTemplatedAttrObject::Serialize( stream ) ) {
		return false;
	}

	if ( handlers != NULL ) {
		stream->WriteChar( 1 );
		if ( !handlers->Serialize( stream ) ) {
			result = false;
		}
	} else {
		stream->WriteChar( 0 );
	}
	return result;
}

/*
================
TGEventHandlerObject::UnSerialize
================
*/
// FUNCTION: STBC 0x006d9160
bool TGEventHandlerObject::UnSerialize( TGStream *stream ) {
	bool result = true;
	if ( !TGTemplatedAttrObject::UnSerialize( stream ) ) {
		return false;
	}

	char hasHandlers = stream->ReadChar();
	if ( hasHandlers ) {
		if ( handlers == NULL ) {
			handlers = new TGEventHandlerTable;
			if ( handlers == NULL ) {
				result = false;
			}
			handlers->SetParent( GetClassHandlers() );
		}
		if ( !handlers->UnSerialize( stream ) ) {
			result = false;
		}
	} else if ( handlers != NULL ) {
		delete handlers;
		handlers = NULL;
	}
	return result;
}

/*
================
TGEventHandlerObject::ProcessEvent

Calls the first handler of the event's type, the object's own before its
class's. Handlers pass the event on with CallNextHandler; the event's place
in the handler lists is restored afterwards, so that events can be handled
from within handlers.
================
*/
// FUNCTION: STBC 0x006d9240
bool TGEventHandlerObject::ProcessEvent( TGEvent *event ) {
	TGEventHandlerTable *table = event->currentTable;
	TGHandler *handler = event->currentHandler;

	event->currentTable = NULL;
	event->currentHandler = FindHandlers( event->GetEventType(), &event->currentTable );
	if ( event->currentHandler != NULL ) {
		event->currentHandler->Call( event, this );
	}

	event->currentTable = table;
	event->currentHandler = handler;
	return true;
}

/*
================
TGEventHandlerObject::AddFuncHandlerForClass
================
*/
// FUNCTION: STBC 0x006d9290
bool TGEventHandlerObject::AddFuncHandlerForClass( TGEventHandlerTable *table, int eventType, char *function ) {
	return table->AddHandler( eventType, function, true, false );
}

/*
================
TGEventHandlerObject::AddMethodHandlerForClass
================
*/
// FUNCTION: STBC 0x006d92b0
bool TGEventHandlerObject::AddMethodHandlerForClass( TGEventHandlerTable *table, int eventType, char *method ) {
	return table->AddHandler( eventType, method, true, true );
}

/*
================
TGEventHandlerObject::AddPythonFuncHandlerForClass
================
*/
// FUNCTION: STBC 0x006d92d0
bool TGEventHandlerObject::AddPythonFuncHandlerForClass( TGEventHandlerTable *table, int eventType, char *function ) {
	return table->AddHandler( eventType, function, false, false );
}

/*
================
TGEventHandlerObject::AddPythonMethodHandlerForClass
================
*/
// FUNCTION: STBC 0x006d92f0
bool TGEventHandlerObject::AddPythonMethodHandlerForClass( TGEventHandlerTable *table, int eventType, char *method ) {
	return table->AddHandler( eventType, method, false, true );
}

/*
================
TGEventHandlerObject::RemoveHandlerForClass
================
*/
// FUNCTION: STBC 0x006d9310
bool TGEventHandlerObject::RemoveHandlerForClass( TGEventHandlerTable *table, int eventType, char *function ) {
	return table->RemoveHandler( eventType, function );
}

/*
================
TGEventHandlerObject::CreateFirstInstanceHandlerTableIfNeeded

Makes the object's own handler table on first use. The name is SWON's:
Tesla_pt.exe 0xD36841 (TGEventHandlerObject.cpp) reports
"TGEventHandlerObject::CreateFirstInstanceHandlerTableIfNeeded :ERROR:  Error
allocating memory for new TGEventHandlerTable." when the allocation fails.
================
*/
// FUNCTION: STBC 0x006d9330
bool TGEventHandlerObject::CreateFirstInstanceHandlerTableIfNeeded( void ) {
	if ( handlers == NULL ) {
		handlers = new TGEventHandlerTable;
		if ( handlers == NULL ) {
			return false;
		}
		handlers->SetParent( GetClassHandlers() );
	}
	return true;
}

/*
================
TGEventHandlerObject::AddFuncHandlerForInstance
================
*/
// FUNCTION: STBC 0x006d93c0
bool TGEventHandlerObject::AddFuncHandlerForInstance( int eventType, char *function ) {
	if ( !CreateFirstInstanceHandlerTableIfNeeded() ) {
		return false;
	}
	return handlers->AddHandler( eventType, function, true, false );
}

/*
================
TGEventHandlerObject::AddMethodHandlerForInstance
================
*/
// FUNCTION: STBC 0x006d93f0
bool TGEventHandlerObject::AddMethodHandlerForInstance( int eventType, char *method ) {
	if ( !CreateFirstInstanceHandlerTableIfNeeded() ) {
		return false;
	}
	return handlers->AddHandler( eventType, method, true, true );
}

/*
================
TGEventHandlerObject::AddPythonFuncHandlerForInstance
================
*/
// FUNCTION: STBC 0x006d9420
bool TGEventHandlerObject::AddPythonFuncHandlerForInstance( int eventType, char *function ) {
	if ( !CreateFirstInstanceHandlerTableIfNeeded() ) {
		return false;
	}
	return handlers->AddHandler( eventType, function, false, false );
}

/*
================
TGEventHandlerObject::AddPythonMethodHandlerForInstance
================
*/
// FUNCTION: STBC 0x006d9450
bool TGEventHandlerObject::AddPythonMethodHandlerForInstance( int eventType, char *method ) {
	if ( !CreateFirstInstanceHandlerTableIfNeeded() ) {
		return false;
	}
	return handlers->AddHandler( eventType, method, false, true );
}

/*
================
TGEventHandlerObject::RemoveHandlerForInstance
================
*/
// FUNCTION: STBC 0x006d9480
bool TGEventHandlerObject::RemoveHandlerForInstance( int eventType, char *function ) {
	if ( handlers != NULL ) {
		return handlers->RemoveHandler( eventType, function );
	}
	return false;
}

/*
================
TGEventHandlerObject::RemoveAllInstanceHandlers
================
*/
// FUNCTION: STBC 0x006d94a0
bool TGEventHandlerObject::RemoveAllInstanceHandlers( void ) {
	if ( handlers != NULL ) {
		handlers->RemoveAllHandlers();
		delete handlers;
		handlers = NULL;
	}
	return true;
}

/*
================
TGEventHandlerObject::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x006d94e0
void TGEventHandlerObject::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( &TGEventHandlerObject::DeleteMeStage1, "TGEventHandlerObject::DeleteMeStage1" );
	g_kEventManager.RegisterHandlerMethod( &TGEventHandlerObject::DeleteMeStage2, "TGEventHandlerObject::DeleteMeStage2" );
}

/*
================
TGEventHandlerObject::RegisterHandlers
================
*/
// FUNCTION: STBC 0x006d9510
void TGEventHandlerObject::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_DELETE_OBJECT_PUBLIC, "TGEventHandlerObject::DeleteMeStage1" );
	AddMethodHandlerForClass( &classHandlers, ET_DELETE_OBJECT_PRIVATE, "TGEventHandlerObject::DeleteMeStage2" );
}

/*
================
TGEventHandlerObject::DeleteMeStage1

Posts the second stage to the object as a private event.
================
*/
// FUNCTION: STBC 0x006d9540
void TGEventHandlerObject::DeleteMeStage1( TGEvent *event ) {
	TGEvent *stage2 = new TGEvent;
	stage2->SetDestination( this );
	stage2->SetEventType( ET_DELETE_OBJECT_PRIVATE );
	stage2->SetPrivate( true );
	g_kEventManager.AddEvent( stage2 );

	CallNextHandler( event );
}

/*
================
TGEventHandlerObject::DeleteMeStage2

Deletes the object once the other handlers have seen the event.
================
*/
// FUNCTION: STBC 0x006d95b0
void TGEventHandlerObject::DeleteMeStage2( TGEvent *event ) {
	CallNextHandler( event );
	delete this;
}

/*
================
TGEventHandlerObject::FindHandlers

The first handlers of the event type: the object's own, else its class's.
================
*/
// FUNCTION: STBC 0x006d95d0
TGHandler *TGEventHandlerObject::FindHandlers( int eventType, TGEventHandlerTable **owner ) {
	if ( handlers != NULL ) {
		TGHandler *handler = handlers->FindHandlers( eventType, owner );
		if ( handler != NULL ) {
			return handler;
		}
	}
	return GetClassHandlers()->FindHandlers( eventType, owner );
}
