/*
===============================================================================

	TGTemplatedAttrObject.cpp

===============================================================================
*/

#include <iostream>
#include "TGTemplatedAttrObject.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006f1c50 _$E32
// FUNCTION: STBC 0x006f1c60 _$E29
// FUNCTION: STBC 0x006f1c70 _$E31
// FUNCTION: STBC 0x006f1c80 _$E30
// FUNCTION: STBC 0x006f1c90 _$E38
// FUNCTION: STBC 0x006f1ca0 _$E35
// FUNCTION: STBC 0x006f1cb0 _$E37
// FUNCTION: STBC 0x006f1cc0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006f1cd0 _$E75
// FUNCTION: STBC 0x006f1ce0 _$E74
// FUNCTION: STBC 0x006f1cf0 _$E79
// FUNCTION: STBC 0x006f1d00 _$E78
// FUNCTION: STBC 0x006f1d10 _$E83
// FUNCTION: STBC 0x006f1d20 _$E82
// FUNCTION: STBC 0x006f1d30 _$E87
// FUNCTION: STBC 0x006f1d40 _$E86
// FUNCTION: STBC 0x006f1d50 _$E91
// FUNCTION: STBC 0x006f1d60 _$E90
// FUNCTION: STBC 0x006f1d70 _$E95
// FUNCTION: STBC 0x006f1d80 _$E94
// FUNCTION: STBC 0x006f1d90 _$E117
// FUNCTION: STBC 0x006f1da0 _$E116
// FUNCTION: STBC 0x006f1db0 _$E124
// FUNCTION: STBC 0x006f1dc0 _$E123
// FUNCTION: STBC 0x006f1dd0 _$E137
// FUNCTION: STBC 0x006f1de0 _$E136
// FUNCTION: STBC 0x006f1df0 _$E142
// FUNCTION: STBC 0x006f1e00 _$E141
// FUNCTION: STBC 0x006f1e10 _$E149
// FUNCTION: STBC 0x006f1e20 _$E148
// FUNCTION: STBC 0x006f1e30 _$E153
// FUNCTION: STBC 0x006f1e40 _$E152
// FUNCTION: STBC 0x006f1e50 _$E157
// FUNCTION: STBC 0x006f1e60 _$E156
// FUNCTION: STBC 0x006f1e70 _$E164
// FUNCTION: STBC 0x006f1e80 _$E163
// FUNCTION: STBC 0x006f1e90 _$E174
// FUNCTION: STBC 0x006f1ea0 _$E173
// FUNCTION: STBC 0x006f1eb0 _$E178
// FUNCTION: STBC 0x006f1ec0 _$E177
// FUNCTION: STBC 0x006f1ed0 _$E183
// FUNCTION: STBC 0x006f1ee0 _$E182
// FUNCTION: STBC 0x006f1ef0 _$E195
// FUNCTION: STBC 0x006f1f00 _$E194
// FUNCTION: STBC 0x006f1f10 _$E199
// FUNCTION: STBC 0x006f1f20 _$E198
// FUNCTION: STBC 0x006f1f30 _$E203
// FUNCTION: STBC 0x006f1f40 _$E202
// FUNCTION: STBC 0x006f1f50 _$E210
// FUNCTION: STBC 0x006f1f60 _$E209
// FUNCTION: STBC 0x006f1f70 _$E214
// FUNCTION: STBC 0x006f1f80 _$E213
// FUNCTION: STBC 0x006f1f90 _$E220
// FUNCTION: STBC 0x006f1fa0 _$E219
// FUNCTION: STBC 0x006f1fb0 _$E224
// FUNCTION: STBC 0x006f1fc0 _$E223
// FUNCTION: STBC 0x006f1fd0 _$E228
// FUNCTION: STBC 0x006f1fe0 _$E227
// FUNCTION: STBC 0x006f1ff0 _$E232
// FUNCTION: STBC 0x006f2000 _$E231
// FUNCTION: STBC 0x006f2010 _$E236
// FUNCTION: STBC 0x006f2020 _$E235
// FUNCTION: STBC 0x006f2030 _$E240
// FUNCTION: STBC 0x006f2040 _$E239
// FUNCTION: STBC 0x006f2050 _$E244
// FUNCTION: STBC 0x006f2060 _$E243
// FUNCTION: STBC 0x006f2070 _$E248
// FUNCTION: STBC 0x006f2080 _$E247
// FUNCTION: STBC 0x006f2090 _$E252
// FUNCTION: STBC 0x006f20a0 _$E251
// FUNCTION: STBC 0x006f20b0 _$E256
// FUNCTION: STBC 0x006f20c0 _$E255
// FUNCTION: STBC 0x006f20d0 _$E260
// FUNCTION: STBC 0x006f20e0 _$E259
// FUNCTION: STBC 0x006f20f0 _$E265
// FUNCTION: STBC 0x006f2100 _$E264
// FUNCTION: STBC 0x006f2110 _$E269
// FUNCTION: STBC 0x006f2120 _$E268
// FUNCTION: STBC 0x006f2130 _$E274
// FUNCTION: STBC 0x006f2140 _$E273
// FUNCTION: STBC 0x006f2150 _$E278
// FUNCTION: STBC 0x006f2160 _$E277
// FUNCTION: STBC 0x006f2170 _$E282
// FUNCTION: STBC 0x006f2180 _$E281
// FUNCTION: STBC 0x006f2190 _$E286
// FUNCTION: STBC 0x006f21a0 _$E285
// FUNCTION: STBC 0x006f21b0 _$E290
// FUNCTION: STBC 0x006f21c0 _$E289
// FUNCTION: STBC 0x006f21d0 _$E295
// FUNCTION: STBC 0x006f21e0 _$E294
// FUNCTION: STBC 0x006f21f0 _$E299
// FUNCTION: STBC 0x006f2200 _$E298
// FUNCTION: STBC 0x006f2210 _$E303
// FUNCTION: STBC 0x006f2220 _$E302
// FUNCTION: STBC 0x006f2230 _$E307
// FUNCTION: STBC 0x006f2240 _$E306
// FUNCTION: STBC 0x006f2250 _$E313
// FUNCTION: STBC 0x006f2260 _$E312
// FUNCTION: STBC 0x006f2270 _$E318
// FUNCTION: STBC 0x006f2280 _$E317
// FUNCTION: STBC 0x006f2290 _$E323
// FUNCTION: STBC 0x006f22a0 _$E322
// FUNCTION: STBC 0x006f22b0 _$E327
// FUNCTION: STBC 0x006f22c0 _$E326
// FUNCTION: STBC 0x006f22d0 _$E332
// FUNCTION: STBC 0x006f22e0 _$E331
// FUNCTION: STBC 0x006f22f0 _$E336
// FUNCTION: STBC 0x006f2300 _$E335
// FUNCTION: STBC 0x006f2310 _$E340
// FUNCTION: STBC 0x006f2320 _$E339
// FUNCTION: STBC 0x006f2330 _$E345
// FUNCTION: STBC 0x006f2340 _$E344
// FUNCTION: STBC 0x006f2350 _$E349
// FUNCTION: STBC 0x006f2360 _$E348
// FUNCTION: STBC 0x006f2370 _$E354
// FUNCTION: STBC 0x006f2380 _$E353
// FUNCTION: STBC 0x006f2390 _$E358
// FUNCTION: STBC 0x006f23a0 _$E357
// FUNCTION: STBC 0x006f23b0 _$E362
// FUNCTION: STBC 0x006f23c0 _$E361
// FUNCTION: STBC 0x006f23d0 _$E367
// FUNCTION: STBC 0x006f23e0 _$E366
// FUNCTION: STBC 0x006f23f0 _$E372
// FUNCTION: STBC 0x006f2400 _$E371
// FUNCTION: STBC 0x006f2410 _$E376
// FUNCTION: STBC 0x006f2420 _$E375
// FUNCTION: STBC 0x006f2430 _$E380
// FUNCTION: STBC 0x006f2440 _$E379
// FUNCTION: STBC 0x006f2450 _$E384
// FUNCTION: STBC 0x006f2460 _$E383
// FUNCTION: STBC 0x006f2470 _$E388
// FUNCTION: STBC 0x006f2480 _$E387
// FUNCTION: STBC 0x006f2490 _$E392
// FUNCTION: STBC 0x006f24a0 _$E391
// FUNCTION: STBC 0x006f24b0 _$E396
// FUNCTION: STBC 0x006f24c0 _$E395
// FUNCTION: STBC 0x006f24d0 _$E400
// FUNCTION: STBC 0x006f24e0 _$E399
// FUNCTION: STBC 0x006f24f0 _$E404
// FUNCTION: STBC 0x006f2500 _$E403
// FUNCTION: STBC 0x006f2510 _$E409
// FUNCTION: STBC 0x006f2520 _$E408
// FUNCTION: STBC 0x006f2530 _$E413
// FUNCTION: STBC 0x006f2540 _$E412
// FUNCTION: STBC 0x006f2550 _$E418
// FUNCTION: STBC 0x006f2560 _$E417
// FUNCTION: STBC 0x006f2570 _$E423
// FUNCTION: STBC 0x006f2580 _$E422

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006f2830 _$E431
// FUNCTION: STBC 0x006f2850 _$E430

/*
================
TGTemplatedAttrObject::TGTemplatedAttrObject
================
*/
// FUNCTION: STBC 0x006f2590
TGTemplatedAttrObject::TGTemplatedAttrObject( long id ) : TGAttrObject( id ) {
	templateObject = NULL;
}

/*
================
TGTemplatedAttrObject::GetObjType
================
*/
// FUNCTION: STBC 0x006f25b0
int TGTemplatedAttrObject::GetObjType( void ) {
	return TGTEMPLATEDATTROBJECT_TYPE;
}

/*
================
TGTemplatedAttrObject::GetClassName
================
*/
// FUNCTION: STBC 0x006f25f0
char *TGTemplatedAttrObject::GetClassName( void ) {
	return "TGTemplatedAttrObject";
}

/*
================
TGTemplatedAttrObject::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x006f2600
char *TGTemplatedAttrObject::GetSwigTypeName( void ) {
	return "_p_TGTemplatedAttrObject";
}

/*
================
TGTemplatedAttrObject::GetPythonClassName
================
*/
// FUNCTION: STBC 0x006f2610
char *TGTemplatedAttrObject::GetPythonClassName( void ) {
	return "TGTemplatedAttrObjectPtr";
}

/*
================
TGTemplatedAttrObject::~TGTemplatedAttrObject
================
*/
// FUNCTION: STBC 0x006f2650
TGTemplatedAttrObject::~TGTemplatedAttrObject( void ) {
	templateObject = NULL;
}

/*
================
TGTemplatedAttrObject::Serialize

The attribute object, then the template's ID (0 for none).
================
*/
// FUNCTION: STBC 0x006f2670
bool TGTemplatedAttrObject::Serialize( TGStream *stream ) {
	if ( !TGAttrObject::Serialize( stream ) ) {
		return false;
	}

	long templateID = 0;
	if ( templateObject != NULL ) {
		templateID = templateObject->GetObjID();
	}
	stream->WriteID( templateID );
	return true;
}

/*
================
TGTemplatedAttrObject::UnSerialize

Keeps the template's ID in the pointer until PostFixUp.
================
*/
// FUNCTION: STBC 0x006f26b0
bool TGTemplatedAttrObject::UnSerialize( TGStream *stream ) {
	if ( !TGAttrObject::UnSerialize( stream ) ) {
		return false;
	}

	templateObject = (TGAttrObject *)stream->ReadID();
	return true;
}

/*
================
TGTemplatedAttrObject::LookupAttrInt

The same bodies as TGAttrObject's, over the overridden float accessors.
================
*/
// FUNCTION: STBC 0x006f26e0
bool TGTemplatedAttrObject::LookupAttrInt( AttrType type, int *value ) {
	attrValue_t bits;
	if ( !LookupAttrValue( type, &bits.f ) ) {
		return false;
	}
	*value = bits.i;
	return true;
}

/*
================
TGTemplatedAttrObject::GetAttrInt
================
*/
// FUNCTION: STBC 0x006f2710
int TGTemplatedAttrObject::GetAttrInt( AttrType type ) {
	attrValue_t bits;
	bits.f = GetAttrValue( type );
	return bits.i;
}

/*
================
TGTemplatedAttrObject::SetAttrInt
================
*/
// FUNCTION: STBC 0x006f2730
bool TGTemplatedAttrObject::SetAttrInt( AttrType type, int value ) {
	attrValue_t bits;
	bits.i = value;
	return SetAttrValue( type, bits.f );
}

/*
================
TGTemplatedAttrObject::LookupAttrValue

This object's own value, else the template's.
================
*/
// FUNCTION: STBC 0x006f2750
bool TGTemplatedAttrObject::LookupAttrValue( AttrType type, float *value ) {
	if ( TGAttrObject::LookupAttrValue( type, value ) ) {
		return true;
	}
	if ( templateObject != NULL ) {
		return templateObject->LookupAttrValue( type, value );
	}
	return false;
}

/*
================
TGTemplatedAttrObject::GetAttrValue

0 when neither this object nor the template sets the attribute.
================
*/
// FUNCTION: STBC 0x006f2790
float TGTemplatedAttrObject::GetAttrValue( AttrType type ) {
	float value = 0.0f;
	if ( !TGAttrObject::LookupAttrValue( type, &value ) && templateObject != NULL ) {
		templateObject->LookupAttrValue( type, &value );
	}
	return value;
}

/*
================
TGTemplatedAttrObject::LookupLocalAttrValue

This object's own value, ignoring the template.
================
*/
// FUNCTION: STBC 0x006f27d0
bool TGTemplatedAttrObject::LookupLocalAttrValue( AttrType type, float *value ) {
	return TGAttrObject::LookupAttrValue( type, value );
}

/*
================
TGTemplatedAttrObject::FixUpPointers

False while the template's ID names no object yet.
================
*/
// FUNCTION: STBC 0x006f27f0
bool TGTemplatedAttrObject::FixUpPointers( void ) {
	if ( templateObject != NULL && GetTGObjectPtr( (long)templateObject ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TGTemplatedAttrObject::PostFixUp

Turns the template's ID back into the object.
================
*/
// FUNCTION: STBC 0x006f2810
void TGTemplatedAttrObject::PostFixUp( void ) {
	if ( templateObject != NULL ) {
		templateObject = (TGAttrObject *)GetTGObjectPtr( (long)templateObject );
	}
}
