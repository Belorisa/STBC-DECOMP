/*
===============================================================================

	SmokeEmitterProperty.h

	The members of SmokeEmitterProperty that the SWIG wrappers SmokeEmitterProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __SMOKEEMITTERPROPERTY_H__
#define __SMOKEEMITTERPROPERTY_H__

#include "EffectEmitterProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type SmokeEmitterProperty::Cast (0x67EA10) checks.
#define CT_SMOKE_EMITTER_PROPERTY		0x8142

// FUNCTION: STBC 0x0067ec30 ??_GSmokeEmitterProperty@@UAEPAXI@Z @game/SmokeEmitterProperty
// FUNCTION: STBC 0x0067ec60 ??1SmokeEmitterProperty@@UAE@XZ @game/SmokeEmitterProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class SmokeEmitterProperty : public EffectEmitterProperty {
public:
					SmokeEmitterProperty( long id = 0 );

	// TGObject
	// FUNCTION: STBC 0x0067eab0 ?GetObjType@SmokeEmitterProperty@@UAEHXZ @game/SmokeEmitterProperty
	virtual int		GetObjType( void ) { return CT_SMOKE_EMITTER_PROPERTY; }
	// FUNCTION: STBC 0x0067eac0 ?IsTypeOf@SmokeEmitterProperty@@UAE_NH@Z @game/SmokeEmitterProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SMOKE_EMITTER_PROPERTY ) {
			return true;
		}
		return EffectEmitterProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x0067eb00 ?GetClassNameA@SmokeEmitterProperty@@UAEPADXZ @game/SmokeEmitterProperty
	virtual char *	GetClassName( void ) { return "SmokeEmitterProperty"; }
	// FUNCTION: STBC 0x0067eb10 ?GetSwigTypeName@SmokeEmitterProperty@@UAEPADXZ @game/SmokeEmitterProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_SmokeEmitterProperty"; }
	// FUNCTION: STBC 0x0067eb20 ?GetPythonClassName@SmokeEmitterProperty@@UAEPADXZ @game/SmokeEmitterProperty
	virtual char *	GetPythonClassName( void ) { return "SmokeEmitterPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.SmokeEmitterProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0067eb30 ?WriteScript@SmokeEmitterProperty@@UAEXPAVTGStream@@@Z @game/SmokeEmitterProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.SmokeEmitterProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}

	static SmokeEmitterProperty *	Cast( TGModelProperty * );
	static SmokeEmitterProperty *	Create( char * );
};

#endif /* !__SMOKEEMITTERPROPERTY_H__ */
