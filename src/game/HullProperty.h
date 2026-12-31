/*
===============================================================================

	HullProperty.h

	The members of HullProperty that the SWIG wrappers HullProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __HULLPROPERTY_H__
#define __HULLPROPERTY_H__

#include "SubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type HullProperty::Cast (0x682F30) checks.
#define CT_HULL_PROPERTY		0x8138

// FUNCTION: STBC 0x00683150 ??_GHullProperty@@UAEPAXI@Z @game/HullProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class HullProperty : public SubsystemProperty {
public:
					HullProperty( long id = 0 );
	virtual			~HullProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00682fd0 ?GetObjType@HullProperty@@UAEHXZ @game/HullProperty
	virtual int		GetObjType( void ) { return CT_HULL_PROPERTY; }
	// FUNCTION: STBC 0x00682fe0 ?IsTypeOf@HullProperty@@UAE_NH@Z @game/HullProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_HULL_PROPERTY ) {
			return true;
		}
		return SubsystemProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x00683020 ?GetClassNameA@HullProperty@@UAEPADXZ @game/HullProperty
	virtual char *	GetClassName( void ) { return "HullProperty"; }
	// FUNCTION: STBC 0x00683030 ?GetSwigTypeName@HullProperty@@UAEPADXZ @game/HullProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_HullProperty"; }
	// FUNCTION: STBC 0x00683040 ?GetPythonClassName@HullProperty@@UAEPADXZ @game/HullProperty
	virtual char *	GetPythonClassName( void ) { return "HullPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.HullProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00683050 ?WriteScript@HullProperty@@UAEXPAVTGStream@@@Z @game/HullProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.HullProperty_Create(" );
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

	static HullProperty *	Cast( TGModelProperty * );
	static HullProperty *	Create( char * );
};

#endif /* !__HULLPROPERTY_H__ */
