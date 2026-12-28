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
// FUNCTION: STBC 0x006f6bf0 _$E424
// FUNCTION: STBC 0x006f6c10 _$E423

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006f5c80 _$E32
// FUNCTION: STBC 0x006f5c90 _$E29
// FUNCTION: STBC 0x006f5ca0 _$E31
// FUNCTION: STBC 0x006f5cb0 _$E30
// FUNCTION: STBC 0x006f5cc0 _$E38
// FUNCTION: STBC 0x006f5cd0 _$E35
// FUNCTION: STBC 0x006f5ce0 _$E37
// FUNCTION: STBC 0x006f5cf0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006f5d00 _$E68
// FUNCTION: STBC 0x006f5d10 _$E67
// FUNCTION: STBC 0x006f5d20 _$E72
// FUNCTION: STBC 0x006f5d30 _$E71
// FUNCTION: STBC 0x006f5d40 _$E76
// FUNCTION: STBC 0x006f5d50 _$E75
// FUNCTION: STBC 0x006f5d60 _$E80
// FUNCTION: STBC 0x006f5d70 _$E79
// FUNCTION: STBC 0x006f5d80 _$E84
// FUNCTION: STBC 0x006f5d90 _$E83
// FUNCTION: STBC 0x006f5da0 _$E88
// FUNCTION: STBC 0x006f5db0 _$E87
// FUNCTION: STBC 0x006f5dc0 _$E110
// FUNCTION: STBC 0x006f5dd0 _$E109
// FUNCTION: STBC 0x006f5de0 _$E117
// FUNCTION: STBC 0x006f5df0 _$E116
// FUNCTION: STBC 0x006f5e00 _$E130
// FUNCTION: STBC 0x006f5e10 _$E129
// FUNCTION: STBC 0x006f5e20 _$E135
// FUNCTION: STBC 0x006f5e30 _$E134
// FUNCTION: STBC 0x006f5e40 _$E142
// FUNCTION: STBC 0x006f5e50 _$E141
// FUNCTION: STBC 0x006f5e60 _$E146
// FUNCTION: STBC 0x006f5e70 _$E145
// FUNCTION: STBC 0x006f5e80 _$E150
// FUNCTION: STBC 0x006f5e90 _$E149
// FUNCTION: STBC 0x006f5ea0 _$E157
// FUNCTION: STBC 0x006f5eb0 _$E156
// FUNCTION: STBC 0x006f5ec0 _$E167
// FUNCTION: STBC 0x006f5ed0 _$E166
// FUNCTION: STBC 0x006f5ee0 _$E171
// FUNCTION: STBC 0x006f5ef0 _$E170
// FUNCTION: STBC 0x006f5f00 _$E176
// FUNCTION: STBC 0x006f5f10 _$E175
// FUNCTION: STBC 0x006f5f20 _$E188
// FUNCTION: STBC 0x006f5f30 _$E187
// FUNCTION: STBC 0x006f5f40 _$E192
// FUNCTION: STBC 0x006f5f50 _$E191
// FUNCTION: STBC 0x006f5f60 _$E196
// FUNCTION: STBC 0x006f5f70 _$E195
// FUNCTION: STBC 0x006f5f80 _$E203
// FUNCTION: STBC 0x006f5f90 _$E202
// FUNCTION: STBC 0x006f5fa0 _$E207
// FUNCTION: STBC 0x006f5fb0 _$E206
// FUNCTION: STBC 0x006f5fc0 _$E213
// FUNCTION: STBC 0x006f5fd0 _$E212
// FUNCTION: STBC 0x006f5fe0 _$E217
// FUNCTION: STBC 0x006f5ff0 _$E216
// FUNCTION: STBC 0x006f6000 _$E221
// FUNCTION: STBC 0x006f6010 _$E220
// FUNCTION: STBC 0x006f6020 _$E225
// FUNCTION: STBC 0x006f6030 _$E224
// FUNCTION: STBC 0x006f6040 _$E229
// FUNCTION: STBC 0x006f6050 _$E228
// FUNCTION: STBC 0x006f6060 _$E233
// FUNCTION: STBC 0x006f6070 _$E232
// FUNCTION: STBC 0x006f6080 _$E237
// FUNCTION: STBC 0x006f6090 _$E236
// FUNCTION: STBC 0x006f60a0 _$E241
// FUNCTION: STBC 0x006f60b0 _$E240
// FUNCTION: STBC 0x006f60c0 _$E245
// FUNCTION: STBC 0x006f60d0 _$E244
// FUNCTION: STBC 0x006f60e0 _$E249
// FUNCTION: STBC 0x006f60f0 _$E248
// FUNCTION: STBC 0x006f6100 _$E253
// FUNCTION: STBC 0x006f6110 _$E252
// FUNCTION: STBC 0x006f6120 _$E258
// FUNCTION: STBC 0x006f6130 _$E257
// FUNCTION: STBC 0x006f6140 _$E262
// FUNCTION: STBC 0x006f6150 _$E261
// FUNCTION: STBC 0x006f6160 _$E267
// FUNCTION: STBC 0x006f6170 _$E266
// FUNCTION: STBC 0x006f6180 _$E271
// FUNCTION: STBC 0x006f6190 _$E270
// FUNCTION: STBC 0x006f61a0 _$E275
// FUNCTION: STBC 0x006f61b0 _$E274
// FUNCTION: STBC 0x006f61c0 _$E279
// FUNCTION: STBC 0x006f61d0 _$E278
// FUNCTION: STBC 0x006f61e0 _$E283
// FUNCTION: STBC 0x006f61f0 _$E282
// FUNCTION: STBC 0x006f6200 _$E288
// FUNCTION: STBC 0x006f6210 _$E287
// FUNCTION: STBC 0x006f6220 _$E292
// FUNCTION: STBC 0x006f6230 _$E291
// FUNCTION: STBC 0x006f6240 _$E296
// FUNCTION: STBC 0x006f6250 _$E295
// FUNCTION: STBC 0x006f6260 _$E300
// FUNCTION: STBC 0x006f6270 _$E299
// FUNCTION: STBC 0x006f6280 _$E306
// FUNCTION: STBC 0x006f6290 _$E305
// FUNCTION: STBC 0x006f62a0 _$E311
// FUNCTION: STBC 0x006f62b0 _$E310
// FUNCTION: STBC 0x006f62c0 _$E316
// FUNCTION: STBC 0x006f62d0 _$E315
// FUNCTION: STBC 0x006f62e0 _$E320
// FUNCTION: STBC 0x006f62f0 _$E319
// FUNCTION: STBC 0x006f6300 _$E325
// FUNCTION: STBC 0x006f6310 _$E324
// FUNCTION: STBC 0x006f6320 _$E329
// FUNCTION: STBC 0x006f6330 _$E328
// FUNCTION: STBC 0x006f6340 _$E333
// FUNCTION: STBC 0x006f6350 _$E332
// FUNCTION: STBC 0x006f6360 _$E338
// FUNCTION: STBC 0x006f6370 _$E337
// FUNCTION: STBC 0x006f6380 _$E342
// FUNCTION: STBC 0x006f6390 _$E341
// FUNCTION: STBC 0x006f63a0 _$E347
// FUNCTION: STBC 0x006f63b0 _$E346
// FUNCTION: STBC 0x006f63c0 _$E351
// FUNCTION: STBC 0x006f63d0 _$E350
// FUNCTION: STBC 0x006f63e0 _$E355
// FUNCTION: STBC 0x006f63f0 _$E354
// FUNCTION: STBC 0x006f6400 _$E360
// FUNCTION: STBC 0x006f6410 _$E359
// FUNCTION: STBC 0x006f6420 _$E365
// FUNCTION: STBC 0x006f6430 _$E364
// FUNCTION: STBC 0x006f6440 _$E369
// FUNCTION: STBC 0x006f6450 _$E368
// FUNCTION: STBC 0x006f6460 _$E373
// FUNCTION: STBC 0x006f6470 _$E372
// FUNCTION: STBC 0x006f6480 _$E377
// FUNCTION: STBC 0x006f6490 _$E376
// FUNCTION: STBC 0x006f64a0 _$E381
// FUNCTION: STBC 0x006f64b0 _$E380
// FUNCTION: STBC 0x006f64c0 _$E385
// FUNCTION: STBC 0x006f64d0 _$E384
// FUNCTION: STBC 0x006f64e0 _$E389
// FUNCTION: STBC 0x006f64f0 _$E388
// FUNCTION: STBC 0x006f6500 _$E393
// FUNCTION: STBC 0x006f6510 _$E392
// FUNCTION: STBC 0x006f6520 _$E397
// FUNCTION: STBC 0x006f6530 _$E396
// FUNCTION: STBC 0x006f6540 _$E402
// FUNCTION: STBC 0x006f6550 _$E401
// FUNCTION: STBC 0x006f6560 _$E406
// FUNCTION: STBC 0x006f6570 _$E405
// FUNCTION: STBC 0x006f6580 _$E411
// FUNCTION: STBC 0x006f6590 _$E410
// FUNCTION: STBC 0x006f65a0 _$E416
// FUNCTION: STBC 0x006f65b0 _$E415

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
