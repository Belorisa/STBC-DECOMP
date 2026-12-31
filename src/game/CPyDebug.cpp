/*
===============================================================================

	CPyDebug.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "CPyDebug.h"

#include <string.h>
#include "PyEmbed.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00437880 _$E572
// FUNCTION: STBC 0x004378a0 _$E571

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004374e0 _$E36
// FUNCTION: STBC 0x004374f0 _$E33
// FUNCTION: STBC 0x00437500 _$E35
// FUNCTION: STBC 0x00437510 _$E34
// FUNCTION: STBC 0x00437520 _$E42
// FUNCTION: STBC 0x00437530 _$E39
// FUNCTION: STBC 0x00437540 _$E41
// FUNCTION: STBC 0x00437550 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00437560 _$E87
// FUNCTION: STBC 0x00437570 _$E86
// FUNCTION: STBC 0x00437580 _$E91
// FUNCTION: STBC 0x00437590 _$E90
// FUNCTION: STBC 0x004375a0 _$E111
// FUNCTION: STBC 0x004375b0 _$E110
// FUNCTION: STBC 0x004375c0 _$E115
// FUNCTION: STBC 0x004375d0 _$E114
// FUNCTION: STBC 0x004375e0 _$E119
// FUNCTION: STBC 0x004375f0 _$E118
// FUNCTION: STBC 0x00437600 _$E123
// FUNCTION: STBC 0x00437610 _$E122
// FUNCTION: STBC 0x00437620 _$E129
// FUNCTION: STBC 0x00437630 _$E128
// FUNCTION: STBC 0x00437640 _$E140
// FUNCTION: STBC 0x00437650 _$E139
// FUNCTION: STBC 0x00437660 _$E154
// FUNCTION: STBC 0x00437670 _$E153
// FUNCTION: STBC 0x00437680 _$E159
// FUNCTION: STBC 0x00437690 _$E158
// FUNCTION: STBC 0x004376a0 _$E168
// FUNCTION: STBC 0x004376b0 _$E167
// FUNCTION: STBC 0x004376c0 _$E172
// FUNCTION: STBC 0x004376d0 _$E171
// FUNCTION: STBC 0x004376e0 _$E179
// FUNCTION: STBC 0x004376f0 _$E178
// FUNCTION: STBC 0x00437700 _$E186
// FUNCTION: STBC 0x00437710 _$E185
// FUNCTION: STBC 0x00437720 _$E196
// FUNCTION: STBC 0x00437730 _$E195
// FUNCTION: STBC 0x00437740 _$E200
// FUNCTION: STBC 0x00437750 _$E199
// FUNCTION: STBC 0x00437760 _$E205
// FUNCTION: STBC 0x00437770 _$E204
// FUNCTION: STBC 0x00437780 _$E210
// FUNCTION: STBC 0x00437790 _$E209
// FUNCTION: STBC 0x004377a0 _$E219
// FUNCTION: STBC 0x004377b0 _$E218
// FUNCTION: STBC 0x004377c0 _$E223
// FUNCTION: STBC 0x004377d0 _$E222
// FUNCTION: STBC 0x004377e0 _$E230
// FUNCTION: STBC 0x004377f0 _$E229
// FUNCTION: STBC 0x00437800 _$E234
// FUNCTION: STBC 0x00437810 _$E233
// FUNCTION: STBC 0x00437820 _$E240
// FUNCTION: STBC 0x00437830 _$E239
// FUNCTION: STBC 0x00437840 _$E244
// FUNCTION: STBC 0x00437850 _$E243
// FUNCTION: STBC 0x00437860 _$E248
// FUNCTION: STBC 0x00437870 _$E247
// FUNCTION: STBC 0x004378b0 _$E252
// FUNCTION: STBC 0x004378c0 _$E251
// FUNCTION: STBC 0x004378d0 _$E256
// FUNCTION: STBC 0x004378e0 _$E255
// FUNCTION: STBC 0x004378f0 _$E260
// FUNCTION: STBC 0x00437900 _$E259
// FUNCTION: STBC 0x00437910 _$E264
// FUNCTION: STBC 0x00437920 _$E263
// FUNCTION: STBC 0x00437930 _$E268
// FUNCTION: STBC 0x00437940 _$E267
// FUNCTION: STBC 0x00437950 _$E272
// FUNCTION: STBC 0x00437960 _$E271
// FUNCTION: STBC 0x00437970 _$E276
// FUNCTION: STBC 0x00437980 _$E275
// FUNCTION: STBC 0x00437990 _$E281
// FUNCTION: STBC 0x004379a0 _$E280
// FUNCTION: STBC 0x004379b0 _$E286
// FUNCTION: STBC 0x004379c0 _$E285
// FUNCTION: STBC 0x004379d0 _$E290
// FUNCTION: STBC 0x004379e0 _$E289
// FUNCTION: STBC 0x004379f0 _$E295
// FUNCTION: STBC 0x00437a00 _$E294
// FUNCTION: STBC 0x00437a10 _$E299
// FUNCTION: STBC 0x00437a20 _$E298
// FUNCTION: STBC 0x00437a30 _$E303
// FUNCTION: STBC 0x00437a40 _$E302
// FUNCTION: STBC 0x00437a50 _$E307
// FUNCTION: STBC 0x00437a60 _$E306
// FUNCTION: STBC 0x00437a70 _$E311
// FUNCTION: STBC 0x00437a80 _$E310
// FUNCTION: STBC 0x00437a90 _$E316
// FUNCTION: STBC 0x00437aa0 _$E315
// FUNCTION: STBC 0x00437ab0 _$E320
// FUNCTION: STBC 0x00437ac0 _$E319
// FUNCTION: STBC 0x00437ad0 _$E324
// FUNCTION: STBC 0x00437ae0 _$E323
// FUNCTION: STBC 0x00437af0 _$E328
// FUNCTION: STBC 0x00437b00 _$E327
// FUNCTION: STBC 0x00437b10 _$E334
// FUNCTION: STBC 0x00437b20 _$E333
// FUNCTION: STBC 0x00437b30 _$E339
// FUNCTION: STBC 0x00437b40 _$E338
// FUNCTION: STBC 0x00437b50 _$E344
// FUNCTION: STBC 0x00437b60 _$E343
// FUNCTION: STBC 0x00437b70 _$E348
// FUNCTION: STBC 0x00437b80 _$E347
// FUNCTION: STBC 0x00437b90 _$E353
// FUNCTION: STBC 0x00437ba0 _$E352
// FUNCTION: STBC 0x00437bb0 _$E357
// FUNCTION: STBC 0x00437bc0 _$E356
// FUNCTION: STBC 0x00437bd0 _$E361
// FUNCTION: STBC 0x00437be0 _$E360
// FUNCTION: STBC 0x00437bf0 _$E366
// FUNCTION: STBC 0x00437c00 _$E365
// FUNCTION: STBC 0x00437c10 _$E370
// FUNCTION: STBC 0x00437c20 _$E369
// FUNCTION: STBC 0x00437c30 _$E375
// FUNCTION: STBC 0x00437c40 _$E374
// FUNCTION: STBC 0x00437c50 _$E379
// FUNCTION: STBC 0x00437c60 _$E378
// FUNCTION: STBC 0x00437c70 _$E383
// FUNCTION: STBC 0x00437c80 _$E382
// FUNCTION: STBC 0x00437c90 _$E388
// FUNCTION: STBC 0x00437ca0 _$E387
// FUNCTION: STBC 0x00437cb0 _$E393
// FUNCTION: STBC 0x00437cc0 _$E392
// FUNCTION: STBC 0x00437cd0 _$E397
// FUNCTION: STBC 0x00437ce0 _$E396
// FUNCTION: STBC 0x00437cf0 _$E401
// FUNCTION: STBC 0x00437d00 _$E400
// FUNCTION: STBC 0x00437d10 _$E406
// FUNCTION: STBC 0x00437d20 _$E405
// FUNCTION: STBC 0x00437d30 _$E410
// FUNCTION: STBC 0x00437d40 _$E409
// FUNCTION: STBC 0x00437d50 _$E414
// FUNCTION: STBC 0x00437d60 _$E413
// FUNCTION: STBC 0x00437d70 _$E418
// FUNCTION: STBC 0x00437d80 _$E417
// FUNCTION: STBC 0x00437d90 _$E422
// FUNCTION: STBC 0x00437da0 _$E421
// FUNCTION: STBC 0x00437db0 _$E431
// FUNCTION: STBC 0x00437dc0 _$E430
// FUNCTION: STBC 0x00437dd0 _$E436
// FUNCTION: STBC 0x00437de0 _$E435
// FUNCTION: STBC 0x00437df0 _$E440
// FUNCTION: STBC 0x00437e00 _$E439
// FUNCTION: STBC 0x00437e10 _$E445
// FUNCTION: STBC 0x00437e20 _$E444
// FUNCTION: STBC 0x00437e30 _$E450
// FUNCTION: STBC 0x00437e40 _$E449
// FUNCTION: STBC 0x00437e50 _$E520
// FUNCTION: STBC 0x00437e60 _$E519
// FUNCTION: STBC 0x00437e70 _$E525
// FUNCTION: STBC 0x00437e80 _$E524
// FUNCTION: STBC 0x00437e90 _$E529
// FUNCTION: STBC 0x00437ea0 _$E528

/*
================
CPyDebug::CPyDebug
================
*/
// FUNCTION: STBC 0x004372e0
CPyDebug::CPyDebug( char *name_ ) {
	name = NULL;
	if ( name_ != NULL ) {
		name = new char[strlen( name_ ) + 1];
		strcpy( name, name_ );
	}
}

/*
================
CPyDebug::~CPyDebug
================
*/
// FUNCTION: STBC 0x00437340
CPyDebug::~CPyDebug( void ) {
	if ( name != NULL ) {
		delete [] name;
	}
}

/*
================
CPyDebug::Print

The release build prints nothing.
================
*/
// FUNCTION: STBC 0x00437350
void CPyDebug::Print( char *text ) {
}

/*
================
CPyDebug_SaveInstance

The printer's name goes into the instance as DebugType, or None.
================
*/
// FUNCTION: STBC 0x00437360
bool CPyDebug_SaveInstance( PyObject *instance, PyObject **state ) {
	CPyDebug *debug = NULL;
	PyEmbed::GetTypedObjectPointer( instance, (void **)&debug, "CPyDebug" );
	if ( debug == NULL ) {
		return false;
	}
	if ( debug->GetName() != NULL ) {
		// BUG: the new string is never released
		PyObject_SetAttrString( instance, "DebugType", PyString_FromString( debug->GetName() ) );
	} else {
		// BUG: None is stored without a new reference
		PyObject_SetAttrString( instance, "DebugType", Py_None );
	}
	return true;
}

/*
================
CPyDebug_LoadInstance

Makes a new printer from the state's DebugType and gives the instance the
SWIG pointer to it.
================
*/
// FUNCTION: STBC 0x004373d0
bool CPyDebug_LoadInstance( PyObject *instance, PyObject *state ) {
	PyObject *debugType = PyDict_GetItemString( state, "DebugType" );
	CPyDebug *debug;
	if ( debugType == Py_None ) {
		debug = new CPyDebug( NULL );
	} else {
		debug = new CPyDebug( PyString_AsString( debugType ) );
	}
	PyObject *pointer = PyEmbed::NewPointerString( (unsigned int)debug, "CPyDebug" );
	if ( pointer == NULL ) {
		return false;
	}
	// BUG: the new integer is never released
	if ( PyObject_SetAttrString( instance, "thisown", PyInt_FromLong( 1 ) ) == -1 ) {
		return false;
	}
	return PyObject_SetAttrString( instance, "this", pointer ) == -1 ? false : true;
}
