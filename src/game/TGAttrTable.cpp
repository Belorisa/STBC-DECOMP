/*
===============================================================================

	TGAttrTable.cpp

===============================================================================
*/

#include <iostream>
#include "TGAttrTable.h"
#include "TGStream.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006f6bf0 _$E448
// FUNCTION: STBC 0x006f6c10 _$E447

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006f5c80 _$E36
// FUNCTION: STBC 0x006f5c90 _$E33
// FUNCTION: STBC 0x006f5ca0 _$E35
// FUNCTION: STBC 0x006f5cb0 _$E34
// FUNCTION: STBC 0x006f5cc0 _$E42
// FUNCTION: STBC 0x006f5cd0 _$E39
// FUNCTION: STBC 0x006f5ce0 _$E41
// FUNCTION: STBC 0x006f5cf0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006f5d00 _$E75
// FUNCTION: STBC 0x006f5d10 _$E74
// FUNCTION: STBC 0x006f5d20 _$E79
// FUNCTION: STBC 0x006f5d30 _$E78
// FUNCTION: STBC 0x006f5d40 _$E99
// FUNCTION: STBC 0x006f5d50 _$E98
// FUNCTION: STBC 0x006f5d60 _$E103
// FUNCTION: STBC 0x006f5d70 _$E102
// FUNCTION: STBC 0x006f5d80 _$E107
// FUNCTION: STBC 0x006f5d90 _$E106
// FUNCTION: STBC 0x006f5da0 _$E111
// FUNCTION: STBC 0x006f5db0 _$E110
// FUNCTION: STBC 0x006f5dc0 _$E117
// FUNCTION: STBC 0x006f5dd0 _$E116
// FUNCTION: STBC 0x006f5de0 _$E128
// FUNCTION: STBC 0x006f5df0 _$E127
// FUNCTION: STBC 0x006f5e00 _$E142
// FUNCTION: STBC 0x006f5e10 _$E141
// FUNCTION: STBC 0x006f5e20 _$E147
// FUNCTION: STBC 0x006f5e30 _$E146
// FUNCTION: STBC 0x006f5e40 _$E156
// FUNCTION: STBC 0x006f5e50 _$E155
// FUNCTION: STBC 0x006f5e60 _$E160
// FUNCTION: STBC 0x006f5e70 _$E159
// FUNCTION: STBC 0x006f5e80 _$E167
// FUNCTION: STBC 0x006f5e90 _$E166
// FUNCTION: STBC 0x006f5ea0 _$E174
// FUNCTION: STBC 0x006f5eb0 _$E173
// FUNCTION: STBC 0x006f5ec0 _$E184
// FUNCTION: STBC 0x006f5ed0 _$E183
// FUNCTION: STBC 0x006f5ee0 _$E188
// FUNCTION: STBC 0x006f5ef0 _$E187
// FUNCTION: STBC 0x006f5f00 _$E193
// FUNCTION: STBC 0x006f5f10 _$E192
// FUNCTION: STBC 0x006f5f20 _$E198
// FUNCTION: STBC 0x006f5f30 _$E197
// FUNCTION: STBC 0x006f5f40 _$E207
// FUNCTION: STBC 0x006f5f50 _$E206
// FUNCTION: STBC 0x006f5f60 _$E211
// FUNCTION: STBC 0x006f5f70 _$E210
// FUNCTION: STBC 0x006f5f80 _$E218
// FUNCTION: STBC 0x006f5f90 _$E217
// FUNCTION: STBC 0x006f5fa0 _$E222
// FUNCTION: STBC 0x006f5fb0 _$E221
// FUNCTION: STBC 0x006f5fc0 _$E228
// FUNCTION: STBC 0x006f5fd0 _$E227
// FUNCTION: STBC 0x006f5fe0 _$E232
// FUNCTION: STBC 0x006f5ff0 _$E231
// FUNCTION: STBC 0x006f6000 _$E236
// FUNCTION: STBC 0x006f6010 _$E235
// FUNCTION: STBC 0x006f6020 _$E240
// FUNCTION: STBC 0x006f6030 _$E239
// FUNCTION: STBC 0x006f6040 _$E244
// FUNCTION: STBC 0x006f6050 _$E243
// FUNCTION: STBC 0x006f6060 _$E248
// FUNCTION: STBC 0x006f6070 _$E247
// FUNCTION: STBC 0x006f6080 _$E252
// FUNCTION: STBC 0x006f6090 _$E251
// FUNCTION: STBC 0x006f60a0 _$E256
// FUNCTION: STBC 0x006f60b0 _$E255
// FUNCTION: STBC 0x006f60c0 _$E260
// FUNCTION: STBC 0x006f60d0 _$E259
// FUNCTION: STBC 0x006f60e0 _$E264
// FUNCTION: STBC 0x006f60f0 _$E263
// FUNCTION: STBC 0x006f6100 _$E269
// FUNCTION: STBC 0x006f6110 _$E268
// FUNCTION: STBC 0x006f6120 _$E274
// FUNCTION: STBC 0x006f6130 _$E273
// FUNCTION: STBC 0x006f6140 _$E278
// FUNCTION: STBC 0x006f6150 _$E277
// FUNCTION: STBC 0x006f6160 _$E283
// FUNCTION: STBC 0x006f6170 _$E282
// FUNCTION: STBC 0x006f6180 _$E287
// FUNCTION: STBC 0x006f6190 _$E286
// FUNCTION: STBC 0x006f61a0 _$E291
// FUNCTION: STBC 0x006f61b0 _$E290
// FUNCTION: STBC 0x006f61c0 _$E295
// FUNCTION: STBC 0x006f61d0 _$E294
// FUNCTION: STBC 0x006f61e0 _$E299
// FUNCTION: STBC 0x006f61f0 _$E298
// FUNCTION: STBC 0x006f6200 _$E304
// FUNCTION: STBC 0x006f6210 _$E303
// FUNCTION: STBC 0x006f6220 _$E308
// FUNCTION: STBC 0x006f6230 _$E307
// FUNCTION: STBC 0x006f6240 _$E312
// FUNCTION: STBC 0x006f6250 _$E311
// FUNCTION: STBC 0x006f6260 _$E316
// FUNCTION: STBC 0x006f6270 _$E315
// FUNCTION: STBC 0x006f6280 _$E322
// FUNCTION: STBC 0x006f6290 _$E321
// FUNCTION: STBC 0x006f62a0 _$E327
// FUNCTION: STBC 0x006f62b0 _$E326
// FUNCTION: STBC 0x006f62c0 _$E332
// FUNCTION: STBC 0x006f62d0 _$E331
// FUNCTION: STBC 0x006f62e0 _$E336
// FUNCTION: STBC 0x006f62f0 _$E335
// FUNCTION: STBC 0x006f6300 _$E341
// FUNCTION: STBC 0x006f6310 _$E340
// FUNCTION: STBC 0x006f6320 _$E345
// FUNCTION: STBC 0x006f6330 _$E344
// FUNCTION: STBC 0x006f6340 _$E349
// FUNCTION: STBC 0x006f6350 _$E348
// FUNCTION: STBC 0x006f6360 _$E354
// FUNCTION: STBC 0x006f6370 _$E353
// FUNCTION: STBC 0x006f6380 _$E358
// FUNCTION: STBC 0x006f6390 _$E357
// FUNCTION: STBC 0x006f63a0 _$E363
// FUNCTION: STBC 0x006f63b0 _$E362
// FUNCTION: STBC 0x006f63c0 _$E367
// FUNCTION: STBC 0x006f63d0 _$E366
// FUNCTION: STBC 0x006f63e0 _$E371
// FUNCTION: STBC 0x006f63f0 _$E370
// FUNCTION: STBC 0x006f6400 _$E376
// FUNCTION: STBC 0x006f6410 _$E375
// FUNCTION: STBC 0x006f6420 _$E381
// FUNCTION: STBC 0x006f6430 _$E380
// FUNCTION: STBC 0x006f6440 _$E385
// FUNCTION: STBC 0x006f6450 _$E384
// FUNCTION: STBC 0x006f6460 _$E389
// FUNCTION: STBC 0x006f6470 _$E388
// FUNCTION: STBC 0x006f6480 _$E394
// FUNCTION: STBC 0x006f6490 _$E393
// FUNCTION: STBC 0x006f64a0 _$E398
// FUNCTION: STBC 0x006f64b0 _$E397
// FUNCTION: STBC 0x006f64c0 _$E402
// FUNCTION: STBC 0x006f64d0 _$E401
// FUNCTION: STBC 0x006f64e0 _$E406
// FUNCTION: STBC 0x006f64f0 _$E405
// FUNCTION: STBC 0x006f6500 _$E410
// FUNCTION: STBC 0x006f6510 _$E409
// FUNCTION: STBC 0x006f6520 _$E419
// FUNCTION: STBC 0x006f6530 _$E418
// FUNCTION: STBC 0x006f6540 _$E424
// FUNCTION: STBC 0x006f6550 _$E423
// FUNCTION: STBC 0x006f6560 _$E428
// FUNCTION: STBC 0x006f6570 _$E427
// FUNCTION: STBC 0x006f6580 _$E433
// FUNCTION: STBC 0x006f6590 _$E432
// FUNCTION: STBC 0x006f65a0 _$E438
// FUNCTION: STBC 0x006f65b0 _$E437

/*
================
TGAttrTable::TGAttrTable
================
*/
// FUNCTION: STBC 0x006f65c0
TGAttrTable::TGAttrTable( void ) {
}

/*
================
TGAttrTable::~TGAttrTable
================
*/
// FUNCTION: STBC 0x006f6630
TGAttrTable::~TGAttrTable( void ) {
}

/*
================
TGAttrTable::CopyFrom

Replaces every value with those of other.
================
*/
// FUNCTION: STBC 0x006f66a0
bool TGAttrTable::CopyFrom( TGAttrTable *other ) {
	RemoveAll();

	NiTMapIterator pos = other->values.GetFirstPos();
	while ( pos ) {
		AttrType type;
		float value;
		other->values.GetNext( pos, type, value );
		Set( type, value );
	}
	return true;
}

/*
================
TGAttrTable::Merge

Adds the values of other; values already here are replaced only when
overwrite is set.
================
*/
// FUNCTION: STBC 0x006f6730
bool TGAttrTable::Merge( TGAttrTable *other, bool overwrite ) {
	NiTMapIterator pos = other->values.GetFirstPos();
	while ( pos ) {
		AttrType type;
		float value;
		other->values.GetNext( pos, type, value );
		if ( !overwrite ) {
			float current;
			if ( !Lookup( type, &current ) ) {
				Set( type, value );
			}
		} else {
			Set( type, value );
		}
	}
	return true;
}

/*
================
TGAttrTable::Lookup

Copies the value into value; false when there is none.
================
*/
// FUNCTION: STBC 0x006f67e0
bool TGAttrTable::Lookup( AttrType type, float *value ) {
	return values.GetAt( type, *value );
}

/*
================
TGAttrTable::Set
================
*/
// FUNCTION: STBC 0x006f6830
bool TGAttrTable::Set( AttrType type, float value ) {
	values.SetAt( type, value );
	return true;
}

/*
================
TGAttrTable::Has
================
*/
// FUNCTION: STBC 0x006f68c0
bool TGAttrTable::Has( AttrType type ) {
	float value;
	return Lookup( type, &value );
}

/*
================
TGAttrTable::Remove

False when there was no value.
================
*/
// FUNCTION: STBC 0x006f68e0
bool TGAttrTable::Remove( AttrType type ) {
	return values.RemoveAt( type );
}

/*
================
TGAttrTable::RemoveAll
================
*/
// FUNCTION: STBC 0x006f6980
void TGAttrTable::RemoveAll( void ) {
	values.RemoveAll();
}

/*
================
TGAttrTable::GetCount
================
*/
// FUNCTION: STBC 0x006f69e0
int TGAttrTable::GetCount( void ) {
	return values.GetCount();
}

/*
================
TGAttrTable::Serialize

The count, then each key and value.
================
*/
// FUNCTION: STBC 0x006f69f0
bool TGAttrTable::Serialize( TGStream *stream ) {
	int count = GetCount();
	stream->WriteInt( count );

	NiTMapIterator pos = values.GetFirstPos();
	while ( pos ) {
		AttrType type;
		float value;
		values.GetNext( pos, type, value );
		stream->WriteInt( type );
		stream->WriteFloat( value );
	}
	return true;
}

/*
================
TGAttrTable::UnSerialize

Replaces the values with those Serialize wrote; false when one could
not be stored.
================
*/
// FUNCTION: STBC 0x006f6a90
bool TGAttrTable::UnSerialize( TGStream *stream ) {
	bool ok = true;

	if ( GetCount() != 0 ) {
		RemoveAll();
	}

	int count = stream->ReadInt();
	for ( int i = 0; i < count; i++ ) {
		AttrType type = stream->ReadInt();
		float value = stream->ReadFloat();
		if ( !Set( type, value ) ) {
			ok = false;
		}
	}
	return ok;
}
