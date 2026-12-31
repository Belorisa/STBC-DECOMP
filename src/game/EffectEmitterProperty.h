/*
===============================================================================

	EffectEmitterProperty.h

	The members of EffectEmitterProperty that the SWIG wrappers EffectEmitterProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __EFFECTEMITTERPROPERTY_H__
#define __EFFECTEMITTERPROPERTY_H__

#include "PositionOrientationProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type EffectEmitterProperty::Cast (0x67C580) checks.
#define CT_EFFECT_EMITTER_PROPERTY		0x8141

// FUNCTION: STBC 0x0067c7a0 ??_GEffectEmitterProperty@@UAEPAXI@Z @game/EffectEmitterProperty
// The implicit destructor: the copy retail kept is BlinkingLightProperty's.
// FUNCTION: STBC 0x0067b810 ??1EffectEmitterProperty@@UAE@XZ @game/BlinkingLightProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class EffectEmitterProperty : public PositionOrientationProperty {
public:
					EffectEmitterProperty( long id = 0 );

	// TGObject
	// FUNCTION: STBC 0x0067c620 ?GetObjType@EffectEmitterProperty@@UAEHXZ @game/EffectEmitterProperty
	virtual int		GetObjType( void ) { return CT_EFFECT_EMITTER_PROPERTY; }
	// FUNCTION: STBC 0x0067c630 ?IsTypeOf@EffectEmitterProperty@@UAE_NH@Z @game/EffectEmitterProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_EFFECT_EMITTER_PROPERTY ) {
			return true;
		}
		return PositionOrientationProperty::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x0067c670 ?GetClassNameA@EffectEmitterProperty@@UAEPADXZ @game/EffectEmitterProperty
	virtual char *	GetClassName( void ) { return "EffectEmitterProperty"; }
	// FUNCTION: STBC 0x0067c680 ?GetSwigTypeName@EffectEmitterProperty@@UAEPADXZ @game/EffectEmitterProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_EffectEmitterProperty"; }
	// FUNCTION: STBC 0x0067c690 ?GetPythonClassName@EffectEmitterProperty@@UAEPADXZ @game/EffectEmitterProperty
	virtual char *	GetPythonClassName( void ) { return "EffectEmitterPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.EffectEmitterProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0067c6a0 ?WriteScript@EffectEmitterProperty@@UAEXPAVTGStream@@@Z @game/EffectEmitterProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.EffectEmitterProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}

	static EffectEmitterProperty *	Cast( TGModelProperty * );
	static EffectEmitterProperty *	Create( char * );
};

#endif /* !__EFFECTEMITTERPROPERTY_H__ */
