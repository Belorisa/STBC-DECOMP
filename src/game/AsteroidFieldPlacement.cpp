/*
===============================================================================

	AsteroidFieldPlacement.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>
#include "NiMain.h"
#include "AsteroidFieldPlacement.h"
#include "SetClass.h"
#include "AsteroidField.h"
#include "TGStream.h"
#include "NiNode.h"
#include "NiLines.h"
#include "NiMatrix3.h"
#include <math.h>
#include "TGEventHandlerTable.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00495130 _$E471
// FUNCTION: STBC 0x00495150 _$E470

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00494ab0 _$E32
// FUNCTION: STBC 0x00494ac0 _$E29
// FUNCTION: STBC 0x00494ad0 _$E31
// FUNCTION: STBC 0x00494ae0 _$E30
// FUNCTION: STBC 0x00494af0 _$E38
// FUNCTION: STBC 0x00494b00 _$E35
// FUNCTION: STBC 0x00494b10 _$E37
// FUNCTION: STBC 0x00494b20 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00494b30 _$E68
// FUNCTION: STBC 0x00494b40 _$E67
// FUNCTION: STBC 0x00494b50 _$E72
// FUNCTION: STBC 0x00494b60 _$E71
// FUNCTION: STBC 0x00494b70 _$E76
// FUNCTION: STBC 0x00494b80 _$E75
// FUNCTION: STBC 0x00494b90 _$E80
// FUNCTION: STBC 0x00494ba0 _$E79
// FUNCTION: STBC 0x00494bb0 _$E84
// FUNCTION: STBC 0x00494bc0 _$E83
// FUNCTION: STBC 0x00494bd0 _$E88
// FUNCTION: STBC 0x00494be0 _$E87
// FUNCTION: STBC 0x00494bf0 _$E110
// FUNCTION: STBC 0x00494c00 _$E109
// FUNCTION: STBC 0x00494c30 _$E117
// FUNCTION: STBC 0x00494c40 _$E116
// FUNCTION: STBC 0x00494c50 _$E130
// FUNCTION: STBC 0x00494c60 _$E129
// FUNCTION: STBC 0x00494c70 _$E135
// FUNCTION: STBC 0x00494c80 _$E134
// FUNCTION: STBC 0x00494c90 _$E142
// FUNCTION: STBC 0x00494ca0 _$E141
// FUNCTION: STBC 0x00494cb0 _$E146
// FUNCTION: STBC 0x00494cc0 _$E145
// FUNCTION: STBC 0x00494cd0 _$E150
// FUNCTION: STBC 0x00494ce0 _$E149
// FUNCTION: STBC 0x00494cf0 _$E157
// FUNCTION: STBC 0x00494d00 _$E156
// FUNCTION: STBC 0x00494d10 _$E167
// FUNCTION: STBC 0x00494d20 _$E166
// FUNCTION: STBC 0x00494d30 _$E171
// FUNCTION: STBC 0x00494d40 _$E170
// FUNCTION: STBC 0x00494d50 _$E176
// FUNCTION: STBC 0x00494d60 _$E175
// FUNCTION: STBC 0x00494d70 _$E188
// FUNCTION: STBC 0x00494d80 _$E187
// FUNCTION: STBC 0x00494d90 _$E192
// FUNCTION: STBC 0x00494da0 _$E191
// FUNCTION: STBC 0x00494db0 _$E196
// FUNCTION: STBC 0x00494dc0 _$E195
// FUNCTION: STBC 0x00494dd0 _$E203
// FUNCTION: STBC 0x00494de0 _$E202
// FUNCTION: STBC 0x00494df0 _$E207
// FUNCTION: STBC 0x00494e00 _$E206
// FUNCTION: STBC 0x00494e10 _$E213
// FUNCTION: STBC 0x00494e20 _$E212
// FUNCTION: STBC 0x00494e30 _$E217
// FUNCTION: STBC 0x00494e40 _$E216
// FUNCTION: STBC 0x00494e50 _$E221
// FUNCTION: STBC 0x00494e60 _$E220
// FUNCTION: STBC 0x00494e70 _$E225
// FUNCTION: STBC 0x00494e80 _$E224
// FUNCTION: STBC 0x00494e90 _$E229
// FUNCTION: STBC 0x00494ea0 _$E228
// FUNCTION: STBC 0x00494eb0 _$E233
// FUNCTION: STBC 0x00494ec0 _$E232
// FUNCTION: STBC 0x00494ed0 _$E237
// FUNCTION: STBC 0x00494ee0 _$E236
// FUNCTION: STBC 0x00494ef0 _$E241
// FUNCTION: STBC 0x00494f00 _$E240
// FUNCTION: STBC 0x00494f10 _$E245
// FUNCTION: STBC 0x00494f20 _$E244
// FUNCTION: STBC 0x00494f30 _$E249
// FUNCTION: STBC 0x00494f40 _$E248
// FUNCTION: STBC 0x00494f50 _$E253
// FUNCTION: STBC 0x00494f60 _$E252
// FUNCTION: STBC 0x00494f70 _$E258
// FUNCTION: STBC 0x00494f80 _$E257
// FUNCTION: STBC 0x00494f90 _$E262
// FUNCTION: STBC 0x00494fa0 _$E261
// FUNCTION: STBC 0x00494fb0 _$E267
// FUNCTION: STBC 0x00494fc0 _$E266
// FUNCTION: STBC 0x00494fd0 _$E271
// FUNCTION: STBC 0x00494fe0 _$E270
// FUNCTION: STBC 0x00494ff0 _$E275
// FUNCTION: STBC 0x00495000 _$E274
// FUNCTION: STBC 0x00495010 _$E279
// FUNCTION: STBC 0x00495020 _$E278
// FUNCTION: STBC 0x00495030 _$E283
// FUNCTION: STBC 0x00495040 _$E282
// FUNCTION: STBC 0x00495050 _$E288
// FUNCTION: STBC 0x00495060 _$E287
// FUNCTION: STBC 0x00495070 _$E292
// FUNCTION: STBC 0x00495080 _$E291
// FUNCTION: STBC 0x00495090 _$E296
// FUNCTION: STBC 0x004950a0 _$E295
// FUNCTION: STBC 0x004950b0 _$E300
// FUNCTION: STBC 0x004950c0 _$E299
// FUNCTION: STBC 0x004950d0 _$E306
// FUNCTION: STBC 0x004950e0 _$E305
// FUNCTION: STBC 0x004950f0 _$E311
// FUNCTION: STBC 0x00495100 _$E310
// FUNCTION: STBC 0x00495110 _$E316
// FUNCTION: STBC 0x00495120 _$E315
// FUNCTION: STBC 0x00495160 _$E320
// FUNCTION: STBC 0x00495170 _$E319
// FUNCTION: STBC 0x00495180 _$E325
// FUNCTION: STBC 0x00495190 _$E324
// FUNCTION: STBC 0x004951a0 _$E329
// FUNCTION: STBC 0x004951b0 _$E328
// FUNCTION: STBC 0x004951c0 _$E333
// FUNCTION: STBC 0x004951d0 _$E332
// FUNCTION: STBC 0x004951e0 _$E338
// FUNCTION: STBC 0x004951f0 _$E337
// FUNCTION: STBC 0x00495200 _$E342
// FUNCTION: STBC 0x00495210 _$E341
// FUNCTION: STBC 0x00495220 _$E347
// FUNCTION: STBC 0x00495230 _$E346
// FUNCTION: STBC 0x00495240 _$E351
// FUNCTION: STBC 0x00495250 _$E350
// FUNCTION: STBC 0x00495260 _$E355
// FUNCTION: STBC 0x00495270 _$E354
// FUNCTION: STBC 0x00495280 _$E360
// FUNCTION: STBC 0x00495290 _$E359
// FUNCTION: STBC 0x004952a0 _$E365
// FUNCTION: STBC 0x004952b0 _$E364
// FUNCTION: STBC 0x004952c0 _$E369
// FUNCTION: STBC 0x004952d0 _$E368
// FUNCTION: STBC 0x004952e0 _$E373
// FUNCTION: STBC 0x004952f0 _$E372
// FUNCTION: STBC 0x00495300 _$E377
// FUNCTION: STBC 0x00495310 _$E376
// FUNCTION: STBC 0x00495320 _$E381
// FUNCTION: STBC 0x00495330 _$E380
// FUNCTION: STBC 0x00495340 _$E385
// FUNCTION: STBC 0x00495350 _$E384
// FUNCTION: STBC 0x00495360 _$E389
// FUNCTION: STBC 0x00495370 _$E388
// FUNCTION: STBC 0x00495380 _$E393
// FUNCTION: STBC 0x00495390 _$E392
// FUNCTION: STBC 0x004953a0 _$E397
// FUNCTION: STBC 0x004953b0 _$E396
// FUNCTION: STBC 0x004953c0 _$E402
// FUNCTION: STBC 0x004953d0 _$E401
// FUNCTION: STBC 0x004953e0 _$E406
// FUNCTION: STBC 0x004953f0 _$E405
// FUNCTION: STBC 0x00495400 _$E411
// FUNCTION: STBC 0x00495410 _$E410
// FUNCTION: STBC 0x00495420 _$E416
// FUNCTION: STBC 0x00495430 _$E415
// FUNCTION: STBC 0x00495440 _$E448
// FUNCTION: STBC 0x00495450 _$E447
// FUNCTION: STBC 0x00495460 _$E453
// FUNCTION: STBC 0x00495470 _$E452
// FUNCTION: STBC 0x00495480 _$E457
// FUNCTION: STBC 0x00495490 _$E456

// The handler table's initialiser and the exit-time destructor.
// FUNCTION: STBC 0x00493c70 _$E463
// FUNCTION: STBC 0x00493c80 _$E459
// FUNCTION: STBC 0x00493c90 _$E462
// FUNCTION: STBC 0x00493ca0 _$E460

// DATA: STBC 0x00982ee0
TGEventHandlerTable AsteroidFieldPlacement::classHandlers;

/*
================
AsteroidFieldPlacement::Cast

The object as an AsteroidFieldPlacement; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00493cc0
AsteroidFieldPlacement *AsteroidFieldPlacement::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ASTEROID_FIELD_PLACEMENT ) ) {
		return (AsteroidFieldPlacement *)object;
	}
	return NULL;
}

/*
================
AsteroidFieldPlacement::AsteroidFieldPlacement

The field's defaults, and the node of rings for them under the placement's
node.
================
*/
// FUNCTION: STBC 0x00493cf0
AsteroidFieldPlacement::AsteroidFieldPlacement( char *name_, char *setName, char *modelName_ ) : PlacementObject( name_, setName, modelName_ ) {
	fieldRadius = 1000.0f;
	fieldID = 0;
	numTilesPerAxis = 3;
	numAsteroidsPerTile = 2;
	asteroidSizeFactor = 10.0f;
	NiNode *node = NiDynamicCast( NiNode, niObject );
	node->AttachChild( CreateFieldModel(), false );
}

/*
================
AsteroidFieldPlacement::~AsteroidFieldPlacement
================
*/
// FUNCTION: STBC 0x00493dc0
AsteroidFieldPlacement::~AsteroidFieldPlacement( void ) {
}

static const float PI = 3.1415927f;

/*
================
AsteroidFieldPlacement::CreateFieldModel

For each axis, 40 circles a twentieth of the radius apart along it, each
with the sphere's radius at that distance: about Z (turned a quarter) for
X, flat for Y and about X for Z.
================
*/
// FUNCTION: STBC 0x00493dd0
NiNode *AsteroidFieldPlacement::CreateFieldModel( void ) {
	NiNode *node = new NiNode;
	for ( int axis = 0; axis <= 2; axis++ ) {
		for ( int i = 0; i < 40; i++ ) {
			NiPoint3 offset = NiPoint3::ZERO;
			float distance = i - 20;
			distance /= 20.0f;
			distance *= fieldRadius;
			switch ( axis ) {
				case 0:
					offset.x += distance;
					break;
				case 1:
					offset.y += distance;
					break;
				case 2:
					offset.z += distance;
					break;
			}

			float ringRadius = (float)sqrt( fieldRadius * fieldRadius - distance * distance );
			NiLines *circle = CreateCircle( ringRadius );
			NiMatrix3 rotation;
			switch ( axis ) {
				case 0:
					rotation.MakeZRotation( PI * 0.5f );
					break;
				case 1:
					rotation = NiMatrix3::IDENTITY;
					break;
				case 2:
					rotation.MakeXRotation( PI * 0.5f );
					break;
			}
			circle->SetRotate( rotation );
			circle->SetTranslate( circle->GetTranslate() + offset );
			NiDynamicCast( NiGeometry, circle )->GetModelDataPointer()->IncRevisionID();
			node->AttachChild( circle, false );
		}
	}
	node->UpdateProperties();
	return node;
}

/*
================
AsteroidFieldPlacement::CreateCircle

A circle of the radius in the XY plane, as 40 connected white points.
================
*/
// FUNCTION: STBC 0x00493fd0
NiLines *AsteroidFieldPlacement::CreateCircle( float radius ) {
	NiPoint3 *vertices = new NiPoint3[40];
	NiPoint3 center = NiPoint3::ZERO;
	NiPoint3 axis2 = NiPoint3::UNIT_Z;
	NiPoint3 axis1 = NiPoint3::UNIT_X;
	vertices[0] = center + axis1 * radius;
	for ( int i = 1; i < 40; i++ ) {
		// BUG: the angle lags a step: the second point repeats the first, and
		// the circle stops two steps short of closing
		float fraction = ( i - 1 ) / 40.0f;
		float angle = fraction * PI * 2.0f;
		float s = (float)sin( angle );
		float c = (float)cos( angle );
		vertices[i] = center + axis1 * c * radius + axis2 * s * radius;
	}

	NiColorA *colors = new NiColorA[40];
	for ( int j = 0; j < 40; j++ ) {
		colors[j] = NiColorA::WHITE;
	}
	unsigned char *flags = new unsigned char[40];
	memset( flags, true, 40 );

	NiLines *circle = new NiLines( 40, vertices, colors, NULL, flags );
	NiBound &bound = circle->GetModelBound();
	bound.SetRadius( radius );
	bound.needUpdate = true;
	return circle;
}

/*
================
AsteroidFieldPlacement::Update
================
*/
// FUNCTION: STBC 0x00494330
void AsteroidFieldPlacement::Update( float time ) {
	PlacementObject::Update( time );
}

/*
================
AsteroidFieldPlacement::WriteScriptCreate

The lines that make the placement: a comment with its name, and the call
that creates it, with the model name when it has one.
================
*/
// FUNCTION: STBC 0x00494340
bool AsteroidFieldPlacement::WriteScriptCreate( FILE *file, char *setName ) {
	fprintf( file, "\t# Asteroid Field Position \"%s\"\n", GetName() );
	if ( GetModelName() != NULL ) {
		fprintf( file, "\tkThis = App.AsteroidFieldPlacement_Create(\"%s\", sSetName, \"%s\")\n", GetName(), GetModelName() );
		return true;
	}
	fprintf( file, "\tkThis = App.AsteroidFieldPlacement_Create(\"%s\", sSetName, None)\n", GetName() );
	return true;
}

/*
================
AsteroidFieldPlacement::WriteScriptProperties

The lines that give the placement its field's radius, tiles, asteroids and
size factor, and have the field made.
================
*/
// FUNCTION: STBC 0x004943a0
bool AsteroidFieldPlacement::WriteScriptProperties( FILE *file ) {
	PlacementObject::WriteScriptProperties( file );
	fprintf( file, "\tkThis.SetFieldRadius(%f)\n", fieldRadius );
	fprintf( file, "\tkThis.SetNumTilesPerAxis(%d)\n", numTilesPerAxis );
	fprintf( file, "\tkThis.SetNumAsteroidsPerTile(%d)\n", numAsteroidsPerTile );
	fprintf( file, "\tkThis.SetAsteroidSizeFactor(%f)\n", asteroidSizeFactor );
	fprintf( file, "\tkThis.UpdateNodeOnly()\n" );
	fprintf( file, "\tkThis.ConfigField()\n" );
	return true;
}

/*
================
AsteroidFieldPlacement::WriteScriptEnd
================
*/
// FUNCTION: STBC 0x00494420
bool AsteroidFieldPlacement::WriteScriptEnd( FILE *file ) {
	PlacementObject::WriteScriptEnd( file );
	return true;
}

/*
================
AsteroidFieldPlacement::GetObject

The placement of the name in the set, or in any set when the set is NULL.
The search is PlacementObject's, so it finds a placement of any class.
================
*/
// FUNCTION: STBC 0x00494430
// BUG: a NULL name is not checked; strcmp reads it
AsteroidFieldPlacement *AsteroidFieldPlacement::GetObject( SetClass *set, char *name ) {
	if ( set != NULL ) {
		return GetObjectBySetName( set->GetName(), name );
	}
	NiTMapIterator pos = placementsBySet.GetFirstPos();
	while ( pos != NULL ) {
		const char *setName;
		PlacementList *list;
		placementsBySet.GetNext( pos, setName, list );
		PlacementObject **objects = list->GetItems();
		for ( int i = list->GetCount() - 1; i >= 0; i-- ) {
			if ( strcmp( objects[i]->GetName(), name ) == 0 ) {
				return static_cast<AsteroidFieldPlacement *>( objects[i] );
			}
		}
	}
	return NULL;
}

/*
================
AsteroidFieldPlacement::GetObjectBySetName

The placement of the name in the set of that name.
================
*/
// FUNCTION: STBC 0x00494530
AsteroidFieldPlacement *AsteroidFieldPlacement::GetObjectBySetName( char *setName, char *name ) {
	PlacementObject *found = NULL;
	PlacementList *list;
	if ( placementsBySet.GetAt( setName, list ) ) {
		PlacementObject **objects = list->GetItems();
		for ( int i = list->GetCount() - 1; i >= 0; i-- ) {
			if ( strcmp( objects[i]->GetName(), name ) == 0 ) {
				found = objects[i];
				break;
			}
		}
	}
	return static_cast<AsteroidFieldPlacement *>( found );
}

/*
================
AsteroidFieldPlacement::AddToSet

Files the placement under its class type, then with the other objects of
the set.
================
*/
// FUNCTION: STBC 0x004945f0
void AsteroidFieldPlacement::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_ASTEROID_FIELD_PLACEMENT );
		ObjectClass::AddToSet( set );
	}
}

/*
================
AsteroidFieldPlacement::RemoveFromSet
================
*/
// FUNCTION: STBC 0x00494620
void AsteroidFieldPlacement::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_ASTEROID_FIELD_PLACEMENT );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
AsteroidFieldPlacement::GetObjectByID

The placement with the ID in the set; NULL when the set is NULL or has none.
The body of PlacementObject::GetObjectByID, over the same placements.
================
*/
// FUNCTION: STBC 0x00494650
AsteroidFieldPlacement *AsteroidFieldPlacement::GetObjectByID( SetClass *set, long id ) {
	AsteroidFieldPlacement *object = NULL;
	PlacementList *list;
	if ( set != NULL && placementsBySet.GetAt( set->GetName(), list ) ) {
		object = (AsteroidFieldPlacement *)list->GetItem( id );
	}
	return object;
}

/*
================
AsteroidFieldPlacement::GetFieldModel

The child of the placement's node that SetFieldRadius makes (the node's
second child; the first is the placement's own model).
================
*/
// FUNCTION: STBC 0x00494700
NiAVObject *AsteroidFieldPlacement::GetFieldModel( void ) {
	NiNode *node = NiDynamicCast( NiNode, niObject );
	return node->GetAt( 1 );
}

/*
================
AsteroidFieldPlacement::SetFieldRadius

Takes the field's model off the placement's node, and makes a new one for
the radius.
================
*/
// FUNCTION: STBC 0x00494760
void AsteroidFieldPlacement::SetFieldRadius( float radius ) {
	fieldRadius = radius;
	if ( GetFieldModel() != NULL ) {
		NiNode *parent = GetFieldModel()->GetParent();
		if ( parent != NULL ) {
			parent->DetachChild( GetFieldModel() );
		}
	}
	NiNode *node = NiDynamicCast( NiNode, niObject );
	node->AttachChild( CreateFieldModel(), false );
}

/*
================
AsteroidFieldPlacement::GetField

The field object, looked up by its ID in the placement's set (or the set
the placement is listed under); NULL when there is none.
================
*/
// FUNCTION: STBC 0x00494820 ?GetField@AsteroidFieldPlacement@@QAEPAVAsteroidField@@XZ
AsteroidField *AsteroidFieldPlacement::GetField( void ) {
	SetClass *set = GetContainingSet();
	if ( set == NULL ) {
		set = FindContainingSet();
	}
	if ( set != NULL ) {
		return AsteroidField::GetObjectByID( set, fieldID );
	}
	return NULL;
}

/*
================
AsteroidFieldPlacement::ConfigField

Replaces the field object with a new one named after the placement, at
its location, with the placement's radius, tiles and asteroids.
================
*/
// FUNCTION: STBC 0x00494850 ?ConfigField@AsteroidFieldPlacement@@QAEXXZ
void AsteroidFieldPlacement::ConfigField( void ) {
	AsteroidField *field = GetField();
	if ( field != NULL ) {
		if ( field->GetContainingSet() != NULL ) {
			field->GetContainingSet()->DeleteObjectFromSet( field->GetObjID() );
		} else {
			delete field;
		}
	}

	char *fieldName = new char[strlen( GetName() ) + strlen( "AsteroidField" ) + 1];
	strcpy( fieldName, GetName() );
	strcat( fieldName, "AsteroidField" );
	field = AsteroidField::Create( GetNumTilesPerAxis() );
	field->SetOuterFieldRadius( GetFieldRadius() );
	field->SetInnerFieldRadius( GetFieldRadius() );
	field->SetNumAsteroidsPerTile( GetNumAsteroidsPerTile() );
	field->SetAsteroidSizeFactor( GetAsteroidSizeFactor() );
	field->SetTranslate( GetWorldLocation() );
	fieldID = field->GetObjID();
	if ( !FindContainingSet()->AddObjectToSet( field, fieldName ) ) {
		delete field;
		fieldID = 0;
		delete [] fieldName;
		return;
	}
	field->UpdateNodeOnly();
	delete [] fieldName;
}

/*
================
AsteroidFieldPlacement::SetNumTilesPerAxis
================
*/
// FUNCTION: STBC 0x004949c0
void AsteroidFieldPlacement::SetNumTilesPerAxis( int count ) {
	numTilesPerAxis = count;
}

/*
================
AsteroidFieldPlacement::SetNumAsteroidsPerTile
================
*/
// FUNCTION: STBC 0x004949d0
void AsteroidFieldPlacement::SetNumAsteroidsPerTile( int count ) {
	numAsteroidsPerTile = count;
}

/*
================
AsteroidFieldPlacement::SetAsteroidSizeFactor
================
*/
// FUNCTION: STBC 0x004949e0
void AsteroidFieldPlacement::SetAsteroidSizeFactor( float factor ) {
	asteroidSizeFactor = factor;
}

/*
================
AsteroidFieldPlacement::Serialize
================
*/
// FUNCTION: STBC 0x004949f0
bool AsteroidFieldPlacement::Serialize( TGStream *stream ) {
	if ( !PlacementObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( fieldRadius );
	stream->WriteInt( numTilesPerAxis );
	stream->WriteInt( numAsteroidsPerTile );
	stream->WriteFloat( asteroidSizeFactor );
	stream->WriteID( fieldID );
	return true;
}

/*
================
AsteroidFieldPlacement::UnSerialize
================
*/
// FUNCTION: STBC 0x00494a50
bool AsteroidFieldPlacement::UnSerialize( TGStream *stream ) {
	if ( !PlacementObject::UnSerialize( stream ) ) {
		return false;
	}
	fieldRadius = stream->ReadFloat();
	numTilesPerAxis = stream->ReadInt();
	numAsteroidsPerTile = stream->ReadInt();
	asteroidSizeFactor = stream->ReadFloat();
	fieldID = stream->ReadID();
	return true;
}
