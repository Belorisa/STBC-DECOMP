/*
===============================================================================

	NiTriangles.h

	A triangle list geometry object without an index list: an
	NiTriBasedGeom drawn from NiTrianglesData, three consecutive vertices to
	each triangle.

	Evidence: the static initializer at 0x80B880 builds the NiRTTI at
	0x9A2598 ("NiTriangles", based on NiTriBasedGeom's); the vtable at
	0x89A34C has NiTriBasedGeom's 49 slots and adds none (the load record's
	follows at 0x89A410); the constructors (0x80BA10, 0x80BAA0, 0x80BAC0)
	call NiTriBasedGeom's and add no members, the first creating the data
	from five arguments; CreateClone (0x80BD60) allocates 0xE4 bytes. Slot
	48 (0x80BAE0) gives triangle i the vertices 3i to 3i+2, and slot 23
	builds the bounding box tree over that implicit list.

===============================================================================
*/

#ifndef __NITRIANGLES_H__
#define __NITRIANGLES_H__

#include "NiTriBasedGeom.h"
#include "NiTrianglesData.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0080C210 ??_GNiTriangles@@UAEPAXI@Z @netimmerse/NiTriangles
// FUNCTION: STBC 0x80C230 ??1NiTriangles@@UAE@XZ @netimmerse/NiTriangles
class NiTriangles : public NiTriBasedGeom {
public:
	// FUNCTION: STBC 0x80C200 ?GetRTTI@NiTriangles@@UBEPBVNiRTTI@@XZ @netimmerse/NiTriangles
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTriangles );
public:

	/*
	================
	NiTriangles::LinkRecord

	The record CreateFromStream hands the stream. The class name is DamageTool.exe's.

	Evidence: CreateFromStream (0x80BDE0) allocates 0x2C bytes and stores the vptr
	0x89A410 after the link IDs, the property link ID array at 0x10 and the
	model data's link ID at 0x28.
	================
	*/
	// FUNCTION: STBC 0x80BEC0 ??_GLinkRecord@NiTriangles@@UAEPAXI@Z @netimmerse/NiTriangles
	// FUNCTION: STBC 0x80BEE0 ??1LinkRecord@NiTriangles@@UAE@XZ @netimmerse/NiTriangles
	class LinkRecord : public NiTriBasedGeom::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	// builds the bounding box tree
	virtual void			CreateOBB( int unknown );

	// draws the triangles through the camera's renderer and counts the
	// shapes, triangles and vertices drawn (DamageTool.exe's name)
	virtual void			Display( NiCamera *camera );

	virtual void			GetModelTriangle( unsigned short index, NiPoint3 *&vertex0, NiPoint3 *&vertex1, NiPoint3 *&vertex2 );
	virtual void			GetWorldTriangle( unsigned short index, NiPoint3 *&vertex0, NiPoint3 *&vertex1, NiPoint3 *&vertex2 );
	virtual void			GetPickInfo( unsigned short index, unsigned short &index0, unsigned short &index1, unsigned short &index2 );

							NiTriangles( NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_, NiPoint2 *textures_, unsigned short triangleCount_ );
							NiTriangles( NiTrianglesData *data );
protected:
							NiTriangles();
public:

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	// the class's own active counts, which read the member where the base
	// classes' go through the virtual accessor (AnimOnly.exe 0x451210 and
	// 0x451240, in NiTriangles.cpp, called by Display)
	unsigned short			GetActiveTriangleCount() const {
								NiTrianglesData *data = NiSmartPointerCast( NiTrianglesData, modelData );
								return data->GetActiveTriangleCount();
							}
	unsigned short			GetActiveVertexCount() const {
								NiTrianglesData *data = NiSmartPointerCast( NiTrianglesData, modelData );
								return data->GetActiveVertexCount();
							}

	// the model data as what it is (name invented)
	NiTrianglesData *		GetTrianglesData() const { return (NiTrianglesData *)(NiGeometryData *)modelData; }
};

NiRegisterStream( NiTriangles );

#endif /* !__NITRIANGLES_H__ */
