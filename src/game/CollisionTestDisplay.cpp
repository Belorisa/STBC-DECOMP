/*
===============================================================================

	CollisionTestDisplay.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "CollisionTestDisplay.h"
#include "CollisionRecorder.h"
#include "DamageableObject.h"
#include "VisibleDamage.h"
#include "SetClass.h"
#include "SetManager.h"
#include "NiNode.h"
#include "NiAutoParticles.h"
#include "NiAutoParticlesData.h"
#include "OBBForest.h"
#include "NiTriShape.h"
#include "NiPointer.h"
#include "OBBNode.h"
#include "NiTriShapeData.h"
#include "NiWireframeProperty.h"
#include "NiVertexColorProperty.h"
#include "NiMaterialProperty.h"
#include "TGModelUtils.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00589f50 _$E583
// FUNCTION: STBC 0x00589f70 _$E582

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00589730 _$E36
// FUNCTION: STBC 0x00589740 _$E33
// FUNCTION: STBC 0x00589750 _$E35
// FUNCTION: STBC 0x00589760 _$E34
// FUNCTION: STBC 0x00589770 _$E42
// FUNCTION: STBC 0x00589780 _$E39
// FUNCTION: STBC 0x00589790 _$E41
// FUNCTION: STBC 0x005897a0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005897b0 _$E87
// FUNCTION: STBC 0x005897c0 _$E86
// FUNCTION: STBC 0x005897d0 _$E91
// FUNCTION: STBC 0x005897e0 _$E90
// FUNCTION: STBC 0x005897f0 _$E111
// FUNCTION: STBC 0x00589800 _$E110
// FUNCTION: STBC 0x00589810 _$E115
// FUNCTION: STBC 0x00589820 _$E114
// FUNCTION: STBC 0x00589830 _$E119
// FUNCTION: STBC 0x00589840 _$E118
// FUNCTION: STBC 0x00589850 _$E123
// FUNCTION: STBC 0x00589860 _$E122
// FUNCTION: STBC 0x00589870 _$E129
// FUNCTION: STBC 0x00589880 _$E128
// FUNCTION: STBC 0x00589930 _$E140
// FUNCTION: STBC 0x00589940 _$E139
// FUNCTION: STBC 0x00589950 _$E154
// FUNCTION: STBC 0x00589960 _$E153
// FUNCTION: STBC 0x00589970 _$E159
// FUNCTION: STBC 0x00589980 _$E158
// FUNCTION: STBC 0x00589990 _$E168
// FUNCTION: STBC 0x005899a0 _$E167
// FUNCTION: STBC 0x005899b0 _$E172
// FUNCTION: STBC 0x005899c0 _$E171
// FUNCTION: STBC 0x005899d0 _$E179
// FUNCTION: STBC 0x005899e0 _$E178
// FUNCTION: STBC 0x005899f0 _$E186
// FUNCTION: STBC 0x00589a00 _$E185
// FUNCTION: STBC 0x00589a10 _$E196
// FUNCTION: STBC 0x00589a20 _$E195
// FUNCTION: STBC 0x00589a30 _$E200
// FUNCTION: STBC 0x00589a40 _$E199
// FUNCTION: STBC 0x00589a50 _$E205
// FUNCTION: STBC 0x00589a60 _$E204
// FUNCTION: STBC 0x00589a70 _$E210
// FUNCTION: STBC 0x00589a80 _$E209
// FUNCTION: STBC 0x00589a90 _$E219
// FUNCTION: STBC 0x00589aa0 _$E218
// FUNCTION: STBC 0x00589ab0 _$E223
// FUNCTION: STBC 0x00589ac0 _$E222
// FUNCTION: STBC 0x00589ad0 _$E230
// FUNCTION: STBC 0x00589ae0 _$E229
// FUNCTION: STBC 0x00589af0 _$E234
// FUNCTION: STBC 0x00589b00 _$E233
// FUNCTION: STBC 0x00589b10 _$E240
// FUNCTION: STBC 0x00589b20 _$E239
// FUNCTION: STBC 0x00589b30 _$E244
// FUNCTION: STBC 0x00589b40 _$E243
// FUNCTION: STBC 0x00589b50 _$E248
// FUNCTION: STBC 0x00589b60 _$E247
// FUNCTION: STBC 0x00589b70 _$E252
// FUNCTION: STBC 0x00589b80 _$E251
// FUNCTION: STBC 0x00589b90 _$E256
// FUNCTION: STBC 0x00589ba0 _$E255
// FUNCTION: STBC 0x00589bb0 _$E260
// FUNCTION: STBC 0x00589bc0 _$E259
// FUNCTION: STBC 0x00589bd0 _$E264
// FUNCTION: STBC 0x00589be0 _$E263
// FUNCTION: STBC 0x00589bf0 _$E268
// FUNCTION: STBC 0x00589c00 _$E267
// FUNCTION: STBC 0x00589c10 _$E272
// FUNCTION: STBC 0x00589c20 _$E271
// FUNCTION: STBC 0x00589c30 _$E276
// FUNCTION: STBC 0x00589c40 _$E275
// FUNCTION: STBC 0x00589c50 _$E281
// FUNCTION: STBC 0x00589c60 _$E280
// FUNCTION: STBC 0x00589c70 _$E286
// FUNCTION: STBC 0x00589c80 _$E285
// FUNCTION: STBC 0x00589c90 _$E290
// FUNCTION: STBC 0x00589ca0 _$E289
// FUNCTION: STBC 0x00589cb0 _$E295
// FUNCTION: STBC 0x00589cc0 _$E294
// FUNCTION: STBC 0x00589cd0 _$E299
// FUNCTION: STBC 0x00589ce0 _$E298
// FUNCTION: STBC 0x00589cf0 _$E303
// FUNCTION: STBC 0x00589d00 _$E302
// FUNCTION: STBC 0x00589d10 _$E307
// FUNCTION: STBC 0x00589d20 _$E306
// FUNCTION: STBC 0x00589d30 _$E311
// FUNCTION: STBC 0x00589d40 _$E310
// FUNCTION: STBC 0x00589d50 _$E316
// FUNCTION: STBC 0x00589d60 _$E315
// FUNCTION: STBC 0x00589d70 _$E320
// FUNCTION: STBC 0x00589d80 _$E319
// FUNCTION: STBC 0x00589d90 _$E324
// FUNCTION: STBC 0x00589da0 _$E323
// FUNCTION: STBC 0x00589db0 _$E328
// FUNCTION: STBC 0x00589dc0 _$E327
// FUNCTION: STBC 0x00589dd0 _$E334
// FUNCTION: STBC 0x00589de0 _$E333
// FUNCTION: STBC 0x00589df0 _$E339
// FUNCTION: STBC 0x00589e00 _$E338
// FUNCTION: STBC 0x00589e10 _$E344
// FUNCTION: STBC 0x00589e20 _$E343
// FUNCTION: STBC 0x00589e30 _$E348
// FUNCTION: STBC 0x00589e40 _$E347
// FUNCTION: STBC 0x00589e50 _$E353
// FUNCTION: STBC 0x00589e60 _$E352
// FUNCTION: STBC 0x00589e70 _$E357
// FUNCTION: STBC 0x00589e80 _$E356
// FUNCTION: STBC 0x00589e90 _$E361
// FUNCTION: STBC 0x00589ea0 _$E360
// FUNCTION: STBC 0x00589eb0 _$E366
// FUNCTION: STBC 0x00589ec0 _$E365
// FUNCTION: STBC 0x00589ed0 _$E370
// FUNCTION: STBC 0x00589ee0 _$E369
// FUNCTION: STBC 0x00589ef0 _$E375
// FUNCTION: STBC 0x00589f00 _$E374
// FUNCTION: STBC 0x00589f10 _$E379
// FUNCTION: STBC 0x00589f20 _$E378
// FUNCTION: STBC 0x00589f30 _$E383
// FUNCTION: STBC 0x00589f40 _$E382
// FUNCTION: STBC 0x00589f80 _$E388
// FUNCTION: STBC 0x00589f90 _$E387
// FUNCTION: STBC 0x00589fa0 _$E393
// FUNCTION: STBC 0x00589fb0 _$E392
// FUNCTION: STBC 0x00589fc0 _$E397
// FUNCTION: STBC 0x00589fd0 _$E396
// FUNCTION: STBC 0x00589fe0 _$E401
// FUNCTION: STBC 0x00589ff0 _$E400
// FUNCTION: STBC 0x0058a000 _$E406
// FUNCTION: STBC 0x0058a010 _$E405
// FUNCTION: STBC 0x0058a020 _$E410
// FUNCTION: STBC 0x0058a030 _$E409
// FUNCTION: STBC 0x0058a040 _$E414
// FUNCTION: STBC 0x0058a050 _$E413
// FUNCTION: STBC 0x0058a060 _$E418
// FUNCTION: STBC 0x0058a070 _$E417
// FUNCTION: STBC 0x0058a080 _$E422
// FUNCTION: STBC 0x0058a090 _$E421
// FUNCTION: STBC 0x0058a0a0 _$E431
// FUNCTION: STBC 0x0058a0b0 _$E430
// FUNCTION: STBC 0x0058a0c0 _$E436
// FUNCTION: STBC 0x0058a0d0 _$E435
// FUNCTION: STBC 0x0058a0e0 _$E440
// FUNCTION: STBC 0x0058a0f0 _$E439
// FUNCTION: STBC 0x0058a100 _$E445
// FUNCTION: STBC 0x0058a110 _$E444
// FUNCTION: STBC 0x0058a120 _$E450
// FUNCTION: STBC 0x0058a130 _$E449
// FUNCTION: STBC 0x0058a140 _$E520
// FUNCTION: STBC 0x0058a150 _$E519
// FUNCTION: STBC 0x0058a160 _$E525
// FUNCTION: STBC 0x0058a170 _$E524
// FUNCTION: STBC 0x0058a180 _$E529
// FUNCTION: STBC 0x0058a190 _$E528

// DATA: STBC 0x008939a0
static const float	maxEdgeLength = 1.0f;	// invented name: the longest triangle edge tested by its center, in world units

// FUNCTION: STBC 0x00587f70 _$E562
// FUNCTION: STBC 0x00587f80 _$E561
// DATA: STBC 0x0098d59c
static float	maxEdgeLengthSquared = maxEdgeLength * maxEdgeLength;	// invented name

// FUNCTION: STBC 0x00587fa0 _$E567
// FUNCTION: STBC 0x00587fb0 _$E564
// FUNCTION: STBC 0x00587fc0 _$E566
// FUNCTION: STBC 0x00587fd0 _$E565
// DATA: STBC 0x0098d5e4
static NiPointer<NiNode>	testDisplayRoot;	// invented name: the node the tested points hang under

// DATA: STBC 0x0098d5c8
static int	trianglesSplit;		// invented name: the triangles the current test of two sides split

static NiPointer<NiTriShape>	CreateBoxShape( const NiBox &box );
// triangle: the three model-space vertices of a shape's triangle
bool						TestTriangle( NiTriShape *shape, NiPoint3 **triangle, DamageableObject *object, Damage *damage, CollisionRecorder *recorder );

// DATA: STBC 0x0098d674
static int	pointsTested;		// invented name: the points the current test of two sides tried

/*
================
DisplayCollisionTests

Creates the display's node under the rendered set's scene root, or
detaches and releases it.
================
*/
// FUNCTION: STBC 0x00588000
void DisplayCollisionTests( bool show ) {
	if ( show ) {
		if ( testDisplayRoot == NULL ) {
			SetClass *set = g_kSetManager.GetRenderedSet();
			if ( set != NULL ) {
				testDisplayRoot = new NiNode;
				set->GetSceneRoot()->AttachChild( testDisplayRoot, true );
			}
		}
	} else if ( testDisplayRoot != NULL ) {
		testDisplayRoot->GetParent()->DetachChild( testDisplayRoot );
		testDisplayRoot = NULL;
	}
}

/*
================
DamageCollisionTest::TestDamage

The damage that is set up is tested: when both sides have it, the
smaller object's model is tested against the larger one's damage.
================
*/
// FUNCTION: STBC 0x00588150
bool DamageCollisionTest::TestDamage( DamageCollisionTest *other, CollisionRecorder *recorder ) {
	bool hit = false;
	trianglesSplit = 0;
	pointsTested = 0;
	recorder->BeginRecord( 2, object, other->object );

	// the model tested and the damage it is tested against
	DamageableObject *modelObject = NULL;
	OBBForest *model = NULL;
	DamageCollisionTest *modelSide = NULL;
	DamageableObject *damagedObject = NULL;
	OBBForest *damagedModel = NULL;
	Damage *targetDamage = NULL;
	if ( damage != NULL && damage->HasVoxelData() && other->damage != NULL && other->damage->HasVoxelData() ) {
		if ( object->GetRadius() > other->object->GetRadius() ) {
			modelObject = other->object;
			model = other->obbModel;
			modelSide = other;
			damagedObject = object;
			damagedModel = obbModel;
			targetDamage = damage;
		} else {
			modelObject = object;
			model = obbModel;
			modelSide = this;
			damagedObject = other->object;
			damagedModel = other->obbModel;
			targetDamage = other->damage;
		}
	} else if ( damage != NULL && damage->HasVoxelData() ) {
		modelObject = other->object;
		model = other->obbModel;
		modelSide = other;
		damagedObject = object;
		damagedModel = obbModel;
		targetDamage = damage;
	} else if ( other->damage != NULL && other->damage->HasVoxelData() ) {
		modelObject = object;
		model = obbModel;
		modelSide = this;
		damagedObject = other->object;
		damagedModel = other->obbModel;
		targetDamage = other->damage;
	}

	if ( modelObject != NULL ) {
		if ( modelSide->boxTestDepth == 0 ) {
			hit = TestVertices( modelObject, model, modelSide, damagedObject, damagedModel, targetDamage, recorder );
		} else {
			hit = TestTriangles( modelObject, model, modelSide, damagedObject, damagedModel, targetDamage, recorder );
		}
		if ( testDisplayRoot != NULL ) {
			testDisplayRoot->UpdateProperties();
			testDisplayRoot->Update( 0.0f );
		}
	}
	recorder->EndRecord();
	return hit;
}

/*
================
TestPoint

Tests the world point against the damage: it is shown in the display when
there is one, and a point that hits is recorded (invented name).
================
*/
// FUNCTION: STBC 0x00588380
static bool TestPoint( Damage *damage, NiPoint3 *point, CollisionRecorder *recorder ) {
	NiAutoNormalParticles *particles;
	if ( testDisplayRoot != NULL ) {
		NiPoint3 *vertex = new NiPoint3;
		*vertex = *point;
		particles = new NiAutoNormalParticles( 1, vertex, NULL );
		particles->GetParticlesData()->SetRadius( 0.05f );
		testDisplayRoot->AttachChild( particles, false );
	}
	pointsTested++;
	if ( damage->IsPointInside( point, false ) ) {
		NiPoint3 *hitPoint = new NiPoint3( *point );
		recorder->AddPoint( hitPoint );
		return true;
	}
	return false;
}

/*
================
DamageCollisionTest::TestVertices

Tests the world position of each vertex of the model's shapes against the
damage; true at the first that hits.
================
*/
// FUNCTION: STBC 0x00588280
bool DamageCollisionTest::TestVertices( DamageableObject *modelObject, OBBForest *model, DamageCollisionTest *modelSide, DamageableObject *damagedObject, OBBForest *damagedModel, Damage *damage, CollisionRecorder *recorder ) {
	bool hit = false;
	for ( unsigned int i = 0; i < model->shapes.GetSize(); i++ ) {
		NiTriShape *shape = model->shapes.GetAt( i );
		if ( shape != NULL ) {
			unsigned short vertexCount = shape->GetVertexCount();
			NiPoint3 *vertices = shape->GetVertices();
			for ( unsigned short v = 0; v < vertexCount; v++ ) {
				NiPoint3 point = shape->GetWorldRotate() * ( shape->GetWorldScale() * vertices[v] ) + shape->GetWorldTranslate();
				hit = TestPoint( damage, &point, recorder );
				if ( hit ) {
					return hit;
				}
			}
		}
	}
	return hit;
}

/*
================
DamageCollisionTest::TestTriangles

Tests the model's triangles that meet the damaged model's world box
against the damage: the model's box test gathers the triangles, each is
handed to the model's callback, and split until it is small enough to be
tested by its center. The box is shown in the display when there is one.
================
*/
// FUNCTION: STBC 0x005884a0
bool DamageCollisionTest::TestTriangles( DamageableObject *modelObject, OBBForest *model, DamageCollisionTest *modelSide, DamageableObject *damagedObject, OBBForest *damagedModel, Damage *damage, CollisionRecorder *recorder ) {
	bool hit = false;

	// the damaged model's box in the world
	NiBox box = damagedModel->box;
	box.center = TGModelUtils::LocalToWorldPoint( damagedObject->GetNiObject(), box.center );
	box.axis[0] = TGModelUtils::LocalToWorldVector( damagedObject->GetNode(), box.axis[0] );
	box.axis[1] = TGModelUtils::LocalToWorldVector( damagedObject->GetNode(), box.axis[1] );
	box.axis[2] = TGModelUtils::LocalToWorldVector( damagedObject->GetNode(), box.axis[2] );
	box.extent[0] = damagedObject->GetNiObject()->GetWorldScale() * box.extent[0];
	box.extent[1] = damagedObject->GetNiObject()->GetWorldScale() * box.extent[1];
	box.extent[2] = damagedObject->GetNiObject()->GetWorldScale() * box.extent[2];

	// only the array is freed: the lists it holds are never deleted
	NiTArray<TriCollection *> lists;
	model->FindBoxIntersections( box, lists, modelSide->boxTestDepth );

	IntersectionModifier *callback = model->callback;
	MetaSurfacePolygonizer::TriShapeInfo *piece = NULL;
	if ( testDisplayRoot != NULL ) {
		testDisplayRoot->RemoveAllChildren();
		testDisplayRoot->AttachChild( CreateBoxShape( box ), false );
	}

	for ( unsigned int i = 0; i < lists.GetSize(); i++ ) {
		TriCollection *list = lists.GetAt( i );
		if ( list != NULL ) {
			NiTriShapeData *data = list->shape->GetShapeData();
			unsigned short *triList = data->GetTriList();
			NiPoint3 *vertices = data->GetVertices();
			for ( unsigned int j = 0; j < list->count; j++ ) {
				unsigned short triangle = list->triangles[j];
				unsigned short corners[3];
				corners[0] = triList[3 * triangle];
				corners[1] = triList[3 * triangle + 1];
				corners[2] = triList[3 * triangle + 2];
				if ( callback != NULL ) {
					callback->Preprocess( list->shape, triangle, corners[0], corners[1], corners[2], &piece );
				}
				NiPoint3 *points[3];
				points[0] = &vertices[corners[0]];
				points[1] = &vertices[corners[1]];
				points[2] = &vertices[corners[2]];
				if ( points[0] != NULL ) {
					hit |= TestTriangle( list->shape, points, modelObject, damage, recorder );
				}
			}
		}
	}
	return hit;
}

/*
================
CreateBoxShape

A green wireframe shape of the box's eight corners and twelve
triangles, for the display (invented name).
================
*/
// FUNCTION: STBC 0x005888c0
static NiPointer<NiTriShape> CreateBoxShape( const NiBox &box ) {
	NiPoint3 *corners = new NiPoint3[8];
	corners[0] = box.center + box.axis[0] * box.extent[0] - box.axis[1] * box.extent[1] - box.axis[2] * box.extent[2];
	corners[1] = box.center + box.axis[0] * box.extent[0] + box.axis[1] * box.extent[1] - box.axis[2] * box.extent[2];
	corners[2] = box.center - box.axis[0] * box.extent[0] + box.axis[1] * box.extent[1] - box.axis[2] * box.extent[2];
	corners[3] = box.center - box.axis[0] * box.extent[0] - box.axis[1] * box.extent[1] - box.axis[2] * box.extent[2];
	corners[4] = box.center + box.axis[0] * box.extent[0] - box.axis[1] * box.extent[1] + box.axis[2] * box.extent[2];
	corners[5] = box.center + box.axis[0] * box.extent[0] + box.axis[1] * box.extent[1] + box.axis[2] * box.extent[2];
	corners[6] = box.center - box.axis[0] * box.extent[0] + box.axis[1] * box.extent[1] + box.axis[2] * box.extent[2];
	corners[7] = box.center - box.axis[0] * box.extent[0] - box.axis[1] * box.extent[1] + box.axis[2] * box.extent[2];

	unsigned short *triangles = new unsigned short[36];
	triangles[0] = 3;	triangles[1] = 2;	triangles[2] = 1;
	triangles[3] = 3;	triangles[4] = 1;	triangles[5] = 0;
	triangles[6] = 0;	triangles[7] = 1;	triangles[8] = 5;
	triangles[9] = 0;	triangles[10] = 5;	triangles[11] = 4;
	triangles[12] = 4;	triangles[13] = 5;	triangles[14] = 6;
	triangles[15] = 4;	triangles[16] = 6;	triangles[17] = 7;
	triangles[18] = 7;	triangles[19] = 6;	triangles[20] = 2;
	triangles[21] = 7;	triangles[22] = 2;	triangles[23] = 3;
	triangles[24] = 1;	triangles[25] = 2;	triangles[26] = 6;
	triangles[27] = 1;	triangles[28] = 6;	triangles[29] = 5;
	triangles[30] = 0;	triangles[31] = 4;	triangles[32] = 7;
	triangles[33] = 0;	triangles[34] = 7;	triangles[35] = 3;

	NiTriShape *shape = new NiTriShape( 8, corners, NULL, NULL, NULL, 12, triangles );

	// MATCH-PENDING: R17, each property built in a block of its own: the three scopes are 6 tuples of own cost, what retail needed (c2trace --whatif own=+6) to expand the green colour's NiColor constructor; no other evidence shows the blocks
	{
		NiWireframeProperty *wireframe = new NiWireframeProperty;
		wireframe->SetWireframe( true );
		shape->AttachProperty( wireframe );
	}

	{
		NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		shape->AttachProperty( vertexColor );
	}

	{
		NiMaterialProperty *material = new NiMaterialProperty;
		material->SetEmittance( NiColor( 0.0f, 1.0f, 0.0f ) );
		shape->AttachProperty( material );
	}

	shape->UpdateProperties();
	return shape;
}

/*
================
IsTriangleLarge

True when an edge of the triangle is longer in the world than
maxEdgeLength (invented name).
================
*/
// FUNCTION: STBC 0x00589270
bool IsTriangleLarge( NiPoint3 **triangle, float scale ) {
	float limit = maxEdgeLengthSquared / ( scale * scale );
	if ( ( *triangle[1] - *triangle[0] ).SqrLength() > limit ) {
		return true;
	}
	if ( ( *triangle[2] - *triangle[0] ).SqrLength() > limit ) {
		return true;
	}
	if ( ( *triangle[2] - *triangle[1] ).SqrLength() > limit ) {
		return true;
	}
	return false;
}

/*
================
TestTriangle

Tests a small triangle by its center in the world; a large one is split
at the middle of its longest edge and both halves are tested (invented
name).
================
*/
// FUNCTION: STBC 0x00589340
bool TestTriangle( NiTriShape *shape, NiPoint3 **triangle, DamageableObject *object, Damage *damage, CollisionRecorder *recorder ) {
	// MATCH-PENDING: R17, the local `large` and the unbraced one-statement test are shown only by symbol
	// numbers (retail loads triangle[0]'s x first in the first middle, 0x58958E) and by the inline budget
	bool large = IsTriangleLarge( triangle, shape->GetWorldScale() );
	if ( !large ) {
		NiPoint3 center = ( *triangle[0] + *triangle[1] + *triangle[2] ) / 3.0f;
		center = TGModelUtils::LocalToWorldPoint( shape, center );
		return TestPoint( damage, &center, recorder );
	} else {
		// split the longest edge
		NiPoint3 *first[3] = { triangle[0], triangle[1], triangle[2] };
		NiPoint3 *second[3] = { triangle[0], triangle[1], triangle[2] };
		NiPoint3 middle;
		float edge01 = ( *triangle[1] - *triangle[0] ).SqrLength();
		float edge02 = ( *triangle[2] - *triangle[0] ).SqrLength();
		float edge12 = ( *triangle[2] - *triangle[1] ).SqrLength();
		if ( edge02 < edge01 ) {
			if ( edge12 < edge01 ) {
				middle = ( *triangle[1] + *triangle[0] ) / 2.0f;
				first[0] = &middle;
				second[1] = &middle;
			} else {
				middle = ( *triangle[2] + *triangle[1] ) / 2.0f;
				first[2] = &middle;
				second[1] = &middle;
			}
		} else {
			middle = ( *triangle[2] + *triangle[0] ) / 2.0f;
			first[2] = &middle;
			second[0] = &middle;
		}
		trianglesSplit++;
		if ( TestTriangle( shape, first, object, damage, recorder ) )
			return true;
		return TestTriangle( shape, second, object, damage, recorder ) ? true : false;
	}
}

/*
================
DamageCollisionTest::VirtualSlot02
================
*/
// FUNCTION: STBC 0x00589710
bool DamageCollisionTest::VirtualSlot02( DamageCollisionTest *other, CollisionRecorder *recorder ) {
	return false;
}
