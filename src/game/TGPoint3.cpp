/*
===============================================================================

	TGPoint3.cpp

	TGPoint3's out-of-line methods and its constant points.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdlib.h>
#include <math.h>

#include "PyEmbed.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0045ec70 _$E36
// FUNCTION: STBC 0x0045ec80 _$E33
// FUNCTION: STBC 0x0045ec90 _$E35
// FUNCTION: STBC 0x0045eca0 _$E34
// FUNCTION: STBC 0x0045ecb0 _$E42
// FUNCTION: STBC 0x0045ecc0 _$E39
// FUNCTION: STBC 0x0045ecd0 _$E41
// FUNCTION: STBC 0x0045ece0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0045ecf0 _$E87
// FUNCTION: STBC 0x0045ed00 _$E86
// FUNCTION: STBC 0x0045ed10 _$E91
// FUNCTION: STBC 0x0045ed20 _$E90
// FUNCTION: STBC 0x0045ed30 _$E111
// FUNCTION: STBC 0x0045ed40 _$E110
// FUNCTION: STBC 0x0045ed50 _$E115
// FUNCTION: STBC 0x0045ed60 _$E114
// FUNCTION: STBC 0x0045ed70 _$E119
// FUNCTION: STBC 0x0045ed80 _$E118
// FUNCTION: STBC 0x0045ed90 _$E123
// FUNCTION: STBC 0x0045eda0 _$E122
// FUNCTION: STBC 0x0045edb0 _$E129
// FUNCTION: STBC 0x0045edc0 _$E128
// FUNCTION: STBC 0x0045edd0 _$E140
// FUNCTION: STBC 0x0045ede0 _$E139
// FUNCTION: STBC 0x0045edf0 _$E154
// FUNCTION: STBC 0x0045ee00 _$E153
// FUNCTION: STBC 0x0045ee10 _$E159
// FUNCTION: STBC 0x0045ee20 _$E158
// FUNCTION: STBC 0x0045ee30 _$E168
// FUNCTION: STBC 0x0045ee40 _$E167
// FUNCTION: STBC 0x0045ee50 _$E172
// FUNCTION: STBC 0x0045ee60 _$E171
// FUNCTION: STBC 0x0045ee70 _$E179
// FUNCTION: STBC 0x0045ee80 _$E178
// FUNCTION: STBC 0x0045ee90 _$E186
// FUNCTION: STBC 0x0045eea0 _$E185
// FUNCTION: STBC 0x0045eeb0 _$E196
// FUNCTION: STBC 0x0045eec0 _$E195
// FUNCTION: STBC 0x0045eed0 _$E200
// FUNCTION: STBC 0x0045eee0 _$E199
// FUNCTION: STBC 0x0045eef0 _$E205
// FUNCTION: STBC 0x0045ef00 _$E204
// FUNCTION: STBC 0x0045ef10 _$E210
// FUNCTION: STBC 0x0045ef20 _$E209
// FUNCTION: STBC 0x0045ef30 _$E219
// FUNCTION: STBC 0x0045ef40 _$E218
// FUNCTION: STBC 0x0045ef50 _$E223
// FUNCTION: STBC 0x0045ef60 _$E222
// FUNCTION: STBC 0x0045ef70 _$E230
// FUNCTION: STBC 0x0045ef80 _$E229
// FUNCTION: STBC 0x0045ef90 _$E234
// FUNCTION: STBC 0x0045efa0 _$E233
// FUNCTION: STBC 0x0045efb0 _$E240
// FUNCTION: STBC 0x0045efc0 _$E239
// FUNCTION: STBC 0x0045efd0 _$E244
// FUNCTION: STBC 0x0045efe0 _$E243
// FUNCTION: STBC 0x0045eff0 _$E248
// FUNCTION: STBC 0x0045f000 _$E247
// FUNCTION: STBC 0x0045f010 _$E252
// FUNCTION: STBC 0x0045f020 _$E251
// FUNCTION: STBC 0x0045f030 _$E256
// FUNCTION: STBC 0x0045f040 _$E255
// FUNCTION: STBC 0x0045f050 _$E260
// FUNCTION: STBC 0x0045f060 _$E259
// FUNCTION: STBC 0x0045f070 _$E264
// FUNCTION: STBC 0x0045f080 _$E263
// FUNCTION: STBC 0x0045f0c0 _$E268
// FUNCTION: STBC 0x0045f0d0 _$E267
// FUNCTION: STBC 0x0045f0e0 _$E272
// FUNCTION: STBC 0x0045f0f0 _$E271
// FUNCTION: STBC 0x0045f100 _$E276
// FUNCTION: STBC 0x0045f110 _$E275
// FUNCTION: STBC 0x0045f120 _$E281
// FUNCTION: STBC 0x0045f130 _$E280
// FUNCTION: STBC 0x0045f140 _$E286
// FUNCTION: STBC 0x0045f150 _$E285
// FUNCTION: STBC 0x0045f160 _$E290
// FUNCTION: STBC 0x0045f170 _$E289
// FUNCTION: STBC 0x0045f180 _$E295
// FUNCTION: STBC 0x0045f190 _$E294
// FUNCTION: STBC 0x0045f1a0 _$E299
// FUNCTION: STBC 0x0045f1b0 _$E298
// FUNCTION: STBC 0x0045f1c0 _$E303
// FUNCTION: STBC 0x0045f1d0 _$E302
// FUNCTION: STBC 0x0045f1e0 _$E307
// FUNCTION: STBC 0x0045f1f0 _$E306
// FUNCTION: STBC 0x0045f200 _$E311
// FUNCTION: STBC 0x0045f210 _$E310
// FUNCTION: STBC 0x0045f220 _$E316
// FUNCTION: STBC 0x0045f230 _$E315
// FUNCTION: STBC 0x0045f240 _$E320
// FUNCTION: STBC 0x0045f250 _$E319
// FUNCTION: STBC 0x0045f260 _$E324
// FUNCTION: STBC 0x0045f270 _$E323
// FUNCTION: STBC 0x0045f280 _$E328
// FUNCTION: STBC 0x0045f290 _$E327
// FUNCTION: STBC 0x0045f2a0 _$E334
// FUNCTION: STBC 0x0045f2b0 _$E333
// FUNCTION: STBC 0x0045f2c0 _$E339
// FUNCTION: STBC 0x0045f2d0 _$E338
// FUNCTION: STBC 0x0045f2e0 _$E344
// FUNCTION: STBC 0x0045f2f0 _$E343
// FUNCTION: STBC 0x0045f300 _$E348
// FUNCTION: STBC 0x0045f310 _$E347
// FUNCTION: STBC 0x0045f320 _$E353
// FUNCTION: STBC 0x0045f330 _$E352
// FUNCTION: STBC 0x0045f340 _$E357
// FUNCTION: STBC 0x0045f350 _$E356
// FUNCTION: STBC 0x0045f360 _$E361
// FUNCTION: STBC 0x0045f370 _$E360
// FUNCTION: STBC 0x0045f380 _$E366
// FUNCTION: STBC 0x0045f390 _$E365
// FUNCTION: STBC 0x0045f3a0 _$E370
// FUNCTION: STBC 0x0045f3b0 _$E369
// FUNCTION: STBC 0x0045f3c0 _$E375
// FUNCTION: STBC 0x0045f3d0 _$E374
// FUNCTION: STBC 0x0045f3e0 _$E379
// FUNCTION: STBC 0x0045f3f0 _$E378
// FUNCTION: STBC 0x0045f400 _$E383
// FUNCTION: STBC 0x0045f410 _$E382
// FUNCTION: STBC 0x0045f420 _$E388
// FUNCTION: STBC 0x0045f430 _$E387
// FUNCTION: STBC 0x0045f440 _$E393
// FUNCTION: STBC 0x0045f450 _$E392
// FUNCTION: STBC 0x0045f460 _$E397
// FUNCTION: STBC 0x0045f470 _$E396
// FUNCTION: STBC 0x0045f480 _$E401
// FUNCTION: STBC 0x0045f490 _$E400
// FUNCTION: STBC 0x0045f4a0 _$E406
// FUNCTION: STBC 0x0045f4b0 _$E405
// FUNCTION: STBC 0x0045f4c0 _$E410
// FUNCTION: STBC 0x0045f4d0 _$E409
// FUNCTION: STBC 0x0045f4e0 _$E414
// FUNCTION: STBC 0x0045f4f0 _$E413
// FUNCTION: STBC 0x0045f500 _$E418
// FUNCTION: STBC 0x0045f510 _$E417
// FUNCTION: STBC 0x0045f520 _$E422
// FUNCTION: STBC 0x0045f530 _$E421
// FUNCTION: STBC 0x0045f540 _$E431
// FUNCTION: STBC 0x0045f550 _$E430
// FUNCTION: STBC 0x0045f560 _$E436
// FUNCTION: STBC 0x0045f570 _$E435
// FUNCTION: STBC 0x0045f580 _$E440
// FUNCTION: STBC 0x0045f590 _$E439
// FUNCTION: STBC 0x0045f5a0 _$E445
// FUNCTION: STBC 0x0045f5b0 _$E444
// FUNCTION: STBC 0x0045f5c0 _$E450
// FUNCTION: STBC 0x0045f5d0 _$E449
// FUNCTION: STBC 0x0045f5e0 _$E520
// FUNCTION: STBC 0x0045f5f0 _$E519
// FUNCTION: STBC 0x0045f600 _$E525
// FUNCTION: STBC 0x0045f610 _$E524
// FUNCTION: STBC 0x0045f620 _$E529
// FUNCTION: STBC 0x0045f630 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0045f090 _$E623
// FUNCTION: STBC 0x0045f0b0 _$E622

// FUNCTION: STBC 0x0045e450 _$E566
// FUNCTION: STBC 0x0045e460 _$E563
// FUNCTION: STBC 0x0045e480 _$E565
// FUNCTION: STBC 0x0045e490 _$E564
// DATA: STBC 0x00980df0
const TGPoint3 g_kModelForward( 0.0f, 1.0f, 0.0f );
// FUNCTION: STBC 0x0045e4a0 _$E571
// FUNCTION: STBC 0x0045e4b0 _$E568
// FUNCTION: STBC 0x0045e4d0 _$E570
// FUNCTION: STBC 0x0045e4e0 _$E569
// DATA: STBC 0x00980f20
const TGPoint3 g_kModelBackward( 0.0f, -1.0f, 0.0f );
// FUNCTION: STBC 0x0045e4f0 _$E576
// FUNCTION: STBC 0x0045e500 _$E573
// FUNCTION: STBC 0x0045e520 _$E575
// FUNCTION: STBC 0x0045e530 _$E574
// DATA: STBC 0x00980e30
const TGPoint3 g_kModelUp( 0.0f, 0.0f, 1.0f );
// FUNCTION: STBC 0x0045e540 _$E581
// FUNCTION: STBC 0x0045e550 _$E578
// FUNCTION: STBC 0x0045e570 _$E580
// FUNCTION: STBC 0x0045e580 _$E579
// DATA: STBC 0x00980ee8
const TGPoint3 g_kModelDown( 0.0f, 0.0f, -1.0f );
// FUNCTION: STBC 0x0045e590 _$E586
// FUNCTION: STBC 0x0045e5a0 _$E583
// FUNCTION: STBC 0x0045e5c0 _$E585
// FUNCTION: STBC 0x0045e5d0 _$E584
// DATA: STBC 0x00980e50
const TGPoint3 g_kModelRight( 1.0f, 0.0f, 0.0f );
// FUNCTION: STBC 0x0045e5e0 _$E591
// FUNCTION: STBC 0x0045e5f0 _$E588
// FUNCTION: STBC 0x0045e610 _$E590
// FUNCTION: STBC 0x0045e620 _$E589
// DATA: STBC 0x00980e70
const TGPoint3 g_kModelLeft( -1.0f, 0.0f, 0.0f );

// FUNCTION: STBC 0x0045e630 _$E597
// FUNCTION: STBC 0x0045e640 _$E593
// FUNCTION: STBC 0x0045e660 _$E596
// FUNCTION: STBC 0x0045e670 _$E594
// DATA: STBC 0x00980f48
const TGPoint3 TGPoint3::ZERO( 0.0f, 0.0f, 0.0f );
// FUNCTION: STBC 0x0045e690 _$E602
// FUNCTION: STBC 0x0045e6a0 _$E599
// FUNCTION: STBC 0x0045e6c0 _$E601
// FUNCTION: STBC 0x0045e6d0 _$E600
// DATA: STBC 0x00980ed8
const TGPoint3 TGPoint3::UNIT_X( 1.0f, 0.0f, 0.0f );
// FUNCTION: STBC 0x0045e6f0 _$E607
// FUNCTION: STBC 0x0045e700 _$E604
// FUNCTION: STBC 0x0045e720 _$E606
// FUNCTION: STBC 0x0045e730 _$E605
// DATA: STBC 0x00980f68
const TGPoint3 TGPoint3::UNIT_Y( 0.0f, 1.0f, 0.0f );
// FUNCTION: STBC 0x0045e750 _$E612
// FUNCTION: STBC 0x0045e760 _$E609
// FUNCTION: STBC 0x0045e780 _$E611
// FUNCTION: STBC 0x0045e790 _$E610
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

Takes the other point's coordinates. Retail copies y and z through the FPU,
as an inline setter's argument is, and x with an integer move.
================
*/
// FUNCTION: STBC 0x005ee360 ?Set@TGPoint3@@QAEXV1@@Z
void TGPoint3::Set( TGPoint3 pt ) {
	x = pt.x;
	SetY( pt.y );
	SetZ( pt.z );
}
