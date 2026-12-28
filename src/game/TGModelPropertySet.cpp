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
// FUNCTION: STBC 0x006ebd60 _$E432
// FUNCTION: STBC 0x006ebd80 _$E431

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ebb40 _$E32
// FUNCTION: STBC 0x006ebb50 _$E29
// FUNCTION: STBC 0x006ebb60 _$E31
// FUNCTION: STBC 0x006ebb70 _$E30
// FUNCTION: STBC 0x006ebb80 _$E38
// FUNCTION: STBC 0x006ebb90 _$E35
// FUNCTION: STBC 0x006ebba0 _$E37
// FUNCTION: STBC 0x006ebbb0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ebbc0 _$E76
// FUNCTION: STBC 0x006ebbd0 _$E75
// FUNCTION: STBC 0x006ebbe0 _$E80
// FUNCTION: STBC 0x006ebbf0 _$E79
// FUNCTION: STBC 0x006ebc00 _$E84
// FUNCTION: STBC 0x006ebc10 _$E83
// FUNCTION: STBC 0x006ebc20 _$E88
// FUNCTION: STBC 0x006ebc30 _$E87
// FUNCTION: STBC 0x006ebc40 _$E92
// FUNCTION: STBC 0x006ebc50 _$E91
// FUNCTION: STBC 0x006ebc60 _$E96
// FUNCTION: STBC 0x006ebc70 _$E95
// FUNCTION: STBC 0x006ebc80 _$E118
// FUNCTION: STBC 0x006ebc90 _$E117
// FUNCTION: STBC 0x006ebd90 _$E125
// FUNCTION: STBC 0x006ebda0 _$E124
// FUNCTION: STBC 0x006ebdb0 _$E138
// FUNCTION: STBC 0x006ebdc0 _$E137
// FUNCTION: STBC 0x006ebdd0 _$E143
// FUNCTION: STBC 0x006ebde0 _$E142
// FUNCTION: STBC 0x006ebdf0 _$E150
// FUNCTION: STBC 0x006ebe00 _$E149
// FUNCTION: STBC 0x006ebe10 _$E154
// FUNCTION: STBC 0x006ebe20 _$E153
// FUNCTION: STBC 0x006ebe30 _$E158
// FUNCTION: STBC 0x006ebe40 _$E157
// FUNCTION: STBC 0x006ebe50 _$E165
// FUNCTION: STBC 0x006ebe60 _$E164
// FUNCTION: STBC 0x006ebe70 _$E175
// FUNCTION: STBC 0x006ebe80 _$E174
// FUNCTION: STBC 0x006ebe90 _$E179
// FUNCTION: STBC 0x006ebea0 _$E178
// FUNCTION: STBC 0x006ebeb0 _$E184
// FUNCTION: STBC 0x006ebec0 _$E183
// FUNCTION: STBC 0x006ebed0 _$E196
// FUNCTION: STBC 0x006ebee0 _$E195
// FUNCTION: STBC 0x006ebef0 _$E200
// FUNCTION: STBC 0x006ebf00 _$E199
// FUNCTION: STBC 0x006ebf10 _$E204
// FUNCTION: STBC 0x006ebf20 _$E203
// FUNCTION: STBC 0x006ebf30 _$E211
// FUNCTION: STBC 0x006ebf40 _$E210
// FUNCTION: STBC 0x006ebf50 _$E215
// FUNCTION: STBC 0x006ebf60 _$E214
// FUNCTION: STBC 0x006ebf70 _$E221
// FUNCTION: STBC 0x006ebf80 _$E220
// FUNCTION: STBC 0x006ebf90 _$E225
// FUNCTION: STBC 0x006ebfa0 _$E224
// FUNCTION: STBC 0x006ebfb0 _$E229
// FUNCTION: STBC 0x006ebfc0 _$E228
// FUNCTION: STBC 0x006ebfd0 _$E233
// FUNCTION: STBC 0x006ebfe0 _$E232
// FUNCTION: STBC 0x006ebff0 _$E237
// FUNCTION: STBC 0x006ec000 _$E236
// FUNCTION: STBC 0x006ec010 _$E241
// FUNCTION: STBC 0x006ec020 _$E240
// FUNCTION: STBC 0x006ec030 _$E245
// FUNCTION: STBC 0x006ec040 _$E244
// FUNCTION: STBC 0x006ec050 _$E249
// FUNCTION: STBC 0x006ec060 _$E248
// FUNCTION: STBC 0x006ec070 _$E253
// FUNCTION: STBC 0x006ec080 _$E252
// FUNCTION: STBC 0x006ec090 _$E257
// FUNCTION: STBC 0x006ec0a0 _$E256
// FUNCTION: STBC 0x006ec0b0 _$E261
// FUNCTION: STBC 0x006ec0c0 _$E260
// FUNCTION: STBC 0x006ec0d0 _$E266
// FUNCTION: STBC 0x006ec0e0 _$E265
// FUNCTION: STBC 0x006ec0f0 _$E270
// FUNCTION: STBC 0x006ec100 _$E269
// FUNCTION: STBC 0x006ec110 _$E275
// FUNCTION: STBC 0x006ec120 _$E274
// FUNCTION: STBC 0x006ec130 _$E279
// FUNCTION: STBC 0x006ec140 _$E278
// FUNCTION: STBC 0x006ec150 _$E283
// FUNCTION: STBC 0x006ec160 _$E282
// FUNCTION: STBC 0x006ec170 _$E287
// FUNCTION: STBC 0x006ec180 _$E286
// FUNCTION: STBC 0x006ec190 _$E291
// FUNCTION: STBC 0x006ec1a0 _$E290
// FUNCTION: STBC 0x006ec1b0 _$E296
// FUNCTION: STBC 0x006ec1c0 _$E295
// FUNCTION: STBC 0x006ec1d0 _$E300
// FUNCTION: STBC 0x006ec1e0 _$E299
// FUNCTION: STBC 0x006ec1f0 _$E304
// FUNCTION: STBC 0x006ec200 _$E303
// FUNCTION: STBC 0x006ec210 _$E308
// FUNCTION: STBC 0x006ec220 _$E307
// FUNCTION: STBC 0x006ec230 _$E314
// FUNCTION: STBC 0x006ec240 _$E313
// FUNCTION: STBC 0x006ec250 _$E319
// FUNCTION: STBC 0x006ec260 _$E318
// FUNCTION: STBC 0x006ec270 _$E324
// FUNCTION: STBC 0x006ec280 _$E323
// FUNCTION: STBC 0x006ec290 _$E328
// FUNCTION: STBC 0x006ec2a0 _$E327
// FUNCTION: STBC 0x006ec2b0 _$E333
// FUNCTION: STBC 0x006ec2c0 _$E332
// FUNCTION: STBC 0x006ec2d0 _$E337
// FUNCTION: STBC 0x006ec2e0 _$E336
// FUNCTION: STBC 0x006ec2f0 _$E341
// FUNCTION: STBC 0x006ec300 _$E340
// FUNCTION: STBC 0x006ec310 _$E346
// FUNCTION: STBC 0x006ec320 _$E345
// FUNCTION: STBC 0x006ec330 _$E350
// FUNCTION: STBC 0x006ec340 _$E349
// FUNCTION: STBC 0x006ec350 _$E355
// FUNCTION: STBC 0x006ec360 _$E354
// FUNCTION: STBC 0x006ec370 _$E359
// FUNCTION: STBC 0x006ec380 _$E358
// FUNCTION: STBC 0x006ec390 _$E363
// FUNCTION: STBC 0x006ec3a0 _$E362
// FUNCTION: STBC 0x006ec3b0 _$E368
// FUNCTION: STBC 0x006ec3c0 _$E367
// FUNCTION: STBC 0x006ec3d0 _$E373
// FUNCTION: STBC 0x006ec3e0 _$E372
// FUNCTION: STBC 0x006ec3f0 _$E377
// FUNCTION: STBC 0x006ec400 _$E376
// FUNCTION: STBC 0x006ec410 _$E381
// FUNCTION: STBC 0x006ec420 _$E380
// FUNCTION: STBC 0x006ec430 _$E385
// FUNCTION: STBC 0x006ec440 _$E384
// FUNCTION: STBC 0x006ec450 _$E389
// FUNCTION: STBC 0x006ec460 _$E388
// FUNCTION: STBC 0x006ec470 _$E393
// FUNCTION: STBC 0x006ec480 _$E392
// FUNCTION: STBC 0x006ec490 _$E397
// FUNCTION: STBC 0x006ec4a0 _$E396
// FUNCTION: STBC 0x006ec4b0 _$E401
// FUNCTION: STBC 0x006ec4c0 _$E400
// FUNCTION: STBC 0x006ec4d0 _$E405
// FUNCTION: STBC 0x006ec4e0 _$E404
// FUNCTION: STBC 0x006ec4f0 _$E410
// FUNCTION: STBC 0x006ec500 _$E409
// FUNCTION: STBC 0x006ec510 _$E414
// FUNCTION: STBC 0x006ec520 _$E413
// FUNCTION: STBC 0x006ec530 _$E419
// FUNCTION: STBC 0x006ec540 _$E418
// FUNCTION: STBC 0x006ec550 _$E424
// FUNCTION: STBC 0x006ec560 _$E423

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
