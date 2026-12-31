/*
===============================================================================

	LightPlacement.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>
#include <string.h>

#include "LightPlacement.h"
#include "LightObjectClass.h"
#include "SetClass.h"
#include "NiAmbientLight.h"
#include "NiDirectionalLight.h"
#include "NiPointLight.h"
#include "NiSpotLight.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0049ae70 _$E571
// FUNCTION: STBC 0x0049ae90 _$E570

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0049a830 _$E36
// FUNCTION: STBC 0x0049a840 _$E33
// FUNCTION: STBC 0x0049a850 _$E35
// FUNCTION: STBC 0x0049a860 _$E34
// FUNCTION: STBC 0x0049a870 _$E42
// FUNCTION: STBC 0x0049a880 _$E39
// FUNCTION: STBC 0x0049a890 _$E41
// FUNCTION: STBC 0x0049a8a0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0049a8b0 _$E87
// FUNCTION: STBC 0x0049a8c0 _$E86
// FUNCTION: STBC 0x0049a8d0 _$E91
// FUNCTION: STBC 0x0049a8e0 _$E90
// FUNCTION: STBC 0x0049a8f0 _$E111
// FUNCTION: STBC 0x0049a900 _$E110
// FUNCTION: STBC 0x0049a910 _$E115
// FUNCTION: STBC 0x0049a920 _$E114
// FUNCTION: STBC 0x0049a930 _$E119
// FUNCTION: STBC 0x0049a940 _$E118
// FUNCTION: STBC 0x0049a950 _$E123
// FUNCTION: STBC 0x0049a960 _$E122
// FUNCTION: STBC 0x0049a970 _$E129
// FUNCTION: STBC 0x0049a980 _$E128
// FUNCTION: STBC 0x0049a990 _$E140
// FUNCTION: STBC 0x0049a9a0 _$E139
// FUNCTION: STBC 0x0049a9b0 _$E154
// FUNCTION: STBC 0x0049a9c0 _$E153
// FUNCTION: STBC 0x0049a9d0 _$E159
// FUNCTION: STBC 0x0049a9e0 _$E158
// FUNCTION: STBC 0x0049a9f0 _$E168
// FUNCTION: STBC 0x0049aa00 _$E167
// FUNCTION: STBC 0x0049aa10 _$E172
// FUNCTION: STBC 0x0049aa20 _$E171
// FUNCTION: STBC 0x0049aa30 _$E179
// FUNCTION: STBC 0x0049aa40 _$E178
// FUNCTION: STBC 0x0049aa50 _$E186
// FUNCTION: STBC 0x0049aa60 _$E185
// FUNCTION: STBC 0x0049aa70 _$E196
// FUNCTION: STBC 0x0049aa80 _$E195
// FUNCTION: STBC 0x0049aa90 _$E200
// FUNCTION: STBC 0x0049aaa0 _$E199
// FUNCTION: STBC 0x0049aab0 _$E205
// FUNCTION: STBC 0x0049aac0 _$E204
// FUNCTION: STBC 0x0049aad0 _$E210
// FUNCTION: STBC 0x0049aae0 _$E209
// FUNCTION: STBC 0x0049aaf0 _$E219
// FUNCTION: STBC 0x0049ab00 _$E218
// FUNCTION: STBC 0x0049ab10 _$E223
// FUNCTION: STBC 0x0049ab20 _$E222
// FUNCTION: STBC 0x0049ab30 _$E230
// FUNCTION: STBC 0x0049ab40 _$E229
// FUNCTION: STBC 0x0049ab50 _$E234
// FUNCTION: STBC 0x0049ab60 _$E233
// FUNCTION: STBC 0x0049ab70 _$E240
// FUNCTION: STBC 0x0049ab80 _$E239
// FUNCTION: STBC 0x0049ab90 _$E244
// FUNCTION: STBC 0x0049aba0 _$E243
// FUNCTION: STBC 0x0049abb0 _$E248
// FUNCTION: STBC 0x0049abc0 _$E247
// FUNCTION: STBC 0x0049abd0 _$E252
// FUNCTION: STBC 0x0049abe0 _$E251
// FUNCTION: STBC 0x0049abf0 _$E256
// FUNCTION: STBC 0x0049ac00 _$E255
// FUNCTION: STBC 0x0049ac10 _$E260
// FUNCTION: STBC 0x0049ac20 _$E259
// FUNCTION: STBC 0x0049ac30 _$E264
// FUNCTION: STBC 0x0049ac40 _$E263
// FUNCTION: STBC 0x0049ac50 _$E268
// FUNCTION: STBC 0x0049ac60 _$E267
// FUNCTION: STBC 0x0049ac70 _$E272
// FUNCTION: STBC 0x0049ac80 _$E271
// FUNCTION: STBC 0x0049ac90 _$E276
// FUNCTION: STBC 0x0049aca0 _$E275
// FUNCTION: STBC 0x0049acb0 _$E281
// FUNCTION: STBC 0x0049acc0 _$E280
// FUNCTION: STBC 0x0049acd0 _$E286
// FUNCTION: STBC 0x0049ace0 _$E285
// FUNCTION: STBC 0x0049acf0 _$E290
// FUNCTION: STBC 0x0049ad00 _$E289
// FUNCTION: STBC 0x0049ad10 _$E295
// FUNCTION: STBC 0x0049ad20 _$E294
// FUNCTION: STBC 0x0049ad30 _$E299
// FUNCTION: STBC 0x0049ad40 _$E298
// FUNCTION: STBC 0x0049ad50 _$E303
// FUNCTION: STBC 0x0049ad60 _$E302
// FUNCTION: STBC 0x0049ad70 _$E307
// FUNCTION: STBC 0x0049ad80 _$E306
// FUNCTION: STBC 0x0049ad90 _$E311
// FUNCTION: STBC 0x0049ada0 _$E310
// FUNCTION: STBC 0x0049adb0 _$E316
// FUNCTION: STBC 0x0049adc0 _$E315
// FUNCTION: STBC 0x0049add0 _$E320
// FUNCTION: STBC 0x0049ade0 _$E319
// FUNCTION: STBC 0x0049adf0 _$E324
// FUNCTION: STBC 0x0049ae00 _$E323
// FUNCTION: STBC 0x0049ae10 _$E328
// FUNCTION: STBC 0x0049ae20 _$E327
// FUNCTION: STBC 0x0049ae30 _$E334
// FUNCTION: STBC 0x0049ae40 _$E333
// FUNCTION: STBC 0x0049ae50 _$E339
// FUNCTION: STBC 0x0049ae60 _$E338
// FUNCTION: STBC 0x0049aea0 _$E344
// FUNCTION: STBC 0x0049aeb0 _$E343
// FUNCTION: STBC 0x0049aec0 _$E348
// FUNCTION: STBC 0x0049aed0 _$E347
// FUNCTION: STBC 0x0049aee0 _$E353
// FUNCTION: STBC 0x0049aef0 _$E352
// FUNCTION: STBC 0x0049af00 _$E357
// FUNCTION: STBC 0x0049af10 _$E356
// FUNCTION: STBC 0x0049af20 _$E361
// FUNCTION: STBC 0x0049af30 _$E360
// FUNCTION: STBC 0x0049af40 _$E366
// FUNCTION: STBC 0x0049af50 _$E365
// FUNCTION: STBC 0x0049af60 _$E370
// FUNCTION: STBC 0x0049af70 _$E369
// FUNCTION: STBC 0x0049af80 _$E375
// FUNCTION: STBC 0x0049af90 _$E374
// FUNCTION: STBC 0x0049afa0 _$E379
// FUNCTION: STBC 0x0049afb0 _$E378
// FUNCTION: STBC 0x0049afc0 _$E383
// FUNCTION: STBC 0x0049afd0 _$E382
// FUNCTION: STBC 0x0049afe0 _$E388
// FUNCTION: STBC 0x0049aff0 _$E387
// FUNCTION: STBC 0x0049b000 _$E393
// FUNCTION: STBC 0x0049b010 _$E392
// FUNCTION: STBC 0x0049b020 _$E397
// FUNCTION: STBC 0x0049b030 _$E396
// FUNCTION: STBC 0x0049b040 _$E401
// FUNCTION: STBC 0x0049b050 _$E400
// FUNCTION: STBC 0x0049b060 _$E406
// FUNCTION: STBC 0x0049b070 _$E405
// FUNCTION: STBC 0x0049b080 _$E410
// FUNCTION: STBC 0x0049b090 _$E409
// FUNCTION: STBC 0x0049b0a0 _$E414
// FUNCTION: STBC 0x0049b0b0 _$E413
// FUNCTION: STBC 0x0049b0c0 _$E418
// FUNCTION: STBC 0x0049b0d0 _$E417
// FUNCTION: STBC 0x0049b0e0 _$E422
// FUNCTION: STBC 0x0049b0f0 _$E421
// FUNCTION: STBC 0x0049b100 _$E431
// FUNCTION: STBC 0x0049b110 _$E430
// FUNCTION: STBC 0x0049b120 _$E436
// FUNCTION: STBC 0x0049b130 _$E435
// FUNCTION: STBC 0x0049b140 _$E440
// FUNCTION: STBC 0x0049b150 _$E439
// FUNCTION: STBC 0x0049b160 _$E445
// FUNCTION: STBC 0x0049b170 _$E444
// FUNCTION: STBC 0x0049b180 _$E450
// FUNCTION: STBC 0x0049b190 _$E449
// FUNCTION: STBC 0x0049b1a0 _$E520
// FUNCTION: STBC 0x0049b1b0 _$E519
// FUNCTION: STBC 0x0049b1c0 _$E525
// FUNCTION: STBC 0x0049b1d0 _$E524
// FUNCTION: STBC 0x0049b1e0 _$E529
// FUNCTION: STBC 0x0049b1f0 _$E528

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0049a100 _$E560
// FUNCTION: STBC 0x0049a110 _$E556
// FUNCTION: STBC 0x0049a120 _$E559
// FUNCTION: STBC 0x0049a130 _$E557
// DATA: STBC 0x00983400
TGEventHandlerTable LightPlacement::classHandlers;

/*
================
LightPlacement::Cast

The object as a LightPlacement; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0049a150
LightPlacement *LightPlacement::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_LIGHT_PLACEMENT ) ) {
		return (LightPlacement *)object;
	}
	return NULL;
}

/*
================
LightPlacement::LightPlacement
================
*/
// FUNCTION: STBC 0x0049a180
LightPlacement::LightPlacement( char *name, char *setName, char *modelName ) :
	PlacementObject( name, setName, modelName ),
	lightID( 0 ) {
}

/*
================
LightPlacement::~LightPlacement

Takes the light the placement made out of its set.
================
*/
// FUNCTION: STBC 0x0049a1b0
LightPlacement::~LightPlacement( void ) {
	SetClass *set = GetContainingSet();
	if ( set != NULL || ( set = FindContainingSet() ) != NULL ) {
		set->DeleteLightByID( lightID );
		lightID = 0;
	}
}

/*
================
LightPlacement::ConfigAmbientLight

Sets the light's colour and dimmer when it is an ambient light already;
otherwise replaces it with a new ambient light named after the placement.
================
*/
// FUNCTION: STBC 0x0049a220
void LightPlacement::ConfigAmbientLight( float red, float green, float blue, float dimmer ) {
	LightObjectClass *light = GetLight();
	if ( light != NULL ) {
		NiLight *niLight = light->GetNiLight();
		if ( NiIsKindOf( NiAmbientLight, niLight ) ) {
			niLight->SetAmbientColor( NiColor( red, green, blue ) );
			niLight->SetDimmer( dimmer );
			return;
		}
		if ( light->GetContainingSet() != NULL ) {
			light->GetContainingSet()->DeleteLightByID( light->GetObjID() );
		} else {
			delete light;
		}
	}

	char *lightName = new char[strlen( GetName() ) + strlen( "Light" ) + 1];
	strcpy( lightName, GetName() );
	strcat( lightName, "Light" );
	light = LightObjectClass::Create( LightObjectClass::CreateNiAmbientLight( red, green, blue, dimmer, lightName ) );
	lightID = light->GetObjID();
	SetClass *set = FindContainingSet();
	if ( !set->AddLightToSet( light, lightName ) ) {
		delete light;
		lightID = 0;
	}
	delete [] lightName;
}

/*
================
LightPlacement::ConfigDirectionalLight

Sets the light's colour and dimmer when it is a directional light already;
otherwise replaces it with a new directional light named after the
placement, pointing along the model's forward axis.
================
*/
// FUNCTION: STBC 0x0049a380
void LightPlacement::ConfigDirectionalLight( float red, float green, float blue, float dimmer ) {
	LightObjectClass *light = GetLight();
	if ( light != NULL ) {
		NiLight *niLight = light->GetNiLight();
		if ( NiIsKindOf( NiDirectionalLight, niLight ) ) {
			niLight->SetDiffuseColor( NiColor( red, green, blue ) );
			niLight->SetDimmer( dimmer );
			return;
		}
		if ( light->GetContainingSet() != NULL ) {
			light->GetContainingSet()->DeleteLightByID( light->GetObjID() );
		} else {
			delete light;
		}
	}

	char *lightName = new char[strlen( GetName() ) + strlen( "Light" ) + 1];
	strcpy( lightName, GetName() );
	strcat( lightName, "Light" );
	NiPoint3 forward = TGPoint3::GetModelForward();
	light = LightObjectClass::Create( LightObjectClass::CreateNiDirectionalLight( red, green, blue, dimmer, forward.x, forward.y, forward.z,
																				 lightName ) );
	lightID = light->GetObjID();
	SetClass *set = FindContainingSet();
	if ( !set->AddLightToSet( light, lightName ) ) {
		delete light;
		lightID = 0;
	}
	delete [] lightName;
}

/*
================
LightPlacement::ConfigPointLight

The call does nothing.
================
*/
// FUNCTION: STBC 0x0049a510
void LightPlacement::ConfigPointLight( float, float, float, float, float ) {
}

/*
================
LightPlacement::ConfigSpotLight

The call does nothing.
================
*/
// FUNCTION: STBC 0x0049a520
void LightPlacement::ConfigSpotLight( float, float, float, float, float, float, float, float ) {
}

/*
================
LightPlacement::GetLightType

The kind of the light the placement made; LIGHT_TYPE_NONE when it has none.
================
*/
// FUNCTION: STBC 0x0049a530
int LightPlacement::GetLightType( void ) {
	int type = LIGHT_TYPE_NONE;
	LightObjectClass *light = GetLight();
	if ( light != NULL ) {
		NiLight *niLight = light->GetNiLight();
		if ( niLight != NULL ) {
			if ( niLight->IsKindOf( &NiAmbientLight::rtti ) ) {
				type = LIGHT_TYPE_AMBIENT;
			} else if ( niLight->IsKindOf( &NiDirectionalLight::rtti ) ) {
				type = LIGHT_TYPE_DIRECTIONAL;
			} else if ( niLight->IsKindOf( &NiPointLight::rtti ) ) {
				type = LIGHT_TYPE_POINT;
			} else if ( niLight->IsKindOf( &NiSpotLight::rtti ) ) {
				type = LIGHT_TYPE_SPOT;
			}
		}
	}
	return type;
}

/*
================
LightPlacement::Update

Moves the light with the placement.
================
*/
// FUNCTION: STBC 0x0049a5e0
void LightPlacement::Update( float time ) {
	PlacementObject::Update( time );
	LightObjectClass *light = GetLight();
	if ( light != NULL ) {
		light->SetMatrixRotation( GetRotation() );
		light->SetTranslate( GetTranslate() );
	}
}

/*
================
LightPlacement::GetLight
================
*/
// FUNCTION: STBC 0x0049a630
LightObjectClass *LightPlacement::GetLight( void ) {
	SetClass *set = GetContainingSet();
	if ( set == NULL ) {
		set = FindContainingSet();
	}
	if ( set != NULL ) {
		return LightObjectClass::GetObjectByID( set, lightID );
	}
	return NULL;
}

/*
================
LightPlacement::WriteScriptCreate

Writes the line of the saved script that creates the placement.
================
*/
// FUNCTION: STBC 0x0049a660
bool LightPlacement::WriteScriptCreate( FILE *file, char *setName ) {
	fprintf( file, "\t# Light position \"%s\"\n", GetName() );
	if ( GetModelName() != NULL ) {
		fprintf( file, "\tkThis = App.LightPlacement_Create(\"%s\", sSetName, \"%s\")\n", GetName(), GetModelName() );
	} else {
		fprintf( file, "\tkThis = App.LightPlacement_Create(\"%s\", sSetName, None)\n", GetName() );
	}
	return true;
}

/*
================
LightPlacement::WriteScriptProperties

Writes PlacementObject's lines, then the line that configures the light.
PlacementObject's result is not checked.
================
*/
// FUNCTION: STBC 0x0049a6c0
bool LightPlacement::WriteScriptProperties( FILE *file ) {
	PlacementObject::WriteScriptProperties( file );
	LightObjectClass *light = GetLight();
	if ( light != NULL ) {
		NiLight *niLight = light->GetNiLight();
		if ( niLight != NULL ) {
			float dimmer = niLight->GetDimmer();
			if ( niLight->IsKindOf( &NiAmbientLight::rtti ) ) {
				NiColor color = niLight->GetAmbientColor();
				fprintf( file, "\tkThis.ConfigAmbientLight(%f, %f, %f, %f)\n", color.r, color.g, color.b, dimmer );
				return true;
			}
			if ( niLight->IsKindOf( &NiDirectionalLight::rtti ) ) {
				NiColor color = niLight->GetDiffuseColor();
				fprintf( file, "\tkThis.ConfigDirectionalLight(%f, %f, %f, %f)\n", color.r, color.g, color.b, dimmer );
			}
		}
	}
	return true;
}

/*
================
LightPlacement::Serialize
================
*/
// FUNCTION: STBC 0x0049a7d0
bool LightPlacement::Serialize( TGStream *stream ) {
	if ( !PlacementObject::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( lightID );
	return true;
}

/*
================
LightPlacement::UnSerialize
================
*/
// FUNCTION: STBC 0x0049a800
bool LightPlacement::UnSerialize( TGStream *stream ) {
	if ( !PlacementObject::UnSerialize( stream ) ) {
		return false;
	}
	lightID = stream->ReadID();
	return true;
}
