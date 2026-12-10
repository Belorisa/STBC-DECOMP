/*
===============================================================================

	Nebula.cpp

	The nebula and the meta nebula in one unit: retail's code for both lies
	in one run, 0x597330-0x59C6AF, opened by this unit's <iostream>
	initialisers and closed by its locale pair, with no initialisers of
	its own between; MetaNebula::Cast (0x5973E0) sits between
	Nebula::Cast and TGFuzzyClusterInnerGeom's NiRTTI initialiser, and
	the registration stubs between the meta nebula's functions store into
	the same .bss block as the nebula's (0x98DE08-0x98DF34). With /Gy the
	linker keeps an object's sections together, so the two classes were
	compiled from one source file.

===============================================================================
*/

#include <iostream>
#include "Nebula.h"
#include "MetaNebula.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiAccumulator.h"
#include "DamageableObject.h"
#include "DistanceModifier.h"
#include "TGFuzzyClusterGeom.h"
#include "ShipClass.h"
#include "TGEvent.h"
#include "TGEventManager.h"
#include "TGPointerMap.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "NiNode.h"
#include "NiCamera.h"
#include "NiMaterialProperty.h"
#include "NiMath.h"
#include "GlowPass.h"
#include "ImageManagerClass.h"
#include "NiAlphaProperty.h"
#include "NiFogProperty.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "TGModelUtils.h"
#include "PyEmbed.h"
#include "TGPoint3.h"
#include "NiTriShape.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0059c680 _$E515
// FUNCTION: STBC 0x0059c6a0 _$E514

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00597330 _$E32
// FUNCTION: STBC 0x00597340 _$E29
// FUNCTION: STBC 0x00597350 _$E31
// FUNCTION: STBC 0x00597360 _$E30
// FUNCTION: STBC 0x00597370 _$E38
// FUNCTION: STBC 0x00597380 _$E35
// FUNCTION: STBC 0x00597390 _$E37
// FUNCTION: STBC 0x005973a0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00598290 _$E73
// FUNCTION: STBC 0x005982a0 _$E72
// FUNCTION: STBC 0x00598d30 _$E143
// FUNCTION: STBC 0x00598d40 _$E142
// FUNCTION: STBC 0x00599f90 _$E77
// FUNCTION: STBC 0x00599fa0 _$E76
// FUNCTION: STBC 0x0059a070 _$E81
// FUNCTION: STBC 0x0059a080 _$E80
// FUNCTION: STBC 0x0059aa60 _$E85
// FUNCTION: STBC 0x0059aa70 _$E84
// FUNCTION: STBC 0x0059ab60 _$E89
// FUNCTION: STBC 0x0059ab70 _$E88
// FUNCTION: STBC 0x0059b150 _$E104
// FUNCTION: STBC 0x0059b160 _$E103
// FUNCTION: STBC 0x0059bda0 _$E203
// FUNCTION: STBC 0x0059bdb0 _$E202
// FUNCTION: STBC 0x0059bdc0 _$E216
// FUNCTION: STBC 0x0059bdd0 _$E215
// FUNCTION: STBC 0x0059bde0 _$E109
// FUNCTION: STBC 0x0059bdf0 _$E108
// FUNCTION: STBC 0x0059be00 _$E288
// FUNCTION: STBC 0x0059be10 _$E287
// FUNCTION: STBC 0x0059be20 _$E113
// FUNCTION: STBC 0x0059be30 _$E112
// FUNCTION: STBC 0x0059be40 _$E292
// FUNCTION: STBC 0x0059be50 _$E291
// FUNCTION: STBC 0x0059be60 _$E299
// FUNCTION: STBC 0x0059be70 _$E298
// FUNCTION: STBC 0x0059be80 _$E319
// FUNCTION: STBC 0x0059be90 _$E318
// FUNCTION: STBC 0x0059bea0 _$E323
// FUNCTION: STBC 0x0059beb0 _$E322
// FUNCTION: STBC 0x0059bec0 _$E221
// FUNCTION: STBC 0x0059bed0 _$E220
// FUNCTION: STBC 0x0059bee0 _$E156
// FUNCTION: STBC 0x0059bef0 _$E155
// FUNCTION: STBC 0x0059bf00 _$E160
// FUNCTION: STBC 0x0059bf10 _$E159
// FUNCTION: STBC 0x0059bf20 _$E164
// FUNCTION: STBC 0x0059bf30 _$E163
// FUNCTION: STBC 0x0059bf40 _$E171
// FUNCTION: STBC 0x0059bf50 _$E170
// FUNCTION: STBC 0x0059bf60 _$E175
// FUNCTION: STBC 0x0059bf70 _$E174
// FUNCTION: STBC 0x0059bf80 _$E181
// FUNCTION: STBC 0x0059bf90 _$E180
// FUNCTION: STBC 0x0059bfa0 _$E327
// FUNCTION: STBC 0x0059bfb0 _$E326
// FUNCTION: STBC 0x0059bfc0 _$E331
// FUNCTION: STBC 0x0059bfd0 _$E330
// FUNCTION: STBC 0x0059bfe0 _$E335
// FUNCTION: STBC 0x0059bff0 _$E334
// FUNCTION: STBC 0x0059c000 _$E339
// FUNCTION: STBC 0x0059c010 _$E338
// FUNCTION: STBC 0x0059c020 _$E343
// FUNCTION: STBC 0x0059c030 _$E342
// FUNCTION: STBC 0x0059c040 _$E347
// FUNCTION: STBC 0x0059c050 _$E346
// FUNCTION: STBC 0x0059c060 _$E351
// FUNCTION: STBC 0x0059c070 _$E350
// FUNCTION: STBC 0x0059c080 _$E355
// FUNCTION: STBC 0x0059c090 _$E354
// FUNCTION: STBC 0x0059c0a0 _$E359
// FUNCTION: STBC 0x0059c0b0 _$E358
// FUNCTION: STBC 0x0059c0c0 _$E363
// FUNCTION: STBC 0x0059c0d0 _$E362
// FUNCTION: STBC 0x0059c0e0 _$E226
// FUNCTION: STBC 0x0059c0f0 _$E225
// FUNCTION: STBC 0x0059c100 _$E367
// FUNCTION: STBC 0x0059c110 _$E366
// FUNCTION: STBC 0x0059c120 _$E231
// FUNCTION: STBC 0x0059c130 _$E230
// FUNCTION: STBC 0x0059c140 _$E371
// FUNCTION: STBC 0x0059c150 _$E370
// FUNCTION: STBC 0x0059c160 _$E375
// FUNCTION: STBC 0x0059c170 _$E374
// FUNCTION: STBC 0x0059c180 _$E379
// FUNCTION: STBC 0x0059c190 _$E378
// FUNCTION: STBC 0x0059c1a0 _$E383
// FUNCTION: STBC 0x0059c1b0 _$E382
// FUNCTION: STBC 0x0059c1c0 _$E131
// FUNCTION: STBC 0x0059c1d0 _$E130
// FUNCTION: STBC 0x0059c1e0 _$E387
// FUNCTION: STBC 0x0059c1f0 _$E386
// FUNCTION: STBC 0x0059c200 _$E391
// FUNCTION: STBC 0x0059c210 _$E390
// FUNCTION: STBC 0x0059c220 _$E395
// FUNCTION: STBC 0x0059c230 _$E394
// FUNCTION: STBC 0x0059c240 _$E237
// FUNCTION: STBC 0x0059c250 _$E236
// FUNCTION: STBC 0x0059c260 _$E242
// FUNCTION: STBC 0x0059c270 _$E241
// FUNCTION: STBC 0x0059c280 _$E252
// FUNCTION: STBC 0x0059c290 _$E251
// FUNCTION: STBC 0x0059c2a0 _$E399
// FUNCTION: STBC 0x0059c2b0 _$E398
// FUNCTION: STBC 0x0059c2c0 _$E257
// FUNCTION: STBC 0x0059c2d0 _$E256
// FUNCTION: STBC 0x0059c2e0 _$E403
// FUNCTION: STBC 0x0059c2f0 _$E402
// FUNCTION: STBC 0x0059c300 _$E407
// FUNCTION: STBC 0x0059c310 _$E406
// FUNCTION: STBC 0x0059c320 _$E262
// FUNCTION: STBC 0x0059c330 _$E261
// FUNCTION: STBC 0x0059c340 _$E411
// FUNCTION: STBC 0x0059c350 _$E410
// FUNCTION: STBC 0x0059c360 _$E247
// FUNCTION: STBC 0x0059c370 _$E246
// FUNCTION: STBC 0x0059c3c0 _$E415
// FUNCTION: STBC 0x0059c3d0 _$E414
// FUNCTION: STBC 0x0059c3e0 _$E419
// FUNCTION: STBC 0x0059c3f0 _$E418
// FUNCTION: STBC 0x0059c400 _$E267
// FUNCTION: STBC 0x0059c410 _$E266
// FUNCTION: STBC 0x0059c420 _$E272
// FUNCTION: STBC 0x0059c430 _$E271
// FUNCTION: STBC 0x0059c440 _$E423
// FUNCTION: STBC 0x0059c450 _$E422
// FUNCTION: STBC 0x0059c460 _$E427
// FUNCTION: STBC 0x0059c470 _$E426
// FUNCTION: STBC 0x0059c480 _$E431
// FUNCTION: STBC 0x0059c490 _$E430
// FUNCTION: STBC 0x0059c4a0 _$E435
// FUNCTION: STBC 0x0059c4b0 _$E434
// FUNCTION: STBC 0x0059c4c0 _$E439
// FUNCTION: STBC 0x0059c4d0 _$E438
// FUNCTION: STBC 0x0059c4e0 _$E443
// FUNCTION: STBC 0x0059c4f0 _$E442
// FUNCTION: STBC 0x0059c500 _$E447
// FUNCTION: STBC 0x0059c510 _$E446
// FUNCTION: STBC 0x0059c520 _$E451
// FUNCTION: STBC 0x0059c530 _$E450
// FUNCTION: STBC 0x0059c540 _$E277
// FUNCTION: STBC 0x0059c550 _$E276
// FUNCTION: STBC 0x0059c560 _$E455
// FUNCTION: STBC 0x0059c570 _$E454
// FUNCTION: STBC 0x0059c580 _$E126
// FUNCTION: STBC 0x0059c590 _$E125
// FUNCTION: STBC 0x0059c5a0 _$E282
// FUNCTION: STBC 0x0059c5b0 _$E281
// FUNCTION: STBC 0x0059c700 _$E459
// FUNCTION: STBC 0x0059c710 _$E458
// FUNCTION: STBC 0x0059c720 _$E464
// FUNCTION: STBC 0x0059c730 _$E463
// FUNCTION: STBC 0x0059c740 _$E468
// FUNCTION: STBC 0x0059c750 _$E467

// DATA: STBC 0x98DE48 ?rtti@TGFuzzyClusterInnerGeom@@2VNiRTTI@@B
#define MIN_SPIN	0.1f		// the least of the overlay controller's random spin, before its scale (invented name)

// The radius the overlay's sphere drifts within, and its scale (Nebula::CreateOverlay; invented name;
// retail keeps it at 0x893F2C, among the unit's constants).
static const float	OVERLAY_RADIUS = 14.0f;

// The inner overlay's fade (TGFuzzyClusterInnerController::Update; invented names).
// Globals, not file statics: Update copies outerRadius into a temporary before
// the stores of its scaled point, which VC6 does for a global a store may
// alias and not for a static whose address is never taken.
// DATA: STBC 0x008e5d60
float		outerRadius = 7.0f;		// a target farther than this comes back
// DATA: STBC 0x008e5d64
float		innerRadius = 5.0f;		// the alpha fades out from here to outerRadius
// DATA: STBC 0x008e5d68
float		fadeTime = 1.0f;		// seconds of the fade in at the center
// DATA: STBC 0x008e5d6c
float		maxAlpha = 1.0f;


/*
================
Nebula::Cast

The object as a Nebula; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005973b0
Nebula *Nebula::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_NEBULA ) ) {
		return (Nebula *)object;
	}
	return NULL;
}

/*
================
MetaNebula::Cast

The object as a MetaNebula; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005973e0
MetaNebula *MetaNebula::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_META_NEBULA ) ) {
		return (MetaNebula *)object;
	}
	return NULL;
}

// The class's NiRTTI: its dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00597410 _$E494
// FUNCTION: STBC 0x00597420 _$E490
// FUNCTION: STBC 0x00597440 _$E493
// FUNCTION: STBC 0x00597450 _$E491
const NiRTTI TGFuzzyClusterInnerGeom::rtti( "TGFuzzyClusterInnerGeom", &NiTriShape::rtti );

/*
	TGFuzzyClusterInnerController: moves and fades the overlay. Evidence: the
	vtable 0x893F30 is NiTimeController's 20 slots with the destructor
	(0x598150), Update (0x599BF0) and TargetIsRequiredType (0x598120, which
	asks for a TGFuzzyClusterInnerGeom) replaced; GetRTTI is NiTimeController's
	own, so the class has no NiRTTI and no string names it: the name is
	invented.

	The class is defined here, between the two NiRTTIs: retail gives their
	exit destructors separate guard bytes (0x98DE1C, 0x98DE1D) with no code
	between their initialisers, which a definition of inline functions between
	them gives (docs/levers/statics.md, "guard bytes"); only this unit uses the
	class.
*/
// FUNCTION: STBC 0x00598150 ??_GTGFuzzyClusterInnerController@@UAEPAXI@Z
// FUNCTION: STBC 0x00598170 ??1TGFuzzyClusterInnerController@@UAE@XZ
class TGFuzzyClusterInnerController : public NiTimeController {
public:
	virtual void			Update( float time );
	// FUNCTION: STBC 0x00598120 ?TargetIsRequiredType@TGFuzzyClusterInnerController@@UBE_NXZ
	virtual bool			TargetIsRequiredType() const {
								if ( !target ) {
									return false;
								}
								return target->IsKindOf( &TGFuzzyClusterInnerGeom::rtti );
							}

							TGFuzzyClusterInnerController() : fadeStart( -NI_INFINITY ), material( NULL ) {}

	// the material whose alpha fades (invented name)
	void					SetMaterial( NiMaterialProperty *material_ ) { material = material_; }

	// Picks a new spin and puts the target at the position.
	void					Reset( const NiPoint3 &position );

protected:
	float					spinRate;			// 0x30 radians a second
	NiPoint3				spinAxis;			// 0x34
	float					fadeStart;			// 0x40 the time the fade in began
	NiPoint3				lastPosition;		// 0x44 where the target's parent was at the last update
	NiMaterialProperty *	material;			// 0x50 the target's; its alpha fades
};

// FUNCTION: STBC 0x00597470 _$E500
// FUNCTION: STBC 0x00597480 _$E496
// FUNCTION: STBC 0x005974a0 _$E499
// FUNCTION: STBC 0x005974b0 _$E497
// DATA: STBC 0x98DE98 ?rtti@TGFuzzyClusterGeom@@2VNiRTTI@@B
const NiRTTI TGFuzzyClusterGeom::rtti( "TGFuzzyClusterGeom", &TGFuzzyTriShape::rtti );

/*
================
Nebula::AddToSet
================
*/
// FUNCTION: STBC 0x005974d0
void Nebula::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_NEBULA );
		ObjectClass::AddToSet( set );
	}
}

/*
================
Nebula::RemoveFromSet
================
*/
// FUNCTION: STBC 0x00597500
void Nebula::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_NEBULA );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
Nebula::GetClassObjects

The set's nebulas and their number.
================
*/
// FUNCTION: STBC 0x00597530
Nebula **Nebula::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (Nebula **)set->objectTable.GetObjects( CT_NEBULA, count );
	}
	*count = 0;
	return NULL;
}

/*
================
Nebula::GetNumClassObjects

The number of the set's nebulas.
================
*/
// FUNCTION: STBC 0x00597560
int Nebula::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_NEBULA );
	}
	return 0;
}

/*
================
Nebula::GetObjectByID

The nebula with the given ID in the set, or among every object when the
set is NULL; NULL when it is none or not a Nebula.
================
*/
// FUNCTION: STBC 0x00597580
Nebula *Nebula::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_NEBULA ) ) {
			return (Nebula *)object;
		}
		return NULL;
	}
	return (Nebula *)set->GetClassObject( CT_NEBULA, id );
}

/*
================
Nebula::GetObject

The nebula of the name in the set, or in any set when the set is NULL,
the last set first.
================
*/
// FUNCTION: STBC 0x005975f0
Nebula *Nebula::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_NEBULA, name );
		}
		return (Nebula *)object;
	}
	return (Nebula *)set->GetClassObject( CT_NEBULA, name );
}

/*
================
Nebula::Create

A nebula of the fog colour, the sight distance, the overlay texture and the
sensor scale.
================
*/
// FUNCTION: STBC 0x00597650
Nebula *Nebula::Create( float r, float g, float b, float visibility, char *textureName, float sensorDensity ) {
	return new Nebula( NiColor( r, g, b ), visibility, sensorDensity, textureName );
}

/*
================
TextureTransform

(invented; name invented) The transform the overlay and the spheres map
their vertices through to get texture coordinates: scale, then rotation,
then translation, as TGModelUtils::LocalToWorldPoint applies a node's.
Evidence for an aggregate: Nebula::CreateOverlay (0x5976C0) and
MetaNebula::AddSphere (0x59B520) both keep the three contiguous in their
frames (scale, then the matrix, then the point: 0x6C/0x70/0x94 and
0x54/0x58/0x7C), and both read the scale back from memory at each vertex
where a scalar local holding 1.0 would be folded. NetImmerse 3.1 has no
NiTransform (NiAVObject keeps its members apart), and Gamebryo's keeps
rotation, translation and scale in that order and computes
( rotation * point ) * scale + translation, which retail's call order
(the scaling before the rotation) rules out.
================
*/
struct TextureTransform {
	float		scale;
	NiMatrix3	rotation;
	NiPoint3	translation;

	// CreateOverlay's identity: the scale stored before MakeIdentity's call,
	// the point copied after it, as retail orders them
	void		MakeIdentity( void ) {
		scale = 1.0f;
		rotation.MakeIdentity();
		translation = NiPoint3::ZERO;
	}
	NiPoint3	operator*( const NiPoint3 &point ) const { return rotation * ( point * scale ) + translation; }
};

/*
================
Nebula::CreateOverlay

The nebula's object node, and the overlay drawn around the camera: under
its node, drawn without the depth buffer and fog and blended, a fuzzy
sphere of the fog colour (each component jittered by a tenth) left out of
the glow, which its controller keeps drifting within the overlay radius.
================
*/
// FUNCTION: STBC 0x005976c0
// DRAFT: inline set: everything up to the material's AttachProperty agrees; retail expands that site's NiPointer<NiProperty> constructor, which ours calls (0x42FD00: share 50, needs 53: 67 more units left at that site or 3 fewer sites after it, while the fog constructor's NiColor stays out of line at share 46 of 47); the scale's sign test loads the constant once before the branch where retail loads it in each arm
void Nebula::CreateOverlay( void ) {
	SetNiObject( new NiNode );
	overlayNode = new NiNode;

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( false );
	zBuffer->SetZBufferWrite( false );
	overlayNode->AttachProperty( zBuffer );

	if ( textureName != NULL ) {
		NiPointer<NiTextureProperty> texture = new NiTextureProperty;
		texture->SetImage( g_kImageManager.GetImage( textureName, true, true ) );
		overlayNode->AttachProperty( texture );

		NiPointer<NiTextureModeProperty> textureMode = new NiTextureModeProperty;
		textureMode->SetFilterMode( g_kImageManager.GetTextureFilterMode() );
		textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_WRAP_T );
		textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
		overlayNode->AttachProperty( textureMode );
	}

	NiPointer<NiVertexColorProperty> vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	overlayNode->AttachProperty( vertexColor );

	NiPointer<NiFogProperty> fog = new NiFogProperty;
	fog->SetFog( false );
	overlayNode->AttachProperty( fog );

	NiPointer<NiAlphaProperty> alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
	overlayNode->AttachProperty( alpha );

	{
		NiColor sphereColor;
		sphereColor.r = color.r + rand() * ( 0.2f / RAND_MAX ) - 0.1f;
		sphereColor.g = color.g + rand() * ( 0.2f / RAND_MAX ) - 0.1f;
		sphereColor.b = color.b + rand() * ( 0.2f / RAND_MAX ) - 0.1f;
		if ( sphereColor.r > 1.0f ) {
			sphereColor.r = 1.0f;
		} else if ( sphereColor.r < 0.0f ) {
			sphereColor.r = 0.0f;
		}
		if ( sphereColor.g > 1.0f ) {
			sphereColor.g = 1.0f;
		} else if ( sphereColor.r < 0.0f ) {	// BUG: tests the red component, not the green
			sphereColor.g = 0.0f;
		}
		if ( sphereColor.b > 1.0f ) {
			sphereColor.b = 1.0f;
		} else if ( sphereColor.r < 0.0f ) {	// BUG: tests the red component, not the blue
			sphereColor.b = 0.0f;
		}
		NiPointer<NiTriShape> sphere = CreateSphere( 1.0f, 2, false, sphereColor );

		TGFuzzyClusterInnerGeom *geom = new TGFuzzyClusterInnerGeom( sphere->GetShapeData(), NULL );
		GlowPass *glow = new GlowPass;
		glow->skipGlow = true;
		geom->PrependExtraData( glow );
		NiMaterialProperty *material = new NiMaterialProperty;
		geom->AttachProperty( material );

		TGFuzzyClusterInnerController *controller = new TGFuzzyClusterInnerController;
		controller->SetTarget( geom );
		controller->SetMaterial( material );
		NiPoint3 position;
		do {
			position.x = NiSymmetricRandom() * OVERLAY_RADIUS * 0.8f;
			position.y = NiSymmetricRandom() * OVERLAY_RADIUS * 0.8f;
			position.z = NiSymmetricRandom() * OVERLAY_RADIUS * 0.8f;
		} while ( position.Length() > OVERLAY_RADIUS * 0.8f );
		controller->Reset( position );

		// the texture coordinates: the vertices' x and y under a transform
		// left at identity
		TextureTransform transform;
		transform.MakeIdentity();
		NiGeometryData *data = geom->GetShapeData();
		NiPoint3 *vertices = data->GetVertices();
		NiPoint2 *textures = data->GetTextures();
		for ( unsigned int i = 0; i < geom->GetShapeData()->GetVertexCount(); i++ ) {
			NiPoint3 mapped = transform * vertices[i];
			textures[i].x = mapped.x;
			textures[i].y = mapped.y;
		}

		if ( OVERLAY_RADIUS > 0.0f ) {
			geom->SetScale( OVERLAY_RADIUS );
		} else {
			geom->SetScale( -OVERLAY_RADIUS );
		}
		overlayNode->AttachChild( geom, false );
		innerGeom = geom;
	}
	overlayNode->UpdateProperties();
}

/*
================
Nebula::Nebula
================
*/
// FUNCTION: STBC 0x00598180
Nebula::Nebula( const NiColor &color_, float visibility_, float sensorDensity_, char *textureName_ ) :
	visibility( visibility_ ),
	sensorDensity( sensorDensity_ ),
	color( color_ ),
	objectIDs( 2 ),
	damage( 0.0f ) {
	SetCollisionFlags( CFB_NO_COLLISIONS );
	if ( textureName_ != NULL ) {
		textureName = new char[strlen( textureName_ ) + 1];
		strcpy( textureName, textureName_ );
	} else {
		textureName = NULL;
	}
	CreateOverlay();
	SetHailable( false );
	SetScannable( false );
}

/*
================
Nebula::~Nebula
================
*/
// FUNCTION: STBC 0x005982b0
Nebula::~Nebula( void ) {
	delete [] textureName;
}

/*
================
Nebula::SetupDamage

Sets the damage the nebula does; the second value is the first when it
is -1.
================
*/
// FUNCTION: STBC 0x00598380
void Nebula::SetupDamage( float damage_, float hullDamage_ ) {
	damage = damage_;
	if ( hullDamage_ == -1.0f ) {
		hullDamage = damage_;
	} else {
		hullDamage = hullDamage_;
	}
}

/*
================
Nebula::CreateSphere

A sphere of the radius around the origin: an icosahedron whose triangles are
split in four, subdivisions times, each new vertex pushed out to the unit
sphere, then scaled. The triangles face out, or in when facingOut is false.
The vertices are welded afterwards; each gets its direction from the centre
as its normal and the colour, opaque.
================
*/
// FUNCTION: STBC 0x005983c0
// DRAFT: complete; the order of the table stores and the frame slots differ (faces at 0x38, retail 0x34), and the subdivision loop keeps other values in registers
NiTriShape *Nebula::CreateSphere( float radius, unsigned int subdivisions, bool facingOut, const NiColor &color ) {
	float golden = ( (float)sqrt( 5.0 ) + 1.0f ) * 0.5f;
	NiPoint3 icosahedron[12] = {
		NiPoint3( golden, 1.0f, 0.0f ),
		NiPoint3( -golden, 1.0f, 0.0f ),
		NiPoint3( golden, -1.0f, 0.0f ),
		NiPoint3( -golden, -1.0f, 0.0f ),
		NiPoint3( 1.0f, 0.0f, golden ),
		NiPoint3( 1.0f, 0.0f, -golden ),
		NiPoint3( -1.0f, 0.0f, golden ),
		NiPoint3( -1.0f, 0.0f, -golden ),
		NiPoint3( 0.0f, golden, 1.0f ),
		NiPoint3( 0.0f, -golden, 1.0f ),
		NiPoint3( 0.0f, golden, -1.0f ),
		NiPoint3( 0.0f, -golden, -1.0f )
	};
	unsigned short faces[60] = {
		0, 8, 4,	0, 5, 10,	2, 4, 9,	2, 11, 5,
		1, 6, 8,	1, 10, 7,	3, 9, 6,	3, 7, 11,
		0, 10, 8,	1, 8, 10,	2, 9, 11,	3, 11, 9,
		4, 2, 0,	5, 0, 2,	6, 1, 3,	7, 3, 1,
		8, 6, 4,	9, 4, 6,	10, 5, 7,	11, 7, 5
	};
	unsigned int i;

	unsigned int numVertices = 12;
	unsigned int numTriangles = 20;
	unsigned int maxVertices = numVertices;
	unsigned int maxTriangles = numTriangles;
	for ( i = 0; i < subdivisions; i++ ) {
		maxVertices += maxTriangles * 3;
		maxTriangles *= 4;
	}

	NiPoint3 *vertices = new NiPoint3[maxVertices];
	unsigned short *triangles = new unsigned short[maxTriangles * 3];
	unsigned short *spare = new unsigned short[maxTriangles * 3];
	for ( i = 0; i < 12; i++ ) {
		icosahedron[i].Unitize();
		vertices[i] = icosahedron[i];
	}
	memcpy( triangles, faces, sizeof( faces ) );

	for ( unsigned int level = 0; level < subdivisions; level++ ) {
		unsigned short *in = triangles;
		unsigned short *out = spare;
		for ( i = 0; i < numTriangles; i++ ) {
			unsigned short i0 = *in++;
			unsigned short i1 = *in++;
			unsigned short i2 = *in++;
			vertices[numVertices] = vertices[i1] + vertices[i0];
			vertices[numVertices].Unitize();
			vertices[numVertices + 1] = vertices[i2] + vertices[i1];
			vertices[numVertices + 1].Unitize();
			vertices[numVertices + 2] = vertices[i0] + vertices[i2];
			vertices[numVertices + 2].Unitize();
			*out++ = i0;
			*out++ = numVertices;
			*out++ = numVertices + 2;
			*out++ = i1;
			*out++ = numVertices + 1;
			*out++ = numVertices;
			*out++ = i2;
			*out++ = numVertices + 2;
			*out++ = numVertices + 1;
			*out++ = numVertices;
			*out++ = numVertices + 1;
			*out++ = numVertices + 2;
			numVertices += 3;
		}
		unsigned short *swap = triangles;
		triangles = spare;
		spare = swap;
		numTriangles *= 4;
	}
	delete [] spare;

	if ( radius != 1.0f ) {
		for ( i = 0; i < numVertices; i++ ) {
			vertices[i] = radius * vertices[i];
		}
	}
	if ( !facingOut ) {
		unsigned short *triangle = triangles;
		for ( i = 0; i < numTriangles; i++ ) {
			unsigned short first = triangle[0];
			triangle[0] = triangle[2];
			triangle[2] = first;
			triangle += 3;
		}
	}

	NiTriShape *shape = new NiTriShape( numVertices, vertices, NULL, NULL, NULL, numTriangles, triangles );
	shape->CollapseVertices( 0 );

	unsigned int count = shape->GetShapeData()->GetVertexCount();
	NiPoint3 *normals = new NiPoint3[count];
	memcpy( normals, shape->GetShapeData()->GetVertices(), count * sizeof( NiPoint3 ) );
	if ( radius != 1.0f ) {
		for ( i = 0; i < count; i++ ) {
			normals[i] = ( 1.0f / radius ) * normals[i];
		}
	}
	NiColorA *colors = new NiColorA[count];
	for ( i = 0; i < count; i++ ) {
		colors[i] = NiColorA( color.r, color.g, color.b, 1.0f );
	}
	NiPoint2 *textures = new NiPoint2[count];
	NiGeometryData *data = shape->GetShapeData();
	data->SetData( count, data->GetVertices(), normals, colors, textures );
	return shape;
}

/*
================
Nebula::SetContainingSet

Gives the new set the nebula's fog.
================
*/
// FUNCTION: STBC 0x00598d50
void Nebula::SetContainingSet( SetClass *set ) {
	ObjectClass::SetContainingSet( set );
	if ( GetContainingSet() != NULL ) {
		AttachToSet();
	}
}

/*
================
Nebula::Update
================
*/
// FUNCTION: STBC 0x00598d80
void Nebula::Update( float time ) {
	ObjectClass::Update( time );
	UpdateObjectsInside();
	DamageObjectsInside();
}

/*
================
Nebula::UpdateObjectsInside

Finds the set's damageable objects that are inside now, and tells the ones
that came in and the ones that went out.
================
*/
// FUNCTION: STBC 0x00598da0
void Nebula::UpdateObjectsInside( void ) {
	NiTList<long> previous( 2 );
	while ( !objectIDs.IsEmpty() ) {
		previous.AddTail( objectIDs.RemoveHead() );
	}

	if ( GetContainingSet() != NULL ) {
		int count = 0;
		DamageableObject **objects = DamageableObject::GetClassObjects( GetContainingSet(), &count );
		if ( count != 0 ) {
			bool *inside = new bool[count];
			memset( inside, 0, count );
			int i;
			for ( i = 0; i < count; i++ ) {
				inside[i] = IsObjectInside( objects[i] );
			}
			for ( i = 0; i < count; i++ ) {
				long id = objects[i]->GetObjID();
				if ( inside[i] ) {
					if ( !previous.FindPos( id ) ) {
						TGEvent *event = new TGEvent;
						event->SetEventType( ET_ENTERED_NEBULA );
						event->SetSource( this );
						event->SetDestination( objects[i] );
						g_kEventManager.AddEvent( event );
					}
					objectIDs.AddTail( id );
				}
			}
			delete [] inside;
		}
	}

	while ( !previous.IsEmpty() ) {
		long id = previous.RemoveHead();
		if ( !objectIDs.FindPos( id ) ) {
			DamageableObject *object = DamageableObject::GetObjectByID( NULL, id );
			if ( object != NULL ) {
				TGEvent *event = new TGEvent;
				event->SetEventType( ET_EXITED_NEBULA );
				event->SetSource( this );
				event->SetDestination( object );
				g_kEventManager.AddEvent( event );
			}
		}
	}
}

/*
================
Nebula::DamageObjectsInside

Sends ET_ENVIRONMENT_DAMAGE to each object inside, when the nebula does
damage; in a multiplayer game only the host does.
================
*/
// FUNCTION: STBC 0x00599120
void Nebula::DamageObjectsInside( void ) {
	if ( damage == 0.0f && hullDamage == 0.0f ) {
		return;
	}
	if ( g_kUtopiaModule.IsMultiplayer() && !g_kUtopiaModule.IsHost() ) {
		return;
	}
	NiTListIterator pos = objectIDs.GetHeadPos();
	while ( pos ) {
		long id = objectIDs.GetNext( pos );
		DamageableObject *object = DamageableObject::GetObjectByID( GetContainingSet(), id );
		if ( object != NULL ) {
			TGEvent *event = new TGEvent;
			event->SetEventType( ET_ENVIRONMENT_DAMAGE );
			event->SetSource( this );
			event->SetDestination( object );
			g_kEventManager.AddEvent( event );
		}
	}
}

/*
================
Nebula::AttachToSet

Gives the set the fog, the sensors' scale and the overlay.
================
*/
// FUNCTION: STBC 0x005991f0
void Nebula::AttachToSet( void ) {
	GetContainingSet()->SetFogColor( &color );
	GetContainingSet()->SetFog( true );
	ScaleDistanceModifier *modifier = new ScaleDistanceModifier;
	modifier->SetFactor( sensorDensity );
	GetContainingSet()->AddDistanceModifier( modifier );
	GetContainingSet()->GetForegroundRoot()->AttachChild( overlayNode, false );
	overlayNode->UpdateProperties();
}

/*
================
Nebula::GetFogDistance
================
*/
// FUNCTION: STBC 0x00599260
float Nebula::GetFogDistance( NiCamera *camera ) {
	return visibility;
}

/*
================
Nebula::IsObjectInside

A plain nebula fills its set.
================
*/
// FUNCTION: STBC 0x00599270
bool Nebula::IsObjectInside( ObjectClass *object ) {
	if ( object->GetContainingSet() == GetContainingSet() ) {
		return true;
	}
	return false;
}

/*
================
Nebula::IsObjectInNebula

Whether the object's ID is among those inside the nebula.
================
*/
// FUNCTION: STBC 0x00599290
bool Nebula::IsObjectInNebula( ObjectClass *object ) {
	if ( object == NULL ) {
		return false;
	}
	return objectIDs.FindPos( object->GetObjID() ) ? true : false;
}

/*
================
TGFuzzyClusterGeom::TGFuzzyClusterGeom

A sphere drawn with the shape's data.
================
*/
// FUNCTION: STBC 0x005992e0
TGFuzzyClusterGeom::TGFuzzyClusterGeom( NiTriShape *shape ) :
	TGFuzzyTriShape( shape->GetShapeData() ),
	colors( NULL ),
	fadeDistance( -1.0f ),
	opaque( true ) {
}

/*
================
TGFuzzyClusterGeom::~TGFuzzyClusterGeom
================
*/
// FUNCTION: STBC 0x00599350
TGFuzzyClusterGeom::~TGFuzzyClusterGeom() {
	delete [] colors;
}

/*
================
TGFuzzyClusterGeom::AllocateColors
================
*/
// FUNCTION: STBC 0x00599390
void TGFuzzyClusterGeom::AllocateColors() {
	delete [] colors;
	colors = new NiColor[GetVertexCount()];
}

/*
================
TGFuzzyClusterGeom::OnPreDisplay

While the camera is near the sphere's surface, the vertices near the
camera fade with their distance from it; the saved colours are put back
over the data's.
================
*/
// FUNCTION: STBC 0x00599400
void TGFuzzyClusterGeom::OnPreDisplay( NiCamera *camera ) {
	if ( fuzziness == NULL ) {
		AllocateFuzziness();
	}
	float *value = fuzziness;
	NiBound &bound = GetWorldBound();
	float depth = (float)fabs( ( GetWorldTranslate() - camera->GetWorldTranslate() ).Length() - bound.GetRadius() );
	float fade;
	if ( fadeDistance > 0.0f ) {
		fade = fadeDistance;
	} else {
		fade = GetWorldBound().GetRadius() / 10.0f;
	}
	int count = GetVertexCount();
	int i;
	if ( depth < fade ) {
		float invScale = 1.0f / GetWorldScale();
		NiPoint3 eye = invScale * ( ( camera->GetWorldTranslate() - GetWorldTranslate() ) * GetWorldRotate() );
		NiPoint3 *vertices = GetShapeData()->GetVertices();
		fade = invScale * fade;
		for ( i = 0; i < count; i++ ) {
			float distance = ( eye - vertices[i] ).Length();
			if ( distance < fade ) {
				value[i] = distance / fade;
				opaque = false;
			} else {
				value[i] = 1.0f;
			}
		}
	} else if ( !opaque ) {
		for ( i = 0; i < count; i++ ) {
			value[i] = 1.0f;
		}
		opaque = true;
	}
	if ( colors != NULL ) {
		NiColorA *vertexColors = GetShapeData()->GetColors();
		for ( i = 0; i < count; i++ ) {
			vertexColors[i].r = colors[i].r;
			vertexColors[i].g = colors[i].g;
			vertexColors[i].b = colors[i].b;
		}
	}
	TGFuzzyTriShape::OnPreDisplay( camera );
}

/*
================
TGFuzzyClusterInnerGeom::OnPreDisplay

Sets each vertex's alpha from the nebula's spheres before the base's pass:
a vertex inside a sphere is opaque, one near its surface fades with the
distance; a shape that lies wholly inside a sphere is opaque everywhere.
The material's alpha scales the result.
================
*/
// FUNCTION: STBC 0x00599630
void TGFuzzyClusterInnerGeom::OnPreDisplay( NiCamera *camera ) {
	NiGeometryData *data = modelData;
	NiColorA *colors = data->GetColors();
	NiPoint3 *vertices = data->GetVertices();
	int count = data->GetVertexCount();
	int i;
	if ( clusters != NULL ) {
		for ( i = 0; i < count; i++ ) {
			colors[i].a = 0.0f;
		}
		float invScale = 1.0f / GetWorldScale();
		float radius = GetWorldBound().GetRadius();
		bool inside = false;
		bool outside = true;
		for ( unsigned int j = 0; j < clusters->GetArrayCount() && !inside; j++ ) {
			TGFuzzyClusterGeom *sphere = NiDynamicCast( TGFuzzyClusterGeom, clusters->GetAt( j ) );
			if ( sphere != NULL ) {
				float sphereRadius = sphere->GetWorldBound().GetRadius();
				float distance = ( sphere->GetWorldTranslate() - GetWorldTranslate() ).Length();
				if ( distance < radius + radius + sphereRadius ) {
					outside = false;
					if ( distance < sphereRadius - ( radius + radius ) ) {
						for ( i = 0; i < count; i++ ) {
							colors[i].a = 1.0f;
						}
						inside = true;
					} else {
						NiPoint3 center = TGModelUtils::WorldToLocalPoint( this, sphere->GetWorldTranslate() );
						float fade = radius * invScale;
						float solid = sphereRadius * invScale;
						float outer = solid + fade;
						for ( i = 0; i < count; i++ ) {
							if ( colors[i].a < 1.0f ) {
								float vertexDistance = ( center - vertices[i] ).Length();
								if ( vertexDistance < solid ) {
									colors[i].a = 1.0f;
								} else if ( vertexDistance < outer ) {
									colors[i].a += ( outer - vertexDistance ) / fade;
								}
							}
						}
					}
				}
			}
		}
		if ( !inside && outside != true ) {
			for ( i = 0; i < count; i++ ) {
				if ( colors[i].a > 1.0f ) {
					colors[i].a = 1.0f;
				}
			}
		}
		modelData->IncRevisionID();
	}

	NiMaterialProperty *material = NiDynamicCast( NiMaterialProperty, GetProperty( NiMaterialProperty::MATERIAL ) );
	if ( material != NULL ) {
		float alpha = material->GetAlpha();
		for ( i = 0; i < count; i++ ) {
			colors[i].a = alpha * colors[i].a;
		}
		modelData->IncRevisionID();
	}
	NiTriShape::OnPreDisplay( camera );
}

/*
================
TGFuzzyClusterInnerController::Reset

Picks a new spin and puts the target at the position.
================
*/
// FUNCTION: STBC 0x00599ad0
void TGFuzzyClusterInnerController::Reset( const NiPoint3 &position ) {
	NiAVObject *object = (NiAVObject *)target;
	spinRate = ( rand() * ( 1.0f / RAND_MAX ) + MIN_SPIN ) * 0.0525f;
	spinAxis = NiPoint3( NiSymmetricRandom(), NiSymmetricRandom(), NiSymmetricRandom() );
	spinAxis.Unitize();
	object->SetTranslate( position );
	lastPosition = position;
}

/*
================
TGFuzzyClusterInnerController::Update

Keeps the target still in the world while its parent moves, and turns it
about its spin axis. A target that drifts past the outer radius comes back
at the outer radius on the far side of the motion with a new spin (or at
the center, fading in again, when the parent stopped). The alpha fades out
between the inner and the outer radius, and in over the fade time.
================
*/
// FUNCTION: STBC 0x00599bf0
void TGFuzzyClusterInnerController::Update( float time ) {
	NiAVObject *object = (NiAVObject *)target;
	NiNode *parent = object ? object->GetParent() : NULL;
	if ( object == NULL || parent == NULL ) {
		return;
	}

	NiPoint3 position = parent->GetWorldTranslate();
	NiPoint3 moved = position - lastPosition;
	object->SetTranslate( object->GetTranslate() - moved );
	float distance = object->GetTranslate().Length();
	if ( distance > outerRadius ) {
		spinRate = ( rand() * ( 1.0f / RAND_MAX ) + MIN_SPIN ) * 0.0525f;
		spinAxis = NiPoint3( NiSymmetricRandom(), NiSymmetricRandom(), NiSymmetricRandom() );
		spinAxis.Unitize();
		float length = moved.Length();
		if ( length > 0.01f ) {
			object->SetTranslate( moved / length * outerRadius );
			distance = outerRadius;
		} else {
			object->SetTranslate( NiPoint3::ZERO );
			distance = 0.0f;
			fadeStart = time;
		}
	}

	if ( fadeStart > 0.0f ) {
		float fade = ( time - fadeStart ) / fadeTime;
		if ( fade > 1.0f ) {
			fade = 1.0f;
			fadeStart = -NI_INFINITY;
		}
		if ( distance < innerRadius ) {
			material->SetAlpha( maxAlpha * fade );
		} else {
			material->SetAlpha( ( 1.0f - ( distance - innerRadius ) / ( outerRadius - innerRadius ) ) * maxAlpha * fade );
		}
	} else if ( distance < innerRadius ) {
		material->SetAlpha( maxAlpha );
	} else if ( distance < outerRadius ) {
		material->SetAlpha( ( 1.0f - ( distance - innerRadius ) / ( outerRadius - innerRadius ) ) * maxAlpha );
	} else {
		material->SetAlpha( 0.0f );
	}

	NiMatrix3 spin;
	spin.MakeRotation( time * spinRate, spinAxis );
	object->SetRotate( spin );
	lastPosition = position;
}

/*
================
Nebula::Serialize
================
*/
// FUNCTION: STBC 0x00599fb0
bool Nebula::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( visibility );
	stream->WriteFloat( sensorDensity );
	stream->WritePointer( (long)(NiNode *)overlayNode );
	stream->WriteFloat( color.r );
	stream->WriteFloat( color.g );
	stream->WriteFloat( color.b );
	stream->WriteAllocatedString( textureName );
	stream->WriteLong( objectIDs.GetSize() );
	NiTListIterator pos = objectIDs.GetHeadPos();
	while ( pos ) {
		stream->WriteID( objectIDs.GetNext( pos ) );
	}
	stream->WriteFloat( damage );
	stream->WriteFloat( hullDamage );
	return true;
}

/*
================
Nebula::UnSerialize

The overlay is built again; the saved address of the old one maps to it.
================
*/
// FUNCTION: STBC 0x0059a090
bool Nebula::UnSerialize( TGStream *stream ) {
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}
	visibility = stream->ReadFloat();
	sensorDensity = stream->ReadFloat();
	long savedOverlayNode = stream->ReadPointer();
	color.r = stream->ReadFloat();
	color.g = stream->ReadFloat();
	color.b = stream->ReadFloat();
	textureName = stream->ReadAllocatedString( -1 );
	int count = stream->ReadLong();
	for ( int i = 0; i < count; i++ ) {
		objectIDs.AddTail( stream->ReadID() );
	}
	damage = stream->ReadFloat();
	hullDamage = stream->ReadFloat();
	CreateOverlay();
	pointerMap.Add( savedOverlayNode, overlayNode );
	return true;
}

/*
================
MetaNebula::Create

A nebula of the fog colour, the sight distance, the sensor scale, and the
textures of the spheres seen from inside and from outside.
================
*/
// FUNCTION: STBC 0x0059a250
MetaNebula *MetaNebula::Create( float r, float g, float b, float visibility, float sensorDensity, char *textureName, char *externalTextureName ) {
	return new MetaNebula( NiColor( r, g, b ), visibility, sensorDensity, textureName, externalTextureName );
}

/*
================
MetaNebula::CreateExterior

The sensors' distance modifier, and what the nebula shows: the exterior, a
fuzzy sphere scaled to the visibility, drawn without the depth buffer and
fog and blended over the scene; and the spheres' own properties, with the
outside texture when there is one. The overlay's shape learns the node of
the spheres.
================
*/
// FUNCTION: STBC 0x0059a2c0
void MetaNebula::CreateExterior( void ) {
	modifier = new SphereDistanceModifier( sensorDensity );

	{
		NiPointer<NiTriShape> sphere = CreateSphere( 1.0f, 2, false, color );
		exterior = new TGFuzzyClusterInnerGeom( sphere->GetShapeData(), (NiNode *)GetNiObject() );
		// the exterior is read before the scale's sign test: retail loads it ahead of that test's branch, and VC6's scheduler never moves a load above a branch (docs/c2-backend.md), so the original read it here (user's ruling, 2026-11-24)
		NiAVObject *exteriorObject = exterior;
		float scale = visibility * 0.8f;
		exteriorObject->SetScale( scale > 0.0f ? scale : -scale );

		NiPointer<NiZBufferProperty> zBuffer = new NiZBufferProperty;
		zBuffer->SetZBufferTest( false );
		zBuffer->SetZBufferWrite( false );
		exterior->AttachProperty( zBuffer );

		NiPointer<NiVertexColorProperty> vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		exterior->AttachProperty( vertexColor );

		NiPointer<NiFogProperty> fog = new NiFogProperty;
		fog->SetFog( false );
		exterior->AttachProperty( fog );

		NiPointer<NiAlphaProperty> alpha = new NiAlphaProperty;
		alpha->SetAlphaBlending( true );
		alpha->SetNoSorter( true );
		alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
		alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
		exterior->AttachProperty( alpha );

		exterior->UpdateProperties();
	}

	if ( externalTextureName != NULL ) {
		NiPointer<NiTextureProperty> texture = new NiTextureProperty( externalTextureName );
		niObject->AttachProperty( texture );

		NiPointer<NiTextureModeProperty> textureMode = new NiTextureModeProperty;
		textureMode->SetFilterMode( NiTextureModeProperty::FILTER_BILERP );
		textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_WRAP_T );
		textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
		niObject->AttachProperty( textureMode );
	}

	NiPointer<NiVertexColorProperty> vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_AMB_DIFF );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E_A_D );
	niObject->AttachProperty( vertexColor );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetAmbientColor( NiColor::WHITE );
	niObject->AttachProperty( material );

	NiPointer<NiAlphaProperty> alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
	niObject->AttachProperty( alpha );

	NiPointer<NiZBufferProperty> zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	niObject->AttachProperty( zBuffer );

	niObject->UpdateProperties();
	innerGeom->SetClusters( (NiNode *)GetNiObject() );
}

/*
================
MetaNebula::MetaNebula
================
*/
// FUNCTION: STBC 0x0059aa80
MetaNebula::MetaNebula( const NiColor &color_, float visibility_, float sensorDensity_, char *textureName_, char *externalTextureName_ ) :
	Nebula( color_, visibility_, sensorDensity_, textureName_ ),
	spheres( 2 ) {
	if ( externalTextureName_ != NULL ) {
		externalTextureName = new char[strlen( externalTextureName_ ) + 1];
		strcpy( externalTextureName, externalTextureName_ );
	} else {
		externalTextureName = NULL;
	}
	CreateExterior();
}

/*
================
MetaNebula::~MetaNebula
================
*/
// FUNCTION: STBC 0x0059ab80
MetaNebula::~MetaNebula( void ) {
	NiTListIterator pos = spheres.GetHeadPos();
	while ( pos ) {
		delete spheres.GetNext( pos );
	}
	spheres.RemoveAll();
	delete [] externalTextureName;
}

/*
================
MetaNebula::GetEntryPoint

Where a line from start to end first comes into a sphere: the start when
it is inside one.
================
*/
// FUNCTION: STBC 0x0059acb0
bool MetaNebula::GetEntryPoint( NiPoint3 *start, NiPoint3 *end, NiPoint3 *entry ) {
	float nearest = NI_INFINITY;
	bool found = false;
	NiNode *clusters = (NiNode *)(NiAVObject *)niObject;
	for ( unsigned int i = 0; i < clusters->GetArrayCount(); i++ ) {
		TGFuzzyClusterGeom *geom = NiDynamicCast( TGFuzzyClusterGeom, clusters->GetAt( i ) );
		if ( geom != NULL ) {
			NiPoint3 center = geom->GetWorldTranslate();
			float radius = geom->GetWorldBound().GetRadius();
			if ( ( *start - center ).SqrLength() <= radius * radius ) {
				*entry = *start;
				return true;
			}
			NiPoint3 hit1;
			NiPoint3 hit2;
			NiPoint3 direction = *end - *start;
			if ( LineSphereIntersect( *start, direction, center, radius, &hit1, &hit2 ) ) {
				found = true;
				float distance = ( *start - hit1 ).SqrLength();
				if ( distance < nearest ) {
					nearest = distance;
					*entry = hit1;
				}
			}
		}
	}
	return found;
}

/*
================
MetaNebula::AttachToSet

Gives the set the overlay, the sensors' distance modifier and the spheres
seen from outside.
================
*/
// FUNCTION: STBC 0x0059ae80
void MetaNebula::AttachToSet( void ) {
	GetContainingSet()->GetForegroundRoot()->AttachChild( overlayNode, false );
	GetContainingSet()->GetForegroundRoot()->Update( 0.0f );
	GetContainingSet()->GetForegroundRoot()->UpdateProperties();
	GetContainingSet()->AddDistanceModifier( modifier );
	GetContainingSet()->GetBackdropRoot()->AttachChild( exterior, false );
}

/*
================
MetaNebula::GetFogDistance

How far the camera sees: the nebula's sight distance inside a sphere,
farther when it only looks into one. Sets the fog of the set to match.
================
*/
// FUNCTION: STBC 0x0059aef0
float MetaNebula::GetFogDistance( NiCamera *camera ) {
	float fogDistance = NI_INFINITY;
	bool inside = false;
	NiNode *clusters = (NiNode *)(NiAVObject *)niObject;
	NiPoint3 ahead = camera->GetWorldTranslate() + visibility * camera->GetWorldDirection();
	for ( unsigned int i = 0; i < clusters->GetArrayCount() && fogDistance > visibility; i++ ) {
		TGFuzzyClusterGeom *geom = NiDynamicCast( TGFuzzyClusterGeom, clusters->GetAt( i ) );
		if ( geom != NULL ) {
			float radius = geom->GetWorldBound().GetRadius();
			float aheadDistance = ( geom->GetWorldTranslate() - ahead ).Length();
			float distance = ( geom->GetWorldTranslate() - camera->GetWorldTranslate() ).Length();
			if ( distance < radius ) {
				if ( aheadDistance < radius ) {
					fogDistance = visibility;
				} else {
					float fraction = 1.0f - ( aheadDistance - radius ) / visibility;
					fogDistance = ( 1.0f - fraction ) * fogDistance + fraction * visibility;
				}
				inside = true;
			} else if ( aheadDistance < radius ) {
				float fraction = ( radius - aheadDistance ) / visibility;
				fogDistance = ( 1.0f - fraction ) * fogDistance + fraction * visibility;
				inside = true;
			}
		}
	}
	if ( inside ) {
		containingSet->SetFog( true );
		NiColor fogColor( color * ( visibility / fogDistance ) );
		containingSet->SetFogColor( &fogColor );
	} else {
		containingSet->SetFog( false );
		containingSet->SetFogColor( (NiColor *)&NiColor::BLACK );
	}
	return fogDistance;
}

/*
================
MetaNebula::GetDistanceToBound

The distance from the sphere to the nearest sphere of the nebula; 0 when
they meet.
================
*/
// FUNCTION: STBC 0x0059b170
float MetaNebula::GetDistanceToBound( NiBound *bound ) {
	float nearest = NI_INFINITY;
	NiTListIterator pos = spheres.GetHeadPos();
	while ( pos && nearest > 0.0f ) {
		DistanceSphere *sphere = spheres.GetNext( pos );
		NiPoint3 offset = bound->GetCenter() - sphere->center;
		float range = bound->GetRadius() + sphere->radius;
		float distance = offset.SqrLength() - range * range;
		if ( nearest > distance ) {
			nearest = distance;
		}
	}
	if ( nearest > 0.0f ) {
		return sqrtf( nearest );
	}
	return 0.0f;
}

/*
================
MetaNebula::GetDistanceToPoint

The distance from the point to the nearest sphere of the nebula; 0 inside
one.
================
*/
// FUNCTION: STBC 0x0059b220
float MetaNebula::GetDistanceToPoint( NiPoint3 *point ) {
	float nearest = NI_INFINITY;
	NiTListIterator pos = spheres.GetHeadPos();
	while ( pos && nearest > 0.0f ) {
		DistanceSphere *sphere = spheres.GetNext( pos );
		NiPoint3 offset = *point - sphere->center;
		float distance = offset.SqrLength() - sphere->radius * sphere->radius;
		if ( nearest > distance ) {
			nearest = distance;
		}
	}
	if ( nearest > 0.0f ) {
		return sqrtf( nearest );
	}
	return 0.0f;
}

/*
================
MetaNebula::CanSee

Adds up the parts of the way from start to end that lie inside the
spheres: the points see each other while that is no more than the sight
distance.
================
*/
// FUNCTION: STBC 0x0059b2d0
// DRAFT: inline budget: retail calls NiPoint3's three-float constructor out of line for the direction and for *end - hit1, and the last branch's operator=; visibility is read as the member: both of retail's compares load length first (fld length; fcomp visibility), the order an inline accessor never gives (its value is loaded first, and a NaN visibility then ends the loop where retail's goes on); a const float & accessor would give the order here but SetClass::Render's sites load the value first (fld [ecx+0x68]), so the accessor returns by value and these compares read the member; the two free sites the accessor supplied are still missing
bool MetaNebula::CanSee( NiPoint3 *end, NiPoint3 *start ) {
	NiPoint3 direction = *end - *start;
	float length = 0.0f;
	NiTListIterator pos = spheres.GetHeadPos();
	// visibility is read as the member here and in the return, not through
	// GetVisibility(): retail loads length first in both compares, so a NaN
	// visibility keeps the walk going; the accessor's value would be loaded
	// first and end it (tools/behave.py tells the two apart)
	while ( pos && length < visibility ) {
		DistanceSphere *sphere = spheres.GetNext( pos );
		NiPoint3 hit1;
		NiPoint3 hit2;
		NiPoint3 inside;
		int hits = LineSphereIntersect( *start, direction, sphere->center, sphere->radius, &hit1, &hit2 );
		if ( hits > 0 ) {
			if ( hits == 2 ) {
				inside = hit2 - hit1;
			} else {
				inside = *end - hit1;
			}
			length += inside.Length();
		} else {
			NiPoint3 toStart = sphere->center - *start;
			NiPoint3 toEnd = sphere->center - *end;
			float startSqr = toStart * toStart;
			float endSqr = toEnd * toEnd;
			float radiusSqr = sphere->radius * sphere->radius;
			if ( startSqr < radiusSqr && endSqr < radiusSqr ) {
				inside = *end - *start;
				length += inside.Length();
			}
		}
	}
	return length <= visibility;
}

/*
================
MetaNebula::AddSphere

Shows a white sphere of the radius at the centre, its texture turned a
random way about a random axis, fading as the camera comes within a fifth
of the visibility of its surface, and records the sphere for the distance
modifier and for the nebula.
================
*/
// FUNCTION: STBC 0x0059b520
// DRAFT: complete, frame as retail's; retail calls the transform's vertex scaling (NiPoint3::operator*, 0x41CBD0) out of line where ours expands it (share 84, needs under 60: inlinewant asks 248 more units spent before the axis), and keeps this in ebp
void MetaNebula::AddSphere( NiPoint3 *center, float radius ) {
	NiPointer<NiTriShape> shape = CreateSphere( 1.0f, 2, true, NiColor::WHITE );
	TGFuzzyClusterGeom *geom = new TGFuzzyClusterGeom( shape );
	geom->AllocateFuzziness();
	if ( radius > 0.0f ) {
		geom->SetScale( radius );
	} else {
		geom->SetScale( -radius );
	}
	geom->SetTranslate( *center );

	NiPoint3 axis( NiSymmetricRandom(), NiSymmetricRandom(), NiSymmetricRandom() );
	axis.Unitize();
	TextureTransform transform;
	transform.scale = 1.0f;
	transform.rotation.MakeRotation( rand() * NI_PI * ( 1.0f / RAND_MAX ), axis );
	transform.translation = NiPoint3::ZERO;
	NiPoint3 *vertices = geom->GetShapeData()->GetVertices();
	NiPoint2 *textures = geom->GetShapeData()->GetTextures();
	for ( unsigned int i = 0; i < geom->GetShapeData()->GetVertexCount(); i++ ) {
		NiPoint3 texture = transform * vertices[i];
		textures[i].x = texture.x;
		textures[i].y = texture.y;
	}
	geom->SetFadeDistance( GetVisibility() * 0.8f );

	NiNode *clusters = (NiNode *)(NiAVObject *)niObject;
	clusters->AttachChild( geom, false );
	geom->UpdateEffects();
	geom->UpdateProperties();
	geom->Update( 0.0f );

	DistanceSphere *sphere = new DistanceSphere;
	sphere->radius = radius;
	sphere->center = *center;
	modifier->AddSphere( sphere );

	sphere = new DistanceSphere;
	sphere->radius = radius;
	sphere->center = *center;
	spheres.AddTail( sphere );
}

/*
================
MetaNebula::AddNebulaSphere

Adds a sphere at the world position.
================
*/
// FUNCTION: STBC 0x0059b920
void MetaNebula::AddNebulaSphere( float x, float y, float z, float radius ) {
	NiPoint3 center( x, y, z );
	AddSphere( &center, radius );
}

/*
================
MetaNebula::IsObjectInside

Whether the object's bound reaches into one of the spheres.
================
*/
// FUNCTION: STBC 0x0059b950
bool MetaNebula::IsObjectInside( ObjectClass *object ) {
	if ( !Nebula::IsObjectInside( object ) ) {
		return false;
	}
	NiPoint3 location = object->GetWorldLocation();
	NiNode *clusters = (NiNode *)(NiAVObject *)niObject;
	for ( unsigned int i = 0; i < clusters->GetArrayCount(); i++ ) {
		TGFuzzyClusterGeom *geom = NiDynamicCast( TGFuzzyClusterGeom, clusters->GetAt( i ) );
		if ( geom != NULL ) {
			float radius = geom->GetWorldBound().GetRadius();
			float range = object->GetWorldBound().GetRadius() + radius;
			if ( ( location - geom->GetWorldTranslate() ).SqrLength() <= range * range ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
MetaNebula::Serialize
================
*/
// FUNCTION: STBC 0x0059ba80
bool MetaNebula::Serialize( TGStream *stream ) {
	if ( !Nebula::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( externalTextureName );
	stream->WritePointer( (long)(NiAVObject *)exterior );
	stream->WriteInt( spheres.GetSize() );
	NiTListIterator pos = spheres.GetHeadPos();
	while ( pos ) {
		DistanceSphere *sphere = spheres.GetNext( pos );
		stream->WriteFloat( sphere->center.x );
		stream->WriteFloat( sphere->center.y );
		stream->WriteFloat( sphere->center.z );
		stream->WriteFloat( sphere->radius );
	}
	return true;
}

/*
================
MetaNebula::UnSerialize

The exterior is built again, and the spheres added as they were.
================
*/
// FUNCTION: STBC 0x0059bb10
bool MetaNebula::UnSerialize( TGStream *stream ) {
	if ( !Nebula::UnSerialize( stream ) ) {
		return false;
	}
	externalTextureName = stream->ReadAllocatedString( -1 );
	CreateExterior();
	long savedExterior = stream->ReadPointer();
	pointerMap.Add( savedExterior, exterior );
	int count = stream->ReadInt();
	for ( int i = 0; i < count; i++ ) {
		NiPoint3 center;
		center.x = stream->ReadFloat();
		center.y = stream->ReadFloat();
		center.z = stream->ReadFloat();
		float radius = stream->ReadFloat();
		AddSphere( &center, radius );
	}
	return true;
}

/*
================
MetaNebula_GetNebulaSpheres

The Python method MetaNebula.GetNebulaSpheres: a tuple of ( centre, radius )
pairs, the centre a new TGPoint3 the script owns.
================
*/
// FUNCTION: STBC 0x0059bc60
PyObject *MetaNebula_GetNebulaSpheres( PyObject *self, PyObject *args ) {
	PyObject *instance = PyTuple_GetItem( args, 0 );
	if ( instance == NULL ) {
		return NULL;
	}
	MetaNebula *nebula = NULL;
	PyEmbed::GetTypedObjectPointer( instance, (void **)&nebula, "MetaNebula" );
	if ( nebula == NULL ) {
		return NULL;
	}
	NiTList<DistanceSphere *> *spheres = nebula->GetSpheres();
	PyObject *tuple = PyTuple_New( spheres->GetSize() );
	int index = 0;
	NiTListIterator pos = spheres->GetHeadPos();
	while ( pos ) {
		DistanceSphere *sphere = spheres->GetNext( pos );
		PyObject *center = PyEmbed::NewShadowInstance( new NiPoint3( sphere->center ), "TGPoint3" );
		PyEmbed::SetAttribute( center, "thisown", "i", 1 );
		PyObject *radius = PyFloat_FromDouble( sphere->radius );
		PyObject *pair = PyTuple_New( 2 );
		PyTuple_SetItem( pair, 0, center );
		PyTuple_SetItem( pair, 1, radius );
		PyTuple_SetItem( tuple, index++, pair );
	}
	return tuple;
}
