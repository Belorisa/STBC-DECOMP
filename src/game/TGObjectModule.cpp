/*
===============================================================================

	TGObjectModule.cpp

===============================================================================
*/

#include <iostream>
#include "TGAttrObject.h"
#include "TGObjectModule.h"
#include "TGPointerMap.h"
#include "TGString.h"
#include "TGTemplatedAttrObject.h"
#include "PyEmbed.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006eea40 _$E36
// FUNCTION: STBC 0x006eea50 _$E33
// FUNCTION: STBC 0x006eea60 _$E35
// FUNCTION: STBC 0x006eea70 _$E34
// FUNCTION: STBC 0x006eea80 _$E42
// FUNCTION: STBC 0x006eea90 _$E39
// FUNCTION: STBC 0x006eeaa0 _$E41
// FUNCTION: STBC 0x006eeab0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006eeac0 _$E105
// FUNCTION: STBC 0x006eead0 _$E104
// FUNCTION: STBC 0x006eeae0 _$E109
// FUNCTION: STBC 0x006eeaf0 _$E108
// FUNCTION: STBC 0x006eeb00 _$E129
// FUNCTION: STBC 0x006eeb10 _$E128
// FUNCTION: STBC 0x006eeb20 _$E133
// FUNCTION: STBC 0x006eeb30 _$E132
// FUNCTION: STBC 0x006eeb40 _$E137
// FUNCTION: STBC 0x006eeb50 _$E136
// FUNCTION: STBC 0x006eeb60 _$E141
// FUNCTION: STBC 0x006eeb70 _$E140
// FUNCTION: STBC 0x006eeb80 _$E147
// FUNCTION: STBC 0x006eeb90 _$E146
// FUNCTION: STBC 0x006eeba0 _$E158
// FUNCTION: STBC 0x006eebb0 _$E157
// FUNCTION: STBC 0x006eebc0 _$E172
// FUNCTION: STBC 0x006eebd0 _$E171
// FUNCTION: STBC 0x006eebe0 _$E177
// FUNCTION: STBC 0x006eebf0 _$E176
// FUNCTION: STBC 0x006eec00 _$E186
// FUNCTION: STBC 0x006eec10 _$E185
// FUNCTION: STBC 0x006eec20 _$E190
// FUNCTION: STBC 0x006eec30 _$E189
// FUNCTION: STBC 0x006eec40 _$E197
// FUNCTION: STBC 0x006eec50 _$E196
// FUNCTION: STBC 0x006eec60 _$E204
// FUNCTION: STBC 0x006eec70 _$E203
// FUNCTION: STBC 0x006eec80 _$E214
// FUNCTION: STBC 0x006eec90 _$E213
// FUNCTION: STBC 0x006eeca0 _$E218
// FUNCTION: STBC 0x006eecb0 _$E217
// FUNCTION: STBC 0x006eecc0 _$E223
// FUNCTION: STBC 0x006eecd0 _$E222
// FUNCTION: STBC 0x006eece0 _$E228
// FUNCTION: STBC 0x006eecf0 _$E227
// FUNCTION: STBC 0x006eed00 _$E237
// FUNCTION: STBC 0x006eed10 _$E236
// FUNCTION: STBC 0x006eed20 _$E241
// FUNCTION: STBC 0x006eed30 _$E240
// FUNCTION: STBC 0x006eed40 _$E248
// FUNCTION: STBC 0x006eed50 _$E247
// FUNCTION: STBC 0x006eed60 _$E252
// FUNCTION: STBC 0x006eed70 _$E251
// FUNCTION: STBC 0x006eed80 _$E258
// FUNCTION: STBC 0x006eed90 _$E257
// FUNCTION: STBC 0x006eeda0 _$E262
// FUNCTION: STBC 0x006eedb0 _$E261
// FUNCTION: STBC 0x006eedc0 _$E266
// FUNCTION: STBC 0x006eedd0 _$E265
// FUNCTION: STBC 0x006eede0 _$E270
// FUNCTION: STBC 0x006eedf0 _$E269
// FUNCTION: STBC 0x006eee00 _$E274
// FUNCTION: STBC 0x006eee10 _$E273
// FUNCTION: STBC 0x006eee20 _$E278
// FUNCTION: STBC 0x006eee30 _$E277
// FUNCTION: STBC 0x006eee40 _$E282
// FUNCTION: STBC 0x006eee50 _$E281
// FUNCTION: STBC 0x006eee60 _$E286
// FUNCTION: STBC 0x006eee70 _$E285
// FUNCTION: STBC 0x006eee80 _$E290
// FUNCTION: STBC 0x006eee90 _$E289
// FUNCTION: STBC 0x006eeea0 _$E294
// FUNCTION: STBC 0x006eeeb0 _$E293
// FUNCTION: STBC 0x006eeec0 _$E299
// FUNCTION: STBC 0x006eeed0 _$E298
// FUNCTION: STBC 0x006eeee0 _$E304
// FUNCTION: STBC 0x006eeef0 _$E303
// FUNCTION: STBC 0x006eef00 _$E308
// FUNCTION: STBC 0x006eef10 _$E307
// FUNCTION: STBC 0x006eef20 _$E313
// FUNCTION: STBC 0x006eef30 _$E312
// FUNCTION: STBC 0x006eef40 _$E317
// FUNCTION: STBC 0x006eef50 _$E316
// FUNCTION: STBC 0x006eef60 _$E321
// FUNCTION: STBC 0x006eef70 _$E320
// FUNCTION: STBC 0x006eef80 _$E325
// FUNCTION: STBC 0x006eef90 _$E324
// FUNCTION: STBC 0x006eefa0 _$E329
// FUNCTION: STBC 0x006eefb0 _$E328
// FUNCTION: STBC 0x006eefc0 _$E334
// FUNCTION: STBC 0x006eefd0 _$E333
// FUNCTION: STBC 0x006eefe0 _$E338
// FUNCTION: STBC 0x006eeff0 _$E337
// FUNCTION: STBC 0x006ef000 _$E342
// FUNCTION: STBC 0x006ef010 _$E341
// FUNCTION: STBC 0x006ef020 _$E346
// FUNCTION: STBC 0x006ef030 _$E345
// FUNCTION: STBC 0x006ef040 _$E352
// FUNCTION: STBC 0x006ef050 _$E351
// FUNCTION: STBC 0x006ef060 _$E357
// FUNCTION: STBC 0x006ef070 _$E356
// FUNCTION: STBC 0x006ef080 _$E362
// FUNCTION: STBC 0x006ef090 _$E361
// FUNCTION: STBC 0x006ef0a0 _$E366
// FUNCTION: STBC 0x006ef0b0 _$E365
// FUNCTION: STBC 0x006ef0c0 _$E371
// FUNCTION: STBC 0x006ef0d0 _$E370
// FUNCTION: STBC 0x006ef0e0 _$E375
// FUNCTION: STBC 0x006ef0f0 _$E374
// FUNCTION: STBC 0x006ef100 _$E379
// FUNCTION: STBC 0x006ef110 _$E378
// FUNCTION: STBC 0x006ef120 _$E384
// FUNCTION: STBC 0x006ef130 _$E383
// FUNCTION: STBC 0x006ef140 _$E388
// FUNCTION: STBC 0x006ef150 _$E387
// FUNCTION: STBC 0x006ef160 _$E393
// FUNCTION: STBC 0x006ef170 _$E392
// FUNCTION: STBC 0x006ef180 _$E397
// FUNCTION: STBC 0x006ef190 _$E396
// FUNCTION: STBC 0x006ef1a0 _$E401
// FUNCTION: STBC 0x006ef1b0 _$E400
// FUNCTION: STBC 0x006ef1c0 _$E406
// FUNCTION: STBC 0x006ef1d0 _$E405
// FUNCTION: STBC 0x006ef1e0 _$E411
// FUNCTION: STBC 0x006ef1f0 _$E410
// FUNCTION: STBC 0x006ef200 _$E415
// FUNCTION: STBC 0x006ef210 _$E414
// FUNCTION: STBC 0x006ef220 _$E419
// FUNCTION: STBC 0x006ef230 _$E418
// FUNCTION: STBC 0x006ef240 _$E424
// FUNCTION: STBC 0x006ef250 _$E423
// FUNCTION: STBC 0x006ef260 _$E428
// FUNCTION: STBC 0x006ef270 _$E427
// FUNCTION: STBC 0x006ef280 _$E432
// FUNCTION: STBC 0x006ef290 _$E431
// FUNCTION: STBC 0x006ef2a0 _$E436
// FUNCTION: STBC 0x006ef2b0 _$E435
// FUNCTION: STBC 0x006ef2c0 _$E440
// FUNCTION: STBC 0x006ef2d0 _$E439
// FUNCTION: STBC 0x006ef2e0 _$E449
// FUNCTION: STBC 0x006ef2f0 _$E448
// FUNCTION: STBC 0x006ef300 _$E454
// FUNCTION: STBC 0x006ef310 _$E453
// FUNCTION: STBC 0x006ef320 _$E458
// FUNCTION: STBC 0x006ef330 _$E457
// FUNCTION: STBC 0x006ef340 _$E463
// FUNCTION: STBC 0x006ef350 _$E462
// FUNCTION: STBC 0x006ef360 _$E468
// FUNCTION: STBC 0x006ef370 _$E467

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006efdb0 _$E488
// FUNCTION: STBC 0x006efdd0 _$E487

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x006ef380 _$E473
// FUNCTION: STBC 0x006ef460 _$E472
// FUNCTION: STBC 0x006ef470 _$E471
// FUNCTION: STBC 0x006ef390 _$E470

// DATA: STBC 0x0099a418
TGPointerMap g_kTGPointerMap;

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006ef570 _$E478
// FUNCTION: STBC 0x006ef580 _$E475
// FUNCTION: STBC 0x006ef590 _$E477
// FUNCTION: STBC 0x006ef5a0 _$E476
// DATA: STBC 0x0099a4e8
TGObjectModule g_kTGObjectModule;		// g_k and the class's name, which fits retail's .bss order

/*
================
TGObjectModule::TGObjectModule
================
*/
// FUNCTION: STBC 0x006ef5c0
TGObjectModule::TGObjectModule( void ) : TGModule( 0x80000000 ) {
}

/*
================
TGObjectModule::Initialize

The startup: the creators of the attribute objects, the Python state
functions and the Python method of TGString.
================
*/
// FUNCTION: STBC 0x006ef5e0
void TGObjectModule::Initialize( void ) {
	TGObject::RegisterCreator( TGATTROBJECT_TYPE, CreateTGAttrObject );
	TGObject::RegisterCreator( TGTEMPLATEDATTROBJECT_TYPE, CreateTGTemplatedAttrObject );
	RegisterStateFunctions();
	PyEmbed::AddClassMethod( TGString_GetCString, "TGString", "GetCString" );
}

/*
================
TGObjectModule::CreateTGAttrObject
================
*/
// FUNCTION: STBC 0x006ef760
TGObject *TGObjectModule::CreateTGAttrObject( long id ) {
	return new TGAttrObject( id );
}

/*
================
TGObjectModule::CreateTGTemplatedAttrObject
================
*/
// FUNCTION: STBC 0x006ef790
TGObject *TGObjectModule::CreateTGTemplatedAttrObject( long id ) {
	return new TGTemplatedAttrObject( id );
}

/*
================
TGObjectModule::Load

Forgets the saved addresses of the last load.
================
*/
// FUNCTION: STBC 0x006ef7c0
void TGObjectModule::Load( void ) {
	g_kTGPointerMap.RemoveAll();
}

/*
================
TGObjectModule::Unload
================
*/
// FUNCTION: STBC 0x006ef830
void TGObjectModule::Unload( void ) {
}

/*
================
TGObjectModule::Terminate

The end: the table of the objects by ID goes with its last object.
================
*/
// FUNCTION: STBC 0x006ef840
void TGObjectModule::Terminate( void ) {
	TGObject::ReleaseObjectTable();
}

/*
================
TGObjectModule::RegisterStateFunctions

TGObject shadow instances save their object's ID and are pointed at the
loaded object again; NiAVObject shadow instances come back invalid.
================
*/
// FUNCTION: STBC 0x006ef850
void TGObjectModule::RegisterStateFunctions( void ) {
	PyEmbed::AddGetStateFunction( GetTGObjectState, "TGObject" );
	PyEmbed::AddSetStateFunction( SetTGObjectState, "TGObject" );
	PyEmbed::AddSetStateFunction( SetNiAVObjectState, "NiAVObject" );
}

/*
================
TGObjectModule::GetTGObjectState

Adds the object's ID to the instance's dictionary as "_ID_". False when
the instance has no dictionary or no object, or when its object is no
longer the live object of its ID.
================
*/
// FUNCTION: STBC 0x006efa70
bool TGObjectModule::GetTGObjectState( PyObject *instance, PyObject **state ) {
	PyObject *dict;
	if ( PyEmbed::GetAttribute( instance, "__dict__", "O", &dict ) == -1 ) {
		return false;
	}

	TGObject *object = NULL;
	PyEmbed::GetTypedObjectPointer( instance, (void **)&object, "TGObject" );
	if ( object == NULL ) {
		return false;
	}

	long id = object->GetObjID();
	if ( TGObject::GetTGObjectPtr( id ) != object ) {
		// The pointer string is fetched for a report the release build
		// does not make.
		PyObject *pointer = PyDict_GetItemString( dict, "this" );
		if ( pointer != NULL && PyString_Check( pointer ) ) {
			PyString_AsString( pointer );
		}
		return false;
	}

	PyObject *idObject = PyInt_FromLong( id );
	PyDict_SetItemString( dict, "_ID_", idObject );
	Py_DECREF( idObject );
	return true;
}

/*
================
TGObjectModule::SetTGObjectState

Restores the instance's dictionary; when it holds an ID, the instance is
pointed at the object of that ID at the end of the load.
================
*/
// FUNCTION: STBC 0x006efb40
bool TGObjectModule::SetTGObjectState( PyObject *instance, PyObject *state ) {
	if ( PyObject_SetAttrString( instance, "__dict__", state ) != -1 ) {
		PyObject *idObject = PyDict_GetItemString( state, "_ID_" );
		if ( idObject != NULL ) {
			TGObject::AddFixUpCallback( FixUpInstance, instance, (void *)PyInt_AsLong( idObject ) );
		}
	}
	return true;
}

/*
================
TGObjectModule::FixUpInstance

Gives the instance a pointer string to the loaded object of the ID. An ID
without an object gets a NULL pointer, and the call fails.

The reference to the old pointer string is never released.
================
*/
// FUNCTION: STBC 0x006efb90
bool TGObjectModule::FixUpInstance( void *instance, void *id ) {
	bool fixed = true;

	PyObject *pointer = PyObject_GetAttrString( (PyObject *)instance, "this" );
	if ( pointer != NULL ) {
		TGObject *object = TGObject::GetTGObjectPtr( (long)id );
		PyObject *newPointer;
		if ( object != NULL ) {
			newPointer = PyEmbed::NewPointerStringOfType( object, pointer );
		} else {
			newPointer = PyEmbed::NewPointerStringOfType( NULL, pointer );
			fixed = false;
		}

		if ( PyObject_SetAttrString( (PyObject *)instance, "this", newPointer ) == -1 ) {
			fixed = false;
		}
	} else {
		fixed = false;
	}
	return fixed;
}

/*
================
TGObjectModule::SetNiAVObjectState

Restores the instance's dictionary, but not its object: the instance
loses its pointer and is marked invalid and not owning.

The references to the two new integers are never released.
================
*/
// FUNCTION: STBC 0x006efc00
bool TGObjectModule::SetNiAVObjectState( PyObject *instance, PyObject *state ) {
	if ( PyObject_SetAttrString( instance, "__dict__", state ) == -1 ) {
		return false;
	}
	PyObject_SetAttrString( instance, "this", NULL );
	PyObject_SetAttrString( instance, "INVALID", PyInt_FromLong( 1 ) );
	PyObject_SetAttrString( instance, "thisown", PyInt_FromLong( 0 ) );
	return true;
}
