/*
===============================================================================

	CPyDebug.cpp

===============================================================================
*/

#include <iostream>
#include "CPyDebug.h"

#include <string.h>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "PyEmbed.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00437880 _$E457
// FUNCTION: STBC 0x004378a0 _$E456

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004374e0 _$E32
// FUNCTION: STBC 0x004374f0 _$E29
// FUNCTION: STBC 0x00437500 _$E31
// FUNCTION: STBC 0x00437510 _$E30
// FUNCTION: STBC 0x00437520 _$E38
// FUNCTION: STBC 0x00437530 _$E35
// FUNCTION: STBC 0x00437540 _$E37
// FUNCTION: STBC 0x00437550 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00437560 _$E68
// FUNCTION: STBC 0x00437570 _$E67
// FUNCTION: STBC 0x00437580 _$E72
// FUNCTION: STBC 0x00437590 _$E71
// FUNCTION: STBC 0x004375a0 _$E76
// FUNCTION: STBC 0x004375b0 _$E75
// FUNCTION: STBC 0x004375c0 _$E80
// FUNCTION: STBC 0x004375d0 _$E79
// FUNCTION: STBC 0x004375e0 _$E84
// FUNCTION: STBC 0x004375f0 _$E83
// FUNCTION: STBC 0x00437600 _$E88
// FUNCTION: STBC 0x00437610 _$E87
// FUNCTION: STBC 0x00437620 _$E110
// FUNCTION: STBC 0x00437630 _$E109
// FUNCTION: STBC 0x00437640 _$E117
// FUNCTION: STBC 0x00437650 _$E116
// FUNCTION: STBC 0x00437660 _$E130
// FUNCTION: STBC 0x00437670 _$E129
// FUNCTION: STBC 0x00437680 _$E135
// FUNCTION: STBC 0x00437690 _$E134
// FUNCTION: STBC 0x004376a0 _$E142
// FUNCTION: STBC 0x004376b0 _$E141
// FUNCTION: STBC 0x004376c0 _$E146
// FUNCTION: STBC 0x004376d0 _$E145
// FUNCTION: STBC 0x004376e0 _$E150
// FUNCTION: STBC 0x004376f0 _$E149
// FUNCTION: STBC 0x00437700 _$E157
// FUNCTION: STBC 0x00437710 _$E156
// FUNCTION: STBC 0x00437720 _$E167
// FUNCTION: STBC 0x00437730 _$E166
// FUNCTION: STBC 0x00437740 _$E171
// FUNCTION: STBC 0x00437750 _$E170
// FUNCTION: STBC 0x00437760 _$E176
// FUNCTION: STBC 0x00437770 _$E175
// FUNCTION: STBC 0x00437780 _$E188
// FUNCTION: STBC 0x00437790 _$E187
// FUNCTION: STBC 0x004377a0 _$E192
// FUNCTION: STBC 0x004377b0 _$E191
// FUNCTION: STBC 0x004377c0 _$E196
// FUNCTION: STBC 0x004377d0 _$E195
// FUNCTION: STBC 0x004377e0 _$E203
// FUNCTION: STBC 0x004377f0 _$E202
// FUNCTION: STBC 0x00437800 _$E207
// FUNCTION: STBC 0x00437810 _$E206
// FUNCTION: STBC 0x00437820 _$E213
// FUNCTION: STBC 0x00437830 _$E212
// FUNCTION: STBC 0x00437840 _$E217
// FUNCTION: STBC 0x00437850 _$E216
// FUNCTION: STBC 0x00437860 _$E221
// FUNCTION: STBC 0x00437870 _$E220
// FUNCTION: STBC 0x004378b0 _$E225
// FUNCTION: STBC 0x004378c0 _$E224
// FUNCTION: STBC 0x004378d0 _$E229
// FUNCTION: STBC 0x004378e0 _$E228
// FUNCTION: STBC 0x004378f0 _$E233
// FUNCTION: STBC 0x00437900 _$E232
// FUNCTION: STBC 0x00437910 _$E237
// FUNCTION: STBC 0x00437920 _$E236
// FUNCTION: STBC 0x00437930 _$E241
// FUNCTION: STBC 0x00437940 _$E240
// FUNCTION: STBC 0x00437950 _$E245
// FUNCTION: STBC 0x00437960 _$E244
// FUNCTION: STBC 0x00437970 _$E249
// FUNCTION: STBC 0x00437980 _$E248
// FUNCTION: STBC 0x00437990 _$E253
// FUNCTION: STBC 0x004379a0 _$E252
// FUNCTION: STBC 0x004379b0 _$E258
// FUNCTION: STBC 0x004379c0 _$E257
// FUNCTION: STBC 0x004379d0 _$E262
// FUNCTION: STBC 0x004379e0 _$E261
// FUNCTION: STBC 0x004379f0 _$E267
// FUNCTION: STBC 0x00437a00 _$E266
// FUNCTION: STBC 0x00437a10 _$E271
// FUNCTION: STBC 0x00437a20 _$E270
// FUNCTION: STBC 0x00437a30 _$E275
// FUNCTION: STBC 0x00437a40 _$E274
// FUNCTION: STBC 0x00437a50 _$E279
// FUNCTION: STBC 0x00437a60 _$E278
// FUNCTION: STBC 0x00437a70 _$E283
// FUNCTION: STBC 0x00437a80 _$E282
// FUNCTION: STBC 0x00437a90 _$E288
// FUNCTION: STBC 0x00437aa0 _$E287
// FUNCTION: STBC 0x00437ab0 _$E292
// FUNCTION: STBC 0x00437ac0 _$E291
// FUNCTION: STBC 0x00437ad0 _$E296
// FUNCTION: STBC 0x00437ae0 _$E295
// FUNCTION: STBC 0x00437af0 _$E300
// FUNCTION: STBC 0x00437b00 _$E299
// FUNCTION: STBC 0x00437b10 _$E306
// FUNCTION: STBC 0x00437b20 _$E305
// FUNCTION: STBC 0x00437b30 _$E311
// FUNCTION: STBC 0x00437b40 _$E310
// FUNCTION: STBC 0x00437b50 _$E316
// FUNCTION: STBC 0x00437b60 _$E315
// FUNCTION: STBC 0x00437b70 _$E320
// FUNCTION: STBC 0x00437b80 _$E319
// FUNCTION: STBC 0x00437b90 _$E325
// FUNCTION: STBC 0x00437ba0 _$E324
// FUNCTION: STBC 0x00437bb0 _$E329
// FUNCTION: STBC 0x00437bc0 _$E328
// FUNCTION: STBC 0x00437bd0 _$E333
// FUNCTION: STBC 0x00437be0 _$E332
// FUNCTION: STBC 0x00437bf0 _$E338
// FUNCTION: STBC 0x00437c00 _$E337
// FUNCTION: STBC 0x00437c10 _$E342
// FUNCTION: STBC 0x00437c20 _$E341
// FUNCTION: STBC 0x00437c30 _$E347
// FUNCTION: STBC 0x00437c40 _$E346
// FUNCTION: STBC 0x00437c50 _$E351
// FUNCTION: STBC 0x00437c60 _$E350
// FUNCTION: STBC 0x00437c70 _$E355
// FUNCTION: STBC 0x00437c80 _$E354
// FUNCTION: STBC 0x00437c90 _$E360
// FUNCTION: STBC 0x00437ca0 _$E359
// FUNCTION: STBC 0x00437cb0 _$E365
// FUNCTION: STBC 0x00437cc0 _$E364
// FUNCTION: STBC 0x00437cd0 _$E369
// FUNCTION: STBC 0x00437ce0 _$E368
// FUNCTION: STBC 0x00437cf0 _$E373
// FUNCTION: STBC 0x00437d00 _$E372
// FUNCTION: STBC 0x00437d10 _$E377
// FUNCTION: STBC 0x00437d20 _$E376
// FUNCTION: STBC 0x00437d30 _$E381
// FUNCTION: STBC 0x00437d40 _$E380
// FUNCTION: STBC 0x00437d50 _$E385
// FUNCTION: STBC 0x00437d60 _$E384
// FUNCTION: STBC 0x00437d70 _$E389
// FUNCTION: STBC 0x00437d80 _$E388
// FUNCTION: STBC 0x00437d90 _$E393
// FUNCTION: STBC 0x00437da0 _$E392
// FUNCTION: STBC 0x00437db0 _$E397
// FUNCTION: STBC 0x00437dc0 _$E396
// FUNCTION: STBC 0x00437dd0 _$E402
// FUNCTION: STBC 0x00437de0 _$E401
// FUNCTION: STBC 0x00437df0 _$E406
// FUNCTION: STBC 0x00437e00 _$E405
// FUNCTION: STBC 0x00437e10 _$E411
// FUNCTION: STBC 0x00437e20 _$E410
// FUNCTION: STBC 0x00437e30 _$E416
// FUNCTION: STBC 0x00437e40 _$E415
// FUNCTION: STBC 0x00437e50 _$E420
// FUNCTION: STBC 0x00437e60 _$E419
// FUNCTION: STBC 0x00437e70 _$E425
// FUNCTION: STBC 0x00437e80 _$E424
// FUNCTION: STBC 0x00437e90 _$E429
// FUNCTION: STBC 0x00437ea0 _$E428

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
