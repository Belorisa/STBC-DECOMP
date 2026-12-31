/*
===============================================================================

	BaseObjectClass.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "BaseObjectClass.h"
#include "SetClass.h"
#include "SetManager.h"
#include "UtopiaModule.h"
#include "Game.h"
#include "Episode.h"
#include "Mission.h"
#include "NiMath.h"
#include "NiQuaternion.h"
#include "NiMatrix3.h"
#include "NiGeometry.h"
#include "NiGeometryData.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004326b0 _$E576
// FUNCTION: STBC 0x004326d0 _$E575

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00431fa0 _$E36
// FUNCTION: STBC 0x00431fb0 _$E33
// FUNCTION: STBC 0x00431fc0 _$E35
// FUNCTION: STBC 0x00431fd0 _$E34
// FUNCTION: STBC 0x00431fe0 _$E42
// FUNCTION: STBC 0x00431ff0 _$E39
// FUNCTION: STBC 0x00432000 _$E41
// FUNCTION: STBC 0x00432010 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00432020 _$E87
// FUNCTION: STBC 0x00432030 _$E86
// FUNCTION: STBC 0x00432040 _$E91
// FUNCTION: STBC 0x00432050 _$E90
// FUNCTION: STBC 0x00432060 _$E111
// FUNCTION: STBC 0x00432070 _$E110
// FUNCTION: STBC 0x00432080 _$E115
// FUNCTION: STBC 0x00432090 _$E114
// FUNCTION: STBC 0x004320a0 _$E119
// FUNCTION: STBC 0x004320b0 _$E118
// FUNCTION: STBC 0x004320c0 _$E123
// FUNCTION: STBC 0x004320d0 _$E122
// FUNCTION: STBC 0x004320e0 _$E129
// FUNCTION: STBC 0x004320f0 _$E128
// FUNCTION: STBC 0x00432100 _$E140
// FUNCTION: STBC 0x00432110 _$E139
// FUNCTION: STBC 0x00432120 _$E154
// FUNCTION: STBC 0x00432130 _$E153
// FUNCTION: STBC 0x00432140 _$E159
// FUNCTION: STBC 0x00432150 _$E158
// FUNCTION: STBC 0x00432160 _$E168
// FUNCTION: STBC 0x00432170 _$E167
// FUNCTION: STBC 0x00432180 _$E172
// FUNCTION: STBC 0x00432190 _$E171
// FUNCTION: STBC 0x004321f0 _$E179
// FUNCTION: STBC 0x00432200 _$E178
// FUNCTION: STBC 0x00432210 _$E186
// FUNCTION: STBC 0x00432220 _$E185
// FUNCTION: STBC 0x00432230 _$E196
// FUNCTION: STBC 0x00432240 _$E195
// FUNCTION: STBC 0x00432250 _$E200
// FUNCTION: STBC 0x00432260 _$E199
// FUNCTION: STBC 0x00432270 _$E205
// FUNCTION: STBC 0x00432280 _$E204
// FUNCTION: STBC 0x00432290 _$E210
// FUNCTION: STBC 0x004322a0 _$E209
// FUNCTION: STBC 0x004322b0 _$E219
// FUNCTION: STBC 0x004322c0 _$E218
// FUNCTION: STBC 0x004322d0 _$E223
// FUNCTION: STBC 0x004322e0 _$E222
// FUNCTION: STBC 0x004322f0 _$E230
// FUNCTION: STBC 0x00432300 _$E229
// FUNCTION: STBC 0x00432310 _$E234
// FUNCTION: STBC 0x00432320 _$E233
// FUNCTION: STBC 0x00432330 _$E240
// FUNCTION: STBC 0x00432340 _$E239
// FUNCTION: STBC 0x00432350 _$E244
// FUNCTION: STBC 0x00432360 _$E243
// FUNCTION: STBC 0x00432370 _$E248
// FUNCTION: STBC 0x00432380 _$E247
// FUNCTION: STBC 0x00432390 _$E252
// FUNCTION: STBC 0x004323a0 _$E251
// FUNCTION: STBC 0x004323b0 _$E256
// FUNCTION: STBC 0x004323c0 _$E255
// FUNCTION: STBC 0x004323d0 _$E260
// FUNCTION: STBC 0x004323e0 _$E259
// FUNCTION: STBC 0x004323f0 _$E264
// FUNCTION: STBC 0x00432400 _$E263
// FUNCTION: STBC 0x00432410 _$E268
// FUNCTION: STBC 0x00432420 _$E267
// FUNCTION: STBC 0x00432430 _$E272
// FUNCTION: STBC 0x00432440 _$E271
// FUNCTION: STBC 0x00432450 _$E276
// FUNCTION: STBC 0x00432460 _$E275
// FUNCTION: STBC 0x00432470 _$E281
// FUNCTION: STBC 0x00432480 _$E280
// FUNCTION: STBC 0x00432490 _$E286
// FUNCTION: STBC 0x004324a0 _$E285
// FUNCTION: STBC 0x004324b0 _$E290
// FUNCTION: STBC 0x004324c0 _$E289
// FUNCTION: STBC 0x004324d0 _$E295
// FUNCTION: STBC 0x004324e0 _$E294
// FUNCTION: STBC 0x004324f0 _$E299
// FUNCTION: STBC 0x00432500 _$E298
// FUNCTION: STBC 0x00432510 _$E303
// FUNCTION: STBC 0x00432520 _$E302
// FUNCTION: STBC 0x00432530 _$E307
// FUNCTION: STBC 0x00432540 _$E306
// FUNCTION: STBC 0x00432550 _$E311
// FUNCTION: STBC 0x00432560 _$E310
// FUNCTION: STBC 0x00432570 _$E316
// FUNCTION: STBC 0x00432580 _$E315
// FUNCTION: STBC 0x00432590 _$E320
// FUNCTION: STBC 0x004325a0 _$E319
// FUNCTION: STBC 0x004325b0 _$E324
// FUNCTION: STBC 0x004325c0 _$E323
// FUNCTION: STBC 0x004325d0 _$E328
// FUNCTION: STBC 0x004325e0 _$E327
// FUNCTION: STBC 0x004325f0 _$E334
// FUNCTION: STBC 0x00432600 _$E333
// FUNCTION: STBC 0x00432610 _$E339
// FUNCTION: STBC 0x00432620 _$E338
// FUNCTION: STBC 0x00432630 _$E344
// FUNCTION: STBC 0x00432640 _$E343
// FUNCTION: STBC 0x00432650 _$E348
// FUNCTION: STBC 0x00432660 _$E347
// FUNCTION: STBC 0x00432670 _$E353
// FUNCTION: STBC 0x00432680 _$E352
// FUNCTION: STBC 0x00432690 _$E357
// FUNCTION: STBC 0x004326a0 _$E356
// FUNCTION: STBC 0x004326e0 _$E361
// FUNCTION: STBC 0x004326f0 _$E360
// FUNCTION: STBC 0x00432700 _$E366
// FUNCTION: STBC 0x00432710 _$E365
// FUNCTION: STBC 0x00432720 _$E370
// FUNCTION: STBC 0x00432730 _$E369
// FUNCTION: STBC 0x00432740 _$E375
// FUNCTION: STBC 0x00432750 _$E374
// FUNCTION: STBC 0x00432760 _$E379
// FUNCTION: STBC 0x00432770 _$E378
// FUNCTION: STBC 0x00432780 _$E383
// FUNCTION: STBC 0x00432790 _$E382
// FUNCTION: STBC 0x004327a0 _$E388
// FUNCTION: STBC 0x004327b0 _$E387
// FUNCTION: STBC 0x004327c0 _$E393
// FUNCTION: STBC 0x004327d0 _$E392
// FUNCTION: STBC 0x004327e0 _$E397
// FUNCTION: STBC 0x004327f0 _$E396
// FUNCTION: STBC 0x00432800 _$E401
// FUNCTION: STBC 0x00432810 _$E400
// FUNCTION: STBC 0x00432820 _$E406
// FUNCTION: STBC 0x00432830 _$E405
// FUNCTION: STBC 0x00432840 _$E410
// FUNCTION: STBC 0x00432850 _$E409
// FUNCTION: STBC 0x00432860 _$E414
// FUNCTION: STBC 0x00432870 _$E413
// FUNCTION: STBC 0x00432880 _$E418
// FUNCTION: STBC 0x00432890 _$E417
// FUNCTION: STBC 0x004328a0 _$E422
// FUNCTION: STBC 0x004328b0 _$E421
// FUNCTION: STBC 0x004328c0 _$E431
// FUNCTION: STBC 0x004328d0 _$E430
// FUNCTION: STBC 0x004328e0 _$E436
// FUNCTION: STBC 0x004328f0 _$E435
// FUNCTION: STBC 0x00432900 _$E440
// FUNCTION: STBC 0x00432910 _$E439
// FUNCTION: STBC 0x00432920 _$E445
// FUNCTION: STBC 0x00432930 _$E444
// FUNCTION: STBC 0x00432940 _$E450
// FUNCTION: STBC 0x00432950 _$E449
// FUNCTION: STBC 0x00432960 _$E520
// FUNCTION: STBC 0x00432970 _$E519
// FUNCTION: STBC 0x00432980 _$E525
// FUNCTION: STBC 0x00432990 _$E524
// FUNCTION: STBC 0x004329a0 _$E529
// FUNCTION: STBC 0x004329b0 _$E528

// FUNCTION: STBC 0x00430650 _$E565
// FUNCTION: STBC 0x00430660 _$E561
// FUNCTION: STBC 0x00430670 _$E564
// FUNCTION: STBC 0x00430680 _$E562
// DATA: STBC 0x0097f358
TGEventHandlerTable BaseObjectClass::classHandlers;

/*
================
BaseObjectClass::AddToSet

Adds the object to the set's list of its class type. Derived classes add
it under their own type too and call this.
================
*/
// FUNCTION: STBC 0x004306a0
void BaseObjectClass::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_BASE_OBJECT );
	}
}

/*
================
BaseObjectClass::RemoveFromSet
================
*/
// FUNCTION: STBC 0x004306c0
void BaseObjectClass::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_BASE_OBJECT );
	}
}

/*
================
BaseObjectClass::GetClassObjects

The set's objects of the class and their number; NULL and 0 when there
are none.
================
*/
// FUNCTION: STBC 0x004306e0
BaseObjectClass **BaseObjectClass::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return set->objectTable.GetObjects( CT_BASE_OBJECT, count );
	}
	*count = 0;
	return NULL;
}

/*
================
BaseObjectClass::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x00430710
int BaseObjectClass::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_BASE_OBJECT );
	}
	return 0;
}

/*
================
BaseObjectClass::GetObjectByID

The object with the given ID in the set, or among every object when the
set is NULL; NULL when it is none or not a BaseObjectClass.
================
*/
// FUNCTION: STBC 0x00430730
BaseObjectClass *BaseObjectClass::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_BASE_OBJECT ) ) {
			return (BaseObjectClass *)object;
		}
		return NULL;
	}
	return set->GetClassObject( CT_BASE_OBJECT, id );
}

/*
================
BaseObjectClass::GetObject

The object of the name in the set, or in any set when the set is NULL,
the last set first.
================
*/
// FUNCTION: STBC 0x004307a0 ?GetObjectA@BaseObjectClass@@SAPAV1@PAVSetClass@@PAD@Z
BaseObjectClass *BaseObjectClass::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_BASE_OBJECT, name );
		}
		return object;
	}
	return set->GetClassObject( CT_BASE_OBJECT, name );
}

/*
================
BaseObjectClass::Cast

The object as a BaseObjectClass; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00430800
BaseObjectClass *BaseObjectClass::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_BASE_OBJECT ) ) {
		return (BaseObjectClass *)object;
	}
	return NULL;
}

/*
================
BaseObjectClass::InitObject

What both constructors share: the object starts outside any set, with a
node of its own and no name.
================
*/
// FUNCTION: STBC 0x00430830
void BaseObjectClass::InitObject( void ) {
	lastUpdateTime = -1.0f;
	containingSet = NULL;
	deleteMe = false;
	updated = false;
	name = NULL;
	node = new NiNode;
	displayName.AssignC( "{unspecified display name}" );
}

/*
================
BaseObjectClass::BaseObjectClass
================
*/
// FUNCTION: STBC 0x004308e0 ??0BaseObjectClass@@QAE@J@Z
BaseObjectClass::BaseObjectClass( long id ) : TGEventHandlerObject( id ), displayName( "" ) {
	InitObject();
}

/*
================
BaseObjectClass::BaseObjectClass

An object showing the given NetImmerse object.
================
*/
// FUNCTION: STBC 0x00430a10 ??0BaseObjectClass@@QAE@PAVNiAVObject@@@Z
BaseObjectClass::BaseObjectClass( NiAVObject *object ) : TGEventHandlerObject( 0 ), displayName( "" ) {
	InitObject();
	SetNiObject( object );
}

/*
================
BaseObjectClass::~BaseObjectClass
================
*/
// FUNCTION: STBC 0x00430a90
BaseObjectClass::~BaseObjectClass( void ) {
	delete name;
}

/*
================
BaseObjectClass::Create
================
*/
// FUNCTION: STBC 0x00430b40
BaseObjectClass *BaseObjectClass::Create( NiAVObject *object ) {
	return new BaseObjectClass( object );
}

/*
================
BaseObjectClass::SetNiObject

Replaces what the object shows: the old object leaves the node, the new
one is attached under it.
================
*/
// FUNCTION: STBC 0x00430b70
void BaseObjectClass::SetNiObject( NiAVObject *object ) {
	if ( niObject != NULL && node != NULL ) {
		node->DetachChild( niObject );
	}
	niObject = object;
	if ( object != NULL && node != NULL ) {
		node->AttachChild( object, false );
		node->UpdateProperties();
	}
}

/*
================
BaseObjectClass::AttachObject

Attaches another object's node under this object's, so that it follows
this object.
================
*/
// FUNCTION: STBC 0x00430c10
void BaseObjectClass::AttachObject( BaseObjectClass *object ) {
	if ( object != NULL && node != NULL ) {
		node->AttachChild( object->node, true );
	}
}

/*
================
BaseObjectClass::IsObjectAttached

True when the other object's node is a child of this object's.
================
*/
// FUNCTION: STBC 0x00430c30
bool BaseObjectClass::IsObjectAttached( BaseObjectClass *object ) {
	NiNode *parent = node;
	NiNode *child = object->node;
	if ( parent != NULL && child != NULL ) {
		for ( unsigned int i = 0; i < parent->GetArrayCount(); i++ ) {
			if ( parent->GetAt( i ) == child ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
BaseObjectClass::DetachObject

Takes another object's node from under this object's and puts it back
under the scene root of the other object's set.
================
*/
// FUNCTION: STBC 0x00430c80
void BaseObjectClass::DetachObject( BaseObjectClass *object ) {
	if ( object != NULL && node != NULL ) {
		NiNode *objectNode = object->node;
		if ( objectNode != NULL ) {
			node->DetachChild( objectNode );
			SetClass *set = object->containingSet;
			if ( set != NULL && set->GetSceneRoot() != NULL ) {
				set->GetSceneRoot()->AttachChild( objectNode, false );
			}
		}
	}
}

/*
================
BaseObjectClass::Update
================
*/
// FUNCTION: STBC 0x00430cf0
void BaseObjectClass::Update( float time ) {
	lastUpdateTime = time;
	UpdateNode( time );
}

/*
================
BaseObjectClass::UpdateNode

Updates the node, once the object is in a set.
================
*/
// FUNCTION: STBC 0x00430d10
void BaseObjectClass::UpdateNode( float time ) {
	if ( containingSet != NULL ) {
		node->Update( time );
	}
}

/*
================
BaseObjectClass::UpdateNodeOnly
================
*/
// FUNCTION: STBC 0x00430d30
void BaseObjectClass::UpdateNodeOnly( void ) {
	if ( node != NULL ) {
		node->Update( 0.0f );
	}
}

/*
================
BaseObjectClass::ContainsNode

Whether the node is the object's own or lies under it.
================
*/
// FUNCTION: STBC 0x00430d40 ?ContainsNode@BaseObjectClass@@QAE_NPAVNiAVObject@@@Z
bool BaseObjectClass::ContainsNode( NiAVObject *target ) {
	return ContainsNode( target, node );
}

/*
================
BaseObjectClass::ContainsNode

Whether the node is the root or lies under it.
================
*/
// FUNCTION: STBC 0x00430d60 ?ContainsNode@BaseObjectClass@@QAE_NPAVNiAVObject@@0@Z
bool BaseObjectClass::ContainsNode( NiAVObject *target, NiAVObject *root ) {
	if ( root == target ) {
		return true;
	}
	NiNode *parent = NiDynamicCast( NiNode, root );
	bool found = false;
	if ( parent != NULL ) {
		for ( unsigned int i = 0; i < parent->GetArrayCount(); i++ ) {
			NiAVObject *child = parent->GetAt( i );
			if ( NiIsKindOf( NiNode, child ) && ContainsNode( target, child ) ) {
				found = true;
				break;
			}
		}
	}
	return found;
}

/*
================
BaseObjectClass::SetContainingSet

Attaches the object's node under the set's scene root.
================
*/
// FUNCTION: STBC 0x00430e20
void BaseObjectClass::SetContainingSet( SetClass *set ) {
	containingSet = set;
	if ( set != NULL ) {
		set->GetSceneRoot()->AttachChild( node, true );
	}
}

/*
================
BaseObjectClass::SetTranslateXYZ
================
*/
// FUNCTION: STBC 0x00430e50
void BaseObjectClass::SetTranslateXYZ( float x, float y, float z ) {
	if ( node != NULL ) {
		node->SetTranslate( NiPoint3( x, y, z ) );
	}
}

/*
================
BaseObjectClass::GetTranslate

The node's translation; the origin when there is no node.
================
*/
// FUNCTION: STBC 0x00430e70
const TGPoint3 &BaseObjectClass::GetTranslate( void ) {
	if ( node != NULL ) {
		return static_cast<const TGPoint3 &>( node->GetTranslate() );
	}
	return TGPoint3::ZERO;
}

/*
================
BaseObjectClass::GetWorldLocation

The node's world translation; the origin when there is no node.
================
*/
// FUNCTION: STBC 0x00430e90
const TGPoint3 &BaseObjectClass::GetWorldLocation( void ) {
	if ( node != NULL ) {
		return static_cast<const TGPoint3 &>( node->GetWorldTranslate() );
	}
	return TGPoint3::ZERO;
}

/*
================
BaseObjectClass::SetScale

A negative scale is stored as its magnitude.
================
*/
// FUNCTION: STBC 0x00430eb0
void BaseObjectClass::SetScale( float scale ) {
	if ( node != NULL ) {
		node->SetScale( scale );
	}
}

/*
================
BaseObjectClass::GetScale
================
*/
// FUNCTION: STBC 0x00430ee0
float BaseObjectClass::GetScale( void ) {
	if ( node != NULL ) {
		return node->GetScale();
	}
	return 1.0f;
}

/*
================
BaseObjectClass::SetAngleAxisRotation

Sets the node's rotation to the given angle, in radians, about the axis.
================
*/
// FUNCTION: STBC 0x00430f00
void BaseObjectClass::SetAngleAxisRotation( float angle, float x, float y, float z ) {
	if ( node != NULL ) {
		NiMatrix3 rotation;
		rotation.MakeRotation( angle, NiPoint3( x, y, z ) );
		node->SetRotate( rotation );
	}
}

/*
================
BaseObjectClass::SetMatrixRotation
================
*/
// FUNCTION: STBC 0x00430f50 ?SetMatrixRotation@BaseObjectClass@@UAEXABVNiMatrix3@@@Z
void BaseObjectClass::SetMatrixRotation( const NiMatrix3 &matrix ) {
	if ( node != NULL ) {
		node->SetRotate( matrix );
	}
}

/*
================
BaseObjectClass::GetRotation

The node's rotation; the identity when there is no node.
================
*/
// FUNCTION: STBC 0x00430f70
const TGMatrix3 &BaseObjectClass::GetRotation( void ) {
	if ( node != NULL ) {
		return static_cast<const TGMatrix3 &>( node->GetRotate() );
	}
	return static_cast<const TGMatrix3 &>( NiMatrix3::IDENTITY );
}

/*
================
BaseObjectClass::GetWorldRotation

The node's world rotation; the identity when there is no node.
================
*/
// FUNCTION: STBC 0x00430f90
const TGMatrix3 &BaseObjectClass::GetWorldRotation( void ) {
	if ( node != NULL ) {
		return static_cast<const TGMatrix3 &>( node->GetWorldRotate() );
	}
	return static_cast<const TGMatrix3 &>( NiMatrix3::IDENTITY );
}

/*
================
BaseObjectClass::Rotate

Turns the object by the rotation, given in world space.
================
*/
// FUNCTION: STBC 0x00430fb0 ?Rotate@BaseObjectClass@@UAEXABVNiMatrix3@@@Z
void BaseObjectClass::Rotate( const NiMatrix3 &matrix ) {
	if ( node != NULL ) {
		NiMatrix3 rotation = node->GetWorldRotate().Inverse() * matrix * node->GetWorldRotate();
		rotation = node->GetRotate() * rotation;
		rotation.Reorthogonalize();
		node->SetRotate( rotation );
	}
}

/*
================
BaseObjectClass::Compare

Zero when the object has the ID; positive when the ID sorts after the
object's, negative when before.
================
*/
// FUNCTION: STBC 0x00431030 ?Compare@BaseObjectClass@@QAEHJ@Z
int BaseObjectClass::Compare( long id_ ) {
	if ( id_ == GetObjID() ) {
		return 0;
	}
	return id_ < GetObjID() ? -1 : 1;
}

/*
================
BaseObjectClass::GetNodeTranslate

The translation of the named node of the object's animation; the origin
when there is no such node.
================
*/
// FUNCTION: STBC 0x00431060
TGPoint3 BaseObjectClass::GetNodeTranslate( char *nodeName ) {
	TGAnimNode *animNode = BaseObjectClass::GetAnimNode();
	if ( animNode != NULL ) {
		NiNode *namedNode = NiDynamicCast( NiNode, animNode->GetObjectByName( nodeName ) );
		if ( namedNode != NULL ) {
			return namedNode->GetTranslate();
		}
	}
	return TGPoint3::ZERO;
}

/*
================
BaseObjectClass::GetNodeRotation

The rotation of the named node of the object's animation; the identity
when there is no such node.
================
*/
// FUNCTION: STBC 0x00431130
TGMatrix3 BaseObjectClass::GetNodeRotation( char *nodeName ) {
	TGAnimNode *animNode = BaseObjectClass::GetAnimNode();
	if ( animNode != NULL ) {
		NiNode *namedNode = NiDynamicCast( NiNode, animNode->GetObjectByName( nodeName ) );
		if ( namedNode != NULL ) {
			return namedNode->GetRotate();
		}
	}
	return NiMatrix3::IDENTITY;
}

/*
================
BaseObjectClass::AlignToVectors

Turns the object by the turn that takes its own forward and up onto the given ones.
================
*/
// FUNCTION: STBC 0x004311f0 ?AlignToVectors@BaseObjectClass@@QAEXABVNiPoint3@@0@Z
void BaseObjectClass::AlignToVectors( const NiPoint3 &forward, const NiPoint3 &up ) {
	NiMatrix3 turn = GetAlignmentMatrix( forward, up );
	Rotate( turn );
}

/*
================
BaseObjectClass::GetAlignmentMatrix

The matrix of the turn from the object's world frame to the given one.
================
*/
// FUNCTION: STBC 0x00431220
NiMatrix3 BaseObjectClass::GetAlignmentMatrix( const NiPoint3 &forward, const NiPoint3 &up ) {
	NiMatrix3 matrix( NiMatrix3::IDENTITY );
	NiQuaternion turn = GetAlignmentQuaternion( forward, up );
	turn.ToRotation( matrix );
	return matrix;
}

/*
================
BaseObjectClass::GetAlignmentQuaternion

The turn from the object's world frame to the given one.
================
*/
// FUNCTION: STBC 0x00431280
NiQuaternion BaseObjectClass::GetAlignmentQuaternion( const NiPoint3 &forward, const NiPoint3 &up ) {
	return GetTurnBetweenFrames( GetWorldForward(), GetWorldUp(), forward, up );
}

/*
================
BaseObjectClass::GetAlignmentRotationVector

The turn as a vector: its axis scaled by minus its angle.
================
*/
// FUNCTION: STBC 0x004312d0
NiPoint3 BaseObjectClass::GetAlignmentRotationVector( const NiPoint3 &forward, const NiPoint3 &up ) {
	NiQuaternion turn = GetAlignmentQuaternion( forward, up );
	float angle;
	NiPoint3 axis;
	turn.ToAngleAxis( angle, axis );
	axis *= -angle;
	return axis;
}

/*
================
GetTurnBetweenFrames

The turn that takes fromForward onto toForward and then the turned fromUp
onto toUp. A turn between parallel directions has no axis: it turns about
the direction's up instead.
================
*/
// FUNCTION: STBC 0x00431340
NiQuaternion GetTurnBetweenFrames( const NiPoint3 &fromForward, const NiPoint3 &fromUp, const NiPoint3 &toForward, const NiPoint3 &toUp ) {
	NiPoint3 axis;
	float angle;
	GetTurnBetween( angle, axis, fromForward, toForward );
	if ( axis == NiPoint3::ZERO ) {
		axis = fromUp;
	}
	NiQuaternion first;
	first.FromAngleAxis( -angle, axis );
	NiMatrix3 rotation;
	first.ToRotation( rotation );
	NiPoint3 turnedUp = rotation * fromUp;

	GetTurnBetween( angle, axis, turnedUp, toUp );
	if ( axis == NiPoint3::ZERO ) {
		axis = toForward;
	}
	NiQuaternion second;
	second.FromAngleAxis( -angle, axis );
	first = second * first;
	return first;
}

/*
================
GetTurnBetween

The angle, and the unit axis, of the turn that takes from onto to; a zero
axis when they are parallel.
================
*/
// FUNCTION: STBC 0x004314b0
void GetTurnBetween( float &angle, NiPoint3 &axis, const NiPoint3 &from, const NiPoint3 &to ) {
	axis = to.Cross( from );
	axis.Unitize();
	angle = NiACos( from.Dot( to ) );
}

/*
================
BaseObjectClass::SetName

Renames the object in its set and takes the display name from the first
localisation database that knows the name: the mission's, the episode's,
the game's. Without one the name is its own display name.
================
*/
// FUNCTION: STBC 0x004315c0 ?SetName@BaseObjectClass@@UAEXPAD@Z
void BaseObjectClass::SetName( char *name_ ) {
	if ( name_ == name ) {
		return;
	}
	if ( name != NULL ) {
		if ( containingSet != NULL ) {
			containingSet->RenameObject( name, name_ );
		}
		delete name;
		name = NULL;
	}
	if ( name_ != NULL ) {
		// MATCH-PENDING: R17, the single-use local `length` is shown by the register priorities alone,
		// as in SetFloatVarEvent::SetName: retail keeps the game in edi and the episode in ebp (0x431652)
		int length = strlen( name_ );
		name = new char[length + 1];
		strcpy( name, name_ );
		Game *game = Game::GetCurrentGame();
		if ( game != NULL ) {
			Episode *episode = game->GetCurrentEpisode();
			if ( episode != NULL ) {
				Mission *mission = episode->GetCurrentMission();
				if ( mission != NULL ) {
					TGLocalizationDatabase *database = mission->GetDatabase();
					if ( database != NULL && database->HasString( name ) ) {
						TGString *display = database->GetString( name );
						if ( display != NULL ) {
							SetDisplayName( display );
							return;
						}
					}
				}
				TGLocalizationDatabase *database = episode->GetDatabase();
				if ( database != NULL && database->HasString( name ) ) {
					TGString *display = database->GetString( name );
					if ( display != NULL ) {
						SetDisplayName( display );
						return;
					}
				}
			}
			TGLocalizationDatabase *database = game->GetDatabase();
			if ( database != NULL && database->HasString( name ) ) {
				TGString *display = database->GetString( name );
				if ( display != NULL ) {
					SetDisplayName( display );
					return;
				}
			}
		}
		TGString displayName( name );
		SetDisplayName( &displayName );
	} else {
		TGString displayName( "" );
		SetDisplayName( &displayName );
	}
}

/*
================
BaseObjectClass::SetDisplayName

Unless a game is loading, tells the object's handlers at once with an
ET_NAME_CHANGE event. The event of a plain ObjectClass is not saved.
================
*/
// FUNCTION: STBC 0x00431780
void BaseObjectClass::SetDisplayName( TGString *displayName_ ) {
	displayName = *displayName_;
	if ( !g_kUtopiaModule.IsLoading() ) {
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_NAME_CHANGE );
		event->SetDestination( this );
		event->SetSource( this );
		char *className = GetClassName();
		if ( strcmp( className, "ObjectClass" ) == 0 ) {
			event->SetNotSaved( true );
		}
		g_kEventManager.ProcessEvent( event );
		delete event;
	}
}

/*
================
BaseObjectClass::RemovePropertyFromTree
================
*/
// FUNCTION: STBC 0x00431850
void BaseObjectClass::RemovePropertyFromTree( NiAVObject *object, int type ) {
	// BUG: the object is used before the NULL test below
	object->RemoveProperty( type );
	if ( NiIsKindOf( NiNode, object ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			NiAVObject *child = node->GetAt( i );
			if ( child != NULL ) {
				RemovePropertyFromTree( child, type );
			}
		}
	}
}

/*
================
BaseObjectClass::MarkGeometryChanged

Counts the model data of every geometry under the object as changed, so the
renderer reads it again. A NULL object is the object's own NetImmerse object.
================
*/
// FUNCTION: STBC 0x00431910
void BaseObjectClass::MarkGeometryChanged( NiAVObject *object ) {
	if ( object == NULL ) {
		object = niObject;
	}
	NiGeometry *geometry = NiDynamicCast( NiGeometry, object );
	if ( geometry != NULL ) {
		geometry->GetModelDataPointer()->IncRevisionID();
	}
	NiNode *parent = NiDynamicCast( NiNode, object );
	if ( parent != NULL ) {
		for ( unsigned int i = 0; i < parent->GetArrayCount(); i++ ) {
			NiAVObject *child = parent->GetAt( i );
			if ( child != NULL ) {
				MarkGeometryChanged( child );
			}
		}
	}
}

/*
================
BaseObjectClass::GetWorldForward

The object's forward direction in world space.
================
*/
// FUNCTION: STBC 0x004319d0
NiPoint3 BaseObjectClass::GetWorldForward( void ) {
	if ( node == NULL ) {
		return NiPoint3::ZERO;
	}
	// retail builds the product in a temporary and copies it into the result
	return NiPoint3( node->GetWorldRotate() * g_kModelForward );
}

/*
================
BaseObjectClass::GetWorldUp

The object's up direction in world space.
================
*/
// FUNCTION: STBC 0x00431a30
NiPoint3 BaseObjectClass::GetWorldUp( void ) {
	if ( node == NULL ) {
		return NiPoint3::ZERO;
	}
	// retail builds the product in a temporary and copies it into the result
	return NiPoint3( node->GetWorldRotate() * g_kModelUp );
}

/*
================
BaseObjectClass::GetWorldRight

The object's right direction in world space.
================
*/
// FUNCTION: STBC 0x00431a90
NiPoint3 BaseObjectClass::GetWorldRight( void ) {
	if ( node == NULL ) {
		return NiPoint3::ZERO;
	}
	// retail builds the product in a temporary and copies it into the result
	return NiPoint3( node->GetWorldRotate() * g_kModelRight );
}

/*
================
BaseObjectClass::Serialize

The node is saved by its address, which UnSerialize files the loaded
node under; the node's parent likewise, for PostFixUp to attach it again.
================
*/
// FUNCTION: STBC 0x00431af0
bool BaseObjectClass::Serialize( TGStream *stream ) {
	if ( !TGEventHandlerObject::Serialize( stream ) ) {
		return false;
	}

	stream->WriteFloat( lastUpdateTime );
	stream->WritePointer( (long)(NiNode *)node );
	stream->WriteBool( deleteMe );
	stream->WriteBool( updated );
	stream->WriteAllocatedString( name );
	displayName.Serialize( stream );

	if ( node != NULL && node->GetParent() != NULL ) {
		stream->WriteBool( true );
		stream->WritePointer( (long)node->GetParent() );
	} else {
		stream->WriteBool( false );
	}
	stream->WriteBool( IsHidden() );

	TGMatrix3 rotation = GetRotation();
	TGPoint3 translation = GetTranslate();
	stream->WriteFloat( rotation.GetEntry( 0, 0 ) );
	stream->WriteFloat( rotation.GetEntry( 0, 1 ) );
	stream->WriteFloat( rotation.GetEntry( 0, 2 ) );
	stream->WriteFloat( rotation.GetEntry( 1, 0 ) );
	stream->WriteFloat( rotation.GetEntry( 1, 1 ) );
	stream->WriteFloat( rotation.GetEntry( 1, 2 ) );
	stream->WriteFloat( rotation.GetEntry( 2, 0 ) );
	stream->WriteFloat( rotation.GetEntry( 2, 1 ) );
	stream->WriteFloat( rotation.GetEntry( 2, 2 ) );
	stream->WriteFloat( translation.x );
	stream->WriteFloat( translation.y );
	stream->WriteFloat( translation.z );
	stream->WriteFloat( GetScale() );
	return true;
}

/*
================
BaseObjectClass::UnSerialize

Files the node under its saved address. Until PostFixUp the containing
set holds the saved address of the node's parent.
================
*/
// FUNCTION: STBC 0x00431cd0
bool BaseObjectClass::UnSerialize( TGStream *stream ) {
	if ( !TGEventHandlerObject::UnSerialize( stream ) ) {
		return false;
	}

	GetAnimNode();		// the result is not used
	lastUpdateTime = stream->ReadFloat();
	g_kTGPointerMap.Add( stream->ReadPointer(), node );
	deleteMe = stream->ReadBool();
	updated = stream->ReadBool();
	name = stream->ReadAllocatedString( -1 );
	displayName.UnSerialize( stream );

	if ( stream->ReadBool() ) {
		containingSet = (SetClass *)stream->ReadPointer();
	}
	loadedHidden = stream->ReadBool();

	NiMatrix3 rotation;
	NiPoint3 translation;
	rotation.SetEntry( 0, 0, stream->ReadFloat() );
	rotation.SetEntry( 0, 1, stream->ReadFloat() );
	rotation.SetEntry( 0, 2, stream->ReadFloat() );
	rotation.SetEntry( 1, 0, stream->ReadFloat() );
	rotation.SetEntry( 1, 1, stream->ReadFloat() );
	rotation.SetEntry( 1, 2, stream->ReadFloat() );
	rotation.SetEntry( 2, 0, stream->ReadFloat() );
	rotation.SetEntry( 2, 1, stream->ReadFloat() );
	rotation.SetEntry( 2, 2, stream->ReadFloat() );
	translation.x = stream->ReadFloat();
	translation.y = stream->ReadFloat();
	translation.z = stream->ReadFloat();
	SetMatrixRotation( rotation );
	SetTranslate( &translation );
	SetScale( stream->ReadFloat() );
	return true;
}

/*
================
BaseObjectClass::FixUpPointers

Until PostFixUp the containing set holds the set's saved address; fails
while the set has not been loaded.
================
*/
// FUNCTION: STBC 0x00431e20
bool BaseObjectClass::FixUpPointers( void ) {
	if ( !TGEventHandlerObject::FixUpPointers() ) {
		return false;
	}
	if ( containingSet != NULL && g_kTGPointerMap.Find( (long)containingSet ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
BaseObjectClass::PostFixUp

Until here the containing set holds the saved address of the node's
parent: the node is attached to the loaded parent again, and its hidden
state, rotation and translation are restored.
================
*/
// FUNCTION: STBC 0x00431e90
void BaseObjectClass::PostFixUp( void ) {
	TGMatrix3 rotation = GetRotation();
	TGPoint3 translation = GetTranslate();

	TGEventHandlerObject::PostFixUp();
	if ( containingSet != NULL ) {
		( (NiNode *)g_kTGPointerMap.Find( (long)containingSet ) )->AttachChild( node, false );
	}
	containingSet = NULL;

	SetHidden( loadedHidden );
	SetMatrixRotation( &rotation );
	SetTranslate( translation );
	UpdateNodeOnly();
}
