// NiTriBasedGeom.cpp -- geometry objects drawn as triangles

#include "NiRTLib.h"
#include <assert.h>
#include <math.h>

#include "NiCollisionGroup.h"
#include "NiNode.h"
#include "NiOBBRoot.h"
#include "NiPick.h"
#include "NiStream.h"
#include "NiTriBasedGeom.h"
#include "NiTriIntersect.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007f1110 _$E72
// FUNCTION: STBC 0x007f1120 _$E76
// FUNCTION: STBC 0x007f1130 _$E80
// FUNCTION: STBC 0x007f1140 _$E84
// FUNCTION: STBC 0x007f1150 _$E88
// FUNCTION: STBC 0x007f1160 _$E94
// FUNCTION: STBC 0x007f1170 _$E99
// FUNCTION: STBC 0x007f1180 _$E103
// FUNCTION: STBC 0x007f11f0 _$E117
// FUNCTION: STBC 0x007f1200 _$E127
// FUNCTION: STBC 0x007f1210 _$E131
// FUNCTION: STBC 0x007f1250 _$E138

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007f10f0 _$E153
// FUNCTION: STBC 0x007f0f90 _$E17
// FUNCTION: STBC 0x007f0fb0 _$E15
// FUNCTION: STBC 0x007f0fc0 _$E23
// FUNCTION: STBC 0x007f0fe0 _$E21

// FUNCTION: STBC 0x007ef0a0 _$E145
// FUNCTION: STBC 0x007ef0c0 _$E142
// DATA: STBC 0x9A1AF8 ?rtti@NiTriBasedGeom@@2VNiRTTI@@B
const NiRTTI NiTriBasedGeom::rtti( "NiTriBasedGeom", &NiGeometry::rtti );

// DATA: STBC 0x9A1B2C ?objectsDrawn@NiTriBasedGeom@@1IA
unsigned int NiTriBasedGeom::objectsDrawn;
// DATA: STBC 0x9A1B30 ?trianglesDrawn@NiTriBasedGeom@@1IA
unsigned int NiTriBasedGeom::trianglesDrawn;
// DATA: STBC 0x9A1B34 ?verticesDrawn@NiTriBasedGeom@@1IA
unsigned int NiTriBasedGeom::verticesDrawn;

/*
================
NiTriBasedGeom::RegisterLoader
================
*/
// FUNCTION: STBC 0x7EF0E0 ?RegisterLoader@NiTriBasedGeom@@SAHXZ
NiImplementRegister( NiTriBasedGeom )

/*
================
NiTriBasedGeom::NiTriBasedGeom
================
*/
// FUNCTION: STBC 0x7EF230 ??0NiTriBasedGeom@@IAE@PAVNiTriBasedGeomData@@@Z
NiTriBasedGeom::NiTriBasedGeom( NiTriBasedGeomData *data ) : NiGeometry( data ) {
	obbRoot = 0;
}

/*
================
NiTriBasedGeom::NiTriBasedGeom
================
*/
// FUNCTION: STBC 0x7EF260 ??0NiTriBasedGeom@@IAE@XZ
NiTriBasedGeom::NiTriBasedGeom() {
	obbRoot = 0;
}

/*
================
NiTriBasedGeom::~NiTriBasedGeom
================
*/
// FUNCTION: STBC 0x7EF280 ??1NiTriBasedGeom@@UAE@XZ
NiTriBasedGeom::~NiTriBasedGeom() {
	delete obbRoot;
}

/*
================
NiTriBasedGeom::SetModelData

The bounding box tree belongs to the old data.
================
*/
// FUNCTION: STBC 0x7EF2E0
void NiTriBasedGeom::SetModelData( NiGeometryData *data ) {
	NiGeometry::SetModelData( data );
	DestroyOBB();
}

/*
================
NiTriBasedGeom::ClearStatistics
================
*/
// FUNCTION: STBC 0x7EF300
void NiTriBasedGeom::ClearStatistics() {
	objectsDrawn = 0;
	trianglesDrawn = 0;
	verticesDrawn = 0;
}

/*
================
NiTriBasedGeom::GetStatistics
================
*/
// FUNCTION: STBC 0x7EF320
void NiTriBasedGeom::GetStatistics( unsigned int &shapes, unsigned int &triangles, unsigned int &vertices ) {
	shapes = objectsDrawn;
	triangles = trianglesDrawn;
	vertices = verticesDrawn;
}

/*
================
NiTriBasedGeom::IntersectTriangle

Where a ray meets a triangle: the ray meets the triangle's plane at
distance along it (only from the front when frontOnly is set), and the
point is inside when its coordinates u and v along the two edges from
vertex0, scaled by the edges' Gram determinant, are not negative and sum
to no more than it. False when the ray runs along the plane, meets it
behind the origin, or the triangle is degenerate.
================
*/
// FUNCTION: STBC 0x7EF350 ?IntersectTriangle@NiTriBasedGeom@@SA_NABVNiPoint3@@0000_NAAV2@AAM33@Z
bool NiTriBasedGeom::IntersectTriangle( const NiPoint3 &origin, const NiPoint3 &dir, const NiPoint3 &vertex0,
										const NiPoint3 &vertex1, const NiPoint3 &vertex2, bool frontOnly,
										NiPoint3 &intersect, float &distance, float &u, float &v ) {
	NiPlane plane( vertex0, vertex1, vertex2 );
	const float tolerance = 1e-05f;
	float denom = plane.GetNormal() * dir;
	if ( frontOnly && denom > tolerance ) {
		return false;
	}
	if ( NiAbs( denom ) <= tolerance ) {
		return false;
	}
	distance = -plane.Distance( origin ) / denom;
	if ( distance < 0.0f ) {
		return false;
	}
	intersect = origin + distance * dir;

	NiPoint3 edge1 = vertex1 - vertex0;
	NiPoint3 edge2 = vertex2 - vertex0;
	float lengthSqr1 = edge1 * edge1;	// (name invented)
	float edgeDot = edge1 * edge2;
	float lengthSqr2 = edge2 * edge2;	// (name invented)
	float invLength1 = 1.0f / lengthSqr1;
	float invLength2 = 1.0f / lengthSqr2;
	float ratio1 = edgeDot * invLength1;
	float ratio2 = edgeDot * invLength2;
	float det = NiAbs( 1.0f - ratio1 * ratio2 );
	if ( NiAbs( det ) < tolerance ) {
		return false;
	}

	NiPoint3 diff = vertex0 - intersect;
	float along1 = ( edge1 * diff ) * invLength1;
	float along2 = ( edge2 * diff ) * invLength2;
	u = ratio1 * along2 - along1;
	v = ratio2 * along1 - along2;
	if ( u >= 0.0f && v >= 0.0f && u + v <= det ) {
		float invDet = 1.0f / det;
		u *= invDet;
		v *= invDet;
		return true;
	}
	return false;
}

/*
================
NiTriBasedGeom::FindIntersections

Records each triangle the ray hits, in model space, with the interpolated
texture coordinates, normal and color the pick asks for; a bound pick
records the shape itself. A pick that asks for it goes through the
bounding box tree of a shape that propagates through its boxes.
Gamebryo 1.2.2: FindIntersectionsTriBasedGeom.
================
*/
// FUNCTION: STBC 0x7EF600 ?FindIntersections@NiTriBasedGeom@@UAE_NABVNiPoint3@@0AAVNiPick@@@Z
bool NiTriBasedGeom::FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick ) {
	if ( pick.GetObserveAppCullFlag() && GetAppCulled() ) {
		return false;
	}
	if ( !FindBoundIntersect( origin, dir ) ) {
		return false;
	}

	// return if bound intersect
	if ( pick.GetIntersectType() == NiPick::BOUND_INTERSECT ) {
		NiPick::Record *record = new NiPick::Record( this );
		assert( record );
		pick.Add( record );
		return true;
	}

	if ( pick.GetUseOBBs() && GetPropagationMode() == PROPAGATE_USE_OBBS ) {
		CreateOBB( 1 );
		if ( !obbRoot ) {
			return false;
		}
		obbRoot->Transform( worldRotate, worldTranslate, worldScale );
		bool found;
		obbRoot->FindIntersections( origin, dir, pick, found, this, obbRoot->GetChangeStamp() );
		return found;
	}

	// find the ray's model space origin and direction
	NiPoint3 diff = origin - worldTranslate;
	float invWorldScale = 1.0f / worldScale;
	NiPoint3 modelOrigin = diff * worldRotate * invWorldScale;
	NiPoint3 modelDir = dir * worldRotate * invWorldScale;

	bool found = false;
	unsigned short triangles = GetActiveTriangleCount();

	for ( unsigned short i = 0; i < triangles; i++ ) {
		unsigned short i0, i1, i2;
		GetPickInfo( i, i0, i1, i2 );

		NiPoint3 intersect;
		NiPoint3 *vertices = GetPackedVertices();
		float lineParam, triParam1, triParam2;

		bool intersects = IntersectTriangle( modelOrigin, modelDir, vertices[i0], vertices[i1], vertices[i2],
											 pick.GetFrontOnly(), intersect, lineParam, triParam1, triParam2 );

		if ( intersects ) {
			found = true;
			NiPick::Record *record = new NiPick::Record( this );

			if ( pick.GetCoordinateType() == NiPick::WORLD_COORDINATES ) {
				intersect = worldScale * ( worldRotate * intersect ) + worldTranslate;
			}
			record->SetIntersection( intersect );

			record->SetDistance( lineParam );
			record->SetTriangleIndex( i );
			record->SetVertexIndices( i0, i1, i2 );

			float triParam0 = 1.0f - ( triParam1 + triParam2 );

			if ( pick.GetReturnTexture() ) {
				NiPoint2 *textures = GetPackedTextures();
				if ( textures ) {
					NiPoint2 texture = triParam0 * textures[i0] + triParam1 * textures[i1] + triParam2 * textures[i2];
					record->SetTexture( texture );
				} else {
					record->SetTexture( NiPoint2::ZERO );
				}
			} else {
				record->SetTexture( NiPoint2::ZERO );
			}

			if ( pick.GetReturnNormal() ) {
				NiPoint3 normal;
				NiPoint3 *normals = GetPackedNormals();

				if ( pick.GetReturnSmoothNormal() && normals ) {
					normal = triParam0 * normals[i0] + triParam1 * normals[i1] + triParam2 * normals[i2];
				} else {
					NiPoint3 edge0, edge1;

					edge0 = vertices[i1] - vertices[i0];
					edge1 = vertices[i2] - vertices[i0];
					normal = edge0.Cross( edge1 );
				}
				normal.Unitize();

				if ( pick.GetCoordinateType() == NiPick::WORLD_COORDINATES ) {
					normal = worldRotate * normal;
				}

				record->SetNormal( normal );
			} else {
				record->SetNormal( NiPoint3::ZERO );
			}

			if ( pick.GetReturnColor() ) {
				NiColorA *colors = GetPackedColors();
				if ( colors ) {
					NiColorA color = triParam0 * colors[i0] + triParam1 * colors[i1] + triParam2 * colors[i2];
					record->SetColor( color );
				} else {
					record->SetColor( NiColorA::WHITE );
				}
			} else {
				record->SetColor( NiColorA::WHITE );
			}

			pick.Add( record );

			if ( pick.GetPickType() == NiPick::FIND_FIRST && pick.GetSortType() == NiPick::NO_SORT ) {
				return true;
			}
		}
	}

	return found;
}

/*
================
NiTriBasedGeom::DestroyOBB
================
*/
// FUNCTION: STBC 0x7F0090
void NiTriBasedGeom::DestroyOBB() {
	delete obbRoot;
	obbRoot = 0;
}

/*
================
NiTriBasedGeom::TriTriTestIntersect

Every world triangle of this object against every world triangle of the
other, both moving.
================
*/
// FUNCTION: STBC 0x7F00B0
bool NiTriBasedGeom::TriTriTestIntersect( float deltaTime, NiTriBasedGeom *other ) {
	// thisTriCount, otherTriCount, thisTriangle, otherTriangle: (names invented; fit the /Od frame order)
	unsigned short thisTriCount = GetTriangleCount();
	unsigned short otherTriCount = other->GetTriangleCount();

	for ( unsigned short i = 0; i < thisTriCount; i++ ) {
		for ( unsigned short j = 0; j < otherTriCount; j++ ) {
			NiPoint3 *thisTriangle[3], *otherTriangle[3];
			GetWorldTriangle( i, thisTriangle[0], thisTriangle[1], thisTriangle[2] );
			other->GetWorldTriangle( j, otherTriangle[0], otherTriangle[1], otherTriangle[2] );
			NiTriIntersect intersect( thisTriangle, worldVelocity, otherTriangle, other->worldVelocity );
			if ( intersect.Test( deltaTime ) ) {
				return true;
			}
		}
	}
	return false;
}

/*
================
NiTriBasedGeom::TriTriFindIntersect

Reports each pair of world triangles that meet; a callback's nonzero
return stops the search.
================
*/
// FUNCTION: STBC 0x7F01B0
int NiTriBasedGeom::TriTriFindIntersect( float deltaTime, NiTriBasedGeom *other, bool calcNormals,
								   NiCollisionGroup::Intersect &intersect ) {
	// thisTriCount, otherTriCount, thisTriangle, otherTriangle, triangleIntersection: (names invented; fit the /Od frame order)
	unsigned short thisTriCount = GetTriangleCount();
	unsigned short otherTriCount = other->GetTriangleCount();

	for ( unsigned short i = 0; i < thisTriCount; i++ ) {
		for ( unsigned short j = 0; j < otherTriCount; j++ ) {
			NiPoint3 *thisTriangle[3], *otherTriangle[3];
			GetWorldTriangle( i, thisTriangle[0], thisTriangle[1], thisTriangle[2] );
			other->GetWorldTriangle( j, otherTriangle[0], otherTriangle[1], otherTriangle[2] );
			NiTriIntersect triangleIntersection( thisTriangle, worldVelocity, otherTriangle, other->worldVelocity );
			if ( triangleIntersection.Find( deltaTime, intersect.time, intersect.point, calcNormals, &intersect.normal0,
									&intersect.normal1 ) ) {
				int result = CollisionCallback( intersect );
				if ( result == NiCollisionGroup::TERMINATE_COLLISIONS ) {
					return NiCollisionGroup::TERMINATE_COLLISIONS;
				}
			}
		}
	}
	return NiCollisionGroup::CONTINUE_COLLISIONS;
}

/*
================
NiTriBasedGeom::TriToBndVolTestIntersect

Every world triangle of this object against the other object's world
volume; an object without a model volume never meets the triangles.
================
*/
// FUNCTION: STBC 0x7F0300
bool NiTriBasedGeom::TriToBndVolTestIntersect( float deltaTime, NiAVObject *other ) {
	// triCount, pos0, pos1, pos2: (names invented; fit the /Od frame order)
	if ( !other->GetModelABV() ) {
		return false;
	}

	NiBoundingVolume *volume = other->GetWorldABV();
	assert( volume );
	volume->UpdateWorldData( *other->GetModelABV(), other->GetWorldRotate(), other->GetWorldTranslate(),
							 other->GetWorldScale() );

	unsigned short triCount = GetTriangleCount();
	for ( unsigned short i = 0; i < triCount; i++ ) {
		NiPoint3 *pos0, *pos1, *pos2;
		GetWorldTriangle( i, pos0, pos1, pos2 );
		if ( NiBoundingVolume::TestTriIntersect( deltaTime, *volume, other->GetWorldVelocity(), *pos0, *pos1,
												 *pos2, worldVelocity ) ) {
			return true;
		}
	}
	return false;
}

/*
================
NiTriBasedGeom::TriToBndVolFindIntersect

Reports each world triangle that meets the other object's world volume,
the volume's normal first.
================
*/
// FUNCTION: STBC 0x7F03C0
int NiTriBasedGeom::TriToBndVolFindIntersect( float deltaTime, NiAVObject *other, bool calcNormals,
										 NiCollisionGroup::Intersect &intersect ) {
	// triCount, pos0, pos1, pos2: (names invented; fit the /Od frame order)
	if ( !other->GetModelABV() ) {
		return NiCollisionGroup::CONTINUE_COLLISIONS;
	}

	NiBoundingVolume *volume = other->GetWorldABV();
	assert( volume );
	volume->UpdateWorldData( *other->GetModelABV(), other->GetWorldRotate(), other->GetWorldTranslate(),
							 other->GetWorldScale() );

	unsigned short triCount = GetTriangleCount();
	for ( unsigned short i = 0; i < triCount; i++ ) {
		NiPoint3 *pos0, *pos1, *pos2;
		GetWorldTriangle( i, pos0, pos1, pos2 );
		if ( NiBoundingVolume::FindTriIntersect( deltaTime, *volume, other->GetWorldVelocity(), *pos0, *pos1,
												 *pos2, worldVelocity, intersect.time, intersect.point, calcNormals,
												 intersect.normal1, intersect.normal0 ) ) {
			int result = CollisionCallback( intersect );
			if ( result == NiCollisionGroup::TERMINATE_COLLISIONS ) {
				return NiCollisionGroup::TERMINATE_COLLISIONS;
			}
		}
	}
	return NiCollisionGroup::CONTINUE_COLLISIONS;
}

/*
================
NiTriBasedGeom::TestCollision

The bounds first; then by the two objects' propagation modes: a node
that propagates is descended, triangles meet triangles or volumes, and
two bounding box trees are tested against each other.
================
*/
// FUNCTION: STBC 0x7F04B0
bool NiTriBasedGeom::TestCollision( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 ) {
	// AnimOnly.exe 0x431052 (NiTriBasedGeom.cpp): each case returns its
	// own result and creates a missing model volume in place
	// (its GetVertices is NiGeometry's non-virtual inline, a sibling of the
	// virtual DamageTool.exe names GetPackedVertices; until that rename the
	// model data's array is read directly, the same release code)
	assert( record0.GetAVObject() == this );
	NiAVObject *other = record1.GetAVObject();
	if ( !BoundingVolumeTestIntersect( deltaTime, other ) ) {
		return false;
	}

	if ( NiIsKindOf( NiNode, other ) ) {
		NiNode *node = (NiNode *)other;
		if ( node->GetPropagationMode() != PROPAGATE_NONE ) {
			return other->TestCollision( deltaTime, record1, record0 );
		}
		switch ( GetPropagationMode() ) {
		case PROPAGATE_NONE:
			return true;
		case PROPAGATE_USE_TRIANGLES:
			UpdateWorldVertices();
			return TriToBndVolTestIntersect( deltaTime, node );
		case PROPAGATE_USE_OBBS:
			if ( !GetModelABV() ) {
				NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( GetVertexCount(), GetVertices() );
				if ( volume ) {
					SetModelSpaceBoundingVolume( volume );
					return BoundingVolumeTestIntersect( deltaTime, other );
				}
			}
			return true;
		}
		return true;
	}

	NiTriBasedGeom *otherGeom = NiDynamicCast( NiTriBasedGeom, other );
	if ( otherGeom ) {
		switch ( GetPropagationMode() ) {
		case PROPAGATE_NONE:
			switch ( otherGeom->GetPropagationMode() ) {
			case PROPAGATE_NONE:
				return true;
			case PROPAGATE_USE_TRIANGLES:
				otherGeom->UpdateWorldVertices();
				return otherGeom->TriToBndVolTestIntersect( deltaTime, this );
			case PROPAGATE_USE_OBBS:
				if ( !otherGeom->GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( otherGeom->GetVertexCount(),
																				 otherGeom->GetVertices() );
					if ( volume ) {
						otherGeom->SetModelSpaceBoundingVolume( volume );
						return BoundingVolumeTestIntersect( deltaTime, other );
					}
				}
				return true;
			}
			return true;
		case PROPAGATE_USE_TRIANGLES:
			UpdateWorldVertices();
			switch ( otherGeom->GetPropagationMode() ) {
			case PROPAGATE_NONE:
				return TriToBndVolTestIntersect( deltaTime, otherGeom );
			case PROPAGATE_USE_TRIANGLES:
				otherGeom->UpdateWorldVertices();
				return TriTriTestIntersect( deltaTime, otherGeom );
			case PROPAGATE_USE_OBBS:
				if ( !otherGeom->GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( otherGeom->GetVertexCount(),
																				 otherGeom->GetVertices() );
					if ( volume ) {
						otherGeom->SetModelSpaceBoundingVolume( volume );
					}
				}
				return TriToBndVolTestIntersect( deltaTime, otherGeom );
			}
			return true;
		case PROPAGATE_USE_OBBS:
			switch ( otherGeom->GetPropagationMode() ) {
			case PROPAGATE_NONE:
				if ( !GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( GetVertexCount(), GetVertices() );
					if ( volume ) {
						SetModelSpaceBoundingVolume( volume );
						return BoundingVolumeTestIntersect( deltaTime, other );
					}
				}
				return true;
			case PROPAGATE_USE_TRIANGLES:
				otherGeom->UpdateWorldVertices();
				if ( !GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( GetVertexCount(), GetVertices() );
					if ( volume ) {
						SetModelSpaceBoundingVolume( volume );
					}
				}
				return otherGeom->TriToBndVolTestIntersect( deltaTime, this );
			case PROPAGATE_USE_OBBS: {
				CreateOBB( record0.GetBinSize() );
				otherGeom->CreateOBB( record1.GetBinSize() );
				if ( !obbRoot ) {
					return false;
				}
				obbRoot->SetDeltaTime( deltaTime );
				obbRoot->SetVelocity( worldVelocity );
				obbRoot->Transform( worldRotate, worldTranslate, worldScale );
				NiOBBRoot *otherRoot = otherGeom->obbRoot;
				if ( !otherRoot ) {
					return false;
				}
				otherRoot->SetDeltaTime( deltaTime );
				otherRoot->SetVelocity( otherGeom->worldVelocity );
				otherRoot->Transform( otherGeom->worldRotate, otherGeom->worldTranslate, otherGeom->worldScale );
				UpdateWorldVertices();
				otherGeom->UpdateWorldVertices();
				return obbRoot->TestCollision( otherRoot, record0.GetMaxDepth(), record1.GetMaxDepth() );
			}
			}
			return true;
		}
		return true;
	}

	assert( false );
	return true;
}

/*
================
NiTriBasedGeom::FindCollisions

As TestCollision, reporting what meets to the roots' callbacks.
================
*/
// FUNCTION: STBC 0x7F0820
int NiTriBasedGeom::FindCollisions( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 ) {
	// collision: (name invented; fits the /Od frame order)
	// AnimOnly.exe 0x431592 (NiTriBasedGeom.cpp), written as TestCollision
	assert( record0.GetAVObject() == this );
	NiAVObject *other = record1.GetAVObject();
	if ( !BoundingVolumeTestIntersect( deltaTime, other ) ) {
		return NiCollisionGroup::CONTINUE_COLLISIONS;
	}

	NiCollisionGroup::Intersect collision;
	collision.root0 = record0.GetRoot();
	collision.object0 = this;
	collision.root1 = record1.GetRoot();
	collision.object1 = other;

	NiTriBasedGeom *otherGeom = NULL;
	if ( NiIsKindOf( NiNode, other ) ) {
		NiNode *node = (NiNode *)other;
		if ( node->GetPropagationMode() != PROPAGATE_NONE ) {
			return other->FindCollisions( deltaTime, record1, record0 );
		}
		switch ( GetPropagationMode() ) {
		case PROPAGATE_NONE:
			if ( BoundingVolumeFindIntersect( deltaTime, other, collision.time, collision.point, true, collision.normal0,
									 collision.normal1 ) ) {
				return CollisionCallback( collision );
			}
			return NiCollisionGroup::CONTINUE_COLLISIONS;
		case PROPAGATE_USE_TRIANGLES:
			UpdateWorldVertices();
			return TriToBndVolFindIntersect( deltaTime, node, true, collision );
		case PROPAGATE_USE_OBBS:
			if ( !GetModelABV() ) {
				NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( GetVertexCount(), GetVertices() );
				if ( volume ) {
					SetModelSpaceBoundingVolume( volume );
				}
			}
			if ( BoundingVolumeFindIntersect( deltaTime, other, collision.time, collision.point, true, collision.normal0,
									 collision.normal1 ) ) {
				return CollisionCallback( collision );
			}
			return NiCollisionGroup::CONTINUE_COLLISIONS;
		}
		return NiCollisionGroup::CONTINUE_COLLISIONS;
	}

	otherGeom = NiDynamicCast( NiTriBasedGeom, other );
	if ( otherGeom ) {
		switch ( GetPropagationMode() ) {
		case PROPAGATE_NONE:
			switch ( otherGeom->GetPropagationMode() ) {
			case PROPAGATE_NONE:
				if ( BoundingVolumeFindIntersect( deltaTime, other, collision.time, collision.point, true, collision.normal0,
										 collision.normal1 ) ) {
					return CollisionCallback( collision );
				}
				return NiCollisionGroup::CONTINUE_COLLISIONS;
			case PROPAGATE_USE_TRIANGLES:
				otherGeom->UpdateWorldVertices();
				return otherGeom->TriToBndVolFindIntersect( deltaTime, this, true, collision );
			case PROPAGATE_USE_OBBS:
				if ( !otherGeom->GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( otherGeom->GetVertexCount(),
																				 otherGeom->GetVertices() );
					if ( volume ) {
						otherGeom->SetModelSpaceBoundingVolume( volume );
					}
				}
				if ( BoundingVolumeFindIntersect( deltaTime, other, collision.time, collision.point, true, collision.normal0,
										 collision.normal1 ) ) {
					return CollisionCallback( collision );
				}
				return NiCollisionGroup::CONTINUE_COLLISIONS;
			}
			break;
		case PROPAGATE_USE_TRIANGLES:
			UpdateWorldVertices();
			switch ( otherGeom->GetPropagationMode() ) {
			case PROPAGATE_NONE:
				return TriToBndVolFindIntersect( deltaTime, otherGeom, true, collision );
			case PROPAGATE_USE_TRIANGLES:
				otherGeom->UpdateWorldVertices();
				return TriTriFindIntersect( deltaTime, otherGeom, true, collision );
			case PROPAGATE_USE_OBBS:
				if ( !otherGeom->GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( otherGeom->GetVertexCount(),
																				 otherGeom->GetVertices() );
					if ( volume ) {
						otherGeom->SetModelSpaceBoundingVolume( volume );
					}
				}
				return TriToBndVolFindIntersect( deltaTime, otherGeom, true, collision );
			}
			break;
		case PROPAGATE_USE_OBBS:
			switch ( otherGeom->GetPropagationMode() ) {
			case PROPAGATE_NONE:
				if ( !GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( GetVertexCount(), GetVertices() );
					if ( volume ) {
						SetModelSpaceBoundingVolume( volume );
					}
				}
				if ( BoundingVolumeFindIntersect( deltaTime, other, collision.time, collision.point, true, collision.normal0,
										 collision.normal1 ) ) {
					return CollisionCallback( collision );
				}
				return NiCollisionGroup::CONTINUE_COLLISIONS;
			case PROPAGATE_USE_TRIANGLES:
				otherGeom->UpdateWorldVertices();
				if ( !GetModelABV() ) {
					NiBoundingVolume *volume = NiBoundingVolume::ConvertToBoxBV( GetVertexCount(), GetVertices() );
					if ( volume ) {
						SetModelSpaceBoundingVolume( volume );
					}
				}
				return otherGeom->TriToBndVolFindIntersect( deltaTime, this, true, collision );
			case PROPAGATE_USE_OBBS: {
				CreateOBB( record0.GetBinSize() );
				otherGeom->CreateOBB( record1.GetBinSize() );
				if ( !obbRoot ) {
					return NiCollisionGroup::CONTINUE_COLLISIONS;
				}
				obbRoot->SetDeltaTime( deltaTime );
				obbRoot->SetVelocity( worldVelocity );
				obbRoot->Transform( worldRotate, worldTranslate, worldScale );
				NiOBBRoot *otherRoot = otherGeom->obbRoot;
				if ( !otherRoot ) {
					return NiCollisionGroup::CONTINUE_COLLISIONS;
				}
				otherRoot->SetDeltaTime( deltaTime );
				otherRoot->SetVelocity( otherGeom->worldVelocity );
				otherRoot->Transform( otherGeom->worldRotate, otherGeom->worldTranslate, otherGeom->worldScale );
				UpdateWorldVertices();
				otherGeom->UpdateWorldVertices();
				if ( obbRoot->FindCollisions( otherRoot, record0.GetRoot(), record1.GetRoot(), record0.GetAVObject(),
											  record1.GetAVObject(), record0.GetMaxDepth(),
											  record1.GetMaxDepth() ) == NiCollisionGroup::TERMINATE_COLLISIONS ) {
					return NiCollisionGroup::TERMINATE_COLLISIONS;
				}
				break;
			}
			}
			break;
		}
		return NiCollisionGroup::CONTINUE_COLLISIONS;
	}

	assert( false );
	return NiCollisionGroup::CONTINUE_COLLISIONS;
}

/*
================
NiTriBasedGeom::CreateClone

NiTriBasedGeom itself is never cloned; the derived classes create the
clone.
================
*/
// FUNCTION: STBC 0x7F0D00
NiObject *NiTriBasedGeom::CreateClone() {
	assert( false );
	return 0;
}

/*
================
NiTriBasedGeom::CopyMembers

A clone of an object with a bounding box tree builds its own.
================
*/
// FUNCTION: STBC 0x7F0D10
void NiTriBasedGeom::CopyMembers( NiTriBasedGeom *dest ) {
	NiGeometry::CopyMembers( dest );
	if ( obbRoot ) {
		dest->CreateOBB( 1 );
	}
}

/*
================
NiTriBasedGeom::ProcessClone
================
*/
// FUNCTION: STBC 0x7F0D40
void NiTriBasedGeom::ProcessClone( NiObject *clone ) {
	assert( NiIsKindOf( NiTriBasedGeom, clone ) );
	NiGeometry::ProcessClone( clone );
}

/*
================
NiTriBasedGeom::CreateFromStream

The class is abstract: the stream creates nothing for it.
================
*/
// FUNCTION: STBC 0x7F0D50
void NiTriBasedGeom::CreateFromStream( NiStream &stream, NiObject *&object ) {
}

/*
================
NiTriBasedGeom::LoadBinary
================
*/
// FUNCTION: STBC 0x7F0D60
void NiTriBasedGeom::LoadBinary( NiStream &stream ) {
	NiGeometry::LoadBinary( stream );
}

/*
================
NiTriBasedGeom::LinkObject
================
*/
// FUNCTION: STBC 0x7F0D70
void NiTriBasedGeom::LinkObject( NiStream &stream ) {
	NiGeometry::LinkObject( stream );
}

/*
================
NiTriBasedGeom::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7F0D80
bool NiTriBasedGeom::RegisterStreamables( NiStream &stream ) {
	return NiGeometry::RegisterStreamables( stream );
}

/*
================
NiTriBasedGeom::SaveBinary
================
*/
// FUNCTION: STBC 0x7F0D90
void NiTriBasedGeom::SaveBinary( NiStream &stream ) {
	NiGeometry::SaveBinary( stream );
}

/*
================
NiTriBasedGeom::IsEqual
================
*/
// FUNCTION: STBC 0x7F0DA0
bool NiTriBasedGeom::IsEqual( NiObject *object ) {
	return NiGeometry::IsEqual( object );
}

/*
================
NiTriBasedGeom::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7F0DB0
void NiTriBasedGeom::GetViewerStrings( NiTArray<char *> *strings ) {
	NiGeometry::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_pOBBRoot", obbRoot ) );
}
