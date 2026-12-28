/*
===============================================================================

	TGPythonInstanceWrapper.cpp

===============================================================================
*/

#include <iostream>
#include "TGPythonInstanceWrapper.h"
#include "TGEventHandlerTable.h"
#include "PyEmbed.h"
#include "TGStream.h"
#include "NiMain.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006df380 _$E98
// FUNCTION: STBC 0x006df390 _$E97
// FUNCTION: STBC 0x006df3a0 _$E102
// FUNCTION: STBC 0x006df3b0 _$E101
// FUNCTION: STBC 0x006df3c0 _$E106
// FUNCTION: STBC 0x006df3d0 _$E105
// FUNCTION: STBC 0x006df3e0 _$E110
// FUNCTION: STBC 0x006df3f0 _$E109
// FUNCTION: STBC 0x006df400 _$E114
// FUNCTION: STBC 0x006df410 _$E113
// FUNCTION: STBC 0x006df420 _$E118
// FUNCTION: STBC 0x006df430 _$E117
// FUNCTION: STBC 0x006df440 _$E140
// FUNCTION: STBC 0x006df450 _$E139
// FUNCTION: STBC 0x006df460 _$E147
// FUNCTION: STBC 0x006df470 _$E146
// FUNCTION: STBC 0x006df480 _$E160
// FUNCTION: STBC 0x006df490 _$E159
// FUNCTION: STBC 0x006df4a0 _$E165
// FUNCTION: STBC 0x006df4b0 _$E164
// FUNCTION: STBC 0x006df4c0 _$E172
// FUNCTION: STBC 0x006df4d0 _$E171
// FUNCTION: STBC 0x006df4e0 _$E176
// FUNCTION: STBC 0x006df4f0 _$E175
// FUNCTION: STBC 0x006df500 _$E180
// FUNCTION: STBC 0x006df510 _$E179
// FUNCTION: STBC 0x006df520 _$E187
// FUNCTION: STBC 0x006df530 _$E186
// FUNCTION: STBC 0x006df540 _$E197
// FUNCTION: STBC 0x006df550 _$E196
// FUNCTION: STBC 0x006df560 _$E201
// FUNCTION: STBC 0x006df570 _$E200
// FUNCTION: STBC 0x006df580 _$E206
// FUNCTION: STBC 0x006df590 _$E205
// FUNCTION: STBC 0x006df5a0 _$E218
// FUNCTION: STBC 0x006df5b0 _$E217
// FUNCTION: STBC 0x006df5c0 _$E222
// FUNCTION: STBC 0x006df5d0 _$E221
// FUNCTION: STBC 0x006df5e0 _$E226
// FUNCTION: STBC 0x006df5f0 _$E225
// FUNCTION: STBC 0x006df600 _$E233
// FUNCTION: STBC 0x006df610 _$E232
// FUNCTION: STBC 0x006df620 _$E237
// FUNCTION: STBC 0x006df630 _$E236
// FUNCTION: STBC 0x006df640 _$E243
// FUNCTION: STBC 0x006df650 _$E242
// FUNCTION: STBC 0x006df660 _$E247
// FUNCTION: STBC 0x006df670 _$E246
// FUNCTION: STBC 0x006df680 _$E251
// FUNCTION: STBC 0x006df690 _$E250
// FUNCTION: STBC 0x006df6a0 _$E255
// FUNCTION: STBC 0x006df6b0 _$E254
// FUNCTION: STBC 0x006df6c0 _$E259
// FUNCTION: STBC 0x006df6d0 _$E258
// FUNCTION: STBC 0x006df6e0 _$E263
// FUNCTION: STBC 0x006df6f0 _$E262
// FUNCTION: STBC 0x006df700 _$E267
// FUNCTION: STBC 0x006df710 _$E266
// FUNCTION: STBC 0x006df720 _$E271
// FUNCTION: STBC 0x006df730 _$E270
// FUNCTION: STBC 0x006df740 _$E275
// FUNCTION: STBC 0x006df750 _$E274
// FUNCTION: STBC 0x006df760 _$E279
// FUNCTION: STBC 0x006df770 _$E278
// FUNCTION: STBC 0x006df780 _$E283
// FUNCTION: STBC 0x006df790 _$E282
// FUNCTION: STBC 0x006df7a0 _$E288
// FUNCTION: STBC 0x006df7b0 _$E287
// FUNCTION: STBC 0x006df7c0 _$E292
// FUNCTION: STBC 0x006df7d0 _$E291
// FUNCTION: STBC 0x006df7e0 _$E297
// FUNCTION: STBC 0x006df7f0 _$E296
// FUNCTION: STBC 0x006df800 _$E301
// FUNCTION: STBC 0x006df810 _$E300
// FUNCTION: STBC 0x006df820 _$E305
// FUNCTION: STBC 0x006df830 _$E304
// FUNCTION: STBC 0x006df840 _$E309
// FUNCTION: STBC 0x006df850 _$E308
// FUNCTION: STBC 0x006df860 _$E313
// FUNCTION: STBC 0x006df870 _$E312
// FUNCTION: STBC 0x006df880 _$E318
// FUNCTION: STBC 0x006df890 _$E317
// FUNCTION: STBC 0x006df8a0 _$E322
// FUNCTION: STBC 0x006df8b0 _$E321
// FUNCTION: STBC 0x006df8c0 _$E326
// FUNCTION: STBC 0x006df8d0 _$E325
// FUNCTION: STBC 0x006df8e0 _$E330
// FUNCTION: STBC 0x006df8f0 _$E329
// FUNCTION: STBC 0x006df900 _$E336
// FUNCTION: STBC 0x006df910 _$E335
// FUNCTION: STBC 0x006df920 _$E341
// FUNCTION: STBC 0x006df930 _$E340
// FUNCTION: STBC 0x006df940 _$E346
// FUNCTION: STBC 0x006df950 _$E345
// FUNCTION: STBC 0x006df960 _$E350
// FUNCTION: STBC 0x006df970 _$E349
// FUNCTION: STBC 0x006df980 _$E355
// FUNCTION: STBC 0x006df990 _$E354
// FUNCTION: STBC 0x006df9a0 _$E359
// FUNCTION: STBC 0x006df9b0 _$E358
// FUNCTION: STBC 0x006df9c0 _$E363
// FUNCTION: STBC 0x006df9d0 _$E362
// FUNCTION: STBC 0x006df9e0 _$E368
// FUNCTION: STBC 0x006df9f0 _$E367
// FUNCTION: STBC 0x006dfa00 _$E372
// FUNCTION: STBC 0x006dfa10 _$E371
// FUNCTION: STBC 0x006dfa20 _$E377
// FUNCTION: STBC 0x006dfa30 _$E376
// FUNCTION: STBC 0x006dfa40 _$E381
// FUNCTION: STBC 0x006dfa50 _$E380
// FUNCTION: STBC 0x006dfa60 _$E385
// FUNCTION: STBC 0x006dfa70 _$E384
// FUNCTION: STBC 0x006dfa80 _$E390
// FUNCTION: STBC 0x006dfa90 _$E389
// FUNCTION: STBC 0x006dfaa0 _$E395
// FUNCTION: STBC 0x006dfab0 _$E394
// FUNCTION: STBC 0x006dfac0 _$E399
// FUNCTION: STBC 0x006dfad0 _$E398
// FUNCTION: STBC 0x006dfae0 _$E403
// FUNCTION: STBC 0x006dfaf0 _$E402
// FUNCTION: STBC 0x006dfb00 _$E407
// FUNCTION: STBC 0x006dfb10 _$E406
// FUNCTION: STBC 0x006dfb20 _$E411
// FUNCTION: STBC 0x006dfb30 _$E410
// FUNCTION: STBC 0x006dfb40 _$E415
// FUNCTION: STBC 0x006dfb50 _$E414
// FUNCTION: STBC 0x006dfb60 _$E419
// FUNCTION: STBC 0x006dfb70 _$E418
// FUNCTION: STBC 0x006dfb80 _$E423
// FUNCTION: STBC 0x006dfb90 _$E422
// FUNCTION: STBC 0x006dfba0 _$E427
// FUNCTION: STBC 0x006dfbb0 _$E426
// FUNCTION: STBC 0x006dfbc0 _$E432
// FUNCTION: STBC 0x006dfbd0 _$E431
// FUNCTION: STBC 0x006dfbe0 _$E436
// FUNCTION: STBC 0x006dfbf0 _$E435
// FUNCTION: STBC 0x006dfc00 _$E441
// FUNCTION: STBC 0x006dfc10 _$E440
// FUNCTION: STBC 0x006dfc20 _$E446
// FUNCTION: STBC 0x006dfc30 _$E445

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006e0070 _$E460
// FUNCTION: STBC 0x006e0090 _$E459
// FUNCTION: STBC 0x006df300 _$E32
// FUNCTION: STBC 0x006df310 _$E29
// FUNCTION: STBC 0x006df320 _$E31
// FUNCTION: STBC 0x006df330 _$E30
// FUNCTION: STBC 0x006df340 _$E38
// FUNCTION: STBC 0x006df350 _$E35
// FUNCTION: STBC 0x006df360 _$E37
// FUNCTION: STBC 0x006df370 _$E36

/*
================
TGPythonInstanceWrapper::TGPythonInstanceWrapper
================
*/
// FUNCTION: STBC 0x006dfc90 ??0TGPythonInstanceWrapper@@QAE@XZ
TGPythonInstanceWrapper::TGPythonInstanceWrapper( void ) : instance( NULL ) {
}

/*
================
TGPythonInstanceWrapper_SetPyWrapper

Takes the wrapper's shadow instance and the instance to wrap.
================
*/
// FUNCTION: STBC 0x006dfcb0
PyObject *TGPythonInstanceWrapper_SetPyWrapper( PyObject *self, PyObject *args ) {
	PyObject *instance = NULL;
	PyObject *wrapperInstance = NULL;
	PyArg_ParseTuple( args, "OO", &wrapperInstance, &instance );
	if ( PyErr_Occurred() ) {
		PyErr_Print();
		PyErr_Clear();
	}

	TGPythonInstanceWrapper *wrapper = NULL;
	PyEmbed::GetTypedObjectPointer( wrapperInstance, (void **)&wrapper, "TGPythonInstanceWrapper *" );
	if ( wrapper != NULL ) {
		wrapper->instance = instance;	// BUG: no reference is taken on the instance
	}

	Py_INCREF( Py_None );
	return Py_None;
}

/*
================
TGPythonInstanceWrapper::Serialize
================
*/
// FUNCTION: STBC 0x006dfd40
bool TGPythonInstanceWrapper::Serialize( TGStream *stream ) {
	return TGEventHandlerObject::Serialize( stream );
}


/*
================
TGPythonInstanceWrapper::GetState

An instance that owns its wrapper files the wrapper's write for the stream.
================
*/
// FUNCTION: STBC 0x006dfd50
bool TGPythonInstanceWrapper::GetState( PyObject *instance, PyObject **state ) {
	PyObject *thisown = PyObject_GetAttrString( instance, "thisown" );
	if ( thisown != NULL ) {
		if ( PyInt_AsLong( thisown ) == 1 ) {
			PyStreamCallback *callback = new PyStreamCallback;
			callback->function = WriteWrapper;
			callback->object = instance;
			PyEmbed::streamCallbacks.AddTail( callback );
		}
		Py_DECREF( thisown );
	}
	PyErr_Clear();
	return true;
}

/*
================
TGPythonInstanceWrapper::SetState

An instance that owns its wrapper files the wrapper's read for the stream,
for the instance that contains it; false when there is none.
================
*/
// FUNCTION: STBC 0x006dfe10
bool TGPythonInstanceWrapper::SetState( PyObject *instance, PyObject *state ) {
	bool result = true;

	PyObject *thisown = PyObject_GetAttrString( instance, "thisown" );
	if ( thisown != NULL ) {
		if ( PyInt_AsLong( thisown ) == 1 ) {
			PyObject *containingInstance = PyObject_GetAttrString( instance, "pContainingInstance" );
			if ( containingInstance == NULL ) {
				containingInstance = PyString_FromString( "Python instance containing a TGPythonInstanceWrapper doesn't have the necessary __getstate__ and __setstate__ functions.  (see KDeus)" );
				PyErr_Clear();
				result = false;
			}

			PyStreamCallback *callback = new PyStreamCallback;
			callback->function = ReadWrapper;
			callback->object = containingInstance;
			PyEmbed::streamCallbacks.AddTail( callback );
		}
		Py_DECREF( thisown );
	}
	PyErr_Clear();
	return result;
}

/*
================
TGPythonInstanceWrapper::WriteWrapper

Drops the instance's link to its container, then writes its wrapper.
================
*/
// FUNCTION: STBC 0x006dff00
bool TGPythonInstanceWrapper::WriteWrapper( PyObject *instance, TGStream *stream ) {
	if ( PyObject_HasAttrString( instance, "pContainingInstance" ) ) {
		PyObject_SetAttrString( instance, "pContainingInstance", NULL );

		TGPythonInstanceWrapper *wrapper = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&wrapper, "TGPythonInstanceWrapper" );
		if ( wrapper != NULL ) {
			return wrapper->Serialize( stream );
		}
	}
	return false;
}

/*
================
TGPythonInstanceWrapper::ReadWrapper

Reads the wrapper back and makes it wrap the containing instance, whose
reference the callback held.
================
*/
// FUNCTION: STBC 0x006dff60
bool TGPythonInstanceWrapper::ReadWrapper( PyObject *containingInstance, TGStream *stream ) {
	bool result = true;

	TGObject *object = TGObject::UnSerializeObject( stream, 0 );
	if ( object != NULL && object->IsTypeOf( CT_TG_PYTHON_INSTANCE_WRAPPER ) ) {
		( (TGPythonInstanceWrapper *)object )->instance = containingInstance;
	} else {
		result = false;
	}
	Py_DECREF( containingInstance );
	return result;
}

// The constructor and destructor of classHandlers.
// FUNCTION: STBC 0x006dfc40 _$E452
// FUNCTION: STBC 0x006dfc50 _$E448
// FUNCTION: STBC 0x006dfc60 _$E451
// FUNCTION: STBC 0x006dfc70 _$E449

// DATA: STBC 0x00998d90
TGEventHandlerTable TGPythonInstanceWrapper::classHandlers;
