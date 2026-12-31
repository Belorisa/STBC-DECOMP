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
// retail's registration run has only these engine classes, in this order: no NiMain.h
#include "NiTextureProperty.h"
// retail's run registers NiFlipController (0x4BBC30)
#include "NiFlipController.h"
#include "NiTextureModeProperty.h"
#include "NiMultiTextureProperty.h"
#include "NiMaterialProperty.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"
#include "NiZBufferProperty.h"
#include "OBBNode.h"

#include <string.h>

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004bb990 _$E265
// FUNCTION: STBC 0x004bb9b0 _$E264

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004bbc30 _$E206
// FUNCTION: STBC 0x004bbc40 _$E205

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004b83a0 _$E36
// FUNCTION: STBC 0x004b83b0 _$E33
// FUNCTION: STBC 0x004b83c0 _$E35
// FUNCTION: STBC 0x004b83d0 _$E34
// FUNCTION: STBC 0x004b83e0 _$E42
// FUNCTION: STBC 0x004b83f0 _$E39
// FUNCTION: STBC 0x004b8400 _$E41
// FUNCTION: STBC 0x004b8410 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004b9c60 _$E75
// FUNCTION: STBC 0x004b9c70 _$E74
// FUNCTION: STBC 0x004bae30 _$E95
// FUNCTION: STBC 0x004bae40 _$E94
// FUNCTION: STBC 0x004bae50 _$E99
// FUNCTION: STBC 0x004bae60 _$E98
// FUNCTION: STBC 0x004bae70 _$E103
// FUNCTION: STBC 0x004bae80 _$E102
// FUNCTION: STBC 0x004bae90 _$E107
// FUNCTION: STBC 0x004baea0 _$E106
// FUNCTION: STBC 0x004baeb0 _$E113
// FUNCTION: STBC 0x004baec0 _$E112
// FUNCTION: STBC 0x004bafe0 _$E129
// FUNCTION: STBC 0x004baff0 _$E128
// FUNCTION: STBC 0x004bb080 _$E139
// FUNCTION: STBC 0x004bb090 _$E138
// FUNCTION: STBC 0x004bb0a0 _$E143
// FUNCTION: STBC 0x004bb0b0 _$E142
// FUNCTION: STBC 0x004bb0c0 _$E150
// FUNCTION: STBC 0x004bb0d0 _$E149
// FUNCTION: STBC 0x004bb100 _$E154
// FUNCTION: STBC 0x004bb110 _$E153
// FUNCTION: STBC 0x004bb120 _$E160
// FUNCTION: STBC 0x004bb130 _$E159
// FUNCTION: STBC 0x004bb350 _$E165
// FUNCTION: STBC 0x004bb360 _$E164
// FUNCTION: STBC 0x004bb370 _$E169
// FUNCTION: STBC 0x004bb380 _$E168
// FUNCTION: STBC 0x004bbbd0 _$E183
// FUNCTION: STBC 0x004bbbe0 _$E182
// FUNCTION: STBC 0x004bbbf0 _$E197
// FUNCTION: STBC 0x004bbc00 _$E196
// FUNCTION: STBC 0x004bbc10 _$E202
// FUNCTION: STBC 0x004bbc20 _$E201
// FUNCTION: STBC 0x004bbc50 _$E211
// FUNCTION: STBC 0x004bbc60 _$E210
// FUNCTION: STBC 0x004bbc70 _$E216
// FUNCTION: STBC 0x004bbc80 _$E215
// FUNCTION: STBC 0x004bbc90 _$E222
// FUNCTION: STBC 0x004bbca0 _$E221
// FUNCTION: STBC 0x004bbcb0 _$E227
// FUNCTION: STBC 0x004bbcc0 _$E226
// FUNCTION: STBC 0x004bbcd0 _$E232
// FUNCTION: STBC 0x004bbce0 _$E231
// FUNCTION: STBC 0x004bbcf0 _$E237
// FUNCTION: STBC 0x004bbd00 _$E236

/*
================
EdgeMap

The vertices the cutting makes on the shape's edges, keyed by the edge's two
vertex indices. Evidence: the vtable 0x88C69C, whose slots
1-4 are NiTMap<__int64, unsigned short>'s (0x88C6B0) and whose slot 0 is
its own deleting destructor (0x4B71C0); the constructor (0x4B7100) is
NiTMap's with 37 buckets and the vtable stored after it. The name is from
DamageTool.exe's RTTI, which names EdgeMap : NiTMap<__int64, unsigned
short> with the same vtable (its own deleting destructor, NiTMap's four
slots), and its symbol table: ProcessTri and the other edge cuts take an
EdgeMap *. Defined in this unit, the constructor and destructor implicit:
retail keeps the constructor, the destructor and ??_G behind their first
caller (0x4B7100-0x4B71C0), in that order, not among the header copies.
================
*/
// FUNCTION: STBC 0x004b7100 ??0EdgeMap@@QAE@XZ @game/VisibleDamageBuilder
// FUNCTION: STBC 0x004b71c0 ??_GEdgeMap@@UAEPAXI@Z @game/VisibleDamageBuilder
// FUNCTION: STBC 0x004b7150 ??1EdgeMap@@UAE@XZ @game/VisibleDamageBuilder
class EdgeMap : public NiTMap<__int64, unsigned short> {
public:
	// (invented) records the mesh index of an edge's cut point. An inline
	// level around SetAt existed: retail (0x4B79C0, 0x4B8420) and DamageTool
	// (0x410320, 0x410CF0) call SetAt out of line at the corners and expand
	// it at the later cut, and a top-level site can't, since the top-level
	// inline budget only falls. Its name and extent are not shown.
	void				AddEdge( __int64 key, unsigned short index ) { SetAt( key, index ); }
};

// DATA: STBC 0x00983bc4
SimpleFeatureCollector *MetaSurfacePolygonizer::baseFeatures;
// DATA: STBC 0x00983bc8
SimpleFeatureCollector *MetaSurfacePolygonizer::damageFeatures;
// DATA: STBC 0x00983bcc
SimpleFeatureCollector *MetaSurfacePolygonizer::holeFeatures;

/*
================
MetaSurfacePolygonizer::Initialize
================
*/
// FUNCTION: STBC 0x004b35c0
void MetaSurfacePolygonizer::Initialize() {
	baseFeatures = new SimpleFeatureCollector( true, true, true );
	damageFeatures = new SimpleFeatureCollector( true, false, false );
	holeFeatures = new SimpleFeatureCollector( true, false, false );
}

/*
================
MetaSurfacePolygonizer::Shutdown
================
*/
// FUNCTION: STBC 0x004b36a0
void MetaSurfacePolygonizer::Shutdown() {
	delete baseFeatures;
	baseFeatures = NULL;
	delete damageFeatures;
	damageFeatures = NULL;
	delete holeFeatures;
	holeFeatures = NULL;
}

/*
================
MetaSurfacePolygonizer::TriShapeInfo::TriShapeInfo

Copies the shape's triangles and marks in largeTriangles every triangle whose
longest edge is longer than twice the builder's damage resolution.
================
*/
// FUNCTION: STBC 0x004b3710
MetaSurfacePolygonizer::TriShapeInfo::TriShapeInfo( NiTriShape *shape_, NiNode *model, float damageRes )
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
		NiPoint3 side0 = vertices[index0] - vertices[index1];
		float longest = side0 * side0;
		NiPoint3 side1 = vertices[index1] - vertices[index2];
		float edge = side1 * side1;
		if ( edge > longest ) {
			longest = edge;
		}
		NiPoint3 side2 = vertices[index2] - vertices[index0];
		edge = side2 * side2;
		if ( edge > longest ) {
			longest = edge;
		}
		if ( (float)sqrt( longest ) > damageRes * 2.0f ) {
			largeTriangles.Set( i );
		}
	}

	touchedList = new unsigned short[shape_->GetShapeData()->GetTriangleCount()];
	touchedCount = 0;
	flags = 0;
}

/*
================
MetaSurfacePolygonizer::TriShapeInfo::~TriShapeInfo
================
*/
// FUNCTION: STBC 0x004b3c00
MetaSurfacePolygonizer::TriShapeInfo::~TriShapeInfo() {
	delete [] triList;
	delete [] touchedList;
}

/*
================
MetaSurfacePolygonizer::TriShapeInfo::MoveTo

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b3d70
void MetaSurfacePolygonizer::TriShapeInfo::MoveTo( MetaSurfacePolygonizer *other, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax ) {
	other->model->AttachChild( shape, false );
	shape->SetTranslate( ( shape->GetWorldTranslate() - model->GetWorldTranslate() ) * model->GetWorldRotate()
						 * ( 1.0f / model->GetWorldScale() ) );
	shape->SetScale( shape->GetWorldScale() / model->GetWorldScale() );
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
CopyBits

Copies a block of bitCount bits, rounded up to whole bytes (invented).
================
*/
static inline void CopyBits( unsigned char *dest, const unsigned char *source, unsigned int bitCount ) {
	memcpy( dest, source, ( bitCount >> 3 ) + ( ( bitCount & 7 ) > 0 ) );
}

/*
================
MetaSurfacePolygonizer::TriShapeInfo::CopyTo

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b3fe0
// MATCH-PENDING: R17, the bit arrays are copied by the invented file-local inline CopyBits, which writes DamageBitArray::GetByteCount's rounding out: retail copies its two pointers to the string registers after the size (mov esi, edi; mov edi, eax at 0x4B40D2); calling GetByteCount in it 99.7 (one lea's operand order), a memcpy at each place 51.6
MetaSurfacePolygonizer::TriShapeInfo *MetaSurfacePolygonizer::TriShapeInfo::CopyTo( MetaSurfacePolygonizer *other, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax ) {
	NiPointer<NiTriShape> copy = (NiTriShape *)shape->Clone();
	other->model->AttachChild( copy, false );
	TriShapeInfo *piece = new TriShapeInfo( copy, NULL, 0.0f );

	memcpy( piece->triList, triList, copy->GetShapeData()->GetTriangleCount() * 3 * sizeof( unsigned short ) );
	if ( touchedCount > 0 ) {
		memcpy( piece->touchedList, touchedList, touchedCount * sizeof( unsigned short ) );
		piece->touchedCount = touchedCount;
	}
	CopyBits( piece->touchedTriangles.bits, touchedTriangles.bits, touchedTriangles.count );
	CopyBits( piece->foldedTriangles.bits, foldedTriangles.bits, foldedTriangles.count );
	CopyBits( piece->removedTriangles.bits, removedTriangles.bits, removedTriangles.count );
	CopyBits( piece->cutTriangles.bits, cutTriangles.bits, cutTriangles.count );
	CopyBits( piece->largeTriangles.bits, largeTriangles.bits, largeTriangles.count );
	CopyBits( piece->removedVertices.bits, removedVertices.bits, removedVertices.count );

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
MetaSurfacePolygonizer::TriShapeInfo::HideTri

Folds the triangle into its first corner (DamageTool.exe's name).
================
*/
// FUNCTION: STBC 0x004b4380
void MetaSurfacePolygonizer::TriShapeInfo::HideTri( unsigned short triangle ) {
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
MetaSurfacePolygonizer::TriShapeInfo::RemoveTouched

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b45e0
void MetaSurfacePolygonizer::TriShapeInfo::RemoveTouched( unsigned short triangle ) {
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
MetaSurfacePolygonizer::TriShapeInfo::RemoveTriangle

(name invented, from what it does)
================
*/
// FUNCTION: STBC 0x004b4660
void MetaSurfacePolygonizer::TriShapeInfo::RemoveTriangle( unsigned short triangle ) {
	if ( !removedTriangles.TestAndSet( triangle ) ) {
		RemoveTouched( triangle );
		if ( !foldedTriangles.IsSet( triangle ) ) {
			HideTri( triangle );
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
bool MetaSurfacePolygonizer::Preprocess( NiTriShape *shape, int triangle, unsigned short &corner, unsigned short &corner1,
										  unsigned short &corner2, TriShapeInfo **piece ) {
	if ( corner == corner1 ) {
		TriShapeInfo *found = *piece;
		if ( found == NULL ) {
			found = GetTrisShapeInfo( shape );
			*piece = found;
		}
		if ( found != NULL && found->IsTriangleTouched( triangle ) ) {
			corner1 = found->triList[triangle * 3 + 1];
			corner2 = found->triList[triangle * 3 + 2];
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
bool MetaSurfacePolygonizer::PointInHole( TriShapeInfo *piece, NiPoint3 &point ) {
	NiAVObject *object = piece->shape;
	NiPoint3 world = object->GetWorldRotate() * ( object->GetWorldScale() * point ) + object->GetWorldTranslate();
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
MetaSurfacePolygonizer::UnhideTris

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x004b4b10
void MetaSurfacePolygonizer::UnhideTris( void ) {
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
void MetaSurfacePolygonizer::AddVolume( MetaVolume *volume ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented TriShapeInfo::AddTouched (DecRefCount out of line in the delete loop, 0x4B4E05)
	NiTArray<TriCollection *> lists( 1, 1 );
	NiPoint3 center = ( volume->GetBoxMin() + volume->GetBoxMax() ) * 0.5f;
	// the root before the world centre, as DamageTool.exe 0x40DB33
	float radius = sqrtf( volume->radiusSquared );
	NiPoint3 worldCenter = model->GetWorldRotate() * ( center * model->GetWorldScale() ) + model->GetWorldTranslate();
	float worldRadius = radius * model->GetWorldScale();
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
					piece->AddTouched( triangle );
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
void MetaSurfacePolygonizer::Refresh( bool force ) {
	// MATCH-PENDING: R17, the two sums go through the invented MetaVolume::SumStrengths, and its parameter order (the count before the volumes, as ProcessMesh takes them) is shown only by the order of two reloads (0x4B538F); written out here 99.8
	if ( !damageGeometryEnabled || ( !force && !needsRefresh ) ) {
		return;
	}
	NiTListIterator pos = pieces.GetHeadPos();
	while ( pos ) {
		TriShapeInfo *piece = pieces.GetNext( pos );
		if ( !( piece->flags & 1 ) ) {
			continue;
		}
		baseFeatures->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
		baseFeatures->SetBaseTriBuffer( 0, NULL );
		damageFeatures->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
		damageFeatures->SetBaseTriBuffer( 0, NULL );
		if ( generateHoleGeometry ) {
			holeFeatures->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
			holeFeatures->SetBaseTriBuffer( 0, NULL );
		}
		unsigned short triangleCount = piece->touchedCount;
		NiTriShape *shape = piece->shape;
		if ( piece->volumes.GetSize() > 0 ) {
			// the piece's volumes in an array (DamageTool.exe's sppLiveVolumes and siLiveVolumeSize)
			// DATA: STBC 0x00983bd0 _?liveVolumes@?BA@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4PAPAVMetaVolume@@A
			static MetaVolume **liveVolumes;
			// DATA: STBC 0x00983bd4 _?liveVolumeSize@?BA@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4IA
			static unsigned int liveVolumeSize;
			int volumeCount = 0;
			if ( liveVolumeSize < piece->volumes.GetSize() ) {
				delete [] liveVolumes;
				liveVolumes = new MetaVolume *[piece->volumes.GetSize()];
				liveVolumeSize = piece->volumes.GetSize();
			}
			MetaVolume **volumes = liveVolumes;
			NiTListIterator volumePos = piece->volumes.GetHeadPos();
			while ( volumePos ) {
				volumes[volumeCount++] = piece->volumes.GetNext( volumePos );
			}

			NiTriShapeData *data = shape->GetShapeData();
			NiPoint2 *textures = data->GetTextures();
			NiPoint3 *vertices = data->GetVertices();
			NiPoint3 *normals = data->GetNormals();

			// per vertex: its weight, three vertex indices (0xFFFF for
			// none) and whether it is weighed yet (DamageTool.exe's
			// spMeshVertBuffer and siMeshVertBufferSize)
			// DATA: STBC 0x00983bd8 _?meshVertBuffer@?BF@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4PAEA
			static unsigned char *meshVertBuffer;
			// DATA: STBC 0x00983bdc _?meshVertBufferSize@?BF@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4HA
			static int meshVertBufferSize;
			unsigned short vertexCount = piece->shape->GetShapeData()->GetVertexCount();
			if ( meshVertBufferSize < vertexCount ) {
				delete [] meshVertBuffer;
				meshVertBuffer = new unsigned char[vertexCount * 11];
				meshVertBufferSize = vertexCount;
			}
			float *weights = (float *)meshVertBuffer;
			int weightSize = vertexCount * sizeof( float );
			unsigned short *remap0 = (unsigned short *)( meshVertBuffer + weightSize );
			int remapSize = vertexCount * 3 * sizeof( unsigned short );
			memset( remap0, 0xFF, remapSize );
			unsigned short *remap1 = remap0 + vertexCount;
			unsigned short *remap2 = remap1 + vertexCount;
			bool *weighed = (bool *)( meshVertBuffer + remapSize + weightSize );
			memset( weighed, 0, vertexCount );

			// per touched triangle: whether it is large (largeTriangles) and
			// whether the polygonizer's grid cuts it (cutTriangles), its
			// corners and the flags ProcessMesh gives it (DamageTool.exe's
			// spMeshTriBuffer and suiMeshTriBufferSize)
			// DATA: STBC 0x00983b60 _?largeTriangles@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4UDamageBitArray@@A
			static DamageBitArray largeTriangles;
			// DATA: STBC 0x00983b90 _?gridTriangles@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4UDamageBitArray@@A
			static DamageBitArray gridTriangles;
			// DATA: STBC 0x00983be0 _?meshTriBuffer@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4PAGA
			static unsigned short *meshTriBuffer;
			// DATA: STBC 0x00983ba0 _?meshTriBufferSize@?BI@??Refresh@MetaSurfacePolygonizer@@QAEX_N@Z@4IA
			static unsigned int meshTriBufferSize;
			if ( triangleCount > meshTriBufferSize ) {
				delete [] meshTriBuffer;
				meshTriBuffer = new unsigned short[triangleCount * 4];
				meshTriBufferSize = triangleCount;
				largeTriangles.SetSize( triangleCount );
				gridTriangles.SetSize( triangleCount );
			}
			unsigned short *triangles = meshTriBuffer;
			unsigned short *triangleFlags = meshTriBuffer + triangleCount * 3;
			memset( triangleFlags, 0, triangleCount * sizeof( unsigned short ) );
			largeTriangles.ClearAll();
			gridTriangles.ClearAll();

			unsigned short count = 0;
			for ( unsigned short i = 0; i < triangleCount; i++ ) {
				unsigned short triangle = piece->touchedList[i];
				if ( !piece->foldedTriangles.IsSet( triangle ) ) {
					piece->HideTri( triangle );
				}
				if ( piece->cutTriangles.IsSet( triangle ) ) {
					gridTriangles.Set( i );
					if ( piece->largeTriangles.IsSet( triangle ) ) {
						largeTriangles.Set( i );
						for ( unsigned short k = 0; k < 3; k++ ) {
							triangles[count * 3 + k] = piece->triList[triangle * 3 + k];
						}
					} else {
						for ( unsigned short k = 0; k < 3; k++ ) {
							unsigned short corner = piece->triList[triangle * 3 + k];
							if ( !weighed[corner] ) {
								if ( piece->removedVertices.IsSet( corner ) ) {
									weights[corner] = damageLevel * 1.1f;
								} else {
									weights[corner] = MetaVolume::SumStrengths( vertices[corner], volumeCount, volumes );
								}
								weighed[corner] = true;
							}
							triangles[count * 3 + k] = corner;
						}
					}
				} else {
					if ( piece->largeTriangles.IsSet( triangle ) ) {
						largeTriangles.Set( i );
					}
					for ( unsigned short k = 0; k < 3; k++ ) {
						unsigned short corner = piece->triList[triangle * 3 + k];
						if ( !weighed[corner] ) {
							weights[corner] = MetaVolume::SumStrengths( vertices[corner], volumeCount, volumes );
							weighed[corner] = true;
						}
						triangles[count * 3 + k] = corner;
					}
				}
				count++;
			}
			ProcessMesh( remap0, remap1, remap2, &gridTriangles, &largeTriangles, count, triangles, triangleFlags, weights, vertices,
						   textures, normals, volumeCount, volumes, true );
		}
		CollectFeatures( piece );
		piece->flags &= ~1;
	}
	model->Update( 0.0f );
	needsRefresh = false;
}
// The exit-time destructors of the two static bit arrays.
// FUNCTION: STBC 0x004b5620 _$E246
// FUNCTION: STBC 0x004b5630 _$E245

/*
================
MetaSurfacePolygonizer::CollectFeatures

Replaces the piece's damage shapes with ones built from the shared meshes:
baseFeatures under baseNode and, unless generateHoleGeometry, its back faces with the
texture coordinates scaled by 5 under insideNode; damageFeatures under damageNode,
two-sided unless generateHoleGeometry; holeFeatures, with generateHoleGeometry, under holeNode.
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
	if ( baseFeatures->GetVertexCount() > 0 ) {
		int vertexCount = baseFeatures->GetVertexCount();
		int triangleCount = baseFeatures->GetTriangleCount();
		NiPoint3 *vertices = new NiPoint3[vertexCount];
		NiPoint2 *textures = new NiPoint2[vertexCount];
		NiPoint3 *normals = new NiPoint3[vertexCount];
		NiColorA *colors = new NiColorA[vertexCount];
		baseFeatures->CollectVerts( vertices, textures, normals, colors );
		unsigned short *triList = new unsigned short[triangleCount * 3];
		baseFeatures->CollectTris( triList );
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
	if ( damageFeatures->GetVertexCount() > 0 ) {
		int damageCount = damageFeatures->GetVertexCount();
		int triangleCount = damageFeatures->GetTriangleCount();
		NiPoint3 *vertices = new NiPoint3[damageCount];
		NiPoint2 *textures = new NiPoint2[damageCount];
		if ( !generateHoleGeometry ) {
			unsigned short *triList = new unsigned short[triangleCount * 6];
			damageFeatures->CollectVerts( vertices, textures, NULL, NULL );
			damageFeatures->CollectTris( triList );
			for ( int i = 0; i < triangleCount; i++ ) {
				triList[( triangleCount + i ) * 3] = triList[i * 3];
				triList[( triangleCount + i ) * 3 + 1] = triList[i * 3 + 2];
				triList[( triangleCount + i ) * 3 + 2] = triList[i * 3 + 1];
			}
			piece->damageShape = new NiTriShape( damageCount, vertices, NULL, NULL, textures, triangleCount * 2, triList );
		} else {
			unsigned short *triList = new unsigned short[triangleCount * 3];
			damageFeatures->CollectVerts( vertices, textures, NULL, NULL );
			damageFeatures->CollectTris( triList );
			piece->damageShape = new NiTriShape( damageCount, vertices, NULL, NULL, textures, triangleCount, triList );
		}
		damageNode->AttachChild( piece->damageShape, true );
		piece->damageShape->UpdateProperties();
		piece->damageShape->UpdateEffects();
		damageFeatures->Reset();
	} else {
		piece->damageShape = NULL;
	}

	if ( piece->holeShape != NULL && piece->holeShape->GetParent() != NULL ) {
		piece->holeShape->GetParent()->DetachChild( piece->holeShape );
	}
	if ( generateHoleGeometry && holeFeatures->GetVertexCount() > 0 ) {
		int holeCount = holeFeatures->GetVertexCount();
		int triangleCount = holeFeatures->GetTriangleCount();
		NiPoint3 *vertices = new NiPoint3[holeCount];
		NiPoint2 *textures = new NiPoint2[holeCount];
		unsigned short *triList = new unsigned short[triangleCount * 3];
		holeFeatures->CollectVerts( vertices, textures, NULL, NULL );
		holeFeatures->CollectTris( triList );
		piece->holeShape = new NiTriShape( holeCount, vertices, NULL, NULL, textures, triangleCount, triList );
		holeNode->AttachChild( piece->holeShape, true );
		piece->holeShape->UpdateProperties();
		holeFeatures->Reset();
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
bool MetaSurfacePolygonizer::SubdivideTri( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2, bool inGrid,
										  const unsigned short *triangle, unsigned short &flags, const NiPoint3 *vertices, const NiPoint2 *textures,
										  const NiPoint3 *normals, unsigned int volumeCount, MetaVolume **volumes ) {
	// MATCH-PENDING: R17, the bare block around the tail is shown only by the frame: it opens the edge maps' scope after the sampling loops, where edges1 shares normal0's slot
	int corner0 = triangle[0];
	const NiPoint3 &vertex0 = vertices[corner0];
	int corner1 = triangle[1];
	const NiPoint3 &vertex1 = vertices[corner1];
	int corner2 = triangle[2];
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
	for ( int bits = 0; count != 0; bits++ ) {
		count /= 2;
	}
	int steps = 1 << ( bits - 1 );
	int sampleCount = ( ( steps + 1 ) * ( steps + 1 ) + 1 + steps ) / 2;

	// the samples' weights; this buffer and the next two and their sizes have DamageTool.exe's names
	// (spTesSampleBuffer, spTriBuffer, spVertBuffer; siTesSampleBufferSize, siTriBufferSize, siVertBufferSize)
	// DATA: STBC 0x00983be4 _?tesSampleBuffer@?BH@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4PAMA
	static float *tesSampleBuffer;
	// DATA: STBC 0x00983be8 _?tesSampleBufferSize@?BH@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4HA
	static int tesSampleBufferSize;
	if ( tesSampleBufferSize < sampleCount ) {
		delete [] tesSampleBuffer;
		tesSampleBuffer = new float[sampleCount];
		tesSampleBufferSize = sampleCount;
	}
	float *weights = tesSampleBuffer;
	memset( weights, 0, sampleCount * sizeof( float ) );
	int triangleCount = steps * steps;
	// DATA: STBC 0x00983bec _?triBuffer@?BK@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4PAGA
	static unsigned short *triBuffer;
	// DATA: STBC 0x00983bf0 _?triBufferSize@?BK@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4HA
	static int triBufferSize;
	if ( triBufferSize < triangleCount ) {
		delete [] triBuffer;
		triBuffer = new unsigned short[triangleCount * 4];
		triBufferSize = triangleCount;
	}
	unsigned short *sampleTriangle = triBuffer;
	// per sample: its point, texture coordinates and normal, three
	// remaps, and its class (1 none, 2 below scorchLevel, 4 below damageLevel,
	// 8 whole)
	// DATA: STBC 0x00983bf4 _?vertBuffer@?BN@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4PAEA
	static unsigned char *vertBuffer;
	// DATA: STBC 0x00983bf8 _?vertBufferSize@?BN@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4HA
	static int vertBufferSize;
	// DATA: STBC 0x00983bfc _?sampleClasses@?BN@??SubdivideTri@MetaSurfacePolygonizer@@IAE_NPAG00_NPBGAAGPBVNiPoint3@@PBVNiPoint2@@4IPAPAVMetaVolume@@@Z@4PAEA
	static unsigned char *sampleClasses;
	if ( vertBufferSize < sampleCount ) {
		delete [] vertBuffer;
		vertBuffer = new unsigned char[sampleCount * 38];
		vertBufferSize = sampleCount;
		delete [] sampleClasses;
		sampleClasses = new unsigned char[sampleCount];
	}
	NiPoint3 *points = (NiPoint3 *)vertBuffer;
	NiPoint2 *sampleTextures = (NiPoint2 *)( vertBuffer + sampleCount * sizeof( NiPoint3 ) );
	NiPoint3 *sampleNormals = (NiPoint3 *)( vertBuffer + sampleCount * ( sizeof( NiPoint3 ) + sizeof( NiPoint2 ) ) );
	unsigned char *classes = sampleClasses;

	float stepCount = (float)steps;
	NiPoint3 stepU = ( vertex1 - vertex0 ) / stepCount;
	NiPoint3 stepV = ( vertex2 - vertex0 ) / stepCount;
	NiPoint2 textureStepU = ( texture1 - texture0 ) / stepCount;
	NiPoint2 textureStepV = ( texture2 - texture0 ) / stepCount;
	NiPoint3 normalStepU = ( normal1 - normal0 ) / stepCount;
	NiPoint3 normalStepV = ( normal2 - normal0 ) / stepCount;
	int sample = 0;
	flags = 1;
	int i;
	if ( !inGrid ) {
		for ( i = 0; i < steps + 1; i++ ) {
			float row = (float)i;
			NiPoint3 point = vertex0 + stepV * row;
			NiPoint2 texture = texture0 + textureStepV * row;
			NiPoint3 normal = normal0 + normalStepV * row;
			for ( int j = 0; j < steps + 1 - i; j++, sample++ ) {
				weights[sample] = MetaVolume::SumStrengths( point, volumeCount, volumes );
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
				flags |= classes[sample];
			}
		}
		if ( flags == 1 ) {
			return false;
		} else if ( flags == 4 || flags == 8 || flags == 2 ) {
			return false;
		}
	} else {
		NiPoint3 cell = ( vertex0 - grid->GetOrigin() ) / grid->GetCellSize();
		NiPoint3 cellStepV = stepV / grid->GetCellSize();
		NiPoint3 cellStepU = stepU / grid->GetCellSize();
		for ( i = 0; i < steps + 1; i++ ) {
			float row = (float)i;
			NiPoint3 point = vertex0 + stepV * row;
			NiPoint2 texture = texture0 + textureStepV * row;
			NiPoint3 normal = normal0 + normalStepV * row;
			NiPoint3 cellPoint = cell + cellStepV * row;
			for ( int j = 0; j < steps + 1 - i; j++, sample++ ) {
				if ( !grid->IsSet( (unsigned short)cellPoint.x, (unsigned short)cellPoint.y, (unsigned short)cellPoint.z ) ) {
					weights[sample] = damageLevel * 1.1f;
					flags |= 8;
					classes[sample] = 8;
				} else {
					weights[sample] = MetaVolume::SumStrengths( point, volumeCount, volumes );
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
					flags |= classes[sample];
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

	{
		// the small triangles, row by row
		int index = 0;
		int corner = 0;
		for ( i = 0; i < steps + 1; i++ ) {
			int rowLength = steps + 1 - i;
			for ( int j = 0; j < rowLength; index++, j++ ) {
				if ( i < steps ) {
					if ( j < rowLength - 1 ) {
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
		}

		unsigned short *sampleRemap0 = (unsigned short *)( vertBuffer + sampleCount * ( sizeof( NiPoint3 ) * 2 + sizeof( NiPoint2 ) ) );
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
		for ( unsigned short t = 0; t < triangleCount; t++ ) {
			ProcessTri( sampleRemap0, sampleRemap1, sampleRemap2, &edges0, &edges1, &edges2, sampleTriangle, weights, points,
						   sampleTextures, sampleNormals );
			sampleTriangle += 3;
		}
		return true;
	}
}

/*
================
The cutting tables

A triangle's six points: corner k at 2k, the point where the edge from
corner k to corner k + 1 crosses the threshold at 2k + 1. Indexed by the
bits of the corners below the threshold: which edges cross it, and the up
to two triangles that cover the part below it (0xFFFF after the last).
The complement's entry covers the part above. The names are
DamageTool.exe's (EdgeNeeds, TriNeeds).
================
*/
// DATA: STBC 0x0088c620
static const unsigned char edgeNeeds[8][3] = {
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
static const short triNeeds[8][2][3] = {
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
		return;
	}
	if ( NiAbs( threshold - weight1 ) < 0.001f ) {
		point = point1;
		texture = texture1;
		return;
	}
	float t;
	if ( NiAbs( weight0 - weight1 ) < 0.001f ) {
		t = 0.5f;
	} else {
		t = ( threshold - weight0 ) / ( weight1 - weight0 );
	}
	point = point0 + t * ( point1 - point0 );
	texture = texture0 + t * ( texture1 - texture0 );
}

/*
================
CutEdge

(invented) The same with the normals; the outputs come first: retail takes
their addresses after the sources' (0x4B74D1 to 0x4B7504).
================
*/
inline void CutEdge( NiPoint3 &point, NiPoint2 &texture, NiPoint3 &normal, const NiPoint3 &point0, const NiPoint3 &point1,
					 const NiPoint2 &texture0, const NiPoint2 &texture1, const NiPoint3 &normal0, const NiPoint3 &normal1,
					 float weight0, float weight1, float threshold ) {
	if ( NiAbs( threshold - weight0 ) < 0.001f ) {
		point = point0;
		texture = texture0;
		normal = normal0;
		return;
	}
	if ( NiAbs( threshold - weight1 ) < 0.001f ) {
		point = point1;
		texture = texture1;
		normal = normal1;
		return;
	}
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

/*
================
MetaSurfacePolygonizer::ProcessTri

The part of the triangle whose weights fall below scorchLevel goes into
baseFeatures, its corners darker the closer they are to the threshold; the
rest is cut again by damageLevel into damageFeatures (and holeFeatures with
generateHoleGeometry). Returns 2 when baseFeatures got a triangle, with the flags of the
second cut.
================
*/
// FUNCTION: STBC 0x004b71e0
unsigned short MetaSurfacePolygonizer::ProcessTri( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2,
													EdgeMap *edges0, EdgeMap *edges1, EdgeMap *edges2,
													const unsigned short *triangle, const float *weights, const NiPoint3 *vertices, const NiPoint2 *textures,
													const NiPoint3 *normals ) {
	// MATCH-PENDING: R17, exact through the invented EdgeKey (budget only: written out in place 58.7), as ProcessDamageAndHoleTri. CutEdge's level and its order are shown by retail: both weights copied by fld/fstp into frame slots (0x4B7483, 0x4B7491), the outputs' addresses taken last (0x4B74D1 to 0x4B7504)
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
				remap0[corner] = indices[slot] = baseFeatures->PushVert( &vertices[corner], &textures[corner], &normals[corner], &color );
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
		if ( edgeNeeds[below][k] ) {
			unsigned short next = triangle[( k + 1 ) % 3];
			CutEdge( points[slot], pointTextures[slot], pointNormals[slot], vertices[corner], vertices[next], textures[corner],
					 textures[next], normals[corner], normals[next], weights[corner], weights[next], scorchLevel );
			pointWeights[slot] = scorchLevel;
			keys[slot] = EdgeKey( corner, next );
			if ( !edges0->GetAt( keys[slot], indices[slot] ) ) {
				NiColorA black( 0.0f, 0.0f, 0.0f, 1.0f );
				indices[slot] = baseFeatures->PushVert( &points[slot], &pointTextures[slot], &pointNormals[slot], &black );
				edges0->AddEdge( keys[slot], indices[slot] );
			}
		}
		slot++;
	}

	int i;
	for ( i = 0; i < 2; i++ ) {
		if ( triNeeds[below][i][0] == -1 ) {
			break;
		}
		baseFeatures->PushTri( indices[triNeeds[below][i][0]], indices[triNeeds[below][i][1]], indices[triNeeds[below][i][2]] );
		result |= 2;
	}
	unsigned int above = ~below & 7;
	if ( generateHoleGeometry ) {
		for ( i = 0; i < 2; i++ ) {
			if ( triNeeds[above][i][0] == -1 ) {
				break;
			}
			result |= ProcessDamageAndHoleTri( remap1, remap2, edges1, edges2, (const unsigned short *)triNeeds[above][i], keys, pointWeights,
											   points, pointTextures );
		}
	} else {
		for ( i = 0; i < 2; i++ ) {
			if ( triNeeds[above][i][0] == -1 ) {
				break;
			}
			result |= ProcessDamageTri( remap1, edges1, (const unsigned short *)triNeeds[above][i], keys, pointWeights, points, pointTextures );
		}
	}
	return result;
}

/*
================
MetaSurfacePolygonizer::ProcessDamageAndHoleTri

The second cut with generateHoleGeometry: the part of the polygon below damageLevel
goes into damageFeatures, the part above into holeFeatures, both with the
texture coordinates scaled by 5.
================
*/
// FUNCTION: STBC 0x004b79c0
unsigned short MetaSurfacePolygonizer::ProcessDamageAndHoleTri( unsigned short *remap1, unsigned short *remap2, EdgeMap *edges1,
													EdgeMap *edges2, const unsigned short *corners, const __int64 *keys,
													const float *weights, const NiPoint3 *points, const NiPoint2 *textures ) {
	// MATCH-PENDING: R17, exact through the invented EdgeKey (budget only) and the two tests' `!= 0`, which the budget alone shows with the three pointers apart (plain tests 86.7). EdgeMap::AddEdge counts (user's ruling, 2026-12-06): a compiler rule shows an inline level around the corners' SetAt (retail and DamageTool both call SetAt out of line at the corners and expand it at the later cut, which no top-level site can do, the top-level budget never rising); its name, extent and use at the cut are invented; CutEdge's level is shown by retail's fld/fstp copies of both weights into frame slots (by-value parameters)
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
		if ( ( below & ( 1 << k ) ) != 0 ) {
			if ( keys[point] < 0xFFFF ) {
				if ( remap1[keys[point]] == 0xFFFF ) {
					NiPoint2 texture = textures[point] * 5.0f;
					remap1[keys[point]] = indices1[slot] = damageFeatures->PushVert( &points[point], &texture, NULL, NULL );
				} else {
					indices1[slot] = remap1[keys[point]];
				}
			} else if ( !edges1->GetAt( keys[point], indices1[slot] ) ) {
				NiPoint2 texture = textures[point] * 5.0f;
				indices1[slot] = damageFeatures->PushVert( &points[point], &texture, NULL, NULL );
				edges1->AddEdge( keys[point], indices1[slot] );
			}
		} else {
			if ( keys[point] <= 0xFFFF ) {
				if ( remap2[keys[point]] == 0xFFFF ) {
					NiPoint2 texture = textures[point] * 5.0f;
					remap2[keys[point]] = indices2[slot] = holeFeatures->PushVert( &points[point], &texture, NULL, NULL );
				} else {
					indices2[slot] = remap2[keys[point]];
				}
			} else if ( !edges2->GetAt( keys[point], indices2[slot] ) ) {
				NiPoint2 texture = textures[point] * 5.0f;
				indices2[slot] = holeFeatures->PushVert( &points[point], &texture, NULL, NULL );
				edges2->AddEdge( keys[point], indices2[slot] );
			}
		}
		slot++;
		if ( edgeNeeds[below][k] != 0 ) {
			unsigned short next = corners[( k + 1 ) % 3];
			__int64 key = EdgeKey( keys[point], keys[next] );
			if ( !edges1->GetAt( key, indices1[slot] ) ) {
				NiPoint3 edgePoint;
				NiPoint2 texture;
				CutEdge( points[point], points[next], textures[point], textures[next], weights[point], weights[next], damageLevel,
						 edgePoint, texture );
				texture *= 5.0f;
				indices1[slot] = damageFeatures->PushVert( &edgePoint, &texture, NULL, NULL );
				indices2[slot] = holeFeatures->PushVert( &edgePoint, &texture, NULL, NULL );
				edges1->AddEdge( key, indices1[slot] );
				edges2->AddEdge( key, indices2[slot] );
			} else {
				edges2->GetAt( key, indices2[slot] );
			}
		}
		slot++;
	}

	int i;
	const short *triangle = triNeeds[below][0];
	for ( i = 0; i < 2; i++, triangle += 3 ) {
		if ( triangle[0] == -1 ) {
			break;
		}
		damageFeatures->PushTri( indices1[triangle[0]], indices1[triangle[1]], indices1[triangle[2]] );
		result |= 4;
	}
	triangle = triNeeds[~below & 7][0];
	for ( i = 0; i < 2; i++, triangle += 3 ) {
		if ( triangle[0] == -1 ) {
			break;
		}
		holeFeatures->PushTri( indices2[triangle[0]], indices2[triangle[1]], indices2[triangle[2]] );
		result |= 8;
	}
	return result;
}

/*
================
MetaSurfacePolygonizer::ProcessDamageTri

The second cut without generateHoleGeometry: the part of the polygon below damageLevel
goes into damageFeatures with the texture coordinates scaled by 5. Returns 4
when damageFeatures got a triangle, with 8 when a part lies above.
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
		if ( ( below & ( 1 << k ) ) != 0 ) {
			if ( keys[point] < 0xFFFF ) {
				if ( remap1[keys[point]] == 0xFFFF ) {
					NiPoint2 texture = textures[point] * 5.0f;
					indices[slot] = damageFeatures->PushVert( &points[point], &texture, NULL, NULL );
					remap1[keys[point]] = indices[slot];
				} else {
					indices[slot] = remap1[keys[point]];
				}
			} else if ( !edges1->GetAt( keys[point], indices[slot] ) ) {
				NiPoint2 texture = textures[point] * 5.0f;
				indices[slot] = damageFeatures->PushVert( &points[point], &texture, NULL, NULL );
				edges1->AddEdge( keys[point], indices[slot] );
			}
		}
		slot++;
		if ( edgeNeeds[below][k] != 0 ) {
			unsigned short next = corners[( k + 1 ) % 3];
			__int64 key = EdgeKey( keys[point], keys[next] );
			if ( !edges1->GetAt( key, indices[slot] ) ) {
				NiPoint3 edgePoint;
				NiPoint2 texture;
				CutEdge( points[point], points[next], textures[point], textures[next], weights[point], weights[next], damageLevel,
						 edgePoint, texture );
				texture *= 5.0f;
				indices[slot] = damageFeatures->PushVert( &edgePoint, &texture, NULL, NULL );
				edges1->AddEdge( key, indices[slot] );
			}
		}
		slot++;
	}

	for ( int i = 0; i < 2; i++ ) {
		if ( triNeeds[below][i][0] == -1 ) {
			break;
		}
		damageFeatures->PushTri( indices[triNeeds[below][i][0]], indices[triNeeds[below][i][1]], indices[triNeeds[below][i][2]] );
		result |= 4;
	}
	if ( triNeeds[~below & 7][0][0] != -1 ) {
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
MetaSurfacePolygonizer::TriShapeInfo *MetaSurfacePolygonizer::GetTrisShapeInfo( NiTriShape *shape ) {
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
void MetaSurfacePolygonizer::SetUpSceneGraph( NiNode *model_, NiTextureProperty *property0, NiTextureProperty *property1, NiTextureProperty *property2 ) {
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
bool MetaSurfacePolygonizer::IsTriangleOutsideGrid( const NiPoint3 *triangle ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented DamageVoxelGrid::GetCellSize and GetOrigin (three constructors out of line, 0x4B98DE), and only the registers IsSet's index local (DamageVoxelGrid.h)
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
bool MetaSurfacePolygonizer::IsTrianglePartlyOutsideGrid( const NiPoint3 *triangle ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented DamageVoxelGrid::GetCellSize and GetOrigin (three constructors out of line, 0x4B98DE), and only the registers IsSet's index local (DamageVoxelGrid.h)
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
		// MATCH-PENDING: R17, the pointer local is shown only by the bytes (its address is one distinct expression more before the test, which puts IsSet's byteIndex first in the address sort: retail's [esi + eax]); OBBRoot's collision test holds the same array through a DamageBitArray pointer of this name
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
void MetaSurfacePolygonizer::ProcessMesh( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2,
										  DamageBitArray *gridTriangles, DamageBitArray *largeTriangles, unsigned short triangleCount,
										  const unsigned short *triangles, unsigned short *triangleFlags, const float *weights, const NiPoint3 *vertices,
										  const NiPoint2 *textures, const NiPoint3 *normals, unsigned int volumeCount, MetaVolume **volumes, bool ) {
	EdgeMap edges0;
	EdgeMap edges1;
	EdgeMap edges2;
	for ( unsigned short i = 0; i < triangleCount; i++ ) {
		if ( !largeTriangles->IsSet( i ) || !SubdivideTri( remap0, remap1, remap2, gridTriangles->IsSet( i ), triangles, triangleFlags[i], vertices,
							 textures, normals, volumeCount, volumes ) ) {
			triangleFlags[i] = ProcessTri( remap0, remap1, remap2, &edges0, &edges1, &edges2, triangles, weights,
											  vertices, textures, normals );
		}
		triangles += 3;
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

