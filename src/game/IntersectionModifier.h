/*
===============================================================================

	IntersectionModifier.h

	What the OBB tests ask about the triangles of a damaged shape: the
	object an OBBForest calls back while it walks its trees. The visible
	damage (Damage) is the only one.

	The name is DamageTool.exe's: its RTTI has Damage : IntersectionModifier,
	and its symbols pass an IntersectionModifier * to the ray and segment tests
	of OBBRoot, OBBNode and OBBLeaf (0x418DA0, 0x418E70, 0x41AC50, 0x41ACE0,
	0x41C180, 0x41C7C0), where retail passes the same object. It leaves no
	vtable in either build: Damage's constructor (0x40BC40 there, 0x4B12E0
	in retail) stores only its own. That the slots are pure is therefore not
	shown.

===============================================================================
*/

#ifndef __INTERSECTIONMODIFIER_H__
#define __INTERSECTIONMODIFIER_H__

// for MetaSurfacePolygonizer::TriShapeInfo, which slots 0-2 name: a nested
// class (DamageTool.exe) can't be declared ahead. No instruction shows the
// include; retail's static initialisers keep their order with it
#include "VisibleDamageBuilder.h"

class NiPoint3;
class NiTriShape;
struct DamageBitArray;

class IntersectionModifier {
public:
	// Slots 0-2 are DamageTool.exe's Damage::Preprocess, RayIntersectsTriangle
	// and SegmentIntersectsTriangle (0x40BDE0-0x40BE30), there with 5
	// arguments each; retail's lists are longer (ret 0x18 and 0x28).
	//
	// Slot 0 may replace a triangle's corners before it is tested; true when
	// the hit must be asked about. The piece is looked up once and kept in
	// *piece.
	virtual bool	Preprocess( NiTriShape *shape, int triangle, unsigned short &corner, unsigned short &corner1,
								   unsigned short &corner2, MetaSurfacePolygonizer::TriShapeInfo **piece ) = 0;
	// Slots 1 and 2 judge a hit: 0 skips it, 1 leaves it to the leaf, 2
	// reports it with the shape, point, distance, normal and triangle the
	// callback has filled in. The leaf passes the addresses of its own locals for them
	// (0x468E79-0x468EB1). References as in DamageTool.exe:
	// ?RayIntersectsTriangle@Damage@@UAE_NPAVNiTriShape@@ABVNiPoint3@@1AAV3@AAM@Z
	// (the ray, the point and the distance; the shape is by value there).
	virtual int		RayIntersectsTriangle( NiTriShape *&shape, const NiPoint3 &localOrigin, const NiPoint3 &localDirection, const NiPoint3 &origin,
								   const NiPoint3 &direction, NiPoint3 &point, float &distance, NiPoint3 &normal, unsigned int &triangle, MetaSurfacePolygonizer::TriShapeInfo *piece ) = 0;
	virtual int		SegmentIntersectsTriangle( NiTriShape *&shape, const NiPoint3 &localOrigin, const NiPoint3 &localDirection, const NiPoint3 &origin,
								   const NiPoint3 &direction, NiPoint3 &point, float &distance, NiPoint3 &normal, unsigned int &triangle, MetaSurfacePolygonizer::TriShapeInfo *piece ) = 0;
	// Slots 3-5, which the OBB pair tests (OBBLeaf::FindRoughOBBIntersections)
	// read in place of the shape's own: the shape's removed triangles and
	// removed vertices, which they skip, and the triangles the shape is
	// drawn with (names invented, from those uses; no counterpart in
	// DamageTool.exe)
	virtual DamageBitArray *	GetRemovedTriangles( NiTriShape *shape ) = 0;
	virtual DamageBitArray *	GetRemovedVertices( NiTriShape *shape ) = 0;
	virtual unsigned short *	GetTriList( NiTriShape *shape ) = 0;
};

#endif /* !__INTERSECTIONMODIFIER_H__ */
