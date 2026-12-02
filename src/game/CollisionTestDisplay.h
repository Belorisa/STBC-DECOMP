/*
===============================================================================

	CollisionTestDisplay.h

	The debugging display of the collision tests: while it is on, the
	collision code draws the points it tests under a node of its own in the
	rendered set's scene. The unit's name is invented.

	Evidence: the SWIG wrapper DisplayCollisionTests (0x5BC990) calls
	0x588000 with its argument as a bool. 0x588000 creates an NiNode (0xE8
	bytes, constructor 0x7E37C0) into the static NiPointer at 0x98D5E4
	(cleared by the static initialiser 0x587FB0 and released at exit by
	0x587FD0) and attaches it under the rendered set's scene root (SetClass
	0xA0); turning the display off detaches it from its parent and releases
	it. The collision tests (0x588380) add a particle system of each tested
	point under that node.

===============================================================================
*/

#ifndef __COLLISIONTESTDISPLAY_H__
#define __COLLISIONTESTDISPLAY_H__

// Shows or hides the points the collision tests try.
void	DisplayCollisionTests( bool show );

class CollisionRecorder;
class DamageCollisionTest;
class DamageableObject;
class OBBForest;
class Damage;

// One side of a collision test, which the two sides run by double
// dispatch: slot 0 hands the other side this one as its concrete type, and
// the other side's slot for that type runs the test (invented names).
// Evidence: the vtable 0x893F10 (three _purecall slots) follows
// DamageCollisionTest's, and DamageCollisionTest's implicit destructor
// (0x594530, kept in DamageableObject's unit, where the unwinding of slots
// 82 and 83 calls it) only stores it; the constructor's store of the
// object comes before the derived vtable's.
class CollisionTest {
public:
	CollisionTest( DamageableObject *object_ ) { object = object_; }
	~CollisionTest() {}

	// The double dispatch of a test between two sides (invented names): slot
	// 0 hands this side to the other's slot 1. TODO identity: slot 2.
	virtual bool	TestAgainst( CollisionTest *other, CollisionRecorder *recorder ) = 0;
	virtual bool	TestDamage( DamageCollisionTest *other, CollisionRecorder *recorder ) = 0;
	virtual bool	VirtualSlot02( DamageCollisionTest *other, CollisionRecorder *recorder ) = 0;

	DamageableObject *	object;			// 0x04
};

// A DamageableObject's side of a collision test (invented name):
// DamageableObject's slots 82 and 83 (0x594440, 0x5945B0) build one on the
// stack for the object, with its first OBB model (0x594540), the first of
// its visible damages whose polygonizer is set up, and its boxTestDepth, and
// hand it to the other object. 0x14 bytes; vtable 0x893F04: slot 0
// (0x594510, kept in DamageableObject's unit) dispatches to the other
// side's slot 1, which tests the vertices of one side's model against the
// other side's damage; slot 2 (0x589710) finds nothing.
// FUNCTION: STBC 0x00594530 ??1DamageCollisionTest@@QAE@XZ @game/DamageableObject
class DamageCollisionTest : public CollisionTest {
public:
	DamageCollisionTest( DamageableObject *object_, OBBForest *obbModel_, Damage *damage_, int boxTestDepth_ ) : CollisionTest( object_ ) {
		obbModel = obbModel_;
		damage = damage_;
		boxTestDepth = boxTestDepth_;
	}

	// Lets the other side test itself against this one.
	// FUNCTION: STBC 0x00594510 ?TestAgainst@DamageCollisionTest@@UAE_NPAVCollisionTest@@PAVCollisionRecorder@@@Z @game/DamageableObject
	virtual bool	TestAgainst( CollisionTest *other, CollisionRecorder *recorder ) { return other->TestDamage( this, recorder ); }
	// Tests the model of the side with the smaller bound against the damage
	// of the other, recording the points that hit as type 2.
	virtual bool	TestDamage( DamageCollisionTest *other, CollisionRecorder *recorder );
	virtual bool	VirtualSlot02( DamageCollisionTest *other, CollisionRecorder *recorder );

	// Test the model's side against the damaged side: by vertex when the
	// model's side has boxTestDepth clear, else by its triangles (invented
	// name: TestTriangles).
	bool			TestVertices( DamageableObject *modelObject, OBBForest *model, DamageCollisionTest *modelSide, DamageableObject *damagedObject, OBBForest *damagedModel, Damage *damage, CollisionRecorder *recorder );
	bool			TestTriangles( DamageableObject *modelObject, OBBForest *model, DamageCollisionTest *modelSide, DamageableObject *damagedObject, OBBForest *damagedModel, Damage *damage, CollisionRecorder *recorder );

	OBBForest *		obbModel;			// 0x08
	Damage *	damage;				// 0x0C NULL when no damage is set up
	int				boxTestDepth;		// 0x10 the object's boxTestDepth: FindBoxIntersections' depth (name invented)
};

#endif /* !__COLLISIONTESTDISPLAY_H__ */
