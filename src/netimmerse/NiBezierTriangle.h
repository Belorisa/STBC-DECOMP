/*
===============================================================================

	NiBezierTriangle.h

	A triangular Bezier patch: ( degree + 1 ) * ( degree + 2 ) / 2 control
	points, tessellated at up to level 7, with a neighbouring patch and edge
	per side.

	Evidence: the NiRTTI (0x9B3068, built at 0x8351B0) is named
	"NiBezierTriangle" with NiBezierPatch's as its base; the vtable at
	0x89A9CC has NiBezierPatch's 47 slots, overrides 0, 1, 4-8, 10, 40,
	42 and 44-46, and adds 47-49 (0x835D90, 0x836F30, 0x837DD0). The constructors (0x835340, 0x835410, 0x8354F0) pass the
	degree and its triangular control point count to NiBezierPatch's, clear
	the three edge words at 0x158 and the members 0x160-0x16C, and allocate
	three blocks of 17 bytes (0x170-0x178), which the destructor (0x835590)
	frees. NiBezierMesh's patch linking (0x82FDA0) stores a patch and an edge
	number per side through 0x8355D0. NiBezierTriangle2, 3 and 4 derive from
	it.

===============================================================================
*/

#ifndef __NIBEZIERTRIANGLE_H__
#define __NIBEZIERTRIANGLE_H__

#include "NiBezierPatch.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x838E20 ??_GNiBezierTriangle@@UAEPAXI@Z @netimmerse/NiBezierTriangle
class NiBezierTriangle : public NiBezierPatch {
public:
	// FUNCTION: STBC 0x838E10 ?GetRTTI@NiBezierTriangle@@UBEPBVNiRTTI@@XZ @netimmerse/NiBezierTriangle
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// the clone gets the neighbours and their edges
	NiDeclareClone( NiBezierTriangle );
public:

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiBezierTriangle();

	virtual unsigned char	GetMaxLevel();
	virtual bool			IsEdgeSplit( unsigned short start, unsigned short end, unsigned char gridLevel, unsigned char level_, unsigned char pass, short edge );
	virtual void			TessellateUniform( unsigned char level_ );
	virtual void			TessellateAdaptive( unsigned char level_ );
	virtual bool			ExceedsFlatnessTolerance( unsigned short, unsigned short, unsigned short, unsigned short );

	// refines a triangle of the grid from the sides the parent split;
	// TessellateAdaptive passes 0, its level, 0, 0, 0 and the three corner
	// flags. The two after it decide whether a grid segment is split by
	// testing the segment of the next size up, beside a side of the patch or
	// inside it (names invented)
	virtual void			Refine( unsigned char depth, unsigned char level_, unsigned short u, unsigned short v, bool inverted, unsigned char *corners );
	virtual bool			IsSideSegmentSplit( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned char level_, unsigned short side );
	virtual bool			IsInnerSegmentSplit( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned char level_, bool odd );

							NiBezierTriangle( unsigned short degree_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals );
							NiBezierTriangle( unsigned short degree_, unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ );
							NiBezierTriangle();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	// the index of the patch across a side among the parent's children and
	// the number of its shared edge, 1-based, 0 for none (the
	// names are invented)
	void					SetNeighbor( unsigned short side, unsigned int neighbor, short edge );

	static const NiRTTI		rtti;

	// the vertex cache's grid: the segments of the highest level
	// (GetMaxLevel); row r holds GRID_ROW - r points, and the first point
	// of the last row is GRID_LAST_ROW
	enum {
		GRID_SEGMENTS		= 128,
		GRID_LAST_ROW		= GRID_SEGMENTS * ( GRID_SEGMENTS + 3 ) / 2
	};
	// the vertex cache's mark for a segment that isn't split, and the points
	// of the grid's first row (retail keeps both ahead of GRID_STEP, unread;
	// names invented)
	static const unsigned short	NOT_SPLIT;
	static const unsigned short	GRID_ROW;

protected:
	// whether the grid segment from ( u0, v0 ) to ( u1, v1 ) is in view and
	// longer on screen than screenTolerance allows; NiBezierRectangle's is
	// its virtual slot 50 (name invented)
	bool					ExceedsScreenTolerance( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1 );

	// the parameter step between grid points
	static const float		GRID_STEP;

	// the patch TessellateAdaptive is tessellating (name invented)
	static NiBezierTriangle *	current;

	unsigned int			neighbors[3];		// per side, the neighbour's index among the parent's children (the name is invented)
	short					neighborEdges[3];	// the neighbour's shared edge per side (the name is invented)
	// the squared lengths of the three sides of the control triangle, set
	// by TessellateAdaptive; ExceedsFlatnessTolerance measures a segment's
	// bend along a side against them (names invented)
	float					rowLengthSquared;
	float					columnLengthSquared;
	float					diagonalLengthSquared;
	unsigned char			tessellationPass;	// (name invented) flipped by each TessellateAdaptive pass; IsEdgeSplit compares the caller's pass against it
	// owned blocks of 17 bytes: per side, a bit per grid point of the edge
	// that TessellateAdaptive found in the vertex cache (sides: the first row, the
	// first column, the diagonal); IsEdgeSplit reads them when the caller's
	// pass differs (the name is invented)
	char *					sideBits[3];
};

NiRegisterStream( NiBezierTriangle );

/*
================
NiBezierTriangle::GetMaxLevel
================
*/
// FUNCTION: STBC 0x838E50 ?GetMaxLevel@NiBezierTriangle@@UAEEXZ @netimmerse/NiBezierTriangle
inline unsigned char NiBezierTriangle::GetMaxLevel() {
	return 7;
}

#endif /* !__NIBEZIERTRIANGLE_H__ */
