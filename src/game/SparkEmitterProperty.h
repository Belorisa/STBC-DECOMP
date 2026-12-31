/*
===============================================================================

	SparkEmitterProperty.h

	The members of SparkEmitterProperty that the SWIG wrappers SparkEmitterProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __SPARKEMITTERPROPERTY_H__
#define __SPARKEMITTERPROPERTY_H__

#include "EffectEmitterProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type SparkEmitterProperty::Cast (0x67F640) checks.
#define CT_SPARK_EMITTER_PROPERTY		0x8143

// FUNCTION: STBC 0x0067f860 ??_GSparkEmitterProperty@@UAEPAXI@Z @game/SparkEmitterProperty
// FUNCTION: STBC 0x0067f890 ??1SparkEmitterProperty@@UAE@XZ @game/SparkEmitterProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class SparkEmitterProperty : public EffectEmitterProperty {
public:
					SparkEmitterProperty( long id = 0 );

	// TGObject
	// FUNCTION: STBC 0x0067f6e0 ?GetObjType@SparkEmitterProperty@@UAEHXZ @game/SparkEmitterProperty
	virtual int		GetObjType( void ) { return CT_SPARK_EMITTER_PROPERTY; }
	// FUNCTION: STBC 0x0067f6f0 ?IsTypeOf@SparkEmitterProperty@@UAE_NH@Z @game/SparkEmitterProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SPARK_EMITTER_PROPERTY ) {
			return true;
		}
		return EffectEmitterProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x0067f730 ?GetClassNameA@SparkEmitterProperty@@UAEPADXZ @game/SparkEmitterProperty
	virtual char *	GetClassName( void ) { return "SparkEmitterProperty"; }
	// FUNCTION: STBC 0x0067f740 ?GetSwigTypeName@SparkEmitterProperty@@UAEPADXZ @game/SparkEmitterProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_SparkEmitterProperty"; }
	// FUNCTION: STBC 0x0067f750 ?GetPythonClassName@SparkEmitterProperty@@UAEPADXZ @game/SparkEmitterProperty
	virtual char *	GetPythonClassName( void ) { return "SparkEmitterPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.SparkEmitterProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0067f760 ?WriteScript@SparkEmitterProperty@@UAEXPAVTGStream@@@Z @game/SparkEmitterProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.SparkEmitterProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}

	static SparkEmitterProperty *	Cast( TGModelProperty * );
	static SparkEmitterProperty *	Create( char * );
};

#endif /* !__SPARKEMITTERPROPERTY_H__ */
