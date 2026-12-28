/*
===============================================================================

	VisibleDamageBuilder.h

	The part of a Damage (at 0x20) that keeps, for each triangle
	shape of the damaged model, the data the damage is built from
	(TriShapeInfo), and answers which triangles a shape is drawn
	with: its piece's, or the shape's own.

	0x54 bytes. Evidence: the constructor (0x4B46D0) clears seven smart
	pointers (0x1C-0x34) and a list built with two items per block (0x3C),
	stores the vtable 0x88C698 (one slot), then sets four floats (0.8,
	0.5, NI_INFINITY, 0.1 at 0x08-0x14) and three flags (0x38, 0x18,
	0x19). The non-virtual destructor (0x4B4730) deletes every piece of
	the list (0x4B3C00 then the allocator's free) and frees the list's
	blocks. 0x4B8E80 finds a shape's piece by the smart pointer at its
	start; slot 0 (0x4B4980) returns the piece's triangle list (0x78), or
	the shape data's own. The polygonizer's name is from DamageTool.exe
	(the BC SDK's damage tool, built with RTTI and a COFF symbol table), an
	earlier build of the same class: ??0MetaSurfacePolygonizer (0x40D3E0)
	clears the same members and sets the same floats (0.8, 0.5, NI_INFINITY,
	0.1), and its ProcessMesh, ProcessTri, ProcessDamageAndHoleTri,
	ProcessDamageTri and SetUpSceneGraph (0x40EDC0-0x4119A0) have the
	instructions of 0x4BAB90, 0x4B71E0, 0x4B79C0, 0x4B8420 and SetModel
	here, and its CollectFeatures (0x40E4D0) those of 0x4B5640; the methods
	here take those names. The piece's name and every member name
	are invented.

===============================================================================
*/

#ifndef __VISIBLEDAMAGEBUILDER_H__
#define __VISIBLEDAMAGEBUILDER_H__

#include "DamageBitArray.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "NiTList.h"
#include "NiTMap.h"
#include "NiTriShape.h"
#include "NiNode.h"
#include "MetaVolume.h"
#include "OBBForest.h"

class NiTextureProperty;
class DamageVoxelGrid;
class SimpleFeatureCollector;

/*
================
EdgeMap

The vertices the cutting makes on the shape's edges, keyed by the edge's two
vertex indices. Evidence: the vtable 0x88C69C, whose slots
1-4 are NiTMap<__int64, unsigned short>'s (0x88C6B0) and whose slot 0 is
its own deleting destructor (0x4B71C0); the constructor (0x4B7100) is
NiTMap's with 37 buckets and the vtable stored after it. The name is from
DamageTool.exe's RTTI, which names EdgeMap : NiTMap<__int64, unsigned
short> with the same vtable (its own deleting destructor, NiTMap's four
slots), and its symbol table: ProcessTri and the other edge cuts take an
EdgeMap *.
================
*/
// FUNCTION: STBC 0x004b71c0 ??_GEdgeMap@@UAEPAXI@Z @game/VisibleDamageBuilder
// FUNCTION: STBC 0x004b7150 ??1EdgeMap@@UAE@XZ @game/VisibleDamageBuilder
class EdgeMap : public NiTMap<__int64, unsigned short> {
public:
	// Out of line in retail, where some of this build's draft callers still
	// expand it.
	// FUNCTION: STBC 0x004b7100 ??0EdgeMap@@QAE@XZ @game/VisibleDamageBuilder
						EdgeMap() {}

	// (invented) records the mesh index of an edge's cut point. An inline
	// level around SetAt existed: retail (0x4B79C0, 0x4B8420) and DamageTool
	// (0x410320, 0x410CF0) call SetAt out of line at the corners and expand
	// it at the later cut, and a top-level site can't, since the top-level
	// inline budget only falls. Its name and extent are not shown.
	void				AddEdge( __int64 key, unsigned short index ) { SetAt( key, index ); }
};

/*
================
TriShapeInfo

One triangle shape's damage data. The name is DamageTool.exe's
MetaSurfacePolygonizer::TriShapeInfo: there CollectFeatures (0x40E4D0)
takes one, as retail's does, GetTrisShapeInfo (0x411790) searches the
polygonizer's NiTList<TriShapeInfo *> for the shape's (retail's
FindPiece, without the create flag), and its 0x4C-byte layout begins
as retail's: the shape's smart pointer at 0x00, a list at 0x04, a second
list, then four NiTriShape smart pointers (0x34-0x40 there, 0x38-0x44
here, after the flags at 0x1C). DamageTool nests it in
MetaSurfacePolygonizer; here it stays at namespace scope (open): OBBNode.h
and VisibleDamage.h name it with a forward declaration, which a nested
class can't have, and nesting it would bring this header into every unit
that includes DamageableObject.h, with nothing in retail to show its
include structure. Evidence: the
destructor (0x4B3C00) frees the triangle lists at 0x78 and 0x7C, then
destroys six bit arrays (0x70-0x48), four smart pointers (0x44-0x38), a
list (0x04) and the shape (0x00). Its size and its other members are not
known yet. The OBB ray tests hand the piece that Damage's slot 0
found to its slots 1 and 2, which weigh its damage volumes at a point of
its shape (0x4B49B0); 0x4B4B40 adds a volume to the piece of every shape
the volume's sphere touches.
================
*/
class TriShapeInfo {
public:
						TriShapeInfo( NiTriShape *shape_, NiNode *model, float damageRes );
						~TriShapeInfo();

	// whether the triangle's bit is set in touchedTriangles (invented name)
	bool				IsTriangleTouched( unsigned short triangle ) const { return touchedTriangles.IsSet( triangle ); }
	// sets the triangle's bit in touchedTriangles and lists it in touchedList,
	// what RemoveTouched undoes (invented helper: AddVolume's inline budget)
	void				AddTouched( unsigned short triangle ) {
							touchedTriangles.Set( triangle );
							touchedList[touchedCount++] = triangle;
						}
	// clears the triangle's bit in touchedTriangles and takes it out of
	// touchedList, moving the last one into its place (name invented)
	void				RemoveTouched( unsigned short triangle );
	// folds the triangle into its first corner and sets its bit in
	// foldedTriangles, first giving the shape a copy of its data when the
	// data is shared (name invented)
	void				FoldTriangle( unsigned short triangle );
	// sets the triangle's bit in removedTriangles; a triangle newly set is
	// no longer touched and is folded unless it already is (name invented:
	// the builder's ClipToGrid removes the triangles outside the grid with it)
	void				RemoveTriangle( unsigned short triangle );
	// moves the shape and its damage shapes under other's nodes, the shape
	// keeping its place in the world against model, and drops the volumes
	// that miss the box (no caller in retail; name invented)
	void				MoveTo( MetaSurfacePolygonizer *other, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax );
	// a new piece for other, of a copy of the shape hung under other's
	// model, with this piece's triangles and marks and the volumes that
	// meet the box; model is not used (name invented: CopyPiecesInGrid
	// hands the copies to the builder of the piece that breaks off)
	TriShapeInfo *	CopyTo( MetaSurfacePolygonizer *other, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax );

	NiPointer<NiTriShape>	shape;			// 0x00 the shape the piece belongs to
	NiTList<MetaVolume *>	volumes;		// 0x04 the damage volumes that touch the shape
	int					flags;				// 0x1C bit 0: a volume touched the piece since its last build (name invented)
	int					unknown20;			// 0x20-0x34: only CopyTo touches these six, copying each
	int					unknown24;			// 0x24
	int					unknown28;			// 0x28
	int					unknown2C;			// 0x2C
	int					unknown30;			// 0x30
	int					unknown34;			// 0x34
	// The shapes built from the builder's three meshes, DamageTool.exe's
	// ms_pBaseFeatures, ms_pDamageFeatures and ms_pHoleFeatures (names
	// invented, after them).
	NiPointer<NiTriShape>	baseShape;		// 0x38 the damage built from meshes[0], under the builder's baseNode
	NiPointer<NiTriShape>	insideShape;	// 0x3C its back faces, under insideNode
	NiPointer<NiTriShape>	damageShape;	// 0x40 the damage built from meshes[1], under damageNode
	NiPointer<NiTriShape>	holeShape;		// 0x44 the damage built from meshes[2], under holeNode
	// A bit per triangle, the last per vertex (names invented, from their
	// writers and readers).
	DamageBitArray		touchedTriangles;	// 0x48 touched by a volume, waiting for the next build
	DamageBitArray		foldedTriangles;	// 0x50 folded into a point in the shape's own list
	DamageBitArray		removedTriangles;	// 0x58 gone with the part that broke off; the OBB tests skip them
	DamageBitArray		cutTriangles;		// 0x60 cut by the polygonizer's grid
	DamageBitArray		largeTriangles;		// 0x68 longer than twice the damage resolution
	DamageBitArray		removedVertices;	// 0x70 outside the grid; weighed as fully damaged
	unsigned short *	triList;			// 0x78 owned: the triangles the shape is drawn with
	unsigned short *	touchedList;		// 0x7C owned: the touched triangles, touchedCount of them (name invented)
	unsigned short		touchedCount;		// 0x80
};

/*
================
MetaSurfacePolygonizer
================
*/
class MetaSurfacePolygonizer {
public:
						MetaSurfacePolygonizer();
						~MetaSurfacePolygonizer();

	// the triangles the shape is drawn with: its piece's, or its own
	virtual unsigned short *	GetTriList( NiTriShape *shape );

	// When the first corner of a triangle edge is the triangle's own and
	// the triangle's bit is set in its shape's piece, replaces the edge's
	// corners with the triangle's other two; the piece is looked up once
	// and kept in *piece. DamageTool.exe's Preprocess (0x40D5D0) takes five
	// arguments, the corners by reference; retail's has the piece as a
	// sixth (ret 0x18) and reads the corners through pointers
	bool				Preprocess( NiTriShape *shape, int triangle, const unsigned short *corner, unsigned short *corner1,
									   unsigned short *corner2, TriShapeInfo **piece );

	// the piece's removed triangles and vertices, or NULL without a piece
	// (names invented, as Damage's slots 3 and 4, which forward here)
	DamageBitArray *	GetRemovedTriangles( NiTriShape *shape );
	DamageBitArray *	GetRemovedVertices( NiTriShape *shape );

	// whether the piece's damage volumes add up, at point in the frame of
	// the piece's shape, to more than damageLevel (DamageTool.exe's name,
	// 0x40D640 ?PointInHole@MetaSurfacePolygonizer@@QAE_NPAVNiTriShape@@AAVNiPoint3@@@Z:
	// the same place and opening, there taking the shape and summing
	// through MetaVolumePool::GetSampleAtPoint)
	bool				PointInHole( TriShapeInfo *piece, const NiPoint3 *point );

	// takes the damaged model: a piece for each of its triangle shapes, and
	// the nodes and properties the damage is drawn with; the three
	// properties come from Damage. The name and the argument types are
	// DamageTool.exe's (0x4119A0)
	void				SetUpSceneGraph( NiNode *model_, NiTextureProperty *property0, NiTextureProperty *property1, NiTextureProperty *property2 );
	// adds to list the pieces whose shape's world bound, in model's frame,
	// meets the box (no caller in retail; name invented)
	void				GetPiecesInBox( NiTList<TriShapeInfo *> *list, NiNode *model, const NiPoint3 *boxMin, const NiPoint3 *boxMax );
	// a piece for each triangle shape under object (invented name)
	void				AddPieces( NiAVObject *object );

	// gives the volume to the piece of every shape its sphere touches, and
	// marks the triangles it touches that are neither touched nor removed
	// yet in touchedTriangles and touchedList (invented name)
	void				AddVolume( MetaVolume *volume );

	// the shared meshes the pieces are built in, made at startup and freed at
	// shutdown (DamageTool.exe 0x40D120 and 0x40D200)
	static void			Initialize();
	static void			Shutdown();

	// the settings (names invented, after Damage's setters below)
	float				GetDamageLevel() const { return damageLevel; }
	float				GetScorchLevel() const { return scorchLevel; }
	float				GetDamageRes() const { return damageRes; }
	bool				IsDamageGeometryEnabled() const { return damageGeometryEnabled; }
	bool				GetGenerateHoleGeometry() const { return generateHoleGeometry; }
	// their setters, which Damage's wrap (DamageTool.exe's
	// Damage::SetSurfaceDamageLevel, SetSurfaceScorchLevel, SetSurfaceDamageRes and
	// SetSurfaceGenerateHoleGeometry, 0x40C010-0x40C040) (names invented,
	// after those)
	void				SetDamageLevel( float value ) { damageLevel = value; }
	void				SetScorchLevel( float value ) { scorchLevel = value; }
	void				SetDamageRes( float value ) { damageRes = value; }
	void				SetGenerateHoleGeometry( bool value ) { generateHoleGeometry = value; }

	// builds the pieces' damage only with the damaged model's data at 0x20;
	// named after DamageableObject's setting that Damage passes it
	void				SetDamageGeometryEnabled( bool enable );
	// (invented): only the registers of Damage::CloneGrid show it
	void				SetGrid( DamageVoxelGrid *grid_ ) { grid = grid_; }

	// sorts the pieces' triangles against the polygonizer's current grid
	// (name invented, as the polygonizer's ClipToGrid, which Damage calls
	// first)
	void				ClipToGrid( void );
	// gives other the pieces that meet the grid's box, cut to it (name
	// invented; Damage::CloneGrid calls it)
	void				CopyPiecesInGrid( DamageVoxelGrid *grid_, MetaSurfacePolygonizer *other );
	// takes the piece off the model and deletes it (invented name)
	void				RemovePiece( TriShapeInfo *piece );
	// sample a triangle (three points) against the current grid: no
	// sample in a set cell; some sample in a cell not set (names invented:
	// ClipToGrid takes a large triangle as gone or cut by them)
	bool				IsTriangleOutsideGrid( const NiPoint3 *triangle );
	bool				IsTrianglePartlyOutsideGrid( const NiPoint3 *triangle );

	// rebuilds the damage of the pieces new volumes touched; with force,
	// even when none did (DamageTool.exe's Refresh( void ), 0x40DE40;
	// retail's takes force, ret 4)
	void				Refresh( bool force );
protected:
	// draws the piece's rebuilt damage from the shared meshes
	// (DamageTool.exe 0x40E4D0, there with a TriShapeInfo *, its name for
	// the piece)
	void				CollectFeatures( TriShapeInfo *piece );
	// gives the damage shape the source shape's texture properties and the
	// vertex colour and white material it is drawn with (DamageTool.exe
	// 0x4113A0)
	void				CopyTextureState( NiTriShape *damage, NiTriShape *source );
	// tessellates a large triangle into a grid of small ones weighed one by
	// one, inside the polygonizer's grid when inGrid; false when the
	// triangle is small enough or the grid leaves it whole.
	//
	// SubdivideTri, ProcessTri, ProcessDamageTri, ProcessDamageAndHoleTri
	// and ProcessMesh are DamageTool.exe's (0x40F0C0, 0x40EDC0-0x4119A0),
	// whose lists differ from retail's: each takes a float that retail's
	// lack (retail's SubdivideTri compares the longest edge with twice
	// damageRes where DamageTool's has the argument), so retail's are one
	// argument shorter (ret
	// 0x2C, 0x1C and 0x24 for ProcessTri, ProcessDamageTri and
	// ProcessDamageAndHoleTri against DamageTool's 12, 8 and 10); retail's
	// SubdivideTri tests a bool in DamageTool's fourth place and takes the
	// triangle and the flags after it (it reads the corners from its fifth
	// argument and stores the flags through its sixth), and its ProcessMesh
	// adds the two bit arrays (ret 0x3C, 15 against 14); the lists stay
	// fitted to retail. The const pointers and unsigned volume counts are
	// DamageTool's.
	bool				SubdivideTri( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2, bool inGrid,
									   const unsigned short *triangle, unsigned short *flags, const NiPoint3 *vertices, const NiPoint2 *textures,
									   const NiPoint3 *normals, unsigned int volumeCount, MetaVolume **volumes );
	// cuts one triangle by its corners' weights into the shared meshes and
	// returns the classes of its corners
	unsigned short		ProcessTri( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2, EdgeMap *edges0,
									   EdgeMap *edges1, EdgeMap *edges2, const unsigned short *triangle, const float *weights,
									   const NiPoint3 *vertices, const NiPoint2 *textures, const NiPoint3 *normals );
	// the second cut of one polygon of a cut triangle's six points, by
	// damageLevel: into meshes[1] only, or with generateHoleGeometry into meshes[1] and
	// meshes[2]
	unsigned short		ProcessDamageTri( unsigned short *remap1, EdgeMap *edges1, const unsigned short *corners, const __int64 *keys,
									   const float *weights, const NiPoint3 *points, const NiPoint2 *textures );
	unsigned short		ProcessDamageAndHoleTri( unsigned short *remap1, unsigned short *remap2, EdgeMap *edges1, EdgeMap *edges2,
									   const unsigned short *corners, const __int64 *keys, const float *weights, const NiPoint3 *points,
									   const NiPoint2 *textures );
	// cuts the touched triangles by their corners' weights into the shared
	// meshes; the remaps take each shape vertex to its copy in the meshes
	void				ProcessMesh( unsigned short *remap0, unsigned short *remap1, unsigned short *remap2,
									   DamageBitArray *gridTriangles, DamageBitArray *largeTriangles, unsigned short triangleCount,
									   const unsigned short *triangles, unsigned short *triangleFlags, const float *weights, const NiPoint3 *vertices,
									   const NiPoint2 *textures, const NiPoint3 *normals, unsigned int volumeCount, MetaVolume **volumes, bool );

	friend class Damage;		// sets the settings and shares the smart pointers
	friend class TriShapeInfo;	// hangs its shapes under another builder's nodes

	// the piece of the shape, or NULL (DamageTool.exe's name, 0x411790
	// ?GetTrisShapeInfo@MetaSurfacePolygonizer@@IAEPAVTriShapeInfo@1@PAVNiTriShape@@_N@Z:
	// the same search, there with a flag that adds a piece when none is found)
	TriShapeInfo *	GetTrisShapeInfo( NiTriShape *shape );

	DamageVoxelGrid *	grid;				// 0x04 the polygonizer's current grid
	// 0x08-0x19: the settings, named after Damage's setters (DamageTool.exe's
	// SetSurfaceDamageLevel, SetSurfaceScorchLevel, SetSurfaceDamageRes and
	// SetSurfaceGenerateHoleGeometry) and DamageableObject's
	// IsDamageGeometryEnabled, which SetupModel passes through Damage
	float				damageLevel;		// 0x08 0.8 at first
	float				scorchLevel;		// 0x0C 0.5 at first
	float				damageRes;			// 0x10 NI_INFINITY at first: a triangle longer than twice it is tessellated
	float				unknown14;			// 0x14 0.1 at first; nothing reads it
	bool				damageGeometryEnabled;	// 0x18
	bool				generateHoleGeometry;	// 0x19 build the hole shapes (meshes[2]) apart
	NiPointer<OBBForest>	obbModel;			// 0x1C the damaged model's OBBForest (invented name)
	NiPointer<NiNode>	model;				// 0x20 the damaged model
	// The nodes the pieces' shapes hang under, with the textures Damage
	// passes SetUpSceneGraph (names invented, after the shapes and
	// textures).
	NiPointer<NiNode>	baseNode;			// 0x24 a node under the model: the pieces' baseShape
	NiPointer<NiNode>	damageNode;			// 0x28 a node under the model, with vertex colours from the emissive colour and the surface damage texture
	NiPointer<NiNode>	holeNode;			// 0x2C a node under damageNode, with the surface hole texture
	NiPointer<NiNode>	insideNode;			// 0x30 a node under the model, lit only by a white emissive material, with the inside texture
	NiPointer<MetaVolumePool>	volumeList;	// 0x34 the object's damage volumes
	bool				needsRefresh;		// 0x38 a volume touched the model since the last Refresh (name invented)
	NiTList<TriShapeInfo *>	pieces;	// 0x3C owned: one per shape

	static SimpleFeatureCollector *	meshes[3];	// the first with texture coordinates, normals and colours
};

#endif /* !__VISIBLEDAMAGEBUILDER_H__ */
