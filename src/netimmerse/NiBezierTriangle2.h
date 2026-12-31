/*
===============================================================================

	NiBezierTriangle2.h

	A triangular Bezier patch of degree 2: six control points.

	Evidence: the NiRTTI (0x9B30D8, built at 0x838E60) is named
	"NiBezierTriangle2" with NiBezierTriangle's as its base; the vtable at
	0x89AA94 has NiBezierTriangle's 50 slots and overrides 0, 1, 4-8, 10, 43
	and 46. The constructors (0x838FF0, 0x839020) pass degree 2 to
	NiBezierTriangle's; the creation function (0x83A330) allocates 0x17C
	bytes and a 0x28-byte load record of its own (vtable 0x89AB60).
	LoadBinary and the clone tessellate at the patch's level unless the
	patch owns ctrlIndex.

===============================================================================
*/

#ifndef __NIBEZIERTRIANGLE2_H__
#define __NIBEZIERTRIANGLE2_H__

#include "NiBezierTriangle.h"
#include "NiStreamMacros.h"

class NiBezierTriangle3;

// FUNCTION: STBC 0x83A720 ??_GNiBezierTriangle2@@UAEPAXI@Z @netimmerse/NiBezierTriangle2
// FUNCTION: STBC 0x83A740 ??1NiBezierTriangle2@@UAE@XZ @netimmerse/NiBezierTriangle2
class NiBezierTriangle2 : public NiBezierTriangle {
public:
	// FUNCTION: STBC 0x83A710 ?GetRTTI@NiBezierTriangle2@@UBEPBVNiRTTI@@XZ @netimmerse/NiBezierTriangle2
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// the clone is tessellated at its level unless it owns ctrlIndex
	NiDeclareClone( NiBezierTriangle2 );
public:

	/*
	================
	NiBezierTriangle2::LinkRecord

	The record CreateFromStream hands the stream: NiAVObject's link IDs only. The
	class name is DamageTool.exe's convention (no build shows this one).

	Evidence: CreateFromStream (0x83A330) allocates 0x28 bytes and stores the vptr
	0x89AB60 after the property link ID array at 0x10; its destructor
	(0x83A430) frees the array.
	================
	*/
	// FUNCTION: STBC 0x83A410 ??_GLinkRecord@NiBezierTriangle2@@UAEPAXI@Z @netimmerse/NiBezierTriangle2
	// FUNCTION: STBC 0x83A430 ??1LinkRecord@NiBezierTriangle2@@UAE@XZ @netimmerse/NiBezierTriangle2
	class LinkRecord : public NiAVObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual void			ComputeWeights( float, float );
	virtual bool			ExceedsFlatnessTolerance( unsigned short, unsigned short, unsigned short, unsigned short );

							NiBezierTriangle2( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals );
							NiBezierTriangle2( unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ );
							NiBezierTriangle2() {}

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	// (name invented) a new cubic patch with the same surface: the control
	// points raised to degree 3, the texture coordinates and colours taken
	// from the patch evaluated at the cubic's control parameters (nothing
	// in retail calls it)
	NiBezierTriangle3 *		CreateTriangle3();

	static const NiRTTI		rtti;
};

NiRegisterStream( NiBezierTriangle2 );

#endif /* !__NIBEZIERTRIANGLE2_H__ */
