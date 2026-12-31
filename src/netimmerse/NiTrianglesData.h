/*
===============================================================================

	NiTrianglesData.h

	Triangle data drawn as a plain triangle list, three vertices to a
	triangle, of which only the first active ones are drawn.

	Evidence: the NiRTTI (0x9A2540, initialised at 0x80B130) is named
	"NiTrianglesData" with NiTriBasedGeomData's as its base; CreateFromStream
	(0x80B4B0) allocates 0x3C bytes, runs NiTriBasedGeomData's constructor,
	stores the vtable 0x89A300 (18 slots; the load record's follows) and
	clears the word at 0x38. Slot 16 (0x80B810) clamps its count to the
	triangle count into 0x38 and slot 17 returns it; slot 12 passes a third
	of its vertex count to slot 16 and slot 13 returns three times 0x38.
	The renderer's slot 46 draws it. Member names follow the Gamebryo
	lineage (m_usActiveTriangles); the class has no counterpart there.

===============================================================================
*/

#ifndef __NITRIANGLESDATA_H__
#define __NITRIANGLESDATA_H__

#include "NiTriBasedGeomData.h"
#include "NiStream.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0080B7D0 ??_GNiTrianglesData@@UAEPAXI@Z @netimmerse/NiTrianglesData
// FUNCTION: STBC 0x80B7F0 ??1NiTrianglesData@@UAE@XZ @netimmerse/NiTrianglesData
class NiTrianglesData : public NiTriBasedGeomData {
public:
	// FUNCTION: STBC 0x80B7C0 ?GetRTTI@NiTrianglesData@@UBEPBVNiRTTI@@XZ @netimmerse/NiTrianglesData
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTrianglesData );
public:

	/*
	================
	NiTrianglesData::LinkRecord

	The record CreateFromStream hands the stream: NiObject's link ID under a
	vtable of its own (0x89A348). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x80B550 ??_GLinkRecord@NiTrianglesData@@UAEPAXI@Z @netimmerse/NiTrianglesData
	// FUNCTION: STBC 0x80B570 ??1LinkRecord@NiTrianglesData@@UAE@XZ @netimmerse/NiTrianglesData
	class LinkRecord : public NiObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	// the vertices in use: three to an active triangle
	virtual void			SetActiveVertexCount( unsigned short count );
	virtual unsigned short	GetActiveVertexCount() const;
	virtual void			CalculateNormals();

	// the triangles in use, at most the triangle count
	virtual void			SetActiveTriangleCount( unsigned short count );
	virtual unsigned short	GetActiveTriangleCount() const;

	// three vertices to each triangle
							NiTrianglesData( NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_, NiPoint2 *textures_, unsigned short triangleCount_ );
							NiTrianglesData();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	unsigned short			activeTriangleCount;
};

NiRegisterStream( NiTrianglesData );

/*
================
NiTrianglesData::SetActiveTriangleCount
================
*/
// FUNCTION: STBC 0x80B810 ?SetActiveTriangleCount@NiTrianglesData@@UAEXG@Z @netimmerse/NiTrianglesData
inline void NiTrianglesData::SetActiveTriangleCount( unsigned short count ) {
	if ( count <= triangleCount ) {
		activeTriangleCount = count;
	} else {
		activeTriangleCount = triangleCount;
	}
}

/*
================
NiTrianglesData::GetActiveTriangleCount
================
*/
// FUNCTION: STBC 0x80B830 ?GetActiveTriangleCount@NiTrianglesData@@UBEGXZ @netimmerse/NiTrianglesData
inline unsigned short NiTrianglesData::GetActiveTriangleCount() const {
	return activeTriangleCount;
}

/*
================
NiTrianglesData::SetActiveVertexCount
================
*/
// FUNCTION: STBC 0x80B840 ?SetActiveVertexCount@NiTrianglesData@@UAEXG@Z @netimmerse/NiTrianglesData
inline void NiTrianglesData::SetActiveVertexCount( unsigned short count ) {
	SetActiveTriangleCount( count / 3 );
}

/*
================
NiTrianglesData::GetActiveVertexCount
================
*/
// FUNCTION: STBC 0x80B870 ?GetActiveVertexCount@NiTrianglesData@@UBEGXZ @netimmerse/NiTrianglesData
inline unsigned short NiTrianglesData::GetActiveVertexCount() const {
	return activeTriangleCount * 3;
}

#endif /* !__NITRIANGLESDATA_H__ */
