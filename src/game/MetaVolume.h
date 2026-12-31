/*
===============================================================================

	MetaVolume.h

	A sphere of damage on a DamageableObject: its center, its radius and
	the strength the damage is drawn with.

	0x38 bytes. Evidence: the NiRTTI at 0x983C10 is named "MetaVolume"
	(0x8DD344) with NiObject's as its base; slot 0 of the vtable 0x88C6C4
	(0x4BCA90) returns it, and slot 10 is the scalar deleting destructor
	0x4BBE60; the other slots are NiObject's. The constructor (0x4BBDE0)
	calls NiObject's, copies the center (0x08), stores the radius (0x14),
	its square (0x18) and the strength (0x1C), then CalculateBounds (0x4BBEC0)
	sets the bounding box (0x20, 0x2C) from them.
	DamageableObject::AddMetaVolume (0x593E50) scales the radius and the
	strength by the object's visible damage radius and strength modifiers
	through the two setters (0x4BBE90, 0x4BBEB0).
	DamageableObject::UnSerialize (0x595890) builds one from five
	streamed floats, and Serialize (0x595650) writes the same five.

	The unit also keeps a sphere model (0x983C28) for drawing a volume:
	an icosahedron that 0x4BBFD0 builds, or a subdivided one that 0x4BC390
	builds with a wireframe property. GetInfluenceGeometry (0x4BBF20) hangs a
	clone of it, scaled to the radius, under a new node. Nothing in the
	retail game calls the three. The method names are DamageTool.exe's
	(0x412E60 to 0x413A30: SetInfluRad, SetStrength, CalculateBounds,
	GetInfluenceGeometry, BuildUnitSphere, paired by place and role); the
	subdivided sphere has no counterpart there (invented name).

===============================================================================
*/

#ifndef __METAVOLUME_H__
#define __METAVOLUME_H__

#include "NiObject.h"
#include "NiAVObject.h"		// ahead of the class: retail keeps its copies behind NiAVObject's registration (GetRTTI 0x4BCA90 behind 0x4BCA80, GetSampleAt 0x4BAED0 behind 0x4BAEC0)
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiTArray.h"

class NiTriShape;

// FUNCTION: STBC 0x004bbe60 ??_GMetaVolume@@UAEPAXI@Z @game/MetaVolume
class MetaVolume : public NiObject {
public:
	// FUNCTION: STBC 0x004bca90 ?GetRTTI@MetaVolume@@UBEPBVNiRTTI@@XZ @game/MetaVolume
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	virtual					~MetaVolume();

							MetaVolume( const NiPoint3 &center_, float radius_, float strength_ );

	const NiPoint3 &		GetCenter( void ) const { return center; }
	float					GetRadius( void ) const { return radius; }
	float					GetStrength( void ) const { return strength; }
	const NiPoint3 &		GetBoxMin( void ) const { return boxMin; }
	const NiPoint3 &		GetBoxMax( void ) const { return boxMax; }

	// the volume's strength at a point: strength * ( 1 - d^2 / r^2 )^2
	// within the radius, 0 outside (DamageTool.exe's
	// ?GetSampleAt@MetaVolume@@QBEMABVNiPoint3@@@Z, 0x4120B0, has the
	// instructions of retail's out-of-line copy 0x4BAED0, VisibleDamageBuilder's,
	// which MetaSurfacePolygonizer::SubdivideTri calls from SumStrengths)
	// FUNCTION: STBC 0x004baed0 ?GetSampleAt@MetaVolume@@QBEMABVNiPoint3@@@Z @game/VisibleDamageBuilder
	float					GetSampleAt( const NiPoint3 &point ) const {
								// MATCH-PENDING: R17, this copy is emitted only through the invented SumStrengths helper (below): retail's callers copy the array and the count into locals of their own and the budget arithmetic fits an inline one level down, but no sibling or debug copy shows the helper (user's ruling, 2026-11-25)
								float distance = ( point - center ).SqrLength();
								if ( distance < radiusSquared ) {
									float falloff = 1.0f - distance / radiusSquared;
									return falloff * strength * falloff;
								}
								return 0.0f;
							}

	// GetSampleAt that also adds the offset to the point, scaled by the strength
	// there, to direction (invented helper and name, for GetSampleAndNormalAtPoint)
	float					GetSampleAndNormalAt( const NiPoint3 &point, NiPoint3 &direction ) const {
								NiPoint3 offset = point - center;
								float distance = offset.SqrLength();
								if ( distance < radiusSquared ) {
									float falloff = 1.0f - distance / radiusSquared;
									float sample = falloff * strength * falloff;
									direction += offset * sample;
									return sample;
								}
								return 0.0f;
							}

	// the strengths of count volumes at a point, added up; there is at least
	// one (invented helper and name: the polygonizer's sums enter their loop
	// without a count test and copy the array and the count into locals of
	// their own, as an inline's parameters, and SubdivideTri calls
	// GetSampleAt out of line from inside it, on the share a nested level gets)
	static float			SumStrengths( const NiPoint3 &point, int count, MetaVolume **volumes ) {
								float total = 0.0f;
								do {
									total += ( *volumes )->GetSampleAt( point );
									volumes++;
								} while ( --count );
								return total;
							}

	// the sum of MetaVolumePool::GetSampleAtPoint, adding each volume's offset to the point, scaled by its
	// strength there, to direction: the field's normal there, away from the
	// volumes' centres (name invented, after GetSampleAtPoint; nothing in
	// retail calls it)
	static float			GetSampleAndNormalAtPoint( const NiPoint3 *point, NiTArray< NiPointer<MetaVolume> > *volumes, NiPoint3 *direction );

	void					SetInfluRad( float radius_ );
	void					SetStrength( float strength_ );

	// a node holding a copy of the sphere model scaled to the radius
	NiAVObject *			GetInfluenceGeometry( void ) const;

	static const NiRTTI		rtti;

protected:
	friend class MetaSurfacePolygonizer;	// weighs the volumes from the members

	// the bounding box: the center less and plus the radius on each axis
	void					CalculateBounds( void );

	// build the unit's sphere model (0x983C28)
	static void				BuildUnitSphere( void );
	static void				BuildSubdividedSphereModel( void );

	// the sphere a volume is drawn with, built on first use (DamageTool.exe's
	// m_spUnitSphere, an NiPointer<NiAVObject> there; a class static: its exit-time release, 0x4BBDA0, takes the guard
	// byte's second bit after the NiRTTI's)
	static NiPointer<NiTriShape>	unitSphere;

	NiPoint3				center;				// 0x08
	float					radius;				// 0x14
	float					radiusSquared;		// 0x18
	float					strength;			// 0x1C
	NiPoint3				boxMin;				// 0x20
	NiPoint3				boxMax;				// 0x2C
};

/*
================
MetaVolumePool

A DamageableObject's damage volumes. Evidence: a NiObject of 0x20 bytes
(vtable 0x893D28: NiObject's slots, its own destructor 0x590E40) holding
an array of volumes at 0x08 (vtable 0x88C760); DamageableObject's
InitObject (0x590CB0) builds it inline, and its box query (0x4BC890)
lives in this unit. The name is DamageTool.exe (the BC SDK's damage tool, built with RTTI and a COFF symbol table):
its RTTI names MetaVolumePool : NiObject with the same vtable (NiObject's
slots and its destructor), and its ??1MetaVolumePool (0x403B40) and
GetInfluencing (0x4138C0) have this class's destructor's and box query's
instructions.
================
*/
class MetaVolumePool : public NiObject {
public:
					MetaVolumePool( void ) {}
	// FUNCTION: STBC 0x00590e40 ??1MetaVolumePool@@UAE@XZ @game/DamageableObject
	// FUNCTION: STBC 0x00590e20 ??_GMetaVolumePool@@UAEPAXI@Z @game/DamageableObject
	virtual			~MetaVolumePool( void ) {}

	// the volumes' strengths at a point, added up; the list must not be
	// empty (DamageTool.exe's ?GetSampleAtPoint@MetaVolumePool@@SAMABVNiPoint3@@AAV?$NiTArray@V?$NiPointer@VMetaVolume@@@@@@@Z,
	// 0x413850, has the instructions of retail's 0x4BC750)
	static float	GetSampleAtPoint( const NiPoint3 &point, NiTArray< NiPointer<MetaVolume> > &volumes );

	// adds to volumes, with a reference each, the volumes whose box meets
	// the box from boxMin to boxMax; the pool must not be empty
	// (DamageTool.exe's ?GetInfluencing@MetaVolumePool@@QAEXABVNiPoint3@@0AAV?$NiTArray@V?$NiPointer@VMetaVolume@@@@@@@Z,
	// 0x4138C0)
	void			GetInfluencing( const NiPoint3 &boxMin, const NiPoint3 &boxMax, NiTArray< NiPointer<MetaVolume> > &volumes );

	// takes a reference to the volume (invented name)
	// FUNCTION: STBC 0x00593ee0 ?AddVolume@MetaVolumePool@@QAEXPAVMetaVolume@@@Z @game/DamageableObject
	void			AddVolume( MetaVolume *volume ) { objects.Add( volume ); }
	// (invented): only the inline budget of Damage::CloneGrid shows it
	NiTArray< NiPointer<MetaVolume> > &	GetVolumes( void ) { return objects; }


	// DamageableObject's Serialize (0x595650) writes the elements as
	// MetaVolumes (center, radius and strength), and UnSerialize
	// (0x595890) adds MetaVolumes it builds from the stream.
	NiTArray< NiPointer<MetaVolume> >	objects;	// 0x08 (invented name)
};

#endif /* !__METAVOLUME_H__ */
