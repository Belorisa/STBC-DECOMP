/*
===============================================================================

	NiBitVector.h

	The planes of a camera's frustum, one bit each.

	Evidence that the class stands apart from NiCamera.h: NiDrawableItem
	holds one, and the units of NiRender.cpp and NiSortedObject.cpp, which
	complete that class, register no NiScreenPolygon and no NiCamera, in
	retail (0x822440 on) and in DamageTool.exe. The file name is invented
	after the class.

===============================================================================
*/

#ifndef __NIBITVECTOR_H__
#define __NIBITVECTOR_H__

#include <string.h>

/*
================
NiBitVector

One bit per frustum plane; a set bit takes the plane out of culling
(0x7E9710). NiCamera's constructor clears it. The class name is
DamageTool.exe's (NiAVObject::CullAgainstPlanes( NiCamera *, NiBitVector & ),
0x437430, byte-identical to retail's 0x7DCA70); the Gamebryo lineage keeps
its forward declaration in NiAVObject.h and NiNode.h. The member names are
invented.
================
*/
class NiBitVector {
public:
							NiBitVector() { memset( bits, 0, sizeof( bits ) ); }
							// (AnimOnly.exe 0x429700 and 0x429780)
							NiBitVector( const NiBitVector &v ) { memcpy( bits, v.bits, sizeof( bits ) ); }
	NiBitVector &			operator=( const NiBitVector &v ) { memcpy( bits, v.bits, sizeof( bits ) ); return *this; }

	bool					IsSet( unsigned int index ) const { return ( bits[index >> 5] & ( 1 << ( index & 31 ) ) ) != 0; }
	void					Set( unsigned int index ) { bits[index >> 5] |= 1 << ( index & 31 ); }
	void					Clear( unsigned int index ) { bits[index >> 5] &= ~( 1 << ( index & 31 ) ); }
	// (AnimOnly.exe 0x4299D0; the name is in NiCamera::Click's assert)
	bool					IsZero() const { return bits[0] == 0 && bits[1] == 0 && bits[2] == 0 && bits[3] == 0; }

	unsigned int			bits[4];
};

#endif /* !__NIBITVECTOR_H__ */
