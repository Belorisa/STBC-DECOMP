/*
===============================================================================

	NiLines.h

	A line geometry object: an NiGeometry drawn from NiLinesData.

	Evidence: the NiRTTI (0x9A2130) is named "NiLines" with NiGeometry's as
	its base; the vtable at 0x899D84 has NiGeometry's 46 slots and adds none
	(the load record's follows at 0x899E3C); the constructors (0x7FEAE0,
	0x7FEB70, 0x7FEB90) call NiGeometry's and add no members, the first
	creating the data from five arguments; CreateClone (0x7FEC10) allocates
	0xE0 bytes. Slot 31 (0x7FEBB0) hands the renderer at the argument's
	0x188 the lines through its slot 50, the slot NiLinesData's flags are
	read by.

===============================================================================
*/

#ifndef __NILINES_H__
#define __NILINES_H__

#include "NiGeometry.h"
#include "NiLinesData.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x007FF0A0 ??_GNiLines@@UAEPAXI@Z @netimmerse/NiLines
// FUNCTION: STBC 0x7FF0C0 ??1NiLines@@UAE@XZ @netimmerse/NiLines
class NiLines : public NiGeometry {
public:
	// FUNCTION: STBC 0x7FF090 ?GetRTTI@NiLines@@UBEPBVNiRTTI@@XZ @netimmerse/NiLines
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiLines );
public:

	/*
	================
	NiLines::LinkRecord

	The record CreateFromStream hands the stream. The class name is DamageTool.exe's.

	Evidence: CreateFromStream (0x7FEC90) allocates 0x2C bytes and stores the vptr
	0x899E3C after the link IDs, the property link ID array at 0x10 and the
	model data's link ID at 0x28.
	================
	*/
	// FUNCTION: STBC 0x7FED70 ??_GLinkRecord@NiLines@@UAEPAXI@Z @netimmerse/NiLines
	// FUNCTION: STBC 0x7FED90 ??1LinkRecord@NiLines@@UAE@XZ @netimmerse/NiLines
	class LinkRecord : public NiGeometry::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	// draws the lines through the camera's renderer (DamageTool.exe's name)
	virtual void			Display( NiCamera *camera );

							NiLines( unsigned short vertexCount_, NiPoint3 *vertices_, NiColorA *colors_, NiPoint2 *textures_, unsigned char *flags_ );
							NiLines( NiLinesData *data );
protected:
							NiLines();
public:

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	NiLinesData *			GetLinesData() const { return (NiLinesData *)(NiGeometryData *)modelData; }
};

NiRegisterStream( NiLines );

#endif /* !__NILINES_H__ */
