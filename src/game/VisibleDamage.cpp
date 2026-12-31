/*
===============================================================================

	VisibleDamage.cpp

	The damage drawn on a DamageableObject's model.

===============================================================================
*/

#include <iostream>
#include "NiTextureProperty.h"
#include "VisibleDamage.h"
#include "DamagePolygonizer.h"
#include "OBBForest.h"
#include "VisibleDamageBuilder.h"
#include "NiBinaryVoxelExtraData.h"
// retail's registration run (0x4B21D0-0x4B2740) registers NiFlipController last
#include "NiFlipController.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004b2070 _$E36
// FUNCTION: STBC 0x004b2080 _$E33
// FUNCTION: STBC 0x004b2090 _$E35
// FUNCTION: STBC 0x004b20a0 _$E34
// FUNCTION: STBC 0x004b20b0 _$E42
// FUNCTION: STBC 0x004b20c0 _$E39
// FUNCTION: STBC 0x004b20d0 _$E41
// FUNCTION: STBC 0x004b20e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004b21d0 _$E75
// FUNCTION: STBC 0x004b21e0 _$E74
// FUNCTION: STBC 0x004b21f0 _$E82
// FUNCTION: STBC 0x004b2200 _$E81
// FUNCTION: STBC 0x004b2210 _$E96
// FUNCTION: STBC 0x004b2220 _$E95
// FUNCTION: STBC 0x004b2230 _$E100
// FUNCTION: STBC 0x004b2240 _$E99
// FUNCTION: STBC 0x004b2250 _$E104
// FUNCTION: STBC 0x004b2260 _$E103
// FUNCTION: STBC 0x004b2420 _$E108
// FUNCTION: STBC 0x004b2430 _$E107
// FUNCTION: STBC 0x004b2440 _$E112
// FUNCTION: STBC 0x004b2450 _$E111
// FUNCTION: STBC 0x004b2460 _$E117
// FUNCTION: STBC 0x004b2470 _$E116
// FUNCTION: STBC 0x004b25d0 _$E139
// FUNCTION: STBC 0x004b25e0 _$E138
// FUNCTION: STBC 0x004b25f0 _$E146
// FUNCTION: STBC 0x004b2600 _$E145
// FUNCTION: STBC 0x004b2610 _$E150
// FUNCTION: STBC 0x004b2620 _$E149
// FUNCTION: STBC 0x004b2630 _$E164
// FUNCTION: STBC 0x004b2640 _$E163
// FUNCTION: STBC 0x004b2650 _$E174
// FUNCTION: STBC 0x004b2660 _$E173
// FUNCTION: STBC 0x004b2670 _$E178
// FUNCTION: STBC 0x004b2680 _$E177
// FUNCTION: STBC 0x004b2690 _$E185
// FUNCTION: STBC 0x004b26a0 _$E184
// FUNCTION: STBC 0x004b26b0 _$E189
// FUNCTION: STBC 0x004b26c0 _$E188
// FUNCTION: STBC 0x004b26d0 _$E195
// FUNCTION: STBC 0x004b26e0 _$E194
// FUNCTION: STBC 0x004b26f0 _$E206
// FUNCTION: STBC 0x004b2700 _$E205
// FUNCTION: STBC 0x004b2710 _$E210
// FUNCTION: STBC 0x004b2720 _$E209
// FUNCTION: STBC 0x004b2730 _$E214
// FUNCTION: STBC 0x004b2740 _$E213

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004b23f0 _$E224
// FUNCTION: STBC 0x004b2410 _$E223

/*
================
Damage::Initialize
================
*/
// FUNCTION: STBC 0x004b12c0
void Damage::Initialize( void ) {
	MetaSurfacePolygonizer::Initialize();
	MetaVolumePolygonizer::Initialize();
}

/*
================
Damage::Shutdown
================
*/
// FUNCTION: STBC 0x004b12d0
void Damage::Shutdown( void ) {
	MetaSurfacePolygonizer::Shutdown();
	MetaVolumePolygonizer::Terminate();
}

/*
================
Damage::Damage
================
*/
// FUNCTION: STBC 0x004b12e0
Damage::Damage() {
	polygonizer = new MetaVolumePolygonizer;
	builder = new MetaSurfacePolygonizer;
}

/*
================
Damage::~Damage
================
*/
// FUNCTION: STBC 0x004b13a0
Damage::~Damage() {
	if ( obbModel != NULL ) {
		obbModel->SetCallback( NULL );
	}
	delete polygonizer;
	delete builder;
}

/*
================
Damage::GetGrids
================
*/
// FUNCTION: STBC 0x004b14f0
NiTList<DamageVoxelGrid *> *Damage::GetGrids( void ) {
	return &polygonizer->grids;
}

/*
================
Damage::ClearGrids
================
*/
// FUNCTION: STBC 0x004b1500
void Damage::ClearGrids( void ) {
	polygonizer->grids.RemoveAll();
}

/*
================
Damage::CloneGrid

The piece that breaks off along the grid: a new Damage drawn with
copies of this one's properties on a new model, whose polygonizer keeps only
the grid's cells and whose builder takes the pieces that meet the grid's box.
The volumes whose box meets the grid's box go to list and to the new
polygonizer.
================
*/
// FUNCTION: STBC 0x004b1550
Damage *Damage::CloneGrid( DamageVoxelGrid *grid, MetaVolumePool *list ) {
	// MATCH-PENDING: R17, MetaVolumePool's GetVolumes and the builder's SetGrid (both invented) are
	// shown only by the inline budget and the registers around the grid's store
	Damage *clone = new Damage;
	if ( insideTexture != NULL ) {
		clone->insideTexture = (NiTextureProperty *)insideTexture->Clone();
	}
	if ( surfaceDamageTexture != NULL ) {
		clone->surfaceDamageTexture = (NiTextureProperty *)surfaceDamageTexture->Clone();
	}
	if ( surfaceHoleTexture != NULL ) {
		clone->surfaceHoleTexture = (NiTextureProperty *)surfaceHoleTexture->Clone();
	}
	clone->SetSurfaceGeometry( new NiNode );
	clone->SetMetaVolumePool( list );
	clone->polygonizer->SetIsoLevel( polygonizer->isoLevel );

	NiBinaryVoxelExtraData *data = new NiBinaryVoxelExtraData;
	data->SetVoxelData( polygonizer->voxelData->GetVoxelData() );
	clone->polygonizer->SetClippingVolume( data, false );

	builder->CopyPiecesInGrid( grid, clone->builder );
	clone->builder->SetScorchLevel( builder->GetScorchLevel() );
	clone->builder->SetDamageLevel( builder->GetDamageLevel() );
	clone->builder->SetDamageRes( builder->GetDamageRes() );
	clone->builder->SetGenerateHoleGeometry( builder->GetGenerateHoleGeometry() );
	clone->builder->SetGrid( clone->polygonizer->grid );
	clone->builder->SetDamageGeometryEnabled( builder->IsDamageGeometryEnabled() );
	clone->SetSurfaceOBBs( new OBBForest( clone->model, 0 ) );
	clone->polygonizer->SetBreakableComponentsEnabled( false );
	clone->polygonizer->SetVolumeDamageGeometryEnabled( polygonizer->volumeDamageGeometryEnabled );
	clone->polygonizer->ClipToGrid( grid );
	clone->builder->ClipToGrid();

	NiPoint3 boxMin;
	NiPoint3 boxMax;
	grid->GetBox( boxMin, boxMax );

	NiTArray< NiPointer<MetaVolume> > &volumes = volumeList->GetVolumes();
	for ( unsigned int i = 0; i < volumes.GetSize(); i++ ) {
		MetaVolume *volume = volumes.GetAt( i );
		if ( volume->GetBoxMax().x > boxMin.x && volume->GetBoxMax().y > boxMin.y && volume->GetBoxMax().z > boxMin.z
		  && volume->GetBoxMin().x < boxMax.x && volume->GetBoxMin().y < boxMax.y && volume->GetBoxMin().z < boxMax.z ) {
			list->AddVolume( volume );
			clone->polygonizer->AddVolume( volume );
		}
	}
	clone->Refresh();
	clone->RefreshSurface();
	return clone;
}

/*
================
Damage::GetCellCount
================
*/
// FUNCTION: STBC 0x004b1930
unsigned int Damage::GetCellCount( void ) {
	return polygonizer->cellCount;
}

/*
================
Damage::IsPointInside

(name invented, as MetaVolumePolygonizer::IsPointInside's)
================
*/
// FUNCTION: STBC 0x004b1940
bool Damage::IsPointInside( const NiPoint3 *point, bool flag ) {
	float scale = model->GetWorldScale();
	NiPoint3 local = ( *point - model->GetWorldTranslate() ) * model->GetWorldRotate() / scale;
	return polygonizer->IsPointInside( &local, flag );
}

/*
================
Damage::IsCellSet
================
*/
// FUNCTION: STBC 0x004b19d0
bool Damage::IsCellSet( unsigned short x, unsigned short y, unsigned short z ) {
	DamageVoxelGrid *grid = polygonizer->grid;
	if ( grid != NULL && grid->IsInBox( x, y, z ) ) {
		return grid->IsSet( x, y, z );
	}
	return false;
}

/*
================
Damage::GetCell
================
*/
// FUNCTION: STBC 0x004b1a60
void Damage::GetCell( const NiPoint3 *point, unsigned short *x, unsigned short *y, unsigned short *z ) {
	float scale = model->GetWorldScale();
	NiPoint3 local = ( *point - model->GetWorldTranslate() ) * model->GetWorldRotate() / scale;
	polygonizer->GetCell( &local, x, y, z );
}

/*
================
Damage::IsCellFilled
================
*/
// FUNCTION: STBC 0x004b1b00
bool Damage::IsCellFilled( unsigned short x, unsigned short y, unsigned short z ) {
	NiBinaryVoxelExtraData *voxelData = polygonizer->voxelData;
	if ( voxelData->GetVoxelData()->VoxelIsInside( x, y, z ) ) {
		return true;
	}
	const NiBinaryVoxelData::VoxelPackedBsp *cell;
	return voxelData->GetVoxelData()->VoxelIsBoundary( x, y, z, cell ) ? true : false;
}

/*
================
Damage::HasVoxelData

(name invented, from what it tests)
================
*/
// FUNCTION: STBC 0x004b1b50
bool Damage::HasVoxelData( void ) {
	return polygonizer->voxelData != NULL;
}

/*
================
Damage::GetSetFraction

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x004b1b60
float Damage::GetSetFraction( void ) {
	// MATCH-PENDING: R17, only the registers show the local for the polygonizer (an inline member of the polygonizer would do the same)
	MetaVolumePolygonizer *volumes = polygonizer;
	// BUG: the count is divided by itself: 1, or not a number for an empty grid
	return (float)volumes->grid->setCount / (float)volumes->grid->setCount;
}

/*
================
Damage::ClipToGrid

(name invented, as the polygonizer's and the builder's)
================
*/
// FUNCTION: STBC 0x004b1b90
void Damage::ClipToGrid( DamageVoxelGrid *grid ) {
	polygonizer->ClipToGrid( grid );
	builder->ClipToGrid();
}

/*
================
Damage::GetGrid

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x004b1bb0
DamageVoxelGrid *Damage::GetGrid( void ) {
	return polygonizer->grid;
}

/*
================
Damage::Preprocess
================
*/
// FUNCTION: STBC 0x004b1bc0
bool Damage::Preprocess( NiTriShape *shape, int triangle, unsigned short &corner, unsigned short &corner1,
								   unsigned short &corner2, MetaSurfacePolygonizer::TriShapeInfo **piece ) {
	return builder->Preprocess( shape, triangle, corner, corner1, corner2, piece );
}

/*
================
Damage::GetRemovedTriangles

(name invented: the OBB pair test skips the triangles it gives)
================
*/
// FUNCTION: STBC 0x004b1bf0
DamageBitArray *Damage::GetRemovedTriangles( NiTriShape *shape ) {
	return builder->GetRemovedTriangles( shape );
}

/*
================
Damage::GetRemovedVertices

(name invented: the OBB pair test's removedVertices)
================
*/
// FUNCTION: STBC 0x004b1c00
DamageBitArray *Damage::GetRemovedVertices( NiTriShape *shape ) {
	return builder->GetRemovedVertices( shape );
}

/*
================
Damage::GetTriList

(name invented, after the builder's)
================
*/
// FUNCTION: STBC 0x004b1c10
unsigned short *Damage::GetTriList( NiTriShape *shape ) {
	return builder->GetTriList( shape );
}

/*
================
Damage::RayIntersectsTriangle
================
*/
// FUNCTION: STBC 0x004b1c20
int Damage::RayIntersectsTriangle( NiTriShape *&shape, const NiPoint3 &localOrigin, const NiPoint3 &localDirection, const NiPoint3 &origin,
								 const NiPoint3 &direction, NiPoint3 &point, float &distance, NiPoint3 &normal, unsigned int &triangle, MetaSurfacePolygonizer::TriShapeInfo *piece ) {
	if ( !builder->PointInHole( piece, point ) ) {
		return 1;
	}
	return polygonizer->RayIntersectsGrid( origin, direction, point, normal, distance, shape, triangle ) ? 2 : 0;
}

/*
================
Damage::SegmentIntersectsTriangle
================
*/
// FUNCTION: STBC 0x004b1c80
int Damage::SegmentIntersectsTriangle( NiTriShape *&shape, const NiPoint3 &localOrigin, const NiPoint3 &localDirection, const NiPoint3 &origin,
								 const NiPoint3 &direction, NiPoint3 &point, float &distance, NiPoint3 &normal, unsigned int &triangle, MetaSurfacePolygonizer::TriShapeInfo *piece ) {
	if ( !builder->PointInHole( piece, point ) ) {
		return 1;
	}
	return polygonizer->SegmentIntersectsGrid( origin, direction, point, normal, distance, shape, triangle ) ? 2 : 0;
}

/*
================
Damage::SetDamageGeometryEnabled

Named after DamageableObject's setting that SetupModel passes it.
================
*/
// FUNCTION: STBC 0x004b1ce0
void Damage::SetDamageGeometryEnabled( bool enable ) {
	builder->SetDamageGeometryEnabled( enable );
}

/*
================
Damage::SetVolumeDamageGeometryEnabled

Named after DamageableObject's setting that SetupModel passes it.
================
*/
// FUNCTION: STBC 0x004b1cf0
void Damage::SetVolumeDamageGeometryEnabled( bool enable ) {
	polygonizer->SetVolumeDamageGeometryEnabled( enable );
}

/*
================
Damage::SetBreakableComponentsEnabled

Named after DamageableObject's setting that SetupModel passes it.
================
*/
// FUNCTION: STBC 0x004b1d00
void Damage::SetBreakableComponentsEnabled( bool enable ) {
	polygonizer->SetBreakableComponentsEnabled( enable );
}

/*
================
Damage::SetSurfaceGeometry
================
*/
// FUNCTION: STBC 0x004b1d10
void Damage::SetSurfaceGeometry( NiNode *model_ ) {
	model = model_;
	polygonizer->SetUpSceneGraph( model_, insideTexture );
	builder->SetUpSceneGraph( model_, insideTexture, surfaceDamageTexture, surfaceHoleTexture );
}

/*
================
Damage::SetMetaVolumePool
================
*/
// FUNCTION: STBC 0x004b1d70
void Damage::SetMetaVolumePool( MetaVolumePool *list ) {
	volumeList = list;
	polygonizer->volumeList = list;
	builder->volumeList = list;
}

/*
================
Damage::SetVolumeClipper
================
*/
// FUNCTION: STBC 0x004b1e10
void Damage::SetVolumeClipper( NiBinaryVoxelExtraData *data ) {
	polygonizer->SetClippingVolume( data, true );
	builder->grid = polygonizer->grid;
}

/*
================
Damage::SetSurfaceDamageTexture
================
*/
// FUNCTION: STBC 0x004b1e40
void Damage::SetSurfaceDamageTexture( NiTextureProperty *property ) {
	surfaceDamageTexture = property;
}

/*
================
Damage::SetInsideTexture
================
*/
// FUNCTION: STBC 0x004b1e80
void Damage::SetInsideTexture( NiTextureProperty *property ) {
	insideTexture = property;
}

/*
================
Damage::SetSurfaceHoleTexture
================
*/
// FUNCTION: STBC 0x004b1ec0
void Damage::SetSurfaceHoleTexture( NiTextureProperty *property ) {
	surfaceHoleTexture = property;
}

/*
================
Damage::SetVolumeIsoLevel
================
*/
// FUNCTION: STBC 0x004b1f00
void Damage::SetVolumeIsoLevel( float value ) {
	polygonizer->SetIsoLevel( value );
}

/*
================
Damage::SetSurfaceOBBs
================
*/
// FUNCTION: STBC 0x004b1f20
void Damage::SetSurfaceOBBs( OBBForest *model_ ) {
	if ( obbModel != NULL ) {
		obbModel->SetCallback( NULL );
	}
	obbModel = model_;
	if ( obbModel != NULL ) {
		obbModel->SetCallback( this );
	}
	builder->obbModel = model_;
}

/*
================
Damage::SetSurfaceScorchLevel
================
*/
// FUNCTION: STBC 0x004b1fa0
void Damage::SetSurfaceScorchLevel( float value ) {
	builder->SetScorchLevel( value );
}

/*
================
Damage::SetSurfaceDamageLevel
================
*/
// FUNCTION: STBC 0x004b1fb0
void Damage::SetSurfaceDamageLevel( float value ) {
	builder->SetDamageLevel( value );
}

/*
================
Damage::SetSurfaceDamageRes
================
*/
// FUNCTION: STBC 0x004b1fc0
void Damage::SetSurfaceDamageRes( float value ) {
	builder->SetDamageRes( value );
}

/*
================
Damage::SetVolumeBreakLevel

Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x004b1fd0
void Damage::SetVolumeBreakLevel( float value ) {
	polygonizer->breakLevel = value;
}

/*
================
Damage::SetSurfaceGenerateHoleGeometry
================
*/
// FUNCTION: STBC 0x004b1fe0
void Damage::SetSurfaceGenerateHoleGeometry( bool value ) {
	builder->SetGenerateHoleGeometry( value );
}

/*
================
Damage::AddVolume
================
*/
// FUNCTION: STBC 0x004b1ff0
void Damage::AddVolume( MetaVolume *volume ) {
	if ( builder->IsDamageGeometryEnabled() ) {
		builder->AddVolume( volume );
	}
	if ( polygonizer->volumeDamageGeometryEnabled || polygonizer->breakableComponentsEnabled ) {
		polygonizer->AddVolume( volume );
	}
}

/*
================
Damage::Refresh
================
*/
// FUNCTION: STBC 0x004b2030
void Damage::Refresh( void ) {
	if ( polygonizer->volumeDamageGeometryEnabled || polygonizer->breakableComponentsEnabled ) {
		polygonizer->Refresh();
	}
}

/*
================
Damage::RefreshSurface

(name invented: the builder is the MetaSurfacePolygonizer)
================
*/
// FUNCTION: STBC 0x004b2050
void Damage::RefreshSurface( void ) {
	if ( builder->IsDamageGeometryEnabled() ) {
		builder->Refresh( false );
	}
}
