/*
===============================================================================

	NiBezierPatch.h

	A Bezier surface patch: a leaf of an NiBezierMesh that refers to the
	mesh's control vertices and tessellates them into triangle data at a
	level of detail.

	Evidence: the NiRTTI (0x9B2F98, built at 0x832320) is named
	"NiBezierPatch" with NiAVObject's as its base; the vtable at 0x89A898
	has NiAVObject's 39 slots, overrides 27-35, 37 and 38, and adds 8; the
	derived triangles, rectangles and cylinders (NiBezierTriangle's vtable
	0x89A9CC) keep slots 27-39 and 41-43 and override 44 and 45, the two
	tessellators that slot 39 picks by flag 0x10 (0x8330E0). The
	constructors (0x8324F0, 0x8326D0, 0x832880) and the destructor
	(0x8329C0) give the members: the property and effect states at 0xC8 and
	0xCC as NiGeometry keeps them, the degree, the control point counts and arrays, the
	level of detail at 0xF4 and two tessellation parameters (0.1 and 4.0),
	the tessellated vertex sets (0x104-0x110, 0x144, 0x148), the triangle
	index set (0x118), the triangle data built from them (0x124) and the
	model bound (0x12C) that slot 38 carries into world space.

===============================================================================
*/

#ifndef __NIBEZIERPATCH_H__
#define __NIBEZIERPATCH_H__

#include <string.h>
// ahead of the class headers: NiBezierCylinder's copy of Set (0x850D20) stands
// before its first registration (0x850E80), and NiBezierTriangle's of Get
// (0x838D90) between NiCamera's and NiGeometryData's (0x838D80, 0x838DC0)
#include "NiBezierHash.h"
#include "NiAVObject.h"
#include "NiTriShapeDynamicData.h"
#include "NiTSimpleArray.h"
#include "NiTSimpleMultArray.h"

class NiColorA;
#include "NiPoint2.h"
#include "NiStreamMacros.h"
class NiTriShapeData;

/*
================
NiBezierHashOwner

Frees the one NiBezierHash the tessellators share, at exit. The class
name is invented.

Evidence: the static initialiser (0x8324B0) zeroes the pointer at
0x9B2F80 and registers a destructor (0x8324D0) that deletes the hash
through it; neither reads the owner object. The pointer is a static of
its own, not the owner's member (user's ruling, 2026-12-06): in the SDK's
debug build (AnimOnly.exe) the owner's constructor (0x4D49C0) stores
`new NiBezierHash` to the absolute 0x6FAC48, the owner object (0x6FAC3C)
is empty, and the destructor (0x4D4AD0) and every Get caller read the
pointer at 0x6FAC48. Retail's constructor stores 0 instead, and nothing
in retail stores a hash into the pointer. No retail instruction reads the
owner object, so its address is not known. The owner is a global, not a
static member of NiBezierPatch: that destructor has no destroy-once
guard, which VC6 gives the exit destructors of static data members (the
NiRTTI objects' at 0x832340).
================
*/
// the grid-point vertex cache the tessellators share (name invented)
extern NiBezierHash *		vertexCache;

class NiBezierHashOwner {
public:
							NiBezierHashOwner() { vertexCache = 0; }
							~NiBezierHashOwner() { delete vertexCache; }
};

// FUNCTION: STBC 0x8326A0 ??_GNiBezierPatch@@UAEPAXI@Z @netimmerse/NiBezierPatch
class NiBezierPatch : public NiAVObject {
	friend class NiBezierMesh;
public:
	// FUNCTION: STBC 0x832690 ?GetRTTI@NiBezierPatch@@UBEPBVNiRTTI@@XZ @netimmerse/NiBezierPatch
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// cloning, without NiDeclareClone: its copy constructor would need the two
	// state classes, which this header only declares
	virtual NiObject *		CreateClone();

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiBezierPatch();

	virtual void			UpdatePropertiesDownward( NiPropertyState *parentState );
	virtual void			UpdateEffectsDownward( NiDynamicEffectState *parentState );
	virtual NiPointer<NiPropertyState>	GetPropertyState();
	virtual NiPointer<NiDynamicEffectState>	GetEffectState();
	virtual void			Display( NiCamera *camera );
	virtual bool			TestCollision( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 );
	virtual int				FindCollisions( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 );
	virtual bool			FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick );
	virtual void			OnPreDisplay( NiCamera *camera );
	virtual void			UpdateWorldData();
	virtual void			UpdateWorldBound();

	// The tessellation interface the derived patches fill in. No build names
	// these slots: every name of slots 39-50 below and in the derived patches
	// is invented from what the code does.
	// retessellates at the level, when it differs from the current one and
	// does not exceed GetMaxLevel's (name invented)
	virtual void			SetLevel( unsigned char level_ );
	// the highest level SetLevel accepts (name invented)
	virtual unsigned char	GetMaxLevel();
	// ComputeWeights, then the evaluator: returns the index of the vertex
	// added (name invented)
	virtual unsigned int	AddVertex( float, float );
	// a neighbour's question: whether the stretch of the shared edge is split
	// (name invented)
	virtual bool			IsEdgeSplit( unsigned short, unsigned short, unsigned char, unsigned char, unsigned char, short );
	// the control points' blending weights at a parameter (name invented)
	virtual void			ComputeWeights( float, float );
	// the two tessellators Tessellate picks by the ADAPTIVE flag: a regular
	// grid, or a refinement by the on-screen and flatness tests (names
	// invented)
	virtual void			TessellateUniform( unsigned char level_ );
	virtual void			TessellateAdaptive( unsigned char level_ );
	// whether a grid segment bends more than flatnessTolerance allows (name
	// invented)
	virtual bool			ExceedsFlatnessTolerance( unsigned short, unsigned short, unsigned short, unsigned short );

							NiBezierPatch( unsigned short degree_, unsigned short controlPointCount_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals );
							NiBezierPatch( unsigned short degree_, unsigned short controlPointCount_, unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ );
							NiBezierPatch();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	// the mesh's control vertex arrays, which the patch does not own
	void					SetArrays( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_ );
	// the degree, the control points and their indices (names invented
	// after the debug copy's m_pCtrlPoint and m_pCtrlIndex; AnimOnly.exe
	// 0x4DA120, 0x4DA140 and 0x4DA160, which NiBezierMesh's patch linking
	// calls)
	unsigned short			GetDegree() const { return degree; }
	// (name invented.) Retail has no caller; the SDK's STBCExporter.dlu tells a
	// mesh's patches apart by it (0x10036F55)
	unsigned short			GetControlPointCount() const;
	NiPoint3 *				GetCtrlPoint() const { return ctrlPoint; }
	unsigned short *		GetCtrlIndex() const { return ctrlIndex; }
	// the setters and the retessellation at the current level that
	// NiBezierMesh's loops call (names invented after the members; AnimOnly.exe 0x4DA370,
	// 0x4DA390, 0x4DA3D0 and 0x4DA340)
	void					SetLodCamera( NiCamera *camera ) { lodCamera = camera; }
	void					SetFlatnessTolerance( float value ) {
								if ( flatnessTolerance != value ) {
									flatnessTolerance = value;
								}
							}
	void					SetScreenTolerance( float value ) {
								if ( screenTolerance != value ) {
									screenTolerance = value;
								}
							}
	void					Retessellate() { Tessellate( level ); }
	// the texture set count, handed to the tessellated coordinates (name
	// invented)
	// (out of line at 0x83A650, the NiBezierTriangle2 unit's copy)
	void					SetTextureSets( unsigned short textureSets_ );
	// sets the ADAPTIVE flag and retessellates when it changes (name invented)
	void					SetAdaptive( int adaptive );
	// the tessellated positions and normals in world space, updated first
	// when the world transform has changed (names invented; nothing in
	// retail calls them)
	NiPoint3 *				GetWorldPositions();
	NiPoint3 *				GetWorldNormals();

	// flag 0x08, the constructors' flag argument: the patch tessellates
	// normals too (CreateSets adds SETS_NORMALS for it; name invented;
	// AnimOnly.exe 0x4D4C90: GetBit( 3 ))
	bool					GetComputeNormals() const { return GetBit( UNKNOWN_08_POS ); }
	// the constructors' setter (AnimOnly.exe 0x4D4C30: SetBit( value, 3 ))
	void					SetComputeNormals( bool value ) { SetBit( value, UNKNOWN_08_POS ); }
	// the ADAPTIVE field as SetAdaptive( int ) takes it (name invented;
	// AnimOnly.exe 0x4D4C60: GetField( 1, 4 ), called by SetAdaptive,
	// Tessellate and IsEqual)
	int						GetAdaptive() const { return GetField( ADAPTIVE_BITS, ADAPTIVE_POS ); }

	// flags, past NiAVObject's
	enum {
		ADAPTIVE_BITS		= 0x0001,	// SetField's width mask; picks TessellateAdaptive over TessellateUniform (name invented)
		ADAPTIVE_POS		= 4
	};

	// setFlags: the tessellated sets the patch has
	enum {
		SETS_TEXTURES		= 0x0001,
		SETS_COLORS			= 0x0002,
		SETS_NORMALS		= 0x0004,
		SETS_INDEXED		= 0x0008	// the patch reads its points through ctrlIndex (name invented)
	};

	static const NiRTTI		rtti;

protected:
	// the clone gets copies of the control arrays
	void					CopyMembers( NiBezierPatch *dest );

	// frees the tessellated sets and allocates them anew for vertexCount
	// vertices and triangleCount triangles, with the sets the patch's
	// arrays and flags call for; picks the evaluator for them (name
	// invented)
	void					CreateSets();

	// the evaluators AddVertex calls, one per combination of SETS_ bits: each
	// adds the point at the parameters to the sets and returns the index of
	// its vertex (names invented: Evaluate, Indexed for SETS_INDEXED, then P
	// for the position and N, T and C for the normal, texture coordinates and
	// color sets it fills)
	unsigned int			EvaluateP( float u, float v );
	unsigned int			EvaluatePT( float u, float v );
	unsigned int			EvaluatePC( float u, float v );
	unsigned int			EvaluatePTC( float u, float v );
	unsigned int			EvaluatePN( float u, float v );
	unsigned int			EvaluatePNT( float u, float v );
	unsigned int			EvaluatePNC( float u, float v );
	unsigned int			EvaluatePNTC( float u, float v );
	unsigned int			EvaluateIndexedP( float u, float v );
	unsigned int			EvaluateIndexedPT( float u, float v );
	unsigned int			EvaluateIndexedPC( float u, float v );
	unsigned int			EvaluateIndexedPTC( float u, float v );
	unsigned int			EvaluateIndexedPN( float u, float v );
	unsigned int			EvaluateIndexedPNT( float u, float v );
	unsigned int			EvaluateIndexedPNC( float u, float v );
	unsigned int			EvaluateIndexedPNTC( float u, float v );
	static unsigned int		( NiBezierPatch::*evaluators[16] )( float u, float v );

	// rebuilds the vertex sets at the level and hands them to the triangle
	// data (name invented)
	void					Tessellate( unsigned char level_ );

	// carries the tessellated sets into world space (name invented)
	void					UpdateWorldSets();

	NiPointer<NiPropertyState>	propertyState;
	NiPointer<NiDynamicEffectState>	effectState;
	unsigned short			degree;				// of the surface: NiBezierTriangle has ( degree + 1 ) * ( degree + 2 ) / 2 control points, NiBezierRectangle ( degree + 1 ) squared
	unsigned short			controlPointCount;
	unsigned short			textureSets;		// 1 with texture coordinates, else 0
	unsigned short			ctrlArraySize;		// the points in each control array, the stride of a texture set (name invented; the debug copy's second constructor asserts pSharedCtrlPoint)
	// the control point arrays, their indices and their weights: AnimOnly.exe
	// 0x4D3B60 (NiBezierPatch.cpp, CopyMembers) asserts m_pCtrlIndex,
	// m_pCtrlPoint, m_pCtrlTexture, m_pCtrlColor, m_pWeight, m_pDuWeight and
	// m_pDvWeight (weights keeps its plural: the evaluators' local weight)
	NiPoint3 *				ctrlPoint;			// the mesh's arrays, not owned when ctrlIndex is set
	NiPoint2 *				ctrlTexture;
	NiColorA *				ctrlColor;
	unsigned short *		ctrlIndex;			// owned: the control points' indices into the arrays (the evaluators read ctrlPoint[ctrlIndex[i]]); freed in place of the arrays when set
	// heap arrays of controlPointCount words, set by ComputeWeights: the control
	// points' blending weights at a parameter, and their derivatives with
	// each of the two parameters (the latter when the patch has normals)
	float *				weights;
	float *				duWeight;
	float *				dvWeight;
	unsigned char			level;
	// 0.1: ExceedsFlatnessTolerance splits a segment whose bend exceeds this
	// fraction of its chord; 4.0: a segment splits whose length on screen, in
	// pixels, exceeds this many times its summed depths (names invented)
	float					flatnessTolerance;
	float					screenTolerance;
	unsigned short			vertexCount;		// of the tessellated sets
	NiTSimpleArray<NiPoint3> *		positions;			// owned tessellated sets
	NiTSimpleArray<NiPoint3> *		normals;
	NiTSimpleMultArray<NiPoint2> *	textureCoordinates;
	NiTSimpleArray<NiColorA> *		vertexColors;
	unsigned short			triangleCount;
	NiTSimpleArray<unsigned short> *	triangles;
	unsigned short			setFlags;			// SETS_ bits (name invented)
	unsigned int			( NiBezierPatch::*evaluator )( float, float );	// evaluators[setFlags] (name invented)
	NiPointer<NiTriShapeData>	data;
	NiCamera *				lodCamera;			// the first camera OnPreDisplay is given: the on-screen tests project through it (name invented)
	NiBound					modelBound;
	bool					worldSetsStale;		// set by UpdateWorldData, cleared by UpdateWorldSets
	NiTSimpleArray<NiPoint3> *		worldPositions;		// owned: the tessellated sets in world space
	NiTSimpleArray<NiPoint3> *		worldNormals;
};

NiRegisterStream( NiBezierPatch );

/*
================
NiBezierPatch::GetControlPointCount
================
*/
inline unsigned short NiBezierPatch::GetControlPointCount() const {
	return controlPointCount;
}

/*
================
NiBezierPatch::SetTextureSets
================
*/
// FUNCTION: STBC 0x83A650 ?SetTextureSets@NiBezierPatch@@QAEXG@Z @netimmerse/NiBezierTriangle2
inline void NiBezierPatch::SetTextureSets( unsigned short textureSets_ ) {
	textureSets = textureSets_;
	if ( textureCoordinates ) {
		textureCoordinates->Reset( textureSets_ );
	}
}

#endif /* !__NIBEZIERPATCH_H__ */
