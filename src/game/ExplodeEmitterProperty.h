/*
===============================================================================

	ExplodeEmitterProperty.h

	The members of ExplodeEmitterProperty that the SWIG wrappers ExplodeEmitterProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __EXPLODEEMITTERPROPERTY_H__
#define __EXPLODEEMITTERPROPERTY_H__

#include "EffectEmitterProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type ExplodeEmitterProperty::Cast (0x67DDE0) checks.
#define CT_EXPLODE_EMITTER_PROPERTY		0x8144

// FUNCTION: STBC 0x0067e000 ??_GExplodeEmitterProperty@@UAEPAXI@Z @game/ExplodeEmitterProperty
// FUNCTION: STBC 0x0067e030 ??1ExplodeEmitterProperty@@UAE@XZ @game/ExplodeEmitterProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class ExplodeEmitterProperty : public EffectEmitterProperty {
public:
					ExplodeEmitterProperty( long id = 0 );

	// TGObject
	// FUNCTION: STBC 0x0067de80 ?GetObjType@ExplodeEmitterProperty@@UAEHXZ @game/ExplodeEmitterProperty
	virtual int		GetObjType( void ) { return CT_EXPLODE_EMITTER_PROPERTY; }
	// FUNCTION: STBC 0x0067de90 ?IsTypeOf@ExplodeEmitterProperty@@UAE_NH@Z @game/ExplodeEmitterProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_EXPLODE_EMITTER_PROPERTY ) {
			return true;
		}
		return EffectEmitterProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x0067ded0 ?GetClassNameA@ExplodeEmitterProperty@@UAEPADXZ @game/ExplodeEmitterProperty
	virtual char *	GetClassName( void ) { return "ExplodeEmitterProperty"; }
	// FUNCTION: STBC 0x0067dee0 ?GetSwigTypeName@ExplodeEmitterProperty@@UAEPADXZ @game/ExplodeEmitterProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_ExplodeEmitterProperty"; }
	// FUNCTION: STBC 0x0067def0 ?GetPythonClassName@ExplodeEmitterProperty@@UAEPADXZ @game/ExplodeEmitterProperty
	virtual char *	GetPythonClassName( void ) { return "ExplodeEmitterPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.ExplodeEmitterProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0067df00 ?WriteScript@ExplodeEmitterProperty@@UAEXPAVTGStream@@@Z @game/ExplodeEmitterProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.ExplodeEmitterProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}

	static ExplodeEmitterProperty *	Cast( TGModelProperty * );
	static ExplodeEmitterProperty *	Create( char * );
};

#endif /* !__EXPLODEEMITTERPROPERTY_H__ */
