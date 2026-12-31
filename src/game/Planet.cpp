/*
===============================================================================

	Planet.cpp

	Planet and Sun. Retail keeps the two classes in one object: one
	.CRT$XCU list (entries 14773-14850, closed by the one locale-id pair at
	0x5A50D0) holds the <iostream> quad, both classes' handler tables and
	the registrations; its .text runs from the <iostream> quad at 0x5A3B00
	through Planet's code and Sun's to the trailing run ending at 0x5A5150,
	and both handler tables' statics share one store block in .bss
	(0x98E308-0x98E45C). The file's name is invented (unit name invented),
	after the first class it defines.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "Planet.h"
#include "Sun.h"
#include "SunEffect.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiAccumulator.h"
#include "ShipClass.h"
#include "DamageableObject.h"
#include "ProximityEvent.h"
#include "ProximityCheck.h"
#include "ProximityManager.h"
#include "NiBound.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005a3b80 _$E87
// FUNCTION: STBC 0x005a3b90 _$E86
// FUNCTION: STBC 0x005a3ba0 _$E91
// FUNCTION: STBC 0x005a3bb0 _$E90

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x005a3bc0 _$E575
// FUNCTION: STBC 0x005a3bd0 _$E571
// FUNCTION: STBC 0x005a3be0 _$E574
// FUNCTION: STBC 0x005a3bf0 _$E572
// DATA: STBC 0x0098e398
TGEventHandlerTable Planet::classHandlers;

// The speeds at which an object in the atmosphere takes all of its damage,
// and below which it takes none (invented names).
// DATA: STBC 0x008942b0
static const float FULL_DAMAGE_SPEED = 7.5f;
// DATA: STBC 0x008942b4
static const float NO_DAMAGE_SPEED = 0.5f;
// The atmosphere a sun's flares reach without one of its own (invented name).
#define DEFAULT_ATMOSPHERE_RADIUS	125.0f

/*
================
Planet::AddToSet

Files the planet in the set's object table under its type.
================
*/
// FUNCTION: STBC 0x005a3c10
void Planet::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_PLANET );
		ObjectClass::AddToSet( set );
	}
}

/*
================
Planet::RemoveFromSet
================
*/
// FUNCTION: STBC 0x005a3c40
void Planet::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_PLANET );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
Planet::GetClassObjects

The set's planets and their number; NULL and 0 when there are none.
================
*/
// FUNCTION: STBC 0x005a3c70
Planet **Planet::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (Planet **)set->objectTable.GetObjects( CT_PLANET, count );
	}
	*count = 0;
	return NULL;
}

/*
================
Planet::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x005a3ca0
int Planet::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_PLANET );
	}
	return 0;
}

/*
================
Planet::GetObjectByID

The object of the class with the ID in the set, or in the object table when
the set is NULL; NULL when it is none or not a Planet.
================
*/
// FUNCTION: STBC 0x005a3cc0
Planet *Planet::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_PLANET ) ) {
			return (Planet *)object;
		}
		return NULL;
	}
	return (Planet *)set->GetClassObject( CT_PLANET, id );
}

/*
================
Planet::GetObject

The object of the class and name in the set, or in any set when the set
is NULL, the last set first.
================
*/
// FUNCTION: STBC 0x005a3d30 ?GetObjectA@Planet@@SAPAV1@PAVSetClass@@PAD@Z
Planet *Planet::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_PLANET, name );
		}
		return (Planet *)object;
	}
	return (Planet *)set->GetClassObject( CT_PLANET, name );
}

/*
================
Planet::Cast

The object as a Planet; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005a3d90
Planet *Planet::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_PLANET ) ) {
		return (Planet *)object;
	}
	return NULL;
}

/*
================
Planet::Create

A planet of the radius and model, with an atmosphere of 125 units.
================
*/
// FUNCTION: STBC 0x005a3dc0
Planet *Planet::Create( float radius, char *modelName ) {
	return new Planet( radius, 125.0f, modelName );
}

/*
================
Planet::Planet
================
*/
// FUNCTION: STBC 0x005a3e00
Planet::Planet( float radius_, float atmosphereRadius_, char *modelName_ ) : modelName( NULL ), atmosphereRadius( atmosphereRadius_ ), radius( radius_ ), environmentalHullDamage( 0.0f ), environmentalShieldDamage( 0.0f ) {
	if ( modelName_ != NULL ) {
		modelName = new char[strlen( modelName_ ) + 1];
		strcpy( modelName, modelName_ );
		CreateModel();
	}
	SetHailable( false );
}

/*
================
Planet::SetContainingSet

In a set, the planet watches the damageable objects with a proximity check
that reaches the edge of its atmosphere.
================
*/
// FUNCTION: STBC 0x005a3eb0
void Planet::SetContainingSet( SetClass *set ) {
	ObjectClass::SetContainingSet( set );
	if ( set != NULL ) {
		ProximityCheck *check = new ProximityCheck( ET_PROXIMITY_PLANET, this );
		check->AddObjectTypeToCheckList( CT_DAMAGEABLE_OBJECT );
		check->SetRadius( radius + atmosphereRadius );
		AttachObject( check );
		UpdateNodeOnly();
		set->GetProximityManager()->AddObject( check );
	}
}

/*
================
Planet::GetEnvironmentalDamage

Inside the atmosphere the depth runs from 0 at its edge to 1 at the planet's
surface, scaled down below a speed of 7.5 and to 0 below 0.5. The push is
away from the planet, against the object's velocity, mixed by that speed
factor.
================
*/
// FUNCTION: STBC 0x005a3f30
float Planet::GetEnvironmentalDamage( float damage, ObjectClass *object, float *depth, NiPoint3 *direction ) {
	*depth = 0.0f;
	const NiPoint3 &objectLocation = object->GetNiObject()->GetWorldTranslate();
	const NiPoint3 &location = GetNiObject()->GetWorldTranslate();
	float distanceSquared = ( objectLocation - location ).SqrLength();
	float distance;
	float speedFactor = 0.0f;
	float outerRadius = GetAtmosphereRadius() + radius;
	// retail's copy, loaded and stored (0x5A3F95, 0x5A3FA0) before the first test's branch (0x5A3FCB); set before
	// the outer radius it stays on the FPU and has no store
	float innerRadius = radius;
	if ( distanceSquared < outerRadius * outerRadius && innerRadius * innerRadius < distanceSquared ) {
		distance = (float)sqrt( distanceSquared );
		*depth = 1.0f - ( distance - radius ) / GetAtmosphereRadius();
		float speed = object->GetNiObject()->GetWorldVelocity().Length();
		if ( speed > NO_DAMAGE_SPEED ) {
			if ( speed < FULL_DAMAGE_SPEED ) {
				speedFactor = speed / FULL_DAMAGE_SPEED;
			} else {
				speedFactor = 1.0f;
			}
		} else {
			*depth = 0.0f;
		}
		*depth *= speedFactor;
	} else {
		*depth = 0.0f;
	}
	if ( *depth > 0.0f ) {
		*direction = speedFactor * -object->GetNiObject()->GetWorldVelocity() + ( 1.0f - speedFactor ) * ( ( objectLocation - location ) / distance );
		direction->Unitize();
	} else {
		*direction = -object->GetNiObject()->GetWorldVelocity();
		*depth = 0.0f;
	}
	return damage * *depth;
}

/*
================
Planet::GetEnvironmentalHullDamage
================
*/
// FUNCTION: STBC 0x005a4240
float Planet::GetEnvironmentalHullDamage( ObjectClass *object, float *depth, NiPoint3 *direction ) {
	return GetEnvironmentalDamage( environmentalHullDamage, object, depth, direction );
}

/*
================
Planet::GetEnvironmentalShieldDamage
================
*/
// FUNCTION: STBC 0x005a4260
float Planet::GetEnvironmentalShieldDamage( ObjectClass *object, float *depth, NiPoint3 *direction ) {
	return GetEnvironmentalDamage( environmentalShieldDamage, object, depth, direction );
}

/*
================
Planet::RegisterHandlerNames

The atmosphere handler under its class-qualified name.
================
*/
// FUNCTION: STBC 0x005a4280
void Planet::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&Planet::AtmosphereProximityHandler, "Planet::AtmosphereProximityHandler" );
}

/*
================
Planet::RegisterHandlers

The atmosphere handler in the class's table, under the proximity event type.
================
*/
// FUNCTION: STBC 0x005a42a0
void Planet::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_PROXIMITY_PLANET, "Planet::AtmosphereProximityHandler" );
}

/*
================
Planet::AtmosphereProximityHandler

An object that comes inside the planet radius sends a collision event; one that comes inside the atmosphere beyond it takes environmental damage.
================
*/
// FUNCTION: STBC 0x005a42c0
void Planet::AtmosphereProximityHandler( ProximityEvent *event ) {
	DamageableObject *object = DamageableObject::Cast( event->GetObject() );
	if ( object != NULL ) {
		float reach = object->GetRadius() + radius;
		// MATCH-PENDING: R17, the flag: the compiler threads it away, and only the order of the two events' blocks
		// shows it; the early return is retail's own (0x5A43BD)
		bool inAtmosphere = false;
		if ( ( object->GetWorldLocation() - GetWorldLocation() ).SqrLength() >= reach * reach ) {
			if ( atmosphereRadius > 0.0f ) {
				reach = object->GetRadius() + radius;
				reach += atmosphereRadius;
				if ( ( object->GetWorldLocation() - GetWorldLocation() ).SqrLength() < reach * reach ) {
					inAtmosphere = true;
				}
			}
			if ( !inAtmosphere ) {
				CallNextHandler( event );
				return;
			}
		}
		if ( !inAtmosphere ) {
			TGEvent *collision = new TGEvent;
			collision->SetEventType( ET_PLANET_COLLISION );
			collision->SetSource( this );
			collision->SetDestination( event->GetObject() );
			g_kEventManager.AddEvent( collision );
		} else {
			TGEvent *damage = new TGEvent;
			damage->SetEventType( ET_ENVIRONMENT_DAMAGE );
			damage->SetSource( this );
			damage->SetDestination( object );
			g_kEventManager.AddEvent( damage );
		}
	}
	CallNextHandler( event );
}

/*
================
Planet::CreateModel
================
*/
// FUNCTION: STBC 0x005a4480
void Planet::CreateModel( void ) {
	if ( modelName == NULL ) {
		return;
	}
	if ( !g_kModelManager.IsModelLoaded( modelName ) ) {
		g_kModelManager.LoadModel( modelName );
	}
	TGAnimNode *model = g_kModelManager.CloneModel( modelName );
	if ( model == NULL ) {
		return;
	}
	SetNiObject( model );
	model->Update( 0.0f );
	model->SetScale( radius / model->GetWorldBound().GetRadius() );
	model->Update( 0.0f );
}

/*
================
Planet::Serialize
================
*/
// FUNCTION: STBC 0x005a4500
bool Planet::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}
	char text[256];
	sprintf( text, "Saving planet %s\n", GetName() );
	Log( text );
	stream->WriteAllocatedString( modelName );
	stream->WriteFloat( radius );
	stream->WriteFloat( atmosphereRadius );
	return true;
}

/*
================
Planet::UnSerialize
================
*/
// FUNCTION: STBC 0x005a4580
bool Planet::UnSerialize( TGStream *stream ) {
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}
	char text[256];
	sprintf( text, "Loading planet %s\n", GetName() );
	Log( text );
	modelName = stream->ReadAllocatedString( -1 );
	radius = stream->ReadFloat();
	atmosphereRadius = stream->ReadFloat();
	CreateModel();
	return true;
}

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x005a50d0 _$E594
// FUNCTION: STBC 0x005a50f0 _$E593

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005a3b00 _$E36
// FUNCTION: STBC 0x005a3b10 _$E33
// FUNCTION: STBC 0x005a3b20 _$E35
// FUNCTION: STBC 0x005a3b30 _$E34
// FUNCTION: STBC 0x005a3b40 _$E42
// FUNCTION: STBC 0x005a3b50 _$E39
// FUNCTION: STBC 0x005a3b60 _$E41
// FUNCTION: STBC 0x005a3b70 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005a4850 _$E111
// FUNCTION: STBC 0x005a4860 _$E110
// FUNCTION: STBC 0x005a4870 _$E115
// FUNCTION: STBC 0x005a4880 _$E114
// FUNCTION: STBC 0x005a4890 _$E119
// FUNCTION: STBC 0x005a48a0 _$E118
// FUNCTION: STBC 0x005a48b0 _$E123
// FUNCTION: STBC 0x005a48c0 _$E122
// FUNCTION: STBC 0x005a48d0 _$E129
// FUNCTION: STBC 0x005a48e0 _$E128
// FUNCTION: STBC 0x005a48f0 _$E140
// FUNCTION: STBC 0x005a4900 _$E139
// FUNCTION: STBC 0x005a4910 _$E154
// FUNCTION: STBC 0x005a4920 _$E153
// FUNCTION: STBC 0x005a4930 _$E159
// FUNCTION: STBC 0x005a4940 _$E158
// FUNCTION: STBC 0x005a4950 _$E168
// FUNCTION: STBC 0x005a4960 _$E167
// FUNCTION: STBC 0x005a4970 _$E172
// FUNCTION: STBC 0x005a4980 _$E171
// FUNCTION: STBC 0x005a4990 _$E179
// FUNCTION: STBC 0x005a49a0 _$E178
// FUNCTION: STBC 0x005a49b0 _$E186
// FUNCTION: STBC 0x005a49c0 _$E185
// FUNCTION: STBC 0x005a49d0 _$E196
// FUNCTION: STBC 0x005a49e0 _$E195
// FUNCTION: STBC 0x005a49f0 _$E200
// FUNCTION: STBC 0x005a4a00 _$E199
// FUNCTION: STBC 0x005a4a10 _$E205
// FUNCTION: STBC 0x005a4a20 _$E204
// FUNCTION: STBC 0x005a4a30 _$E210
// FUNCTION: STBC 0x005a4a40 _$E209
// FUNCTION: STBC 0x005a4a50 _$E219
// FUNCTION: STBC 0x005a4a60 _$E218
// FUNCTION: STBC 0x005a4a70 _$E223
// FUNCTION: STBC 0x005a4a80 _$E222
// FUNCTION: STBC 0x005a4a90 _$E230
// FUNCTION: STBC 0x005a4aa0 _$E229
// FUNCTION: STBC 0x005a4ab0 _$E234
// FUNCTION: STBC 0x005a4ac0 _$E233
// FUNCTION: STBC 0x005a4ad0 _$E240
// FUNCTION: STBC 0x005a4ae0 _$E239
// FUNCTION: STBC 0x005a4af0 _$E244
// FUNCTION: STBC 0x005a4b00 _$E243
// FUNCTION: STBC 0x005a4b10 _$E248
// FUNCTION: STBC 0x005a4b20 _$E247
// FUNCTION: STBC 0x005a4b30 _$E252
// FUNCTION: STBC 0x005a4b40 _$E251
// FUNCTION: STBC 0x005a4b50 _$E256
// FUNCTION: STBC 0x005a4b60 _$E255
// FUNCTION: STBC 0x005a4b70 _$E260
// FUNCTION: STBC 0x005a4b80 _$E259
// FUNCTION: STBC 0x005a4b90 _$E264
// FUNCTION: STBC 0x005a4ba0 _$E263
// FUNCTION: STBC 0x005a4bb0 _$E268
// FUNCTION: STBC 0x005a4bc0 _$E267
// FUNCTION: STBC 0x005a4bd0 _$E272
// FUNCTION: STBC 0x005a4be0 _$E271
// FUNCTION: STBC 0x005a4bf0 _$E276
// FUNCTION: STBC 0x005a4c00 _$E275
// FUNCTION: STBC 0x005a4c10 _$E281
// FUNCTION: STBC 0x005a4c20 _$E280
// FUNCTION: STBC 0x005a4c30 _$E286
// FUNCTION: STBC 0x005a4c40 _$E285
// FUNCTION: STBC 0x005a4c50 _$E290
// FUNCTION: STBC 0x005a4c60 _$E289
// FUNCTION: STBC 0x005a4c70 _$E295
// FUNCTION: STBC 0x005a4c80 _$E294
// FUNCTION: STBC 0x005a4c90 _$E299
// FUNCTION: STBC 0x005a4ca0 _$E298
// FUNCTION: STBC 0x005a4cb0 _$E303
// FUNCTION: STBC 0x005a4cc0 _$E302
// FUNCTION: STBC 0x005a4cd0 _$E307
// FUNCTION: STBC 0x005a4ce0 _$E306
// FUNCTION: STBC 0x005a4cf0 _$E311
// FUNCTION: STBC 0x005a4d00 _$E310
// FUNCTION: STBC 0x005a4d10 _$E316
// FUNCTION: STBC 0x005a4d20 _$E315
// FUNCTION: STBC 0x005a4d30 _$E320
// FUNCTION: STBC 0x005a4d40 _$E319
// FUNCTION: STBC 0x005a4d50 _$E324
// FUNCTION: STBC 0x005a4d60 _$E323
// FUNCTION: STBC 0x005a4d70 _$E328
// FUNCTION: STBC 0x005a4d80 _$E327
// FUNCTION: STBC 0x005a4d90 _$E334
// FUNCTION: STBC 0x005a4da0 _$E333
// FUNCTION: STBC 0x005a4db0 _$E339
// FUNCTION: STBC 0x005a4dc0 _$E338
// FUNCTION: STBC 0x005a4dd0 _$E344
// FUNCTION: STBC 0x005a4de0 _$E343
// FUNCTION: STBC 0x005a4df0 _$E348
// FUNCTION: STBC 0x005a4e00 _$E347
// FUNCTION: STBC 0x005a4e10 _$E353
// FUNCTION: STBC 0x005a4e20 _$E352
// FUNCTION: STBC 0x005a4e30 _$E357
// FUNCTION: STBC 0x005a4e40 _$E356
// FUNCTION: STBC 0x005a4e50 _$E361
// FUNCTION: STBC 0x005a4e60 _$E360
// FUNCTION: STBC 0x005a4e70 _$E366
// FUNCTION: STBC 0x005a4e80 _$E365
// FUNCTION: STBC 0x005a4e90 _$E370
// FUNCTION: STBC 0x005a4ea0 _$E369
// FUNCTION: STBC 0x005a4eb0 _$E375
// FUNCTION: STBC 0x005a4ec0 _$E374
// FUNCTION: STBC 0x005a4ed0 _$E379
// FUNCTION: STBC 0x005a4ee0 _$E378
// FUNCTION: STBC 0x005a4ef0 _$E383
// FUNCTION: STBC 0x005a4f00 _$E382
// FUNCTION: STBC 0x005a4f10 _$E388
// FUNCTION: STBC 0x005a4f20 _$E387
// FUNCTION: STBC 0x005a4f30 _$E393
// FUNCTION: STBC 0x005a4f40 _$E392
// FUNCTION: STBC 0x005a4f50 _$E397
// FUNCTION: STBC 0x005a4f60 _$E396
// FUNCTION: STBC 0x005a4f70 _$E401
// FUNCTION: STBC 0x005a4f80 _$E400
// FUNCTION: STBC 0x005a4f90 _$E406
// FUNCTION: STBC 0x005a4fa0 _$E405
// FUNCTION: STBC 0x005a4fb0 _$E410
// FUNCTION: STBC 0x005a4fc0 _$E409
// FUNCTION: STBC 0x005a4fd0 _$E414
// FUNCTION: STBC 0x005a4fe0 _$E413
// FUNCTION: STBC 0x005a4ff0 _$E418
// FUNCTION: STBC 0x005a5000 _$E417
// FUNCTION: STBC 0x005a5010 _$E422
// FUNCTION: STBC 0x005a5020 _$E421
// FUNCTION: STBC 0x005a5030 _$E431
// FUNCTION: STBC 0x005a5040 _$E430
// FUNCTION: STBC 0x005a5050 _$E436
// FUNCTION: STBC 0x005a5060 _$E435
// FUNCTION: STBC 0x005a5070 _$E440
// FUNCTION: STBC 0x005a5080 _$E439
// FUNCTION: STBC 0x005a5090 _$E445
// FUNCTION: STBC 0x005a50a0 _$E444
// FUNCTION: STBC 0x005a50b0 _$E450
// FUNCTION: STBC 0x005a50c0 _$E449
// FUNCTION: STBC 0x005a5100 _$E520
// FUNCTION: STBC 0x005a5110 _$E519
// FUNCTION: STBC 0x005a5120 _$E525
// FUNCTION: STBC 0x005a5130 _$E524
// FUNCTION: STBC 0x005a5140 _$E529
// FUNCTION: STBC 0x005a5150 _$E528

/*
================
Sun::Cast

The object as a Sun; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005a4650
Sun *Sun::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_SUN ) ) {
		return (Sun *)object;
	}
	return NULL;
}

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x005a4600 _$E581
// FUNCTION: STBC 0x005a4610 _$E577
// FUNCTION: STBC 0x005a4620 _$E580
// FUNCTION: STBC 0x005a4630 _$E578
// DATA: STBC 0x0098e3c0
TGEventHandlerTable Sun::classHandlers;

/*
================
Sun::Sun
================
*/
// FUNCTION: STBC 0x005a4680
Sun::Sun( float radius_, float atmosphereRadius_, float damagePerSecond_, char *baseTexture_, char *flareTexture_ ) : Planet( radius_, atmosphereRadius_, NULL ), baseTexture( NULL ), flareTexture( NULL ) {
	if ( baseTexture_ != NULL ) {
		baseTexture = new char[strlen( baseTexture_ ) + 1];
		strcpy( baseTexture, baseTexture_ );
		// the second name is kept only with the first
		if ( flareTexture_ != NULL ) {
			flareTexture = new char[strlen( flareTexture_ ) + 1];
			strcpy( flareTexture, flareTexture_ );
		}
	}
	CreateSunModel();
}

/*
================
Sun::CreateSunModel

Builds the sun's model from its two textures at its radius, the flares
reaching out to the atmosphere (125 beyond the radius when there is
none), and makes it the object's.
================
*/
// FUNCTION: STBC 0x005a4780
void Sun::CreateSunModel( void ) {
	if ( atmosphereRadius == 0.0f ) {
		SetNiObject( SunEffect::Create( baseTexture, flareTexture, radius + DEFAULT_ATMOSPHERE_RADIUS, radius ) );
	} else {
		SetNiObject( SunEffect::Create( baseTexture, flareTexture, radius + atmosphereRadius, radius ) );
	}
}

/*
================
Sun::Serialize
================
*/
// FUNCTION: STBC 0x005a47d0
bool Sun::Serialize( TGStream *stream ) {
	if ( !Planet::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( baseTexture );
	stream->WriteAllocatedString( flareTexture );
	return true;
}

/*
================
Sun::UnSerialize
================
*/
// FUNCTION: STBC 0x005a4810
bool Sun::UnSerialize( TGStream *stream ) {
	if ( !Planet::UnSerialize( stream ) ) {
		return false;
	}
	baseTexture = stream->ReadAllocatedString( -1 );
	flareTexture = stream->ReadAllocatedString( -1 );
	CreateSunModel();
	return true;
}
