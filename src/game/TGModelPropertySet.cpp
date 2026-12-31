/*
===============================================================================

	TGModelPropertySet.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGModelPropertySet.h"
#include "TGModelProperty.h"
#include "TGModelPropertyInstance.h"
#include "TGStream.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006ebd60 _$E456
// FUNCTION: STBC 0x006ebd80 _$E455

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ebb40 _$E36
// FUNCTION: STBC 0x006ebb50 _$E33
// FUNCTION: STBC 0x006ebb60 _$E35
// FUNCTION: STBC 0x006ebb70 _$E34
// FUNCTION: STBC 0x006ebb80 _$E42
// FUNCTION: STBC 0x006ebb90 _$E39
// FUNCTION: STBC 0x006ebba0 _$E41
// FUNCTION: STBC 0x006ebbb0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ebbc0 _$E83
// FUNCTION: STBC 0x006ebbd0 _$E82
// FUNCTION: STBC 0x006ebbe0 _$E87
// FUNCTION: STBC 0x006ebbf0 _$E86
// FUNCTION: STBC 0x006ebc00 _$E107
// FUNCTION: STBC 0x006ebc10 _$E106
// FUNCTION: STBC 0x006ebc20 _$E111
// FUNCTION: STBC 0x006ebc30 _$E110
// FUNCTION: STBC 0x006ebc40 _$E115
// FUNCTION: STBC 0x006ebc50 _$E114
// FUNCTION: STBC 0x006ebc60 _$E119
// FUNCTION: STBC 0x006ebc70 _$E118
// FUNCTION: STBC 0x006ebc80 _$E125
// FUNCTION: STBC 0x006ebc90 _$E124
// FUNCTION: STBC 0x006ebd90 _$E136
// FUNCTION: STBC 0x006ebda0 _$E135
// FUNCTION: STBC 0x006ebdb0 _$E150
// FUNCTION: STBC 0x006ebdc0 _$E149
// FUNCTION: STBC 0x006ebdd0 _$E155
// FUNCTION: STBC 0x006ebde0 _$E154
// FUNCTION: STBC 0x006ebdf0 _$E164
// FUNCTION: STBC 0x006ebe00 _$E163
// FUNCTION: STBC 0x006ebe10 _$E168
// FUNCTION: STBC 0x006ebe20 _$E167
// FUNCTION: STBC 0x006ebe30 _$E175
// FUNCTION: STBC 0x006ebe40 _$E174
// FUNCTION: STBC 0x006ebe50 _$E182
// FUNCTION: STBC 0x006ebe60 _$E181
// FUNCTION: STBC 0x006ebe70 _$E192
// FUNCTION: STBC 0x006ebe80 _$E191
// FUNCTION: STBC 0x006ebe90 _$E196
// FUNCTION: STBC 0x006ebea0 _$E195
// FUNCTION: STBC 0x006ebeb0 _$E201
// FUNCTION: STBC 0x006ebec0 _$E200
// FUNCTION: STBC 0x006ebed0 _$E206
// FUNCTION: STBC 0x006ebee0 _$E205
// FUNCTION: STBC 0x006ebef0 _$E215
// FUNCTION: STBC 0x006ebf00 _$E214
// FUNCTION: STBC 0x006ebf10 _$E219
// FUNCTION: STBC 0x006ebf20 _$E218
// FUNCTION: STBC 0x006ebf30 _$E226
// FUNCTION: STBC 0x006ebf40 _$E225
// FUNCTION: STBC 0x006ebf50 _$E230
// FUNCTION: STBC 0x006ebf60 _$E229
// FUNCTION: STBC 0x006ebf70 _$E236
// FUNCTION: STBC 0x006ebf80 _$E235
// FUNCTION: STBC 0x006ebf90 _$E240
// FUNCTION: STBC 0x006ebfa0 _$E239
// FUNCTION: STBC 0x006ebfb0 _$E244
// FUNCTION: STBC 0x006ebfc0 _$E243
// FUNCTION: STBC 0x006ebfd0 _$E248
// FUNCTION: STBC 0x006ebfe0 _$E247
// FUNCTION: STBC 0x006ebff0 _$E252
// FUNCTION: STBC 0x006ec000 _$E251
// FUNCTION: STBC 0x006ec010 _$E256
// FUNCTION: STBC 0x006ec020 _$E255
// FUNCTION: STBC 0x006ec030 _$E260
// FUNCTION: STBC 0x006ec040 _$E259
// FUNCTION: STBC 0x006ec050 _$E264
// FUNCTION: STBC 0x006ec060 _$E263
// FUNCTION: STBC 0x006ec070 _$E268
// FUNCTION: STBC 0x006ec080 _$E267
// FUNCTION: STBC 0x006ec090 _$E272
// FUNCTION: STBC 0x006ec0a0 _$E271
// FUNCTION: STBC 0x006ec0b0 _$E277
// FUNCTION: STBC 0x006ec0c0 _$E276
// FUNCTION: STBC 0x006ec0d0 _$E282
// FUNCTION: STBC 0x006ec0e0 _$E281
// FUNCTION: STBC 0x006ec0f0 _$E286
// FUNCTION: STBC 0x006ec100 _$E285
// FUNCTION: STBC 0x006ec110 _$E291
// FUNCTION: STBC 0x006ec120 _$E290
// FUNCTION: STBC 0x006ec130 _$E295
// FUNCTION: STBC 0x006ec140 _$E294
// FUNCTION: STBC 0x006ec150 _$E299
// FUNCTION: STBC 0x006ec160 _$E298
// FUNCTION: STBC 0x006ec170 _$E303
// FUNCTION: STBC 0x006ec180 _$E302
// FUNCTION: STBC 0x006ec190 _$E307
// FUNCTION: STBC 0x006ec1a0 _$E306
// FUNCTION: STBC 0x006ec1b0 _$E312
// FUNCTION: STBC 0x006ec1c0 _$E311
// FUNCTION: STBC 0x006ec1d0 _$E316
// FUNCTION: STBC 0x006ec1e0 _$E315
// FUNCTION: STBC 0x006ec1f0 _$E320
// FUNCTION: STBC 0x006ec200 _$E319
// FUNCTION: STBC 0x006ec210 _$E324
// FUNCTION: STBC 0x006ec220 _$E323
// FUNCTION: STBC 0x006ec230 _$E330
// FUNCTION: STBC 0x006ec240 _$E329
// FUNCTION: STBC 0x006ec250 _$E335
// FUNCTION: STBC 0x006ec260 _$E334
// FUNCTION: STBC 0x006ec270 _$E340
// FUNCTION: STBC 0x006ec280 _$E339
// FUNCTION: STBC 0x006ec290 _$E344
// FUNCTION: STBC 0x006ec2a0 _$E343
// FUNCTION: STBC 0x006ec2b0 _$E349
// FUNCTION: STBC 0x006ec2c0 _$E348
// FUNCTION: STBC 0x006ec2d0 _$E353
// FUNCTION: STBC 0x006ec2e0 _$E352
// FUNCTION: STBC 0x006ec2f0 _$E357
// FUNCTION: STBC 0x006ec300 _$E356
// FUNCTION: STBC 0x006ec310 _$E362
// FUNCTION: STBC 0x006ec320 _$E361
// FUNCTION: STBC 0x006ec330 _$E366
// FUNCTION: STBC 0x006ec340 _$E365
// FUNCTION: STBC 0x006ec350 _$E371
// FUNCTION: STBC 0x006ec360 _$E370
// FUNCTION: STBC 0x006ec370 _$E375
// FUNCTION: STBC 0x006ec380 _$E374
// FUNCTION: STBC 0x006ec390 _$E379
// FUNCTION: STBC 0x006ec3a0 _$E378
// FUNCTION: STBC 0x006ec3b0 _$E384
// FUNCTION: STBC 0x006ec3c0 _$E383
// FUNCTION: STBC 0x006ec3d0 _$E389
// FUNCTION: STBC 0x006ec3e0 _$E388
// FUNCTION: STBC 0x006ec3f0 _$E393
// FUNCTION: STBC 0x006ec400 _$E392
// FUNCTION: STBC 0x006ec410 _$E397
// FUNCTION: STBC 0x006ec420 _$E396
// FUNCTION: STBC 0x006ec430 _$E402
// FUNCTION: STBC 0x006ec440 _$E401
// FUNCTION: STBC 0x006ec450 _$E406
// FUNCTION: STBC 0x006ec460 _$E405
// FUNCTION: STBC 0x006ec470 _$E410
// FUNCTION: STBC 0x006ec480 _$E409
// FUNCTION: STBC 0x006ec490 _$E414
// FUNCTION: STBC 0x006ec4a0 _$E413
// FUNCTION: STBC 0x006ec4b0 _$E418
// FUNCTION: STBC 0x006ec4c0 _$E417
// FUNCTION: STBC 0x006ec4d0 _$E427
// FUNCTION: STBC 0x006ec4e0 _$E426
// FUNCTION: STBC 0x006ec4f0 _$E432
// FUNCTION: STBC 0x006ec500 _$E431
// FUNCTION: STBC 0x006ec510 _$E436
// FUNCTION: STBC 0x006ec520 _$E435
// FUNCTION: STBC 0x006ec530 _$E441
// FUNCTION: STBC 0x006ec540 _$E440
// FUNCTION: STBC 0x006ec550 _$E446
// FUNCTION: STBC 0x006ec560 _$E445

/*
================
TGModelPropertySet::TGModelPropertySet
================
*/
// FUNCTION: STBC 0x006eb040 ??0TGModelPropertySet@@QAE@J@Z
TGModelPropertySet::TGModelPropertySet( long id ) : TGObject( id ) {
	lists = new NiTList<TGNamedModelPropertyList *>( 2 );
}

/*
================
TGModelPropertySet::~TGModelPropertySet

Deletes the lists with their instances.
================
*/
// FUNCTION: STBC 0x006eb0d0
TGModelPropertySet::~TGModelPropertySet( void ) {
	NiTListIterator pos = lists->GetHeadPos();
	while ( pos ) {
		TGNamedModelPropertyList *list = lists->GetNext( pos );
		if ( list != NULL ) {
			NiTListIterator instancePos = list->GetHeadPos();
			while ( instancePos ) {
				delete list->GetNext( instancePos );
			}
			list->RemoveAll();
			delete list;
		}
	}
	lists->RemoveAll();
	delete lists;
}

/*
================
TGModelPropertySet::AddToSet

Places a copy of the property in the list of the name, which is made when
there is none; an instance already made from a property of the same name
takes the new one instead.
================
*/
// FUNCTION: STBC 0x006eb220 ?AddToSet@TGModelPropertySet@@QAE_NPADPAVTGModelProperty@@@Z
bool TGModelPropertySet::AddToSet( char *name, TGModelProperty *property ) {
	TGNamedModelPropertyList *list = (TGNamedModelPropertyList *)GetPropertyList( name );
	if ( list == NULL ) {
		list = new TGNamedModelPropertyList;
		list->SetName( name );
		lists->AddTail( list );
	}

	TGString propertyName = property->GetName();
	bool found = false;
	NiTListIterator pos = list->GetHeadPos();
	while ( pos != NULL && !found ) {
		TGModelPropertyInstance *instance = list->GetNext( pos );
		if ( instance->GetOriginalTemplate()->GetName().Compare( &propertyName, true ) == 0 ) {
			instance->SetProperty( property->Duplicate() );
			instance->SetOriginalTemplate( property );
			found = true;
		}
	}

	if ( !found ) {
		list->AddTail( new TGModelPropertyInstance( property, name ) );
	}
	return true;
}

/*
================
TGModelPropertySet::GetLists
================
*/
// FUNCTION: STBC 0x006eb4e0
NiTList<TGNamedModelPropertyList *> *TGModelPropertySet::GetLists( void ) {
	return lists;
}

/*
================
TGModelPropertySet::GetPropertyList

The list of the name; NULL when there is none.
================
*/
// FUNCTION: STBC 0x006eb4f0
TGModelPropertyList *TGModelPropertySet::GetPropertyList( char *name ) {
	NiTListIterator pos = lists->GetHeadPos();
	while ( pos ) {
		TGNamedModelPropertyList *list = lists->GetNext( pos );
		if ( strcmp( list->GetName(), name ) == 0 ) {
			return list;
		}
	}
	return NULL;
}

/*
================
TGModelPropertySet::Create
================
*/
// FUNCTION: STBC 0x006eb560 ?Create@TGModelPropertySet@@SAPAV1@J@Z
TGModelPropertySet *TGModelPropertySet::Create( long id ) {
	return new TGModelPropertySet( id );
}

/*
================
TGModelPropertySet::GetPropertiesByType

A new list of the instances, from every list, whose property is of the
type; the caller frees it.
================
*/
// FUNCTION: STBC 0x006eb590
TGModelPropertyList *TGModelPropertySet::GetPropertiesByType( int type ) {
	NiTListIterator pos = lists->GetHeadPos();
	TGModelPropertyList *result = new TGModelPropertyList;
	while ( pos ) {
		TGNamedModelPropertyList *list = lists->GetNext( pos );
		if ( list != NULL ) {
			NiTListIterator instancePos = list->GetHeadPos();
			while ( instancePos ) {
				TGModelPropertyInstance *instance = list->GetNext( instancePos );
				if ( instance->GetProperty()->IsTypeOf( type ) ) {
					result->AddTail( instance );
				}
			}
		}
	}
	return result;
}

/*
================
TGModelPropertySet::Serialize
================
*/
// FUNCTION: STBC 0x006eb730 ?Serialize@TGModelPropertySet@@UAE_NPAVTGStream@@@Z
bool TGModelPropertySet::Serialize( TGStream *stream ) {
	if ( !TGObject::Serialize( stream ) ) {
		return false;
	}

	stream->WriteLong( lists->GetSize() );
	NiTListIterator pos = lists->GetHeadPos();
	while ( pos ) {
		if ( !lists->GetNext( pos )->Serialize( stream ) ) {
			return false;
		}
	}
	return true;
}

/*
================
TGModelPropertySet::UnSerialize
================
*/
// FUNCTION: STBC 0x006eb780 ?UnSerialize@TGModelPropertySet@@UAE_NPAVTGStream@@@Z
bool TGModelPropertySet::UnSerialize( TGStream *stream ) {
	int count = stream->ReadLong();
	for ( int i = 0; i < count; i++ ) {
		TGNamedModelPropertyList *list = new TGNamedModelPropertyList;
		if ( !list->UnSerialize( stream ) ) {
			return false;
		}
		lists->AddTail( list );
	}
	return true;
}

/*
================
TGModelPropertySet::FixUpPointers

Fails when an instance cannot find the objects it was saved with.
================
*/
// FUNCTION: STBC 0x006eb8f0
bool TGModelPropertySet::FixUpPointers( void ) {
	NiTListIterator pos = lists->GetHeadPos();
	while ( pos ) {
		TGNamedModelPropertyList *list = lists->GetNext( pos );
		if ( list != NULL ) {
			NiTListIterator instancePos = list->GetHeadPos();
			while ( instancePos ) {
				if ( !list->GetNext( instancePos )->FixUpPointers() ) {
					return false;
				}
			}
		}
	}
	return true;
}

/*
================
TGModelPropertySet::PostFixUp
================
*/
// FUNCTION: STBC 0x006eb940
void TGModelPropertySet::PostFixUp( void ) {
	NiTListIterator pos = lists->GetHeadPos();
	while ( pos ) {
		TGNamedModelPropertyList *list = lists->GetNext( pos );
		if ( list != NULL ) {
			NiTListIterator instancePos = list->GetHeadPos();
			while ( instancePos ) {
				list->GetNext( instancePos )->PostFixUp();
			}
		}
	}
}

/*
================
TGNamedModelPropertyList::Serialize
================
*/
// FUNCTION: STBC 0x006eb980
bool TGNamedModelPropertyList::Serialize( TGStream *stream ) {
	stream->WriteAllocatedString( name );
	NiTListIterator pos = GetHeadPos();
	while ( pos ) {
		TGModelPropertyInstance *instance = GetNext( pos );
		if ( instance != NULL ) {
			stream->WriteBool( true );
			if ( !instance->Serialize( stream ) ) {
				return false;
			}
		}
	}
	stream->WriteBool( false );
	return true;
}

/*
================
TGNamedModelPropertyList::UnSerialize
================
*/
// FUNCTION: STBC 0x006eb9e0
bool TGNamedModelPropertyList::UnSerialize( TGStream *stream ) {
	name = stream->ReadAllocatedString( -1 );
	while ( stream->ReadBool() == true ) {
		TGModelPropertyInstance *instance = new TGModelPropertyInstance;
		if ( !instance->UnSerialize( stream ) ) {
			return false;
		}
		AddTail( instance );
	}
	return true;
}
