/*
===============================================================================

	EngineGlowProperty.h

	The members of EngineGlowProperty that the SWIG wrappers EngineGlowProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __ENGINEGLOWPROPERTY_H__
#define __ENGINEGLOWPROPERTY_H__

#include "TGModelProperty.h"
#include "TGStream.h"

// The type EngineGlowProperty::Cast (0x67D1A0) checks.
#define CT_ENGINE_GLOW_PROPERTY		0x8140

// FUNCTION: STBC 0x0067d3b0 ??_GEngineGlowProperty@@UAEPAXI@Z @game/EngineGlowProperty
// FUNCTION: STBC 0x0067d3e0 ??1EngineGlowProperty@@UAE@XZ @game/EngineGlowProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class EngineGlowProperty : public TGModelProperty {
public:
					EngineGlowProperty( long id = 0 );

	// TGObject
	// FUNCTION: STBC 0x0067d240 ?GetObjType@EngineGlowProperty@@UAEHXZ @game/EngineGlowProperty
	virtual int		GetObjType( void ) { return CT_ENGINE_GLOW_PROPERTY; }
	// FUNCTION: STBC 0x0067d250 ?IsTypeOf@EngineGlowProperty@@UAE_NH@Z @game/EngineGlowProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_ENGINE_GLOW_PROPERTY ) {
			return true;
		}
		return TGModelProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x0067d280 ?GetClassNameA@EngineGlowProperty@@UAEPADXZ @game/EngineGlowProperty
	virtual char *	GetClassName( void ) { return "EngineGlowProperty"; }
	// FUNCTION: STBC 0x0067d290 ?GetSwigTypeName@EngineGlowProperty@@UAEPADXZ @game/EngineGlowProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_EngineGlowProperty"; }
	// FUNCTION: STBC 0x0067d2a0 ?GetPythonClassName@EngineGlowProperty@@UAEPADXZ @game/EngineGlowProperty
	virtual char *	GetPythonClassName( void ) { return "EngineGlowPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.EngineGlowProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0067d2b0 ?WriteScript@EngineGlowProperty@@UAEXPAVTGStream@@@Z @game/EngineGlowProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.EngineGlowProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent );

	static EngineGlowProperty *	Cast( TGModelProperty * );
	static EngineGlowProperty *	Create( char * );
};

#endif /* !__ENGINEGLOWPROPERTY_H__ */
