/*
===============================================================================

	WeaponHitEvent.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "WeaponHitEvent.h"
#include "ObjectClass.h"
#include "ShipClass.h"
#include "NiAVObject.h"
#include "NiMatrix3.h"
#include "TGModelUtils.h"

// A static of an included header: its initialiser with a guard byte, and the exit-time registration.
// FUNCTION: STBC 0x005b90d0 _$E568
// FUNCTION: STBC 0x005b90f0 _$E567

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005b8bd0 _$E36
// FUNCTION: STBC 0x005b8be0 _$E33
// FUNCTION: STBC 0x005b8bf0 _$E35
// FUNCTION: STBC 0x005b8c00 _$E34
// FUNCTION: STBC 0x005b8c10 _$E42
// FUNCTION: STBC 0x005b8c20 _$E39
// FUNCTION: STBC 0x005b8c30 _$E41
// FUNCTION: STBC 0x005b8c40 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005b8c50 _$E87
// FUNCTION: STBC 0x005b8c60 _$E86
// FUNCTION: STBC 0x005b8c70 _$E91
// FUNCTION: STBC 0x005b8c80 _$E90
// FUNCTION: STBC 0x005b8c90 _$E111
// FUNCTION: STBC 0x005b8ca0 _$E110
// FUNCTION: STBC 0x005b8cb0 _$E115
// FUNCTION: STBC 0x005b8cc0 _$E114
// FUNCTION: STBC 0x005b8cd0 _$E119
// FUNCTION: STBC 0x005b8ce0 _$E118
// FUNCTION: STBC 0x005b8cf0 _$E123
// FUNCTION: STBC 0x005b8d00 _$E122
// FUNCTION: STBC 0x005b8d10 _$E129
// FUNCTION: STBC 0x005b8d20 _$E128
// FUNCTION: STBC 0x005b8d30 _$E140
// FUNCTION: STBC 0x005b8d40 _$E139
// FUNCTION: STBC 0x005b8d50 _$E154
// FUNCTION: STBC 0x005b8d60 _$E153
// FUNCTION: STBC 0x005b8d70 _$E159
// FUNCTION: STBC 0x005b8d80 _$E158
// FUNCTION: STBC 0x005b8d90 _$E168
// FUNCTION: STBC 0x005b8da0 _$E167
// FUNCTION: STBC 0x005b8db0 _$E172
// FUNCTION: STBC 0x005b8dc0 _$E171
// FUNCTION: STBC 0x005b8dd0 _$E179
// FUNCTION: STBC 0x005b8de0 _$E178
// FUNCTION: STBC 0x005b8df0 _$E186
// FUNCTION: STBC 0x005b8e00 _$E185
// FUNCTION: STBC 0x005b8e10 _$E196
// FUNCTION: STBC 0x005b8e20 _$E195
// FUNCTION: STBC 0x005b8e30 _$E200
// FUNCTION: STBC 0x005b8e40 _$E199
// FUNCTION: STBC 0x005b8e50 _$E205
// FUNCTION: STBC 0x005b8e60 _$E204
// FUNCTION: STBC 0x005b8e70 _$E210
// FUNCTION: STBC 0x005b8e80 _$E209
// FUNCTION: STBC 0x005b8e90 _$E219
// FUNCTION: STBC 0x005b8ea0 _$E218
// FUNCTION: STBC 0x005b8eb0 _$E223
// FUNCTION: STBC 0x005b8ec0 _$E222
// FUNCTION: STBC 0x005b8ed0 _$E230
// FUNCTION: STBC 0x005b8ee0 _$E229
// FUNCTION: STBC 0x005b8ef0 _$E234
// FUNCTION: STBC 0x005b8f00 _$E233
// FUNCTION: STBC 0x005b8f10 _$E240
// FUNCTION: STBC 0x005b8f20 _$E239
// FUNCTION: STBC 0x005b8f30 _$E244
// FUNCTION: STBC 0x005b8f40 _$E243
// FUNCTION: STBC 0x005b8f50 _$E248
// FUNCTION: STBC 0x005b8f60 _$E247
// FUNCTION: STBC 0x005b8f70 _$E252
// FUNCTION: STBC 0x005b8f80 _$E251
// FUNCTION: STBC 0x005b8f90 _$E256
// FUNCTION: STBC 0x005b8fa0 _$E255
// FUNCTION: STBC 0x005b8fb0 _$E260
// FUNCTION: STBC 0x005b8fc0 _$E259
// FUNCTION: STBC 0x005b8fd0 _$E264
// FUNCTION: STBC 0x005b8fe0 _$E263
// FUNCTION: STBC 0x005b8ff0 _$E268
// FUNCTION: STBC 0x005b9000 _$E267
// FUNCTION: STBC 0x005b9010 _$E272
// FUNCTION: STBC 0x005b9020 _$E271
// FUNCTION: STBC 0x005b9030 _$E276
// FUNCTION: STBC 0x005b9040 _$E275
// FUNCTION: STBC 0x005b9050 _$E281
// FUNCTION: STBC 0x005b9060 _$E280
// FUNCTION: STBC 0x005b9070 _$E286
// FUNCTION: STBC 0x005b9080 _$E285
// FUNCTION: STBC 0x005b9090 _$E290
// FUNCTION: STBC 0x005b90a0 _$E289
// FUNCTION: STBC 0x005b90b0 _$E295
// FUNCTION: STBC 0x005b90c0 _$E294
// FUNCTION: STBC 0x005b9100 _$E299
// FUNCTION: STBC 0x005b9110 _$E298
// FUNCTION: STBC 0x005b9120 _$E303
// FUNCTION: STBC 0x005b9130 _$E302
// FUNCTION: STBC 0x005b9140 _$E307
// FUNCTION: STBC 0x005b9150 _$E306
// FUNCTION: STBC 0x005b9160 _$E311
// FUNCTION: STBC 0x005b9170 _$E310
// FUNCTION: STBC 0x005b9180 _$E316
// FUNCTION: STBC 0x005b9190 _$E315
// FUNCTION: STBC 0x005b91a0 _$E320
// FUNCTION: STBC 0x005b91b0 _$E319
// FUNCTION: STBC 0x005b91c0 _$E324
// FUNCTION: STBC 0x005b91d0 _$E323
// FUNCTION: STBC 0x005b91e0 _$E328
// FUNCTION: STBC 0x005b91f0 _$E327
// FUNCTION: STBC 0x005b9200 _$E334
// FUNCTION: STBC 0x005b9210 _$E333
// FUNCTION: STBC 0x005b9220 _$E339
// FUNCTION: STBC 0x005b9230 _$E338
// FUNCTION: STBC 0x005b9240 _$E344
// FUNCTION: STBC 0x005b9250 _$E343
// FUNCTION: STBC 0x005b9260 _$E348
// FUNCTION: STBC 0x005b9270 _$E347
// FUNCTION: STBC 0x005b9280 _$E353
// FUNCTION: STBC 0x005b9290 _$E352
// FUNCTION: STBC 0x005b92a0 _$E357
// FUNCTION: STBC 0x005b92b0 _$E356
// FUNCTION: STBC 0x005b92c0 _$E361
// FUNCTION: STBC 0x005b92d0 _$E360
// FUNCTION: STBC 0x005b92e0 _$E366
// FUNCTION: STBC 0x005b92f0 _$E365
// FUNCTION: STBC 0x005b9300 _$E370
// FUNCTION: STBC 0x005b9310 _$E369
// FUNCTION: STBC 0x005b9320 _$E375
// FUNCTION: STBC 0x005b9330 _$E374
// FUNCTION: STBC 0x005b9340 _$E379
// FUNCTION: STBC 0x005b9350 _$E378
// FUNCTION: STBC 0x005b9360 _$E383
// FUNCTION: STBC 0x005b9370 _$E382
// FUNCTION: STBC 0x005b9380 _$E388
// FUNCTION: STBC 0x005b9390 _$E387
// FUNCTION: STBC 0x005b93a0 _$E393
// FUNCTION: STBC 0x005b93b0 _$E392
// FUNCTION: STBC 0x005b93c0 _$E397
// FUNCTION: STBC 0x005b93d0 _$E396
// FUNCTION: STBC 0x005b93e0 _$E401
// FUNCTION: STBC 0x005b93f0 _$E400
// FUNCTION: STBC 0x005b9400 _$E406
// FUNCTION: STBC 0x005b9410 _$E405
// FUNCTION: STBC 0x005b9420 _$E410
// FUNCTION: STBC 0x005b9430 _$E409
// FUNCTION: STBC 0x005b9440 _$E414
// FUNCTION: STBC 0x005b9450 _$E413
// FUNCTION: STBC 0x005b9460 _$E418
// FUNCTION: STBC 0x005b9470 _$E417
// FUNCTION: STBC 0x005b9480 _$E422
// FUNCTION: STBC 0x005b9490 _$E421
// FUNCTION: STBC 0x005b94a0 _$E431
// FUNCTION: STBC 0x005b94b0 _$E430
// FUNCTION: STBC 0x005b94c0 _$E436
// FUNCTION: STBC 0x005b94d0 _$E435
// FUNCTION: STBC 0x005b94e0 _$E440
// FUNCTION: STBC 0x005b94f0 _$E439
// FUNCTION: STBC 0x005b9500 _$E445
// FUNCTION: STBC 0x005b9510 _$E444
// FUNCTION: STBC 0x005b9520 _$E450
// FUNCTION: STBC 0x005b9530 _$E449
// FUNCTION: STBC 0x005b9540 _$E520
// FUNCTION: STBC 0x005b9550 _$E519
// FUNCTION: STBC 0x005b9560 _$E525
// FUNCTION: STBC 0x005b9570 _$E524
// FUNCTION: STBC 0x005b9580 _$E529
// FUNCTION: STBC 0x005b9590 _$E528

/*
================
WeaponHitEvent::WeaponHitEvent
================
*/
// FUNCTION: STBC 0x005b8750
WeaponHitEvent::WeaponHitEvent( long id ) : TGEvent( id ) {
	firingObjectID = 0;
	objectHitNormal = NiPoint3::UNIT_X;
	objectHitPoint = NiPoint3::ZERO;
	weaponInstanceID = 0;
	radius = 1.0f;
	condition = 1.0f;
	damage = 0.0f;
	weaponType = 0;
	isHullHit = false;
	firingPlayerID = 0;
	SetEventType( ET_WEAPON_HIT );
}

/*
================
WeaponHitEvent::GetFiringObject

The object that fired, found among every object by its ID.
================
*/
// FUNCTION: STBC 0x005b8880
ObjectClass *WeaponHitEvent::GetFiringObject( void ) {
	return ObjectClass::GetObjectByID( NULL, firingObjectID );
}

/*
================
WeaponHitEvent::SetFiringObject
================
*/
// FUNCTION: STBC 0x005b8890
void WeaponHitEvent::SetFiringObject( ObjectClass *object ) {
	if ( object != NULL ) {
		firingObjectID = object->GetObjID();
	} else {
		firingObjectID = 0;
	}
}

/*
================
WeaponHitEvent::GetTargetObject

The event's destination when it is an object; the object hit.
================
*/
// FUNCTION: STBC 0x005b88b0
ObjectClass *WeaponHitEvent::GetTargetObject( void ) {
	if ( GetDestination() != NULL && GetDestination()->IsTypeOf( CT_OBJECT ) ) {
		return (ObjectClass *)GetDestination();
	}
	return NULL;
}

/*
================
WeaponHitEvent::GetWorldHitPoint
================
*/
// FUNCTION: STBC 0x005b88e0
NiPoint3 WeaponHitEvent::GetWorldHitPoint( void ) {
	if ( GetDestination() == NULL || !GetDestination()->IsTypeOf( CT_OBJECT ) ) {
		return objectHitPoint;
	}
	return TGModelUtils::LocalToWorldPoint( ( (ObjectClass *)GetDestination() )->GetNode(), objectHitPoint );
}

/*
================
WeaponHitEvent::GetWorldHitNormal
================
*/
// FUNCTION: STBC 0x005b8980
NiPoint3 WeaponHitEvent::GetWorldHitNormal( void ) {
	if ( GetDestination() != NULL && GetDestination()->IsTypeOf( CT_OBJECT ) ) {
		return ( (ObjectClass *)GetDestination() )->GetNode()->GetWorldRotate() * objectHitNormal;
	}
	return objectHitNormal;
}

/*
================
WeaponHitEvent::Copy

Copies the hit; the firing object and the weapon instance are not copied.
================
*/
// FUNCTION: STBC 0x005b89d0
bool WeaponHitEvent::Copy( TGEvent *event ) {
	if ( event->IsTypeOf( CT_WEAPON_HIT_EVENT ) ) {
		WeaponHitEvent *other = (WeaponHitEvent *)event;
		objectHitNormal = other->objectHitNormal;
		objectHitPoint = other->objectHitPoint;
		radius = other->radius;
		condition = other->condition;
		damage = other->damage;
		weaponType = other->weaponType;
		isHullHit = other->isHullHit;
		firingPlayerID = other->firingPlayerID;
		return TGEvent::Copy( event );
	}
	return false;
}

/*
================
WeaponHitEvent::Serialize
================
*/
// FUNCTION: STBC 0x005b8a50
bool WeaponHitEvent::Serialize( TGStream *stream ) {
	if ( !TGEvent::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( firingObjectID );
	stream->WriteFloat( objectHitNormal.x );
	stream->WriteFloat( objectHitNormal.y );
	stream->WriteFloat( objectHitNormal.z );
	stream->WriteFloat( objectHitPoint.x );
	stream->WriteFloat( objectHitPoint.y );
	stream->WriteFloat( objectHitPoint.z );
	stream->WriteID( weaponInstanceID );
	stream->WriteFloat( radius );
	stream->WriteFloat( condition );
	stream->WriteFloat( damage );
	stream->WriteInt( weaponType );
	stream->WriteBool( isHullHit );
	stream->WriteLong( firingPlayerID );
	return true;
}

/*
================
WeaponHitEvent::UnSerialize
================
*/
// FUNCTION: STBC 0x005b8b10
bool WeaponHitEvent::UnSerialize( TGStream *stream ) {
	if ( !TGEvent::UnSerialize( stream ) ) {
		return false;
	}
	firingObjectID = stream->ReadID();
	objectHitNormal.x = stream->ReadFloat();
	objectHitNormal.y = stream->ReadFloat();
	objectHitNormal.z = stream->ReadFloat();
	objectHitPoint.x = stream->ReadFloat();
	objectHitPoint.y = stream->ReadFloat();
	objectHitPoint.z = stream->ReadFloat();
	weaponInstanceID = stream->ReadID();
	radius = stream->ReadFloat();
	condition = stream->ReadFloat();
	damage = stream->ReadFloat();
	weaponType = stream->ReadInt();
	isHullHit = stream->ReadBool();
	// written with WriteLong, read back with ReadID
	firingPlayerID = stream->ReadID();
	return true;
}
