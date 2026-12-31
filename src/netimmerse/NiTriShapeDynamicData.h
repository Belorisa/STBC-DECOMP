/*
===============================================================================

	NiTriShapeDynamicData.h

	Triangle list geometry data of which only a leading part is active:
	the shape draws the first activeVertices vertices and activeTriangles
	triangles.

	Evidence: the vtable at 0x89A414 (18 slots, NiTriShapeData's with
	GetRTTI, CreateClone, the six streaming slots, the destructor and the
	active count slots 12, 13, 16 and 17 replaced); the constructor
	(0x80C3E0) builds NiTriShapeData's over the active counts, then keeps
	the active counts at 0x48 and 0x4A and sets the full vertex and
	triangle counts; CreateFromStream allocates 0x4C bytes; the NiRTTI
	(0x9A25C0) is named "NiTriShapeDynamicData" with NiTriShapeData's as
	its base; the viewer strings name the members ("m_usActiveVertices",
	"m_usActiveTriangles"). The setters are inline: their copies (0x4FB5B0,
	0x4FB5C0) and the implicit destructor's (0x4FB580) come from a game
	unit.

===============================================================================
*/

#ifndef __NITRISHAPEDYNAMICDATA_H__
#define __NITRISHAPEDYNAMICDATA_H__

#include "NiTriShapeData.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x0080C8F0 ??_GNiTriShapeDynamicData@@UAEPAXI@Z @netimmerse/NiTriShapeDynamicData
// the implicit destructor; retail keeps TriShapeParticlesData's constructor's copy
// (its unwind and the deleting destructor reach it)
// FUNCTION: STBC 0x004FB580 ??1NiTriShapeDynamicData@@UAE@XZ @game/TriShapeParticles
class NiTriShapeDynamicData : public NiTriShapeData {
public:
	// FUNCTION: STBC 0x80C8E0 ?GetRTTI@NiTriShapeDynamicData@@UBEPBVNiRTTI@@XZ @netimmerse/NiTriShapeDynamicData
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiTriShapeDynamicData );
public:

	/*
	================
	NiTriShapeDynamicData::LinkRecord

	The record CreateFromStream hands the stream: NiObject's link ID under a
	vtable of its own. The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x0080C550 ??_GLinkRecord@NiTriShapeDynamicData@@UAEPAXI@Z @netimmerse/NiTriShapeDynamicData
	// FUNCTION: STBC 0x80C570 ??1LinkRecord@NiTriShapeDynamicData@@UAE@XZ @netimmerse/NiTriShapeDynamicData
	class LinkRecord : public NiObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual void			SetActiveVertexCount( unsigned short count );
	virtual unsigned short	GetActiveVertexCount() const;
	virtual void			SetActiveTriangleCount( unsigned short count );
	virtual unsigned short	GetActiveTriangleCount() const;

							NiTriShapeDynamicData( unsigned short vertexCount_, NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_, NiPoint2 *textures_, unsigned short triangleCount_, unsigned short *triList_, unsigned short activeVertices_, unsigned short activeTriangles_ );
							NiTriShapeDynamicData();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	unsigned short			activeVertices;		// the vertices drawn, from the first
	unsigned short			activeTriangles;	// the triangles drawn, from the first
};

NiRegisterStream( NiTriShapeDynamicData );

/*
================
NiTriShapeDynamicData::SetActiveVertexCount
================
*/
// FUNCTION: STBC 0x4FB5B0 ?SetActiveVertexCount@NiTriShapeDynamicData@@UAEXG@Z @game/TriShapeParticles
inline void NiTriShapeDynamicData::SetActiveVertexCount( unsigned short count ) {
	activeVertices = count;
}

/*
================
NiTriShapeDynamicData::SetActiveTriangleCount
================
*/
// FUNCTION: STBC 0x4FB5C0 ?SetActiveTriangleCount@NiTriShapeDynamicData@@UAEXG@Z @game/TriShapeParticles
inline void NiTriShapeDynamicData::SetActiveTriangleCount( unsigned short count ) {
	activeTriangles = count;
}

#endif /* !__NITRISHAPEDYNAMICDATA_H__ */
