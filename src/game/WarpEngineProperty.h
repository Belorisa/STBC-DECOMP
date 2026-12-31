/*
===============================================================================

	WarpEngineProperty.h

	The members of WarpEngineProperty that the SWIG wrappers WarpEngineProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __WARPENGINEPROPERTY_H__
#define __WARPENGINEPROPERTY_H__

#include "PoweredSubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type WarpEngineProperty::Cast (0x6993E0) checks.
#define CT_WARP_ENGINE_PROPERTY		0x813B

// FUNCTION: STBC 0x00699600 ??_GWarpEngineProperty@@UAEPAXI@Z @game/WarpEngineProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class WarpEngineProperty : public PoweredSubsystemProperty {
public:
					WarpEngineProperty( long id = 0 );
	virtual			~WarpEngineProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00699480 ?GetObjType@WarpEngineProperty@@UAEHXZ @game/WarpEngineProperty
	virtual int		GetObjType( void ) { return CT_WARP_ENGINE_PROPERTY; }
	// FUNCTION: STBC 0x00699490 ?IsTypeOf@WarpEngineProperty@@UAE_NH@Z @game/WarpEngineProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_WARP_ENGINE_PROPERTY ) {
			return true;
		}
		return PoweredSubsystemProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x006994d0 ?GetClassNameA@WarpEngineProperty@@UAEPADXZ @game/WarpEngineProperty
	virtual char *	GetClassName( void ) { return "WarpEngineProperty"; }
	// FUNCTION: STBC 0x006994e0 ?GetSwigTypeName@WarpEngineProperty@@UAEPADXZ @game/WarpEngineProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_WarpEngineProperty"; }
	// FUNCTION: STBC 0x006994f0 ?GetPythonClassName@WarpEngineProperty@@UAEPADXZ @game/WarpEngineProperty
	virtual char *	GetPythonClassName( void ) { return "WarpEnginePropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.WarpEngineProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00699500 ?WriteScript@WarpEngineProperty@@UAEXPAVTGStream@@@Z @game/WarpEngineProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.WarpEngineProperty_Create(" );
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

	static WarpEngineProperty *	Cast( TGModelProperty * );
	static WarpEngineProperty *	Create( char * );
};

#endif /* !__WARPENGINEPROPERTY_H__ */
