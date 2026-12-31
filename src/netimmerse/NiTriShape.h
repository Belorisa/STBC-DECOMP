/*
===============================================================================

	NiTriShape.h

	A triangle list geometry object: an NiTriBasedGeom drawn from
	NiTriShapeData.

	Evidence: the vtable at 0x899374 (51 slots: NiTriBasedGeom's 49, then 2
	new); the constructors (0x7F2040, 0x7F20D0, 0x7F20F0) call
	NiTriBasedGeom's and add no members, the first creating the data from
	seven arguments; the NiRTTI (0x9A1BB8) is named "NiTriShape" with
	NiTriBasedGeom's as its base; CreateClone (0x7F3160) allocates 0xE4
	bytes. Slots 46-48 read the triangle list of the model data and the
	model or world vertices; slot 23 (0x7F30D0) builds the bounding box
	tree from them. The destructor is the implicit one: its copy (0x4E7D20,
	from a game unit, as GetRTTI's at 0x4E7D10) jumps straight to
	NiTriBasedGeom's without storing a vptr.

===============================================================================
*/

#ifndef __NITRISHAPE_H__
#define __NITRISHAPE_H__

#include "NiTriBasedGeom.h"
#include "NiTriShapeData.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x007F35E0 ??_GNiTriShape@@UAEPAXI@Z @netimmerse/NiTriShape
// FUNCTION: STBC 0x004e7d20 ??1NiTriShape@@UAE@XZ @game/PhaserGraphic
class NiTriShape : public NiTriBasedGeom {
public:
	// FUNCTION: STBC 0x4E7D10 ?GetRTTI@NiTriShape@@UBEPBVNiRTTI@@XZ @game/PhaserGraphic
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTriShape );
public:

	/*
	================
	NiTriShape::LinkRecord

	The record CreateFromStream hands the stream. The class name is DamageTool.exe's.

	Evidence: CreateFromStream (0x7F31F0) allocates 0x2C bytes and stores the vptr
	0x88B910 after the link IDs, the property link ID array at 0x10 and the
	model data's link ID at 0x28; its destructor (0x456A80) frees the array.
	The copies the record's vtable (0x88B910) keeps come from TGFuzzyTriShape's
	unit, the first in link order to create the record.
	================
	*/
	// FUNCTION: STBC 0x456A60 ??_GLinkRecord@NiTriShape@@UAEPAXI@Z @game/TGFuzzyTriShape
	// FUNCTION: STBC 0x456A80 ??1LinkRecord@NiTriShape@@UAE@XZ @game/TGFuzzyTriShape
	class LinkRecord : public NiTriBasedGeom::LinkRecord {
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


	// builds the bounding box tree
	virtual void			CreateOBB( int unknown );

	// draws the shape through the camera's renderer and counts the shapes,
	// triangles and vertices drawn (DamageTool.exe's name)
	virtual void			Display( NiCamera *camera );

	virtual void			GetModelTriangle( unsigned short index, NiPoint3 *&vertex0, NiPoint3 *&vertex1, NiPoint3 *&vertex2 );
	virtual void			GetWorldTriangle( unsigned short index, NiPoint3 *&vertex0, NiPoint3 *&vertex1, NiPoint3 *&vertex2 );
	virtual void			GetPickInfo( unsigned short index, unsigned short &index0, unsigned short &index1, unsigned short &index2 );

	// the model data's normals from its triangles (the out-of-line copy the
	// linker kept, 0x456F60, comes from a game unit)
	virtual void			CalculateNormals();

	// the members VertexCompare compares (Gamebryo 1.2.2:
	// NiGeometryData::VERTEX_MASK and the rest)
	enum {
		VERTEX_MASK		= 0x01,
		NORMAL_MASK		= 0x02,
		COLOR_MASK		= 0x04,
		TEXTURE_MASK	= 0x08
	};

protected:
	// Gamebryo 1.2.2: NiGeometryData::VertexCompare, there on the data and
	// not virtual: compares two vertices member by member, over the members
	// the mask selects; the first difference as memcmp reports it, else 0
	virtual int				VertexCompare( unsigned short index0, unsigned short index1, unsigned char mask );
	// Gamebryo 1.2.2: NiOptimize::ReallocateVertexArrays, there a tool
	// function: moves the vertices to the positions the map gives, into
	// arrays of newVertexCount; a map entry of -1 drops the vertex
	virtual void			ReallocateVertexArrays( unsigned short newVertexCount, int *map );
public:

	// the vertex weld; Gamebryo 1.2.2 has these as NiOptimize tool functions
	// (CollapseVertices, RemoveUnusedVertices, RemoveDegenerateTriangles,
	// NonDegenerateTriangle) and NiGeometryData members (IndexSort,
	// IndexQSort, ChoosePivot). CollapseVertices merges the vertices
	// VertexCompare finds equal, texture coordinates within the tolerance
	// when there is one; Nebula::CreateSphere and MetaVolume call it after
	// building their unshared vertices.
	bool					NonDegenerateTriangle( unsigned short first );
	bool					RemoveDegenerateTriangles();
	void					CollapseVertices( unsigned short **newToOld );
	void					IndexSort( unsigned short *&index0, unsigned short *&index1, unsigned char mask );
protected:
	void					IndexQSort( unsigned short *index, unsigned char mask, int l, int r );
	int						ChoosePivot( unsigned short *index, unsigned char mask, int l, int r );
	void					RemoveUnusedVertices( unsigned short **newToOld );
public:

	// the texture coordinate distance under which CollapseVertices merges
	// two vertices, and its square (DamageTool.exe's ms_fTextureEpsilon and
	// ms_fTextureEpsilonSqr; nothing in retail writes them, so the texture
	// coordinates must match exactly)
	static float			textureEpsilon;
	static float			textureEpsilonSqr;

							NiTriShape( unsigned short vertexCount_, NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_, NiPoint2 *textures_, unsigned short triangleCount_, unsigned short *triList_ );
							NiTriShape( NiTriShapeData *data );
protected:
							NiTriShape();
public:

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the model data as what it is (name invented); game code reads it
	// (0x73C4D0 and 0x740C30)
	NiTriShapeData *		GetShapeData() const { return (NiTriShapeData *)(NiGeometryData *)modelData; }

	// the model data's triangle list (Gamebryo lineage names)
	unsigned int			GetTriListLength() const;
	unsigned short *		GetTriList() const;
};

NiRegisterStream( NiTriShape );

/*
================
NiTriShape::CalculateNormals
================
*/
// FUNCTION: STBC 0x456F60 ?CalculateNormals@NiTriShape@@UAEXXZ @game/TGFuzzyTriShape
inline void NiTriShape::CalculateNormals() {
	GetShapeData()->CalculateNormals();
}

/*
================
NiTriShape::GetTriListLength
================
*/
inline unsigned int NiTriShape::GetTriListLength() const {
	NiTriShapeData *data = (NiTriShapeData *)(NiGeometryData *)modelData;
	return data->GetTriListLength();
}

/*
================
NiTriShape::GetTriList
================
*/
inline unsigned short *NiTriShape::GetTriList() const {
	NiTriShapeData *data = (NiTriShapeData *)(NiGeometryData *)modelData;
	return data->GetTriList();
}

#endif /* !__NITRISHAPE_H__ */
