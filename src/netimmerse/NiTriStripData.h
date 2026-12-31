/*
===============================================================================

	NiTriStripData.h

	Triangle data drawn as one triangle strip, of which only the first
	active triangles are drawn.

	Evidence: the NiRTTI (0x9A2638, initialised at 0x80CFC0) is named
	"NiTriStripData" with NiTriBasedGeomData's as its base; CreateFromStream
	(0x80D590) allocates 0x3C bytes, runs NiTriBasedGeomData's constructor,
	stores the vtable 0x89A4C4 (18 slots; the load record's follows) and
	clears the word at 0x38. Slot 16 (0x80D9D0) clamps its count to the
	triangle count into 0x38 and slot 17 returns it; slot 12 (0x80D980)
	stores two less than its vertex count (the triangle count from the
	whole strip, 0 under three vertices) and slot 13 returns two more than
	0x38 (0 without triangles). The renderer's slot 47 draws it. Member
	names follow the Gamebryo lineage (m_usActiveTriangles).

===============================================================================
*/

#ifndef __NITRISTRIPDATA_H__
#define __NITRISTRIPDATA_H__

#include "NiTriBasedGeomData.h"
#include "NiStream.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0080D940 ??_GNiTriStripData@@UAEPAXI@Z @netimmerse/NiTriStripData
// FUNCTION: STBC 0x80D960 ??1NiTriStripData@@UAE@XZ @netimmerse/NiTriStripData
class NiTriStripData : public NiTriBasedGeomData {
public:
	// FUNCTION: STBC 0x80D930 ?GetRTTI@NiTriStripData@@UBEPBVNiRTTI@@XZ @netimmerse/NiTriStripData
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTriStripData );
public:

	/*
	================
	NiTriStripData::LinkRecord

	The record CreateFromStream hands the stream: NiObject's link ID under a
	vtable of its own (0x89A50C). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x80D630 ??_GLinkRecord@NiTriStripData@@UAEPAXI@Z @netimmerse/NiTriStripData
	// FUNCTION: STBC 0x80D650 ??1LinkRecord@NiTriStripData@@UAE@XZ @netimmerse/NiTriStripData
	class LinkRecord : public NiObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	// the vertices in use: two more than the active triangles
	virtual void			SetActiveVertexCount( unsigned short count );
	virtual unsigned short	GetActiveVertexCount() const;
	virtual void			CalculateNormals();

	// the triangles in use, at most the triangle count
	virtual void			SetActiveTriangleCount( unsigned short count );
	virtual unsigned short	GetActiveTriangleCount() const;

	// the strip's vertices: two more than its triangles
							NiTriStripData( NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_, NiPoint2 *textures_, unsigned short triangleCount_ );
							NiTriStripData();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	unsigned short			activeTriangleCount;
};

NiRegisterStream( NiTriStripData );

/*
================
NiTriStripData::SetActiveVertexCount

A strip of fewer than three vertices has no triangles.
================
*/
// FUNCTION: STBC 0x80D980 ?SetActiveVertexCount@NiTriStripData@@UAEXG@Z @netimmerse/NiTriStripData
inline void NiTriStripData::SetActiveVertexCount( unsigned short count ) {
	if ( count > 2 ) {
		if ( count < vertexCount ) {
			activeTriangleCount = count - 2;
		} else {
			activeTriangleCount = triangleCount;
		}
	} else {
		activeTriangleCount = 0;
	}
}

/*
================
NiTriStripData::GetActiveVertexCount
================
*/
// FUNCTION: STBC 0x80D9B0 ?GetActiveVertexCount@NiTriStripData@@UBEGXZ @netimmerse/NiTriStripData
inline unsigned short NiTriStripData::GetActiveVertexCount() const {
	if ( activeTriangleCount > 0 ) {
		return activeTriangleCount + 2;
	}
	return 0;
}

/*
================
NiTriStripData::SetActiveTriangleCount
================
*/
// FUNCTION: STBC 0x80D9D0 ?SetActiveTriangleCount@NiTriStripData@@UAEXG@Z @netimmerse/NiTriStripData
inline void NiTriStripData::SetActiveTriangleCount( unsigned short count ) {
	if ( count < triangleCount ) {
		activeTriangleCount = count;
	} else {
		activeTriangleCount = triangleCount;
	}
}

/*
================
NiTriStripData::GetActiveTriangleCount
================
*/
// FUNCTION: STBC 0x80D9F0 ?GetActiveTriangleCount@NiTriStripData@@UBEGXZ @netimmerse/NiTriStripData
inline unsigned short NiTriStripData::GetActiveTriangleCount() const {
	return activeTriangleCount;
}

#endif /* !__NITRISTRIPDATA_H__ */
