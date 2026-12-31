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
// FUNCTION: STBC 0x006df380 _$E105
// FUNCTION: STBC 0x006df390 _$E104
// FUNCTION: STBC 0x006df3a0 _$E109
// FUNCTION: STBC 0x006df3b0 _$E108
// FUNCTION: STBC 0x006df3c0 _$E129
// FUNCTION: STBC 0x006df3d0 _$E128
// FUNCTION: STBC 0x006df3e0 _$E133
// FUNCTION: STBC 0x006df3f0 _$E132
// FUNCTION: STBC 0x006df400 _$E137
// FUNCTION: STBC 0x006df410 _$E136
// FUNCTION: STBC 0x006df420 _$E141
// FUNCTION: STBC 0x006df430 _$E140
// FUNCTION: STBC 0x006df440 _$E147
// FUNCTION: STBC 0x006df450 _$E146
// FUNCTION: STBC 0x006df460 _$E158
// FUNCTION: STBC 0x006df470 _$E157
// FUNCTION: STBC 0x006df480 _$E172
// FUNCTION: STBC 0x006df490 _$E171
// FUNCTION: STBC 0x006df4a0 _$E177
// FUNCTION: STBC 0x006df4b0 _$E176
// FUNCTION: STBC 0x006df4c0 _$E186
// FUNCTION: STBC 0x006df4d0 _$E185
// FUNCTION: STBC 0x006df4e0 _$E190
// FUNCTION: STBC 0x006df4f0 _$E189
// FUNCTION: STBC 0x006df500 _$E197
// FUNCTION: STBC 0x006df510 _$E196
// FUNCTION: STBC 0x006df520 _$E204
// FUNCTION: STBC 0x006df530 _$E203
// FUNCTION: STBC 0x006df540 _$E214
// FUNCTION: STBC 0x006df550 _$E213
// FUNCTION: STBC 0x006df560 _$E218
// FUNCTION: STBC 0x006df570 _$E217
// FUNCTION: STBC 0x006df580 _$E223
// FUNCTION: STBC 0x006df590 _$E222
// FUNCTION: STBC 0x006df5a0 _$E228
// FUNCTION: STBC 0x006df5b0 _$E227
// FUNCTION: STBC 0x006df5c0 _$E237
// FUNCTION: STBC 0x006df5d0 _$E236
// FUNCTION: STBC 0x006df5e0 _$E241
// FUNCTION: STBC 0x006df5f0 _$E240
// FUNCTION: STBC 0x006df600 _$E248
// FUNCTION: STBC 0x006df610 _$E247
// FUNCTION: STBC 0x006df620 _$E252
// FUNCTION: STBC 0x006df630 _$E251
// FUNCTION: STBC 0x006df640 _$E258
// FUNCTION: STBC 0x006df650 _$E257
// FUNCTION: STBC 0x006df660 _$E262
// FUNCTION: STBC 0x006df670 _$E261
// FUNCTION: STBC 0x006df680 _$E266
// FUNCTION: STBC 0x006df690 _$E265
// FUNCTION: STBC 0x006df6a0 _$E270
// FUNCTION: STBC 0x006df6b0 _$E269
// FUNCTION: STBC 0x006df6c0 _$E274
// FUNCTION: STBC 0x006df6d0 _$E273
// FUNCTION: STBC 0x006df6e0 _$E278
// FUNCTION: STBC 0x006df6f0 _$E277
// FUNCTION: STBC 0x006df700 _$E282
// FUNCTION: STBC 0x006df710 _$E281
// FUNCTION: STBC 0x006df720 _$E286
// FUNCTION: STBC 0x006df730 _$E285
// FUNCTION: STBC 0x006df740 _$E290
// FUNCTION: STBC 0x006df750 _$E289
// FUNCTION: STBC 0x006df760 _$E294
// FUNCTION: STBC 0x006df770 _$E293
// FUNCTION: STBC 0x006df780 _$E299
// FUNCTION: STBC 0x006df790 _$E298
// FUNCTION: STBC 0x006df7a0 _$E304
// FUNCTION: STBC 0x006df7b0 _$E303
// FUNCTION: STBC 0x006df7c0 _$E308
// FUNCTION: STBC 0x006df7d0 _$E307
// FUNCTION: STBC 0x006df7e0 _$E313
// FUNCTION: STBC 0x006df7f0 _$E312
// FUNCTION: STBC 0x006df800 _$E317
// FUNCTION: STBC 0x006df810 _$E316
// FUNCTION: STBC 0x006df820 _$E321
// FUNCTION: STBC 0x006df830 _$E320
// FUNCTION: STBC 0x006df840 _$E325
// FUNCTION: STBC 0x006df850 _$E324
// FUNCTION: STBC 0x006df860 _$E329
// FUNCTION: STBC 0x006df870 _$E328
// FUNCTION: STBC 0x006df880 _$E334
// FUNCTION: STBC 0x006df890 _$E333
// FUNCTION: STBC 0x006df8a0 _$E338
// FUNCTION: STBC 0x006df8b0 _$E337
// FUNCTION: STBC 0x006df8c0 _$E342
// FUNCTION: STBC 0x006df8d0 _$E341
// FUNCTION: STBC 0x006df8e0 _$E346
// FUNCTION: STBC 0x006df8f0 _$E345
// FUNCTION: STBC 0x006df900 _$E352
// FUNCTION: STBC 0x006df910 _$E351
// FUNCTION: STBC 0x006df920 _$E357
// FUNCTION: STBC 0x006df930 _$E356
// FUNCTION: STBC 0x006df940 _$E362
// FUNCTION: STBC 0x006df950 _$E361
// FUNCTION: STBC 0x006df960 _$E366
// FUNCTION: STBC 0x006df970 _$E365
// FUNCTION: STBC 0x006df980 _$E371
// FUNCTION: STBC 0x006df990 _$E370
// FUNCTION: STBC 0x006df9a0 _$E375
// FUNCTION: STBC 0x006df9b0 _$E374
// FUNCTION: STBC 0x006df9c0 _$E379
// FUNCTION: STBC 0x006df9d0 _$E378
// FUNCTION: STBC 0x006df9e0 _$E384
// FUNCTION: STBC 0x006df9f0 _$E383
// FUNCTION: STBC 0x006dfa00 _$E388
// FUNCTION: STBC 0x006dfa10 _$E387
// FUNCTION: STBC 0x006dfa20 _$E393
// FUNCTION: STBC 0x006dfa30 _$E392
// FUNCTION: STBC 0x006dfa40 _$E397
// FUNCTION: STBC 0x006dfa50 _$E396
// FUNCTION: STBC 0x006dfa60 _$E401
// FUNCTION: STBC 0x006dfa70 _$E400
// FUNCTION: STBC 0x006dfa80 _$E406
// FUNCTION: STBC 0x006dfa90 _$E405
// FUNCTION: STBC 0x006dfaa0 _$E411
// FUNCTION: STBC 0x006dfab0 _$E410
// FUNCTION: STBC 0x006dfac0 _$E415
// FUNCTION: STBC 0x006dfad0 _$E414
// FUNCTION: STBC 0x006dfae0 _$E419
// FUNCTION: STBC 0x006dfaf0 _$E418
// FUNCTION: STBC 0x006dfb00 _$E424
// FUNCTION: STBC 0x006dfb10 _$E423
// FUNCTION: STBC 0x006dfb20 _$E428
// FUNCTION: STBC 0x006dfb30 _$E427
// FUNCTION: STBC 0x006dfb40 _$E432
// FUNCTION: STBC 0x006dfb50 _$E431
// FUNCTION: STBC 0x006dfb60 _$E436
// FUNCTION: STBC 0x006dfb70 _$E435
// FUNCTION: STBC 0x006dfb80 _$E440
// FUNCTION: STBC 0x006dfb90 _$E439
// FUNCTION: STBC 0x006dfba0 _$E449
// FUNCTION: STBC 0x006dfbb0 _$E448
// FUNCTION: STBC 0x006dfbc0 _$E454
// FUNCTION: STBC 0x006dfbd0 _$E453
// FUNCTION: STBC 0x006dfbe0 _$E458
// FUNCTION: STBC 0x006dfbf0 _$E457
// FUNCTION: STBC 0x006dfc00 _$E463
// FUNCTION: STBC 0x006dfc10 _$E462
// FUNCTION: STBC 0x006dfc20 _$E468
// FUNCTION: STBC 0x006dfc30 _$E467

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006e0070 _$E484
// FUNCTION: STBC 0x006e0090 _$E483
// FUNCTION: STBC 0x006df300 _$E36
// FUNCTION: STBC 0x006df310 _$E33
// FUNCTION: STBC 0x006df320 _$E35
// FUNCTION: STBC 0x006df330 _$E34
// FUNCTION: STBC 0x006df340 _$E42
// FUNCTION: STBC 0x006df350 _$E39
// FUNCTION: STBC 0x006df360 _$E41
// FUNCTION: STBC 0x006df370 _$E40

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
// FUNCTION: STBC 0x006dfc40 _$E474
// FUNCTION: STBC 0x006dfc50 _$E470
// FUNCTION: STBC 0x006dfc60 _$E473
// FUNCTION: STBC 0x006dfc70 _$E471

// DATA: STBC 0x00998d90
TGEventHandlerTable TGPythonInstanceWrapper::classHandlers;
