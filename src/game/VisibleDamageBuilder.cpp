/*
===============================================================================

	VisibleDamageBuilder.cpp

	The per-shape data of a Damage.

===============================================================================
*/

#include <iostream>
#include "VisibleDamageBuilder.h"
#include "NiMath.h"
#include "NiTriShapeData.h"
#include "DamageMesh.h"
#include "DamagePolygonizer.h"
#include "NiAlphaProperty.h"
#include "NiMaterialProperty.h"
#include "NiMultiTextureProperty.h"
#include "NiTextureProperty.h"
#include "NiTextureModeProperty.h"
#include "NiVertexColorProperty.h"
#include "OBBNode.h"

#include <string.h>
#include "NiMain.h"
// retail's run registers NiFlipController (0x4BBC30)
#include "NiFlipController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004bb990 _$E462
// FUNCTION: STBC 0x004bb9b0 _$E461

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004bbc30 _$E436
// FUNCTION: STBC 0x004bbc40 _$E435

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004b83a0 _$E32
// FUNCTION: STBC 0x004b83b0 _$E29
// FUNCTION: STBC 0x004b83c0 _$E31
// FUNCTION: STBC 0x004b83d0 _$E30
// FUNCTION: STBC 0x004b83e0 _$E38
// FUNCTION: STBC 0x004b83f0 _$E35
// FUNCTION: STBC 0x004b8400 _$E37
// FUNCTION: STBC 0x004b8410 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004b9c60 _$E52
// FUNCTION: STBC 0x004b9c70 _$E51
// FUNCTION: STBC 0x004bae30 _$E56
// FUNCTION: STBC 0x004bae40 _$E55
// FUNCTION: STBC 0x004bae50 _$E60
// FUNCTION: STBC 0x004bae60 _$E59
// FUNCTION: STBC 0x004bae70 _$E64
// FUNCTION: STBC 0x004bae80 _$E63
// FUNCTION: STBC 0x004bae90 _$E68
// FUNCTION: STBC 0x004baea0 _$E67
// FUNCTION: STBC 0x004baeb0 _$E90
// FUNCTION: STBC 0x004baec0 _$E89
// FUNCTION: STBC 0x004bafe0 _$E103
// FUNCTION: STBC 0x004baff0 _$E102
// FUNCTION: STBC 0x004bb080 _$E107
// FUNCTION: STBC 0x004bb090 _$E106
// FUNCTION: STBC 0x004bb0a0 _$E111
// FUNCTION: STBC 0x004bb0b0 _$E110
// FUNCTION: STBC 0x004bb0c0 _$E118
// FUNCTION: STBC 0x004bb0d0 _$E117
// FUNCTION: STBC 0x004bb100 _$E122
// FUNCTION: STBC 0x004bb110 _$E121
// FUNCTION: STBC 0x004bb120 _$E128
// FUNCTION: STBC 0x004bb130 _$E127
// FUNCTION: STBC 0x004bb350 _$E133
// FUNCTION: STBC 0x004bb360 _$E132
// FUNCTION: STBC 0x004bb370 _$E137
// FUNCTION: STBC 0x004bb380 _$E136
// FUNCTION: STBC 0x004bbbd0 _$E196
// FUNCTION: STBC 0x004bbbe0 _$E195
// FUNCTION: STBC 0x004bbbf0 _$E209
// FUNCTION: STBC 0x004bbc00 _$E208
// FUNCTION: STBC 0x004bbc10 _$E219
// FUNCTION: STBC 0x004bbc20 _$E218
// FUNCTION: STBC 0x004bbc50 _$E184
// FUNCTION: STBC 0x004bbc60 _$E183
// FUNCTION: STBC 0x004bbc70 _$E214
// FUNCTION: STBC 0x004bbc80 _$E213
// FUNCTION: STBC 0x004bbc90 _$E179
// FUNCTION: STBC 0x004bbca0 _$E178
// FUNCTION: STBC 0x004bbcb0 _$E224
// FUNCTION: STBC 0x004bbcc0 _$E223
// FUNCTION: STBC 0x004bbcd0 _$E173
// FUNCTION: STBC 0x004bbce0 _$E172
// FUNCTION: STBC 0x004bbcf0 _$E269
// FUNCTION: STBC 0x004bbd00 _$E268

// DATA: STBC 0x00983bc4
SimpleFeatureCollector *MetaSurfacePolygonizer::meshes[3];

/*
================
MetaSurfacePolygonizer::Initialize
================
*/
// FUNCTION: STBC 0x004b35c0
void MetaSurfacePolygonizer::Initialize() {
	meshes[0] = new SimpleFeatureCollector( true, true, true );
	meshes[1] = new SimpleFeatureCollector( true, false, false );
	meshes[2] = new SimpleFeatureCollector( true, false, false );
}

/*
================
MetaSurfacePolygonizer::Shutdown
================
*/
// FUNCTION: STBC 0x004b36a0
void MetaSurfacePolygonizer::Shutdown() {
	delete meshes[0];
	meshes[0] = NULL;
	delete meshes[1];
	meshes[1] = NULL;
	delete meshes[2];
	meshes[2] = NULL;
}

/*
================
TriShapeInfo::TriShapeInfo

Copies the shape's triangles and marks in largeTriangles every triangle whose
longest edge is longer than twice the builder's damage resolution.
================
*/
// FUNCTION: STBC 0x004b3710
// PARKED: x87 order: the corners' indices are int locals (retail's xor/mov word loads), the count an unsigned short, and sqrt (not the sqrtf inline) with the limit unnamed give retail's inline verdicts (the first edge's NiPoint3 expanded, the other two constructed out of line) and frame; left: each SqrLength sums z and y before x where ours starts with another term, the sqrt compared through fld/fcompp where retail uses fcomp on the hoisted limit, and the triangle list's base/index order
TriShapeInfo::TriShapeInfo( NiTriShape *shape_, NiNode *model, float damageRes )
	: volumes( 2 ),
	  touchedTriangles( shape_->GetShapeData()->GetTriangleCount() ),
	  foldedTriangles( shape_->GetShapeData()->GetTriangleCount() ),
	  removedTriangles( shape_->GetShapeData()->GetTriangleCount() ),
	  cutTriangles( shape_->GetShapeData()->GetTriangleCount() ),
	  largeTriangles( shape_->GetShapeData()->GetTriangleCount() ),
	  removedVertices( shape_->GetShapeData()->GetVertexCount() ) {
	touchedTriangles.ClearAll();
	foldedTriangles.ClearAll();
	removedTriangles.ClearAll();
	cutTriangles.ClearAll();
	largeTriangles.ClearAll();
	removedVertices.ClearAll();
	shape = shape_;

	unsigned short triangleCount = shape_->GetShapeData()->GetTriangleCount();
	triList = new unsigned short[triangleCount * 3];
	memcpy( triList, shape_->GetTriList(), triangleCount * 3 * sizeof( unsigned short ) );

	NiPoint3 *vertices = shape_->GetShapeData()->GetVertices();
	for ( int i = 0; i < triangleCount; i++ ) {
		int index0 = triList[i * 3];
		int index1 = triList[i * 3 + 1];
		int index2 = triList[i * 3 + 2];
		float longest = ( vertices[index0] - vertices[index1] ).SqrLength();
		float edge = ( vertices[index1] - vertices[index2] ).SqrLength();
		if ( edge > longest ) {
			longest = edge;
		}
		edge = ( vertices[index2] - vertices[index0] ).SqrLength();
		if ( edge > longest ) {
			longest = edge;
		}
		if ( sqrt( longest ) > damageRes + damageRes ) {
			largeTriangles.Set( i );
		}
	}

	touchedList = new unsigned short[shape_->GetShapeData()->GetTriangleCount()];
	touchedCount = 0;
	flags = 0;
}

/*
================
TriShapeInfo::~TriShapeInfo
================
*/
// FUNCTION: STBC 0x004b3c00
TriShapeInfo::~TriShapeInfo() {
	delete [] triList;
	delete [] touchedList;
}

/*
================
TriShapeInfo::MoveTo

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b3d70
void TriShapeInfo::MoveTo( MetaSurfacePolygonizer *other, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax ) {
	other->model->AttachChild( shape, false );
	shape->SetTranslate( ( shape->GetWorldTranslate() - model->GetWorldTranslate() ) * model->GetWorldRotate()
						 * ( 1.0f / model->GetWorldScale() ) );
	float scale = shape->GetWorldScale() / model->GetWorldScale();
	if ( scale <= 0.0f ) {
		scale = -scale;
	}
	shape->SetScale( scale );
	shape->SetRotate( shape->GetWorldRotate().TransposeTimes( model->GetWorldRotate() ) );

	if ( baseShape != NULL ) {
		other->baseNode->AttachChild( baseShape, false );
	}
	if ( insideShape != NULL ) {
		other->insideNode->AttachChild( insideShape, false );
	}
	if ( damageShape != NULL ) {
		other->damageNode->AttachChild( damageShape, false );
	}
	if ( holeShape != NULL ) {
		other->holeNode->AttachChild( holeShape, false );
	}

	NiTListIterator pos = volumes.GetHeadPos();
	while ( pos != NULL ) {
		MetaVolume *volume = volumes.Get( pos );
		NiTListIterator next = volumes.GetNextPos( pos );
		if ( volume->GetBoxMax().x < boxMin->x || volume->GetBoxMax().y < boxMin->y || volume->GetBoxMax().z < boxMin->z
		  || volume->GetBoxMin().x > boxMax->x || volume->GetBoxMin().y > boxMax->y || volume->GetBoxMin().z > boxMax->z ) {
			volumes.RemovePos( pos );
		}
		pos = next;
	}
	flags |= 1;
}

/*
================
TriShapeInfo::CopyTo

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b3fe0
// DRAFT: register allocation: retail keeps this in EBP and the new piece in EBX (swapped here) and saves EDI only after the piece is built
TriShapeInfo *TriShapeInfo::CopyTo( MetaSurfacePolygonizer *other, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax ) {
	NiPointer<NiTriShape> copy = (NiTriShape *)shape->Clone();
	other->model->AttachChild( copy, false );
	TriShapeInfo *piece = new TriShapeInfo( copy, NULL, 0.0f );

	memcpy( piece->triList, triList, copy->GetShapeData()->GetTriangleCount() * 3 * sizeof( unsigned short ) );
	if ( touchedCount > 0 ) {
		memcpy( piece->touchedList, touchedList, touchedCount * sizeof( unsigned short ) );
		piece->touchedCount = touchedCount;
	}
	memcpy( piece->touchedTriangles.bits, touchedTriangles.bits, touchedTriangles.GetByteCount() );
	memcpy( piece->foldedTriangles.bits, foldedTriangles.bits, foldedTriangles.GetByteCount() );
	memcpy( piece->removedTriangles.bits, removedTriangles.bits, removedTriangles.GetByteCount() );
	memcpy( piece->cutTriangles.bits, cutTriangles.bits, cutTriangles.GetByteCount() );
	memcpy( piece->largeTriangles.bits, largeTriangles.bits, largeTriangles.GetByteCount() );
	memcpy( piece->removedVertices.bits, removedVertices.bits, removedVertices.GetByteCount() );

	NiTListIterator pos = volumes.GetHeadPos();
	while ( pos != NULL ) {
		MetaVolume *volume = volumes.GetNext( pos );
		if ( volume->GetBoxMax().x > boxMin->x && volume->GetBoxMax().y > boxMin->y && volume->GetBoxMax().z > boxMin->z
		  && volume->GetBoxMin().x < boxMax->x && volume->GetBoxMin().y < boxMax->y && volume->GetBoxMin().z < boxMax->z ) {
			piece->volumes.AddTail( volume );
		}
	}
	piece->unknown20 = unknown20;
	piece->unknown24 = unknown24;
	piece->unknown28 = unknown28;
	piece->unknown2C = unknown2C;
	piece->unknown30 = unknown30;
	piece->unknown34 = unknown34;
	piece->flags |= 1;
	return piece;
}

/*
================
TriShapeInfo::FoldTriangle

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b4380
void TriShapeInfo::FoldTriangle( unsigned short triangle ) {
	NiTriShapeData *data = shape->GetShapeData();
	if ( data->GetRefCount() > 1 ) {
		unsigned short vertexCount = data->GetVertexCount();
		NiPoint3 *vertices = new NiPoint3[vertexCount];
		memcpy( vertices, data->GetVertices(), vertexCount * sizeof( NiPoint3 ) );
		NiPoint3 *normals = NULL;
		if ( data->GetNormals() != NULL ) {
			normals = new NiPoint3[vertexCount];
			memcpy( normals, data->GetNormals(), vertexCount * sizeof( NiPoint3 ) );
		}
		NiColorA *colors = NULL;
		if ( data->GetColors() != NULL ) {
			colors = new NiColorA[vertexCount];
			memcpy( colors, data->GetColors(), vertexCount * sizeof( NiColorA ) );
		}
		NiPoint2 *textures = NULL;
		if ( data->GetTextures() != NULL ) {
			textures = new NiPoint2[vertexCount];
			memcpy( textures, data->GetTextures(), vertexCount * sizeof( NiPoint2 ) );
		}
		unsigned short length = data->GetTriListLength();
		unsigned short *corners = new unsigned short[length];
		memcpy( corners, data->GetTriList(), length * sizeof( unsigned short ) );
		shape->SetModelData( new NiTriShapeData( vertexCount, vertices, normals, colors, textures, length / 3, corners ) );
	}
	unsigned short *shapeTriList = shape->GetTriList();
	shapeTriList[triangle * 3 + 1] = shapeTriList[triangle * 3];
	shapeTriList[triangle * 3 + 2] = shapeTriList[triangle * 3];
	foldedTriangles.Set( triangle );
}

/*
================
TriShapeInfo::RemoveTouched

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b45e0
void TriShapeInfo::RemoveTouched( unsigned short triangle ) {
	if ( touchedTriangles.Clear( triangle ) ) {
		for ( int i = 0; i < touchedCount; i++ ) {
			if ( touchedList[i] == triangle ) {
				touchedList[i] = touchedList[touchedCount - 1];
				touchedCount--;
				i = touchedCount;
			}
		}
	}
}

/*
================
TriShapeInfo::RemoveTriangle

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b4660
void TriShapeInfo::RemoveTriangle( unsigned short triangle ) {
	if ( !removedTriangles.TestAndSet( triangle ) ) {
		RemoveTouched( triangle );
		if ( !foldedTriangles.IsSet( triangle ) ) {
			FoldTriangle( triangle );
		}
	}
}

/*
================
MetaSurfacePolygonizer::MetaSurfacePolygonizer
================
*/
// FUNCTION: STBC 0x004b46d0
MetaSurfacePolygonizer::MetaSurfacePolygonizer() : pieces( 2 ) {
	damageLevel = 0.8f;
	scorchLevel = 0.5f;
	unknown14 = 0.1f;
	damageRes = NI_INFINITY;
	needsRefresh = false;
	damageGeometryEnabled = false;
	generateHoleGeometry = false;
}

/*
================
MetaSurfacePolygonizer::~MetaSurfacePolygonizer
================
*/
// FUNCTION: STBC 0x004b4730
MetaSurfacePolygonizer::~MetaSurfacePolygonizer() {
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		delete pieces.GetNext( pos );
	}
}

/*
================
MetaSurfacePolygonizer::Preprocess

The name is DamageTool.exe's: its Preprocess (0x40D5D0, called from the
same Damage slot) compares the two corners, finds the shape's data
(GetTrisShapeInfo) and hands back the triangle's other two corners; this
build adds the cached piece.
================
*/
// FUNCTION: STBC 0x004b48c0
// PARKED: addressing order: retail addresses the corners as [triList + index], this build as [index + triList]; int and unsigned indices, 3 * t, a corner pointer and an accessor tried
bool MetaSurfacePolygonizer::Preprocess( NiTriShape *shape, int triangle, const unsigned short *corner, unsigned short *corner1,
										  unsigned short *corner2, TriShapeInfo **piece ) {
	if ( *corner == *corner1 ) {
		TriShapeInfo *found = *piece;
		if ( found == NULL ) {
			found = GetTrisShapeInfo( shape );
			*piece = found;
			if ( found == NULL ) {
				return false;
			}
		}
		if ( found->IsTriangleTouched( triangle ) ) {
			*corner1 = found->triList[triangle * 3 + 1];
			*corner2 = found->triList[triangle * 3 + 2];
			return true;
		}
	}
	return false;
}

/*
================
MetaSurfacePolygonizer::GetRemovedTriangles

(name invented, as Damage's slot 3, which forwards here)
================
*/
// FUNCTION: STBC 0x004b4940
DamageBitArray *MetaSurfacePolygonizer::GetRemovedTriangles( NiTriShape *shape ) {
	TriShapeInfo *piece = GetTrisShapeInfo( shape );
	if ( piece != NULL ) {
		return &piece->removedTriangles;
	}
	return NULL;
}

/*
================
MetaSurfacePolygonizer::GetRemovedVertices

(name invented, as Damage's slot 4, which forwards here)
================
*/
// FUNCTION: STBC 0x004b4960
DamageBitArray *MetaSurfacePolygonizer::GetRemovedVertices( NiTriShape *shape ) {
	TriShapeInfo *piece = GetTrisShapeInfo( shape );
	if ( piece != NULL ) {
		return &piece->removedVertices;
	}
	return NULL;
}

/*
================
MetaSurfacePolygonizer::GetTriList
================
*/
// FUNCTION: STBC 0x004b4980
unsigned short *MetaSurfacePolygonizer::GetTriList( NiTriShape *shape ) {
	TriShapeInfo *piece = GetTrisShapeInfo( shape );
	if ( piece != NULL ) {
		return piece->triList;
	}
	return shape->GetTriList();
}

/*
================
MetaSurfacePolygonizer::PointInHole

Each volume adds strength * ( 1 - d^2 / r^2 )^2 within its radius.
================
*/
// FUNCTION: STBC 0x004b49b0
bool MetaSurfacePolygonizer::PointInHole( TriShapeInfo *piece, const NiPoint3 *point ) {
	NiAVObject *object = piece->shape;
	NiPoint3 world = object->GetWorldRotate() * ( object->GetWorldScale() * *point ) + object->GetWorldTranslate();
	float scale = model->GetWorldScale();
	NiPoint3 local = ( 1.0f / scale ) * ( ( world - model->GetWorldTranslate() ) * model->GetWorldRotate() );
	float total = 0.0f;
	NiTListIterator pos = piece->volumes.GetHeadPos();
	while ( pos ) {
		MetaVolume *volume = piece->volumes.GetNext( pos );
		float distance = ( local - volume->GetCenter() ).SqrLength();
		float strength;
		if ( distance < volume->radiusSquared ) {
			float falloff = 1.0f - distance / volume->radiusSquared;
			strength = falloff * volume->strength * falloff;
		} else {
			strength = 0.0f;
		}
		total += strength;
	}
	return total > damageLevel;
}

/*
================
MetaSurfacePolygonizer::SetDamageGeometryEnabled

Named after DamageableObject's setting that Damage passes it.
================
*/
// FUNCTION: STBC 0x004b4b20
void MetaSurfacePolygonizer::SetDamageGeometryEnabled( bool enable ) {
	if ( enable == true && model != NULL ) {
		damageGeometryEnabled = true;
	} else {
		damageGeometryEnabled = false;
	}
}

/*
================
MetaSurfacePolygonizer::AddVolume

The volume's sphere is taken into world space and tested against the
model's OBBForest, which lists the triangles it touches shape by shape.
================
*/
// FUNCTION: STBC 0x004b4b40
// PARKED: complete; x87 operand order of the translation sum's x term (retail loads the translation's x first; c2keys: one more frame symbol between the centre's sum and center * scale, e.g. an inline radiusSquared accessor's this) and inline budget (retail calls DecRefCount out of line in the delete loop: one more top-level site after it)
void MetaSurfacePolygonizer::AddVolume( MetaVolume *volume ) {
	NiTArray<TriCollection *> lists( 1, 1 );
	NiPoint3 center = ( volume->GetBoxMin() + volume->GetBoxMax() ) * 0.5f;
	float radiusSquared = volume->radiusSquared;
	NiPoint3 worldCenter = model->GetWorldRotate() * ( center * model->GetWorldScale() ) + model->GetWorldTranslate();
	float worldRadius = sqrtf( radiusSquared ) * model->GetWorldScale();
	obbModel->FindSphereIntersections( worldCenter, worldRadius, lists );
	needsRefresh = needsRefresh || lists.GetSize() > 0;

	for ( unsigned int i = 0; i < lists.GetSize(); i++ ) {
		TriCollection *list = lists.GetAt( i );
		TriShapeInfo *piece = GetTrisShapeInfo( list->shape );
		if ( piece != NULL ) {
			piece->volumes.AddTail( volume );
			piece->flags |= 1;
			for ( unsigned int j = 0; j < list->count; j++ ) {
				unsigned short triangle = list->triangles[j];
				if ( !piece->IsTriangleTouched( triangle ) && !piece->removedTriangles.IsSet( triangle ) ) {
					piece->touchedTriangles.Set( triangle );
					piece->touchedList[piece->touchedCount++] = triangle;
				}
			}
		}
	}

	for ( unsigned int k = 0; k < lists.GetSize(); k++ ) {
		TriCollection *list = lists.GetAt( k );
		delete list;
	}
}

/*
================
MetaSurfacePolygonizer::Refresh

Rebuilds the damage of every piece a volume has touched since the last
build (bit 0 of its flags), then updates the model. Each touched
triangle's corners are weighed by the piece's volumes; the triangles
and the weights go to ProcessMesh, which cuts the damage out of the
shape. Without force, nothing happens until a volume has touched the
model. The name is DamageTool.exe's: its Refresh (0x40DE40) is the one
caller of ProcessMesh and CollectFeatures, as this is; this build adds force.
================
*/
// FUNCTION: STBC 0x004b4e50
// DRAFT: register allocation: retail keeps this in ESI and the piece list in EDI (this build the reverse), the volume cursor in EDX, and its frame is 4 bytes smaller
void MetaSurfacePolygonizer::Refresh( bool force ) {
	if ( !damageGeometryEnabled || ( !force && !needsRefresh ) ) {
		return;
	}
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		TriShapeInfo *piece = pieces.GetNext( pos );
		if ( !( piece->flags & 1 ) ) {
			continue;
		}
		meshes[0]->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
		meshes[0]->SetBaseTriBuffer( 0, NULL );
		meshes[1]->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
		meshes[1]->SetBaseTriBuffer( 0, NULL );
		if ( generateHoleGeometry ) {
			meshes[2]->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
			meshes[2]->SetBaseTriBuffer( 0, NULL );
		}
		unsigned short triangleCount = piece->touchedCount;
		NiTriShape *shape = piece->shape;
		if ( piece->volumes.GetSize() > 0 ) {
			// the piece's volumes in an array
			// DATA: STBC 0x00983bd0 _?volumeArray@?BA@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4PAPAVMetaVolume@@A
			static MetaVolume **volumeArray;
			// DATA: STBC 0x00983bd4 _?volumeCapacity@?BA@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4IA
			static unsigned int volumeCapacity;
			int volumeCount = 0;
			if ( volumeCapacity < piece->volumes.GetSize() ) {
				delete [] volumeArray;
				volumeArray = new MetaVolume *[piece->volumes.GetSize()];
				volumeCapacity = piece->volumes.GetSize();
			}
			MetaVolume **volume = volumeArray;
			NiTListIterator volumePos = piece->volumes.GetHeadPos();
			while ( volumePos ) {
				*volume = piece->volumes.GetNext( volumePos );
				volumeCount++;
				volume++;
			}

			NiTriShapeData *data = shape->GetShapeData();
			NiPoint2 *textures = data->GetTextures();
			NiPoint3 *vertices = data->GetVertices();
			NiPoint3 *normals = data->GetNormals();

			// per vertex: its weight, three vertex indices (0xFFFF for
			// none) and whether it is weighed yet
			// DATA: STBC 0x00983bd8 _?vertexBuffer@?BF@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4PAEA
			static unsigned char *vertexBuffer;
			// DATA: STBC 0x00983bdc _?vertexCapacity@?BF@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4HA
			static int vertexCapacity;
			unsigned short vertexCount = piece->shape->GetShapeData()->GetVertexCount();
			if ( vertexCapacity < vertexCount ) {
				delete [] vertexBuffer;
				vertexBuffer = new unsigned char[vertexCount * 11];
				vertexCapacity = vertexCount;
			}
			float *weights = (float *)vertexBuffer;
			unsigned short *remap0 = (unsigned short *)( weights + vertexCount );
			memset( remap0, 0xFF, vertexCount * 3 * sizeof( unsigned short ) );
			unsigned short *remap1 = remap0 + vertexCount;
			unsigned short *remap2 = remap1 + vertexCount;
			bool *weighed = (bool *)( vertexBuffer + vertexCount * 3 * sizeof( unsigned short ) + vertexCount * sizeof( float ) );
			memset( weighed, 0, vertexCount );

			// per touched triangle: whether it is large (largeTriangles) and
			// whether the polygonizer's grid cuts it (cutTriangles), its
			// corners and the flags ProcessMesh gives it
			// DATA: STBC 0x00983b60 _?largeTriangles@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4UDamageBitArray@@A
			static DamageBitArray largeTriangles;
			// DATA: STBC 0x00983b90 _?gridTriangles@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4UDamageBitArray@@A
			static DamageBitArray gridTriangles;
			// DATA: STBC 0x00983be0 _?triangleBuffer@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4PAGA
			static unsigned short *triangleBuffer;
			// DATA: STBC 0x00983ba0 _?triangleCapacity@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4IA
			static unsigned int triangleCapacity;
			if ( triangleCount > triangleCapacity ) {
				delete [] triangleBuffer;
				triangleBuffer = new unsigned short[triangleCount * 4];
				triangleCapacity = triangleCount;
				largeTriangles.SetSize( triangleCount );
				gridTriangles.SetSize( triangleCount );
			}
			unsigned short *triangles = triangleBuffer;
			unsigned short *triangleFlags = triangleBuffer + triangleCount * 3;
			memset( triangleFlags, 0, triangleCount * sizeof( unsigned short ) );
			largeTriangles.ClearAll();
			gridTriangles.ClearAll();

			for ( unsigned short i = 0; i < triangleCount; i++ ) {
				unsigned short triangle = piece->touchedList[i];
				if ( !piece->foldedTriangles.IsSet( triangle ) ) {
					piece->FoldTriangle( triangle );
				}
				if ( piece->cutTriangles.IsSet( triangle ) ) {
					gridTriangles.Set( i );
					if ( piece->largeTriangles.IsSet( triangle ) ) {
						largeTriangles.Set( i );
						for ( unsigned short k = 0; k < 3; k++ ) {
							triangles[i * 3 + k] = piece->triList[triangle * 3 + k];
						}
					} else {
						for ( unsigned short k = 0; k < 3; k++ ) {
							unsigned short corner = piece->triList[triangle * 3 + k];
							if ( !weighed[corner] ) {
								if ( piece->removedVertices.IsSet( corner ) ) {
									weights[corner] = damageLevel * 1.1f;
								} else {
									weights[corner] = MetaVolume::SumStrengths( vertices[corner], volumeArray, volumeCount );
								}
								weighed[corner] = true;
							}
							triangles[i * 3 + k] = corner;
						}
					}
				} else {
					if ( piece->largeTriangles.IsSet( triangle ) ) {
						largeTriangles.Set( i );
					}
					for ( unsigned short k = 0; k < 3; k++ ) {
						unsigned short corner = piece->triList[triangle * 3 + k];
						if ( !weighed[corner] ) {
							weights[corner] = MetaVolume::SumStrengths( vertices[corner], volumeArray, volumeCount );
							weighed[corner] = true;
						}
						triangles[i * 3 + k] = corner;
					}
				}
			}
			ProcessMesh( remap0, remap1, remap2, &gridTriangles, &largeTriangles, triangleCount, triangles, triangleFlags, weights, vertices,
						   textures, normals, volumeCount, volumeArray, true );
		}
		CollectFeatures( piece );
		piece->flags &= ~1;
	}
	model->Update( 0.0f );
	needsRefresh = false;
}
// The exit-time destructors of the two static bit arrays.
// FUNCTION: STBC 0x004b5620 _$E444
// FUNCTION: STBC 0x004b5630 _$E443

/*
================
MetaSurfacePolygonizer::CollectFeatures

Replaces the piece's damage shapes with ones built from the shared meshes:
meshes[0] under baseNode and, unless generateHoleGeometry, its back faces with the
texture coordinates scaled by 5 under insideNode; meshes[1] under damageNode,
two-sided unless generateHoleGeometry; meshes[2], with generateHoleGeometry, under holeNode.
A mesh left empty takes its shape away.
================
*/
// FUNCTION: STBC 0x004b5640
void MetaSurfacePolygonizer::CollectFeatures( TriShapeInfo *piece ) {
	if ( piece->baseShape != NULL && piece->baseShape->GetParent() != NULL ) {
		piece->baseShape->GetParent()->DetachChild( piece->baseShape );
	}
	if ( piece->insideShape != NULL && piece->insideShape->GetParent() != NULL ) {
		piece->insideShape->GetParent()->DetachChild( piece->insideShape );
	}
	if ( meshes[0]->GetVertexCount() > 0 ) {
		int vertexCount = meshes[0]->GetVertexCount();
		int triangleCount = meshes[0]->GetTriangleCount();
		NiPoint3 *vertices = new NiPoint3[vertexCount];
		NiPoint2 *textures = new NiPoint2[vertexCount];
		NiPoint3 *normals = new NiPoint3[vertexCount];
		NiColorA *colors = new NiColorA[vertexCount];
		meshes[0]->CollectVerts( vertices, textures, normals, colors );
		unsigned short *triList = new unsigned short[triangleCount * 3];
		meshes[0]->CollectTris( triList );
		piece->baseShape = new NiTriShape( vertexCount, vertices, normals, colors, textures, triangleCount, triList );
		baseNode->AttachChild( piece->baseShape, true );
		CopyTextureState( piece->baseShape, piece->shape );
		piece->baseShape->UpdateEffects();
		if ( !generateHoleGeometry ) {
			NiPoint3 *backVertices = new NiPoint3[vertexCount];
			memcpy( backVertices, vertices, vertexCount * sizeof( NiPoint3 ) );
			NiPoint2 *backTextures = new NiPoint2[vertexCount];
			memcpy( backTextures, textures, vertexCount * sizeof( NiPoint2 ) );
			unsigned short *backTriList = new unsigned short[triangleCount * 3];
			memcpy( backTriList, triList, triangleCount * 3 * sizeof( unsigned short ) );
			int i;
			for ( i = 0; i < vertexCount; i++ ) {
				backTextures[i] *= 5.0f;
			}
			for ( i = 0; i < triangleCount; i++ ) {
				unsigned short corner = backTriList[i * 3 + 1];
				backTriList[i * 3 + 1] = backTriList[i * 3 + 2];
				backTriList[i * 3 + 2] = corner;
			}
			piece->insideShape = new NiTriShape( vertexCount, backVertices, NULL, NULL, backTextures, triangleCount, backTriList );
			insideNode->AttachChild( piece->insideShape, true );
			piece->insideShape->UpdateProperties();
			piece->insideShape->UpdateEffects();
		}
	} else {
		piece->baseShape = NULL;
		piece->insideShape = NULL;
	}

	if ( piece->damageShape != NULL && piece->damageShape->GetParent() != NULL ) {
		piece->damageShape->GetParent()->DetachChild( piece->damageShape );
	}
	if ( meshes[1]->GetVertexCount() > 0 ) {
		int damageCount = meshes[1]->GetVertexCount();
		int triangleCount = meshes[1]->GetTriangleCount();
		NiPoint3 *vertices = new NiPoint3[damageCount];
		NiPoint2 *textures = new NiPoint2[damageCount];
		if ( !generateHoleGeometry ) {
			unsigned short *triList = new unsigned short[triangleCount * 6];
			meshes[1]->CollectVerts( vertices, textures, NULL, NULL );
			meshes[1]->CollectTris( triList );
			for ( int i = 0; i < triangleCount; i++ ) {
				triList[( triangleCount + i ) * 3] = triList[i * 3];
				triList[( triangleCount + i ) * 3 + 1] = triList[i * 3 + 2];
				triList[( triangleCount + i ) * 3 + 2] = triList[i * 3 + 1];
			}
			piece->damageShape = new NiTriShape( damageCount, vertices, NULL, NULL, textures, triangleCount * 2, triList );
		} else {
			unsigned short *triList = new unsigned short[triangleCount * 3];
			meshes[1]->CollectVerts( vertices, textures, NULL, NULL );
			meshes[1]->CollectTris( triList );
			piece->damageShape = new NiTriShape( damageCount, vertices, NULL, NULL, textures, triangleCount, triList );
		}
		damageNode->AttachChild( piece->damageShape, true );
		piece->damageShape->UpdateProperties();
		piece->damageShape->UpdateEffects();
		meshes[1]->Reset();
	} else {
		piece->damageShape = NULL;
	}

	if ( piece->holeShape != NULL && piece->holeShape->GetParent() != NULL ) {
		piece->holeShape->GetParent()->DetachChild( piece->holeShape );
	}
	if ( generateHoleGeometry && meshes[2]->GetVertexCount() > 0 ) {
		int holeCount = meshes[2]->GetVertexCount();
		int triangleCount = meshes[2]->GetTriangleCount();
		NiPoint3 *vertices = new NiPoint3[holeCount];
		NiPoint2 *textures = new NiPoint2[holeCount];
		unsigned short *triList = new unsigned short[triangleCount * 3];
		meshes[2]->CollectVerts( vertices, textures, NULL, NULL );
		meshes[2]->CollectTris( triList );
		piece->holeShape = new NiTriShape( holeCount, vertices, NULL, NULL, textures, triangleCount, triList );
		holeNode->AttachChild( piece->holeShape, true );
		piece->holeShape->UpdateProperties();
		meshes[2]->Reset();
	} else {
		piece->holeShape = NULL;
	}
}

/*
================
MetaSurfacePolygonizer::SubdivideTri

A large triangle is cut into a grid of steps x steps small ones (steps the
power of two at most its longest edge over damageRes), each sample weighed
by the volumes, or with inGrid only where the polygonizer's grid is set
(the others count as whole); the small triangles then go through
ProcessTri. False, with nothing built, when the triangle is under two
steps long or every sample falls in one class. The name is DamageTool.exe's:
its SubdivideTri (0x40F0C0, eleven parameters) is ProcessMesh's one callee
of this shape, as this is.
================
*/
// FUNCTION: STBC 0x004b5ed0
// DRAFT: inline budget: with the texture steps as += (retail adds into the texture's own slots, no NiPoint2 temporary) retail's whole call set is an own cost 24-40 tuples above this source (c2trace --whatif: [60.1] NiPoint3 ctor and the second EdgeMap ctor expand, the last ~NiTMap does not); no evidence-backed spelling of that size found yet
bool MetaSurfacePolygonizer::SubdivideTri( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2, bool inGrid,
										  const unsigned short *triangle, unsigned short *flags, const NiPoint3 *vertices, const NiPoint2 *textures,
										  const NiPoint3 *normals, unsigned int volumeCount, MetaVolume **volumes ) {
	int corner0 = triangle[0];
	int corner1 = triangle[1];
	int corner2 = triangle[2];
	const NiPoint3 &vertex0 = vertices[corner0];
	const NiPoint3 &vertex1 = vertices[corner1];
	const NiPoint3 &vertex2 = vertices[corner2];
	NiPoint3 normal0;
	NiPoint3 normal1;
	NiPoint3 normal2;
	if ( normals != NULL ) {
		normal0 = normals[corner0];
		normal1 = normals[corner1];
		normal2 = normals[corner2];
	} else {
		normal0 = NiPoint3::UNIT_X;
		normal1 = NiPoint3::UNIT_X;
		normal2 = NiPoint3::UNIT_X;
	}
	NiPoint2 texture0;
	NiPoint2 texture1;
	NiPoint2 texture2;
	if ( textures != NULL ) {
		texture0 = textures[corner0];
		texture1 = textures[corner1];
		texture2 = textures[corner2];
	} else {
		texture0 = NiPoint2::ZERO;
		texture1 = NiPoint2::ZERO;
		texture2 = NiPoint2::ZERO;
	}
	float longest = ( vertex0 - vertex1 ).SqrLength();
	float edge = ( vertex1 - vertex2 ).SqrLength();
	if ( edge > longest ) {
		longest = edge;
	}
	edge = ( vertex2 - vertex0 ).SqrLength();
	if ( edge > longest ) {
		longest = edge;
	}
	if ( sqrtf( longest ) < damageRes + damageRes ) {
		return false;
	}
	int count = (int)( sqrtf( longest ) / damageRes );
	int bits = 0;
	while ( count != 0 ) {
		count /= 2;
		bits++;
	}
	int steps = 1 << ( bits - 1 );
	unsigned int sampleCount = ( ( steps + 1 ) * ( steps + 1 ) + 1 + steps ) / 2;

	// DATA: STBC 0x00983be4 _?sampleWeights@?BH@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4PAMA
	static float *sampleWeights;
	// DATA: STBC 0x00983be8 _?sampleWeightCapacity@?BH@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4HA
	static int sampleWeightCapacity;
	if ( sampleWeightCapacity < (int)sampleCount ) {
		delete [] sampleWeights;
		sampleWeights = new float[sampleCount];
		sampleWeightCapacity = sampleCount;
	}
	float *weights = sampleWeights;
	memset( weights, 0, sampleCount * sizeof( float ) );
	int triangleCount = steps * steps;
	// DATA: STBC 0x00983bec _?sampleTriangles@?BK@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4PAGA
	static unsigned short *sampleTriangles;
	// DATA: STBC 0x00983bf0 _?sampleTriangleCapacity@?BK@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4HA
	static int sampleTriangleCapacity;
	if ( sampleTriangleCapacity < triangleCount ) {
		delete [] sampleTriangles;
		sampleTriangles = new unsigned short[triangleCount * 4];
		sampleTriangleCapacity = triangleCount;
	}
	unsigned short *sampleTriangle = sampleTriangles;
	// per sample: its point, texture coordinates and normal, three
	// remaps, and its class (1 none, 2 below scorchLevel, 4 below damageLevel,
	// 8 whole)
	// DATA: STBC 0x00983bf4 _?sampleBuffer@?BN@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4PAEA
	static unsigned char *sampleBuffer;
	// DATA: STBC 0x00983bf8 _?sampleCapacity@?BN@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4HA
	static int sampleCapacity;
	// DATA: STBC 0x00983bfc _?sampleClasses@?BN@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBG0PBVNiPoint3@@PBVNiPoint2@@3IPAPAVMetaVolume@@@Z@4PAEA
	static unsigned char *sampleClasses;
	if ( sampleCapacity < (int)sampleCount ) {
		delete [] sampleBuffer;
		sampleBuffer = new unsigned char[sampleCount * 38];
		sampleCapacity = sampleCount;
		delete [] sampleClasses;
		sampleClasses = new unsigned char[sampleCount];
	}
	NiPoint3 *points = (NiPoint3 *)sampleBuffer;
	NiPoint2 *sampleTextures = (NiPoint2 *)( sampleBuffer + sampleCount * sizeof( NiPoint3 ) );
	NiPoint3 *sampleNormals = (NiPoint3 *)( sampleBuffer + sampleCount * ( sizeof( NiPoint3 ) + sizeof( NiPoint2 ) ) );
	unsigned char *classes = sampleClasses;

	float stepCount = (float)steps;
	NiPoint3 stepU = ( vertex1 - vertex0 ) / stepCount;
	NiPoint3 stepV = ( vertex2 - vertex0 ) / stepCount;
	NiPoint2 textureStepU = ( texture1 - texture0 ) / stepCount;
	NiPoint2 textureStepV = ( texture2 - texture0 ) / stepCount;
	*flags = 1;
	NiPoint3 normalStepU = ( normal1 - normal0 ) / stepCount;
	NiPoint3 normalStepV = ( normal2 - normal0 ) / stepCount;
	int sample = 0;
	int i;
	if ( !inGrid ) {
		for ( i = 0; i < steps + 1; i++ ) {
			NiPoint3 point = stepV * (float)i + vertex0;
			NiPoint2 texture = textureStepV * (float)i + texture0;
			NiPoint3 normal = normalStepV * (float)i + normal0;
			for ( int j = 0; j < steps + 1 - i; j++, sample++ ) {
				weights[sample] = MetaVolume::SumStrengths( point, volumes, volumeCount );
				points[sample] = point;
				point += stepU;
				sampleTextures[sample] = texture;
				texture += textureStepU;
				sampleNormals[sample] = normal;
				normal += normalStepU;
				if ( weights[sample] > 0.0f ) {
					if ( weights[sample] < scorchLevel ) {
						classes[sample] = 2;
					} else if ( weights[sample] < damageLevel ) {
						classes[sample] = 4;
					} else {
						classes[sample] = 8;
					}
				} else {
					classes[sample] = 1;
				}
				*flags |= classes[sample];
			}
		}
		if ( *flags == 1 ) {
			return false;
		}
		if ( *flags == 4 || *flags == 8 || *flags == 2 ) {
			return false;
		}
	} else {
		NiPoint3 cell = ( vertex0 - grid->GetOrigin() ) / grid->GetCellSize();
		NiPoint3 cellStepU = stepU / grid->GetCellSize();
		NiPoint3 cellStepV = stepV / grid->GetCellSize();
		for ( i = 0; i < steps + 1; i++ ) {
			NiPoint3 point = stepV * (float)i + vertex0;
			NiPoint2 texture = textureStepV * (float)i + texture0;
			NiPoint3 normal = normalStepV * (float)i + normal0;
			NiPoint3 cellPoint = cellStepV * (float)i + cell;
			for ( int j = 0; j < steps + 1 - i; j++, sample++ ) {
				if ( !grid->IsSet( (unsigned short)cellPoint.x, (unsigned short)cellPoint.y, (unsigned short)cellPoint.z ) ) {
					weights[sample] = damageLevel * 1.1f;
					*flags |= 8;
					classes[sample] = 8;
				} else {
					float weight = MetaVolume::SumStrengths( point, volumes, volumeCount );
					weights[sample] = weight;
					if ( weight > 0.0f ) {
						if ( weight < scorchLevel ) {
							classes[sample] = 2;
						} else if ( weight < damageLevel ) {
							classes[sample] = 4;
						} else {
							classes[sample] = 8;
						}
					} else {
						classes[sample] = 1;
					}
					*flags |= classes[sample];
				}
				points[sample] = point;
				point += stepU;
				sampleTextures[sample] = texture;
				texture += textureStepU;
				sampleNormals[sample] = normal;
				normal += normalStepU;
				cellPoint += cellStepU;
			}
		}
	}

	// the small triangles, row by row
	int corner = 0;
	int index = 0;
	int rowLength = steps + 1;
	for ( i = 0; i < steps + 1; i++, rowLength-- ) {
		for ( int j = 0; j < rowLength; j++, index++ ) {
			if ( i < steps && j < rowLength - 1 ) {
				sampleTriangle[corner++] = index;
				sampleTriangle[corner++] = index + 1;
				sampleTriangle[corner++] = index + rowLength;
				if ( j < rowLength - 2 ) {
					sampleTriangle[corner++] = index + 1;
					sampleTriangle[corner++] = index + 1 + rowLength;
					sampleTriangle[corner++] = index + rowLength;
				}
			}
		}
	}

	unsigned short *sampleRemap0 = (unsigned short *)( sampleBuffer + sampleCount * ( sizeof( NiPoint3 ) * 2 + sizeof( NiPoint2 ) ) );
	memset( sampleRemap0, 0xFF, sampleCount * 3 * sizeof( unsigned short ) );
	unsigned short *sampleRemap1 = sampleRemap0 + sampleCount;
	unsigned short *sampleRemap2 = sampleRemap1 + sampleCount;
	sampleRemap0[0] = remap0[triangle[0]];
	sampleRemap1[0] = remap1[triangle[0]];
	sampleRemap2[0] = remap2[triangle[0]];
	sampleRemap0[sampleCount - 1] = remap0[triangle[2]];
	sampleRemap1[sampleCount - 1] = remap1[triangle[2]];
	sampleRemap2[sampleCount - 1] = remap2[triangle[2]];
	// BUG: the second corner's sample is the row's last, steps, not steps - 1
	sampleRemap0[steps - 1] = remap0[triangle[1]];
	sampleRemap1[steps - 1] = remap1[triangle[1]];
	sampleRemap2[steps - 1] = remap2[triangle[1]];

	EdgeMap edges0;
	EdgeMap edges1;
	EdgeMap edges2;
	for ( unsigned short t = 0; t < triangleCount; t++, sampleTriangle += 3 ) {
		ProcessTri( sampleRemap0, sampleRemap1, sampleRemap2, &edges0, &edges1, &edges2, sampleTriangle, weights, points,
					   sampleTextures, sampleNormals );
	}
	return true;
}

/*
================
The cutting tables

A triangle's six points: corner k at 2k, the point where the edge from
corner k to corner k + 1 crosses the threshold at 2k + 1. Indexed by the
bits of the corners below the threshold: which edges cross it, and the up
to two triangles that cover the part below it (0xFFFF after the last).
The complement's entry covers the part above.
================
*/
// DATA: STBC 0x0088c620
static const unsigned char edgeCrossings[8][3] = {
	{ 0, 0, 0 },
	{ 1, 0, 1 },
	{ 1, 1, 0 },
	{ 0, 1, 1 },
	{ 0, 1, 1 },
	{ 1, 1, 0 },
	{ 1, 0, 1 },
	{ 0, 0, 0 }
};
// DATA: STBC 0x0088c638
static const short cutTriangles[8][2][3] = {
	{ { -1, -1, -1 }, { -1, -1, -1 } },
	{ { 0, 1, 5 }, { -1, -1, -1 } },
	{ { 1, 2, 3 }, { -1, -1, -1 } },
	{ { 0, 2, 3 }, { 3, 5, 0 } },
	{ { 3, 4, 5 }, { -1, -1, -1 } },
	{ { 0, 1, 3 }, { 0, 3, 4 } },
	{ { 1, 2, 4 }, { 1, 4, 5 } },
	{ { 0, 2, 4 }, { -1, -1, -1 } }
};

/*
================
EdgeKey

(invented) The edge map's key of the edge between two points: the larger
key in the high bits.
================
*/
inline unsigned int EdgeKey( unsigned short point0, unsigned short point1 ) {
	if ( point0 > point1 ) {
		return ( point0 << 16 ) | point1;
	}
	return ( point1 << 16 ) | point0;
}

inline __int64 EdgeKey( __int64 key0, __int64 key1 ) {
	if ( key0 > key1 ) {
		return ( key0 << 16 ) | key1;
	}
	return ( key1 << 16 ) | key0;
}

/*
================
CutEdge

(invented) The point and texture coordinates where the threshold cuts the
edge from corner 0 to corner 1.
================
*/
inline void CutEdge( const NiPoint3 &point0, const NiPoint3 &point1, const NiPoint2 &texture0, const NiPoint2 &texture1,
					 float weight0, float weight1, float threshold, NiPoint3 &point, NiPoint2 &texture ) {
	if ( NiAbs( threshold - weight0 ) < 0.001f ) {
		point = point0;
		texture = texture0;
	} else if ( NiAbs( threshold - weight1 ) < 0.001f ) {
		point = point1;
		texture = texture1;
	} else {
		float t;
		if ( NiAbs( weight0 - weight1 ) < 0.001f ) {
			t = 0.5f;
		} else {
			t = ( threshold - weight0 ) / ( weight1 - weight0 );
		}
		point = point0 + t * ( point1 - point0 );
		texture = texture0 + t * ( texture1 - texture0 );
	}
}

/*
================
CutEdge

(invented) The same with the normals.
================
*/
inline void CutEdge( const NiPoint3 &point0, const NiPoint3 &point1, const NiPoint2 &texture0, const NiPoint2 &texture1,
					 const NiPoint3 &normal0, const NiPoint3 &normal1, float weight0, float weight1, float threshold,
					 NiPoint3 &point, NiPoint2 &texture, NiPoint3 &normal ) {
	if ( NiAbs( threshold - weight0 ) < 0.001f ) {
		point = point0;
		texture = texture0;
		normal = normal0;
	} else if ( NiAbs( threshold - weight1 ) < 0.001f ) {
		point = point1;
		texture = texture1;
		normal = normal1;
	} else {
		float t;
		if ( NiAbs( weight0 - weight1 ) < 0.001f ) {
			t = 0.5f;
		} else {
			t = ( threshold - weight0 ) / ( weight1 - weight0 );
		}
		point = point0 + t * ( point1 - point0 );
		texture = texture0 + t * ( texture1 - texture0 );
		normal = normal0 + t * ( normal1 - normal0 );
	}
}

/*
================
MetaSurfacePolygonizer::ProcessTri

The part of the triangle whose weights fall below scorchLevel goes into
meshes[0], its corners darker the closer they are to the threshold; the
rest is cut again by damageLevel into meshes[1] (and meshes[2] with
generateHoleGeometry). Returns 2 when meshes[0] got a triangle, with the flags of the
second cut.
================
*/
// FUNCTION: STBC 0x004b71e0
// PARKED: register allocation: calls, branches and the crossing table's addressing as retail; retail keeps weights in EBP from the entry, spills the constant 1 of the corner's bit and the two texture addresses of the cut (frame 12 bytes larger)
unsigned short MetaSurfacePolygonizer::ProcessTri( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2,
													EdgeMap *edges0, EdgeMap *edges1, EdgeMap *edges2,
													const unsigned short *triangle, const float *weights, const NiPoint3 *vertices, const NiPoint2 *textures,
													const NiPoint3 *normals ) {
	unsigned short result = 0;
	unsigned int below = 0;
	if ( weights[triangle[0]] < scorchLevel ) {
		below |= 1;
	}
	if ( weights[triangle[1]] < scorchLevel ) {
		below |= 2;
	}
	if ( weights[triangle[2]] < scorchLevel ) {
		below |= 4;
	}

	__int64 keys[6];
	NiPoint3 points[6];
	NiPoint2 pointTextures[6];
	NiPoint3 pointNormals[6];
	float pointWeights[6];
	unsigned short indices[6];
	unsigned short slot = 0;
	for ( int k = 0; k < 3; k++ ) {
		unsigned short corner = triangle[k];
		if ( below & ( 1 << k ) ) {
			if ( remap0[corner] == 0xFFFF ) {
				float shade = ( scorchLevel - weights[corner] ) / scorchLevel;
				shade *= shade;
				if ( shade > 1.0f ) {
					shade = 1.0f;
				} else if ( shade < 0.0f ) {
					shade = 0.0f;
				}
				NiColorA color( shade, shade, shade, 1.0f );
				remap0[corner] = indices[slot] = meshes[0]->PushVert( &vertices[corner], &textures[corner], &normals[corner], &color );
			} else {
				indices[slot] = remap0[corner];
			}
		} else {
			keys[slot] = corner;
			points[slot] = vertices[corner];
			pointTextures[slot] = textures[corner];
			pointNormals[slot] = normals[corner];
			pointWeights[slot] = weights[corner];
		}
		slot++;
		if ( edgeCrossings[below][k] ) {
			unsigned short next = triangle[( k + 1 ) % 3];
			unsigned short edge = slot;
			CutEdge( vertices[corner], vertices[next], textures[corner], textures[next], normals[corner], normals[next],
					 weights[corner], weights[next], scorchLevel, points[edge], pointTextures[edge], pointNormals[edge] );
			pointWeights[edge] = scorchLevel;
			keys[edge] = EdgeKey( corner, next );
			if ( !edges0->GetAt( keys[edge], indices[edge] ) ) {
				NiColorA black( 0.0f, 0.0f, 0.0f, 1.0f );
				indices[edge] = meshes[0]->PushVert( &points[edge], &pointTextures[edge], &pointNormals[edge], &black );
				edges0->AddEdge( keys[edge], indices[edge] );
			}
		}
		slot++;
	}

	int i;
	for ( i = 0; i < 2; i++ ) {
		if ( cutTriangles[below][i][0] == -1 ) {
			break;
		}
		meshes[0]->PushTri( indices[cutTriangles[below][i][0]], indices[cutTriangles[below][i][1]], indices[cutTriangles[below][i][2]] );
		result |= 2;
	}
	unsigned int above = ~below & 7;
	if ( generateHoleGeometry ) {
		for ( i = 0; i < 2; i++ ) {
			if ( cutTriangles[above][i][0] == -1 ) {
				break;
			}
			result |= ProcessDamageAndHoleTri( remap1, remap2, edges1, edges2, (const unsigned short *)cutTriangles[above][i], keys, pointWeights,
											   points, pointTextures );
		}
	} else {
		for ( i = 0; i < 2; i++ ) {
			if ( cutTriangles[above][i][0] == -1 ) {
				break;
			}
			result |= ProcessDamageTri( remap1, edges1, (const unsigned short *)cutTriangles[above][i], keys, pointWeights, points, pointTextures );
		}
	}
	return result;
}

/*
================
MetaSurfacePolygonizer::ProcessDamageAndHoleTri

The second cut with generateHoleGeometry: the part of the polygon below damageLevel
goes into meshes[1], the part above into meshes[2], both with the
texture coordinates scaled by 5.
================
*/
// FUNCTION: STBC 0x004b79c0
unsigned short MetaSurfacePolygonizer::ProcessDamageAndHoleTri( unsigned short *remap1, unsigned short *remap2, EdgeMap *edges1,
													EdgeMap *edges2, const unsigned short *corners, const __int64 *keys,
													const float *weights, const NiPoint3 *points, const NiPoint2 *textures ) {
	// MATCH-PENDING: R17, exact through the invented EdgeKey (budget only). EdgeMap::AddEdge counts (user's ruling, 2026-12-06): a compiler rule shows an inline level around the corners' SetAt (retail and DamageTool both call SetAt out of line at the corners and expand it at the later cut, which no top-level site can do, the top-level budget never rising); its name, extent and use at the cut are invented; CutEdge's level is shown by retail's fld/fstp copies of both weights into frame slots (by-value parameters)
	unsigned short result = 0;
	unsigned int below = 0;
	if ( weights[corners[0]] < damageLevel ) {
		below |= 1;
	}
	if ( weights[corners[1]] < damageLevel ) {
		below |= 2;
	}
	if ( weights[corners[2]] < damageLevel ) {
		below |= 4;
	}
	unsigned short indices1[6];
	unsigned short indices2[6];
	unsigned short slot = 0;
	for ( int k = 0; k < 3; k++ ) {
		unsigned short point = corners[k];
		if ( below & ( 1 << k ) ) {
			if ( keys[point] < 0xFFFF ) {
				if ( remap1[keys[point]] == 0xFFFF ) {
					NiPoint2 texture = textures[point] * 5.0f;
					remap1[keys[point]] = indices1[slot] = meshes[1]->PushVert( &points[point], &texture, NULL, NULL );
				} else {
					indices1[slot] = remap1[keys[point]];
				}
			} else if ( !edges1->GetAt( keys[point], indices1[slot] ) ) {
				NiPoint2 texture = textures[point] * 5.0f;
				indices1[slot] = meshes[1]->PushVert( &points[point], &texture, NULL, NULL );
				edges1->AddEdge( keys[point], indices1[slot] );
			}
		} else {
			if ( keys[point] <= 0xFFFF ) {
				if ( remap2[keys[point]] == 0xFFFF ) {
					NiPoint2 texture = textures[point] * 5.0f;
					remap2[keys[point]] = indices2[slot] = meshes[2]->PushVert( &points[point], &texture, NULL, NULL );
				} else {
					indices2[slot] = remap2[keys[point]];
				}
			} else if ( !edges2->GetAt( keys[point], indices2[slot] ) ) {
				NiPoint2 texture = textures[point] * 5.0f;
				indices2[slot] = meshes[2]->PushVert( &points[point], &texture, NULL, NULL );
				edges2->AddEdge( keys[point], indices2[slot] );
			}
		}
		slot++;
		if ( edgeCrossings[below][k] ) {
			unsigned short next = corners[( k + 1 ) % 3];
			__int64 key = EdgeKey( keys[point], keys[next] );
			if ( !edges1->GetAt( key, indices1[slot] ) ) {
				NiPoint3 edgePoint;
				NiPoint2 texture;
				CutEdge( points[point], points[next], textures[point], textures[next], weights[point], weights[next], damageLevel,
						 edgePoint, texture );
				texture *= 5.0f;
				indices1[slot] = meshes[1]->PushVert( &edgePoint, &texture, NULL, NULL );
				indices2[slot] = meshes[2]->PushVert( &edgePoint, &texture, NULL, NULL );
				edges1->AddEdge( key, indices1[slot] );
				edges2->AddEdge( key, indices2[slot] );
			} else {
				edges2->GetAt( key, indices2[slot] );
			}
		}
		slot++;
	}

	int i;
	const short *triangle = cutTriangles[below][0];
	for ( i = 0; i < 2; i++, triangle += 3 ) {
		if ( triangle[0] == -1 ) {
			break;
		}
		meshes[1]->PushTri( indices1[triangle[0]], indices1[triangle[1]], indices1[triangle[2]] );
		result |= 4;
	}
	triangle = cutTriangles[~below & 7][0];
	for ( i = 0; i < 2; i++, triangle += 3 ) {
		if ( triangle[0] == -1 ) {
			break;
		}
		meshes[2]->PushTri( indices2[triangle[0]], indices2[triangle[1]], indices2[triangle[2]] );
		result |= 8;
	}
	return result;
}

/*
================
MetaSurfacePolygonizer::ProcessDamageTri

The second cut without generateHoleGeometry: the part of the polygon below damageLevel
goes into meshes[1] with the texture coordinates scaled by 5. Returns 4
when meshes[1] got a triangle, with 8 when a part lies above.
================
*/
// FUNCTION: STBC 0x004b8420
unsigned short MetaSurfacePolygonizer::ProcessDamageTri( unsigned short *remap1, EdgeMap *edges1, const unsigned short *corners,
													const __int64 *keys, const float *weights, const NiPoint3 *points,
													const NiPoint2 *textures ) {
	// MATCH-PENDING: R17, exact through the invented EdgeKey (budget only: written out in place, ProcessDamageTri drops to 71.5). EdgeMap::AddEdge counts, as in ProcessDamageAndHoleTri (user's ruling, 2026-12-06); CutEdge's level is shown by retail's fld/fstp copies of both weights into frame slots (by-value parameters)
	unsigned short result = 0;
	unsigned int below = 0;
	if ( weights[corners[0]] < damageLevel ) {
		below |= 1;
	}
	if ( weights[corners[1]] < damageLevel ) {
		below |= 2;
	}
	if ( weights[corners[2]] < damageLevel ) {
		below |= 4;
	}
	unsigned short indices[6];
	unsigned short slot = 0;
	for ( int k = 0; k < 3; k++ ) {
		unsigned short point = corners[k];
		if ( below & ( 1 << k ) ) {
			if ( keys[point] < 0xFFFF ) {
				if ( remap1[keys[point]] == 0xFFFF ) {
					NiPoint2 texture = textures[point] * 5.0f;
					indices[slot] = meshes[1]->PushVert( &points[point], &texture, NULL, NULL );
					remap1[keys[point]] = indices[slot];
				} else {
					indices[slot] = remap1[keys[point]];
				}
			} else if ( !edges1->GetAt( keys[point], indices[slot] ) ) {
				NiPoint2 texture = textures[point] * 5.0f;
				indices[slot] = meshes[1]->PushVert( &points[point], &texture, NULL, NULL );
				edges1->AddEdge( keys[point], indices[slot] );
			}
		}
		slot++;
		if ( edgeCrossings[below][k] ) {
			unsigned short next = corners[( k + 1 ) % 3];
			__int64 key = EdgeKey( keys[point], keys[next] );
			if ( !edges1->GetAt( key, indices[slot] ) ) {
				NiPoint3 edgePoint;
				NiPoint2 texture;
				CutEdge( points[point], points[next], textures[point], textures[next], weights[point], weights[next], damageLevel,
						 edgePoint, texture );
				texture *= 5.0f;
				indices[slot] = meshes[1]->PushVert( &edgePoint, &texture, NULL, NULL );
				edges1->AddEdge( key, indices[slot] );
			}
		}
		slot++;
	}

	for ( int i = 0; i < 2; i++ ) {
		if ( cutTriangles[below][i][0] == -1 ) {
			break;
		}
		meshes[1]->PushTri( indices[cutTriangles[below][i][0]], indices[cutTriangles[below][i][1]], indices[cutTriangles[below][i][2]] );
		result |= 4;
	}
	if ( cutTriangles[~below & 7][0][0] != -1 ) {
		result |= 8;
	}
	return result;
}

/*
================
MetaSurfacePolygonizer::CopyTextureState

The name is DamageTool.exe's (0x4113A0, paired with this one by its calls).
================
*/
// FUNCTION: STBC 0x004b8ae0
void MetaSurfacePolygonizer::CopyTextureState( NiTriShape *damage, NiTriShape *source ) {
	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_AMB_DIFF );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E_A_D );
	damage->AttachProperty( vertexColor );

	NiPointer<NiTextureProperty> texture = NiDynamicCast( NiTextureProperty, source->GetProperty( NiTextureProperty::TEXTURE ) );
	if ( texture ) {
		damage->AttachProperty( (NiProperty *)texture->Clone() );
	}
	NiPointer<NiTextureModeProperty> textureMode =
		NiDynamicCast( NiTextureModeProperty, source->GetProperty( NiTextureModeProperty::TEXTURE_MODE ) );
	if ( textureMode ) {
		damage->AttachProperty( (NiProperty *)textureMode->Clone() );
	}
	NiPointer<NiMultiTextureProperty> multiTexture =
		NiDynamicCast( NiMultiTextureProperty, source->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
	if ( multiTexture ) {
		damage->AttachProperty( (NiProperty *)multiTexture->Clone() );
	}

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetAmbientColor( NiColor::WHITE );
	material->SetEmittance( NiColor::BLACK );
	damage->AttachProperty( material );
	damage->UpdateProperties();
}

/*
================
MetaSurfacePolygonizer::GetTrisShapeInfo
================
*/
// FUNCTION: STBC 0x004b8e80
TriShapeInfo *MetaSurfacePolygonizer::GetTrisShapeInfo( NiTriShape *shape ) {
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		TriShapeInfo *piece = pieces.GetNext( pos );
		if ( piece != NULL && piece->shape == shape ) {
			return piece;
		}
	}
	return NULL;
}

/*
================
MetaSurfacePolygonizer::SetModel
================
*/
// FUNCTION: STBC 0x004b8eb0
void MetaSurfacePolygonizer::SetUpSceneGraph( NiNode *model_, NiProperty *property0, NiProperty *property1, NiProperty *property2 ) {
	model = model_;
	AddPieces( model );
	baseNode = new NiNode;
	insideNode = new NiNode;
	damageNode = new NiNode;
	holeNode = new NiNode;
	model->AttachChild( baseNode, false );
	model->AttachChild( insideNode, false );
	model->AttachChild( damageNode, false );
	damageNode->AttachChild( holeNode, false );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetFilterMode( NiTextureModeProperty::FILTER_TRILERP );
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_WRAP_T );
	damageNode->AttachProperty( textureMode );
	holeNode->AttachProperty( textureMode );
	insideNode->AttachProperty( textureMode );
	insideNode->AttachProperty( property0 );

	NiVertexColorProperty *unlit = new NiVertexColorProperty;
	unlit->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	unlit->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	insideNode->AttachProperty( unlit );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor::WHITE );
	insideNode->AttachProperty( material );

	NiVertexColorProperty *emissive = new NiVertexColorProperty;
	emissive->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	emissive->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	damageNode->AttachProperty( emissive );
	if ( property1 != NULL ) {
		damageNode->AttachProperty( property1 );
		if ( !generateHoleGeometry ) {
			NiAlphaProperty *alpha = new NiAlphaProperty;
			alpha->SetAlphaBlending( true );
			alpha->SetNoSorter( true );
			alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
			alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
			damageNode->AttachProperty( alpha );
		}
	}
	holeNode->AttachProperty( emissive );
	if ( property2 != NULL ) {
		holeNode->AttachProperty( property2 );
	}
}

/*
================
MetaSurfacePolygonizer::GetPiecesInBox

Adds to list the pieces whose shape's world bound, in model's frame, meets
the box (no caller in retail; invented name).
================
*/
// FUNCTION: STBC 0x004b93d0
void MetaSurfacePolygonizer::GetPiecesInBox( NiTList<TriShapeInfo *> *list, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax ) {
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		TriShapeInfo *piece = pieces.GetNext( pos );
		NiTriShape *shape = piece->shape;
		if ( shape != NULL ) {
			float scale = model->GetWorldScale();
			NiPoint3 center = ( 1.0f / scale )
							  * ( ( shape->GetWorldBound().GetCenter() - model->GetWorldTranslate() ) * model->GetWorldRotate() );
			float radius = shape->GetWorldBound().GetRadius() / model->GetWorldScale();
			if ( center.x + radius > boxMin->x && center.y + radius > boxMin->y && center.z + radius > boxMin->z
			  && center.x - radius < boxMax->x && center.y - radius < boxMax->y && center.z - radius < boxMax->z ) {
				list->AddTail( piece );
			}
		}
	}
}

/*
================
MetaSurfacePolygonizer::AddPieces
================
*/
// FUNCTION: STBC 0x004b9570
void MetaSurfacePolygonizer::AddPieces( NiAVObject *object ) {
	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			NiAVObject *child = node->GetAt( i );
			AddPieces( child );
		}
	} else {
		NiTriShape *shape = NiDynamicCast( NiTriShape, object );
		if ( shape != NULL ) {
			pieces.AddTail( new TriShapeInfo( shape, model, damageRes ) );
		}
	}
}

/*
================
MetaSurfacePolygonizer::RemovePiece

Takes the piece's shape and its damage shapes off the model and deletes
the piece (invented name).
================
*/
// FUNCTION: STBC 0x004b9760
void MetaSurfacePolygonizer::RemovePiece( TriShapeInfo *piece ) {
	if ( piece->shape->GetParent() != NULL ) {
		piece->shape->GetParent()->DetachChild( piece->shape );
	}
	if ( piece->baseShape != NULL && piece->baseShape->GetParent() != NULL ) {
		piece->baseShape->GetParent()->DetachChild( piece->baseShape );
	}
	if ( piece->insideShape != NULL && piece->insideShape->GetParent() != NULL ) {
		piece->insideShape->GetParent()->DetachChild( piece->insideShape );
	}
	if ( piece->damageShape != NULL && piece->damageShape->GetParent() != NULL ) {
		piece->damageShape->GetParent()->DetachChild( piece->damageShape );
	}
	if ( piece->holeShape != NULL && piece->holeShape->GetParent() != NULL ) {
		piece->holeShape->GetParent()->DetachChild( piece->holeShape );
	}
	pieces.Remove( piece );
	delete piece;
}

/*
================
MetaSurfacePolygonizer::IsTriangleOutsideGrid

Samples the triangle (three points in the model's frame) in steps of at
most damageRes, rounded to a power of two per edge: true when no sample
lies in a set cell of the current grid (invented name).
================
*/
// FUNCTION: STBC 0x004b98b0
// PARKED: register (temporaries): the call set is retail's; in the expanded DamageVoxelGrid::IsSet retail reloads the grid into edx and builds the index in ecx, this build the other way round (c2trace --why-retail: the global registers agree); exact would still be MATCH-PENDING on the invented GetCellSize/GetOrigin
bool MetaSurfacePolygonizer::IsTriangleOutsideGrid( const NiPoint3 *triangle ) {
	float longest = ( triangle[0] - triangle[1] ).SqrLength();
	float edge = ( triangle[1] - triangle[2] ).SqrLength();
	if ( edge > longest ) {
		longest = edge;
	}
	edge = ( triangle[2] - triangle[0] ).SqrLength();
	if ( edge > longest ) {
		longest = edge;
	}
	int count = (int)( sqrtf( longest ) / damageRes );
	int bits = 0;
	while ( count != 0 ) {
		count /= 2;
		bits++;
	}
	int steps = 1 << ( bits - 1 );
	NiPoint3 stepU = ( triangle[1] - triangle[0] ) / ( steps * grid->GetCellSize() );
	NiPoint3 stepV = ( triangle[2] - triangle[0] ) / ( steps * grid->GetCellSize() );
	NiPoint3 start = ( triangle[0] - grid->GetOrigin() ) / grid->GetCellSize();
	DamageVoxelGrid *grid_ = grid;
	for ( int i = 0; i < steps + 1; i++ ) {
		NiPoint3 sample = start + stepV * (float)i;
		for ( int j = 0; j < steps + 1 - i; j++ ) {
			int x = (int)sample.x;
			int y = (int)sample.y;
			int z = (int)sample.z;
			if ( x >= 0 && y >= 0 && z >= 0 && x < grid_->size[0] && y < grid_->size[1] && z < grid_->size[2]
			  && grid->IsSet( x, y, z ) ) {
				return false;
			}
			sample += stepU;
		}
	}
	return true;
}

/*
================
MetaSurfacePolygonizer::IsTrianglePartlyOutsideGrid

As IsTriangleOutsideGrid, but true as soon as a sample inside the grid lies in a
cell that is not set (invented name).
================
*/
// FUNCTION: STBC 0x004b9c80
// PARKED: register (temporaries): as IsTriangleOutsideGrid
bool MetaSurfacePolygonizer::IsTrianglePartlyOutsideGrid( const NiPoint3 *triangle ) {
	float longest = ( triangle[0] - triangle[1] ).SqrLength();
	float edge = ( triangle[1] - triangle[2] ).SqrLength();
	if ( edge > longest ) {
		longest = edge;
	}
	edge = ( triangle[2] - triangle[0] ).SqrLength();
	if ( edge > longest ) {
		longest = edge;
	}
	int count = (int)( sqrtf( longest ) / damageRes );
	int bits = 0;
	while ( count != 0 ) {
		count /= 2;
		bits++;
	}
	int steps = 1 << ( bits - 1 );
	NiPoint3 stepU = ( triangle[1] - triangle[0] ) / ( steps * grid->GetCellSize() );
	NiPoint3 stepV = ( triangle[2] - triangle[0] ) / ( steps * grid->GetCellSize() );
	NiPoint3 start = ( triangle[0] - grid->GetOrigin() ) / grid->GetCellSize();
	DamageVoxelGrid *grid_ = grid;
	for ( int i = 0; i < steps + 1; i++ ) {
		NiPoint3 sample = start + stepV * (float)i;
		for ( int j = 0; j < steps + 1 - i; j++ ) {
			int x = (int)sample.x;
			int y = (int)sample.y;
			int z = (int)sample.z;
			if ( x >= 0 && y >= 0 && z >= 0 && x < grid_->size[0] && y < grid_->size[1] && z < grid_->size[2]
			  && !grid->IsSet( x, y, z ) ) {
				return true;
			}
			sample += stepU;
		}
	}
	return false;
}

/*
================
MetaSurfacePolygonizer::CopyPiecesInGrid

Gives the other builder a copy of each piece whose shape's bound meets the
grid's box, cut to the box (TriShapeInfo::CopyTo), and has
it rebuilt (invented name).
================
*/
// FUNCTION: STBC 0x004ba030
void MetaSurfacePolygonizer::CopyPiecesInGrid( DamageVoxelGrid *grid_, MetaSurfacePolygonizer *other ) {
	NiPoint3 boxMin;
	NiPoint3 boxMax;
	grid_->GetBox( boxMin, boxMax );
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		TriShapeInfo *piece = pieces.GetNext( pos );
		NiTriShape *shape = piece->shape;
		NiPoint3 center = shape->GetModelBound().GetCenter();
		float radius = shape->GetModelBound().GetRadius();
		if ( boxMin.x < center.x + radius && boxMin.y < center.y + radius && boxMin.z < center.z + radius
		  && center.x - radius < boxMax.x && center.y - radius < boxMax.y && center.z - radius < boxMax.z ) {
			other->pieces.AddTail( piece->CopyTo( other, model, &boxMin, &boxMax ) );
		}
	}
	other->model->Update( 0.0f );
	other->needsRefresh = true;
}

/*
================
MetaSurfacePolygonizer::ClipToGrid

Sorts every piece's triangles against the polygonizer's current grid. A
corner is gone when it lies outside the grid's box or in a cell that is
not set (then marked in removedVertices); a triangle is gone when its three
corners are, cut when some are. A piece whose shape misses the box, or
whose triangles are all gone or skipped (removedTriangles), is removed; gone
triangles are folded away (RemoveTriangle) and cut ones marked for the
next build (cutTriangles). Large triangles (largeTriangles) are sampled first
(invented name).
================
*/
// FUNCTION: STBC 0x004ba250
void MetaSurfacePolygonizer::ClipToGrid( void ) {
	bool removed = false;
	NiPoint3 boxMin;
	NiPoint3 boxMax;
	grid->GetBox( boxMin, boxMax );
	DamageVoxelGrid *grid_ = grid;
	float cellSize = grid_->GetCellSize();
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		TriShapeInfo *piece = pieces.GetNext( pos );
		NiTriShape *shape = piece->shape;
		NiTriShapeData *data = shape->GetShapeData();
		NiPoint3 center = data->GetBound().GetCenter();
		float radius = data->GetBound().GetRadius();
		if ( center.x + radius < boxMin.x || center.y + radius < boxMin.y || center.z + radius < boxMin.z
		  || center.x - radius > boxMax.x || center.y - radius > boxMax.y || center.z - radius > boxMax.z ) {
			RemovePiece( piece );
			removed = true;
			continue;
		}

		int cutCount = 0;
		int goneCount = 0;
		int skippedCount = 0;
		unsigned short *triList = piece->triList;
		NiPoint3 *vertices = data->GetVertices();
		DamageBitArray goneVertices( data->GetVertexCount() );
		goneVertices.ClearAll();
		DamageBitArray testedVertices( shape->GetShapeData()->GetVertexCount() );
		testedVertices.ClearAll();
		DamageBitArray cutTriangles( shape->GetShapeData()->GetTriangleCount() );
		cutTriangles.ClearAll();
		DamageBitArray goneTriangles( shape->GetShapeData()->GetTriangleCount() );
		goneTriangles.ClearAll();

		int triangleCount = shape->GetShapeData()->GetTriangleCount();
		// MATCH-PENDING: R17, the pointer local is shown only by the bytes (a symbol numbered before IsSet's byteIndex puts byteIndex first in the address sort: retail's [esi + eax], c2trace --addr S12); OBBRoot's collision test holds the same array through a DamageBitArray pointer of this name
		DamageBitArray *removedTriangles = &piece->removedTriangles;
		int i;
		for ( i = 0; i < triangleCount; triList += 3, i++ ) {
			if ( !removedTriangles->IsSet( i ) ) {
				bool gone[3];
				for ( int k = 0; k < 3; k++ ) {
					unsigned int corner = triList[k];
					if ( !testedVertices.IsSet( corner ) ) {
						testedVertices.Set( corner );
						NiPoint3 &vertex = vertices[corner];
						gone[k] = false;
						if ( vertex.x < boxMin.x || vertex.y < boxMin.y || vertex.z < boxMin.z
						  || vertex.x > boxMax.x || vertex.y > boxMax.y || vertex.z > boxMax.z ) {
							gone[k] = true;
							piece->removedVertices.Set( corner );
							goneVertices.Set( corner );
						} else {
							NiPoint3 cell = ( vertex - grid_->GetOrigin() ) / cellSize;
							unsigned short x = (unsigned short)cell.x;
							unsigned short y = (unsigned short)cell.y;
							unsigned short z = (unsigned short)cell.z;
							if ( !grid->IsSet( x, y, z ) ) {
								piece->removedVertices.Set( corner );
								goneVertices.Set( corner );
								gone[k] = true;
							}
						}
					} else {
						gone[k] = goneVertices.IsSet( corner );
					}
				}
				if ( !piece->largeTriangles.IsSet( i ) ) {
					if ( gone[0] && gone[1] && gone[2] ) {
						goneTriangles.Set( i );
						goneCount++;
					} else if ( gone[0] || gone[1] || gone[2] ) {
						cutTriangles.Set( i );
						cutCount++;
					}
				} else if ( gone[0] && gone[1] && gone[2] ) {
					NiPoint3 corners[3];
					for ( int k = 0; k < 3; k++ ) {
						corners[k] = vertices[triList[k]];
					}
					if ( IsTriangleOutsideGrid( corners ) ) {
						goneTriangles.Set( i );
						goneCount++;
					} else {
						cutTriangles.Set( i );
						cutCount++;
					}
				} else if ( gone[0] || gone[1] || gone[2] ) {
					cutTriangles.Set( i );
					cutCount++;
				} else {
					NiPoint3 corners[3];
					for ( int k = 0; k < 3; k++ ) {
						corners[k] = vertices[triList[k]];
					}
					if ( IsTrianglePartlyOutsideGrid( corners ) ) {
						cutTriangles.Set( i );
						cutCount++;
					}
				}
			} else {
				skippedCount++;
			}
		}

		if ( skippedCount + goneCount == shape->GetShapeData()->GetTriangleCount() ) {
			RemovePiece( piece );
			removed = true;
		} else if ( goneCount > 0 ) {
			if ( cutCount > 0 ) {
				needsRefresh = true;
				piece->flags |= 1;
				for ( i = 0; i < triangleCount; i++ ) {
					if ( cutTriangles.IsSet( i ) ) {
						piece->cutTriangles.Set( (unsigned short)i );
					} else if ( goneTriangles.IsSet( i ) ) {
						piece->RemoveTriangle( i );
					}
				}
			} else {
				for ( i = 0; i < triangleCount; i++ ) {
					if ( goneTriangles.IsSet( i ) ) {
						piece->RemoveTriangle( i );
					}
				}
			}
		} else if ( cutCount > 0 ) {
			needsRefresh = true;
			piece->flags |= 1;
			for ( i = 0; i < triangleCount; i++ ) {
				if ( cutTriangles.IsSet( i ) ) {
					piece->cutTriangles.Set( (unsigned short)i );
				}
			}
		}
	}
	if ( removed ) {
		obbModel->RefreshShapes();
	}
}

/*
================
MetaSurfacePolygonizer::ProcessMesh

Each large triangle is first tessellated (SubdivideTri); the others, and
the large ones it leaves whole, are cut by their corners' weights
(ProcessTri), the three maps sharing the vertices made on the edges.
================
*/
// FUNCTION: STBC 0x004bab90
// PARKED: register: register allocation of the loop pointers; calls and branches agree
void MetaSurfacePolygonizer::ProcessMesh( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2,
										  DamageBitArray *gridTriangles, DamageBitArray *largeTriangles, unsigned short triangleCount,
										  const unsigned short *triangles, unsigned short *triangleFlags, const float *weights, const NiPoint3 *vertices,
										  const NiPoint2 *textures, const NiPoint3 *normals, unsigned int volumeCount, MetaVolume **volumes, bool ) {
	EdgeMap edges0;
	EdgeMap edges1;
	EdgeMap edges2;
	for ( unsigned short i = 0; i < triangleCount; i++ ) {
		if ( !largeTriangles->IsSet( i )
		  || !SubdivideTri( remap0, remap1, remap2, gridTriangles->IsSet( i ), &triangles[i * 3], &triangleFlags[i], vertices,
							 textures, normals, volumeCount, volumes ) ) {
			triangleFlags[i] = ProcessTri( remap0, remap1, remap2, &edges0, &edges1, &edges2, &triangles[i * 3], weights,
											  vertices, textures, normals );
		}
	}
}

/*
================
SimpleFeatureCollector::PushVert
================
*/
// FUNCTION: STBC 0x004bb4d0 ?PushVert@SimpleFeatureCollector@@QAEGPBVNiPoint3@@PBVNiPoint2@@0PBVNiColorA@@@Z
unsigned short SimpleFeatureCollector::PushVert( const NiPoint3 *vertex, const NiPoint2 *texture, const NiPoint3 *normal,
													const NiColorA *color ) {
	if ( vertexCount < vertexCapacity ) {
		vertices[vertexCount] = *vertex;
		if ( texture ) {
			textures[vertexCount] = *texture;
		}
		if ( normal != NULL ) {
			normals[vertexCount] = *normal;
		}
		if ( color != NULL ) {
			colors[vertexCount] = *color;
		}
	} else {
		unsigned int extra = vertexCount - vertexCapacity;
		unsigned int blockIndex = extra / VertPool::SIZE;
		unsigned int slot = extra % VertPool::SIZE;
		VertPool *block;
		if ( blockIndex + 1 > vertexBlocks.GetSize() ) {
			block = new VertPool( hasTextures, hasNormals, hasColors );
			vertexBlocks.Add( block );
		} else {
			block = vertexBlocks.GetAt( blockIndex );
		}
		block->vertices[slot] = *vertex;
		if ( texture ) {
			block->textures[slot] = *texture;
		}
		if ( normal != NULL ) {
			block->normals[slot] = *normal;
		}
		if ( color != NULL ) {
			block->colors[slot] = *color;
		}
	}
	vertexCount++;
	return vertexCount - 1;
}

/*
================
SimpleFeatureCollector::PushTri
================
*/
// FUNCTION: STBC 0x004bb780 ?PushTri@SimpleFeatureCollector@@QAEGGGG@Z
unsigned short SimpleFeatureCollector::PushTri( unsigned short corner0, unsigned short corner1, unsigned short corner2 ) {
	if ( triangleCount < triangleCapacity ) {
		int index = triangleCount * 3;
		triangles[index++] = corner0;
		triangles[index++] = corner1;
		triangles[index] = corner2;
	} else {
		unsigned int extra = triangleCount - triangleCapacity;
		unsigned int blockIndex = extra / TriPool::SIZE;
		unsigned int slot = extra % TriPool::SIZE;
		TriPool *block;
		if ( blockIndex + 1 > triangleBlocks.GetSize() ) {
			block = new TriPool;
			triangleBlocks.Add( block );
		} else {
			block = triangleBlocks.GetAt( blockIndex );
		}
		int index = slot * 3;
		// MATCH-PENDING: R17, the block's stores go through TriPool's invented conversion, shown only by the inline budget
		(*block)[index++] = corner0;
		(*block)[index++] = corner1;
		(*block)[index] = corner2;
	}
	triangleCount++;
	return triangleCount - 1;
}

