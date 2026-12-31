/*
===============================================================================

	NiTriBasedGeom.h

	A geometry object drawn as triangles, with an optional oriented
	bounding box tree for collision tests.

	Evidence: the vtable at 0x899264 (49 slots: NiGeometry's 46, then 3 new,
	two of them _purecall); the constructors (0x7EF230, 0x7EF260) call
	NiGeometry's and clear the tree at 0xE0; the destructor (0x7EF280)
	deletes the tree through its slot 0; the NiRTTI (0x9A1AF8) is named
	"NiTriBasedGeom" with NiGeometry's as its base; the viewer strings name
	the tree ("m_pOBBRoot"). NiTriShape's overrides give the new slots their
	meaning: 46 and 47 return a triangle's three model or world vertices,
	48 its three vertex indices. Slot 24 deletes the tree; NiTriShape's slot
	23 builds it. The names follow the Gamebryo lineage.

===============================================================================
*/

#ifndef __NITRIBASEDGEOM_H__
#define __NITRIBASEDGEOM_H__

#include "NiGeometry.h"
#include "NiTriBasedGeomData.h"
#include "NiStreamMacros.h"

class NiOBBRoot;

// FUNCTION: STBC 0x007F1230 ??_GNiTriBasedGeom@@UAEPAXI@Z @netimmerse/NiTriBasedGeom
class NiTriBasedGeom : public NiGeometry {
public:
	// FUNCTION: STBC 0x007F1220 ?GetRTTI@NiTriBasedGeom@@UBEPBVNiRTTI@@XZ @netimmerse/NiTriBasedGeom
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTriBasedGeom );
public:

	/*
	================
	NiTriBasedGeom::LinkRecord

	The record level of the triangle geometry classes: NiGeometry's, adding
	nothing. The class name follows DamageTool.exe's records (no build shows this one).

	Evidence: the load records mirror the object classes, and the creation
	functions of NiTriShape's and NiParticles's subclasses expand their records'
	constructors as deep as a record two levels under NiGeometry's allows
	(NiEnvMappedTriShape::CreateFromStream, 0x7FB610, NiAutoNormalParticles's,
	0x7F60F0); the vtable stores of this level are dead in every inlined
	constructor.
	================
	*/
	class LinkRecord : public NiGeometry::LinkRecord {
	};

protected:
	virtual void			ProcessClone( NiObject *clone );
public:

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiTriBasedGeom();

	// deletes the bounding box tree
	virtual void			DestroyOBB();

	// the collision tests against another object, through the bounding box
	// trees or the triangles (DamageTool.exe's names)
	virtual bool			TestCollision( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 );
	virtual int				FindCollisions( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 );
	virtual bool			FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick );

	// new data deletes the bounding box tree
	virtual void			SetModelData( NiGeometryData *data );

	// a triangle's three vertices, in model or world space
	virtual void			GetModelTriangle( unsigned short index, NiPoint3 *&vertex0, NiPoint3 *&vertex1, NiPoint3 *&vertex2 ) = 0;
	virtual void			GetWorldTriangle( unsigned short index, NiPoint3 *&vertex0, NiPoint3 *&vertex1, NiPoint3 *&vertex2 ) = 0;
	// a triangle's three vertex indices: DamageTool.exe's name and its
	// non-const declaration (UAE), which NiTriStrips's copy (0x80EF80, whose
	// local statics' names carry the function's) needs to match
	virtual void			GetPickInfo( unsigned short index, unsigned short &index0, unsigned short &index1, unsigned short &index2 );

protected:
							NiTriBasedGeom( NiTriBasedGeomData *data );
							NiTriBasedGeom();
public:

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	// whether a ray meets a triangle (only its front face when frontOnly is
	// set): the point, the distance along the ray and the barycentric
	// coordinates of the hit (DamageTool.exe's name)
	static bool				IntersectTriangle( const NiPoint3 &origin, const NiPoint3 &dir, const NiPoint3 &vertex0,
											   const NiPoint3 &vertex1, const NiPoint3 &vertex2, bool frontOnly,
											   NiPoint3 &intersect, float &distance, float &u, float &v );

	// Clears the counts, and reads them (DamageTool.exe's ClearStatistics
	// and GetStatistics, which place them in this class; UtopiaModule's
	// frame calls them around the rendered set's draw).
	static void				ClearStatistics();
	static void				GetStatistics( unsigned int &shapes, unsigned int &triangles, unsigned int &vertices );

	static const NiRTTI		rtti;

protected:
	// what the Display functions have drawn (the first is
	// DamageTool.exe's ms_uiObjectsDrawn, 0x4D43BC)
	static unsigned int		objectsDrawn;
	static unsigned int		trianglesDrawn;
	static unsigned int		verticesDrawn;

	NiTriBasedGeomData *	GetTriData() const { return (NiTriBasedGeomData *)(NiGeometryData *)modelData; }

	// the model data's triangle count, through a local as Gamebryo 1.1.2's
	// NITRIBASEDGEOM.INL writes it and the SDK's debug NetImmerse 3.1
	// compiles it (AnimOnly.exe 0x432510)
	unsigned short			GetTriangleCount() const {
								NiTriBasedGeomData *data = NiSmartPointerCast( NiTriBasedGeomData, modelData );
								return data->GetTriangleCount();
							}
	// the active triangle count, through the virtual accessor (Gamebryo 1.1.2:
	// NiTriBasedGeom.inl; AnimOnly.exe 0x432560, called by FindIntersections
	// and NiTriShape::Display)
	unsigned short			GetActiveTriangleCount() const {
								return ( (NiTriBasedGeomData *)GetPackedModelData() )->GetActiveTriangleCount();
							}

public:
	// the triangle collision tests (DamageTool.exe's names): every world triangle
	// against the other object's triangles, or against its world volume
	bool					TriTriTestIntersect( float deltaTime, NiTriBasedGeom *other );
	int						TriTriFindIntersect( float deltaTime, NiTriBasedGeom *other, bool calcNormals,
										   NiCollisionGroup::Intersect &intersect );
	bool					TriToBndVolTestIntersect( float deltaTime, NiAVObject *other );
	int						TriToBndVolFindIntersect( float deltaTime, NiAVObject *other, bool calcNormals,
												 NiCollisionGroup::Intersect &intersect );
protected:

	NiOBBRoot *				obbRoot;		// owned, or NULL
};

NiRegisterStream( NiTriBasedGeom );

/*
================
NiTriBasedGeom::GetPickInfo
================
*/
// FUNCTION: STBC 0x007F1260 ?GetPickInfo@NiTriBasedGeom@@UAEXGAAG00@Z @netimmerse/NiTriBasedGeom
inline void NiTriBasedGeom::GetPickInfo( unsigned short index, unsigned short &index0, unsigned short &index1, unsigned short &index2 ) {
}

#endif /* !__NITRIBASEDGEOM_H__ */
