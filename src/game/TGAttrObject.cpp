/*
===============================================================================

	TGAttrObject.cpp

===============================================================================
*/

#include <iostream>
#include "TGAttrObject.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006f2860 _$E36
// FUNCTION: STBC 0x006f2870 _$E33
// FUNCTION: STBC 0x006f2880 _$E35
// FUNCTION: STBC 0x006f2890 _$E34
// FUNCTION: STBC 0x006f28a0 _$E42
// FUNCTION: STBC 0x006f28b0 _$E39
// FUNCTION: STBC 0x006f28c0 _$E41
// FUNCTION: STBC 0x006f28d0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006f28e0 _$E82
// FUNCTION: STBC 0x006f28f0 _$E81
// FUNCTION: STBC 0x006f2900 _$E86
// FUNCTION: STBC 0x006f2910 _$E85
// FUNCTION: STBC 0x006f2920 _$E106
// FUNCTION: STBC 0x006f2930 _$E105
// FUNCTION: STBC 0x006f2940 _$E110
// FUNCTION: STBC 0x006f2950 _$E109
// FUNCTION: STBC 0x006f2960 _$E114
// FUNCTION: STBC 0x006f2970 _$E113
// FUNCTION: STBC 0x006f2980 _$E118
// FUNCTION: STBC 0x006f2990 _$E117
// FUNCTION: STBC 0x006f29a0 _$E124
// FUNCTION: STBC 0x006f29b0 _$E123
// FUNCTION: STBC 0x006f29c0 _$E135
// FUNCTION: STBC 0x006f29d0 _$E134
// FUNCTION: STBC 0x006f29e0 _$E149
// FUNCTION: STBC 0x006f29f0 _$E148
// FUNCTION: STBC 0x006f2a00 _$E154
// FUNCTION: STBC 0x006f2a10 _$E153
// FUNCTION: STBC 0x006f2a20 _$E163
// FUNCTION: STBC 0x006f2a30 _$E162
// FUNCTION: STBC 0x006f2a40 _$E167
// FUNCTION: STBC 0x006f2a50 _$E166
// FUNCTION: STBC 0x006f2a60 _$E174
// FUNCTION: STBC 0x006f2a70 _$E173
// FUNCTION: STBC 0x006f2a80 _$E181
// FUNCTION: STBC 0x006f2a90 _$E180
// FUNCTION: STBC 0x006f2aa0 _$E191
// FUNCTION: STBC 0x006f2ab0 _$E190
// FUNCTION: STBC 0x006f2ac0 _$E195
// FUNCTION: STBC 0x006f2ad0 _$E194
// FUNCTION: STBC 0x006f2ae0 _$E200
// FUNCTION: STBC 0x006f2af0 _$E199
// FUNCTION: STBC 0x006f2b00 _$E205
// FUNCTION: STBC 0x006f2b10 _$E204
// FUNCTION: STBC 0x006f2b20 _$E214
// FUNCTION: STBC 0x006f2b30 _$E213
// FUNCTION: STBC 0x006f2b40 _$E218
// FUNCTION: STBC 0x006f2b50 _$E217
// FUNCTION: STBC 0x006f2b60 _$E225
// FUNCTION: STBC 0x006f2b70 _$E224
// FUNCTION: STBC 0x006f2b80 _$E229
// FUNCTION: STBC 0x006f2b90 _$E228
// FUNCTION: STBC 0x006f2ba0 _$E235
// FUNCTION: STBC 0x006f2bb0 _$E234
// FUNCTION: STBC 0x006f2bc0 _$E239
// FUNCTION: STBC 0x006f2bd0 _$E238
// FUNCTION: STBC 0x006f2be0 _$E243
// FUNCTION: STBC 0x006f2bf0 _$E242
// FUNCTION: STBC 0x006f2c00 _$E247
// FUNCTION: STBC 0x006f2c10 _$E246
// FUNCTION: STBC 0x006f2c20 _$E251
// FUNCTION: STBC 0x006f2c30 _$E250
// FUNCTION: STBC 0x006f2c40 _$E255
// FUNCTION: STBC 0x006f2c50 _$E254
// FUNCTION: STBC 0x006f2c60 _$E259
// FUNCTION: STBC 0x006f2c70 _$E258
// FUNCTION: STBC 0x006f2c80 _$E263
// FUNCTION: STBC 0x006f2c90 _$E262
// FUNCTION: STBC 0x006f2ca0 _$E267
// FUNCTION: STBC 0x006f2cb0 _$E266
// FUNCTION: STBC 0x006f2cc0 _$E271
// FUNCTION: STBC 0x006f2cd0 _$E270
// FUNCTION: STBC 0x006f2ce0 _$E276
// FUNCTION: STBC 0x006f2cf0 _$E275
// FUNCTION: STBC 0x006f2d00 _$E281
// FUNCTION: STBC 0x006f2d10 _$E280
// FUNCTION: STBC 0x006f2d20 _$E285
// FUNCTION: STBC 0x006f2d30 _$E284
// FUNCTION: STBC 0x006f2d40 _$E290
// FUNCTION: STBC 0x006f2d50 _$E289
// FUNCTION: STBC 0x006f2d60 _$E294
// FUNCTION: STBC 0x006f2d70 _$E293
// FUNCTION: STBC 0x006f2d80 _$E298
// FUNCTION: STBC 0x006f2d90 _$E297
// FUNCTION: STBC 0x006f2da0 _$E302
// FUNCTION: STBC 0x006f2db0 _$E301
// FUNCTION: STBC 0x006f2dc0 _$E306
// FUNCTION: STBC 0x006f2dd0 _$E305
// FUNCTION: STBC 0x006f2de0 _$E311
// FUNCTION: STBC 0x006f2df0 _$E310
// FUNCTION: STBC 0x006f2e00 _$E315
// FUNCTION: STBC 0x006f2e10 _$E314
// FUNCTION: STBC 0x006f2e20 _$E319
// FUNCTION: STBC 0x006f2e30 _$E318
// FUNCTION: STBC 0x006f2e40 _$E323
// FUNCTION: STBC 0x006f2e50 _$E322
// FUNCTION: STBC 0x006f2e60 _$E329
// FUNCTION: STBC 0x006f2e70 _$E328
// FUNCTION: STBC 0x006f2e80 _$E334
// FUNCTION: STBC 0x006f2e90 _$E333
// FUNCTION: STBC 0x006f2ea0 _$E339
// FUNCTION: STBC 0x006f2eb0 _$E338
// FUNCTION: STBC 0x006f2ec0 _$E343
// FUNCTION: STBC 0x006f2ed0 _$E342
// FUNCTION: STBC 0x006f2ee0 _$E348
// FUNCTION: STBC 0x006f2ef0 _$E347
// FUNCTION: STBC 0x006f2f00 _$E352
// FUNCTION: STBC 0x006f2f10 _$E351
// FUNCTION: STBC 0x006f2f20 _$E356
// FUNCTION: STBC 0x006f2f30 _$E355
// FUNCTION: STBC 0x006f2f40 _$E361
// FUNCTION: STBC 0x006f2f50 _$E360
// FUNCTION: STBC 0x006f2f60 _$E365
// FUNCTION: STBC 0x006f2f70 _$E364
// FUNCTION: STBC 0x006f2f80 _$E370
// FUNCTION: STBC 0x006f2f90 _$E369
// FUNCTION: STBC 0x006f2fa0 _$E374
// FUNCTION: STBC 0x006f2fb0 _$E373
// FUNCTION: STBC 0x006f2fc0 _$E378
// FUNCTION: STBC 0x006f2fd0 _$E377
// FUNCTION: STBC 0x006f2fe0 _$E383
// FUNCTION: STBC 0x006f2ff0 _$E382
// FUNCTION: STBC 0x006f3000 _$E388
// FUNCTION: STBC 0x006f3010 _$E387
// FUNCTION: STBC 0x006f3020 _$E392
// FUNCTION: STBC 0x006f3030 _$E391
// FUNCTION: STBC 0x006f3040 _$E396
// FUNCTION: STBC 0x006f3050 _$E395
// FUNCTION: STBC 0x006f3060 _$E401
// FUNCTION: STBC 0x006f3070 _$E400
// FUNCTION: STBC 0x006f3080 _$E405
// FUNCTION: STBC 0x006f3090 _$E404
// FUNCTION: STBC 0x006f30a0 _$E409
// FUNCTION: STBC 0x006f30b0 _$E408
// FUNCTION: STBC 0x006f30c0 _$E413
// FUNCTION: STBC 0x006f30d0 _$E412
// FUNCTION: STBC 0x006f30e0 _$E417
// FUNCTION: STBC 0x006f30f0 _$E416
// FUNCTION: STBC 0x006f3100 _$E426
// FUNCTION: STBC 0x006f3110 _$E425
// FUNCTION: STBC 0x006f3120 _$E431
// FUNCTION: STBC 0x006f3130 _$E430
// FUNCTION: STBC 0x006f3140 _$E435
// FUNCTION: STBC 0x006f3150 _$E434
// FUNCTION: STBC 0x006f3160 _$E440
// FUNCTION: STBC 0x006f3170 _$E439
// FUNCTION: STBC 0x006f3180 _$E445
// FUNCTION: STBC 0x006f3190 _$E444

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006f3520 _$E455
// FUNCTION: STBC 0x006f3540 _$E454

/*
================
TGAttrObject::TGAttrObject
================
*/
// FUNCTION: STBC 0x006f31a0
TGAttrObject::TGAttrObject( long id ) : TGObject( id ) {
	attributes = NULL;
}

/*
================
TGAttrObject::~TGAttrObject
================
*/
// FUNCTION: STBC 0x006f3270
TGAttrObject::~TGAttrObject( void ) {
	if ( attributes != NULL ) {
		delete attributes;
		attributes = NULL;
	}
}

/*
================
TGAttrObject::Serialize

The object, then the attributes; an object without attributes writes an
empty count.
================
*/
// FUNCTION: STBC 0x006f32d0
bool TGAttrObject::Serialize( TGStream *stream ) {
	if ( !TGObject::Serialize( stream ) ) {
		return false;
	}

	if ( attributes == NULL ) {
		stream->WriteInt( 0 );
	} else if ( !attributes->Serialize( stream ) ) {
		return false;
	}
	return true;
}

/*
================
TGAttrObject::UnSerialize
================
*/
// FUNCTION: STBC 0x006f3310
bool TGAttrObject::UnSerialize( TGStream *stream ) {
	if ( attributes == NULL ) {
		attributes = new TGAttrTable;
		if ( attributes == NULL ) {
			return false;
		}
	}
	if ( !attributes->UnSerialize( stream ) ) {
		return false;
	}
	return true;
}

/*
================
TGAttrObject::LookupAttrValue
================
*/
// FUNCTION: STBC 0x006f33a0
bool TGAttrObject::LookupAttrValue( AttrType type, float *value ) {
	if ( attributes == NULL ) {
		return false;
	}
	return attributes->Lookup( type, value );
}

/*
================
TGAttrObject::GetAttrValue

0 when the attribute is not set.
================
*/
// FUNCTION: STBC 0x006f33c0
float TGAttrObject::GetAttrValue( AttrType type ) {
	float value = 0.0f;
	if ( attributes == NULL ) {
		return 0.0f;
	}
	attributes->Lookup( type, &value );
	return value;
}

/*
================
TGAttrObject::SetAttrValue
================
*/
// FUNCTION: STBC 0x006f3400
bool TGAttrObject::SetAttrValue( AttrType type, float value ) {
	if ( attributes == NULL ) {
		attributes = new TGAttrTable;
		if ( attributes == NULL ) {
			return false;
		}
	}
	return attributes->Set( type, value );
}

/*
================
TGAttrObject::LookupAttrInt

The Int accessors keep an int's bits in the attribute's float.
================
*/
// FUNCTION: STBC 0x006f3490
bool TGAttrObject::LookupAttrInt( AttrType type, int *value ) {
	attrValue_t bits;
	if ( !LookupAttrValue( type, &bits.f ) ) {
		return false;
	}
	*value = bits.i;
	return true;
}

/*
================
TGAttrObject::GetAttrInt
================
*/
// FUNCTION: STBC 0x006f34c0
int TGAttrObject::GetAttrInt( AttrType type ) {
	attrValue_t bits;
	bits.f = GetAttrValue( type );
	return bits.i;
}

/*
================
TGAttrObject::SetAttrInt
================
*/
// FUNCTION: STBC 0x006f34e0
bool TGAttrObject::SetAttrInt( AttrType type, int value ) {
	attrValue_t bits;
	bits.i = value;
	return SetAttrValue( type, bits.f );
}

/*
================
TGAttrObject::RemoveAttr

False when the attribute was not set.
================
*/
// FUNCTION: STBC 0x006f3500
bool TGAttrObject::RemoveAttr( AttrType type ) {
	if ( attributes == NULL ) {
		return false;
	}
	return attributes->Remove( type );
}
