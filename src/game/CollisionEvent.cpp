/*
===============================================================================

	CollisionEvent.cpp

===============================================================================
*/

#include <iostream>
#include "CollisionEvent.h"
#include "ObjectClass.h"
#include "TGStream.h"
#include "NiMatrix3.h"
#include "TGModelUtils.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00587ac0 _$E441
// FUNCTION: STBC 0x00587ae0 _$E440

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00587570 _$E32
// FUNCTION: STBC 0x00587580 _$E29
// FUNCTION: STBC 0x00587590 _$E31
// FUNCTION: STBC 0x005875a0 _$E30
// FUNCTION: STBC 0x005875b0 _$E38
// FUNCTION: STBC 0x005875c0 _$E35
// FUNCTION: STBC 0x005875d0 _$E37
// FUNCTION: STBC 0x005875e0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005875f0 _$E75
// FUNCTION: STBC 0x00587600 _$E74
// FUNCTION: STBC 0x00587610 _$E123
// FUNCTION: STBC 0x00587620 _$E122
// FUNCTION: STBC 0x00587630 _$E79
// FUNCTION: STBC 0x00587640 _$E78
// FUNCTION: STBC 0x00587650 _$E83
// FUNCTION: STBC 0x00587660 _$E82
// FUNCTION: STBC 0x00587670 _$E87
// FUNCTION: STBC 0x00587680 _$E86
// FUNCTION: STBC 0x00587690 _$E91
// FUNCTION: STBC 0x005876a0 _$E90
// FUNCTION: STBC 0x005876b0 _$E106
// FUNCTION: STBC 0x005876c0 _$E105
// FUNCTION: STBC 0x005876d0 _$E130
// FUNCTION: STBC 0x005876e0 _$E129
// FUNCTION: STBC 0x005876f0 _$E143
// FUNCTION: STBC 0x00587700 _$E142
// FUNCTION: STBC 0x00587710 _$E111
// FUNCTION: STBC 0x00587720 _$E110
// FUNCTION: STBC 0x00587730 _$E230
// FUNCTION: STBC 0x00587740 _$E229
// FUNCTION: STBC 0x00587750 _$E115
// FUNCTION: STBC 0x00587760 _$E114
// FUNCTION: STBC 0x00587770 _$E234
// FUNCTION: STBC 0x00587780 _$E233
// FUNCTION: STBC 0x00587790 _$E241
// FUNCTION: STBC 0x005877a0 _$E240
// FUNCTION: STBC 0x005877b0 _$E263
// FUNCTION: STBC 0x005877c0 _$E262
// FUNCTION: STBC 0x005877d0 _$E267
// FUNCTION: STBC 0x005877e0 _$E266
// FUNCTION: STBC 0x005877f0 _$E148
// FUNCTION: STBC 0x00587800 _$E147
// FUNCTION: STBC 0x00587810 _$E252
// FUNCTION: STBC 0x00587820 _$E251
// FUNCTION: STBC 0x00587830 _$E256
// FUNCTION: STBC 0x00587840 _$E255
// FUNCTION: STBC 0x00587880 _$E279
// FUNCTION: STBC 0x00587890 _$E278
// FUNCTION: STBC 0x005878a0 _$E286
// FUNCTION: STBC 0x005878b0 _$E285
// FUNCTION: STBC 0x005878c0 _$E326
// FUNCTION: STBC 0x005878d0 _$E325
// FUNCTION: STBC 0x005878e0 _$E332
// FUNCTION: STBC 0x005878f0 _$E331
// FUNCTION: STBC 0x00587900 _$E271
// FUNCTION: STBC 0x00587910 _$E270
// FUNCTION: STBC 0x00587920 _$E275
// FUNCTION: STBC 0x00587930 _$E274
// FUNCTION: STBC 0x00587940 _$E290
// FUNCTION: STBC 0x00587950 _$E289
// FUNCTION: STBC 0x00587960 _$E294
// FUNCTION: STBC 0x00587970 _$E293
// FUNCTION: STBC 0x00587980 _$E298
// FUNCTION: STBC 0x00587990 _$E297
// FUNCTION: STBC 0x005879a0 _$E302
// FUNCTION: STBC 0x005879b0 _$E301
// FUNCTION: STBC 0x005879c0 _$E306
// FUNCTION: STBC 0x005879d0 _$E305
// FUNCTION: STBC 0x005879e0 _$E310
// FUNCTION: STBC 0x005879f0 _$E309
// FUNCTION: STBC 0x00587a00 _$E314
// FUNCTION: STBC 0x00587a10 _$E313
// FUNCTION: STBC 0x00587a20 _$E318
// FUNCTION: STBC 0x00587a30 _$E317
// FUNCTION: STBC 0x00587a40 _$E153
// FUNCTION: STBC 0x00587a50 _$E152
// FUNCTION: STBC 0x00587a60 _$E322
// FUNCTION: STBC 0x00587a70 _$E321
// FUNCTION: STBC 0x00587a80 _$E158
// FUNCTION: STBC 0x00587a90 _$E157
// FUNCTION: STBC 0x00587aa0 _$E336
// FUNCTION: STBC 0x00587ab0 _$E335
// FUNCTION: STBC 0x00587af0 _$E340
// FUNCTION: STBC 0x00587b00 _$E339
// FUNCTION: STBC 0x00587b10 _$E344
// FUNCTION: STBC 0x00587b20 _$E343
// FUNCTION: STBC 0x00587b30 _$E348
// FUNCTION: STBC 0x00587b40 _$E347
// FUNCTION: STBC 0x00587b50 _$E167
// FUNCTION: STBC 0x00587b60 _$E166
// FUNCTION: STBC 0x00587b70 _$E352
// FUNCTION: STBC 0x00587b80 _$E351
// FUNCTION: STBC 0x00587b90 _$E356
// FUNCTION: STBC 0x00587ba0 _$E355
// FUNCTION: STBC 0x00587bb0 _$E360
// FUNCTION: STBC 0x00587bc0 _$E359
// FUNCTION: STBC 0x00587bd0 _$E173
// FUNCTION: STBC 0x00587be0 _$E172
// FUNCTION: STBC 0x00587bf0 _$E178
// FUNCTION: STBC 0x00587c00 _$E177
// FUNCTION: STBC 0x00587c10 _$E188
// FUNCTION: STBC 0x00587c20 _$E187
// FUNCTION: STBC 0x00587c30 _$E364
// FUNCTION: STBC 0x00587c40 _$E363
// FUNCTION: STBC 0x00587c50 _$E193
// FUNCTION: STBC 0x00587c60 _$E192
// FUNCTION: STBC 0x00587c70 _$E368
// FUNCTION: STBC 0x00587c80 _$E367
// FUNCTION: STBC 0x00587c90 _$E372
// FUNCTION: STBC 0x00587ca0 _$E371
// FUNCTION: STBC 0x00587cb0 _$E198
// FUNCTION: STBC 0x00587cc0 _$E197
// FUNCTION: STBC 0x00587cd0 _$E376
// FUNCTION: STBC 0x00587ce0 _$E375
// FUNCTION: STBC 0x00587cf0 _$E183
// FUNCTION: STBC 0x00587d00 _$E182
// FUNCTION: STBC 0x00587d10 _$E380
// FUNCTION: STBC 0x00587d20 _$E379
// FUNCTION: STBC 0x00587d30 _$E384
// FUNCTION: STBC 0x00587d40 _$E383
// FUNCTION: STBC 0x00587d50 _$E203
// FUNCTION: STBC 0x00587d60 _$E202
// FUNCTION: STBC 0x00587d70 _$E208
// FUNCTION: STBC 0x00587d80 _$E207
// FUNCTION: STBC 0x00587d90 _$E388
// FUNCTION: STBC 0x00587da0 _$E387
// FUNCTION: STBC 0x00587db0 _$E392
// FUNCTION: STBC 0x00587dc0 _$E391
// FUNCTION: STBC 0x00587dd0 _$E396
// FUNCTION: STBC 0x00587de0 _$E395
// FUNCTION: STBC 0x00587df0 _$E400
// FUNCTION: STBC 0x00587e00 _$E399
// FUNCTION: STBC 0x00587e10 _$E404
// FUNCTION: STBC 0x00587e20 _$E403
// FUNCTION: STBC 0x00587e30 _$E408
// FUNCTION: STBC 0x00587e40 _$E407
// FUNCTION: STBC 0x00587e50 _$E412
// FUNCTION: STBC 0x00587e60 _$E411
// FUNCTION: STBC 0x00587e70 _$E416
// FUNCTION: STBC 0x00587e80 _$E415
// FUNCTION: STBC 0x00587e90 _$E213
// FUNCTION: STBC 0x00587ea0 _$E212
// FUNCTION: STBC 0x00587eb0 _$E420
// FUNCTION: STBC 0x00587ec0 _$E419
// FUNCTION: STBC 0x00587ed0 _$E218
// FUNCTION: STBC 0x00587ee0 _$E217
// FUNCTION: STBC 0x00587ef0 _$E223
// FUNCTION: STBC 0x00587f00 _$E222
// FUNCTION: STBC 0x00587f10 _$E424
// FUNCTION: STBC 0x00587f20 _$E423
// FUNCTION: STBC 0x00587f30 _$E429
// FUNCTION: STBC 0x00587f40 _$E428
// FUNCTION: STBC 0x00587f50 _$E433
// FUNCTION: STBC 0x00587f60 _$E432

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
CollisionEvent::GetObjType
================
*/
// FUNCTION: STBC 0x00586d80
int CollisionEvent::GetObjType( void ) {
	return CT_COLLISION_EVENT;
}

/*
================
CollisionEvent::IsTypeOf
================
*/
// FUNCTION: STBC 0x00586d90
bool CollisionEvent::IsTypeOf( int type ) {
	if ( type == CT_COLLISION_EVENT ) {
		return true;
	}
	return TGEvent::IsTypeOf( type );
}

/*
================
CollisionEvent::GetClassName
================
*/
// FUNCTION: STBC 0x00586dc0
char *CollisionEvent::GetClassName( void ) {
	return "CollisionEvent";
}

/*
================
CollisionEvent::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00586dd0
char *CollisionEvent::GetSwigTypeName( void ) {
	return "_p_CollisionEvent";
}

/*
================
CollisionEvent::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00586de0
char *CollisionEvent::GetPythonClassName( void ) {
	return "CollisionEventPtr";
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
		stream->WriteInt( points.GetEffectiveSize() );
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
	stream->WriteChar( (char)points.GetEffectiveSize() );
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
