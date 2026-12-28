/*
===============================================================================

	VisibleDamage.h

	The damage drawn on a DamageableObject's model, and the list of
	damage volumes (MetaVolume) it is drawn with. No string or SWIG type
	names them; the names are DamageTool.exe's, an earlier build of the same
	code: its Damage (0x40BC00-0x40C070) has the constructor, Initialize,
	Shutdown, the three virtual callbacks Preprocess, RayIntersectsTriangle
	and SegmentIntersectsTriangle, and the setters SetSurfaceGeometry to
	AddVolume and Refresh in the order retail keeps this class's (0x4B1D10-
	0x4B2030), which name the methods here; its MetaVolumePool's
	GetSampleAtPoint and GetInfluencing are retail's (paired by sibling.py).
	DamageableObject::RemoveVisibleDamage
	(0x5918F0) deletes the Damage objects and clears the list.

	Evidence: a Damage is 0x24 bytes, built by the constructor
	0x4B12E0 (vtable 0x88C5FC, 6 slots) and destroyed by the non-virtual
	destructor 0x4B13A0, which DamageableObject's destructor (0x591620)
	calls before freeing each one. The constructor clears six smart
	pointers (0x04-0x18), then creates the polygonizer (0x1C, 0x13C bytes)
	and the builder (0x20, 0x54 bytes); the destructor clears the
	OBBForest's callback before it deletes them. A MetaVolumePool is a NiObject of
	0x20 bytes (vtable 0x893D28: NiObject's slots, its own destructor
	0x590E40) holding an array of objects at 0x08 (vtable 0x88C760);
	DamageableObject's InitObject (0x590CB0) builds it inline; it is declared
	in MetaVolume.h.

===============================================================================
*/

#ifndef __VISIBLEDAMAGE_H__
#define __VISIBLEDAMAGE_H__

#include "MetaVolume.h"
#include "NiNode.h"
#include "NiProperty.h"
#include "NiTriShape.h"
#include "NiPointer.h"
#include "NiTList.h"

class NiTextureProperty;

class MetaVolumePolygonizer;
class OBBForest;
class MetaSurfacePolygonizer;
class DamageVoxelGrid;
struct DamageBitArray;
class NiBinaryVoxelExtraData;
class TriShapeInfo;
class MetaVolumePool;

class Damage {
public:
					Damage();
					~Damage();

	// The OBBForest's callbacks. Slot 0 forwards to the builder: see
	// MetaSurfacePolygonizer::Preprocess. Slots 0-2 are
	// DamageTool.exe's Preprocess, RayIntersectsTriangle and
	// SegmentIntersectsTriangle (0x40BDE0-0x40BE30), there with 5 arguments
	// each; retail's lists are longer (ret 0x18 and 0x28).
	virtual bool	Preprocess( NiTriShape *shape, int triangle, const unsigned short *corner, unsigned short *corner1,
								   unsigned short *corner2, TriShapeInfo **piece );
	// Slots 1 and 2: 1 when the piece's volumes are too weak at point,
	// else 2 when the polygonizer's march from origin + distance * direction
	// meets a set cell, else 0. The leaf passes the addresses of its own
	// locals for a hit it may report (0x468E79-0x468EB1): the hit shape, the
	// normal and the triangle, which nothing sets here. References as in
	// DamageTool.exe: ?RayIntersectsTriangle@Damage@@UAE_NPAVNiTriShape@@ABVNiPoint3@@1AAV3@AAM@Z
	// (the ray, the point and the distance; the shape is by value there).
	virtual int		RayIntersectsTriangle( NiTriShape *&shape, const NiPoint3 &localOrigin, const NiPoint3 &localDirection, const NiPoint3 &origin,
								   const NiPoint3 &direction, NiPoint3 &point, float &distance, NiPoint3 &normal, unsigned int &triangle, TriShapeInfo *piece );
	virtual int		SegmentIntersectsTriangle( NiTriShape *&shape, const NiPoint3 &localOrigin, const NiPoint3 &localDirection, const NiPoint3 &origin,
								   const NiPoint3 &direction, NiPoint3 &point, float &distance, NiPoint3 &normal, unsigned int &triangle, TriShapeInfo *piece );
	// Slots 3-5, which the OBB pair tests (OBBLeaf::FindRoughOBBIntersections)
	// read in place of the shape's own: the shape's piece's removed
	// triangles and removed vertices, which they skip, and the triangles
	// the shape is drawn with (names invented, from those uses; GetTriList
	// after the builder's)
	virtual DamageBitArray *	GetRemovedTriangles( NiTriShape *shape );
	virtual DamageBitArray *	GetRemovedVertices( NiTriShape *shape );
	virtual unsigned short *	GetTriList( NiTriShape *shape );

	// True when the polygonizer has voxel data; DamageableObject's slots 82
	// and 83 test with the first damage for which it is (name invented).
	bool			HasVoxelData( void );
	// Moves a world point into the model's frame and tests it against the
	// polygonizer (name invented, as the polygonizer's).
	bool			IsPointInside( const NiPoint3 *point, bool );

	// the builder's and the polygonizer's shared data, made at startup and
	// freed at shutdown (DamageTool.exe 0x40BC00 and 0x40BC10)
	static void		Initialize( void );
	static void		Shutdown( void );

	// a new Damage of the grid's cells of this one: copies of the
	// properties, a new model, the builder's pieces cut to the grid and the
	// volumes whose box meets the grid's; list receives those volumes
	// (invented name)
	Damage *	CloneGrid( DamageVoxelGrid *grid, MetaVolumePool *list );
	// the model's OBBForest; DamageableObject::BreakOffPiece calls its
	// out-of-line copy (0x592510) to hand the clone's to the new object
	// (invented name)
	// FUNCTION: STBC 0x00592510 ?GetOBBForest@Damage@@QAEPAVOBBForest@@XZ @game/DamageableObject
	OBBForest *		GetOBBForest( void ) { return obbModel; }
	// the damaged model; DamageableObject::BreakOffPiece attaches the
	// clone's under the new object's node (invented name)
	NiNode *		GetModel( void ) { return model; }
	// frees the polygonizer's list of grids without deleting the grids
	// (invented name)
	void			ClearGrids( void );
	// the polygonizer's list of grids (invented name)
	NiTList<DamageVoxelGrid *> *	GetGrids( void );
	// the cells of the polygonizer's grid that are set (invented name)
	unsigned int	GetCellCount( void );
	// whether the cell lies in the current grid's box and is set (invented name)
	bool			IsCellSet( unsigned short x, unsigned short y, unsigned short z );
	// whether the voxel data has the cell solid or on the surface (invented name)
	bool			IsCellFilled( unsigned short x, unsigned short y, unsigned short z );

	// the object's damage volumes, shared with the polygonizer and the
	// builder
	void			SetMetaVolumePool( MetaVolumePool *list );
	void			SetInsideTexture( NiTextureProperty *property );
	void			SetSurfaceDamageTexture( NiTextureProperty *property );
	void			SetSurfaceHoleTexture( NiTextureProperty *property );
	// the model's OBBForest; the OBBForest calls back into this object
	void			SetSurfaceOBBs( OBBForest *model_ );
	// the polygonizer's two counters at 0x00 and 0x04
	void			SetVolumeIsoLevel( float value );
	// gives the polygonizer the model's voxel data and the builder the grid
	// built from it (DamageTool.exe's takes the BinaryVoxel itself)
	void			SetVolumeClipper( NiBinaryVoxelExtraData *data );
	// turn the kinds of damage on: the builder's damage geometry and the
	// polygonizer's volume damage geometry and breakable components. Named
	// after DamageableObject's settings that SetupModel passes them
	// (IsDamageGeometryEnabled, IsVolumeDamageGeometryEnabled,
	// IsBreakableComponentsEnabled)
	void			SetDamageGeometryEnabled( bool enable );
	void			SetVolumeDamageGeometryEnabled( bool enable );
	void			SetBreakableComponentsEnabled( bool enable );
	// the polygonizer's cell holding a world point (invented name)
	void			GetCell( const NiPoint3 *point, unsigned short *x, unsigned short *y, unsigned short *z );
	// gives a new damage volume to the kinds of damage that are on
	void			AddVolume( MetaVolume *volume );
	// the damaged model: the polygonizer's debug node and the builder's
	// pieces hang under it
	void			SetSurfaceGeometry( NiNode *model_ );
	// rebuilds the polygonizer's damage when a kind of it is on
	void			Refresh( void );
	// narrows the polygonizer's grid to another one's cells and resorts
	// the builder's pieces; DamageableObject passes the largest grid once
	// the others have broken off (name invented)
	void			ClipToGrid( DamageVoxelGrid *grid );
	// rebuilds the builder's (MetaSurfacePolygonizer's) damage when the damage
	// geometry is on (name invented, after the builder's class)
	void			RefreshSurface( void );
	// the builder's settings (DamageTool.exe 0x40C010-0x40C040)
	void			SetSurfaceScorchLevel( float value );
	void			SetSurfaceDamageLevel( float value );
	void			SetSurfaceDamageRes( float value );
	void			SetSurfaceGenerateHoleGeometry( bool value );

protected:
	NiPointer<NiNode>		model;			// 0x04 the damaged model (the clone 0x4B1550 builds an OBBForest from it)
	NiPointer<OBBForest>		obbModel;		// 0x08
	NiPointer<MetaVolumePool>	volumeList;	// 0x0C the object's damage volumes, shared with the polygonizer and the builder
	// The damage's textures: LODModelPart::BuildModel gives each a new
	// NiTextureProperty, and the unwinds destroy them as NiTextureProperty
	// pointers (0x402020). The names follow their setters, DamageTool.exe's
	// SetInsideTexture, SetSurfaceDamageTexture and SetSurfaceHoleTexture.
	NiPointer<NiTextureProperty>	insideTexture;			// 0x10 the damage textures' property, or the icon group's flipped textures
	NiPointer<NiTextureProperty>	surfaceDamageTexture;	// 0x14 the damage texture's property
	NiPointer<NiTextureProperty>	surfaceHoleTexture;		// 0x18 the damage map's property
	MetaVolumePolygonizer *		polygonizer;	// 0x1C owned
	MetaSurfacePolygonizer *	builder;		// 0x20 owned
};

#endif /* !__VISIBLEDAMAGE_H__ */
