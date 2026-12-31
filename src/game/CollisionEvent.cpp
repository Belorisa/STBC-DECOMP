/*
===============================================================================

	CollisionEvent.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "CollisionEvent.h"
#include "ObjectClass.h"
#include "NiMatrix3.h"
#include "TGModelUtils.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00587ac0 _$E555
// FUNCTION: STBC 0x00587ae0 _$E554

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00587570 _$E36
// FUNCTION: STBC 0x00587580 _$E33
// FUNCTION: STBC 0x00587590 _$E35
// FUNCTION: STBC 0x005875a0 _$E34
// FUNCTION: STBC 0x005875b0 _$E42
// FUNCTION: STBC 0x005875c0 _$E39
// FUNCTION: STBC 0x005875d0 _$E41
// FUNCTION: STBC 0x005875e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005875f0 _$E87
// FUNCTION: STBC 0x00587600 _$E86
// FUNCTION: STBC 0x00587610 _$E91
// FUNCTION: STBC 0x00587620 _$E90
// FUNCTION: STBC 0x00587630 _$E111
// FUNCTION: STBC 0x00587640 _$E110
// FUNCTION: STBC 0x00587650 _$E115
// FUNCTION: STBC 0x00587660 _$E114
// FUNCTION: STBC 0x00587670 _$E119
// FUNCTION: STBC 0x00587680 _$E118
// FUNCTION: STBC 0x00587690 _$E123
// FUNCTION: STBC 0x005876a0 _$E122
// FUNCTION: STBC 0x005876b0 _$E129
// FUNCTION: STBC 0x005876c0 _$E128
// FUNCTION: STBC 0x005876d0 _$E140
// FUNCTION: STBC 0x005876e0 _$E139
// FUNCTION: STBC 0x005876f0 _$E154
// FUNCTION: STBC 0x00587700 _$E153
// FUNCTION: STBC 0x00587710 _$E159
// FUNCTION: STBC 0x00587720 _$E158
// FUNCTION: STBC 0x00587730 _$E168
// FUNCTION: STBC 0x00587740 _$E167
// FUNCTION: STBC 0x00587750 _$E172
// FUNCTION: STBC 0x00587760 _$E171
// FUNCTION: STBC 0x00587770 _$E179
// FUNCTION: STBC 0x00587780 _$E178
// FUNCTION: STBC 0x00587790 _$E186
// FUNCTION: STBC 0x005877a0 _$E185
// FUNCTION: STBC 0x005877b0 _$E196
// FUNCTION: STBC 0x005877c0 _$E195
// FUNCTION: STBC 0x005877d0 _$E200
// FUNCTION: STBC 0x005877e0 _$E199
// FUNCTION: STBC 0x005877f0 _$E205
// FUNCTION: STBC 0x00587800 _$E204
// FUNCTION: STBC 0x00587810 _$E210
// FUNCTION: STBC 0x00587820 _$E209
// FUNCTION: STBC 0x00587830 _$E219
// FUNCTION: STBC 0x00587840 _$E218
// FUNCTION: STBC 0x00587880 _$E223
// FUNCTION: STBC 0x00587890 _$E222
// FUNCTION: STBC 0x005878a0 _$E230
// FUNCTION: STBC 0x005878b0 _$E229
// FUNCTION: STBC 0x005878c0 _$E234
// FUNCTION: STBC 0x005878d0 _$E233
// FUNCTION: STBC 0x005878e0 _$E240
// FUNCTION: STBC 0x005878f0 _$E239
// FUNCTION: STBC 0x00587900 _$E244
// FUNCTION: STBC 0x00587910 _$E243
// FUNCTION: STBC 0x00587920 _$E248
// FUNCTION: STBC 0x00587930 _$E247
// FUNCTION: STBC 0x00587940 _$E252
// FUNCTION: STBC 0x00587950 _$E251
// FUNCTION: STBC 0x00587960 _$E256
// FUNCTION: STBC 0x00587970 _$E255
// FUNCTION: STBC 0x00587980 _$E260
// FUNCTION: STBC 0x00587990 _$E259
// FUNCTION: STBC 0x005879a0 _$E264
// FUNCTION: STBC 0x005879b0 _$E263
// FUNCTION: STBC 0x005879c0 _$E268
// FUNCTION: STBC 0x005879d0 _$E267
// FUNCTION: STBC 0x005879e0 _$E272
// FUNCTION: STBC 0x005879f0 _$E271
// FUNCTION: STBC 0x00587a00 _$E276
// FUNCTION: STBC 0x00587a10 _$E275
// FUNCTION: STBC 0x00587a20 _$E281
// FUNCTION: STBC 0x00587a30 _$E280
// FUNCTION: STBC 0x00587a40 _$E286
// FUNCTION: STBC 0x00587a50 _$E285
// FUNCTION: STBC 0x00587a60 _$E290
// FUNCTION: STBC 0x00587a70 _$E289
// FUNCTION: STBC 0x00587a80 _$E295
// FUNCTION: STBC 0x00587a90 _$E294
// FUNCTION: STBC 0x00587aa0 _$E299
// FUNCTION: STBC 0x00587ab0 _$E298
// FUNCTION: STBC 0x00587af0 _$E303
// FUNCTION: STBC 0x00587b00 _$E302
// FUNCTION: STBC 0x00587b10 _$E307
// FUNCTION: STBC 0x00587b20 _$E306
// FUNCTION: STBC 0x00587b30 _$E311
// FUNCTION: STBC 0x00587b40 _$E310
// FUNCTION: STBC 0x00587b50 _$E316
// FUNCTION: STBC 0x00587b60 _$E315
// FUNCTION: STBC 0x00587b70 _$E320
// FUNCTION: STBC 0x00587b80 _$E319
// FUNCTION: STBC 0x00587b90 _$E324
// FUNCTION: STBC 0x00587ba0 _$E323
// FUNCTION: STBC 0x00587bb0 _$E328
// FUNCTION: STBC 0x00587bc0 _$E327
// FUNCTION: STBC 0x00587bd0 _$E334
// FUNCTION: STBC 0x00587be0 _$E333
// FUNCTION: STBC 0x00587bf0 _$E339
// FUNCTION: STBC 0x00587c00 _$E338
// FUNCTION: STBC 0x00587c10 _$E344
// FUNCTION: STBC 0x00587c20 _$E343
// FUNCTION: STBC 0x00587c30 _$E348
// FUNCTION: STBC 0x00587c40 _$E347
// FUNCTION: STBC 0x00587c50 _$E353
// FUNCTION: STBC 0x00587c60 _$E352
// FUNCTION: STBC 0x00587c70 _$E357
// FUNCTION: STBC 0x00587c80 _$E356
// FUNCTION: STBC 0x00587c90 _$E361
// FUNCTION: STBC 0x00587ca0 _$E360
// FUNCTION: STBC 0x00587cb0 _$E366
// FUNCTION: STBC 0x00587cc0 _$E365
// FUNCTION: STBC 0x00587cd0 _$E370
// FUNCTION: STBC 0x00587ce0 _$E369
// FUNCTION: STBC 0x00587cf0 _$E375
// FUNCTION: STBC 0x00587d00 _$E374
// FUNCTION: STBC 0x00587d10 _$E379
// FUNCTION: STBC 0x00587d20 _$E378
// FUNCTION: STBC 0x00587d30 _$E383
// FUNCTION: STBC 0x00587d40 _$E382
// FUNCTION: STBC 0x00587d50 _$E388
// FUNCTION: STBC 0x00587d60 _$E387
// FUNCTION: STBC 0x00587d70 _$E393
// FUNCTION: STBC 0x00587d80 _$E392
// FUNCTION: STBC 0x00587d90 _$E397
// FUNCTION: STBC 0x00587da0 _$E396
// FUNCTION: STBC 0x00587db0 _$E401
// FUNCTION: STBC 0x00587dc0 _$E400
// FUNCTION: STBC 0x00587dd0 _$E406
// FUNCTION: STBC 0x00587de0 _$E405
// FUNCTION: STBC 0x00587df0 _$E410
// FUNCTION: STBC 0x00587e00 _$E409
// FUNCTION: STBC 0x00587e10 _$E414
// FUNCTION: STBC 0x00587e20 _$E413
// FUNCTION: STBC 0x00587e30 _$E418
// FUNCTION: STBC 0x00587e40 _$E417
// FUNCTION: STBC 0x00587e50 _$E422
// FUNCTION: STBC 0x00587e60 _$E421
// FUNCTION: STBC 0x00587e70 _$E431
// FUNCTION: STBC 0x00587e80 _$E430
// FUNCTION: STBC 0x00587e90 _$E436
// FUNCTION: STBC 0x00587ea0 _$E435
// FUNCTION: STBC 0x00587eb0 _$E440
// FUNCTION: STBC 0x00587ec0 _$E439
// FUNCTION: STBC 0x00587ed0 _$E445
// FUNCTION: STBC 0x00587ee0 _$E444
// FUNCTION: STBC 0x00587ef0 _$E450
// FUNCTION: STBC 0x00587f00 _$E449
// FUNCTION: STBC 0x00587f10 _$E520
// FUNCTION: STBC 0x00587f20 _$E519
// FUNCTION: STBC 0x00587f30 _$E525
// FUNCTION: STBC 0x00587f40 _$E524
// FUNCTION: STBC 0x00587f50 _$E529
// FUNCTION: STBC 0x00587f60 _$E528

/*
================
CollisionEvent::CollisionEvent
================
*/
// FUNCTION: STBC 0x00586d00
CollisionEvent::CollisionEvent( long id ) :
	TGEvent( id ),
	collisionForce( 0.0f ) {
}

/*
================
CollisionEvent::~CollisionEvent

Frees the points of contact.
================
*/
// FUNCTION: STBC 0x00586e20
CollisionEvent::~CollisionEvent( void ) {
	for ( unsigned int i = 0; i < points.GetSize(); i++ ) {
		delete points.GetAt( i );
	}
}

/*
================
CollisionEvent::Copy

Copies the event's state and adds copies of the other event's points of
contact; the other event's array is taken to have no holes.
================
*/
// FUNCTION: STBC 0x00586e70
bool CollisionEvent::Copy( TGEvent *event ) {
	bool result = TGEvent::Copy( event );
	CollisionEvent *other = (CollisionEvent *)event;
	for ( unsigned int i = 0; i < other->points.GetSize(); i++ ) {
		points.Add( new NiPoint3( *other->points.GetAt( i ) ) );
	}
	return result;
}

/*
================
CollisionEvent::Serialize
================
*/
// FUNCTION: STBC 0x00586fb0
bool CollisionEvent::Serialize( TGStream *stream ) {
	bool result = TGEvent::Serialize( stream );
	if ( result ) {
		stream->WriteInt( GetNumPoints() );
		for ( unsigned int i = 0; i < points.GetSize(); i++ ) {
			NiPoint3 *point = points.GetAt( i );
			if ( point != NULL ) {
				stream->WriteFloat( point->x );
				stream->WriteFloat( point->y );
				stream->WriteFloat( point->z );
			}
		}
		stream->WriteFloat( collisionForce );
	}
	return result;
}

/*
================
CollisionEvent::UnSerialize
================
*/
// FUNCTION: STBC 0x00587030
bool CollisionEvent::UnSerialize( TGStream *stream ) {
	bool result = TGEvent::UnSerialize( stream );
	if ( result ) {
		int count = stream->ReadInt();
		for ( int i = count - 1; i >= 0; i-- ) {
			float x = stream->ReadFloat();
			float y = stream->ReadFloat();
			float z = stream->ReadFloat();
			points.Add( new NiPoint3( x, y, z ) );
		}
		collisionForce = stream->ReadFloat();
	}
	return result;
}

/*
================
CollisionEvent::WriteToNetStream

The points of contact go out in the destination's model space, packed
against its radius; with no destination they are packed against their own
length.
================
*/
// FUNCTION: STBC 0x005871a0
bool CollisionEvent::WriteToNetStream( TGStream *stream ) {
	TGEvent::WriteToNetStream( stream );
	stream->WriteChar( (char)GetNumPoints() );
	for ( unsigned int i = 0; i < points.GetSize(); i++ ) {
		NiPoint3 *point = points.GetAt( i );
		if ( point != NULL ) {
			NiPoint3 position = *point;
			float radius;
			ObjectClass *object = (ObjectClass *)GetDestination();
			if ( object != NULL ) {
				NiNode *node = object->GetNode();
				position = TGModelUtils::WorldToLocalPoint( node, position );
				radius = object->GetRadius();
			} else {
				radius = position.Length();
			}
			stream->WriteBoundedVector( position.x, position.y, position.z, radius );
		}
	}
	stream->WriteFloat( collisionForce );
	return true;
}

/*
================
CollisionEvent::ReadFromNetStream

Reads the points back in the destination's model space; PointsToWorldSpace
moves them into world space once the destination is known.
================
*/
// FUNCTION: STBC 0x00587300
bool CollisionEvent::ReadFromNetStream( TGStream *stream ) {
	TGEvent::ReadFromNetStream( stream );
	float radius;
	ObjectClass *object = ObjectClass::Cast( TGObject::GetTGObjectPtr( (long)GetDestination() ) );
	if ( object != NULL ) {
		radius = object->GetRadius();
		if ( radius <= 0.0f ) {
			radius = 0.01f;
		}
	} else {
		radius = 1.0f;
	}
	int count = stream->ReadChar();
	for ( int i = count - 1; i >= 0; i-- ) {
		float x, y, z;
		stream->ReadBoundedVector( &x, &y, &z, radius );
		points.Add( new NiPoint3( x, y, z ) );
	}
	collisionForce = stream->ReadFloat();
	return true;
}

/*
================
CollisionEvent::PointsToWorldSpace
================
*/
// FUNCTION: STBC 0x005874a0
bool CollisionEvent::PointsToWorldSpace( void ) {
	if ( GetDestination() != INVALID_DESTINATION ) {
		ObjectClass *object = ObjectClass::Cast( GetDestination() );
		if ( object != NULL ) {
			for ( unsigned int i = 0; i < points.GetSize(); i++ ) {
				NiPoint3 *point = points.GetAt( i );
				NiNode *node = object->GetNode();
				*point = node->GetWorldRotate() * ( node->GetWorldScale() * *point ) + node->GetWorldTranslate();
			}
		}
	}
	return true;
}
