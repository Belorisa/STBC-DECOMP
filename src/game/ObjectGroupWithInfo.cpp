/*
===============================================================================

	ObjectGroupWithInfo.cpp

===============================================================================
*/

#include <iostream>
#include "ObjectGroupWithInfo.h"
#include "TGEventHandlerTable.h"
#include "PyEmbed.h"
#include "TGStream.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0059f570 _$E474
// FUNCTION: STBC 0x0059f590 _$E473

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0059f0b0 _$E32
// FUNCTION: STBC 0x0059f0c0 _$E29
// FUNCTION: STBC 0x0059f0d0 _$E31
// FUNCTION: STBC 0x0059f0e0 _$E30
// FUNCTION: STBC 0x0059f0f0 _$E38
// FUNCTION: STBC 0x0059f100 _$E35
// FUNCTION: STBC 0x0059f110 _$E37
// FUNCTION: STBC 0x0059f120 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0059f130 _$E99
// FUNCTION: STBC 0x0059f140 _$E98
// FUNCTION: STBC 0x0059f150 _$E103
// FUNCTION: STBC 0x0059f160 _$E102
// FUNCTION: STBC 0x0059f170 _$E107
// FUNCTION: STBC 0x0059f180 _$E106
// FUNCTION: STBC 0x0059f190 _$E111
// FUNCTION: STBC 0x0059f1a0 _$E110
// FUNCTION: STBC 0x0059f1b0 _$E115
// FUNCTION: STBC 0x0059f1c0 _$E114
// FUNCTION: STBC 0x0059f1d0 _$E119
// FUNCTION: STBC 0x0059f1e0 _$E118
// FUNCTION: STBC 0x0059f1f0 _$E141
// FUNCTION: STBC 0x0059f200 _$E140
// FUNCTION: STBC 0x0059f210 _$E148
// FUNCTION: STBC 0x0059f220 _$E147
// FUNCTION: STBC 0x0059f230 _$E161
// FUNCTION: STBC 0x0059f240 _$E160
// FUNCTION: STBC 0x0059f250 _$E166
// FUNCTION: STBC 0x0059f260 _$E165
// FUNCTION: STBC 0x0059f270 _$E173
// FUNCTION: STBC 0x0059f280 _$E172
// FUNCTION: STBC 0x0059f290 _$E177
// FUNCTION: STBC 0x0059f2a0 _$E176
// FUNCTION: STBC 0x0059f2b0 _$E181
// FUNCTION: STBC 0x0059f2c0 _$E180
// FUNCTION: STBC 0x0059f2d0 _$E188
// FUNCTION: STBC 0x0059f2e0 _$E187
// FUNCTION: STBC 0x0059f2f0 _$E198
// FUNCTION: STBC 0x0059f300 _$E197
// FUNCTION: STBC 0x0059f310 _$E202
// FUNCTION: STBC 0x0059f320 _$E201
// FUNCTION: STBC 0x0059f330 _$E207
// FUNCTION: STBC 0x0059f340 _$E206
// FUNCTION: STBC 0x0059f350 _$E219
// FUNCTION: STBC 0x0059f360 _$E218
// FUNCTION: STBC 0x0059f370 _$E223
// FUNCTION: STBC 0x0059f380 _$E222
// FUNCTION: STBC 0x0059f390 _$E227
// FUNCTION: STBC 0x0059f3a0 _$E226
// FUNCTION: STBC 0x0059f3b0 _$E234
// FUNCTION: STBC 0x0059f3c0 _$E233
// FUNCTION: STBC 0x0059f3d0 _$E238
// FUNCTION: STBC 0x0059f3e0 _$E237
// FUNCTION: STBC 0x0059f3f0 _$E244
// FUNCTION: STBC 0x0059f400 _$E243
// FUNCTION: STBC 0x0059f410 _$E248
// FUNCTION: STBC 0x0059f420 _$E247
// FUNCTION: STBC 0x0059f430 _$E252
// FUNCTION: STBC 0x0059f440 _$E251
// FUNCTION: STBC 0x0059f450 _$E256
// FUNCTION: STBC 0x0059f460 _$E255
// FUNCTION: STBC 0x0059f470 _$E260
// FUNCTION: STBC 0x0059f480 _$E259
// FUNCTION: STBC 0x0059f490 _$E264
// FUNCTION: STBC 0x0059f4a0 _$E263
// FUNCTION: STBC 0x0059f4b0 _$E268
// FUNCTION: STBC 0x0059f4c0 _$E267
// FUNCTION: STBC 0x0059f4d0 _$E272
// FUNCTION: STBC 0x0059f4e0 _$E271
// FUNCTION: STBC 0x0059f4f0 _$E276
// FUNCTION: STBC 0x0059f500 _$E275
// FUNCTION: STBC 0x0059f510 _$E280
// FUNCTION: STBC 0x0059f520 _$E279
// FUNCTION: STBC 0x0059f530 _$E284
// FUNCTION: STBC 0x0059f540 _$E283
// FUNCTION: STBC 0x0059f550 _$E289
// FUNCTION: STBC 0x0059f560 _$E288
// FUNCTION: STBC 0x0059f5a0 _$E293
// FUNCTION: STBC 0x0059f5b0 _$E292
// FUNCTION: STBC 0x0059f5c0 _$E298
// FUNCTION: STBC 0x0059f5d0 _$E297
// FUNCTION: STBC 0x0059f5e0 _$E302
// FUNCTION: STBC 0x0059f5f0 _$E301
// FUNCTION: STBC 0x0059f600 _$E306
// FUNCTION: STBC 0x0059f610 _$E305
// FUNCTION: STBC 0x0059f620 _$E310
// FUNCTION: STBC 0x0059f630 _$E309
// FUNCTION: STBC 0x0059f640 _$E314
// FUNCTION: STBC 0x0059f650 _$E313
// FUNCTION: STBC 0x0059f660 _$E319
// FUNCTION: STBC 0x0059f670 _$E318
// FUNCTION: STBC 0x0059f680 _$E323
// FUNCTION: STBC 0x0059f690 _$E322
// FUNCTION: STBC 0x0059f6a0 _$E327
// FUNCTION: STBC 0x0059f6b0 _$E326
// FUNCTION: STBC 0x0059f6c0 _$E331
// FUNCTION: STBC 0x0059f6d0 _$E330
// FUNCTION: STBC 0x0059f6e0 _$E337
// FUNCTION: STBC 0x0059f6f0 _$E336
// FUNCTION: STBC 0x0059f700 _$E342
// FUNCTION: STBC 0x0059f710 _$E341
// FUNCTION: STBC 0x0059f720 _$E347
// FUNCTION: STBC 0x0059f730 _$E346
// FUNCTION: STBC 0x0059f740 _$E351
// FUNCTION: STBC 0x0059f750 _$E350
// FUNCTION: STBC 0x0059f760 _$E356
// FUNCTION: STBC 0x0059f770 _$E355
// FUNCTION: STBC 0x0059f780 _$E360
// FUNCTION: STBC 0x0059f790 _$E359
// FUNCTION: STBC 0x0059f7a0 _$E364
// FUNCTION: STBC 0x0059f7b0 _$E363
// FUNCTION: STBC 0x0059f7c0 _$E369
// FUNCTION: STBC 0x0059f7d0 _$E368
// FUNCTION: STBC 0x0059f7e0 _$E373
// FUNCTION: STBC 0x0059f7f0 _$E372
// FUNCTION: STBC 0x0059f800 _$E378
// FUNCTION: STBC 0x0059f810 _$E377
// FUNCTION: STBC 0x0059f820 _$E382
// FUNCTION: STBC 0x0059f830 _$E381
// FUNCTION: STBC 0x0059f840 _$E386
// FUNCTION: STBC 0x0059f850 _$E385
// FUNCTION: STBC 0x0059f860 _$E391
// FUNCTION: STBC 0x0059f870 _$E390
// FUNCTION: STBC 0x0059f880 _$E396
// FUNCTION: STBC 0x0059f890 _$E395
// FUNCTION: STBC 0x0059f8a0 _$E400
// FUNCTION: STBC 0x0059f8b0 _$E399
// FUNCTION: STBC 0x0059f8c0 _$E404
// FUNCTION: STBC 0x0059f8d0 _$E403
// FUNCTION: STBC 0x0059f8e0 _$E408
// FUNCTION: STBC 0x0059f8f0 _$E407
// FUNCTION: STBC 0x0059f900 _$E412
// FUNCTION: STBC 0x0059f910 _$E411
// FUNCTION: STBC 0x0059f920 _$E416
// FUNCTION: STBC 0x0059f930 _$E415
// FUNCTION: STBC 0x0059f940 _$E420
// FUNCTION: STBC 0x0059f950 _$E419
// FUNCTION: STBC 0x0059f960 _$E424
// FUNCTION: STBC 0x0059f970 _$E423
// FUNCTION: STBC 0x0059f980 _$E428
// FUNCTION: STBC 0x0059f990 _$E427
// FUNCTION: STBC 0x0059f9a0 _$E433
// FUNCTION: STBC 0x0059f9b0 _$E432
// FUNCTION: STBC 0x0059f9c0 _$E437
// FUNCTION: STBC 0x0059f9d0 _$E436
// FUNCTION: STBC 0x0059f9e0 _$E442
// FUNCTION: STBC 0x0059f9f0 _$E441
// FUNCTION: STBC 0x0059fa00 _$E447
// FUNCTION: STBC 0x0059fa10 _$E446
// FUNCTION: STBC 0x0059fa20 _$E451
// FUNCTION: STBC 0x0059fa30 _$E450
// FUNCTION: STBC 0x0059fa40 _$E456
// FUNCTION: STBC 0x0059fa50 _$E455
// FUNCTION: STBC 0x0059fa60 _$E460
// FUNCTION: STBC 0x0059fa70 _$E459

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
// FUNCTION: STBC 0x0059e810 _$E466
// FUNCTION: STBC 0x0059e820 _$E462
// FUNCTION: STBC 0x0059e830 _$E465
// FUNCTION: STBC 0x0059e840 _$E463
// DATA: STBC 0x0098e0e0
TGEventHandlerTable ObjectGroupWithInfo::classHandlers;

