/*
===============================================================================

	PulsingLight.cpp

	The pulsing light's own unit: the class's handler table (0x986460),
	its methods and the static initialisers of the headers it includes
	(<iostream>, NiMain.h's class registrations and the sound classes'),
	.bss 0x986440-0x986580.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "PulsingLight.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiLight.h"
#include "NiNode.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004e8b00 _$E87
// FUNCTION: STBC 0x004e8b10 _$E86
// FUNCTION: STBC 0x004e8b20 _$E91
// FUNCTION: STBC 0x004e8b30 _$E90
// FUNCTION: STBC 0x004e8b40 _$E111
// FUNCTION: STBC 0x004e8b50 _$E110
// FUNCTION: STBC 0x004e8b60 _$E115
// FUNCTION: STBC 0x004e8b70 _$E114
// FUNCTION: STBC 0x004e8b80 _$E119
// FUNCTION: STBC 0x004e8b90 _$E118
// FUNCTION: STBC 0x004e8ba0 _$E123
// FUNCTION: STBC 0x004e8bb0 _$E122
// FUNCTION: STBC 0x004e8bc0 _$E129
// FUNCTION: STBC 0x004e8bd0 _$E128
// FUNCTION: STBC 0x004e8be0 _$E140
// FUNCTION: STBC 0x004e8bf0 _$E139
// FUNCTION: STBC 0x004e8c00 _$E154
// FUNCTION: STBC 0x004e8c10 _$E153
// FUNCTION: STBC 0x004e8c20 _$E159
// FUNCTION: STBC 0x004e8c30 _$E158
// FUNCTION: STBC 0x004e8c40 _$E168
// FUNCTION: STBC 0x004e8c50 _$E167
// FUNCTION: STBC 0x004e8c60 _$E172
// FUNCTION: STBC 0x004e8c70 _$E171
// FUNCTION: STBC 0x004e8c80 _$E179
// FUNCTION: STBC 0x004e8c90 _$E178
// FUNCTION: STBC 0x004e8ca0 _$E186
// FUNCTION: STBC 0x004e8cb0 _$E185
// FUNCTION: STBC 0x004e8e90 _$E196
// FUNCTION: STBC 0x004e8ea0 _$E195
// FUNCTION: STBC 0x004e8fc0 _$E200
// FUNCTION: STBC 0x004e8fd0 _$E199
// FUNCTION: STBC 0x004e9070 _$E205
// FUNCTION: STBC 0x004e9080 _$E204
// FUNCTION: STBC 0x004e9090 _$E210
// FUNCTION: STBC 0x004e90a0 _$E209
// FUNCTION: STBC 0x004e90b0 _$E219
// FUNCTION: STBC 0x004e90c0 _$E218
// FUNCTION: STBC 0x004e90d0 _$E223
// FUNCTION: STBC 0x004e90e0 _$E222
// FUNCTION: STBC 0x004e90f0 _$E230
// FUNCTION: STBC 0x004e9100 _$E229
// FUNCTION: STBC 0x004e9110 _$E234
// FUNCTION: STBC 0x004e9120 _$E233
// FUNCTION: STBC 0x004e9130 _$E240
// FUNCTION: STBC 0x004e9140 _$E239
// FUNCTION: STBC 0x004e9150 _$E244
// FUNCTION: STBC 0x004e9160 _$E243
// FUNCTION: STBC 0x004e91f0 _$E248
// FUNCTION: STBC 0x004e9200 _$E247
// FUNCTION: STBC 0x004e9210 _$E252
// FUNCTION: STBC 0x004e9220 _$E251
// FUNCTION: STBC 0x004e9230 _$E256
// FUNCTION: STBC 0x004e9240 _$E255
// FUNCTION: STBC 0x004e9250 _$E260
// FUNCTION: STBC 0x004e9260 _$E259
// FUNCTION: STBC 0x004e9270 _$E264
// FUNCTION: STBC 0x004e9280 _$E263
// FUNCTION: STBC 0x004e9290 _$E268
// FUNCTION: STBC 0x004e92a0 _$E267
// FUNCTION: STBC 0x004e92b0 _$E272
// FUNCTION: STBC 0x004e92c0 _$E271
// FUNCTION: STBC 0x004e92d0 _$E276
// FUNCTION: STBC 0x004e92e0 _$E275
// FUNCTION: STBC 0x004e92f0 _$E281
// FUNCTION: STBC 0x004e9300 _$E280
// FUNCTION: STBC 0x004e9310 _$E286
// FUNCTION: STBC 0x004e9320 _$E285
// FUNCTION: STBC 0x004e9330 _$E290
// FUNCTION: STBC 0x004e9340 _$E289
// FUNCTION: STBC 0x004e9350 _$E295
// FUNCTION: STBC 0x004e9360 _$E294
// FUNCTION: STBC 0x004e9370 _$E299
// FUNCTION: STBC 0x004e9380 _$E298
// FUNCTION: STBC 0x004e9390 _$E303
// FUNCTION: STBC 0x004e93a0 _$E302
// FUNCTION: STBC 0x004e93b0 _$E307
// FUNCTION: STBC 0x004e93c0 _$E306
// FUNCTION: STBC 0x004e93d0 _$E311
// FUNCTION: STBC 0x004e93e0 _$E310
// FUNCTION: STBC 0x004e93f0 _$E316
// FUNCTION: STBC 0x004e9400 _$E315
// FUNCTION: STBC 0x004e9410 _$E320
// FUNCTION: STBC 0x004e9420 _$E319
// FUNCTION: STBC 0x004e9430 _$E324
// FUNCTION: STBC 0x004e9440 _$E323
// FUNCTION: STBC 0x004e9450 _$E328
// FUNCTION: STBC 0x004e9460 _$E327
// FUNCTION: STBC 0x004e95a0 _$E334
// FUNCTION: STBC 0x004e95b0 _$E333
// FUNCTION: STBC 0x004e96a0 _$E339
// FUNCTION: STBC 0x004e96b0 _$E338
// FUNCTION: STBC 0x004e96f0 _$E344
// FUNCTION: STBC 0x004e9700 _$E343
// FUNCTION: STBC 0x004e98c0 _$E348
// FUNCTION: STBC 0x004e98d0 _$E347
// FUNCTION: STBC 0x004e98e0 _$E353
// FUNCTION: STBC 0x004e98f0 _$E352
// FUNCTION: STBC 0x004e9900 _$E357
// FUNCTION: STBC 0x004e9910 _$E356
// FUNCTION: STBC 0x004e9920 _$E361
// FUNCTION: STBC 0x004e9930 _$E360
// FUNCTION: STBC 0x004e9940 _$E366
// FUNCTION: STBC 0x004e9950 _$E365
// FUNCTION: STBC 0x004e9960 _$E370
// FUNCTION: STBC 0x004e9970 _$E369
// FUNCTION: STBC 0x004e9980 _$E375
// FUNCTION: STBC 0x004e9990 _$E374
// FUNCTION: STBC 0x004e99a0 _$E379
// FUNCTION: STBC 0x004e99b0 _$E378
// FUNCTION: STBC 0x004e99c0 _$E383
// FUNCTION: STBC 0x004e99d0 _$E382
// FUNCTION: STBC 0x004e99e0 _$E388
// FUNCTION: STBC 0x004e99f0 _$E387
// FUNCTION: STBC 0x004e9a00 _$E393
// FUNCTION: STBC 0x004e9a10 _$E392
// FUNCTION: STBC 0x004e9a20 _$E397
// FUNCTION: STBC 0x004e9a30 _$E396
// FUNCTION: STBC 0x004e9a40 _$E401
// FUNCTION: STBC 0x004e9a50 _$E400
// FUNCTION: STBC 0x004e9a60 _$E406
// FUNCTION: STBC 0x004e9a70 _$E405
// FUNCTION: STBC 0x004e9a80 _$E410
// FUNCTION: STBC 0x004e9a90 _$E409
// FUNCTION: STBC 0x004e9aa0 _$E414
// FUNCTION: STBC 0x004e9ab0 _$E413
// FUNCTION: STBC 0x004e9ac0 _$E418
// FUNCTION: STBC 0x004e9ad0 _$E417
// FUNCTION: STBC 0x004e9ae0 _$E422
// FUNCTION: STBC 0x004e9af0 _$E421
// FUNCTION: STBC 0x004e9b00 _$E431
// FUNCTION: STBC 0x004e9b10 _$E430
// FUNCTION: STBC 0x004e9b20 _$E436
// FUNCTION: STBC 0x004e9b30 _$E435
// FUNCTION: STBC 0x004e9b40 _$E440
// FUNCTION: STBC 0x004e9b50 _$E439
// FUNCTION: STBC 0x004e9b60 _$E445
// FUNCTION: STBC 0x004e9b70 _$E444
// FUNCTION: STBC 0x004e9b80 _$E450
// FUNCTION: STBC 0x004e9b90 _$E449
// FUNCTION: STBC 0x004e9ba0 _$E520
// FUNCTION: STBC 0x004e9bb0 _$E519
// FUNCTION: STBC 0x004e9bc0 _$E525
// FUNCTION: STBC 0x004e9bd0 _$E524
// FUNCTION: STBC 0x004e9be0 _$E529
// FUNCTION: STBC 0x004e9bf0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004e8a80 _$E36
// FUNCTION: STBC 0x004e8a90 _$E33
// FUNCTION: STBC 0x004e8aa0 _$E35
// FUNCTION: STBC 0x004e8ab0 _$E34
// FUNCTION: STBC 0x004e8ac0 _$E42
// FUNCTION: STBC 0x004e8ad0 _$E39
// FUNCTION: STBC 0x004e8ae0 _$E41
// FUNCTION: STBC 0x004e8af0 _$E40

// The guard of std::ctype<unsigned short>::id and its exit-time thunk (<iostream>).
// FUNCTION: STBC 0x004e96c0 _$E566
// FUNCTION: STBC 0x004e96e0 _$E565

// The handler table's dynamic initialiser, its construction, the registration
// of its destructor and the guarded destructor.
// FUNCTION: STBC 0x004e83c0 _$E555
// FUNCTION: STBC 0x004e83d0 _$E551
// FUNCTION: STBC 0x004e83e0 _$E554
// FUNCTION: STBC 0x004e83f0 _$E552
// DATA: STBC 0x00986460
TGEventHandlerTable PulsingLight::classHandlers;

// The list of the affected nodes, kept from this unit: its destructor (the
// destructor's unwind), AddTail, Remove, GetNext, RemovePos, FindPos,
// RemoveHead and RemoveTail, its items' constructor and destructor and the
// smart pointer's copy constructor (NiTList.h, NiPointer.h).

/*
================
PulsingLight::AddToSet
================
*/
// FUNCTION: STBC 0x004e8410
void PulsingLight::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_PULSING_LIGHT );
		LightObjectClass::AddToSet( set );
	}
}

/*
================
PulsingLight::RemoveFromSet
================
*/
// FUNCTION: STBC 0x004e8440
void PulsingLight::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_PULSING_LIGHT );
		LightObjectClass::RemoveFromSet( set );
	}
}

/*
================
PulsingLight::GetClassObjects

The set's pulsing lights and their number; NULL and 0 when there are none.
================
*/
// FUNCTION: STBC 0x004e8470
PulsingLight **PulsingLight::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (PulsingLight **)set->objectTable.GetObjects( CT_PULSING_LIGHT, count );
	}
	*count = 0;
	return NULL;
}

/*
================
PulsingLight::GetNumClassObjects
================
*/
// FUNCTION: STBC 0x004e84a0
int PulsingLight::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_PULSING_LIGHT );
	}
	return 0;
}

/*
================
PulsingLight::GetObjectByID

The pulsing light with the given ID in the set, or among every object when
the set is NULL; NULL when it is none or not a pulsing light.
================
*/
// FUNCTION: STBC 0x004e84c0
PulsingLight *PulsingLight::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_PULSING_LIGHT ) ) {
			return (PulsingLight *)object;
		}
		return NULL;
	}
	return (PulsingLight *)set->GetClassObject( CT_PULSING_LIGHT, id );
}

/*
================
PulsingLight::GetObject

The pulsing light with the name in the set, or in the last set that has one
when the set is NULL; NULL when there is none.
================
*/
// FUNCTION: STBC 0x004e8530 ?GetObjectA@PulsingLight@@SAPAV1@PAVSetClass@@PAD@Z
PulsingLight *PulsingLight::GetObject( SetClass *set, char *name_ ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_PULSING_LIGHT, name_ );
		}
		return (PulsingLight *)object;
	}
	return (PulsingLight *)set->GetClassObject( CT_PULSING_LIGHT, name_ );
}

/*
================
PulsingLight::PulsingLight
================
*/
// FUNCTION: STBC 0x004e8590 ??0PulsingLight@@QAE@XZ
PulsingLight::PulsingLight( void ) : LightObjectClass( 0 ), period( 1.0f ), numLights( 0 ), lights( NULL ), affectedNodes( 2 ), entireSet( false ) {
	fading = NULL;
	rising = NULL;
}

/*
================
PulsingLight::~PulsingLight

Deletes the lights and their array. The dimmers are not freed.
================
*/
// FUNCTION: STBC 0x004e85e0
PulsingLight::~PulsingLight( void ) {
	DetachLights();
	if ( lights != NULL ) {
		for ( int i = 0; i < numLights; i++ ) {
			delete lights[i];
		}
		delete [] lights;
	}
}

/*
================
PulsingLight::Create
================
*/
// FUNCTION: STBC 0x004e86d0
PulsingLight *PulsingLight::Create( int numLights_, NiLight **lights_, float period_, char *name ) {
	PulsingLight *light = new PulsingLight;
	light->SetName( name );
	light->period = period_;
	light->numLights = numLights_;
	light->lights = lights_;
	light->dimmers = new float[light->numLights];
	for ( int i = 0; i < light->numLights; i++ ) {
		light->dimmers[i] = light->lights[i]->GetDimmer();
	}
	return light;
}

/*
================
PulsingLight::Update

Fades the light of the period time falls in out, and the next one in, both
from their full dimmers, and lights the objects' nodes with the two.
================
*/
// FUNCTION: STBC 0x004e8760
void PulsingLight::Update( float time ) {
	int cycle = (int)( time / period );
	float fraction = ( time - cycle * period ) / period;
	int current = cycle % numLights;
	DetachLights();
	NiLight *fadingLight = lights[current];
	NiLight *risingLight = lights[( current + 1 ) % numLights];
	fadingLight->SetDimmer( ( 1.0f - fraction ) * dimmers[current] );
	risingLight->SetDimmer( fraction * dimmers[( current + 1 ) % numLights] );
	AttachLights( fadingLight, risingLight );
	fadingLight->Update( time );
	risingLight->Update( time );
	LightObjectClass::Update( time );
}

/*
================
PulsingLight::GetLight
================
*/
// FUNCTION: STBC 0x004e8820
NiLight *PulsingLight::GetLight( int index ) {
	return lights[index];
}

/*
================
PulsingLight::AddIlluminatedObject

The light shines on the object's node, and no longer on the whole set.
================
*/
// FUNCTION: STBC 0x004e8830
void PulsingLight::AddIlluminatedObject( BaseObjectClass *object ) {
	entireSet = false;
	if ( object->GetNode() != NULL ) {
		affectedNodes.AddTail( object->GetNode() );
	}
}

/*
================
PulsingLight::RemoveIlluminatedObject
================
*/
// FUNCTION: STBC 0x004e8880
void PulsingLight::RemoveIlluminatedObject( BaseObjectClass *object ) {
	if ( object->GetNode() != NULL ) {
		affectedNodes.Remove( object->GetNode() );
	}
}

/*
================
PulsingLight::IlluminateEntireSet
================
*/
// FUNCTION: STBC 0x004e88e0
void PulsingLight::IlluminateEntireSet( void ) {
	affectedNodes.RemoveAll();
	entireSet = true;
}

/*
================
PulsingLight::UnilluminateEntireSet
================
*/
// FUNCTION: STBC 0x004e8950
void PulsingLight::UnilluminateEntireSet( void ) {
	affectedNodes.RemoveAll();
	entireSet = false;
}

/*
================
PulsingLight::DetachLights
================
*/
// FUNCTION: STBC 0x004e89c0
void PulsingLight::DetachLights( void ) {
	if ( fading != NULL ) {
		fading->DetachAllAffectedNodes();
		fading = NULL;
	}
	if ( rising != NULL ) {
		rising->DetachAllAffectedNodes();
		rising = NULL;
	}
}

/*
================
PulsingLight::AttachLights
================
*/
// FUNCTION: STBC 0x004e89f0
void PulsingLight::AttachLights( NiLight *fading_, NiLight *rising_ ) {
	fading = fading_;
	rising = rising_;
	// BUG: the list is walked only when it is empty, so the lights never
	// shine on the illuminated objects' nodes
	if ( !entireSet && affectedNodes.IsEmpty() ) {
		NiTListIterator pos = affectedNodes.GetHeadPos();
		while ( pos ) {
			NiNode *node = affectedNodes.GetNext( pos );
			fading_->AttachAffectedNode( node );
			rising_->AttachAffectedNode( node );
		}
	}
}
