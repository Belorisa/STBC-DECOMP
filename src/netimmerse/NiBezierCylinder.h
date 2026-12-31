/*
===============================================================================

	NiBezierCylinder.h

	A cylindrical Bezier patch: two rows of degree + 1 control points,
	evaluated through the Bernstein basis of its degree.

	Evidence: the NiRTTI (0x9B32C0, built at 0x84CA20) is named
	"NiBezierCylinder" with NiBezierPatch's as its base; the vtable at
	0x89AF9C has NiBezierPatch's 47 slots, overrides 0, 1, 4-8, 10, 39-41
	and 43-46, and adds 47-49. The constructor (0x84CBB0) passes the degree
	and 2 * ( degree + 1 ) control points to NiBezierPatch's, then
	allocates the power tables (0x84CD10, inlined) and the binomial tables
	(0x84CD60); the creation function (0x850A30) allocates 0x164 bytes and
	a 0x28-byte load record of its own (vtable 0x89B070). The destructor
	(0x84CCC0) frees the four tables.

===============================================================================
*/

#ifndef __NIBEZIERCYLINDER_H__
#define __NIBEZIERCYLINDER_H__

#include "NiBezierPatch.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x851190 ??_GNiBezierCylinder@@UAEPAXI@Z @netimmerse/NiBezierCylinder
class NiBezierCylinder : public NiBezierPatch {
public:
	// FUNCTION: STBC 0x851180 ?GetRTTI@NiBezierCylinder@@UBEPBVNiRTTI@@XZ @netimmerse/NiBezierCylinder
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	// the clone gets innerRows (see the definition for its quirk)
	NiDeclareClone( NiBezierCylinder );
public:

	/*
	================
	NiBezierCylinder::LinkRecord

	The record CreateFromStream hands the stream: NiAVObject's link IDs only. The
	class name is DamageTool.exe's convention (no build shows this one).

	Evidence: CreateFromStream (0x850A30) allocates 0x28 bytes and stores the vptr
	0x89B070 after the property link ID array at 0x10; its destructor
	(0x850B60) frees the array.
	================
	*/
	// FUNCTION: STBC 0x850B40 ??_GLinkRecord@NiBezierCylinder@@UAEPAXI@Z @netimmerse/NiBezierCylinder
	// FUNCTION: STBC 0x850B60 ??1LinkRecord@NiBezierCylinder@@UAE@XZ @netimmerse/NiBezierCylinder
	class LinkRecord : public NiAVObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiBezierCylinder();

	// retessellates at the level, when it differs from the current one and
	// does not exceed GetMaxLevel's; the cylinder has a single tessellator
	virtual void			SetLevel( unsigned char level_ );
	// the highest level, which falls as innerRows grows
	virtual unsigned char	GetMaxLevel();
	virtual unsigned int	AddVertex( float, float );
	virtual void			ComputeWeights( float, float );
	virtual void			TessellateUniform( unsigned char level_ );
	virtual void			TessellateAdaptive( unsigned char level_ );
	virtual bool			ExceedsFlatnessTolerance( unsigned short, unsigned short, unsigned short, unsigned short );

	// 2 ^ GetMaxLevel's level + 1, the grid points along the curve (name
	// invented)
	virtual unsigned short	GetCurvePointCount();
	// innerRows + 2, the grid points along the straight edge across the two
	// curves (name invented)
	virtual unsigned short	GetEdgePointCount();
	// refines the strip of the grid from the point first, recursing while
	// its rows split; TessellateAdaptive passes 0, its level, 0 and a scratch
	// buffer of three words a row (name invented)
	virtual void			RefineStrip( unsigned char depth, unsigned char level_, unsigned short first, unsigned short *columns );

							NiBezierCylinder( unsigned short degree_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals );
							NiBezierCylinder();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	// sets innerRows when it differs and the current level allows it
	// (GetMaxInnerRows), then retessellates; nothing in retail calls it
	// (name invented)
	void					SetInnerRows( unsigned char innerRows_ );
	// (name invented; the debug copy calls it out of line, AnimOnly.exe 0x4F72D0)
	unsigned char			GetInnerRows() const { return innerRows; }
	// the largest innerRows the current level allows, the inverse of
	// GetMaxLevel; nothing in retail calls it (name invented)
	unsigned char			GetMaxInnerRows();

	// the first entries of the power tables (the name is invented)
	void					AllocatePowers();
	// the binomial coefficient tables of the degree (the name is invented)
	void					ComputeBinomials();

	unsigned short			order;				// degree + 1: the entries of binomials and the power tables (the name is invented)
	// the second derivative's ("bend") basis, which the flatness test
	// weighs (names invented)
	unsigned short			bendOrder;			// degree - 1: the entries of bendBinomials
	float *					binomials;			// owned: C( degree, i ) for i = 0..degree (the name is invented)
	float *					bendBinomials;		// owned: C( degree - 2, i ) for i = 0..degree - 2
	float *					powers;				// owned: t ^ i, filled by ComputeWeights (the name is invented)
	float *					complementPowers;	// owned: ( 1 - t ) ^ i, filled by ComputeWeights (the name is invented)
	unsigned char			innerRows;			// streamed: the grid rows tessellated between the two curves; lowers GetMaxLevel's level (name invented)
};

NiRegisterStream( NiBezierCylinder );

#endif /* !__NIBEZIERCYLINDER_H__ */
