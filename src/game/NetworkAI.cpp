/*
===============================================================================

	NetworkAI.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "NetworkAI.h"
#include "ShipClass.h"
#include "Torpedo.h"
#include "UtopiaModule.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0047e6b0 _$E36
// FUNCTION: STBC 0x0047e6c0 _$E33
// FUNCTION: STBC 0x0047e6d0 _$E35
// FUNCTION: STBC 0x0047e6e0 _$E34
// FUNCTION: STBC 0x0047e6f0 _$E42
// FUNCTION: STBC 0x0047e700 _$E39
// FUNCTION: STBC 0x0047e710 _$E41
// FUNCTION: STBC 0x0047e720 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0047e730 _$E87
// FUNCTION: STBC 0x0047e740 _$E86
// FUNCTION: STBC 0x0047e750 _$E91
// FUNCTION: STBC 0x0047e760 _$E90
// FUNCTION: STBC 0x0047e770 _$E111
// FUNCTION: STBC 0x0047e780 _$E110
// FUNCTION: STBC 0x0047e790 _$E115
// FUNCTION: STBC 0x0047e7a0 _$E114
// FUNCTION: STBC 0x0047e7b0 _$E119
// FUNCTION: STBC 0x0047e7c0 _$E118
// FUNCTION: STBC 0x0047e7d0 _$E123
// FUNCTION: STBC 0x0047e7e0 _$E122
// FUNCTION: STBC 0x0047e7f0 _$E129
// FUNCTION: STBC 0x0047e800 _$E128
// FUNCTION: STBC 0x0047e810 _$E140
// FUNCTION: STBC 0x0047e820 _$E139
// FUNCTION: STBC 0x0047e830 _$E154
// FUNCTION: STBC 0x0047e840 _$E153
// FUNCTION: STBC 0x0047e850 _$E159
// FUNCTION: STBC 0x0047e860 _$E158
// FUNCTION: STBC 0x0047e870 _$E168
// FUNCTION: STBC 0x0047e880 _$E167
// FUNCTION: STBC 0x0047e890 _$E172
// FUNCTION: STBC 0x0047e8a0 _$E171
// FUNCTION: STBC 0x0047e8b0 _$E179
// FUNCTION: STBC 0x0047e8c0 _$E178
// FUNCTION: STBC 0x0047e8d0 _$E186
// FUNCTION: STBC 0x0047e8e0 _$E185
// FUNCTION: STBC 0x0047e8f0 _$E196
// FUNCTION: STBC 0x0047e900 _$E195
// FUNCTION: STBC 0x0047e910 _$E200
// FUNCTION: STBC 0x0047e920 _$E199
// FUNCTION: STBC 0x0047e930 _$E205
// FUNCTION: STBC 0x0047e940 _$E204
// FUNCTION: STBC 0x0047e950 _$E210
// FUNCTION: STBC 0x0047e960 _$E209
// FUNCTION: STBC 0x0047e970 _$E219
// FUNCTION: STBC 0x0047e980 _$E218
// FUNCTION: STBC 0x0047e990 _$E223
// FUNCTION: STBC 0x0047e9a0 _$E222
// FUNCTION: STBC 0x0047e9b0 _$E230
// FUNCTION: STBC 0x0047e9c0 _$E229
// FUNCTION: STBC 0x0047e9d0 _$E234
// FUNCTION: STBC 0x0047e9e0 _$E233
// FUNCTION: STBC 0x0047e9f0 _$E240
// FUNCTION: STBC 0x0047ea00 _$E239
// FUNCTION: STBC 0x0047ea10 _$E244
// FUNCTION: STBC 0x0047ea20 _$E243
// FUNCTION: STBC 0x0047ea30 _$E248
// FUNCTION: STBC 0x0047ea40 _$E247
// FUNCTION: STBC 0x0047ea50 _$E252
// FUNCTION: STBC 0x0047ea60 _$E251
// FUNCTION: STBC 0x0047ea70 _$E256
// FUNCTION: STBC 0x0047ea80 _$E255
// FUNCTION: STBC 0x0047ea90 _$E260
// FUNCTION: STBC 0x0047eaa0 _$E259
// FUNCTION: STBC 0x0047eab0 _$E264
// FUNCTION: STBC 0x0047eac0 _$E263
// FUNCTION: STBC 0x0047ead0 _$E268
// FUNCTION: STBC 0x0047eae0 _$E267
// FUNCTION: STBC 0x0047eaf0 _$E272
// FUNCTION: STBC 0x0047eb00 _$E271
// FUNCTION: STBC 0x0047eb10 _$E276
// FUNCTION: STBC 0x0047eb20 _$E275
// FUNCTION: STBC 0x0047eb30 _$E281
// FUNCTION: STBC 0x0047eb40 _$E280
// FUNCTION: STBC 0x0047eb50 _$E286
// FUNCTION: STBC 0x0047eb60 _$E285
// FUNCTION: STBC 0x0047eb70 _$E290
// FUNCTION: STBC 0x0047eb80 _$E289
// FUNCTION: STBC 0x0047eb90 _$E295
// FUNCTION: STBC 0x0047eba0 _$E294
// FUNCTION: STBC 0x0047ebb0 _$E299
// FUNCTION: STBC 0x0047ebc0 _$E298
// FUNCTION: STBC 0x0047ebd0 _$E303
// FUNCTION: STBC 0x0047ebe0 _$E302
// FUNCTION: STBC 0x0047ebf0 _$E307
// FUNCTION: STBC 0x0047ec00 _$E306
// FUNCTION: STBC 0x0047ec10 _$E311
// FUNCTION: STBC 0x0047ec20 _$E310
// FUNCTION: STBC 0x0047ec30 _$E316
// FUNCTION: STBC 0x0047ec40 _$E315
// FUNCTION: STBC 0x0047ec50 _$E320
// FUNCTION: STBC 0x0047ec60 _$E319
// FUNCTION: STBC 0x0047ec70 _$E324
// FUNCTION: STBC 0x0047ec80 _$E323
// FUNCTION: STBC 0x0047ec90 _$E328
// FUNCTION: STBC 0x0047eca0 _$E327
// FUNCTION: STBC 0x0047ecb0 _$E334
// FUNCTION: STBC 0x0047ecc0 _$E333
// FUNCTION: STBC 0x0047ecd0 _$E339
// FUNCTION: STBC 0x0047ece0 _$E338
// FUNCTION: STBC 0x0047ecf0 _$E344
// FUNCTION: STBC 0x0047ed00 _$E343
// FUNCTION: STBC 0x0047ed10 _$E348
// FUNCTION: STBC 0x0047ed20 _$E347
// FUNCTION: STBC 0x0047ed30 _$E353
// FUNCTION: STBC 0x0047ed40 _$E352
// FUNCTION: STBC 0x0047ed50 _$E357
// FUNCTION: STBC 0x0047ed60 _$E356
// FUNCTION: STBC 0x0047eda0 _$E361
// FUNCTION: STBC 0x0047edb0 _$E360
// FUNCTION: STBC 0x0047edc0 _$E366
// FUNCTION: STBC 0x0047edd0 _$E365
// FUNCTION: STBC 0x0047ede0 _$E370
// FUNCTION: STBC 0x0047edf0 _$E369
// FUNCTION: STBC 0x0047ee00 _$E375
// FUNCTION: STBC 0x0047ee10 _$E374
// FUNCTION: STBC 0x0047ee20 _$E379
// FUNCTION: STBC 0x0047ee30 _$E378
// FUNCTION: STBC 0x0047ee40 _$E383
// FUNCTION: STBC 0x0047ee50 _$E382
// FUNCTION: STBC 0x0047ee60 _$E388
// FUNCTION: STBC 0x0047ee70 _$E387
// FUNCTION: STBC 0x0047ee80 _$E393
// FUNCTION: STBC 0x0047ee90 _$E392
// FUNCTION: STBC 0x0047eea0 _$E397
// FUNCTION: STBC 0x0047eeb0 _$E396
// FUNCTION: STBC 0x0047eec0 _$E401
// FUNCTION: STBC 0x0047eed0 _$E400
// FUNCTION: STBC 0x0047eee0 _$E406
// FUNCTION: STBC 0x0047eef0 _$E405
// FUNCTION: STBC 0x0047ef00 _$E410
// FUNCTION: STBC 0x0047ef10 _$E409
// FUNCTION: STBC 0x0047ef20 _$E414
// FUNCTION: STBC 0x0047ef30 _$E413
// FUNCTION: STBC 0x0047ef40 _$E418
// FUNCTION: STBC 0x0047ef50 _$E417
// FUNCTION: STBC 0x0047ef60 _$E422
// FUNCTION: STBC 0x0047ef70 _$E421
// FUNCTION: STBC 0x0047ef80 _$E431
// FUNCTION: STBC 0x0047ef90 _$E430
// FUNCTION: STBC 0x0047efa0 _$E436
// FUNCTION: STBC 0x0047efb0 _$E435
// FUNCTION: STBC 0x0047efc0 _$E440
// FUNCTION: STBC 0x0047efd0 _$E439
// FUNCTION: STBC 0x0047efe0 _$E445
// FUNCTION: STBC 0x0047eff0 _$E444
// FUNCTION: STBC 0x0047f000 _$E450
// FUNCTION: STBC 0x0047f010 _$E449
// FUNCTION: STBC 0x0047f020 _$E520
// FUNCTION: STBC 0x0047f030 _$E519
// FUNCTION: STBC 0x0047f040 _$E525
// FUNCTION: STBC 0x0047f050 _$E524
// FUNCTION: STBC 0x0047f060 _$E529
// FUNCTION: STBC 0x0047f070 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0047ed70 _$E596
// FUNCTION: STBC 0x0047ed90 _$E595

// How far ahead the object looks while it turns: the target is where the
// reported motion takes it in this many seconds (the names are invented).
#define LOOK_AHEAD_TIME		5.0f
#define LOOK_BEHIND_TIME	-5.0f

/*
================
NetworkAI::NetworkAI

A torpedo has no orientation worth reporting: its direction is its
velocity's, and any vector perpendicular to that serves as its up.
================
*/
// FUNCTION: STBC 0x0047dab0 ??0NetworkAI@@QAE@PAVPhysicsObjectClass@@PAD@Z
NetworkAI::NetworkAI( PhysicsObjectClass *object, char *name_ ) : ArtificialIntelligence( object, name_ ) {
	lastUpdateTime = 0.0f;
	stateTime = 0.0f;
	position = NiPoint3::ZERO;
	direction = NiPoint3::ZERO;
	up = NiPoint3::ZERO;
	speed = 0.0f;
	if ( object != NULL ) {
		if ( object->IsTypeOf( CT_TORPEDO ) ) {
			position = object->GetWorldLocation();
			direction = object->GetVelocity();
			speed = direction.Unitize();
			up = direction.Perpendicular();
		} else {
			position = object->GetWorldLocation();
			direction = object->GetWorldForward();
			up = object->GetWorldUp();
			const NiPoint3 &velocity = object->GetVelocity();
			speed = (float)sqrt( velocity.SqrLength() );
		}
		stateTime = g_kUtopiaModule.GetGameTime();
	}
}

/*
================
NetworkAI::~NetworkAI
================
*/
// FUNCTION: STBC 0x0047de40
// FUNCTION: STBC 0x0047de20 ??_GNetworkAI@@UAEPAXI@Z
NetworkAI::~NetworkAI( void ) {
}

/*
================
NetworkAI::Cast
================
*/
// FUNCTION: STBC 0x0047de50
NetworkAI *NetworkAI::Cast( ArtificialIntelligence *ai ) {
	if ( ai != NULL && ai->GetAIType() == AI_TYPE_NETWORK ) {
		return static_cast<NetworkAI *>( ai );
	}
	return NULL;
}

/*
================
NetworkAI::Update

Carries the reported position along the reported motion, drives the
object at the reported speed, pulls it toward the position and turns it
toward a point ahead of it.
================
*/
// FUNCTION: STBC 0x0047de70
int NetworkAI::Update( double time ) {
	float now = g_kUtopiaModule.GetGameTime();
	if ( now == lastUpdateTime ) {
		return US_ACTIVE;
	}
	float elapsed = now - lastUpdateTime;

	PhysicsObjectClass *object = GetObject();
	if ( object == NULL ) {
		return US_DONE;
	}

	position += direction * ( elapsed * speed );
	if ( speed <= 0.5f ) {
		object->AlignToVectors( direction, up );
		object->SetAngularVelocity( &NiPoint3::ZERO, 0 );
		object->SetAngularAcceleration( &NiPoint3::ZERO );
	}

	ShipClass *ship = ShipClass::Cast( object );
	if ( ship != NULL ) {
		if ( speed < 0.0f ) {
			ship->SetSpeed( -speed, -TGPoint3::GetModelForward(), 0 );
		} else {
			ship->SetSpeed( speed, TGPoint3::GetModelForward(), 0 );
		}
	} else {
		NiPoint3 velocity = direction * speed;
		object->SetVelocity( &velocity );
	}

	PullTowardPosition( object, elapsed );

	NiPoint3 target;
	if ( speed < 0.0f ) {
		target = position + direction * speed * LOOK_BEHIND_TIME;
	} else {
		target = position + direction * speed * LOOK_AHEAD_TIME;
	}
	TurnTowardTarget( object, target );

	lastUpdateTime = now;
	return US_ACTIVE;
}

/*
================
NetworkAI::PullTowardPosition

Within half a unit of a stopped object's reported position the object
is put on it.
================
*/
// FUNCTION: STBC 0x0047e180
void NetworkAI::PullTowardPosition( PhysicsObjectClass *object, float elapsed ) {
	NiPoint3 offset = position - object->GetWorldLocation();
	float distance = offset.Unitize();
	if ( distance < 0.5f ) {
		if ( speed != 0.0f ) {
			return;
		}
		object->SetTranslate( &position );
	}
	if ( elapsed > 1.0f ) {
		elapsed = 1.0f;
	}
	offset *= distance * elapsed;
	NiPoint3 location = object->GetWorldLocation() + offset;
	object->SetTranslate( &location );
}

/*
================
NetworkAI::TurnTowardTarget
================
*/
// FUNCTION: STBC 0x0047e2e0
void NetworkAI::TurnTowardTarget( PhysicsObjectClass *object, NiPoint3 target ) {
	NiPoint3 forward = target - object->GetWorldLocation();
	forward.Unitize();
	NiPoint3 right = forward.Cross( up );
	NiPoint3 newUp = right.UnitCross( forward );
	object->TurnTowardOrientation( &TGPoint3( forward ), &TGPoint3( newUp ) );
}

/*
================
NetworkAI::Serialize
================
*/
// FUNCTION: STBC 0x0047e4b0
bool NetworkAI::Serialize( TGStream *stream ) {
	if ( !ArtificialIntelligence::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( lastUpdateTime );
	stream->WriteFloat( stateTime );
	stream->WriteFloat( position.x );
	stream->WriteFloat( position.y );
	stream->WriteFloat( position.z );
	stream->WriteFloat( direction.x );
	stream->WriteFloat( direction.y );
	stream->WriteFloat( direction.z );
	stream->WriteFloat( up.x );
	stream->WriteFloat( up.y );
	stream->WriteFloat( up.z );
	stream->WriteFloat( speed );
	return true;
}

/*
================
NetworkAI::NetworkAI

Reads what Serialize wrote.
================
*/
// FUNCTION: STBC 0x0047e560 ??0NetworkAI@@QAE@PAVTGStream@@PA_N@Z
NetworkAI::NetworkAI( TGStream *stream, bool *ok ) : ArtificialIntelligence( stream, ok ) {
	if ( *ok ) {
		lastUpdateTime = stream->ReadFloat();
		stateTime = stream->ReadFloat();
		position.x = stream->ReadFloat();
		position.y = stream->ReadFloat();
		position.z = stream->ReadFloat();
		direction.x = stream->ReadFloat();
		direction.y = stream->ReadFloat();
		direction.z = stream->ReadFloat();
		up.x = stream->ReadFloat();
		up.y = stream->ReadFloat();
		up.z = stream->ReadFloat();
		speed = stream->ReadFloat();
	}
}

/*
================
NetworkAI::Create
================
*/
// FUNCTION: STBC 0x0047e630
ArtificialIntelligence *NetworkAI::Create( TGStream *stream ) {
	bool ok = true;
	NetworkAI *ai = new NetworkAI( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}
