/*
===============================================================================

	NiBinaryVoxelData.h

	A model's solid volume as a grid of voxels, with flag bits per cell and
	a tree of cell data in one block, for the visible damage system. The
	class is the game's own, written in NetImmerse's style: it streams in
	NIF files under the name "NiBinaryVoxelData" (0x8DD2A8).

	0x6C bytes. Evidence: the NiRTTI at 0x983930 is named
	"NiBinaryVoxelData" with NiObject's as its base; the vtable 0x88C57C
	(12 slots) replaces GetRTTI (0x4AC350), the six streaming slots
	(0x4A5890 LoadBinary, 0x4A5880 LinkObject, 0x4A5B10
	RegisterStreamables, 0x4A5B20 SaveBinary, 0x4A5CE0 IsEqual) and the
	destructor (0x4A7B40); the constructor is 0x4A7AE0, the destructor
	0x4A7B60. LoadBinary and SaveBinary give the layout: three 16-bit grid
	sizes, a float, two points, a count of planes and the planes, seven bit
	arrays of one bit per cell, and a block of the given size that five
	pointers point into (stored in the file as offsets from its start).
	The voxelizer (0x4B0940) fills the members directly and then calls
	BuildBits (0x4A7BD0) for the bit arrays. The member names are invented.

	BuildBits and the line geometry give their meaning: the grid's cells
	are cellSize wide and start at boundMin, and boundMax is the grid's
	far corner (GetVoxelGridVisualRep, 0x4AABE0); cellBits says a cell's lowest
	corner is inside the model, edgeBits[axis] that the cell's edge from
	that corner along the axis meets it, faceBits the same for the three
	faces at that corner.

	Retail's layout shows more than one original file: an <iostream> pair
	of initialisers at 0x4AA770 starts a second object, which holds the
	line geometry, GetTree and the row and slice functions up to 0x4ABEA0.
	This unit compiles them together.

===============================================================================
*/

#ifndef __NIBINARYVOXELDATA_H__
#define __NIBINARYVOXELDATA_H__

#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPlane.h"
#include "NiStreamMacros.h"
#include "NiTList.h"

class NiStream;
class NiAVObject;
class NiNode;
class NiLines;

/*
	The block of a NiBinaryVoxelData holds the grid as runs of cells. Each
	plane of the grid along z is a Slice; a slice lists its runs of rows
	along y (Slice::Range), and each row lists its runs of cells along x.
	The rows of cells inside the model (Inside) come first, then the rows of
	cells on its surface (Boundary), whose runs point to the packed tree of
	each cell (VoxelPackedBsp). In the file every pointer is an offset from
	the start of its part of the block (ConvertToOffsets, ConvertToPointers).

	The type and method names are DamageTool.exe's (its COFF symbols,
	0x4047C0 to 0x406490): there the class is BinaryVoxel, with Slice,
	Slice::Range, Inside, Boundary, VoxelPackedBsp and Dim3 nested in it, and
	the unpacked tree is VoxelBsp with its ClipedPoly. Retail's class streams
	as NiBinaryVoxelData (its NiRTTI), so the nested types sit in it. Where
	retail's signatures differ from DamageTool's (the trees clipped in their
	packed form, with the nodes and planes as arguments), they stay fitted to
	retail. VoxelSpan and VoxelSurfaceSpan, the runs inside a row, have no
	DamageTool name (invented names).
*/

class VoxelBsp;

// a run of cells along x, from start up to end (not included)
struct VoxelSpan {
	unsigned short		start;
	unsigned short		end;
};

// FUNCTION: STBC 0x004a7b40 ??_GNiBinaryVoxelData@@UAEPAXI@Z @game/NiBinaryVoxelData
class NiBinaryVoxelData : public NiObject {
public:
	struct VoxelPackedBsp;
	struct Inside;
	struct Boundary;
	struct Slice;
	struct Dim3;

	// FUNCTION: STBC 0x004ac350 ?GetRTTI@NiBinaryVoxelData@@UBEPBVNiRTTI@@XZ @game/NiBinaryVoxelData
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiBinaryVoxelData();

							NiBinaryVoxelData();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the grid's corners, and its points along each axis (invented, for
	// MetaVolumePolygonizer::SetClippingVolume)
	void					GetBounds( NiPoint3 &min, NiPoint3 &max ) const { min = boundMin; max = boundMax; }
	void					GetSize( unsigned short &x, unsigned short &y, unsigned short &z ) const { x = sizeX; y = sizeY; z = sizeZ; }
	// the grid points along one axis, and whether x, y, z is a cell of the
	// grid (invented): only the operand order in BuildBits' bit clears shows
	// them
	unsigned short			GetSizeX() const { return sizeX; }
	unsigned short			GetSizeY() const { return sizeY; }
	unsigned short			GetSizeZ() const { return sizeZ; }
	bool					IsInGrid( unsigned short x, unsigned short y, unsigned short z ) const {
		return x > 0 && y > 0 && z > 0 && x < GetSizeX() && y < GetSizeY() && z < GetSizeZ();
	}
	// the number of cells in the grid: one fewer than the grid points on
	// each axis
	int						GetCellCount() const { return ( sizeZ - 1 ) * ( sizeX - 1 ) * ( sizeY - 1 ); }

protected:
	// The block's pointers as offsets from the start of their parts, for
	// saving, and back (DamageTool.exe's ConvertToOffsets and
	// ConvertToPointers, 0x404840 and 0x404890, protected there; its
	// BinaryVoxelizer::Finalize calls ConvertToPointers too, 0x40B388, as
	// retail's does, so the voxelizer is a friend).
	void					ConvertToOffsets();
	void					ConvertToPointers();

	friend class BinaryVoxelizer;

public:

	// the tree of a surface cell; the same static object every call
	// (DamageTool.exe's Unpack, 0x4051C0, which also takes the cell's corner
	// and returns a new tree)
	VoxelBsp *				Unpack( const VoxelPackedBsp *cell );

	// The cell's bit in each bit array; false outside the grid. The cells are
	// numbered from 1 on each axis (invented names).
	bool					TestCellBit( unsigned short x, unsigned short y, unsigned short z );
	// the edges of the cell at x, y, z that the model's surface crosses, a
	// bit per edge from the bit arrays (invented names, as the members)
	unsigned int			GetSurfaceCrossings( unsigned short x, unsigned short y, unsigned short z );
	bool					TestEdgeBit( int array, unsigned short x, unsigned short y, unsigned short z );
	bool					TestFaceBit( int array, unsigned short x, unsigned short y, unsigned short z );
	// clear the bit of the cell; nothing outside the grid (invented names)
	void					ClearCellBit( unsigned short x, unsigned short y, unsigned short z );
	void					ClearEdgeBit( int array, unsigned short x, unsigned short y, unsigned short z );
	void					ClearFaceBit( int array, unsigned short x, unsigned short y, unsigned short z );

	// fills the bit arrays from the block (invented name)
	void					BuildBits();

	// queries of the cell at x, y, z (DamageTool.exe's VoxelIsInside and
	// VoxelIsBoundary, 0x4048F0 to 0x404990)
	bool					VoxelIsInside( unsigned short x, unsigned short y, unsigned short z ) const;
	bool					VoxelIsInside( unsigned short x, unsigned short y, unsigned short z, unsigned short &start, unsigned short &end ) const;
	bool					VoxelIsBoundary( unsigned short x, unsigned short y, unsigned short z, const VoxelPackedBsp *&cell ) const;
	bool					VoxelIsBoundary( unsigned short x, unsigned short y, unsigned short z, unsigned short &start, unsigned short &end, const VoxelPackedBsp *&cell ) const;

	// line geometry of the data, for looking at it (the first three are
	// DamageTool.exe's, 0x4049D0, 0x404BD0 and 0x404DC0; the edge lines have
	// no counterpart there, invented name)
	NiAVObject *			GetInsideVisualRep() const;
	NiAVObject *			GetBoundaryVisualRep() const;
	NiAVObject *			GetVoxelGridVisualRep() const;
	NiNode *				CreateEdgeLines();

	unsigned short			sizeX;			// 0x08 grid points along each axis
	unsigned short			sizeY;			// 0x0A
	unsigned short			sizeZ;			// 0x0C
	// The grid's cell size and corners (invented names: the voxelizer's
	// members of the same meaning, which it copies here).
	float					cellSize;		// 0x10 the voxelizer's first member
	NiPoint3				boundMin;		// 0x14
	NiPoint3				boundMax;		// 0x20
	unsigned int			planeCount;		// 0x2C
	NiPlane *				planes;			// 0x30
	VoxelPackedBsp *		nodes;			// 0x34 into the block: the nodes of the surface cells' trees
	char *					rows;			// 0x38 into the block: the inside rows, after the slices
	char *					surfaceRows;	// 0x3C into the block: the boundary rows
	Slice *					slices;			// 0x40 into the block: the slices, one after another
	Dim3 *					sliceRefs;		// 0x44 into the block: one per grid plane along z
	unsigned char *			cellBits;		// 0x48 one bit per cell
	unsigned char *			edgeBits[3];	// 0x4C one bit per cell each: the edge along the axis meets the surface (invented name)
	unsigned char *			faceBits[3];	// 0x58 one bit per cell each: the face at the corner does (invented name)
	char *					block;			// 0x64
	unsigned int			blockSize;		// 0x68
};

// One cell's tree, unpacked: the root among the data's nodes
// (NiBinaryVoxelData::Unpack).
class VoxelBsp {
public:
	// A convex polygon cut against the trees (Clip): the visible damage code
	// hands over triangles and gets back the parts inside the model. 0xC
	// bytes; the constructor is 0x4AC220 (DamageTool.exe's
	// ClipedPoly::ClipedPoly( int ), 0x406440, a class there). The member
	// names are invented.
	class ClipedPoly {
	public:
		int					count;			// vertices in use
		int					capacity;
		NiPoint3 *			vertices;		// capacity of them

							ClipedPoly( int capacity_ );
							~ClipedPoly() { delete [] vertices; }
	};

	NiBinaryVoxelData::VoxelPackedBsp *	nodes;
	NiPlane *			planes;
	unsigned short		root;

	bool				IsInside( const NiPoint3 &point );
	bool				IsSegmentInside( const NiPoint3 *start, const NiPoint3 *end );
	bool				IsTriangleInside( const NiPoint3 *point0, const NiPoint3 *point1, const NiPoint3 *point2 );
	// whether any part of the quad's two triangles is inside the model
	bool				IsQuadInside( const NiPoint3 *point0, const NiPoint3 *point1, const NiPoint3 *point2, const NiPoint3 *point3 );
	// adds the parts of the polygon inside the model to the list and deletes
	// the polygon (DamageTool.exe's Clip( ClipedPoly *,
	// NiTList<ClipedPoly *> & ) const, 0x404590)
	void				Clip( ClipedPoly *polygon, NiTList<ClipedPoly *> &inside ) const;
};

// A node of the solid BSP trees that model the surface inside each surface
// cell: the nodes on the positive and the negative side of the node's
// plane, as indices into the data's nodes (0 for none). A point past a
// missing positive side is outside the model, past a missing negative
// side inside it.
struct NiBinaryVoxelData::VoxelPackedBsp {
	unsigned short		front;			// the positive side
	unsigned short		back;			// the negative side
	unsigned short		plane;			// index into the data's planes

	bool				IsInside( VoxelPackedBsp *nodes, NiPlane *planes, const NiPoint3 &point );
	// whether any part of the segment is inside the model
	bool				IsSegmentInside( VoxelPackedBsp *nodes, NiPlane *planes, const NiPoint3 *start, const NiPoint3 *end );
	// whether any part of the triangle is inside the model
	bool				IsTriangleInside( VoxelPackedBsp *nodes, NiPlane *planes, const NiPoint3 *point0, const NiPoint3 *point1, const NiPoint3 *point2 );

	// The clips are DamageTool.exe's VoxelBsp::ClipNeg, ClipPosNeg and Clip
	// (0x403BC0, 0x403FB0, 0x404590), there on the unpacked tree; retail
	// clips the packed nodes.
	// the part of the polygon behind the node's plane; NULL when there is none
	void				ClipNeg( VoxelPackedBsp *nodes, NiPlane *planes, VoxelBsp::ClipedPoly *polygon, VoxelBsp::ClipedPoly **back );
	// the parts of the polygon in front of and behind the node's plane
	void				ClipPosNeg( VoxelPackedBsp *nodes, NiPlane *planes, VoxelBsp::ClipedPoly *polygon, VoxelBsp::ClipedPoly **front, VoxelBsp::ClipedPoly **back );
	// adds the parts of the polygon inside the model to the list and
	// deletes the polygon
	void				Clip( VoxelPackedBsp *nodes, NiPlane *planes, VoxelBsp::ClipedPoly *polygon, NiTList<VoxelBsp::ClipedPoly *> &inside );
};

// the runs of cells of one row that are inside the model
struct NiBinaryVoxelData::Inside {
	int					count;
	VoxelSpan			spans[1];		// count of them

	// the run holding cell x (DamageTool.exe's Inside::IsInside, 0x4053E0
	// and 0x405440)
	bool				IsInside( unsigned short x, unsigned short &start, unsigned short &end ) const;
	bool				IsInside( unsigned short x ) const;

	// DamageTool.exe's Inside::GetVisualRep (0x4055E0)
	NiAVObject *		GetVisualRep( const NiPoint3 &origin, float size ) const;
};

// a run of surface cells along x, with the data of each
struct VoxelSurfaceSpan {
	unsigned short		start;
	unsigned short		end;
	const NiBinaryVoxelData::VoxelPackedBsp *	cells;	// the root of each cell's tree, end - start of them; in the file an index into the nodes
};

// the runs of cells of one row that are on the model's surface
struct NiBinaryVoxelData::Boundary {
	int					count;
	VoxelSurfaceSpan	spans[1];		// count of them

	// the run holding cell x; the cell's data too when cell is set
	// (DamageTool.exe's Boundary::IsInside, 0x405490 and 0x405510)
	bool				IsInside( unsigned short x, unsigned short &start, unsigned short &end, const VoxelPackedBsp *&cell ) const;
	bool				IsInside( unsigned short x, const VoxelPackedBsp *&cell ) const;

	// DamageTool.exe's Boundary::ConvertToPointers and ConvertToOffsets
	// (0x405570, 0x4055A0)
	void				ConvertToPointers( const VoxelPackedBsp *nodes );
	void				ConvertToOffsets( const VoxelPackedBsp *nodes );

	// DamageTool.exe's Boundary::GetVisualRep (0x405A80)
	NiAVObject *		GetVisualRep( const NiPoint3 &origin, float size ) const;
};

// one plane of the grid along z: the runs of rows, then the row pointers
struct NiBinaryVoxelData::Slice {
	// a run of rows along y, from start up to end (not included); the rows
	// are firstRow onwards in the slice's list
	struct Range {
		unsigned int		start;
		unsigned int		end;
		unsigned int		firstRow;
	};

	// An entry of the slice's row lists: the row, in the file its offset
	// from the start of its part of the block (DamageTool.exe's
	// Slice::InsideEntry and Slice::BoundaryEntry, the structs its
	// SliceData::CollectInsideEntries and CollectBoundaryEntries fill; the
	// member names are invented).
	struct InsideEntry {
		union {
			Inside *		row;
			int				offset;
		};
	};
	struct BoundaryEntry {
		union {
			Boundary *		row;
			int				offset;
		};
	};

	unsigned short		solidCount;		// runs of rows of inside cells
	unsigned short		surfaceCount;	// runs of rows of boundary cells, after them
	Range				spans[1];		// solidCount + surfaceCount of them, then the rows

	// the run counts; retail extends each read of them on its own, as an
	// inline's unsigned short result (names invented, after DamageTool's
	// GetNumBoundaryEntries below)
	unsigned short		GetSolidCount( void ) const { return solidCount; }
	unsigned short		GetSurfaceCount( void ) const { return surfaceCount; }

	Range *				GetSurfaceSpans( void ) { return &spans[GetSolidCount()]; }
	const Range *		GetSurfaceSpans( void ) const { return &spans[GetSolidCount()]; }
	// The number of row entries the runs use: one past the last run's last
	// row. The index of the last run and the runs' base are values of their
	// own, as DamageTool.exe's out-of-line GetNumBoundaryEntries below has
	// them (0x40B8E0: the index cut to an unsigned short, and edx, 0xffff;
	// lea base; [base + index*12 + 4]; lea run, [base + index*12]); retail
	// cuts the index the same way where it expands them (0x4AB98D). A Range
	// reference to the run folds base and index into one term instead.
	unsigned short		GetRowCount( void ) const {
		if ( GetSolidCount() > 0 ) {
			unsigned short last = GetSolidCount() - 1;
			const Range *runs = spans;
			return runs[last].firstRow + runs[last].end - runs[last].start;
		}
		return 0;
	}
	// DamageTool.exe's ?GetNumBoundaryEntries@Slice@BinaryVoxel@@QBEGXZ (0x40B8E0):
	// the surface runs' row count, the same body
	unsigned short		GetNumBoundaryEntries( void ) const {
		if ( GetSurfaceCount() > 0 ) {
			unsigned short last = GetSurfaceCount() - 1;
			const Range *runs = GetSurfaceSpans();
			return runs[last].firstRow + runs[last].end - runs[last].start;
		}
		return 0;
	}
	InsideEntry *		GetRows( void ) const { return (InsideEntry *)&GetSurfaceSpans()[GetSurfaceCount()]; }
	BoundaryEntry *		GetSurfaceRows( void ) const { return (BoundaryEntry *)( GetRows() + GetRowCount() ); }

	// DamageTool.exe's Slice::IsInside and IsBoundary (0x405BB0, 0x405C90,
	// 0x405D50, 0x405E60)
	bool				IsInside( unsigned short x, unsigned short y, unsigned short &start, unsigned short &end ) const;
	bool				IsInside( unsigned short x, unsigned short y ) const;
	bool				IsBoundary( unsigned short x, unsigned short y, unsigned short &start, unsigned short &end, const VoxelPackedBsp *&cell ) const;
	bool				IsBoundary( unsigned short x, unsigned short y, const VoxelPackedBsp *&cell ) const;

	// each returns the slice that follows this one in the block
	// (DamageTool.exe's ConvertToPointers and ConvertToOffsets, 0x405FB0 and
	// 0x406160, with its symbols' Inside *, Boundary * and VoxelPackedBsp *
	// arguments)
	Slice *				ConvertToPointers( Inside *rows, Boundary *surfaceRows, VoxelPackedBsp *nodes );
	Slice *				ConvertToOffsets( Inside *rows, Boundary *surfaceRows, VoxelPackedBsp *nodes );
};

// the slice of one plane along z; NULL (-1 in the file) when it is empty
// (DamageTool.exe's Dim3)
struct NiBinaryVoxelData::Dim3 {
	Slice *				slice;

	// DamageTool.exe's ConvertToPointers and ConvertToOffsets (0x406330,
	// 0x406350))
	void				ConvertToPointers( Slice *slices );
	void				ConvertToOffsets( Slice *slices );
};

/*
================
NiBinaryVoxelData::TestCellBit

The cell's bit in cellBits; false outside the grid. The cells are
numbered from 1 on each axis.
================
*/
// FUNCTION: STBC 0x004ac360 @game/NiBinaryVoxelData
inline bool NiBinaryVoxelData::TestCellBit( unsigned short x, unsigned short y, unsigned short z ) {
	if ( x > 0 && y > 0 && z > 0 && x < sizeX && y < sizeY && z < sizeZ ) {
		// the cell's place counted from 0; these locals, here and in the two tests below, are (invented):
		// only GetSurfaceCrossings' inline budget shows them, the out-of-line copies are exact without them
		int cellX = x - 1;
		int cellY = y - 1;
		int cellZ = z - 1;
		unsigned int index = ( cellZ * ( sizeY - 1 ) + cellY ) * ( sizeX - 1 ) + cellX;
		unsigned int byteIndex = index >> 3;
		unsigned char mask = 1 << ( index & 7 );
		return ( cellBits[byteIndex] & mask ) != 0;
	}
	return false;
}

/*
================
NiBinaryVoxelData::TestEdgeBit
================
*/
// FUNCTION: STBC 0x004ac3f0 @game/NiBinaryVoxelData
inline bool NiBinaryVoxelData::TestEdgeBit( int array, unsigned short x, unsigned short y, unsigned short z ) {
	if ( x > 0 && y > 0 && z > 0 && x < sizeX && y < sizeY && z < sizeZ ) {
		int cellX = x - 1;
		int cellY = y - 1;
		int cellZ = z - 1;
		unsigned int index = ( cellZ * ( sizeY - 1 ) + cellY ) * ( sizeX - 1 ) + cellX;
		unsigned int byteIndex = index >> 3;
		unsigned char mask = 1 << ( index & 7 );
		return ( edgeBits[array][byteIndex] & mask ) != 0;
	}
	return false;
}

/*
================
NiBinaryVoxelData::TestFaceBit
================
*/
// FUNCTION: STBC 0x004ac490 @game/NiBinaryVoxelData
inline bool NiBinaryVoxelData::TestFaceBit( int array, unsigned short x, unsigned short y, unsigned short z ) {
	if ( x > 0 && y > 0 && z > 0 && x < sizeX && y < sizeY && z < sizeZ ) {
		int cellX = x - 1;
		int cellY = y - 1;
		int cellZ = z - 1;
		unsigned int index = ( cellZ * ( sizeY - 1 ) + cellY ) * ( sizeX - 1 ) + cellX;
		unsigned int byteIndex = index >> 3;
		unsigned char mask = 1 << ( index & 7 );
		return ( faceBits[array][byteIndex] & mask ) != 0;
	}
	return false;
}

/*
================
NiBinaryVoxelData::ClearCellBit

Only BuildBits uses it, expanded.
================
*/
inline void NiBinaryVoxelData::ClearCellBit( unsigned short x, unsigned short y, unsigned short z ) {
	if ( IsInGrid( x, y, z ) ) {
		unsigned int index = ( ( z - 1 ) * ( GetSizeY() - 1 ) + y - 1 ) * ( GetSizeX() - 1 ) + x - 1;
		unsigned int byteIndex = index >> 3;
		unsigned char mask = 1 << ( index & 7 );
		cellBits[byteIndex] = cellBits[byteIndex] & ~mask;
	}
}

/*
================
NiBinaryVoxelData::ClearEdgeBit

Only BuildBits uses it, expanded.
================
*/
inline void NiBinaryVoxelData::ClearEdgeBit( int array, unsigned short x, unsigned short y, unsigned short z ) {
	if ( IsInGrid( x, y, z ) ) {
		unsigned int index = ( ( z - 1 ) * ( GetSizeY() - 1 ) + y - 1 ) * ( GetSizeX() - 1 ) + x - 1;
		unsigned int byteIndex = index >> 3;
		unsigned char mask = 1 << ( index & 7 );
		edgeBits[array][byteIndex] = edgeBits[array][byteIndex] & ~mask;
	}
}

/*
================
NiBinaryVoxelData::ClearFaceBit

Only BuildBits uses it, expanded.
================
*/
inline void NiBinaryVoxelData::ClearFaceBit( int array, unsigned short x, unsigned short y, unsigned short z ) {
	if ( IsInGrid( x, y, z ) ) {
		unsigned int index = ( ( z - 1 ) * ( GetSizeY() - 1 ) + y - 1 ) * ( GetSizeX() - 1 ) + x - 1;
		unsigned int byteIndex = index >> 3;
		unsigned char mask = 1 << ( index & 7 );
		faceBits[array][byteIndex] = faceBits[array][byteIndex] & ~mask;
	}
}

NiRegisterStream( NiBinaryVoxelData );

#endif /* !__NIBINARYVOXELDATA_H__ */
