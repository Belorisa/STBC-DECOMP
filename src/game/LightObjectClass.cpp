/*
===============================================================================

	LightObjectClass.cpp

===============================================================================
*/

#include <iostream>
#include "LightObjectClass.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiLight.h"
#include "TGEventHandlerTable.h"
#include "NiAmbientLight.h"
#include "NiDirectionalLight.h"
#include "NiPointLight.h"
#include "NiSpotLight.h"
#include "TGStream.h"
#include "TGPoint3.h"
#include "LODModelManager.h"
#include "NiMath.h"
#include "NiBinaryVoxelData.h"
#include "NiBinaryVoxelExtraData.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00434970 _$E459
// FUNCTION: STBC 0x00434990 _$E458

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00434020 _$E32
// FUNCTION: STBC 0x00434030 _$E29
// FUNCTION: STBC 0x00434040 _$E31
// FUNCTION: STBC 0x00434050 _$E30
// FUNCTION: STBC 0x00434060 _$E38
// FUNCTION: STBC 0x00434070 _$E35
// FUNCTION: STBC 0x00434080 _$E37
// FUNCTION: STBC 0x00434090 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004329c0 _$E164
// FUNCTION: STBC 0x004329d0 _$E163
// FUNCTION: STBC 0x004329e0 _$E168
// FUNCTION: STBC 0x004329f0 _$E167
// FUNCTION: STBC 0x004340a0 _$E73
// FUNCTION: STBC 0x004340b0 _$E72
// FUNCTION: STBC 0x004340c0 _$E172
// FUNCTION: STBC 0x004340d0 _$E171
// FUNCTION: STBC 0x004340e0 _$E77
// FUNCTION: STBC 0x004340f0 _$E76
// FUNCTION: STBC 0x00434100 _$E81
// FUNCTION: STBC 0x00434110 _$E80
// FUNCTION: STBC 0x00434120 _$E85
// FUNCTION: STBC 0x00434130 _$E84
// FUNCTION: STBC 0x00434140 _$E89
// FUNCTION: STBC 0x00434150 _$E88
// FUNCTION: STBC 0x00434160 _$E104
// FUNCTION: STBC 0x00434170 _$E103
// FUNCTION: STBC 0x004342c0 _$E179
// FUNCTION: STBC 0x004342d0 _$E178
// FUNCTION: STBC 0x004342e0 _$E192
// FUNCTION: STBC 0x004342f0 _$E191
// FUNCTION: STBC 0x00434300 _$E109
// FUNCTION: STBC 0x00434310 _$E108
// FUNCTION: STBC 0x00434330 _$E265
// FUNCTION: STBC 0x00434340 _$E264
// FUNCTION: STBC 0x00434350 _$E113
// FUNCTION: STBC 0x00434360 _$E112
// FUNCTION: STBC 0x00434370 _$E269
// FUNCTION: STBC 0x00434380 _$E268
// FUNCTION: STBC 0x00434390 _$E276
// FUNCTION: STBC 0x004343a0 _$E275
// FUNCTION: STBC 0x004343b0 _$E295
// FUNCTION: STBC 0x004343c0 _$E294
// FUNCTION: STBC 0x004343d0 _$E299
// FUNCTION: STBC 0x004343e0 _$E298
// FUNCTION: STBC 0x004343f0 _$E197
// FUNCTION: STBC 0x00434400 _$E196
// FUNCTION: STBC 0x00434450 _$E284
// FUNCTION: STBC 0x00434460 _$E283
// FUNCTION: STBC 0x00434470 _$E288
// FUNCTION: STBC 0x00434480 _$E287
// FUNCTION: STBC 0x00434490 _$E303
// FUNCTION: STBC 0x004344a0 _$E302
// FUNCTION: STBC 0x004344b0 _$E310
// FUNCTION: STBC 0x004344c0 _$E309
// FUNCTION: STBC 0x004344d0 _$E346
// FUNCTION: STBC 0x004344e0 _$E345
// FUNCTION: STBC 0x004344f0 _$E352
// FUNCTION: STBC 0x00434500 _$E351
// FUNCTION: STBC 0x00434510 _$E142
// FUNCTION: STBC 0x00434520 _$E141
// FUNCTION: STBC 0x00434530 _$E146
// FUNCTION: STBC 0x00434540 _$E145
// FUNCTION: STBC 0x00434550 _$E314
// FUNCTION: STBC 0x00434560 _$E313
// FUNCTION: STBC 0x00434570 _$E318
// FUNCTION: STBC 0x00434580 _$E317
// FUNCTION: STBC 0x00434590 _$E322
// FUNCTION: STBC 0x004345a0 _$E321
// FUNCTION: STBC 0x004345b0 _$E326
// FUNCTION: STBC 0x004345c0 _$E325
// FUNCTION: STBC 0x004345d0 _$E330
// FUNCTION: STBC 0x004345e0 _$E329
// FUNCTION: STBC 0x004345f0 _$E334
// FUNCTION: STBC 0x00434600 _$E333
// FUNCTION: STBC 0x00434610 _$E338
// FUNCTION: STBC 0x00434620 _$E337
// FUNCTION: STBC 0x00434630 _$E342
// FUNCTION: STBC 0x00434640 _$E341
// FUNCTION: STBC 0x00434650 _$E202
// FUNCTION: STBC 0x00434660 _$E201
// FUNCTION: STBC 0x00434670 _$E150
// FUNCTION: STBC 0x00434680 _$E149
// FUNCTION: STBC 0x00434690 _$E207
// FUNCTION: STBC 0x004346a0 _$E206
// FUNCTION: STBC 0x004346b0 _$E356
// FUNCTION: STBC 0x004346c0 _$E355
// FUNCTION: STBC 0x004346d0 _$E360
// FUNCTION: STBC 0x004346e0 _$E359
// FUNCTION: STBC 0x004346f0 _$E364
// FUNCTION: STBC 0x00434700 _$E363
// FUNCTION: STBC 0x00434710 _$E368
// FUNCTION: STBC 0x00434720 _$E367
// FUNCTION: STBC 0x00434730 _$E130
// FUNCTION: STBC 0x00434740 _$E129
// FUNCTION: STBC 0x00434750 _$E372
// FUNCTION: STBC 0x00434760 _$E371
// FUNCTION: STBC 0x00434770 _$E376
// FUNCTION: STBC 0x00434780 _$E375
// FUNCTION: STBC 0x00434790 _$E380
// FUNCTION: STBC 0x004347a0 _$E379
// FUNCTION: STBC 0x004347b0 _$E213
// FUNCTION: STBC 0x004347c0 _$E212
// FUNCTION: STBC 0x004347d0 _$E218
// FUNCTION: STBC 0x004347e0 _$E217
// FUNCTION: STBC 0x004347f0 _$E228
// FUNCTION: STBC 0x00434800 _$E227
// FUNCTION: STBC 0x00434900 _$E154
// FUNCTION: STBC 0x00434910 _$E153
// FUNCTION: STBC 0x00434930 _$E233
// FUNCTION: STBC 0x00434940 _$E232
// FUNCTION: STBC 0x00434950 _$E384
// FUNCTION: STBC 0x00434960 _$E383
// FUNCTION: STBC 0x004349a0 _$E388
// FUNCTION: STBC 0x004349b0 _$E387
// FUNCTION: STBC 0x004349c0 _$E238
// FUNCTION: STBC 0x004349d0 _$E237
// FUNCTION: STBC 0x004349e0 _$E158
// FUNCTION: STBC 0x004349f0 _$E157
// FUNCTION: STBC 0x00434a50 _$E223
// FUNCTION: STBC 0x00434a60 _$E222
// FUNCTION: STBC 0x00434a70 _$E392
// FUNCTION: STBC 0x00434a80 _$E391
// FUNCTION: STBC 0x00434a90 _$E396
// FUNCTION: STBC 0x00434aa0 _$E395
// FUNCTION: STBC 0x00434ab0 _$E243
// FUNCTION: STBC 0x00434ac0 _$E242
// FUNCTION: STBC 0x00434ad0 _$E248
// FUNCTION: STBC 0x00434ae0 _$E247
// FUNCTION: STBC 0x00434af0 _$E400
// FUNCTION: STBC 0x00434b00 _$E399
// FUNCTION: STBC 0x00434b10 _$E404
// FUNCTION: STBC 0x00434b20 _$E403
// FUNCTION: STBC 0x00434b30 _$E408
// FUNCTION: STBC 0x00434b40 _$E407
// FUNCTION: STBC 0x00434b50 _$E412
// FUNCTION: STBC 0x00434b60 _$E411
// FUNCTION: STBC 0x00434b70 _$E416
// FUNCTION: STBC 0x00434b80 _$E415
// FUNCTION: STBC 0x00434b90 _$E420
// FUNCTION: STBC 0x00434ba0 _$E419
// FUNCTION: STBC 0x00434bb0 _$E424
// FUNCTION: STBC 0x00434bc0 _$E423
// FUNCTION: STBC 0x00434bd0 _$E428
// FUNCTION: STBC 0x00434be0 _$E427
// FUNCTION: STBC 0x00434bf0 _$E253
// FUNCTION: STBC 0x00434c00 _$E252
// FUNCTION: STBC 0x00434c10 _$E432
// FUNCTION: STBC 0x00434c20 _$E431
// FUNCTION: STBC 0x00434c30 _$E121
// FUNCTION: STBC 0x00434c40 _$E120
// FUNCTION: STBC 0x00434c50 _$E258
// FUNCTION: STBC 0x00434c60 _$E257
// FUNCTION: STBC 0x00434c70 _$E436
// FUNCTION: STBC 0x00434c80 _$E435
// FUNCTION: STBC 0x00434c90 _$E441
// FUNCTION: STBC 0x00434ca0 _$E440
// FUNCTION: STBC 0x00434cb0 _$E445
// FUNCTION: STBC 0x00434cc0 _$E444

/*
================
LightObjectClass::AddToSet

Adds the light to the set's list of its class type, and to those of its
base classes.
================
*/
// FUNCTION: STBC 0x00432a50
void LightObjectClass::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_LIGHT_OBJECT );
		BaseObjectClass::AddToSet( set );
	}
}

/*
================
LightObjectClass::RemoveFromSet
================
*/
// FUNCTION: STBC 0x00432a80
void LightObjectClass::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_LIGHT_OBJECT );
		BaseObjectClass::RemoveFromSet( set );
	}
}

/*
================
LightObjectClass::GetClassObjects

The set's light objects and their number; NULL and 0 when there are none.
================
*/
// FUNCTION: STBC 0x00432ab0
LightObjectClass **LightObjectClass::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (LightObjectClass **)set->objectTable.GetObjects( CT_LIGHT_OBJECT, count );
	}
	*count = 0;
	return NULL;
}

/*
================
LightObjectClass::GetNumClassObjects

The number of the set's lights.
================
*/
// FUNCTION: STBC 0x00432ae0 ?GetNumClassObjects@LightObjectClass@@SAHPAVSetClass@@@Z
int LightObjectClass::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_LIGHT_OBJECT );
	}
	return 0;
}

/*
================
LightObjectClass::GetObjectByID

The light object with the given ID in the set, or among every object when
the set is NULL; NULL when it is none or not a light object.
================
*/
// FUNCTION: STBC 0x00432b00
LightObjectClass *LightObjectClass::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_LIGHT_OBJECT ) ) {
			return (LightObjectClass *)object;
		}
		return NULL;
	}
	return (LightObjectClass *)set->GetClassObject( CT_LIGHT_OBJECT, id );
}

/*
================
LightObjectClass::GetObject

The light with the name in the set, or in the last set that has one when the
set is NULL; NULL when there is none.
================
*/
// FUNCTION: STBC 0x00432b70 ?GetObject@LightObjectClass@@SAPAV1@PAVSetClass@@PAD@Z
LightObjectClass *LightObjectClass::GetObject( SetClass *set, char *name_ ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_LIGHT_OBJECT, name_ );
		}
		return (LightObjectClass *)object;
	}
	return (LightObjectClass *)set->GetClassObject( CT_LIGHT_OBJECT, name_ );
}

/*
================
LightObjectClass::Cast

The object as a LightObjectClass; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00432bd0 ?Cast@LightObjectClass@@SAPAV1@PAVTGObject@@@Z
LightObjectClass *LightObjectClass::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_LIGHT_OBJECT ) ) {
		return (LightObjectClass *)object;
	}
	return NULL;
}

/*
================
LightObjectClass::LightObjectClass
================
*/
// FUNCTION: STBC 0x00432c00 ??0LightObjectClass@@QAE@J@Z
LightObjectClass::LightObjectClass( long id ) : BaseObjectClass( id ), illuminatedObjects( 2 ) {
}

// FUNCTION: STBC 0x00432a00 _$E451
// FUNCTION: STBC 0x00432a10 _$E447
// FUNCTION: STBC 0x00432a20 _$E450
// FUNCTION: STBC 0x00432a30 _$E448
// DATA: STBC 0x0097f4c0
TGEventHandlerTable LightObjectClass::classHandlers;

/*
================
LightObjectClass::GetObjType
================
*/
// FUNCTION: STBC 0x00432c40
int LightObjectClass::GetObjType( void ) {
	return CT_LIGHT_OBJECT;
}

/*
================
LightObjectClass::GetClassName
================
*/
// FUNCTION: STBC 0x00432ca0
char *LightObjectClass::GetClassName( void ) {
	return "LightObjectClass";
}

/*
================
LightObjectClass::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00432cb0
char *LightObjectClass::GetSwigTypeName( void ) {
	return "_p_LightObjectClass";
}

/*
================
LightObjectClass::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00432cc0
char *LightObjectClass::GetPythonClassName( void ) {
	return "LightObjectClassPtr";
}

/*
================
LightObjectClass::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00432cd0
TGEventHandlerTable *LightObjectClass::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
LightObjectClass::~LightObjectClass
================
*/
// FUNCTION: STBC 0x00432d10
LightObjectClass::~LightObjectClass( void ) {
}

/*
================
LightObjectClass::Create

Wraps the NetImmerse light in a light object named after it.
================
*/
// FUNCTION: STBC 0x00432d60 ?Create@LightObjectClass@@SAPAV1@PAVNiLight@@@Z
LightObjectClass *LightObjectClass::Create( NiLight *light ) {
	LightObjectClass *object = new LightObjectClass;
	object->SetNiObject( light );
	object->SetName( const_cast<char *>( light->GetName() ) );
	return object;
}

/*
================
GetUnitTurnBetween

The angle, and the unit axis, of the turn that takes from onto to; a zero
axis when they are parallel (invented: GetTurnBetween's shape, with
UnitCross). The spot and directional lights' calls of UnitCross, Dot,
NiACos and the axis copy go out of line only one inline level down, inside
the share this call gets.
================
*/
inline void GetUnitTurnBetween( float &angle, NiPoint3 &axis, const NiPoint3 &from, const NiPoint3 &to ) {
	axis = to.UnitCross( from );
	angle = NiACos( from.Dot( to ) );
}

/*
================
LightObjectClass::CreateNiPointLight

A point light of the colour, named, with a quarter of it for ambient and
white specular; a non-negative attenuation sets the linear attenuation to
2 over it. Without glow maps the dimmer is doubled, up to 1.
================
*/
// FUNCTION: STBC 0x00432dc0 ?CreateNiPointLight@LightObjectClass@@SAPAVNiLight@@MMMMMPAD@Z
NiLight *LightObjectClass::CreateNiPointLight( float red, float green, float blue, float dimmer, float linearAttenuation,
											   char *name ) {
	if ( !g_kLODModelManager.AreGlowMapsEnabled() ) {
		dimmer = dimmer + dimmer;
		if ( dimmer > 1.0f ) {
			dimmer = 1.0f;
		}
	}
	NiPointLight *light = new NiPointLight;
	light->SetAmbientColor( 0.25f * NiColor( red, green, blue ) );
	light->SetDiffuseColor( NiColor( red, green, blue ) );
	light->SetSpecularColor( NiColor( 1.0f, 1.0f, 1.0f ) );
	light->SetDimmer( dimmer );
	if ( linearAttenuation >= 0.0f ) {
		light->SetLinearAttenuation( 2.0f / linearAttenuation );
	}
	light->SetName( name );
	return light;
}

/*
================
LightObjectClass::CreateNiSpotLight

A spot light of the colour, named, pointing the direction, with a quarter
of the colour for ambient and white specular; the spot angle is half the
angle. Without glow maps the dimmer is doubled, up to 1.
================
*/
// FUNCTION: STBC 0x00432f90 ?CreateNiSpotLight@LightObjectClass@@SAPAVNiLight@@MMMMMMMMPAD@Z
NiLight *LightObjectClass::CreateNiSpotLight( float red, float green, float blue, float dimmer, float directionX, float directionY,
											  float directionZ, float angle, char *name ) {
	if ( !g_kLODModelManager.AreGlowMapsEnabled() ) {
		dimmer = dimmer + dimmer;
		if ( dimmer > 1.0f ) {
			dimmer = 1.0f;
		}
	}
	NiSpotLight *light = new NiSpotLight;
	// MATCH-PENDING: R17, exact only through the invented GetUnitTurnBetween (retail's out-of-line UnitCross and axis copy beside an expanded Dot need it one inline level down) and a bare block whose only evidence is the frame: retail's ambient colour temporaries reuse the axis and direction slots
	{
		NiPoint3 axis;
		float turn;
		GetUnitTurnBetween( turn, axis, NiPoint3( 1.0f, 0.0f, 0.0f ), NiPoint3( directionX, directionY, directionZ ) );
		if ( axis == NiPoint3::ZERO ) {
			axis = NiPoint3( 0.0f, 1.0f, 0.0f );
		}
		NiMatrix3 rotation;
		rotation.MakeRotation( turn, axis );
		light->SetRotate( rotation );
	}
	light->SetSpotAngle( angle * 0.5f );
	light->SetAmbientColor( 0.25f * NiColor( red, green, blue ) );
	light->SetDiffuseColor( NiColor( red, green, blue ) );
	light->SetSpecularColor( NiColor( 1.0f, 1.0f, 1.0f ) );
	light->SetDimmer( dimmer );
	light->SetName( name );
	return light;
}

/*
================
LightObjectClass::CreateNiAmbientLight

An ambient light of the colour, named. Without glow maps the dimmer is
doubled, up to 1.
================
*/
// FUNCTION: STBC 0x00433220 ?CreateNiAmbientLight@LightObjectClass@@SAPAVNiLight@@MMMMPAD@Z
NiLight *LightObjectClass::CreateNiAmbientLight( float red, float green, float blue, float dimmer, char *name ) {
	if ( !g_kLODModelManager.AreGlowMapsEnabled() ) {
		dimmer = dimmer + dimmer;
		if ( dimmer > 1.0f ) {
			dimmer = 1.0f;
		}
	}
	NiAmbientLight *light = new NiAmbientLight;
	light->SetAmbientColor( NiColor( red, green, blue ) );
	light->SetDimmer( dimmer );
	light->SetName( name );
	return light;
}

/*
================
LightObjectClass::CreateNiDirectionalLight

A directional light of the colour, named, turned from the x axis to the
direction, with black ambient and specular. Without glow maps the dimmer
is doubled, up to 1.
================
*/
// FUNCTION: STBC 0x004332f0 ?CreateNiDirectionalLight@LightObjectClass@@SAPAVNiLight@@MMMMMMMPAD@Z
NiLight *LightObjectClass::CreateNiDirectionalLight( float red, float green, float blue, float dimmer, float directionX,
													 float directionY, float directionZ, char *name ) {
	if ( !g_kLODModelManager.AreGlowMapsEnabled() ) {
		dimmer = dimmer + dimmer;
		if ( dimmer > 1.0f ) {
			dimmer = 1.0f;
		}
	}
	NiDirectionalLight *light = new NiDirectionalLight;
	// MATCH-PENDING: R17, exact only through the invented GetUnitTurnBetween: retail's out-of-line UnitCross, Dot and NiACos beside an expanded axis copy need them one inline level down; no evidence names the helper
	NiPoint3 axis;
	float turn;
	GetUnitTurnBetween( turn, axis, NiPoint3( 1.0f, 0.0f, 0.0f ), NiPoint3( directionX, directionY, directionZ ) );
	if ( axis == NiPoint3::ZERO ) {
		axis = NiPoint3( 0.0f, 1.0f, 0.0f );
	}
	NiMatrix3 rotation;
	rotation.MakeRotation( turn, axis );
	light->SetRotate( rotation );
	light->SetAmbientColor( NiColor::BLACK );
	light->SetDiffuseColor( NiColor( red, green, blue ) );
	light->SetSpecularColor( NiColor::BLACK );
	light->SetDimmer( dimmer );
	light->SetName( name );
	return light;
}

/*
================
LightObjectClass::Update
================
*/
// FUNCTION: STBC 0x00433510
void LightObjectClass::Update( float time ) {
	BaseObjectClass::Update( time );
}

/*
================
LightObjectClass::GetNiLight
================
*/
// FUNCTION: STBC 0x00433520 ?GetNiLight@LightObjectClass@@QAEPAVNiLight@@XZ
NiLight *LightObjectClass::GetNiLight( void ) {
	return NiDynamicCast( NiLight, niObject );
}

/*
================
LightObjectClass::SetIntensity

Scales the light's colours by the intensity.
================
*/
// FUNCTION: STBC 0x00433560 ?SetIntensity@LightObjectClass@@QAEXM@Z
void LightObjectClass::SetIntensity( float intensity ) {
	NiLight *light = GetNiLight();
	if ( light != NULL ) {
		light->SetDimmer( intensity );
	}
}

/*
================
LightObjectClass::GetIntensity

The light's dimmer; 0 without a light.
================
*/
// FUNCTION: STBC 0x00433590 ?GetIntensity@LightObjectClass@@QAEMXZ
float LightObjectClass::GetIntensity( void ) {
	NiLight *light = GetNiLight();
	if ( light != NULL ) {
		return light->GetDimmer();
	}
	return 0.0f;
}

/*
================
LightObjectClass::AddIlluminatedObject

Lets the light shine on the object's node alone: the light stops shining on
the set's whole scene.
================
*/
// FUNCTION: STBC 0x004335b0
void LightObjectClass::AddIlluminatedObject( BaseObjectClass *object ) {
	NiLight *light = GetNiLight();
	if ( light != NULL && object != NULL ) {
		if ( GetContainingSet() != NULL ) {
			light->DetachAffectedNode( GetContainingSet()->sceneRoot );
			GetContainingSet()->sceneChanged = true;
			light->AttachAffectedNode( object->GetNode() );
		} else {
			light->AttachAffectedNode( object->GetNode() );
			object->GetNode()->UpdateEffects();
		}
		illuminatedObjects.AddTail( object->GetObjID() );
	}
}

/*
================
LightObjectClass::RemoveIlluminatedObject
================
*/
// FUNCTION: STBC 0x00433680
void LightObjectClass::RemoveIlluminatedObject( BaseObjectClass *object ) {
	NiLight *light = GetNiLight();
	if ( light != NULL && object != NULL ) {
		light->DetachAffectedNode( object->GetNode() );
		if ( GetContainingSet() != NULL ) {
			GetContainingSet()->sceneChanged = true;
		} else {
			object->GetNode()->UpdateEffects();
		}
		illuminatedObjects.Remove( object->GetObjID() );
	}
}

/*
================
LightObjectClass::IlluminateEntireSet

Lets the light shine on the whole scene and the backdrops of the set.
================
*/
// FUNCTION: STBC 0x004337c0
void LightObjectClass::IlluminateEntireSet( void ) {
	if ( GetContainingSet() != NULL ) {
		NiLight *light = GetNiLight();
		if ( light != NULL ) {
			light->DetachAllAffectedNodes();
			light->AttachAffectedNode( GetContainingSet()->sceneRoot );
			light->AttachAffectedNode( GetContainingSet()->backdropRoot );
			GetContainingSet()->sceneChanged = true;
		}
	}
}

/*
================
LightObjectClass::UnilluminateEntireSet

Stops the light shining on anything.
================
*/
// FUNCTION: STBC 0x00433810
void LightObjectClass::UnilluminateEntireSet( void ) {
	NiLight *light = GetNiLight();
	if ( light != NULL ) {
		light->DetachAllAffectedNodes();
		if ( GetContainingSet() != NULL ) {
			GetContainingSet()->sceneChanged = true;
		}
	}
}

/*
================
LightObjectClass::SetContainingSet

A light in a set shines on the set's scene and backdrops.
================
*/
// FUNCTION: STBC 0x00433840
void LightObjectClass::SetContainingSet( SetClass *set ) {
	BaseObjectClass::SetContainingSet( set );
	if ( set != NULL ) {
		NiLight *light = GetNiLight();
		if ( light != NULL ) {
			light->AttachAffectedNode( set->sceneRoot );
			light->AttachAffectedNode( set->backdropRoot );
		}
	}
}

/*
================
LightObjectClass::Serialize

The colours and the dimmer of the light, the position and attenuation of
a point light, the direction and cone of a spot light, a code for the kind
of light, then the IDs of the objects it shines on alone. The dimmer is
written halved when there are no glow maps. A directional light's direction
is not written.
================
*/
// FUNCTION: STBC 0x00433880
bool LightObjectClass::Serialize( TGStream *stream ) {
	if ( !BaseObjectClass::Serialize( stream ) ) {
		return false;
	}
	NiLight *light = GetNiLight();
	stream->WriteBool( light != NULL );
	if ( light == NULL ) {
		return true;
	}
	stream->WriteFloat( light->GetAmbientColor().r );
	stream->WriteFloat( light->GetAmbientColor().g );
	stream->WriteFloat( light->GetAmbientColor().b );
	stream->WriteFloat( light->GetDiffuseColor().r );
	stream->WriteFloat( light->GetDiffuseColor().g );
	stream->WriteFloat( light->GetDiffuseColor().b );
	stream->WriteFloat( light->GetSpecularColor().r );
	stream->WriteFloat( light->GetSpecularColor().g );
	stream->WriteFloat( light->GetSpecularColor().b );
	float dimmer = light->GetDimmer();
	if ( !g_kLODModelManager.AreGlowMapsEnabled() ) {
		dimmer = dimmer * 0.5f;
	}
	stream->WriteFloat( dimmer );
	if ( light->IsKindOf( &NiPointLight::rtti ) ) {
		if ( light->IsKindOf( &NiSpotLight::rtti ) ) {
			stream->WriteChar( 1 );
		} else {
			stream->WriteChar( 0 );
		}
		NiPoint3 position = light->GetWorldTranslate();
		stream->WriteFloat( position.x );
		stream->WriteFloat( position.y );
		stream->WriteFloat( position.z );
		stream->WriteFloat( ( (NiPointLight *)light )->GetConstantAttenuation() );
		stream->WriteFloat( ( (NiPointLight *)light )->GetLinearAttenuation() );
		stream->WriteFloat( ( (NiPointLight *)light )->GetQuadraticAttenuation() );
		if ( light->IsKindOf( &NiSpotLight::rtti ) ) {
			NiPoint3 direction = ( (NiSpotLight *)light )->GetWorldDirection();
			stream->WriteFloat( direction.x );
			stream->WriteFloat( direction.y );
			stream->WriteFloat( direction.z );
			stream->WriteFloat( ( (NiSpotLight *)light )->GetSpotAngle() );
			stream->WriteFloat( ( (NiSpotLight *)light )->GetSpotExponent() );
		}
	}
	if ( light->IsKindOf( &NiAmbientLight::rtti ) ) {
		stream->WriteChar( 3 );
	}
	if ( light->IsKindOf( &NiDirectionalLight::rtti ) ) {
		stream->WriteChar( 2 );
	}
	stream->WriteLong( illuminatedObjects.GetSize() );
	NiTListIterator pos = illuminatedObjects.GetHeadPos();
	while ( pos != NULL ) {
		stream->WriteID( illuminatedObjects.GetNext( pos ) );
	}
	return true;
}

/*
================
LightObjectClass::UnSerialize

Makes the light the stream describes and lists the IDs of the objects it
shines on alone. A directional light is made with the diffuse colour, the
others with the ambient one. The specular colour, the position and the
attenuations (but the linear one of a point light) are read and dropped;
the factories derive them again.
================
*/
// FUNCTION: STBC 0x00433b40
bool LightObjectClass::UnSerialize( TGStream *stream ) {
	if ( !BaseObjectClass::UnSerialize( stream ) ) {
		return false;
	}
	if ( !stream->ReadBool() ) {
		return true;
	}
	NiLight *light = NULL;
	NiColor ambient;
	ambient.r = stream->ReadFloat();
	ambient.g = stream->ReadFloat();
	ambient.b = stream->ReadFloat();
	NiColor diffuse;
	diffuse.r = stream->ReadFloat();
	diffuse.g = stream->ReadFloat();
	diffuse.b = stream->ReadFloat();
	stream->ReadFloat();
	stream->ReadFloat();
	stream->ReadFloat();
	float dimmer = stream->ReadFloat();
	if ( !g_kLODModelManager.AreGlowMapsEnabled() ) {
		dimmer = dimmer + dimmer;
	}
	char kind = stream->ReadChar();
	switch ( kind ) {
	case 0:
	case 1: {
		stream->ReadFloat();
		stream->ReadFloat();
		stream->ReadFloat();
		stream->ReadFloat();
		float linearAttenuation = stream->ReadFloat();
		stream->ReadFloat();
		if ( kind == 0 ) {
			light = CreateNiPointLight( ambient.r, ambient.g, ambient.b, dimmer, linearAttenuation, GetName() );
		} else {
			NiPoint3 spotDirection;
			spotDirection.x = stream->ReadFloat();
			spotDirection.y = stream->ReadFloat();
			spotDirection.z = stream->ReadFloat();
			float angle = stream->ReadFloat();
			stream->ReadFloat();
			light = CreateNiSpotLight( ambient.r, ambient.g, ambient.b, dimmer, spotDirection.x, spotDirection.y, spotDirection.z, angle, GetName() );
		}
		break;
	}
	case 3:
		light = CreateNiAmbientLight( ambient.r, ambient.g, ambient.b, dimmer, GetName() );
		break;
	case 2: {
		NiPoint3 direction = TGPoint3::GetModelForward();
		light = CreateNiDirectionalLight( diffuse.r, diffuse.g, diffuse.b, dimmer, direction.x, direction.y, direction.z, GetName() );
		break;
	}
	}
	SetNiObject( light );
	long count = stream->ReadLong();
	for ( long i = 0; i < count; i++ ) {
		illuminatedObjects.AddTail( stream->ReadID() );
	}
	return true;
}

/*
================
LightObjectClass::FixUpIlluminatedObjects

Lights the objects of the list afresh, now that they may exist: the list
holds the IDs UnSerialize loaded.
================
*/
// FUNCTION: STBC 0x00433e90
void LightObjectClass::FixUpIlluminatedObjects( void ) {
	if ( illuminatedObjects.GetSize() > 0 ) {
		UnilluminateEntireSet();
		NiTListIterator pos = illuminatedObjects.GetHeadPos();
		NiTList<long> ids( illuminatedObjects.GetSize() );
		while ( pos != NULL ) {
			ids.AddTail( illuminatedObjects.GetNext( pos ) );
		}
		illuminatedObjects.RemoveAll();
		pos = ids.GetHeadPos();
		while ( pos != NULL ) {
			BaseObjectClass *object = BaseObjectClass::GetObjectByID( NULL, ids.GetNext( pos ) );
			if ( object != NULL ) {
				AddIlluminatedObject( object );
			}
		}
	}
}

