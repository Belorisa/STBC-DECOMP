/*
===============================================================================

	OBBForest.h

	The triangle shapes of a model, each given an OBBRoot tree, gathered for
	line and collision tests against the whole model; also the box around
	all of the model's vertices, in the model's own space.

	0x7C bytes. Evidence: the constructor (0x463FC0) runs NiObject's, holds
	the model in an NiPointer at 0x5C, sets up an NiTArray at 0x60 (vtable
	0x88BA2C), stores the vtable 0x88B9FC, then walks the model (0x464140)
	and computes the box (0x464330). The vtable keeps NiObject's slots and
	replaces only the destructor (0x46C380, which the model viewer's unit
	keeps). The voxelizer (0x4AECE0) builds one with a leaf size of 8 and
	tests its segments with 0x4648E0; the damage geometry's clone
	(0x4B1550) builds one too. No string names the class; the names are
	DamageTool.exe's, where the constructor (0x417DA0), the deleting
	destructor (0x417E30), the tests (0x4185C0 to 0x418830) and the
	helpers pair with these by order and role: OBBForest, CreateRecursive,
	BuildBox and SortPick (sibling.py). The triangle lists are passed by
	reference, as there; where DamageTool's pair test takes an NiPick and
	its box test no depth, retail's signatures stay fitted (the recorder,
	the box test's depth).

===============================================================================
*/

#ifndef __OBBMODEL_H__
#define __OBBMODEL_H__

#include "NiObject.h"
#include "NiPointer.h"
#include "NiTArray.h"
#include "NiPoint3.h"
#include "NiBox.h"

class NiAVObject;
class NiPick;
class NiTriShape;
class IntersectionModifier;
class CollisionRecorder;
struct TriCollection;

// FUNCTION: STBC 0x0046c380 ??_GOBBForest@@UAEPAXI@Z @game/OBBRoot
class OBBForest : public NiObject {
public:
	// leafSize is passed to each new OBBRoot; with 0 the shapes that have
	// none are left out
						OBBForest( NiAVObject *root_, unsigned int leafSize );
	// the copy that the model viewer's unit keeps
	// FUNCTION: STBC 0x0046c3a0 ??1OBBForest@@UAE@XZ @game/OBBRoot
	virtual				~OBBForest() {}

	// gathers the shapes again, keeping only those that have an OBBRoot
	void				RefreshShapes();

	// The tests of OBBRoot over the shapes, true when any shape was hit.
	// The ray tests pass the callback object down and sort the pick's
	// results; the sphere test gathers the triangles it touches into
	// lists, one per shape. The names are DamageTool.exe's (OBBForest's
	// FindRayIntersections, FindSegmentIntersections, FindSphereIntersections,
	// FindRoughOBBIntersections and FindBoxIntersections, with these
	// parameters but the pair test's NiPick), each one forwarding to the
	// OBB node slot of that name.
	bool				FindRayIntersections( const NiPoint3 &origin, const NiPoint3 &direction, NiPick &pick );
	bool				FindSegmentIntersections( const NiPoint3 &origin, const NiPoint3 &direction, NiPick &pick );
	bool				FindSphereIntersections( const NiPoint3 &center, float radius, NiTArray<TriCollection *> &lists );
	// the shape pairs of this model and other: OBBRoot's pair test for each
	// pair of shapes that have one, with both models' callback objects
	bool				FindRoughOBBIntersections( OBBForest *other, CollisionRecorder *recorder );
	// the box test: the triangles that meet the world box, gathered with
	// depth - 1 (the damage's segment tests call it)
	bool				FindBoxIntersections( const NiBox &box, NiTArray<TriCollection *> &lists, int depth );

	// true when every triangle shape under object has an OBBRoot
	static bool			HasOBBRoots( NiAVObject *object );

	// (invented): only the registers of LODModelPart::BuildModel show the setter
	void				SetCallback( IntersectionModifier *callback_ ) { callback = callback_; }
	// the axis-aligned box around the shapes (invented): one getter for both,
	// shown only by the inline budget of ShipClass::UpdateBox
	void				GetBox( NiPoint3 *center_, NiPoint3 *halfExtent_ ) const { *center_ = center; *halfExtent_ = halfExtent; }

protected:
	// the damage collision test walks the shapes' vertices (0x588280)
	friend class DamageCollisionTest;

	// adds the triangle shapes under object, giving those without an
	// OBBRoot one when leafSize is not 0
	void				CreateRecursive( NiAVObject *object, unsigned int leafSize );
	// orders the pick's results nearest first, or keeps only the nearest
	// for a FIND_FIRST pick, as NiPick does after its own search
	// (Gamebryo 1.2.2: the end of NiPick::PickObjects)
	void				SortPick( NiPick &pick );
	// fits the boxes around the shapes' world vertices, taken into root_'s
	// model space
	void				BuildBox( NiAVObject *root_ );

	NiBox				box;					// 0x08 the oriented box around the vertices
	NiPoint3			center;					// 0x44 the axis-aligned box around them
	NiPoint3			halfExtent;				// 0x50
	NiPointer<NiAVObject>	root;				// 0x5C the model
	NiTArray<NiTriShape *>	shapes;				// 0x60 the shapes that have an OBBRoot (OBBRoot pointers in DamageTool.exe; CreateRecursive adds the shape, 0x4641DF)
	IntersectionModifier *	callback;				// 0x78 the ray tests' callback object, or NULL (invented name)
};

#endif /* !__OBBMODEL_H__ */
