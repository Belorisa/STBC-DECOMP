/*
===============================================================================

	ObjectGroupWithInfo.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ObjectGroupWithInfo.h"
#include "PyEmbed.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0059f570 _$E580
// FUNCTION: STBC 0x0059f590 _$E579

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0059f0b0 _$E36
// FUNCTION: STBC 0x0059f0c0 _$E33
// FUNCTION: STBC 0x0059f0d0 _$E35
// FUNCTION: STBC 0x0059f0e0 _$E34
// FUNCTION: STBC 0x0059f0f0 _$E42
// FUNCTION: STBC 0x0059f100 _$E39
// FUNCTION: STBC 0x0059f110 _$E41
// FUNCTION: STBC 0x0059f120 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0059f130 _$E87
// FUNCTION: STBC 0x0059f140 _$E86
// FUNCTION: STBC 0x0059f150 _$E91
// FUNCTION: STBC 0x0059f160 _$E90
// FUNCTION: STBC 0x0059f170 _$E111
// FUNCTION: STBC 0x0059f180 _$E110
// FUNCTION: STBC 0x0059f190 _$E115
// FUNCTION: STBC 0x0059f1a0 _$E114
// FUNCTION: STBC 0x0059f1b0 _$E119
// FUNCTION: STBC 0x0059f1c0 _$E118
// FUNCTION: STBC 0x0059f1d0 _$E123
// FUNCTION: STBC 0x0059f1e0 _$E122
// FUNCTION: STBC 0x0059f1f0 _$E129
// FUNCTION: STBC 0x0059f200 _$E128
// FUNCTION: STBC 0x0059f210 _$E140
// FUNCTION: STBC 0x0059f220 _$E139
// FUNCTION: STBC 0x0059f230 _$E154
// FUNCTION: STBC 0x0059f240 _$E153
// FUNCTION: STBC 0x0059f250 _$E159
// FUNCTION: STBC 0x0059f260 _$E158
// FUNCTION: STBC 0x0059f270 _$E168
// FUNCTION: STBC 0x0059f280 _$E167
// FUNCTION: STBC 0x0059f290 _$E172
// FUNCTION: STBC 0x0059f2a0 _$E171
// FUNCTION: STBC 0x0059f2b0 _$E179
// FUNCTION: STBC 0x0059f2c0 _$E178
// FUNCTION: STBC 0x0059f2d0 _$E186
// FUNCTION: STBC 0x0059f2e0 _$E185
// FUNCTION: STBC 0x0059f2f0 _$E196
// FUNCTION: STBC 0x0059f300 _$E195
// FUNCTION: STBC 0x0059f310 _$E200
// FUNCTION: STBC 0x0059f320 _$E199
// FUNCTION: STBC 0x0059f330 _$E205
// FUNCTION: STBC 0x0059f340 _$E204
// FUNCTION: STBC 0x0059f350 _$E210
// FUNCTION: STBC 0x0059f360 _$E209
// FUNCTION: STBC 0x0059f370 _$E219
// FUNCTION: STBC 0x0059f380 _$E218
// FUNCTION: STBC 0x0059f390 _$E223
// FUNCTION: STBC 0x0059f3a0 _$E222
// FUNCTION: STBC 0x0059f3b0 _$E230
// FUNCTION: STBC 0x0059f3c0 _$E229
// FUNCTION: STBC 0x0059f3d0 _$E234
// FUNCTION: STBC 0x0059f3e0 _$E233
// FUNCTION: STBC 0x0059f3f0 _$E240
// FUNCTION: STBC 0x0059f400 _$E239
// FUNCTION: STBC 0x0059f410 _$E244
// FUNCTION: STBC 0x0059f420 _$E243
// FUNCTION: STBC 0x0059f430 _$E248
// FUNCTION: STBC 0x0059f440 _$E247
// FUNCTION: STBC 0x0059f450 _$E252
// FUNCTION: STBC 0x0059f460 _$E251
// FUNCTION: STBC 0x0059f470 _$E256
// FUNCTION: STBC 0x0059f480 _$E255
// FUNCTION: STBC 0x0059f490 _$E260
// FUNCTION: STBC 0x0059f4a0 _$E259
// FUNCTION: STBC 0x0059f4b0 _$E264
// FUNCTION: STBC 0x0059f4c0 _$E263
// FUNCTION: STBC 0x0059f4d0 _$E268
// FUNCTION: STBC 0x0059f4e0 _$E267
// FUNCTION: STBC 0x0059f4f0 _$E272
// FUNCTION: STBC 0x0059f500 _$E271
// FUNCTION: STBC 0x0059f510 _$E276
// FUNCTION: STBC 0x0059f520 _$E275
// FUNCTION: STBC 0x0059f530 _$E281
// FUNCTION: STBC 0x0059f540 _$E280
// FUNCTION: STBC 0x0059f550 _$E286
// FUNCTION: STBC 0x0059f560 _$E285
// FUNCTION: STBC 0x0059f5a0 _$E290
// FUNCTION: STBC 0x0059f5b0 _$E289
// FUNCTION: STBC 0x0059f5c0 _$E295
// FUNCTION: STBC 0x0059f5d0 _$E294
// FUNCTION: STBC 0x0059f5e0 _$E299
// FUNCTION: STBC 0x0059f5f0 _$E298
// FUNCTION: STBC 0x0059f600 _$E303
// FUNCTION: STBC 0x0059f610 _$E302
// FUNCTION: STBC 0x0059f620 _$E307
// FUNCTION: STBC 0x0059f630 _$E306
// FUNCTION: STBC 0x0059f640 _$E311
// FUNCTION: STBC 0x0059f650 _$E310
// FUNCTION: STBC 0x0059f660 _$E316
// FUNCTION: STBC 0x0059f670 _$E315
// FUNCTION: STBC 0x0059f680 _$E320
// FUNCTION: STBC 0x0059f690 _$E319
// FUNCTION: STBC 0x0059f6a0 _$E324
// FUNCTION: STBC 0x0059f6b0 _$E323
// FUNCTION: STBC 0x0059f6c0 _$E328
// FUNCTION: STBC 0x0059f6d0 _$E327
// FUNCTION: STBC 0x0059f6e0 _$E334
// FUNCTION: STBC 0x0059f6f0 _$E333
// FUNCTION: STBC 0x0059f700 _$E339
// FUNCTION: STBC 0x0059f710 _$E338
// FUNCTION: STBC 0x0059f720 _$E344
// FUNCTION: STBC 0x0059f730 _$E343
// FUNCTION: STBC 0x0059f740 _$E348
// FUNCTION: STBC 0x0059f750 _$E347
// FUNCTION: STBC 0x0059f760 _$E353
// FUNCTION: STBC 0x0059f770 _$E352
// FUNCTION: STBC 0x0059f780 _$E357
// FUNCTION: STBC 0x0059f790 _$E356
// FUNCTION: STBC 0x0059f7a0 _$E361
// FUNCTION: STBC 0x0059f7b0 _$E360
// FUNCTION: STBC 0x0059f7c0 _$E366
// FUNCTION: STBC 0x0059f7d0 _$E365
// FUNCTION: STBC 0x0059f7e0 _$E370
// FUNCTION: STBC 0x0059f7f0 _$E369
// FUNCTION: STBC 0x0059f800 _$E375
// FUNCTION: STBC 0x0059f810 _$E374
// FUNCTION: STBC 0x0059f820 _$E379
// FUNCTION: STBC 0x0059f830 _$E378
// FUNCTION: STBC 0x0059f840 _$E383
// FUNCTION: STBC 0x0059f850 _$E382
// FUNCTION: STBC 0x0059f860 _$E388
// FUNCTION: STBC 0x0059f870 _$E387
// FUNCTION: STBC 0x0059f880 _$E393
// FUNCTION: STBC 0x0059f890 _$E392
// FUNCTION: STBC 0x0059f8a0 _$E397
// FUNCTION: STBC 0x0059f8b0 _$E396
// FUNCTION: STBC 0x0059f8c0 _$E401
// FUNCTION: STBC 0x0059f8d0 _$E400
// FUNCTION: STBC 0x0059f8e0 _$E406
// FUNCTION: STBC 0x0059f8f0 _$E405
// FUNCTION: STBC 0x0059f900 _$E410
// FUNCTION: STBC 0x0059f910 _$E409
// FUNCTION: STBC 0x0059f920 _$E414
// FUNCTION: STBC 0x0059f930 _$E413
// FUNCTION: STBC 0x0059f940 _$E418
// FUNCTION: STBC 0x0059f950 _$E417
// FUNCTION: STBC 0x0059f960 _$E422
// FUNCTION: STBC 0x0059f970 _$E421
// FUNCTION: STBC 0x0059f980 _$E431
// FUNCTION: STBC 0x0059f990 _$E430
// FUNCTION: STBC 0x0059f9a0 _$E436
// FUNCTION: STBC 0x0059f9b0 _$E435
// FUNCTION: STBC 0x0059f9c0 _$E440
// FUNCTION: STBC 0x0059f9d0 _$E439
// FUNCTION: STBC 0x0059f9e0 _$E445
// FUNCTION: STBC 0x0059f9f0 _$E444
// FUNCTION: STBC 0x0059fa00 _$E450
// FUNCTION: STBC 0x0059fa10 _$E449
// FUNCTION: STBC 0x0059fa20 _$E520
// FUNCTION: STBC 0x0059fa30 _$E519
// FUNCTION: STBC 0x0059fa40 _$E525
// FUNCTION: STBC 0x0059fa50 _$E524
// FUNCTION: STBC 0x0059fa60 _$E529
// FUNCTION: STBC 0x0059fa70 _$E528

/*
================
ObjectGroupWithInfo::Cast

The object as an ObjectGroupWithInfo; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0059e860
ObjectGroupWithInfo *ObjectGroupWithInfo::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_OBJECT_GROUP_WITH_INFO ) ) {
		return (ObjectGroupWithInfo *)object;
	}
	return NULL;
}

/*
================
ObjectGroupWithInfo::ObjectGroupWithInfo
================
*/
// FUNCTION: STBC 0x0059e890 ??0ObjectGroupWithInfo@@QAE@XZ
ObjectGroupWithInfo::ObjectGroupWithInfo( void ) {
}

/*
================
ObjectGroupWithInfo::~ObjectGroupWithInfo

Releases the object of each name and empties the map.
================
*/
// FUNCTION: STBC 0x0059e920
ObjectGroupWithInfo::~ObjectGroupWithInfo( void ) {
	NiTMapIterator pos = info.GetFirstPos();
	while ( pos ) {
		const char *name;
		PyObject *object;
		info.GetNext( pos, name, object );
		Py_DECREF( object );
	}
	info.RemoveAll();
}

/*
================
ObjectGroupWithInfo::AddNameAndInfo
================
*/
// FUNCTION: STBC 0x0059ead0
void ObjectGroupWithInfo::AddNameAndInfo( char *name, PyObject *object ) {
	AddName( name );
	SetInfoForName( name, object );
}

/*
================
ObjectGroupWithInfo_AddNameAndInfo

The Python method ObjectGroupWithInfo.AddNameAndInfo.
================
*/
// FUNCTION: STBC 0x0059eaf0
PyObject *ObjectGroupWithInfo_AddNameAndInfo( PyObject *self, PyObject *args ) {
	PyObject *instance = NULL;
	char *name = NULL;
	PyObject *object = NULL;
	if ( PyArg_ParseTuple( args, "OsO", &instance, &name, &object ) != -1 ) {
		ObjectGroupWithInfo *group = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&group, "ObjectGroupWithInfo" );
		if ( group != NULL ) {
			group->AddNameAndInfo( name, object );
		}
	}
	Py_INCREF( Py_None );
	return Py_None;
}

/*
================
ObjectGroupWithInfo::RemoveName

Takes the name out of the group; its object is released with it.
================
*/
// FUNCTION: STBC 0x0059eb70
bool ObjectGroupWithInfo::RemoveName( char *name ) {
	bool removed = ObjectGroup::RemoveName( name );
	if ( removed ) {
		PyObject *object;
		if ( info.GetAt( name, object ) ) {
			Py_DECREF( object );
			info.RemoveAt( name );
		}
	}
	return removed;
}

/*
================
ObjectGroupWithInfo::SetInfoForName

Keeps the object for a name of the group, holding a reference to it and
releasing the object it replaces; a name outside the group is ignored.
================
*/
// FUNCTION: STBC 0x0059ec70
void ObjectGroupWithInfo::SetInfoForName( char *name, PyObject *object ) {
	if ( IsNameInGroup( name ) ) {
		PyObject *old;
		if ( info.GetAt( name, old ) ) {
			Py_DECREF( old );
		}
		Py_INCREF( object );
		info.SetAt( name, object );
	}
}

/*
================
ObjectGroupWithInfo_SetInfoForName

The Python method ObjectGroupWithInfo.SetInfoForName.
================
*/
// FUNCTION: STBC 0x0059ed60
PyObject *ObjectGroupWithInfo_SetInfoForName( PyObject *self, PyObject *args ) {
	PyObject *instance = NULL;
	char *name = NULL;
	PyObject *object = NULL;
	if ( PyArg_ParseTuple( args, "OsO", &instance, &name, &object ) != -1 ) {
		ObjectGroupWithInfo *group = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&group, "ObjectGroupWithInfo" );
		if ( group != NULL ) {
			group->SetInfoForName( name, object );
		}
	}
	Py_INCREF( Py_None );
	return Py_None;
}

/*
================
ObjectGroupWithInfo::GetInfo
================
*/
// FUNCTION: STBC 0x0059ede0
PyObject *ObjectGroupWithInfo::GetInfo( char *name ) {
	if ( name == NULL ) {
		return NULL;
	}
	PyObject *object = NULL;
	info.GetAt( name, object );
	return object;
}

/*
================
ObjectGroupWithInfo_GetInfo

The Python method ObjectGroupWithInfo.GetInfo: a KeyError for a name
outside the group.
================
*/
// FUNCTION: STBC 0x0059ee40
PyObject *ObjectGroupWithInfo_GetInfo( PyObject *self, PyObject *args ) {
	PyObject *result = Py_None;
	PyObject *instance = NULL;
	char *name = NULL;
	if ( PyArg_ParseTuple( args, "Os", &instance, &name ) != -1 ) {
		ObjectGroupWithInfo *group = NULL;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&group, "ObjectGroupWithInfo" );
		if ( group != NULL ) {
			if ( group->IsNameInGroup( name ) ) {
				result = group->GetInfo( name );
			} else {
				result = NULL;
				PyErr_SetString( PyExc_KeyError, "Name is not in the group." );
			}
		}
	}
	Py_XINCREF( result );
	return result;
}

/*
================
ObjectGroupWithInfo::Serialize

The group, then the count of names with an object and each name with its
pickled object.
================
*/
// FUNCTION: STBC 0x0059eef0
bool ObjectGroupWithInfo::Serialize( TGStream *stream ) {
	if ( !ObjectGroup::Serialize( stream ) ) {
		return false;
	}

	stream->WriteInt( info.GetCount() );
	NiTMapIterator pos = info.GetFirstPos();
	while ( pos ) {
		const char *name;
		PyObject *object;
		info.GetNext( pos, name, object );
		stream->WriteAllocatedString( (char *)name );
		if ( !PyEmbed::SerializePython( object, stream, 0 ) ) {
			return false;
		}
	}
	return true;
}

/*
================
ObjectGroupWithInfo::UnSerialize
================
*/
// FUNCTION: STBC 0x0059efb0
bool ObjectGroupWithInfo::UnSerialize( TGStream *stream ) {
	if ( !ObjectGroup::UnSerialize( stream ) ) {
		return false;
	}

	int count = stream->ReadInt();
	for ( int i = count - 1; i >= 0; i-- ) {
		char *name = stream->ReadAllocatedString( -1 );
		PyObject *object = PyEmbed::UnserializePython( stream, 0 );
		if ( name == NULL || object == NULL ) {
			return false;
		}
		info.SetAt( name, object );
		delete [] name;
	}
	return true;
}
// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x0059e810 _$E569
// FUNCTION: STBC 0x0059e820 _$E565
// FUNCTION: STBC 0x0059e830 _$E568
// FUNCTION: STBC 0x0059e840 _$E566
// DATA: STBC 0x0098e0e0
TGEventHandlerTable ObjectGroupWithInfo::classHandlers;
