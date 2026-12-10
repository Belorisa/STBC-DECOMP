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

#include <iostream>
#include "Planet.h"
#include "Sun.h"
#include "SunEffect.h"
#include "TGEventHandlerTable.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiAccumulator.h"
#include "TGEventManager.h"
#include "TGEvent.h"
#include "ShipClass.h"
#include "DamageableObject.h"
#include "ProximityEvent.h"
#include "ProximityCheck.h"
#include "ProximityManager.h"
#include "NiBound.h"
#include "TGModelManager.h"
#include "TGAnimNode.h"
#include "TGStream.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005a3b80 _$E73
// FUNCTION: STBC 0x005a3b90 _$E72
// FUNCTION: STBC 0x005a3ba0 _$E145
// FUNCTION: STBC 0x005a3bb0 _$E144

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x005a3bc0 _$E467
// FUNCTION: STBC 0x005a3bd0 _$E463
// FUNCTION: STBC 0x005a3be0 _$E466
// FUNCTION: STBC 0x005a3bf0 _$E464
// DATA: STBC 0x0098e398
TGEventHandlerTable Planet::classHandlers;

// The speeds at which an object in the atmosphere takes all of its damage,
// and below which it takes none (invented names).
// DATA: STBC 0x008942b0
static const float FULL_DAMAGE_SPEED = 7.5f;
// DATA: STBC 0x008942b4
static const float NO_DAMAGE_SPEED = 0.5f;
// The atmosphere a sun's flares reach without one of its own (invented name).
// DATA: STBC 0x008942b8
static const float DEFAULT_ATMOSPHERE_RADIUS = 125.0f;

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
// FUNCTION: STBC 0x005a3d30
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
// PARKED: inline budget and x87 locals: retail inlines the velocity product's NiPoint3 constructor (site 17.1 needs a share of 47, ours 46) and so calls the last operator= out of line; ours keeps distance on the FPU stack where retail keeps it in a frame slot (frame 8 bytes larger)
float Planet::GetEnvironmentalDamage( float damage, ObjectClass *object, float *depth, NiPoint3 *direction ) {
	*depth = 0.0f;
	const NiPoint3 &objectLocation = object->GetNiObject()->GetWorldTranslate();
	const NiPoint3 &location = GetNiObject()->GetWorldTranslate();
	NiPoint3 offset = objectLocation - location;
	float distanceSquared = offset.SqrLength();
	float distance = radius;
	float speedFactor = 0.0f;
	float outerRadius = atmosphereRadius + radius;
	if ( distanceSquared < outerRadius * outerRadius && distance * distance < distanceSquared ) {
		distance = sqrtf( distanceSquared );
		*depth = 1.0f - ( distance - radius ) / atmosphereRadius;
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
		*direction = -object->GetNiObject()->GetWorldVelocity() * speedFactor + ( objectLocation - location ) / distance * ( 1.0f - speedFactor );
		direction->Unitize();
		return damage * *depth;
	}
	*direction = -object->GetNiObject()->GetWorldVelocity();
	*depth = 0.0f;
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
// PARKED: block order: retail lays the damage block after the collision block (both share the AddEvent tail) and duplicates the CallNextHandler tail for the miss inside the atmosphere; ours keeps the damage block in place; the miss's explicit CallNextHandler; return; compiles the same as falling to the final call
void Planet::AtmosphereProximityHandler( ProximityEvent *event ) {
	DamageableObject *object = DamageableObject::Cast( event->GetObject() );
	if ( object != NULL ) {
		float reach = object->GetWorldBound().GetRadius() + radius;
		if ( ( object->GetWorldLocation() - GetWorldLocation() ).SqrLength() >= reach * reach ) {
			if ( atmosphereRadius > 0.0f ) {
				reach = object->GetWorldBound().GetRadius() + radius;
				reach += atmosphereRadius;
				if ( ( object->GetWorldLocation() - GetWorldLocation() ).SqrLength() < reach * reach ) {
					TGEvent *damage = new TGEvent;
					damage->SetEventType( ET_ENVIRONMENT_DAMAGE );
					damage->SetSource( this );
					damage->SetDestination( object );
					g_kEventManager.AddEvent( damage );
				}
			}
		} else {
			TGEvent *collision = new TGEvent;
			collision->SetEventType( ET_PLANET_COLLISION );
			collision->SetSource( this );
			collision->SetDestination( event->GetObject() );
			g_kEventManager.AddEvent( collision );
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
	float scale = radius / model->GetWorldBound().GetRadius();
	if ( scale <= 0.0f ) {
		scale = -scale;
	}
	model->SetScale( scale );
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
// FUNCTION: STBC 0x005a50d0 _$E483
// FUNCTION: STBC 0x005a50f0 _$E482

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005a3b00 _$E32
// FUNCTION: STBC 0x005a3b10 _$E29
// FUNCTION: STBC 0x005a3b20 _$E31
// FUNCTION: STBC 0x005a3b30 _$E30
// FUNCTION: STBC 0x005a3b40 _$E38
// FUNCTION: STBC 0x005a3b50 _$E35
// FUNCTION: STBC 0x005a3b60 _$E37
// FUNCTION: STBC 0x005a3b70 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005a4850 _$E77
// FUNCTION: STBC 0x005a4860 _$E76
// FUNCTION: STBC 0x005a4870 _$E81
// FUNCTION: STBC 0x005a4880 _$E80
// FUNCTION: STBC 0x005a4890 _$E85
// FUNCTION: STBC 0x005a48a0 _$E84
// FUNCTION: STBC 0x005a48b0 _$E89
// FUNCTION: STBC 0x005a48c0 _$E88
// FUNCTION: STBC 0x005a48d0 _$E104
// FUNCTION: STBC 0x005a48e0 _$E103
// FUNCTION: STBC 0x005a48f0 _$E205
// FUNCTION: STBC 0x005a4900 _$E204
// FUNCTION: STBC 0x005a4910 _$E218
// FUNCTION: STBC 0x005a4920 _$E217
// FUNCTION: STBC 0x005a4930 _$E109
// FUNCTION: STBC 0x005a4940 _$E108
// FUNCTION: STBC 0x005a4950 _$E290
// FUNCTION: STBC 0x005a4960 _$E289
// FUNCTION: STBC 0x005a4970 _$E113
// FUNCTION: STBC 0x005a4980 _$E112
// FUNCTION: STBC 0x005a4990 _$E294
// FUNCTION: STBC 0x005a49a0 _$E293
// FUNCTION: STBC 0x005a49b0 _$E301
// FUNCTION: STBC 0x005a49c0 _$E300
// FUNCTION: STBC 0x005a49d0 _$E312
// FUNCTION: STBC 0x005a49e0 _$E311
// FUNCTION: STBC 0x005a49f0 _$E316
// FUNCTION: STBC 0x005a4a00 _$E315
// FUNCTION: STBC 0x005a4a10 _$E223
// FUNCTION: STBC 0x005a4a20 _$E222
// FUNCTION: STBC 0x005a4a30 _$E163
// FUNCTION: STBC 0x005a4a40 _$E162
// FUNCTION: STBC 0x005a4a50 _$E167
// FUNCTION: STBC 0x005a4a60 _$E166
// FUNCTION: STBC 0x005a4a70 _$E171
// FUNCTION: STBC 0x005a4a80 _$E170
// FUNCTION: STBC 0x005a4a90 _$E178
// FUNCTION: STBC 0x005a4aa0 _$E177
// FUNCTION: STBC 0x005a4ab0 _$E182
// FUNCTION: STBC 0x005a4ac0 _$E181
// FUNCTION: STBC 0x005a4ad0 _$E188
// FUNCTION: STBC 0x005a4ae0 _$E187
// FUNCTION: STBC 0x005a4af0 _$E320
// FUNCTION: STBC 0x005a4b00 _$E319
// FUNCTION: STBC 0x005a4b10 _$E324
// FUNCTION: STBC 0x005a4b20 _$E323
// FUNCTION: STBC 0x005a4b30 _$E328
// FUNCTION: STBC 0x005a4b40 _$E327
// FUNCTION: STBC 0x005a4b50 _$E332
// FUNCTION: STBC 0x005a4b60 _$E331
// FUNCTION: STBC 0x005a4b70 _$E336
// FUNCTION: STBC 0x005a4b80 _$E335
// FUNCTION: STBC 0x005a4b90 _$E340
// FUNCTION: STBC 0x005a4ba0 _$E339
// FUNCTION: STBC 0x005a4bb0 _$E344
// FUNCTION: STBC 0x005a4bc0 _$E343
// FUNCTION: STBC 0x005a4bd0 _$E348
// FUNCTION: STBC 0x005a4be0 _$E347
// FUNCTION: STBC 0x005a4bf0 _$E352
// FUNCTION: STBC 0x005a4c00 _$E351
// FUNCTION: STBC 0x005a4c10 _$E356
// FUNCTION: STBC 0x005a4c20 _$E355
// FUNCTION: STBC 0x005a4c30 _$E228
// FUNCTION: STBC 0x005a4c40 _$E227
// FUNCTION: STBC 0x005a4c50 _$E360
// FUNCTION: STBC 0x005a4c60 _$E359
// FUNCTION: STBC 0x005a4c70 _$E233
// FUNCTION: STBC 0x005a4c80 _$E232
// FUNCTION: STBC 0x005a4c90 _$E364
// FUNCTION: STBC 0x005a4ca0 _$E363
// FUNCTION: STBC 0x005a4cb0 _$E368
// FUNCTION: STBC 0x005a4cc0 _$E367
// FUNCTION: STBC 0x005a4cd0 _$E372
// FUNCTION: STBC 0x005a4ce0 _$E371
// FUNCTION: STBC 0x005a4cf0 _$E376
// FUNCTION: STBC 0x005a4d00 _$E375
// FUNCTION: STBC 0x005a4d10 _$E133
// FUNCTION: STBC 0x005a4d20 _$E132
// FUNCTION: STBC 0x005a4d30 _$E380
// FUNCTION: STBC 0x005a4d40 _$E379
// FUNCTION: STBC 0x005a4d50 _$E384
// FUNCTION: STBC 0x005a4d60 _$E383
// FUNCTION: STBC 0x005a4d70 _$E388
// FUNCTION: STBC 0x005a4d80 _$E387
// FUNCTION: STBC 0x005a4d90 _$E239
// FUNCTION: STBC 0x005a4da0 _$E238
// FUNCTION: STBC 0x005a4db0 _$E244
// FUNCTION: STBC 0x005a4dc0 _$E243
// FUNCTION: STBC 0x005a4dd0 _$E254
// FUNCTION: STBC 0x005a4de0 _$E253
// FUNCTION: STBC 0x005a4df0 _$E392
// FUNCTION: STBC 0x005a4e00 _$E391
// FUNCTION: STBC 0x005a4e10 _$E259
// FUNCTION: STBC 0x005a4e20 _$E258
// FUNCTION: STBC 0x005a4e30 _$E396
// FUNCTION: STBC 0x005a4e40 _$E395
// FUNCTION: STBC 0x005a4e50 _$E400
// FUNCTION: STBC 0x005a4e60 _$E399
// FUNCTION: STBC 0x005a4e70 _$E264
// FUNCTION: STBC 0x005a4e80 _$E263
// FUNCTION: STBC 0x005a4e90 _$E404
// FUNCTION: STBC 0x005a4ea0 _$E403
// FUNCTION: STBC 0x005a4eb0 _$E249
// FUNCTION: STBC 0x005a4ec0 _$E248
// FUNCTION: STBC 0x005a4ed0 _$E408
// FUNCTION: STBC 0x005a4ee0 _$E407
// FUNCTION: STBC 0x005a4ef0 _$E412
// FUNCTION: STBC 0x005a4f00 _$E411
// FUNCTION: STBC 0x005a4f10 _$E269
// FUNCTION: STBC 0x005a4f20 _$E268
// FUNCTION: STBC 0x005a4f30 _$E274
// FUNCTION: STBC 0x005a4f40 _$E273
// FUNCTION: STBC 0x005a4f50 _$E416
// FUNCTION: STBC 0x005a4f60 _$E415
// FUNCTION: STBC 0x005a4f70 _$E420
// FUNCTION: STBC 0x005a4f80 _$E419
// FUNCTION: STBC 0x005a4f90 _$E424
// FUNCTION: STBC 0x005a4fa0 _$E423
// FUNCTION: STBC 0x005a4fb0 _$E428
// FUNCTION: STBC 0x005a4fc0 _$E427
// FUNCTION: STBC 0x005a4fd0 _$E432
// FUNCTION: STBC 0x005a4fe0 _$E431
// FUNCTION: STBC 0x005a4ff0 _$E436
// FUNCTION: STBC 0x005a5000 _$E435
// FUNCTION: STBC 0x005a5010 _$E440
// FUNCTION: STBC 0x005a5020 _$E439
// FUNCTION: STBC 0x005a5030 _$E444
// FUNCTION: STBC 0x005a5040 _$E443
// FUNCTION: STBC 0x005a5050 _$E279
// FUNCTION: STBC 0x005a5060 _$E278
// FUNCTION: STBC 0x005a5070 _$E448
// FUNCTION: STBC 0x005a5080 _$E447
// FUNCTION: STBC 0x005a5090 _$E124
// FUNCTION: STBC 0x005a50a0 _$E123
// FUNCTION: STBC 0x005a50b0 _$E284
// FUNCTION: STBC 0x005a50c0 _$E283
// FUNCTION: STBC 0x005a5100 _$E452
// FUNCTION: STBC 0x005a5110 _$E451
// FUNCTION: STBC 0x005a5120 _$E457
// FUNCTION: STBC 0x005a5130 _$E456
// FUNCTION: STBC 0x005a5140 _$E461
// FUNCTION: STBC 0x005a5150 _$E460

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
// FUNCTION: STBC 0x005a4600 _$E473
// FUNCTION: STBC 0x005a4610 _$E469
// FUNCTION: STBC 0x005a4620 _$E472
// FUNCTION: STBC 0x005a4630 _$E470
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
// DRAFT: x87 order: retail loads radius before the branch and adds 125 or the atmosphere in each arm; this build loads the chosen addend and adds radius after
void Sun::CreateSunModel( void ) {
	SetNiObject( SunEffect::Create( baseTexture, flareTexture, radius + ( atmosphereRadius == 0.0f ? DEFAULT_ATMOSPHERE_RADIUS : atmosphereRadius ), radius ) );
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
