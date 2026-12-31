/*
===============================================================================

	LensFlare.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "LensFlare.h"
#include "ImageManagerClass.h"
#include "ObjectClass.h"
#include "SetClass.h"
#include "Backdrop.h"
#include "NiCamera.h"
#include "renderer/NiImage.h"
#include "NiAlphaProperty.h"
#include "NiColor.h"
#include "NiMath.h"
#include "NiTextureModeProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004e34d0 _$E87
// FUNCTION: STBC 0x004e34e0 _$E86
// FUNCTION: STBC 0x004e3510 _$E111
// FUNCTION: STBC 0x004e3520 _$E110
// FUNCTION: STBC 0x004e3540 _$E115
// FUNCTION: STBC 0x004e3550 _$E114
// FUNCTION: STBC 0x004e3560 _$E119
// FUNCTION: STBC 0x004e3570 _$E118
// FUNCTION: STBC 0x004e3580 _$E123
// FUNCTION: STBC 0x004e3590 _$E122
// FUNCTION: STBC 0x004e34f0 _$E91
// FUNCTION: STBC 0x004e3500 _$E90
// FUNCTION: STBC 0x004e35a0 _$E129
// FUNCTION: STBC 0x004e35b0 _$E128
// FUNCTION: STBC 0x004e35c0 _$E140
// FUNCTION: STBC 0x004e35d0 _$E139
// FUNCTION: STBC 0x004e35e0 _$E154
// FUNCTION: STBC 0x004e35f0 _$E153
// FUNCTION: STBC 0x004e3600 _$E159
// FUNCTION: STBC 0x004e3610 _$E158
// FUNCTION: STBC 0x004e3620 _$E168
// FUNCTION: STBC 0x004e3630 _$E167
// FUNCTION: STBC 0x004e3650 _$E172
// FUNCTION: STBC 0x004e3660 _$E171
// FUNCTION: STBC 0x004e3670 _$E179
// FUNCTION: STBC 0x004e3680 _$E178
// FUNCTION: STBC 0x004e3690 _$E186
// FUNCTION: STBC 0x004e36a0 _$E185
// FUNCTION: STBC 0x004e36b0 _$E196
// FUNCTION: STBC 0x004e36c0 _$E195
// FUNCTION: STBC 0x004e36d0 _$E200
// FUNCTION: STBC 0x004e36e0 _$E199
// FUNCTION: STBC 0x004e36f0 _$E205
// FUNCTION: STBC 0x004e3700 _$E204
// FUNCTION: STBC 0x004e3710 _$E210
// FUNCTION: STBC 0x004e3720 _$E209
// FUNCTION: STBC 0x004e3730 _$E219
// FUNCTION: STBC 0x004e3740 _$E218
// FUNCTION: STBC 0x004e3750 _$E223
// FUNCTION: STBC 0x004e3760 _$E222
// FUNCTION: STBC 0x004e3770 _$E230
// FUNCTION: STBC 0x004e3780 _$E229
// FUNCTION: STBC 0x004e3790 _$E234
// FUNCTION: STBC 0x004e37a0 _$E233
// FUNCTION: STBC 0x004e37b0 _$E240
// FUNCTION: STBC 0x004e37c0 _$E239
// FUNCTION: STBC 0x004e3810 _$E244
// FUNCTION: STBC 0x004e3820 _$E243
// FUNCTION: STBC 0x004e3830 _$E248
// FUNCTION: STBC 0x004e3840 _$E247
// FUNCTION: STBC 0x004e3850 _$E252
// FUNCTION: STBC 0x004e3860 _$E251
// FUNCTION: STBC 0x004e3870 _$E256
// FUNCTION: STBC 0x004e3880 _$E255
// FUNCTION: STBC 0x004e3890 _$E260
// FUNCTION: STBC 0x004e38a0 _$E259
// FUNCTION: STBC 0x004e38b0 _$E264
// FUNCTION: STBC 0x004e38c0 _$E263
// FUNCTION: STBC 0x004e38d0 _$E268
// FUNCTION: STBC 0x004e38e0 _$E267
// FUNCTION: STBC 0x004e38f0 _$E272
// FUNCTION: STBC 0x004e3900 _$E271
// FUNCTION: STBC 0x004e3910 _$E276
// FUNCTION: STBC 0x004e3920 _$E275
// FUNCTION: STBC 0x004e3930 _$E281
// FUNCTION: STBC 0x004e3940 _$E280
// FUNCTION: STBC 0x004e3950 _$E286
// FUNCTION: STBC 0x004e3960 _$E285
// FUNCTION: STBC 0x004e3970 _$E290
// FUNCTION: STBC 0x004e3980 _$E289
// FUNCTION: STBC 0x004e3990 _$E295
// FUNCTION: STBC 0x004e39a0 _$E294
// FUNCTION: STBC 0x004e39b0 _$E299
// FUNCTION: STBC 0x004e39c0 _$E298
// FUNCTION: STBC 0x004e39d0 _$E303
// FUNCTION: STBC 0x004e39e0 _$E302
// FUNCTION: STBC 0x004e39f0 _$E307
// FUNCTION: STBC 0x004e3a00 _$E306
// FUNCTION: STBC 0x004e3a10 _$E311
// FUNCTION: STBC 0x004e3a20 _$E310
// FUNCTION: STBC 0x004e3a30 _$E316
// FUNCTION: STBC 0x004e3a40 _$E315
// FUNCTION: STBC 0x004e3a50 _$E320
// FUNCTION: STBC 0x004e3a60 _$E319
// FUNCTION: STBC 0x004e3a70 _$E324
// FUNCTION: STBC 0x004e3a80 _$E323
// FUNCTION: STBC 0x004e3a90 _$E328
// FUNCTION: STBC 0x004e3aa0 _$E327
// FUNCTION: STBC 0x004e3ab0 _$E334
// FUNCTION: STBC 0x004e3ac0 _$E333
// FUNCTION: STBC 0x004e3ad0 _$E339
// FUNCTION: STBC 0x004e3ae0 _$E338
// FUNCTION: STBC 0x004e3af0 _$E344
// FUNCTION: STBC 0x004e3b00 _$E343
// FUNCTION: STBC 0x004e3c40 _$E348
// FUNCTION: STBC 0x004e3c50 _$E347
// FUNCTION: STBC 0x004e3c60 _$E353
// FUNCTION: STBC 0x004e3c70 _$E352
// FUNCTION: STBC 0x004e3c80 _$E357
// FUNCTION: STBC 0x004e3c90 _$E356
// FUNCTION: STBC 0x004e3ca0 _$E361
// FUNCTION: STBC 0x004e3cb0 _$E360
// FUNCTION: STBC 0x004e3cc0 _$E366
// FUNCTION: STBC 0x004e3cd0 _$E365
// FUNCTION: STBC 0x004e3ce0 _$E370
// FUNCTION: STBC 0x004e3cf0 _$E369
// FUNCTION: STBC 0x004e3d00 _$E375
// FUNCTION: STBC 0x004e3d10 _$E374
// FUNCTION: STBC 0x004e3d20 _$E379
// FUNCTION: STBC 0x004e3d30 _$E378
// FUNCTION: STBC 0x004e3d40 _$E383
// FUNCTION: STBC 0x004e3d50 _$E382
// FUNCTION: STBC 0x004e3d60 _$E388
// FUNCTION: STBC 0x004e3d70 _$E387
// FUNCTION: STBC 0x004e3d80 _$E393
// FUNCTION: STBC 0x004e3d90 _$E392
// FUNCTION: STBC 0x004e3da0 _$E397
// FUNCTION: STBC 0x004e3db0 _$E396
// FUNCTION: STBC 0x004e3dc0 _$E401
// FUNCTION: STBC 0x004e3dd0 _$E400
// FUNCTION: STBC 0x004e3de0 _$E406
// FUNCTION: STBC 0x004e3df0 _$E405
// FUNCTION: STBC 0x004e3e00 _$E410
// FUNCTION: STBC 0x004e3e10 _$E409
// FUNCTION: STBC 0x004e3e20 _$E414
// FUNCTION: STBC 0x004e3e30 _$E413
// FUNCTION: STBC 0x004e3e40 _$E418
// FUNCTION: STBC 0x004e3e50 _$E417
// FUNCTION: STBC 0x004e3e60 _$E422
// FUNCTION: STBC 0x004e3e70 _$E421
// FUNCTION: STBC 0x004e3e80 _$E431
// FUNCTION: STBC 0x004e3e90 _$E430
// FUNCTION: STBC 0x004e3ea0 _$E436
// FUNCTION: STBC 0x004e3eb0 _$E435
// FUNCTION: STBC 0x004e3ec0 _$E440
// FUNCTION: STBC 0x004e3ed0 _$E439
// FUNCTION: STBC 0x004e3ee0 _$E445
// FUNCTION: STBC 0x004e3ef0 _$E444
// FUNCTION: STBC 0x004e3f00 _$E450
// FUNCTION: STBC 0x004e3f10 _$E449
// FUNCTION: STBC 0x004e3f20 _$E520
// FUNCTION: STBC 0x004e3f30 _$E519
// FUNCTION: STBC 0x004e3f40 _$E525
// FUNCTION: STBC 0x004e3f50 _$E524
// FUNCTION: STBC 0x004e3f60 _$E529
// FUNCTION: STBC 0x004e3f70 _$E528

// The guard of std::ctype<unsigned short>::id and its exit-time thunk (<iostream>).
// FUNCTION: STBC 0x004e3c10 _$E570
// FUNCTION: STBC 0x004e3c30 _$E569

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004e3450 _$E36
// FUNCTION: STBC 0x004e3460 _$E33
// FUNCTION: STBC 0x004e3470 _$E35
// FUNCTION: STBC 0x004e3480 _$E34
// FUNCTION: STBC 0x004e3490 _$E42
// FUNCTION: STBC 0x004e34a0 _$E39
// FUNCTION: STBC 0x004e34b0 _$E41
// FUNCTION: STBC 0x004e34c0 _$E40

// Every lens flare, in creation order (invented name). A file-scope static,
// not a class member: its exit-time destructor has no guard, which a class
// static's has. Above it: the dynamic initialiser, the construction, the
// registration of the destructor and the destructor.
// FUNCTION: STBC 0x004e1b10 _$E557
// FUNCTION: STBC 0x004e1b20 _$E554
// FUNCTION: STBC 0x004e1b50 _$E556
// FUNCTION: STBC 0x004e1b60 _$E555
// DATA: STBC 0x009861e0
static NiTList<LensFlare *> lensFlares( 2 );

/*
================
LensFlare::DeleteAll

Deletes every lens flare; each one takes itself out of the list.
================
*/
// FUNCTION: STBC 0x004e1bb0 ?DeleteAll@LensFlare@@SAXXZ
void LensFlare::DeleteAll( void ) {
	NiTListIterator pos = lensFlares.GetHeadPos();
	while ( pos ) {
		LensFlare *flare = lensFlares.GetNext( pos );
		delete flare;
	}
}

/*
================
LensFlare::SaveStatics

Writes the number of lens flares, then each one.
================
*/
// FUNCTION: STBC 0x004e1be0 ?SaveStatics@LensFlare@@SA_NPAVTGStream@@@Z
bool LensFlare::SaveStatics( TGStream *stream ) {
	NiTListIterator pos = lensFlares.GetHeadPos();
	stream->WriteInt( lensFlares.GetSize() );
	while ( pos ) {
		if ( !lensFlares.GetNext( pos )->Serialize( stream ) ) {
			return false;
		}
	}
	return true;
}

/*
================
LensFlare::LoadStatics

Replaces the lens flares with the ones the stream holds.
================
*/
// FUNCTION: STBC 0x004e1c30 ?LoadStatics@LensFlare@@SA_NPAVTGStream@@@Z
bool LensFlare::LoadStatics( TGStream *stream ) {
	DeleteAll();
	int count = stream->ReadInt();
	for ( int i = 0; i < count; i++ ) {
		LensFlare *flare = new LensFlare;
		if ( !flare->UnSerialize( stream ) ) {
			return false;
		}
	}
	return true;
}

/*
================
LensFlare::FixUpStatics
================
*/
// FUNCTION: STBC 0x004e1ca0 ?FixUpStatics@LensFlare@@SA_NXZ
bool LensFlare::FixUpStatics( void ) {
	NiTListIterator pos = lensFlares.GetHeadPos();
	while ( pos ) {
		if ( !lensFlares.GetNext( pos )->FixUp() ) {
			return false;
		}
	}
	return true;
}

/*
================
LensFlare::Create
================
*/
// FUNCTION: STBC 0x004e1cd0 ?Create@LensFlare@@SAPAV1@PAVSetClass@@@Z
LensFlare *LensFlare::Create( SetClass *set ) {
	return new LensFlare( set );
}

/*
================
LensFlareController::Update

Moves the fan's rim: each pair of rim vertices at an angle sits at the
radius the wave gives that angle at the time.
================
*/
// FUNCTION: STBC 0x004e1d30
void LensFlareController::Update( float time ) {
	if ( lastUpdate != time ) {
		lastUpdate = time;
		float waveRate = rate;
		float waveAmplitude = amplitude;
		NiTriShape *shape = (NiTriShape *)target;
		int sides = ( shape->GetShapeData()->GetVertexCount() - 1 ) / 2;
		NiPoint3 *vertices = shape->GetShapeData()->GetVertices();
		float step = NI_TWO_PI / sides;
		float angle = 0.0f;
		float scale = (float)sin( waveRate * time + angle ) * waveAmplitude + 1.0f;
		float s = (float)sin( angle );
		float c = (float)cos( angle );
		for ( int i = 0; i < sides; i++ ) {
			vertices[i * 2 + 1].x = c * scale;
			vertices[i * 2 + 1].y = s * scale;
			angle += step;
			s = (float)sin( angle );
			c = (float)cos( angle );
			scale = (float)sin( waveRate * time + angle ) * waveAmplitude + 1.0f;
			vertices[i * 2 + 2].x = c * scale;
			vertices[i * 2 + 2].y = s * scale;
		}
		shape->GetShapeData()->IncRevisionID();
	}
}

/*
================
LensFlareNode::UpdateDownwardPass

Keeps the time and puts the bound back to everywhere.
================
*/
// FUNCTION: STBC 0x004e1e40
void LensFlareNode::UpdateDownwardPass( float time ) {
	lastUpdateTime = time;
	NiNode::UpdateDownwardPass( time );
	UpdateWorldBound();
}

/*
================
LensFlareNode::UpdateWorldBound

The flare is never culled: its bound is infinite.
================
*/
// FUNCTION: STBC 0x004e1e70
void LensFlareNode::UpdateWorldBound() {
	worldBound.SetCenterAndRadius( NiPoint3::ZERO, NI_INFINITY );
}

/*
================
LensFlareNode::LensFlareNode

Attaches the material, a z-buffer property that neither tests nor writes,
additive alpha blending, emissive-only vertex colours and bilinear clamped
texturing, and sets the pick up for the occlusion test.
================
*/
// FUNCTION: STBC 0x004e1ea0
LensFlareNode::LensFlareNode( SetClass *set_ ) {
	sourceAxis = 0;
	set = set_;
	occlusion = 1.0f;

	material = new NiMaterialProperty;
	material->SetAlpha( occlusion );
	material->SetEmittance( NiColor( 1.0f, 1.0f, 1.0f ) );
	AttachProperty( material );

	NiZBufferProperty *zbuffer = new NiZBufferProperty;
	zbuffer->SetZBufferWrite( false );
	zbuffer->SetZBufferTest( false );
	AttachProperty( zbuffer );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetAlphaTesting( false );
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );
	AttachProperty( alpha );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	AttachProperty( vertexColor );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetClampMode( NiTextureModeProperty::CLAMP_S_CLAMP_T );
	textureMode->SetFilterMode( NiTextureModeProperty::FILTER_BILERP );
	AttachProperty( textureMode );

	worldBound.SetCenterAndRadius( NiPoint3::ZERO, NI_INFINITY );

	pick.SetFrontOnly( true );
	pick.SetIntersectType( NiPick::TRIANGLE_INTERSECT );
	pick.SetReturnTexture( false );
	pick.SetReturnNormal( false );
	pick.SetReturnSmoothNormal( false );
	pick.SetReturnColor( false );
	pick.SetObserveAppCullFlag( true );
	pick.SetSortType( NiPick::NO_SORT );
}

/*
================
LensFlareNode::~LensFlareNode
================
*/
// FUNCTION: STBC 0x004e2250
LensFlareNode::~LensFlareNode() {
	delete [] positions;
	delete [] sizes;
}

/*
================
LensFlareNode::OnPreDisplay

Places the flare for the camera: sourceAxis picks the direction of the
flare's source (0 to 5: along the source's +x, +y, +z, -x, -y or -z axis;
6: toward the source); the node sits five units from the eye that way.
While the source is in front of the camera the flare fades out a step
when it is off the screen or something in the set is in the way, in
otherwise; its images then face the camera, scaled and spread along the
screen with the angle.
================
*/
// FUNCTION: STBC 0x004e22f0
void LensFlareNode::OnPreDisplay( NiCamera *camera ) {
	// MATCH-PENDING: R17, the empty default of the axis switch is shown only by which copy of the merged cases retail keeps
	ObjectClass *source = set->GetObjectByID( sourceID );
	if ( source ) {
		NiPoint3 direction;
		switch ( sourceAxis ) {
			case 0:
				direction = source->GetNode()->GetWorldRotate() * NiPoint3::UNIT_X;
				break;
			case 1:
				direction = source->GetNode()->GetWorldRotate() * NiPoint3::UNIT_Y;
				break;
			case 2:
				direction = source->GetNode()->GetWorldRotate() * NiPoint3::UNIT_Z;
				break;
			case 3:
				direction = source->GetNode()->GetWorldRotate() * -NiPoint3::UNIT_X;
				break;
			case 4:
				direction = source->GetNode()->GetWorldRotate() * -NiPoint3::UNIT_Y;
				break;
			case 5:
				direction = source->GetNode()->GetWorldRotate() * -NiPoint3::UNIT_Z;
				break;
			case 6:
				direction = source->GetNode()->GetWorldTranslate() - camera->GetWorldTranslate();
				direction.Unitize();
				break;
			default:
				break;
		}

		float facing = camera->GetWorldDirection() * direction;
		NiPoint3 offset = direction * 5.0f;
		NiPoint3 position;
		position = offset + camera->GetWorldLocation();
		SetTranslate( offset );

		if ( facing > 0.0f ) {
			float step = -0.15f;
			float x;
			float y;
			if ( camera->WorldPtToScreenPt( position, x, y ) ) {
				set->StartPick( (NiPoint3 *)&camera->GetWorldLocation(), &direction, true );
				ObjectClass *object = set->GetPickedObject();
				if ( sourceAxis != 6 ) {
					if ( object ) {
						while ( true ) {
							if ( !object->IsTypeOf( CT_BACKDROP ) && object->PickRay( &camera->GetWorldLocation(), direction, &pick ) ) {
								step = 0.15f;
								break;
							}
							object = set->GetPickedObject();
							if ( !object ) {
								break;
							}
						}
					}
				} else {
					NiPoint3 toSource = source->GetNode()->GetWorldTranslate() - camera->GetWorldTranslate();
					if ( object ) {
						while ( true ) {
							if ( !object->IsTypeOf( CT_BACKDROP ) && object != source
								&& object->PickRay( &camera->GetWorldLocation(), toSource, &pick )
								&& pick.GetResults().GetAt( 0 )->GetDistance() <= 1.0f ) {
								step = 0.15f;
								break;
							}
							object = set->GetPickedObject();
							if ( !object ) {
								break;
							}
						}
					}
				}
			} else {
				step = 0.15f;
			}

			occlusion += step;
			if ( occlusion > 1.0f ) {
				occlusion = 1.0f;
			} else if ( occlusion < 0.0f ) {
				occlusion = 0.0f;
			}
			material->SetAlpha( 1.0f - occlusion );

			if ( occlusion < 1.0f ) {
				NiMatrix3 rotation;
				NiPoint3 view = camera->GetWorldDirection();
				NiPoint3 up = camera->GetWorldUpVector();
				NiPoint3 right = camera->GetWorldRightVector();
				rotation.SetCol( 0, right.x, right.y, right.z );
				rotation.SetCol( 1, up.x, up.y, up.z );
				rotation.SetCol( 2, view.x, view.y, view.z );
				for ( unsigned int i = 0; i < GetArrayCount(); i++ ) {
					NiAVObject *child = children.GetAt( i );
					if ( child ) {
						child->SetScale( facing * sizes[i] * 5.0f );
						if ( positions[i] != 0.0f ) {
							child->SetTranslate( NiPoint3( 0.0f, camera->GetWorldRightVector() * direction * positions[i] * 5.0f,
								camera->GetWorldUpVector() * direction * positions[i] * -5.0f ) );
						}
						child->SetRotate( rotation );
						child->UpdateDownwardPass( lastUpdateTime );
					}
				}
			}
		}
	}
	NiAVObject::OnPreDisplay( camera );
}

/*
================
CreateFan

A unit disc of sides triangles around the centre, each with its own two
rim vertices: the centre is textured at ( 0.5, 1 ), each triangle's rim
at ( 1, 0 ) and ( 0, 0 ). The name is invented.
================
*/
// FUNCTION: STBC 0x004e2970
NiTriShape *CreateFan( int sides ) {
	float step = NI_TWO_PI / sides;
	int vertexCount = sides * 2 + 1;
	NiPoint3 *vertices = new NiPoint3[vertexCount];
	NiPoint2 *textures = new NiPoint2[vertexCount];
	unsigned short *triangles = new unsigned short[sides * 3];

	vertices[0].x = vertices[0].y = vertices[0].z = 0.0f;
	textures[0].x = 0.5f;
	textures[0].y = 1.0f;

	float angle = 0.0f;
	float s = 0.0f;
	float c = 1.0f;
	// MATCH-PENDING: R17, the triangles' own running index is shown only by the schedule: retail steps the
	// triangles' pointer first (0x4E2A4B), then the vertices' and the textures'
	int k = 0;
	for ( int i = 0; i < sides; i++ ) {
		vertices[i * 2 + 1].x = c;
		vertices[i * 2 + 1].y = s;
		vertices[i * 2 + 1].z = 0.0f;
		textures[i * 2 + 1].x = 1.0f;
		textures[i * 2 + 1].y = 0.0f;
		angle += step;
		s = (float)sin( angle );
		c = (float)cos( angle );
		vertices[i * 2 + 2].x = c;
		vertices[i * 2 + 2].y = s;
		vertices[i * 2 + 2].z = 0.0f;
		textures[i * 2 + 2].x = 0.0f;
		textures[i * 2 + 2].y = 0.0f;
		triangles[k] = 0;
		triangles[k + 1] = i * 2 + 1;
		triangles[k + 2] = i * 2 + 2;
		k += 3;
	}
	return new NiTriShape( vertexCount, vertices, NULL, NULL, textures, sides, triangles );
}

/*
================
LensFlare::LensFlare

Joins the list of lens flares.
================
*/
// FUNCTION: STBC 0x004e2b10
LensFlare::LensFlare( SetClass *set_ ) : images( 2 ) {
	lensFlares.AddTail( this );
	set = set_;
}

/*
================
LensFlare::~LensFlare

Leaves the list of lens flares, deletes the flares and takes the node out
of the scene.
================
*/
// FUNCTION: STBC 0x004e2c30 ??1LensFlare@@QAE@XZ
LensFlare::~LensFlare( void ) {
	lensFlares.Remove( this );
	NiTListIterator pos = images.GetHeadPos();
	while ( pos ) {
		delete images.GetNext( pos );
	}
	if ( node && node->GetParent() ) {
		node->GetParent()->DetachChild( node );
	}
}

/*
================
LensFlare::SetSource

Keeps the source object's ID and the second argument, and passes both on
to the node once it is built.
================
*/
// FUNCTION: STBC 0x004e2d50 ?SetSource@LensFlare@@QAEXPAVObjectClass@@H@Z
void LensFlare::SetSource( ObjectClass *source, int sourceAxis_ ) {
	sourceAxis = sourceAxis_;
	sourceID = source->GetObjID();
	if ( node != NULL ) {
		NiSmartPointerCast( LensFlareNode, node )->SetSource( sourceID, sourceAxis );
	}
}

/*
================
LensFlare::Serialize

Writes the set's and the source's IDs, the second argument of SetSource
and each flare.
================
*/
// FUNCTION: STBC 0x004e2d80 ?Serialize@LensFlare@@QAE_NPAVTGStream@@@Z
bool LensFlare::Serialize( TGStream *stream ) {
	stream->WriteID( set->GetObjID() );
	stream->WriteID( sourceID );
	stream->WriteInt( sourceAxis );
	stream->WriteInt( images.GetSize() );
	NiTListIterator pos = images.GetHeadPos();
	while ( pos ) {
		LensFlareImage *flare = images.GetNext( pos );
		stream->WriteFloat( flare->position );
		stream->WriteFloat( flare->size );
		stream->WriteInt( flare->wedgeCount );
		if ( flare->image ) {
			stream->WriteAllocatedString( flare->image->GetURL() );
		} else {
			stream->WriteAllocatedString( NULL );
		}
		stream->WriteFloat( flare->frequency );
		stream->WriteFloat( flare->amplitude );
	}
	return true;
}

/*
================
LensFlare::UnSerialize

Reads what Serialize wrote; the set stays an ID until FixUp.
================
*/
// FUNCTION: STBC 0x004e2e30 ?UnSerialize@LensFlare@@QAE_NPAVTGStream@@@Z
bool LensFlare::UnSerialize( TGStream *stream ) {
	set = (SetClass *)stream->ReadID();
	sourceID = stream->ReadID();
	sourceAxis = stream->ReadInt();
	int count = stream->ReadInt();
	for ( int i = 0; i < count; i++ ) {
		LensFlareImage *flare = new LensFlareImage;
		flare->position = stream->ReadFloat();
		flare->size = stream->ReadFloat();
		flare->wedgeCount = stream->ReadInt();
		char *imageName = stream->ReadAllocatedString( -1 );
		if ( imageName ) {
			flare->image = g_kImageManager.GetImage( imageName, true, true );
			delete [] imageName;
		}
		flare->frequency = stream->ReadFloat();
		flare->amplitude = stream->ReadFloat();
		images.AddTail( flare );
	}
	return true;
}

/*
================
LensFlare::FixUp

Turns the set's ID back into the set and builds the flare.
================
*/
// FUNCTION: STBC 0x004e3030 ?FixUp@LensFlare@@QAE_NXZ
bool LensFlare::FixUp( void ) {
	set = (SetClass *)TGObject::GetTGObjectPtr( (long)set );
	Build();
	return true;
}

/*
================
LensFlare::AddFlare

Appends a flare to the list; its image comes from the image manager by name.
================
*/
// FUNCTION: STBC 0x4E3050 ?AddFlare@LensFlare@@QAEXHPADMMMM@Z
void LensFlare::AddFlare( int wedgeCount, char *imageName, float position, float size, float frequency, float amplitude ) {
	LensFlareImage *flare = new LensFlareImage;

	flare->wedgeCount = wedgeCount;
	flare->position = position;
	flare->size = size;
	flare->frequency = frequency;
	flare->amplitude = amplitude;
	if ( imageName ) {
		flare->image = g_kImageManager.GetImage( imageName, true, true );
	}
	images.AddTail( flare );
}

/*
================
LensFlare::Build

Makes the node: a fan for each image, textured with it, wobbling when the
image has an amplitude, under a LensFlareNode that the set's foreground
draws.
================
*/
// FUNCTION: STBC 0x004e31b0
void LensFlare::Build( void ) {
	LensFlareNode *flareNode = new LensFlareNode( set );
	node = flareNode;
	NiTListIterator pos = images.GetHeadPos();
	flareNode->SetSource( sourceID, sourceAxis );

	float *imagePositions = new float[images.GetSize()];
	float *imageSizes = new float[images.GetSize()];
	// MATCH-PENDING: R17, exact only through the invented LensFlareNode::SetPositions and SetSizes (LensFlare.h): the two more inline sites after the node assignment drop NiPointer's share for the old node's DecRefCount to 64, under its cost of 68 (retail calls it out of line, 0x40CFE0); no evidence shows them
	flareNode->SetPositions( imagePositions );
	flareNode->SetSizes( imageSizes );
	int i = 0;
	while ( pos ) {
		LensFlareImage *flare = images.GetNext( pos );
		imagePositions[i] = flare->position;
		imageSizes[i] = flare->size;
		i++;
		NiTriShape *shape = CreateFan( flare->wedgeCount );
		if ( flare->image ) {
			NiTextureProperty *texture = new NiTextureProperty;
			texture->SetImage( flare->image );
			shape->AttachProperty( texture );
		}
		if ( flare->amplitude != 0.0f ) {
			LensFlareController *controller = new LensFlareController( flare->frequency, flare->amplitude );
			controller->SetTarget( shape );
		}
		flareNode->AttachChild( shape, false );
	}
	set->GetForegroundRoot()->AttachChild( flareNode, false );
	flareNode->UpdateProperties();
}
