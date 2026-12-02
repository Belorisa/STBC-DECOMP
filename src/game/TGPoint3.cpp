/*
===============================================================================

	TGPoint3.cpp

	TGPoint3's out-of-line methods and its constant points.

===============================================================================
*/

#include <iostream>
#include <stdlib.h>
#include <math.h>

#include "TGPoint3.h"
#include "TGMatrix3.h"
#include "PyEmbed.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0045ec70 _$E32
// FUNCTION: STBC 0x0045ec80 _$E29
// FUNCTION: STBC 0x0045ec90 _$E31
// FUNCTION: STBC 0x0045eca0 _$E30
// FUNCTION: STBC 0x0045ecb0 _$E38
// FUNCTION: STBC 0x0045ecc0 _$E35
// FUNCTION: STBC 0x0045ecd0 _$E37
// FUNCTION: STBC 0x0045ece0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0045ecf0 _$E83
// FUNCTION: STBC 0x0045ed00 _$E82
// FUNCTION: STBC 0x0045ed10 _$E87
// FUNCTION: STBC 0x0045ed20 _$E86
// FUNCTION: STBC 0x0045ed30 _$E91
// FUNCTION: STBC 0x0045ed40 _$E90
// FUNCTION: STBC 0x0045ed50 _$E95
// FUNCTION: STBC 0x0045ed60 _$E94
// FUNCTION: STBC 0x0045ed70 _$E99
// FUNCTION: STBC 0x0045ed80 _$E98
// FUNCTION: STBC 0x0045ed90 _$E103
// FUNCTION: STBC 0x0045eda0 _$E102
// FUNCTION: STBC 0x0045edb0 _$E118
// FUNCTION: STBC 0x0045edc0 _$E117
// FUNCTION: STBC 0x0045edd0 _$E125
// FUNCTION: STBC 0x0045ede0 _$E124
// FUNCTION: STBC 0x0045edf0 _$E138
// FUNCTION: STBC 0x0045ee00 _$E137
// FUNCTION: STBC 0x0045ee10 _$E143
// FUNCTION: STBC 0x0045ee20 _$E142
// FUNCTION: STBC 0x0045ee30 _$E230
// FUNCTION: STBC 0x0045ee40 _$E229
// FUNCTION: STBC 0x0045ee50 _$E234
// FUNCTION: STBC 0x0045ee60 _$E233
// FUNCTION: STBC 0x0045ee70 _$E238
// FUNCTION: STBC 0x0045ee80 _$E237
// FUNCTION: STBC 0x0045ee90 _$E245
// FUNCTION: STBC 0x0045eea0 _$E244
// FUNCTION: STBC 0x0045eeb0 _$E267
// FUNCTION: STBC 0x0045eec0 _$E266
// FUNCTION: STBC 0x0045eed0 _$E271
// FUNCTION: STBC 0x0045eee0 _$E270
// FUNCTION: STBC 0x0045eef0 _$E148
// FUNCTION: STBC 0x0045ef00 _$E147
// FUNCTION: STBC 0x0045ef10 _$E256
// FUNCTION: STBC 0x0045ef20 _$E255
// FUNCTION: STBC 0x0045ef30 _$E260
// FUNCTION: STBC 0x0045ef40 _$E259
// FUNCTION: STBC 0x0045ef50 _$E283
// FUNCTION: STBC 0x0045ef60 _$E282
// FUNCTION: STBC 0x0045ef70 _$E290
// FUNCTION: STBC 0x0045ef80 _$E289
// FUNCTION: STBC 0x0045ef90 _$E330
// FUNCTION: STBC 0x0045efa0 _$E329
// FUNCTION: STBC 0x0045efb0 _$E336
// FUNCTION: STBC 0x0045efc0 _$E335
// FUNCTION: STBC 0x0045efd0 _$E275
// FUNCTION: STBC 0x0045efe0 _$E274
// FUNCTION: STBC 0x0045eff0 _$E279
// FUNCTION: STBC 0x0045f000 _$E278
// FUNCTION: STBC 0x0045f010 _$E294
// FUNCTION: STBC 0x0045f020 _$E293
// FUNCTION: STBC 0x0045f030 _$E298
// FUNCTION: STBC 0x0045f040 _$E297
// FUNCTION: STBC 0x0045f050 _$E302
// FUNCTION: STBC 0x0045f060 _$E301
// FUNCTION: STBC 0x0045f070 _$E306
// FUNCTION: STBC 0x0045f080 _$E305
// FUNCTION: STBC 0x0045f0c0 _$E310
// FUNCTION: STBC 0x0045f0d0 _$E309
// FUNCTION: STBC 0x0045f0e0 _$E314
// FUNCTION: STBC 0x0045f0f0 _$E313
// FUNCTION: STBC 0x0045f100 _$E318
// FUNCTION: STBC 0x0045f110 _$E317
// FUNCTION: STBC 0x0045f120 _$E322
// FUNCTION: STBC 0x0045f130 _$E321
// FUNCTION: STBC 0x0045f140 _$E153
// FUNCTION: STBC 0x0045f150 _$E152
// FUNCTION: STBC 0x0045f160 _$E326
// FUNCTION: STBC 0x0045f170 _$E325
// FUNCTION: STBC 0x0045f180 _$E158
// FUNCTION: STBC 0x0045f190 _$E157
// FUNCTION: STBC 0x0045f1a0 _$E340
// FUNCTION: STBC 0x0045f1b0 _$E339
// FUNCTION: STBC 0x0045f1c0 _$E344
// FUNCTION: STBC 0x0045f1d0 _$E343
// FUNCTION: STBC 0x0045f1e0 _$E348
// FUNCTION: STBC 0x0045f1f0 _$E347
// FUNCTION: STBC 0x0045f200 _$E352
// FUNCTION: STBC 0x0045f210 _$E351
// FUNCTION: STBC 0x0045f220 _$E167
// FUNCTION: STBC 0x0045f230 _$E166
// FUNCTION: STBC 0x0045f240 _$E356
// FUNCTION: STBC 0x0045f250 _$E355
// FUNCTION: STBC 0x0045f260 _$E360
// FUNCTION: STBC 0x0045f270 _$E359
// FUNCTION: STBC 0x0045f280 _$E364
// FUNCTION: STBC 0x0045f290 _$E363
// FUNCTION: STBC 0x0045f2a0 _$E173
// FUNCTION: STBC 0x0045f2b0 _$E172
// FUNCTION: STBC 0x0045f2c0 _$E178
// FUNCTION: STBC 0x0045f2d0 _$E177
// FUNCTION: STBC 0x0045f2e0 _$E188
// FUNCTION: STBC 0x0045f2f0 _$E187
// FUNCTION: STBC 0x0045f300 _$E368
// FUNCTION: STBC 0x0045f310 _$E367
// FUNCTION: STBC 0x0045f320 _$E193
// FUNCTION: STBC 0x0045f330 _$E192
// FUNCTION: STBC 0x0045f340 _$E372
// FUNCTION: STBC 0x0045f350 _$E371
// FUNCTION: STBC 0x0045f360 _$E376
// FUNCTION: STBC 0x0045f370 _$E375
// FUNCTION: STBC 0x0045f380 _$E198
// FUNCTION: STBC 0x0045f390 _$E197
// FUNCTION: STBC 0x0045f3a0 _$E380
// FUNCTION: STBC 0x0045f3b0 _$E379
// FUNCTION: STBC 0x0045f3c0 _$E183
// FUNCTION: STBC 0x0045f3d0 _$E182
// FUNCTION: STBC 0x0045f3e0 _$E384
// FUNCTION: STBC 0x0045f3f0 _$E383
// FUNCTION: STBC 0x0045f400 _$E388
// FUNCTION: STBC 0x0045f410 _$E387
// FUNCTION: STBC 0x0045f420 _$E203
// FUNCTION: STBC 0x0045f430 _$E202
// FUNCTION: STBC 0x0045f440 _$E208
// FUNCTION: STBC 0x0045f450 _$E207
// FUNCTION: STBC 0x0045f460 _$E392
// FUNCTION: STBC 0x0045f470 _$E391
// FUNCTION: STBC 0x0045f480 _$E396
// FUNCTION: STBC 0x0045f490 _$E395
// FUNCTION: STBC 0x0045f4a0 _$E400
// FUNCTION: STBC 0x0045f4b0 _$E399
// FUNCTION: STBC 0x0045f4c0 _$E404
// FUNCTION: STBC 0x0045f4d0 _$E403
// FUNCTION: STBC 0x0045f4e0 _$E408
// FUNCTION: STBC 0x0045f4f0 _$E407
// FUNCTION: STBC 0x0045f500 _$E412
// FUNCTION: STBC 0x0045f510 _$E411
// FUNCTION: STBC 0x0045f520 _$E416
// FUNCTION: STBC 0x0045f530 _$E415
// FUNCTION: STBC 0x0045f540 _$E420
// FUNCTION: STBC 0x0045f550 _$E419
// FUNCTION: STBC 0x0045f560 _$E213
// FUNCTION: STBC 0x0045f570 _$E212
// FUNCTION: STBC 0x0045f580 _$E424
// FUNCTION: STBC 0x0045f590 _$E423
// FUNCTION: STBC 0x0045f5a0 _$E218
// FUNCTION: STBC 0x0045f5b0 _$E217
// FUNCTION: STBC 0x0045f5c0 _$E223
// FUNCTION: STBC 0x0045f5d0 _$E222
// FUNCTION: STBC 0x0045f5e0 _$E428
// FUNCTION: STBC 0x0045f5f0 _$E427
// FUNCTION: STBC 0x0045f600 _$E433
// FUNCTION: STBC 0x0045f610 _$E432
// FUNCTION: STBC 0x0045f620 _$E437
// FUNCTION: STBC 0x0045f630 _$E436

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0045f090 _$E496
// FUNCTION: STBC 0x0045f0b0 _$E495

// FUNCTION: STBC 0x0045e450 _$E442
// FUNCTION: STBC 0x0045e460 _$E439
// FUNCTION: STBC 0x0045e480 _$E441
// FUNCTION: STBC 0x0045e490 _$E440
// DATA: STBC 0x00980df0
const TGPoint3 MODEL_FORWARD( 0.0f, 1.0f, 0.0f );
// FUNCTION: STBC 0x0045e4a0 _$E447
// FUNCTION: STBC 0x0045e4b0 _$E444
// FUNCTION: STBC 0x0045e4d0 _$E446
// FUNCTION: STBC 0x0045e4e0 _$E445
// DATA: STBC 0x00980f20
const TGPoint3 MODEL_BACKWARD( 0.0f, -1.0f, 0.0f );
// FUNCTION: STBC 0x0045e4f0 _$E452
// FUNCTION: STBC 0x0045e500 _$E449
// FUNCTION: STBC 0x0045e520 _$E451
// FUNCTION: STBC 0x0045e530 _$E450
// DATA: STBC 0x00980e30
const TGPoint3 MODEL_UP( 0.0f, 0.0f, 1.0f );
// FUNCTION: STBC 0x0045e540 _$E457
// FUNCTION: STBC 0x0045e550 _$E454
// FUNCTION: STBC 0x0045e570 _$E456
// FUNCTION: STBC 0x0045e580 _$E455
// DATA: STBC 0x00980ee8
const TGPoint3 MODEL_DOWN( 0.0f, 0.0f, -1.0f );
// FUNCTION: STBC 0x0045e590 _$E462
// FUNCTION: STBC 0x0045e5a0 _$E459
// FUNCTION: STBC 0x0045e5c0 _$E461
// FUNCTION: STBC 0x0045e5d0 _$E460
// DATA: STBC 0x00980e50
const TGPoint3 MODEL_RIGHT( 1.0f, 0.0f, 0.0f );
// FUNCTION: STBC 0x0045e5e0 _$E467
// FUNCTION: STBC 0x0045e5f0 _$E464
// FUNCTION: STBC 0x0045e610 _$E466
// FUNCTION: STBC 0x0045e620 _$E465
// DATA: STBC 0x00980e70
const TGPoint3 MODEL_LEFT( -1.0f, 0.0f, 0.0f );

// FUNCTION: STBC 0x0045e630 _$E473
// FUNCTION: STBC 0x0045e640 _$E469
// FUNCTION: STBC 0x0045e660 _$E472
// FUNCTION: STBC 0x0045e670 _$E470
// DATA: STBC 0x00980f48
const TGPoint3 TGPoint3::ZERO( 0.0f, 0.0f, 0.0f );
// FUNCTION: STBC 0x0045e690 _$E478
// FUNCTION: STBC 0x0045e6a0 _$E475
// FUNCTION: STBC 0x0045e6c0 _$E477
// FUNCTION: STBC 0x0045e6d0 _$E476
// DATA: STBC 0x00980ed8
const TGPoint3 TGPoint3::UNIT_X( 1.0f, 0.0f, 0.0f );
// FUNCTION: STBC 0x0045e6f0 _$E483
// FUNCTION: STBC 0x0045e700 _$E480
// FUNCTION: STBC 0x0045e720 _$E482
// FUNCTION: STBC 0x0045e730 _$E481
// DATA: STBC 0x00980f68
const TGPoint3 TGPoint3::UNIT_Y( 0.0f, 1.0f, 0.0f );
// FUNCTION: STBC 0x0045e750 _$E488
// FUNCTION: STBC 0x0045e760 _$E485
// FUNCTION: STBC 0x0045e780 _$E487
// FUNCTION: STBC 0x0045e790 _$E486
// DATA: STBC 0x00980ea8
const TGPoint3 TGPoint3::UNIT_Z( 0.0f, 0.0f, 1.0f );

/*
================
TGPoint3::GetRandomUnitVector

A unit vector in a random direction: random points in the cube [-1,1]^3,
unitized, until one is not degenerate.
================
*/
// FUNCTION: STBC 0x0045e7b0
TGPoint3 TGPoint3::GetRandomUnitVector( void ) {
	TGPoint3 v;
	do {
		v.x = NiSymmetricRandom();
		v.y = NiSymmetricRandom();
		v.z = NiSymmetricRandom();
		v.Unitize();
	} while ( v.SqrLength() < 0.5f );
	return v;
}

/*
================
TGPoint3::MultMatrix

This point, as a row vector, times the matrix.
================
*/
// FUNCTION: STBC 0x0045e8d0
void TGPoint3::MultMatrix( TGMatrix3 *matrix ) {
	TGPoint3 pt;
	pt.x = x;
	pt.y = y;
	pt.z = z;
	pt = pt * *matrix;
	SetXYZ( pt.x, pt.y, pt.z );
}

/*
================
TGPoint3::MultMatrixLeft

The matrix times this point, as a column vector.
================
*/
// FUNCTION: STBC 0x0045e950
void TGPoint3::MultMatrixLeft( TGMatrix3 *matrix ) {
	*this = *matrix * *this;
}

/*
================
TGPoint3::GetAlignedComponent

The part of this vector along dir: its projection onto dir. Zero when dir
is the zero vector.
================
*/
// FUNCTION: STBC 0x0045e980
TGPoint3 TGPoint3::GetAlignedComponent( const TGPoint3 &dir ) const {
	float dot = Dot( dir );
	float sqrLength = dir.SqrLength();
	if ( sqrLength != 0.0f ) {
		return TGPoint3( dir * ( 1.0f / sqrLength ) * dot );
	}
	return ZERO;
}

/*
================
TGPoint3::GetPerpendicularComponent

The part of this vector perpendicular to dir.
================
*/
// FUNCTION: STBC 0x0045ea50
TGPoint3 TGPoint3::GetPerpendicularComponent( const TGPoint3 &dir ) const {
	return TGPoint3( *this - GetAlignedComponent( dir ) );
}

/*
================
TGPoint3_SaveInstance

A point's state is the tuple of its coordinates and the instance's
thisown flag. False when the instance holds no point.
================
*/
// FUNCTION: STBC 0x0045eaa0
bool TGPoint3_SaveInstance( PyObject *instance, PyObject **state ) {
	TGPoint3 *point = NULL;
	PyEmbed::GetTypedObjectPointer( instance, (void **)&point, "TGPoint3" );
	if ( point != NULL ) {
		PyObject *tuple = PyTuple_New( 4 );
		*state = tuple;
		PyTuple_SetItem( tuple, 0, PyFloat_FromDouble( point->x ) );
		PyTuple_SetItem( tuple, 1, PyFloat_FromDouble( point->y ) );
		PyTuple_SetItem( tuple, 2, PyFloat_FromDouble( point->z ) );
		PyTuple_SetItem( tuple, 3, PyObject_GetAttrString( instance, "thisown" ) );
		return true;
	}
	return false;
}

/*
================
TGPoint3_LoadInstance

A saved point's state is the tuple of its coordinates and its thisown
flag: the instance gets a new point of them, as its SWIG pointer, and the
flag back. False when the state is anything else.
================
*/
// FUNCTION: STBC 0x0045eb50
bool TGPoint3_LoadInstance( PyObject *instance, PyObject *state ) {
	if ( PyTuple_Check( state ) && PyTuple_Size( state ) == 4 && PyFloat_Check( PyTuple_GetItem( state, 0 ) )
		 && PyFloat_Check( PyTuple_GetItem( state, 1 ) ) && PyFloat_Check( PyTuple_GetItem( state, 2 ) )
		 && PyInt_Check( PyTuple_GetItem( state, 3 ) ) ) {
		TGPoint3 *point = new TGPoint3( (float)PyFloat_AsDouble( PyTuple_GetItem( state, 0 ) ),
										(float)PyFloat_AsDouble( PyTuple_GetItem( state, 1 ) ),
										(float)PyFloat_AsDouble( PyTuple_GetItem( state, 2 ) ) );
		PyObject_SetAttrString( instance, "this", PyEmbed::NewPointerString( (unsigned int)point, "TGPoint3" ) );
		PyObject_SetAttrString( instance, "thisown", PyTuple_GetItem( state, 3 ) );
		return true;
	}
	return false;
}

/*
================
TGPoint3::Set

Takes the other point's coordinates.
================
*/
// FUNCTION: STBC 0x005ee360 ?Set@TGPoint3@@QAEXV1@@Z
void TGPoint3::Set( TGPoint3 pt ) {
	x = pt.x;
	SetY( pt.y );
	SetZ( pt.z );
}
