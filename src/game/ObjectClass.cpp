/*
===============================================================================

	ObjectClass.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <math.h>
#include <stdlib.h>

#include "ObjectClass.h"
#include "OBBForest.h"
#include "ImageManagerClass.h"
#include "ModelHelpers.h"
#include "Episode.h"
#include "Game.h"
#include "Mission.h"
#include "ObjectGroup.h"
#include "PyEmbed.h"
#include "STColors.h"
#include "PlacementObject.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiDynamicEffect.h"
#include "NiPick.h"
#include "NiGeometry.h"
#include "NiGeometryData.h"
#include "NiLODNode.h"
#include "NiNode.h"
#include "UtopiaModule.h"
#include "NiMatrix3.h"
#include "NiMath.h"
#include "TGModelUtils.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00436fc0 _$E602
// FUNCTION: STBC 0x00436fe0 _$E601

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004361d0 _$E36
// FUNCTION: STBC 0x004361e0 _$E33
// FUNCTION: STBC 0x004361f0 _$E35
// FUNCTION: STBC 0x00436200 _$E34
// FUNCTION: STBC 0x00436210 _$E42
// FUNCTION: STBC 0x00436220 _$E39
// FUNCTION: STBC 0x00436230 _$E41
// FUNCTION: STBC 0x00436240 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004368a0 _$E87
// FUNCTION: STBC 0x004368b0 _$E86
// FUNCTION: STBC 0x004368c0 _$E91
// FUNCTION: STBC 0x004368d0 _$E90
// FUNCTION: STBC 0x004368e0 _$E111
// FUNCTION: STBC 0x004368f0 _$E110
// FUNCTION: STBC 0x00436900 _$E115
// FUNCTION: STBC 0x00436910 _$E114
// FUNCTION: STBC 0x00436920 _$E119
// FUNCTION: STBC 0x00436930 _$E118
// FUNCTION: STBC 0x00436940 _$E123
// FUNCTION: STBC 0x00436950 _$E122
// FUNCTION: STBC 0x00436960 _$E129
// FUNCTION: STBC 0x00436970 _$E128
// FUNCTION: STBC 0x00436980 _$E140
// FUNCTION: STBC 0x00436990 _$E139
// FUNCTION: STBC 0x004369a0 _$E154
// FUNCTION: STBC 0x004369b0 _$E153
// FUNCTION: STBC 0x004369c0 _$E159
// FUNCTION: STBC 0x004369d0 _$E158
// FUNCTION: STBC 0x004369e0 _$E168
// FUNCTION: STBC 0x004369f0 _$E167
// FUNCTION: STBC 0x00436a00 _$E172
// FUNCTION: STBC 0x00436a10 _$E171
// FUNCTION: STBC 0x00436a20 _$E179
// FUNCTION: STBC 0x00436a30 _$E178
// FUNCTION: STBC 0x00436a40 _$E186
// FUNCTION: STBC 0x00436a50 _$E185
// FUNCTION: STBC 0x00436a60 _$E196
// FUNCTION: STBC 0x00436a70 _$E195
// FUNCTION: STBC 0x00436a80 _$E200
// FUNCTION: STBC 0x00436a90 _$E199
// FUNCTION: STBC 0x00436aa0 _$E205
// FUNCTION: STBC 0x00436ab0 _$E204
// FUNCTION: STBC 0x00436ac0 _$E210
// FUNCTION: STBC 0x00436ad0 _$E209
// FUNCTION: STBC 0x00436ae0 _$E219
// FUNCTION: STBC 0x00436af0 _$E218
// FUNCTION: STBC 0x00436b00 _$E223
// FUNCTION: STBC 0x00436b10 _$E222
// FUNCTION: STBC 0x00436b20 _$E230
// FUNCTION: STBC 0x00436b30 _$E229
// FUNCTION: STBC 0x00436b40 _$E234
// FUNCTION: STBC 0x00436b50 _$E233
// FUNCTION: STBC 0x00436b60 _$E240
// FUNCTION: STBC 0x00436b70 _$E239
// FUNCTION: STBC 0x00436b80 _$E244
// FUNCTION: STBC 0x00436b90 _$E243
// FUNCTION: STBC 0x00436ba0 _$E248
// FUNCTION: STBC 0x00436bb0 _$E247
// FUNCTION: STBC 0x00436bc0 _$E252
// FUNCTION: STBC 0x00436bd0 _$E251
// FUNCTION: STBC 0x00436be0 _$E256
// FUNCTION: STBC 0x00436bf0 _$E255
// FUNCTION: STBC 0x00436c00 _$E260
// FUNCTION: STBC 0x00436c10 _$E259
// FUNCTION: STBC 0x00436c20 _$E264
// FUNCTION: STBC 0x00436c30 _$E263
// FUNCTION: STBC 0x00436c40 _$E268
// FUNCTION: STBC 0x00436c50 _$E267
// FUNCTION: STBC 0x00436c60 _$E272
// FUNCTION: STBC 0x00436c70 _$E271
// FUNCTION: STBC 0x00436c80 _$E276
// FUNCTION: STBC 0x00436c90 _$E275
// FUNCTION: STBC 0x00436ca0 _$E281
// FUNCTION: STBC 0x00436cb0 _$E280
// FUNCTION: STBC 0x00436cc0 _$E286
// FUNCTION: STBC 0x00436cd0 _$E285
// FUNCTION: STBC 0x00436ce0 _$E290
// FUNCTION: STBC 0x00436cf0 _$E289
// FUNCTION: STBC 0x00436d00 _$E295
// FUNCTION: STBC 0x00436d10 _$E294
// FUNCTION: STBC 0x00436d20 _$E299
// FUNCTION: STBC 0x00436d30 _$E298
// FUNCTION: STBC 0x00436d60 _$E303
// FUNCTION: STBC 0x00436d70 _$E302
// FUNCTION: STBC 0x00436d80 _$E307
// FUNCTION: STBC 0x00436d90 _$E306
// FUNCTION: STBC 0x00436da0 _$E311
// FUNCTION: STBC 0x00436db0 _$E310
// FUNCTION: STBC 0x00436dc0 _$E316
// FUNCTION: STBC 0x00436dd0 _$E315
// FUNCTION: STBC 0x00436de0 _$E320
// FUNCTION: STBC 0x00436df0 _$E319
// FUNCTION: STBC 0x00436e00 _$E324
// FUNCTION: STBC 0x00436e10 _$E323
// FUNCTION: STBC 0x00436e20 _$E328
// FUNCTION: STBC 0x00436e30 _$E327
// FUNCTION: STBC 0x00436e40 _$E334
// FUNCTION: STBC 0x00436e50 _$E333
// FUNCTION: STBC 0x00436e60 _$E339
// FUNCTION: STBC 0x00436e70 _$E338
// FUNCTION: STBC 0x00436e80 _$E344
// FUNCTION: STBC 0x00436e90 _$E343
// FUNCTION: STBC 0x00436ea0 _$E348
// FUNCTION: STBC 0x00436eb0 _$E347
// FUNCTION: STBC 0x00436ec0 _$E353
// FUNCTION: STBC 0x00436ed0 _$E352
// FUNCTION: STBC 0x00436ee0 _$E357
// FUNCTION: STBC 0x00436ef0 _$E356
// FUNCTION: STBC 0x00436f00 _$E361
// FUNCTION: STBC 0x00436f10 _$E360
// FUNCTION: STBC 0x00436f20 _$E366
// FUNCTION: STBC 0x00436f30 _$E365
// FUNCTION: STBC 0x00436f40 _$E370
// FUNCTION: STBC 0x00436f50 _$E369
// FUNCTION: STBC 0x00436f60 _$E375
// FUNCTION: STBC 0x00436f70 _$E374
// FUNCTION: STBC 0x00436f80 _$E379
// FUNCTION: STBC 0x00436f90 _$E378
// FUNCTION: STBC 0x00436fa0 _$E383
// FUNCTION: STBC 0x00436fb0 _$E382
// FUNCTION: STBC 0x00436ff0 _$E388
// FUNCTION: STBC 0x00437000 _$E387
// FUNCTION: STBC 0x00437010 _$E393
// FUNCTION: STBC 0x00437020 _$E392
// FUNCTION: STBC 0x00437030 _$E397
// FUNCTION: STBC 0x00437040 _$E396
// FUNCTION: STBC 0x00437050 _$E401
// FUNCTION: STBC 0x00437060 _$E400
// FUNCTION: STBC 0x00437070 _$E406
// FUNCTION: STBC 0x00437080 _$E405
// FUNCTION: STBC 0x00437090 _$E410
// FUNCTION: STBC 0x004370a0 _$E409
// FUNCTION: STBC 0x004370b0 _$E414
// FUNCTION: STBC 0x004370c0 _$E413
// FUNCTION: STBC 0x004370d0 _$E418
// FUNCTION: STBC 0x004370e0 _$E417
// FUNCTION: STBC 0x004370f0 _$E422
// FUNCTION: STBC 0x00437100 _$E421
// FUNCTION: STBC 0x00437110 _$E431
// FUNCTION: STBC 0x00437120 _$E430
// FUNCTION: STBC 0x00437130 _$E436
// FUNCTION: STBC 0x00437140 _$E435
// FUNCTION: STBC 0x00437150 _$E440
// FUNCTION: STBC 0x00437160 _$E439
// FUNCTION: STBC 0x00437170 _$E445
// FUNCTION: STBC 0x00437180 _$E444
// FUNCTION: STBC 0x00437190 _$E450
// FUNCTION: STBC 0x004371a0 _$E449
// FUNCTION: STBC 0x00437280 _$E520
// FUNCTION: STBC 0x00437290 _$E519
// FUNCTION: STBC 0x004372a0 _$E525
// FUNCTION: STBC 0x004372b0 _$E524
// FUNCTION: STBC 0x004372c0 _$E529
// FUNCTION: STBC 0x004372d0 _$E528

// DATA: STBC 0x008d97c4
int ObjectClass::maximumNumberOfLights = 8;

// FUNCTION: STBC 0x00434d00 _$E591
// FUNCTION: STBC 0x00434d10 _$E587
// FUNCTION: STBC 0x00434d20 _$E590
// FUNCTION: STBC 0x00434d30 _$E588
// DATA: STBC 0x0097f5b0
TGEventHandlerTable ObjectClass::classHandlers;

/*
================
ObjectClass::AddToSet

Adds the object to the set's list of its class type, and to those of its
base classes.
================
*/
// FUNCTION: STBC 0x00434d50
void ObjectClass::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_OBJECT );
		BaseObjectClass::AddToSet( set );
	}
}

/*
================
ObjectClass::RemoveFromSet
================
*/
// FUNCTION: STBC 0x00434d80
void ObjectClass::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_OBJECT );
		BaseObjectClass::RemoveFromSet( set );
	}
}

/*
================
ObjectClass::GetClassObjects

The set's objects of the class and their number; NULL and 0 when there
are none.
================
*/
// FUNCTION: STBC 0x00434db0
ObjectClass **ObjectClass::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (ObjectClass **)set->objectTable.GetObjects( CT_OBJECT, count );
	}
	*count = 0;
	return NULL;
}

/*
================
ObjectClass::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x00434de0
int ObjectClass::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_OBJECT );
	}
	return 0;
}

/*
================
ObjectClass::GetObjectByID

The object with the given ID in the set, or among every object when the
set is NULL; NULL when it is none or not an ObjectClass.
================
*/
// FUNCTION: STBC 0x00434e00
ObjectClass *ObjectClass::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_OBJECT ) ) {
			return (ObjectClass *)object;
		}
		return NULL;
	}
	return (ObjectClass *)set->GetClassObject( CT_OBJECT, id );
}

/*
================
ObjectClass::GetObject

The object with the given name in the set, or in the first set that has
one, searching from the last set, when the set is NULL.
================
*/
// FUNCTION: STBC 0x00434e70 ?GetObjectA@ObjectClass@@SAPAV1@PAVSetClass@@PAD@Z
ObjectClass *ObjectClass::GetObject( SetClass *set, char *name_ ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_OBJECT, name_ );
		}
		return (ObjectClass *)object;
	}
	return (ObjectClass *)set->GetClassObject( CT_OBJECT, name_ );
}

/*
================
ObjectClass::Cast

The object as an ObjectClass; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00434ed0
ObjectClass *ObjectClass::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_OBJECT ) ) {
		return (ObjectClass *)object;
	}
	return NULL;
}

/*
================
ObjectClass::ObjectClass

An object showing the given NetImmerse object.
================
*/
// FUNCTION: STBC 0x00434f00 ??0ObjectClass@@QAE@PAVNiAVObject@@@Z
ObjectClass::ObjectClass( NiAVObject *object ) : BaseObjectClass( object ) {
	InitObject();
}

/*
================
ObjectClass::ObjectClass
================
*/
// FUNCTION: STBC 0x00435030 ??0ObjectClass@@QAE@J@Z
ObjectClass::ObjectClass( long id ) : BaseObjectClass( id ) {
	InitObject();
}

/*
================
ObjectClass::InitObject

What both constructors share: hailable and scannable, every collision
flag set.
================
*/
// FUNCTION: STBC 0x00435090
void ObjectClass::InitObject( void ) {
	collisionFlags = 0x7f;
	lastBoxValid = false;
	lastBoxMin = NiPoint3::ZERO;
	lastBoxMax = NiPoint3::ZERO;
	hailable = true;
	scannable = true;
	numReplacedTextures = 0;
	replacedTextures = NULL;
}

/*
================
ObjectClass::~ObjectClass
================
*/
// FUNCTION: STBC 0x004350e0
ObjectClass::~ObjectClass( void ) {
	if ( replacedTextures != NULL ) {
		for ( int i = 0; i < numReplacedTextures; i++ ) {
			g_kPoolManager.Free( replacedTextures[i] );
		}
		g_kPoolManager.Free( replacedTextures );
		replacedTextures = NULL;
	}
}

/*
================
ObjectClass::Create
================
*/
// FUNCTION: STBC 0x00435190
ObjectClass *ObjectClass::Create( TGAnimNode *animNode ) {
	return new ObjectClass( animNode );
}

/*
================
ObjectClass::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x004351c0
void ObjectClass::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ObjectClass::EnteredSetHandler, "ObjectClass::EnteredSetHandler" );
}

/*
================
ObjectClass::RegisterHandlers

The class adds no handlers of its own.
================
*/
// FUNCTION: STBC 0x004351e0
void ObjectClass::RegisterHandlers( void ) {
}

/*
================
ObjectClass::Update
================
*/
// FUNCTION: STBC 0x004351f0
void ObjectClass::Update( float time ) {
	GetWorldBox( &lastBoxMin, &lastBoxMax );
	lastBoxValid = true;
	BaseObjectClass::Update( time );
}

/*
================
ObjectClass::PlaceObjectByName

Places the object where the placement object of its set with the name is.
================
*/
// FUNCTION: STBC 0x00435220
void ObjectClass::PlaceObjectByName( char *placementName ) {
	if ( GetContainingSet() != NULL ) {
		PlaceObject( PlacementObject::GetObject( GetContainingSet(), placementName ) );
	}
}

/*
================
ObjectClass::PlaceObjectByID

Places the object where the placement object of its set with the ID is.
Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x00435250
void ObjectClass::PlaceObjectByID( long placementID ) {
	if ( GetContainingSet() != NULL ) {
		PlaceObject( PlacementObject::GetObjectByID( GetContainingSet(), placementID ) );
	}
}

/*
================
ObjectClass::PlaceObject
================
*/
// FUNCTION: STBC 0x00435280
void ObjectClass::PlaceObject( PlacementObject *placement ) {
	if ( placement != NULL ) {
		SetTranslate( placement->GetWorldLocation() );
		SetMatrixRotation( placement->GetWorldRotation() );
	}
}

/*
================
ObjectClass::AlignToObject

Turns the object to face the way the other one faces.
================
*/
// FUNCTION: STBC 0x004352c0
void ObjectClass::AlignToObject( ObjectClass *object ) {
	NiPoint3 forward = object->GetWorldForward();
	NiPoint3 up = object->GetWorldUp();
	AlignToVectors( forward, up );
}

/*
================
ObjectClass::AddLight

Lets the light light the object, unless the object is already lit by the
most lights allowed. The count starts at the node's first effect: when
that slot is empty, the effects after it are not counted.
================
*/
// FUNCTION: STBC 0x00435310
void ObjectClass::AddLight( NiDynamicEffect *light ) {
	if ( light != NULL ) {
		NiNode *objectNode = node;
		if ( objectNode != NULL ) {
			const NiDynamicEffectList &effects = objectNode->GetEffectList();
			unsigned int count = 0;
			if ( effects.item != NULL ) {
				count = 1;
				for ( NiDynamicEffectList *list = effects.next; list != NULL; list = list->next ) {
					if ( list->item != NULL ) {
						count++;
					}
				}
			}
			if ( count < maximumNumberOfLights ) {
				light->AttachAffectedNode( objectNode );
				objectNode->UpdateEffects();
			}
		}
	}
}

/*
================
ObjectClass::RemoveLight
================
*/
// FUNCTION: STBC 0x00435370
void ObjectClass::RemoveLight( NiDynamicEffect *light ) {
	if ( light != NULL ) {
		NiNode *objectNode = node;
		if ( objectNode != NULL && IsLitBy( light ) ) {
			light->DetachAffectedNode( objectNode );
			objectNode->UpdateEffects();
		}
	}
}

/*
================
ObjectClass::IsLitBy

True when the light is in the node's effect list: the list's embedded head
first, then its links.
================
*/
// FUNCTION: STBC 0x004353b0
bool ObjectClass::IsLitBy( NiDynamicEffect *light ) {
	if ( light == NULL ) {
		return false;
	}
	if ( node == NULL ) {
		return false;
	}
	const NiDynamicEffectList *list = &node->GetEffectList();
	if ( list->item != light ) {
		for ( list = list->next; list != NULL; list = list->next ) {
			if ( list->item == light ) {
				return true;
			}
		}
		return false;
	}
	return true;
}

/*
================
ObjectClass::GetRelativePositionInfo

A tuple of the point relative to the object: the offset from the object
to it, its distance, the direction to it and the angle between that
direction and the object's forward axis. The two vectors are new
TGPoint3 shadows that own their points.
================
*/
// FUNCTION: STBC 0x004353f0
PyObject *ObjectClass::GetRelativePositionInfo( TGPoint3 *point ) {
	NiPoint3 *offset = new NiPoint3( *point - GetWorldLocation() );
	NiPoint3 *direction = new NiPoint3( *offset );
	double distance = direction->Unitize();
	// MATCH-PENDING: R17, the parentheses around the angle's call are shown only by the schedule (retail
	// stores the angle's argument, 0x43558A, before the tuple's third item)
	float angle = ( NiACos( GetWorldForward().Dot( *direction ) ) );

	PyObject *tuple = PyTuple_New( 4 );
	PyObject *offsetObject = PyEmbed::NewShadowInstance( offset, "TGPoint3" );
	PyObject *directionObject = PyEmbed::NewShadowInstance( direction, "TGPoint3" );
	PyTuple_SET_ITEM( tuple, 0, offsetObject );
	PyTuple_SET_ITEM( tuple, 1, PyFloat_FromDouble( distance ) );
	PyTuple_SET_ITEM( tuple, 2, directionObject );
	PyTuple_SET_ITEM( tuple, 3, PyFloat_FromDouble( angle ) );
	PyEmbed::SetAttribute( offsetObject, "thisown", "i", 1 );
	PyEmbed::SetAttribute( directionObject, "thisown", "i", 1 );
	return tuple;
}

/*
================
ObjectClass_GetRelativePositionInfo

The Python method ObjectClass.GetRelativePositionInfo( object, point ).
================
*/
// FUNCTION: STBC 0x004355e0
PyObject *ObjectClass_GetRelativePositionInfo( PyObject *self, PyObject *args ) {
	PyObject *instance = NULL;
	PyObject *pointInstance = NULL;
	if ( PyArg_ParseTuple( args, "OO", &instance, &pointInstance ) != -1 ) {
		TGPoint3 *point = NULL;
		PyEmbed::GetTypedObjectPointer( pointInstance, (void **)&point, "TGPoint3 *" );
		ObjectClass *object;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&object, "ObjectClass *" );
		return object->GetRelativePositionInfo( point );
	}
	Py_INCREF( Py_None );
	return Py_None;
}

// Declared ahead of their definitions: retail's order (GetRandomVertexOnModel at 0x435670 calls GetRandomVertex at
// 0x435B10, which calls CountVertices and FindVertex after it) shows the original declared them before
// their callers.
bool	GetRandomVertex( NiAVObject *object, NiGeometry **geometry, NiPoint3 **vertex, NiPoint3 **normal );
int		CountVertices( NiAVObject *object );
bool	FindVertex( int *index, NiAVObject *object, NiGeometry **geometry, NiPoint3 **vertex, NiPoint3 **normal );

/*
================
ObjectClass::GetRandomVertexOnModel
================
*/
// FUNCTION: STBC 0x00435670
bool ObjectClass::GetRandomVertexOnModel( NiPoint3 **vertex, NiPoint3 **normal, NiGeometry **geometry ) {
	if ( niObject == NULL ) {
		return false;
	}
	return GetRandomVertex( niObject, geometry, vertex, normal ) ? true : false;
}

/*
================
ObjectClass::GetRandomPointOnModel

A new node attached under the object's node at a random vertex of the
model, scaled as the vertex's geometry and turned so that its first row is
the vertex normal, when there is one. The caller owns the node.
================
*/
// FUNCTION: STBC 0x004356a0
NiAVObject *ObjectClass::GetRandomPointOnModel( void ) {
	NiNode *point = new NiNode;
	node->AttachChild( point, true );

	NiPoint3 *vertex = NULL;
	NiPoint3 *normal = NULL;
	NiGeometry *geometry = NULL;
	if ( GetRandomVertexOnModel( &vertex, &normal, &geometry ) ) {
		point->SetTranslate( TGModelUtils::LocalToLocalPoint( geometry, node, *vertex ) );
		point->SetScale( geometry->GetWorldScale() / node->GetWorldScale() );

		if ( normal != NULL ) {
			*normal = TGModelUtils::LocalToLocalUnitVector( geometry, node, *normal );

			NiMatrix3 rotate;
			rotate.SetRow( 0, *normal );

			NiPoint3 side = normal->Perpendicular();
			rotate.SetRow( 1, side );
			rotate.SetRow( 2, side.Cross( *normal ) );
			point->SetRotate( rotate );
		}
		point->Update( 0.0f );
	}
	return point;
}

/*
================
ObjectClass::GetLocalRandomPointAndNormalOnModel

A random vertex of the model and its normal, in the node's frame; the
origin and the X axis when the model has none.
================
*/
// FUNCTION: STBC 0x004359d0 ?GetLocalRandomPointAndNormalOnModel@ObjectClass@@UAEXPAVNiPoint3@@0@Z
void ObjectClass::GetLocalRandomPointAndNormalOnModel( NiPoint3 *point, NiPoint3 *normal ) {
	NiPoint3 *vertex = NULL;
	NiPoint3 *vertexNormal = NULL;
	NiGeometry *geometry = NULL;
	if ( GetRandomVertexOnModel( &vertex, &vertexNormal, &geometry ) ) {
		*point = TGModelUtils::LocalToLocalPoint( geometry, node, *vertex );
		*normal = TGModelUtils::LocalToLocalUnitVector( geometry, node, *vertexNormal );
	} else {
		*point = NiPoint3::ZERO;
		*normal = NiPoint3::UNIT_X;
	}
}

/*
================
GetRandomVertex

A random vertex of the tree, as FindVertex gives it; false when the tree
has no vertices (invented name).
================
*/
// FUNCTION: STBC 0x00435b10
bool GetRandomVertex( NiAVObject *object, NiGeometry **geometry, NiPoint3 **vertex, NiPoint3 **normal ) {
	int count = CountVertices( object );
	if ( count == 0 ) {
		return false;
	}
	int index = g_kSystemWrapper.GetRandomNumber( count );
	FindVertex( &index, object, geometry, vertex, normal );
	return true;
}

/*
================
CountVertices

The vertices of the geometry in the tree; a LOD node counts its first
level only (invented name).
================
*/
// FUNCTION: STBC 0x00435b60
int CountVertices( NiAVObject *object ) {
	int count = 0;

	NiGeometry *geometry = NiDynamicCast( NiGeometry, object );
	if ( geometry != NULL ) {
		count = geometry->GetVertexCount();
	} else {
		// a LOD node: its first level only
		NiLODNode *lod = NiDynamicCast( NiLODNode, object );
		if ( lod != NULL ) {
			if ( lod->GetArrayCount() != 0 ) {
				count = CountVertices( lod->GetAt( 0 ) );
			}
		} else {
			NiNode *node = NiDynamicCast( NiNode, object );
			if ( node != NULL ) {
				for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
					count += CountVertices( node->GetAt( i ) );
				}
			}
		}
	}
	return count;
}

/*
================
FindVertex

Finds the vertex *index counts to, in CountVertices' order: its position,
its normal when normal is not NULL (NULL when the data has none) and its
geometry. Not found, *index is left counting the vertices still to skip
(invented name).
================
*/
// FUNCTION: STBC 0x00435c50
bool FindVertex( int *index, NiAVObject *object, NiGeometry **geometry, NiPoint3 **vertex, NiPoint3 **normal ) {
	NiGeometry *shape = NiDynamicCast( NiGeometry, object );
	if ( shape != NULL ) {
		NiGeometryData *data = shape->GetModelDataPointer();
		if ( *index < data->GetVertexCount() ) {
			*vertex = &data->GetVertices()[*index];
			if ( normal != NULL ) {
				NiPoint3 *normals = shape->GetModelDataPointer()->GetNormals();
				if ( normals != NULL ) {
					*normal = &normals[*index];
				} else {
					*normal = NULL;
				}
			}
			*geometry = shape;
			return true;
		}
		*index -= data->GetVertexCount();
		return false;
	}

	// a LOD node: its first level only
	NiLODNode *lod = NiDynamicCast( NiLODNode, object );
	if ( lod != NULL ) {
		if ( lod->GetArrayCount() != 0 ) {
			return FindVertex( index, lod->GetAt( 0 ), geometry, vertex, normal );
		}
		return false;
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			if ( FindVertex( index, node->GetAt( i ), geometry, vertex, normal ) == true ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
ObjectClass::PickSegment

Whether the ray hits the object: the collision model's test when it has
one, else a pick through the model.
================
*/
// FUNCTION: STBC 0x00435dc0
bool ObjectClass::PickSegment( NiPoint3 *origin, const NiPoint3 &direction, NiPick *pick ) {
	if ( collisionModel != NULL ) {
		return collisionModel->FindSegmentIntersections( *origin, direction, *pick );
	}
	pick->SetTarget( GetNiObject() );
	pick->PickObjects( *origin, direction, false );
	return pick->GetResults().GetEffectiveSize() > 0;
}

/*
================
ObjectClass::PickRay

Picks along the ray through the collision model when there is one, else
through the model; true when something was hit.
================
*/
// FUNCTION: STBC 0x00435e40
bool ObjectClass::PickRay( const NiPoint3 *origin, const NiPoint3 &direction, NiPick *pick ) {
	if ( collisionModel != NULL ) {
		return collisionModel->FindRayIntersections( *origin, direction, *pick );
	}
	pick->SetTarget( GetNiObject() );
	pick->PickObjects( *origin, direction, false );
	return pick->GetResults().GetEffectiveSize() > 0;
}

/*
================
ObjectClass::LineCollides

Whether the segment between the points hits the object.
================
*/
// FUNCTION: STBC 0x00435ec0
bool ObjectClass::LineCollides( TGPoint3 *start, TGPoint3 *end ) {
	NiPick pick;
	return PickSegment( start, *end - *start, &pick );
}

/*
================
ObjectClass::SetCollisionModel

Sets the collision model the ray tests use. Nothing in retail calls it: the
linker kept it out of line with no references.
================
*/
// FUNCTION: STBC 0x00435f50
void ObjectClass::SetCollisionModel( OBBForest *model ) {
	collisionModel = model;
}

/*
================
ObjectClass::ReplaceTexture

Gives the model the image of the new texture file wherever a texture's
image has the old name in its file name (the scripts pass a ship's
texture and "ID"). When record is set, the pair is kept, the new file
first, so that RefreshReplacedTextures can do it again.
================
*/
// FUNCTION: STBC 0x00435f90
void ObjectClass::ReplaceTexture( char *newTexture, char *oldTexture, bool record ) {
	NiImage *image = g_kImageManager.GetImage( newTexture, true, true );
	if ( image == NULL ) {
		return;
	}
	ReplaceTextureImages( niObject, image, oldTexture );
	if ( record == true ) {
		int newLength = strlen( newTexture ) + 1;
		int oldLength = strlen( oldTexture ) + 1;
		char *textures = (char *)malloc( newLength + oldLength );
		strcpy( textures, newTexture );
		strcpy( textures + newLength, oldTexture );
		numReplacedTextures++;
		replacedTextures = (char **)realloc( replacedTextures, numReplacedTextures * sizeof( char * ) );
		replacedTextures[numReplacedTextures - 1] = textures;
	}
}

/*
================
ObjectClass::RefreshReplacedTextures

Replaces the textures again, each by the new one of its block.
================
*/
// FUNCTION: STBC 0x00436080
void ObjectClass::RefreshReplacedTextures( void ) {
	for ( int i = 0; i < numReplacedTextures; i++ ) {
		char *newTexture = replacedTextures[i];
		ReplaceTexture( newTexture, newTexture + strlen( newTexture ) + 1, false );
	}
}

/*
================
ObjectClass::GetWorldBox

The corners of the box around the world bound: the center less and plus
the radius on every axis.
================
*/
// FUNCTION: STBC 0x004360c0
void ObjectClass::GetWorldBox( NiPoint3 *point1, NiPoint3 *point2 ) {
	NiBound &bound = GetWorldBound();
	NiPoint3 offset( bound.radius, bound.radius, bound.radius );	// the later TG build's name (Tesla_pt.exe 0xAB8700: kOffset)
	*point1 = bound.center - offset;
	*point2 = bound.center + offset;
}

/*
================
ObjectClass::GetExtents

The corners of the object's box in the world: GetWorldBox's points, widened
by the last box when lastBoxValid is set.
================
*/
// FUNCTION: STBC 0x00436130
void ObjectClass::GetExtents( NiPoint3 *minimum, NiPoint3 *maximum ) {
	GetWorldBox( minimum, maximum );
	if ( lastBoxValid ) {
		if ( minimum->x > lastBoxMin.x ) {
			minimum->x = lastBoxMin.x;
		}
		if ( minimum->y > lastBoxMin.y ) {
			minimum->y = lastBoxMin.y;
		}
		if ( minimum->z > lastBoxMin.z ) {
			minimum->z = lastBoxMin.z;
		}
		if ( maximum->x < lastBoxMax.x ) {
			maximum->x = lastBoxMax.x;
		}
		if ( maximum->y < lastBoxMax.y ) {
			maximum->y = lastBoxMax.y;
		}
		if ( maximum->z < lastBoxMax.z ) {
			maximum->z = lastBoxMax.z;
		}
	}
}

/*
================
ObjectClass::GetAffiliationColor

The radar colour of the group of the current mission that names the
object: friendly, enemy or neutral; the unknown colour without a name, a
mission or a group that names it.
================
*/
// FUNCTION: STBC 0x00436250
NiColorA *ObjectClass::GetAffiliationColor( void ) {
	if ( GetName() != NULL ) {
		Game *game = Game::GetCurrentGame();
		if ( game != NULL ) {
			Episode *episode = game->GetCurrentEpisode();
			if ( episode != NULL ) {
				Mission *mission = episode->GetCurrentMission();
				if ( mission != NULL ) {
					ObjectGroup *friendlyGroup = NULL;
					PyEmbed::GetTypedObjectPointer( mission->GetFriendlyGroup(), (void **)&friendlyGroup, "ObjectGroup" );
					ObjectGroup *enemyGroup = NULL;
					PyEmbed::GetTypedObjectPointer( mission->GetEnemyGroup(), (void **)&enemyGroup, "ObjectGroup" );
					ObjectGroup *neutralGroup = NULL;
					PyEmbed::GetTypedObjectPointer( mission->GetNeutralGroup(), (void **)&neutralGroup, "ObjectGroup" );
					if ( friendlyGroup->IsNameInGroup( GetName() ) ) {
						return &g_kRadarFriendlyColor;
					}
					if ( enemyGroup->IsNameInGroup( GetName() ) ) {
						return &g_kRadarEnemyColor;
					}
					if ( neutralGroup->IsNameInGroup( GetName() ) ) {
						return &g_kRadarNeutralColor;
					}
				}
			}
		}
	}
	return &g_kRadarUnknownColor;
}

/*
================
ObjectClass::EnteredSetHandler
================
*/
// FUNCTION: STBC 0x00436340
void ObjectClass::EnteredSetHandler( TGEvent *event ) {
	CallNextHandler( event );
}

/*
================
ObjectClass::RandomOrientation

Turns the object by a random angle about a random axis.
================
*/
// FUNCTION: STBC 0x00436350
void ObjectClass::RandomOrientation( void ) {
	float angle = rand() * NI_TWO_PI * ( 1.0f / RAND_MAX );
	// BUG: the offset to -1000..999 is converted as an unsigned number, so the components below 0 come out as about 4.29e9 rather than negative
	NiPoint3 axis;
	axis.x = (float)(unsigned int)( g_kSystemWrapper.GetRandomNumber( 2000 ) - 1000 );
	axis.y = (float)(unsigned int)( g_kSystemWrapper.GetRandomNumber( 2000 ) - 1000 );
	axis.z = (float)(unsigned int)( g_kSystemWrapper.GetRandomNumber( 2000 ) - 1000 );
	axis.Unitize();
	NiMatrix3 turn;
	turn.MakeRotation( angle, axis );
	NiMatrix3 current( GetRotation() );
	SetMatrixRotation( turn * current );
}

/*
================
ObjectClass::SetHailable

Unless a game is loading, tells the object's handlers with a ET_HAILABLE_CHANGE
event. The event of a plain ObjectClass is not saved.
================
*/
// FUNCTION: STBC 0x004364a0
void ObjectClass::SetHailable( bool hailable_ ) {
	hailable = hailable_;
	if ( !g_kUtopiaModule.IsLoading() ) {
		TGBoolEvent *event = new TGBoolEvent;
		event->SetDestination( this );
		event->SetSource( this );
		event->SetEventType( ET_HAILABLE_CHANGE );
		event->SetBool( hailable_ );
		char *className = GetClassName();
		if ( strcmp( className, "ObjectClass" ) == 0 ) {
			event->SetNotSaved( true );
		}
		g_kEventManager.AddEvent( event );
	}
}

/*
================
ObjectClass::SetScannable

Unless a game is loading, tells the object's handlers with a ET_SCANNABLE_CHANGE
event. The event of a plain ObjectClass is not saved.
================
*/
// FUNCTION: STBC 0x00436570
void ObjectClass::SetScannable( bool scannable_ ) {
	scannable = scannable_;
	if ( !g_kUtopiaModule.IsLoading() ) {
		TGBoolEvent *event = new TGBoolEvent;
		event->SetDestination( this );
		event->SetSource( this );
		event->SetEventType( ET_SCANNABLE_CHANGE );
		event->SetBool( scannable_ );
		char *className = GetClassName();
		if ( strcmp( className, "ObjectClass" ) == 0 ) {
			event->SetNotSaved( true );
		}
		g_kEventManager.AddEvent( event );
	}
}
/*
================
ObjectClass::Serialize

The collision flags, the two points of GetWorldBox, the flags that say whether
the object can be hailed and scanned, and the replaced textures.
================
*/
// FUNCTION: STBC 0x00436640
bool ObjectClass::Serialize( TGStream *stream ) {
	if ( !BaseObjectClass::Serialize( stream ) ) {
		return false;
	}

	stream->WriteChar( collisionFlags );
	stream->WriteBool( lastBoxValid );
	stream->WriteFloat( lastBoxMin.x );
	stream->WriteFloat( lastBoxMin.y );
	stream->WriteFloat( lastBoxMin.z );
	stream->WriteFloat( lastBoxMax.x );
	stream->WriteFloat( lastBoxMax.y );
	stream->WriteFloat( lastBoxMax.z );
	stream->WriteBool( hailable );
	stream->WriteBool( scannable );
	SerializeReplacedTextures( stream );
	return true;
}

/*
================
ObjectClass::SerializeReplacedTextures

Writes the replaced textures: the count, then for each the length of its
block and the block.
================
*/
// FUNCTION: STBC 0x004366e0 ?SerializeReplacedTextures@ObjectClass@@UAE_NPAVTGStream@@@Z
bool ObjectClass::SerializeReplacedTextures( TGStream *stream ) {
	stream->WriteInt( numReplacedTextures );
	for ( int i = 0; i < numReplacedTextures; i++ ) {
		char *textures = replacedTextures[i];
		int length = strlen( textures ) + 1;
		length += strlen( textures + length ) + 1;
		stream->WriteLong( length );
		stream->Write( textures, length );
	}
	return true;
}

/*
================
ObjectClass::UnSerialize
================
*/
// FUNCTION: STBC 0x00436760
bool ObjectClass::UnSerialize( TGStream *stream ) {
	if ( !BaseObjectClass::UnSerialize( stream ) ) {
		return false;
	}

	collisionFlags = stream->ReadChar();
	lastBoxValid = stream->ReadBool();
	lastBoxMin.x = stream->ReadFloat();
	lastBoxMin.y = stream->ReadFloat();
	lastBoxMin.z = stream->ReadFloat();
	lastBoxMax.x = stream->ReadFloat();
	lastBoxMax.y = stream->ReadFloat();
	lastBoxMax.z = stream->ReadFloat();
	hailable = stream->ReadBool();
	scannable = stream->ReadBool();
	UnSerializeReplacedTextures( stream );
	return true;
}

/*
================
ObjectClass::UnSerializeReplacedTextures

Reads the replaced textures SerializeReplacedTextures writes.
================
*/
// FUNCTION: STBC 0x004367f0 ?UnSerializeReplacedTextures@ObjectClass@@UAE_NPAVTGStream@@@Z
bool ObjectClass::UnSerializeReplacedTextures( TGStream *stream ) {
	numReplacedTextures = stream->ReadInt();
	if ( numReplacedTextures > 0 ) {
		replacedTextures = (char **)malloc( numReplacedTextures * sizeof( char * ) );
	}
	for ( int i = 0; i < numReplacedTextures; i++ ) {
		int length = stream->ReadLong();
		replacedTextures[i] = (char *)malloc( length );
		stream->Read( replacedTextures[i], length );
	}
	return true;
}

/*
================
ObjectClass::PostFixUp
================
*/
// FUNCTION: STBC 0x00436880
void ObjectClass::PostFixUp( void ) {
	BaseObjectClass::PostFixUp();
	RefreshReplacedTextures();
}
