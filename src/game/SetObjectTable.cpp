/*
===============================================================================

	SetObjectTable.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "SetObjectTable.h"
#include "BaseObjectClass.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0040baf0 _$E553
// FUNCTION: STBC 0x0040bb10 _$E552

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0040b570 _$E36
// FUNCTION: STBC 0x0040b580 _$E33
// FUNCTION: STBC 0x0040b590 _$E35
// FUNCTION: STBC 0x0040b5a0 _$E34
// FUNCTION: STBC 0x0040b5b0 _$E42
// FUNCTION: STBC 0x0040b5c0 _$E39
// FUNCTION: STBC 0x0040b5d0 _$E41
// FUNCTION: STBC 0x0040b5e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0040b5f0 _$E87
// FUNCTION: STBC 0x0040b600 _$E86
// FUNCTION: STBC 0x0040b610 _$E91
// FUNCTION: STBC 0x0040b620 _$E90
// FUNCTION: STBC 0x0040b630 _$E111
// FUNCTION: STBC 0x0040b640 _$E110
// FUNCTION: STBC 0x0040b650 _$E115
// FUNCTION: STBC 0x0040b660 _$E114
// FUNCTION: STBC 0x0040b670 _$E119
// FUNCTION: STBC 0x0040b680 _$E118
// FUNCTION: STBC 0x0040b690 _$E123
// FUNCTION: STBC 0x0040b6a0 _$E122
// FUNCTION: STBC 0x0040b6b0 _$E129
// FUNCTION: STBC 0x0040b6c0 _$E128
// FUNCTION: STBC 0x0040b6d0 _$E140
// FUNCTION: STBC 0x0040b6e0 _$E139
// FUNCTION: STBC 0x0040b6f0 _$E154
// FUNCTION: STBC 0x0040b700 _$E153
// FUNCTION: STBC 0x0040b710 _$E159
// FUNCTION: STBC 0x0040b720 _$E158
// FUNCTION: STBC 0x0040b730 _$E168
// FUNCTION: STBC 0x0040b740 _$E167
// FUNCTION: STBC 0x0040b750 _$E172
// FUNCTION: STBC 0x0040b760 _$E171
// FUNCTION: STBC 0x0040b770 _$E179
// FUNCTION: STBC 0x0040b780 _$E178
// FUNCTION: STBC 0x0040b790 _$E186
// FUNCTION: STBC 0x0040b7a0 _$E185
// FUNCTION: STBC 0x0040b7b0 _$E196
// FUNCTION: STBC 0x0040b7c0 _$E195
// FUNCTION: STBC 0x0040b7d0 _$E200
// FUNCTION: STBC 0x0040b7e0 _$E199
// FUNCTION: STBC 0x0040b7f0 _$E205
// FUNCTION: STBC 0x0040b800 _$E204
// FUNCTION: STBC 0x0040b810 _$E210
// FUNCTION: STBC 0x0040b820 _$E209
// FUNCTION: STBC 0x0040b830 _$E219
// FUNCTION: STBC 0x0040b840 _$E218
// FUNCTION: STBC 0x0040b850 _$E223
// FUNCTION: STBC 0x0040b860 _$E222
// FUNCTION: STBC 0x0040b870 _$E230
// FUNCTION: STBC 0x0040b880 _$E229
// FUNCTION: STBC 0x0040b890 _$E234
// FUNCTION: STBC 0x0040b8a0 _$E233
// FUNCTION: STBC 0x0040b8b0 _$E240
// FUNCTION: STBC 0x0040b8c0 _$E239
// FUNCTION: STBC 0x0040b8d0 _$E244
// FUNCTION: STBC 0x0040b8e0 _$E243
// FUNCTION: STBC 0x0040b8f0 _$E248
// FUNCTION: STBC 0x0040b900 _$E247
// FUNCTION: STBC 0x0040b910 _$E252
// FUNCTION: STBC 0x0040b920 _$E251
// FUNCTION: STBC 0x0040b930 _$E256
// FUNCTION: STBC 0x0040b940 _$E255
// FUNCTION: STBC 0x0040b950 _$E260
// FUNCTION: STBC 0x0040b960 _$E259
// FUNCTION: STBC 0x0040b970 _$E264
// FUNCTION: STBC 0x0040b980 _$E263
// FUNCTION: STBC 0x0040b990 _$E268
// FUNCTION: STBC 0x0040b9a0 _$E267
// FUNCTION: STBC 0x0040b9b0 _$E272
// FUNCTION: STBC 0x0040b9c0 _$E271
// FUNCTION: STBC 0x0040b9d0 _$E276
// FUNCTION: STBC 0x0040b9e0 _$E275
// FUNCTION: STBC 0x0040b9f0 _$E281
// FUNCTION: STBC 0x0040ba00 _$E280
// FUNCTION: STBC 0x0040ba10 _$E286
// FUNCTION: STBC 0x0040ba20 _$E285
// FUNCTION: STBC 0x0040ba30 _$E290
// FUNCTION: STBC 0x0040ba40 _$E289
// FUNCTION: STBC 0x0040ba50 _$E295
// FUNCTION: STBC 0x0040ba60 _$E294
// FUNCTION: STBC 0x0040ba70 _$E299
// FUNCTION: STBC 0x0040ba80 _$E298
// FUNCTION: STBC 0x0040ba90 _$E303
// FUNCTION: STBC 0x0040baa0 _$E302
// FUNCTION: STBC 0x0040bab0 _$E307
// FUNCTION: STBC 0x0040bac0 _$E306
// FUNCTION: STBC 0x0040bad0 _$E311
// FUNCTION: STBC 0x0040bae0 _$E310
// FUNCTION: STBC 0x0040bb20 _$E316
// FUNCTION: STBC 0x0040bb30 _$E315
// FUNCTION: STBC 0x0040bb40 _$E320
// FUNCTION: STBC 0x0040bb50 _$E319
// FUNCTION: STBC 0x0040bb60 _$E324
// FUNCTION: STBC 0x0040bb70 _$E323
// FUNCTION: STBC 0x0040bb80 _$E328
// FUNCTION: STBC 0x0040bb90 _$E327
// FUNCTION: STBC 0x0040bba0 _$E334
// FUNCTION: STBC 0x0040bbb0 _$E333
// FUNCTION: STBC 0x0040bbc0 _$E339
// FUNCTION: STBC 0x0040bbd0 _$E338
// FUNCTION: STBC 0x0040bbe0 _$E344
// FUNCTION: STBC 0x0040bbf0 _$E343
// FUNCTION: STBC 0x0040bc00 _$E348
// FUNCTION: STBC 0x0040bc10 _$E347
// FUNCTION: STBC 0x0040bc20 _$E353
// FUNCTION: STBC 0x0040bc30 _$E352
// FUNCTION: STBC 0x0040bc40 _$E357
// FUNCTION: STBC 0x0040bc50 _$E356
// FUNCTION: STBC 0x0040bc60 _$E361
// FUNCTION: STBC 0x0040bc70 _$E360
// FUNCTION: STBC 0x0040bc80 _$E366
// FUNCTION: STBC 0x0040bc90 _$E365
// FUNCTION: STBC 0x0040bca0 _$E370
// FUNCTION: STBC 0x0040bcb0 _$E369
// FUNCTION: STBC 0x0040bcc0 _$E375
// FUNCTION: STBC 0x0040bcd0 _$E374
// FUNCTION: STBC 0x0040bce0 _$E379
// FUNCTION: STBC 0x0040bcf0 _$E378
// FUNCTION: STBC 0x0040bd00 _$E383
// FUNCTION: STBC 0x0040bd10 _$E382
// FUNCTION: STBC 0x0040bd20 _$E388
// FUNCTION: STBC 0x0040bd30 _$E387
// FUNCTION: STBC 0x0040bd40 _$E393
// FUNCTION: STBC 0x0040bd50 _$E392
// FUNCTION: STBC 0x0040bd60 _$E397
// FUNCTION: STBC 0x0040bd70 _$E396
// FUNCTION: STBC 0x0040bd80 _$E401
// FUNCTION: STBC 0x0040bd90 _$E400
// FUNCTION: STBC 0x0040bda0 _$E406
// FUNCTION: STBC 0x0040bdb0 _$E405
// FUNCTION: STBC 0x0040bdc0 _$E410
// FUNCTION: STBC 0x0040bdd0 _$E409
// FUNCTION: STBC 0x0040bde0 _$E414
// FUNCTION: STBC 0x0040bdf0 _$E413
// FUNCTION: STBC 0x0040be00 _$E418
// FUNCTION: STBC 0x0040be10 _$E417
// FUNCTION: STBC 0x0040be20 _$E422
// FUNCTION: STBC 0x0040be30 _$E421
// FUNCTION: STBC 0x0040be40 _$E431
// FUNCTION: STBC 0x0040be50 _$E430
// FUNCTION: STBC 0x0040be60 _$E436
// FUNCTION: STBC 0x0040be70 _$E435
// FUNCTION: STBC 0x0040be80 _$E440
// FUNCTION: STBC 0x0040be90 _$E439
// FUNCTION: STBC 0x0040bea0 _$E445
// FUNCTION: STBC 0x0040beb0 _$E444
// FUNCTION: STBC 0x0040bec0 _$E450
// FUNCTION: STBC 0x0040bed0 _$E449
// FUNCTION: STBC 0x0040bee0 _$E520
// FUNCTION: STBC 0x0040bef0 _$E519
// FUNCTION: STBC 0x0040bf00 _$E525
// FUNCTION: STBC 0x0040bf10 _$E524
// FUNCTION: STBC 0x0040bf20 _$E529
// FUNCTION: STBC 0x0040bf30 _$E528

/*
================
SetObjectTable::SetObjectTable
================
*/
// FUNCTION: STBC 0x0040af40
SetObjectTable::SetObjectTable( void ) {
	lastType = -1;
	lastList = NULL;
}

/*
================
SetObjectTable::~SetObjectTable
================
*/
// FUNCTION: STBC 0x0040af80
SetObjectTable::~SetObjectTable( void ) {
}

/*
================
SetObjectTable::GetObjects

The objects of the type and their number; NULL and 0 when there are none.
================
*/
// FUNCTION: STBC 0x0040afe0 ?GetObjects@SetObjectTable@@QAEPAPAVBaseObjectClass@@HPAH@Z
BaseObjectClass **SetObjectTable::GetObjects( int type, int *count_ ) {
	SetObjectTypeList *list = lists.GetItem( type );
	if ( list != NULL ) {
		lastType = type;
		lastList = list;
		*count_ = list->objects.GetCount();
		return list->objects.GetItems();
	}
	lastType = -1;
	lastList = NULL;
	*count_ = 0;
	return NULL;
}

/*
================
SetObjectTable::GetObjects

The objects of the type; NULL when there are none.
================
*/
// FUNCTION: STBC 0x0040b070 ?GetObjects@SetObjectTable@@QAEPAPAVBaseObjectClass@@H@Z
BaseObjectClass **SetObjectTable::GetObjects( int type ) {
	SetObjectTypeList *list = lists.GetItem( type );
	if ( list != NULL ) {
		lastList = list;
		lastType = type;
		return list->objects.GetItems();
	}
	lastType = -1;
	lastList = NULL;
	return NULL;
}

/*
================
SetObjectTable::GetNumObjects

The number of objects of the type.
================
*/
// FUNCTION: STBC 0x0040b0f0
int SetObjectTable::GetNumObjects( int type ) {
	if ( type == lastType && lastList != NULL ) {
		return lastList->objects.GetCount();
	}
	SetObjectTypeList *list = lists.GetItem( type );
	if ( list != NULL ) {
		return list->objects.GetCount();
	}
	return 0;
}

/*
================
SetObjectTable::GetObject

The object of the type with the ID; NULL when there is none.
================
*/
// FUNCTION: STBC 0x0040b170 ?GetObjectA@SetObjectTable@@QAEPAVBaseObjectClass@@HJ@Z
BaseObjectClass *SetObjectTable::GetObject( int type, long id ) {
	SetObjectTypeList *list = lists.GetItem( type );
	if ( list != NULL ) {
		return list->objects.GetItem( id );
	}
	return NULL;
}

/*
================
SetObjectTable::AddObject

Adds the object under its class type and those of its base classes.
================
*/
// FUNCTION: STBC 0x0040b220
void SetObjectTable::AddObject( BaseObjectClass *object, SetClass *set ) {
	object->AddToSet( set );
}

/*
================
SetObjectTable::Add

Adds the object to the list of the type, which is created for the first
object of its type.
================
*/
// FUNCTION: STBC 0x0040b240
void SetObjectTable::Add( BaseObjectClass *object, int type ) {
	SetObjectTypeList *list = lists.GetItem( type );
	if ( list == NULL ) {
		list = new SetObjectTypeList;
		list->type = type;
		lists.Insert( list );
	}
	list->objects.Insert( object );
}

/*
================
SetObjectTable::RemoveObject

Takes the object out of the lists of its class type and its base classes.
================
*/
// FUNCTION: STBC 0x0040b460
void SetObjectTable::RemoveObject( BaseObjectClass *object, SetClass *set ) {
	object->RemoveFromSet( set );
}

/*
================
SetObjectTable::Remove

Takes the object out of the list of the type.
================
*/
// FUNCTION: STBC 0x0040b480
void SetObjectTable::Remove( BaseObjectClass *object, int type ) {
	SetObjectTypeList *list = lists.GetItem( type );
	if ( list != NULL ) {
		list->objects.Remove( object );
	}
}
