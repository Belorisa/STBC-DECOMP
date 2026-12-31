/*
===============================================================================

	NiBezierMesh.h

	A node whose children are Bezier patches sharing one set of control
	vertices: the mesh owns the vertex, texture coordinate and color arrays
	and an array of edge control-point indices.

	Evidence: the NiRTTI (0x9B2F28, built at 0x82E080) is named
	"NiBezierMesh" with NiNode's as its base; the vtable at 0x89A7DC has
	NiNode's 44 slots and adds 1 (0x89A890, which follows, is the edge
	array's); the creation function the stream registers (0x831510)
	allocates 0x100 bytes. The constructors (0x82E210, 0x82E3B0) store the
	vertex count at 0xE8 and the arrays at 0xEC (12-byte positions), 0xF0
	(8-byte texture coordinates) and 0xF4 (16-byte colors), clear the edge
	array (0xF8) and its count (0xFC), and set the two bytes at 0xFE and
	0xFF; the byte at 0xEA is 1 exactly when there are texture coordinates.
	The destructor (0x82E530) deletes the edge array and frees the three
	arrays. LoadBinary (0x831730) reads the edge indices into an
	NiTSimpleArray<unsigned short> (vptr 0x89A890) four per edge.
	NiMorphController's Update morphs the vertices of a target that is not
	an NiTriBasedGeom through 0xE8 and 0xEC, then calls 0x830B80, 0x82FA40
	and slot 38 (UpdateWorldBound).

===============================================================================
*/

#ifndef __NIBEZIERMESH_H__
#define __NIBEZIERMESH_H__

#include "NiNode.h"
#include "NiBezierPatch.h"
#include "NiTSimpleArray.h"
#include "NiStreamMacros.h"

class NiBezierPatch;
class NiCamera;
class NiColorA;
class NiPoint2;

// FUNCTION: STBC 0x8320A0 ??_GNiBezierMesh@@UAEPAXI@Z @netimmerse/NiBezierMesh
class NiBezierMesh : public NiNode {
public:
	// flags, past NiAVObject's (names invented: the patches the mesh adds
	// take them as their computeNormals and their ADAPTIVE flag)
	enum {
		COMPUTE_NORMALS_POS		= 5,
		COMPUTE_NORMALS_MASK	= 0x0020,	// the first constructor's last argument
		ADAPTIVE_POS			= 6,
		ADAPTIVE_BITS			= 0x0001,	// SetField's width mask
		ADAPTIVE_MASK			= 0x0040	// cleared by the constructors after visiting the patches
	};

	// FUNCTION: STBC 0x832090 ?GetRTTI@NiBezierMesh@@UBEPBVNiRTTI@@XZ @netimmerse/NiBezierMesh
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// the clone gets copies of the arrays and the edges
	NiDeclareClone( NiBezierMesh );
public:

	/*
	================
	NiBezierMesh::LinkRecord

	The record CreateFromStream hands the stream: NiNode's, under its own vtable.
	The class name follows DamageTool.exe's records (no build shows this one).

	Evidence: CreateFromStream (0x831510) allocates 0x58 bytes, builds NiNode's
	record and stores the vptr 0x89A894 last.
	================
	*/
	// FUNCTION: STBC 0x8316D0 ??_GLinkRecord@NiBezierMesh@@UAEPAXI@Z @netimmerse/NiBezierMesh
	// FUNCTION: STBC 0x8316F0 ??1LinkRecord@NiBezierMesh@@UAE@XZ @netimmerse/NiBezierMesh
	class LinkRecord : public NiNode::LinkRecord {
	};

	virtual void			ProcessClone( NiObject *clone );

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiBezierMesh();

	virtual bool			FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick );

	// retessellates every patch at the level, when it differs from the
	// mesh's and does not exceed maxLevel (name invented)
	virtual void			SetLevel( unsigned char );

							NiBezierMesh( unsigned short vertexCount_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals );
							NiBezierMesh();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	bool					GetComputeNormals() const { return ( flags >> COMPUTE_NORMALS_POS ) & 1; }
	// the ADAPTIVE field as SetAdaptive( int ) takes it (name invented;
	// AnimOnly.exe 0x4DA4D0, called by SetAdaptive and IsEqual)
	int						GetAdaptive() const { return GetField( ADAPTIVE_BITS, ADAPTIVE_POS ); }
	unsigned char			GetLevel() const { return level; }
	unsigned short			GetVertexCount() const { return vertexCount; }
	NiPoint3 *				GetVertices() const { return ctrlPoint; }
	// (names invented, after NiGeometry's.) Retail has no caller; the SDK's
	// STBCExporter.dlu copies the mesh's arrays through them (0x10036DF7,
	// 0x10036E4B)
	NiPoint2 *				GetTextures() const;
	NiColorA *				GetColors() const;

	// set from the first constructor's argument, which the patches the mesh
	// adds take as their computeNormals (name invented)
	void					SetComputeNormals( bool computeNormals );
	// handed to the patch children as their ADAPTIVE flag (name invented)
	void					SetAdaptive( bool adaptive );
	// SetAdaptive as a flag field; nothing in retail calls it (name
	// invented). TODO identity: the SDK's debug build has the constructors
	// call one such function, so the inline SetAdaptive above may be this
	// one expanded
	void					SetAdaptive( int adaptive );

	// hands the texture set count to every patch child when it changes;
	// nothing in retail calls it (name invented)
	void					SetTextureSets( unsigned short textureSets_ );
	// hand the patch's flatnessTolerance, screenTolerance and lodCamera to
	// every patch child; nothing in retail calls them (names invented)
	void					SetFlatnessTolerance( float flatnessTolerance );
	void					SetScreenTolerance( float screenTolerance );
	void					SetLodCamera( NiCamera *camera );
	// grows the control arrays by three points per edge, places them
	// (PlaceEdgePoints) and hands the arrays to every patch child,
	// retessellated at level; nothing in retail calls it (name invented)
	void					AddEdgePoints();
	// adds a quartic triangle over the twelve points (the corners, two per
	// side and three inside), sharing or adding the three edges' interior
	// control points; takes and frees the points; the first argument is
	// unused (the debug copy asserts usDegree == 3, AnimOnly.exe 0x4D5DCD);
	// nothing in retail calls it (name invented)
	void					AddQuarticTriangle( unsigned short degree, unsigned short *points );
	// compacts the children and links every pair of patches that share a
	// side (equal corner points, in either direction) as neighbours, the
	// edge number negative when the side runs the other way; nothing in
	// retail calls it (name invented)
	void					LinkNeighbors();
	// add a triangular (rectangular) patch of the degree, 2 to 4 (2 or 3),
	// over the control points the indices name, lowering maxLevel to the
	// patch's highest level; nothing in retail calls them (names invented)
	void					AddTriangle( unsigned short degree, unsigned short *indices );
	void					AddRectangle( unsigned short degree, unsigned short *indices );
	// places the three interior control points of each edge between its
	// corner points (name invented)
	void					PlaceEdgePoints();
	// retessellates every patch at its own level (name invented; NiMorphController's
	// Update calls it after morphing the vertices)
	void					Retessellate();

	static const NiRTTI		rtti;

protected:
	unsigned short			vertexCount;
	unsigned short			textureSets;	// 1 with texture coordinates, else 0
	// names: AnimOnly.exe 0x4D865F (NiBezierMesh.cpp, CopyMembers) asserts
	// m_pCtrlPoint, m_pCtrlTexture, m_pCtrlColor and m_pMaxTrianglePatchSides
	NiPoint3 *				ctrlPoint;		// heap arrays of vertexCount elements, owned
	NiPoint2 *				ctrlTexture;
	NiColorA *				ctrlColor;
	NiTSimpleArray<unsigned short> *	maxTrianglePatchSides;	// owned: four control-point indices per edge
	unsigned short			edgeCount;
	unsigned char			level;			// the patches' tessellation level (name invented)
	unsigned char			maxLevel;		// the highest level SetLevel accepts (name invented)
};

NiRegisterStream( NiBezierMesh );

/*
================
NiBezierMesh::GetTextures
================
*/
inline NiPoint2 *NiBezierMesh::GetTextures() const {
	return ctrlTexture;
}

/*
================
NiBezierMesh::GetColors
================
*/
inline NiColorA *NiBezierMesh::GetColors() const {
	return ctrlColor;
}

#endif /* !__NIBEZIERMESH_H__ */
