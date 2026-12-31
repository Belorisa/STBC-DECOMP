/*
===============================================================================

	TGModelProperty.cpp

===============================================================================
*/

#include <iostream>
#include "TGModelProperty.h"
#include "TGStream.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006eca10 _$E456
// FUNCTION: STBC 0x006eca30 _$E455

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ec8b0 _$E36
// FUNCTION: STBC 0x006ec8c0 _$E33
// FUNCTION: STBC 0x006ec8d0 _$E35
// FUNCTION: STBC 0x006ec8e0 _$E34
// FUNCTION: STBC 0x006ec8f0 _$E42
// FUNCTION: STBC 0x006ec900 _$E39
// FUNCTION: STBC 0x006ec910 _$E41
// FUNCTION: STBC 0x006ec920 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ec930 _$E83
// FUNCTION: STBC 0x006ec940 _$E82
// FUNCTION: STBC 0x006ec950 _$E87
// FUNCTION: STBC 0x006ec960 _$E86
// FUNCTION: STBC 0x006ec970 _$E107
// FUNCTION: STBC 0x006ec980 _$E106
// FUNCTION: STBC 0x006ec990 _$E111
// FUNCTION: STBC 0x006ec9a0 _$E110
// FUNCTION: STBC 0x006ec9b0 _$E115
// FUNCTION: STBC 0x006ec9c0 _$E114
// FUNCTION: STBC 0x006ec9d0 _$E119
// FUNCTION: STBC 0x006ec9e0 _$E118
// FUNCTION: STBC 0x006ec9f0 _$E125
// FUNCTION: STBC 0x006eca00 _$E124
// FUNCTION: STBC 0x006eca40 _$E136
// FUNCTION: STBC 0x006eca50 _$E135
// FUNCTION: STBC 0x006eca60 _$E150
// FUNCTION: STBC 0x006eca70 _$E149
// FUNCTION: STBC 0x006eca80 _$E155
// FUNCTION: STBC 0x006eca90 _$E154
// FUNCTION: STBC 0x006ecaa0 _$E164
// FUNCTION: STBC 0x006ecab0 _$E163
// FUNCTION: STBC 0x006ecac0 _$E168
// FUNCTION: STBC 0x006ecad0 _$E167
// FUNCTION: STBC 0x006ecae0 _$E175
// FUNCTION: STBC 0x006ecaf0 _$E174
// FUNCTION: STBC 0x006ecb00 _$E182
// FUNCTION: STBC 0x006ecb10 _$E181
// FUNCTION: STBC 0x006ecb20 _$E192
// FUNCTION: STBC 0x006ecb30 _$E191
// FUNCTION: STBC 0x006ecb40 _$E196
// FUNCTION: STBC 0x006ecb50 _$E195
// FUNCTION: STBC 0x006ecb60 _$E201
// FUNCTION: STBC 0x006ecb70 _$E200
// FUNCTION: STBC 0x006ecb80 _$E206
// FUNCTION: STBC 0x006ecb90 _$E205
// FUNCTION: STBC 0x006ecba0 _$E215
// FUNCTION: STBC 0x006ecbb0 _$E214
// FUNCTION: STBC 0x006ecbc0 _$E219
// FUNCTION: STBC 0x006ecbd0 _$E218
// FUNCTION: STBC 0x006ecbe0 _$E226
// FUNCTION: STBC 0x006ecbf0 _$E225
// FUNCTION: STBC 0x006ecc00 _$E230
// FUNCTION: STBC 0x006ecc10 _$E229
// FUNCTION: STBC 0x006ecc20 _$E236
// FUNCTION: STBC 0x006ecc30 _$E235
// FUNCTION: STBC 0x006ecc40 _$E240
// FUNCTION: STBC 0x006ecc50 _$E239
// FUNCTION: STBC 0x006ecc60 _$E244
// FUNCTION: STBC 0x006ecc70 _$E243
// FUNCTION: STBC 0x006ecc80 _$E248
// FUNCTION: STBC 0x006ecc90 _$E247
// FUNCTION: STBC 0x006ecca0 _$E252
// FUNCTION: STBC 0x006eccb0 _$E251
// FUNCTION: STBC 0x006eccc0 _$E256
// FUNCTION: STBC 0x006eccd0 _$E255
// FUNCTION: STBC 0x006ecce0 _$E260
// FUNCTION: STBC 0x006eccf0 _$E259
// FUNCTION: STBC 0x006ecd00 _$E264
// FUNCTION: STBC 0x006ecd10 _$E263
// FUNCTION: STBC 0x006ecd20 _$E268
// FUNCTION: STBC 0x006ecd30 _$E267
// FUNCTION: STBC 0x006ecd40 _$E272
// FUNCTION: STBC 0x006ecd50 _$E271
// FUNCTION: STBC 0x006ecd60 _$E277
// FUNCTION: STBC 0x006ecd70 _$E276
// FUNCTION: STBC 0x006ecd80 _$E282
// FUNCTION: STBC 0x006ecd90 _$E281
// FUNCTION: STBC 0x006ecda0 _$E286
// FUNCTION: STBC 0x006ecdb0 _$E285
// FUNCTION: STBC 0x006ecdc0 _$E291
// FUNCTION: STBC 0x006ecdd0 _$E290
// FUNCTION: STBC 0x006ecde0 _$E295
// FUNCTION: STBC 0x006ecdf0 _$E294
// FUNCTION: STBC 0x006ece00 _$E299
// FUNCTION: STBC 0x006ece10 _$E298
// FUNCTION: STBC 0x006ece20 _$E303
// FUNCTION: STBC 0x006ece30 _$E302
// FUNCTION: STBC 0x006ece40 _$E307
// FUNCTION: STBC 0x006ece50 _$E306
// FUNCTION: STBC 0x006ece60 _$E312
// FUNCTION: STBC 0x006ece70 _$E311
// FUNCTION: STBC 0x006ece80 _$E316
// FUNCTION: STBC 0x006ece90 _$E315
// FUNCTION: STBC 0x006ecea0 _$E320
// FUNCTION: STBC 0x006eceb0 _$E319
// FUNCTION: STBC 0x006ecec0 _$E324
// FUNCTION: STBC 0x006eced0 _$E323
// FUNCTION: STBC 0x006ecee0 _$E330
// FUNCTION: STBC 0x006ecef0 _$E329
// FUNCTION: STBC 0x006ecf00 _$E335
// FUNCTION: STBC 0x006ecf10 _$E334
// FUNCTION: STBC 0x006ecf20 _$E340
// FUNCTION: STBC 0x006ecf30 _$E339
// FUNCTION: STBC 0x006ecf40 _$E344
// FUNCTION: STBC 0x006ecf50 _$E343
// FUNCTION: STBC 0x006ecf60 _$E349
// FUNCTION: STBC 0x006ecf70 _$E348
// FUNCTION: STBC 0x006ecf80 _$E353
// FUNCTION: STBC 0x006ecf90 _$E352
// FUNCTION: STBC 0x006ecfa0 _$E357
// FUNCTION: STBC 0x006ecfb0 _$E356
// FUNCTION: STBC 0x006ecfc0 _$E362
// FUNCTION: STBC 0x006ecfd0 _$E361
// FUNCTION: STBC 0x006ecfe0 _$E366
// FUNCTION: STBC 0x006ecff0 _$E365
// FUNCTION: STBC 0x006ed000 _$E371
// FUNCTION: STBC 0x006ed010 _$E370
// FUNCTION: STBC 0x006ed020 _$E375
// FUNCTION: STBC 0x006ed030 _$E374
// FUNCTION: STBC 0x006ed040 _$E379
// FUNCTION: STBC 0x006ed050 _$E378
// FUNCTION: STBC 0x006ed060 _$E384
// FUNCTION: STBC 0x006ed070 _$E383
// FUNCTION: STBC 0x006ed080 _$E389
// FUNCTION: STBC 0x006ed090 _$E388
// FUNCTION: STBC 0x006ed0a0 _$E393
// FUNCTION: STBC 0x006ed0b0 _$E392
// FUNCTION: STBC 0x006ed0c0 _$E397
// FUNCTION: STBC 0x006ed0d0 _$E396
// FUNCTION: STBC 0x006ed0e0 _$E402
// FUNCTION: STBC 0x006ed0f0 _$E401
// FUNCTION: STBC 0x006ed100 _$E406
// FUNCTION: STBC 0x006ed110 _$E405
// FUNCTION: STBC 0x006ed120 _$E410
// FUNCTION: STBC 0x006ed130 _$E409
// FUNCTION: STBC 0x006ed140 _$E414
// FUNCTION: STBC 0x006ed150 _$E413
// FUNCTION: STBC 0x006ed160 _$E418
// FUNCTION: STBC 0x006ed170 _$E417
// FUNCTION: STBC 0x006ed180 _$E427
// FUNCTION: STBC 0x006ed190 _$E426
// FUNCTION: STBC 0x006ed1a0 _$E432
// FUNCTION: STBC 0x006ed1b0 _$E431
// FUNCTION: STBC 0x006ed1c0 _$E436
// FUNCTION: STBC 0x006ed1d0 _$E435
// FUNCTION: STBC 0x006ed1e0 _$E441
// FUNCTION: STBC 0x006ed1f0 _$E440
// FUNCTION: STBC 0x006ed200 _$E446
// FUNCTION: STBC 0x006ed210 _$E445

/*
================
TGModelProperty::Cast

The property as a TGModelProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006ec5c0
TGModelProperty *TGModelProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( TGMODELPROPERTY_TYPE ) ) {
		return property;
	}
	return NULL;
}

/*
================
TGModelProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x006ec5f0
TGModelProperty *TGModelProperty::Create( char *name ) {
	TGModelProperty *property = new TGModelProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
TGModelProperty::TGModelProperty
================
*/
// FUNCTION: STBC 0x006ec640
TGModelProperty::TGModelProperty( long id ) : TGObject( id ) {
	refCount = 1;
	name.AssignC( "Uninitialized" );
}

/*
================
TGModelProperty::~TGModelProperty

Releases a shadow instance of the property.
================
*/
// FUNCTION: STBC 0x006ec6f0
TGModelProperty::~TGModelProperty( void ) {
	PyObject *self = GetPythonInstance();
	if ( self != Py_None ) {
		Py_DECREF( self );
	}
}

/*
================
TGModelProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x006ec770
void TGModelProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
}

/*
================
TGModelProperty::IncRefCount
================
*/
// FUNCTION: STBC 0x006ec780
void TGModelProperty::IncRefCount( void ) {
	refCount++;
}

/*
================
TGModelProperty::DecRefCount

The property is deleted when nothing refers to it any more.
================
*/
// FUNCTION: STBC 0x006ec790
void TGModelProperty::DecRefCount( void ) {
	if ( refCount > 0 ) {
		refCount--;
		if ( refCount <= 0 ) {
			refCount = 0;
			delete this;
		}
	}
}

/*
================
TGModelProperty::GetRefCount
================
*/
// FUNCTION: STBC 0x006ec7c0
int TGModelProperty::GetRefCount( void ) {
	return refCount;
}

/*
================
TGModelProperty::Edit
================
*/
// FUNCTION: STBC 0x006ec7d0
bool TGModelProperty::Edit( HWND parent ) {
	return false;
}

/*
================
TGModelProperty::Duplicate

A new property of the same type with this one's settings.
================
*/
// FUNCTION: STBC 0x006ec7e0
TGModelProperty *TGModelProperty::Duplicate( void ) {
	TGModelProperty *property = (TGModelProperty *)CreateObject( GetObjType(), 0 );
	if ( property != NULL ) {
		property->Copy( this );
		property->refCount = 1;
	}
	return property;
}

/*
================
TGModelProperty::Copy
================
*/
// FUNCTION: STBC 0x006ec810
bool TGModelProperty::Copy( TGModelProperty *property ) {
	SetName( property->GetName() );
	return true;
}

/*
================
TGModelProperty::Serialize
================
*/
// FUNCTION: STBC 0x006ec840
bool TGModelProperty::Serialize( TGStream *stream ) {
	if ( !TGObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( refCount );
	name.Serialize( stream );
	return true;
}

/*
================
TGModelProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x006ec880
bool TGModelProperty::UnSerialize( TGStream *stream ) {
	refCount = stream->ReadLong();
	name.UnSerialize( stream );
	return true;
}

/*
================
TGModelProperty::WriteScript

Writes "<variable> = App.TGModelProperty_Create("<name>")", the variable
being the name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x006ed280
void TGModelProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.TGModelProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}
