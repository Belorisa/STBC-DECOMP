/*
===============================================================================

	DamagePolygonizer.h

	The part of a Damage (at 0x1C) that turns the damage volumes
	into triangles.

	0x13C bytes, no vtable. Evidence: the constructor (0x4BD2D0) clears a
	smart pointer (0x2C), builds a list with two items per block (0x34),
	an array of smart pointers (0x4C, vtable 0x88C760), three 37-bucket
	maps keyed by 64-bit values (0x68, 0x78 and 0x88, vtables 0x88C74C,
	0x88C738 and 0x88C724), two more smart pointers (0x98, 0x9C), a
	list with 50 items per block (0xAC), a list with two (0x120, through
	its out-of-line constructor 0x4C41F0) and a last smart pointer
	(0x138), then clears 0x08, 0x09, 0x30, 0xA0, 0xC4 and 0x108. The
	destructor (0x4BD4D0) deletes the values of the map at 0x88, frees
	0x108 and the block at 0xA0, calls 0x4BD710 and destroys the members.
	The class name is from DamageTool.exe (the BC SDK's damage tool, built
	with RTTI and a COFF symbol table), an earlier build of the same class:
	its ??0MetaVolumePolygonizer (0x413BE0) builds the same three 37-bucket
	maps keyed by __int64, whose RTTI names their values (TriIndex, three
	dwords, as the map at 0x68 here; VertexInfo, one dword, as 0x78;
	IndexChunk *, as 0x88), and the array of NiPointer<MetaVolume>;
	Damage's constructor news it where Damage's news this class
	(0x4B133F), and its AddVolume (0x414160), CollectFeatures (0x414A10) and
	two Polygonize overloads (0x415660, 0x415D80) have the instructions of
	the methods of those names here (0x4BD9F0, 0x4BE640, 0x4BF700,
	0x4BFE80), which take their names from them; Refresh is its only public
	entry point without parameters, as 0x4BEFA0 here. Its layout differs (an
	array of VisitedVolume *, no list at 0x34), so the member names stay
	placeholders.

===============================================================================
*/

#ifndef __DAMAGEPOLYGONIZER_H__
#define __DAMAGEPOLYGONIZER_H__

#include "DamageBitArray.h"
#include "MetaVolume.h"
#include "NiTriShape.h"
#include "NiNode.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiTArray.h"
#include "NiTList.h"
#include "NiTMap.h"
#include "NiColor.h"
#include "DamageVoxelGrid.h"

#include <math.h>
#include <string.h>

class FeatureCollector;
class NiBinaryVoxelExtraData;
class NiTextureProperty;
class VoxelBsp;

/*
================
Voxel

One cell's eight corners and their weights, as the marching works on it.
The name is DamageTool.exe's: MetaVolumePolygonizer's UpdateVoxel and its
two Polygonize overloads (0x4BDC30, 0x4BF700 and 0x4BFE80) take a Voxel &
(a class). Evidence: the 0x150-byte local of WalkVoxels that
UpdateVoxel fills: the corners (0x00) of the cell (0x148), lower layer
first, their weights (0x60) and, with the volume damage geometry on, the
cell's key (0x140). 0x80-0x13F are filled by 0x4BF700 and 0x4BFE80.
================
*/
class Voxel {
public:
	NiPoint3			corners[8];			// 0x00 0-3 at z, 4-7 at z + 1
	float				weights[8];			// 0x60
	NiPoint3			edgePoints[12];		// 0x80 where the surface crosses each edge, from GetEdgePoint (Polygonize with a tree; name invented)
	int					edgeVertices[12];	// 0x110 the mesh vertex of each edge's crossing, as the edge table numbers them
	__int64				key;				// 0x140 x << 32 | y << 16 | z
	unsigned short		x;					// 0x148
	unsigned short		y;					// 0x14A
	unsigned short		z;					// 0x14C
};

// a cell of the grid (invented name); lists hold it by value
struct DamageCell {
	unsigned short		x;
	unsigned short		y;
	unsigned short		z;

						DamageCell() {}
						// NiTList::FreeNode stores 0 into the freed item: retail copies an unwritten
						// DamageCell over it, so the conversion leaves the cell as it is
						DamageCell( int ) {}
};

class MetaVolumePolygonizer {
public:
						MetaVolumePolygonizer();
						~MetaVolumePolygonizer();

	// Tests a point in the model's frame against the current grid; with no
	// voxel data, the result is the flag's opposite (name invented: Damage's
	// IsPointInside hands it a world point moved into the model's frame)
	bool				IsPointInside( const NiPoint3 *point, bool );

	// sets both levels (Damage::SetVolumeIsoLevel's; the name follows it)
	void				SetIsoLevel( float value ) { isoLevel = value; breakLevel = value; }

	// hangs a new debug node under parent, drawn with property, with the
	// texture mode, vertex colour and white emissive material the grid lines
	// need (invented name)
	void				SetUpSceneGraph( NiNode *parent, NiTextureProperty *property );

	// the grid point's bit in intactPoints (invented name)
	bool				IsPointSet( unsigned short x, unsigned short y, unsigned short z ) const {
							unsigned int index = ( z * ( size[1] + 1 ) + y ) * ( size[0] + 1 ) + x;
							return ( intactPoints[index >> 3] & (unsigned char)( 1 << ( index & 7 ) ) ) != 0;
						}
	// clears the grid point's bit in intactPoints (invented name)
	void				ClearPoint( unsigned short x, unsigned short y, unsigned short z ) {
							unsigned int index = ( ( size[1] + 1 ) * z + y ) * ( size[0] + 1 ) + x;
							intactPoints[index >> 3] &= ~( 1 << ( index & 7 ) );
						}
	// marks the cell walked in this Refresh; true when it was marked already
	// (invented)
	bool				MarkVisited( unsigned short x, unsigned short y, unsigned short z ) {
							return visitedCells.TestAndSet( ( size[1] * z + y ) * size[0] + x );
						}
	// empties a layer's visited marks (invented)
	static void			ClearBuffer( unsigned char *buffer, int count ) { memset( buffer, 0, count ); }
	// the neighbours of the cell, set in the current grid, that both the
	// voxel data and the intact corners' pattern give; 0 otherwise (name
	// invented: FloodRun keeps it per cell of the run as the run's mask)
	unsigned int		GetNeighbourMask( unsigned short x, unsigned short y, unsigned short z );
	// the bits of the cell's eight corners in intactPoints, x fastest (invented
	// name)
	int					GetCornerBits( unsigned short x, unsigned short y, unsigned short z );

	// the cells of the voxel data's grid (invented)
	int					GetCellCount() const { return size[2] * size[1] * size[0]; }
	// the bytes of a buffer with a bit per cell (invented)
	static int			GetBitBytes( int cells ) { return cells / 8 + 1; }

	// whether a cell lies inside the voxel data's grid (invented)
	bool				IsInGrid( int x, int y, int z ) const {
							return x >= 0 && x < size[0] && y >= 0 && y < size[1] && z >= 0 && z < size[2];
						}
	// sets the cell's bit in groupCells, counts it and grows the group's box
	// around it (name invented: the flood adds each cell of a run with it)
	// FUNCTION: STBC 0x004c4c70 ?MarkGroupCell@MetaVolumePolygonizer@@QAEXGGG@Z @game/DamagePolygonizer
	void				MarkGroupCell( unsigned short x, unsigned short y, unsigned short z ) {
							unsigned int index = ( size[1] * z + y ) * size[0] + x;
							unsigned int byteIndex = index >> 3;
							unsigned char mask = 1 << ( index & 7 );
							groupCellCount++;
							groupCells[byteIndex] |= mask;
							if ( x < groupLower[0] ) {
								groupLower[0] = x;
							} else if ( x > groupUpper[0] ) {
								groupUpper[0] = x;
							}
							if ( y < groupLower[1] ) {
								groupLower[1] = y;
							} else if ( y > groupUpper[1] ) {
								groupUpper[1] = y;
							}
							if ( z < groupLower[2] ) {
								groupLower[2] = z;
							} else if ( z > groupUpper[2] ) {
								groupUpper[2] = z;
							}
						}
	// floods a run of the grid's cells along x through the cell into the
	// group (name invented: FloodGroup's step)
	void				FloodRun( unsigned short x, unsigned short y, unsigned short z, unsigned int *start, unsigned int *end );

	// the first cell of the search box whose bit is set in seedCells, z
	// slowest; the outputs stay as they were when there is none (invented
	// name)
	void				FindSetCell( unsigned short *x, unsigned short *y, unsigned short *z );

	// set the grid points of the other grid's cells in the shared point
	// buffer and keep only those in intactPoints (names invented, from the
	// buffer they fill and the clip to the other grid)
	void				SetBufferPoint( unsigned short x, unsigned short y, unsigned short z );
	void				ClipPoints( DamageVoxelGrid *other );

	// a new node at 0x138 that tests and writes the z-buffer (name invented:
	// Refresh hangs each grid's lines under it)
	NiNode *			CreateGridLinesNode( void );

	// takes the model's voxel data and builds a grid over all of it; with
	// clear, the cells that are neither solid nor on the surface are left
	// out. The name is DamageTool.exe's (0x4152C0,
	// ?SetClippingVolume@MetaVolumePolygonizer@@QAEXPAVBinaryVoxel@@@Z:
	// Damage::SetVolumeClipper's one call there too; it takes no clear)
	void				SetClippingVolume( NiBinaryVoxelExtraData *data, bool clear );
	// the voxel data's corners and cells along each axis (DamageTool.exe
	// 0x415380, ?SetExtents@MetaVolumePolygonizer@@QAEXABVNiPoint3@@0GGG@Z);
	// no caller in retail: SetClippingVolume fits the voxel data's own getters better
	void				SetExtents( const NiPoint3 &min, const NiPoint3 &max, unsigned short sizeX, unsigned short sizeY,
									unsigned short sizeZ );

	// keeps the volume when its box meets the model's (invented name)
	void				AddVolume( MetaVolume *volume );

	// turn the two kinds of damage on: the grids that break off and the
	// triangles of the volumes' surface; each needs voxel data, the second
	// also the debug node. Named after DamageableObject's settings that
	// SetupModel hands them through Damage (IsBreakableComponentsEnabled,
	// IsVolumeDamageGeometryEnabled)
	void				SetBreakableComponentsEnabled( bool enable );
	void				SetVolumeDamageGeometryEnabled( bool enable );
	// the cell holding a point in the model's frame, clamped to the grid
	// (invented name)
	void				GetCell( const NiPoint3 *point, unsigned short *x, unsigned short *y, unsigned short *z );

	// With the volume damage geometry on, marches from origin + distance * direction
	// along direction in quarter cells through the current grid, in the
	// debug node's frame: true at the first cell set, false on leaving the
	// grid; true when it is off. The two are the callbacks of Damage's
	// RayIntersectsTriangle and SegmentIntersectsTriangle and have the same
	// body, and are named after them (names invented); point, normal, shape
	// and triangle are not used.
	bool				RayIntersectsGrid( const NiPoint3 &origin, const NiPoint3 &direction, NiPoint3 &point, NiPoint3 &normal, float &distance, NiTriShape *&shape, unsigned int &triangle );
	bool				SegmentIntersectsGrid( const NiPoint3 &origin, const NiPoint3 &direction, NiPoint3 &point, NiPoint3 &normal, float &distance, NiTriShape *&shape, unsigned int &triangle );

	// the shared mesh and the marching-cube tables, made at startup and
	// freed at shutdown (DamageTool.exe's Initialize and Terminate,
	// 0x413B50 and 0x413BC0)
	static void			Initialize();
	static void			Terminate();

	// rebuilds the damage from the volumes on the list: the volume damage
	// geometry into the shared mesh, the breakable components as one grid
	// per connected group of the cells set in seedCells, each drawn under
	// the node at 0x138 in the next of five colours (DamageTool.exe 0x4151B0)
	void				Refresh( void );
	// keeps only the current grid's cells that the other grid has set and
	// narrows the box to the other's; the triangles built in the dropped
	// cells go out of both maps and collapse in the shape (name invented:
	// Damage::ClipToGrid calls it with the largest grid once the others
	// have broken off)
	void				ClipToGrid( DamageVoxelGrid *other );
protected:
	// the steps of Refresh. DamageTool.exe's WalkVoxels (0x414650) takes
	// the cell range and the box (four arguments); retail's takes none
	// (a bare ret)
	void				WalkVoxels( void );
	void				CollectFeatures( void );
public:
	// floods the cells set in seedCells from a cell into groupCells (name
	// invented, from the flood fill): the run of cells along x through a cell is found by
	// FloodRun, and the cells of each neighbouring row that the run's
	// masks name and groupCells doesn't hold yet are queued in floodQueue
	void				FloodGroup( unsigned short x, unsigned short y, unsigned short z );

	// fills the marching-cube tables cubeEdges and cubeNeighbours (0x98406C,
	// 0x983C68) (invented name)
	static void			BuildTables();

protected:
	// build the volume damage geometry's triangles for a weighed cell: from
	// the surface cell's tree, or from the corner pattern alone (DamageTool.exe
	// 0x415660 and 0x415D80)
	void				Polygonize( Voxel &cube, VoxelBsp *tree );
	void				Polygonize( Voxel &cube );

	// weighs the cell's corners by the volumes near the current one, clears
	// the grid points the damage reaches and marks the cell in seedCells
	// when the surface crosses it (DamageTool.exe's UpdateVoxel( Voxel &,
	// unsigned short, unsigned short, unsigned short ) at 0x414410, the same
	// parameters)
	void				UpdateVoxel( Voxel &cube, unsigned short x, unsigned short y, unsigned short z );

	// takes the next volume off the list and gathers the volumes near it;
	// false when the list is empty. DamageTool.exe's GatherLiveVolumes
	// (0x414230) hands back the cell range and the box through four
	// arguments; retail's takes none (a bare ret)
	bool				GatherLiveVolumes( void );
public:

	// deletes the grids of the list at 0x120 and empties it (invented name)
	void				DeleteGrids();

	// where the surface crosses the edge between two of a cell's corners:
	// the corner it passes through, or the point between them where the
	// weights reach iso (invented name); retail evaluates iso, weightB,
	// weightA, b and a in that order, and keeps iso on the FPU: by-value
	// parameters, the threshold last
	static NiPoint3		GetEdgePoint( const NiPoint3 &a, const NiPoint3 &b, float weightA, float weightB, float iso );

protected:
	// Up to six vertex indices of a damage key, 0xFFFF past the last, the
	// value of the map at 0x68. The name is DamageTool.exe's
	// (NiTMap<__int64, MetaVolumePolygonizer::TriIndex>, 0x416540-0x416620,
	// and PushVoxelTris( __int64, const TriIndex & ), 0x415580). Evidence:
	// the map's SetValue (0x4C3D60) copies three dwords, and CollectFeatures
	// reads them as unsigned shorts up to the first 0xFFFF and writes the
	// vertices' new indices back over them.
	struct TriIndex {
		unsigned short		indices[6];			// 0x00
	};

	// Twelve vertex indices of a damage key, 0xFFFF past the last, and the
	// next twelve: the values of the map at 0x88 (0x1C bytes, the link at
	// 0x18), which its destructor deletes. The name is DamageTool.exe's
	// (NiTMap<__int64, MetaVolumePolygonizer::IndexChunk *>, 0x4167B0-
	// 0x416950).
	// FUNCTION: STBC 0x004c4de0 ??_GIndexChunk@MetaVolumePolygonizer@@QAEPAXI@Z @game/DamagePolygonizer
	struct IndexChunk {
		unsigned short		indices[12];		// 0x00
		IndexChunk *		next;				// 0x18 owned

							IndexChunk() { next = NULL; }
		// FUNCTION: STBC 0x004c4d50 ??1IndexChunk@MetaVolumePolygonizer@@QAE@XZ @game/DamagePolygonizer
							~IndexChunk() { delete next; }
	};

public:
	// clears the cell's bit in seedCells, counting it out when it was set
	// (name invented: the flood takes each cell it reaches off the seeds)
	// FUNCTION: STBC 0x004c4d70 ?ClearSeedCell@MetaVolumePolygonizer@@QAEXGGG@Z @game/DamagePolygonizer
	void				ClearSeedCell( unsigned short x, unsigned short y, unsigned short z ) {
							if ( seedCells.Clear( ( size[1] * z + y ) * size[0] + x ) ) {
								seedCount--;
							}
						}
protected:

	// An edge vertex of the damage mesh, the value of the map at 0x78. The
	// name is DamageTool.exe's (NiTMap<__int64, MetaVolumePolygonizer::
	// VertexInfo>, SetAt 0x4166A0: the value passed as one dword). Polygonize
	// sets placed to 1 when it places the vertex, CollectFeatures to 0
	// when it renumbers it.
	class VertexInfo {
	public:
		// (invented) a constructor that sets nothing. DamageTool declares the
		// type a class (the TriIndex and IndexChunk values are structs), and
		// retail's Polygonize( Voxel & ) calls this map's SetAt out of line at
		// both sites while it expands the later SetAt of voxelTris, of the
		// same cost: no budget gives that, but a value with a constructor
		// does (the map's new item is then constructed, and the expansion is
		// no candidate in a function without EH states, as PushVert with its
		// new VertPool is none there). The SetAt copy (0x4C3E10) stores
		// nothing before SetValue, so the constructor initialises nothing
						VertexInfo() {}
		// (invented) whether the vertex is placed, and the vertex just added
		// to the mesh: Polygonize( Voxel & ) has two more inline sites
		// between its two edge points, by the shares retail gives them
		bool			IsPlaced() const { return placed == 1; }
		void			Set( unsigned short index_ ) { index = index_; placed = 1; }
		unsigned short	index;				// 0x00 the vertex in the mesh
		unsigned short	placed;				// 0x02 1 once placed in this Refresh (name invented)
	};

	// deletes the index blocks of a cell's clipped triangles and forgets
	// them (DamageTool.exe 0x415480,
	// ?PopVoxelClipedTris@MetaVolumePolygonizer@@IAEX_J@Z, protected; retail
	// keeps no copy: its one caller expands it)
	void				PopVoxelClipedTris( __int64 key ) {
							IndexChunk *chunk;
							bool found = clippedVoxelTris.GetAt( key, chunk );
							if ( found ) {
								delete chunk;
								clippedVoxelTris.RemoveAt( key );
							}
						}

	bool				IsCellMarked( unsigned short x, unsigned short y, unsigned short z ) const {
							unsigned int index = ( size[1] * z + y ) * size[0] + x;
							return ( groupCells[index >> 3] & (unsigned char)( 1 << ( index & 7 ) ) ) != 0;
						}

	friend class Damage;		// forwards to the polygonizer and reads its members

	float				isoLevel;			// 0x00 the weight the surface lies at (set by Damage::SetVolumeIsoLevel)
	float				breakLevel;			// 0x04 the weight a grid point breaks above; the same value (name invented)
	bool				breakableComponentsEnabled;		// 0x08 the grids that break off are built
	bool				volumeDamageGeometryEnabled;	// 0x09 the volumes' surface is built into damageShape
	unsigned short		size[3];			// 0x0A the voxel data's cells along each axis
	float				cellSize;			// 0x10
	NiPoint3			boundMin;			// 0x14 the voxel data's corners, model space
	NiPoint3			boundMax;			// 0x20
	NiPointer<NiBinaryVoxelExtraData>	voxelData;	// 0x2C
	unsigned int		cellCount;			// 0x30
	NiTList<MetaVolume *>	volumes;		// 0x34 the damage volumes whose box meets the model's
	NiTArray< NiPointer<MetaVolume> >	nearVolumes;	// 0x4C the volumes near the volume being worked on
	NiPointer<MetaVolumePool>	volumeList;	// 0x64 the object's damage volumes
	// The three maps' names are invented, after DamageTool.exe's PushVoxelTris,
	// PopVoxelTris and PopVoxelClipedTris, which keep a cell's triangles by
	// its key.
	NiTMap<__int64, TriIndex>	voxelTris;	// 0x68 a cell's triangles from its corner pattern, by the cell's key
	NiTMap<__int64, VertexInfo>	sharedVertices;	// 0x78 the edge vertices the cells share, by the edge's key (x, y, z doubled) (name invented)
	NiTMap<__int64, IndexChunk *>	clippedVoxelTris;	// 0x88 a cell's triangles clipped by its surface tree, by the cell's key; owned values
	NiPointer<NiNode>	debugNode;			// 0x98 the node the grids draw their lines under
	NiPointer<NiTriShape>	damageShape;	// 0x9C the shape the volume damage geometry is built into (name invented)
	DamageVoxelGrid *	grid;				// 0xA0 owned
	DamageBitArray		visitedCells;		// 0xA4 a bit per cell: walked in this Refresh (name invented)
	NiTList<DamageCell>	floodQueue;			// 0xAC the cells FloodGroup has still to visit (name invented)
	unsigned int		seedCount;			// 0xC4 the cells set in seedCells (name invented)
	DamageBitArray		seedCells;			// 0xC8 a bit per cell the damage cut through; each group is flooded from one (name invented)
	int					unknownD0;			// 0xD0, 0xD4: nothing reads or writes them
	unsigned short		unknownD4;			// 0xD4
	unsigned short		searchLower[3];		// 0xD6 the box FindSetCell searches
	unsigned short		searchUpper[3];		// 0xDC past it
	// The group being flooded, which becomes a grid (names invented, from
	// the flood fill and the DamageVoxelGrid built from them).
	unsigned char *		groupCells;			// 0xE4 a bit per cell (a shared static buffer)
	unsigned char *		neighbourCells;		// 0xE8 a bit per cell: the voxel data's neighbours of the group (a shared static buffer)
	unsigned int		groupCellCount;		// 0xEC the cells set in groupCells
	unsigned short		groupLower[3];		// 0xF0 the lowest cell set in groupCells
	unsigned short		groupUpper[3];		// 0xF6 the highest
	unsigned short		boxLower[3];		// 0xFC the cells around the volume being worked on
	unsigned short		boxUpper[3];		// 0x102 past them
	unsigned char *		intactPoints;		// 0x108 owned: a bit per grid point, cleared when its weight passes breakLevel (name invented)
	float *				layerWeights[2];	// 0x10C the weights of the box's grid points, a layer of z and the next (shared static blocks)
	unsigned char *		layerWeighed[2];	// 0x114 whether each is weighed yet
	unsigned short		layerSize[2];		// 0x11C the layers' points along x and y
	NiTList<DamageVoxelGrid *>	grids;		// 0x120 owned
	NiPointer<NiNode>	gridLinesNode;		// 0x138 a node with z-buffered properties: the grids' lines hang under it (name invented)

	static FeatureCollector *	featureCollector;	// the shared mesh the volume damage geometry is built in (DamageTool.exe's ms_FeatureCollector, 0x4D2FB0, which its Initialize and Terminate make and delete likewise)
	static NiColor		gridColors[5];		// the grids' line colours, in turn (name invented)
	static unsigned int	cubeEdges[256];		// the edges each corner pattern's surface crosses (BuildTables; name invented)
	static unsigned int	cubeNeighbours[256];	// the neighbours of the 26 that share a corner of each pattern (BuildTables; name invented)
};

/*
================
MetaVolumePolygonizer::SetExtents
================
*/
inline void MetaVolumePolygonizer::SetExtents( const NiPoint3 &min, const NiPoint3 &max, unsigned short sizeX,
											   unsigned short sizeY, unsigned short sizeZ ) {
	boundMin = min;
	boundMax = max;
	size[0] = sizeX;
	size[1] = sizeY;
	size[2] = sizeZ;
}

#endif /* !__DAMAGEPOLYGONIZER_H__ */
