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
// FUNCTION: STBC 0x006eea40 _$E32
// FUNCTION: STBC 0x006eea50 _$E29
// FUNCTION: STBC 0x006eea60 _$E31
// FUNCTION: STBC 0x006eea70 _$E30
// FUNCTION: STBC 0x006eea80 _$E38
// FUNCTION: STBC 0x006eea90 _$E35
// FUNCTION: STBC 0x006eeaa0 _$E37
// FUNCTION: STBC 0x006eeab0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006eeac0 _$E98
// FUNCTION: STBC 0x006eead0 _$E97
// FUNCTION: STBC 0x006eeae0 _$E102
// FUNCTION: STBC 0x006eeaf0 _$E101
// FUNCTION: STBC 0x006eeb00 _$E106
// FUNCTION: STBC 0x006eeb10 _$E105
// FUNCTION: STBC 0x006eeb20 _$E110
// FUNCTION: STBC 0x006eeb30 _$E109
// FUNCTION: STBC 0x006eeb40 _$E114
// FUNCTION: STBC 0x006eeb50 _$E113
// FUNCTION: STBC 0x006eeb60 _$E118
// FUNCTION: STBC 0x006eeb70 _$E117
// FUNCTION: STBC 0x006eeb80 _$E140
// FUNCTION: STBC 0x006eeb90 _$E139
// FUNCTION: STBC 0x006eeba0 _$E147
// FUNCTION: STBC 0x006eebb0 _$E146
// FUNCTION: STBC 0x006eebc0 _$E160
// FUNCTION: STBC 0x006eebd0 _$E159
// FUNCTION: STBC 0x006eebe0 _$E165
// FUNCTION: STBC 0x006eebf0 _$E164
// FUNCTION: STBC 0x006eec00 _$E172
// FUNCTION: STBC 0x006eec10 _$E171
// FUNCTION: STBC 0x006eec20 _$E176
// FUNCTION: STBC 0x006eec30 _$E175
// FUNCTION: STBC 0x006eec40 _$E180
// FUNCTION: STBC 0x006eec50 _$E179
// FUNCTION: STBC 0x006eec60 _$E187
// FUNCTION: STBC 0x006eec70 _$E186
// FUNCTION: STBC 0x006eec80 _$E197
// FUNCTION: STBC 0x006eec90 _$E196
// FUNCTION: STBC 0x006eeca0 _$E201
// FUNCTION: STBC 0x006eecb0 _$E200
// FUNCTION: STBC 0x006eecc0 _$E206
// FUNCTION: STBC 0x006eecd0 _$E205
// FUNCTION: STBC 0x006eece0 _$E218
// FUNCTION: STBC 0x006eecf0 _$E217
// FUNCTION: STBC 0x006eed00 _$E222
// FUNCTION: STBC 0x006eed10 _$E221
// FUNCTION: STBC 0x006eed20 _$E226
// FUNCTION: STBC 0x006eed30 _$E225
// FUNCTION: STBC 0x006eed40 _$E233
// FUNCTION: STBC 0x006eed50 _$E232
// FUNCTION: STBC 0x006eed60 _$E237
// FUNCTION: STBC 0x006eed70 _$E236
// FUNCTION: STBC 0x006eed80 _$E243
// FUNCTION: STBC 0x006eed90 _$E242
// FUNCTION: STBC 0x006eeda0 _$E247
// FUNCTION: STBC 0x006eedb0 _$E246
// FUNCTION: STBC 0x006eedc0 _$E251
// FUNCTION: STBC 0x006eedd0 _$E250
// FUNCTION: STBC 0x006eede0 _$E255
// FUNCTION: STBC 0x006eedf0 _$E254
// FUNCTION: STBC 0x006eee00 _$E259
// FUNCTION: STBC 0x006eee10 _$E258
// FUNCTION: STBC 0x006eee20 _$E263
// FUNCTION: STBC 0x006eee30 _$E262
// FUNCTION: STBC 0x006eee40 _$E267
// FUNCTION: STBC 0x006eee50 _$E266
// FUNCTION: STBC 0x006eee60 _$E271
// FUNCTION: STBC 0x006eee70 _$E270
// FUNCTION: STBC 0x006eee80 _$E275
// FUNCTION: STBC 0x006eee90 _$E274
// FUNCTION: STBC 0x006eeea0 _$E279
// FUNCTION: STBC 0x006eeeb0 _$E278
// FUNCTION: STBC 0x006eeec0 _$E283
// FUNCTION: STBC 0x006eeed0 _$E282
// FUNCTION: STBC 0x006eeee0 _$E288
// FUNCTION: STBC 0x006eeef0 _$E287
// FUNCTION: STBC 0x006eef00 _$E292
// FUNCTION: STBC 0x006eef10 _$E291
// FUNCTION: STBC 0x006eef20 _$E297
// FUNCTION: STBC 0x006eef30 _$E296
// FUNCTION: STBC 0x006eef40 _$E301
// FUNCTION: STBC 0x006eef50 _$E300
// FUNCTION: STBC 0x006eef60 _$E305
// FUNCTION: STBC 0x006eef70 _$E304
// FUNCTION: STBC 0x006eef80 _$E309
// FUNCTION: STBC 0x006eef90 _$E308
// FUNCTION: STBC 0x006eefa0 _$E313
// FUNCTION: STBC 0x006eefb0 _$E312
// FUNCTION: STBC 0x006eefc0 _$E318
// FUNCTION: STBC 0x006eefd0 _$E317
// FUNCTION: STBC 0x006eefe0 _$E322
// FUNCTION: STBC 0x006eeff0 _$E321
// FUNCTION: STBC 0x006ef000 _$E326
// FUNCTION: STBC 0x006ef010 _$E325
// FUNCTION: STBC 0x006ef020 _$E330
// FUNCTION: STBC 0x006ef030 _$E329
// FUNCTION: STBC 0x006ef040 _$E336
// FUNCTION: STBC 0x006ef050 _$E335
// FUNCTION: STBC 0x006ef060 _$E341
// FUNCTION: STBC 0x006ef070 _$E340
// FUNCTION: STBC 0x006ef080 _$E346
// FUNCTION: STBC 0x006ef090 _$E345
// FUNCTION: STBC 0x006ef0a0 _$E350
// FUNCTION: STBC 0x006ef0b0 _$E349
// FUNCTION: STBC 0x006ef0c0 _$E355
// FUNCTION: STBC 0x006ef0d0 _$E354
// FUNCTION: STBC 0x006ef0e0 _$E359
// FUNCTION: STBC 0x006ef0f0 _$E358
// FUNCTION: STBC 0x006ef100 _$E363
// FUNCTION: STBC 0x006ef110 _$E362
// FUNCTION: STBC 0x006ef120 _$E368
// FUNCTION: STBC 0x006ef130 _$E367
// FUNCTION: STBC 0x006ef140 _$E372
// FUNCTION: STBC 0x006ef150 _$E371
// FUNCTION: STBC 0x006ef160 _$E377
// FUNCTION: STBC 0x006ef170 _$E376
// FUNCTION: STBC 0x006ef180 _$E381
// FUNCTION: STBC 0x006ef190 _$E380
// FUNCTION: STBC 0x006ef1a0 _$E385
// FUNCTION: STBC 0x006ef1b0 _$E384
// FUNCTION: STBC 0x006ef1c0 _$E390
// FUNCTION: STBC 0x006ef1d0 _$E389
// FUNCTION: STBC 0x006ef1e0 _$E395
// FUNCTION: STBC 0x006ef1f0 _$E394
// FUNCTION: STBC 0x006ef200 _$E399
// FUNCTION: STBC 0x006ef210 _$E398
// FUNCTION: STBC 0x006ef220 _$E403
// FUNCTION: STBC 0x006ef230 _$E402
// FUNCTION: STBC 0x006ef240 _$E407
// FUNCTION: STBC 0x006ef250 _$E406
// FUNCTION: STBC 0x006ef260 _$E411
// FUNCTION: STBC 0x006ef270 _$E410
// FUNCTION: STBC 0x006ef280 _$E415
// FUNCTION: STBC 0x006ef290 _$E414
// FUNCTION: STBC 0x006ef2a0 _$E419
// FUNCTION: STBC 0x006ef2b0 _$E418
// FUNCTION: STBC 0x006ef2c0 _$E423
// FUNCTION: STBC 0x006ef2d0 _$E422
// FUNCTION: STBC 0x006ef2e0 _$E427
// FUNCTION: STBC 0x006ef2f0 _$E426
// FUNCTION: STBC 0x006ef300 _$E432
// FUNCTION: STBC 0x006ef310 _$E431
// FUNCTION: STBC 0x006ef320 _$E436
// FUNCTION: STBC 0x006ef330 _$E435
// FUNCTION: STBC 0x006ef340 _$E441
// FUNCTION: STBC 0x006ef350 _$E440
// FUNCTION: STBC 0x006ef360 _$E446
// FUNCTION: STBC 0x006ef370 _$E445

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006efdb0 _$E464
// FUNCTION: STBC 0x006efdd0 _$E463

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x006ef380 _$E451
// FUNCTION: STBC 0x006ef390 _$E448

// DATA: STBC 0x0099a418
TGPointerMap pointerMap;

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006ef570 _$E456
// FUNCTION: STBC 0x006ef580 _$E453
// FUNCTION: STBC 0x006ef590 _$E455
// FUNCTION: STBC 0x006ef5a0 _$E454
// DATA: STBC 0x0099a4e8
TGObjectModule objectModule;		// invented name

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
	pointerMap.RemoveAll();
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
