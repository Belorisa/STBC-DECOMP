/*
===============================================================================

	PositionOrientationProperty.h

	0x50 bytes: PositionOrientationProperty::Create allocates that much. The out-of-line getters the
	SWIG wrappers PositionOrientationProperty_GetForward, GetUp, GetRight and GetPosition call
	(0x63A210, 0x63A2D0, 0x63A390, 0x582430) read the points at 0x20, 0x2C, 0x38 and 0x44, and
	SetPosition writes 0x44. 

===============================================================================
*/

#ifndef __POSITIONORIENTATIONPROPERTY_H__
#define __POSITIONORIENTATIONPROPERTY_H__

#include "NiPoint3.h"
#include "TGPoint3.h"
#include "TGModelProperty.h"
#include "TGStream.h"

class TGStream;

class NiAVObject;
class NiNode;

// The type PositionOrientationProperty::Cast (0x688D00) checks.
#define CT_POSITION_ORIENTATION_PROPERTY		0x812D

// FUNCTION: STBC 0x00688f80 ??_GPositionOrientationProperty@@UAEPAXI@Z @game/PositionOrientationProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class PositionOrientationProperty : public TGModelProperty {
public:
					PositionOrientationProperty( long id = 0 );
	virtual			~PositionOrientationProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00688e10 ?GetObjType@PositionOrientationProperty@@UAEHXZ @game/PositionOrientationProperty
	virtual int		GetObjType( void ) { return CT_POSITION_ORIENTATION_PROPERTY; }
	// FUNCTION: STBC 0x00688e20 ?IsTypeOf@PositionOrientationProperty@@UAE_NH@Z @game/PositionOrientationProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_POSITION_ORIENTATION_PROPERTY ) {
			return true;
		}
		return TGModelProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00688e50 ?GetClassNameA@PositionOrientationProperty@@UAEPADXZ @game/PositionOrientationProperty
	virtual char *	GetClassName( void ) { return "PositionOrientationProperty"; }
	// FUNCTION: STBC 0x00688e60 ?GetSwigTypeName@PositionOrientationProperty@@UAEPADXZ @game/PositionOrientationProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_PositionOrientationProperty"; }
	// FUNCTION: STBC 0x00688e70 ?GetPythonClassName@PositionOrientationProperty@@UAEPADXZ @game/PositionOrientationProperty
	virtual char *	GetPythonClassName( void ) { return "PositionOrientationPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.PositionOrientationProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00688e80 ?WriteScript@PositionOrientationProperty@@UAEXPAVTGStream@@@Z @game/PositionOrientationProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.PositionOrientationProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual void	ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent );
	virtual bool	Copy( TGModelProperty *property );

	static PositionOrientationProperty *	Cast( TGModelProperty * );
	static PositionOrientationProperty *	Create( char * );

	// The out-of-line copies are the ones the SWIG wrappers of the same
	// names call; Copy calls them too.
	// FUNCTION: STBC 0x00639fd0 ?SetOrientation@PositionOrientationProperty@@QAEXVTGPoint3@@00@Z @game/AppWrap
	void			SetOrientation( TGPoint3 forward_, TGPoint3 up_, TGPoint3 right_ ) { SetAxes( forward_, up_, right_ ); }
	// FUNCTION: STBC 0x0063a160 ?SetPosition@PositionOrientationProperty@@QAEXVTGPoint3@@@Z @game/AppWrap
	void			SetPosition( TGPoint3 position_ ) { position = position_; }
	// FUNCTION: STBC 0x0063a210 ?GetForward@PositionOrientationProperty@@QAE?AVTGPoint3@@XZ @game/AppWrap
	TGPoint3		GetForward( void ) { return forward; }
	// FUNCTION: STBC 0x0063a2d0 ?GetUp@PositionOrientationProperty@@QAE?AVTGPoint3@@XZ @game/AppWrap
	TGPoint3		GetUp( void ) { return up; }
	// FUNCTION: STBC 0x0063a390 ?GetRight@PositionOrientationProperty@@QAE?AVTGPoint3@@XZ @game/AppWrap
	TGPoint3		GetRight( void ) { return right; }
	// FUNCTION: STBC 0x00582430 ?GetPosition@PositionOrientationProperty@@QAE?AVTGPoint3@@XZ @game/TractorBeamSystem
	TGPoint3		GetPosition( void ) { return position; }

protected:
	// Stores the three axes; only SetOrientation calls it (invented name).
	// FUNCTION: STBC 0x0063a050 ?SetAxes@PositionOrientationProperty@@IAEXVNiPoint3@@00@Z @game/AppWrap
	void			SetAxes( NiPoint3 forward_, NiPoint3 up_, NiPoint3 right_ ) { forward = forward_; up = up_; right = right_; }
	// Builds the display model's axes under the root node (invented name, as PhaserProperty's).
	void			UpdateDisplayModel( NiNode *root );
	// The display model's geometry for the size (invented name, as PhaserProperty's).
	NiAVObject *	CreateAxisLines( float size );
	// Resizes the display model's geometry (invented name, as PhaserProperty's).
	void			UpdateAxisLines( float size );

	NiNode *		debugNode;				// 0x1C built by slot 15, as SubsystemProperty's; NULL until then (invented name)
	NiPoint3		forward;				// 0x20
	NiPoint3		up;						// 0x2C
	NiPoint3		right;					// 0x38
	NiPoint3		position;				// 0x44
};

#endif /* !__POSITIONORIENTATIONPROPERTY_H__ */
