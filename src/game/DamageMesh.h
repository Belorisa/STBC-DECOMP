/*
===============================================================================

	DamageMesh.h

	The growable triangle meshes the damage geometry is built into:
	vertices with optional texture coordinates, normals and colours, and
	triangles of three vertex indices. Each mesh starts from caller-supplied
	arrays and continues in blocks of 32 vertices or 32 triangles kept in
	arrays.

	No string of the game names these classes. The two meshes' names are
	from DamageTool.exe (the BC SDK's damage tool, built with RTTI and a
	COFF symbol table): its ??0SimpleFeatureCollector(bool, bool, bool)
	(0x40C3A0) and ??0FeatureCollector(bool, bool, bool) (0x40C8D0, with
	FeatureCollector's one-slot vtable, which its RTTI names) have the
	instructions of 0x4B27F0 and 0x4B2D40, and so do their destructors,
	Reset, SetBaseTriBuffer, PushTri and PackTris against the methods here.
	There the vertex blocks are ??0VertPool(bool, bool, bool) (0x40C300, the
	instructions of 0x4B2750) held in an NiTArray<VertPool *>, and the
	triangle blocks are TriPool * in an NiTArray<TriPool *> (its SetSize
	0x412BC0, SetAt 0x412C40 and SetAtGrow 0x416E70, retail's 0x4BBAE0,
	0x4BBB60 and 0x4C49A0). TriPool has no constructor there and is
	allocated as 0xC0 bytes, as in retail: 32 triangles of three unsigned
	short corners, a plain block. The method names are DamageTool.exe's too (Purge,
	SetBaseVertBuffer, SetBaseTriBuffer, SetVert, PushVert, PushTri,
	CollectVerts and CollectTris, PackVerts and PackTris, paired by
	sibling.py).

	Evidence: VertPool is 0x10 bytes, built by 0x4B2750 (32
	vertices, and 32 texture coordinates, normals and colours when asked
	for). SimpleFeatureCollector is 0x54 bytes without a vtable, built by
	0x4B27F0 and destroyed by 0x4B28A0; MetaSurfacePolygonizer's statics
	(0x4B35C0) build three. FeatureCollector is 0x58 bytes with a
	vtable (0x88C61C, its deleting destructor only), built by 0x4B2D40 and
	destroyed by 0x4B2E20; the polygonizer's statics (0x4BCC70) build one.
	The two keep the same members in a different order.

===============================================================================
*/

#ifndef __DAMAGEMESH_H__
#define __DAMAGEMESH_H__

#include "NiColor.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiTArray.h"

// the vertices of a mesh past its first arrays, 32 to a block
class VertPool {
public:
	enum {
		SIZE				= 32
	};

	NiPoint3 *			vertices;			// 0x00 owned
	NiPoint2 *			textures;			// 0x04 owned, or NULL
	NiPoint3 *			normals;			// 0x08 owned, or NULL
	NiColorA *			colors;				// 0x0C owned, or NULL

						VertPool( bool hasTextures, bool hasNormals, bool hasColors );
						~VertPool() { delete [] vertices; delete [] textures; delete [] normals; delete [] colors; }

	// the arrays (invented): FeatureCollector::PushVert reads them through these
	NiPoint3 *			GetVertices() const { return vertices; }
	NiPoint2 *			GetTextures() const { return textures; }
	NiPoint3 *			GetNormals() const { return normals; }
	NiColorA *			GetColors() const { return colors; }
};

// the triangles of a mesh past its first array, 32 to a block, three
// corner indices each; DamageTool.exe names the class (NiTArray<TriPool *>)
// and shows no member of it
class TriPool {
public:
	enum {
		SIZE				= 32
	};

	// the corners as an array (invented): both PushTri copies need three
	// inline sites after the block array's Add to keep its SetSize and SetAt
	// out of line as retail and DamageTool.exe call them (c2trace: Add's
	// share must fall under 240 from 500), and the stores' order puts the
	// index's increment outside the call, so a conversion rather than an
	// operator[] (which stores after the increment); only the budget shows it
	operator unsigned short *() { return corners; }

	unsigned short		corners[SIZE * 3];	// 0x00 (name invented)
};

/*
================
SimpleFeatureCollector

The mesh MetaSurfacePolygonizer builds into. The first arrays start empty.
================
*/
class SimpleFeatureCollector {
public:
						SimpleFeatureCollector( bool hasTextures_, bool hasNormals_, bool hasColors_ );
						~SimpleFeatureCollector();

	// the counts (names invented): inline accessors, as their unsigned short
	// results show where MetaSurfacePolygonizer::CollectFeatures widens each
	// count once from a word register ( mov si, [eax+6]; and esi, 0xffff ),
	// which a member read into an int gives as xor; mov
	unsigned short		GetVertexCount() const { return vertexCount; }
	unsigned short		GetTriangleCount() const { return triangleCount; }
	// forgets the counts and the first arrays
	void				Reset();
	// frees the blocks
	void				Purge();
	// the first arrays: capacity vertices, empty
	void				SetBaseVertBuffer( unsigned short capacity, NiPoint3 *vertices_, NiPoint2 *textures_, NiPoint3 *normals_,
										 NiColorA *colors_ );
	void				SetBaseTriBuffer( unsigned short capacity, unsigned short *triangles_ );
	// appends a vertex, in the first arrays while they have room and then in
	// the blocks; the optional values may be NULL; returns its index
	unsigned short		PushVert( const NiPoint3 *vertex, const NiPoint2 *texture, const NiPoint3 *normal, const NiColorA *color );
	// appends a triangle; returns its index
	unsigned short		PushTri( unsigned short corner0, unsigned short corner1, unsigned short corner2 );
	// copies every vertex out, the first arrays then the blocks; the
	// optional arrays may be NULL
	void				CollectVerts( NiPoint3 *vertices_, NiPoint2 *textures_, NiPoint3 *normals_, NiColorA *colors_ );
	// copies every triangle's three indices out
	void				CollectTris( unsigned short *triangles_ );

	bool				hasTextures;		// 0x00
	bool				hasNormals;			// 0x01
	bool				hasColors;			// 0x02
	unsigned short		vertexCount;		// 0x04
	unsigned short		triangleCount;		// 0x06
	unsigned short		vertexCapacity;		// 0x08 the first arrays' vertices
	NiPoint3 *			vertices;			// 0x0C
	NiPoint3 *			normals;			// 0x10
	NiPoint2 *			textures;			// 0x14
	NiColorA *			colors;				// 0x18
	unsigned short		triangleCapacity;	// 0x1C the first array's triangles
	unsigned short *	triangles;			// 0x20 three indices each
	NiTArray<VertPool *>	vertexBlocks;	// 0x24 owned
	NiTArray<TriPool *>	triangleBlocks;			// 0x3C owned, 32 triangles each
};

/*
================
FeatureCollector

The mesh the polygonizer builds into. The first arrays come full.
================
*/
// FUNCTION: STBC 0x004b2e00 ??_GFeatureCollector@@UAEPAXI@Z @game/DamageMesh
class FeatureCollector {
public:
						FeatureCollector( bool hasTextures_, bool hasNormals_, bool hasColors_ );
	virtual				~FeatureCollector();

	// the counts (names invented, as SimpleFeatureCollector's): inline
	// accessors, as MetaVolumePolygonizer::CollectFeatures and DamageTool's
	// copy (0x414A10) widen the count from a word register ( mov ax, [eax+8];
	// and eax, 0xffff )
	unsigned short		GetVertexCount() const { return vertexCount; }
	unsigned short		GetTriangleCount() const { return triangleCount; }

	// the first arrays: capacity vertices, all in use
	void				SetBaseVertBuffer( unsigned short capacity, NiPoint3 *vertices_, NiPoint3 *normals_, NiPoint2 *textures_,
										 NiColorA *colors_ );
	void				SetBaseTriBuffer( unsigned short capacity, unsigned short *triangles_ );
	// overwrites a vertex; the optional values may be NULL
	void				SetVert( unsigned short index, const NiPoint3 *vertex, const NiPoint2 *texture, const NiPoint3 *normal,
								   const NiColorA *color );
	// appends a vertex or a triangle, into the blocks once the first arrays
	// are full; returns its index
	unsigned short		PushVert( const NiPoint3 *vertex, const NiPoint2 *texture, const NiPoint3 *normal, const NiColorA *color );
	unsigned short		PushTri( unsigned short corner0, unsigned short corner1, unsigned short corner2 );
	// frees the blocks and empties their arrays
	void				Purge();
	// copies each vertex out to the slot remap gives it, skipping 0xFFFF
	void				PackVerts( unsigned short *remap, NiPoint3 *vertices_, NiPoint2 *textures_, NiPoint3 *normals_,
									 NiColorA *colors_ );
	// copies each triangle out to the slot remap gives it, skipping 0xFFFF
	void				PackTris( unsigned short *triangles_, unsigned short *remap );

	bool				hasNormals;			// 0x04
	bool				hasColors;			// 0x05
	bool				hasTextures;		// 0x06
	unsigned short		triangleCount;		// 0x08
	unsigned short		vertexCount;		// 0x0A
	unsigned short		vertexCapacity;		// 0x0C
	NiPoint3 *			vertices;			// 0x10
	NiPoint3 *			normals;			// 0x14
	NiPoint2 *			textures;			// 0x18
	NiColorA *			colors;				// 0x1C
	unsigned short		triangleCapacity;	// 0x20
	unsigned short *	triangles;			// 0x24
	NiTArray<VertPool *>	vertexBlocks;	// 0x28 owned
	NiTArray<TriPool *>	triangleBlocks;			// 0x40 owned, 32 triangles each
};

/*
================
FeatureCollector::PushVert

PushVert and PushTri are inline: retail expands both in
MetaVolumePolygonizer::Polygonize( Voxel &, VoxelBsp * ) and keeps
their out-of-line copies (0x4C4E10, 0x4C5000) among the polygonizer's
template copies, where DamageTool.exe has its PushVert and PushTri
(0x4170B0, 0x4172A0).
================
*/
// FUNCTION: STBC 0x004c4e10 ?PushVert@FeatureCollector@@QAEGPBVNiPoint3@@PBVNiPoint2@@0PBVNiColorA@@@Z @game/DamagePolygonizer
inline unsigned short FeatureCollector::PushVert( const NiPoint3 *vertex, const NiPoint2 *texture, const NiPoint3 *normal,
												 const NiColorA *color ) {
	if ( vertexCount < vertexCapacity ) {
		vertices[vertexCount] = *vertex;
		if ( texture != NULL ) {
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
		block->GetVertices()[slot] = *vertex;
		if ( texture != NULL ) {
			block->GetTextures()[slot] = *texture;
		}
		if ( normal != NULL ) {
			block->GetNormals()[slot] = *normal;
		}
		if ( color != NULL ) {
			block->GetColors()[slot] = *color;
		}
	}
	vertexCount++;
	return vertexCount - 1;
}

/*
================
FeatureCollector::PushTri
================
*/
// FUNCTION: STBC 0x004c5000 ?PushTri@FeatureCollector@@QAEGGGG@Z @game/DamagePolygonizer
inline unsigned short FeatureCollector::PushTri( unsigned short corner0, unsigned short corner1, unsigned short corner2 ) {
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

#endif /* !__DAMAGEMESH_H__ */
