/*
===============================================================================

	NiBezierRectangle.h

	A rectangular Bezier patch: ( degree + 1 ) squared control points,
	tessellated at up to level 6, with a neighbouring patch and edge per
	side.

	Evidence: the NiRTTI (0x9B31B8, built at 0x842280) is named
	"NiBezierRectangle" with NiBezierPatch's as its base; the vtable at
	0x89AD30 has NiBezierPatch's 47 slots, overrides 0, 1, 4-8, 10, 40,
	42 and 44-46, and adds 47-50 (0x842D50, 0x846420, 0x8470C0, 0x847450). The constructors (0x842410, 0x8424D0, 0x8425A0) pass the
	degree and its square control point count to NiBezierPatch's, clear the
	four edge words at 0x15C and the byte at 0x164, and allocate four blocks
	of 9 bytes (0x168-0x174), which the destructor (0x842640) frees.
	NiBezierMesh's patch linking (0x82FDA0) stores a patch and an edge
	number per side through 0x842690. NiBezierRectangle2 and 3 derive from
	it.

===============================================================================
*/

#ifndef __NIBEZIERRECTANGLE_H__
#define __NIBEZIERRECTANGLE_H__

#include "NiBezierPatch.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x847F60 ??_GNiBezierRectangle@@UAEPAXI@Z @netimmerse/NiBezierRectangle
class NiBezierRectangle : public NiBezierPatch {
public:
	// FUNCTION: STBC 0x847F50 ?GetRTTI@NiBezierRectangle@@UBEPBVNiRTTI@@XZ @netimmerse/NiBezierRectangle
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// the clone gets the neighbours and their edges
	NiDeclareClone( NiBezierRectangle );
public:

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiBezierRectangle();

	virtual unsigned char	GetMaxLevel();
	virtual bool			IsEdgeSplit( unsigned short start, unsigned short end, unsigned char gridLevel, unsigned char level_, unsigned char pass, short edge );
	virtual void			TessellateUniform( unsigned char level_ );
	virtual void			TessellateAdaptive( unsigned char level_ );
	virtual bool			ExceedsFlatnessTolerance( unsigned short, unsigned short, unsigned short, unsigned short );

	// refines the square at the grid point first, at the depth, from the
	// sides the parent split; TessellateAdaptive passes 0, its level, 0 and
	// the four corner flags. The two after it decide whether a grid segment
	// is split by testing the segment of the next size up, beside a side of
	// the patch or inside it (names invented)
	virtual void			Refine( unsigned char depth, unsigned char level_, unsigned short first, unsigned char *corners );
	virtual bool			IsSideSegmentSplit( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned char level_, unsigned short side );
	virtual bool			IsInnerSegmentSplit( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned char level_, bool odd );
	// whether the grid segment from ( u0, v0 ) to ( u1, v1 ) is in view and
	// longer on screen than screenTolerance allows (name invented)
	virtual bool			ExceedsScreenTolerance( unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1 );

							NiBezierRectangle( unsigned short degree_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals );
							NiBezierRectangle( unsigned short degree_, unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ );
							NiBezierRectangle();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	// the index of the patch across a side among the parent's children and
	// the number of its shared edge, 1-based, 0 for none (the
	// names are invented)
	void					SetNeighbor( unsigned short side, unsigned int neighbor, short edge );

	static const NiRTTI		rtti;

	// the vertex cache's grid: the segments of the highest level
	// (GetMaxLevel), and the points to a row
	enum {
		GRID_SEGMENTS		= 64
	};
	// the vertex cache's mark for a segment that isn't split, and the points
	// to a row (retail keeps both ahead of GRID_STEP, unread; names invented)
	static const unsigned short	NOT_SPLIT;
	static const unsigned short	GRID_ROW;
	// the parameter step between grid points
	static const float		GRID_STEP;

protected:
	// the patch TessellateAdaptive is tessellating; ExceedsScreenTolerance compares against it (name
	// invented)
	static NiBezierRectangle *	current;

	unsigned int			neighbors[4];		// per side, the neighbour's index among the parent's children (the name is invented)
	short					neighborEdges[4];	// the neighbour's shared edge per side (the name is invented)
	unsigned char			tessellationPass;	// (name invented) flipped by each TessellateAdaptive pass; IsEdgeSplit compares the caller's pass against it
	// owned blocks of 9 bytes: per side, a bit per grid point of the edge
	// that TessellateAdaptive found in the vertex cache (sides: the first row, the
	// first column, the last column, the last row); IsEdgeSplit reads them
	// when the caller's pass differs (the name is invented)
	char *					sideBits[4];
};

NiRegisterStream( NiBezierRectangle );

/*
================
NiBezierRectangle::GetMaxLevel
================
*/
// FUNCTION: STBC 0x847F90 ?GetMaxLevel@NiBezierRectangle@@UAEEXZ @netimmerse/NiBezierRectangle
inline unsigned char NiBezierRectangle::GetMaxLevel() {
	return 6;
}

#endif /* !__NIBEZIERRECTANGLE_H__ */
