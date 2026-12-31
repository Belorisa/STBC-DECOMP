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
// FUNCTION: STBC 0x006f1c50 _$E36
// FUNCTION: STBC 0x006f1c60 _$E33
// FUNCTION: STBC 0x006f1c70 _$E35
// FUNCTION: STBC 0x006f1c80 _$E34
// FUNCTION: STBC 0x006f1c90 _$E42
// FUNCTION: STBC 0x006f1ca0 _$E39
// FUNCTION: STBC 0x006f1cb0 _$E41
// FUNCTION: STBC 0x006f1cc0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006f1cd0 _$E82
// FUNCTION: STBC 0x006f1ce0 _$E81
// FUNCTION: STBC 0x006f1cf0 _$E86
// FUNCTION: STBC 0x006f1d00 _$E85
// FUNCTION: STBC 0x006f1d10 _$E106
// FUNCTION: STBC 0x006f1d20 _$E105
// FUNCTION: STBC 0x006f1d30 _$E110
// FUNCTION: STBC 0x006f1d40 _$E109
// FUNCTION: STBC 0x006f1d50 _$E114
// FUNCTION: STBC 0x006f1d60 _$E113
// FUNCTION: STBC 0x006f1d70 _$E118
// FUNCTION: STBC 0x006f1d80 _$E117
// FUNCTION: STBC 0x006f1d90 _$E124
// FUNCTION: STBC 0x006f1da0 _$E123
// FUNCTION: STBC 0x006f1db0 _$E135
// FUNCTION: STBC 0x006f1dc0 _$E134
// FUNCTION: STBC 0x006f1dd0 _$E149
// FUNCTION: STBC 0x006f1de0 _$E148
// FUNCTION: STBC 0x006f1df0 _$E154
// FUNCTION: STBC 0x006f1e00 _$E153
// FUNCTION: STBC 0x006f1e10 _$E163
// FUNCTION: STBC 0x006f1e20 _$E162
// FUNCTION: STBC 0x006f1e30 _$E167
// FUNCTION: STBC 0x006f1e40 _$E166
// FUNCTION: STBC 0x006f1e50 _$E174
// FUNCTION: STBC 0x006f1e60 _$E173
// FUNCTION: STBC 0x006f1e70 _$E181
// FUNCTION: STBC 0x006f1e80 _$E180
// FUNCTION: STBC 0x006f1e90 _$E191
// FUNCTION: STBC 0x006f1ea0 _$E190
// FUNCTION: STBC 0x006f1eb0 _$E195
// FUNCTION: STBC 0x006f1ec0 _$E194
// FUNCTION: STBC 0x006f1ed0 _$E200
// FUNCTION: STBC 0x006f1ee0 _$E199
// FUNCTION: STBC 0x006f1ef0 _$E205
// FUNCTION: STBC 0x006f1f00 _$E204
// FUNCTION: STBC 0x006f1f10 _$E214
// FUNCTION: STBC 0x006f1f20 _$E213
// FUNCTION: STBC 0x006f1f30 _$E218
// FUNCTION: STBC 0x006f1f40 _$E217
// FUNCTION: STBC 0x006f1f50 _$E225
// FUNCTION: STBC 0x006f1f60 _$E224
// FUNCTION: STBC 0x006f1f70 _$E229
// FUNCTION: STBC 0x006f1f80 _$E228
// FUNCTION: STBC 0x006f1f90 _$E235
// FUNCTION: STBC 0x006f1fa0 _$E234
// FUNCTION: STBC 0x006f1fb0 _$E239
// FUNCTION: STBC 0x006f1fc0 _$E238
// FUNCTION: STBC 0x006f1fd0 _$E243
// FUNCTION: STBC 0x006f1fe0 _$E242
// FUNCTION: STBC 0x006f1ff0 _$E247
// FUNCTION: STBC 0x006f2000 _$E246
// FUNCTION: STBC 0x006f2010 _$E251
// FUNCTION: STBC 0x006f2020 _$E250
// FUNCTION: STBC 0x006f2030 _$E255
// FUNCTION: STBC 0x006f2040 _$E254
// FUNCTION: STBC 0x006f2050 _$E259
// FUNCTION: STBC 0x006f2060 _$E258
// FUNCTION: STBC 0x006f2070 _$E263
// FUNCTION: STBC 0x006f2080 _$E262
// FUNCTION: STBC 0x006f2090 _$E267
// FUNCTION: STBC 0x006f20a0 _$E266
// FUNCTION: STBC 0x006f20b0 _$E271
// FUNCTION: STBC 0x006f20c0 _$E270
// FUNCTION: STBC 0x006f20d0 _$E276
// FUNCTION: STBC 0x006f20e0 _$E275
// FUNCTION: STBC 0x006f20f0 _$E281
// FUNCTION: STBC 0x006f2100 _$E280
// FUNCTION: STBC 0x006f2110 _$E285
// FUNCTION: STBC 0x006f2120 _$E284
// FUNCTION: STBC 0x006f2130 _$E290
// FUNCTION: STBC 0x006f2140 _$E289
// FUNCTION: STBC 0x006f2150 _$E294
// FUNCTION: STBC 0x006f2160 _$E293
// FUNCTION: STBC 0x006f2170 _$E298
// FUNCTION: STBC 0x006f2180 _$E297
// FUNCTION: STBC 0x006f2190 _$E302
// FUNCTION: STBC 0x006f21a0 _$E301
// FUNCTION: STBC 0x006f21b0 _$E306
// FUNCTION: STBC 0x006f21c0 _$E305
// FUNCTION: STBC 0x006f21d0 _$E311
// FUNCTION: STBC 0x006f21e0 _$E310
// FUNCTION: STBC 0x006f21f0 _$E315
// FUNCTION: STBC 0x006f2200 _$E314
// FUNCTION: STBC 0x006f2210 _$E319
// FUNCTION: STBC 0x006f2220 _$E318
// FUNCTION: STBC 0x006f2230 _$E323
// FUNCTION: STBC 0x006f2240 _$E322
// FUNCTION: STBC 0x006f2250 _$E329
// FUNCTION: STBC 0x006f2260 _$E328
// FUNCTION: STBC 0x006f2270 _$E334
// FUNCTION: STBC 0x006f2280 _$E333
// FUNCTION: STBC 0x006f2290 _$E339
// FUNCTION: STBC 0x006f22a0 _$E338
// FUNCTION: STBC 0x006f22b0 _$E343
// FUNCTION: STBC 0x006f22c0 _$E342
// FUNCTION: STBC 0x006f22d0 _$E348
// FUNCTION: STBC 0x006f22e0 _$E347
// FUNCTION: STBC 0x006f22f0 _$E352
// FUNCTION: STBC 0x006f2300 _$E351
// FUNCTION: STBC 0x006f2310 _$E356
// FUNCTION: STBC 0x006f2320 _$E355
// FUNCTION: STBC 0x006f2330 _$E361
// FUNCTION: STBC 0x006f2340 _$E360
// FUNCTION: STBC 0x006f2350 _$E365
// FUNCTION: STBC 0x006f2360 _$E364
// FUNCTION: STBC 0x006f2370 _$E370
// FUNCTION: STBC 0x006f2380 _$E369
// FUNCTION: STBC 0x006f2390 _$E374
// FUNCTION: STBC 0x006f23a0 _$E373
// FUNCTION: STBC 0x006f23b0 _$E378
// FUNCTION: STBC 0x006f23c0 _$E377
// FUNCTION: STBC 0x006f23d0 _$E383
// FUNCTION: STBC 0x006f23e0 _$E382
// FUNCTION: STBC 0x006f23f0 _$E388
// FUNCTION: STBC 0x006f2400 _$E387
// FUNCTION: STBC 0x006f2410 _$E392
// FUNCTION: STBC 0x006f2420 _$E391
// FUNCTION: STBC 0x006f2430 _$E396
// FUNCTION: STBC 0x006f2440 _$E395
// FUNCTION: STBC 0x006f2450 _$E401
// FUNCTION: STBC 0x006f2460 _$E400
// FUNCTION: STBC 0x006f2470 _$E405
// FUNCTION: STBC 0x006f2480 _$E404
// FUNCTION: STBC 0x006f2490 _$E409
// FUNCTION: STBC 0x006f24a0 _$E408
// FUNCTION: STBC 0x006f24b0 _$E413
// FUNCTION: STBC 0x006f24c0 _$E412
// FUNCTION: STBC 0x006f24d0 _$E417
// FUNCTION: STBC 0x006f24e0 _$E416
// FUNCTION: STBC 0x006f24f0 _$E426
// FUNCTION: STBC 0x006f2500 _$E425
// FUNCTION: STBC 0x006f2510 _$E431
// FUNCTION: STBC 0x006f2520 _$E430
// FUNCTION: STBC 0x006f2530 _$E435
// FUNCTION: STBC 0x006f2540 _$E434
// FUNCTION: STBC 0x006f2550 _$E440
// FUNCTION: STBC 0x006f2560 _$E439
// FUNCTION: STBC 0x006f2570 _$E445
// FUNCTION: STBC 0x006f2580 _$E444

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006f2830 _$E455
// FUNCTION: STBC 0x006f2850 _$E454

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
